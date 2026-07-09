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
* @file HalPciePhy.c
*
* The Pcie Phy module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "RegApb.h"
#include "RegPmu.h"
#include "RegPhyWrapper.h"
#include "HalPciePhy.h"
#include "HalPcieLink.h"
#include "RegPciePhyTop.h"
#include "MrvlGen.h"
#include "HalTimer.h"
#include "HalCpu.h"
#include "DeviceProperty.h"
#include "MemoryMapShared.h"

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
#define MCU_MEM_OFFSET          0x10000
#define CMN_XDATA_OFFSET        0xE000
#define LANE_XDATA_OFFSET       0x6000

#define REG32_READ(x)           (* (volatile uint32_t*) (x))
#define REG32_WRITE(x, v)       (* (volatile uint32_t*) (x) = (uint32_t) (v))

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
static Error_t NonBurstDownloadMcuFw(PciePhyImageAttr_t const* pPciePhyImageAttr, PciePort_t phyId);
static Error_t NonBurstDownloadCommonXData(PciePhyImageAttr_t const* pPciePhyImageAttr, PciePort_t phyId);
static Error_t NonBurstDownloadLaneXData(PciePhyImageAttr_t const* pPciePhyImageAttr, PciePort_t phyId);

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
/**
 *   @brief Pcie dual port  phy one time init
 *
 *   @param[in]  pPciePhyImageAttr       pointer to pcie phy image attribute value
 *
 *   @return     error code              cEcNoError: Pcie phy one time init success
 *                                       cEcError: Pcie phy one time init fail
 */
DRAM_CODE Error_t HalPcie_Phyx2OnetimeInit(int phy, const PciePhyImageAttr_t* pPciePhyImageAttr)
{
    Error_t error = cEcNoError;
    uint32_t phyBase = (uint32_t)(&rPciePhyTop[phy]);
    uint32_t reg;

    if (NULL == phyBase)
    {
        //printf("wrong instance\r\n");
        return cEcError;
    }

    /*
     *  Step 1 - Program the LANE START, BREAK and MASTER for both PHYs
     *  Vail silicon connects PHY lane 1 to MAC lane 0, disable broadcast and set lane 1
     * to program the master/break/start
     * Clear broadcast mode = 0
     */

    rPciePhyTop[phy].commonSystem.b.BROADCAST = 0;

    if (cPciePort0 == phy)
    {
        rPciePhyTop[phy].commonSystem.b.LANE_SEL_2_0 = 1U;
    }
    else
    {
        rPciePhyTop[phy].commonSystem.b.LANE_SEL_2_0 = 0;
    }
    // PHY 0 - LANE_MASTER = 1, LANE_BREAK = 0, LANE_START = 1
    rPciePhyTop[phy].clockSourceHigh.b.MODE_PIPE4_IF_LANE  = 1U;
    //rPHY->clockSourceHigh.b.CFG_LANE_TURN_OFF_DIS_LANE = 1;
    rPciePhyTop[phy].clockSourceHigh.b.LANE_MASTER_LANE     = 1U;
    rPciePhyTop[phy].clockSourceHigh.b.LANE_BREAK_LANE      = 0;
    rPciePhyTop[phy].clockSourceHigh.b.LANE_START_LANE      = 1U;

    if (cPciePort0 == phy)
    {
        rPciePhyTop[phy].commonSystem.b.LANE_SEL_2_0 = 0; //program back to lane 0
    }
    else
    {
        rPciePhyTop[phy].commonSystem.b.LANE_SEL_2_0 = 1U;
    }
    rPciePhyTop[phy].clockSourceHigh.b.MODE_PIPE4_IF_LANE  = 1U;
    //rPHY->clockSourceHigh.b.CFG_LANE_TURN_OFF_DIS_LANE = 1;
    rPciePhyTop[phy].clockSourceHigh.b.LANE_START_LANE      = 0;
    rPciePhyTop[phy].clockSourceHigh.b.LANE_MASTER_LANE    = 0;
    rPciePhyTop[phy].clockSourceHigh.b.LANE_BREAK_LANE     = 1U;

    if (cPciePort0 == phy)
    {
        rPciePhyTop[phy].commonTest0.b.DIG_INT_RSVD0_15_0 = 1U;
    }
    /*
     * Step 2 - Set broadcast mode
     */
    rPciePhyTop[phy].commonSystem.b.BROADCAST = 1U;

    /*
     * Step 3 - MCU lanes disabled
     */
    rPciePhyTop[phy].mcuCmnControlRegister0.b.MCU_EN_CMN = 0;
    rPciePhyTop[phy].mcuCmnControlRegister0.b.MCU_EN_LANE0 = 0;
    rPciePhyTop[phy].mcuCmnControlRegister0.b.MCU_EN_LANE1 = 0;

    /*
     * Step 4 - Pin direct access enable
     */
    if (cPciePort0 == phy) //phy0
    {
        rPhyWrapper.ctrl1P0.b.DIRECT_ACCESS_EN_P0 = 1U;
    }
    else //phy1
    {
        rPhyWrapper.ctrl1P1.b.DIRECT_ACCESS_EN_P0 = 1U;
    }
    HalCpu_DelayMsec(1);

    /*
     * Step 5 - download MCU FW
     */
    error = NonBurstDownloadMcuFw(pPciePhyImageAttr, phy);
    if (cEcNoError != error)
    {
        return error;
    }

    /*
     * Step 6 - download common xDATA
     */
    error = NonBurstDownloadCommonXData(pPciePhyImageAttr, phy);
    if (cEcNoError != error)
    {
        return error;
    }

    /*
     * Step 6 - download lane xDATA
     */
    error = NonBurstDownloadLaneXData(pPciePhyImageAttr, phy);
    if (cEcNoError != error)
    {
        return error;
    }

    /*
     * Step 7 - Pin direct access disable
     */
    if (cPciePort0 == phy) //phy0
    {
        rPhyWrapper.ctrl1P0.b.DIRECT_ACCESS_EN_P0 = 0;
    }
    else //phy=1
    {
        rPhyWrapper.ctrl1P1.b.DIRECT_ACCESS_EN_P0 = 0;
    }
    HalCpu_DelayMsec(1);

    /*
     * Step 8.a - Beacon divider
     *
     */
    rPciePhyTop[phy].speedControlCommonRegister1.b.BEACON_DIVIDER_1_0 = 1U;
    rPciePhyTop[phy].powerControlTxLaneRegister2.b.CNT_INI_LANE_7_0 = 0xC7;

    /*
     * Step 8.b - MCU frequency
     *
     */
    rPciePhyTop[phy].mcuCfg1.b.MCU_FREQ_15_0 = 0x190; //400MHz

    /*
     * Step 9 - Enable Lane 0 & 1
     */
    rPciePhyTop[phy].clockGenCmnReg1.b.EN_CMN = 1U;
    rPciePhyTop[phy].clockGenCmnReg1.b.EN_LANE0 = 1U;
    rPciePhyTop[phy].clockGenCmnReg1.b.EN_LANE1 = 1U;

    /*
     * Step 10 - PIN_PHY_MODE = 0x3 for PCIe
     */
    if (cPciePort0 == phy) //phy0
    {
        rPhyWrapper.ctrl0P0.b.PHY_MODE_P0 = 3U;
    }
    else //phy=1
    {
        rPhyWrapper.ctrl0P1.b.PHY_MODE_P0 = 3U;
    }

    /*
     * Step 11 - REFCLK selection
     */
    rPciePhyTop[phy].powerControlCommonRegister1.b.REFCLK_SEL = 1U;

    /*
     * Step 12 - Program CFG_BAL_WEIGHT_LANE[47:42] = 0x30
     */
    rPciePhyTop[phy].blockAlignmentBadBlockWeight.b.CFG_BAL_WEIGHT_LANE_47_42 = 0x30;

    /*
     * Step 13 - PIN_PHY_MODE
     */
    rPciePhyTop[phy].commonSystem.b.PHY_MODE_2_0 = 3U;

    /*
     * Step 14 - PHY_GEN_MAX (32G)
     */
    rPciePhyTop[phy].calibrationCfg8.b.PHY_GEN_MAX_3_0 = 4U;

    /*
     * Step 15 - Pipe spec version 4.4.1
     */
    rPciePhyTop[phy].laneEqualization16gCfg0.b.CFG_PRESET_INDEX_SEL_LANE = 1U;
    rPciePhyTop[phy].protocolCfg0.b.CFG_PIPE_MSG_BUS_PROTOCOL_SEL_LANE = 1U;

    /*
     * Step 16 - PIPE4_EN
     */
    rPciePhyTop[phy].trainInterfaceConfig.b.PIPE4_EN = 1U;

    /*
     * Step 17 - CFG_RC_EP_LANE EP:0, RC:1
     */
    rPciePhyTop[phy].laneEqualizationCfg0.b.CFG_PHY_RC_EP_LANE = 0;

    /*
     * Step 18 - CFG_CLK_SRC_MSK
     */
    rPciePhyTop[phy].clockSourceLow.b.CFG_CLK_SRC_MASK_LANE = 1U;

    /*
     * Step 19 - DET_BYPASS_LANE
     */
    rPciePhyTop[phy].rxDataPathRegiser.b.DET_BYPASS_LANE = 1U;

    /*
     * Step 20 - LINK_TRAIN_MODE_LANE (GEN>=GEN3)
     */
    rPciePhyTop[phy].txTrainControlLane.b.LINK_TRAIN_MODE_LANE = 1U;

    /*
     * Step 21 - Analog Idle Sync Enable
     */
    rPciePhyTop[phy].powerControlTxLaneRegister1.b.ANA_IDLE_SYNC_EN_LANE = 1U;

    /*
     * Step 22 - RX EQ training control
     */
    rPciePhyTop[phy].laneCfg4.b.CFG_RX_EQ_CTRL_LANE = 1U;

    /*
     * Step 23 - Support force x1 mode from MAC
     */

    /*
     * Step 24 - Configuration 0
     */
    rPciePhyTop[phy].datapathAndSymbolAlignmentCfg.b.CFG_TXELECIDLE_ASSERT_LANE = 0;
    rPciePhyTop[phy].datapathAndSymbolAlignmentCfg.b.CFG_GEN1_TXELECIDLE_DLY_LANE_1_0 = 0;

    rPciePhyTop[phy].commonSystem.b.SLAVE_ALIGN_REFCLK_FM_SIDE_A = 1U; // clock source alignment reference clock source from lane1
    rPciePhyTop[phy].mcuCfg0.b.MASTER_MCU_SEL_7_0 = 1U;  // Master MCU is lane1
    rPciePhyTop[phy].clockSourceLow.b.CFG_USE_ALIGN_CLK_LANE = 1U;   // Lane align clock enable

    rPciePhyTop[phy].commonSystem.b.ANA_CMN_PHY_X2_MASTER_EN_1_0 = 0x3;

    /*
     * Step 25 - Configuration
     */
    rPciePhyTop[phy].commonSystem.b.PHY_ALIGN_OFF = 1U; //
    rPciePhyTop[phy].commonSystem.b.MASTER_PHY_EN = 1U; //MASTER_PHY_EN for PHY 0
    rPciePhyTop[phy].commonSystem.b.PHY_CONFIG_1_0 = 0; //PHY0, use own PLL, don't send out PLL clock
    rPciePhyTop[phy].analogRegister25.b.TX_TXCLK_ALIGN_EN_LANE = 0;
    rPciePhyTop[phy].clockSourceLow.b.CFG_USE_LANE_ALIGN_RDY_LANE = 0;
    rPciePhyTop[phy].clockSourceLow.b.BUNDLE_PLL_RDY_LANE = 1U;
    rPciePhyTop[phy].clockSourceLow.b.PLL_READY_DLY_LANE_2_0 = 0x7;

    REG32_WRITE(phyBase+0x8348, (REG32_READ(phyBase+0x8348) | 1)); //for 12nm //register not in header file

    /*
     * Step 26 - Tx and Rx impedance
     */
    REG32_WRITE(phyBase + 0x8228, (REG32_READ(phyBase + 0x8228) & 0xFFFFFFE3));
    REG32_WRITE(phyBase + 0x8204, (REG32_READ(phyBase + 0x8204) & 0xFFFFFFE3));

    /*
     * Step 27 - Gen3\Gen4 CDR
     */
    //Gen3 CDR
//  REG32_WRITE(phyBase + 0x6CC8, REG32_READ(phyBase + 0x6CC8) & 0xFFFFF0F0 | 0x00000202); //Note: change from 5.0
    REG32_WRITE(phyBase + 0x6CC8, 0x02020202); //Note: change from 5.0

    //Gen4 CDR
    REG32_WRITE(phyBase + 0x6D18, (REG32_READ(phyBase + 0x6D18) & 0xFFFFF0F0) | 0x00000303);
    REG32_WRITE(phyBase + 0x6D14, (REG32_READ(phyBase + 0x6D14) & 0xF8F8FFFF) | 0x01010000);

    //Note: change from 5.0
    //Gen5 Rx setting
    REG32_WRITE(phyBase + 0x6D68, 0x04040303);

    /*
     * Step 28 - TxDetectRx parameters
     */
    reg = REG32_READ(phyBase+0x0250); //register not in header file
    reg &= ~(0x3 << 2);
    reg |= (0x2 << 2);
    REG32_WRITE(phyBase+0x0250, reg);

    reg = REG32_READ(phyBase+0x2000); //register not in header file
    reg &= ~(0x7 << 11);
    reg |= (0x1 << 11);
    REG32_WRITE(phyBase+0x2000, reg);

    /*
     * Step 29 - Keep PCLK running in hot-reset
     */
    //NON-STOP PCLK running
    rPciePhyTop[phy].laneSystemControl.b.RESET_CORE_FM_PIPE_LANE = 1U;
    rPciePhyTop[phy].resetAndClockControl.b.MODE_CORE_CLK_CTRL_LANE = 1U;
    rPciePhyTop[phy].resetAndClockControl.b.MODE_P3_OSC_PCLK_EN_LANE = 1U;

    /*
     * Step 30 - REFCLK detection during L1.1\L1.2 & L1.CLKREQ
     */
    //Note: change from 2.0.0
    rPciePhyTop[phy].comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl.b.CFG_FREE_OSC_SEL_LANE = 1U;

    rPciePhyTop[phy].comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl.b.REFCLK_RESTORE_DLY_LANE_5_0 = 0x3F;
    rPciePhyTop[phy].comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl.b.CFG_REFCLK_DET_TYPE_LANE = 1U;
    rPciePhyTop[phy].powerControlCommonRegister1.all =rPciePhyTop[phy].powerControlCommonRegister1.all | (1<<6);
    //rPHY->comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl.b.OSC_COUNT_SCALE_LANE_2_0 = 4;
    rPciePhyTop[phy].pmAndDatapathClockControlOverride.b.LOW_FREQ_PERIOD_MAX_LANE_6_0 = 0x19;
    rPciePhyTop[phy].pmAndDatapathClockControlOverride.b.LOW_FREQ_PERIOD_MIN_LANE_6_0 = 0xD;

    /*
     * Step 31 - FOM mode settings
     */
    //Disable TRx training for Gen3 & Gen4
    reg = REG32_READ(phyBase + 0xE6C4); //register not in header file
    //reg &= ~(0x7<<13); //G3 Tx traning disable //Note: change from 2.0.0
    reg &= ~(0x7 << 10); //G4 Tx traning disable
    REG32_WRITE(phyBase + 0xE6C4, reg);

    /*
     * Step 32 - SRNS settings
     */

    //Note: change from 5.0
    //Gen2 PLL icp_ring_pion_rate
    reg = REG32_READ(phyBase + 0xE27C);
    reg &= ~(0xF);
    reg |= (0xE);
    REG32_WRITE(phyBase + 0xE27C, reg);

    reg = (REG32_READ(phyBase + 0x8290) & (~(0x7<<2)));
    REG32_WRITE(phyBase + 0x8290, reg);

    /*
     * Step 33 - PIPE_SFT_RESET
     */
    rPciePhyTop[phy].resetAndClockControl.b.PIPE_SFT_RESET_LANE = 0;

    /*
     * Step 34 - MCU Enable Lanes
     */
    rPciePhyTop[phy].mcuCmnControlRegister0.b.MCU_EN_CMN = 0;
    rPciePhyTop[phy].mcuCmnControlRegister0.b.MCU_EN_LANE0 = 1U;
    rPciePhyTop[phy].mcuCmnControlRegister0.b.MCU_EN_LANE1 = 1U;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Pcie phy one time init

    @param[in]  pPciePhyImageAttr       pointer to pcie phy image attribute value

    @return     error code           cEcNoError: Pcie phy one time init success
                                     cEcError: Pcie phy one time init fail
**/
//-----------------------------------------------------------------------------
// DRAM_CODE Error_t HalPcie_PhyOneTimeInit(const PciePhyImageAttr_t* pPciePhyImageAttr)
Error_t HalPcie_PhyOneTimeInit(const PciePhyImageAttr_t* pPciePhyImageAttr)
{
    Error_t error = cEcNoError;
    uint32_t value = 0;
    uint32_t phy0RegBaseAddr = (uint32_t)(&rPciePhyTop[cPciePort0]);
    uint32_t phy1RegBaseAddr = (uint32_t)(&rPciePhyTop[cPciePort1]);

	#if 1  // Device property
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    DeviceProperty_t* pDeviceproperty;
    #endif

    //Step 1 - Program the LANE START, BREAK and MASTER for both PHYs
    //Bravera SC5 silicon connects PHY lane 1 to MAC lane 0, disable broadcast and set lane 1
    //to program the master/break/start

    //Clear broadcast mode = 0
    rPciePhyTop[0].commonSystem.b.BROADCAST = 0;
    rPciePhyTop[1].commonSystem.b.BROADCAST = 0;

    rPciePhyTop[0].commonSystem.b.LANE_SEL_2_0 = (pPciePhyImageAttr->pciePortType == cPcieDualPort) ? 1:0; //TBD: need to check on silicon
    rPciePhyTop[1].commonSystem.b.LANE_SEL_2_0 = 0;         // Lane0_Phy1 = Lane1

    // PHY 0 - LANE_MASTER = 1, LANE_BREAK = 0, LANE_START = 1

    rPciePhyTop[0].clockSourceHigh.b.MODE_PIPE4_IF_LANE = 1;
    //rPciePhyTop[0].clockSourceHigh.b.CFG_LANE_TURN_OFF_DIS_LANE = 1;
    rPciePhyTop[0].clockSourceHigh.b.LANE_START_LANE    = 0;
    rPciePhyTop[0].clockSourceHigh.b.LANE_MASTER_LANE   = 0;
    rPciePhyTop[0].clockSourceHigh.b.LANE_BREAK_LANE    = 0;
    rPciePhyTop[1].clockSourceHigh.b.MODE_PIPE4_IF_LANE = 1;
    //rPciePhyTop[1].clockSourceHigh.b.CFG_LANE_TURN_OFF_DIS_LANE = 1;
    rPciePhyTop[1].clockSourceHigh.b.LANE_START_LANE    = 0;
    rPciePhyTop[1].clockSourceHigh.b.LANE_MASTER_LANE   = 0;
    rPciePhyTop[1].clockSourceHigh.b.LANE_BREAK_LANE    = 0;

    rPciePhyTop[0].commonSystem.b.LANE_SEL_2_0 = (pPciePhyImageAttr->pciePortType == cPcieDualPort) ? 0:1; //program back to lane 0 //TBD: need to check on silicon
    rPciePhyTop[1].commonSystem.b.LANE_SEL_2_0 = 1;         // Lane1_Phy1 = Lane0

    rPciePhyTop[0].clockSourceHigh.b.MODE_PIPE4_IF_LANE   = 1;

    //rPciePhyTop[0].clockSourceHigh.b.CFG_LANE_TURN_OFF_DIS_LANE = 1;
    rPciePhyTop[0].clockSourceHigh.b.LANE_START_LANE  = 1;
    rPciePhyTop[0].clockSourceHigh.b.LANE_MASTER_LANE = 1;
    rPciePhyTop[0].clockSourceHigh.b.LANE_BREAK_LANE  = 0;

    rPciePhyTop[1].clockSourceHigh.b.MODE_PIPE4_IF_LANE = 1;
//    if(pPciePhyImageAttr->pciePortType == cPcieSinglePort)
//    {
//        rPciePhyTop[1].clockSourceHigh.b.CFG_LANE_TURN_OFF_DIS_LANE = 1;
//    }
    rPciePhyTop[1].clockSourceHigh.b.LANE_START_LANE    = 0;
    rPciePhyTop[1].clockSourceHigh.b.LANE_MASTER_LANE   = 0;
    rPciePhyTop[1].clockSourceHigh.b.LANE_BREAK_LANE    = 1;

//    if(pPciePhyImageAttr->pciePortType == cPcieSinglePort)
//    {
//        rPciePhyTop[0].commonSystem.b.LANE_SEL_2_0 = 0;      // Lane1_Phy0 = Lane0
//        rPciePhyTop[1].commonSystem.b.LANE_SEL_2_0 = 0;      // Lane1_Phy1 = Lane0
//    }

    //Step 2 - Set broadcast mode, remove if set by default
    rPciePhyTop[0].commonSystem.b.BROADCAST = 1;
    rPciePhyTop[1].commonSystem.b.BROADCAST = 1;

    //Step 3 - MCU lanes disabled
    rPciePhyTop[0].mcuCmnControlRegister0.b.MCU_EN_CMN   = 0;
    rPciePhyTop[0].mcuCmnControlRegister0.b.MCU_EN_LANE0 = 0;
    rPciePhyTop[0].mcuCmnControlRegister0.b.MCU_EN_LANE1 = 0;
    rPciePhyTop[1].mcuCmnControlRegister0.b.MCU_EN_CMN   = 0;
    rPciePhyTop[1].mcuCmnControlRegister0.b.MCU_EN_LANE0 = 0;
    rPciePhyTop[1].mcuCmnControlRegister0.b.MCU_EN_LANE1 = 0;

    //Step 4 - Pin direct access enable
    rPhyWrapper.ctrl1P0.b.DIRECT_ACCESS_EN_P0 = 1;
    rPhyWrapper.ctrl1P1.b.DIRECT_ACCESS_EN_P0 = 1;

    //check - how much delay is required
    //HalTimer_DelayMsec(1);
    HalCpu_DelayMsec(1);

    //Step 5 - download MCU FW
    if ((error = NonBurstDownloadMcuFw(pPciePhyImageAttr, cPciePort0)) != cEcNoError)
    {
        return error;
    }

    if ((error = NonBurstDownloadMcuFw(pPciePhyImageAttr, cPciePort1)) != cEcNoError)
    {
        return error;
    }

    //Step 6 - download common xDATA
    if ((error = NonBurstDownloadCommonXData(pPciePhyImageAttr,  cPciePort0)) !=cEcNoError)
    {
        return error;
    }

    if ((error = NonBurstDownloadCommonXData(pPciePhyImageAttr,  cPciePort1)) !=cEcNoError)
    {
        return error;
    }

    //Step 6 - download lane xDATA
    if ((error = NonBurstDownloadLaneXData(pPciePhyImageAttr, cPciePort0)) !=cEcNoError)
    {
        return error;
    }

    if ((error = NonBurstDownloadLaneXData(pPciePhyImageAttr, cPciePort1)) !=cEcNoError)
    {
        return error;
    }

    //Step 7 - Pin direct access disable
    rPhyWrapper.ctrl1P0.b.DIRECT_ACCESS_EN_P0 = 0;
    rPhyWrapper.ctrl1P1.b.DIRECT_ACCESS_EN_P0 = 0;

    //check - how much delay is required
    //HalTimer_DelayMsec(1);
    HalCpu_DelayMsec(1);

    //Step 8.a - Beacon divider
    rPciePhyTop[0].speedControlCommonRegister1.b.BEACON_DIVIDER_1_0 = 1; //Check value: kgupta
    rPciePhyTop[0].powerControlTxLaneRegister2.b.CNT_INI_LANE_7_0 = 0xC7; //Check value: kgupta
    rPciePhyTop[1].speedControlCommonRegister1.b.BEACON_DIVIDER_1_0 = 1;//3; //Check value: kgupta
    rPciePhyTop[1].powerControlTxLaneRegister2.b.CNT_INI_LANE_7_0 = 0xC7;//107;//0x52; //Check value: kgupta

    //Step 8.b - MCU frequency
    rPciePhyTop[0].mcuCfg1.b.MCU_FREQ_15_0 = 0x190; //400MHz
    rPciePhyTop[1].mcuCfg1.b.MCU_FREQ_15_0 = 0x190; //400MHz

    //Step 9 - Enable Lane 0 & 1
    rPciePhyTop[0].clockGenCmnReg1.b.EN_CMN = 1;
    rPciePhyTop[0].clockGenCmnReg1.b.EN_LANE0 = 1;
    rPciePhyTop[0].clockGenCmnReg1.b.EN_LANE1 = 1;
    rPciePhyTop[1].clockGenCmnReg1.b.EN_CMN = 1;
    rPciePhyTop[1].clockGenCmnReg1.b.EN_LANE0 = 1;
    rPciePhyTop[1].clockGenCmnReg1.b.EN_LANE1 = 1;

    //Step 10 - PIN_PHY_MODE = 0x3 for PCIe
    rPhyWrapper.ctrl0P0.b.PHY_MODE_P0 = 3;
    rPhyWrapper.ctrl0P1.b.PHY_MODE_P0 = 3;

    //Step 11 - REFCLK selection
    rPciePhyTop[0].powerControlCommonRegister1.b.REFCLK_SEL = 1;
    rPciePhyTop[1].powerControlCommonRegister1.b.REFCLK_SEL = 1;

//    //PIN_REFCLK_SEL = 0x3 to select correct REFCLK source group2
//    rPhyWrapper.ctrl0P0.b.REFCLK_SEL_P0 = 1;
//    rPhyWrapper.ctrl0P1.b.REFCLK_SEL_P0 = 1;

    //Step 12 - Program CFG_BAL_WEIGHT_LANE[47:42] = 0x30
    rPciePhyTop[0].blockAlignmentBadBlockWeight.b.CFG_BAL_WEIGHT_LANE_47_42 = 0x30;
    rPciePhyTop[1].blockAlignmentBadBlockWeight.b.CFG_BAL_WEIGHT_LANE_47_42 = 0x30;

//    //PIN_REF_FREF_SEL = 0x5 for reference clock frequency = 100Mhz
//    rPhyWrapper.ctrl0P0.b.REF_FREF_SEL_P0 = 5;
//    rPhyWrapper.ctrl0P1.b.REF_FREF_SEL_P0 = 5;

    //Step 13 - PIN_PHY_MODE
    rPciePhyTop[0].commonSystem.b.PHY_MODE_2_0 = 3;
    rPciePhyTop[1].commonSystem.b.PHY_MODE_2_0 = 3;

    //Step 14 - PHY_GEN_MAX (32G)
    rPciePhyTop[0].calibrationCfg8.b.PHY_GEN_MAX_3_0 = 4;
    rPciePhyTop[1].calibrationCfg8.b.PHY_GEN_MAX_3_0 = 4;

//    //CFG_USE_MAX_PLL_RATE_LANE = 0 to have the PLL run at a lower frequency and lower bit rate
//    if(pPciePhyImageAttr->pciePortType == cPcieDualPort)
//    {
//        rPciePhyTop[0].laneCfg0.b.CFG_USE_MAX_PLL_RATE_LANE = 0;
//        rPciePhyTop[1].laneCfg0.b.CFG_USE_MAX_PLL_RATE_LANE = 0;
//    }

    //Step 15 - Pipe spec version 4.4.1
    rPciePhyTop[0].laneEqualization16gCfg0.b.CFG_PRESET_INDEX_SEL_LANE = 1;
    rPciePhyTop[0].protocolCfg0.b.CFG_PIPE_MSG_BUS_PROTOCOL_SEL_LANE = 1;
    rPciePhyTop[1].laneEqualization16gCfg0.b.CFG_PRESET_INDEX_SEL_LANE = 1;
    rPciePhyTop[1].protocolCfg0.b.CFG_PIPE_MSG_BUS_PROTOCOL_SEL_LANE = 1;

    //Step 16 - PIPE4_EN, MODE_PIPE4_IF
    rPciePhyTop[0].trainInterfaceConfig.b.PIPE4_EN = 1;
    rPciePhyTop[1].trainInterfaceConfig.b.PIPE4_EN = 1;

    //Step 17 - CFG_RC_EP_LANE EP:0, RC:1
    rPciePhyTop[0].laneEqualizationCfg0.b.CFG_PHY_RC_EP_LANE = 0;
    rPciePhyTop[1].laneEqualizationCfg0.b.CFG_PHY_RC_EP_LANE = 0;

    //Step 18 - CFG_CLK_SRC_MSK
    rPciePhyTop[0].clockSourceLow.b.CFG_CLK_SRC_MASK_LANE = 1;
    rPciePhyTop[1].clockSourceLow.b.CFG_CLK_SRC_MASK_LANE = 1;

    //Step 19 - DET_BYPASS_LANE
    rPciePhyTop[0].rxDataPathRegiser.b.DET_BYPASS_LANE = 1;
    rPciePhyTop[1].rxDataPathRegiser.b.DET_BYPASS_LANE = 1;

    //Step 20 - LINK_TRAIN_MODE_LANE (GEN>=GEN3)
    rPciePhyTop[0].txTrainControlLane.b.LINK_TRAIN_MODE_LANE = 1;
    rPciePhyTop[1].txTrainControlLane.b.LINK_TRAIN_MODE_LANE = 1;

    //Step 21 - Analog Idle Sync Enable
    rPciePhyTop[0].powerControlTxLaneRegister1.b.ANA_IDLE_SYNC_EN_LANE = 1;
    rPciePhyTop[1].powerControlTxLaneRegister1.b.ANA_IDLE_SYNC_EN_LANE = 1;

    //Step 22 - RX EQ training control
    rPciePhyTop[0].laneCfg4.b.CFG_RX_EQ_CTRL_LANE = 1;
    rPciePhyTop[1].laneCfg4.b.CFG_RX_EQ_CTRL_LANE = 1;

#if 1  // Device property
    pDeviceproperty = (DeviceProperty_t*) HW_DDR_R8DP_ADDR;
    // devProp_Read(deviceId, (uint32_t)pDeviceproperty, sizeof(DeviceProperty_t), pSfDevices);
    // rPciePhyTop[0].laneCfg4.b.CFG_SSC_CTRL_LANE = pDeviceproperty->functionalityOption.SSC;
    // rPciePhyTop[0].laneCfg4.b.CFG_SRIS_CTRL_LANE = pDeviceproperty->functionalityOption.SRIS;
    //Debug_Log(cLogDeviceProperty, cLogInfo, ("SSC|%x SRIS|%x\n", rPciePhyTop[0].laneCfg4.b.CFG_SSC_CTRL_LANE, rPciePhyTop[0].laneCfg4.b.CFG_SRIS_CTRL_LANE));
#endif

//    if(pPciePhyImageAttr->pciePortType == cPcieSinglePort)
//    {
//        // Support 1x1 at lane 1, need to configure MAC as x1 and PHY as 1x4 and setup DIG_INT_RSVD0[0] = 1
//        rPciePhyTop[0].commonTest0.b.DIG_INT_RSVD0_15_0 = 1;
////        rPciePhyTop[1].commonTest0.b.DIG_INT_RSVD0_15_0 = 1;
//    }

    //Step 24 Configuration 0
    rPciePhyTop[0].datapathAndSymbolAlignmentCfg.b.CFG_TXELECIDLE_ASSERT_LANE = 0;
    rPciePhyTop[1].datapathAndSymbolAlignmentCfg.b.CFG_TXELECIDLE_ASSERT_LANE = 0;

    rPciePhyTop[0].datapathAndSymbolAlignmentCfg.b.CFG_GEN1_TXELECIDLE_DLY_LANE_1_0 = 0;
    rPciePhyTop[1].datapathAndSymbolAlignmentCfg.b.CFG_GEN1_TXELECIDLE_DLY_LANE_1_0 = 0;

    rPciePhyTop[0].commonSystem.b.SLAVE_ALIGN_REFCLK_FM_SIDE_A = 1; // clock source alignment reference clock source from lane1
    rPciePhyTop[0].mcuCfg0.b.MASTER_MCU_SEL_7_0 = 1;     // Master MCU is lane1
    rPciePhyTop[0].clockSourceLow.b.CFG_USE_ALIGN_CLK_LANE = 1;   // Lane align clock enable
    rPciePhyTop[1].commonSystem.b.SLAVE_ALIGN_REFCLK_FM_SIDE_A = 1; // clock source alignment reference clock source from lane1
    rPciePhyTop[1].mcuCfg0.b.MASTER_MCU_SEL_7_0 = (pPciePhyImageAttr->pciePortType == cPcieDualPort) ? 1:0;
    rPciePhyTop[1].clockSourceLow.b.CFG_USE_ALIGN_CLK_LANE = 1;   // Lane align clock enable

    //Bin experiment 042921
    rPciePhyTop[0].commonSystem.b.ANA_CMN_PHY_X2_MASTER_EN_1_0 = 0x3;
    rPciePhyTop[1].commonSystem.b.ANA_CMN_PHY_X2_MASTER_EN_1_0 = 0x3;

    //Step 25 - Configuration 1 for PHY0
    rPciePhyTop[0].commonSystem.b.PHY_ALIGN_OFF = (pPciePhyImageAttr->pciePortType == cPcieDualPort) ? 1:0;
    rPciePhyTop[0].commonSystem.b.MASTER_PHY_EN = 1; //MASTER_PHY_EN for PHY 0
    rPciePhyTop[0].commonSystem.b.PHY_CONFIG_1_0 = 0; //PHY0, use own PLL, don't send out PLL clock
    rPciePhyTop[0].analogRegister25.b.TX_TXCLK_ALIGN_EN_LANE = (pPciePhyImageAttr->pciePortType == cPcieDualPort) ? 0:1;

    rPciePhyTop[0].clockSourceLow.b.BUNDLE_PLL_RDY_LANE = 1;
    rPciePhyTop[0].clockSourceLow.b.CFG_USE_LANE_ALIGN_RDY_LANE = 1;

    rPciePhyTop[0].clockSourceLow.b.PLL_READY_DLY_LANE_2_0 = 0x7;
    rPciePhyTop[1].clockSourceLow.b.PLL_READY_DLY_LANE_2_0 = 0x7;

    //Fine tune the lane alignment
    value = REG32_READ(phy0RegBaseAddr + 0xA01C);
    value &= ~(0x3<<28);
    REG32_WRITE(phy0RegBaseAddr + 0xA01C, value);

    value = REG32_READ(phy0RegBaseAddr + 0xA024);
    value &= ~(0x3<<20);
    value |= (0x3<<20);
    value |= (0x1<<28);
    REG32_WRITE(phy0RegBaseAddr + 0xA024, value);

    value = REG32_READ(phy1RegBaseAddr + 0xA01C);
    value &= ~(0x3<<28);
    REG32_WRITE(phy1RegBaseAddr + 0xA01C, value);

    value = REG32_READ(phy1RegBaseAddr + 0xA024);
    value &= ~(0x3<<20);
    value |= (0x3<<20);
    value |= (0x1<<28);
    REG32_WRITE(phy1RegBaseAddr + 0xA024, value);

//    if(pPciePhyImageAttr->pciePortType == cPcieSinglePort)
//    {
//        //Shaobing
//        value = REG32_READ(phy0RegBaseAddr + 0xA01C); //register not in header file
//        value &= ~(0x3<<28);
//        REG32_WRITE(phy0RegBaseAddr + 0xA01C, value);
//
//        value = REG32_READ(phy0RegBaseAddr + 0xA024); //register not in header file
//        value &= ~(0x3<<20);
//        value |= (0x3<<20);
//        value |= (0x1<<28);
//        REG32_WRITE(phy0RegBaseAddr + 0xA024, value);
//
//        //Amr
//        value = REG32_READ(phy0RegBaseAddr + 0xA024); //register not in header file
//        value &= ~(0x7<<22);
//        value |= (0x1<<22);
//        REG32_WRITE(phy0RegBaseAddr + 0xA024, value);
//    }

    //rPHY->clockSourceHigh.b.CFG_LANE_TURN_OFF_DIS_LANE = 1;
    //rPHY->analogTopLvlCtrl210.b.VDDVCO_VTH_12NM_SEL = 1; //for 12nm
    REG32_WRITE(phy0RegBaseAddr+0x8348, (REG32_READ(phy0RegBaseAddr+0x8348) | 1)); //for 12nm //register not in header file

    // Step 26 - Configuration 1 for PHY1
    rPciePhyTop[1].commonSystem.b.PHY_ALIGN_OFF = (pPciePhyImageAttr->pciePortType == cPcieDualPort) ? 1:0;
    rPciePhyTop[1].commonSystem.b.MASTER_PHY_EN = (pPciePhyImageAttr->pciePortType == cPcieDualPort) ? 1:0; //MASTER_PHY_EN for PHY 0
    rPciePhyTop[1].commonSystem.b.PHY_CONFIG_1_0 = 0; //PHY0, use own PLL, don't send out PLL clock
    rPciePhyTop[1].analogRegister25.b.TX_TXCLK_ALIGN_EN_LANE = (pPciePhyImageAttr->pciePortType == cPcieDualPort) ? 0:1;

    rPciePhyTop[1].clockSourceLow.b.BUNDLE_PLL_RDY_LANE = 1U;
    rPciePhyTop[1].clockSourceLow.b.CFG_USE_LANE_ALIGN_RDY_LANE = 1;

//    if(pPciePhyImageAttr->pciePortType == cPcieSinglePort)
//    {
//        //temp for lane alignment
//        //rPciePhyTop[1].resetAndClockControl.b.MODE_REFDIV_LANE_1_0 = 3; //residual from previous settings
//        //Shaobing
//        value = REG32_READ(phy1RegBaseAddr + 0xA01C); //register not in header file
//        value &= ~(0x3<<28);
//        REG32_WRITE(phy1RegBaseAddr + 0xA01C, value);
//
//        value = REG32_READ(phy1RegBaseAddr + 0xA024); //register not in header file
//        value &= ~(0x3<<20);
//        value |= (0x3<<20);
//        value |= (0x1<<28);
//        REG32_WRITE(phy1RegBaseAddr + 0xA024, value);
//
//        //Amr
//        value = REG32_READ(phy1RegBaseAddr + 0xA024); //register not in header file
//        value &= ~(0x7<<22);
//        value |= (0x1<<22);
//        REG32_WRITE(phy1RegBaseAddr + 0xA024, value);
//    }

    //rPHY->clockSourceHigh.b.CFG_LANE_TURN_OFF_DIS_LANE = 1;
    //rPHY->analogTopLvlCtrl210.b.VDDVCO_VTH_12NM_SEL = 1; //for 12nm
    REG32_WRITE(phy1RegBaseAddr+0x8348, (REG32_READ(phy1RegBaseAddr+0x8348) | 1)); //for 12nm //register not in header file

    //Step 28 - Tx and Rx impedance
    // REG32_WRITE(phy0RegBaseAddr + 0x8228, REG32_READ(phy0RegBaseAddr + 0x8228) & 0xFFFFFFE3 | (0x4));
    // REG32_WRITE(phy1RegBaseAddr + 0x8228, REG32_READ(phy0RegBaseAddr + 0x8228) & 0xFFFFFFE3 | (0x4));
    REG32_WRITE(phy0RegBaseAddr + 0x8228, REG32_READ(phy0RegBaseAddr + 0x8228) & 0xFFFFFFE3);
    REG32_WRITE(phy1RegBaseAddr + 0x8228, REG32_READ(phy0RegBaseAddr + 0x8228) & 0xFFFFFFE3);

    // REG32_WRITE(phy0RegBaseAddr + 0x8204, REG32_READ(phy0RegBaseAddr + 0x8204) & 0xFFFFFFE3 | (0x4));
    // REG32_WRITE(phy1RegBaseAddr + 0x8204, REG32_READ(phy0RegBaseAddr + 0x8204) & 0xFFFFFFE3 | (0x4));
   REG32_WRITE(phy0RegBaseAddr + 0x8204, REG32_READ(phy0RegBaseAddr + 0x8204) & 0xFFFFFFE3);
   REG32_WRITE(phy1RegBaseAddr + 0x8204, REG32_READ(phy0RegBaseAddr + 0x8204) & 0xFFFFFFE3);

    //Step 29 - Gen3\Gen4 CDR
    //From Xin Gen3 CDR
//    REG32_WRITE(phy0RegBaseAddr + 0x6CC8, REG32_READ(phy0RegBaseAddr + 0x6CC8) & 0xFFFFF0F0 | 0x00000202);
//    REG32_WRITE(phy1RegBaseAddr + 0x6CC8, REG32_READ(phy1RegBaseAddr + 0x6CC8) & 0xFFFFF0F0 | 0x00000202);
    REG32_WRITE(phy0RegBaseAddr + 0x6CC8, 0x02020202); //Note: change from 5.0
    REG32_WRITE(phy1RegBaseAddr + 0x6CC8, 0x02020202); //Note: change from 5.0

    //Gen4 CDR
    REG32_WRITE(phy0RegBaseAddr + 0x6D18, REG32_READ(phy0RegBaseAddr + 0x6D18) & 0xFFFFF0F0 | 0x00000303);
    REG32_WRITE(phy0RegBaseAddr + 0x6D14, REG32_READ(phy0RegBaseAddr + 0x6D14) & 0xF8F8FFFF | 0x01010000);
    REG32_WRITE(phy1RegBaseAddr + 0x6D18, REG32_READ(phy1RegBaseAddr + 0x6D18) & 0xFFFFF0F0 | 0x00000303);
    REG32_WRITE(phy1RegBaseAddr + 0x6D14, REG32_READ(phy1RegBaseAddr + 0x6D14) & 0xF8F8FFFF | 0x01010000);

    //Gen5 Rx setting
    REG32_WRITE(phy0RegBaseAddr + 0x6D68, 0x04040303); //Note: change from 5.0
    REG32_WRITE(phy1RegBaseAddr + 0x6D68, 0x04040303); //Note: change from 5.0

    //Step 30 - TxDetectRx parameters
    //rPciePhy0.analogCtrl148.b.TXDETRX_VTH_LANE = 2;
    //rPciePhyTop[1].analogCtrl148.b.TXDETRX_VTH_LANE = 2;
    value = REG32_READ(phy0RegBaseAddr + 0x0250); //register not in header file
    value &= ~(0x3<<2);
    value |= (0x2<<2);
    REG32_WRITE(phy0RegBaseAddr + 0x0250, value);

    value = REG32_READ(phy1RegBaseAddr + 0x0250); //register not in header file
    value &= ~(0x3<<2);
    value |= (0x2<<2);
    REG32_WRITE(phy1RegBaseAddr + 0x0250, value);

//  rPciePhy0.powerControlTxLaneRegister1.b.TXDETRX_SAMPLING_POINT_LANE = 1;  //field not in header file
//  rPciePhy1.powerControlTxLaneRegister1.b.TXDETRX_SAMPLING_POINT_LANE = 1;  //field not in header file
    value = rPciePhyTop[0].powerControlTxLaneRegister1.all; //register not in header file
    value &= ~(0x7<<11);
    value|= (0x1<<11);
    rPciePhyTop[0].powerControlTxLaneRegister1.all = value;

    value = rPciePhyTop[1].powerControlTxLaneRegister1.all; //register not in header file
    value &= ~(0x7<<11);
    value|= (0x1<<11);
    rPciePhyTop[1].powerControlTxLaneRegister1.all = value;

    //Step 31 - Keep PCLK running in hot-reset
    rPciePhyTop[0].laneSystemControl.b.RESET_CORE_FM_PIPE_LANE = 1;
    rPciePhyTop[0].resetAndClockControl.b.MODE_CORE_CLK_CTRL_LANE = 1;
    rPciePhyTop[0].resetAndClockControl.b.MODE_P3_OSC_PCLK_EN_LANE = 1;

    rPciePhyTop[1].laneSystemControl.b.RESET_CORE_FM_PIPE_LANE = 1;
    rPciePhyTop[1].resetAndClockControl.b.MODE_CORE_CLK_CTRL_LANE = 1;
    rPciePhyTop[1].resetAndClockControl.b.MODE_P3_OSC_PCLK_EN_LANE = 1;

    /*
     * Step 32 - REFCLK detection during L1.1\L1.2 & L1.CLKREQ
     */
    rPciePhyTop[0].comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl.b.CFG_FREE_OSC_SEL_LANE = 1;
    rPciePhyTop[1].comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl.b.CFG_FREE_OSC_SEL_LANE = 1;

    //REFCLK counter 5MHz - low frequency mode
    rPciePhyTop[0].comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl.b.REFCLK_RESTORE_DLY_LANE_5_0 = 0x3F;
    rPciePhyTop[0].comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl.b.CFG_REFCLK_DET_TYPE_LANE = 1;
    rPciePhyTop[0].powerControlCommonRegister1.all = rPciePhyTop[0].powerControlCommonRegister1.all | (1<<6); //WA for deadlock situation
    //rPciePhyTop[0].comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl.b.OSC_COUNT_SCALE_LANE_2_0 = 4;
    rPciePhyTop[0].pmAndDatapathClockControlOverride.b.LOW_FREQ_PERIOD_MAX_LANE_6_0 = 0x19;
    rPciePhyTop[0].pmAndDatapathClockControlOverride.b.LOW_FREQ_PERIOD_MIN_LANE_6_0 = 0xD;

    rPciePhyTop[1].comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl.b.REFCLK_RESTORE_DLY_LANE_5_0 = 0x3F;
    rPciePhyTop[1].comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl.b.CFG_REFCLK_DET_TYPE_LANE = 1;
    rPciePhyTop[1].powerControlCommonRegister1.all = rPciePhyTop[1].powerControlCommonRegister1.all | (1<<6); //WA for deadlock situation
    //rPciePhyTop[1].comphy32gPipe5X21p2v12ffcR2p0RegmidasMiscellaneousControl.b.OSC_COUNT_SCALE_LANE_2_0 = 4;
    rPciePhyTop[1].pmAndDatapathClockControlOverride.b.LOW_FREQ_PERIOD_MAX_LANE_6_0 = 0x19;
    rPciePhyTop[1].pmAndDatapathClockControlOverride.b.LOW_FREQ_PERIOD_MIN_LANE_6_0 = 0xD;


    /*
     * Step 33 - FOM mode settings
     */
    //Disable TRx training for Gen3 & Gen4
    value = REG32_READ(phy0RegBaseAddr+ 0xE6C4); //register not in header file
    value &= ~(0x7<<10); //G4 Tx traning disable
    REG32_WRITE(phy0RegBaseAddr+ 0xE6C4, value);

    value = REG32_READ(phy1RegBaseAddr+ 0xE6C4); //register not in header file
    value &= ~(0x7<<10); //G4 Tx traning disable
    REG32_WRITE(phy1RegBaseAddr+ 0xE6C4, value);

    //Note: change from 5.0
    //Gen2 PLL icp_ring_pion_rate
    value = REG32_READ(phy0RegBaseAddr+ 0xE27C);
    value &= ~(0xF);
    value |= (0xE);
    REG32_WRITE(phy0RegBaseAddr+ 0xE27C, value);

    value = REG32_READ(phy1RegBaseAddr+ 0xE27C);
    value &= ~(0xF);
    value |= (0xE);
    REG32_WRITE(phy1RegBaseAddr+ 0xE27C, value);

    value = (REG32_READ(phy0RegBaseAddr + 0x8290) & (~(0x7<<2)));
    REG32_WRITE(phy0RegBaseAddr + 0x8290, value);
    value = (REG32_READ(phy1RegBaseAddr + 0x8290) & (~(0x7<<2)));
    REG32_WRITE(phy1RegBaseAddr + 0x8290, value);

    //Step 35 - PIPE_SFT_RESET
    rPciePhyTop[0].resetAndClockControl.b.PIPE_SFT_RESET_LANE = 0;
    rPciePhyTop[1].resetAndClockControl.b.PIPE_SFT_RESET_LANE = 0;

    //Step 36 - MCU Enable Lanes
    rPciePhyTop[0].mcuCmnControlRegister0.b.MCU_EN_CMN = 0;
    rPciePhyTop[0].mcuCmnControlRegister0.b.MCU_EN_LANE0 = 1;
    rPciePhyTop[0].mcuCmnControlRegister0.b.MCU_EN_LANE1 = 1;
    rPciePhyTop[1].mcuCmnControlRegister0.b.MCU_EN_CMN = 0;
    rPciePhyTop[1].mcuCmnControlRegister0.b.MCU_EN_LANE0 = 1;
    rPciePhyTop[1].mcuCmnControlRegister0.b.MCU_EN_LANE1 = 1;

    //Step 25 - Wait for PCLK output
    //while(rPHY->laneStatus0.b.PM_TXDCLK_PCLK_EN_LANE != 1);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if Pcie pclk output is enabled
           When pcie phy is inited call this function to check if Pcie PCLK output is enabled

    @param[in]  portId  Pcie port index

    @return     True: Pclk output is enabled. False: Pclk output is disabled
**/
//-----------------------------------------------------------------------------
DRAM_CODE bool HalPcie_PhyIsPclkEnabled(PciePort_t portId)
{
    return (rPciePhyTop[portId].laneStatus0.b.PM_TXDCLK_PCLK_EN_LANE == 1)? true:false;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if FW control PCIe MAC Reset is enabled
           When PERST# Failing edge occur call this function to check if FW control PCIe MAC Reset is enabled

    @param[in]  portId  Pcie port index

    @return     True: PERST FW Reset is enabled. False: PERST FW Reset is disabled
**/
//-----------------------------------------------------------------------------
bool HalPcie_PhyIsPerstFwReset(PciePort_t portId)
{
    if (0 == portId)
    {
        return (rPhyWrapper.miscCtrl1.b.PERST_N_DIS_P0 == 1)? true : false;
    }
    else
    {
        return (rPhyWrapper.miscCtrl1.b.PERST_N_DIS_P1 == 1)? true : false;
    }
}

//-----------------------------------------------------------------------------
/**
 *   @brief Enable FW control PCIe MAC Reset
 *
 *   @param[in]  enable  true : Enable FW control PCIe MAC Reset
 *                       false: Enable HW control PCIe MAC Reset
 *
 *   @param[in]  portId  Pcie port index
 *
 *   @return     none
 */
// DRAM_CODE void HalPcie_PhyEnablePerstFwReset(bool enable, PciePort_t portId)
void HalPcie_PhyEnablePerstFwReset(bool enable, PciePort_t portId)
{
    if (enable)
    {
        if (cPciePort0 == portId)
        {
           rPhyWrapper.miscCtrl1.b.PERST_N_DIS_P0 = 1U;
        }
        else
        {
           rPhyWrapper.miscCtrl1.b.PERST_N_DIS_P1 = 1U;
        }
    }
    else
    {
        if (cPciePort0 == portId)
        {
           rPhyWrapper.miscCtrl1.b.PERST_N_DIS_P0 = 0;
        }
        else
        {
           rPhyWrapper.miscCtrl1.b.PERST_N_DIS_P1 = 0;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief KVCO calibration control
           On SOC environment, afterlink start training,this function should be called to turn
           off Kvco Calibration

    @param[in]  OnOff    Kvco Calibration on or off
                          True: Kvco Calibration on
                          False: Kvco Calibration off

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_PhyKvcoCalibrationControl(bool onOff)
{
    // rPciePhy0.kvcoCalCtrl.b.CAL_BYPASS = (onOff == true)? 1:0;
}

//-----------------------------------------------------------------------------
/**
 *   @brief Setup Pcie reference clock
 *
 *   @param[in]  portId      pcie port index
 *
 *   @return     none
 */
// DRAM_CODE void HalPcie_PhySetupRefClk(PciePort_t portId)
void HalPcie_PhySetupRefClk(PciePort_t portId)
{
    if (cPciePort0 == portId)
    {
       rPhyWrapper.ctrl0P0.b.PHY_MODE_P0 = 3;

       // PIN_REFCLK_SEL = 0x3 to select correct REFCLK source group2
       rPhyWrapper.ctrl0P0.b.REFCLK_SEL_P0 = 1;

       // PIN_REF_FREF_SEL = 0x5 for reference clock frequency = 100Mhz
       rPhyWrapper.ctrl0P0.b.REF_FREF_SEL_P0 = 5;
    }
    else
    {
       rPhyWrapper.ctrl0P1.b.PHY_MODE_P0 = 3;

       // PIN_REFCLK_SEL = 0x3 to select correct REFCLK source group2
       rPhyWrapper.ctrl0P1.b.REFCLK_SEL_P0 = 1;

       // PIN_REF_FREF_SEL = 0x5 for reference clock frequency = 100Mhz
       rPhyWrapper.ctrl0P1.b.REF_FREF_SEL_P0 = 5;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Switch PCIe phy, lane
           When need to dump PCIe phy register, before dump need to switch pcie phy and lane to phy 0,1 ,lane 0,1

    @param[in]  pciePhy   PCIe phy index
    @param[in]  pcieLane  PCIe lane index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_PhyLaneSwitch(uint32_t pciePhy, uint32_t pcieLane)
{
    CommonSystem_t phyControlSetting;
    phyControlSetting.b.BROADCAST = 0x1;
    phyControlSetting.b.PHY_MODE_2_0 = 0x3;
    phyControlSetting.b.ANA_CMN_PHY_X2_MASTER_EN_1_0 = 0x3;
    phyControlSetting.b.MASTER_PHY_EN = (pciePhy == 0)? 1:0;
    phyControlSetting.b.SLAVE_ALIGN_REFCLK_FM_SIDE_A = (pciePhy == 1)? 1:0;
    phyControlSetting.b.LANE_SEL_2_0 = (pcieLane == 1)? 1:0;
    BIT_SET(phyControlSetting.all, BIT(16)|BIT(17)|BIT(18));
    rPciePhyTop[pciePhy].commonSystem.all = phyControlSetting.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie Phy lane status 0 to help check the current Pcie link state
           If display link status on SOC,lane status 0 should be get to help
           DisplayLinkState function to check the current link status

    @param[in]  portId      pcie port index

    @return     pcie lane status 0
**/
//-----------------------------------------------------------------------------
uint32_t GetPciePhyLaneStatus0(PciePort_t portId)
{
    uint32_t laneStatus0 = 0;

    if(portId == cPciePort0)
    {
        // laneStatus0 = rPciePhy0.laneStat0.all;
    }
    else //(portId == cPciePort1)
    {
        // laneStatus0 = rPciePhy2.laneStat0.all;
    }

    return laneStatus0;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie Phy lane status 1 to help check the current Pcie link state
           If display link status on SOC,lane status 1 should be get to help
           DisplayLinkState function to check the current link status

    @param[in]  portId      pcie port index

    @return     pcie lane status 1
**/
//-----------------------------------------------------------------------------
uint32_t GetPciePhyLaneStatus1(PciePort_t portId)
{
    uint32_t laneStatus1 = 0;

    if(portId == cPciePort0)
    {
        // laneStatus1 = rPciePhy0.laneStat1.all;
    }
    else //(portId == cPciePort1)
    {
        // laneStatus1 = rPciePhy2.laneStat1.all;
    }

    return laneStatus1;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie Phy lane status 3 to help check the current Pcie link state
           If display link status on SOC,lane status 3 should be get to help
           DisplayLinkState function to check the current link status

    @param[in]  portId      pcie port index

    @return     pcie lane status 3
**/
//-----------------------------------------------------------------------------
uint32_t GetPciePhyLaneStatus3(PciePort_t portId)
{
    uint32_t laneStatus3 = 0;

    if(portId == cPciePort0)
    {
        // laneStatus3 = rPciePhy0.laneStat3.all;
    }
    else //(portId == cPciePort1)
    {
        // laneStatus3 = rPciePhy2.laneStat3.all;
    }
    return laneStatus3;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie Phy power management state to help check the current Pcie link state
           When DisplayLinkState function is call , it will use this function to check the current
           pcie speed(Gen 1, Gen2, or Gen 3...)

    @param[in]  portId      pcie port index

    @return     Pcie Phy power management state
**/
//-----------------------------------------------------------------------------
uint8_t GetPciePhyPmState(PciePort_t portId)
{
    uint8_t pmState = 0;

    if(portId == cPciePort0)
    {
        // pmState = rPciePhy0.laneStat0.b.PM_STATE;
    }
    else //(portId == cPciePort1)
    {
        // return rPciePhy2.laneStat0.b.PM_STATE;
    }

    return pmState;
}

//-----------------------------------------------------------------------------
/**
    @brief Get current Pcie L1 sub state
           When HalPcie_LinkGetLinkSts is called, this function is to help Pcie to check
           the current L1 sub state.

    @param[in]  portId           pcie port index

    @return     PcieLinkState_t  Pcie link state
                                 cPcieLinkL10            ///< L1.0
                                 cPcieLinkL1WCLKREQ      ///< L1 w/CLKREQ
                                 cPcieLinkL11            ///< L1.1
                                 cPcieLinkL12            ///< L1.2
**/
//-----------------------------------------------------------------------------
PcieLinkState_t GetPcieLinkL1SubState(PciePort_t portId)
{
    PcieLinkState_t pcieLinkState = cPcieLinkInvalidState;
    // LaneStat0_t laneStatus0;
    // LaneStat3_t laneStatus3;

    // laneStatus0.all = GetPciePhyLaneStatus0(portId);
    // laneStatus3.all = GetPciePhyLaneStatus3(portId);

    // if ((laneStat0.b.PM_PU_PLL        == 0) &&
    //     (laneStat0.b.PM_PU_TX         == 0) &&
    //     (laneStat0.b.PM_PU_RX         == 0) &&
    //     (laneStat0.b.PM_PU_IVREF      == 1) &&
    //     (laneStat3.b.PM_PU_SQ         == 1) &&
    //     (laneStat0.b.PM_TX_VCMHOLD_EN == 1))
    //     {
    //         pcieLinkState = cPcieLinkL1WCLKREQ;
    //     }
    //     else if ((laneStat0.b.PM_PU_PLL        == 0) &&
    //              (laneStat0.b.PM_PU_TX         == 0) &&
    //              (laneStat0.b.PM_PU_RX         == 0) &&
    //              (laneStat0.b.PM_PU_IVREF      == 0) &&
    //              (laneStat3.b.PM_PU_SQ         == 0) &&
    //              (laneStat0.b.PM_TX_VCMHOLD_EN == 1))
    //     {
    //         pcieLinkState = cPcieLinkL11;
    //     }
    //     else if ((laneStat0.b.PM_PU_PLL        == 0) &&
    //              (laneStat0.b.PM_PU_TX         == 0) &&
    //              (laneStat0.b.PM_PU_RX         == 0) &&
    //              (laneStat0.b.PM_PU_IVREF      == 0) &&
    //              (laneStat3.b.PM_PU_SQ         == 0) &&
    //              (laneStat0.b.PM_TX_VCMHOLD_EN == 0))
    //     {
    //         pcieLinkState = cPcieLinkL12;
    //     }
    //     else
    //     {
    //         pcieLinkState = cPcieLinkL10;
    //     }

        return pcieLinkState;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Download Mcu FW in non burst mode

    @param[in]  pPciePhyImageAttr       pointer to pcie phy image attribute value
    @param[in]  phyId                   pcie phy index
    @param[in]  retryNum                Retry Num After Download fail

    @return     error code              cEcNoError: Download Mcu Fw success
                                        cEcError: Download Mcu Fw fail

**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t NonBurstDownloadMcuFw(PciePhyImageAttr_t const* pPciePhyImageAttr, PciePort_t phyId)
{
    if (phyId >= cPciePortNum)
    {
        return cEcInvalidParameter;
    }

    uint32_t checkSumPass;
    //Get Mcu Fw attribute
    uint32_t mcuFwSizeInDword = pPciePhyImageAttr->imageSizeInDwd[cPciePhyMcuFw] ;
    uint32_t* mcuFwSrcAddr = (uint32_t*)pPciePhyImageAttr->pcieImageContext[cPciePhyMcuFw];
    uint32_t pciePhyTopAddr = (uint32_t)(&rPciePhyTop[phyId]);
    uint32_t* regMcuFwMemAddr = (uint32_t *)(pciePhyTopAddr + MCU_MEM_OFFSET);
    //uint32_t* regMcuFwMemAddr = (uint32_t *)((uint32_t)(&rPciePhyTop[phyId]) + MCU_MEM_OFFSET);
    uint32_t retryNum = pPciePhyImageAttr->downloadFailRetryNum;

    rPciePhyTop[phyId].memoryControlRegister0.b.PROG_RAM_SEL_1_0 = 0;       //Select PHY internal RAM
    rPciePhyTop[phyId].memoryControlRegister2PmemChecksumExp310 = 0;        //Program FW expected checksu

    //Copy to MCU memory
    Mrvl_MemCopyU32(regMcuFwMemAddr, mcuFwSrcAddr, mcuFwSizeInDword);

    //Check if checksum passed
    checkSumPass = rPciePhyTop[phyId].memoryControlRegister4.b.PMEM_CHECKSUM_PASS;

    while((!checkSumPass) && retryNum) //checksum fail
    {
        //reset checksum
        rPciePhyTop[phyId].memoryControlRegister4.b.PMEM_CHECKSUM_RESET = 1;
        rPciePhyTop[phyId].memoryControlRegister4.b.PMEM_CHECKSUM_RESET = 0;

        Mrvl_MemCopyU32(regMcuFwMemAddr, mcuFwSrcAddr, mcuFwSizeInDword);

        checkSumPass = rPciePhyTop[phyId].memoryControlRegister4.b.PMEM_CHECKSUM_PASS;
        retryNum--;
    }

    return (checkSumPass == 1)? cEcNoError : cEcError;
}

//-----------------------------------------------------------------------------
/**
    @brief Download Common XData in non burst mode

    @param[in]  pPciePhyImageAttr       pointer to pcie phy image attribute value
    @param[in]  phyId                   pcie phy index
    @param[in]  retryNum                Retry Num After Download fail

    @return     error code              cEcNoError: Download Common XDATA success
                                        cEcError: Download Common XDATA fail
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t NonBurstDownloadCommonXData(PciePhyImageAttr_t const* pPciePhyImageAttr, PciePort_t phyId)
{
    if (phyId >= cPciePortNum)
    {
        return cEcInvalidParameter;
    }

    uint32_t checkSumPass;
    //Get Commonm data attribute
    uint32_t commonXDataSizeInDword = pPciePhyImageAttr->imageSizeInDwd[cPciePhyCommonXData];
    uint32_t* commonXDataSrcAddr = (uint32_t*)pPciePhyImageAttr->pcieImageContext[cPciePhyCommonXData];
    uint32_t pciePhyTopAddr = (uint32_t)(&rPciePhyTop[phyId]);
    uint32_t* regCommonXDataMemAddr = (uint32_t *)(pciePhyTopAddr + CMN_XDATA_OFFSET);
    //uint32_t* regCommonXDataMemAddr = (uint32_t *)((uint32_t)(&rPciePhyTop[phyId]) + CMN_XDATA_OFFSET);
    uint32_t retryNum = pPciePhyImageAttr->downloadFailRetryNum;

    rPciePhyTop[phyId].xdataMemoryCmnChecksum2.b.XDATA_MEM_CHECKSUM_RESET_CMN = 1;
    rPciePhyTop[phyId].xdataMemoryCmnChecksum2.b.XDATA_MEM_CHECKSUM_RESET_CMN = 0;
    rPciePhyTop[phyId].xdataMemoryCmnChecksum0XdataMemChecksumExpCmn310 = 0;        //Program common xdata expected checksum

    //copy to common XDATA memory
    Mrvl_MemCopyU32(regCommonXDataMemAddr, commonXDataSrcAddr, commonXDataSizeInDword);

    //Check if checksum passed
    checkSumPass = rPciePhyTop[phyId].xdataMemoryCmnChecksum2.b.XDATA_MEM_CHECKSUM_PASS_CMN;

    while((!checkSumPass) && retryNum) //checksum fail
    {
        //reset checksum
        rPciePhyTop[phyId].xdataMemoryCmnChecksum2.b.XDATA_MEM_CHECKSUM_RESET_CMN = 1;
        rPciePhyTop[phyId].xdataMemoryCmnChecksum2.b.XDATA_MEM_CHECKSUM_RESET_CMN = 0;

        //copy to common XDATA memory
        Mrvl_MemCopyU32(regCommonXDataMemAddr, commonXDataSrcAddr, commonXDataSizeInDword);

        checkSumPass = rPciePhyTop[phyId].xdataMemoryCmnChecksum2.b.XDATA_MEM_CHECKSUM_PASS_CMN;
        retryNum--;
    }

    return (checkSumPass == 1)? cEcNoError : cEcError;
}

//-----------------------------------------------------------------------------
/**
    @brief Download Lane XData in non burst mode

    @param[in]  pPciePhyImageAttr       pointer to pcie phy image attribute value
    @param[in]  phyId                   pcie phy index
    @param[in]  retryNum                Retry Num After Download fail

    @return     error code              cEcNoError: Download Lane XDATA success
                                        cEcError: Download Lane XDATA fail

**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t NonBurstDownloadLaneXData(PciePhyImageAttr_t const* pPciePhyImageAttr, PciePort_t phyId)
{
    if (phyId >= cPciePortNum)
    {
        return cEcInvalidParameter;
    }

    uint32_t checkSumPass;
    //Get Lane data attribute
    uint32_t laneXDataSizeInDword = pPciePhyImageAttr->imageSizeInDwd[cPciePhyLaneXData];
    uint32_t* laneXDataSrcAddr = (uint32_t*)pPciePhyImageAttr->pcieImageContext[cPciePhyLaneXData];
    uint32_t pciePhyTopAddr = (uint32_t)(&rPciePhyTop[phyId]);
    uint32_t* regLaneXDataMemAddr = (uint32_t *)(pciePhyTopAddr + LANE_XDATA_OFFSET);
    uint32_t retryNum = pPciePhyImageAttr->downloadFailRetryNum;

    rPciePhyTop[phyId].xdataMemoryLaneChecksum0XdataMemChecksumExpLane310 = 0;  //Program lane xdata expected checksum

    //copy to lane XDATA memory
    Mrvl_MemCopyU32(regLaneXDataMemAddr, laneXDataSrcAddr, laneXDataSizeInDword);

    //Check if checksum passed
    checkSumPass = rPciePhyTop[phyId].laneMemoryControlRegister1.b.XDATA_MEM_CHECKSUM_PASS_LANE; //does not match with spec

    while((!checkSumPass) && retryNum) //checksum fail
    {
         //reset checksum
        rPciePhyTop[phyId].laneMemoryControlRegister1.b.XDATA_MEM_CHECKSUM_RESET_LANE = 1;
        rPciePhyTop[phyId].laneMemoryControlRegister1.b.XDATA_MEM_CHECKSUM_RESET_LANE = 0;

        //copy to lane XDATA memory
        Mrvl_MemCopyU32(regLaneXDataMemAddr, laneXDataSrcAddr, laneXDataSizeInDword);
        checkSumPass = rPciePhyTop[phyId].laneMemoryControlRegister1.b.XDATA_MEM_CHECKSUM_PASS_LANE;
        retryNum--;
    }

    return (checkSumPass == true)? cEcNoError : cEcError;
}

