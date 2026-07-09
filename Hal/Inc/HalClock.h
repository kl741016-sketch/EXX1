// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file HalClock.h
*
* The Clock and TBG(Time Base Generator) module APIs header file.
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
/// @brief Clock source selection type definition
typedef enum
{
    cOscClock = 0,              /// Oscillator clock source
    cPllClock                   /// PLL clock source
} ClockSourceType_t;

/// @brief the index definition of module clock
typedef enum
{
    cFctClkId         = BIT(0),
    cDdrPhyClkId      = BIT(1),
    cTimerClkId       = BIT(6),
    cUartClkId        = BIT(7),
    cCpuCsClkId       = BIT(8),
    cSysAxiClkId      = BIT(9),
    cPciAxiClkId      = BIT(10),
    cNvmeClkId        = BIT(11),
    cLdpcClkId        = BIT(12),
    cMcuClkId         = BIT(13),
    cDsmClkId         = BIT(14),
    cBcmClkId         = BIT(15),
    cTraceClkId       = BIT(20),
    cEccClkId         = BIT(21),
    cR8Cluster1ClkId  = BIT(22),
    cR8Cluster0ClkId  = BIT(23),
    c0p5mClkId        = BIT(30),
    cAvsClkId         = BIT(31)
} ModuleClkId_t;

/// @brief PCIe Glitch Filter definition
typedef enum
{
    c1TFilter = 0,      //1T Filter
    c2TFilter = 1,      //2T Filter
    c4TFilter = 2,      //4T Filter
    cNoFilter = 3,      //No Filter
    cInvalidFilter
} PcieGlitchFilter_t;

/// @brief DDR clock frequency's index definition
typedef enum
{
    cDdrClockFreq600Mhz  = 600,
    cDdrClockFreq1200Mhz = 1200,
    cDdrClockFreq1600Mhz = 1600,
    cDdrClockFreq2133Mhz = 2133,
    cDdrClockFreq2400Mhz = 2400,
    cDdrClockFreq3200Mhz = 3200,
} DdrClockFreq_t;

/// @brief Cortex-R8 clock frequency's index definition
typedef enum
{
    cR8ClockFreq1200MhzB0 = 0,                     ///< only used for B0, move PLL source from PLLB to PLLC
    cR8ClockFreq1000Mhz,
    cR8ClockFreqInvalid
} R8ClockFreq_t;

/// @brief SysAxi clock frequency's index definition
typedef enum
{
    cSysClockFreq600Mhz = 0,
    cSysClockFreqInvalid
} SysClockFreq_t;

/// @brief NAND PHY clock frequency's index definition
typedef enum
{
    cNandPhyClockFreq200Mhz = 200,          //NAND Data Transfer Rate - 100Mbps
    cNandPhyClockFreq400Mhz = 400,          //NAND Data Transfer Rate - 200Mbps
    cNandPhyClockFreq533Mhz = 533,          //NAND Data Transfer Rate - 266Mbps
    cNandPhyClockFreq667Mhz = 667,          //NAND Data Transfer Rate - 333Mbps
    cNandPhyClockFreq800Mhz = 800,          //NAND Data Transfer Rate - 400Mbps
    cNandPhyClockFreq1066Mhz = 1066,        //NAND Data Transfer Rate - 533Mbps
    cNandPhyClockFreq1200Mhz = 1200,        //NAND Data Transfer Rate - 600Mbps
    cNandPhyClockFreq1333Mhz = 1333,        //NAND Data Transfer Rate - 667Mbps
    cNandPhyClockFreq1600Mhz = 1600,        //NAND Data Transfer Rate - 800Mbps
    cNandPhyClockFreq2133Mhz = 2133,        //NAND Data Transfer Rate - 1066Mbps
    cNandPhyClockFreq2400Mhz = 2400,        //NAND Data Transfer Rate - 1200Mbps
    cNandPhyClockFreq2666Mhz = 2666,        //NAND Data Transfer Rate - 1333Mbps
    cNandPhyClockFreq2933Mhz = 2933,        //NAND Data Transfer Rate - 1466Mbps
    cNandPhyClockFreq3200Mhz = 3200,        //NAND Data Transfer Rate - 1600Mbps
} NandPhyClockFreq_t;

/// @brief type of PCIE_0/1 Clock RX ready interrupt
typedef enum
{
    cPciePort0RefClkRxRdyRisingIntrEnableBit  = BIT(0),    ///< interrupt for rising  edge of PCIE_0_CK_RX_RDY
    cPciePort0RefClkRxRdyFallingIntrEnableBit = BIT(2),    ///< interrupt for falling  edge of PCIE_0_CK_RX_RDY
    cPciePort1RefClkRxRdyRisingIntrEnableBit  = BIT(16),   ///< interrupt for rising  edge of PCIE_1_CK_RX_RDY
    cPciePort1RefClkRxRdyFallingIntrEnableBit = BIT(18)    ///< interrupt for falling  edge of PCIE_1_CK_RX_RDY
}PcieRefClkRxRdyIntrEnableBit_t;

///  @brief mask for pcie ref clock ready status
typedef enum
{
    cPciePort0RefClkRxRdyRisingIntrStatus   = BIT(1),   ///< status for rising  edge of PCIE_0_CK_RX_RDY interrupt
    cPciePort0RefClkRxRdyFallingIntrStatus  = BIT(3),   ///< status for falling edge of PCIE_0_CK_RX_RDY interrupt
    cPciePort0RefClkRxRdyRawIntrStatus      = BIT(4),   ///< raw status of PCIE_0_CK_RX_RDY interrupt,read only.
    cPciePort1RefClkRxRdyRisingIntrStatus   = BIT(17),  ///< status for rising  edge of PCIE_1_CK_RX_RDY interrupt
    cPciePort1RefClkRxRdyFallingIntrStatus  = BIT(19),  ///< status for falling edge of PCIE_1_CK_RX_RDY interrupt
    cPciePort1RefClkRxRdyRawIntrStatus      = BIT(20),  ///< raw status of PCIE_1_CK_RX_RDY interrupt,read only.
}PcieRefClkRxRdyIntrStatus_t;

/// @brief TBG clock settings table
typedef struct
{
    uint32_t refDiv;
    uint32_t fbDiv;
    uint32_t postDiv;

    uint32_t bwSel;
    uint32_t icp;

    uint32_t kvco;

    uint32_t freqOfffsetEn;
    uint32_t freqOffset;

    uint32_t piEn;
    uint32_t piIntpi;
} TbgClockTable_t;

/// @brief Clock ID
typedef enum
{
    cClockTbgA = 0,         ///< TBG A
    cClockTbgB,             ///< TBG B
    cClockTbgC,             ///< TBG C
    cClockTbgD,             ///< TBG D
    cClockOsc               ///< Oscillator clock
} ClockId_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief One-time initialization of clock.

    @details
            - Default all modules select clock source from PLL.

    @param[in]  oscFreqMhz    oscillator frequency

    @return     void
**/
//-----------------------------------------------------------------------------
void HalClock_OneTimeInit(uint32_t oscFreqMhz);

//-----------------------------------------------------------------------------
/**
    @brief Save the OSC clock (MHz).

    @param[in]  oscFreqMhz    oscillator frequency

    @return     void
**/
//-----------------------------------------------------------------------------
void HalClock_SetOscClock(uint32_t oscFreqMhz);

//-----------------------------------------------------------------------------
/**
    @brief Get the OSC clock (MHz).

    @param[in]  non

    @return     oscFreqMhz    oscillator frequency
                              By default, this value is 40 if firmware don't set Osc clock
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetOscClock(void);

//-----------------------------------------------------------------------------
/**
    @brief Set DDR clock frequency

    @param[in]  freqMhz     select the frequency of DDR to set corresponding frequency

    @return     uint32_t    actually frequency of DDR in Mhz unit.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_SetDdrClock(DdrClockFreq_t freqMhz);

//-----------------------------------------------------------------------------
/**
    @brief Set R8 Cluster clock frequency

    @param[in]  freqId      select the index of the frequency of R8 cluster to set corresponding frequency

    @return     uint32_t    actually set the frequency of R8 cluster in Mhz unit, 0: fail to set the target frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_SetR8Clock(R8ClockFreq_t freqId);

//-----------------------------------------------------------------------------
/**
    @brief Set System AXI module (incuding ECC, LDPC, etc.) clock frequency

    @param[in]  freqId      select the index of the frequency to set corresponding frequency

    @return     uint32_t    set frequency of SysAxi in Mhz unit, 0: fail to set the target frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_SetSysClock(SysClockFreq_t freqId);

//-----------------------------------------------------------------------------
/**
    @brief Set NAND PHY clock frequency

    @param[in]  freqMhz     select of the frequency of NAND PHY clock to set corresponding frequency

    @return     uint32_t    actually set the frequency of NAND PHY clock in Mhz unit.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_SetNandPhyClock(NandPhyClockFreq_t freqMhz);

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable clock source of module.

    @param[in]  moduleId     specified the index of module to enable/disable module's clock
    @param[in]  enable       if (enable == true):  moduleId used to enbale corresponding module's clock source
                             if (enable == false): moduleId used to disable corresponding module's clock source

    @return     void
**/
//-----------------------------------------------------------------------------
void HalClock_EnableClock(ModuleClkId_t moduleId, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Select clock source between PLL and OSC for module.

    @details
            - moduleId can't be cAmb0ClkId, cAmb1ClkId, c0p5mClkId and cAvsClkId.

    @param[in]  moduleId     select clock source for specified module
    @param[in]  clockSource  if (clockSource == cPllClock): moduleId used to select PLL clock for module
                             if (clockSource == cOscClock): moduleId used to select OSC clock for module

    @return     void
**/
//-----------------------------------------------------------------------------
void HalClock_SelectModuleClock(ModuleClkId_t moduleId, ClockSourceType_t clockSource);

//-----------------------------------------------------------------------------
/**
    @brief Return Ddr clock frequency.

    @param[in]  void

    @return     uint32_t   Ddr source clock frequency in MHz unit, 0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetDdrClock(void);

//-----------------------------------------------------------------------------
/**
    @brief Return the clock frequency of 4-core Cortex-R8 cluster 0.

    @param[in]  void

    @return     uint32_t   return source clock frequency of 4-core Cortex-R8 cluster 0 in MHz unit
                           0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetR8Cluster0Clock(void);

//-----------------------------------------------------------------------------
/**
    @brief Return the clock frequency of 4-core Cortex-R8 cluster 1.

    @param[in]  void

    @return     uint32_t   return source clock frequency of 4-core Cortex-R8 1 in MHz unit
                           0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetR8Cluster1Clock(void);

//-----------------------------------------------------------------------------
/**
    @brief Returns the clock frequency of System AXI.

    @param[in]  void

    @return     uint32_t   Returns the clock frequency of System AXI.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetSysClock(void);

//-----------------------------------------------------------------------------
/**
    @brief Return UART clock frequency.

    @param[in]  void

    @return     uint32_t   Uart source clock frequency in MHz unit, 0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetUartClock(void);

//-----------------------------------------------------------------------------
/**
    @brief Return Timer clock frequency.

    @param[in]  void

    @return     uint32_t   Timer source clock frequency in Hz unit, 0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetTimerClock(void);

//-----------------------------------------------------------------------------
/**
    @brief Return NVME clock frequency.

    @param[in]  void

    @return     uint32_t   NVME source clock frequency in MHz unit, 0: fail to get the frequency.
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetNvmeClock(void);

//-----------------------------------------------------------------------------
/**
    @brief check if pcie Ref CK ready

    @param[in]  portId    Pcie port index

    @return     true:     Ref CK ready
                false     Ref CK not ready
**/
//-----------------------------------------------------------------------------
bool HalClock_IsPcieRefCkRdy(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Config Pcie Reference Clock Glitch Filter

    @param[in]  portId      Pcie port index
    @param[in]  filterId    filter ID

    @return     cEcNoError:config success
                cEcInvalidParameter:portId or filterId invalid
**/
//-----------------------------------------------------------------------------
Error_t HalClock_ConfigPcieRefClockGlitchFilter(PciePort_t portId, PcieGlitchFilter_t filterId);

//-----------------------------------------------------------------------------
/**
    @brief Config Pcie Reference Clock

    @param[in]  portId    Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalClock_ConfigPcieRefClock(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Button reset Pcie controller(reset Pcie Mac)
           This function should called first when a rising edge PERST# interrupt is
           triggered

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalClock_PcieButtonReset(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief cold reset Pcie controller(reset Pcie phy and Mac)

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalClock_PcieColdReset(PciePort_t portId);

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
Error_t HalClock_EnablePcieRxClkRdyIntr(uint32_t intrBit, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief get interrupt status to PCIE_0/1 Clock RX ready

    @param[in]  void

    @return     uint32_t        refer to PcieRefClkRxRdyIntrStatus_t
**/
//-----------------------------------------------------------------------------
uint32_t HalClock_GetPcieRxClkRdyIntrStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief clear interrupt status to PCIE_0/1 Clock RX ready

    @param[in]  intrStatus      refer to PcieRefClkRxRdyIntrStatus_t

    @return     Error_t
                                cEcUnsupported:Unsupported for current version
                                cEcNoError:success
**/
//-----------------------------------------------------------------------------
Error_t HalClock_ClrPcieRxClkRdyIntrStatus(uint32_t intrStatus);

uint32_t GetPllFreq(ClockId_t clockId);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
