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
* @file HalCpuIfR8.c
*
* The CPU Interface module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalPcieLink.h"
#include "HalNvmeController.h"
#include "HalNvmeMi.h"
#include "HalBds.h"
#include "HalEcu.h"
#include "HalNfid.h"
#include "HalDsm.h"
#include "HalDram.h"
#include "HalNvmeFwia.h"
#include "HalIpcc.h"
#include "HalEfuse.h"
#include "HalI2c.h"
#include "HalXor.h"
#include "HalSflash.h"
#include "HalAxiMonitor.h"
#include "HalMcod.h"
#include "HalNvmePktm.h"
#include "HalNvmeDatm.h"
#include "HalClock.h"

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
    @brief Enable Pcie Port Configuration Request Retry Status(CRS)

    @param[in]  enable     enable/disable pcie port CRS
                           true: Enable Configuration Request Retry Status
                           false: Disable Configuration Request Retry Status

    @param[in]  portId     Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalPcie_LinkEnablePciePortCrs(bool enable, PciePort_t portId)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Enable Multiple physical function Configuration Request Retry Status(CRS)

    @param[in]  pfBitmap  Enable/Disable Multipf Configuration Request Retry Status bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalPcie_LinkEnableMultiPfCrs(uint64_t pfBitmap)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Enable virtual function Configuration Request Retry Status(CRS)

    @param[in]  vfBitmap  Enable/Disable virtual function Configuration Request Retry Status bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalPcie_LinkEnableVfCrs(uint32_t vfBitmap)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Set Nvme shutdown type, only available for 1333 B0

    @param[in]  funId             Function Id
    @param[in]  shutdownType      The shutdown type values are defined as:
                                  cNvmeCstsShController: Nvme controller shutdown
                                  cNvmeCstsShSubsystem: Nvme subsystem shutdown
                                  cNvmeCstsShTypeInvalid: Invalid shutdown type value

    @return     Error_t           cEcUnsupported:This API not supported
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNvme_ControllerSetShutdownType(uint32_t funId, NvmeCstsShType_t shutdownType)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the Nvme shutdown type, only available for 1333 B0

    @param[in]  funId              Function Id

    @return     NvmeCstsShType_t   cNvmeCstsShTypeInvalid: This API not supported
**/
//-----------------------------------------------------------------------------
ATTR_WEAK NvmeCstsShType_t HalNvme_ControllerGetShutdownType(uint32_t funId)
{
    return cNvmeCstsShTypeInvalid;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Nvme subsystem shutdown control value, only available for 1333 B0

    @param[in]  funId              Function Id

    @return     uint32_t           0xFFFFFFFF: This API not supported
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalNvme_ControllerGetNssc(uint32_t funId)
{
    return U32_MAX;
}

//-----------------------------------------------------------------------------
/**
    @brief  Configure Controller Ready Independent of Media Timeout and Controller Ready Independent of Media Timeout.  \n
            If you want to enable Controller Ready With Media Support or Controller Ready Independent of Media Support, \n
            please call this function after call 'HalNvme_ControllerConfigureCap'. This API is noly available for B0.

    @param[in]  fid              Function id
    @param[in]  crwmt            Controller Ready Independent of Media Timeout, the unit is 500ms
    @param[in]  crimt            Controller Ready Independent of Media Timeout, the unit is 500ms

    @return     Error_t          cEcUnsupported: This API not supported
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNvme_ControllerReadyTimeoutCfg(uint32_t funId, uint32_t crwmt, uint32_t crimt)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether the inbound prot1 receive message, only available for 1333 Ax.

    @param[in]  None

    @return     bool   TRUE:  IB1 receive a message
                       FALSE: IB1 do not receive a message
**/
//-----------------------------------------------------------------------------
ATTR_WEAK bool HalNvmeMi_IsIbP1ReceiveMsg(void)
{
    return FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether the Inbound Error Fifo is full, only available for 1333 B0.

    @param[in]  None

    @return     bool   TRUE:  Inbound error fifo is full
                       FALSE: Inbound error fifo is not full
**/
//-----------------------------------------------------------------------------
ATTR_WEAK bool HalNvmeMi_IsIbErrorFifoFull(void)
{
    return FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Get PCIe VDM configuration status, only available for 1333 B0.

    @param[in]  none

    @return     uint32_t  configuration status:
                          bit0: Set IB_SEL_HDR_34DW mode;     ///< 0x0:Lower 64bit; 0x1:Upper 64bit;
                          bit1: Set WRONG_ADDR_RPT_EN enable; ///< 0x0:Disable; 0x1:Enable;
                          bit2: Set OB_SEL_HDR_34DW mode;     ///< 0x0:Lower 64bit; 0x1:Upper 64bit;
                          bit3: Set IB_SEL_ENDIAN mode;       ///< 0x0:Little Endian; 0x1:Big Endian;
                          bit4: Set OB_SEL_ENDIAN mode;       ///< 0x0:Little Endian; 0x1:Big Endian;
                          bit5: Set IGNORE_NON_MSG enable;    ///< 0x0:Disable; 0x1:Enable Ignore Non Message;
                          bit6: Set EN_R3_ERR_CHK enable;     ///< 0x0:Disable R3 ERR CHK; 0x1:Enable R3 ERR CHK;
                          bit7: Set IB_ERR_ACCESS enable;     ///< 0x0:Disable ERR Access; 0x1:Enable ERR Access;
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalNvmeMi_GetVdmConfiguration(void)
{
    return 0x0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set PCIe VDM Bit Mode, only available for 1333 B0.

    @param[in]  queueType    Message queue type
    @param[in]  bitMode      Use Upper64bit or Lower64bit for 34DW.

    @return    Error_t       cEcNoError:Set configuration success.
                             cEcInvalidParameter:Invalid input parameters
**/
//-----------------------------------------------------------------------------
// ATTR_WEAK Error_t HalNvmeMi_SetVdmBitMode(NvmeMiQueueType_t queueType, NvmeMiBitMode_t bitMode)
// {
//     return cEcUnsupported;
// }

//-----------------------------------------------------------------------------
/**
    @brief Set PCIe VDM Endian mode, only available for 1333 B0.

    @param[in]  queueType    Message queue type
    @param[in]  bitMode      Set IB/OB BigEndian or Little Endian

    @return    Error_t       cEcNoError:Set configuration success.
                             cEcInvalidParameter:Invalid input parameters
**/
//-----------------------------------------------------------------------------
// ATTR_WEAK Error_t HalNvmeMi_SetVdmEndianMode(NvmeMiQueueType_t queueType, NvmeMiEndianMode_t endianMode)
// {
//     return cEcUnsupported;
// }

//-----------------------------------------------------------------------------
/**
    @brief Set PCIe VDM error status, only available for 1333 B0.

    @param[in]  cfgItemSel    Select configuration items
    @param[in]  enable        Enable/Disable error status.

    @return    Error_t        cEcNoError:Set configuration success.
                              cEcInvalidParameter:Invalid input parameters
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNvmeMi_SetVdmErrorStatus(PcieVdmConfigurationItem_t cfgItemSel, bool enable)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Get inbound firmware tail pointer, only available for 1333 B0.

    @param[in]

    @return    uint16_t       inbound firmware tail pointer value
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint16_t HalNvmeMi_GetFwTailPointer(void)
{
    return 0x0;
}

//-----------------------------------------------------------------------------
/**
    @brief Get inbound error fifo message count, only available for 1333 B0.

    @param[in]

    @return    uint32_t    Inbound Error Fifo message count
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalNvmeMi_GetIbErrorMsgCount(void)
{
    return 0x0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Nvme Bitmap Sram W1S/W1C through Fwia, only available for 1333 B0

    @param[in] cmdIndex     Hardware Io Command Index
    @param[in] pQueueInfo   SQ information
    @param[in] bsrmType     Fwia access nvme bitmap type

    @return    Error code   cEcNoError: No Error
                            cEcInvalidParameter: Null pointer or bsrmType value not valid
                            cEcOutOfResources: No valid entry
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNvme_SetBsrmByFwia(uint16_t cmdIndex, HalFwQueueMgr_t *pQueueInfo, NvmeFwiaBsrmEntryFormat_t bsrmType)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear Nvme Bitmap Sram W1S/W1C through Fwia, only available for 1333 B0

    @param[in] cmdIndex     Hardware Io Command Index
    @param[in] pQueueInfo   SQ information
    @param[in] bsrmType     Fwia access nvme bitmap type

    @return    Error code   cEcNoError: No Error
                            cEcInvalidParameter: Null pointer or bsrmType value not valid
                            cEcOutOfResources: No valid entry
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNvme_ClrBsrmByFwia(uint16_t cmdIndex, HalFwQueueMgr_t *pQueueInfo, NvmeFwiaBsrmEntryFormat_t bsrmType)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Peek Control Primitive Command from Interleaving Message.

    @param[in]  pIbQueueMgr     Inbound Queue manager.
    @param[in]  hwTailPtr       Control Primitive Command tail pointer
    @param[out] pRecvMsg        output informations: buffer address and length(bytes)

    @return     Error_t         cEcNoError: Success to peek the Control Primitive Command
                                MI_INVAILD_PARAM: if 'pIbQueueMgr' is NULL(UT check) or
                                                  if 'pRecvMsg' is NULL
**/
//-----------------------------------------------------------------------------;
ATTR_WEAK Error_t HalNvmeMi_PeekCtrlPrimCmd(MiQueueMgr_t* pIbQueueMgr, uint16_t hwTailPtr, BusXferMsg_t* pRecvMsg)
{
    return cEcUnsupported;
}
//-----------------------------------------------------------------------------
/**
    @brief Check whether MSIx tables and PBA tables and iATU address mismatch the doorbell stride of NVMe CAP

    @param[in]  portId      Pcie Port index

    @return     Error_t     cEcNoError : MSIx tables and PBA tables and iATU address match the doorbell stride of NVMe CAP
                            cEcInvalidParameter : MSIx tables and PBA tables and iATU address mismatch the doorbell stride of NVMe CAP
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalPcie_CheckDbStrideConsistent(PciePort_t portId)
{
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie width configuration
           This function only used for Vail B0 Fpga bring up.

    @param[in]  none
    @return     none
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalPcie_SetLinkWidthForFpga(void)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Enable SRAM ECC Interrupt.

    @param[in]  corErrorInterrupt   Enable correctable error interrupt.
    @param[in]  uncErrorInterrupt   Enable uncorrectable error interrupt.

    @return     None
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalDram_EnableSramEccInterrupt(bool corErrorInterrupt, bool uncErrorInterrupt)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Get Sram Ecc Error Information.

    @param[in]  none

    @return     The value of sram ecc error info

                bit[0] SRAM ECC 1bit error status wdataram
                bit[1] SRAM ECC 2bit error status wdataram
                bit[2] SRAM ECC 1bit error status rrbram0
                bit[3] SRAM ECC 2bit error status rrbram0
                bit[4] SRAM ECC 1bit error status rrbram1
                bit[5] SRAM ECC 2bit error status rrbram1
                bit[6] SRAM ECC 1bit error status rrbram2
                bit[7] SRAM ECC 2bit error status rrbram2
                bit[8] SRAM ECC 1bit error status rrbram3
                bit[9] SRAM ECC 2bit error status rrbram3
                bit[10] SRAM ECC 1bit error status rrbram4
                bit[11] SRAM ECC 2bit error status rrbram4
                bit[12] SRAM ECC 1bit error status rrbram5
                bit[13] SRAM ECC 2bit error status rrbram5
                bit[31:14] RSVD
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalDram_GetSramEccErrorInfo(void)
{
    return 0x0;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Clear Sram Ecc Error Info.

    @param[in]  ErrBitMask   Bits need clear in sram ecc error info.

    @return     None
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalDram_ClearSramEccErrorInfo(uint32_t ErrBitMask)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Get Sram Ecc Error Address.

    @param[in]  @param[in]  sramEccErrorType   sram ecc error type.

    @return     The value of sram ecc error address.
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalDram_GetSramEccErrorAddress(SramEccErrorType_t sramEccErrorType)
{
    return 0x0;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Inject Sram Ecc Error.

    @param[in]  injectUnc   false: inject 1-bit ecc error
                            true: inject 2-bit ecc error

    @return     None
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalDram_InjectSramEccError(bool injectUnc)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Config Pcie Reference Clock Glitch Filter

    @param[in]  portId      Pcie port index
    @param[in]  filterId    filter ID

    @return     cEcNoError:config success
                cEcInvalidParameter:portId or filterId invalid
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalClock_ConfigPcieRefClockGlitchFilter(PciePort_t portId, PcieGlitchFilter_t filterId)
{
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for Ax, Firmware can access (read or write) the BDS SRAM when there ​
    is no ongoing traffic.this API isused to EnDisable Mem Access

    @param[in]  enDisableMemAccess              Enable the memory access
                                                Ture: Enable the memory access
                                                False: Disable the memory access
    @return None
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalBds_EnDisableMemAccess(bool enDisableMemAccess)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Only for Ax, This API is used to get the memory access data
    @param[in]  pBuffer                       Buffer addr for BDS memories
    @return error code                        cEcUnsupported
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalBds_GetMemAccessData(BdsCpuAccessIoData_t *pBuffer)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for Ax, This API is used to initiate the memory access
    @param[in]  dir                             CPU access write and read control for BDS memories.​
                                                0h: CPU read BDS memory.​
                                                1h: CPU write BDS memory.
    @param[in]  enDisableAddrAutoInc            Access address automatically increment for BDS memories.
                                                Ture: Address increment by 1 after each access.​
                                                False: Address stays the same after each access.​
    @param[in]  accessId                        CPU access ID for BDS memories.​
                                                0h: BDS memorie 0.​
                                                1h: BDS memorie 1.​
                                                2h: BDS memorie 2.​
                                                ......
                                                7h: BDS memorie 7.​

    @param[in]  dataSel                         CPU access data select for BDS memories data.​
                                                0h: BDS buffer[136:000].​
                                                1h: BDS buffer[273:137].​
                                                2h: BDS buffer[410:274].​
                                                3h: BDS buffer[547:411].

    @param[in]  startAddr                       cpu access address for BDS memories

    @return     None
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalBds_InitMemAccess(uint32_t dir, bool enDisableAddrAutoInc, uint32_t accessId, uint32_t dataSel, uint32_t startAddr)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Only for Ax, When the read error, ECU fast retry mainly using to correct the error
AU, so before the fast retry start to work, there should be some configure for
fast retry on good codeword (an Optional feature), when FW use it, should enable
fast retry on good codeword and good codeword threshold.

    @param[in] goodCwThr                The threshold for enforce fast retry on good codeword
    @return None
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalEcu_SetFastRetryOnGoodCwThr(uint32_t goodCwThr)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Only for Ax, Set Burst Limit transfer include transfer size of one transfer round and enable or disable Phase Target Chain
    to chain all the transfer round for per channel. Once the hardware starts the data transfer, it is not able to pause
    the transfer.To support the Exceptional Event that occurs during the data transfer, such as Data-In Suspend Exceptional Event,
    firmware can set the transfer size less than the total transfer size. The transfer size of current transfer round is the
    Burst Length.For example, the total transfer size is 2000 bytes and the Burst Length is 1024 bytes. The hardware first transfers
    1024 bytes and then transfers the remaining 976 bytes. The hardware repeats all the Tasks that are under this Phase are executed
    in each transfer round.However, most of the control fields of this Phase are still executed only once at the first or last transfer
    round.For example, the Row Address Control field is executed before starting the first transfer round and the Phase Jump field is
    executed after last transfer round is completed. The firmware can ask the hardware to chain all the transfer round using Phase Target Chain.
    If the chain is enabled, only the Exceptional Event can break the chain.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  enDisable         Enable or disable the Phase Target Chain.
                                  TRUE:enable
                                  FALSE: disable
    @param[in]  len               Burst limit length in bytes. Recommended to be a mutiple of 4.
                                  In the current implementation, the Burst Length can only be 2KB or 4KB.
                                  The valid value of len is from 0 to (2^12 - 1).

    @return     Error Code        cEcUnsupported
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNfid_SetBurstLimitTransfer(uint32_t channel, bool enDisable, uint32_t len)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Enable or disable IPR jobs priority (default 0) on B0

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable IPR jobs priority
                                 FALSE: Disable IPR jobs priority

    @return     Error Code       cEcUnsupported: This API is Unsupported
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNfid_EnDisableIprJobPriority(uint32_t channel, bool enDisable)
{
    return cEcUnsupported;
}
//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Set NFID Inquiry limit and Inquiry interval time for a High Priority Program Job or
    a Program Job that is requested out-of-order as part of Erase Suspend for B0

    @param[in] channel           Channel index from 0-15.
    @param[in] inqLimit          Inquiry limit from 0 -511.
    @param[in] inqIntvalTime     Inquiry interval value from 0 -511.(Unit is NFID_CLK_PERIOD)

    @return     Error Code       cEcUnsupported:This API not supported

**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNfid_SetInquiryLimitAndIntervalTime(uint32_t channel,uint32_t inqLimit, uint32_t inqIntvalTime)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Set the time to wait for a new IPR after one is finished for the IPR Exceptional Event in units of 100ns on B0

    @param[in] channel           Channel index from 0-15.
    @param[in] waitTime          wait Time(units of 100ns)

    @return     Error Code       cEcUnsupported: This API is Unsupported
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNfid_SetIprExceptionWaitTime(uint32_t channel, NfidIprExceptionWaitTime_t waitTime)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Select Arbitration option Erase rule under exception event

    @param[in] channel           Channel index from 0-15.
    @param[in] arbOpt            Arbitration Option
                                  cNfidLjsSearchNextJobsWithSameEeBeforeOrAfterEraseJobs:LJS will schedule next Jobs with matching EE criterion, which came before or after erase jobs
                                  cNfidLjsSearchNextJobsWithSameEeOnlyBeforeEraseJobs:LJS will schedule next Jobs with matching EE criterion, which came only before erase jobs (default)

    @return     Error Code       cEcUnsupported: This API is Unsupported
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNfid_SetLjsArbOptForEraseRuleUnderExceEvent(uint32_t channel, NfidLjsArbOptForEraseRule_t arbOpt)
{
    return cEcUnsupported;
}
//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Enable or disable LJS Inquiry BDS slot for Second CW when Xfer count >=2 AU on B0 (only applicable when Xfer count are more than 1,
    for 1 CW case it is always set to 0 internally)

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: enable LJS Inquiry BDS slot for Second CW
                                 FALSE: disable LJS Inquiry BDS slot for Second CW

    @return     Error Code       cEcUnsupported:This API not supported
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNfid_EnDisableLjsInquiryBdsSlotForSecondCw(uint32_t channel, bool enDisable)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief For 1333B0 only, FCT will have the option to select one of the two values(NFID_ECE_OP_MWT_PSUS and NFID_ECE_OP_MWT_PSUS_1) for the parameter tRSPSPD based on program suspend threshold.
    This API is used to another tRSPSPD value and  program suspend threshold for program suspend state on B0.
    FCT will Select NFID_ECE_OP_MWT_PSUS[13:0] which is set in API HalNfid_SetSuspendMinWaitTime when (suspend count < NFID_ECE_OP_MWT_SEL_PSUS_THR[5:0])
    FCT will Select NFID_ECE_OP_MWT_PSUS_1[13:0] which is set in current API when (suspend count >= NFID_ECE_OP_MWT_SEL_PSUS_THR[5:0])

    @param[in] channel           Channel index from 0-15.
    @param[in] psCntThr          Program suspend threshold.Bits[6:0]
    @param[in] minPsTime1        Minimum Wait Time 1 after Program Resume before the next suspend.Bits[14:0],Unit is 100ns.

    @return     Error Code
                                 cEcUnsupported: Unsupported
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNfid_SetProgSuspendMinWaitTime1(uint32_t channel, uint32_t psCntThr, uint32_t minPsTime1)
{
    return cEcUnsupported;
}

//----------------------------------------------------------------------------------
/**
    @brief FCT_RAID_SWAP_CNT reset for 1333B0

    @param[in]                          none

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_WEAK void HalFct_RaidSwapCntReset(void)
{
}

//----------------------------------------------------------------------------------
/**
    @brief Get FCT_RAID_SWAP_CNT Value for 1333B0

    @param[in]  None

    @return     uint32_t              FCT_RAID_SWAP_CNT Value
**/
//----------------------------------------------------------------------------------
ATTR_WEAK uint32_t HalFct_GetRaidSwapCnt(void)
{
    return 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure CII module to intercept a Pcie register that accessed by host, only available for 1333 B0

    @param[in]  ciiAddrMatchId             CII address match ID(0~7 valid, others are invalid)
    @param[in]  ciiRegAddrMatchCtrlInfo    CII match Pcie register address

    @return     Error_t                    cEcNoError : Pcie Register intercept sucess
                                           cEcInvalidParameter : ciiAddrMatchId value is invalid
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalPcie_LinkCfgInterceptReg(uint32_t ciiAddrMatchId, PcieCiiAddrMatchCtrlInfo_t ciiRegAddrMatchCtrlInfo)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie Tlp header info when CII module intercepted a register, only available for 1333 B0

    @param[in]  ciiHdrId     CII header ID

    @return     uint32_t     CII Pcie header info
                             0xFFFFFFFF : ciiHdrId is invalid
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalPcie_LinkCiiGetTlpHeaderInfo(PcieCiiHeaderId_t ciiHdrId)
{
    return 0x0;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie Tlp payload info when CII module intercepted a register, only available for 1333 B0

    @param[in]  none

    @return     uint32_t     CII Pcie Tlp payload info
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalPcie_LinkCiiGetTlpPayload(void)
{
    return 0x0;
}

//-----------------------------------------------------------------------------
/**
    @brief Override TLP data or cmpletion status when CII module intercepted a register, only available for 1333 B0

    @param[in]  ciiAddrMatchId     CII address match ID(0~7 valid, others are invalid)
    @param[in]  overrideData       Data to override
    @param[in]  cmplStatus         CPL status to override.

    @return     Error_t            cEcNoError: CII override success
                                   cInvalidParameter:ciiAddrMatchId or cmplStatus value is invalid
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalPcie_LinkCiiOverride(uint32_t overrideData, PcieCmplStatus_t cmplStatus)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable Function Level Reset Virtual Function Active sel

    @param[in]  enable      true:enable; false:disable

    @return     null
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalPcie_LinkEnableFlrVfActiveSel(bool enable)
{
}

//-----------------------------------------------------------------------------
/**
    @brief set sbe threshold value.
    @param[in]  threshod : sbe interrupt will be triggered when sbe happened.
    @return     Error_t    cEcNoError for success,cEcOutOfRange for failure.
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalIpcc_SetSbeIntrThreshold(uint16_t threshod)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief set dbe(double bit error) ECC enable/disable,only used for B0.
    @param[in]  state
                      1:the memories dbe ECC is enable during memory read
                      0:the memories dbe ECC is ignored during memory read
    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalIpcc_EnableDbeEcc(bool state)
{
}

//-----------------------------------------------------------------------------
/**
    @brief set inject sbe/dbe error to be enable/disable.
    @param[in]  errorType       ecc error type
    @param[in]  sramDoutType    sram_dout type
    @param[in]  enable          true:enable inject error;fasle:disable inject error
    @return     Error_t
                                   cEcNoError:success
                                cEcOutOfRange:failure
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalIpcc_EnableInjectEccError(IpccEccErrorType_t errorType,IpccEccSramdout_t sramDoutType,bool enable)
{
    return cEcOutOfRange;
}

//-----------------------------------------------------------------------------
/**
    @brief get sbe/dbe error information.
    @param[in]  errorType:   ecc sbe/dbe type
    @param[in]  errorInfo:   to be stored ecc sbe/dbe error information
    @return     Error_t   cEcNoError for success,cEcOutOfRange for failure.
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalIpcc_GetEccInformation(IpccEccErrorType_t errorType,IpccEccErrorInfo_t * errorInfo)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief clear sbe/deb error information.
    @param[in]  errorType    ecc error type
    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalIpcc_ClrEccInformation(IpccEccErrorType_t errorType)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Get the smbus slave addr

    @param[in]  smbusAddrType               smbus slave address Type
                                            cDefaultSlaveAddr:Default Slave Address
                                            cPersistentSlaveAddr:Persistent Slave Address
    @param[in]  smBusAddrSel                smbus slave address select
                                            cSmbusAddr1:Slave Address 1
                                            cSmbusAddr2:Slave Address 2
                                            cSmbusAddr3:Slave Address 3
                                            cSmbusAddr4:Slave Address 4

    @return     uint32_t                    U32_MAX:Read back operation timeout.
                                            others:slave address:BIT[16] means this address is valid or not
                                                                 BIT[6:0] is the slave address.
**/
//----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalEfuse_GetSmbusSlaveAddr(EfuseSmbusType_t smbusAddrType, EfuseSmbusAddrSel_t smBusAddrSel)
{
    return 0;
}

//-----------------------------------------------------------------------------
/**
    @brief XOR get ecc error count for specific ecc error type and channel.

    @param[in]  errorType       ecc error type.
    @param[in]  chType          channel type

    @return     XorChannelEccErrorCount_t    the ecc error count
**/
//-----------------------------------------------------------------------------
ATTR_WEAK XorChannelEccErrorCount_t HalXor_GetSbeDbeCount(XorEccErrorType_t errorType,XorChannelType_t chType)
{
    XorChannelEccErrorCount_t count;

    count.all = 0;
    return count;
}

//-----------------------------------------------------------------------------
/**
    @brief XOR clear ecc error count for all ecc error type and channel.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalXor_ClrSbeDbeCount(void)
{
}

//-----------------------------------------------------------------------------
/**
    @brief XOR enable/disable ecc error for specific ecc error type and channel.

    @param[in]  errorType   ecc error type.
    @param[in]  chType      channel type
    @param[in]  state       FALSE:disable TRUE:enable

    @return     Error_t     cEcNoError for success,cEcOutOfRange for failure.
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalXor_SetSbeDbeEccEnable(XorEccErrorType_t errorType,XorChannelType_t chType,bool state)
{
    return cEcUnsupported;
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
ATTR_WEAK Error_t HalPcie_IrqSetPerstDebounceThreshold(PciePort_t portId, uint32_t perstLowDbThrInNs, uint32_t perstHighDbThrInNs)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**

    @brief set sbe(single bit error) and dbe(double bit error) enable/disable for SPI FIFO.

    @param[in]  enable
                      FALSE:set the fifo ECC disable
                      TRUE:set the fifo ECC enable

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalSflash_EnableFifoEcc(bool enable)
{
}

//-----------------------------------------------------------------------------
/**
    @brief get ECC enable/disable status.

    @param[in]  void

    @return     bool
                      FALSE:the fifo ECC disable
                      TRUE: the fifo ECC enable
**/
//-----------------------------------------------------------------------------
ATTR_WEAK bool HalSflash_GetFifoEccEnable(void)
{
    return FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief get ecc error type that happened for SPI.

    @param[in]  void

    @return     SpiFifoEccErrorType_t
                        cSpiEccFifoSingleBitError          ///< ecc single bit error.
                        cSpiEccFifoDoubleBitError          ///< ecc double bit error.
                        cNumberOfSpiFifoEccErrorType       ///< number of spi ecc error type.
**/
//-----------------------------------------------------------------------------
ATTR_WEAK SpiFifoEccErrorType_t HalSflash_GetFifoEccErrorType(void)
{
    return cNumberOfSpiFifoEccErrorType;
}
//-----------------------------------------------------------------------------
/**
    @brief enable/disable interrupt for specific type.

    @param[in]  intrType    interrupt type
    @param[in]  enable      FALSE:disable interrupt;
                            TRUE:enable interrupt;

    @return     Error_t     cEcNoError for success
                            cEcInvalidParameter for failure.
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalSflash_EnableIntr(SpiIntrType_t intrType, bool enable)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief get interrupt status for spi.

    @param[in]  void

    @return    uint32_t     FALSE:not happened error
                            TRUE:happened error for each not reserved bit
                            BIT[0]           W_FIFO_INT
                            BIT[1]           W_FIFO_DOUBLE_BIT_ERROR_INT
                            BIT[2]           W_FIFO_SINGLE_BIT_ERROR_INT
                            BIT[31:3]        reserved
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalSflash_GetIntrStatus(void)
{
    return 0;
}

//-----------------------------------------------------------------------------
/**
    @brief clear interrupt status for specific type.

    @param[in]  intrType    interrupt type

    @return     Error_t     cEcNoError for success
                            cEcInvalidParameter for failure.
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalSflash_ClrIntrStatus(SpiIntrType_t intrType)
{
    return cEcInvalidParameter;
}

//-----------------------------------------------------------------------------
/**
    @brief get sbe/dbe error information.

    @param[in]  errorType:   ecc sbe/dbe type
    @param[in]  errorInfo:   to be stored ecc sbe/dbe error information

    @return     Error_t   cEcNoError for success
                          cEcInvalidParameter for failure.
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalSflash_GetFifoEccInformation(SpiFifoEccErrorType_t errorType,SpiFifoEccErrorInfo_t * errorInfo)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief inject sbe(single bit error) and dbe(double bit error) state.

    @param[in]  errorType    ecc error type
    @param[in]  enable       FALSE:disable inject error for errorType;
                             TRUE:enable inject error for errorType;

    @return     Error_t      cEcNoError for success
                             cEcInvalidParameter for failure.
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalSflash_InjectFifoEccError(SpiFifoEccErrorType_t errorType, bool enable)
{
    return cEcUnsupported;
}

/**
 *   @brief Enable Mode Register Read out, and dump reg data, for debug purpose
 *
 *   @param[in]  addr      The mode register address to read out
 *   @param[in]  type      The DRAM type
 *   @param[in]  mr_rank   The mode register rank
 */
ATTR_WEAK Error_t HalDram_ModeRegReadOut(uint32_t addr, DramType_t type, uint32_t mr_rank, Printf_t print)
{
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Outbound Read Response control

    @param[in]  ctrl    Outbound Read Response Control

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalAxiMonitor_OutBoundReadResponseCtrl(AxiMonOutBoundReadResponseCtrl_t ctrl, bool enable)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Get outbound read/write counter for nvme/pcie axi

    @param[in]  portId      pcie portId
    @param[in]  cntType     type of monitor axi read/write

    @return     uint8_t outbound nvme/pcie axi read/write counter
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint8_t HalAxiMonitor_GetOutBoundCounter(PciePort_t portId, AxiMonitorRdWrCount_t cntType)
{
    return 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Get inbound Pcie read/write counter,not support nvme read/write counter.

    @param[in]  cntType     type of monitor axi read/write

    @return     uint8_t inbound Pcie write counter
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint8_t HalAxiMonitor_GetInBoundCounter(AxiMonitorRdWrCount_t cntType)
{
    return 0;
}

//-----------------------------------------------------------------------------
/**
    @brief  get Cpu/Core for MCOD queue
            restriction:
            •Queue0: R8 Cluster0 CPU0, R8 Cluster1 CPU0 and MC0
            •Queue1: R8 Cluster0 CPU1, R8 Cluster1 CPU1 and MC1
            •Queue2: R8 Cluster0 CPU2, R8 Cluster1 CPU2 and MC0
            •Queue3: R8 Cluster0 CPU3, R8 Cluster1 CPU3 and MC1.
            never assign MC cores to more than one queues

    @param[in]  queueId             queue Id(0-3)
    @param[out]  clusterId          0:R8Cluster0, 1:R8Cluster1, 2:M7  the core ID Auto match to queue ID, call HalCpu_GetClusterId() to get current CPU ID
    @param[out]  coreId             R8: 0~3, M7: 0/1, call HalCpu_GetCoreId() to get core ID

    @return     Error Code          cEcNoError: No Error
                                    cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalMcod_GetCoreIdByQueueId(McodQueueId_t queueId,ClusterId_t *clusterId, CoreId_t *coreId)
{
    return cEcInvalidParameter;
}
//-----------------------------------------------------------------------------
/**
    @brief set ECC enable/disable the ECC of each entry during table searches.
    @param[in]  state
                      1:the ECC of each entry is enable during table searches
                      0:the ECC of each entry is disable during table searches
    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalMcod_EnableEcc(bool enable)
{
}

//-----------------------------------------------------------------------------
/**
    @brief set sbe(single bit error) threshold value.
    @param[in]  threshod : sbe interrupt will be triggered when sbe happened times over it.
    @return     Error_t
                                 cEcNoError:success
                        cEcInvalidParameter:failure
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalMcod_SetSbeIntrThreshold(uint16_t threshod)
{
    return cEcInvalidParameter;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable the specific interrupt type of the Mcod
    @param[in]  intrType  Interrupt type to be enable.
    @param[in]  clusterId clusterID.
    @param[in]  coreId    coreID.
    @param[in]  state     0:disable 1:enable
    @return     Error_t
                                 cEcNoError:success
                        cEcInvalidParameter:failure
**/
//----------------------------------------------------------------------------
ATTR_WEAK Error_t HalMcod_EnableInterrupt(McodInterruptType_t intrType,ClusterId_t clusterId,CoreId_t coreId,bool state)
{
    return cEcInvalidParameter;
}

//-----------------------------------------------------------------------------
/**
    @brief  Get MCOD interrupt status.

    @param[in]  clusterId:clusterID.
    @param[in]  coreId:   coreID.

    @return     McodIntrStatusBitmap_t   the value of interrupt status for current core.
                McodIntrStatusBitmap_t[3:0],setting 1 means that event hanppend,0 means that event not happened.
                McodIntrStatusBitmap_t[32:4] reserved.
**/
//-----------------------------------------------------------------------------
ATTR_WEAK McodIntrStatusBitmap_t HalMcod_GetInterruptStatus(ClusterId_t clusterId,CoreId_t coreId)
{
    McodIntrStatusBitmap_t intrBitmap;
    intrBitmap.all = 0;
   return intrBitmap;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear specific MCOD interrupt.
    @param[in]  intrType: Interrupt type to be clear.
    @param[in]  clusterId:clusterID.
    @param[in]  coreId:   coreID.
    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalMcod_ClrInterruptStatus(McodInterruptType_t intrType,ClusterId_t clusterId,CoreId_t coreId)
{
}

//-----------------------------------------------------------------------------
/**
    @brief set inject sbe/dbe error to be enable/disable.
    @param[in]  errorType       ecc error type
    @param[in]  sramDoutType    sram_dout type
    @param[in]  enable          true:enable inject error;fasle:disable inject error
    @return     Error_t
                                 cEcNoError:success
                        cEcInvalidParameter:failure
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalMcod_EnableInjectEccError(McodEccErrorType_t errorType,McodEccSramdout_t sramDoutType,bool enable)
{
    return cEcInvalidParameter;
}

//-----------------------------------------------------------------------------
/**
    @brief get sbe/dbe error information.
    @param[in]  errorInfo:   to be stored ecc sbe/dbe error information
    @return     Error_t
                                 cEcNoError:success
                        cEcInvalidParameter:failure
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalMcod_GetSbeInformation(McodSbeErrorInfo_t * errorInfo)
{
    return cEcInvalidParameter;
}

//-----------------------------------------------------------------------------
/**
    @brief get sbe/dbe error information.
    @param[in]  errorInfo:   to be stored ecc sbe/dbe error information
    @return     Error_t
                                 cEcNoError:success
                        cEcInvalidParameter:failure
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalMcod_GetDbeInformation(McodDbeErrorInfo_t * errorInfo)
{
    return cEcInvalidParameter;
}

/**
 *  @brief  Enable DbgDdrPhy or not.
 *
 *  @param[in]  enable          enable DbgDdrPhy or not
 *
 *  @return     void
 */
ATTR_WEAK void HalPmu_SetDbgDdrPhy(bool enable)
{
    return;
}

/**
 *  @brief  enable BYPASS for DDRPHY or not
 *
 *  @param[in]  enable          enable BYPASS for DDRPHY or not
 *
 *  @return     Error_t         cEcNoError: No error
 *                              cEcInvalidParameter: invalid input param
 */
ATTR_WEAK Error_t HalPmu_SetDbgDdrPhyBypass(uint8_t bypassIdx, bool enable)
{
    return cEcUnsupported;
}

/**
 *  @brief  enable Power Up for DDRPHY or not
 *
 *  @param[in]  enable          enable PU for DDRPHY or not
 *
 *  @return     Error_t         cEcNoError: No error
 *                              cEcInvalidParameter: invalid input param
 */
ATTR_WEAK Error_t HalPmu_SetDbgDdrPhyPu(uint8_t puIdx, bool enable)
{
    return cEcUnsupported;
}

/**
 * @brief Set minimum time(us) for triggering SMBus clock reset.
 *
 * @param[in]  i2cPort             I2C port supporting SMBus functionality.
 * @param[in]  minTime             Minimum time for SMBus clock reset.
 *
 * @retval     cEcNoError          Set SMBus clock reset minimum time successfully.
 * @retval     cEcTimeOut          Get port access right time out.
 * @retval     cEcUnsupported      Not SMBus port.
 */
ATTR_WEAK Error_t HalI2c_SetSmbusClkResetMinTime(I2cPort_t i2cPort, uint32_t minTime)
{
    return cEcUnsupported;
}

/**
 * @brief Enable/Disable SMBus clock reset in controller mode.
 *
 * @param[in]  i2cPort             I2C port supporting SMBus functionality.
 * @param[in]  enable              Enable or disable SMBus clock reset in controller mode.
 *
 * @retval     cEcNoError          Enable or disable SMBus clock reset in controller mode successfully.
 * @retval     cEcTimeOut          Get port access right time out.
 * @retval     cEcUnsupported      Not SMBus port.
 */
ATTR_WEAK Error_t HalI2c_EnableSmbusClkResetControlMode(I2cPort_t i2cPort, bool enable)
{
    return cEcUnsupported;
}

/**
 * @brief Check if SMBus clock has been reset.
 *
 * @param[in]  i2cPort             I2C port supporting SMBus functionality.
 *
 * @retval     true                SMBus clock has been reset.
 * @retval     fasle               SMBus clock has not been reset.
 * @retval     false               Not SMBus port.
 */
ATTR_WEAK bool HalI2c_IsSmbusClkReset(I2cPort_t i2cPort)
{
    return false;
}

/**
 * @brief Clear SMBus clock reset interrupt.
 *
 * @param[in]  i2cPort             I2C port supporting SMBus functionality.
 *
 * @retval     cEcNoError          Clear SMBus clock reset interrupt successfully.
 * @retval     cEcUnsupported      Not SMBus port.
 */
ATTR_WEAK Error_t HalI2c_ClearSmbusClkResetInterrupt(I2cPort_t i2cPort)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief inject ecc error to datm

    @param[in]  type        memory type for injecting ecc error
    @param[in]  enable      enable or disable inject ecc error
                            TRUE: enable
                            FALSE: disable

    @return     Error_t
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNvme_DatmInjectError(DatmInjectDabBufEccError_t type,bool enable)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief inject ecc error to pktm

    @param[in]  opType      read/write operaion
    @param[in]  errorType   sbe(single bit error)/dbe(double bit error)
    @param[in]  enable      enable or disable inject ecc error
                            TRUE: enable
                            FALSE: disable

    @return     Error_t
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNvme_PktmInjectError(PktmInjectRdWrEccError_t opType,PktmEccErrorType_t errorType,bool enable)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief finish overkill command

    @param[in]  void

    @return     Error_t
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalNvme_PktmClrWriteError(void)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief enable/disable PCIE_0/1 Clock RX ready edge detect interrupt

    @param[in]  intrBit        refer to PcieRefClkRxRdyIntrEnableBit_t
    @param[in]  enable         false:disable interrupt;true:enable interrupt;

    @return     Error_t
                               cEcUnsupported:Unsupported for current version
                               cEcNoError:success
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalClock_EnablePcieRxClkRdyIntr(uint32_t intrBit, bool enable)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief get interrupt status to PCIE_0/1 Clock RX ready

    @param[in]  void

    @return     uint32_t        refer to PcieRefClkRxRdyIntrStatus_t
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalClock_GetPcieRxClkRdyIntrStatus(void)
{
    return 0;
}

//-----------------------------------------------------------------------------
/**
    @brief clear interrupt status to PCIE_0/1 Clock RX ready

    @param[in]  intrStatus      refer to PcieRefClkRxRdyIntrStatus_t

    @return     Error_t
                                cEcUnsupported:Unsupported for current version
                                cEcNoError:success
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalClock_ClrPcieRxClkRdyIntrStatus(uint32_t intrStatus)
{
    return cEcUnsupported;
}


//-----------------------------------------------------------------------------
/**
    @brief Get R8 TCM ECC error status

    @param[in]  none

    @return     uint32_t    The TCM ECC error status
                            Bit[0]:  Any ECC error (1bit or 2bit) on any RAM
                            Bit[8]:  Core 0 Fatal ECC error (2bit) on any RAM
                            Bit[9]:  Core 1 Fatal ECC error (2bit) on any RAM
                            Bit[10]: Core 2 Fatal ECC error (2bit) on any RAM
                            Bit[11]: Core 3 Fatal ECC error (2bit) on any RAM
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalCpuIntf_GetEccErrorStatus(void)
{
    return U32_MAX;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear R8 TCM ECC error status

    @param[in]  none

    @return     None
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void HalCpuIntf_ClearEccErrorStatus(void)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Get M7 TCM ECC error information

    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cM7DataTcm0(DTCM0), cM7DataTcm1(DTCM1)

    @return     uint32_t    The TCM module(cInstructionTcm/cM7DataTcm0/cM7DataTcm1) ECC error data value
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalCpuIntf_GetM7TcmEccErrorInfo(CoreId_t coreId, TcmType_t tcmtype)
{
    return U32_MAX;
}

//-----------------------------------------------------------------------------
/**
    @brief Get M7 TCM ECC error status through R8 core

    @param[in]  coreId      Select M7 Core 0 / Core 1

    @return     uint32_t    The TCM ECC error status
                            Bit[0]:  ITCM 1 bit error happens
                            Bit[1]:  ITCM 2 bit error happens
                            Bit[8]:  DTCM0 1 bit error happens
                            Bit[9]:  DTCM0 2 bit error happens
                            Bit[16]: DTCM1 1 bit error happens
                            Bit[17]: DTCM1 2 bit error happens
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalCpuIntf_GetM7TcmEccErrorStatus(CoreId_t coreId)
{
    return U32_MAX;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear M7 TCM ECC error status through R8 core

    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cM7DataTcm0(DTCM0), cM7DataTcm1(DTCM1)

    @return     Error_t     cEcNoError: Clear TCM ECC error successfully.
                            cEcInvalidParameter: Invalid input parameter
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalCpuIntf_ClrM7TcmEccErrorStatus(CoreId_t coreId, TcmType_t tcmtype)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Get M7 TCM ECC error information

    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cM7DataTcm0(DTCM0), cM7DataTcm1(DTCM1)

    @return     uint32_t    The TCM module(cInstructionTcm/cM7DataTcm0/cM7DataTcm1) ECC error data value
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalCpuIf_GetTcmEccErrorInfo(CoreId_t coreId, TcmType_t tcmtype)
{
    return U32_MAX;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear M7 TCM ECC error status

    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cM7DataTcm0(DTCM0), cM7DataTcm1(DTCM1)

    @return     Error_t     cEcNoError: Clear TCM ECC error successfully.
                            cEcInvalidParameter: Invalid input parameter
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalCpuIf_ClrTcmEccErrorStatus(CoreId_t coreId, TcmType_t tcmtype)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Get M7 TCM ECC error status

    @param[in]  coreId      Select M7 Core 0 / Core 1

    @return     uint32_t    The TCM ECC error status
                            Bit[0]:  ITCM 1 bit error happens
                            Bit[1]:  ITCM 2 bit error happens
                            Bit[8]:  DTCM0 1 bit error happens
                            Bit[9]:  DTCM0 2 bit error happens
                            Bit[16]: DTCM1 1 bit error happens
                            Bit[17]: DTCM1 2 bit error happens
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalCpuIf_GetTcmEccErrorStatus(CoreId_t coreId)
{
    return U32_MAX;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable M7 TCM read modify write feature

    @param[in]  enable      Enable / Disable M7 TCM read modify write feature
    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cDataTcm(DTCM)

    @return     Error_t     cEcNoError: Clear TCM ECC error successfully.
                            cEcInvalidParameter: Invalid input parameter
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalCpuIf_TcmReadModifyWriteEnable(bool enable, CoreId_t coreId, TcmType_t tcmtype)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable M7 TCM retry feature

    @param[in]  enable      Enable / Disable M7 TCM read modify write feature
    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cDataTcm(DTCM)

    @return     Error_t     cEcNoError: Clear TCM ECC error successfully.
                            cEcInvalidParameter: Invalid input parameter
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalCpuIf_TcmRetryEnable(bool enable, CoreId_t coreId, TcmType_t tcmtype)
{
    return cEcUnsupported;
}

//-----------------------------------------------------------------------------
/**
    @brief Check M7 TCM ECC error injection status

    @param[in]  coreId      Select M7 Core 0 / Core 1

    @return     uint32_t    The TCM module(cInstructionTcm/cM7DataTcm0/cM7DataTcm1) ECC error injection status
**/
//-----------------------------------------------------------------------------
ATTR_WEAK uint32_t HalCpuIf_CheckTcmEccErrorInjection(CoreId_t coreId)
{
    return U32_MAX;
}

//-----------------------------------------------------------------------------
/**
    @brief Inject M7 TCM ECC bit

    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cM7DataTcm0(DTCM0), cM7DataTcm1(DTCM1)
    @param[in]  flipEccBit  Error injection for ECC bit, 0: no effect 1: flip the corresponding ECC bit.
                            ITCM ECC bits count: 8,  D0TCM ECC bits count: 7,  D1TCM ECC bits count: 7

    @return     Error_t     cEcNoError: Clear TCM ECC error successfully.
                            cEcInvalidParameter: Invalid input parameter
**/
//-----------------------------------------------------------------------------
ATTR_WEAK Error_t HalCpuIf_TcmEccErrorInjection(CoreId_t coreId, TcmType_t tcmtype, uint8_t flipEccBit)
{
    return cEcUnsupported;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
