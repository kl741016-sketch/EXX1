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
* @file HalFlc.h
*
* Pure HAL API definition for Flc(Flash link list controller) HW control.
*
***********************************************************************************/

#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

#pragma pack(push, enterHalFlch)
#pragma pack(1)
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalFctDump.h"
#include "HwConfig.h"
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
#define FLC_INVALID_VALUE                           0xFFFFFFFF    //Invalid value
/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
//---------------------
#if (SSD_FETCHER_4_DW_MODE == FALSE)
/// @brief FCT Ssd Entry (3DWs)
typedef struct
{
    //dw0
    union
    {
        uint32_t all;
        struct
        {
            uint32_t NEXTSSD_INDEX                     :16; ///< [15: 0] Next Sub-Segment Descriptor Entry Index
            uint32_t SUBSEG_STARTADDR1                 :6;  ///< [21: 16] Sub-Segment Start Address 1
            uint32_t PS                                :1;  ///< [22] Parity – Sub-Segment Start Address 0
            uint32_t PE                                :1;  ///< [23] Parity – Sub-Segment End Address 0
            uint32_t SUBSEG_ENDADDR1                   :6;  ///< [29:24] Sub-Segment End Address 1
            uint32_t PN                                :1;  ///< [30] Parity – Next SSD Entry Index
            uint32_t PU                                :1;  ///< [31] Parity – Sub-Segment Addresses 1
        };
    };

    //dw1
    uint32_t SUBSEG_STARTADDR0;                             ///< Sub-Segment Start Address 0

    //dw2
    uint32_t SUBSEG_ENDADDR0;                               ///< Sub-Segment End Address 0
}FlcSsdEntry_t;
COMPILE_ASSERT((3 * 4) == sizeof(FlcSsdEntry_t), "sizeof(FlcSsdEntry_t) shall be (3 * 4) bytes!");
#else
/// @brief FCT Ssd Entry (4DWs)
typedef struct
{
    //dw0
    union
    {
        uint32_t all;
        struct
        {
            uint32_t NEXTSSD_INDEX                     :16; ///< [15: 0] Next Sub-Segment Descriptor Entry Index
            uint32_t SUBSEG_STARTADDR1                 :6;  ///< [21: 16] Sub-Segment Start Address 1
            uint32_t PS                                :1;  ///< [22] Parity – Sub-Segment Start Address 0
            uint32_t PE                                :1;  ///< [23] Parity – Sub-Segment End Address 0
            uint32_t SUBSEG_ENDADDR1                   :6;  ///< [29:24] Sub-Segment End Address 1
            uint32_t PN                                :1;  ///< [30] Parity – Next SSD Entry Index
            uint32_t PU                                :1;  ///< [31] Parity – Sub-Segment Addresses 1
        };
    };

    //dw1
    uint32_t SUBSEG_STARTADDR0;                             ///< Sub-Segment Start Address 0

    //dw2
    uint32_t SUBSEG_ENDADDR0;                               ///< Sub-Segment End Address 0

    //dw3
    uint32_t PREVSSD_INDEX                             :16; ///< [15: 0] Prev Sub-Segment Descriptor Entry Index
    uint32_t RSVD                                      :16; ///< [31: 16] RSVD
}FlcSsdEntry_t;
COMPILE_ASSERT((4 * 4) == sizeof(FlcSsdEntry_t), "sizeof(FlcSsdEntry_t) shall be (4 * 4) bytes!");
#endif

/// @brief FLC SSD address mode
typedef enum FlcSsdAddrMode_t
{
    cFlcSsdAddrMode32bits = 0,                              ///< 32 bits mode
    cFlcSsdAddrMode40bits                                   ///< 40 bits mode
} FlcSsdAddrMode_t;

/// @brief FLC segment number
typedef enum FlcSegmentNum_t
{
    cFlcSegmentNum00 = 0,                              ///< Segment Number 00
    cFlcSegmentNum01 ,                                 ///< Segment Number 01
    cFlcSegmentNum02 ,                                 ///< Segment Number 02
    cFlcSegmentNum03 ,                                 ///< Segment Number 03
    cFlcSegmentNum04 ,                                 ///< Segment Number 04
    cFlcSegmentNum05 ,                                 ///< Segment Number 05
    cFlcSegmentNum06 ,                                 ///< Segment Number 06
    cFlcSegmentNum07 ,                                 ///< Segment Number 07
    cFlcSegmentNum08 ,                                 ///< Segment Number 08
    cFlcSegmentNum09 ,                                 ///< Segment Number 09
    cFlcSegmentNum10 ,                                 ///< Segment Number 10
    cFlcSegmentNum11 ,                                 ///< Segment Number 11
    cFlcSegmentNum12 ,                                 ///< Segment Number 12
    cFlcSegmentNum13 ,                                 ///< Segment Number 13
    cFlcSegmentNum14 ,                                 ///< Segment Number 14
    cFlcSegmentNum15 ,                                 ///< Segment Number 15
    cFlcSegmentNumEnd
} FlcSegmentNum_t;

/// @brief FLC SSD entry size
typedef enum FlcSsdEntrySize_t
{
    cFlcSsdEntrySize4Dw = 0,                           ///< 4 double words
    cFlcSsdEntrySize3Dw,                               ///< 3 double words
    cFlcSsdEntrySizeEnd
} FlcSsdEntrySize_t;

/// @brief Structure for FLC SSD table configuration
typedef union
{
    uint32_t dw[5];
    struct
    {
        uint64_t rdSsdTableAddr;                        ///< SSD Start Address for Read. RD_SSD_ADDRESS = SSD_INDEX * (12 or 16) + RD_SSD_START_ADDR
        uint64_t wrSsdTableAddr;                        ///< SSD Start Address for Write. WR_SSD_Address = SSD_index * (12 or 16) + WR_SSD_START_ADD
        uint32_t entrySizeMode          :1;             ///< SSD entry size mode. 0h(cFlcSsdEntrySize4Dw):4DWs, 1h(cFlcSsdEntrySize3Dw): 3 DWs
        uint32_t addrModeEnh            :1;             ///< SSD Address Mode Enhance,  0h: 32 bit 1h: 40 bit
        uint32_t endAddrMode            :1;             ///< SSD End Address mode
        uint32_t lenMode                :1;             ///< SSD Length mode
        uint32_t wrCounter              :1;             ///< SSD Counter Enable for write, 0h: Disable the counter 1h: Enable the counter
        uint32_t rdCounter              :1;             ///< SSD Counter Enable for write, 0h: Disable the counter 1h: Enable the counter
        uint32_t rsvd                   :26;            ///< Reserved
    } fields;
} FlcSsdTblConfig_t;
COMPILE_ASSERT((5 * 4) == sizeof(FlcSsdTblConfig_t), "sizeof(FlcSsdTblConfig_t) shall be (3 * 4) bytes!");

//-----------------------------------------------------------------------------
/**
    @brief Initialization for SSD Table base address , entry size and addrMode

    @param[in]  pConfigParam        SSD configuration parameters

    @return                         None
**/
//-----------------------------------------------------------------------------
void HalFlc_InitSsdTable(FlcSsdTblConfig_t const* pConfigParam);

//-----------------------------------------------------------------------------
/**
    @brief Reset the FLC module

    @param[in]  reset           reset the logic on Flc
                                - TRUE: reset the logic
                                - FALSE: not reset the logic

    @return                     None
**/
//-----------------------------------------------------------------------------
void HalFlc_Reset(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Set current SSD index for segment

    @param[in]  segmentNum      segment number
    @param[in]  ssdIndex        ssd start pointer for segment

    @return     Error_t         The error code
                                - cEcInvalidParameter: invalid segmentNum
                                - cEcNoError: the configuration operation succeed
**/
//-----------------------------------------------------------------------------
Error_t HalFlc_SetCurSsdPtrPerSeg(FlcSegmentNum_t segmentNum, uint32_t ssdIndex);

//-----------------------------------------------------------------------------
/**
    @brief Get current ssd pointer of segment - debug purpose

    @param[in]  segmentNum            segment number

    @return                           Current ssd pointer of segment
                                      FLC_INVALID_VALUE:Invalid segmentNum
**/
//-----------------------------------------------------------------------------
uint32_t HalFlc_GetCurSsdPtrPerSeg(FlcSegmentNum_t segmentNum);

//-----------------------------------------------------------------------------
/**
    @brief Set current SSD offset for segment

    @param[in]  segmentNum      segment number
    @param[in]  offset          ssd current SSD offset

    Error_t                     The error code
                                - cEcInvalidParameter: invalid segmentNum
                                - cEcNoError: the configuration operation succeed
**/
//-----------------------------------------------------------------------------
Error_t HalFlc_SetXferOffsetPerSeg(FlcSegmentNum_t segmentNum, uint32_t offset);

//-----------------------------------------------------------------------------
/**
    @brief Get  offSet of current sub-segment per segment - debug purpose

    @param[in]  segmentNum            segment number

    @return                           offset within current SSD
                                      FLC_INVALID_VALUE:Invalid segmentNum
**/
//-----------------------------------------------------------------------------
uint32_t HalFlc_GetXferOffsetPerSeg(FlcSegmentNum_t segmentNum);

//-----------------------------------------------------------------------------
/**
    @brief Get SSD Segment error status,This field is the error bit corresponds to each of 16 SSD Segment.
    Read to obtain error bit status, write 0 to clear the error bit.
    @param[in]  segmentNum            segment number

    @return                            Segment error staSSDtus
                                       FLC_INVALID_VALUE:Invalid segmentNum
**/
//-----------------------------------------------------------------------------
uint32_t HalFlc_GetSsdSegErrStatus(FlcSegmentNum_t segmentNum);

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
Error_t HalFlc_ClearSsdSegErr(FlcSegmentNum_t segmentNum);

//-----------------------------------------------------------------------------
/**
    @brief Get DCMD ID of descriptor when AXI WR Error happens.
    @param[in] None

    @return DCMD ID
**/
//-----------------------------------------------------------------------------
uint32_t HalFlc_GetDcmdIdOfAxiWriteErr(void);

//-----------------------------------------------------------------------------
/**
    @brief Get AIM Pointer/index value when AXI WR Error happens.
    @param[in] None

    @return AIM Pointer/index value
**/
//-----------------------------------------------------------------------------
uint32_t HalFlc_GetAimPointerOfAxiWriteErr(void);

//-----------------------------------------------------------------------------
/**
    @brief En/Disable FLC Interrupt when AXI WR Error happens.

    @param[in]  enDisable                 True: Enable the interrupt
                                          False: Disable the interrupt

    @return None
**/
//-----------------------------------------------------------------------------
void HalFlc_EnDisableAxiWriteErrInterrupt(bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief  This API is used to mask FLC Interrupt is set when AXI WR Error happens. Write 1 to mask interrupt.

    @param[in] enDisable                Enable AXI Error mask
                                        False: Disable AXI Error mask
                                        True: Enable AXI Error mask
    @return None
**/
//-----------------------------------------------------------------------------
void HalFlc_EnDisableAxiWriteErrInterruptMask(bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the FLC inforamtion.

    @param[in] printf          stand for that the 'printf' function will be input as an input parameter
    @return None.
**/
//-----------------------------------------------------------------------------
void HalFlc_DumpInfo(FctPrintf_t printf);

#pragma pack(pop, enterHalFlch)
#ifdef __cplusplus
}
#endif
