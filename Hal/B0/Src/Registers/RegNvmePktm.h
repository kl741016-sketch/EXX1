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
//! @brief NVME_PKTM Registers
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
        uint32_t DAB1_CW_ID                  :4;      ///<BIT [3:0] DAB1_CW_ID
        uint32_t DAB1_CW_LEN                 :8;      ///<BIT [11:4] DAB1_CW_LEN
        uint32_t DAB1_CW_LOCK                :2;      ///<BIT [13:12] DAB1_CW_LOCK
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] RSVD1
        uint32_t DAB1_CW_PROT                :3;      ///<BIT [18:16] DAB1_CW_PROT
        uint32_t DAB1_CW_MAXRSP              :7;      ///<BIT [25:19] DAB1_CW_MAXRSP
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] RSVD2
        uint32_t DAB1_CW_AWCACHE             :4;      ///<BIT [31:28] DAB1_CW_AWCACHE
    } b;
} PcieDab1WriteCfg_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DAB1_CR_ID                  :4;      ///<BIT [3:0] DAB1_CR_ID
        uint32_t DAB1_CR_LEN                 :8;      ///<BIT [11:4] DAB1_CR_LEN
        uint32_t DAB1_CR_LOCK                :2;      ///<BIT [13:12] DAB1_CR_LOCK
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] RSVD1
        uint32_t DAB1_CR_PROT                :3;      ///<BIT [18:16] DAB1_CR_PROT
        uint32_t DAB1_CR_MAXREQ              :7;      ///<BIT [25:19] DAB1_CR_MAXREQ
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] RSVD2
        uint32_t DAB1_CR_ARCACHE             :4;      ///<BIT [31:28] DAB1_CR_ARCACHE
    } b;
} PcieDab1ReadCfg_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AWUSER_TYPE                 :5;      ///<BIT [4:0] AWUSER_TYPE
        uint32_t AWUSER_SNP                  :1;      ///<BIT [5] AWUSER_SNP
        uint32_t AWUSER_EP                   :1;      ///<BIT [6] AWUSER_EP
        uint32_t RSVD_7                      :1;      ///<BIT [7] RSVD1
        uint32_t AWUSER_NS                   :1;      ///<BIT [8] AWUSER_NS
        uint32_t AWUSER_RO                   :1;      ///<BIT [9] AWUSER_RO
        uint32_t AWUSER_TC                   :3;      ///<BIT [12:10] AWUSER_TC
        uint32_t AWUSER_MSG_CODE             :8;      ///<BIT [20:13] AWUSER_MSG_CODE
        uint32_t RSVD_21                     :1;      ///<BIT [21] RSVD2
        uint32_t AWUSER_INFO_NW              :1;      ///<BIT [22] AWUSER_INFO_NW
        uint32_t AWUSER_INFO_ATS             :2;      ///<BIT [24:23] AWUSER_INFO_ATS
        uint32_t AWUSER_INFO_TLPLN           :1;      ///<BIT [25] AWUSER_INFO_TLPLN
        uint32_t AWUSER_INFO_BYPASS          :1;      ///<BIT [26] AWUSER_INFO_BYPASS
        uint32_t RSVD_27_28                  :2;      ///<BIT [28:27] RSVD3
        uint32_t AWUSER_ATTR                 :2;      ///<BIT [30:29] AWUSER_ATTR
        uint32_t AWUSER_IDO                  :1;      ///<BIT [31] AWUSER_IDO
    } b;
} PcieAwuserFieldCfgRegsiter_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ARUSER_TYPE                 :5;      ///<BIT [4:0] ARUSER_TYPE
        uint32_t ARUSER_SNP                  :1;      ///<BIT [5] ARUSER_SNP
        uint32_t ARUSER_EP                   :1;      ///<BIT [6] ARUSER_EP
        uint32_t RSVD_7                      :1;      ///<BIT [7] RSVD1
        uint32_t ARUSER_NS                   :1;      ///<BIT [8] ARUSER_NS
        uint32_t ARUSER_RO                   :1;      ///<BIT [9] ARUSER_RO
        uint32_t ARUSER_TC                   :3;      ///<BIT [12:10] ARUSER_TC
        uint32_t ARUSER_MSG_CODE             :8;      ///<BIT [20:13] ARUSER_MSG_CODE
        uint32_t RSVD_21                     :1;      ///<BIT [21] RSVD2
        uint32_t ARUSER_INFO_NW              :1;      ///<BIT [22] ARUSER_INFO_NW
        uint32_t ARUSER_INFO_ATS             :2;      ///<BIT [24:23] ARUSER_INFO_ATS
        uint32_t ARUSER_INFO_TPLPLN          :1;      ///<BIT [25] ARUSER_INFO_TPLPLN
        uint32_t ARUSER_INFO_BYPASS          :1;      ///<BIT [26] ARUSER_INFO_BYPASS
        uint32_t RSVD_27_28                  :2;      ///<BIT [28:27] RSVD3
        uint32_t ARUSER_ATTR                 :2;      ///<BIT [30:29] ARUSER_ATTR
        uint32_t ARUSER_IDO                  :1;      ///<BIT [31] ARUSER_IDO
    } b;
} PcieAruserFieldCfgRegister_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t READREQARBMODE              :2;      ///<BIT [1:0] ReadReqArbMode
        uint32_t LIMITEN                     :1;      ///<BIT [2] LimitEn
        uint32_t RSVD_3                      :1;      ///<BIT [3] RSVD0
        uint32_t ERRORREPORTMODE             :1;      ///<BIT [4] ErrorReportMode
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] RSVD1
    } b;
} PktmCtrl_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REQPTR                      :5;      ///<BIT [4:0] ReqPtr
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] RSVD1
        uint32_t DATAPTR                     :5;      ///<BIT [12:8] DataPtr
        uint32_t RSVD_13_15                  :3;      ///<BIT [15:13] RSVD2
        uint32_t REQSM                       :4;      ///<BIT [19:16] ReqSM
        uint32_t RSVD_20_23                  :4;      ///<BIT [23:20] RSVD3
        uint32_t DATASM                      :4;      ///<BIT [27:24] DataSM
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] RSVD4
    } b;
} PktmCurrentReadStatus_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WRITE                       :1;      ///<BIT [0] Write
        uint32_t READ                        :1;      ///<BIT [1] Read
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RSVD
    } b;
} PktmAbort_t;

/// @brief 0x68
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERR_ENABLE                  :1;      ///<BIT [0] ERR_ENABLE
        uint32_t ERR_ACK                     :1;      ///<BIT [1] ERR_ACK
        uint32_t BYPASS                      :1;      ///<BIT [2] BYPASS
        uint32_t RSVD                        :29;     ///<BIT [31:3] RSVD
    } b;
} PktmCmbErr_t;

/// @brief 0x6C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQS                         :1;      ///<BIT [0] SQS
        uint32_t CQS                         :1;      ///<BIT [1] CQS
        uint32_t LISTS                       :1;      ///<BIT [2] LISTS
        uint32_t RDS                         :1;      ///<BIT [3] RDS
        uint32_t WDS                         :1;      ///<BIT [4] WDS
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] RSVD0
        uint32_t SZU                         :4;      ///<BIT [11:8] SZU
        uint32_t SZ                          :20;     ///<BIT [31:12] SZ
    } b;
} PktmCmbSize_t;

/// @brief 0x70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t OFFSET                      :20;     ///<BIT [19:0] OFFSET
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] RSVD
    } b;
} CmbSize2_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNTER                     :4;      ///<BIT [3:0] Counter
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVD
    } b;
} PktmErrFifoCnt_t;

/// @brief 0x90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FORCEREADPERR               :2;      ///<BIT [1:0] ForceReadPerr
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] RSVD0
        uint32_t IGNOREREADPERR              :1;      ///<BIT [4] IgnoreReadPerr
        uint32_t INJECTREADPERR              :2;      ///<BIT [6:5] InjectReadPerr
        uint32_t INJECTWRITEPERR             :2;      ///<BIT [8:7] InjectWritePerr
        uint32_t CLEARWRITEPERR              :1;      ///<BIT [9] ClearWritePerr
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RSVD1
    } b;
} PktmErrCtrl_t;

/// @brief 0x120
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERR_ENABLE                  :1;      ///<BIT [0] ERR_ENABLE
        uint32_t ERR_ACK                     :1;      ///<BIT [1] ERR_ACK
        uint32_t BYPASS                      :1;      ///<BIT [2] BYPASS
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] RSVD
    } b;
} PktmPmrErr_t;

/// @brief 0x124
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SZU                         :4;      ///<BIT [3:0] SZU
        uint32_t READBYPASS                  :1;      ///<BIT [4] ReadBypass
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] RSVD
        uint32_t WBZ                         :24;     ///<BIT [31:8] WBZ
    } b;
} PktmPmrSize_t;

/// @brief 0x18C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NEW_REQ_THR                 :10;     ///<BIT [9:0] New_REQ_THR
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RSVD
    } b;
} PktmWriteRequesterPort1Control_t;

typedef struct
{
    PcieDab1WriteCfg_t pcieDab1WriteCfg;                                    // 0x0 : PKTM_DAB1_WR_CFG / PCIe DAB1 Write Configuration
    PcieDab1ReadCfg_t pcieDab1ReadCfg;                                      // 0x4 : PKTM_DAB1_RD_CFG / PCIe DAB1 Read Configuration
    PcieAwuserFieldCfgRegsiter_t pcieAwuserFieldCfgRegsiter;                // 0x8 : PKTM_PCIE_WR_CFG / PCIe AWUSER field Configuration regsiter
    PcieAruserFieldCfgRegister_t pcieAruserFieldCfgRegister;                // 0xC : PKTM_PCIE_RD_CFG / PCIe ARUSER field Configuration register
    PktmCtrl_t pktmCtrl;                                                    // 0x10 : PKTM_RD_CTRL / PKTM_CTRL
    uint8_t rsvd14[20];                                                     // 0x14 : rsvd_14 / rsvd_14
    uint32_t pktmPendingReadRequestVector;                                  // 0x28 : PKTM_RD_REQ_PEND / PKTM Pending Read Request Vector
    PktmCurrentReadStatus_t pktmCurrentReadStatus;                          // 0x2C : PKTM_RD_STAT / PKTM Current Read Status
    uint32_t pktmAxiMonitorControlSel;                                      // 0x30 : PKTM_MON_CTRL / PKTM AXI Monitor Control
    uint32_t pktmMonitorSignalStatus[2];                                    // 0x34 : PKTM_MON_STAT_VAL1 / PKTM Monitor signal Status1
    uint8_t rsvd3c[4];                                                      // 0x3C : rsvd_3c / rsvd_3c
    PktmAbort_t pktmAbort;                                                  // 0x40 : PKTM_ABORT / PKTM_ABORT
    uint8_t rsvd44[4];                                                      // 0x44 : rsvd_44 / rsvd_44
    uint32_t pktmVfAddr[2];                                                 // 0x48 : PKTM_CMB_VF_ADDR1 / PKTM_VF_ADDR_1
    uint32_t pktmPfAddr[2];                                                 // 0x50 : PKTM_CMB_PF_ADDR1 / PKTM_PF_ADDR_1
    uint32_t pktmVfBase[2];                                                 // 0x58 : PKTM_CMB_VF_BASE1 / PKTM_VF_BASE_1
    uint32_t pktmPfBase[2];                                                 // 0x60 : PKTM_CMB_PF_BASE1 / PKTM_PF_BASE1
    PktmCmbErr_t pktmCmbErr;                                                // 0x68 : PKTM_CMB_CNTL / PKTM_CMB_ERR
    PktmCmbSize_t pktmCmbSize;                                              // 0x6C : PKTM_CMBSZ / PKTM CMB size
    CmbSize2_t cmbSize2;                                                    // 0x70 : PKTM_CMBSZ2 / CMB Size 2
    uint8_t rsvd74[12];                                                     // 0x74 : rsvd_74 / rsvd_74
    PktmErrFifoCnt_t pktmErrFifoCnt;                                        // 0x80 : PKTM_ERR_FIFO_CNT / PKTM_ERR_FIFO_CNT
    uint32_t pktmErrFifoDw[2];                                              // 0x84 : PKTM_ERR_FIFO_DW0 / PKTM_ERR_FIFO_DW0
    uint8_t rsvd8c[4];                                                      // 0x8C : rsvd_8c / rsvd_8c
    PktmErrCtrl_t pktmErrCtrl;                                              // 0x90 : PKTM_ERR_CTRL / PKTM_ERR_CTRL
    uint8_t rsvd94[108];                                                    // 0x94 : rsvd_94 / rsvd_94
    uint32_t pktmPmrHostStartAddr[2];                                       // 0x100 : PKTM_PMR_ADDR0 / PKTM_PMR_ADDR_1
    uint32_t pktmPmrHostEndAddr[2];                                         // 0x108 : PKTM_PMR_ADDR2 / PKTM_PMR_ADDR_3
    uint32_t pktmPmrBase[2];                                                // 0x110 : PKTM_PMR_BASE1 / PKTM_PMR_BASE_1
    uint8_t rsvd118[8];                                                     // 0x118 : rsvd_118 / rsvd_118
    PktmPmrErr_t pktmPmrErr;                                                // 0x120 : PKTM_PMR_CNTL / PKTM_PMR_ERR
    PktmPmrSize_t pktmPmrSize;                                              // 0x124 : PKTM_PMREBS / PKTM PMR Size
    uint8_t rsvd128[100];                                                   // 0x128 : rsvd_128 / rsvd_128
    PktmWriteRequesterPort1Control_t pktmWriteRequesterPort1Control;        // 0x18C : PKTM_WR_PORT1_CTRL / PKTM WRITE Requester Port 1 Control
} NvmePktm_t;

COMPILE_ASSERT(offsetof(NvmePktm_t,pcieDab1WriteCfg)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pcieDab1ReadCfg)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pcieAwuserFieldCfgRegsiter)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pcieAruserFieldCfgRegister)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmCtrl)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmPendingReadRequestVector)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmCurrentReadStatus)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmAxiMonitorControlSel)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmMonitorSignalStatus)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmAbort)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmVfAddr)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmPfAddr)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmVfBase)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmPfBase)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmCmbErr)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmCmbSize)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,cmbSize2)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmErrFifoCnt)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmErrFifoDw)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmErrCtrl)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmPmrHostStartAddr)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmPmrHostEndAddr)==0x108,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmPmrBase)==0x110,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmPmrErr)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmPmrSize)==0x124,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmePktm_t,pktmWriteRequesterPort1Control)==0x18C,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile NvmePktm_t rNvmePktm; ///< 0x15013000
extern volatile NvmePktm_t rNvmePktmFpp; ///< 0xF5013000
