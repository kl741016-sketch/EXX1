#pragma once
//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//
// Generated with Dullahan v1.4.2.8828bfa
//
//! @file
//! @brief  Registers
//!
//! Doc Version: INTERNAL
//=============================================================================
/// @cond HW_REG

#include <stddef.h>
#include <stdint.h>
#include "SharedStruct.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//MC_AUX Registers structure definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MEM_WADDRLSB2BITS           :2;      ///<BIT [1:0] MEM_WADDRlsb2bits
        uint32_t MEM_WADDR                   :5;      ///<BIT [6:2] MEM_WADDR
        uint32_t ACPDMA0_MEM_WADDR_RSVD      :25;     ///<BIT [31:7] acpdma0_MEM_WADDR_RSVD
    } b;
} Acpdma0MemWaddr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLR_MEM_CNTR_DIS            :1;      ///<BIT [0] CLR_MEM_CNTR_DIS
        uint32_t CLR_MEM_ADDR_DIS            :1;      ///<BIT [1] CLR_MEM_ADDR_DIS
        uint32_t ACPDMA0_CMD_CTRL_1_RSVD1    :14;     ///<BIT [15:2] acpdma0_CMD_CTRL_1_RSVD1
        uint32_t BUS_ERROR_INJECT            :6;      ///<BIT [21:16] bus_error_inject
        uint32_t ACPDMA0_CMD_CTRL_1_RSVD     :6;      ///<BIT [27:22] acpdma0_CMD_CTRL_1_RSVD
        uint32_t DEBUG_QUALIFIER             :4;      ///<BIT [31:28] debug_qualifier
    } b;
} Acpdma0CmdCtrl1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DMA_STATE                   :16;     ///<BIT [15:0] DMA_STATE
        uint32_t ACPDMA0_CMD_STAT_1_RSVD     :16;     ///<BIT [31:16] acpdma0_CMD_STAT_1_RSVD
    } b;
} Acpdma0CmdStat1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACPDMA0_TCM_CNTR_RSVD2      :2;      ///<BIT [1:0] acpdma0_TCM_CNTR_RSVD2
        uint32_t TCM_CNTR                    :14;     ///<BIT [15:2] TCM_CNTR
        uint32_t ACPDMA0_TCM_CNTR_RSVD1      :16;     ///<BIT [31:16] acpdma0_TCM_CNTR_RSVD1
    } b;
} Acpdma0TcmCntr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACPDMA0_XFR_CNT_RSVD2       :2;      ///<BIT [1:0] acpdma0_XFR_CNT_RSVD2
        uint32_t XFR_CNT                     :14;     ///<BIT [15:2] XFR_CNT
        uint32_t ACPDMA0_XFR_CNT_RSVD1       :16;     ///<BIT [31:16] acpdma0_XFR_CNT_RSVD1
    } b;
} Acpdma0XfrCnt_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACPDMA0_ACP_CNTR_RSVD2      :2;      ///<BIT [1:0] acpdma0_ACP_CNTR_RSVD2
        uint32_t ACP_CNTR                    :14;     ///<BIT [15:2] ACP_CNTR
        uint32_t ACPDMA0_ACP_CNTR_RSVD1      :16;     ///<BIT [31:16] acpdma0_ACP_CNTR_RSVD1
    } b;
} Acpdma0AcpCntr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACP_STATE                   :8;      ///<BIT [7:0] ACP_STATE
        uint32_t TCM_STATE                   :8;      ///<BIT [15:8] TCM_STATE
        uint32_t NVM_STATE                   :8;      ///<BIT [23:16] NVM_STATE
        uint32_t ACPDMA0_CMD_STAT_2_RSVD     :8;      ///<BIT [31:24] acpdma0_CMD_STAT_2_RSVD
    } b;
} Acpdma0CmdStat2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACK_STATUS                  :4;      ///<BIT [3:0] ACK_STATUS
        uint32_t ACPDMA0_CMD_STAT_0_RSVD2    :2;      ///<BIT [5:4] acpdma0_CMD_STAT_0_RSVD2
        uint32_t DMA_BSY                     :1;      ///<BIT [6] DMA_BSY
        uint32_t DMA_CMPLT                   :1;      ///<BIT [7] DMA_CMPLT
        uint32_t ACPDMA0_CMD_STAT_0_RSVD1    :8;      ///<BIT [15:8] acpdma0_CMD_STAT_0_RSVD1
        uint32_t ACP_STATUS                  :4;      ///<BIT [19:16] ACP_STATUS
        uint32_t TCM_STATUS                  :4;      ///<BIT [23:20] TCM_STATUS
        uint32_t NVM_STATUS                  :4;      ///<BIT [27:24] NVM_STATUS
        uint32_t ACPDMA0_CMD_STAT_0_RSVD0    :4;      ///<BIT [31:28] acpdma0_CMD_STAT_0_RSVD0
    } b;
} Acpdma0CmdStat0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACP_MAX_WBURST              :13;     ///<BIT [12:0] ACP_MAX_WBURST
        uint32_t ACPDMA0_AXI_CFG_0_RSVD2     :3;      ///<BIT [15:13] acpdma0_AXI_CFG_0_RSVD2
        uint32_t ACP_MAX_WBEATS              :5;      ///<BIT [20:16] ACP_MAX_WBEATS
        uint32_t ACPDMA0_AXI_CFG_0_RSVD1     :11;     ///<BIT [31:21] acpdma0_AXI_CFG_0_RSVD1
    } b;
} Acpdma0AxiCfg0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACP_ARBURST                 :2;      ///<BIT [1:0] ACP_ARBURST
        uint32_t ACP_ARLOCK                  :2;      ///<BIT [3:2] ACP_ARLOCK
        uint32_t ACP_ARPROT                  :3;      ///<BIT [6:4] ACP_ARPROT
        uint32_t ACPDMA0_AXI_CFG_2_RSVD1     :1;      ///<BIT [7] acpdma0_AXI_CFG_2_RSVD1
        uint32_t ACP_ARCACHE                 :4;      ///<BIT [11:8] ACP_ARCACHE
        uint32_t ACP_ARUSER                  :4;      ///<BIT [15:12] ACP_ARUSER
        uint32_t ACP_AWBURST                 :2;      ///<BIT [17:16] ACP_AWBURST
        uint32_t ACP_AWLOCK                  :2;      ///<BIT [19:18] ACP_AWLOCK
        uint32_t ACP_AWPROT                  :3;      ///<BIT [22:20] ACP_AWPROT
        uint32_t ACPDMA0_AXI_CFG_2_RSVD      :1;      ///<BIT [23] acpdma0_AXI_CFG_2_RSVD
        uint32_t ACP_AWCACHE                 :4;      ///<BIT [27:24] ACP_AWCACHE
        uint32_t ACP_AWUSER                  :4;      ///<BIT [31:28] ACP_AWUSER
    } b;
} Acpdma0AxiCfg2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REQ_FUNC                    :5;      ///<BIT [4:0] REQ_FUNC
        uint32_t ACP_SEL                     :1;      ///<BIT [5] ACP_SEL
        uint32_t ACPDMA0_CMD_CTRL_0_RSVD4    :1;      ///<BIT [6] acpdma0_CMD_CTRL_0_RSVD4
        uint32_t REQ                         :1;      ///<BIT [7] REQ
        uint32_t ACPDMA0_CMD_CTRL_0_RSVD3    :8;      ///<BIT [15:8] acpdma0_CMD_CTRL_0_RSVD3
        uint32_t CLR_ACP                     :1;      ///<BIT [16] CLR_ACP
        uint32_t CLR_TCM                     :1;      ///<BIT [17] CLR_TCM
        uint32_t CLR_NVM                     :1;      ///<BIT [18] CLR_NVM
        uint32_t ACPDMA0_CMD_CTRL_0_RSVD2    :5;      ///<BIT [23:19] acpdma0_CMD_CTRL_0_RSVD2
        uint32_t ACP_SM_RST                  :1;      ///<BIT [24] ACP_SM_RST
        uint32_t TCM_SM_RST                  :1;      ///<BIT [25] TCM_SM_RST
        uint32_t NVM_SM_RST                  :1;      ///<BIT [26] NVM_SM_RST
        uint32_t ACPDMA0_CMD_CTRL_0_RSVD1    :1;      ///<BIT [27] acpdma0_CMD_CTRL_0_RSVD1
        uint32_t DMA_SM_RST                  :1;      ///<BIT [28] DMA_SM_RST
        uint32_t MC_ACP_RESET                :1;      ///<BIT [29] MC_ACP_RESET
        uint32_t ACPDMA0_CMD_CTRL_0_RSVD0    :2;      ///<BIT [31:30] acpdma0_CMD_CTRL_0_RSVD0
    } b;
} Acpdma0CmdCtrl0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACPDMA0_MEM_CNTR_RSVD2      :2;      ///<BIT [1:0] acpdma0_MEM_CNTR_RSVD2
        uint32_t MEM_CNTR                    :14;     ///<BIT [15:2] MEM_CNTR
        uint32_t ACPDMA0_MEM_CNTR_RSVD1      :16;     ///<BIT [31:16] acpdma0_MEM_CNTR_RSVD1
    } b;
} Acpdma0MemCntr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MEM_RADDRLSB2BITS           :2;      ///<BIT [1:0] MEM_RADDRlsb2bits
        uint32_t MEM_RADDR                   :5;      ///<BIT [6:2] MEM_RADDR
        uint32_t ACPDMA0_MEM_RADDR_RSVD      :25;     ///<BIT [31:7] acpdma0_MEM_RADDR_RSVD
    } b;
} Acpdma0MemRaddr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACPDMA0_NVM_CNTR_RSVD2      :2;      ///<BIT [1:0] acpdma0_NVM_CNTR_RSVD2
        uint32_t NVM_CNTR                    :14;     ///<BIT [15:2] NVM_CNTR
        uint32_t ACPDMA0_NVM_CNTR_RSVD1      :16;     ///<BIT [31:16] acpdma0_NVM_CNTR_RSVD1
    } b;
} Acpdma0NvmCntr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TCM_BURST                   :3;      ///<BIT [2:0] TCM_BURST
        uint32_t TCM_MASTLOCK                :1;      ///<BIT [3] TCM_MASTLOCK
        uint32_t TCM_PROT                    :4;      ///<BIT [7:4] TCM_PROT
        uint32_t NVM_BURST                   :3;      ///<BIT [10:8] NVM_BURST
        uint32_t NVM_MASTLOCK                :1;      ///<BIT [11] NVM_MASTLOCK
        uint32_t NVM_PROT                    :4;      ///<BIT [15:12] NVM_PROT
        uint32_t ACPDMA0_AHB_CTRL_RSVD       :16;     ///<BIT [31:16] acpdma0_AHB_CTRL_RSVD
    } b;
} Acpdma0AhbCtrl_t;

typedef struct
{
    Acpdma0AxiCfg0_t acpdma0AxiCfg0[2];                                     // 0x0 : acpdma0_AXI_CFG_0 / acpdma0_AXI_CFG_0
    Acpdma0CmdCtrl0_t acpdma0CmdCtrl0;                                      // 0x8 : acpdma0_CMD_CTRL_0 / acpdma0_CMD_CTRL_0
    Acpdma0CmdCtrl1_t acpdma0CmdCtrl1;                                      // 0xC : acpdma0_CMD_CTRL_1 / acpdma0_CMD_CTRL_1
    Acpdma0CmdStat0_t acpdma0CmdStat0;                                      // 0x10 : acpdma0_CMD_STAT_0 / acpdma0_CMD_STAT_0
    Acpdma0CmdStat1_t acpdma0CmdStat1;                                      // 0x14 : acpdma0_CMD_STAT_1 / acpdma0_CMD_STAT_1
    Acpdma0CmdStat2_t acpdma0CmdStat2;                                      // 0x18 : acpdma0_CMD_STAT_2 / acpdma0_CMD_STAT_2
    Acpdma0AhbCtrl_t acpdma0AhbCtrl;                                        // 0x1C : acpdma0_AHB_CTRL / acpdma0_AHB_CTRL
    Acpdma0AxiCfg2_t acpdma0AxiCfg2;                                        // 0x20 : acpdma0_AXI_CFG_2 / acpdma0_AXI_CFG_2
    uint8_t rsvd24[4];                                                      // 0x24 : rsvd_24 / rsvd_24
    Acpdma0MemWaddr_t acpdma0MemWaddr;                                      // 0x28 : acpdma0_MEM_WADDR / acpdma0_MEM_WADDR
    Acpdma0MemRaddr_t acpdma0MemRaddr;                                      // 0x2C : acpdma0_MEM_RADDR / acpdma0_MEM_RADDR
    Acpdma0MemCntr_t acpdma0MemCntr;                                        // 0x30 : acpdma0_MEM_CNTR / acpdma0_MEM_CNTR
    Acpdma0XfrCnt_t acpdma0XfrCnt;                                          // 0x34 : acpdma0_XFR_CNT / acpdma0_XFR_CNT
    Acpdma0TcmCntr_t acpdma0TcmCntr;                                        // 0x38 : acpdma0_TCM_CNTR / acpdma0_TCM_CNTR
    Acpdma0NvmCntr_t acpdma0NvmCntr;                                        // 0x3C : acpdma0_NVM_CNTR / acpdma0_NVM_CNTR
    Acpdma0AcpCntr_t acpdma0AcpCntr;                                        // 0x40 : acpdma0_ACP_CNTR / acpdma0_ACP_CNTR
    uint32_t acpdma0TcmAddrTcmAddr;                                         // 0x44 : acpdma0_TCM_ADDR / acpdma0_TCM_ADDR
    uint32_t acpdma0NvmAddrNvmAddr;                                         // 0x48 : acpdma0_NVM_ADDR / acpdma0_NVM_ADDR
    uint32_t acpdma0AcpAddrAcpAddr;                                         // 0x4C : acpdma0_ACP_ADDR / acpdma0_ACP_ADDR
    uint8_t rsvd50[48];                                                     // 0x50 : rsvd_50 / rsvd_50
    uint32_t acpdma0Mem0MemData;                                            // 0x80 : acpdma0_MEM_0 / acpdma0_MEM_0
    uint32_t acpdma0Mem1MemData;                                            // 0x84 : acpdma0_MEM_1 / acpdma0_MEM_1
    uint32_t acpdma0Mem2MemData;                                            // 0x88 : acpdma0_MEM_2 / acpdma0_MEM_2
    uint32_t acpdma0Mem3MemData;                                            // 0x8C : acpdma0_MEM_3 / acpdma0_MEM_3
    uint32_t acpdma0Mem4MemData;                                            // 0x90 : acpdma0_MEM_4 / acpdma0_MEM_4
    uint32_t acpdma0Mem5MemData;                                            // 0x94 : acpdma0_MEM_5 / acpdma0_MEM_5
    uint32_t acpdma0Mem6MemData;                                            // 0x98 : acpdma0_MEM_6 / acpdma0_MEM_6
    uint32_t acpdma0Mem7MemData;                                            // 0x9C : acpdma0_MEM_7 / acpdma0_MEM_7
    uint32_t acpdma0Mem8MemData;                                            // 0xA0 : acpdma0_MEM_8 / acpdma0_MEM_8
    uint32_t acpdma0Mem9MemData;                                            // 0xA4 : acpdma0_MEM_9 / acpdma0_MEM_9
    uint32_t acpdma0Mem10MemData;                                           // 0xA8 : acpdma0_MEM_10 / acpdma0_MEM_10
    uint32_t acpdma0Mem11MemData;                                           // 0xAC : acpdma0_MEM_11 / acpdma0_MEM_11
    uint32_t acpdma0Mem12MemData;                                           // 0xB0 : acpdma0_MEM_12 / acpdma0_MEM_12
    uint32_t acpdma0Mem13MemData;                                           // 0xB4 : acpdma0_MEM_13 / acpdma0_MEM_13
    uint32_t acpdma0Mem14MemData;                                           // 0xB8 : acpdma0_MEM_14 / acpdma0_MEM_14
    uint32_t acpdma0Mem15MemData;                                           // 0xBC : acpdma0_MEM_15 / acpdma0_MEM_15
    uint32_t acpdma0Mem16MemData;                                           // 0xC0 : acpdma0_MEM_16 / acpdma0_MEM_16
    uint32_t acpdma0Mem17MemData;                                           // 0xC4 : acpdma0_MEM_17 / acpdma0_MEM_17
    uint32_t acpdma0Mem18MemData;                                           // 0xC8 : acpdma0_MEM_18 / acpdma0_MEM_18
    uint32_t acpdma0Mem19MemData;                                           // 0xCC : acpdma0_MEM_19 / acpdma0_MEM_19
    uint32_t acpdma0Mem20MemData;                                           // 0xD0 : acpdma0_MEM_20 / acpdma0_MEM_20
    uint32_t acpdma0Mem21MemData;                                           // 0xD4 : acpdma0_MEM_21 / acpdma0_MEM_21
    uint32_t acpdma0Mem22MemData;                                           // 0xD8 : acpdma0_MEM_22 / acpdma0_MEM_22
    uint32_t acpdma0Mem23MemData;                                           // 0xDC : acpdma0_MEM_23 / acpdma0_MEM_23
    uint32_t acpdma0Mem24MemData;                                           // 0xE0 : acpdma0_MEM_24 / acpdma0_MEM_24
    uint32_t acpdma0Mem25MemData;                                           // 0xE4 : acpdma0_MEM_25 / acpdma0_MEM_25
    uint32_t acpdma0Mem26MemData;                                           // 0xE8 : acpdma0_MEM_26 / acpdma0_MEM_26
    uint32_t acpdma0Mem27MemData;                                           // 0xEC : acpdma0_MEM_27 / acpdma0_MEM_27
    uint32_t acpdma0Mem28MemData;                                           // 0xF0 : acpdma0_MEM_28 / acpdma0_MEM_28
    uint32_t acpdma0Mem29MemData;                                           // 0xF4 : acpdma0_MEM_29 / acpdma0_MEM_29
    uint32_t acpdma0Mem30MemData;                                           // 0xF8 : acpdma0_MEM_30 / acpdma0_MEM_30
    uint32_t acpdma0Mem31MemData;                                           // 0xFC : acpdma0_MEM_31 / acpdma0_MEM_31
    uint8_t rsvd100[261888];                                                // 0x100 : rsvd_100 / rsvd_100
    Acpdma0AxiCfg0_t acpdma1AxiCfg0[2];                                     // 0x40000 : acpdma1_AXI_CFG_0 / acpdma1_AXI_CFG_0
    Acpdma0CmdCtrl0_t acpdma1CmdCtrl0;                                      // 0x40008 : acpdma1_CMD_CTRL_0 / acpdma1_CMD_CTRL_0
    Acpdma0CmdCtrl1_t acpdma1CmdCtrl1;                                      // 0x4000C : acpdma1_CMD_CTRL_1 / acpdma1_CMD_CTRL_1
    Acpdma0CmdStat0_t acpdma1CmdStat0;                                      // 0x40010 : acpdma1_CMD_STAT_0 / acpdma1_CMD_STAT_0
    Acpdma0CmdStat1_t acpdma1CmdStat1;                                      // 0x40014 : acpdma1_CMD_STAT_1 / acpdma1_CMD_STAT_1
    Acpdma0CmdStat2_t acpdma1CmdStat2;                                      // 0x40018 : acpdma1_CMD_STAT_2 / acpdma1_CMD_STAT_2
    Acpdma0AhbCtrl_t acpdma1AhbCtrl;                                        // 0x4001C : acpdma1_AHB_CTRL / acpdma1_AHB_CTRL
    Acpdma0AxiCfg2_t acpdma1AxiCfg2;                                        // 0x40020 : acpdma1_AXI_CFG_2 / acpdma1_AXI_CFG_2
    uint8_t rsvd40024[4];                                                   // 0x40024 : rsvd_40024 / rsvd_40024
    Acpdma0MemWaddr_t acpdma1MemWaddr;                                      // 0x40028 : acpdma1_MEM_WADDR / acpdma1_MEM_WADDR
    Acpdma0MemRaddr_t acpdma1MemRaddr;                                      // 0x4002C : acpdma1_MEM_RADDR / acpdma1_MEM_RADDR
    Acpdma0MemCntr_t acpdma1MemCntr;                                        // 0x40030 : acpdma1_MEM_CNTR / acpdma1_MEM_CNTR
    Acpdma0XfrCnt_t acpdma1XfrCnt;                                          // 0x40034 : acpdma1_XFR_CNT / acpdma1_XFR_CNT
    Acpdma0TcmCntr_t acpdma1TcmCntr;                                        // 0x40038 : acpdma1_TCM_CNTR / acpdma1_TCM_CNTR
    Acpdma0NvmCntr_t acpdma1NvmCntr;                                        // 0x4003C : acpdma1_NVM_CNTR / acpdma1_NVM_CNTR
    Acpdma0AcpCntr_t acpdma1AcpCntr;                                        // 0x40040 : acpdma1_ACP_CNTR / acpdma1_ACP_CNTR
    uint32_t acpdma1TcmAddrTcmAddr;                                         // 0x40044 : acpdma1_TCM_ADDR / acpdma1_TCM_ADDR
    uint32_t acpdma1NvmAddrNvmAddr;                                         // 0x40048 : acpdma1_NVM_ADDR / acpdma1_NVM_ADDR
    uint32_t acpdma1AcpAddrAcpAddr;                                         // 0x4004C : acpdma1_ACP_ADDR / acpdma1_ACP_ADDR
    uint8_t rsvd40050[48];                                                  // 0x40050 : rsvd_40050 / rsvd_40050
    uint32_t acpdma1Mem0MemData;                                            // 0x40080 : acpdma1_MEM_0 / acpdma1_MEM_0
    uint32_t acpdma1Mem1MemData;                                            // 0x40084 : acpdma1_MEM_1 / acpdma1_MEM_1
    uint32_t acpdma1Mem2MemData;                                            // 0x40088 : acpdma1_MEM_2 / acpdma1_MEM_2
    uint32_t acpdma1Mem3MemData;                                            // 0x4008C : acpdma1_MEM_3 / acpdma1_MEM_3
    uint32_t acpdma1Mem4MemData;                                            // 0x40090 : acpdma1_MEM_4 / acpdma1_MEM_4
    uint32_t acpdma1Mem5MemData;                                            // 0x40094 : acpdma1_MEM_5 / acpdma1_MEM_5
    uint32_t acpdma1Mem6MemData;                                            // 0x40098 : acpdma1_MEM_6 / acpdma1_MEM_6
    uint32_t acpdma1Mem7MemData;                                            // 0x4009C : acpdma1_MEM_7 / acpdma1_MEM_7
    uint32_t acpdma1Mem8MemData;                                            // 0x400A0 : acpdma1_MEM_8 / acpdma1_MEM_8
    uint32_t acpdma1Mem9MemData;                                            // 0x400A4 : acpdma1_MEM_9 / acpdma1_MEM_9
    uint32_t acpdma1Mem10MemData;                                           // 0x400A8 : acpdma1_MEM_10 / acpdma1_MEM_10
    uint32_t acpdma1Mem11MemData;                                           // 0x400AC : acpdma1_MEM_11 / acpdma1_MEM_11
    uint32_t acpdma1Mem12MemData;                                           // 0x400B0 : acpdma1_MEM_12 / acpdma1_MEM_12
    uint32_t acpdma1Mem13MemData;                                           // 0x400B4 : acpdma1_MEM_13 / acpdma1_MEM_13
    uint32_t acpdma1Mem14MemData;                                           // 0x400B8 : acpdma1_MEM_14 / acpdma1_MEM_14
    uint32_t acpdma1Mem15MemData;                                           // 0x400BC : acpdma1_MEM_15 / acpdma1_MEM_15
    uint32_t acpdma1Mem16MemData;                                           // 0x400C0 : acpdma1_MEM_16 / acpdma1_MEM_16
    uint32_t acpdma1Mem17MemData;                                           // 0x400C4 : acpdma1_MEM_17 / acpdma1_MEM_17
    uint32_t acpdma1Mem18MemData;                                           // 0x400C8 : acpdma1_MEM_18 / acpdma1_MEM_18
    uint32_t acpdma1Mem19MemData;                                           // 0x400CC : acpdma1_MEM_19 / acpdma1_MEM_19
    uint32_t acpdma1Mem20MemData;                                           // 0x400D0 : acpdma1_MEM_20 / acpdma1_MEM_20
    uint32_t acpdma1Mem21MemData;                                           // 0x400D4 : acpdma1_MEM_21 / acpdma1_MEM_21
    uint32_t acpdma1Mem22MemData;                                           // 0x400D8 : acpdma1_MEM_22 / acpdma1_MEM_22
    uint32_t acpdma1Mem23MemData;                                           // 0x400DC : acpdma1_MEM_23 / acpdma1_MEM_23
    uint32_t acpdma1Mem24MemData;                                           // 0x400E0 : acpdma1_MEM_24 / acpdma1_MEM_24
    uint32_t acpdma1Mem25MemData;                                           // 0x400E4 : acpdma1_MEM_25 / acpdma1_MEM_25
    uint32_t acpdma1Mem26MemData;                                           // 0x400E8 : acpdma1_MEM_26 / acpdma1_MEM_26
    uint32_t acpdma1Mem27MemData;                                           // 0x400EC : acpdma1_MEM_27 / acpdma1_MEM_27
    uint32_t acpdma1Mem28MemData;                                           // 0x400F0 : acpdma1_MEM_28 / acpdma1_MEM_28
    uint32_t acpdma1Mem29MemData;                                           // 0x400F4 : acpdma1_MEM_29 / acpdma1_MEM_29
    uint32_t acpdma1Mem30MemData;                                           // 0x400F8 : acpdma1_MEM_30 / acpdma1_MEM_30
    uint32_t acpdma1Mem31MemData;                                           // 0x400FC : acpdma1_MEM_31 / acpdma1_MEM_31
} McAux_t;

COMPILE_ASSERT(offsetof(McAux_t,acpdma0TcmAddrTcmAddr)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0NvmAddrNvmAddr)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0AcpAddrAcpAddr)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem0MemData)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem1MemData)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem2MemData)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem3MemData)==0x8C,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem4MemData)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem5MemData)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem6MemData)==0x98,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem7MemData)==0x9C,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem8MemData)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem9MemData)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem10MemData)==0xA8,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem11MemData)==0xAC,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem12MemData)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem13MemData)==0xB4,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem14MemData)==0xB8,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem15MemData)==0xBC,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem16MemData)==0xC0,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem17MemData)==0xC4,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem18MemData)==0xC8,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem19MemData)==0xCC,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem20MemData)==0xD0,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem21MemData)==0xD4,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem22MemData)==0xD8,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem23MemData)==0xDC,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem24MemData)==0xE0,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem25MemData)==0xE4,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem26MemData)==0xE8,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem27MemData)==0xEC,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem28MemData)==0xF0,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem29MemData)==0xF4,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem30MemData)==0xF8,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma0Mem31MemData)==0xFC,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1TcmAddrTcmAddr)==0x40044,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1NvmAddrNvmAddr)==0x40048,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1AcpAddrAcpAddr)==0x4004C,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem0MemData)==0x40080,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem1MemData)==0x40084,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem2MemData)==0x40088,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem3MemData)==0x4008C,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem4MemData)==0x40090,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem5MemData)==0x40094,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem6MemData)==0x40098,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem7MemData)==0x4009C,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem8MemData)==0x400A0,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem9MemData)==0x400A4,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem10MemData)==0x400A8,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem11MemData)==0x400AC,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem12MemData)==0x400B0,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem13MemData)==0x400B4,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem14MemData)==0x400B8,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem15MemData)==0x400BC,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem16MemData)==0x400C0,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem17MemData)==0x400C4,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem18MemData)==0x400C8,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem19MemData)==0x400CC,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem20MemData)==0x400D0,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem21MemData)==0x400D4,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem22MemData)==0x400D8,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem23MemData)==0x400DC,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem24MemData)==0x400E0,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem25MemData)==0x400E4,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem26MemData)==0x400E8,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem27MemData)==0x400EC,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem28MemData)==0x400F0,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem29MemData)==0x400F4,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem30MemData)==0x400F8,"check register structure offset");
COMPILE_ASSERT(offsetof(McAux_t,acpdma1Mem31MemData)==0x400FC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile McAux_t rMcAux0; ///< 0xE3140000
extern volatile McAux_t rMcAux1; ///< 0xE3240000
