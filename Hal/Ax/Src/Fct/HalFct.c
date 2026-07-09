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
* @file HalFct.c
*
* <FCT control API codes>
*
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "RegFct.h"
#include "HalFct.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Data type definitions: typedef, struct or class                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/
static void FctDumpRegInfo(FctPrintf_t printf);

/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Function Proto-type Without Header Include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief NAND Flash Controller Interrupt enable

    @param[in]  enable           NAND Flash Interface Interrupt Enable
                                 - TRUE: Enable
                                 - FALSE: Disable

    @return                      None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_FctNandFlashIntEnable(bool enable)
{
    rFct.nandFlashControllerIntrEnableAndStatus.b.FCT_FLASH_INT_EN = enable;
}

//-----------------------------------------------------------------------------
/**
    @brief get NAND Flash Controller Interrupt status

    @param[in]                   none

    @return uint32_t             NAND Flash Interface Interrupt status  0h: no interrupt. 1h: interrupt happened.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalFct_GetInterruptStatus(void)
{
    return rFct.nandFlashControllerIntrEnableAndStatus.b.FCT_FLASH_INT_STAT;
}

//----------------------------------------------------------------------------------
/**
    @brief NAND Flash Controller DSM Interrupt for SoC CPU enable
          (need to confirm whether is intterrupt enable or interrupt threshold)
    @param[in]  dsmTrackIntThr            DSM Track Interrupt Thrshold.
                                          - BIT[11:0] DSM RAW interrupt.

    @return                               none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_DsmTrkIntThr(uint32_t dsmTrackIntThr)
{
    rFct.nandFlashControllerDsmIntrForSocCpu.b.FCT_DSM_TRK_INT |= GET_BITS(dsmTrackIntThr, 11, 0);
}

//----------------------------------------------------------------------------------
/**
    @brief get NAND Flash Controller Revision ID

    @param[in]                            none

    @return                               Revision ID
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalFct_GetRevisionId(void)
{
    return rFct.fctTopRevisionIdFctRevisionId;
}

//----------------------------------------------------------------------------------
/**
    @brief NAND Flash Controller DSM Test Bus Select

    @param[in]  selectBus                 test bus select
                                          - BIT(0):select test bus 0
                                          - BIT(1):select test bus 1
                                          - BIT(2):select test bus 2

    @return                               none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_SelectTestBus(uint32_t selectBus)
{
    rFct.fctTopTestBusCfg.b.FCT_TB_SELECT = GET_BITS(selectBus, 2, 0);
}

//----------------------------------------------------------------------------------
/**
    @brief NAND PHY VDAC PIN TEST SELECT

    @param[in]  selectPin                 test pin select
                                          - BIT(0):select test pin 0
                                          - BIT(1):select test pin 1
                                          - BIT(2):select test pin 2
                                          - BIT(3):select test pin 3

    @return                               none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_SelectTestPin(uint32_t selectPin)
{
    rFct.nandPhyVdacPinTestSelect.b.PIN_TST_SEL = GET_BITS(selectPin, 3, 0);
}

//----------------------------------------------------------------------------------
/**
    @brief FCT Top READ Re-Try Decode Config

    @param[in]  DecType                 READ RE-TRY DECODE CONFIG
                                        - 1 - type 1
                                        - 2 - type 2

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_SetReadRetryDecType(uint32_t decType)
{
    rFct.fctTopReadReTryDecodeConfig.b.RRD_TYPE = decType;
}

//----------------------------------------------------------------------------------
/**
    @brief FCT Top READ Re-Try Decode Auto EID Generation enable

    @param[in]  enable                 Re-Try Decode Auto EID Generation enable
                                       - TRUE: Enable
                                       - FALSE: Disable

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_ReadRetryDecAutoEidEnable(bool enable)
{
    rFct.fctTopReadReTryDecodeConfig.b.RRD_EID_GEN = enable;
}

//----------------------------------------------------------------------------------
/**
    @brief FCT Clocks enable

    @param[in]  enable                 enable the FCT clocks
                                       - TRUE: Enable
                                       - FALSE: Disable

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_ClockEnable(bool enable)
{
    rFct.fctTopControl.b.FCT_EN = enable;
}

//----------------------------------------------------------------------------------
/**
    @brief FCT Logic reset

    @param[in]  reset                  reset the logic on FCT top level
                                       - TRUE: reset the logic
                                       - FALSE: not reset the logic

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_LogicReset(bool reset)
{
    rFct.fctTopControl.b.FCT_RST = reset;
}

//----------------------------------------------------------------------------------
/**
    @brief FCT AHB Interface Error Enable

    @param[in]  enable                 enable the FCT AHB interface error reporting
                                       - TRUE: Enable
                                       - FALSE: Disable

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_AhbInterfaceErrReportEnable(bool enable)
{
    rFct.fctTopInterfaceCfg.b.AHB_SERR_EN = enable;
}

//----------------------------------------------------------------------------------
/**
    @brief FCT AXI Slave Interface Error Enable

    @param[in]  enable                 FCT AXI Slave Interface Error Report Enable
                                       - TRUE: Enable
                                       - FALSE: Disable

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_AxiSlaveInterfaceErrReportEnable(bool enable)
{
    rFct.fctTopInterfaceCfg.b.AXI_SERR_EN = enable;
}

//----------------------------------------------------------------------------------
/**
    @brief FCT Internal AXI Matrix Reset

    @param[in]  reset                   reset the FCT internal AXI Matrix
                                       - TRUE: reset the FCT internal AXI Matrix
                                       - FALSE: not reset the FCT internal AXI Matrix

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_AxiMatrixReset(bool reset)
{
    rFct.fctTopInterfaceCfg.b.IAM_RST_ST = reset;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the FLC inforamtion.

    @param[in] printf          stand for that the 'printf' function will be input as an input parameter
    @return None.
**/
//-----------------------------------------------------------------------------
void HalFct_DumpInfo(FctPrintf_t printf)
{
    FctDumpRegInfo(printf);
}
//-----------------------------------------------------------------------------
/**
    @brief dump the Fct Reg inforamtion.

    @param[in] printf          stand for that the 'printf' function will be input as an input parameter
    @return None.
**/
static void FctDumpRegInfo(FctPrintf_t printf)
{
    printf("##:: [FCT REG] ::##\n");
    printf("Address 0x%X - 0x%X\n", (uint32_t)&rFct, (uint32_t)&rFct + sizeof(rFct));
    HalFct_DumpRegU32(printf,((uint32_t)&rFct + 0x0), ((uint32_t)&rFct + 0x08));
    HalFct_DumpRegU32(printf,((uint32_t)&rFct + 0x1c),((uint32_t)&rFct + 0x34));
}
