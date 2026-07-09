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
* @file HalAxiMonitor.c
*
* The AXI Monitor module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "RegAxiMon.h"
#include "HalAxiMonitor.h"
#include "RegPhyWrapper.h"
#include "NvmeSramData.h"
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
    @brief Enable inbound(from pcie to nvme) AXI monitors.

    @param[in]  port            pcie port
    @param[in]  mode            axi monitor mode
    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_InboundEnable(PciePort_t port, MonitorMode_t mode, bool enable)
{
    if (enable)
    {
        BIT_SET(rAxiMon.axiMonitorControl0.all, BIT((8 * port) + mode));     // for inbound, pcie to nvme
    }
    else
    {
        BIT_CLR(rAxiMon.axiMonitorControl0.all, BIT((8 * port) + mode));     // for inbound, pcie to nvme
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable outbound(from nvme to pcie) AXI monitors.

    @param[in]  port            pcie port
    @param[in]  mode            axi monitor mode
    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_OutboundEnable(PciePort_t port, MonitorMode_t mode, bool enable)
{
    if (enable)
    {
        BIT_SET(rAxiMon.axiMonitorControl0.all, BIT((8 * port) + mode + 4)); // for outbound, nvme to pcie
    }
    else
    {
        BIT_CLR(rAxiMon.axiMonitorControl0.all, BIT((8 * port) + mode + 4)); // for outbound, nvme to pcie
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Disable all In and Outbound(from nvme to pcie) AXI monitors.

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_DisableAllInAndOutBound(void)
{
    rAxiMon.axiMonitorControl0.all = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Disable all In and Outbound(from nvme to pcie) AXI monitors control.

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_DisableAllInAndOutBoundCtrl(void)
{
    rAxiMon.axiMonitorControl1.all = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Reset the inbound(from pcie to nvme) and outbound(from nvme to pcie) AXI monitors.

    @param[in]  port            pcie port

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_Reset(PciePort_t port)
{
    if (port == cPciePort0)
    {
        rAxiMon.axiMonitorControl1.b.AXI_IB_MON_RST_P0 = 1;   // for inbound, pcie to nvme
        rAxiMon.axiMonitorControl1.b.AXI_OB_MON_RST_P0 = 1;   // for outbound, nvme to pcie
    }
    else
    {
        rAxiMon.axiMonitorControl1.b.AXI_IB_MON_RST_P1 = 1;   // for inbound, pcie to nvme
        rAxiMon.axiMonitorControl1.b.AXI_OB_MON_RST_P1 = 1;   // for outbound, nvme to pcie
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Reset the inbound(from pcie to nvme) and outbound(from nvme to pcie) AXI monitor timeout status.

    @param[in]  port            pcie port

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_TimeoutStatusReset(PciePort_t port)
{
    if (port == cPciePort0)
    {
        rAxiMon.axiMonitorControl1.b.CLR_TIMEOUT_IB_P0 = 1;   // for inbound, pcie to nvme
        rAxiMon.axiMonitorControl1.b.CLR_TIMEOUT_OB_P0 = 1;   // for outbound, nvme to pcie
    }
    else
    {
        rAxiMon.axiMonitorControl1.b.CLR_TIMEOUT_IB_P1 = 1;   // for inbound, pcie to nvme
        rAxiMon.axiMonitorControl1.b.CLR_TIMEOUT_OB_P1 = 1;   // for outbound, nvme to pcie
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable monitor responds with AXI error on warm reset or FLR condition.

    @param[in]  port            pcie port
    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ErrResponseEnable(PciePort_t port, bool enable)
{
    if (port == cPciePort0)
    {
        rAxiMon.axiMonitorControl1.b.AXI_MON_ERR_RESPONSE_EN_P0 = (enable == true) ? 1 : 0;
    }
    else
    {
        rAxiMon.axiMonitorControl1.b.AXI_MON_ERR_RESPONSE_EN_P1 = (enable == true) ? 1 : 0;
    }
}
//-----------------------------------------------------------------------------
/**
    @brief enable the NVMe outbound traffic pause when the Host reset occurs.

    @param[in]  port            pcie port

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_PauseOutboundEnable(PciePort_t port, bool enable)
{
    if (port == cPciePort0)
    {
        rAxiMon.nvmeWrapperMiscControl.b.PAUSE_OB_P0 = (enable == true) ? 1 : 0;
    }
    else
    {
        rAxiMon.nvmeWrapperMiscControl.b.PAUSE_OB_P1 = (enable == true) ? 1 : 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief get the NVMe outbound traffic control status

    @param[in]  port            pcie port

    @return     N/A
**/
//-----------------------------------------------------------------------------
bool HalAxiMonitor_PauseOutboundStatus(PciePort_t port)
{
    if (port == cPciePort0)
    {
        return rAxiMon.nvmeWrapperMiscControl.b.PAUSE_OB_P0;
    }
    else
    {
        return rAxiMon.nvmeWrapperMiscControl.b.PAUSE_OB_P1;
    }
}
//-----------------------------------------------------------------------------
/**
    @brief Enable the inbound(from pcie to nvme) and outbound(from nvme to pcie) AXI monitor to handle a warm reset.

    @param[in]  port            pcie port
    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_HandleWarmRestEnable(PciePort_t port, bool enable)
{
    if (port == cPciePort0)
    {
        rAxiMon.axiMonitorControl1.b.RESET_FW_CONTROL_P0 = (enable == true) ? 1 : 0;       // for inbound, pcie to nvme
        rAxiMon.axiMonitorControl1.b.AXI_OB_MON_WARM_RST_EN_P0 = (enable == true) ? 1 : 0; // for outbound, nvme to pcie
    }
    else
    {
        rAxiMon.axiMonitorControl1.b.RESET_FW_CONTROL_P1 = (enable == true) ? 1 : 0;       // for inbound, pcie to nvme
        rAxiMon.axiMonitorControl1.b.AXI_OB_MON_WARM_RST_EN_P1 = (enable == true) ? 1 : 0; // for outbound, nvme to pcie
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable the inbound(from pcie to nvme) and outbound(from nvme to pcie) AXI monitor to handle a FLR (function level reset).

    @param[in]  port            pcie port
    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_HandleFLREnable(PciePort_t port, bool enable)
{
    if (port == cPciePort0)
    {
        rAxiMon.axiMonitorControl1.b.AXI_IB_MON_FLR_RST_EN_P0 = (enable == true) ? 1 : 0;   // for inbound, pcie to nvme
    }
    else
    {
        rAxiMon.axiMonitorControl1.b.AXI_IB_MON_FLR_RST_EN_P1 = (enable == true) ? 1 : 0;   // for inbound, pcie to nvme
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Clear Axi monitor internal warm reset signal.
           When WARM Reset occurs, monitor detects and hold the internal reset signal until
           firmware set this bit to clear this internal reset signal and then clear this bit.

    @param[in]  port            pcie port

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_WarmRestSignalReset(PciePort_t port)
{
    if (port == cPciePort0)
    {
        rAxiMon.axiMonitorControl1.b.CLR_AXI_WARM_RST_DET_P0 = 1;
        rAxiMon.axiMonitorControl1.b.CLR_AXI_WARM_RST_DET_P0 = 0;
        rAxiMon.nvmeWrapperMiscControl.b.CLR_REMAP_RESET_DET_P0 = 1;
        rAxiMon.nvmeWrapperMiscControl.b.CLR_REMAP_RESET_DET_P0 = 0;
    }
    else
    {
        rAxiMon.axiMonitorControl1.b.CLR_AXI_WARM_RST_DET_P1 = 1;
        rAxiMon.axiMonitorControl1.b.CLR_AXI_WARM_RST_DET_P1 = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Clear remap address internal warm reset signal.

    @param[in]  port            pcie port

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_RemapRestSignalReset(PciePort_t port)
{
    if (port == cPciePort0)
    {
        rAxiMon.nvmeWrapperMiscControl.b.CLR_REMAP_RESET_DET_P0 = 1;
        rAxiMon.nvmeWrapperMiscControl.b.CLR_REMAP_RESET_DET_P0 = 0;
    }
    else
    {
        rAxiMon.nvmeWrapperMiscControl.b.CLR_REMAP_RESET_DET_P1 = 1;
        rAxiMon.nvmeWrapperMiscControl.b.CLR_REMAP_RESET_DET_P1 = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Reset HWLL.

    @param[in]  None

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_HWllReset(void)
{
    rAxiMon.nvmeWrapperMiscControl.b.HWLL_RESET = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Reset MAES (Media AES).

    @param[in]  None

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_MediaAesReset(void)
{
    rAxiMon.nvmeWrapperMiscControl.b.MAES_RESET = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Reset Nvme Top.

    @param[in]  None

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_NvmeReset(void)
{
    rAxiMon.nvmeWrapperMiscControl.b.NVME_RESET = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear HW Pcie error address lock.
           When there is a reset condition, hardware logs the PCIe Address and sets a address log lock.
           Firmware needs to write one to this bit to clear the lock for subsequent error address logging.

    @param[in]  None

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_PcieErrLoggingAddressReset(void)
{
    rAxiMon.nvmeWrapperMiscControl.b.CLR_ERR_ADDR_LOCK_IB = 1;
    rAxiMon.nvmeWrapperMiscControl.b.CLR_ERR_ADDR_LOCK_OB = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Disable address remap

    @param[in]  port            pcie port
    @param[in]  disable         true: disable, false: enable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_AddrRemapDisable(PciePort_t port, bool disable)
{
    if (port == cPciePort0)
    {
        rAxiMon.nvmeWrapperMiscControl.b.DIS_REMAP_P0 = (disable == true) ? 1 : 0;
    }
    else
    {
        rAxiMon.nvmeWrapperMiscControl.b.DIS_REMAP_P1 = (disable == true) ? 1 : 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Disable AXI Error Masking

    @param[in]  port            pcie port
    @param[in]  disable         true: disable, false: enable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_AxiErrorMaskDisable(PciePort_t port, bool disable)
{
    if (port == cPciePort0)
    {
        rAxiMon.nvmeWrapperMiscControl.b.DIS_ERR_MASK_P0 = (disable == true) ? 1 : 0;
    }
    else
    {
        rAxiMon.nvmeWrapperMiscControl.b.DIS_ERR_MASK_P1 = (disable == true) ? 1 : 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Check AXI monitor time-out status.

    @param[in]  port            pcie port
    @param[in]  arbitor         arbitor mode
    @param[in]  signal          time-out signal

    @return     bool            true: time-out, false: no time-out
**/
//-----------------------------------------------------------------------------
bool HalAxiMonitor_ChkTimeoutStatus(PciePort_t port, ArbiterMode_t arbitor, AxiTimeOutSignal_t signal)
{
    if (GET_BIT(rAxiMon.axiMonitorDebugStatus.all, ((8 * port) + arbitor + signal)))
    {
        return true;
    }
    else
    {
        return false;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Configure undefined write Address.
           The undefined address can be set to a reserved location in IDS or DDR. The remap logic will
           flush the outbound traffic from NVMe to this location on a Host Reset condition.

    @param[in]  address         the address to be set

    @return     None
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ConfigUndefineWrAddress(uint64_t address)
{
    rAxiMon.undefinedWriteLow = (uint32_t)address;
    rAxiMon.undefinedWriteHigh = (uint32_t)(address >> 32);
}

//-----------------------------------------------------------------------------
/**
    @brief Configure undefined read Address.
           The undefined address can be set to a reserved location in IDS or DDR. The remap logic will
           remaps the NVMe Read transtraction to PCIe Outbound address to this location on a Host Reset condition.

    @param[in]  address         the address to be set

    @return     None
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ConfigUndefinedRdAddress(uint64_t address)
{
    rAxiMon.undefinedReadAddressLowUndefinedRdAddressLow = (uint32_t)address;
    rAxiMon.undefinedReadAddressHighUndefinedRdAddressHigh = (uint32_t)(address >> 32);
}

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie error logging address on a host reset condition.

    @param[in]  mode            pcie error address mode

    @return     uint64_t        Pcie error logging address.
**/
//-----------------------------------------------------------------------------
uint64_t HalAxiMonitor_GetPcieErrLoggingAddress(ErrAddrMode_t mode)
{
    uint64_t address;

    rAxiMon.nvmeWrapperMiscControl.b.ERR_ADDR_MUX_SEL = mode;

    address = rAxiMon.pcieErrorLoggingAddressHighPcieErrAddressHigh;
    address = (address << 32) | rAxiMon.pcieErrorLoggingAddressLowPcieErrAddressLow;

    return address;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure AXI AWUSER fields.
           There is a path the MC can use DMA to send an outbound traffic to PCIe. These register is to
           program the AXI AWUSER fields. These fields are used in PCIe MAC to construct the PCIe TLP.

    @param[in]  port            pcie port
    @param[in]  address1        the address to be set for AWUSER[63:0]
    @param[in]  address2        the address to be set for AWUSER[110:64]

    @return    None
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ConfigAWUSER(PciePort_t port, uint64_t address1, uint64_t address2)
{
    if (port == cPciePort0)
    {
        rAxiMon.mcPcieSidebandControl0McPcieSbContr0 = (uint32_t)address1;
        rAxiMon.mcPcieSidebandControl1McPcieSbContr1 = (uint32_t)(address1 >> 32);
        rAxiMon.mcPcieSidebandControl2McPcieSbContr2 = (uint32_t)address2;
        rAxiMon.mcPcieSidebandControl6.b.MC_PCIE_SB_CONTR_6_14_0 = (uint16_t)(address2 >> 32);
    }
    else
    {
        rAxiMon.mcPcieSidebandControl3McPcieSbContr3 = (uint32_t)address1;
        rAxiMon.mcPcieSidebandControl4McPcieSbContr4 = (uint32_t)(address1 >> 32);
        rAxiMon.mcPcieSidebandControl5McPcieSbContr5 = (uint32_t)address2;
        rAxiMon.mcPcieSidebandControl6.b.MC_PCIE_SB_CONTR_6_30_16 = (uint16_t)(address2 >> 32);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Configure AXI ARUSER fields.
           There is a path the MC can use DMA to send an outbound traffic to PCIe. These register is to
           program the AXI ARUSER fields. These fields are used in PCIe MAC to construct the PCIe TLP.

    @param[in]  port            pcie port
    @param[in]  address         the address to be set for ARUSER[33:0]

    @return    None
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ConfigARUSER(PciePort_t port, uint64_t address)
{
    if (port == cPciePort0)
    {
        rAxiMon.mcPcieSidebandControl7McPcieSbContr7 = (uint32_t)address;
        rAxiMon.mcPcieSidebandControl9.b.MC_PCIE_SB_CONTR_9_1_0 = (uint8_t)(address >> 32);
    }
    else
    {
        rAxiMon.mcPcieSidebandControl8McPcieSbContr8 = (uint32_t)address;
        rAxiMon.mcPcieSidebandControl9.b.MC_PCIE_SB_CONTR_9_3_2 = (uint8_t)(address >> 32);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief set the NVMe outbound traffic of the unpaused physical function

    @param[in]  physicalFuncId    the physical function Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_SetPFunctionUnpause(uint16_t physicalFuncId)
{
    if (physicalFuncId >= NUMBER_OF_HW_PCIE_PF)
    {
        return;
    }

    if (physicalFuncId < 32)
    {
        rAxiMon.flrPhysicalFunctionUnpause.b.FLR_PF_UNPAUSE = rAxiMon.flrPhysicalFunctionUnpause.b.FLR_PF_UNPAUSE | BIT(physicalFuncId);
    }
    else
    {
        rAxiMon.flrPhysicalFunctionUnpauseControl1FlrPfUnpauseCntrl1 = rAxiMon.flrPhysicalFunctionUnpauseControl1FlrPfUnpauseCntrl1 | BIT(physicalFuncId - 32);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief set all bits on for the NVMe outbound traffic of the unpaused PF register

    @param[in]  None

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_SetAllBitsOnForPfUpauseReg(void)
{
    rAxiMon.flrPhysicalFunctionUnpause.all = 0xFFFFFFFF;
    rAxiMon.flrPhysicalFunctionUnpauseControl1FlrPfUnpauseCntrl1 = 0xFFFFFFFF;
}

//-----------------------------------------------------------------------------
/**
    @brief clear the NVMe outbound traffic of the unpaused physical function

    @param[in]  physicalFuncId    the physical function Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ClrPFunctionUnpause(uint16_t physicalFuncId)
{
    if (physicalFuncId >= NUMBER_OF_HW_PCIE_PF)
    {
        return;
    }

    if (physicalFuncId < 32)
    {
        rAxiMon.flrPhysicalFunctionUnpause.b.FLR_PF_UNPAUSE = rAxiMon.flrPhysicalFunctionUnpause.b.FLR_PF_UNPAUSE & ~BIT(physicalFuncId);
    }
    else
    {
        rAxiMon.flrPhysicalFunctionUnpauseControl1FlrPfUnpauseCntrl1 = rAxiMon.flrPhysicalFunctionUnpauseControl1FlrPfUnpauseCntrl1 & ~BIT(physicalFuncId);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief clear all bits for the NVMe outbound traffic of the unpaused physical function

    @param[in]  None

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ClrAllBitsForPfUnpauseReg(void)
{
    rAxiMon.flrPhysicalFunctionUnpause.all = 0;
    rAxiMon.flrPhysicalFunctionUnpauseControl1FlrPfUnpauseCntrl1 = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief set the NVMe outbound traffic of the unpaused Virtual function

    @param[in]  virtualFunId    the Virtual function Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_SetVFunctionUnpause(uint32_t virtualFunId)
{
    rAxiMon.flrVirtualFunctionUnpauseFlrVfUnpause = rAxiMon.flrVirtualFunctionUnpauseFlrVfUnpause | BIT(virtualFunId);
}

//-----------------------------------------------------------------------------
/**
    @brief set all bits on for NVMe outbound traffic of the unpaused VF register

    @param[in]  None

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_SetAllBitsOnForVfUpauseReg(void)
{
    rAxiMon.flrVirtualFunctionUnpauseFlrVfUnpause = 0xFFFFFFFF;
}

//-----------------------------------------------------------------------------
/**
    @brief clear the NVMe outbound traffic of the unpaused Virtual function

    @param[in]  virtualFunId    the Virtual function Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ClrVFunctionUnpause(uint32_t virtualFunId)
{
    rAxiMon.flrVirtualFunctionUnpauseFlrVfUnpause = rAxiMon.flrVirtualFunctionUnpauseFlrVfUnpause & ~BIT(virtualFunId);
}

//-----------------------------------------------------------------------------
/**
    @brief clear all bits for the NVMe outbound traffic of the unpaused Virtual function

    @param[in]  None

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ClrAllBitsForVfUnpauseReg(void)
{
    rAxiMon.flrVirtualFunctionUnpauseFlrVfUnpause = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Outbound Read Response control

    @param[in]  ctrl    Outbound Read Response Control

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_OutBoundReadResponseCtrl(AxiMonOutBoundReadResponseCtrl_t ctrl, bool enable)
{
    if(enable)
    {
        rAxiMon.fwOutboundReadResponseControl.all |= BIT(ctrl);
    }
    else
    {
        rAxiMon.fwOutboundReadResponseControl.all &=~ BIT(ctrl);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get outbound read/write counter for nvme/pcie axi

    @param[in]  portId      pcie portId
    @param[in]  cntType     type of monitor axi read/write

    @return     uint8_t outbound nvme/pcie axi read/write counter
**/
//-----------------------------------------------------------------------------
uint8_t HalAxiMonitor_GetOutBoundCounter(PciePort_t portId, AxiMonitorRdWrCount_t cntType)
{
    uint8_t cnt = 0;
    AxiOutboundPendingTransactionCounterMonitorPort0_t monitorCnt;

    if((portId >= cPciePortNum) || (cntType > cAxiMonitorNvmeWriteCnt))
    {
        return cnt;
    }

    if (portId == cPciePort0)
    {
        monitorCnt.all = rAxiMon.axiOutboundPendingTransactionCounterMonitorPort0.all;
    }
    else
    {
        monitorCnt.all = rAxiMon.axiOutboundPendingTransactionCounterMonitorPort1.all;
    }

    switch(cntType)
    {
        case cAxiMonitorPcieReadCnt:
            cnt = monitorCnt.b.OB_PCIE_AXI_RD_CNT_P0;
            break;

        case cAxiMonitorPcieWriteCnt:
            cnt = monitorCnt.b.OB_PCIE_AXI_WR_CNT_P0;
            break;

        case cAxiMonitorNvmeReadCnt:
            cnt = monitorCnt.b.OB_NVME_AXI_RD_CNT_P0;
            break;

        case cAxiMonitorNvmeWriteCnt:
            cnt = monitorCnt.b.OB_NVME_AXI_WR_CNT_P0;
            break;

        default:
            cnt = 0;
            break;
    }

    return cnt;
}

//-----------------------------------------------------------------------------
/**
    @brief Get inbound Pcie read/write counter,not support nvme read/write counter.

    @param[in]  cntType     type of monitor axi read/write

    @return     uint8_t inbound Pcie write counter
**/
//-----------------------------------------------------------------------------
uint8_t HalAxiMonitor_GetInBoundCounter(AxiMonitorRdWrCount_t cntType)
{
    uint8_t cnt = 0;

    if (cntType == cAxiMonitorPcieReadCnt)
    {
        cnt = rAxiMon.axiInboundPendingTransactionCounterMonitor.b.IB_PCIE_AXI_RD_CNT;
    }
    else if(cntType == cAxiMonitorPcieWriteCnt)
    {
        cnt = rAxiMon.axiInboundPendingTransactionCounterMonitor.b.IB_PCIE_AXI_WR_CNT;
    }
    else
    {
        cnt = 0;
    }

    return cnt;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
