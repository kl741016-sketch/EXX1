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
//! @file   HalDram.c
//! @brief  The Dram module hardware control APIs source file.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "MemorySection.h"
// #if _CLUSTER_ == 2
// MODULE_SECTION_IDS
// #endif
#include "RegDfi.h"
#include "RegUmctl2.h"
#include "RegUmctl2Mp.h"
#include "HalDram.h"
#include "HalApb.h"
#include "HalClock.h"
#include "HalCpu.h"
#include "MrvlGen.h"
#include "RegDdr.h"
#include "Debug.h"
#include "FwConfig.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"

// #if (DEBUGDUMP_ENABLE == TRUE)
// #include "DebugCommon.h"
// #endif

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------

#define DDR_CFG_WRITE_REG (0x00)          ///< Write register
#define DDR_CFG_WAIT_SET (0x01)          ///< Wait register bit set
#define DDR_CFG_WAIT_CLR (0x02)          ///< Wait register bit clear
#define DDR_CFG_DELAY_US (0x03)          ///< delay us
#define DDR_CFG_SET_BIT (0x04)          ///< Set register bit
#define DDR_CFG_CLR_BIT (0x05)          ///< Clear register bit
#define DDR_CFG_LOAD_U32 (0x06)          ///< Load register to buffer
#define DDR_CFG_STORE_U32 (0x07)          ///< Store buffer to register
#define DDR_CFG_SET_U32_BIT (0x08)          ///< Set bit in buffer
#define DDR_CFG_CLR_U32_BIT (0x09)          ///< Clear bit in buffer
#define DDR_CFG_WAIT_EQUAL (0x0A)          ///< Wait register equal data
#define DDR_CFG_WAIT_U32_EQUAL (0x0B)          ///< Wait register equal buffer
#define DDRRefreshFixed1x (0xc3)         ///((7.8 us / 0.625 ns) / 2) / 32 = 195 = 0xc3   
#define DDRRefreshFixed2x (0x62)         ///((3.9 us / 0.625 ns) / 2) / 32 = 97.5 ~= 0x62   

#define DRAM_HAL_AXI_START_ADDR (0x20000000)
#define DRAM_HAL_PHY_START_ADDR (0x1000000000)
#define DDR_ADDRESS_ROW_NUM (65536)
#define DDR_ADDRESS_ROW_DIVID (0x20000)
#define DDR_ADDRESS_BANK_NUM (4)
#define DDR_ADDRESS_BANK_DIVID (0x8000)
#define DDR_ADDRESS_BG_NUM (4)
#define DDR_ADDRESS_BG_DIVID (0x40)
#define DDR_ADDRESS_COL_NUM (0X400)
#define DDR_ADDRESS_COL_DIVID (0x2000)

const uint8_t vendorTbl[4][16] =
{
    {0x55, 0x6e, 0x6b ,0x6e ,0x6f, 0x77, 0x6e,0,0,0,0,0,0,0,0,0},
    {0x4d, 0x69, 0x63 ,0x72 ,0x6f, 0x6e,    0,0,0,0,0,0,0,0,0,0},
    {0x48, 0x79, 0x6e ,0x69 ,0x78, 0   ,    0,0,0,0,0,0,0,0,0,0},
    {0x53, 0x61, 0x6d ,0x73 ,0x75, 0x6e, 0x67,0,0,0,0,0,0,0,0,0}
//      0     1     2     3     4     5     6 7 8 9101112131415
};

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

Error_t HalDram_ConfigurePhyAndCtrl(DramParamTable_t const* pData, uint32_t rowAddressBit, uint32_t rankSet)
{
    if (pData == NULL)
    {
        return cEcInvalidParameter;
    }

    uint32_t entryIndex;
    uint32_t addr;
    uint32_t buffer = 0;

    for (entryIndex = 0; entryIndex < pData->hdr.len; entryIndex++)
    {
        addr = pData->entry[entryIndex].addr;

        switch (pData->entry[entryIndex].action)
        {
            case DDR_CFG_WRITE_REG:      ///< Set register
                if (addr == 0x1100021c)
                {
                    *((volatile uint32_t *) (addr)) = rowAddressBit;
                }
                #if (_BOARD_TYPE_ == PS2) 
                if ((addr == 0x11000218) && (MemReadU32(0x1100021c) == 0x00000F0F)) // PS2 4GB DRAM (512Mb x8) 
                {   
                    *((volatile uint32_t *) (addr)) = 0x0F080808; // disable row bits 15
                }
                #endif
                else if (addr == 0x11000000)
                {
                    *((volatile uint32_t *) (addr)) = rankSet;
                }
                else
                {
                    *((volatile uint32_t *) (addr)) = pData->entry[entryIndex].data;
                }
                break;

            case DDR_CFG_WAIT_SET:       ///< Wait register bit set
                if (Mrvl_WaitValueU32(addr, pData->entry[entryIndex].data, pData->entry[entryIndex].data, 500000) != cEcNoError)
                {
                    return cEcError;
                }
                break;

            case DDR_CFG_WAIT_CLR:       ///< Wait register bit clear
                if (Mrvl_WaitValueU32(addr, 0, pData->entry[entryIndex].data, 500000) != cEcNoError)
                {
                    return cEcError;
                }
                break;

            case DDR_CFG_DELAY_US:       ///< Delay us
                HalCpu_DelayUsec(pData->entry[entryIndex].data);
                break;

            case DDR_CFG_SET_BIT:        ///< Set register bit
                *((volatile uint32_t *) (addr)) = *((volatile uint32_t *) (addr)) | (pData->entry[entryIndex].data);
                break;

            case DDR_CFG_CLR_BIT:        ///< Clear register bit
                *((volatile uint32_t *) (addr)) = *((volatile uint32_t *) (addr)) & (~(pData->entry[entryIndex].data));
                break;

            case DDR_CFG_LOAD_U32:       ///< Load register to buffer
                buffer = *(volatile uint32_t *)(addr);
                break;

            case DDR_CFG_STORE_U32:      ///< Store buffer to register
                *((volatile uint32_t *) (addr)) = buffer;
                break;

            case DDR_CFG_SET_U32_BIT:    ///< Set bit in buffer
                buffer |= (pData->entry[entryIndex].data);
                break;

            case DDR_CFG_CLR_U32_BIT:    ///< Clear bit in buffer
                buffer &= (~(pData->entry[entryIndex].data));
                break;

            case DDR_CFG_WAIT_EQUAL:     ///< Wait register equal data
                if (Mrvl_WaitValueU32(addr, pData->entry[entryIndex].data, U32_MAX, 500000) != cEcNoError)
                {
                    return cEcError;
                }
                break;

            case DDR_CFG_WAIT_U32_EQUAL: ///< Wait register equal buffer
                if (Mrvl_WaitValueU32(addr, buffer, U32_MAX, 500000) != cEcNoError)
                {
                    return cEcError;
                }
                break;

            default:
                return cEcInvalidParameter;
        }
    }

    // for (uint8_t x = 0; x < MAX_BYTES + 1; x++) HalDram_SetDll(x, 0x14, 0x14);

    return cEcNoError;
}

Error_t HalDram_VerifyParam(uint32_t *pData)
{
    if (pData == NULL)
    {
        return cEcInvalidParameter;
    }

    uint32_t idx, len, checksum;
    uint32_t sum = 0;
    Dram_Vendor_t vendor;
    DramParamHeader_t* pHdr = NULL;
    uint8_t* pByte = (uint8_t*) pData;

    vendor = ((HalApb_GetGpioInputValue(4) << 1) | (HalApb_GetGpioInputValue(5)));
    // Debug_Log(cLogMonitor, cLogInfo, ("GPIO %d %d output is %d\n", HalApb_GetGpioInputValue(4),HalApb_GetGpioInputValue(5), vendor));

    pHdr = (DramParamHeader_t*) pData;
    len  = sizeof(DramParamHeader_t) + pHdr->len * sizeof(DramParamEntry_t);
    checksum = pHdr->checksum;
    pHdr->checksum = 0;

    for (idx = 0; idx < len; idx++)
    {
        sum += *pByte++;
    }

    for (uint8_t j = 0; j < 16; j++)
    {
       pHdr->vender[j] = vendorTbl[vendor][j];
    }

    pHdr->vendor = vendor;
    pHdr->checksum = checksum;
    // D_PRINTF("[DDR ] Dram bin checksum = %x , sum = %x\n", checksum, sum);

    // if (checksum == sum)
    {
        return cEcNoError;
    }

    // return cEcError;
}

Error_t HalDram_SelfRefresh(SelfRefreshMode_t mode)
{
    if (mode == cSelfRefreshEnter)
    {
        rUmctl2Mp.pctrl3.b.PORT_EN = 0;     /// CPU port
        rUmctl2Mp.pctrl0.b.PORT_EN = 0;     /// DMAC port
        rUmctl2Mp.pctrl1.b.PORT_EN = 0;
        rUmctl2Mp.pctrl2.b.PORT_EN = 0;
        rUmctl2Mp.pctrl4.b.PORT_EN = 0;
        rUmctl2Mp.pctrl5.b.PORT_EN = 0;

        /// Poll port status until idle
        Mrvl_WaitUntil(rUmctl2Mp.pstat.all == 0, 1000000, NULL);            //Waiting awhile to guarentee get expected status.

        /// Enter self-refresh mode
        rUmctl2.pwrctl.b.SELFREF_SW = 1;

        /// Wait enter self-refresh
        Mrvl_WaitUntil(rUmctl2.stat.b.SELFREF_STATE == 0x2, 1000000, NULL); //Waiting awhile to guarentee get expected status.
        Mrvl_WaitUntil(rUmctl2.stat.b.SELFREF_TYPE == 0x2, 1000000, NULL);  //Waiting awhile to guarentee get expected status.

        /// Shut off the DDR CLK
        rDfi.dphyCkPadCtrl0.b.CK_PWRDWN = 1;
        HalCpu_DelayUsec(1);
    }
    else
    {
        /// Turn on DDR CLK
        rDfi.dphyCkPadCtrl0.b.CK_PWRDWN = 0;
        HalCpu_DelayUsec(1);
        /// Exit self-refresh mode
        rUmctl2.pwrctl.b.SELFREF_SW = 0;

        /// Wait enter self-refresh
        Mrvl_WaitUntil(rUmctl2.stat.b.SELFREF_STATE == 0, 1000000, NULL);   //Waiting awhile to guarentee get expected status.
        Mrvl_WaitUntil(rUmctl2.stat.b.SELFREF_TYPE == 0, 1000000, NULL);    //Waiting awhile to guarentee get expected status.

        rUmctl2Mp.pctrl3.b.PORT_EN = 1;     /// CPU port
        rUmctl2Mp.pctrl0.b.PORT_EN = 1;     /// DMAC port
        rUmctl2Mp.pctrl1.b.PORT_EN = 1;
        rUmctl2Mp.pctrl2.b.PORT_EN = 1;
        rUmctl2Mp.pctrl4.b.PORT_EN = 1;
        rUmctl2Mp.pctrl5.b.PORT_EN = 1;
        HalCpu_DelayUsec(1);
    }

    return cEcNoError;
}

void HalDram_SetRefreshRate(DramRefreshRate_t mode)
{
    uint32_t refresh;
    // D_PRINTF("[DRAM] Origin RefreshRate:%x , refresh:%x\n",rUmctl2.rfshctl3.b.REFRESH_UPDATE_LEVEL,rUmctl2.rfshtmg.b.T_RFC_NOM_X1_X32);
    // if (rUmctl2.rfshctl3.b.REFRESH_UPDATE_LEVEL == 1) rUmctl2.rfshctl3.b.REFRESH_UPDATE_LEVEL = 0;
    // else rUmctl2.rfshctl3.b.REFRESH_UPDATE_LEVEL = 1;
    if (mode == cDramRefreshFixed_2x)
    {
        refresh = DDRRefreshFixed2x;
        D_PRINTF("[DRAM] Set RefreshRate to Refresh Fixed 2x , refresh:%x\n", refresh);
    }
    else
    {
        refresh = DDRRefreshFixed1x;
        D_PRINTF("[DRAM] Set RefreshRate to Refresh Fixed 1x , refresh:%x\n", refresh);
    }
    rUmctl2.rfshtmg.b.T_RFC_NOM_X1_X32 = refresh;
    rUmctl2.rfshctl3.b.REFRESH_UPDATE_LEVEL ^= 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or Disable ECC for DRAM

    @param[in]  mode                            Dram ECC mode, enable or disable.
    @param[in]  corErrorInterrupt               enable or disable correction ecc error interrupt
    @param[in]  uncErrorInterrupt               enable or disable uncorrection ecc error interrupt

    @return     void
**/
//-----------------------------------------------------------------------------

void HalDram_EnableEcc(DramEccMode_t mode, bool corErrorInterrupt, bool uncErrorInterrupt)
{
    rUmctl2.swctlstatic.b.SW_STATIC_UNLOCK = 1;
    rUmctl2.ecccfg0.b.ECC_MODE = mode;
    rUmctl2.swctlstatic.b.SW_STATIC_UNLOCK = 0;
    rUmctl2.eccctl.b.ECC_CORRECTED_ERR_INTR_EN = (corErrorInterrupt == true) ? 1 : 0;
    rUmctl2.eccctl.b.ECC_UNCORRECTED_ERR_INTR_EN = (uncErrorInterrupt == true) ? 1 : 0;
    if (mode != cDramEccDisable)
    {
        rDdrController.axiDctrlControlReset.b.UMCTL2_RESET = 0;
        rDdrController.axiDctrlControlReset.b.DFIPHY_RESET = 0;
        rDdrController.axiDctrlControlReset.b.DTE_RESET = 0;
        rDdrController.axiDctrlControlReset.b.RESETN_PAD_RESET = 0;
        rDdrController.axiDctrlControlReset.b.CKE_PAD_RESET = 0;
        rDdrController.axiDctrlControlReset.b.ECC_CORR_ERR_INT_FAULT_EN = 0;
        rDdrController.axiDctrlControlReset.b.ECC_UNCORR_ERR_INT_FAULT_EN = 0;
        rDdrController.axiDctrlControlReset.b.DFI_DATA_BYTE_DISABLE = 0;
    }
    return;
}

Error_t HalDram_EnableEccScrub(bool enable)
{
    if (rUmctl2.ecccfg0.b.ECC_MODE != 0)
    {
        rUmctl2.ecccfg0.b.DIS_SCRUB = (enable == true) ? 0 : 1;
        return cEcNoError;
    }
    else
    {
        return cEcError;
    }
}
//-----------------------------------------------------------------------------
/**
    @brief Reset ECC information, ECC error and ECC error count

    @param[in]  isClrErrCnt         true: clear ECC error count, false: not clear ECC error count.

    @return     void
**/
//-----------------------------------------------------------------------------

void HalDram_ResetEcc(bool isClrErrCnt)
{
    rUmctl2.eccctl.b.ECC_CORRECTED_ERR_CLR = 1;
    rUmctl2.eccctl.b.ECC_UNCORRECTED_ERR_CLR = 1;
    if (isClrErrCnt == true)
    {
        rUmctl2.eccctl.b.ECC_CORR_ERR_CNT_CLR = 1;
        rUmctl2.eccctl.b.ECC_UNCORR_ERR_CNT_CLR = 1;
    }
    return;
}

Error_t HalDram_InjectEccError(DramEccInject_t injectInfo, bool enable)
{
    uint32_t temp = 0;

    if (rUmctl2.ecccfg0.b.ECC_MODE == 0)
    {
        return cEcError;
    }

    if (enable == true)
    {
        rUmctl2.ecccfg1.b.DATA_POISON_EN = 1;
        rUmctl2.ecccfg1.b.DATA_POISON_BIT = injectInfo.errBits;

        rUmctl2.swctlstatic.b.SW_STATIC_UNLOCK = 1;
        temp = (injectInfo.rank << 24 | injectInfo.chipId << 16 | injectInfo.column);
        rUmctl2.eccpoisonaddr0.all |= temp;

        temp = 0;
        temp = (injectInfo.bankGroup << 28 | injectInfo.bank << 24 | injectInfo.row);
        rUmctl2.eccpoisonaddr1.all |= temp;
        rUmctl2.swctlstatic.b.SW_STATIC_UNLOCK = 0;
    }
    else
    {
        rUmctl2.ecccfg1.b.DATA_POISON_EN = 0;
    }

    return cEcNoError;
}

Error_t HalDram_GetEccErrorInfo(bool isCorrError, DramEccInfo_t* pEccInfo, uint8_t printLog)
{
    uint64_t address;
    uint64_t syndrData;
    uint64_t corrData;

    if (pEccInfo == NULL)
    {
        return cEcError;
    }

    if (isCorrError)
    {
        address = rUmctl2.ecccaddr1.all;
        address <<= 32;
        address |= (uint64_t) rUmctl2.ecccaddr0.all;

        syndrData = rUmctl2.ecccsyn1EccCorrSyndromes6332;
        syndrData <<= 32;
        syndrData |= (uint64_t) rUmctl2.ecccsyn0EccCorrSyndromes310;

        corrData = rUmctl2.eccbitmask1EccCorrBitMask6332;
        corrData <<= 32;
        corrData |= (uint64_t) rUmctl2.eccbitmask0EccCorrBitMask310;

        pEccInfo->correct.address = address;
        pEccInfo->correct.errCnt = (uint16_t) rUmctl2.eccerrcnt.b.ECC_CORR_ERR_CNT;
        pEccInfo->correct.syndromeInfo.data = syndrData;
        pEccInfo->correct.syndromeInfo.check = rUmctl2.ecccsyn2.b.ECC_CORR_SYNDROMES_71_64;
        pEccInfo->correct.correctInfo.data = corrData;
        pEccInfo->correct.correctInfo.check = (uint8_t) rUmctl2.eccbitmask2.b.ECC_CORR_BIT_MASK_71_64;
        pEccInfo->correct.correctInfo.bitNum = (uint8_t) rUmctl2.eccstat.b.ECC_CORRECTED_BIT_NUM;
    }
    else
    {
        address = rUmctl2.eccuaddr1.all;
        address <<= 32;
        address |= (uint64_t) rUmctl2.eccuaddr0.all;

        syndrData = rUmctl2.eccusyn1EccUncorrSyndromes6332;
        syndrData <<= 32;
        syndrData |= (uint64_t) rUmctl2.eccusyn0EccUncorrSyndromes310;

        pEccInfo->unCorrect.address = address;
        pEccInfo->unCorrect.errCnt = (uint16_t) rUmctl2.eccerrcnt.b.ECC_UNCORR_ERR_CNT;
        pEccInfo->unCorrect.syndromeInfo.data = syndrData;
        pEccInfo->unCorrect.syndromeInfo.check = rUmctl2.eccusyn2.b.ECC_UNCORR_SYNDROMES_71_64;
    }
    if (printLog) HalDram_BitDecode(isCorrError);
    return cEcNoError;
}

#if 0
void HalDram_EnableCrcParity(bool enableParity, bool enableCrc, bool crcIncreaseDm)
{
    rUmctl2.crcparctl1.b.PARITY_ENABLE = (enableParity == true) ? 1 : 0;

    if (enableCrc == true)
    {
        rUmctl2.crcparctl1.b.CRC_ENABLE = 1;
        rUmctl2.crcparctl1.b.CRC_INC_DM = (crcIncreaseDm == true) ? 1 : 0;
    }
    else
    {
        rUmctl2.crcparctl1.b.CRC_ENABLE = 0;
    }
}

void HalDram_ResetCrcParity(void)
{
    rUmctl2.crcparctl0.b.DFI_ALERT_ERR_CNT_CLR = 1;
    rUmctl2.crcparctl0.b.DFI_ALERT_ERR_INT_CLR = 1;
}

uint32_t HalDram_GetCrcParityErrorCount(void)
{
    return rUmctl2.crcparstat.b.DFI_ALERT_ERR_CNT;
}

bool HalDram_IsCrcParityError(void)
{
    return (rUmctl2.crcparstat.b.DFI_ALERT_ERR_INT == 1) ? true : false;
}

void HalDram_ConfigInitZqCycle(uint32_t value)
{
    rUmctl2.init5.b.DEV_ZQINIT_X32 = (value % 2 == 0) ? (value / 2) : (value / 2) + 1;
}

void HalDram_EnableZqAuto(bool enable, uint32_t interval)
{
    if (enable == true)
    {
        rUmctl2.zqctl0.b.DIS_AUTO_ZQ = 0;
        rUmctl2.zqctl1.b.T_ZQ_SHORT_INTERVAL_X1024 = interval;
    }
    else
    {
        rUmctl2.zqctl0.b.DIS_AUTO_ZQ = 1;
    }
}

Error_t HalDram_ConfigResetZqCycle(uint32_t nopCycle)
{
    if (rUmctl2.zqstat.b.ZQ_RESET_BUSY == 0)
    {
        rUmctl2.zqctl2.b.ZQ_RESET = 1;
        rUmctl2.zqctl1.b.T_ZQ_RESET_NOP = (nopCycle % 2 == 0) ? (nopCycle / 2) : (nopCycle / 2) + 1;;

        return cEcNoError;
    }
    else
    {
        return cEcError;
    }
}

bool HalDram_IsZqResetBusy(void)
{
    return (rUmctl2.zqstat.b.ZQ_RESET_BUSY == 1) ? true : false;
}

void HalDram_ConfigZqCalibrShortNop(uint32_t nopCycle)
{
    rUmctl2.zqctl0.b.T_ZQ_SHORT_NOP = (nopCycle % 2 == 0) ? (nopCycle / 2) : (nopCycle / 2) + 1;
}

void HalDram_ConfigZqCalibrLong(ZqCaliLongSend_t issueTime, bool enable, uint32_t nopCycle)
{
    if (issueTime == cSelfRefresExit)
    {
        rUmctl2.zqctl0.b.DIS_SRX_ZQCL = (enable == true) ? 0 : 1;

        if (enable)
        {
            rUmctl2.zqctl0.b.T_ZQ_LONG_NOP = (nopCycle % 2 == 0) ? (nopCycle / 2) : (nopCycle / 2) + 1;
        }
    }
    else
    {
        rUmctl2.zqctl0.b.DIS_MPSMX_ZQCL = (enable == true) ? 0 : 1;

        if (enable)
        {
            rUmctl2.zqctl0.b.T_ZQ_LONG_NOP = (nopCycle % 2 == 0) ? (nopCycle / 2) : (nopCycle / 2) + 1;
        }
    }
}

void HalDram_EnableZqResistorShare(bool share)
{
    rUmctl2.zqctl0.b.ZQ_RESISTOR_SHARED = (share == true) ? 1 : 0;
}

void HalDram_SetOdtDelayHoldValue(OdtOperation_t odtOp, RwOperation_t rwOp, uint32_t value)
{
    if (odtOp == cHold)
    {
        if (rwOp == cWrite)
        {
            rUmctl2.odtcfg.b.WR_ODT_HOLD = value;
        }
        else
        {
            rUmctl2.odtcfg.b.RD_ODT_HOLD = value;
        }
    }
    else
    {
        if (rwOp == cWrite)
        {
            rUmctl2.odtcfg.b.WR_ODT_DELAY = value;
        }
        else
        {
            rUmctl2.odtcfg.b.RD_ODT_DELAY = value;
        }
    }
}

void HalDram_SetOdtRankValue(RwOperation_t rwOp, RankNum_t num, uint32_t value)
{
    if (rwOp == cWrite)
    {
        rUmctl2.odtmap.all |= (value << (num * 8));
    }
    else
    {
        rUmctl2.odtmap.all |= (value << ((num * 8) + 4));
    }
}


void HalDram_ConfigDramType(DramType_t dramType)
{
    switch (dramType)
    {
        case cDramNone:
            break;
        case cDramDdr3:
            rUmctl2.mstr.b.DDR3 = 1;
            break;
        case cDramLpddr3:
            rUmctl2.mstr.b.LPDDR3 = 1;
            break;
        case cDramDdr4:
            rUmctl2.mstr.b.DDR4 = 1;
            break;
        case cDramLpddr4:
            rUmctl2.mstr.b.LPDDR4= 1;
            break;
        case cDramLpddr5:
            break;
        default:
            break;
    }
}

void HalDram_ConfigMasterFeature(DramConfigMasterFeature_t masterFeature, bool enable)
{
    switch (masterFeature)
    {
        case cMasterBurstChop:
            rUmctl2.mstr.b.BURSTCHOP = (enable == true) ? 1 : 0;
            break;
        case cMaster2TMode:
            rUmctl2.mstr.b.EN_2T_TIMING_MODE = (enable == true) ? 1 : 0;
            break;
        case cMasterGearDownMode:
            rUmctl2.mstr.b.GEARDOWN_MODE = (enable == true) ? 1 : 0;
            break;
        case cMasterDllOffMode:
            rUmctl2.mstr.b.DLL_OFF_MODE = (enable == true) ? 1 : 0;
            break;
        default:
            break;
    }
}

void HalDram_ConfigBustLength(DramBurstLength_t burstLength)
{
    rUmctl2.mstr.b.BURST_RDWR = burstLength;
}

void HalDram_ConfigDqBusWidth(DramDqBusWidth_t dqBusWidth)
{
    rUmctl2.mstr.b.DATA_BUS_WIDTH = dqBusWidth;
}

void HalDram_ConfigActiveLogicRanks(DramLogicActiveRanks_t activeLogicRanks)
{
    rUmctl2.mstr.b.ACTIVE_LOGICAL_RANKS = activeLogicRanks;
}

void HalDram_ConfigActiveRanks(DramMultiRank_t multiRank)
{
    rUmctl2.mstr.b.ACTIVE_RANKS = multiRank;
}

void HalDram_ConfigDeviceNumber(DramDeviceNumber_t deviceNumber)
{
    rUmctl2.mstr.b.DEVICE_CONFIG = deviceNumber;
}

uint32_t HalDram_GetDramOperationModeStatus(DramOperationModeStatus_t operationModeStatus)
{
    uint32_t status = 0;

    switch (operationModeStatus)
    {
        case cOperatingMode:
            status = rUmctl2.stat.b.OPERATING_MODE;
            break;
        case cSelfRefreshType:
            status = rUmctl2.stat.b.SELFREF_TYPE;
            break;
        case cSelfRefreshState:
            status = rUmctl2.stat.b.SELFREF_STATE;
            break;
        case cSelfRefreshCam:
            status = rUmctl2.stat.b.SELFREF_CAM_NOT_EMPTY;
            break;
        default:
            break;
    }

    return status;
}

void HalDram_ConfigModeRegisterFeature(DramMrFeature_t moderegisterFeature, bool enable)
{
    switch (moderegisterFeature)
    {
        case cModeRegisterMultiPurposeRegister:
            rUmctl2.mrctrl0.b.MPR_EN = (enable == true) ? 1 : 0;
            break;
        case cModeRegisterPerDramAddress:
            rUmctl2.mrctrl0.b.PDA_EN = (enable == true) ? 1 : 0;
            break;
        case cMrSwIntervetionAllow:
            rUmctl2.mrctrl0.b.SW_INIT_INT = (enable == true) ? 1 : 0;
            break;
        case cModeRegisterPerBufferAddress:
            rUmctl2.mrctrl0.b.PBA_MODE = (enable == true) ? 1 : 0;
            break;
        default:
            break;
    }
}

void HalDram_ConfigModeRegisterReadWriteDirection(DramModeRegisterReadWriteType_t moderegisterReadWriteDirection)
{
    rUmctl2.mrctrl0.b.MR_TYPE = moderegisterReadWriteDirection;
}

void HalDram_ConfigModeRegisterRank(DramModeRegisterRank_t moderegisterRank)
{
    rUmctl2.mrctrl0.b.MR_RANK = moderegisterRank;
}

void HalDram_ConfigModeRegisterCid(uint8_t value)
{
    rUmctl2.mrctrl0.b.MR_CID = value;
}

void HalDram_ConfigModeRegisterDeviceSelect(uint32_t value)
{
    rUmctl2.mrctrl2MrDeviceSel = value;
}

void HalDram_SetModeRegisterAddrAndData(DramModeRegisterAddr_t mrAddr, uint32_t value)
{
    rUmctl2.mrctrl0.b.MR_ADDR = mrAddr;
    rUmctl2.mrctrl1.all = value;
}

void HalDram_SetModeRegisterReadWriteTrigger(void)
{
    rUmctl2.mrctrl0.b.MR_WR = 1;
}

uint32_t HalDram_GetModeRegisterStatus(DramMrRWStatus_t mrStatusType)
{
    uint32_t status = 0;

    switch (mrStatusType)
    {
        case cSelectMrWriteBusy:
            status = rUmctl2.mrstat.b.MR_WR_BUSY;
            break;
        case cSelectPdaDone:
            status = rUmctl2.mrstat.b.PDA_DONE;
            break;
        default:
            break;
    }

    return status;
}

void HalDram_ConfigLowPwrFeature(DramLowPowerFatureType_t lpFeatureType, bool enable)
{
    switch (lpFeatureType)
    {
        case cSelfRefresh:
            rUmctl2.pwrctl.b.SELFREF_EN = (enable == true) ? 1 : 0;
            break;
        case cPowerDown:
            rUmctl2.pwrctl.b.POWERDOWN_EN = (enable == true) ? 1 : 0;
            break;
        case cDeepPowerDown:
            rUmctl2.pwrctl.b.DEEPPOWERDOWN_EN = (enable == true) ? 1 : 0;
            break;
        case cDfiDramClkDisable:
            rUmctl2.pwrctl.b.EN_DFI_DRAM_CLK_DISABLE = (enable == true) ? 1 : 0;
            break;
        case cMaxPowerSavingMode:
            rUmctl2.pwrctl.b.MPSM_EN = (enable == true) ? 1 : 0;
            break;
        case cSelfRefreshSW:
            rUmctl2.pwrctl.b.SELFREF_SW = (enable == true) ? 1 : 0;
            break;
        case cStarInSelfrefrsh:
            rUmctl2.pwrctl.b.STAY_IN_SELFREF = (enable == true) ? 1 : 0;
            break;
        case cCamDrainSelfrefresh:
            rUmctl2.pwrctl.b.DIS_CAM_DRAIN_SELFREF = (enable == true) ? 1 : 0;
            break;
        case cLpddr4SelfRefreshAllow:
            rUmctl2.pwrctl.b.LPDDR4_SR_ALLOWED = (enable == true) ? 1 : 0;
            break;
        case cHWLowPowerInterface:
            rUmctl2.hwlpctl.b.HW_LP_EN = (enable == true) ? 1 : 0;
            break;
        case cHWLowPOwerExitIdle:
            rUmctl2.hwlpctl.b.HW_LP_EXIT_IDLE_EN = (enable == true) ? 1 : 0;
            break;
        default:
            break;
    }
}

void HalDram_ConfigLowPowerTiming(DramLpTimingType_t lpTimingType, uint16_t value)
{
    switch (lpTimingType)
    {
        case cPowerDownTime:
            rUmctl2.pwrtmg.b.POWERDOWN_TO_X32 = value;
            break;
        case cDeepPowerDownTime:
            rUmctl2.pwrtmg.b.T_DPD_X4096 = value;
            break;
        case cSelfRefreshTime:
            rUmctl2.pwrtmg.b.SELFREF_TO_X32 = value;
            break;
        case cHWLowPowerIdleTime:
            rUmctl2.hwlpctl.b.HW_LP_IDLE_X32 = value;
            break;
        default:
            break;
    }
}

void HalDram_RefreshTimeValue(DramRefreshTimingType_t refreshTimeType, uint16_t value)
{
    switch (refreshTimeType)
    {
        case cRefresh_margin:
            rUmctl2.rfshctl0.b.REFRESH_MARGIN = value;
            break;
        case cRefresh_to_x1_x32:
            rUmctl2.rfshctl0.b.REFRESH_TO_X1_X32 = value;
            break;
        case cRefresh_brust:
            rUmctl2.rfshctl0.b.REFRESH_BURST = value;
            break;
        case cRefresh_Timer_0:
            rUmctl2.rfshctl1[0].b.REFRESH_TIMER0_START_VALUE_X32 = value;
            break;
        case cRefresh_Timer_1:
            rUmctl2.rfshctl1[0].b.REFRESH_TIMER1_START_VALUE_X32 = value;
            break;
        case cRefresh_Timer_2:
            rUmctl2.rfshctl1[1].b.REFRESH_TIMER0_START_VALUE_X32 = value;
            break;
        case cRefresh_Timer_3:
            rUmctl2.rfshctl1[1].b.REFRESH_TIMER1_START_VALUE_X32 = value;
            break;
        case cRefresh_Timer_lr:
            rUmctl2.rfshctl4.b.REFRESH_TIMER_LR_OFFSET_X32 = value;
            break;
        case cT_Rfc_Nom_x1_x32:
            rUmctl2.rfshtmg.b.T_RFC_NOM_X1_X32 = value;
            break;
        case cT_Rfc_Min:
            rUmctl2.rfshtmg.b.T_RFC_MIN = value;
            break;
        case cT_Rfc_Min_Dlr:
            rUmctl2.rfshtmg1.b.T_RFC_MIN_DLR = value;
            break;
        case cT_Pbr2pbr:
            rUmctl2.rfshtmg1.b.T_PBR2PBR = value;
            break;
        default:
            break;
    }
}

void HalDram_RefreshBankSelect(DramRefreshBankType_t refreshBankType)
{
    rUmctl2.rfshctl0.b.PER_BANK_REFRESH = refreshBankType;
}

void HalDram_RefreshNominalRegValue(DramRefreshNominalReg_t refreshNominalRegType)
{
    rUmctl2.rfshtmg.b.T_RFC_NOM_X1_SEL = refreshNominalRegType;
}

void HalDram_RefreshLpddr3Trefbw(bool enable)
{
    rUmctl2.rfshtmg.b.LPDDR3_TREFBW_EN = (enable == true) ? 1 : 0;
}

void HalDram_InitialModeRegisterValue(DramInitialModeRegisterType_t initialModeRegisterType, uint16_t value)
{
    switch (initialModeRegisterType)
    {
        case cModeRegister1:
            rUmctl2.init3[0].b.MR = value;
            break;
        case cModeRegister2:
            rUmctl2.init3[0].b.EMR = value;
            break;
        case cModeRegister3:
            rUmctl2.init3[1].b.MR = value;
            break;
        case cModeRegister11:
            rUmctl2.init6[0].b.MR = value;
            break;
        case cModeRegister12:
            rUmctl2.init6[0].b.EMR = value;
            break;
        case cModeRegister13:
            rUmctl2.init3[1].b.EMR = value;
            break;
        case cModeRegister14:
            rUmctl2.init6[1].b.EMR = value;
            break;
        case cModeRegister22:
            rUmctl2.init6[1].b.MR = value;
            break;
        default:
            break;
    }
}

void HalDram_InitialTiming(DramInitialTimingType_t initialTimingType, uint16_t value)
{
    switch (initialTimingType)
    {
        case cPost_Cke_x1024:
            rUmctl2.init0.b.POST_CKE_X1024 = value;
            break;
        case cPre_Cke_x1024:
            rUmctl2.init0.b.PRE_CKE_X1024 = value;
            break;
        case cMin_Stable_Clock_x1:
            rUmctl2.init2.b.MIN_STABLE_CLOCK_X1 = value;
            break;
        case cDram_Rstn_x1024:
            rUmctl2.init1.b.DRAM_RSTN_X1024 = value;
            break;
        case cIdle_Ater_Reset_x32:
            rUmctl2.init2.b.IDLE_AFTER_RESET_X32 = value;
            break;
        case cPre_Ocd_x32:
            rUmctl2.init1.b.PRE_OCD_X32 = value;
            break;
        case cDev_Zqinit_x32:
            rUmctl2.init5.b.DEV_ZQINIT_X32 = value;
            break;
        case cMax_Auto_Init_x1024:
            rUmctl2.init5.b.MAX_AUTO_INIT_X1024 = value;
            break;
        default:
            break;
    }
}

void HalDram_InitialSkipConfig(DramInitialSkipType_t dramInitialSkipType)
{
    rUmctl2.init0.b.SKIP_DRAM_INIT = dramInitialSkipType;
}
#endif

void HalDram_WriteModeReg(uint32_t addr, uint32_t data, DramType_t type)
{
    while (rUmctl2.mrstat.b.MR_WR_BUSY == 1);    // MR_WR_BUSY, 1=Busy, 0=SOC can initiate Mode Register Write

    rUmctl2.mrctrl1.b.MR_DATA = 0x0;            // Clear Data
    rUmctl2.mrctrl0.b.MR_TYPE = 0;              // Set to 0 for MR Write

    if (type == cDramDdr4)
    {
        rUmctl2.mrctrl0.b.MR_ADDR = addr;       // Address (Don't Care for LPDDR 2/3/4)
        rUmctl2.mrctrl1.b.MR_DATA = data;       // Data
        rUmctl2.mrctrl0.b.MR_RANK = 0x1;        // Rank
    }
    else if (type == cDramLpddr4)
    {
        rUmctl2.mrctrl1.b.MR_DATA = (addr << 8) | data; // Address (For LPDDR 2/3/4) Bits[15:8]-MR Address Bits[7:0]-MR Data
        rUmctl2.mrctrl0.b.MR_RANK = 0x5;        // Rank
    }

    rUmctl2.mrctrl0.b.MR_WR = 0x1;              // Initiate MRR

    while (rUmctl2.mrstat.b.MR_WR_BUSY == 1);    // MR_WR_BUSY, 1=Busy, 0=SOC can initiate Mode Register Write
}

void HalDram_DllReset(void)
{
    // Assert DLL Reset, wait 1 cycle, Deassert and then wait for 512 cycles
    rDfi.dphyDllCtrl0.b.DLL_RESET = 1;
    rDfi.dphyDllCtrl0.b.DLL_RESET = 0;

    // Wait for DLL lock
    while (rDfi.dphyDllCtrl0.b.DLL_LOCK == 0)
    {
        /// Wait until DLL locked
    }

    // Assert DLL_UPDT_EN=1, wait 17 cycle and then deassert it.
    rDfi.dphyDllCtrl0.b.DLL_UPDT_EN = 1;
    HalCpu_DelayUsec(50);
    rDfi.dphyDllCtrl0.b.DLL_UPDT_EN = 0;
}

uint32_t HalDram_DqsPulse(uint8_t byte)
{
    uint32_t regVal;

    /// Toggle DQS twice consecutively due to DRAM may or may not capture first Rising edge of DQS
    rDfi.dphyPhyUser0.b.WL_DQS_PULSE = 1;       // Generate DQS Pulse on PHY_Configuration
    HalCpu_DelayLoop(50);

    /// After tWLO < 20 ns, DRAM will send the captured clock level on all the DQ bits within each byte lane.
    /// Read DQ status from DDR PHY (0x70) detecting 0->1 pulse
    regVal = rDfi.dphyWlCtrl0.b.WL_DQ_OUT;
    regVal = (regVal >> byte) & 1;

    return regVal;
}

uint32_t HalDram_GetAdDelay(uint32_t cs)
{
    uint32_t temp = (uint32_t) (&rDfi.dphyAd0DlyCtrl.all);
    volatile DphyAd0DlyCtrl_t* pAdDlY;
    uint32_t ad = 0;

    if (cs <= 3)
    {
        pAdDlY = (volatile DphyAd0DlyCtrl_t*) temp + cs;
        ad = pAdDlY->b.AD0_DLY;
    }

    return ad;
}

uint32_t HalDram_GetAdcDelay(uint32_t cs)
{
    uint32_t temp = (uint32_t) (&rDfi.dphyAd0DlyCtrl.all);
    volatile DphyAd0DlyCtrl_t* pAdDlY;
    uint32_t adc = 0;

    if (cs <= 3)
    {
        pAdDlY = (volatile DphyAd0DlyCtrl_t*)temp + cs;
        adc = pAdDlY->b.AD0C_DLY;
    }

    return adc;
}

void HalDram_SetAdDelay(uint32_t cs, uint32_t dly)
{
    uint32_t temp = (uint32_t) (&rDfi.dphyAd0DlyCtrl.all);
    volatile DphyAd0DlyCtrl_t* pAdDlY;

    if (cs <= 3)
    {
        pAdDlY = (volatile DphyAd0DlyCtrl_t*) temp + cs;
        pAdDlY->b.AD0_DLY = dly;

        HalCpu_DelayUsec(250);
    }
}

void HalDram_SetAdcDelay(uint32_t cs, uint32_t dly)
{
    uint32_t temp = (uint32_t) (&rDfi.dphyAd0DlyCtrl.all);
    volatile DphyAd0DlyCtrl_t* pAdDlY;

    if (cs <= 3)
    {
        pAdDlY = (volatile DphyAd0DlyCtrl_t*) temp + cs;
        pAdDlY->b.AD0C_DLY = dly;

        HalCpu_DelayUsec(250);
    }
}

uint32_t HalDram_GetCaDelay(uint32_t caLine)
{
    uint32_t temp = (uint32_t) (&rDfi.dphyCa0DlyCtrl[0]);
    volatile DphyCa0DlyCtrl_t* pCaDlY;
    uint32_t ca = 0;

    pCaDlY = (volatile DphyCa0DlyCtrl_t*) temp + (caLine / 2);

    if (caLine % 2 == 0)
    {
        ca = pCaDlY->b.CA_DLY;
    }
    else
    {
        ca = pCaDlY->b.CA_DLY_NCA;
    }

    return ca;
}

uint32_t HalDram_GetCacDelay(uint32_t caLine)
{
    uint32_t temp = (uint32_t) (&rDfi.dphyCa0DlyCtrl[0]);
    volatile DphyCa0DlyCtrl_t* pCaDlY;
    uint32_t cac = 0;

    pCaDlY = (volatile DphyCa0DlyCtrl_t*) temp + (caLine / 2);

    if (caLine % 2 == 0)
    {
        cac = pCaDlY->b.CAC_DLY;
    }
    else
    {
        cac = pCaDlY->b.CAC_DLY_NCA;
    }

    return cac;
}

void HalDram_SetCaDelay(uint32_t caLine, uint32_t dly)
{
    uint32_t temp = (uint32_t) (&rDfi.dphyCa0DlyCtrl[0]);
    volatile DphyCa0DlyCtrl_t* pCaDlY;

    pCaDlY = (volatile DphyCa0DlyCtrl_t*) temp + (caLine / 2);

    if (caLine % 2 == 0)
    {
        pCaDlY->b.CA_DLY = dly;
    }
    else
    {
        pCaDlY->b.CA_DLY_NCA = dly;
    }

    HalCpu_DelayUsec(250);

}

void HalDram_SetCacDelay(uint32_t caLine, uint32_t dly)
{
    uint32_t temp = (uint32_t) (&rDfi.dphyCa0DlyCtrl[0]);
    volatile DphyCa0DlyCtrl_t* pCaDlY;

    pCaDlY = (volatile DphyCa0DlyCtrl_t*) temp + (caLine / 2);

    if (caLine % 2 == 0)
    {
        pCaDlY->b.CAC_DLY = dly;
    }
    else
    {
        pCaDlY->b.CAC_DLY_NCA = dly;
    }

    HalCpu_DelayUsec(250);

}

uint32_t HalDram_GetCkDelay(uint32_t ckLine)
{
    volatile DphyCk0DlyCtrl_t* pCkDlY;
    uint32_t ck = 0;

    switch (ckLine)
    {
        case 0:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[0].all);
            break;

        case 1:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[0].all);
            break;

        case 2:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[1].all);
            break;

        case 3:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[1].all);
            break;

        case 4:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[0].all);
            break;

        case 5:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[0].all);
            break;

        case 6:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[1].all);
            break;

        case 7:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[1].all);
            break;

        case 8:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[2].all);
            break;

        case 9:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[2].all);
            break;

        default:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[0].all);
            break;
    }

    if (ckLine % 2 == 0)
    {
        ck = pCkDlY->b.CK_DLY;
    }
    else
    {
        ck = pCkDlY->b.CK_DLY_NEXT;
    }

    return ck;
}

uint32_t HalDram_GetCkcDelay(uint32_t ckLine)
{
    volatile DphyCk0DlyCtrl_t* pCkDlY;
    uint32_t ckc = 0;

    switch (ckLine)
    {
        case 0:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[0].all);
            break;

        case 1:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[0].all);
            break;

        case 2:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[1].all);
            break;

        case 3:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[1].all);
            break;

        case 4:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[0].all);
            break;

        case 5:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[0].all);
            break;

        case 6:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[1].all);
            break;

        case 7:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[1].all);
            break;

        case 8:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[2].all);
            break;

        case 9:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[2].all);
            break;

        default:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[0].all);
            break;
    }

    if (ckLine % 2 == 0)
    {
        ckc = pCkDlY->b.CKC_DLY;
    }
    else
    {
        ckc = pCkDlY->b.CKC_DLY_NEXT;
    }

    return ckc;
}

void HalDram_SetCkDelay(uint32_t ckLine, uint32_t dly)
{
    volatile DphyCk0DlyCtrl_t* pCkDlY;

    switch (ckLine)
    {
        case 0:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[0].all);
            break;

        case 1:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[0].all);
            break;

        case 2:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[1].all);
            break;

        case 3:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[1].all);
            break;

        case 4:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[0].all);
            break;

        case 5:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[0].all);
            break;

        case 6:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[1].all);
            break;

        case 7:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[1].all);
            break;

        case 8:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[2].all);
            break;

        case 9:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[2].all);
            break;

        default:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[0].all);
            break;
    }

    if (ckLine % 2 == 0)
    {
        pCkDlY->b.CK_DLY = dly;
    }
    else
    {
        pCkDlY->b.CK_DLY_NEXT = dly;
    }
}

void HalDram_SetCkcDelay(uint32_t ckLine, uint32_t dly)
{
    volatile DphyCk0DlyCtrl_t* pCkDlY;

    switch (ckLine)
    {
        case 0:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[0].all);
            break;

        case 1:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[0].all);
            break;

        case 2:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[1].all);
            break;

        case 3:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[1].all);
            break;

        case 4:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[0].all);
            break;

        case 5:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[0].all);
            break;

        case 6:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[1].all);
            break;

        case 7:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[1].all);
            break;
        case 8:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[2].all);
            break;

        case 9:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyDfiCtrl76[2].all);
            break;

        default:
            pCkDlY = (DphyCk0DlyCtrl_t*) (&rDfi.dphyCk0DlyCtrl[0].all);
            break;
    }

    if (ckLine % 2 == 0)
    {
        pCkDlY->b.CKC_DLY = dly;
    }
    else
    {
        pCkDlY->b.CKC_DLY_NEXT = dly;
    }
}

uint32_t HalDram_GetQsDly(uint32_t byte)
{
    volatile DphyQs0DlyCtrl_t* pQsDlyCtrl;
    uint32_t qs = 0;

    pQsDlyCtrl = rDfi.dphyQs0DlyCtrl;

    if (byte == 0)
    {
        qs = pQsDlyCtrl[0].b.QS_DLY;
    }
    if (byte == 1)
    {
        qs = pQsDlyCtrl[0].b.QS_DLY_NB;
    }
    if (byte == 2)
    {
        qs = pQsDlyCtrl[1].b.QS_DLY;
    }
    if (byte == 3)
    {
        qs = pQsDlyCtrl[1].b.QS_DLY_NB;
    }
    if (byte == 4)
    {
        qs = pQsDlyCtrl[2].b.QS_DLY;
    }
    if (byte == 5)
    {
        qs = pQsDlyCtrl[2].b.QS_DLY_NB;
    }
    if (byte == 6)
    {
        qs = pQsDlyCtrl[3].b.QS_DLY;
    }
    if (byte == 7)
    {
        qs = pQsDlyCtrl[3].b.QS_DLY_NB;
    }
    if (byte == 8)
    {
        qs = pQsDlyCtrl[4].b.QS_DLY;
    }

    return qs;
}

uint32_t HalDram_GetQscDly(uint32_t byte)
{
    volatile DphyQs0DlyCtrl_t* pQsDlyCtrl;
    uint32_t qsc = 0;

    pQsDlyCtrl = rDfi.dphyQs0DlyCtrl;

    if (byte == 0)
    {
        qsc = pQsDlyCtrl[0].b.QSC_DLY;
    }
    if (byte == 1)
    {
        qsc = pQsDlyCtrl[0].b.QSC_DLY_NB;
    }
    if (byte == 2)
    {
        qsc = pQsDlyCtrl[1].b.QSC_DLY;
    }
    if (byte == 3)
    {
        qsc = pQsDlyCtrl[1].b.QSC_DLY_NB;
    }
    if (byte == 4)
    {
        qsc = pQsDlyCtrl[2].b.QSC_DLY;
    }
    if (byte == 5)
    {
        qsc = pQsDlyCtrl[2].b.QSC_DLY_NB;
    }
    if (byte == 6)
    {
        qsc = pQsDlyCtrl[3].b.QSC_DLY;
    }
    if (byte == 7)
    {
        qsc = pQsDlyCtrl[3].b.QSC_DLY_NB;
    }
    if (byte == 8)
    {
        qsc = pQsDlyCtrl[4].b.QSC_DLY;
    }

    return qsc;
}

void HalDram_SetQsDly(uint32_t byte, uint32_t qs)
{
    volatile DphyQs0DlyCtrl_t* pQsDlyCtrl;

    pQsDlyCtrl = rDfi.dphyQs0DlyCtrl;

    if (byte == 0)
    {
        pQsDlyCtrl[0].b.QS_DLY = qs;
    }
    if (byte == 1)
    {
        pQsDlyCtrl[0].b.QS_DLY_NB = qs;
    }
    if (byte == 2)
    {
        pQsDlyCtrl[1].b.QS_DLY = qs;
    }
    if (byte == 3)
    {
        pQsDlyCtrl[1].b.QS_DLY_NB = qs;
    }
    if (byte == 4)
    {
        pQsDlyCtrl[2].b.QS_DLY = qs;
    }
    if (byte == 5)
    {
        pQsDlyCtrl[2].b.QS_DLY_NB = qs;
    }
    if (byte == 6)
    {
        pQsDlyCtrl[3].b.QS_DLY = qs;
    }
    if (byte == 7)
    {
        pQsDlyCtrl[3].b.QS_DLY_NB = qs;
    }
    if (byte == 8)
    {
        pQsDlyCtrl[4].b.QS_DLY = qs;
    }
    HalCpu_DelayUsec(250);
}

void HalDram_SetQscDly(uint32_t byte, uint32_t qsc)
{
    volatile DphyQs0DlyCtrl_t* pQsDlyCtrl;

    pQsDlyCtrl = rDfi.dphyQs0DlyCtrl;

    if (byte == 0)
    {
        pQsDlyCtrl[0].b.QSC_DLY = qsc;
    }
    if (byte == 1)
    {
        pQsDlyCtrl[0].b.QSC_DLY_NB = qsc;
    }
    if (byte == 2)
    {
        pQsDlyCtrl[1].b.QSC_DLY = qsc;
    }
    if (byte == 3)
    {
        pQsDlyCtrl[1].b.QSC_DLY_NB = qsc;
    }
    if (byte == 4)
    {
        pQsDlyCtrl[2].b.QSC_DLY = qsc;
    }
    if (byte == 5)
    {
        pQsDlyCtrl[2].b.QSC_DLY_NB = qsc;
    }
    if (byte == 6)
    {
        pQsDlyCtrl[3].b.QSC_DLY = qsc;
    }
    if (byte == 7)
    {
        pQsDlyCtrl[3].b.QSC_DLY_NB = qsc;
    }
    if (byte == 8)
    {
        pQsDlyCtrl[4].b.QSC_DLY = qsc;
    }
    HalCpu_DelayUsec(250);
}

void HalDram_GetDll(uint8_t byte, uint32_t *phsel0, uint32_t *phsel1)
{
    if (byte == 0)
    {
        *phsel0 = rDfi.dphyDll0Ctrl[0].b.DLL_PHSEL0;
        *phsel1 = rDfi.dphyDll0Ctrl[0].b.DLL_PHSEL1;
    }
    if (byte == 1)
    {
        *phsel0 = rDfi.dphyDll0Ctrl[0].b.DLL_PHSEL0_NB ;
        *phsel1 = rDfi.dphyDll0Ctrl[0].b.DLL_PHSEL1_NB;
    }
    if (byte == 2)
    {
        *phsel0 = rDfi.dphyDll0Ctrl[1].b.DLL_PHSEL0;
        *phsel1 = rDfi.dphyDll0Ctrl[1].b.DLL_PHSEL1;
    }
    if (byte == 3)
    {
        *phsel0 = rDfi.dphyDll0Ctrl[1].b.DLL_PHSEL0_NB;
        *phsel1 = rDfi.dphyDll0Ctrl[1].b.DLL_PHSEL1_NB;
    }
    if (byte == 4)
    {
        *phsel0 = rDfi.dphyDll0Ctrl[2].b.DLL_PHSEL0;
        *phsel1 = rDfi.dphyDll0Ctrl[2].b.DLL_PHSEL1;
    }
    if (byte == 5)
    {
        *phsel0 = rDfi.dphyDll0Ctrl[2].b.DLL_PHSEL0_NB;
        *phsel1 = rDfi.dphyDll0Ctrl[2].b.DLL_PHSEL1_NB;
    }
    if (byte == 6)
    {
        *phsel0 = rDfi.dphyDll0Ctrl[3].b.DLL_PHSEL0;
        *phsel1 = rDfi.dphyDll0Ctrl[3].b.DLL_PHSEL1;
    }
    if (byte == 7)
    {
        *phsel0 = rDfi.dphyDll0Ctrl[3].b.DLL_PHSEL0_NB;
        *phsel1 = rDfi.dphyDll0Ctrl[3].b.DLL_PHSEL1_NB;
    }

    if (byte == 8)
    {
        *phsel0 = rDfi.dphyDll0Ctrl[4].b.DLL_PHSEL0_NB;
        *phsel1 = rDfi.dphyDll0Ctrl[4].b.DLL_PHSEL1_NB;
    }
}

void HalDram_SetDll(uint8_t byte, uint32_t phsel0, uint32_t phsel1)
{
    if (byte == 0)
    {
        rDfi.dphyDll0Ctrl[0].b.DLL_PHSEL0 = phsel0;
        rDfi.dphyDll0Ctrl[0].b.DLL_PHSEL1 = phsel1;
    }
    if (byte == 1)
    {
        rDfi.dphyDll0Ctrl[0].b.DLL_PHSEL0_NB = phsel0;
        rDfi.dphyDll0Ctrl[0].b.DLL_PHSEL1_NB = phsel1;
    }
    if (byte == 2)
    {
        rDfi.dphyDll0Ctrl[1].b.DLL_PHSEL0 = phsel0;
        rDfi.dphyDll0Ctrl[1].b.DLL_PHSEL1 = phsel1;
    }
    if (byte == 3)
    {
        rDfi.dphyDll0Ctrl[1].b.DLL_PHSEL0_NB = phsel0;
        rDfi.dphyDll0Ctrl[1].b.DLL_PHSEL1_NB = phsel1;
    }
    if (byte == 4)
    {
        rDfi.dphyDll0Ctrl[2].b.DLL_PHSEL0 = phsel0;
        rDfi.dphyDll0Ctrl[2].b.DLL_PHSEL1 = phsel1;
    }
    if (byte == 5)
    {
        rDfi.dphyDll0Ctrl[2].b.DLL_PHSEL0_NB = phsel0;
        rDfi.dphyDll0Ctrl[2].b.DLL_PHSEL1_NB = phsel1;
    }
    if (byte == 6)
    {
        rDfi.dphyDll0Ctrl[3].b.DLL_PHSEL0 = phsel0;
        rDfi.dphyDll0Ctrl[3].b.DLL_PHSEL1 = phsel1;
    }
    if (byte == 7)
    {
        rDfi.dphyDll0Ctrl[3].b.DLL_PHSEL0_NB = phsel0;
        rDfi.dphyDll0Ctrl[3].b.DLL_PHSEL1_NB = phsel1;
    }

    if (byte == 8)
    {
        rDfi.dphyDll0Ctrl[4].b.DLL_PHSEL0 = phsel0;
        rDfi.dphyDll0Ctrl[4].b.DLL_PHSEL1 = phsel1;
    }

    HalDram_DllReset();
}

uint32_t HalDram_GetDq(uint32_t byte)
{
    uint32_t dq = 0;

    rDfi.dphyDqnByteSel.b.DQN_BYTE_SEL = byte;
    dq = rDfi.dphyDqnWdmDly.b.DMD_WDQDLY;

    return dq;
}

uint32_t HalDram_GetDqc(uint32_t byte)
{
    uint32_t dqc = 0;

    rDfi.dphyDqnByteSel.b.DQN_BYTE_SEL = byte;
    dqc = rDfi.dphyDqnWdmDly.b.DMC_WDQDLY;

    return dqc;
}

void HalDram_SetDq(uint32_t byte, uint32_t dq)
{
    rDfi.dphyDqnByteSel.b.DQN_BYTE_SEL = byte;

    rDfi.dphyDqnWdq0Dly[0].b.DQ0D_WDQDLY = dq;
    rDfi.dphyDqnWdq0Dly[0].b.DQ1D_WDQDLY = dq;
    rDfi.dphyDqnWdq0Dly[1].b.DQ0D_WDQDLY = dq;
    rDfi.dphyDqnWdq0Dly[1].b.DQ1D_WDQDLY = dq;
    rDfi.dphyDqnWdq0Dly[2].b.DQ0D_WDQDLY = dq;
    rDfi.dphyDqnWdq0Dly[2].b.DQ1D_WDQDLY = dq;
    rDfi.dphyDqnWdq0Dly[3].b.DQ0D_WDQDLY = dq;
    rDfi.dphyDqnWdq0Dly[3].b.DQ1D_WDQDLY = dq;

    rDfi.dphyDqnWdmDly.b.DMD_WDQDLY = dq;
}

void HalDram_SetDqc(uint32_t byte, uint32_t dqc)
{
    rDfi.dphyDqnByteSel.b.DQN_BYTE_SEL = byte;

    rDfi.dphyDqnWdq0Dly[0].b.DQ0C_WDQDLY = dqc;
    rDfi.dphyDqnWdq0Dly[0].b.DQ1C_WDQDLY = dqc;
    rDfi.dphyDqnWdq0Dly[1].b.DQ0C_WDQDLY = dqc;
    rDfi.dphyDqnWdq0Dly[1].b.DQ1C_WDQDLY = dqc;
    rDfi.dphyDqnWdq0Dly[2].b.DQ0C_WDQDLY = dqc;
    rDfi.dphyDqnWdq0Dly[2].b.DQ1C_WDQDLY = dqc;
    rDfi.dphyDqnWdq0Dly[3].b.DQ0C_WDQDLY = dqc;
    rDfi.dphyDqnWdq0Dly[3].b.DQ1C_WDQDLY = dqc;

    rDfi.dphyDqnWdmDly.b.DMC_WDQDLY = dqc;
}

void HalDram_SetWriteDelay(uint32_t delay)
{
    rDfi.dphyAd0DlyCtrl.b.AD0_DLY = delay;
    rDfi.dphyAd0DlyCtrl.b.AD0C_DLY = delay;
}

uint32_t HalDram_GetWriteDelay()
{
    return rDfi.dphyAd0DlyCtrl.b.AD0_DLY;
}

void HalDram_SetVref(uint32_t vref)
{
    rDfi.dphyVrefCtrl0.b.VDAC_VREF_CTRL = vref;
}

uint32_t HalDram_GetVref()
{
    return rDfi.dphyVrefCtrl0.b.VDAC_VREF_CTRL;
}

uint32_t HalDram_GetVendor()
{
    Dram_Vendor_t vendor;
    vendor = ((HalApb_GetGpioInputValue(4) << 1) | (HalApb_GetGpioInputValue(5)));
    return vendor;
}

uint64_t HalDram_BitDecodeInner(uint32_t tmpBM, uint8_t* map)
{
    uint32_t bitNum = 0;
    uint64_t decoded = 0;

    while (tmpBM)
    {
        bitNum = (31 - __clz(tmpBM));

        //D_PRINTF("tmpBM|0x%X, bitNum|%d, map|%d\n", tmpBM, bitNum, map[bitNum]);
        decoded |= 1<<map[bitNum];

        tmpBM &= ~(0xFFFFFFFF << (bitNum & 0x1F));  // temp clear last bitNum
    }

    //D_PRINTF("decoded|0x%X\n\n", decoded);

    return decoded;
}

IDS_CODE uint64_t HalDram_BitDecode(bool isCorrError)
{
                   //8GB & 16GB Dram remap
                   //0     1     2     3     4     5     6     7     8     9     10    11    12    13    14    15    16    17
    uint8_t row[] = {0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0xFF };
    uint8_t col[] = {0xFF, 0xFF, 0x02, 0x0A, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0B, 0xFF, 0xFF };
    uint8_t bk[]  = {0x0C, 0x0D, 0xFF };
    uint8_t bg[]  = {0x03, 0x04 };
    uint8_t cs[]  = {0xFF, 0xFF };

    uint64_t decoded = 0;

    if (isCorrError)
    {
        decoded |= HalDram_BitDecodeInner(rUmctl2.ecccaddr0.b.ECC_CORR_ROW, row);
        decoded |= HalDram_BitDecodeInner(rUmctl2.ecccaddr1.b.ECC_CORR_COL, col);
        decoded |= HalDram_BitDecodeInner(rUmctl2.ecccaddr1.b.ECC_CORR_BANK, bk);
        decoded |= HalDram_BitDecodeInner(rUmctl2.ecccaddr1.b.ECC_CORR_BG, bg);
        #if (DEBUGDUMP_ENABLE == TRUE)
        smDebugFeature.oneBitErrAddrH = U64_TO_U32_H(decoded + DRAM_HAL_PHY_START_ADDR);
        smDebugFeature.oneBitErrAddrL = U64_TO_U32_L(decoded + DRAM_HAL_PHY_START_ADDR);
        #endif
    }
    else
    {
        decoded |= HalDram_BitDecodeInner(rUmctl2.eccuaddr0.b.ECC_UNCORR_ROW, row);
        decoded |= HalDram_BitDecodeInner(rUmctl2.eccuaddr1.b.ECC_UNCORR_COL, col);
        decoded |= HalDram_BitDecodeInner(rUmctl2.eccuaddr1.b.ECC_UNCORR_BANK, bk);
        decoded |= HalDram_BitDecodeInner(rUmctl2.eccuaddr1.b.ECC_UNCORR_BG, bg);
        #if (DEBUGDUMP_ENABLE == TRUE)
        smDebugFeature.twoBitErrAddrH = U64_TO_U32_H(decoded + DRAM_HAL_PHY_START_ADDR);
        smDebugFeature.twoBitErrAddrL = U64_TO_U32_L(decoded + DRAM_HAL_PHY_START_ADDR);
        #endif
    }

    decoded = decoded << 3;
    // D_PRINTF("[DRAM] decoded(%d) |0x%02X_%X\n", isCorrError, U64_TO_U32_H(decoded), U64_TO_U32_L(decoded));
    D_PRINTF("[DRAM] decoded(%d) |0x%02X_%X\n", isCorrError, U64_TO_U32_H(decoded + DRAM_HAL_PHY_START_ADDR), U64_TO_U32_L(decoded + DRAM_HAL_PHY_START_ADDR));
    // if (U64_TO_U32_H(decoded) || U64_TO_U32_L(decoded))
    return decoded;
}

uint8_t HalDram_GetTimingMode(void)
{
    return rUmctl2.mstr.b.EN_2T_TIMING_MODE;
}

DRAM_CODE void HalDram_DPDramInfo(DPDramInfo_t* dpdram)
{
    dpdram->ddr_type         = rDfi.dphyDfiCtrl0.b.DDR_TYPE;
    dpdram->burst_rdwr       = rUmctl2.mstr.b.BURST_RDWR;
    dpdram->active_ranks     = rUmctl2.mstr.b.ACTIVE_RANKS;
    dpdram->device_config    = rUmctl2.mstr.b.DEVICE_CONFIG;
    dpdram->selfref_to_x32   = rUmctl2.pwrtmg.b.SELFREF_TO_X32;
    dpdram->selfref_en       = rUmctl2.pwrctl.b.SELFREF_EN;
    dpdram->powerDown_en     = rUmctl2.pwrctl.b.POWERDOWN_EN;
    dpdram->deepPowerDown_en = rUmctl2.pwrctl.b.DEEPPOWERDOWN_EN;
    dpdram->mr0_init         = rUmctl2.init3[0].b.MR;
    dpdram->mr1_init         = rUmctl2.init3[0].b.EMR;
    dpdram->mr2_init         = rUmctl2.init3[1].b.MR;
    dpdram->mr3_init         = rUmctl2.init3[1].b.EMR;
    dpdram->mr4_init         = rUmctl2.init5.b.DEV_ZQINIT_X32;
    dpdram->mr5_init         = rUmctl2.init6[0].b.MR;
    dpdram->mr6_init         = rUmctl2.init6[0].b.EMR;
    dpdram->idle_after_reset_x32 = rUmctl2.init2.b.IDLE_AFTER_RESET_X32;
    dpdram->min_stable_clock_x1  = rUmctl2.init2.b.MIN_STABLE_CLOCK_X1;
    dpdram->max_rank_rd          = rUmctl2.rankctl.b.MAX_RANK_RD;
    dpdram->diff_rank_rd_gap     = rUmctl2.rankctl.b.DIFF_RANK_RD_GAP;
    dpdram->diff_rank_wr_gap     = rUmctl2.rankctl.b.DIFF_RANK_WR_GAP;
    dpdram->max_rank_wr          = rUmctl2.rankctl.b.MAX_RANK_WR;
    dpdram->ras_min              = rUmctl2.dramtmg0.b.T_RAS_MIN;
    dpdram->ras_max              = rUmctl2.dramtmg0.b.T_RAS_MAX;
    dpdram->faw                  = rUmctl2.dramtmg0.b.T_FAW;
    dpdram->wr2pre               = rUmctl2.dramtmg0.b.WR2PRE;
    dpdram->t_rc                 = rUmctl2.dramtmg1.b.T_RC;
    dpdram->rd2pre               = rUmctl2.dramtmg1.b.RD2PRE;
    dpdram->t_xp                 = rUmctl2.dramtmg1.b.T_XP;
    dpdram->wr2rd                = rUmctl2.dramtmg2.b.WR2RD;
    dpdram->rd2wr                = rUmctl2.dramtmg2.b.RD2WR;
    dpdram->readlatency          = rDfi.dphyDfiCtrl0.b.RDLAT;
    dpdram->writelatency         = rDfi.dphyDfiCtrl0.b.WRDELAY;
    dpdram->t_mod                = rUmctl2.dramtmg3.b.T_MOD;
    dpdram->t_mrd                = rUmctl2.dramtmg3.b.T_MRD;
    dpdram->t_mrw                = rUmctl2.dramtmg3.b.T_MRW;
    dpdram->t_rp                 = rUmctl2.dramtmg4.b.T_RP;
    dpdram->t_rrd                = rUmctl2.dramtmg4.b.T_RRD;
    dpdram->t_ccd                = rUmctl2.dramtmg4.b.T_CCD;
    dpdram->t_cke                = rUmctl2.dramtmg5.b.T_CKE;
    dpdram->t_rcd                = rUmctl2.dramtmg4.b.T_RCD;
    dpdram->t_ckesr              = rUmctl2.dramtmg5.b.T_CKESR;
    dpdram->t_cksre              = rUmctl2.dramtmg5.b.T_CKSRE;
    dpdram->t_cksrx              = rUmctl2.dramtmg5.b.T_CKSRX;
    dpdram->t_ckcsx              = rUmctl2.dramtmg6.b.T_CKCSX;
    dpdram->t_ckdpdx             = rUmctl2.dramtmg6.b.T_CKDPDX;
    dpdram->t_ckdpde             = rUmctl2.dramtmg6.b.T_CKDPDE;
    dpdram->t_ckpdx              = rUmctl2.dramtmg7.b.T_CKPDX;
    dpdram->t_ckpde              = rUmctl2.dramtmg7.b.T_CKPDE;
    dpdram->wr2rd_s              = rUmctl2.dramtmg9.b.WR2RD_S;
    dpdram->t_rrd_s              = rUmctl2.dramtmg9.b.T_RRD_S;
    dpdram->t_ccd_s              = rUmctl2.dramtmg9.b.T_CCD_S;
    dpdram->tgear_hold           = rUmctl2.dramtmg10.b.T_GEAR_HOLD;
    dpdram->tgear_setup          = rUmctl2.dramtmg10.b.T_GEAR_SETUP;
    dpdram->tcmd_gear            = rUmctl2.dramtmg10.b.T_CMD_GEAR;
    dpdram->tsync_gear           = rUmctl2.dramtmg10.b.T_SYNC_GEAR;
    dpdram->t_ckmpe              = rUmctl2.dramtmg11.b.T_CKMPE;
    dpdram->t_mpx_s              = rUmctl2.dramtmg11.b.T_MPX_S;
    dpdram->t_mpx_lh             = rUmctl2.dramtmg11.b.T_MPX_LH;
    dpdram->t_mrd_pda            = rUmctl2.dramtmg12.b.T_MRD_PDA;
    dpdram->t_cmdcke             = rUmctl2.dramtmg12.b.T_CMDCKE;
    dpdram->t_wr_mpr             = rUmctl2.dramtmg12.b.T_WR_MPR;
    dpdram->t_ppd                = rUmctl2.dramtmg13.b.T_PPD;
    dpdram->t_ccd_mw             = rUmctl2.dramtmg13.b.T_CCD_MW;
    dpdram->dfi_tphy_wrlat       = rUmctl2.dfitmg0.b.DFI_TPHY_WRLAT;
    dpdram->addrmap_cs_bit0      = rUmctl2.addrmap0.b.ADDRMAP_CS_BIT0;
    dpdram->addrmap_cs_bit1      = rUmctl2.addrmap0.b.ADDRMAP_CS_BIT1;
    dpdram->addrmap_bank_b0      = rUmctl2.addrmap1.b.ADDRMAP_BANK_B0;
    dpdram->addrmap_bank_b1      = rUmctl2.addrmap1.b.ADDRMAP_BANK_B1;
    dpdram->addrmap_bank_b2      = rUmctl2.addrmap1.b.ADDRMAP_BANK_B2;
    dpdram->addrmap_col_b2       = rUmctl2.addrmap2.b.ADDRMAP_COL_B2;
    dpdram->addrmap_col_b3       = rUmctl2.addrmap2.b.ADDRMAP_COL_B3;
    dpdram->addrmap_col_b4       = rUmctl2.addrmap2.b.ADDRMAP_COL_B4;
    dpdram->addrmap_col_b5       = rUmctl2.addrmap2.b.ADDRMAP_COL_B5;
    dpdram->addrmap_col_b6       = rUmctl2.addrmap3.b.ADDRMAP_COL_B6;
    dpdram->addrmap_col_b7       = rUmctl2.addrmap3.b.ADDRMAP_COL_B7;
    dpdram->addrmap_col_b8       = rUmctl2.addrmap3.b.ADDRMAP_COL_B8;
    dpdram->addrmap_col_b9       = rUmctl2.addrmap3.b.ADDRMAP_COL_B9;
    dpdram->addrmap_col_b10      = rUmctl2.addrmap4.b.ADDRMAP_CS_BIT0;
    dpdram->addrmap_col_b11      = rUmctl2.addrmap4.b.ADDRMAP_CS_BIT1;
    dpdram->addrmap_row_b0       = rUmctl2.addrmap5.b.ADDRMAP_ROW_B6;
    dpdram->addrmap_row_b1       = rUmctl2.addrmap5.b.ADDRMAP_ROW_B7;
    dpdram->addrmap_row_b2_10    = rUmctl2.addrmap5.b.ADDRMAP_ROW_B8;
    dpdram->addrmap_row_b11      = rUmctl2.addrmap5.b.ADDRMAP_ROW_B9;
    dpdram->addrmap_row_b12      = rUmctl2.addrmap6.b.ADDRMAP_ROW_B12;
    dpdram->addrmap_row_b13      = rUmctl2.addrmap6.b.ADDRMAP_ROW_B13;
    dpdram->addrmap_row_b14      = rUmctl2.addrmap6.b.ADDRMAP_ROW_B14;
    dpdram->addrmap_row_b15      = rUmctl2.addrmap6.b.ADDRMAP_ROW_B15;
    dpdram->addrmap_row_b16      = rUmctl2.addrmap7.b.ADDRMAP_ROW_B16;
    dpdram->addrmap_row_b17      = rUmctl2.addrmap7.b.ADDRMAP_ROW_B17;
    dpdram->addrmap_bg_b0        = rUmctl2.addrmap8.b.ADDRMAP_BG_B0;
    dpdram->addrmap_bg_b1        = rUmctl2.addrmap8.b.ADDRMAP_BG_B1;
    dpdram->addrmap_row_b10      = rUmctl2.addrmap11.b.ADDRMAP_ROW_B10;
    dpdram->rd_odt_delay         = rUmctl2.odtcfg.b.RD_ODT_DELAY;
    dpdram->rd_odt_hold          = rUmctl2.odtcfg.b.RD_ODT_HOLD;
    dpdram->wr_odt_delay         = rUmctl2.odtcfg.b.WR_ODT_DELAY;
    dpdram->wr_odt_hold          = rUmctl2.odtcfg.b.WR_ODT_HOLD;
    dpdram->rank0_wr_odt         = rUmctl2.odtmap.b.RANK0_WR_ODT;
    dpdram->rank0_rd_odt         = rUmctl2.odtmap.b.RANK0_RD_ODT;
    dpdram->rank1_wr_odt         = rUmctl2.odtmap.b.RANK1_WR_ODT;
    dpdram->rank1_rd_odt         = rUmctl2.odtmap.b.RANK1_RD_ODT;
    dpdram->rank2_wr_odt         = rUmctl2.odtmap.b.RANK2_WR_ODT;
    dpdram->rank2_rd_odt         = rUmctl2.odtmap.b.RANK2_RD_ODT;
    dpdram->rank3_wr_odt         = rUmctl2.odtmap.b.RANK3_WR_ODT;
    dpdram->rank3_rd_odt         = rUmctl2.odtmap.b.RANK3_RD_ODT;
    dpdram->vdac_vref_rnge       = rDfi.dphyVrefCtrl0.b.VDAC_VREF_RNGE;
    dpdram->vdac_vref_ctrl       = rDfi.dphyVrefCtrl0.b.VDAC_VREF_CTRL;
    dpdram->dq_zptrm             = rDfi.dphyDqPadCtrl2.b.DQ_ZPTRM;
    dpdram->dq_zntrm             = rDfi.dphyDqPadCtrl2.b.DQ_ZNTRM;
    dpdram->dq_zpdrv             = rDfi.dphyDqPadCtrl2.b.DQ_ZPDRV;
    dpdram->dq_zndrv             = rDfi.dphyDqPadCtrl2.b.DQ_ZNDRV;
    dpdram->ck_zpdrv             = rDfi.dphyCkPadCtrl2.b.CK_ZPDRV;
    dpdram->ck_zndrv             = rDfi.dphyCkPadCtrl2.b.CK_ZNDRV;
    dpdram->adcm_zptrm           = rDfi.dphyAdcmPadCtrl2.b.ADCM_ZPTRM;
    dpdram->adcm_zntrm           = rDfi.dphyAdcmPadCtrl2.b.ADCM_ZNTRM;
    dpdram->adcm_zpdrv           = rDfi.dphyAdcmPadCtrl2.b.ADCM_ZPDRV;
    dpdram->adcm_zndrv           = rDfi.dphyAdcmPadCtrl2.b.ADCM_ZNDRV;
}

uint16_t HalDram_GetBitErrCnt (bool getCorrCnt)
{
    if (getCorrCnt) return rUmctl2.eccerrcnt.b.ECC_CORR_ERR_CNT;

    return rUmctl2.eccerrcnt.b.ECC_UNCORR_ERR_CNT;
}

void HalDram_ClrBitErrCnt (bool clrCorrCnt)
{
    if (clrCorrCnt)
    {
        rUmctl2.eccctl.b.ECC_CORR_ERR_CNT_CLR = 1;
    }
    else
    {
        rUmctl2.eccctl.b.ECC_UNCORR_ERR_CNT_CLR = 1;
    }
}

void HalDram_GetAllDfiReg(HalDFIData_t *dfiData)
{
    uint32_t delay;
    DphyDqnWdq0Dly_t *dqnWdq;

    dfiData->timingmode = (uint32_t)HalDram_GetTimingMode();
    // dfiData->CAwindows[2] = ;
    dfiData->DPHY_CK0_DELAY = rDfi.dphyCk0DlyCtrl[0].all;
    dfiData->DPHY_CK1_DELAY = rDfi.dphyCk0DlyCtrl[1].all;
    dfiData->DPHY_AD0_DELAY = rDfi.dphyAd0DlyCtrl.all;

    dfiData->DPHY_CA0_DELAY = rDfi.dphyCa0DlyCtrl[0].all;
    dfiData->DPHY_CA1_DELAY = rDfi.dphyCa0DlyCtrl[1].all;
    dfiData->DPHY_CA2_DELAY = rDfi.dphyCa0DlyCtrl[2].all;
    dfiData->DPHY_CA3_DELAY = rDfi.dphyCa0DlyCtrl[3].all;
    dfiData->DPHY_CA4_DELAY = rDfi.dphyCa0DlyCtrl[4].all;

    dfiData->DPHY_QS0_DELAY = rDfi.dphyQs0DlyCtrl[0].all;
    dfiData->DPHY_QS1_DELAY = rDfi.dphyQs0DlyCtrl[1].all;
    dfiData->DPHY_QS2_DELAY = rDfi.dphyQs0DlyCtrl[2].all;
    dfiData->DPHY_QS3_DELAY = rDfi.dphyQs0DlyCtrl[3].all;
    dfiData->DPHY_QS4_DELAY = rDfi.dphyQs0DlyCtrl[4].all;

    dfiData->DPHY_VERF_CTRL0 = rDfi.dphyVrefCtrl0.all;
    dfiData->DPHY_APB = rDfi.dphyApbCtrl0.all;
    dfiData->DPHY_VERF_CTRL3 = rDfi.dphyVrefCtrl3.all;

    dfiData->DPHY_DLL0 = rDfi.dphyDll0Ctrl[0].all;
    dfiData->DPHY_DLL1 = rDfi.dphyDll0Ctrl[1].all;
    dfiData->DPHY_DLL2 = rDfi.dphyDll0Ctrl[2].all;
    dfiData->DPHY_DLL3 = rDfi.dphyDll0Ctrl[3].all;
    dfiData->DPHY_DLL4 = rDfi.dphyDll0Ctrl[4].all;

    for (uint32_t byte = 0; byte < MAX_BYTES + 1; byte++)
    {
        delay = HalDram_GetDqc(byte);
        dfiData->byte[byte].b.DQN_WDM = delay;
        memcpy(&dfiData->byte[byte], (void *)rDfi.dphyDqnWdq0Dly, sizeof(DphyDqnWdq0Dly_t));
    }
}

void HalDram_SetDllVregSel(uint8_t value)
{
    rDfi.dphyDllVregCtrl.b.DLL_VREG_SEL   = value;
    rDfi.dphyDllVregCtrl1.b.DLL_VREG_SEL1 = value;
    rDfi.dphyDllVregCtrl1.b.DLL_VREG_SEL2 = value;
}

void HalDram_GetDllVregSel(uint8_t* dllVregSel, uint8_t* dllVregSel1, uint8_t* dllVregSel2)
{
    *dllVregSel  = (uint8_t) rDfi.dphyDllVregCtrl.b.DLL_VREG_SEL;
    *dllVregSel1 = (uint8_t) rDfi.dphyDllVregCtrl1.b.DLL_VREG_SEL1;
    *dllVregSel2 = (uint8_t) rDfi.dphyDllVregCtrl1.b.DLL_VREG_SEL2;
}


/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
