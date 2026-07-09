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
//! @file   HalNvmeDatm.c
//! @brief  The Data Manager module APIs source file.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "MemorySection.h"
#include "SysTypes.h"
#include "HalNvmeDatm.h"
#include "RegNvmeDatm.h"
#include "ArmIntrinsics.h"

//-----------------------------------------------------------------------------
//  Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------
#define DATM_RD_DATA_SIZE_PER_CNT       512   ///< Register counts the number of 512 bytes of read data transferred

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------
uint32_t adminCmdCiabm = 0xFFFFFF00;  ///< admin command index available bitmap

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------
#if (_CLUSTER_ == 2)
IDS_CODE
#else
DRAM_CODE
#endif
void HalNvme_DatmEnableDtdFifo(bool enable, bool rdEnable, bool wrEnable)
{
    if (enable)
    {
        rNvmeDatm.dataManagerConfigRegister0.b.DTD_FIFO_EN = 1;
        if (rdEnable)
        {
            rNvmeDatm.dataManagerConfigRegister0.b.DTD_FIFO_RD_EN = 1;
        }
        else
        {
            rNvmeDatm.dataManagerConfigRegister0.b.DTD_FIFO_RD_EN = 0;
        }

        if (wrEnable)
        {
            rNvmeDatm.dataManagerConfigRegister0.b.DTD_FIFO_WR_EN = 1;
        }
        else
        {
            rNvmeDatm.dataManagerConfigRegister0.b.DTD_FIFO_WR_EN = 0;
        }
    }
    else
    {
        rNvmeDatm.dataManagerConfigRegister0.b.DTD_FIFO_EN = 0;
        rNvmeDatm.dataManagerConfigRegister0.b.DTD_FIFO_WR_EN = 0;
        rNvmeDatm.dataManagerConfigRegister0.b.DTD_FIFO_RD_EN = 0;
    }
}

#if (_CLUSTER_ == 2)
IDS_CODE
#else
DRAM_CODE
#endif 
void HalNvme_DatmEnableReadEngineDualPort(bool enable)
{
    if (enable)
    {
        rNvmeDatm.dataManagerConfigRegister0.b.RE_DUAL_PORT_EN = 1;
    }
    else
    {
        rNvmeDatm.dataManagerConfigRegister0.b.RE_DUAL_PORT_EN = 0;
    }
}

Error_t HalNvme_DatmSetHwllDataDest(NvmeHwllDataDestMode_t dataDest)
{
    if(dataDest >= cNvmeHwllDataDestInvalid)
    {
        return cEcInvalidParameter;
    }
    rNvmeDatm.dataManagerConfigRegister0.b.RE_HWLL_PRI_MEM_SEL = dataDest;

    return cEcNoError;
}

Error_t HalNvme_DatmSetAddressMode(SsdAddressMode_t addrMode)
{
    if(addrMode >= cSsdAddrModeInvalid)
    {
        return cEcInvalidParameter;
    }
    rNvmeDatm.dataManagerConfigRegister3.b.BUF_ADDR_MODE = addrMode;

    return cEcNoError;
}

Error_t HalNvme_DatmSetSsdEntrySize(NvmeSsdEntrySize_t nvmeSsdEntrySize)
{
    if (nvmeSsdEntrySize >= cNvmeSsdEntryInvalid)
    {
        return cEcInvalidParameter;
    }

    rNvmeDatm.dataManagerSsdFetcherCfg.b.DW_MODE = nvmeSsdEntrySize;

    return cEcNoError;
}

Error_t HalNvme_DatmSetAdminCommandCiabm(uint16_t adminCmdIndex)
{
    CHECK_HW_ADMIN_CMD_RANGE(adminCmdIndex, cEcOutOfRange);
    BIT_SET(adminCmdCiabm, BIT(adminCmdIndex));
    return cEcNoError;
}

Error_t HalNvme_DatmClrAdminCommandCiabm(uint16_t adminCmdIndex)
{
    CHECK_HW_ADMIN_CMD_RANGE(adminCmdIndex, cEcOutOfRange);
    BIT_CLR(adminCmdCiabm, BIT(adminCmdIndex));
    return cEcNoError;
}

uint16_t HalNvme_DatmGetAvailableAdminCommandIndex(void)
{
    return  (uint16_t)(FFS(~adminCmdCiabm));
}

Error_t HalNvme_DatmActivateAdminCommand(uint16_t adminCmdIndex)
{
    CHECK_HW_ADMIN_CMD_RANGE(adminCmdIndex, cEcOutOfRange);
    BIT_SET(rNvmeDatm.dataManagerControlRegister0.b.DATM_ACMD_ACBM, BIT(adminCmdIndex));   // CLEAR
    return cEcNoError;
}

Error_t HalNvme_DatmReleaseAdminCommand(uint16_t adminCmdIndex)
{
    CHECK_HW_ADMIN_CMD_RANGE(adminCmdIndex, cEcOutOfRange);
    BIT_CLR(rNvmeDatm.dataManagerControlRegister0.b.DATM_ACMD_ACBM, BIT(adminCmdIndex));   // CLEAR
    return cEcNoError;
}

Error_t HalNvme_DatmClearAdminTransferDoneBitmap(uint16_t adminCmdIndex)
{
    CHECK_HW_ADMIN_CMD_RANGE(adminCmdIndex, cEcOutOfRange);
    rNvmeDatm.dataManagerStatusRegister0.b.DATM_ACMD_ATDBM = BIT(adminCmdIndex);  // W1C
    return cEcNoError;
}

uint16_t HalNvme_DatmGetAdminTransferDoneCommand(void)
{
    return (31 - __clz(rNvmeDatm.dataManagerStatusRegister0.b.DATM_ACMD_ATDBM & adminCmdCiabm));
}

uint32_t HalNvme_DatmGetAdminTransferDoneBitmap(void)
{
    return (rNvmeDatm.dataManagerStatusRegister0.b.DATM_ACMD_ATDBM & adminCmdCiabm);
}

Error_t HalNvme_DatmGetCurrentSegmentPointer(uint8_t segment, uint32_t* pSsdIndex, uint32_t* pSsdOffset)
{
    if(pSsdIndex == NULL || pSsdOffset == NULL)
    {
        return cEcInvalidParameter;
    }
    rNvmeDatm.dataManagerSsdFetcherCfg.b.SEG_SEL = segment;

    *pSsdIndex  = rNvmeDatm.dataManagerCurrentSegmentSsdPointer;
    *pSsdOffset = rNvmeDatm.dataManagerCurrentSegmentSsdOffset;

    return cEcNoError;
}

void HalNvme_DatmDataUnitReadCountUp(uint32_t transferSize)
{
    uint32_t count = transferSize / DATM_RD_DATA_SIZE_PER_CNT;

    rNvmeDatm.datmReadCommandCount++;
    rNvmeDatm.datmReadDataCount += count;
}

Error_t HalNvme_DatmSetupTransferBlocks(uint16_t ioCmdIndex, uint32_t nlb, NvmeCommandType_t cmdType)
{
    volatile NvmeHwIoCmd_t* pHwIoCmd;
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);
    if(cmdType >= cNvmeCommandTypeNum)
    {
        return cEcInvalidParameter;
    }

    pHwIoCmd = (NvmeHwIoCmd_t*) &rNvmeHwIoCmd[ioCmdIndex];
    pHwIoCmd->dw11.b.NRB = nlb;
    pHwIoCmd->dw11.b.CT = (uint32_t)cmdType;
    return cEcNoError;
}

Error_t HalNvme_DatmSetBackendWriteDone(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);
    rNvmeHwIoCmd[ioCmdIndex].dw0.b.BWDONE = 1;    // Backend Write Done
    return cEcNoError;
}

uint8_t HalNvme_DatmGetLbaf(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, 0xFF);
    return rNvmeHwIoCmd[ioCmdIndex].dw0.b.LBAF;
}

// Error_t HalNvme_DatmSetHostSsdTable(uint32_t numberOfReadSsd, uint32_t numberOfWriteSsd, uint32_t ssdReadCmdBaseAddr, uint32_t ssdWriteCmdBaseAddr, uint32_t subSegBlockCount)
// {
//     if((ssdReadCmdBaseAddr == 0) || (ssdWriteCmdBaseAddr == 0))
//     {
//         return cEcInvalidParameter;
//     }
//     // Setup SSD List Maximum Entry Count and SSD Command Base Addresses for each segments
//     rNvmeDatm.readCmdSsdBaseAddress = ssdReadCmdBaseAddr;
//     rNvmeDatm.writeCmdSsdBaseAddress = ssdWriteCmdBaseAddr;
//     rNvmeDatm.ssdListMaximumEntryCount.b.RD_SSD_MAX_CNT = numberOfReadSsd;
//     rNvmeDatm.ssdListMaximumEntryCount.b.WR_SSD_MAX_CNT = numberOfWriteSsd;
//
//     // Configure subsegment block count
//     rNvmeDatm.dataManagerSsdFetcherCfg.b.SUB_SEGMENT_BLK_CNT = subSegBlockCount;
//     return cEcNoError;
// }
Error_t HalNvme_DatmSetHostSsdTable(uint32_t numberOfReadSsd, uint32_t numberOfWriteSsd, uint32_t ssdReadCmdBaseAddr, uint32_t ssdWriteCmdBaseAddr, uint32_t subSegBlockCount, uint32_t ssdDwMode)
{
    if ((ssdReadCmdBaseAddr == 0) || (ssdWriteCmdBaseAddr == 0))
    {
        return cEcInvalidParameter;
    }
    // Setup SSD List Maximum Entry Count and SSD Command Base Addresses for each segments
    rNvmeDatm.readCmdSsdBaseAddress = ssdReadCmdBaseAddr;
    rNvmeDatm.writeCmdSsdBaseAddress = ssdWriteCmdBaseAddr;
    rNvmeDatm.ssdListMaximumEntryCount.b.RD_SSD_MAX_CNT = numberOfReadSsd;
    rNvmeDatm.ssdListMaximumEntryCount.b.WR_SSD_MAX_CNT = numberOfWriteSsd;

    // Configure subsegment block count
    rNvmeDatm.dataManagerSsdFetcherCfg.b.SUB_SEGMENT_BLK_CNT = subSegBlockCount;
    rNvmeDatm.dataManagerSsdFetcherCfg.b.DW_MODE             = ssdDwMode;

    return cEcNoError;
}

uint32_t HalNvme_DatmGetReadSsdTableInfo(NvmeSsd_t* pSsdTable)
{
    pSsdTable = (NvmeSsd_t*)(rNvmeDatm.readCmdSsdBaseAddress);

    return rNvmeDatm.ssdListMaximumEntryCount.b.RD_SSD_MAX_CNT;
}

uint32_t HalNvme_DatmGetWriteSsdTableInfo(NvmeSsd_t* pSsdTable)
{
    pSsdTable = (NvmeSsd_t*)(rNvmeDatm.writeCmdSsdBaseAddress);

    return rNvmeDatm.ssdListMaximumEntryCount.b.WR_SSD_MAX_CNT;
}

Error_t HalNvme_DatmSetHlbaFormat(uint32_t lbafIndex, DatmLbaFormat_t lbaFmt)
{
    if(lbafIndex >= 16)
    {
        return cEcInvalidParameter;
    }

    rNvmeDatm.lbaFormat[lbafIndex].all = lbaFmt.all;

    return cEcNoError;
}

DatmLbaFormat_t  HalNvme_DatmGetHlbaFormat(uint32_t lbafIndex)
{
    if(lbafIndex >= 16)
    {
        return (DatmLbaFormat_t)(U32_MAX);
    }

    return (DatmLbaFormat_t)(rNvmeDatm.lbaFormat[lbafIndex].all);
}

Error_t HalNvme_DatmSetExtendedLbaFormat(uint32_t lbafIndex, DatmLbaFormatExt_t lbaFmtExt)
{
    if(lbafIndex >= 16)
    {
        return cEcInvalidParameter;
    }

    rNvmeDatm.lbaFormatExt[lbafIndex].all = lbaFmtExt.all;

    return cEcNoError;
}

uint32_t HalNvme_DatmGetDataManagerErrorCount(void)
{
    return rNvmeDatm.dataManagerErrorInformation.b.ERROR_CNT;
}

Error_t HalNvme_DatmGetErrorInfoDword(NvmeDatmErrorMsg_t* nvmeDatmErrorMsg)
{
    CHECK_POINTER_VALUE(nvmeDatmErrorMsg, cEcInvalidParameter);
    nvmeDatmErrorMsg->dw[1] =  rNvmeDatm.dataManagerErrorMessage2ndDw;
    nvmeDatmErrorMsg->dw[0] =  rNvmeDatm.dataManagerErrorMessage1stDw;
    return cEcNoError;
}

Error_t HalNvme_DatmSetDppSeparateMode(uint32_t dppSepOffset, uint8_t nsMaxStepSize, uint8_t scaleFactor)
{
    if((nsMaxStepSize > 0x3F) || (scaleFactor > 0x3))
    {
        return cEcInvalidParameter;
    }
    rNvmeDatm.dppSeparateModeBaseAddress = dppSepOffset;
    rNvmeDatm.dppSeparateModeControlRegister.b.SCALE_FACTOR = scaleFactor;
    rNvmeDatm.dppSeparateModeControlRegister.b.STEP_SIZE    = nsMaxStepSize;
    return cEcNoError;
}

void HalNvme_DatmInitCommandAndDataCounter(void)
{
    rNvmeDatm.datmReadCommandCount = 0;
    rNvmeDatm.datmReadDataCount = 0;
    rNvmeDatm.datmWriteCommandCount = 0;
    rNvmeDatm.datmWriteDataCount = 0;
}

void HalNvme_DatmSetDppIntrMask(DatmDppErrIntrMsk_t dppIntrMask)
{
    rNvmeDatm.dataManagerControlRegister1.all = dppIntrMask.all;
}

void HalNvme_DatmAbortAxiPending(bool abort)
{
    rNvmeDatm.datmAxiAbortControl.b.ABT = (abort == true)? 1:0 ;
}

void HalNvme_DatmSetTd64BmpMode(NvmeTd64BmpMode_t mode)
{
    rNvmeDatm.dataManagerControlRegister0.b.TD64_BM_MODE = mode;
}

DatmAxiAbtStatus_t HalNvme_DatmGetAxiAbortStatus(void)
{
    return (DatmAxiAbtStatus_t)rNvmeDatm.datmAxiAbortStatus.all;
}

uint32_t HalNvme_DatmGetHostRdCmdCnt(void)
{
    return rNvmeDatm.datmReadCommandCount;
}

uint32_t HalNvme_DatmGetHostRdDataCnt(void)
{
    return rNvmeDatm.datmReadDataCount;
}

uint32_t HalNvme_DatmGetHostWrCmdCnt(void)
{
    return rNvmeDatm.datmWriteCommandCount;
}

uint32_t HalNvme_DatmGetHostWrDataCnt(void)
{
    return rNvmeDatm.datmWriteDataCount;
}

uint32_t HalNvme_DatmGetDataSizeFromLbaf(uint32_t lbafIndex)
{
    if(lbafIndex >= 16)
    {
        return U32_MAX;
    }

    return 1 << (rNvmeDatm.lbaFormat[lbafIndex].b.LBADS + 9);
}

bool HalNvme_DatmIsPrp1Fetched(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, FALSE);
    return (rNvmeHwIoCmd[ioCmdIndex].dw11.b.PF1 == 1);
}

bool HalNvme_DatmIsPrp2Fetched(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, FALSE);
    return (rNvmeHwIoCmd[ioCmdIndex].dw11.b.PF2 == 1);
}

uint8_t HalNvme_DatmGetAcbm(void)
{
    return rNvmeDatm.dataManagerControlRegister0.b.DATM_ACMD_ACBM;
}

uint8_t HalNvme_DatmGetAtdbm(void)
{
    return rNvmeDatm.dataManagerStatusRegister0.b.DATM_ACMD_ATDBM;
}

void HalNvme_DatmInjectOrIgnoreParityError(DatmInjectOrIgnoreSramParityError_t setting)
{
    rNvmeDatm.dataManagerControlRegister2.all = setting.all;
}

void HalNvme_EnableFctActNvme(bool enable)
{
    rNvmeDatm.dataManagerControlRegister0.b.DATM_FCT_ACT_MODE = (enable == true) ? 1 : 0;
}

void HalNvme_ClrPauseSetting(uint8_t pauseClearSetting)
{
    if (pauseClearSetting == 0)
    {
        pauseClearSetting = rNvmeDatm.datmWriteEngineStatus.b.PAUSE;
    }

    rNvmeDatm.datmWriteEngineControl.b.PAUSE_CLR = pauseClearSetting;
    rNvmeDatm.datmWriteEngineControl.b.PAUSE_CLR = 0;
}

Error_t HalNvme_DatmConfigureLc(uint16_t maxLcPrpNum, uint8_t lcCmdAuThreshold, uint8_t maxLcCmdNum)
{
    if(maxLcPrpNum > 0x7fff)
    {
        return cEcOutOfRange;
    }

    //enable lc mode
    rNvmeDatm.datmLcCfg0.b.LC_MODE = 1;

    rNvmeDatm.datmLcCfg0.b.LC_MAX_NUM_PRP = maxLcPrpNum;
    rNvmeDatm.datmLcCfg0.b.LC_THRESHOLD = lcCmdAuThreshold;
    rNvmeDatm.datmLcCfg0.b.LC_MAX_CMD_NUM = maxLcCmdNum;

    return cEcNoError;
}

void HalNvme_DatmSetLcPrpBaseAddr(uintptr_t addr)
{
    uintptr_t addrInDword = addr >> 2; //use DWORD address
    rNvmeDatm.datmLcPrpBaseAddr = addrInDword;
}

void HalNvme_DatmLcEnable(bool enable)
{
    if(enable == true)
    {
        rNvmeDatm.datmLcCfg0.b.LC_MODE = 1;
    }
    else
    {
        rNvmeDatm.datmLcCfg0.b.LC_MODE = 0;
    }
}

Error_t HalNvme_DatmAesEnable(uint32_t lbafNumber, bool enable)
{
    if(lbafNumber >= 16)
    {
        return cEcOutOfRange;
    }
    rNvmeDatm.lbaFormat[lbafNumber].b.AES_EN = (uint32_t)enable;
    return cEcNoError;
}

Error_t HalNvme_DatmSglCfgMemory( uint32_t sglMemAddr,
                                  uint32_t sglMetaMemAddr,
                                  uint16_t maxHmaNum,
                                  uint16_t maxMetaHmaNum,
                                  uint16_t hmaOffset,
                                  uint16_t metaHmaOffset)
{
    if( rNvmeDatm.dataManagerConfigRegister3.b.BUF_ADDR_MODE == cNvmeAddrDwordMode)
    {
        rNvmeDatm.datmSglBaseAddr = (sglMemAddr >> 2);
        rNvmeDatm.datmMetaSglBaseAddr = (sglMetaMemAddr >> 2);
    }
    else
    {
        rNvmeDatm.datmSglBaseAddr = sglMemAddr;
        rNvmeDatm.datmMetaSglBaseAddr = sglMetaMemAddr;
    }

    rNvmeDatm.datmSglCfg2.b.MAX_HMA_NUM_IN_DDR = maxHmaNum;
    rNvmeDatm.datmSglCfg3.b.MAX_META_HMA_NUM_IN_DDR = maxMetaHmaNum;
    rNvmeDatm.datmSglCfg2.b.HMA_OFFSET = hmaOffset;
    rNvmeDatm.datmSglCfg3.b.META_HMA_OFFSET = metaHmaOffset;

    return cEcNoError;
}

uint32_t HalNvme_DatmGetNormalPrpCount(void)
{
    return rNvmeDatm.datmPrpCnt.b.COUNTER;
}

uint32_t HalNvme_DatmGetUrgentPrpCount(void)
{
    return rNvmeDatm.datmUrgentPrpCnt.b.COUNTER;
}

//-----------------------------------------------------------------------------
/**
    @brief inject ecc error to DATM

    @param[in]  type        memory type for injecting ecc error
    @param[in]  enable      enable or disable inject ecc error
                            TRUE: enable
                            FALSE: disable

    @return     Error_t
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_DatmInjectError(DatmInjectDabBufEccError_t type,bool enable)
{
    uint32_t idx = 0;

    if(type > cDatmInjectHmcDmaWriteEccError)
    {
        return cEcInvalidParameter;
    }

    idx = type + DATM_INJECT_ERROR_BIT_IDX;

    if(enable)
    {
        rNvmeDatm.dataManagerControlRegister3.all |= BIT(idx);
    }
    else
    {
        rNvmeDatm.dataManagerControlRegister3.all &= ~BIT(idx);
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
//  Private Function Definitions
//-----------------------------------------------------------------------------
