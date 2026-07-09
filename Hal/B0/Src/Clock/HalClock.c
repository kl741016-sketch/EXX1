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
* @file HalClock.c
*
* The Clock and TBG(Time Base Generator) module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "RegClockPll.h"
#include "MrvlGen.h"
#include "HalCpu.h"
#include "HalClock.h"
#include "HalTimer.h"
#include "HalPmu.h"
#include "MemorySection.h"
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
#define  GET_TBG_FREQ(Fref, M, N, DIV)   (((4 * (Fref) * (N)) / (M)) / (DIV))

///  @brief value for ref clock ready interrupt status
#define PCIE_REFCLK_RDY_INTR_STATUS_VALUE   (cPciePort0RefClkRxRdyRisingIntrStatus      \
                                             | cPciePort0RefClkRxRdyFallingIntrStatus   \
                                             | cPciePort0RefClkRxRdyRawIntrStatus       \
                                             | cPciePort1RefClkRxRdyRisingIntrStatus    \
                                             | cPciePort1RefClkRxRdyFallingIntrStatus   \
                                             | cPciePort1RefClkRxRdyRawIntrStatus)

///  @brief value for ref clock ready interrupt mask
#define PCIE_REFCLK_RDY_INTR_ENABLE_VALUE   (cPciePort0RefClkRxRdyRisingIntrEnableBit        \
                                             | cPciePort0RefClkRxRdyFallingIntrEnableBit     \
                                             | cPciePort1RefClkRxRdyRisingIntrEnableBit      \
                                             | cPciePort1RefClkRxRdyFallingIntrEnableBit)

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
///  @brief PLL Control 1
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PLL_LOCK               : 1;    ///<BIT [0] PLL A Lock Detect.
        uint32_t R10112010_1_RSVD       : 1;    ///<BIT [1] Reserved.
        uint32_t PLL_CTUNE              : 2;    ///<BIT [3:2] PLL A VCO Capacitor Select.
        uint32_t PLL_CLK_DET_EN         : 1;    ///<BIT [4] PLL A Clock Detect Enable.
        uint32_t PLL_CLKOUT_SRC_SEL     : 1;    ///<BIT [5] PLL A Clock Source Select.
        uint32_t PLL_CLKOUT_SE_GATE_EN  : 1;    ///<BIT [6] PLL A Lock Control.
        uint32_t PLL_BYPASS_EN          : 1;    ///<BIT [7] PLL A Clock Bypass Control.
        uint32_t PLL_BW_SEL             : 1;    ///<BIT [8] PLL A Bandwidth Select.
        uint32_t PLL_AVDD1815_SEL       : 1;    ///<BIT [9] PLL A AVDD Select.
        uint32_t PLL_FBDIV              : 9;    ///<BIT [18:10] PLL A Feedback Clock Divider.
        uint32_t PLL_KVCO               : 4;    ///<BIT [22:19] PLL A KVCO Selection.
        uint32_t PLL_CLKOUT_SE_DIV_SEL  : 9;    ///<BIT [31:23] PLL A Post-Divider for Single-Ended Output Clock Control.
    } b;
} PllCtrl1_t;

///  @brief PLL Control 2
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R10112014_0_RSVD          : 1; ///<BIT [0] Reserved.
        uint32_t PLL_INTPI                 : 4; ///<BIT [4:1] PLL A Phase Interpolator Bias Current Select.
        uint32_t PLL_ICP                   : 4; ///<BIT [8:5] PLL A Charge-Pump Current Control.
        uint32_t PLL_FREQ_OFFSET_VALID     : 1; ///<BIT [9] PLL A Frequency Offset Valid.
        uint32_t PLL_FREQ_OFFSET_MODE_SEL  : 1; ///<BIT [10] PLL A Frequency Offset Mode Select.
        uint32_t PLL_FREQ_OFFSET_EN        : 1; ///<BIT [11] PLL A Frequency Offset Enable.
        uint32_t PLL_FREQ_OFFSET           :17; ///<BIT [28:12] PLL A Frequency Offset Value Control.
        uint32_t PLL_FD                    : 3; ///<BIT [31:29] PLL A Tune Frequency Detector.
    } b;
} PllCtrl2_t;

///  @brief PLL Control 3
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R10112018_6_0_RSVD  : 7;       ///<BIT [6:0] Reserved.
        uint32_t PLL_RST             : 1;       ///<BIT [7] PLL A Reset.
        uint32_t PLL_RST_PI          : 1;       ///<BIT [8] PLL A External Interpolator Reset.
        uint32_t R10112018_16_9_RSVD : 8;       ///<BIT [16:9] Reserved.
        uint32_t PLL_REFDIV          : 9;       ///<BIT [25:17] PLL A Reference Clock Divider.
        uint32_t PLL_PU              : 1;       ///<BIT [26] PLL A Power Up.
        uint32_t PLL_PI_LOOP_MD      : 1;       ///<BIT [27] PLL A Phase Interpolator Loop Mode Control.
        uint32_t PLL_PI_EN           : 1;       ///<BIT [28] PLL A Phase Interpolator Enable.
        uint32_t PLL_INTPR           : 3;       ///<BIT [31:29] PLL A Phase Interpolator Resistor Select.
    } b;
} PllCtrl3_t;

///  @brief PLL Control 4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PLL_SSC_RNGE       :13;         ///<BIT [12:0] PLL A Spread Spectrum Clocking Range Selection.
        uint32_t PLL_SSC_MD         : 1;         ///<BIT [13] PLL A Spread Spectrum Clocking Mode.
        uint32_t PLL_SSC_FREQ_DIV   :16;         ///<BIT [29:14] PLL A SSC Frequency Selection.
        uint32_t PLL_SSC_CLK_EN     : 1;         ///<BIT [30] PLL A Spread Spectrum Clocking Clock Enable.
        uint32_t PLL_RST_SSC        : 1;         ///<BIT [31] PLL A Spread Spectrum Clocking Reset Enable.
    } b;
} PllCtrl4_t;

///  @brief PLL Control 5
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R10112020_0_RSVD        : 1;   ///<BIT [0] Reserved.
        uint32_t IHB_REFCLKRX_RX_EN      : 1;   ///<BIT [1] Rx Enable.
        uint32_t IHB_REFCLKRC_HYP_EN     : 1;   ///<BIT [2] Hysteresis Set.
        uint32_t IHB_REFCLK_LOFFSET_MODE : 1;   ///<BIT [3] Inherent Offset Value Set.
        uint32_t IHB_REFCLKRX_LPWR_MODE  : 1;   ///<BIT [4] Internal Current Mirror Set.
        uint32_t IHB_REFCLKRX_OFFSET_EN  : 1;   ///<BIT [5] Rx Offset Enable.
        uint32_t IHB_REFCLKRX_OFFSET_POL : 1;   ///<BIT [6] Rx Offset Polarity Set.
        uint32_t R10112020_7_RSVD        : 1;   ///<BIT [7] Reserved.
        uint32_t IHB_REFCLKTX_SR_CTRL    : 2;   ///<BIT [9:8] Tx Output Slew Rate Control.
        uint32_t R10112020_10_RSVD       : 1;   ///<BIT [10] Reserved.
        uint32_t IHB_REFCLKRX_TEST_ANA   : 3;   ///<BIT [13:11] Analog Test Point:.
        uint32_t IHB_REFCLKTX_TEST_ANA   : 3;   ///<BIT [16:14] Analog test control bits.
        uint32_t IHB_REFCLKRX_RSV_IN     : 3;   ///<BIT [19:17] Reserved Input Register Pins.
        uint32_t R10112020_22_20_RSVD    : 3;   ///<BIT [22:20] Reserved.
        uint32_t PLL_VDDM                : 2;   ///<BIT [24:23] PLL A VCO Supply Control.
        uint32_t PLL_VDDL                : 3;   ///<BIT [27:25] PLL A Internal VDD Supply Control.
        uint32_t PLL_TEST_ANA            : 4;   ///<BIT [31:28] PLL A Test-out Select.
    } b;
} PllCtrl5_t;

/// @brief the register of PLL control
typedef struct
{
    PllCtrl1_t ctrl1;
    PllCtrl2_t ctrl2;
    PllCtrl3_t ctrl3;
    PllCtrl4_t ctrl4;
    PllCtrl5_t ctrl5;
    uint8_t reserved[12];
} PllCtrl_t;

/// @brief TBG clock settings table
typedef struct
{
    uint32_t refDiv;        ///< Reference Clock Divider
    uint32_t fbDiv;         ///< Feedback Clock Divider
    uint32_t postDiv;       ///< Post Clock Divider

    uint32_t bwSel;         ///< PLL Bandwidth Select
    uint32_t icp;           ///< Charge Pump Current

    uint32_t kvco;          ///< KVCO for different frequency ranges

    uint32_t freqOfffsetEn; ///< PLL Frequency Offset Enable
    uint32_t freqOffset;    ///< PLL Frequency Offset

    uint32_t piEn;          ///< PLL Phase Interpolator Enable
    uint32_t piIntpi;       ///< PLL Phase Interpolator Bias Current
} TbgPllTable_t;

/// @brief PLLB clock and module clock setting table
typedef struct
{
    uint32_t pllbFreqMhz;

    uint8_t r8Cluster0Div;
    uint8_t r8Cluster1Div;

    uint8_t cpucsDiv;
    uint8_t ecuDiv;
} PllbClockTable_t;

/// @brief PLLC clock and module clock setting table
typedef struct
{
    uint32_t pllcFreqMhz;

    uint8_t traceDiv;
    uint8_t bcmDiv;
    uint8_t dsmDiv;
    uint8_t mcuDiv;
    uint8_t ldpcDiv;
    uint8_t nvmeDiv;
    uint8_t pciAxiDiv;
    uint8_t sysAxiDiv;
    uint8_t uartDiv;
    uint8_t timerDiv;
    uint8_t r8Cluster0Div;
    uint8_t r8Cluster1Div;
} PllcClockTable_t;

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static volatile PllCtrl_t* GetPllRegisterBase(ClockId_t clockId);
       uint32_t GetPllFreq(ClockId_t clockId);
static uint32_t CalcPllIcp(uint32_t clk);
static uint32_t CalcPllKvco(uint32_t clk);
static Error_t CalcPllParam(uint32_t refClk, uint32_t tgtClk, TbgPllTable_t* pTbgTab);
static void SetupPll(ClockId_t clockId, TbgPllTable_t const* pTbgTab);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief Save the value of oscillator clock frequency in MHz unit
static uint32_t gOscFreqMhz = 40;

/// @brief PLLB clock tree setting table
static const PllbClockTable_t pllbClockTable[] =
{
    /// PLLB  CLUSTER0, CLUSTER1, CPUCS, ECU
    {   1000, 0,        0,        2,     2 },
    {   1000, 1,        1,        2,     2 }
};

/// @brief PLLC clock tree setting table
static const PllcClockTable_t pllcClockTable[] =
{
    /// PLLC, TRACE, BCM, DSM, PHY_MCU, LDPC, NVMe, PCIE, SYS_AXI, UART, TIMER, CLUSTER0, CLUSTER1
    {   1200, 6,     3,   3,   3,       2,    2,    2,    2,       4 ,   4,     1,        1      }
};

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
    @brief One-time initialization of clock.

    @details
            - Setup the OSC clock in HAL.
            - Select clock source from PLL or OSC.
            - Setup the Clock tree for TBG_B and TBG_C.

    @param[in]  oscFreqMhz    oscillator frequency

    @return     void
**/
//-----------------------------------------------------------------------------
void HalClock_OneTimeInit(uint32_t oscFreqMhz)
{
    /// Save the OSC clock frequency.
    gOscFreqMhz = oscFreqMhz;

    /// Bypass PLL.
    rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 1;
    rClockAndPll.pllbControl1.b.PLLB_BYPASS_EN = 1;
    rClockAndPll.pllcControl1.b.PLLC_BYPASS_EN = 1;
    rClockAndPll.plldControl1.b.PLLD_BYPASS_EN = 1;

    /// Set clock source to PLL clock, but PLL default status is BY_PASS mode.
    rClockAndPll.clockSelectionControl.b.CPUC0_OSC_CLK_SEL = cPllClock;
    rClockAndPll.clockSelectionControl.b.CPUC1_OSC_CLK_SEL = cPllClock;
    rClockAndPll.clockSelectionControl.b.DDR_PHY_OSC_CLK_SEL = cPllClock;
    rClockAndPll.clockSelectionControl.b.FCT_OSC_CLK_SEL = cPllClock;
    rClockAndPll.clockSelectionControl.b.CPUCS_OSC_CLK_SEL = cPllClock;
    rClockAndPll.clockSelectionControl.b.SYSAXI_OSC_CLK_SEL = cPllClock;
    rClockAndPll.clockSelectionControl.b.PCIAXI_OSC_CLK_SEL = cPllClock;
    rClockAndPll.clockSelectionControl.b.NVME_OSC_CLK_SEL = cPllClock;
    rClockAndPll.clockSelectionControl.b.LDPC_OSC_CLK_SEL = cPllClock;
    rClockAndPll.clockSelectionControl.b.MCU_OSC_CLK_SEL = cPllClock;
    rClockAndPll.clockSelectionControl.b.DSM_OSC_CLK_SEL = cPllClock;
    rClockAndPll.clockSelectionControl.b.BCM_OSC_CLK_SEL = cPllClock;
    rClockAndPll.clockSelectionControl.b.TRACE_OSC_CLK_SEL = cPllClock;
    rClockAndPll.clockSelectionControl.b.ECC_OSC_CLK_SEL = cPllClock;

    rClockAndPll.clockSelectionControl.b.UART_OSC_CLK_SEL = cPllClock;
    rClockAndPll.clockSelectionControl.b.COUNTER_OSC_CLK_SEL = cPllClock;

    /// Select clock source between PLLB and PLLC.
    rClockAndPll.tbgSelection.b.CPUC0_TBG_SEL = 1;            ///< default use PLLC in B0
    rClockAndPll.tbgSelection.b.CPUC1_TBG_SEL = 1;            ///< default use PLLC in B0
    rClockAndPll.tbgSelection.b.CPUCS_TBG_SEL = 0;
    rClockAndPll.tbgSelection.b.ECC_TBG_SEL = 0;

    rClockAndPll.tbgSelection.b.TRACE_TBG_SEL = 1;
    rClockAndPll.tbgSelection.b.BCM_TBG_SEL = 1;
    rClockAndPll.tbgSelection.b.DSM_TBG_SEL = 1;
    rClockAndPll.tbgSelection.b.MCU_TBG_SEL = 1;
    rClockAndPll.tbgSelection.b.LDPC_TBG_SEL = 1;
    rClockAndPll.tbgSelection.b.NVME_TBG_SEL = 1;
    rClockAndPll.tbgSelection.b.PCIAXI_TBG_SEL = 1;
    rClockAndPll.tbgSelection.b.SYSAXI_TBG_SEL =1;
    rClockAndPll.tbgSelection.b.UART_TBG_SEL = 1;
    rClockAndPll.tbgSelection.b.COUNTER_TBG_SEL = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Save the OSC clock (MHz).

    @param[in]  oscFreqMhz    oscillator frequency

    @return     void
**/
//-----------------------------------------------------------------------------
void HalClock_SetOscClock(uint32_t oscFreqMhz)
{
    /// Save the OSC clock frequency.
    gOscFreqMhz = oscFreqMhz;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the OSC clock (MHz).

    @param[in]  non

    @return     oscFreqMhz    oscillator frequency
                              By default, this value is 40 if firmware don't set Osc clock
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetOscClock(void)
{
    return gOscFreqMhz;
}

//-----------------------------------------------------------------------------
/**
    @brief Set DDR clock frequency

    @param[in]  freqMhz     select the frequency of DDR to set corresponding frequency

    @return     uint32_t    actually frequency of DDR in Mhz unit.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_SetDdrClock(DdrClockFreq_t freqMhz)
{
    TbgPllTable_t tbgTab;
    Error_t error;

    error = CalcPllParam(gOscFreqMhz, freqMhz, &tbgTab);
    if (error != cEcNoError)
    {
        return gOscFreqMhz;
    }

    /// Power on the DDR Phy.
    HalPmu_ConfigDdrPhyPowerDownByHwardware(false);
    HalPmu_ConfigDdrPhyPowerMode(cDdrPhyPowerUp);

    SetupPll(cClockTbgA, &tbgTab);

    return freqMhz;
}

//-----------------------------------------------------------------------------
/**
    @brief Set R8 Cluster clock frequency

    @param[in]  freqId      select the index of the frequency of R8 cluster to set corresponding frequency

    @return     uint32_t    actually set the frequency of R8 cluster in Mhz unit, 0: fail to set the target frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_SetR8Clock(R8ClockFreq_t freqId)
{
    TbgPllTable_t tbgTab;
    Error_t error;

    if (freqId >= (sizeof(pllbClockTable) / sizeof(PllbClockTable_t)))
    {
        return 0;
    }

    error = CalcPllParam(gOscFreqMhz, pllbClockTable[freqId].pllbFreqMhz, &tbgTab);
    if (error != cEcNoError)
    {
        return 0;
    }

    if (freqId == cR8ClockFreq1000Mhz)
    {
        rClockAndPll.tbgSelection.b.CPUC0_TBG_SEL = 0;
        rClockAndPll.tbgSelection.b.CPUC1_TBG_SEL = 0;
        rClockAndPll.clockDividerControl0.b.CPUC0_CLKDIV_SEL = pllbClockTable[freqId].r8Cluster0Div;
        rClockAndPll.clockDividerControl0.b.CPUC1_CLKDIV_SEL = pllbClockTable[freqId].r8Cluster1Div;
    }

    rClockAndPll.clockDividerControl1.b.CPUCS_CLKDIV_SEL = pllbClockTable[freqId].cpucsDiv;
    rClockAndPll.clockDividerControl0.b.ECC_CLKDIV_SEL = pllbClockTable[freqId].ecuDiv;

    SetupPll(cClockTbgB, &tbgTab);

    if (freqId == cR8ClockFreq1000Mhz)
    {
        return pllbClockTable[freqId].pllbFreqMhz / pllbClockTable[freqId].r8Cluster0Div;
    }
    else
    {
        return pllcClockTable[freqId].pllcFreqMhz / pllcClockTable[freqId].r8Cluster0Div;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set System AXI module (incuding ECC, LDPC, etc.) clock frequency

    @param[in]  freqId      select the index of the frequency to set corresponding frequency

    @return     uint32_t    set frequency of SysAxi in Mhz unit, 0: fail to set the target frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_SetSysClock(SysClockFreq_t freqId)
{
    TbgPllTable_t tbgTab;
    Error_t error;

    if (freqId >= (sizeof(pllcClockTable) / sizeof(PllcClockTable_t)))
    {
        return 0;
    }

    error = CalcPllParam(gOscFreqMhz, pllcClockTable[freqId].pllcFreqMhz, &tbgTab);
    if (error != cEcNoError)
    {
        return 0;
    }

    rClockAndPll.clockDividerControl0.b.TRACE_CLKDIV_SEL = pllcClockTable[freqId].traceDiv;
    rClockAndPll.clockDividerControl0.b.BCM_CLKDIV_SEL = pllcClockTable[freqId].bcmDiv;
    rClockAndPll.clockDividerControl0.b.DSM_CLKDIV_SEL = pllcClockTable[freqId].dsmDiv;
    rClockAndPll.clockDividerControl0.b.MCU_CLKDIV_SEL = pllcClockTable[freqId].mcuDiv;
    rClockAndPll.clockDividerControl0.b.LDPC_CLKDIV_SEL = pllcClockTable[freqId].ldpcDiv;
    rClockAndPll.clockDividerControl0.b.NVME_CLKDIV_SEL = pllcClockTable[freqId].nvmeDiv;
    rClockAndPll.clockDividerControl0.b.PCIAXI_CLKDIV_SEL = pllcClockTable[freqId].pciAxiDiv;

    rClockAndPll.clockDividerControl1.b.SYSAXI_CLKDIV_SEL = pllcClockTable[freqId].sysAxiDiv;
    rClockAndPll.clockDividerControl1.b.UART_CLKDIV_SEL = pllcClockTable[freqId].uartDiv;
    rClockAndPll.clockDividerControl1.b.COUNTER_CLKDIV_SEL = pllcClockTable[freqId].timerDiv;

    if (rClockAndPll.tbgSelection.b.CPUC0_TBG_SEL == 1)
    {
        rClockAndPll.clockDividerControl0.b.CPUC0_CLKDIV_SEL = pllcClockTable[freqId].r8Cluster0Div;
        rClockAndPll.clockDividerControl0.b.CPUC1_CLKDIV_SEL = pllcClockTable[freqId].r8Cluster1Div;
    }

    SetupPll(cClockTbgC, &tbgTab);

    return pllcClockTable[freqId].pllcFreqMhz / pllcClockTable[freqId].sysAxiDiv;
}

//-----------------------------------------------------------------------------
/**
    @brief Set NAND PHY clock frequency

    @param[in]  freqMhz     select of the frequency of NAND PHY clock to set corresponding frequency

    @return     uint32_t    actually set the frequency of NAND PHY clock in Mhz unit.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_SetNandPhyClock(NandPhyClockFreq_t freqMhz)
{
    TbgPllTable_t tbgTab;
    Error_t error;

    error = CalcPllParam(gOscFreqMhz, freqMhz, &tbgTab);
    if (error != cEcNoError)
    {
        return gOscFreqMhz;
    }

    SetupPll(cClockTbgD, &tbgTab);

    return freqMhz;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable clock source of module.

    @param[in]  moduleId     specified the index of module to enable/disable module's clock
    @param[in]  enable       if(enable == true): moduleId used to enbale corresponding module's clock source
                             if(enable == false): moduleId used to disable corresponding module's clock source

    @return     void
**/
//-----------------------------------------------------------------------------
void HalClock_EnableClock(ModuleClkId_t moduleId, bool enable)
{
    if (moduleId == cFctClkId)
    {
        if (enable == true)
        {
            rClockAndPll.clockDisableControl1.all &= 0xFFFF0000;
        }
        else
        {
            rClockAndPll.clockDisableControl1.all |= 0xFFFF;
        }

        return;
    }

    if (enable == true)
    {
        rClockAndPll.clockDisableControl0.all &= (~moduleId);
    }
    else
    {
        rClockAndPll.clockDisableControl0.all |= moduleId;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Select clock source between PLL and OSC for module.

    @details
            - moduleId can't be cAmb0ClkId, cAmb1ClkId, c0p5mClkId and cAvsClkId.

    @param[in]  moduleId     select clock source for specified module
    @param[in]  clockSource  if(clockSource == cPllClock): moduleId used to select PLL clock for module
                             if(clockSource == cOscClock): moduleId used to select OSC clock for module

    @return     void
**/
//-----------------------------------------------------------------------------
void HalClock_SelectModuleClock(ModuleClkId_t moduleId, ClockSourceType_t clockSource)
{
    if (clockSource == cPllClock)
    {
        rClockAndPll.clockSelectionControl.all |= moduleId;
    }
    else
    {
        rClockAndPll.clockSelectionControl.all &= (~moduleId);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Return Ddr clock frequency.

    @param[in]  void

    @return     uint32_t   Ddr source clock frequency in MHz unit, 0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetDdrClock(void)
{
    return GetPllFreq(cClockTbgA);
}

//-----------------------------------------------------------------------------
/**
    @brief Return the clock frequency of 4-core Cortex-R8 cluster 0.

    @param[in]  void

    @return     uint32_t   return source clock frequency of 4-core Cortex-R8 cluster 0 in MHz unit
                           0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetR8Cluster0Clock(void)
{
    uint32_t divider;

    if (rClockAndPll.clockSelectionControl.b.CPUC0_OSC_CLK_SEL == 0)
    {
        return gOscFreqMhz;
    }

    divider = rClockAndPll.clockDividerControl0.b.CPUC0_CLKDIV_SEL;
    if (divider == 0)
    {
        divider = 1;
    }

    if (rClockAndPll.tbgSelection.b.CPUC0_TBG_SEL == 0)
    {
        return GetPllFreq(cClockTbgB) / divider;
    }
    else
    {
        return GetPllFreq(cClockTbgC) / divider;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Return the clock frequency of 4-core Cortex-R8 cluster 1.

    @param[in]  void

    @return     uint32_t   return source clock frequency of 4-core Cortex-R8 1 in MHz unit
                           0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetR8Cluster1Clock(void)
{
    uint32_t divider;

    if (rClockAndPll.clockSelectionControl.b.CPUC1_OSC_CLK_SEL == 0)
    {
        return gOscFreqMhz;
    }

    divider = rClockAndPll.clockDividerControl0.b.CPUC1_CLKDIV_SEL;
    if (divider == 0)
    {
        divider = 1;
    }

    if (rClockAndPll.tbgSelection.b.CPUC1_TBG_SEL == 0)
    {
        return GetPllFreq(cClockTbgB) / divider;
    }
    else
    {
        return GetPllFreq(cClockTbgC) / divider;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Returns the clock frequency of System AXI.

    @param[in]  void

    @return     uint32_t   Returns the clock frequency of System AXI.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetSysClock(void)
{
    uint32_t divider;

    if (rClockAndPll.clockSelectionControl.b.SYSAXI_OSC_CLK_SEL == 0)
    {
        return gOscFreqMhz;
    }

    divider = rClockAndPll.clockDividerControl1.b.SYSAXI_CLKDIV_SEL;
    if (divider == 0)
    {
        divider = 1;
    }

    if (rClockAndPll.tbgSelection.b.SYSAXI_TBG_SEL == 0)
    {
        return GetPllFreq(cClockTbgB) / divider;
    }
    else
    {
        return GetPllFreq(cClockTbgC) / divider;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Return UART clock frequency.

    @param[in]  void

    @return     uint32_t   Uart source clock frequency in MHz unit, 0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetUartClock(void)
{
    uint32_t divider;

    if (rClockAndPll.clockSelectionControl.b.UART_OSC_CLK_SEL == 0)
    {
        return gOscFreqMhz;
    }

     divider = rClockAndPll.clockDividerControl1.b.UART_CLKDIV_SEL;
     if (divider == 0)
     {
         divider = 1;
     }

    if (rClockAndPll.tbgSelection.b.UART_TBG_SEL == 0)
    {
        return GetPllFreq(cClockTbgB) / divider;
    }
    else
    {
        return GetPllFreq(cClockTbgC) / divider;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Return Timer clock frequency.

    @param[in]  void

    @return     uint32_t   Timer source clock frequency in Hz unit, 0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetTimerClock(void)
{
    uint32_t divider;

    if (rClockAndPll.clockSelectionControl.b.COUNTER_OSC_CLK_SEL == 0)
    {
        return gOscFreqMhz * MHZ;
    }

    divider = rClockAndPll.clockDividerControl1.b.COUNTER_CLKDIV_SEL;
    if (divider == 0)
    {
        divider = 1;
    }

    if (rClockAndPll.tbgSelection.b.COUNTER_TBG_SEL == 0)
    {
        return (GetPllFreq(cClockTbgB) / divider * MHZ);
    }
    else
    {
        return (GetPllFreq(cClockTbgC) / divider * MHZ);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Return NVME clock frequency.

    @param[in]  void

    @return     uint32_t   NVME source clock frequency in MHz unit, 0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetNvmeClock(void)
{
    uint32_t divider;

    if (rClockAndPll.clockSelectionControl.b.NVME_OSC_CLK_SEL == 0)
    {
        return gOscFreqMhz;
    }

    divider = rClockAndPll.clockDividerControl0.b.NVME_CLKDIV_SEL;
    if (divider == 0)
    {
        divider = 1;
    }

    if (rClockAndPll.tbgSelection.b.NVME_TBG_SEL == 0)
    {
        return GetPllFreq(cClockTbgB) / divider;
    }
    else
    {
        return GetPllFreq(cClockTbgC) / divider;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief check if pcie Ref CK ready

    @param[in]  portId    Pcie port index

    @return     true:     Ref CK ready
                false     Ref CK not ready
**/
//-----------------------------------------------------------------------------
DRAM_CODE bool HalClock_IsPcieRefCkRdy(PciePort_t portId)
{
    if (portId > cPciePort1)
    {
        return false;
    }

    if (portId == cPciePort0)
    {
        return (rClockAndPll.pcieRefclkControl.b.PCIE_0_CK_RX_RDY_RAW == 1)? true:false;
    }
    else //(portId == cPciePort1)
    {
        return (rClockAndPll.pcieRefclkControl.b.PCIE_1_CK_RX_RDY_RAW == 1)? true:false;
    }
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
Error_t HalClock_ConfigPcieRefClockGlitchFilter(PciePort_t portId, PcieGlitchFilter_t filterId)
{
    if ((portId > cPciePort1) || (filterId >= cInvalidFilter))
    {
        return cEcInvalidParameter;
    }

    //PCIE_X Glitch Filter Select works with the bit PCIE_X Glitch Filter Select 1 to enable glitch
    //removal in the Rx signals by enabling a filter that is a multiple of the refined CLKOUT_OSC signal.
    //{PCIE_X Glitch Filter Select 1, PCIE_X Glitch Filter Select}:00: IT filter; 01: 2T filter; 10: 4T filter; 11: No filter

    Error_t result = cEcNoError;

    switch (filterId)
    {
        case c1TFilter:
            rClockAndPll.pcie0RefClockControl[portId].b.PCIE_0_GLITCH_RX_SEL_1 = 0;
            rClockAndPll.pcie0RefClockControl[portId].b.PCIE_0_GLITCH_RX_SEL = 0;
            break;

        case c2TFilter:
            rClockAndPll.pcie0RefClockControl[portId].b.PCIE_0_GLITCH_RX_SEL_1 = 0;
            rClockAndPll.pcie0RefClockControl[portId].b.PCIE_0_GLITCH_RX_SEL = 1;
            break;

        case c4TFilter:
            rClockAndPll.pcie0RefClockControl[portId].b.PCIE_0_GLITCH_RX_SEL_1 = 1;
            rClockAndPll.pcie0RefClockControl[portId].b.PCIE_0_GLITCH_RX_SEL = 0;
            break;

        case cNoFilter:
            rClockAndPll.pcie0RefClockControl[portId].b.PCIE_0_GLITCH_RX_SEL_1 = 1;
            rClockAndPll.pcie0RefClockControl[portId].b.PCIE_0_GLITCH_RX_SEL = 1;
            break;

        default:
            result = cEcInvalidParameter;
            break;
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Config Pcie Reference Clock

    @param[in]  portId    Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalClock_ConfigPcieRefClock(PciePort_t portId)
{
    if (portId > cPciePort1)
    {
        return;
    }

    rClockAndPll.pcie0RefClockControl[portId].b.PCIE_0_DELAY_RX_SEL = 1;
    rClockAndPll.pcie0RefClockControl[portId].b.PCIE_0_DIV_RX = 0x9;
    rClockAndPll.pcie0RefClockControl[portId].b.PCIE_0_GLITCH_RX_SEL = 1;
    rClockAndPll.pcie0RefClockControl[portId].b.PCIE_0_PU_OSC = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Button reset Pcie controller(reset Pcie Mac)
           This function should called first when a rising edge PERST# interrupt is
           triggered

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalClock_PcieButtonReset(PciePort_t portId)
{
    if (portId == cPciePort0)
    {
        rClockAndPll.pcieResetControl.b.PCIE_X4_BUTTON_RST = 1;
        HalCpu_DelayUsec(10);
        rClockAndPll.pcieResetControl.b.PCIE_X4_BUTTON_RST = 0;
    }
    else  //(portId == cPciePort1)
    {
        rClockAndPll.pcieResetControl.b.PCIE_X2_BUTTON_RST = 1;
        HalCpu_DelayUsec(10);
        rClockAndPll.pcieResetControl.b.PCIE_X2_BUTTON_RST = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief cold reset Pcie controller(reset Pcie phy and Mac)

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
// DRAM_CODE void HalClock_PcieColdReset(PciePort_t portId)
void HalClock_PcieColdReset(PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        rClockAndPll.pcieResetControl.b.PCIE_X4_COLD_RST = 1;
        HalCpu_DelayUsec(10);
        rClockAndPll.pcieResetControl.b.PCIE_X4_COLD_RST = 0;
    }
    else  //(portId == cPciePort1)
    {
        rClockAndPll.pcieResetControl.b.PCIE_X2_COLD_RST = 1;
        HalCpu_DelayUsec(10);
        rClockAndPll.pcieResetControl.b.PCIE_X2_COLD_RST = 0;
    }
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
Error_t HalClock_EnablePcieRxClkRdyIntr(uint32_t intrBit, bool enable)
{
    uint32_t value = rClockAndPll.pcieRefclkControl.all;

    //avoid misclear other interrupt status bit due to W1C
    value &= ~PCIE_REFCLK_RDY_INTR_STATUS_VALUE;

    //only retain enable bits,discard other bits.
    intrBit &= PCIE_REFCLK_RDY_INTR_ENABLE_VALUE;

    if(enable)
    {
        value &= (~intrBit);
    }
    else
    {
        value |= intrBit;
    }

    rClockAndPll.pcieRefclkControl.all = value;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief get interrupt status to PCIE_0/1 Clock RX ready

    @param[in]  void

    @return     uint32_t        refer to PcieRefClkRxRdyIntrStatus_t
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetPcieRxClkRdyIntrStatus(void)
{
    return rClockAndPll.pcieRefclkControl.all & PCIE_REFCLK_RDY_INTR_STATUS_VALUE;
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
Error_t HalClock_ClrPcieRxClkRdyIntrStatus(uint32_t intrStatus)
{
    uint32_t value = rClockAndPll.pcieRefclkControl.all & PCIE_REFCLK_RDY_INTR_ENABLE_VALUE;

    intrStatus &= PCIE_REFCLK_RDY_INTR_STATUS_VALUE;

    //avoid set interrrupt mask bit when clear interrupt status
    rClockAndPll.pcieRefclkControl.all = value | intrStatus;

    return cEcNoError;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Get TBG register base

    @param[in]  clockId     clock Id

    @return     PllCtrl_t   return the specified id TBG register's address
**/
//-----------------------------------------------------------------------------
static volatile PllCtrl_t* GetPllRegisterBase(ClockId_t clockId)
{
    uint32_t addr = (uint32_t)&rClockAndPll.pllaControl1.all;

    return (volatile PllCtrl_t*)(addr + (uint32_t)clockId * 0x20);
}

//-----------------------------------------------------------------------------
/**
    @brief Get PLL Clock frequency in MHz unit.

    @param[in]  clockId     clock Id

    @return     uint32_t    clock frequency in Mhz unit.
**/
//-----------------------------------------------------------------------------
uint32_t GetPllFreq(ClockId_t clockId)
{
    volatile PllCtrl_t* pPllCtrl = GetPllRegisterBase(clockId);

    if (clockId == cClockOsc || pPllCtrl->ctrl1.b.PLL_BYPASS_EN)
    {
        return gOscFreqMhz;
    }

    uint32_t pllFreq = GET_TBG_FREQ(gOscFreqMhz, pPllCtrl->ctrl3.b.PLL_REFDIV, pPllCtrl->ctrl1.b.PLL_FBDIV, pPllCtrl->ctrl1.b.PLL_CLKOUT_SE_DIV_SEL);

    /// Calculate the offset offset.
    if(pPllCtrl->ctrl2.b.PLL_FREQ_OFFSET_EN)
    {
        uint32_t flag = pPllCtrl->ctrl2.b.PLL_FREQ_OFFSET >> 16;
        uint32_t freqOffset = pPllCtrl->ctrl2.b.PLL_FREQ_OFFSET & 0xFFFF;
        uint32_t freqPercent = (freqOffset * 10000) / 0x100000;

        if(flag)
        {
            pllFreq = (pllFreq * (10000 + freqPercent) + 5000) / 10000;
        }
        else
        {
            pllFreq = (pllFreq * (10000 - freqPercent) + 5000) / 10000;
        }
    }

    return pllFreq;
}

//-----------------------------------------------------------------------------
/**
    @brief Calculates the current for the PLL charge-pump.

    @param[in]  clk         the clock(MHz) of referrence clock divids ref-divider

    @return     uint32_t    return the value for the charge pump current
**/
//-----------------------------------------------------------------------------
static uint32_t CalcPllIcp(uint32_t clk)
{
    if(clk < 9)
    {
        return 3;
    }
    else if(clk < 11)
    {
        return 2;
    }
    else if(clk < 13)
    {
        return 1;
    }
    else if(clk < 16)
    {
        return 0;
    }
    else if(clk < 18)
    {
        return 7;
    }
    else if(clk < 22)
    {
        return 6;
    }
    else if(clk < 26)
    {
        return 5;
    }
    else
    {
        return 4;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Calculates the KVCO of PLL for different frequency ranges.

    @param[in]  clk         the clock(MHz) of KVCO

    @return     uint32_t    return PLL KVCO  for different frequency ranges
**/
//-----------------------------------------------------------------------------
static uint32_t CalcPllKvco(uint32_t clk)
{
    if(clk < 1150)
    {
        return 1;
    }
    else if(clk < 1250)
    {
        return 2;
    }
    else if(clk < 1400)
    {
        return 3;
    }
    else if(clk < 1550)
    {
        return 4;
    }
    else if(clk < 1650)
    {
        return 5;
    }
    else if(clk < 1800)
    {
        return 6;
    }
    else if(clk < 1950)
    {
        return 7;
    }
    else if(clk < 2170)
    {
        return 8;
    }
    else if(clk < 2500)
    {
        return 9;
    }
    else if(clk < 2800)
    {
        return 0xA;
    }
    else if(clk < 3100)
    {
        return 0xB;
    }
    else if(clk < 3450)
    {
        return 0xC;
    }
    else if(clk < 3750)
    {
        return 0xD;
    }
    else
    {
        return 0xE;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Compute and return frequency TBG register value.

    @param[in]  refClk      input clock in MHz
    @param[in]  tgtClk      output clock in MHz
    @param[in]  pTbgTab     the pointer of TBG parameters table

    @return     Error_t     cEcNoError: get parameters success
                            cEcError: get parameters failed
**/
//-----------------------------------------------------------------------------
static Error_t CalcPllParam(uint32_t refClk, uint32_t tgtClk, TbgPllTable_t* pTbgTab)
{
    uint32_t refDiv, pstDiv, fbDiv;
    uint32_t calcFreq;

    /// Guess the decimal part of clock, example: 666MHz should be 666.66...MHz
    uint32_t decimal = (tgtClk % 10) * 11;

    /// Calculates ref clock divider
    for (refDiv = 1; refDiv < 512; refDiv++)
    {
        /// 8 MHz < (REFCLK/REFDIV) < 32 MHz
        if(refClk / refDiv >= 32)
        {
            continue;
        }
        if(refClk / refDiv < 8)
        {
            break;
        }

        /// Calculates post divider
        for (pstDiv = 1; pstDiv < 512; pstDiv++)
        {
            /// The VCO should run from 1 GHz to 4.2 GHZ
            if(tgtClk * pstDiv < 1000)
            {
                continue;
            }
            if(tgtClk * pstDiv > 4300)
            {
                break;
            }

            /// Calculates feedback divider
            for (fbDiv = 1; fbDiv < 512; fbDiv++)
            {
                calcFreq = GET_TBG_FREQ(refClk * 100, refDiv, fbDiv, pstDiv);
                if(calcFreq == tgtClk * 100 + decimal)
                {
                    pTbgTab->refDiv = refDiv;
                    pTbgTab->fbDiv = fbDiv;
                    pTbgTab->postDiv = pstDiv;

                    pTbgTab->bwSel = refClk / refDiv < 16 ? 0 : 1;
                    pTbgTab->icp = CalcPllIcp(refClk / refDiv);
                    pTbgTab->kvco = CalcPllKvco(tgtClk * pstDiv);

                    return cEcNoError;
                }
            }
        }
    }

    return cEcError;
}

//-----------------------------------------------------------------------------
/**
    @brief Setup PLL control register

    @param[in]  clockId     clock ID
    @param[in]  pTbgTab     PLL control register parameters

    @return     void
**/
//-----------------------------------------------------------------------------
static void SetupPll(ClockId_t clockId, TbgPllTable_t const* pTbgTab)
{
    volatile PllCtrl_t* rpPllCtrl;

    rpPllCtrl = GetPllRegisterBase(clockId);

    /// Bypass PLL and reset
    rpPllCtrl->ctrl1.b.PLL_BYPASS_EN = 1;
    rpPllCtrl->ctrl3.b.PLL_RST = 1;
    rpPllCtrl->ctrl3.b.PLL_RST = 0;

    /// Disable frequency offset.
    rpPllCtrl->ctrl2.b.PLL_FREQ_OFFSET_EN = 0;
    rpPllCtrl->ctrl2.b.PLL_FREQ_OFFSET = 0;
    rpPllCtrl->ctrl2.b.PLL_FREQ_OFFSET_MODE_SEL = 0;
    rpPllCtrl->ctrl2.b.PLL_FREQ_OFFSET_VALID = 0;
    /// Disable phase interpolator.
    rpPllCtrl->ctrl3.b.PLL_PI_EN = 0;
    rpPllCtrl->ctrl3.b.PLL_PI_LOOP_MD = 0;
    /// Disable spread spectrum.
    rpPllCtrl->ctrl4.b.PLL_SSC_CLK_EN = 0;

    /// Set up PLL dividers.
    rpPllCtrl->ctrl3.b.PLL_REFDIV = pTbgTab->refDiv;            ///< Referencse divider

    rpPllCtrl->ctrl1.b.PLL_BW_SEL = pTbgTab->bwSel;             ///< PLL bandwidth select
    rpPllCtrl->ctrl2.b.PLL_ICP = pTbgTab->icp;                  ///< ICP

    rpPllCtrl->ctrl1.b.PLL_FBDIV = pTbgTab->fbDiv;              ///< Feedback divider

    rpPllCtrl->ctrl1.b.PLL_KVCO = pTbgTab->kvco;                ///< KVCO

    rpPllCtrl->ctrl1.b.PLL_CLKOUT_SE_DIV_SEL = pTbgTab->postDiv;///< Post divider

    /// Wait PLL locked.
    Mrvl_WaitUntil(rpPllCtrl->ctrl1.b.PLL_LOCK, 200, NULL);

    /// Enable PLL
    rpPllCtrl->ctrl1.b.PLL_BYPASS_EN = 0;
}
