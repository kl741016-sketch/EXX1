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
//! @brief NVME_FWSCQE Registers
//!
//=============================================================================

// Generated with Dullahan v1.4.4.62b2c23

#pragma once

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------

#include <stddef.h>
#include <stdint.h>
#include "SharedStruct.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                          :1;      ///<BIT [0] Enable
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVD
    } b;
} EngineCfg_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAXLEN                      :4;      ///<BIT [3:0] MaxLen
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] RSVD0
        uint32_t MAXRSP                      :6;      ///<BIT [13:8] MaxRSP
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] RSVD1
        uint32_t PROT                        :3;      ///<BIT [18:16] Prot
        uint32_t BUFFERABLE                  :1;      ///<BIT [19] Bufferable
        uint32_t LOCK                        :2;      ///<BIT [21:20] Lock
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] RSVD2
    } b;
} DabAxiCfg_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IGNOREREADPERR              :2;      ///<BIT [1:0] IgnoreReadPerr
        uint32_t RSVD_2_9                    :8;      ///<BIT [9:2] RSVD0
        uint32_t CHECKLUTVALIDBIT            :1;      ///<BIT [10] CheckLUTValidBit
        uint32_t AUTOCLEARLUTVALIDBIT        :3;      ///<BIT [13:11] AutoClearLUTValidBit
        uint32_t IGNOREINVALIDLUTERR         :1;      ///<BIT [14] IgnoreInvalidLUTErr
        uint32_t BROADCASTINVALIDLUTCQ       :1;      ///<BIT [15] BroadcastInvalidLUTCQ
        uint32_t BROADCASTINVALIDLUTCQSEL    :12;     ///<BIT [27:16] BroadcastInvalidLUTCQSel
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] RSVD1
    } b;
} EngineCtrl_t;

/// @brief 0x100
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ENABLEPOINTERPOSTING        :1;      ///<BIT [0] EnablePointerPosting
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVD
    } b;
} SqCfg_t;

/// @brief 0x104
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ENTRYTHRESHOLD              :15;     ///<BIT [14:0] EntryThreshold
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] RSVD
    } b;
} SqPointerPostingEntryThr_t;

/// @brief 0x108
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TIMETHRESHOLD               :16;     ///<BIT [15:0] TimeThreshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} SqPointerPostingTimeThr_t;

/// @brief 0x10C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t THRESHOLD                   :4;      ///<BIT [3:0] Threshold
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVD
    } b;
} SqFetchThr_t;

/// @brief 0x240
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MSBADDR                     :8;      ///<BIT [7:0] MSBADDR
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} SqMsbBaseAddress_t;

/// @brief 0x280
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SIZE                        :16;     ///<BIT [15:0] Size
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} SqSize_t;

/// @brief 0x2C0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EMPTY                       :1;      ///<BIT [0] Empty
        uint32_t FULL                        :1;      ///<BIT [1] Full
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} SqStatus_t;

/// @brief 0x300
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WPTR                        :16;     ///<BIT [15:0] WPtr
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} SqWritePointer_t;

/// @brief 0x340
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RPTR                        :16;     ///<BIT [15:0] RPtr
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} SqReadPointer_t;

/// @brief 0x380
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                          :1;      ///<BIT [0] Enable
        uint32_t RESET                       :1;      ///<BIT [1] Reset
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} SqControl_t;

/// @brief 0x400
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ENABLEPOINTERPOSTING        :1;      ///<BIT [0] EnablePointerPosting
        uint32_t ENABLEINTERRUPT             :1;      ///<BIT [1] EnableInterrupt
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} CqCfg_t;

/// @brief 0x404
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ENTRYTHRESHOLD              :16;     ///<BIT [15:0] EntryThreshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} CqPointerPostingEntryThr_t;

/// @brief 0x408
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TIMETHRESHOLD               :16;     ///<BIT [15:0] TimeThreshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} CqPointerPostingTimeThr_t;

/// @brief 0x40C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ENTRYTHRESHOLD              :16;     ///<BIT [15:0] EntryThreshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} CqIntrEntryThr_t;

/// @brief 0x410
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TIMETHRESHOLD               :16;     ///<BIT [15:0] TimeThreshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} CqIntrTimeThr_t;

/// @brief 0x540
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MSBADDR                     :8;      ///<BIT [7:0] MSBADDR
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} CqMsbBaseAddress_t;

/// @brief 0x580
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SIZE                        :16;     ///<BIT [15:0] Size
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} CqSize_t;

/// @brief 0x5C0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EMPTY                       :1;      ///<BIT [0] Empty
        uint32_t FULL                        :1;      ///<BIT [1] Full
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} CqStatus_t;

/// @brief 0x600
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WPTR                        :16;     ///<BIT [15:0] WPtr
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} CqWritePointer_t;

/// @brief 0x640
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RPTR                        :16;     ///<BIT [15:0] RPtr
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} CqReadPointer_t;

/// @brief 0x680
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                          :1;      ///<BIT [0] Enable
        uint32_t RESET                       :1;      ///<BIT [1] Reset
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} CqControl_t;

/// @brief 0x700
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ENABLEPOINTERPOSTING        :1;      ///<BIT [0] EnablePointerPosting
        uint32_t ENABLEINTERRUPT             :1;      ///<BIT [1] EnableInterrupt
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} FwAcmdBufCfg_t;

/// @brief 0x704
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ENTRYTHRESHOLD              :16;     ///<BIT [15:0] EntryThreshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} FwAcmdBufPointerPostingEntryThr_t;

/// @brief 0x708
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TIMETHRESHOLD               :16;     ///<BIT [15:0] TimeThreshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} FwAcmdBufPointerPostingTimeThr_t;

/// @brief 0x70C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ENTRYTHRESHOLD              :16;     ///<BIT [15:0] EntryThreshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} FwAcmdBufIntrEntryThr_t;

/// @brief 0x710
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TIMETHRESHOLD               :16;     ///<BIT [15:0] TimeThreshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} FwAcmdBufIntrTimeThr_t;

/// @brief 0x718
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MSBADDR                     :8;      ///<BIT [7:0] MSBADDR
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} FwAcmdBufMsbBaseAddress_t;

/// @brief 0x71C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SIZE                        :16;     ///<BIT [15:0] Size
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} FwAcmdBufSize_t;

/// @brief 0x720
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EMPTY                       :1;      ///<BIT [0] Empty
        uint32_t FULL                        :1;      ///<BIT [1] Full
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} FwAcmdBufStatus_t;

/// @brief 0x724
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WPTR                        :16;     ///<BIT [15:0] WPtr
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} FwAcmdBufWritePointer_t;

/// @brief 0x728
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RPTR                        :16;     ///<BIT [15:0] RPtr
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} FwAcmdBufReadPointer_t;

/// @brief 0x72C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                          :1;      ///<BIT [0] Enable
        uint32_t RESET                       :1;      ///<BIT [1] Reset
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} FwAcmdBufControl_t;

/// @brief 0x800
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ENABLEPOINTERPOSTING        :1;      ///<BIT [0] EnablePointerPosting
        uint32_t ENABLEINTERRUPT             :1;      ///<BIT [1] EnableInterrupt
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} FwIocmdBufCfg_t;

/// @brief 0x804
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ENTRYTHRESHOLD              :16;     ///<BIT [15:0] EntryThreshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} FwIocmdBufPointerPostingEntryThr_t;

/// @brief 0x808
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TIMETHRESHOLD               :16;     ///<BIT [15:0] TimeThreshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} FwIocmdBufPointerPostingTimeThr_t;

/// @brief 0x80C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ENTRYTHRESHOLD              :16;     ///<BIT [15:0] EntryThreshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} FwIocmdBufIntrEntryThr_t;

/// @brief 0x810
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TIMETHRESHOLD               :16;     ///<BIT [15:0] TimeThreshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} FwIocmdBufIntrTimeThr_t;

/// @brief 0x818
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MSBADDR                     :8;      ///<BIT [7:0] MSBADDR
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} FwIocmdBufMsbBaseAddress_t;

/// @brief 0x81C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SIZE                        :16;     ///<BIT [15:0] Size
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} FwIocmdBufSize_t;

/// @brief 0x820
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EMPTY                       :1;      ///<BIT [0] Empty
        uint32_t FULL                        :1;      ///<BIT [1] Full
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} FwIocmdBufStatus_t;

/// @brief 0x824
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WPTR                        :16;     ///<BIT [15:0] WPtr
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} FwIocmdBufWritePointer_t;

/// @brief 0x828
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RPTR                        :16;     ///<BIT [15:0] RPtr
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} FwIocmdBufReadPointer_t;

/// @brief 0x82C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                          :1;      ///<BIT [0] Enable
        uint32_t RESET                       :1;      ///<BIT [1] Reset
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} FwIocmdBufControl_t;

/// @brief 0x900
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNTER                     :4;      ///<BIT [3:0] Counter
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVD
    } b;
} ErrFifoCnt_t;

/// @brief 0x910
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT                      :11;     ///<BIT [10:0] Select
        uint32_t RSVD_11_31                  :21;     ///<BIT [31:11] RSVD
    } b;
} MonSel_t;

/// @brief 0xA00
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADDR                        :10;     ///<BIT [9:0] Addr
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RSVD
    } b;
} LutIndAccAddr_t;

/// @brief 0xA04
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DATA                        :5;      ///<BIT [4:0] Data
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] RSVD
    } b;
} LutIndAccData_t;

typedef struct
{
    EngineCfg_t engineCfg;                                                  // 0x0 : ENGINE_CFG / ENGINE_CFG
    DabAxiCfg_t dabAxiCfg;                                                  // 0x4 : DAB_AXI_CFG / DAB_AXI_CFG
    EngineCtrl_t engineCtrl;                                                // 0x8 : ENGINE_CTRL / ENGINE_CTRL
    uint8_t rsvdC[244];                                                     // 0xC : rsvd_c / rsvd_c
    SqCfg_t sqCfg;                                                          // 0x100 : SQ_CFG / SQ_CFG
    SqPointerPostingEntryThr_t sqPointerPostingEntryThr;                    // 0x104 : SQ_PTRP_ETRY_THR / SQ Pointer Posting Entry Threshold
    SqPointerPostingTimeThr_t sqPointerPostingTimeThr;                      // 0x108 : SQ_PTRP_TIME_THR / SQ Pointer Posting Time Threshold
    SqFetchThr_t sqFetchThr;                                                // 0x10C : SQ_FETCH_THR / SQ Fetch Threshold
    uint8_t rsvd110[240];                                                   // 0x110 : rsvd_110 / rsvd_110
    uint32_t sqLsbBaseAddress[12];                                          // 0x200 : SQ_LSBADDR / SQ LSB Base Address
    uint8_t rsvd230[16];                                                    // 0x230 : rsvd_230 / rsvd_230
    SqMsbBaseAddress_t sqMsbBaseAddress[12];                                // 0x240 : SQ_MSBADDR / SQ MSB Base Address
    uint8_t rsvd270[16];                                                    // 0x270 : rsvd_270 / rsvd_270
    SqSize_t sqSize[12];                                                    // 0x280 : SQ_SIZE / SQ Size
    uint8_t rsvd2b0[16];                                                    // 0x2B0 : rsvd_2b0 / rsvd_2b0
    SqStatus_t sqStatus[12];                                                // 0x2C0 : SQ_STATUS / SQ Status
    uint8_t rsvd2f0[16];                                                    // 0x2F0 : rsvd_2f0 / rsvd_2f0
    SqWritePointer_t sqWritePointer[12];                                    // 0x300 : SQ_WPTR / SQ Write Pointer
    uint8_t rsvd330[16];                                                    // 0x330 : rsvd_330 / rsvd_330
    SqReadPointer_t sqReadPointer[12];                                      // 0x340 : SQ_RPTR / SQ Read Pointer
    uint8_t rsvd370[16];                                                    // 0x370 : rsvd_370 / rsvd_370
    SqControl_t sqControl[12];                                              // 0x380 : SQ_CTRL / SQ Control
    uint8_t rsvd3b0[80];                                                    // 0x3B0 : rsvd_3b0 / rsvd_3b0
    CqCfg_t cqCfg;                                                          // 0x400 : CQ_CFG / CQ_CFG
    CqPointerPostingEntryThr_t cqPointerPostingEntryThr;                    // 0x404 : CQ_PTRP_ETRY_THR / CQ Pointer Posting Entry Threshold
    CqPointerPostingTimeThr_t cqPointerPostingTimeThr;                      // 0x408 : CQ_PTRP_TIME_THR / CQ Pointer Posting Time Threshold
    CqIntrEntryThr_t cqIntrEntryThr;                                        // 0x40C : CQ_INTERRUPT_ETRY_THR / CQ Interrupt Entry Threshold
    CqIntrTimeThr_t cqIntrTimeThr;                                          // 0x410 : CQ_INTERRUPT_TIME_THR / CQ Interrupt Time Threshold
    uint8_t rsvd414[236];                                                   // 0x414 : rsvd_414 / rsvd_414
    uint32_t cqLsbBaseAddress[12];                                          // 0x500 : CQ_LSBADDR / CQ LSB Base Address
    uint8_t rsvd530[16];                                                    // 0x530 : rsvd_530 / rsvd_530
    CqMsbBaseAddress_t cqMsbBaseAddress[12];                                // 0x540 : CQ_MSBADDR / CQ MSB Base Address
    uint8_t rsvd570[16];                                                    // 0x570 : rsvd_570 / rsvd_570
    CqSize_t cqSize[12];                                                    // 0x580 : CQ_SIZE / CQ Size
    uint8_t rsvd5b0[16];                                                    // 0x5B0 : rsvd_5b0 / rsvd_5b0
    CqStatus_t cqStatus[12];                                                // 0x5C0 : CQ_STATUS / CQ Status
    uint8_t rsvd5f0[16];                                                    // 0x5F0 : rsvd_5f0 / rsvd_5f0
    CqWritePointer_t cqWritePointer[12];                                    // 0x600 : CQ_WPTR / CQ Write Pointer
    uint8_t rsvd630[16];                                                    // 0x630 : rsvd_630 / rsvd_630
    CqReadPointer_t cqReadPointer[12];                                      // 0x640 : CQ_RPTR / CQ Read Pointer
    uint8_t rsvd670[16];                                                    // 0x670 : rsvd_670 / rsvd_670
    CqControl_t cqControl[12];                                              // 0x680 : CQ_CTRL / CQ Control
    uint8_t rsvd6b0[80];                                                    // 0x6B0 : rsvd_6b0 / rsvd_6b0
    FwAcmdBufCfg_t fwAcmdBufCfg;                                            // 0x700 : FW_ACMD_BUF_CFG / FW_ACMD_BUF_CFG
    FwAcmdBufPointerPostingEntryThr_t fwAcmdBufPointerPostingEntryThr;      // 0x704 : FW_ACMD_BUF_PTRP_ETRY_THR / FW_ACMD_BUF Pointer Posting Entry Threshold
    FwAcmdBufPointerPostingTimeThr_t fwAcmdBufPointerPostingTimeThr;        // 0x708 : FW_ACMD_BUF_PTRP_TIME_THR / FW_ACMD_BUF Pointer Posting Time Threshold
    FwAcmdBufIntrEntryThr_t fwAcmdBufIntrEntryThr;                          // 0x70C : FW_ACMD_BUF_INTERRUPT_ETRY_THR / FW_ACMD_BUF Interrupt Entry Threshold
    FwAcmdBufIntrTimeThr_t fwAcmdBufIntrTimeThr;                            // 0x710 : FW_ACMD_BUF_INTERRUPT_TIME_THR / FW_ACMD_BUF Interrupt Time Threshold
    uint32_t fwAcmdBufLsbBaseAddress;                                       // 0x714 : FW_ACMD_BUF_LSBADDR / FW_ACMD_BUF LSB Base Address
    FwAcmdBufMsbBaseAddress_t fwAcmdBufMsbBaseAddress;                      // 0x718 : FW_ACMD_BUF_MSBADDR / FW_ACMD_BUF MSB Base Address
    FwAcmdBufSize_t fwAcmdBufSize;                                          // 0x71C : FW_ACMD_BUF_SIZE / FW_ACMD_BUF Size
    FwAcmdBufStatus_t fwAcmdBufStatus;                                      // 0x720 : FW_ACMD_BUF_STATUS / FW_ACMD_BUF Status
    FwAcmdBufWritePointer_t fwAcmdBufWritePointer;                          // 0x724 : FW_ACMD_BUF_WPTR / FW_ACMD_BUF Write Pointer
    FwAcmdBufReadPointer_t fwAcmdBufReadPointer;                            // 0x728 : FW_ACMD_BUF_RPTR / FW_ACMD_BUF Read Pointer
    FwAcmdBufControl_t fwAcmdBufControl;                                    // 0x72C : FW_ACMD_BUF_CTRL / FW_ACMD_BUF Control
    uint8_t rsvd730[208];                                                   // 0x730 : rsvd_730 / rsvd_730
    FwIocmdBufCfg_t fwIocmdBufCfg;                                          // 0x800 : FW_IOCMD_BUF_CFG / FW_IOCMD_BUF_CFG
    FwIocmdBufPointerPostingEntryThr_t fwIocmdBufPointerPostingEntryThr;    // 0x804 : FW_IOCMD_BUF_PTRP_ETRY_THR / FW_IOCMD_BUF Pointer Posting Entry Threshold
    FwIocmdBufPointerPostingTimeThr_t fwIocmdBufPointerPostingTimeThr;      // 0x808 : FW_IOCMD_BUF_PTRP_TIME_THR / FW_IOCMD_BUF Pointer Posting Time Threshold
    FwIocmdBufIntrEntryThr_t fwIocmdBufIntrEntryThr;                        // 0x80C : FW_IOCMD_BUF_INTERRUPT_ETRY_THR / FW_IOCMD_BUF Interrupt Entry Threshold
    FwIocmdBufIntrTimeThr_t fwIocmdBufIntrTimeThr;                          // 0x810 : FW_IOCMD_BUF_INTERRUPT_TIME_THR / FW_IOCMD_BUF Interrupt Time Threshold
    uint32_t fwIocmdBufLsbBaseAddress;                                      // 0x814 : FW_IOCMD_BUF_LSBADDR / FW_IOCMD_BUF LSB Base Address
    FwIocmdBufMsbBaseAddress_t fwIocmdBufMsbBaseAddress;                    // 0x818 : FW_IOCMD_BUF_MSBADDR / FW_IOCMD_BUF MSB Base Address
    FwIocmdBufSize_t fwIocmdBufSize;                                        // 0x81C : FW_IOCMD_BUF_SIZE / FW_IOCMD_BUF Size
    FwIocmdBufStatus_t fwIocmdBufStatus;                                    // 0x820 : FW_IOCMD_BUF_STATUS / FW_IOCMD_BUF Status
    FwIocmdBufWritePointer_t fwIocmdBufWritePointer;                        // 0x824 : FW_IOCMD_BUF_WPTR / FW_IOCMD_BUF Write Pointer
    FwIocmdBufReadPointer_t fwIocmdBufReadPointer;                          // 0x828 : FW_IOCMD_BUF_RPTR / FW_IOCMD_BUF Read Pointer
    FwIocmdBufControl_t fwIocmdBufControl;                                  // 0x82C : FW_IOCMD_BUF_CTRL / FW_IOCMD_BUF Control
    uint8_t rsvd830[208];                                                   // 0x830 : rsvd_830 / rsvd_830
    ErrFifoCnt_t errFifoCnt;                                                // 0x900 : ERR_FIFO_CNT / ERR_FIFO_CNT
    uint32_t errFifoDw[2];                                                  // 0x904 : ERR_FIFO_DW0 / ERR_FIFO_DW0
    uint8_t rsvd90c[4];                                                     // 0x90C : rsvd_90c / rsvd_90c
    MonSel_t monSel[4];                                                     // 0x910 : MON_SEL0 / MON_SEL0
    uint8_t rsvd920[224];                                                   // 0x920 : rsvd_920 / rsvd_920
    LutIndAccAddr_t lutIndAccAddr;                                          // 0xA00 : LUT_IND_ACC_ADDR / LUT_IND_ACC_ADDR
    LutIndAccData_t lutIndAccData;                                          // 0xA04 : LUT_IND_ACC_DATA / LUT_IND_ACC_DATA
} NvmeFwscqe_t;

COMPILE_ASSERT(offsetof(NvmeFwscqe_t,engineCfg)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,dabAxiCfg)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,engineCtrl)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,sqCfg)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,sqPointerPostingEntryThr)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,sqPointerPostingTimeThr)==0x108,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,sqFetchThr)==0x10C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,sqLsbBaseAddress)==0x200,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,sqMsbBaseAddress)==0x240,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,sqSize)==0x280,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,sqStatus)==0x2C0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,sqWritePointer)==0x300,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,sqReadPointer)==0x340,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,sqControl)==0x380,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,cqCfg)==0x400,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,cqPointerPostingEntryThr)==0x404,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,cqPointerPostingTimeThr)==0x408,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,cqIntrEntryThr)==0x40C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,cqIntrTimeThr)==0x410,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,cqLsbBaseAddress)==0x500,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,cqMsbBaseAddress)==0x540,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,cqSize)==0x580,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,cqStatus)==0x5C0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,cqWritePointer)==0x600,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,cqReadPointer)==0x640,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,cqControl)==0x680,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwAcmdBufCfg)==0x700,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwAcmdBufPointerPostingEntryThr)==0x704,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwAcmdBufPointerPostingTimeThr)==0x708,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwAcmdBufIntrEntryThr)==0x70C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwAcmdBufIntrTimeThr)==0x710,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwAcmdBufLsbBaseAddress)==0x714,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwAcmdBufMsbBaseAddress)==0x718,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwAcmdBufSize)==0x71C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwAcmdBufStatus)==0x720,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwAcmdBufWritePointer)==0x724,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwAcmdBufReadPointer)==0x728,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwAcmdBufControl)==0x72C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwIocmdBufCfg)==0x800,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwIocmdBufPointerPostingEntryThr)==0x804,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwIocmdBufPointerPostingTimeThr)==0x808,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwIocmdBufIntrEntryThr)==0x80C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwIocmdBufIntrTimeThr)==0x810,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwIocmdBufLsbBaseAddress)==0x814,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwIocmdBufMsbBaseAddress)==0x818,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwIocmdBufSize)==0x81C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwIocmdBufStatus)==0x820,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwIocmdBufWritePointer)==0x824,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwIocmdBufReadPointer)==0x828,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,fwIocmdBufControl)==0x82C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,errFifoCnt)==0x900,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,errFifoDw)==0x904,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,monSel)==0x910,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,lutIndAccAddr)==0xA00,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeFwscqe_t,lutIndAccData)==0xA04,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile NvmeFwscqe_t rNvmeFwscqe; ///< 0x1501B000
extern volatile NvmeFwscqe_t rNvmeFwscqeFpp; ///< 0xF501B000
