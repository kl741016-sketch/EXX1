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

    @param[in]  decType                 READ RE-TRY DECODE CONFIG
                                        - 1 - type 1
                                        - 2 - type 2

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_SetReadRetryDecType(uint32_t decType)
{
    rFct.fctTopReadRetryDecodeConfig.b.RRD_TYPE = decType;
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
    rFct.fctTopReadRetryDecodeConfig.b.RRD_EID_GEN = enable;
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
    @brief FCT Logic reset, and need FW clear the register after rest

    @param[in]  reset                  reset the logic on FCT top level
                                       - TRUE: reset the logic
                                       - FALSE: not reset the logic

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_LogicReset(bool reset)
{
    rFct.fctTopControl.b.FCT_RST = (reset) ? 1 : 0;
}

//----------------------------------------------------------------------------------
/**
    @brief FCT_RAID_SWAP_CNT reset for 1333B0

    @param[in]                         none

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_RaidSwapCntReset(void)
{
    rFct.fctRaidSwapCntRst.b.FCT_RAID_SWAP_CNT_RESET = 1;
    rFct.fctRaidSwapCntRst.b.FCT_RAID_SWAP_CNT_RESET = 0;
}

//----------------------------------------------------------------------------------
/**
    @brief Get FCT_RAID_SWAP_CNT Value for 1333B0

    @param[in]  None

    @return     uint32_t              FCT_RAID_SWAP_CNT Value
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalFct_GetRaidSwapCnt(void)
{
    return (uint32_t)rFct.fctRaidSwapCnt;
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

//----------------------------------------------------------------------------------
/**
    @brief FCT BDS trace port enable

    @param[in]  enable                  FCT BDS trace Enable
                                       - TRUE: Enable
                                       - FALSE: Disable

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_EnableTrpBdsTrace(bool enable)
{
    rFct.fctTracePortControl.b.FCT_TRP_BDS_CFG_EN = (enable == true) ? 1 : 0;
}

//----------------------------------------------------------------------------------
/**
    @brief FCT ECU trace port enable

    @param[in]  enable                  FCT ECU trace Enable
                                       - TRUE: Enable
                                       - FALSE: Disable

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_EnableTrpEcuTrace(bool enable)
{
     rFct.fctTracePortControl.b.FCT_TRP_ECU_CFG_EN = (enable == true) ? 1 : 0;
}

//----------------------------------------------------------------------------------
/**
    @brief FCT module trace port select

    @param[in]  value                   FCT module select
                                        0h: DSM
                                        55h: NFID
                                        AAh: ECU
                                        FFh: BDS

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_CfgTrpMsel(uint32_t value)
{
     rFct.fctTracePortCfg.b.FCT_TRP_CFG_MSEL = value;
}

//----------------------------------------------------------------------------------
/**
    @brief FCT trace port validation interface control

    @param[in]  value                   valid signal value
                                        0h: The hardware automatically controls the valid signal.
                                        1h: Always assert the valid signal
                                        2h: Always de-assert the valid signal
                                        3h: Reserved

    @return                             none
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalFct_CfgTrpVic(uint32_t value)
{
     rFct.fctTracePortCfg.b.FCT_TRP_CFG_VIC = value;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the Fct inforamtion.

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
    HalFct_DumpRegU32(printf, ((uint32_t)&rFct + 0x0), ((uint32_t)&rFct + 0x08));
    HalFct_DumpRegU32(printf, ((uint32_t)&rFct + 0x1C), ((uint32_t)&rFct + 0x3C));
}
