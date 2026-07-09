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
//! @file   HalNvmeCent.h
//! @brief  HAL API definition for NVMe central control.
//!
//=============================================================================
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "NvmeSramData.h"
#include "ErrorCodes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
/// @brief NVMe CAM type
typedef enum
{
    Q_CAM = 0,              ///< queue CAM
    IV_CAM = 1              ///< Interrupt vector CAM
} NvmeCamType_t;

/// @brief NVMe Central Control Host Interrupt
typedef enum
{
    cCcEnClr                    = 0,   ///< 0h: Control configuration enable clear interrupt vector
    cCcEnSet                    = 1,   ///< 1h: Control configuration enable set interrupt vector
    cCcShn                      = 2,   ///< 2h: Control Configuration shutdown notification interrupt vector
    cSubsystemReset             = 3,   ///< 3h: Subsystem reset interrupt vector
    cSqDb                       = 4,   ///< 4h: Submission queue door bell interrupt vector
    cBootPartitionRdSelSet      = 5,   ///< 5h: Boot Partition Read Select set interrupt vector
    cPmrCtrlSet                 = 6,   ///< 6h: Persistent Memory Region Control set interrupt vector
    cSubsystemNrmlShutdown      = 7,   ///< 7h: Nvme subsystem normal shutdown, only available for 1333 B0
    cSubsystemAbptShutdown      = 8,   ///< 8h: Nvme subsystem abrupt shutdown, only available for 1333 B0
    cNvmeCentHostIntrSelInvalid = 9    ///< 9h: rsvd
} NvmeCentralHostInterruptSel_t;

///Central Control Module Interrupt
typedef enum
{
    cNvmeIntrCcEnClr                = BIT(0),         ///< NVMe CC.EN Clear Request Interrupt.
    cNvmeIntrCcEnSet                = BIT(1),         ///< NVMe CC.EN Set Request Interrupt.
    cNvmeIntrCcShnSet               = BIT(2),         ///< NVMe Shutdown Notification Interrupt.
    cNvmeIntrSubsystemNrmlShn       = BIT(3),         ///< Nvme Subsystem Normal Shutdown Interrupt, only available for 1333 B0
    cNvmeIntrSubsystemRst           = BIT(4),         ///< NVMe Subsystem Reset Request Interrupt.
    cNvmeIntrBprSelect              = BIT(5),         ///< NVME BPRSEL Write Event Interrupt.
    cNvmeIntrSqDb                   = BIT(6),         ///< NVMe Submission Queue Doorbell Event Interrupt.
    cNvmeIntrPmrCtrl                = BIT(7),         ///< PMRCTL EN write event.
    cNvmeIntrCsramNewAdminCmd       = BIT(8),         ///< Command SRAM Good Status Interrupt.(New ADMIN command in)
    cNvmeIntrCsramNewIoCmd          = BIT(9),         ///< Command SRAM Good Status Interrupt.(New IO command in)
    cNvmeIntrCbcGsts                = BIT(10),        ///< Command Base Completion Good Status Interrupt.
    cNvmeIntrBsramIoCmpl            = BIT(11),        ///< Bitmap SRAM Good Status Interrupt.(At least n completed I/O commands)
    cNvmeIntrBsramCiabmCirbm        = BIT(12),        ///< Bitmap SRAM Good Status Interrupt.(CIABM >= CIRBM)
    cNvmeIntrAdminXferDone          = BIT(13),        ///< Data Manager Good Status Interrupt.(ATDBM)
    cNvmeIntrXferDone64Bitmap       = BIT(14),        ///< Data Manager Good Status Interrupt.(TD64BM)
    cNvmeIntrHmbXferDone            = BIT(15),        ///< Data Manager Good Status Interrupt.(HCMD DTDBM)
    cNvmeIntrManualReqestDone       = BIT(16),        ///< Status Manager Good Status Interrupt(manual request done).
    cNvmeIntrMsgIf                  = BIT(17),        ///< Message Interface Good Status Interrupt.
    cNvmeIntrStsmCcFifo             = BIT(18),        ///< Status Manager Command Completion FIFO Not Empty Interrupt.
    cNvmeIntrCsrmDtdFifo            = BIT(19),        ///< CSRM DTD FIFO Good Status Interrupt.
    cNvmeIntrSubsystemAbptShn       = BIT(20),        ///< Nvme Subsystem Abrupt Shutdown Interrupt, only available for 1333 B0
    cNvmeIntrAdminCmdQueue          = BIT(21),        ///< CPU TCM FW_ACMD buffer Good Status Interrupt.
    cNvmeIntrIoCmdQueue             = BIT(22),        ///< CPU TCM FW_IO_CMD buffer Good Status Interrupt.
    cNvmeIntrQueueError             = BIT(23),        ///< Csrm Bad status FIFO error status pending.
    cNvmeIntrCregError              = BIT(24),        ///< Control Register Error Status Interrupt.
    cNvmeIntrCsramError             = BIT(25),        ///< CSRM Error Status Interrupt.
    cNvmeIntrDatmError              = BIT(26),        ///< Data Manager Error Status Interrupt.
    cNvmeIntrCmdfError              = BIT(27),        ///< Command Fetcher Error Status Interrupt.
    cNvmeIntrStsmError              = BIT(28),        ///< Status Manager Error Status Interrupt.
    cNvmeIntrQarbError              = BIT(29),        ///< Queue Arbiter Error Status Interrupt.
    cNvmeIntrPktmError              = BIT(30),        ///< PCIe Packet Manager Error Status Interrupt.
    cNvmeIntrHwllError              = BIT(31)        ///< Hardware Link List Builder Error Status Interrupt.
} NvmeCentralInterrupt_t;

///Central Control Module Reset Control
typedef enum
{
    NVME_CREG_RST       = BIT(0),         ///< Control Register Soft Reset.
    NVME_CSRM_RST       = BIT(1),         ///< Command SRAM Soft Reset.
    NVME_BSRM_RST       = BIT(2),         ///< Bitmap SRAM Soft Reset.
    RSVD3               = BIT(3),         ///< Reserved.
    NVME_DATM_RST       = BIT(4),         ///< Data Manager Soft Reset.
    NVME_CDMF_RST       = BIT(5),         ///< Command Fetcher Soft Reset.
    NVME_STSM_RST       = BIT(6),         ///< Status Manager Soft Reset.
    RSVD2               = BIT(7),         ///< Reserved.
    NVME_QARB_RST       = BIT(8),         ///< Queue Arbiter Soft Reset.
    NVME_PKTM_RST       = BIT(9),         ///< PCIe Packet Manager Soft Reset.
    NVME_PKTM1_RST      = BIT(10),        ///< PCIe Packet Manager 1 Soft Reset.
    RSVD1               = BIT(11),        ///< Reserved.
    NVME_MI_RST         = BIT(12),        ///< Message Interface Soft Reset.
    NVME_CENT_RST       = BIT(13),        ///< Central Control Soft Reset.
//    NVME_RSVD0          = 0xFFFF << 14,   /// Reserved.
    NVME_PCIECORE0_RST  = BIT(30),        ///< PCIe 0 Core Clock Domain Soft Reset.
    NVME_PCIECORE1_RST  = BIT(31),        ///< PCIe 1 Core Clock Domain Soft Reset.
} NvmeCentRstCtrl_t;

///Central Control Module Monitor Source Select Control
typedef enum
{
    cControlRegisterModule  = 0,    ///< 0h: Control Register module
    cCommandSRAM            = 1,    ///< 1h: Command SRAM
    cBitmapSRAM             = 2,    ///< 2h: Bitmap SRAM
    cQueueArbiterModule     = 3,    ///< 3h: Queue Arbiter module
    cCommandFetcher         = 4,    ///< 4h: Command fetcher
    cStatusManager          = 5,    ///< 5h: Status manager
    cPacketManager          = 6,    ///< 6h: Packet Manager
    cDataManager            = 7,    ///< 7h: Data manager
    cHardwareLinkedlist     = 8,    ///< 8h: Hardware linked list
    cFwSqCqEngine           = 9,    ///< 9h: FW SQ CQ Engine
    cInvalidCentMonSrcSel   = 10    ///< rsvd
}NvmeCentMonSourceSel_t;

/// @brief Monitor Source Byte Position
typedef enum
{
    cLwrMonByte     = 0,             ///< Lower Monitor Byte
    cUpperMonByte   = 1,             ///< Upper Monitor Byte
    cInvalidMonByte = 2              ///< Invalid Monitor Byte
} NvmeCentMonByte_t;

//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
 *  @brief Eanble dual port function.
 *
 *  @param[in]  enable  true : Enable dual port
 *                      false: Disable dual port
 *
 *  @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CentralControlEnableDualPort(bool enable);

//-----------------------------------------------------------------------------
/**
 *  @brief Eanble multi phyical function.
 *
 *  @param[in]  enable  true :  Enable PCIe phyical functions
 *                             Disable PCIe phyical functions
 *
 *  @return     none
**/
//-----------------------------------------------------------------------------
void HalNvme_CentralControlEnableMultiPf(bool enable);

//-----------------------------------------------------------------------------
/**
 *  @brief Reset all NVMe Central control modules.
 *
 *  @param[in]  None
 *
 *  @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CentralControlModuleResetAll(void);

//-----------------------------------------------------------------------------
/**
 *  @brief Reset the specified module of NVMe Central control module.
 *
 *  @param[in]  module  Specified module
 *
 *  @return             None
**/
//-----------------------------------------------------------------------------
void HalNvme_CentralControlModuleReset(NvmeCentRstCtrl_t module);

//-----------------------------------------------------------------------------
/**
 *  @brief Get Central Control Module Interrupt status information
 *
 *  @param[in]  None
 *
 *  @return     uint32_t  Central Control Module Interrupt status information, each bit of this value are defined by CentIntp_t.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CentralControlGetInterruptStatus(void);

//-----------------------------------------------------------------------------
/**
 *  @brief Get Central Control Module Interrupt mask
 *
 *  @param[in]  None
 *
 *  @return     uint32_t  NVMe Central Control Module Interrupt mask information, each bit of this value are defined by CentIntpEn_t.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CentralControlGetInterruptMask(void);

//-----------------------------------------------------------------------------
/**
 *  @brief Configure the specified Interrupt of NVMe Central Control modules
 *
 *  @param[in]  intrId  The specified interrupt, this value are defined by NvmeCentralInterrupt_t.
 *  @param[in]  enable  true :enable for clear NVMe IP interrupt mask to inform SOC interrupt
 *                      false:disable
 *
 *  @return     None
**/
//-----------------------------------------------------------------------------
void  HalNvme_CentralControlConfigureInterrupt(NvmeCentralInterrupt_t intrId, bool enable);

//-----------------------------------------------------------------------------
/**
 *  @brief Clear all Interrupt of NVMe Central Control modules
 *
 *  @param[in]  None
 *
 *  @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CentralControlClearAllInterrupt(void);

//-----------------------------------------------------------------------------
/**
 *  @brief Clear specified Interrupt of NVMe Central Control modules
 *
 *  @param[in]  intrId    The specified interrupt, this value are defined by NvmeCentralInterrupt_t.
 *
 *  @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CentralControlClearInterrupt(NvmeCentralInterrupt_t intrId);

//-----------------------------------------------------------------------------
/**
 *  @brief NVMe host interrupt select
 *
 *  @param[in]  intrSrc    Control information, this value includes:
 *                         0h: Control configuration enable clear interrupt vector
 *                         1h: Control configuration enable set interrupt vector
 *                         2h: Control Configuration shutdown notification interrupt vector
 *                         3h: Subsystem reset interrupt vector
 *                         4h: Submission queue door bell interrupt vector
 *                         5h: Boot Partition Read Select set interrupt vector
 *                         Others: Reserved
 *
 *  @return     Error_t cEcInvalidParameter: intrSrc value is valid, only 0h-5h is valid
 *                         cEcNoError: Nvme host interrupt select success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CentralControlNvmeHostInterruptSelect(NvmeCentralHostInterruptSel_t intrSrc);

//-----------------------------------------------------------------------------
/**
 *  @brief Copy all the NVMe host interrupt information data to local memory buffer
 *         The total size of the data is 9DWs from DATA0 to DATA8
 *
 *  @param[in]  pBuffer     Local memory buffer pointer, the buffer is provide by the caller
 *                          Caller should make sure the buffer size not less than the total data size
 *
 *  @param[in]  pInfoSize   in unit of Dword
 *
 *  @return     Error_t  cEcError: pBuffer is NULL, copy Nvme Interrupt Info Data failed
 *                          cEcNoError: Copy Nvme Interrupt Info Data success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CentralControlCopyNvmeInterruptInfoData(uint32_t *pBuffer, uint32_t pInfoSize);

//-----------------------------------------------------------------------------
/**
 *  @brief Save the specified interrupt infomation
 *
 *  @param[in]  intInfoSel  interrupt info select
 *              pInfoData   pointer to the buffer to save the info(caller must make sure the buffer size is not less than 9 DWs)
 *
 *  @param[in]  pInfoSize   in unit of Dword
 *
 *  @return     Error_t  cEcError             pInfoData is NULL, save interrupt info failed
 *                          cEcInvalidParameter  intInfoSel value is valid, only 0h-5h is valid
 *                          cEcNoError           Save interrupt info success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CentralControlSaveIntInfo(NvmeCentralHostInterruptSel_t intInfoSel, uint32_t *pInfoData, uint32_t pInfoSize);

//-----------------------------------------------------------------------------
/**
 *  @brief Clear the specified function CC enable
 *
 *  @param[in]  funId (0-33)
 *
 *  @return     Error_t     cEcOutOfRange: function id out of range
 *                          cEcNoError: configure is success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CentralControlClearCcEnable(uint32_t funId);

//-----------------------------------------------------------------------------
/**
 *  @brief Soft reset for Firmware CQ SQ engine.
 *
 *  @param[in]  enable  true: reset; false: not reset
 *
 *  @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CentralControlResetFwscqe(bool enable);

//-----------------------------------------------------------------------------
/**
 *  @brief configure Consistent Completion Latency function.
 *
 *  @param[in]  enable : true ; false: disable
 *
 *  @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CentralControlEnableConsistentCmpl(bool enable);

//-----------------------------------------------------------------------------
/**
 *  @brief get Consistent Completion Latency function.
 *
 *  @param[in]  None
 *
 *  @return     enable : true ; false: disable
**/
//-----------------------------------------------------------------------------
bool HalNvme_CentralControlIsConsistentCmplEnabled(void);
#ifdef __cplusplus
}
#endif

