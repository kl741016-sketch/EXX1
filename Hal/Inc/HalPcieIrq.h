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
* @file HalPcieIrq.h
*
* The Pcie interrupt module APIs header file.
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
#include "SysTypes.h"
#include "HalPciePhy.h"
#include "HalPcieLink.h"
#include "ErrorCodes.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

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
/// @brief Pcie interrupt structure
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t FlrPf                    : 1;         ///<BIT [0] Function Level Reset Physical Function Active
        uint32_t Rsvd1                    : 1;         ///<BIT [1] Reserved.
        uint32_t ConfigurationBusMaster   : 1;         ///<BIT [2] Configuration Bus Master Interrupt
        uint32_t LinkReqRstNot            : 1;         ///<BIT [3] LINK_REQ_RST_NOT Signal Interrupt
        uint32_t PmeTurnOffMessage        : 1;         ///<BIT [4] PME_TURNOFF MSG Received
        uint32_t ExitD3Hot                : 1;         ///<BIT [5] Exiting D3 Hot
        uint32_t EnterD3Hot               : 1;         ///<BIT [6] Entering D3 Hot
        uint32_t Vpd                      : 1;         ///<BIT [7] Vital Product Data Interrupt
        uint32_t PcieErrorMerged          : 1;         ///<BIT [8] Pcie Error Interrupt
        uint32_t FlrVf                    : 1;         ///<BIT [9] FLR VF Interrupt
        uint32_t DpaSubstateUpdate        : 1;         ///<BIT [10] DPA Substate update.
        uint32_t SmlhReqRstNot            : 1;         ///<BIT [11] SMLH req rst not interrupt
        uint32_t LtssmHrDbDet             : 1;         ///<BIT [12] LTSSM_HR_DB_DET_EN, only available for 1333 B0
        uint32_t Rsvd13                   : 1;         ///<BIT [13] Reserved
        uint32_t RamdVendorMsg            : 1;         ///<BIT [14] RADM_VENDOR_MSG_EN
        uint32_t PmL1EntryStarted         : 1;         ///<BIT [15] PM_L1_ENTRY_STARTED_EN
        uint32_t CiiIntMatch0             : 1;         ///<BIT [16] CII_INT_MATCH0_EN
        uint32_t CiiIntMatch1             : 1;         ///<BIT [17] CII_INT_MATCH1_EN
        uint32_t CiiIntMatch2             : 1;         ///<BIT [18] CII_INT_MATCH2_EN
        uint32_t CiiIntMatch3             : 1;         ///<BIT [19] CII_INT_MATCH3_EN
        uint32_t CiiIntMatch4             : 1;         ///<BIT [20] CII_INT_MATCH4_EN
        uint32_t CiiIntMatch5             : 1;         ///<BIT [21] CII_INT_MATCH5_EN
        uint32_t CiiIntMatch6             : 1;         ///<BIT [22] CII_INT_MATCH6_EN
        uint32_t CiiIntMatch7             : 1;         ///<BIT [23] CII_INT_MATCH7_EN
        uint32_t PowerBudgetUpdate        : 1;         ///<BIT [24] Power Budget Interrupt
        uint32_t LtssmExitFromL2          : 1;         ///<BIT [25] LTSSM Exit from L2
        uint32_t LtssmExitFromL12         : 1;         ///<BIT [26] LTSSM Exit from L1.2
        uint32_t LtssmTransitionToL12     : 1;         ///<BIT [27] LTSSM Transition to L1.2
        uint32_t LtssmExitFromL11         : 1;         ///<BIT [28] LTSSM Exit from L1.1
        uint32_t LtssmTransitionToL11     : 1;         ///<BIT [29] LTSSM Transition to L1.1
        uint32_t LtssmExitFromL1          : 1;         ///<BIT [30] LTSSM Exit from L1
        uint32_t LtssmTransitionToL1      : 1;         ///<BIT [31] LTSSM Transition to L1
    } b;
}PcieInterrupt_t;

/// @brief Pcie PERST# interrupt structure
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t    Rsvd6_0               : 7;   ///<BIT [06:00] Reserved.
        uint32_t    ClkReq0FDetPclk       : 1;   ///<BIT [07:07] CLKREQ#0 Falling Detect PCLK in APB Clock Domain.
        uint32_t    Rsvd8                 : 1;   ///<BIT [08:08] Reserved
        uint32_t    ClkReq1FDetPclk       : 1;   ///<BIT [09:09] CLKREQ#1 Falling Detect PCLK in APB Clock Domain.
        uint32_t    Perst0LevelHigh       : 1;   ///<BIT [10:10] PERST#0 Level high
        uint32_t    Perst0RDetAon         : 1;   ///<BIT [11:11] PERST#0 Rising Detect Event AON in AON Clock Domain.
        uint32_t    Perst0RDetPclk        : 1;   ///<BIT [12:12] PERST#0 Rising Detect Event PCLK in APB Clock Domain.

        uint32_t    Perst1RDetAon         : 1;   ///<BIT [13:13] PERST#1 Rising Detect Event AON in AON Clock Domain.
        uint32_t    Perst1RDetPclk        : 1;   ///<BIT [14:14] PERST#1 Rising Detect Event PCLK in APB Clock Domain.
        uint32_t    Perst1LevelHigh       : 1;   ///<BIT [15:15] PERST#1 Level high

        uint32_t    Perst0FDetAon         : 1;   ///<BIT [16:16] PERST#0 Falling Detect Event AON in AON Clock Domain.
        uint32_t    Perst0FDetPclk        : 1;   ///<BIT [17:17] PERST#0 Falling Detect PCLK in APB Clock Domain.
        uint32_t    Perst1FDetAon         : 1;   ///<BIT [18:18] PERST#1 Falling Detect Event AON in AON Clock Domain.
        uint32_t    Perst1FDetPclk        : 1;   ///<BIT [19:19] PERST#1 Falling Detect Event PCLK in APB CLK Domain.
        uint32_t    Rsvd23_20             : 4;   ///<BIT [23:20] Reserved.
        uint32_t    SMBUS_INT_ENABLE      : 1;   ///<BIT [24:24] SMBus_INT_Enable
        uint32_t    Rsvd31_25             : 7;   ///<BIT [31:25] Reserved.
    }b;
} PciePerstInterrupt_t;

/// @brief Pcie error status interrupt enable structure
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BAD_DLLP_EN                 :1;      ///<BIT [0] BAD_DLLP_EN
        uint32_t BAD_TLP_EN                  :1;      ///<BIT [1] BAD_TLP_EN
        uint32_t RCV_ERR_EN                  :1;      ///<BIT [2] RCV_ERR_EN
        uint32_t REPLAY_TIMEOUT_EN           :1;      ///<BIT [3] REPLAY_TIMEOUT_EN
        uint32_t REPLAY_ROLLOVER_EN          :1;      ///<BIT [4] REPLAY_ROLLOVER_EN
        uint32_t FC_PROT_EN                  :1;      ///<BIT [5] FC_PROT_EN
        uint32_t DLLP_PROT_EN                :1;      ///<BIT [6] DLLP_PROT_EN
        uint32_t CPL_TIMEOUT_EN              :1;      ///<BIT [7] CPL_TIMEOUT_EN
        uint32_t QOVERFLOW_EN                :1;      ///<BIT [8] QOVERFLOW_EN
        uint32_t UNEXP_CPL_EN                :1;      ///<BIT [9] UNEXP_CPL_EN
        uint32_t CPL_UR_EN                   :1;      ///<BIT [10] CPL_UR_EN
        uint32_t CPL_CA_EN                   :1;      ///<BIT [11] CPL_CA_EN
        uint32_t RCVD_REQ_CA_EN              :1;      ///<BIT [12] RCVD_REQ_CA_EN
        uint32_t RCVD_REQ_UR_EN              :1;      ///<BIT [13] RCVD_REQ_UR_EN
        uint32_t ECRC_EN                     :1;      ///<BIT [14] ECRC_EN
        uint32_t MALFORMED_TLP_EN            :1;      ///<BIT [15] MALFORMED_TLP_EN
        uint32_t CPL_POISONED_EN             :1;      ///<BIT [16] CPL_POISONED_EN
        uint32_t WREQ_POISONED_EN            :1;      ///<BIT [17] WREQ_POISONED_EN
        uint32_t SLV_DP_ERR_EN               :1;      ///<BIT [18] SLV_DP_ERR_EN
        uint32_t MSTR_DP_ERR_EN              :1;      ///<BIT [19] MSTR_DP_ERR_EN
        uint32_t APP_PARITY_ERR_EN           :3;      ///<BIT [22:20] APP_PARITY_ERR_EN
        uint32_t ADV_ERR_EN                  :1;      ///<BIT [23] ADV_ERR_EN. Only available for 1333 B0.
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] reserved
    } b;
} PcieErrorStatusIntrEnable_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
void HalPcie_InitVpdData(void);

//-----------------------------------------------------------------------------
/**
    @brief Config Pcie PERST# interrput
           When device power up, this function must be called to initialize
           the PERST# interrupt setting to help device detect PERST# rising edge interrupt

    @param[in]  enable          true: enable interrupt false:disable interrupt
    @param[in]  pciePerstIntr   PERST# interrupt

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqConfigPciePerstInterrupt(bool enable, PciePerstInterrupt_t pciePerstIntr);

//-----------------------------------------------------------------------------
/**
    @brief Config PCIe error interrupt status

    @param[in]  enable            true: enable interrupt false:disable interrupt

    @param[in]  pcieIntr          PCIe Error interrupt status

    @param[in]  portId            Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqConfigPcieErrorInterrupt(bool enable, PcieErrorStatusIntrEnable_t pcieIntr, PciePort_t portId);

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
void HalPcie_IrqConfigPcieInterrupt(bool enable, PcieInterrupt_t pcieIntr, PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Get PCIe error interrupt status

    @param[in]  portId            Pcie port index

    @return     PCIe Error interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_IrqGetPcieErrorInterrupt(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Clear Pcie error interrupt status

    @param[in]  pcieIntr  PCIe Error interrupt status
    @param[in]  portId    Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqClrPcieErrorInterrupt(uint32_t errorIntr, PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Get PERST# interrupt status
    This function is called when enter interrupt handler to help check which
    interrupt triggered

    @param[in]  none

    @return     PERST# interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_IrqGetPciePerstIntrStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie interrupt status
    This function is called when enter interrupt handler to help check which
    interrupt triggered

    @param[in]  portId    Pcie port index

    @return     Pcie interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_IrqGetPcieIntrStatus(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Clear PERST# interrupt status

    @param[in]  pciePerstIntr  PERST# interrupt

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqClrPciePerstIntrStatus(PciePerstInterrupt_t pciePerstIntr);

//-----------------------------------------------------------------------------
/**
    @brief Clear Pcie interrupt status

    @param[in]  pcieIntr  Pcie interrupt
    @param[in]  portId    Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqClrPcieIntrStatus(PcieInterrupt_t pcieIntr, PciePort_t portId);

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
void HalPcie_IrqConfigFlrPfIntr(uint64_t pfBitmap);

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
void HalPcie_IrqConfigFlrVfIntr(uint32_t vfBitmap);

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
void HalPcie_IrqConfigVpdPfIntr(uint64_t pfBitmap);

//-----------------------------------------------------------------------------
/**
    @brief Get function level reset(FLR) physical function interruot status
           This function is called when function level reset physical function interrupt
           triggered to help to check which index of PF FLR is triggered

    @param[in]  None

    @return     flr physical function interrupt status
**/
//-----------------------------------------------------------------------------
uint64_t HalPcie_IrqGetFlrPfIntrStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Get function level reset(FLR) virutal function interruot status
           This function is called when function level reset virtual function interrupt
           triggered to help to check which index of VF FLR is triggered

    @param[in]  None

    @return     flr virtual function interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_IrqGetFlrVfIntrStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Get Vital Product Data(VPD) physical function interruot status
           This function is called when function level reset physical function interrupt
           triggered to help to check which index of PF VPD is triggered

    @param[in]  None

    @return     VPD physical function interrupt status
**/
//-----------------------------------------------------------------------------
uint64_t HalPcie_IrqGetVpdPfIntrStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Clear function level(FLR) physical function(PF) interrupt status
           This function is called after handle a PF interrupt

    @param[in]  pfBitmap  FLR PF interrupt clear bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqClrFlrPfIntrStatus(uint64_t pfBitmap);

//-----------------------------------------------------------------------------
/**
    @brief Clear function level(FLR) virtual function(VF) interrupt status
           This function is called after handle a VF interrupt

    @param[in]  vfBitmap  FLR VF interrupt clear bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqClrFlrVfIntrStatus(uint32_t vfBitmap);

//-----------------------------------------------------------------------------
/**
    @brief Clear Vital Product Data(VPD) physical function(PF) interrupt status
           This function is called after handle a PF interrupt

    @param[in]  pfBitmap  VPD PF interrupt clear bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqClrVpdPfIntrStatus(uint64_t pfBitmap);

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable function level(FLR) virtual function(VF) interrupt

    @param[in]  enable  true:enable, false:disable
    @param[in]  funId   function ID

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqEnFlrVfIntr(bool enable, uint32_t funId);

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
Error_t HalPcie_IrqSetPerstDebounceThreshold(PciePort_t portId, uint32_t perstLowDbThrInNs, uint32_t perstHighDbThrInNs);

//-----------------------------------------------------------------------------
/**
    @brief Control Np bridge
           his function should called first when a falling edge PERST# interrupt is
           triggered to reset Np bridge

    @param[in]  ctrl        Npbridge control
                            true；Reset Np bridge
                            false: release reset Np bridge

    @param[in]  portId      Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqCtrlNpBridge(bool ctrl, uint32_t portId);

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
void HalPcie_IrqHandleLtssmL1EnterAndExitIrq(PciePort_t portId);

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
Error_t HalPcie_SetPfFlrDone(uint32_t funId, PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Do function level reset virtual function
           This function used to set virtual function functional level reset complete.

    @param[in]  funId    virtual function index

    @return     Error_t  cEcOutOfRange    virtual function index is invalid
                         cEcTimeOut       wait VF active status reset done time out
                         cEcNoError       function level reset virtual function success
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_SetVfFlrDone(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Set VPD flag
           This function is called when handle VPD interrupt

    @param[in]  portId    pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqSetVpdFlag(PciePort_t portId);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
