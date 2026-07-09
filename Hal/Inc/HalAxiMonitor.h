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
* @file HalAxiMonitor.h
*
* The AXI Monitor module APIs header file.
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalPciePhy.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
typedef enum
{
    cAxiMotorRead = 0,                 ///< read monitor
    cAxiMotorWrite,                    ///< write monitor
    cAxiMotorTimerRead,                ///< read monitor timer
    cAxiMotorTimerWrite                ///< write monitor timer
} MonitorMode_t;

typedef enum
{
    cInboundWrite = 0,        ///< inbound PCIe write address
    cInboundRead,             ///< inbound PCIe read address
    cOutboundWrite,           ///< outbound PCIe write address
    cOutboundRead             ///< outbound PCIe read address
} ErrAddrMode_t;

typedef enum
{
    cMaster = 0,              ///< master
    cSlave = 16               ///< slave
} ArbiterMode_t;

typedef enum
{
    cAddrReady = 0,           ///< AXI address ready signal
    cRdReady,                 ///< AXI read ready signal
    cRdValid,                 ///< AXI read valid signal
    cAddrWrReady,             ///< AXI address write ready signal
    cBackReady,               ///< AXI back(response) ready signal
    cWrValid,                 ///< AXI write valid signal
    cWrReady,                 ///< AXI write ready signal
} AxiTimeOutSignal_t;

/// @brief Outbound Read Response Control
typedef enum
{
    cHotResetReadResponsesHold  = 0,
    cHotResetReadResponseErrMsk = 1,
    cHotResetReadDataMsk        = 2,
    cFlrReadResponseHold        = 3,
    cFlrReadResponseErrMsk      = 4,
    cFlrReadDataMsk             = 5,
    cFlrEnhanceDisable          = 16,
    cInvalidOutBoundResponseCtrl
} AxiMonOutBoundReadResponseCtrl_t;

/// @brief type of monitor axi read/write
typedef enum
{
    cAxiMonitorPcieReadCnt  =0,         ///< PCIe AXI read count
    cAxiMonitorPcieWriteCnt,            ///< PCIe AXI write count
    cAxiMonitorNvmeReadCnt,             ///< NVMe AXI write count
    cAxiMonitorNvmeWriteCnt,            ///< NVMe AXI read count
} AxiMonitorRdWrCount_t;

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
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
void HalAxiMonitor_InboundEnable(PciePort_t port, MonitorMode_t mode, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Enable outbound(from nvme to pcie) AXI monitors.

    @param[in]  port            pcie port
    @param[in]  mode            axi monitor mode
    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_OutboundEnable(PciePort_t port, MonitorMode_t mode, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Disable all In and Outbound(from nvme to pcie) AXI monitors.

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_DisableAllInAndOutBound(void);

//-----------------------------------------------------------------------------
/**
    @brief Disable all In and Outbound(from nvme to pcie) AXI monitors control.

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_DisableAllInAndOutBoundCtrl(void);

//-----------------------------------------------------------------------------
/**
    @brief Reset the inbound(from PCIe to nvme) and outbound(from nvme to PCIe) AXI monitors.

    @param[in]  port            PCIe port

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_Reset(PciePort_t port);

//-----------------------------------------------------------------------------
/**
    @brief Reset the inbound(from PCIe to nvme) and outbound(from nvme to PCIe) AXI monitor timeout status.

    @param[in]  port            PCIe port

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_TimeoutStatusReset(PciePort_t port);

//-----------------------------------------------------------------------------
/**
    @brief Enable monitor responds with AXI error on warm reset or FLR condition.

    @param[in]  port            PCIe port
    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ErrResponseEnable(PciePort_t port, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Enable the inbound(from PCIe to nvme) and outbound(from nvme to PCIe) AXI monitor to handle a warm reset.

    @param[in]  port            PCIe port
    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_HandleWarmRestEnable(PciePort_t port, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief enable the NVMe outbound traffic pause when the Host reset occurs.

    @param[in]  port            PCIe port
    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_PauseOutboundEnable(PciePort_t port, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Enable the inbound(from PCIe to nvme) and outbound(from nvme to PCIe) AXI monitor to handle a FLR (function level reset).

    @param[in]  port            PCIe port
    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_HandleFLREnable(PciePort_t port, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Clear Axi monitor internal warm reset signal.
           When WARM Reset occurs, monitor detects and hold the internal reset signal until
           firmware set this bit to clear this internal reset signal and then clear this bit.

    @param[in]  port            PCIe port

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_WarmRestSignalReset(PciePort_t port);

//-----------------------------------------------------------------------------
/**
    @brief Clear remap address internal warm reset signal.

    @param[in]  port            PCIe port

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_RemapRestSignalReset(PciePort_t port);

//-----------------------------------------------------------------------------
/**
    @brief Reset HWLL.

    @param[in]  None

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_HWllReset(void);

//-----------------------------------------------------------------------------
/**
    @brief Reset Media AES.

    @param[in]  None

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_MediaAesReset(void);

//-----------------------------------------------------------------------------
/**
    @brief Reset Nvme Top.

    @param[in]  None

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_NvmeReset(void);

//-----------------------------------------------------------------------------
/**
    @brief Clear HW PCIe Error Address lock.
           When there is a reset condition, hardware logs the PCIe Address and sets a address log lock.
           Firmware needs to write one to this bit to clear the lock for subsequent error address logging.

    @param[in]  None

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_PcieErrLoggingAddressReset(void);

//-----------------------------------------------------------------------------
/**
    @brief Disable Address Remap

    @param[in]  port            PCIe port
    @param[in]  disable         true: disable, false: enable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_AddrRemapDisable(PciePort_t port, bool disable);

//-----------------------------------------------------------------------------
/**
    @brief Disable AXI Error Masking

    @param[in]  port            PCIe port
    @param[in]  disable         true: disable, false: enable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_AxiErrorMaskDisable(PciePort_t port, bool disable);

//-----------------------------------------------------------------------------
/**
    @brief Check Axi monitor time-out status.

    @param[in]  port            PCIe port
    @param[in]  arbitor         arbitor mode
    @param[in]  signal          time-out signal

    @return     bool            true: time-out, false: no time-out
**/
//-----------------------------------------------------------------------------
bool HalAxiMonitor_ChkTimeoutStatus(PciePort_t port, ArbiterMode_t arbitor, AxiTimeOutSignal_t signal);

//-----------------------------------------------------------------------------
/**
    @brief Configure undefined write Address.
           The undefined address can be set to a reserved location in IDS or DDR. The remap logic will
           flush the outbound traffic from NVMe to this location on a Host Reset condition.

    @param[in] address     the address to be set

    @return    None
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ConfigUndefineWrAddress(uint64_t address);

//-----------------------------------------------------------------------------
/**
    @brief Configure undefined read Address.
           The undefined address can be set to a reserved location in IDS or DDR. The remap logic will
           remaps the NVMe Read transtraction to PCIe Outbound address to this location on a Host Reset condition.

    @param[in]  address         the address to be set

    @return     None
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ConfigUndefinedRdAddress(uint64_t address);

//-----------------------------------------------------------------------------
/**
    @brief Get PCIe error logging address on a host reset condition.

    @param[in]  mode            PCIe error address mode.

    @return     uint64_t        PCIe error logging address.
**/
//-----------------------------------------------------------------------------
uint64_t HalAxiMonitor_GetPcieErrLoggingAddress(ErrAddrMode_t mode);

//-----------------------------------------------------------------------------
/**
    @brief Configure AXI AWUSER fields.
           There is a path the MC can use DMA to send an outbound traffic to PCIe. These register is to
           program the AXI AWUSER fields. These fields are used in PCIe MAC to construct the PCIe TLP.

    @param[in]  port            PCIe port
    @param[in]  address1        the address to be set for AWUSER[63:0]
    @param[in]  address2        the address to be set for AWUSER[110:64]

    @return    None
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ConfigAWUSER(PciePort_t port, uint64_t address1, uint64_t address2);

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
void HalAxiMonitor_ConfigARUSER(PciePort_t port, uint64_t address);

//-----------------------------------------------------------------------------
/**
    @brief set the NVMe outbound traffic of the unpaused physical function

    @param[in]  physicalfuncId    the physical function Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_SetPFunctionUnpause(uint16_t physicalfuncId);

//-----------------------------------------------------------------------------
/**
    @brief set all bits on for the NVMe outbound traffic of the unpaused PF register

    @param[in]  None

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_SetAllBitsOnForPfUpauseReg(void);

//-----------------------------------------------------------------------------
/**
    @brief clear the NVMe outbound traffic of the unpaused physical function

    @param[in]  physicalFuncId    the physical function Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ClrPFunctionUnpause(uint16_t physicalFunction);

//-----------------------------------------------------------------------------
/**
    @brief set the NVMe outbound traffic of the unpaused Virtual function

    @param[in]  virtualFunId    the Virtual function Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_SetVFunctionUnpause(uint32_t virtualFunction);

//-----------------------------------------------------------------------------
/**
    @brief set all bits on for NVMe outbound traffic of the unpaused VF register

    @param[in]  None

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_SetAllBitsOnForVfUpauseReg(void);

//-----------------------------------------------------------------------------
/**
    @brief clear all bits for the NVMe outbound traffic of the unpaused physical function

    @param[in]  None

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ClrAllBitsForPfUnpauseReg(void);

//-----------------------------------------------------------------------------
/**
    @brief clear the NVMe outbound traffic of the unpaused Virtual function

    @param[in]  virtualFunction    the Virtual function Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ClrVFunctionUnpause(uint32_t virtualFunction);

//-----------------------------------------------------------------------------
/**
    @brief clear all bits for the NVMe outbound traffic of the unpaused Virtual function

    @param[in]  None

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_ClrAllBitsForVfUnpauseReg(void);

//-----------------------------------------------------------------------------
/**
    @brief Outbound Read Response control

    @param[in]  ctrl    Outbound Read Response Control

    @return     void
**/
//-----------------------------------------------------------------------------
void HalAxiMonitor_OutBoundReadResponseCtrl(AxiMonOutBoundReadResponseCtrl_t ctrl, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Get outbound read/write counter for nvme/pcie axi

    @param[in]  portId      pcie portId
    @param[in]  cntType     type of monitor axi read/write

    @return     uint8_t outbound nvme/pcie axi read/write counter
**/
//-----------------------------------------------------------------------------
uint8_t HalAxiMonitor_GetOutBoundCounter(PciePort_t portId, AxiMonitorRdWrCount_t cntType);

//-----------------------------------------------------------------------------
/**
    @brief Get inbound Pcie read/write counter,not support nvme read/write counter.

    @param[in]  cntType     type of monitor axi read/write

    @return     uint8_t inbound Pcie write counter
**/
//-----------------------------------------------------------------------------
uint8_t HalAxiMonitor_GetInBoundCounter(AxiMonitorRdWrCount_t cntType);

#ifdef __cplusplus
}
#endif
