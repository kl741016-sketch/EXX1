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
//! @brief NVME_CENT Registers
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
        uint32_t TIMEREN                     :1;      ///<BIT [0] TimerEn
        uint32_t PF32EN                      :1;      ///<BIT [1] PF32En
        uint32_t DUALPORTEN                  :1;      ///<BIT [2] DualPortEn
        uint32_t MONEN                       :1;      ///<BIT [3] MonEn
        uint32_t SOC_JTAG_DIS                :1;      ///<BIT [4] SOC_JTAG_DIS
        uint32_t RSVD_5_27                   :23;     ///<BIT [27:5] RSVD1
        uint32_t APBERREN                    :1;      ///<BIT [28] ApbErrEn
        uint32_t AHBERRENCPU                 :1;      ///<BIT [29] AhbErrEnCpu
        uint32_t AHBERRENHOST                :1;      ///<BIT [30] AhbErrEnHost
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVD0
    } b;
} CentCfg_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CREG                        :1;      ///<BIT [0] Creg
        uint32_t CSRM                        :1;      ///<BIT [1] Csrm
        uint32_t BSRM                        :1;      ///<BIT [2] Bsrm
        uint32_t RSVD_3                      :1;      ///<BIT [3] RSVD3
        uint32_t DATM                        :1;      ///<BIT [4] Datm
        uint32_t CMDF                        :1;      ///<BIT [5] Cmdf
        uint32_t STSM                        :1;      ///<BIT [6] Stsm
        uint32_t RSVD_7                      :1;      ///<BIT [7] RSVD2
        uint32_t QARB                        :1;      ///<BIT [8] Qarb
        uint32_t PKTM                        :1;      ///<BIT [9] Pktm
        uint32_t PKTM1                       :1;      ///<BIT [10] Pktm1
        uint32_t RSVD_11                     :1;      ///<BIT [11] RSVD1
        uint32_t MI                          :1;      ///<BIT [12] Mi
        uint32_t CENT                        :1;      ///<BIT [13] Cent
        uint32_t FWSCQE                      :1;      ///<BIT [14] Fwscqe
        uint32_t HMBC                        :1;      ///<BIT [15] Hmbc
        uint32_t RSVD_16_29                  :14;     ///<BIT [29:16] RSVD0
        uint32_t PCIECORE0                   :1;      ///<BIT [30] PcieCore0
        uint32_t PCIECORE1                   :1;      ///<BIT [31] PcieCore1
    } b;
} CentRstCtrl_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NUMCLK                      :16;     ///<BIT [15:0] NumClk
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} CentTimerCtrl_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLKGATEGLOBALEN             :1;      ///<BIT [0] ClkGateGlobalEn
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] RSVD
    } b;
} CentClkCtrl_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CCENCLEAR                   :1;      ///<BIT [0] CcenClear
        uint32_t CCENSET                     :1;      ///<BIT [1] CcenSet
        uint32_t CCSHNSET                    :1;      ///<BIT [2] CcshnSet
        uint32_t SUBSYSTEMNRMLSHN            :1;      ///<BIT [3] SubSystemNrmlShn
        uint32_t SUBSYSTEMRST                :1;      ///<BIT [4] SubSystemRst
        uint32_t BPRSEL                      :1;      ///<BIT [5] BprSel
        uint32_t SQDB                        :1;      ///<BIT [6] SqDB
        uint32_t PMREN                       :1;      ///<BIT [7] PmrEn
        uint32_t CSRMGSP                     :2;      ///<BIT [9:8] CsrmGsp
        uint32_t CBCGSP                      :1;      ///<BIT [10] CbcGsp
        uint32_t BSRMGSP                     :2;      ///<BIT [12:11] BsrmGsp
        uint32_t DATMGSP                     :3;      ///<BIT [15:13] DatmGsp
        uint32_t STSMGSP                     :1;      ///<BIT [16] StsmGsp
        uint32_t MIGSP                       :1;      ///<BIT [17] MiGsp
        uint32_t STSMCCFIFO                  :1;      ///<BIT [18] StsmCCFIFO
        uint32_t CSDTDGSP                    :1;      ///<BIT [19] CsDtdGsp
        uint32_t SUBSYSTEMABPTSHN            :1;      ///<BIT [20] SubSystemAbptShn
        uint32_t CSDMAADM                    :1;      ///<BIT [21] CsDmaAdm
        uint32_t CSDMAIO                     :1;      ///<BIT [22] CsDmaIO
        uint32_t CSBSFIFOESP                 :1;      ///<BIT [23] CsBSFIFOEsp
        uint32_t CREGESP                     :1;      ///<BIT [24] CregEsp
        uint32_t CSRMESP                     :1;      ///<BIT [25] CsrmEsp
        uint32_t DATMESP                     :1;      ///<BIT [26] DatmEsp
        uint32_t CMDFESP                     :1;      ///<BIT [27] CmdfEsp
        uint32_t STSMESP                     :1;      ///<BIT [28] StsmEsp
        uint32_t QARBESP                     :1;      ///<BIT [29] QarbEsp
        uint32_t PKTMESP                     :1;      ///<BIT [30] PktmEsp
        uint32_t HWLLESP                     :1;      ///<BIT [31] HwllEsp
    } b;
} CentIntp_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FW_FIFO_CQ                  :12;     ///<BIT [11:0] FW_FIFO_CQ
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] RSVD
    } b;
} CentIntp1_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CCENCLEAR                   :1;      ///<BIT [0] CcenClear
        uint32_t CCENSET                     :1;      ///<BIT [1] CcenSet
        uint32_t CCSHNSET                    :1;      ///<BIT [2] CcshnSet
        uint32_t SUBSYSTEMNRMLSHN            :1;      ///<BIT [3] SubSystemNrmlShn
        uint32_t SUBSYSTEMRST                :1;      ///<BIT [4] SubSystemRst
        uint32_t BPRSEL                      :1;      ///<BIT [5] BprSel
        uint32_t SQDB                        :1;      ///<BIT [6] SqDB
        uint32_t PMREN                       :1;      ///<BIT [7] PmrEn
        uint32_t CSRMGSP                     :2;      ///<BIT [9:8] CsrmGsp
        uint32_t CBCGSP                      :1;      ///<BIT [10] CbcGsp
        uint32_t BSRMGSP                     :2;      ///<BIT [12:11] BsrmGsp
        uint32_t DATMGSP                     :3;      ///<BIT [15:13] DatmGsp
        uint32_t STSMGSP                     :1;      ///<BIT [16] StsmGsp
        uint32_t MIGSP                       :1;      ///<BIT [17] MiGsp
        uint32_t STSMCCFIFO                  :1;      ///<BIT [18] StsmCCFIFO
        uint32_t CSDTDGSP                    :1;      ///<BIT [19] CsDtdGsp
        uint32_t SUBSYSTEMABPTSHN            :1;      ///<BIT [20] SubSystemAbptShn
        uint32_t CSDMAADM                    :1;      ///<BIT [21] CsDmaAdm
        uint32_t CSDMAIO                     :1;      ///<BIT [22] CsDmaIO
        uint32_t CSBSFIFOESP                 :1;      ///<BIT [23] CsBSFIFOEsp
        uint32_t CREGESP                     :1;      ///<BIT [24] CregEsp
        uint32_t CSRMESP                     :1;      ///<BIT [25] CsrmEsp
        uint32_t DATMESP                     :1;      ///<BIT [26] DatmEsp
        uint32_t CMDFESP                     :1;      ///<BIT [27] CmdfEsp
        uint32_t STSMESP                     :1;      ///<BIT [28] StsmEsp
        uint32_t QARBESP                     :1;      ///<BIT [29] QarbEsp
        uint32_t PKTMESP                     :1;      ///<BIT [30] PktmEsp
        uint32_t HWLLESP                     :1;      ///<BIT [31] HwllEsp
    } b;
} CentIntpMskW1s_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CCENCLEAR                   :1;      ///<BIT [0] CcenClear
        uint32_t CCENSET                     :1;      ///<BIT [1] CcenSet
        uint32_t CCSHNSET                    :1;      ///<BIT [2] CcshnSet
        uint32_t SUBSYSTEMNRMLSHN            :1;      ///<BIT [3] SubSystemNrmlShn
        uint32_t SUBSYSTEMRST                :1;      ///<BIT [4] SubSystemRst
        uint32_t BPRSEL                      :1;      ///<BIT [5] BprSel
        uint32_t SQDB                        :1;      ///<BIT [6] SqDB
        uint32_t PMREN                       :1;      ///<BIT [7] PmrEn
        uint32_t CSRMGSP                     :2;      ///<BIT [9:8] CsrmGsp
        uint32_t CBCGSP                      :1;      ///<BIT [10] CbcGsp
        uint32_t BSRMGSP                     :2;      ///<BIT [12:11] BsrmGsp
        uint32_t DATMGSP                     :3;      ///<BIT [15:13] DatmGsp
        uint32_t STSMGSP                     :1;      ///<BIT [16] StsmGsp
        uint32_t MIGSP                       :1;      ///<BIT [17] MiGsp
        uint32_t STSMCCFIFO                  :1;      ///<BIT [18] StsmCCFIFO
        uint32_t CSDTDGSP                    :1;      ///<BIT [19] CsDtdGsp
        uint32_t SUBSYSTEMABPTSHN            :1;      ///<BIT [20] SubSystemAbptShn
        uint32_t CSDMAADM                    :1;      ///<BIT [21] CsDmaAdm
        uint32_t CSDMAIO                     :1;      ///<BIT [22] CsDmaIO
        uint32_t CSBSFIFOESP                 :1;      ///<BIT [23] CsBSFIFOEsp
        uint32_t CREGESP                     :1;      ///<BIT [24] CregEsp
        uint32_t CSRMESP                     :1;      ///<BIT [25] CsrmEsp
        uint32_t DATMESP                     :1;      ///<BIT [26] DatmEsp
        uint32_t CMDFESP                     :1;      ///<BIT [27] CmdfEsp
        uint32_t STSMESP                     :1;      ///<BIT [28] StsmEsp
        uint32_t QARBESP                     :1;      ///<BIT [29] QarbEsp
        uint32_t PKTMESP                     :1;      ///<BIT [30] PktmEsp
        uint32_t HWLLESP                     :1;      ///<BIT [31] HwllEsp
    } b;
} CentIntpMskW1c_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FW_FIFO_CQ                  :4;      ///<BIT [3:0] FW_FIFO_CQ
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVD
    } b;
} CentIntp1MskW1s_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FW_FIFO_CQ                  :4;      ///<BIT [3:0] FW_FIFO_CQ
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVD
    } b;
} Cent1Intp1MskW1c_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CREG                        :1;      ///<BIT [0] Creg
        uint32_t RSVD_1                      :1;      ///<BIT [1] RSVD4
        uint32_t CSRM                        :2;      ///<BIT [3:2] Csrm
        uint32_t BSRM                        :1;      ///<BIT [4] Bsrm
        uint32_t QARB                        :1;      ///<BIT [5] Qarb
        uint32_t DATM                        :12;     ///<BIT [17:6] Datm
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] RSVD2
        uint32_t PKTM                        :1;      ///<BIT [20] Pktm
        uint32_t PKTM1                       :1;      ///<BIT [21] Pktm1
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] RSVD1
        uint32_t HWLL                        :2;      ///<BIT [25:24] Hwll
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] RSVD0
    } b;
} CentMemClkCtrl_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CREG                        :1;      ///<BIT [0] Creg
        uint32_t RSVD_1                      :1;      ///<BIT [1] RSVD4
        uint32_t CSRM                        :2;      ///<BIT [3:2] Csrm
        uint32_t BSRM                        :1;      ///<BIT [4] Bsrm
        uint32_t QARB                        :1;      ///<BIT [5] Qarb
        uint32_t DATM                        :12;     ///<BIT [17:6] Datm
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] RSVD2
        uint32_t PKTM                        :1;      ///<BIT [20] Pktm
        uint32_t PKTM1                       :1;      ///<BIT [21] Pktm1
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] RSVD1
        uint32_t HWLL                        :2;      ///<BIT [25:24] Hwll
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] RSVD0
    } b;
} CentMemExtCtrl_t;

/// @brief 0x38
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SUB_REVISION                :6;      ///<BIT [5:0] SUB_REVISION
        uint32_t REVISION                    :6;      ///<BIT [11:6] REVISION
        uint32_t RSVD_12_27                  :16;     ///<BIT [27:12] RSVD
        uint32_t GEN                         :4;      ///<BIT [31:28] GEN
    } b;
} CentNvmeIpId_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] RSVD5
        uint32_t RSVD_1                      :1;      ///<BIT [1] RSVD4
        uint32_t CSRM                        :2;      ///<BIT [3:2] Csrm
        uint32_t BSRM                        :1;      ///<BIT [4] Bsrm
        uint32_t QARB                        :1;      ///<BIT [5] Qarb
        uint32_t DATM                        :12;     ///<BIT [17:6] Datm
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] RSVD2
        uint32_t PKTM                        :1;      ///<BIT [20] Pktm
        uint32_t PKTM1                       :1;      ///<BIT [21] Pktm1
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] RSVD1
        uint32_t HWLL                        :2;      ///<BIT [25:24] Hwll
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] RSVD0
        uint32_t RDEXT                       :2;      ///<BIT [29:28] RdExt
        uint32_t WREXT                       :2;      ///<BIT [31:30] WrExt
    } b;
} CentMemPdwn_t;

/// @brief 0x44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] RSVD5
        uint32_t RSVD_1                      :1;      ///<BIT [1] RSVD4
        uint32_t CSRM                        :2;      ///<BIT [3:2] Csrm
        uint32_t BSRM                        :1;      ///<BIT [4] Bsrm
        uint32_t QARB                        :1;      ///<BIT [5] Qarb
        uint32_t DATM                        :12;     ///<BIT [17:6] Datm
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] RSVD2
        uint32_t PKTM                        :1;      ///<BIT [20] Pktm
        uint32_t PKTM1                       :1;      ///<BIT [21] Pktm1
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] RSVD1
        uint32_t HWLL                        :2;      ///<BIT [25:24] Hwll
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] RSVD0
        uint32_t RDEXT                       :2;      ///<BIT [29:28] RdExt
        uint32_t WREXT                       :2;      ///<BIT [31:30] WrExt
    } b;
} CentMemPdlvmc_t;

/// @brief 0x48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] RSVD5
        uint32_t RSVD_1                      :1;      ///<BIT [1] RSVD4
        uint32_t CSRM                        :2;      ///<BIT [3:2] Csrm
        uint32_t BSRM                        :1;      ///<BIT [4] Bsrm
        uint32_t QARB                        :1;      ///<BIT [5] Qarb
        uint32_t DATM                        :12;     ///<BIT [17:6] Datm
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] RSVD2
        uint32_t PKTM                        :1;      ///<BIT [20] Pktm
        uint32_t PKTM1                       :1;      ///<BIT [21] Pktm1
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] RSVD1
        uint32_t HWLL                        :2;      ///<BIT [25:24] Hwll
        uint32_t RSVD_26_27                  :2;      ///<BIT [27:26] RSVD0
        uint32_t RDEXT                       :2;      ///<BIT [29:28] RdExt
        uint32_t WREXT                       :2;      ///<BIT [31:30] WrExt
    } b;
} CentMemPdfvssm_t;

/// @brief 0x4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CENT_MEM_SD                 :1;      ///<BIT [0] CENT_MEM_SD
        uint32_t CENT_MEM_SLP                :1;      ///<BIT [1] CENT_MEM_SLP
        uint32_t CENT_MEM_DSLP               :1;      ///<BIT [2] CENT_MEM_DSLP
        uint32_t CENT_MEM_KP                 :3;      ///<BIT [5:3] CENT_MEM_KP
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] RSVD
    } b;
} CentMemPd_t;

/// @brief 0x50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CREG                        :2;      ///<BIT [1:0] Creg
        uint32_t HMB_DAB_WR                  :2;      ///<BIT [3:2] HMB_DAB_WR
        uint32_t CSRM                        :4;      ///<BIT [7:4] Csrm
        uint32_t BSRM                        :2;      ///<BIT [9:8] Bsrm
        uint32_t QARB                        :2;      ///<BIT [11:10] Qarb
        uint32_t DATM0                       :18;     ///<BIT [29:12] Datm0
        uint32_t HMB_DAB_RE                  :2;      ///<BIT [31:30] HMB_DAB_RE
    } b;
} CentMemWtc0_t;

/// @brief 0x54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DATM1                       :6;      ///<BIT [5:0] Datm1
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] RSVD2
        uint32_t PKTM                        :2;      ///<BIT [9:8] Pktm
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] RSVD1
        uint32_t PKTM1                       :2;      ///<BIT [17:16] Pktm1
        uint32_t RSVD_18_23                  :6;      ///<BIT [23:18] RSVD0
        uint32_t RDEXT                       :4;      ///<BIT [27:24] RdExt
        uint32_t WREXT                       :4;      ///<BIT [31:28] WrExt
    } b;
} CentMemWtc1_t;

/// @brief 0x58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CREG                        :2;      ///<BIT [1:0] Creg
        uint32_t HMB_DAB_WR                  :2;      ///<BIT [3:2] HMB_DAB_WR
        uint32_t CSRM                        :4;      ///<BIT [7:4] Csrm
        uint32_t BSRM                        :2;      ///<BIT [9:8] Bsrm
        uint32_t QARB                        :2;      ///<BIT [11:10] Qarb
        uint32_t DATM0                       :18;     ///<BIT [29:12] Datm0
        uint32_t HMB_DAB_RE                  :2;      ///<BIT [31:30] HMB_DAB_RE
    } b;
} CentMemRtc0_t;

/// @brief 0x5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DATM1                       :6;      ///<BIT [5:0] Datm1
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] RSVD2
        uint32_t PKTM                        :2;      ///<BIT [9:8] Pktm
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] RSVD1
        uint32_t PKTM1                       :2;      ///<BIT [17:16] Pktm1
        uint32_t RSVD_18_23                  :6;      ///<BIT [23:18] RSVD0
        uint32_t RDEXT                       :4;      ///<BIT [27:24] RdExt
        uint32_t WREXT                       :4;      ///<BIT [31:28] WrExt
    } b;
} CentMemRtc1_t;

/// @brief 0x60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CREG                        :1;      ///<BIT [0] Creg
        uint32_t RSVD_1                      :1;      ///<BIT [1] RSVD4
        uint32_t CSRM                        :2;      ///<BIT [3:2] Csrm
        uint32_t BSRM                        :1;      ///<BIT [4] Bsrm
        uint32_t QARB                        :1;      ///<BIT [5] Qarb
        uint32_t DATM                        :12;     ///<BIT [17:6] Datm
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] RSVD2
        uint32_t PKTM                        :1;      ///<BIT [20] Pktm
        uint32_t PKTM1                       :1;      ///<BIT [21] Pktm1
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] RSVD1
        uint32_t HWLL                        :2;      ///<BIT [25:24] Hwll
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] RSVD0
    } b;
} CentMemNce_t;

/// @brief 0x64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CREG                        :1;      ///<BIT [0] Creg
        uint32_t RSVD_1                      :1;      ///<BIT [1] RSVD4
        uint32_t CSRM                        :2;      ///<BIT [3:2] Csrm
        uint32_t BSRM                        :1;      ///<BIT [4] Bsrm
        uint32_t QARB                        :1;      ///<BIT [5] Qarb
        uint32_t DATM                        :12;     ///<BIT [17:6] Datm
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] RSVD2
        uint32_t PKTM                        :1;      ///<BIT [20] Pktm
        uint32_t PKTM1                       :1;      ///<BIT [21] Pktm1
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] RSVD1
        uint32_t HWLL                        :2;      ///<BIT [25:24] Hwll
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] RSVD0
    } b;
} CentMemNwrt_t;

/// @brief 0xB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT                      :4;      ///<BIT [3:0] Select
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVD
    } b;
} CentIntpInfoSel_t;

/// @brief 0xC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_SEL                      :12;     ///<BIT [11:0] CQ_SEL
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] RSVD
    } b;
} CentIntpCpu_t;

/// @brief 0xF0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LSB                         :16;     ///<BIT [15:0] Lsb
        uint32_t MSB                         :16;     ///<BIT [31:16] Msb
    } b;
} CentMonSel_t;

/// @brief 0x104
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t THRESHOLD                   :16;     ///<BIT [15:0] Threshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} CentFpgaTimer_t;

/// @brief 0x108
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LATENCY_EN                  :1;      ///<BIT [0] LATENCY_EN
        uint32_t TIMER_EN                    :1;      ///<BIT [1] TIMER_EN
        uint32_t TIMER_MODE                  :2;      ///<BIT [3:2] TIMER_MODE
        uint32_t INI_SCALE_VAL               :8;      ///<BIT [11:4] INI_SCALE_VAL
        uint32_t COUNTER_WR_EN               :1;      ///<BIT [12] COUNTER_WR_EN
        uint32_t SOFT_RST                    :1;      ///<BIT [13] SOFT_RST
        uint32_t NONSTOP                     :1;      ///<BIT [14] NONSTOP
        uint32_t COUNTER_UP                  :1;      ///<BIT [15] COUNTER_UP
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} CentMct_t;

/// @brief 0x110
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                          :1;      ///<BIT [0] Enable
        uint32_t PENDINGMODE                 :1;      ///<BIT [1] PendingMode
        uint32_t PENDINGOVERWRITE            :1;      ///<BIT [2] PendingOverwrite
        uint32_t RSVD_3_15                   :13;     ///<BIT [15:3] RSVD0
        uint32_t CIABMCNTTHRESHOLD           :9;      ///<BIT [24:16] CiabmCntThreshold
        uint32_t RSVD_25_31                  :7;      ///<BIT [31:25] RSVD1
    } b;
} CentPcieLnkCtrl_t;

/// @brief 0x114
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t XFERPENDING                 :2;      ///<BIT [1:0] XferPending
        uint32_t RSVD_2_15                   :14;     ///<BIT [15:2] RSVD1
        uint32_t CMDPENDING                  :1;      ///<BIT [16] CmdPending
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] RSVD
    } b;
} CentPcieLnkStatus_t;

/// @brief 0x118
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NUMCLK0                     :16;     ///<BIT [15:0] NumClk0
        uint32_t NUMCLK1                     :16;     ///<BIT [31:16] NumClk1
    } b;
} CentTimerCtrl2_t;

/// @brief 0x11C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NUMCLK0                     :16;     ///<BIT [15:0] NumClk0
        uint32_t NUMCLK1                     :16;     ///<BIT [31:16] NumClk1
    } b;
} CentTimer2Cnt_t;

typedef struct
{
    CentCfg_t centCfg;                                                      // 0x0 : CENT_CFG / CENT_CFG
    CentRstCtrl_t centRstCtrl;                                              // 0x4 : CENT_RST_CTRL / CENT_RST_CTRL
    CentTimerCtrl_t centTimerCtrl;                                          // 0x8 : CENT_TIMER_CTRL / CENT_TIMER_CTRL
    CentClkCtrl_t centClkCtrl;                                              // 0xC : CENT_CLK_CTRL / CENT_CLK_CTRL
    CentIntp_t centIntp;                                                    // 0x10 : CENT_INTP / CENT_INTP
    CentIntp1_t centIntp1;                                                  // 0x14 : CENT_INTP1 / CENT_INTP1
    uint8_t rsvd18[8];                                                      // 0x18 : rsvd_18 / rsvd_18
    CentIntpMskW1s_t centIntpMskW1s;                                        // 0x20 : CENT_INTP_MSK_W1S / CENT_INTP_MSK_W1S
    CentIntpMskW1c_t centIntpMskW1c;                                        // 0x24 : CENT_INTP_MSK_W1C / CENT_INTP_MSK_W1C
    CentIntp1MskW1s_t centIntp1MskW1s;                                      // 0x28 : CENT_INTP1_MSK_W1S / CENT_INTP1_MSK_W1S
    Cent1Intp1MskW1c_t cent1Intp1MskW1c;                                    // 0x2C : CENT_INTP1_MSK_W1C / CENT1_INTP1_MSK_W1C
    CentMemClkCtrl_t centMemClkCtrl;                                        // 0x30 : CENT_MEM_CLK_CTRL / CENT_MEM_CLK_CTRL
    CentMemExtCtrl_t centMemExtCtrl;                                        // 0x34 : CENT_MEM_EXT_CTRL / CENT_MEM_EXT_CTRL
    CentNvmeIpId_t centNvmeIpId;                                            // 0x38 : CENT_NVME_IP_ID / CENT_NVME_IP_ID
    uint8_t rsvd3c[4];                                                      // 0x3C : rsvd_3c / rsvd_3c
    CentMemPdwn_t centMemPdwn;                                              // 0x40 : CENT_MEM_PDWN / CENT_MEM_PDWN
    CentMemPdlvmc_t centMemPdlvmc;                                          // 0x44 : CENT_MEM_PDLVMC / CENT_MEM_PDLVMC
    CentMemPdfvssm_t centMemPdfvssm;                                        // 0x48 : CENT_MEM_PDFVSSM / CENT_MEM_PDFVSSM
    CentMemPd_t centMemPd;                                                  // 0x4C : CENT_MEM_PD / CENT_MEM_PD
    CentMemWtc0_t centMemWtc0;                                              // 0x50 : CENT_MEM_WTC0 / CENT_MEM_WTC0
    CentMemWtc1_t centMemWtc1;                                              // 0x54 : CENT_MEM_WTC1 / CENT_MEM_WTC1
    CentMemRtc0_t centMemRtc0;                                              // 0x58 : CENT_MEM_RTC0 / CENT_MEM_RTC0
    CentMemRtc1_t centMemRtc1;                                              // 0x5C : CENT_MEM_RTC1 / CENT_MEM_RTC1
    CentMemNce_t centMemNce;                                                // 0x60 : CENT_MEM_NCE / CENT_MEM_NCE
    CentMemNwrt_t centMemNwrt;                                              // 0x64 : CENT_MEM_NWRT / CENT_MEM_NWRT
    uint8_t rsvd68[8];                                                      // 0x68 : rsvd_68 / rsvd_68
    uint32_t centIntpCcenClr[2];                                            // 0x70 : CENT_INTP_CCEN_CLR0 / CENT_INTP_CCEN_CLR0
    uint8_t rsvd78[56];                                                     // 0x78 : rsvd_78 / rsvd_78
    CentIntpInfoSel_t centIntpInfoSel;                                      // 0xB0 : CENT_INTP_INFO_SEL / CENT_INTP_INFO_SEL
    uint32_t centIntpInfoData0Data;                                         // 0xB4 : CENT_INTP_INFO_DATA0 / CENT_INTP_INFO_DATA0
    uint32_t centIntpInfoData1Data;                                         // 0xB8 : CENT_INTP_INFO_DATA1 / CENT_INTP_INFO_DATA1
    uint32_t centIntpInfoData2Data;                                         // 0xBC : CENT_INTP_INFO_DATA2 / CENT_INTP_INFO_DATA2
    uint32_t centIntpInfoData3Data;                                         // 0xC0 : CENT_INTP_INFO_DATA3 / CENT_INTP_INFO_DATA3
    uint32_t centIntpInfoData4Data;                                         // 0xC4 : CENT_INTP_INFO_DATA4 / CENT_INTP_INFO_DATA4
    CentIntpCpu_t centIntpCpu[4];                                           // 0xC8 : CENT_INTP_CPU0 / CENT_INTP_CPU0
    uint8_t rsvdD8[8];                                                      // 0xD8 : rsvd_d8 / rsvd_d8
    uint32_t centMonData[4];                                                // 0xE0 : CENT_MON_DATA0 / CENT_MON_DATA0
    CentMonSel_t centMonSel;                                                // 0xF0 : CENT_MON_SEL / CENT_MON_SEL
    uint8_t rsvdF4[12];                                                     // 0xF4 : rsvd_f4 / rsvd_f4
    uint32_t centDeviceId;                                                  // 0x100 : CENT_DEVICE_ID / CENT_DEVICE_ID
    CentFpgaTimer_t centFpgaTimer;                                          // 0x104 : CENT_FPGA_TIMER / CENT_FPGA_TIMER
    CentMct_t centMct;                                                      // 0x108 : CENT_MCT / CENT_MCT
    uint32_t centMctTimerIniVal;                                            // 0x10C : CENT_MCT_TIMER_INI_VAL / CENT_MCT_TIMER_INI_VAL
    CentPcieLnkCtrl_t centPcieLnkCtrl;                                      // 0x110 : CENT_PCIE_LNK_CTRL / CENT_PCIE_LNK_CTRL
    CentPcieLnkStatus_t centPcieLnkStatus;                                  // 0x114 : CENT_PCIE_LNK_STATUS / CENT_PCIE_LNK_STATUS
    CentTimerCtrl2_t centTimerCtrl2;                                        // 0x118 : CENT_TIMER2_CTRL / CENT_TIMER_CTRL2
    CentTimer2Cnt_t centTimer2Cnt;                                          // 0x11C : CENT_TIMER2_CNT / CENT_TIMER2_CNT
    uint32_t centMctTimerCounter;                                           // 0x120 : CENT_MCT_TIMER_COUNTER / CENT_MCT_TIMER_COUNTER
} NvmeCent_t;

COMPILE_ASSERT(offsetof(NvmeCent_t,centCfg)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centRstCtrl)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centTimerCtrl)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centClkCtrl)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centIntp)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centIntp1)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centIntpMskW1s)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centIntpMskW1c)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centIntp1MskW1s)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,cent1Intp1MskW1c)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMemClkCtrl)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMemExtCtrl)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centNvmeIpId)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMemPdwn)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMemPdlvmc)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMemPdfvssm)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMemPd)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMemWtc0)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMemWtc1)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMemRtc0)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMemRtc1)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMemNce)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMemNwrt)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centIntpCcenClr)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centIntpInfoSel)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centIntpInfoData0Data)==0xB4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centIntpInfoData1Data)==0xB8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centIntpInfoData2Data)==0xBC,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centIntpInfoData3Data)==0xC0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centIntpInfoData4Data)==0xC4,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centIntpCpu)==0xC8,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMonData)==0xE0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMonSel)==0xF0,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centDeviceId)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centFpgaTimer)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMct)==0x108,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMctTimerIniVal)==0x10C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centPcieLnkCtrl)==0x110,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centPcieLnkStatus)==0x114,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centTimerCtrl2)==0x118,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centTimer2Cnt)==0x11C,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeCent_t,centMctTimerCounter)==0x120,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile NvmeCent_t rNvmeCent; ///< 0x15018000
extern volatile NvmeCent_t rNvmeCentFpp; ///< 0xF5018000
