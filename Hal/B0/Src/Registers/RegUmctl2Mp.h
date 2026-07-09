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
//! @brief UMCTL2_MP Registers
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

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WQOS_MAP_TIMEOUT1           :11;     ///<BIT [10:0] wqos_map_timeout1
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] Reserved
        uint32_t WQOS_MAP_TIMEOUT2           :11;     ///<BIT [26:16] wqos_map_timeout2
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] Reserved
    } b;
} Pcfgwqos10_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WQOS_MAP_LEVEL1             :4;      ///<BIT [3:0] wqos_map_level1
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] Reserved
        uint32_t WQOS_MAP_LEVEL2             :4;      ///<BIT [11:8] wqos_map_level2
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] Reserved
        uint32_t WQOS_MAP_REGION0            :2;      ///<BIT [17:16] wqos_map_region0
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] Reserved
        uint32_t WQOS_MAP_REGION1            :2;      ///<BIT [21:20] wqos_map_region1
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] Reserved
        uint32_t WQOS_MAP_REGION2            :2;      ///<BIT [25:24] wqos_map_region2
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] Reserved
    } b;
} Pcfgwqos00_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WR_PORT_PRIORITY            :10;     ///<BIT [9:0] wr_port_priority
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] Reserved
        uint32_t WR_PORT_AGING_EN            :1;      ///<BIT [12] wr_port_aging_en
        uint32_t WR_PORT_URGENT_EN           :1;      ///<BIT [13] wr_port_urgent_en
        uint32_t WR_PORT_PAGEMATCH_EN        :1;      ///<BIT [14] wr_port_pagematch_en
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] Reserved
    } b;
} Pcfgw0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RD_PORT_PRIORITY            :10;     ///<BIT [9:0] rd_port_priority
        uint32_t RSVD_10_11                  :2;      ///<BIT [11:10] Reserved
        uint32_t RD_PORT_AGING_EN            :1;      ///<BIT [12] rd_port_aging_en
        uint32_t RD_PORT_URGENT_EN           :1;      ///<BIT [13] rd_port_urgent_en
        uint32_t RD_PORT_PAGEMATCH_EN        :1;      ///<BIT [14] rd_port_pagematch_en
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] Reserved
    } b;
} Pcfgr0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RQOS_MAP_TIMEOUTB           :11;     ///<BIT [10:0] rqos_map_timeoutb
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] Reserved
        uint32_t RQOS_MAP_TIMEOUTR           :11;     ///<BIT [26:16] rqos_map_timeoutr
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] Reserved
    } b;
} Pcfgqos10_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PORT_EN                     :1;      ///<BIT [0] port_en
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] Reserved
    } b;
} Pctrl0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RQOS_MAP_LEVEL1             :4;      ///<BIT [3:0] rqos_map_level1
        uint32_t RSVD_4_15                   :12;     ///<BIT [15:4] Reserved
        uint32_t RQOS_MAP_REGION0            :2;      ///<BIT [17:16] rqos_map_region0
        uint32_t RSVD_18_19                  :2;      ///<BIT [19:18] Reserved
        uint32_t RQOS_MAP_REGION1            :2;      ///<BIT [21:20] rqos_map_region1
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] Reserved
    } b;
} Pcfgqos00_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RD_PORT_BUSY_0              :1;      ///<BIT [0] rd_port_busy_0
        uint32_t RD_PORT_BUSY_1              :1;      ///<BIT [1] rd_port_busy_1
        uint32_t RD_PORT_BUSY_2              :1;      ///<BIT [2] rd_port_busy_2
        uint32_t RD_PORT_BUSY_3              :1;      ///<BIT [3] rd_port_busy_3
        uint32_t RD_PORT_BUSY_4              :1;      ///<BIT [4] rd_port_busy_4
        uint32_t RD_PORT_BUSY_5              :1;      ///<BIT [5] rd_port_busy_5
        uint32_t RSVD_6_15                   :10;     ///<BIT [15:6] Reserved
        uint32_t WR_PORT_BUSY_0              :1;      ///<BIT [16] wr_port_busy_0
        uint32_t WR_PORT_BUSY_1              :1;      ///<BIT [17] wr_port_busy_1
        uint32_t WR_PORT_BUSY_2              :1;      ///<BIT [18] wr_port_busy_2
        uint32_t WR_PORT_BUSY_3              :1;      ///<BIT [19] wr_port_busy_3
        uint32_t WR_PORT_BUSY_4              :1;      ///<BIT [20] wr_port_busy_4
        uint32_t WR_PORT_BUSY_5              :1;      ///<BIT [21] wr_port_busy_5
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] Reserved
    } b;
} Pstat_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GO2CRITICAL_EN              :1;      ///<BIT [0] go2critical_en
        uint32_t RSVD_1_3                    :3;      ///<BIT [3:1] Reserved
        uint32_t PAGEMATCH_LIMIT             :1;      ///<BIT [4] pagematch_limit
        uint32_t RSVD_5_7                    :3;      ///<BIT [7:5] Reserved
        uint32_t BL_EXP_MODE                 :1;      ///<BIT [8] bl_exp_mode
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] Reserved
    } b;
} Pccfg_t;

typedef struct
{
    Pstat_t pstat;                                                          // 0x0 : PSTAT / PSTAT
    Pccfg_t pccfg;                                                          // 0x4 : PCCFG / PCCFG
    Pcfgr0_t pcfgr0;                                                        // 0x8 : PCFGR_0 / PCFGR_0
    Pcfgw0_t pcfgw0;                                                        // 0xC : PCFGW_0 / PCFGW_0
    uint8_t rsvd10[132];                                                    // 0x10 : rsvd_10 / rsvd_10
    Pctrl0_t pctrl0;                                                        // 0x94 : PCTRL_0 / PCTRL_0
    Pcfgqos00_t pcfgqos00;                                                  // 0x98 : PCFGQOS0_0 / PCFGQOS0_0
    Pcfgqos10_t pcfgqos10;                                                  // 0x9C : PCFGQOS1_0 / PCFGQOS1_0
    Pcfgwqos00_t pcfgwqos00;                                                // 0xA0 : PCFGWQOS0_0 / PCFGWQOS0_0
    Pcfgwqos10_t pcfgwqos10;                                                // 0xA4 : PCFGWQOS1_0 / PCFGWQOS1_0
    uint8_t rsvdA8[16];                                                     // 0xA8 : rsvd_a8 / rsvd_a8
    Pcfgr0_t pcfgr1;                                                        // 0xB8 : PCFGR_1 / PCFGR_1
    Pcfgw0_t pcfgw1;                                                        // 0xBC : PCFGW_1 / PCFGW_1
    uint8_t rsvdC0[132];                                                    // 0xC0 : rsvd_c0 / rsvd_c0
    Pctrl0_t pctrl1;                                                        // 0x144 : PCTRL_1 / PCTRL_1
    Pcfgqos00_t pcfgqos01;                                                  // 0x148 : PCFGQOS0_1 / PCFGQOS0_1
    Pcfgqos10_t pcfgqos11;                                                  // 0x14C : PCFGQOS1_1 / PCFGQOS1_1
    Pcfgwqos00_t pcfgwqos01;                                                // 0x150 : PCFGWQOS0_1 / PCFGWQOS0_1
    Pcfgwqos10_t pcfgwqos11;                                                // 0x154 : PCFGWQOS1_1 / PCFGWQOS1_1
    uint8_t rsvd158[16];                                                    // 0x158 : rsvd_158 / rsvd_158
    Pcfgr0_t pcfgr2;                                                        // 0x168 : PCFGR_2 / PCFGR_2
    Pcfgw0_t pcfgw2;                                                        // 0x16C : PCFGW_2 / PCFGW_2
    uint8_t rsvd170[132];                                                   // 0x170 : rsvd_170 / rsvd_170
    Pctrl0_t pctrl2;                                                        // 0x1F4 : PCTRL_2 / PCTRL_2
    Pcfgqos00_t pcfgqos02;                                                  // 0x1F8 : PCFGQOS0_2 / PCFGQOS0_2
    Pcfgqos10_t pcfgqos12;                                                  // 0x1FC : PCFGQOS1_2 / PCFGQOS1_2
    Pcfgwqos00_t pcfgwqos02;                                                // 0x200 : PCFGWQOS0_2 / PCFGWQOS0_2
    Pcfgwqos10_t pcfgwqos12;                                                // 0x204 : PCFGWQOS1_2 / PCFGWQOS1_2
    uint8_t rsvd208[16];                                                    // 0x208 : rsvd_208 / rsvd_208
    Pcfgr0_t pcfgr3;                                                        // 0x218 : PCFGR_3 / PCFGR_3
    Pcfgw0_t pcfgw3;                                                        // 0x21C : PCFGW_3 / PCFGW_3
    uint8_t rsvd220[132];                                                   // 0x220 : rsvd_220 / rsvd_220
    Pctrl0_t pctrl3;                                                        // 0x2A4 : PCTRL_3 / PCTRL_3
    Pcfgqos00_t pcfgqos03;                                                  // 0x2A8 : PCFGQOS0_3 / PCFGQOS0_3
    Pcfgqos10_t pcfgqos13;                                                  // 0x2AC : PCFGQOS1_3 / PCFGQOS1_3
    Pcfgwqos00_t pcfgwqos03;                                                // 0x2B0 : PCFGWQOS0_3 / PCFGWQOS0_3
    Pcfgwqos10_t pcfgwqos13;                                                // 0x2B4 : PCFGWQOS1_3 / PCFGWQOS1_3
    uint8_t rsvd2b8[16];                                                    // 0x2B8 : rsvd_2b8 / rsvd_2b8
    Pcfgr0_t pcfgr4;                                                        // 0x2C8 : PCFGR_4 / PCFGR_4
    Pcfgw0_t pcfgw4;                                                        // 0x2CC : PCFGW_4 / PCFGW_4
    uint8_t rsvd2d0[132];                                                   // 0x2D0 : rsvd_2d0 / rsvd_2d0
    Pctrl0_t pctrl4;                                                        // 0x354 : PCTRL_4 / PCTRL_4
    Pcfgqos00_t pcfgqos04;                                                  // 0x358 : PCFGQOS0_4 / PCFGQOS0_4
    Pcfgqos10_t pcfgqos14;                                                  // 0x35C : PCFGQOS1_4 / PCFGQOS1_4
    Pcfgwqos00_t pcfgwqos04;                                                // 0x360 : PCFGWQOS0_4 / PCFGWQOS0_4
    Pcfgwqos10_t pcfgwqos14;                                                // 0x364 : PCFGWQOS1_4 / PCFGWQOS1_4
    uint8_t rsvd368[16];                                                    // 0x368 : rsvd_368 / rsvd_368
    Pcfgr0_t pcfgr5;                                                        // 0x378 : PCFGR_5 / PCFGR_5
    Pcfgw0_t pcfgw5;                                                        // 0x37C : PCFGW_5 / PCFGW_5
    uint8_t rsvd380[132];                                                   // 0x380 : rsvd_380 / rsvd_380
    Pctrl0_t pctrl5;                                                        // 0x404 : PCTRL_5 / PCTRL_5
    Pcfgqos00_t pcfgqos05;                                                  // 0x408 : PCFGQOS0_5 / PCFGQOS0_5
    Pcfgqos10_t pcfgqos15;                                                  // 0x40C : PCFGQOS1_5 / PCFGQOS1_5
    Pcfgwqos00_t pcfgwqos05;                                                // 0x410 : PCFGWQOS0_5 / PCFGWQOS0_5
    Pcfgwqos10_t pcfgwqos15;                                                // 0x414 : PCFGWQOS1_5 / PCFGWQOS1_5
    uint8_t rsvd418[2012];                                                  // 0x418 : rsvd_418 / rsvd_418
    uint32_t umctl2VerNumberVerNumber;                                      // 0xBF4 : UMCTL2_VER_NUMBER / UMCTL2_VER_NUMBER
    uint32_t umctl2VerTypeVerType;                                          // 0xBF8 : UMCTL2_VER_TYPE / UMCTL2_VER_TYPE
} Umctl2Mp_t;

COMPILE_ASSERT(offsetof(Umctl2Mp_t,pstat)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2Mp_t,pccfg)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2Mp_t,umctl2VerNumberVerNumber)==0xBF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Umctl2Mp_t,umctl2VerTypeVerType)==0xBF8,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Umctl2Mp_t rUmctl2Mp; ///< 0x110003FC
