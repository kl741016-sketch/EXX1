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
* @file HalFlc.c
*
* FLC(Flash Linked List Contoller) control API codes.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "HalFlc.h"
#include "RegFlc.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define FLC_SEGMENT_CHECK_RET_INVALID(segmentNum)   do                                              \
                                                    {                                               \
                                                        if ((segmentNum) > 15)                      \
                                                        {                                           \
                                                            return FLC_INVALID_VALUE;               \
                                                        }                                           \
                                                    } while (FALSE)

#define FLC_SEGMENT_CHECK_RET_ERROR(segmentNum)     do                                              \
                                                    {                                               \
                                                        if ((segmentNum) > 15)                      \
                                                        {                                           \
                                                            return cEcInvalidParameter;             \
                                                        }                                           \
                                                    } while (FALSE)

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/// @brief FLC Segment Current SSD Pointer
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLLC_SEG_CUR_SSD_PTR :16;   ///<BIT [15:0] Segment Current SSD Pointer.
        uint32_t BIT16_RSVD     : 1;         ///<BIT [16] Reserved.
        uint32_t BIT17_RSVD     : 1;         ///<BIT [17] Reserved.
        uint32_t BIT18_RSVD     : 1;         ///<BIT [18] Reserved.
        uint32_t BIT19_RSVD     : 1;         ///<BIT [19] Reserved.
        uint32_t BIT20_RSVD     : 1;         ///<BIT [20] Reserved.
        uint32_t BIT21_RSVD     : 1;         ///<BIT [21] Reserved.
        uint32_t BIT22_RSVD     : 1;         ///<BIT [22] Reserved.
        uint32_t BIT23_RSVD     : 1;         ///<BIT [23] Reserved.
        uint32_t BIT24_RSVD     : 1;         ///<BIT [24] Reserved.
        uint32_t BIT25_RSVD     : 1;         ///<BIT [25] Reserved.
        uint32_t BIT26_RSVD     : 1;         ///<BIT [26] Reserved.
        uint32_t BIT27_RSVD     : 1;         ///<BIT [27] Reserved.
        uint32_t BIT28_RSVD     : 1;         ///<BIT [28] Reserved.
        uint32_t BIT29_RSVD     : 1;         ///<BIT [29] Reserved.
        uint32_t BIT30_RSVD     : 1;         ///<BIT [30] Reserved.
        uint32_t BIT31_RSVD     : 1;         ///<BIT [31] Reserved.
    } b;
} FllcSgmCurSsdPtr_t;
/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/
static void FlcDumpRegInfo(FctPrintf_t printf);
ATTR_ALWAYS_INLINE static volatile FllcSgmCurSsdPtr_t* GetRegisterOfCurrentSsdPtr(FlcSegmentNum_t segmentNum);
ATTR_ALWAYS_INLINE static volatile uint32_t* GetRegisterOfPtrOffset(FlcSegmentNum_t segmentNum);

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
    @brief Initialization for SSD Table base address , entry size and addrMode

    @param[in]  pConfigParam        SSD configuration parameters

    @return                         None
**/
//-----------------------------------------------------------------------------
void HalFlc_InitSsdTable(FlcSsdTblConfig_t const* pConfigParam)
{
    rFlc.fllcSsdTblStartAddr031FllcRdSsdTblStartAddr031 = (uint32_t)pConfigParam->fields.rdSsdTableAddr;
    rFlc.fllcSsdTblStartAddr3239.b.FLLC_RD_SSD_TBL_START_ADDR_32_39 = (uint8_t)(pConfigParam->fields.rdSsdTableAddr >> 32);
    //rFlc.FLLC_WR_SSD_TBL_START_ADDR_0_31 = pConfigParam->fields.wrSsdTableAddr;

    rFlc.fllcSubsegmentDescMode1.b.FLLC_SSD_SIZE_MODE       = pConfigParam->fields.entrySizeMode;   // A table entry can be defined by 3 Dwords or 4 Dwords
    rFlc.fllcSubsegmentDescMode1.b.FLLC_SSD_ADDR_MODE       = 1;                                    // To be removed, reserved in FCT4, always Word(4 bytes) mode
    rFlc.fllcSubsegmentDescMode1.b.FLLC_SSD_END_ADDR_MODE   = pConfigParam->fields.endAddrMode;     // 0: ssd_end_addr = ssd_start_addr + data_len - 4, 1:ssd_end_addr = ssd_start_addr + data_len
    rFlc.fllcSubsegmentDescMode1.b.FLLC_SSD_LEN_MODE        = pConfigParam->fields.lenMode;         // 0h: Length = ssd_end_addr - ssd_start_addr 1h: Length = ssd_end_addr
                                                                                                    // ssd_end_addr = data_len, FLLC_SSD_END_ADDR_MODE doesn’t have any effect when FLLC_SSD_LEN_MODE = 1
    rFlc.fllcSubsegmentDescMode1.b.FLLC_SSD_CNT_RD_EN       = pConfigParam->fields.rdCounter;
    rFlc.fllcSubsegmentDescMode1.b.FLLC_SSD_CNT_WR_EN       = pConfigParam->fields.wrCounter;
    //rFlc.fllcSubsegmentDescMode1.b.RSVD_7 = pConfigParam->fields.addrModeEnh;
    //rFlc.fllcSubsegmeDescMode1.b.FLLC_PUSH_ACK_DIS = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Reset the FLC module

    @param[in]  reset           reset the logic on Flc
                                - TRUE: reset the logic
                                - FALSE: not reset the logic

    @return                     None
**/
//-----------------------------------------------------------------------------
void HalFlc_Reset(bool enable)
{
    rFlc.fllcBlockResetOrTestMonitorSelectOrStopLinkedListPointer.b.FLLC_RST = ((enable==TRUE) ? 1 : 0);
}

//-----------------------------------------------------------------------------
/**
    @brief Set current SSD index for segment

    @param[in]  segmentNum      segment number
    @param[in]  ssdIndex        ssd current pointer for segment

    @return     Error_t         The error code
                                - cEcInvalidParameter: invalid segmentNum
                                - cEcNoError: the configuration operation succeed
**/
//-----------------------------------------------------------------------------
Error_t HalFlc_SetCurSsdPtrPerSeg(FlcSegmentNum_t segmentNum, uint32_t ssdIndex)
{
    FLC_SEGMENT_CHECK_RET_ERROR(segmentNum);
    volatile FllcSgmCurSsdPtr_t* pFlcSegCurrentSsdPtrReg = GetRegisterOfCurrentSsdPtr(segmentNum);
    pFlcSegCurrentSsdPtrReg->b.FLLC_SEG_CUR_SSD_PTR = ssdIndex;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get current ssd pointer of segment - debug purpose

    @param[in]  segmentNum            segment number

    @return                           Current ssd pointer of segment
                                      FLC_INVALID_VALUE:Invalid segmentNum
**/
//-----------------------------------------------------------------------------
uint32_t HalFlc_GetCurSsdPtrPerSeg(FlcSegmentNum_t segmentNum)
{
    FLC_SEGMENT_CHECK_RET_INVALID(segmentNum);
    volatile FllcSgmCurSsdPtr_t* pFlcSegCurrentSsdPtrReg = GetRegisterOfCurrentSsdPtr(segmentNum);

    return pFlcSegCurrentSsdPtrReg->b.FLLC_SEG_CUR_SSD_PTR;
}

//-----------------------------------------------------------------------------
/**
    @brief Set current SSD offset for segment

    @param[in]  segmentNum      segment number
    @param[in]  offset          ssd current SSD offset

    Error_t         The error code
                                - cEcInvalidParameter: invalid segmentNum
                                - cEcNoError: the configuration operation succeed
**/
//-----------------------------------------------------------------------------
Error_t HalFlc_SetXferOffsetPerSeg(FlcSegmentNum_t segmentNum, uint32_t offset)
{
    FLC_SEGMENT_CHECK_RET_ERROR(segmentNum);
    volatile uint32_t* pFlcSegPtrOffsetReg = GetRegisterOfPtrOffset(segmentNum);
    *pFlcSegPtrOffsetReg = offset;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get  offSet of current sub-segment per segment - debug purpose

    @param[in]  segmentNum            segment number

    @return                           offset within current SSD
                                      FLC_INVALID_VALUE:Invalid segmentNum
**/
//-----------------------------------------------------------------------------
uint32_t HalFlc_GetXferOffsetPerSeg(FlcSegmentNum_t segmentNum)
{
    FLC_SEGMENT_CHECK_RET_INVALID(segmentNum);
    volatile uint32_t* pFlcSegPtrOffsetReg = GetRegisterOfPtrOffset(segmentNum);

    return (*pFlcSegPtrOffsetReg);
}

//-----------------------------------------------------------------------------
/**
    @brief Get SSD Segment error status,This field is the error bit corresponds to each of 16 SSD Segment.
    Read to obtain error bit status, write 0 to clear the error bit.
    @param[in]  segmentNum            segment number

    @return                           SSD Segment error status
                                      FLC_INVALID_VALUE:Invalid segmentNum
**/
//-----------------------------------------------------------------------------
uint32_t HalFlc_GetSsdSegErrStatus(FlcSegmentNum_t segmentNum)
{
    FLC_SEGMENT_CHECK_RET_INVALID(segmentNum);
    return ((uint32_t)rFlc.fllcSsdSegErrW1c.b.FLLC_SSD_SEG_ERR_W1C >> segmentNum)&(0x01);
}

//-----------------------------------------------------------------------------
/**
    @brief Used to clear SSD Segment error
    This is Invalid SSD error case, which happens during FLC initialization (FLC reads/processes SSD table entries).
    When error happens, FW needs to update segment history registers (SSD pointer and offset), then clear the error bit.
    @param[in]  segmentNum            segment number

    @return Error_t                   The error code
                                      - cEcInvalidParameter: invalid segmentNum
                                      - cEcNoError: the configuration operation succeed
**/
//-----------------------------------------------------------------------------
Error_t HalFlc_ClearSsdSegErr(FlcSegmentNum_t segmentNum)
{
    FLC_SEGMENT_CHECK_RET_ERROR(segmentNum);
    rFlc.fllcSsdSegErrW1c.b.FLLC_SSD_SEG_ERR_W1C &= ~(1 << segmentNum);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get DCMD ID of descriptor when AXI WR Error happens.
    @param[in] None

    @return DCMD ID
**/
//-----------------------------------------------------------------------------
uint32_t HalFlc_GetDcmdIdOfAxiWriteErr(void)
{
    return (uint32_t)rFlc.fllcAxiWrErrorAimPtrAndDcmdId.b.FLLC_ERR_DCMD_ID;
}

//-----------------------------------------------------------------------------
/**
    @brief Get AIM Pointer/index value when AXI WR Error happens.
    @param[in] None

    @return AIM Pointer/index value
**/
//-----------------------------------------------------------------------------
uint32_t HalFlc_GetAimPointerOfAxiWriteErr(void)
{
    return (uint32_t)rFlc.fllcAxiWrErrorAimPtrAndDcmdId.b.FLLC_ERR_AIM_PTR;
}

//-----------------------------------------------------------------------------
/**
    @brief En/Disable FLC Interrupt when AXI WR Error happens.

    @param[in]  enDisable                 True: Enable the interrupt
                                          False: Disable the interrupt

    @return None
**/
//-----------------------------------------------------------------------------
void HalFlc_EnDisableAxiWriteErrInterrupt(bool enDisable)
{
    rFlc.fllcIntr.b.FLLC_INTR = enDisable;
}

//-----------------------------------------------------------------------------
/**
    @brief  This API is used to mask FLC Interrupt is set when AXI WR Error happens. Write 1 to mask interrupt.

    @param[in] enDisable                Enable AXI Error mask
                                        False: Disable AXI Error mask
                                        True: Enable AXI Error mask
    @return None
**/
//-----------------------------------------------------------------------------
void HalFlc_EnDisableAxiWriteErrInterruptMask(bool enDisable)
{
    rFlc.fllcIntr.b.FLLC_INTR_MASK = enDisable;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the FLC inforamtion.

    @param[in] printf          stand for that the 'printf' function will be input as an input parameter
    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalFlc_DumpInfo(FctPrintf_t printf)
{
    FlcDumpRegInfo(printf);
}
//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the FLC Reg inforamtion.

    @param[in] printf          stand for that the 'printf' function will be input as an input parameter
    @return None.
**/
DRAM_CODE static void FlcDumpRegInfo(FctPrintf_t printf)
{
    printf("##:: [FLC REG] ::##\n");
    printf("Address 0x%X - 0x%X\n", (uint32_t)&rFlc, (uint32_t)&rFlc + sizeof(rFlc));
    HalFct_DumpRegU32(printf,((uint32_t)&rFlc + 0x4),   (uint32_t)&rFlc + 0x18);
    HalFct_DumpRegU32(printf,((uint32_t)&rFlc + 0x20),  (uint32_t)&rFlc + 0xAC);
    HalFct_DumpRegU32(printf,((uint32_t)&rFlc + 0xB4),  (uint32_t)&rFlc + 0xC4);
    HalFct_DumpRegU32(printf,((uint32_t)&rFlc + 0x130), (uint32_t)&rFlc + 0x138);
    HalFct_DumpRegU32(printf,((uint32_t)&rFlc + 0x300), (uint32_t)&rFlc + 0x3DC);
}

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
//----------------------------------------------------------------------------------
/**
    @brief Get Flc Current Ssd Ptr register per segment

    @param[in]  segmentNum                   segment number

    @return     uint32_t*                    Address pointer to the register address
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile FllcSgmCurSsdPtr_t* GetRegisterOfCurrentSsdPtr(FlcSegmentNum_t segmentNum)
{
    uint32_t baseAddr = (uint32_t)&rFlc.fllcSegment0CurrentSsdPointer150[0];
    return (volatile FllcSgmCurSsdPtr_t*)(baseAddr + segmentNum * sizeof(FllcSgmCurSsdPtr_t));
}

//----------------------------------------------------------------------------------
/**
    @brief Get Flc Transfer Pointer Offset register per segment

    @param[in]  segmentNum                   segment number

    @return     uint32_t*                    Address pointer to the register address
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile uint32_t* GetRegisterOfPtrOffset(FlcSegmentNum_t segmentNum)
{
    uint32_t baseAddr = (uint32_t)&rFlc.fllcSegment0TransferPointerOffset310FllcSeg0XfrPtrOffset031;
    return (volatile uint32_t*)(baseAddr + segmentNum * sizeof(uint32_t));
}
