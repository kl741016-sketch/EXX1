// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file Dram.c
*
* The Dram module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "ErrorCodes.h"
#include "Dram.h"
#include "Debug.h"
#include "SysTypes.h"
#include "MemIo.h"
#include "MemoryMapR8.h"
#include "MrvlGen.h"
#include "HalTimer.h"
#include "FirmwareConfig.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define FPGA_VER    29

#define REG32_READ(x)       (* (volatile uint32_t*) (x))
#define REG32_WRITE(x, v)   (* (volatile uint32_t*) (x) = (uint32_t) (v))

//DDR Controller Define
#define BASE_MC6C_REG_CORT1                                          0x11000000
#define BASE_DFI_REGISTERS                                           0x10128000

//uMCTL2 (Synopsys DDR Controller) register
#define MSTR                                                         (BASE_MC6C_REG_CORT1 + 0x00000000) // 0x11000000
#define MSTR__device_config                                          (BIT(30)|BIT(31))              // device_config.
#define MSTR__RSVD                                                   (BIT(28)|BIT(29))              // RSVD.
#define MSTR__active_ranks                                           (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // active_ranks.
#define MSTR_1__RSVD                                                 (BIT(22)|BIT(23))              // RSVD.
#define MSTR__active_logical_ranks                                   (BIT(20)|BIT(21))              // active_logical_ranks.
#define MSTR__burst_rdwr                                             (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // burst_rdwr.
#define MSTR__dll_off_mode                                           (BIT(15))                      // dll_off_mode.
#define MSTR_2__RSVD                                                 (BIT(14))                      // RSVD.
#define MSTR__data_bus_width                                         (BIT(12)|BIT(13))              // data_bus_width.
#define MSTR_3__RSVD                                                 (BIT(10)|BIT(11))              // RSVD.
#define MSTR__burstchop                                              (BIT(9))                       // burstchop.
#define MSTR_4__RSVD                                                 (BIT(6)|BIT(7)|BIT(8))         // RSVD.
#define MSTR__lpddr4                                                 (BIT(5))                       // lpddr4.
#define MSTR__ddr4                                                   (BIT(4))                       // ddr4.
#define MSTR__lpddr3                                                 (BIT(3))                       // lpddr3.
#define MSTR__lpddr2                                                 (BIT(2))                       // lpddr2.
#define MSTR_5__RSVD                                                 (BIT(1))                       // RSVD.
#define MSTR__ddr3                                                   (BIT(0))                       // ddr3.
#define STAT                                                         (BASE_MC6C_REG_CORT1 + 0x00000004) // 0x11000004
#define STAT__RSVD                                                   (BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define STAT__selfref_cam_not_empty                                  (BIT(12))                      // selfref_cam_not_empty.
#define STAT_1__RSVD                                                 (BIT(10)|BIT(11))              // RSVD.
#define STAT__selfref_state                                          (BIT(8)|BIT(9))                // selfref_state.
#define STAT_2__RSVD                                                 (BIT(6)|BIT(7))                // RSVD.
#define STAT__selfref_type                                           (BIT(4)|BIT(5))                // selfref_type.
#define STAT_3__RSVD                                                 (BIT(3))                       // RSVD.
#define STAT__operating_mode                                         (BIT(0)|BIT(1)|BIT(2))         // operating_mode.
#define MRCTRL0                                                      (BASE_MC6C_REG_CORT1 + 0x00000010) // 0x11000010
#define MRCTRL0__mr_wr                                               (BIT(31))                      // mr_wr.
#define MRCTRL0__pba_mode                                            (BIT(30))                      // pba_mode.
#define MRCTRL0__RSVD                                                (BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // RSVD.
#define MRCTRL0__mr_cid                                              (BIT(16)|BIT(17))              // mr_cid.
#define MRCTRL0__mr_addr                                             (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // mr_addr.
#define MRCTRL0_1__RSVD                                              (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // RSVD.
#define MRCTRL0__mr_rank                                             (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // mr_rank.
#define MRCTRL0__sw_init_int                                         (BIT(3))                       // sw_init_int.
#define MRCTRL0__pda_en                                              (BIT(2))                       // pda_en.
#define MRCTRL0__mpr_en                                              (BIT(1))                       // mpr_en.
#define MRCTRL0__mr_type                                             (BIT(0))                       // mr_type.
#define MRCTRL1                                                      (BASE_MC6C_REG_CORT1 + 0x00000014) // 0x11000014
#define MRCTRL1__RSVD                                                (BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define MRCTRL1__mr_data                                             (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)) // mr_data.
#define MRSTAT                                                       (BASE_MC6C_REG_CORT1 + 0x00000018) // 0x11000018
#define MRSTAT__RSVD                                                 (BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define MRSTAT__pda_done                                             (BIT(8))                       // pda_done.
#define MRSTAT_1__RSVD                                               (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)) // RSVD.
#define MRSTAT__mr_wr_busy                                           (BIT(0))                       // mr_wr_busy.
#define MRCTRL2                                                      (BASE_MC6C_REG_CORT1 + 0x0000001c) // 0x1100001c
#define DERATEEN                                                     (BASE_MC6C_REG_CORT1 + 0x00000020) // 0x11000020
#define DERATEEN__RSVD                                               (BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DERATEEN__derate_mr4_pause_fc                                (BIT(13))                      // derate_mr4_pause_fc.
#define DERATEEN__derate_mr4_tuf_dis                                 (BIT(12))                      // derate_mr4_tuf_dis.
#define DERATEEN_1__RSVD                                             (BIT(11))                      // RSVD.
#define DERATEEN__rc_derate_value                                    (BIT(8)|BIT(9)|BIT(10))        // rc_derate_value.
#define DERATEEN__derate_byte                                        (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // derate_byte.
#define DERATEEN_2__RSVD                                             (BIT(3))                       // RSVD.
#define DERATEEN__derate_value                                       (BIT(1)|BIT(2))                // derate_value.
#define DERATEEN__derate_enable                                      (BIT(0))                       // derate_enable.
#define DERATEINT                                                    (BASE_MC6C_REG_CORT1 + 0x00000024) // 0x11000024
#define DERATECTL                                                    (BASE_MC6C_REG_CORT1 + 0x0000002c) // 0x1100002c
#define DERATECTL__RSVD                                              (BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DERATECTL__derate_temp_limit_intr_force                      (BIT(2))                       // derate_temp_limit_intr_force.
#define DERATECTL__derate_temp_limit_intr_clr                        (BIT(1))                       // derate_temp_limit_intr_clr.
#define DERATECTL__derate_temp_limit_intr_en                         (BIT(0))                       // derate_temp_limit_intr_en.
#define PWRCTL                                                       (BASE_MC6C_REG_CORT1 + 0x00000030) // 0x11000030
#define PWRCTL__RSVD                                                 (BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PWRCTL__lpddr4_sr_allowed                                    (BIT(8))                       // lpddr4_sr_allowed.
#define PWRCTL__dis_cam_drain_selfref                                (BIT(7))                       // dis_cam_drain_selfref.
#define PWRCTL__stay_in_selfref                                      (BIT(6))                       // stay_in_selfref.
#define PWRCTL__selfref_sw                                           (BIT(5))                       // selfref_sw.
#define PWRCTL__mpsm_en                                              (BIT(4))                       // mpsm_en.
#define PWRCTL__en_dfi_dram_clk_disable                              (BIT(3))                       // en_dfi_dram_clk_disable.
#define PWRCTL__deeppowerdown_en                                     (BIT(2))                       // deeppowerdown_en.
#define PWRCTL__powerdown_en                                         (BIT(1))                       // powerdown_en.
#define PWRCTL__selfref_en                                           (BIT(0))                       // selfref_en.
#define PWRTMG                                                       (BASE_MC6C_REG_CORT1 + 0x00000034) // 0x11000034
#define PWRTMG__RSVD                                                 (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PWRTMG__selfref_to_x32                                       (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // selfref_to_x32.
#define PWRTMG__t_dpd_x4096                                          (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // t_dpd_x4096.
#define PWRTMG_1__RSVD                                               (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define PWRTMG__powerdown_to_x32                                     (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // powerdown_to_x32.
#define HWLPCTL                                                      (BASE_MC6C_REG_CORT1 + 0x00000038) // 0x11000038
#define HWLPCTL__RSVD                                                (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define HWLPCTL__hw_lp_idle_x32                                      (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)) // hw_lp_idle_x32.
#define HWLPCTL_1__RSVD                                              (BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define HWLPCTL__hw_lp_exit_idle_en                                  (BIT(1))                       // hw_lp_exit_idle_en.
#define HWLPCTL__hw_lp_en                                            (BIT(0))                       // hw_lp_en.
#define RFSHCTL0                                                     (BASE_MC6C_REG_CORT1 + 0x00000050) // 0x11000050
#define RFSHCTL0__RSVD                                               (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define RFSHCTL0__refresh_margin                                     (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // refresh_margin.
#define RFSHCTL0_1__RSVD                                             (BIT(17)|BIT(18)|BIT(19))      // RSVD.
#define RFSHCTL0__refresh_to_x1_x32                                  (BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)) // refresh_to_x1_x32.
#define RFSHCTL0_2__RSVD                                             (BIT(10)|BIT(11))              // RSVD.
#define RFSHCTL0__refresh_burst                                      (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // refresh_burst.
#define RFSHCTL0_3__RSVD                                             (BIT(3))                       // RSVD.
#define RFSHCTL0__per_bank_refresh                                   (BIT(2))                       // per_bank_refresh.
#define RFSHCTL0_4__RSVD                                             (BIT(0)|BIT(1))                // RSVD.
#define RFSHCTL1                                                     (BASE_MC6C_REG_CORT1 + 0x00000054) // 0x11000054
#define RFSHCTL1__RSVD                                               (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define RFSHCTL1__refresh_timer1_start_value_x32                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)) // refresh_timer1_start_value_x32.
#define RFSHCTL1_1__RSVD                                             (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define RFSHCTL1__refresh_timer0_start_value_x32                     (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)) // refresh_timer0_start_value_x32.
#define RFSHCTL2                                                     (BASE_MC6C_REG_CORT1 + 0x00000058) // 0x11000058
#define RFSHCTL2__RSVD                                               (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define RFSHCTL2__refresh_timer3_start_value_x32                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)) // refresh_timer3_start_value_x32.
#define RFSHCTL2_1__RSVD                                             (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define RFSHCTL2__refresh_timer2_start_value_x32                     (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)) // refresh_timer2_start_value_x32.
#define RFSHCTL4                                                     (BASE_MC6C_REG_CORT1 + 0x0000005c) // 0x1100005c
#define RFSHCTL4__RSVD                                               (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define RFSHCTL4__refresh_timer_lr_offset_x32                        (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // refresh_timer_lr_offset_x32.
#define RFSHCTL3                                                     (BASE_MC6C_REG_CORT1 + 0x00000060) // 0x11000060
#define RFSHCTL3__RSVD                                               (BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define RFSHCTL3__refresh_mode                                       (BIT(4)|BIT(5)|BIT(6))         // refresh_mode.
#define RFSHCTL3_1__RSVD                                             (BIT(2)|BIT(3))                // RSVD.
#define RFSHCTL3__refresh_update_level                               (BIT(1))                       // refresh_update_level.
#define RFSHCTL3__dis_auto_refresh                                   (BIT(0))                       // dis_auto_refresh.
#define RFSHTMG                                                      (BASE_MC6C_REG_CORT1 + 0x00000064) // 0x11000064
#define RFSHTMG__t_rfc_nom_x1_sel                                    (BIT(31))                      // t_rfc_nom_x1_sel.
#define RFSHTMG__RSVD                                                (BIT(28)|BIT(29)|BIT(30))      // RSVD.
#define RFSHTMG__t_rfc_nom_x1_x32                                    (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)) // t_rfc_nom_x1_x32.
#define RFSHTMG__lpddr3_trefbw_en                                    (BIT(15))                      // lpddr3_trefbw_en.
#define RFSHTMG_1__RSVD                                              (BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)) // RSVD.
#define RFSHTMG__t_rfc_min                                           (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // t_rfc_min.
#define RFSHTMG1                                                     (BASE_MC6C_REG_CORT1 + 0x00000068) // 0x11000068
#define RFSHTMG1__RSVD                                               (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define RFSHTMG1__t_pbr2pbr                                          (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // t_pbr2pbr.
#define RFSHTMG1_1__RSVD                                             (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define RFSHTMG1__t_rfc_min_dlr                                      (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)) // t_rfc_min_dlr.
#define CRCPARCTL0                                                   (BASE_MC6C_REG_CORT1 + 0x000000c0) // 0x110000c0
#define CRCPARCTL0__RSVD                                             (BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define CRCPARCTL0__dfi_alert_err_cnt_clr                            (BIT(2))                       // dfi_alert_err_cnt_clr.
#define CRCPARCTL0__dfi_alert_err_int_clr                            (BIT(1))                       // dfi_alert_err_int_clr.
#define CRCPARCTL0__dfi_alert_err_int_en                             (BIT(0))                       // dfi_alert_err_int_en.
#define CRCPARCTL1                                                   (BASE_MC6C_REG_CORT1 + 0x000000c4) // 0x110000c4
#define CRCPARCTL1__RSVD                                             (BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define CRCPARCTL1__caparity_disable_before_sr                       (BIT(12))                      // caparity_disable_before_sr.
#define CRCPARCTL1_1__RSVD                                           (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // RSVD.
#define CRCPARCTL1__crc_inc_dm                                       (BIT(7))                       // crc_inc_dm.
#define CRCPARCTL1_2__RSVD                                           (BIT(5)|BIT(6))                // RSVD.
#define CRCPARCTL1__crc_enable                                       (BIT(4))                       // crc_enable.
#define CRCPARCTL1_3__RSVD                                           (BIT(1)|BIT(2)|BIT(3))         // RSVD.
#define CRCPARCTL1__parity_enable                                    (BIT(0))                       // parity_enable.
#define CRCPARSTAT                                                   (BASE_MC6C_REG_CORT1 + 0x000000cc) // 0x110000cc
#define CRCPARSTAT__RSVD                                             (BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define CRCPARSTAT__dfi_alert_err_int                                (BIT(16))                      // dfi_alert_err_int.
#define CRCPARSTAT__dfi_alert_err_cnt                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // dfi_alert_err_cnt.
#define INIT0                                                        (BASE_MC6C_REG_CORT1 + 0x000000d0) // 0x110000d0
#define INIT0__skip_dram_init                                        (BIT(30)|BIT(31))              // skip_dram_init.
#define INIT0__RSVD                                                  (BIT(26)|BIT(27)|BIT(28)|BIT(29)) // RSVD.
#define INIT0__post_cke_x1024                                        (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)) // post_cke_x1024.
#define INIT0_1__RSVD                                                (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define INIT0__pre_cke_x1024                                         (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)) // pre_cke_x1024.
#define INIT1                                                        (BASE_MC6C_REG_CORT1 + 0x000000d4) // 0x110000d4
#define INIT1__RSVD                                                  (BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define INIT1__dram_rstn_x1024                                       (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)) // dram_rstn_x1024.
#define INIT1_1__RSVD                                                (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define INIT1__pre_ocd_x32                                           (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // pre_ocd_x32.
#define INIT2                                                        (BASE_MC6C_REG_CORT1 + 0x000000d8) // 0x110000d8
#define INIT2__RSVD                                                  (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define INIT2__idle_after_reset_x32                                  (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // idle_after_reset_x32.
#define INIT2_1__RSVD                                                (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define INIT2__min_stable_clock_x1                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // min_stable_clock_x1.
#define INIT3                                                        (BASE_MC6C_REG_CORT1 + 0x000000dc) // 0x110000dc
#define INIT3__mr                                                    (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // mr.
#define INIT3__emr                                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // emr.
#define INIT4                                                        (BASE_MC6C_REG_CORT1 + 0x000000e0) // 0x110000e0
#define INIT4__emr2                                                  (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // emr2.
#define INIT4__emr3                                                  (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // emr3.
#define INIT5                                                        (BASE_MC6C_REG_CORT1 + 0x000000e4) // 0x110000e4
#define INIT5__RSVD                                                  (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define INIT5__dev_zqinit_x32                                        (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // dev_zqinit_x32.
#define INIT5_1__RSVD                                                (BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define INIT5__max_auto_init_x1024                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // max_auto_init_x1024.
#define INIT6                                                        (BASE_MC6C_REG_CORT1 + 0x000000e8) // 0x110000e8
#define INIT6__mr4                                                   (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // mr4.
#define INIT6__mr5                                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // mr5.
#define INIT7                                                        (BASE_MC6C_REG_CORT1 + 0x000000ec) // 0x110000ec
#define INIT7__mr22                                                  (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // mr22.
#define INIT7__mr6                                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // mr6.
#define DIMMCTL                                                      (BASE_MC6C_REG_CORT1 + 0x000000f0) // 0x110000f0
#define DIMMCTL__RSVD                                                (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DIMMCTL__rcd_b_output_disabled                               (BIT(14))                      // rcd_b_output_disabled.
#define DIMMCTL__rcd_a_output_disabled                               (BIT(13))                      // rcd_a_output_disabled.
#define DIMMCTL__rcd_weak_drive                                      (BIT(12))                      // rcd_weak_drive.
#define DIMMCTL_1__RSVD                                              (BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)) // RSVD.
#define DIMMCTL__lrdimm_bcom_cmd_prot                                (BIT(6))                       // lrdimm_bcom_cmd_prot.
#define DIMMCTL__dimm_dis_bg_mirroring                               (BIT(5))                       // dimm_dis_bg_mirroring.
#define DIMMCTL__mrs_bg1_en                                          (BIT(4))                       // mrs_bg1_en.
#define DIMMCTL__mrs_a17_en                                          (BIT(3))                       // mrs_a17_en.
#define DIMMCTL__dimm_output_inv_en                                  (BIT(2))                       // dimm_output_inv_en.
#define DIMMCTL__dimm_addr_mirr_en                                   (BIT(1))                       // dimm_addr_mirr_en.
#define DIMMCTL__dimm_stagger_cs_en                                  (BIT(0))                       // dimm_stagger_cs_en.
#define RANKCTL                                                      (BASE_MC6C_REG_CORT1 + 0x000000f4) // 0x110000f4
#define RANKCTL__RSVD                                                (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define RANKCTL__diff_rank_wr_gap_msb                                (BIT(26))                      // diff_rank_wr_gap_msb.
#define RANKCTL_1__RSVD                                              (BIT(25))                      // RSVD.
#define RANKCTL__diff_rank_rd_gap_msb                                (BIT(24))                      // diff_rank_rd_gap_msb.
#define RANKCTL__max_logical_rank_wr                                 (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // max_logical_rank_wr.
#define RANKCTL__max_logical_rank_rd                                 (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // max_logical_rank_rd.
#define RANKCTL__max_rank_wr                                         (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // max_rank_wr.
#define RANKCTL__diff_rank_wr_gap                                    (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // diff_rank_wr_gap.
#define RANKCTL__diff_rank_rd_gap                                    (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // diff_rank_rd_gap.
#define RANKCTL__max_rank_rd                                         (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // max_rank_rd.
#define DRAMTMG0                                                     (BASE_MC6C_REG_CORT1 + 0x00000100) // 0x11000100
#define DRAMTMG0__RSVD                                               (BIT(31))                      // RSVD.
#define DRAMTMG0__wr2pre                                             (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // wr2pre.
#define DRAMTMG0_1__RSVD                                             (BIT(22)|BIT(23))              // RSVD.
#define DRAMTMG0__t_faw                                              (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // t_faw.
#define DRAMTMG0_2__RSVD                                             (BIT(15))                      // RSVD.
#define DRAMTMG0__t_ras_max                                          (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)) // t_ras_max.
#define DRAMTMG0_3__RSVD                                             (BIT(6)|BIT(7))                // RSVD.
#define DRAMTMG0__t_ras_min                                          (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // t_ras_min.
#define DRAMTMG1                                                     (BASE_MC6C_REG_CORT1 + 0x00000104) // 0x11000104
#define DRAMTMG1__RSVD                                               (BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DRAMTMG1__t_xp                                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // t_xp.
#define DRAMTMG1_1__RSVD                                             (BIT(14)|BIT(15))              // RSVD.
#define DRAMTMG1__rd2pre                                             (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // rd2pre.
#define DRAMTMG1_2__RSVD                                             (BIT(7))                       // RSVD.
#define DRAMTMG1__t_rc                                               (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // t_rc.
#define DRAMTMG2                                                     (BASE_MC6C_REG_CORT1 + 0x00000108) // 0x11000108
#define DRAMTMG2__RSVD                                               (BIT(30)|BIT(31))              // RSVD.
#define DRAMTMG2__write_latency                                      (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // write_latency.
#define DRAMTMG2_1__RSVD                                             (BIT(22)|BIT(23))              // RSVD.
#define DRAMTMG2__read_latency                                       (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // read_latency.
#define DRAMTMG2_2__RSVD                                             (BIT(14)|BIT(15))              // RSVD.
#define DRAMTMG2__rd2wr                                              (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // rd2wr.
#define DRAMTMG2_3__RSVD                                             (BIT(6)|BIT(7))                // RSVD.
#define DRAMTMG2__wr2rd                                              (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // wr2rd.
#define DRAMTMG3                                                     (BASE_MC6C_REG_CORT1 + 0x0000010c) // 0x1100010c
#define DRAMTMG3__RSVD                                               (BIT(30)|BIT(31))              // RSVD.
#define DRAMTMG3__t_mrw                                              (BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // t_mrw.
#define DRAMTMG3_1__RSVD                                             (BIT(18)|BIT(19))              // RSVD.
#define DRAMTMG3__t_mrd                                              (BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)) // t_mrd.
#define DRAMTMG3_2__RSVD                                             (BIT(10)|BIT(11))              // RSVD.
#define DRAMTMG3__t_mod                                              (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // t_mod.
#define DRAMTMG4                                                     (BASE_MC6C_REG_CORT1 + 0x00000110) // 0x11000110
#define DRAMTMG4__RSVD                                               (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DRAMTMG4__t_rcd                                              (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // t_rcd.
#define DRAMTMG4_1__RSVD                                             (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define DRAMTMG4__t_ccd                                              (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // t_ccd.
#define DRAMTMG4_2__RSVD                                             (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DRAMTMG4__t_rrd                                              (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // t_rrd.
#define DRAMTMG4_3__RSVD                                             (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DRAMTMG4__t_rp                                               (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // t_rp.
#define DRAMTMG5                                                     (BASE_MC6C_REG_CORT1 + 0x00000114) // 0x11000114
#define DRAMTMG5__RSVD                                               (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DRAMTMG5__t_cksrx                                            (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // t_cksrx.
#define DRAMTMG5_1__RSVD                                             (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define DRAMTMG5__t_cksre                                            (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // t_cksre.
#define DRAMTMG5_2__RSVD                                             (BIT(14)|BIT(15))              // RSVD.
#define DRAMTMG5__t_ckesr                                            (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // t_ckesr.
#define DRAMTMG5_3__RSVD                                             (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DRAMTMG5__t_cke                                              (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // t_cke.
#define DRAMTMG6                                                     (BASE_MC6C_REG_CORT1 + 0x00000118) // 0x11000118
#define DRAMTMG6__RSVD                                               (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DRAMTMG6__t_ckdpde                                           (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // t_ckdpde.
#define DRAMTMG6_1__RSVD                                             (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define DRAMTMG6__t_ckdpdx                                           (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // t_ckdpdx.
#define DRAMTMG6_2__RSVD                                             (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DRAMTMG6__t_ckcsx                                            (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // t_ckcsx.
#define DRAMTMG7                                                     (BASE_MC6C_REG_CORT1 + 0x0000011c) // 0x1100011c
#define DRAMTMG7__RSVD                                               (BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DRAMTMG7__t_ckpde                                            (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // t_ckpde.
#define DRAMTMG7_1__RSVD                                             (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define DRAMTMG7__t_ckpdx                                            (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // t_ckpdx.
#define DRAMTMG8                                                     (BASE_MC6C_REG_CORT1 + 0x00000120) // 0x11000120
#define DRAMTMG8__RSVD                                               (BIT(31))                      // RSVD.
#define DRAMTMG8__t_xs_fast_x32                                      (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // t_xs_fast_x32.
#define DRAMTMG8_1__RSVD                                             (BIT(23))                      // RSVD.
#define DRAMTMG8__t_xs_abort_x32                                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // t_xs_abort_x32.
#define DRAMTMG8_2__RSVD                                             (BIT(15))                      // RSVD.
#define DRAMTMG8__t_xs_dll_x32                                       (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)) // t_xs_dll_x32.
#define DRAMTMG8_3__RSVD                                             (BIT(7))                       // RSVD.
#define DRAMTMG8__t_xs_x32                                           (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // t_xs_x32.
#define DRAMTMG9                                                     (BASE_MC6C_REG_CORT1 + 0x00000124) // 0x11000124
#define DRAMTMG9__RSVD                                               (BIT(31))                      // RSVD.
#define DRAMTMG9__ddr4_wr_preamble                                   (BIT(30))                      // ddr4_wr_preamble.
#define DRAMTMG9_1__RSVD                                             (BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // RSVD.
#define DRAMTMG9__t_ccd_s                                            (BIT(16)|BIT(17)|BIT(18))      // t_ccd_s.
#define DRAMTMG9_2__RSVD                                             (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DRAMTMG9__t_rrd_s                                            (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // t_rrd_s.
#define DRAMTMG9_3__RSVD                                             (BIT(6)|BIT(7))                // RSVD.
#define DRAMTMG9__wr2rd_s                                            (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // wr2rd_s.
#define DRAMTMG11                                                    (BASE_MC6C_REG_CORT1 + 0x0000012c) // 0x1100012c
#define DRAMTMG11__RSVD                                              (BIT(31))                      // RSVD.
#define DRAMTMG11__post_mpsm_gap_x32                                 (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // post_mpsm_gap_x32.
#define DRAMTMG11_1__RSVD                                            (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DRAMTMG11__t_mpx_lh                                          (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // t_mpx_lh.
#define DRAMTMG11_2__RSVD                                            (BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DRAMTMG11__t_mpx_s                                           (BIT(8)|BIT(9))                // t_mpx_s.
#define DRAMTMG11_3__RSVD                                            (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DRAMTMG11__t_ckmpe                                           (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // t_ckmpe.
#define DRAMTMG12                                                    (BASE_MC6C_REG_CORT1 + 0x00000130) // 0x11000130
#define DRAMTMG12__RSVD                                              (BIT(30)|BIT(31))              // RSVD.
#define DRAMTMG12__t_wr_mpr                                          (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // t_wr_mpr.
#define DRAMTMG12_1__RSVD                                            (BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define DRAMTMG12__t_cmdcke                                          (BIT(16)|BIT(17))              // t_cmdcke.
#define DRAMTMG12_2__RSVD                                            (BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DRAMTMG12__t_mrd_pda                                         (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // t_mrd_pda.
#define DRAMTMG13                                                    (BASE_MC6C_REG_CORT1 + 0x00000134) // 0x11000134
#define DRAMTMG13__RSVD                                              (BIT(31))                      // RSVD.
#define DRAMTMG13__odtloff                                           (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // odtloff.
#define DRAMTMG13_1__RSVD                                            (BIT(22)|BIT(23))              // RSVD.
#define DRAMTMG13__t_ccd_mw                                          (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // t_ccd_mw.
#define DRAMTMG13_2__RSVD                                            (BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DRAMTMG13__t_ppd                                             (BIT(0)|BIT(1)|BIT(2))         // t_ppd.
#define DRAMTMG14                                                    (BASE_MC6C_REG_CORT1 + 0x00000138) // 0x11000138
#define DRAMTMG14__RSVD                                              (BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DRAMTMG14__t_xsr                                             (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)) // t_xsr.
#define DRAMTMG15                                                    (BASE_MC6C_REG_CORT1 + 0x0000013c) // 0x1100013c
#define DRAMTMG15__en_dfi_lp_t_stab                                  (BIT(31))                      // en_dfi_lp_t_stab.
#define DRAMTMG15__RSVD                                              (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // RSVD.
#define DRAMTMG15__t_stab_x32                                        (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)) // t_stab_x32.
#define DRAMTMG16                                                    (BASE_MC6C_REG_CORT1 + 0x00000140) // 0x11000140
#define DRAMTMG16__RSVD                                              (BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DRAMTMG16__t_faw_dlr                                         (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // t_faw_dlr.
#define DRAMTMG16_1__RSVD                                            (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DRAMTMG16__t_rrd_dlr                                         (BIT(8)|BIT(9)|BIT(10))        // t_rrd_dlr.
#define DRAMTMG16_2__RSVD                                            (BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)) // RSVD.
#define DRAMTMG16__t_ccd_dlr                                         (BIT(0)|BIT(1)|BIT(2))         // t_ccd_dlr.
#define ZQCTL0                                                       (BASE_MC6C_REG_CORT1 + 0x00000180) // 0x11000180
#define ZQCTL0__dis_auto_zq                                          (BIT(31))                      // dis_auto_zq.
#define ZQCTL0__dis_srx_zqcl                                         (BIT(30))                      // dis_srx_zqcl.
#define ZQCTL0__zq_resistor_shared                                   (BIT(29))                      // zq_resistor_shared.
#define ZQCTL0__dis_mpsmx_zqcl                                       (BIT(28))                      // dis_mpsmx_zqcl.
#define ZQCTL0__RSVD                                                 (BIT(27))                      // RSVD.
#define ZQCTL0__t_zq_long_nop                                        (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // t_zq_long_nop.
#define ZQCTL0_1__RSVD                                               (BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define ZQCTL0__t_zq_short_nop                                       (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // t_zq_short_nop.
#define ZQCTL1                                                       (BASE_MC6C_REG_CORT1 + 0x00000184) // 0x11000184
#define ZQCTL1__RSVD                                                 (BIT(30)|BIT(31))              // RSVD.
#define ZQCTL1__t_zq_reset_nop                                       (BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // t_zq_reset_nop.
#define ZQCTL1__t_zq_short_interval_x1024                            (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)) // t_zq_short_interval_x1024.
#define ZQCTL2                                                       (BASE_MC6C_REG_CORT1 + 0x00000188) // 0x11000188
#define ZQCTL2__RSVD                                                 (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define ZQCTL2__zq_reset                                             (BIT(0))                       // zq_reset.
#define ZQSTAT                                                       (BASE_MC6C_REG_CORT1 + 0x0000018c) // 0x1100018c
#define ZQSTAT__RSVD                                                 (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define ZQSTAT__zq_reset_busy                                        (BIT(0))                       // zq_reset_busy.
#define DFITMG0                                                      (BASE_MC6C_REG_CORT1 + 0x00000190) // 0x11000190
#define DFITMG0__RSVD                                                (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DFITMG0__dfi_t_ctrl_delay                                    (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // dfi_t_ctrl_delay.
#define DFITMG0__dfi_rddata_use_dfi_phy_clk                          (BIT(23))                      // dfi_rddata_use_dfi_phy_clk.
#define DFITMG0__dfi_t_rddata_en                                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // dfi_t_rddata_en.
#define DFITMG0__dfi_wrdata_use_dfi_phy_clk                          (BIT(15))                      // dfi_wrdata_use_dfi_phy_clk.
#define DFITMG0_1__RSVD                                              (BIT(14))                      // RSVD.
#define DFITMG0__dfi_tphy_wrdata                                     (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // dfi_tphy_wrdata.
#define DFITMG0_2__RSVD                                              (BIT(6)|BIT(7))                // RSVD.
#define DFITMG0__dfi_tphy_wrlat                                      (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // dfi_tphy_wrlat.
#define DFITMG1                                                      (BASE_MC6C_REG_CORT1 + 0x00000194) // 0x11000194
#define DFITMG1__dfi_t_cmd_lat                                       (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // dfi_t_cmd_lat.
#define DFITMG1__RSVD                                                (BIT(26)|BIT(27))              // RSVD.
#define DFITMG1__dfi_t_parin_lat                                     (BIT(24)|BIT(25))              // dfi_t_parin_lat.
#define DFITMG1_1__RSVD                                              (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DFITMG1__dfi_t_wrdata_delay                                  (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // dfi_t_wrdata_delay.
#define DFITMG1_2__RSVD                                              (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define DFITMG1__dfi_t_dram_clk_disable                              (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // dfi_t_dram_clk_disable.
#define DFITMG1_3__RSVD                                              (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DFITMG1__dfi_t_dram_clk_enable                               (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // dfi_t_dram_clk_enable.
#define DFILPCFG0                                                    (BASE_MC6C_REG_CORT1 + 0x00000198) // 0x11000198
#define DFILPCFG0__RSVD                                              (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DFILPCFG0__dfi_tlp_resp                                      (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // dfi_tlp_resp.
#define DFILPCFG0__dfi_lp_wakeup_dpd                                 (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // dfi_lp_wakeup_dpd.
#define DFILPCFG0_1__RSVD                                            (BIT(17)|BIT(18)|BIT(19))      // RSVD.
#define DFILPCFG0__dfi_lp_en_dpd                                     (BIT(16))                      // dfi_lp_en_dpd.
#define DFILPCFG0__dfi_lp_wakeup_sr                                  (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // dfi_lp_wakeup_sr.
#define DFILPCFG0_2__RSVD                                            (BIT(9)|BIT(10)|BIT(11))       // RSVD.
#define DFILPCFG0__dfi_lp_en_sr                                      (BIT(8))                       // dfi_lp_en_sr.
#define DFILPCFG0__dfi_lp_wakeup_pd                                  (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // dfi_lp_wakeup_pd.
#define DFILPCFG0_3__RSVD                                            (BIT(1)|BIT(2)|BIT(3))         // RSVD.
#define DFILPCFG0__dfi_lp_en_pd                                      (BIT(0))                       // dfi_lp_en_pd.
#define DFILPCFG1                                                    (BASE_MC6C_REG_CORT1 + 0x0000019c) // 0x1100019c
#define DFILPCFG1__RSVD                                              (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DFILPCFG1__dfi_lp_wakeup_mpsm                                (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // dfi_lp_wakeup_mpsm.
#define DFILPCFG1_1__RSVD                                            (BIT(1)|BIT(2)|BIT(3))         // RSVD.
#define DFILPCFG1__dfi_lp_en_mpsm                                    (BIT(0))                       // dfi_lp_en_mpsm.
#define DFIUPD0                                                      (BASE_MC6C_REG_CORT1 + 0x000001a0) // 0x110001a0
#define DFIUPD0__dis_auto_ctrlupd                                    (BIT(31))                      // dis_auto_ctrlupd.
#define DFIUPD0__dis_auto_ctrlupd_srx                                (BIT(30))                      // dis_auto_ctrlupd_srx.
#define DFIUPD0__ctrlupd_pre_srx                                     (BIT(29))                      // ctrlupd_pre_srx.
#define DFIUPD0__RSVD                                                (BIT(26)|BIT(27)|BIT(28))      // RSVD.
#define DFIUPD0__dfi_t_ctrlup_max                                    (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)) // dfi_t_ctrlup_max.
#define DFIUPD0_1__RSVD                                              (BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DFIUPD0__dfi_t_ctrlup_min                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // dfi_t_ctrlup_min.
#define DFIUPD1                                                      (BASE_MC6C_REG_CORT1 + 0x000001a4) // 0x110001a4
#define DFIUPD1__RSVD                                                (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DFIUPD1__dfi_t_ctrlupd_interval_min_x1024                    (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // dfi_t_ctrlupd_interval_min_x1024.
#define DFIUPD1_1__RSVD                                              (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DFIUPD1__dfi_t_ctrlupd_interval_max_x1024                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)) // dfi_t_ctrlupd_interval_max_x1024.
#define DFIUPD2                                                      (BASE_MC6C_REG_CORT1 + 0x000001a8) // 0x110001a8
#define DFIUPD2__dfi_phyupd_en                                       (BIT(31))                      // dfi_phyupd_en.
#define DFIUPD2__RSVD                                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // RSVD.
#define DFIMISC                                                      (BASE_MC6C_REG_CORT1 + 0x000001b0) // 0x110001b0
#define DFIMISC__RSVD                                                (BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DFIMISC__dfi_frequency                                       (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // dfi_frequency.
#define DFIMISC__lp_optimized_write                                  (BIT(7))                       // lp_optimized_write.
#define DFIMISC__dis_dyn_adr_tri                                     (BIT(6))                       // dis_dyn_adr_tri.
#define DFIMISC__dfi_init_start                                      (BIT(5))                       // dfi_init_start.
#define DFIMISC__ctl_idle_en                                         (BIT(4))                       // ctl_idle_en.
#define DFIMISC_1__RSVD                                              (BIT(3))                       // RSVD.
#define DFIMISC__dfi_data_cs_polarity                                (BIT(2))                       // dfi_data_cs_polarity.
#define DFIMISC__phy_dbi_mode                                        (BIT(1))                       // phy_dbi_mode.
#define DFIMISC__dfi_init_complete_en                                (BIT(0))                       // dfi_init_complete_en.
#define DFITMG2                                                      (BASE_MC6C_REG_CORT1 + 0x000001b4) // 0x110001b4
#define DFITMG2__RSVD                                                (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DFITMG2__dfi_tphy_rdcslat                                    (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)) // dfi_tphy_rdcslat.
#define DFITMG2_1__RSVD                                              (BIT(6)|BIT(7))                // RSVD.
#define DFITMG2__dfi_tphy_wrcslat                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // dfi_tphy_wrcslat.
#define DFISTAT                                                      (BASE_MC6C_REG_CORT1 + 0x000001bc) // 0x110001bc
#define DFISTAT__RSVD                                                (BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DFISTAT__dfi_lp_ack                                          (BIT(1))                       // dfi_lp_ack.
#define DFISTAT__dfi_init_complete                                   (BIT(0))                       // dfi_init_complete.
#define DBICTL                                                       (BASE_MC6C_REG_CORT1 + 0x000001c0) // 0x110001c0
#define DBICTL__RSVD                                                 (BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DBICTL__rd_dbi_en                                            (BIT(2))                       // rd_dbi_en.
#define DBICTL__wr_dbi_en                                            (BIT(1))                       // wr_dbi_en.
#define DBICTL__dm_en                                                (BIT(0))                       // dm_en.
#define DFIPHYMSTR                                                   (BASE_MC6C_REG_CORT1 + 0x000001c4) // 0x110001c4
#define DFIPHYMSTR__RSVD                                             (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DFIPHYMSTR__dfi_phymstr_en                                   (BIT(0))                       // dfi_phymstr_en.
#define ADDRMAP0                                                     (BASE_MC6C_REG_CORT1 + 0x00000200) // 0x11000200
#define ADDRMAP0__RSVD                                               (BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define ADDRMAP0__addrmap_cs_bit1                                    (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // addrmap_cs_bit1.
#define ADDRMAP0_1__RSVD                                             (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define ADDRMAP0__addrmap_cs_bit0                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // addrmap_cs_bit0.
#define ADDRMAP1                                                     (BASE_MC6C_REG_CORT1 + 0x00000204) // 0x11000204
#define ADDRMAP1__RSVD                                               (BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define ADDRMAP1__addrmap_bank_b2                                    (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // addrmap_bank_b2.
#define ADDRMAP1_1__RSVD                                             (BIT(14)|BIT(15))              // RSVD.
#define ADDRMAP1__addrmap_bank_b1                                    (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // addrmap_bank_b1.
#define ADDRMAP1_2__RSVD                                             (BIT(6)|BIT(7))                // RSVD.
#define ADDRMAP1__addrmap_bank_b0                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // addrmap_bank_b0.
#define ADDRMAP2                                                     (BASE_MC6C_REG_CORT1 + 0x00000208) // 0x11000208
#define ADDRMAP2__RSVD                                               (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define ADDRMAP2__addrmap_col_b5                                     (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // addrmap_col_b5.
#define ADDRMAP2_1__RSVD                                             (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define ADDRMAP2__addrmap_col_b4                                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // addrmap_col_b4.
#define ADDRMAP2_2__RSVD                                             (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define ADDRMAP2__addrmap_col_b3                                     (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // addrmap_col_b3.
#define ADDRMAP2_3__RSVD                                             (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define ADDRMAP2__addrmap_col_b2                                     (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // addrmap_col_b2.
#define ADDRMAP3                                                     (BASE_MC6C_REG_CORT1 + 0x0000020c) // 0x1100020c
#define ADDRMAP3__RSVD                                               (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define ADDRMAP3__addrmap_col_b9                                     (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // addrmap_col_b9.
#define ADDRMAP3_1__RSVD                                             (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define ADDRMAP3__addrmap_col_b8                                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // addrmap_col_b8.
#define ADDRMAP3_2__RSVD                                             (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define ADDRMAP3__addrmap_col_b7                                     (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // addrmap_col_b7.
#define ADDRMAP3_3__RSVD                                             (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define ADDRMAP3__addrmap_col_b6                                     (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // addrmap_col_b6.
#define ADDRMAP4                                                     (BASE_MC6C_REG_CORT1 + 0x00000210) // 0x11000210
#define ADDRMAP4__RSVD                                               (BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define ADDRMAP4__addrmap_col_b11                                    (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // addrmap_col_b11.
#define ADDRMAP4_1__RSVD                                             (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define ADDRMAP4__addrmap_col_b10                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // addrmap_col_b10.
#define ADDRMAP5                                                     (BASE_MC6C_REG_CORT1 + 0x00000214) // 0x11000214
#define ADDRMAP5__RSVD                                               (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define ADDRMAP5__addrmap_row_b11                                    (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // addrmap_row_b11.
#define ADDRMAP5_1__RSVD                                             (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define ADDRMAP5__addrmap_row_b2_10                                  (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // addrmap_row_b2_10.
#define ADDRMAP5_2__RSVD                                             (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define ADDRMAP5__addrmap_row_b1                                     (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // addrmap_row_b1.
#define ADDRMAP5_3__RSVD                                             (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define ADDRMAP5__addrmap_row_b0                                     (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // addrmap_row_b0.
#define ADDRMAP6                                                     (BASE_MC6C_REG_CORT1 + 0x00000218) // 0x11000218
#define ADDRMAP6__lpddr3_6gb_12gb                                    (BIT(31))                      // lpddr3_6gb_12gb.
#define ADDRMAP6__lpddr4_3gb_6gb_12gb                                (BIT(29)|BIT(30))              // lpddr4_3gb_6gb_12gb.
#define ADDRMAP6__RSVD                                               (BIT(28))                      // RSVD.
#define ADDRMAP6__addrmap_row_b15                                    (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // addrmap_row_b15.
#define ADDRMAP6_1__RSVD                                             (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define ADDRMAP6__addrmap_row_b14                                    (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // addrmap_row_b14.
#define ADDRMAP6_2__RSVD                                             (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define ADDRMAP6__addrmap_row_b13                                    (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // addrmap_row_b13.
#define ADDRMAP6_3__RSVD                                             (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define ADDRMAP6__addrmap_row_b12                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // addrmap_row_b12.
#define ADDRMAP7                                                     (BASE_MC6C_REG_CORT1 + 0x0000021c) // 0x1100021c
#define ADDRMAP7__RSVD                                               (BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define ADDRMAP7__addrmap_row_b17                                    (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // addrmap_row_b17.
#define ADDRMAP7_1__RSVD                                             (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define ADDRMAP7__addrmap_row_b16                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // addrmap_row_b16.
#define ADDRMAP8                                                     (BASE_MC6C_REG_CORT1 + 0x00000220) // 0x11000220
#define ADDRMAP8__RSVD                                               (BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define ADDRMAP8__addrmap_bg_b1                                      (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // addrmap_bg_b1.
#define ADDRMAP8_1__RSVD                                             (BIT(6)|BIT(7))                // RSVD.
#define ADDRMAP8__addrmap_bg_b0                                      (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // addrmap_bg_b0.
#define ADDRMAP9                                                     (BASE_MC6C_REG_CORT1 + 0x00000224) // 0x11000224
#define ADDRMAP9__RSVD                                               (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define ADDRMAP9__addrmap_row_b5                                     (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // addrmap_row_b5.
#define ADDRMAP9_1__RSVD                                             (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define ADDRMAP9__addrmap_row_b4                                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // addrmap_row_b4.
#define ADDRMAP9_2__RSVD                                             (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define ADDRMAP9__addrmap_row_b3                                     (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // addrmap_row_b3.
#define ADDRMAP9_3__RSVD                                             (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define ADDRMAP9__addrmap_row_b2                                     (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // addrmap_row_b2.
#define ADDRMAP10                                                    (BASE_MC6C_REG_CORT1 + 0x00000228) // 0x11000228
#define ADDRMAP10__RSVD                                              (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define ADDRMAP10__addrmap_row_b9                                    (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // addrmap_row_b9.
#define ADDRMAP10_1__RSVD                                            (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define ADDRMAP10__addrmap_row_b8                                    (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // addrmap_row_b8.
#define ADDRMAP10_2__RSVD                                            (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define ADDRMAP10__addrmap_row_b7                                    (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // addrmap_row_b7.
#define ADDRMAP10_3__RSVD                                            (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define ADDRMAP10__addrmap_row_b6                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // addrmap_row_b6.
#define ADDRMAP11                                                    (BASE_MC6C_REG_CORT1 + 0x0000022c) // 0x1100022c
#define ADDRMAP11__RSVD                                              (BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define ADDRMAP11__addrmap_cid_b1                                    (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // addrmap_cid_b1.
#define ADDRMAP11_1__RSVD                                            (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define ADDRMAP11__addrmap_cid_b0                                    (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // addrmap_cid_b0.
#define ADDRMAP11_2__RSVD                                            (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define ADDRMAP11__addrmap_row_b10                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // addrmap_row_b10.
#define ODTCFG                                                       (BASE_MC6C_REG_CORT1 + 0x00000240) // 0x11000240
#define ODTCFG__RSVD                                                 (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define ODTCFG__wr_odt_hold                                          (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // wr_odt_hold.
#define ODTCFG_1__RSVD                                               (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define ODTCFG__wr_odt_delay                                         (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // wr_odt_delay.
#define ODTCFG_2__RSVD                                               (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define ODTCFG__rd_odt_hold                                          (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // rd_odt_hold.
#define ODTCFG_3__RSVD                                               (BIT(7))                       // RSVD.
#define ODTCFG__rd_odt_delay                                         (BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // rd_odt_delay.
#define ODTCFG_4__RSVD                                               (BIT(0)|BIT(1))                // RSVD.
#define ODTMAP                                                       (BASE_MC6C_REG_CORT1 + 0x00000244) // 0x11000244
#define ODTMAP__rank3_rd_odt                                         (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // rank3_rd_odt.
#define ODTMAP__rank3_wr_odt                                         (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // rank3_wr_odt.
#define ODTMAP__rank2_rd_odt                                         (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // rank2_rd_odt.
#define ODTMAP__rank2_wr_odt                                         (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // rank2_wr_odt.
#define ODTMAP__rank1_rd_odt                                         (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // rank1_rd_odt.
#define ODTMAP__rank1_wr_odt                                         (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // rank1_wr_odt.
#define ODTMAP__rank0_rd_odt                                         (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // rank0_rd_odt.
#define ODTMAP__rank0_wr_odt                                         (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // rank0_wr_odt.
#define SCHED                                                        (BASE_MC6C_REG_CORT1 + 0x00000250) // 0x11000250
#define SCHED__RSVD                                                  (BIT(31))                      // RSVD.
#define SCHED__rdwr_idle_gap                                         (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // rdwr_idle_gap.
#define SCHED__go2critical_hysteresis                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // go2critical_hysteresis.
#define SCHED__lpddr4_opt_act_timing                                 (BIT(15))                      // lpddr4_opt_act_timing.
#define SCHED_1__RSVD                                                (BIT(13)|BIT(14))              // RSVD.
#define SCHED__lpr_num_entries                                       (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // lpr_num_entries.
#define SCHED__autopre_rmw                                           (BIT(7))                       // autopre_rmw.
#define SCHED_2__RSVD                                                (BIT(3)|BIT(4)|BIT(5)|BIT(6))  // RSVD.
#define SCHED__pageclose                                             (BIT(2))                       // pageclose.
#define SCHED__prefer_write                                          (BIT(1))                       // prefer_write.
#define SCHED_3__RSVD                                                (BIT(0))                       // RSVD.
#define SCHED1                                                       (BASE_MC6C_REG_CORT1 + 0x00000254) // 0x11000254
#define SCHED1__RSVD                                                 (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define SCHED1__pageclose_timer                                      (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)) // pageclose_timer.
#define PERFHPR1                                                     (BASE_MC6C_REG_CORT1 + 0x0000025c) // 0x1100025c
#define PERFHPR1__hpr_xact_run_length                                (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // hpr_xact_run_length.
#define PERFHPR1__RSVD                                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define PERFHPR1__hpr_max_starve                                     (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // hpr_max_starve.
#define PERFLPR1                                                     (BASE_MC6C_REG_CORT1 + 0x00000264) // 0x11000264
#define PERFLPR1__lpr_xact_run_length                                (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // lpr_xact_run_length.
#define PERFLPR1__RSVD                                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define PERFLPR1__lpr_max_starve                                     (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // lpr_max_starve.
#define PERFWR1                                                      (BASE_MC6C_REG_CORT1 + 0x0000026c) // 0x1100026c
#define PERFWR1__w_xact_run_length                                   (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // w_xact_run_length.
#define PERFWR1__RSVD                                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define PERFWR1__w_max_starve                                        (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // w_max_starve.
#define DBG0                                                         (BASE_MC6C_REG_CORT1 + 0x00000300) // 0x11000300
#define DBG0__RSVD                                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DBG0__dis_max_rank_wr_opt                                    (BIT(7))                       // dis_max_rank_wr_opt.
#define DBG0__dis_max_rank_rd_opt                                    (BIT(6))                       // dis_max_rank_rd_opt.
#define DBG0_1__RSVD                                                 (BIT(5))                       // RSVD.
#define DBG0__dis_collision_page_opt                                 (BIT(4))                       // dis_collision_page_opt.
#define DBG0_2__RSVD                                                 (BIT(1)|BIT(2)|BIT(3))         // RSVD.
#define DBG0__dis_wc                                                 (BIT(0))                       // dis_wc.
#define DBG1                                                         (BASE_MC6C_REG_CORT1 + 0x00000304) // 0x11000304
#define DBG1__RSVD                                                   (BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DBG1__dis_hif                                                (BIT(1))                       // dis_hif.
#define DBG1__dis_dq                                                 (BIT(0))                       // dis_dq.
#define DBGCAM                                                       (BASE_MC6C_REG_CORT1 + 0x00000308) // 0x11000308
#define DBGCAM__RSVD                                                 (BIT(30)|BIT(31))              // RSVD.
#define DBGCAM__wr_data_pipeline_empty                               (BIT(29))                      // wr_data_pipeline_empty.
#define DBGCAM__rd_data_pipeline_empty                               (BIT(28))                      // rd_data_pipeline_empty.
#define DBGCAM_1__RSVD                                               (BIT(27))                      // RSVD.
#define DBGCAM__dbg_wr_q_empty                                       (BIT(26))                      // dbg_wr_q_empty.
#define DBGCAM__dbg_rd_q_empty                                       (BIT(25))                      // dbg_rd_q_empty.
#define DBGCAM__dbg_stall                                            (BIT(24))                      // dbg_stall.
#define DBGCAM_2__RSVD                                               (BIT(22)|BIT(23))              // RSVD.
#define DBGCAM__dbg_w_q_depth                                        (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // dbg_w_q_depth.
#define DBGCAM_3__RSVD                                               (BIT(14)|BIT(15))              // RSVD.
#define DBGCAM__dbg_lpr_q_depth                                      (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // dbg_lpr_q_depth.
#define DBGCAM_4__RSVD                                               (BIT(6)|BIT(7))                // RSVD.
#define DBGCAM__dbg_hpr_q_depth                                      (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // dbg_hpr_q_depth.
#define DBGCMD                                                       (BASE_MC6C_REG_CORT1 + 0x0000030c) // 0x1100030c
#define DBGCMD__RSVD                                                 (BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DBGCMD__ctrlupd                                              (BIT(5))                       // ctrlupd.
#define DBGCMD__zq_calib_short                                       (BIT(4))                       // zq_calib_short.
#define DBGCMD__rank3_refresh                                        (BIT(3))                       // rank3_refresh.
#define DBGCMD__rank2_refresh                                        (BIT(2))                       // rank2_refresh.
#define DBGCMD__rank1_refresh                                        (BIT(1))                       // rank1_refresh.
#define DBGCMD__rank0_refresh                                        (BIT(0))                       // rank0_refresh.
#define DBGSTAT                                                      (BASE_MC6C_REG_CORT1 + 0x00000310) // 0x11000310
#define DBGSTAT__RSVD                                                (BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DBGSTAT__ctrlupd_busy                                        (BIT(5))                       // ctrlupd_busy.
#define DBGSTAT__zq_calib_short_busy                                 (BIT(4))                       // zq_calib_short_busy.
#define DBGSTAT__rank3_refresh_busy                                  (BIT(3))                       // rank3_refresh_busy.
#define DBGSTAT__rank2_refresh_busy                                  (BIT(2))                       // rank2_refresh_busy.
#define DBGSTAT__rank1_refresh_busy                                  (BIT(1))                       // rank1_refresh_busy.
#define DBGSTAT__rank0_refresh_busy                                  (BIT(0))                       // rank0_refresh_busy.
#define SWCTL                                                        (BASE_MC6C_REG_CORT1 + 0x00000320) // 0x11000320
#define SWCTL__RSVD                                                  (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define SWCTL__sw_done                                               (BIT(0))                       // sw_done.
#define SWSTAT                                                       (BASE_MC6C_REG_CORT1 + 0x00000324) // 0x11000324
#define SWSTAT__RSVD                                                 (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define SWSTAT__sw_done_ack                                          (BIT(0))                       // sw_done_ack.
#define SWCTLSTATIC                                                  (BASE_MC6C_REG_CORT1 + 0x00000328) // 0x11000328
#define SWCTLSTATIC__RSVD                                            (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define SWCTLSTATIC__sw_static_unlock                                (BIT(0))                       // sw_static_unlock.
#define POISONCFG                                                    (BASE_MC6C_REG_CORT1 + 0x0000036c) // 0x1100036c
#define POISONCFG__RSVD                                              (BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define POISONCFG__rd_poison_intr_clr                                (BIT(24))                      // rd_poison_intr_clr.
#define POISONCFG_1__RSVD                                            (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define POISONCFG__rd_poison_intr_en                                 (BIT(20))                      // rd_poison_intr_en.
#define POISONCFG_2__RSVD                                            (BIT(17)|BIT(18)|BIT(19))      // RSVD.
#define POISONCFG__rd_poison_slverr_en                               (BIT(16))                      // rd_poison_slverr_en.
#define POISONCFG_3__RSVD                                            (BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define POISONCFG__wr_poison_intr_clr                                (BIT(8))                       // wr_poison_intr_clr.
#define POISONCFG_4__RSVD                                            (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define POISONCFG__wr_poison_intr_en                                 (BIT(4))                       // wr_poison_intr_en.
#define POISONCFG_5__RSVD                                            (BIT(1)|BIT(2)|BIT(3))         // RSVD.
#define POISONCFG__wr_poison_slverr_en                               (BIT(0))                       // wr_poison_slverr_en.
#define POISONSTAT                                                   (BASE_MC6C_REG_CORT1 + 0x00000370) // 0x11000370
#define POISONSTAT__RSVD                                             (BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define POISONSTAT__rd_poison_intr_5                                 (BIT(21))                      // rd_poison_intr_5.
#define POISONSTAT__rd_poison_intr_4                                 (BIT(20))                      // rd_poison_intr_4.
#define POISONSTAT__rd_poison_intr_3                                 (BIT(19))                      // rd_poison_intr_3.
#define POISONSTAT__rd_poison_intr_2                                 (BIT(18))                      // rd_poison_intr_2.
#define POISONSTAT__rd_poison_intr_1                                 (BIT(17))                      // rd_poison_intr_1.
#define POISONSTAT__rd_poison_intr_0                                 (BIT(16))                      // rd_poison_intr_0.
#define POISONSTAT_1__RSVD                                           (BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define POISONSTAT__wr_poison_intr_5                                 (BIT(5))                       // wr_poison_intr_5.
#define POISONSTAT__wr_poison_intr_4                                 (BIT(4))                       // wr_poison_intr_4.
#define POISONSTAT__wr_poison_intr_3                                 (BIT(3))                       // wr_poison_intr_3.
#define POISONSTAT__wr_poison_intr_2                                 (BIT(2))                       // wr_poison_intr_2.
#define POISONSTAT__wr_poison_intr_1                                 (BIT(1))                       // wr_poison_intr_1.
#define POISONSTAT__wr_poison_intr_0                                 (BIT(0))                       // wr_poison_intr_0.
#define DERATESTAT                                                   (BASE_MC6C_REG_CORT1 + 0x000003f0) // 0x110003f0
#define DERATESTAT__RSVD                                             (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DERATESTAT__derate_temp_limit_intr                           (BIT(0))                       // derate_temp_limit_intr.
#define PSTAT                                                        (BASE_MC6C_REG_CORT1 + 0x000003fc) // 0x110003fc
#define PSTAT__RSVD                                                  (BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PSTAT__wr_port_busy_5                                        (BIT(21))                      // wr_port_busy_5.
#define PSTAT__wr_port_busy_4                                        (BIT(20))                      // wr_port_busy_4.
#define PSTAT__wr_port_busy_3                                        (BIT(19))                      // wr_port_busy_3.
#define PSTAT__wr_port_busy_2                                        (BIT(18))                      // wr_port_busy_2.
#define PSTAT__wr_port_busy_1                                        (BIT(17))                      // wr_port_busy_1.
#define PSTAT__wr_port_busy_0                                        (BIT(16))                      // wr_port_busy_0.
#define PSTAT_1__RSVD                                                (BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PSTAT__rd_port_busy_5                                        (BIT(5))                       // rd_port_busy_5.
#define PSTAT__rd_port_busy_4                                        (BIT(4))                       // rd_port_busy_4.
#define PSTAT__rd_port_busy_3                                        (BIT(3))                       // rd_port_busy_3.
#define PSTAT__rd_port_busy_2                                        (BIT(2))                       // rd_port_busy_2.
#define PSTAT__rd_port_busy_1                                        (BIT(1))                       // rd_port_busy_1.
#define PSTAT__rd_port_busy_0                                        (BIT(0))                       // rd_port_busy_0.
#define PCCFG                                                        (BASE_MC6C_REG_CORT1 + 0x00000400) // 0x11000400
#define PCCFG__RSVD                                                  (BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCCFG__bl_exp_mode                                           (BIT(8))                       // bl_exp_mode.
#define PCCFG_1__RSVD                                                (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define PCCFG__pagematch_limit                                       (BIT(4))                       // pagematch_limit.
#define PCCFG_2__RSVD                                                (BIT(1)|BIT(2)|BIT(3))         // RSVD.
#define PCCFG__go2critical_en                                        (BIT(0))                       // go2critical_en.
#define PCFGR_0                                                      (BASE_MC6C_REG_CORT1 + 0x00000404) // 0x11000404
#define PCFGR_0__RSVD                                                (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGR_0__rd_port_pagematch_en                                (BIT(14))                      // rd_port_pagematch_en.
#define PCFGR_0__rd_port_urgent_en                                   (BIT(13))                      // rd_port_urgent_en.
#define PCFGR_0__rd_port_aging_en                                    (BIT(12))                      // rd_port_aging_en.
#define PCFGR_0_1__RSVD                                              (BIT(10)|BIT(11))              // RSVD.
#define PCFGR_0__rd_port_priority                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // rd_port_priority.
#define PCFGW_0                                                      (BASE_MC6C_REG_CORT1 + 0x00000408) // 0x11000408
#define PCFGW_0__RSVD                                                (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGW_0__wr_port_pagematch_en                                (BIT(14))                      // wr_port_pagematch_en.
#define PCFGW_0__wr_port_urgent_en                                   (BIT(13))                      // wr_port_urgent_en.
#define PCFGW_0__wr_port_aging_en                                    (BIT(12))                      // wr_port_aging_en.
#define PCFGW_0_1__RSVD                                              (BIT(10)|BIT(11))              // RSVD.
#define PCFGW_0__wr_port_priority                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // wr_port_priority.
#define PCTRL_0                                                      (BASE_MC6C_REG_CORT1 + 0x00000490) // 0x11000490
#define PCTRL_0__RSVD                                                (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCTRL_0__port_en                                             (BIT(0))                       // port_en.
#define PCFGQOS0_0                                                   (BASE_MC6C_REG_CORT1 + 0x00000494) // 0x11000494
#define PCFGQOS0_0__RSVD                                             (BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGQOS0_0__rqos_map_region1                                 (BIT(20)|BIT(21))              // rqos_map_region1.
#define PCFGQOS0_0_1__RSVD                                           (BIT(18)|BIT(19))              // RSVD.
#define PCFGQOS0_0__rqos_map_region0                                 (BIT(16)|BIT(17))              // rqos_map_region0.
#define PCFGQOS0_0_2__RSVD                                           (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGQOS0_0__rqos_map_level1                                  (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // rqos_map_level1.
#define PCFGQOS1_0                                                   (BASE_MC6C_REG_CORT1 + 0x00000498) // 0x11000498
#define PCFGQOS1_0__RSVD                                             (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGQOS1_0__rqos_map_timeoutr                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // rqos_map_timeoutr.
#define PCFGQOS1_0_1__RSVD                                           (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGQOS1_0__rqos_map_timeoutb                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // rqos_map_timeoutb.
#define PCFGWQOS0_0                                                  (BASE_MC6C_REG_CORT1 + 0x0000049c) // 0x1100049c
#define PCFGWQOS0_0__RSVD                                            (BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGWQOS0_0__wqos_map_region2                                (BIT(24)|BIT(25))              // wqos_map_region2.
#define PCFGWQOS0_0_1__RSVD                                          (BIT(22)|BIT(23))              // RSVD.
#define PCFGWQOS0_0__wqos_map_region1                                (BIT(20)|BIT(21))              // wqos_map_region1.
#define PCFGWQOS0_0_2__RSVD                                          (BIT(18)|BIT(19))              // RSVD.
#define PCFGWQOS0_0__wqos_map_region0                                (BIT(16)|BIT(17))              // wqos_map_region0.
#define PCFGWQOS0_0_3__RSVD                                          (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGWQOS0_0__wqos_map_level2                                 (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // wqos_map_level2.
#define PCFGWQOS0_0_4__RSVD                                          (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define PCFGWQOS0_0__wqos_map_level1                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // wqos_map_level1.
#define PCFGWQOS1_0                                                  (BASE_MC6C_REG_CORT1 + 0x000004a0) // 0x110004a0
#define PCFGWQOS1_0__RSVD                                            (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGWQOS1_0__wqos_map_timeout2                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // wqos_map_timeout2.
#define PCFGWQOS1_0_1__RSVD                                          (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGWQOS1_0__wqos_map_timeout1                               (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // wqos_map_timeout1.
#define PCFGR_1                                                      (BASE_MC6C_REG_CORT1 + 0x000004b4) // 0x110004b4
#define PCFGR_1__RSVD                                                (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGR_1__rd_port_pagematch_en                                (BIT(14))                      // rd_port_pagematch_en.
#define PCFGR_1__rd_port_urgent_en                                   (BIT(13))                      // rd_port_urgent_en.
#define PCFGR_1__rd_port_aging_en                                    (BIT(12))                      // rd_port_aging_en.
#define PCFGR_1_1__RSVD                                              (BIT(10)|BIT(11))              // RSVD.
#define PCFGR_1__rd_port_priority                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // rd_port_priority.
#define PCFGW_1                                                      (BASE_MC6C_REG_CORT1 + 0x000004b8) // 0x110004b8
#define PCFGW_1__RSVD                                                (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGW_1__wr_port_pagematch_en                                (BIT(14))                      // wr_port_pagematch_en.
#define PCFGW_1__wr_port_urgent_en                                   (BIT(13))                      // wr_port_urgent_en.
#define PCFGW_1__wr_port_aging_en                                    (BIT(12))                      // wr_port_aging_en.
#define PCFGW_1_1__RSVD                                              (BIT(10)|BIT(11))              // RSVD.
#define PCFGW_1__wr_port_priority                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // wr_port_priority.
#define PCTRL_1                                                      (BASE_MC6C_REG_CORT1 + 0x00000540) // 0x11000540
#define PCTRL_1__RSVD                                                (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCTRL_1__port_en                                             (BIT(0))                       // port_en.
#define PCFGQOS0_1                                                   (BASE_MC6C_REG_CORT1 + 0x00000544) // 0x11000544
#define PCFGQOS0_1__RSVD                                             (BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGQOS0_1__rqos_map_region1                                 (BIT(20)|BIT(21))              // rqos_map_region1.
#define PCFGQOS0_1_1__RSVD                                           (BIT(18)|BIT(19))              // RSVD.
#define PCFGQOS0_1__rqos_map_region0                                 (BIT(16)|BIT(17))              // rqos_map_region0.
#define PCFGQOS0_1_2__RSVD                                           (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGQOS0_1__rqos_map_level1                                  (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // rqos_map_level1.
#define PCFGQOS1_1                                                   (BASE_MC6C_REG_CORT1 + 0x00000548) // 0x11000548
#define PCFGQOS1_1__RSVD                                             (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGQOS1_1__rqos_map_timeoutr                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // rqos_map_timeoutr.
#define PCFGQOS1_1_1__RSVD                                           (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGQOS1_1__rqos_map_timeoutb                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // rqos_map_timeoutb.
#define PCFGWQOS0_1                                                  (BASE_MC6C_REG_CORT1 + 0x0000054c) // 0x1100054c
#define PCFGWQOS0_1__RSVD                                            (BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGWQOS0_1__wqos_map_region2                                (BIT(24)|BIT(25))              // wqos_map_region2.
#define PCFGWQOS0_1_1__RSVD                                          (BIT(22)|BIT(23))              // RSVD.
#define PCFGWQOS0_1__wqos_map_region1                                (BIT(20)|BIT(21))              // wqos_map_region1.
#define PCFGWQOS0_1_2__RSVD                                          (BIT(18)|BIT(19))              // RSVD.
#define PCFGWQOS0_1__wqos_map_region0                                (BIT(16)|BIT(17))              // wqos_map_region0.
#define PCFGWQOS0_1_3__RSVD                                          (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGWQOS0_1__wqos_map_level2                                 (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // wqos_map_level2.
#define PCFGWQOS0_1_4__RSVD                                          (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define PCFGWQOS0_1__wqos_map_level1                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // wqos_map_level1.
#define PCFGWQOS1_1                                                  (BASE_MC6C_REG_CORT1 + 0x00000550) // 0x11000550
#define PCFGWQOS1_1__RSVD                                            (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGWQOS1_1__wqos_map_timeout2                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // wqos_map_timeout2.
#define PCFGWQOS1_1_1__RSVD                                          (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGWQOS1_1__wqos_map_timeout1                               (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // wqos_map_timeout1.
#define PCFGR_2                                                      (BASE_MC6C_REG_CORT1 + 0x00000564) // 0x11000564
#define PCFGR_2__RSVD                                                (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGR_2__rd_port_pagematch_en                                (BIT(14))                      // rd_port_pagematch_en.
#define PCFGR_2__rd_port_urgent_en                                   (BIT(13))                      // rd_port_urgent_en.
#define PCFGR_2__rd_port_aging_en                                    (BIT(12))                      // rd_port_aging_en.
#define PCFGR_2_1__RSVD                                              (BIT(10)|BIT(11))              // RSVD.
#define PCFGR_2__rd_port_priority                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // rd_port_priority.
#define PCFGW_2                                                      (BASE_MC6C_REG_CORT1 + 0x00000568) // 0x11000568
#define PCFGW_2__RSVD                                                (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGW_2__wr_port_pagematch_en                                (BIT(14))                      // wr_port_pagematch_en.
#define PCFGW_2__wr_port_urgent_en                                   (BIT(13))                      // wr_port_urgent_en.
#define PCFGW_2__wr_port_aging_en                                    (BIT(12))                      // wr_port_aging_en.
#define PCFGW_2_1__RSVD                                              (BIT(10)|BIT(11))              // RSVD.
#define PCFGW_2__wr_port_priority                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // wr_port_priority.
#define PCTRL_2                                                      (BASE_MC6C_REG_CORT1 + 0x000005f0) // 0x110005f0
#define PCTRL_2__RSVD                                                (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCTRL_2__port_en                                             (BIT(0))                       // port_en.
#define PCFGQOS0_2                                                   (BASE_MC6C_REG_CORT1 + 0x000005f4) // 0x110005f4
#define PCFGQOS0_2__RSVD                                             (BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGQOS0_2__rqos_map_region1                                 (BIT(20)|BIT(21))              // rqos_map_region1.
#define PCFGQOS0_2_1__RSVD                                           (BIT(18)|BIT(19))              // RSVD.
#define PCFGQOS0_2__rqos_map_region0                                 (BIT(16)|BIT(17))              // rqos_map_region0.
#define PCFGQOS0_2_2__RSVD                                           (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGQOS0_2__rqos_map_level1                                  (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // rqos_map_level1.
#define PCFGQOS1_2                                                   (BASE_MC6C_REG_CORT1 + 0x000005f8) // 0x110005f8
#define PCFGQOS1_2__RSVD                                             (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGQOS1_2__rqos_map_timeoutr                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // rqos_map_timeoutr.
#define PCFGQOS1_2_1__RSVD                                           (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGQOS1_2__rqos_map_timeoutb                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // rqos_map_timeoutb.
#define PCFGWQOS0_2                                                  (BASE_MC6C_REG_CORT1 + 0x000005fc) // 0x110005fc
#define PCFGWQOS0_2__RSVD                                            (BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGWQOS0_2__wqos_map_region2                                (BIT(24)|BIT(25))              // wqos_map_region2.
#define PCFGWQOS0_2_1__RSVD                                          (BIT(22)|BIT(23))              // RSVD.
#define PCFGWQOS0_2__wqos_map_region1                                (BIT(20)|BIT(21))              // wqos_map_region1.
#define PCFGWQOS0_2_2__RSVD                                          (BIT(18)|BIT(19))              // RSVD.
#define PCFGWQOS0_2__wqos_map_region0                                (BIT(16)|BIT(17))              // wqos_map_region0.
#define PCFGWQOS0_2_3__RSVD                                          (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGWQOS0_2__wqos_map_level2                                 (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // wqos_map_level2.
#define PCFGWQOS0_2_4__RSVD                                          (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define PCFGWQOS0_2__wqos_map_level1                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // wqos_map_level1.
#define PCFGWQOS1_2                                                  (BASE_MC6C_REG_CORT1 + 0x00000600) // 0x11000600
#define PCFGWQOS1_2__RSVD                                            (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGWQOS1_2__wqos_map_timeout2                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // wqos_map_timeout2.
#define PCFGWQOS1_2_1__RSVD                                          (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGWQOS1_2__wqos_map_timeout1                               (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // wqos_map_timeout1.
#define PCFGR_3                                                      (BASE_MC6C_REG_CORT1 + 0x00000614) // 0x11000614
#define PCFGR_3__RSVD                                                (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGR_3__rd_port_pagematch_en                                (BIT(14))                      // rd_port_pagematch_en.
#define PCFGR_3__rd_port_urgent_en                                   (BIT(13))                      // rd_port_urgent_en.
#define PCFGR_3__rd_port_aging_en                                    (BIT(12))                      // rd_port_aging_en.
#define PCFGR_3_1__RSVD                                              (BIT(10)|BIT(11))              // RSVD.
#define PCFGR_3__rd_port_priority                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // rd_port_priority.
#define PCFGW_3                                                      (BASE_MC6C_REG_CORT1 + 0x00000618) // 0x11000618
#define PCFGW_3__RSVD                                                (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGW_3__wr_port_pagematch_en                                (BIT(14))                      // wr_port_pagematch_en.
#define PCFGW_3__wr_port_urgent_en                                   (BIT(13))                      // wr_port_urgent_en.
#define PCFGW_3__wr_port_aging_en                                    (BIT(12))                      // wr_port_aging_en.
#define PCFGW_3_1__RSVD                                              (BIT(10)|BIT(11))              // RSVD.
#define PCFGW_3__wr_port_priority                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // wr_port_priority.
#define PCTRL_3                                                      (BASE_MC6C_REG_CORT1 + 0x000006a0) // 0x110006a0
#define PCTRL_3__RSVD                                                (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCTRL_3__port_en                                             (BIT(0))                       // port_en.
#define PCFGQOS0_3                                                   (BASE_MC6C_REG_CORT1 + 0x000006a4) // 0x110006a4
#define PCFGQOS0_3__RSVD                                             (BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGQOS0_3__rqos_map_region1                                 (BIT(20)|BIT(21))              // rqos_map_region1.
#define PCFGQOS0_3_1__RSVD                                           (BIT(18)|BIT(19))              // RSVD.
#define PCFGQOS0_3__rqos_map_region0                                 (BIT(16)|BIT(17))              // rqos_map_region0.
#define PCFGQOS0_3_2__RSVD                                           (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGQOS0_3__rqos_map_level1                                  (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // rqos_map_level1.
#define PCFGQOS1_3                                                   (BASE_MC6C_REG_CORT1 + 0x000006a8) // 0x110006a8
#define PCFGQOS1_3__RSVD                                             (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGQOS1_3__rqos_map_timeoutr                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // rqos_map_timeoutr.
#define PCFGQOS1_3_1__RSVD                                           (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGQOS1_3__rqos_map_timeoutb                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // rqos_map_timeoutb.
#define PCFGWQOS0_3                                                  (BASE_MC6C_REG_CORT1 + 0x000006ac) // 0x110006ac
#define PCFGWQOS0_3__RSVD                                            (BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGWQOS0_3__wqos_map_region2                                (BIT(24)|BIT(25))              // wqos_map_region2.
#define PCFGWQOS0_3_1__RSVD                                          (BIT(22)|BIT(23))              // RSVD.
#define PCFGWQOS0_3__wqos_map_region1                                (BIT(20)|BIT(21))              // wqos_map_region1.
#define PCFGWQOS0_3_2__RSVD                                          (BIT(18)|BIT(19))              // RSVD.
#define PCFGWQOS0_3__wqos_map_region0                                (BIT(16)|BIT(17))              // wqos_map_region0.
#define PCFGWQOS0_3_3__RSVD                                          (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGWQOS0_3__wqos_map_level2                                 (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // wqos_map_level2.
#define PCFGWQOS0_3_4__RSVD                                          (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define PCFGWQOS0_3__wqos_map_level1                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // wqos_map_level1.
#define PCFGWQOS1_3                                                  (BASE_MC6C_REG_CORT1 + 0x000006b0) // 0x110006b0
#define PCFGWQOS1_3__RSVD                                            (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGWQOS1_3__wqos_map_timeout2                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // wqos_map_timeout2.
#define PCFGWQOS1_3_1__RSVD                                          (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGWQOS1_3__wqos_map_timeout1                               (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // wqos_map_timeout1.
#define PCFGR_4                                                      (BASE_MC6C_REG_CORT1 + 0x000006c4) // 0x110006c4
#define PCFGR_4__RSVD                                                (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGR_4__rd_port_pagematch_en                                (BIT(14))                      // rd_port_pagematch_en.
#define PCFGR_4__rd_port_urgent_en                                   (BIT(13))                      // rd_port_urgent_en.
#define PCFGR_4__rd_port_aging_en                                    (BIT(12))                      // rd_port_aging_en.
#define PCFGR_4_1__RSVD                                              (BIT(10)|BIT(11))              // RSVD.
#define PCFGR_4__rd_port_priority                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // rd_port_priority.
#define PCFGW_4                                                      (BASE_MC6C_REG_CORT1 + 0x000006c8) // 0x110006c8
#define PCFGW_4__RSVD                                                (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGW_4__wr_port_pagematch_en                                (BIT(14))                      // wr_port_pagematch_en.
#define PCFGW_4__wr_port_urgent_en                                   (BIT(13))                      // wr_port_urgent_en.
#define PCFGW_4__wr_port_aging_en                                    (BIT(12))                      // wr_port_aging_en.
#define PCFGW_4_1__RSVD                                              (BIT(10)|BIT(11))              // RSVD.
#define PCFGW_4__wr_port_priority                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // wr_port_priority.
#define PCTRL_4                                                      (BASE_MC6C_REG_CORT1 + 0x00000750) // 0x11000750
#define PCTRL_4__RSVD                                                (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCTRL_4__port_en                                             (BIT(0))                       // port_en.
#define PCFGQOS0_4                                                   (BASE_MC6C_REG_CORT1 + 0x00000754) // 0x11000754
#define PCFGQOS0_4__RSVD                                             (BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGQOS0_4__rqos_map_region1                                 (BIT(20)|BIT(21))              // rqos_map_region1.
#define PCFGQOS0_4_1__RSVD                                           (BIT(18)|BIT(19))              // RSVD.
#define PCFGQOS0_4__rqos_map_region0                                 (BIT(16)|BIT(17))              // rqos_map_region0.
#define PCFGQOS0_4_2__RSVD                                           (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGQOS0_4__rqos_map_level1                                  (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // rqos_map_level1.
#define PCFGQOS1_4                                                   (BASE_MC6C_REG_CORT1 + 0x00000758) // 0x11000758
#define PCFGQOS1_4__RSVD                                             (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGQOS1_4__rqos_map_timeoutr                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // rqos_map_timeoutr.
#define PCFGQOS1_4_1__RSVD                                           (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGQOS1_4__rqos_map_timeoutb                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // rqos_map_timeoutb.
#define PCFGWQOS0_4                                                  (BASE_MC6C_REG_CORT1 + 0x0000075c) // 0x1100075c
#define PCFGWQOS0_4__RSVD                                            (BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGWQOS0_4__wqos_map_region2                                (BIT(24)|BIT(25))              // wqos_map_region2.
#define PCFGWQOS0_4_1__RSVD                                          (BIT(22)|BIT(23))              // RSVD.
#define PCFGWQOS0_4__wqos_map_region1                                (BIT(20)|BIT(21))              // wqos_map_region1.
#define PCFGWQOS0_4_2__RSVD                                          (BIT(18)|BIT(19))              // RSVD.
#define PCFGWQOS0_4__wqos_map_region0                                (BIT(16)|BIT(17))              // wqos_map_region0.
#define PCFGWQOS0_4_3__RSVD                                          (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGWQOS0_4__wqos_map_level2                                 (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // wqos_map_level2.
#define PCFGWQOS0_4_4__RSVD                                          (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define PCFGWQOS0_4__wqos_map_level1                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // wqos_map_level1.
#define PCFGWQOS1_4                                                  (BASE_MC6C_REG_CORT1 + 0x00000760) // 0x11000760
#define PCFGWQOS1_4__RSVD                                            (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGWQOS1_4__wqos_map_timeout2                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // wqos_map_timeout2.
#define PCFGWQOS1_4_1__RSVD                                          (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGWQOS1_4__wqos_map_timeout1                               (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // wqos_map_timeout1.
#define PCFGR_5                                                      (BASE_MC6C_REG_CORT1 + 0x00000774) // 0x11000774
#define PCFGR_5__RSVD                                                (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGR_5__rd_port_pagematch_en                                (BIT(14))                      // rd_port_pagematch_en.
#define PCFGR_5__rd_port_urgent_en                                   (BIT(13))                      // rd_port_urgent_en.
#define PCFGR_5__rd_port_aging_en                                    (BIT(12))                      // rd_port_aging_en.
#define PCFGR_5_1__RSVD                                              (BIT(10)|BIT(11))              // RSVD.
#define PCFGR_5__rd_port_priority                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // rd_port_priority.
#define PCFGW_5                                                      (BASE_MC6C_REG_CORT1 + 0x00000778) // 0x11000778
#define PCFGW_5__RSVD                                                (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGW_5__wr_port_pagematch_en                                (BIT(14))                      // wr_port_pagematch_en.
#define PCFGW_5__wr_port_urgent_en                                   (BIT(13))                      // wr_port_urgent_en.
#define PCFGW_5__wr_port_aging_en                                    (BIT(12))                      // wr_port_aging_en.
#define PCFGW_5_1__RSVD                                              (BIT(10)|BIT(11))              // RSVD.
#define PCFGW_5__wr_port_priority                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // wr_port_priority.
#define PCTRL_5                                                      (BASE_MC6C_REG_CORT1 + 0x00000800) // 0x11000800
#define PCTRL_5__RSVD                                                (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCTRL_5__port_en                                             (BIT(0))                       // port_en.
#define PCFGQOS0_5                                                   (BASE_MC6C_REG_CORT1 + 0x00000804) // 0x11000804
#define PCFGQOS0_5__RSVD                                             (BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGQOS0_5__rqos_map_region1                                 (BIT(20)|BIT(21))              // rqos_map_region1.
#define PCFGQOS0_5_1__RSVD                                           (BIT(18)|BIT(19))              // RSVD.
#define PCFGQOS0_5__rqos_map_region0                                 (BIT(16)|BIT(17))              // rqos_map_region0.
#define PCFGQOS0_5_2__RSVD                                           (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGQOS0_5__rqos_map_level1                                  (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // rqos_map_level1.
#define PCFGQOS1_5                                                   (BASE_MC6C_REG_CORT1 + 0x00000808) // 0x11000808
#define PCFGQOS1_5__RSVD                                             (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGQOS1_5__rqos_map_timeoutr                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // rqos_map_timeoutr.
#define PCFGQOS1_5_1__RSVD                                           (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGQOS1_5__rqos_map_timeoutb                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // rqos_map_timeoutb.
#define PCFGWQOS0_5                                                  (BASE_MC6C_REG_CORT1 + 0x0000080c) // 0x1100080c
#define PCFGWQOS0_5__RSVD                                            (BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGWQOS0_5__wqos_map_region2                                (BIT(24)|BIT(25))              // wqos_map_region2.
#define PCFGWQOS0_5_1__RSVD                                          (BIT(22)|BIT(23))              // RSVD.
#define PCFGWQOS0_5__wqos_map_region1                                (BIT(20)|BIT(21))              // wqos_map_region1.
#define PCFGWQOS0_5_2__RSVD                                          (BIT(18)|BIT(19))              // RSVD.
#define PCFGWQOS0_5__wqos_map_region0                                (BIT(16)|BIT(17))              // wqos_map_region0.
#define PCFGWQOS0_5_3__RSVD                                          (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGWQOS0_5__wqos_map_level2                                 (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // wqos_map_level2.
#define PCFGWQOS0_5_4__RSVD                                          (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define PCFGWQOS0_5__wqos_map_level1                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // wqos_map_level1.
#define PCFGWQOS1_5                                                  (BASE_MC6C_REG_CORT1 + 0x00000810) // 0x11000810
#define PCFGWQOS1_5__RSVD                                            (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PCFGWQOS1_5__wqos_map_timeout2                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // wqos_map_timeout2.
#define PCFGWQOS1_5_1__RSVD                                          (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define PCFGWQOS1_5__wqos_map_timeout1                               (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // wqos_map_timeout1.
#define UMCTL2_VER_NUMBER                                            (BASE_MC6C_REG_CORT1 + 0x00000ff0) // 0x11000ff0
#define UMCTL2_VER_TYPE                                              (BASE_MC6C_REG_CORT1 + 0x00000ff4) // 0x11000ff4
#define DERATEEN_1                                                   (BASE_MC6C_REG_CORT1 + 0x00002020) // 0x11002020
#define DERATEEN_3__RSVD                                             (BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DERATEEN_1__derate_mr4_pause_fc                              (BIT(13))                      // derate_mr4_pause_fc.
#define DERATEEN_1__derate_mr4_tuf_dis                               (BIT(12))                      // derate_mr4_tuf_dis.
#define DERATEEN_4__RSVD                                             (BIT(11))                      // RSVD.
#define DERATEEN_1__rc_derate_value                                  (BIT(8)|BIT(9)|BIT(10))        // rc_derate_value.
#define DERATEEN_1__derate_byte                                      (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // derate_byte.
#define DERATEEN_5__RSVD                                             (BIT(3))                       // RSVD.
#define DERATEEN_1__derate_value                                     (BIT(1)|BIT(2))                // derate_value.
#define DERATEEN_1__derate_enable                                    (BIT(0))                       // derate_enable.
#define DERATEINT_1                                                  (BASE_MC6C_REG_CORT1 + 0x00002024) // 0x11002024
#define PWRTMG_1                                                     (BASE_MC6C_REG_CORT1 + 0x00002034) // 0x11002034
#define PWRTMG_2__RSVD                                               (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define PWRTMG_1__selfref_to_x32                                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // selfref_to_x32.
#define PWRTMG_1__t_dpd_x4096                                        (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // t_dpd_x4096.
#define PWRTMG_3__RSVD                                               (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define PWRTMG_1__powerdown_to_x32                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // powerdown_to_x32.
#define RFSHCTL0_1                                                   (BASE_MC6C_REG_CORT1 + 0x00002050) // 0x11002050
#define RFSHCTL0_5__RSVD                                             (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define RFSHCTL0_1__refresh_margin                                   (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // refresh_margin.
#define RFSHCTL0_6__RSVD                                             (BIT(17)|BIT(18)|BIT(19))      // RSVD.
#define RFSHCTL0_1__refresh_to_x1_x32                                (BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)) // refresh_to_x1_x32.
#define RFSHCTL0_7__RSVD                                             (BIT(10)|BIT(11))              // RSVD.
#define RFSHCTL0_1__refresh_burst                                    (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // refresh_burst.
#define RFSHCTL0_8__RSVD                                             (BIT(3))                       // RSVD.
#define RFSHCTL0_1__per_bank_refresh                                 (BIT(2))                       // per_bank_refresh.
#define RFSHCTL0_9__RSVD                                             (BIT(0)|BIT(1))                // RSVD.
#define RFSHTMG_1                                                    (BASE_MC6C_REG_CORT1 + 0x00002064) // 0x11002064
#define RFSHTMG_1__t_rfc_nom_x1_sel                                  (BIT(31))                      // t_rfc_nom_x1_sel.
#define RFSHTMG_2__RSVD                                              (BIT(28)|BIT(29)|BIT(30))      // RSVD.
#define RFSHTMG_1__t_rfc_nom_x1_x32                                  (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)) // t_rfc_nom_x1_x32.
#define RFSHTMG_1__lpddr3_trefbw_en                                  (BIT(15))                      // lpddr3_trefbw_en.
#define RFSHTMG_3__RSVD                                              (BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)) // RSVD.
#define RFSHTMG_1__t_rfc_min                                         (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // t_rfc_min.
#define RFSHTMG1_1                                                   (BASE_MC6C_REG_CORT1 + 0x00002068) // 0x11002068
#define RFSHTMG1_2__RSVD                                             (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define RFSHTMG1_1__t_pbr2pbr                                        (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // t_pbr2pbr.
#define RFSHTMG1_3__RSVD                                             (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define INIT3_1                                                      (BASE_MC6C_REG_CORT1 + 0x000020dc) // 0x110020dc
#define INIT3_1__mr                                                  (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // mr.
#define INIT3_1__emr                                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // emr.
#define INIT4_1                                                      (BASE_MC6C_REG_CORT1 + 0x000020e0) // 0x110020e0
#define INIT4_1__emr2                                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // emr2.
#define INIT4_1__emr3                                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // emr3.
#define INIT6_1                                                      (BASE_MC6C_REG_CORT1 + 0x000020e8) // 0x110020e8
#define INIT6_1__mr4                                                 (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // mr4.
#define INIT6_1__mr5                                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // mr5.
#define INIT7_1                                                      (BASE_MC6C_REG_CORT1 + 0x000020ec) // 0x110020ec
#define INIT7_1__mr22                                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // mr22.
#define INIT7_1__mr6                                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // mr6.
#define RANKCTL_1                                                    (BASE_MC6C_REG_CORT1 + 0x000020f4) // 0x110020f4
#define RANKCTL_2__RSVD                                              (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define RANKCTL_1__diff_rank_wr_gap_msb                              (BIT(26))                      // diff_rank_wr_gap_msb.
#define RANKCTL_3__RSVD                                              (BIT(25))                      // RSVD.
#define RANKCTL_1__diff_rank_rd_gap_msb                              (BIT(24))                      // diff_rank_rd_gap_msb.
#define RANKCTL_4__RSVD                                              (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define RANKCTL_1__max_rank_wr                                       (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // max_rank_wr.
#define RANKCTL_1__diff_rank_wr_gap                                  (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // diff_rank_wr_gap.
#define RANKCTL_1__diff_rank_rd_gap                                  (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // diff_rank_rd_gap.
#define RANKCTL_1__max_rank_rd                                       (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // max_rank_rd.
#define DRAMTMG0_1                                                   (BASE_MC6C_REG_CORT1 + 0x00002100) // 0x11002100
#define DRAMTMG0_4__RSVD                                             (BIT(31))                      // RSVD.
#define DRAMTMG0_1__wr2pre                                           (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // wr2pre.
#define DRAMTMG0_5__RSVD                                             (BIT(22)|BIT(23))              // RSVD.
#define DRAMTMG0_1__t_faw                                            (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // t_faw.
#define DRAMTMG0_6__RSVD                                             (BIT(15))                      // RSVD.
#define DRAMTMG0_1__t_ras_max                                        (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)) // t_ras_max.
#define DRAMTMG0_7__RSVD                                             (BIT(6)|BIT(7))                // RSVD.
#define DRAMTMG0_1__t_ras_min                                        (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // t_ras_min.
#define DRAMTMG1_1                                                   (BASE_MC6C_REG_CORT1 + 0x00002104) // 0x11002104
#define DRAMTMG1_3__RSVD                                             (BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DRAMTMG1_1__t_xp                                             (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // t_xp.
#define DRAMTMG1_4__RSVD                                             (BIT(14)|BIT(15))              // RSVD.
#define DRAMTMG1_1__rd2pre                                           (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // rd2pre.
#define DRAMTMG1_5__RSVD                                             (BIT(7))                       // RSVD.
#define DRAMTMG1_1__t_rc                                             (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // t_rc.
#define DRAMTMG2_1                                                   (BASE_MC6C_REG_CORT1 + 0x00002108) // 0x11002108
#define DRAMTMG2_4__RSVD                                             (BIT(30)|BIT(31))              // RSVD.
#define DRAMTMG2_1__write_latency                                    (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // write_latency.
#define DRAMTMG2_5__RSVD                                             (BIT(22)|BIT(23))              // RSVD.
#define DRAMTMG2_1__read_latency                                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // read_latency.
#define DRAMTMG2_6__RSVD                                             (BIT(14)|BIT(15))              // RSVD.
#define DRAMTMG2_1__rd2wr                                            (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // rd2wr.
#define DRAMTMG2_7__RSVD                                             (BIT(6)|BIT(7))                // RSVD.
#define DRAMTMG2_1__wr2rd                                            (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // wr2rd.
#define DRAMTMG3_1                                                   (BASE_MC6C_REG_CORT1 + 0x0000210c) // 0x1100210c
#define DRAMTMG3_3__RSVD                                             (BIT(30)|BIT(31))              // RSVD.
#define DRAMTMG3_1__t_mrw                                            (BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // t_mrw.
#define DRAMTMG3_4__RSVD                                             (BIT(18)|BIT(19))              // RSVD.
#define DRAMTMG3_1__t_mrd                                            (BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)) // t_mrd.
#define DRAMTMG3_5__RSVD                                             (BIT(10)|BIT(11))              // RSVD.
#define DRAMTMG3_1__t_mod                                            (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // t_mod.
#define DRAMTMG4_1                                                   (BASE_MC6C_REG_CORT1 + 0x00002110) // 0x11002110
#define DRAMTMG4_4__RSVD                                             (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DRAMTMG4_1__t_rcd                                            (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // t_rcd.
#define DRAMTMG4_5__RSVD                                             (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define DRAMTMG4_1__t_ccd                                            (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // t_ccd.
#define DRAMTMG4_6__RSVD                                             (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DRAMTMG4_1__t_rrd                                            (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // t_rrd.
#define DRAMTMG4_7__RSVD                                             (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DRAMTMG4_1__t_rp                                             (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // t_rp.
#define DRAMTMG5_1                                                   (BASE_MC6C_REG_CORT1 + 0x00002114) // 0x11002114
#define DRAMTMG5_4__RSVD                                             (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DRAMTMG5_1__t_cksrx                                          (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // t_cksrx.
#define DRAMTMG5_5__RSVD                                             (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define DRAMTMG5_1__t_cksre                                          (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // t_cksre.
#define DRAMTMG5_6__RSVD                                             (BIT(14)|BIT(15))              // RSVD.
#define DRAMTMG5_1__t_ckesr                                          (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // t_ckesr.
#define DRAMTMG5_7__RSVD                                             (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DRAMTMG5_1__t_cke                                            (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // t_cke.
#define DRAMTMG6_1                                                   (BASE_MC6C_REG_CORT1 + 0x00002118) // 0x11002118
#define DRAMTMG6_3__RSVD                                             (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DRAMTMG6_1__t_ckdpde                                         (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // t_ckdpde.
#define DRAMTMG6_4__RSVD                                             (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define DRAMTMG6_1__t_ckdpdx                                         (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // t_ckdpdx.
#define DRAMTMG6_5__RSVD                                             (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DRAMTMG6_1__t_ckcsx                                          (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // t_ckcsx.
#define DRAMTMG7_1                                                   (BASE_MC6C_REG_CORT1 + 0x0000211c) // 0x1100211c
#define DRAMTMG7_2__RSVD                                             (BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DRAMTMG7_1__t_ckpde                                          (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // t_ckpde.
#define DRAMTMG7_3__RSVD                                             (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define DRAMTMG7_1__t_ckpdx                                          (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // t_ckpdx.
#define DRAMTMG8_1                                                   (BASE_MC6C_REG_CORT1 + 0x00002120) // 0x11002120
#define DRAMTMG8_4__RSVD                                             (BIT(31))                      // RSVD.
#define DRAMTMG8_1__t_xs_fast_x32                                    (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // t_xs_fast_x32.
#define DRAMTMG8_5__RSVD                                             (BIT(23))                      // RSVD.
#define DRAMTMG8_1__t_xs_abort_x32                                   (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // t_xs_abort_x32.
#define DRAMTMG8_6__RSVD                                             (BIT(15))                      // RSVD.
#define DRAMTMG8_1__t_xs_dll_x32                                     (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)) // t_xs_dll_x32.
#define DRAMTMG8_7__RSVD                                             (BIT(7))                       // RSVD.
#define DRAMTMG8_1__t_xs_x32                                         (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // t_xs_x32.
#define DRAMTMG9_1                                                   (BASE_MC6C_REG_CORT1 + 0x00002124) // 0x11002124
#define DRAMTMG9_4__RSVD                                             (BIT(31))                      // RSVD.
#define DRAMTMG9_1__ddr4_wr_preamble                                 (BIT(30))                      // ddr4_wr_preamble.
#define DRAMTMG9_5__RSVD                                             (BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // RSVD.
#define DRAMTMG9_1__t_ccd_s                                          (BIT(16)|BIT(17)|BIT(18))      // t_ccd_s.
#define DRAMTMG9_6__RSVD                                             (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DRAMTMG9_1__t_rrd_s                                          (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // t_rrd_s.
#define DRAMTMG9_7__RSVD                                             (BIT(6)|BIT(7))                // RSVD.
#define DRAMTMG9_1__wr2rd_s                                          (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // wr2rd_s.
#define DRAMTMG11_1                                                  (BASE_MC6C_REG_CORT1 + 0x0000212c) // 0x1100212c
#define DRAMTMG11_4__RSVD                                            (BIT(31))                      // RSVD.
#define DRAMTMG11_1__post_mpsm_gap_x32                               (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // post_mpsm_gap_x32.
#define DRAMTMG11_5__RSVD                                            (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DRAMTMG11_1__t_mpx_lh                                        (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // t_mpx_lh.
#define DRAMTMG11_6__RSVD                                            (BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DRAMTMG11_1__t_mpx_s                                         (BIT(8)|BIT(9))                // t_mpx_s.
#define DRAMTMG11_7__RSVD                                            (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DRAMTMG11_1__t_ckmpe                                         (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // t_ckmpe.
#define DRAMTMG12_1                                                  (BASE_MC6C_REG_CORT1 + 0x00002130) // 0x11002130
#define DRAMTMG12_3__RSVD                                            (BIT(30)|BIT(31))              // RSVD.
#define DRAMTMG12_1__t_wr_mpr                                        (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // t_wr_mpr.
#define DRAMTMG12_4__RSVD                                            (BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define DRAMTMG12_1__t_cmdcke                                        (BIT(16)|BIT(17))              // t_cmdcke.
#define DRAMTMG12_5__RSVD                                            (BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DRAMTMG12_1__t_mrd_pda                                       (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // t_mrd_pda.
#define DRAMTMG13_1                                                  (BASE_MC6C_REG_CORT1 + 0x00002134) // 0x11002134
#define DRAMTMG13_3__RSVD                                            (BIT(31))                      // RSVD.
#define DRAMTMG13_1__odtloff                                         (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // odtloff.
#define DRAMTMG13_4__RSVD                                            (BIT(22)|BIT(23))              // RSVD.
#define DRAMTMG13_1__t_ccd_mw                                        (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // t_ccd_mw.
#define DRAMTMG13_5__RSVD                                            (BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DRAMTMG13_1__t_ppd                                           (BIT(0)|BIT(1)|BIT(2))         // t_ppd.
#define DRAMTMG14_1                                                  (BASE_MC6C_REG_CORT1 + 0x00002138) // 0x11002138
#define DRAMTMG14_1__RSVD                                            (BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DRAMTMG14_1__t_xsr                                           (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)) // t_xsr.
#define DRAMTMG15_1                                                  (BASE_MC6C_REG_CORT1 + 0x0000213c) // 0x1100213c
#define DRAMTMG15_1__en_dfi_lp_t_stab                                (BIT(31))                      // en_dfi_lp_t_stab.
#define DRAMTMG15_1__RSVD                                            (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // RSVD.
#define DRAMTMG15_1__t_stab_x32                                      (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)) // t_stab_x32.
#define ZQCTL0_1                                                     (BASE_MC6C_REG_CORT1 + 0x00002180) // 0x11002180
#define ZQCTL0_1__dis_auto_zq                                        (BIT(31))                      // dis_auto_zq.
#define ZQCTL0_1__dis_srx_zqcl                                       (BIT(30))                      // dis_srx_zqcl.
#define ZQCTL0_1__zq_resistor_shared                                 (BIT(29))                      // zq_resistor_shared.
#define ZQCTL0_1__dis_mpsmx_zqcl                                     (BIT(28))                      // dis_mpsmx_zqcl.
#define ZQCTL0_2__RSVD                                               (BIT(27))                      // RSVD.
#define ZQCTL0_1__t_zq_long_nop                                      (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // t_zq_long_nop.
#define ZQCTL0_3__RSVD                                               (BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define ZQCTL0_1__t_zq_short_nop                                     (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // t_zq_short_nop.
#define DFITMG0_1                                                    (BASE_MC6C_REG_CORT1 + 0x00002190) // 0x11002190
#define DFITMG0_3__RSVD                                              (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DFITMG0_1__dfi_t_ctrl_delay                                  (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // dfi_t_ctrl_delay.
#define DFITMG0_1__dfi_rddata_use_dfi_phy_clk                        (BIT(23))                      // dfi_rddata_use_dfi_phy_clk.
#define DFITMG0_1__dfi_t_rddata_en                                   (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // dfi_t_rddata_en.
#define DFITMG0_1__dfi_wrdata_use_dfi_phy_clk                        (BIT(15))                      // dfi_wrdata_use_dfi_phy_clk.
#define DFITMG0_4__RSVD                                              (BIT(14))                      // RSVD.
#define DFITMG0_1__dfi_tphy_wrdata                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // dfi_tphy_wrdata.
#define DFITMG0_5__RSVD                                              (BIT(6)|BIT(7))                // RSVD.
#define DFITMG0_1__dfi_tphy_wrlat                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // dfi_tphy_wrlat.
#define DFITMG1_1                                                    (BASE_MC6C_REG_CORT1 + 0x00002194) // 0x11002194
#define DFITMG1_1__dfi_t_cmd_lat                                     (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // dfi_t_cmd_lat.
#define DFITMG1_4__RSVD                                              (BIT(26)|BIT(27))              // RSVD.
#define DFITMG1_1__dfi_t_parin_lat                                   (BIT(24)|BIT(25))              // dfi_t_parin_lat.
#define DFITMG1_5__RSVD                                              (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DFITMG1_1__dfi_t_wrdata_delay                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // dfi_t_wrdata_delay.
#define DFITMG1_6__RSVD                                              (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define DFITMG1_1__dfi_t_dram_clk_disable                            (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // dfi_t_dram_clk_disable.
#define DFITMG1_7__RSVD                                              (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DFITMG1_1__dfi_t_dram_clk_enable                             (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // dfi_t_dram_clk_enable.
#define DFITMG2_1                                                    (BASE_MC6C_REG_CORT1 + 0x000021b4) // 0x110021b4
#define DFITMG2_2__RSVD                                              (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DFITMG2_1__dfi_tphy_rdcslat                                  (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)) // dfi_tphy_rdcslat.
#define DFITMG2_3__RSVD                                              (BIT(6)|BIT(7))                // RSVD.
#define DFITMG2_1__dfi_tphy_wrcslat                                  (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // dfi_tphy_wrcslat.
#define ODTCFG_1                                                     (BASE_MC6C_REG_CORT1 + 0x00002240) // 0x11002240
#define ODTCFG_5__RSVD                                               (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define ODTCFG_1__wr_odt_hold                                        (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // wr_odt_hold.
#define ODTCFG_6__RSVD                                               (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define ODTCFG_1__wr_odt_delay                                       (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // wr_odt_delay.
#define ODTCFG_7__RSVD                                               (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define ODTCFG_1__rd_odt_hold                                        (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // rd_odt_hold.
#define ODTCFG_8__RSVD                                               (BIT(7))                       // RSVD.
#define ODTCFG_1__rd_odt_delay                                       (BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // rd_odt_delay.
#define ODTCFG_9__RSVD                                               (BIT(0)|BIT(1))                // RSVD.
#define AXI_DCTRL_Reset                                              (BASE_MC6C_REG_CORT1 + 0x00004800) // 0x11004800
#define AXI_DCTRL_Reset__cke_pad_reset                               (BIT(4))                       // cke pad reset
#define AXI_DCTRL_Reset__Resetn_pad_reset                            (BIT(3))                       // Resetn_pad_reset
#define AXI_DCTRL_Reset__DTE_reset                                   (BIT(2))                       // DTE reset
#define AXI_DCTRL_Reset__DFIPHY_reset                                (BIT(1))                       // DDRPHY reset
#define AXI_DCTRL_Reset__UMCTL2_reset                                (BIT(0))                       // UMCTL2 reset
#define AXI_DCTRL_Control                                            (BASE_MC6C_REG_CORT1 + 0x00004802) // 0x11004802
#define AXI_DCTRL_Control__DFI_DATA_BYTE_DISABLE                     (BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // DDR byte disable control_ 1bit_byte with  bit_0_ for LSB and bit_8_ for ECC byte_ 1 _ byte disable _ 0 _ byte enable
#define AXI_DCTRL_Control__DDR_PHY_BIST_MODE                         (BIT(0))                       // DDR PHY BIST mode_ 0_ disable_ 1_ enable
#define Test_Pin_Mux_Select                                          (BASE_MC6C_REG_CORT1 + 0x00004804) // 0x11004804
#define Test_Pin_Mux_Select__AXI_port_sel                            (BIT(10)|BIT(11)|BIT(12))      // Select one of AXI port_5_0_ to send to test pin mux
#define Test_Pin_Mux_Select__araddr_sel                              (BIT(8)|BIT(9))                // Select which portion of aeaddr bus to send to test pin mux
#define Test_Pin_Mux_Select__awaddr_sel                              (BIT(6)|BIT(7))                // Select which portion of awaddr bus to send to test pin mux
#define Test_Pin_Mux_Select__test_mux_sel                            (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // Select signal group to send to GPIO test mux
#define UMCTL_AXI_Read_Mask                                          (BASE_MC6C_REG_CORT1 + 0x00004808) // 0x11004808
#define UMCTL_AXI_Read_Mask__Red_Queue_Mask_5                        (BIT(11))                      // When BIT is set_ it prevent port 5 read requesting to Red queue
#define UMCTL_AXI_Read_Mask__Blue_Queue_Mask_5                       (BIT(10))                      // When BIT is set_ it prevent port 5 read requesting to Blue queue
#define UMCTL_AXI_Read_Mask__Red_Queue_Mask_4                        (BIT(9))                       // When BIT is set_ it prevent port 4 read requesting to Red queue
#define UMCTL_AXI_Read_Mask__Blue_Queue_Mask_4                       (BIT(8))                       // When BIT is set_ it prevent port 4 read requesting to Blue queue
#define UMCTL_AXI_Read_Mask__Red_Queue_Mask_3                        (BIT(7))                       // When BIT is set_ it prevent port 3 read requesting to Red queue
#define UMCTL_AXI_Read_Mask__Blue_Queue_Mask_3                       (BIT(6))                       // When BIT is set_ it prevent port 3 read requesting to Blue queue
#define UMCTL_AXI_Read_Mask__Red_Queue_Mask_2                        (BIT(5))                       // When BIT is set_ it prevent port 2 read requesting to Red queue
#define UMCTL_AXI_Read_Mask__Blue_Queue_Mask_2                       (BIT(4))                       // When BIT is set_ it prevent port 2 read requesting to Blue queue
#define UMCTL_AXI_Read_Mask__Red_Queue_Mask_1                        (BIT(3))                       // When BIT is set_ it prevent port 1 read requesting to Red queue
#define UMCTL_AXI_Read_Mask__Blue_Queue_Mask_1                       (BIT(2))                       // When BIT is set_ it prevent port 1 read requesting to Blue queue
#define UMCTL_AXI_Read_Mask__Red_Queue_Mask_0                        (BIT(1))                       // When BIT is set_ it prevent port 0 read requesting to Red queue
#define UMCTL_AXI_Read_Mask__Blue_Queue_Mask_0                       (BIT(0))                       // When BIT is set_ it prevent port 0 read requesting to Blue queue
#define UMCTL_AXI_Write_Mask                                         (BASE_MC6C_REG_CORT1 + 0x0000480a) // 0x1100480a
#define UMCTL_AXI_Write_Mask__Write_Request_Mask_5                   (BIT(5))                       // When BIT is set_ it prevents port 5 write requesting to arbiter
#define UMCTL_AXI_Write_Mask__Write_Request_Mask_4                   (BIT(4))                       // When BIT is set_ it prevents port 4 write requesting to arbiter
#define UMCTL_AXI_Write_Mask__Write_Request_Mask_3                   (BIT(3))                       // When BIT is set_ it prevents port 3 write requesting to arbiter
#define UMCTL_AXI_Write_Mask__Write_Request_Mask_2                   (BIT(2))                       // When BIT is set_ it prevents port 2 write requesting to arbiter
#define UMCTL_AXI_Write_Mask__Write_Request_Mask_1                   (BIT(1))                       // When BIT is set_ it prevents port 1 write requesting to arbiter
#define UMCTL_AXI_Write_Mask__Write_Request_Mask_0                   (BIT(0))                       // When BIT is set_ it prevents port 0 write requesting to arbiter
#define UMCTL_AXI_QoS_Control_0                                      (BASE_MC6C_REG_CORT1 + 0x0000480c) // 0x1100480c
#define UMCTL_AXI_QoS_Control_0__awqos_1_3_0                         (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // Port 1 write QoS request level
#define UMCTL_AXI_QoS_Control_0__arqos_1_3_0                         (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // Port 1 read QoS request level
#define UMCTL_AXI_QoS_Control_0__awqos_0_3_0                         (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // Port 0 write QoS request level
#define UMCTL_AXI_QoS_Control_0__arqos_0_3_0                         (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // Port 0 read QoS request level
#define UMCTL_AXI_QoS_Control_1                                      (BASE_MC6C_REG_CORT1 + 0x0000480e) // 0x1100480e
#define UMCTL_AXI_QoS_Control_1__awqos_3_3_0                         (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // Port 3 write QoS request level
#define UMCTL_AXI_QoS_Control_1__arqos_3_3_0                         (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // Port 3 read QoS request level
#define UMCTL_AXI_QoS_Control_1__awqos_2_3_0                         (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // Port 2 write QoS request level
#define UMCTL_AXI_QoS_Control_1__arqos_2_3_0                         (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // Port 2 read QoS request level
#define UMCTL_AXI_QoS_Control_2                                      (BASE_MC6C_REG_CORT1 + 0x00004810) // 0x11004810
#define UMCTL_AXI_QoS_Control_2__awqos_5_3_0                         (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // Port 5 write QoS request level
#define UMCTL_AXI_QoS_Control_2__arqos_5_3_0                         (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // Port 5 read QoS request level
#define UMCTL_AXI_QoS_Control_2__awqos_4_3_0                         (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // Port 4 write QoS request level
#define UMCTL_AXI_QoS_Control_2__arqos_4_3_0                         (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // Port 4 read QoS request level
#define UMCTL_AXI_Urgent_Control                                     (BASE_MC6C_REG_CORT1 + 0x00004814) // 0x11004814
#define UMCTL_AXI_Urgent_Control__awurgent_5                         (BIT(11))                      // Drive AXI port 5 awurgent BIT
#define UMCTL_AXI_Urgent_Control__arurgent_5                         (BIT(10))                      // Drive AXI port 5 arurgent BIT
#define UMCTL_AXI_Urgent_Control__awurgent_4                         (BIT(9))                       // Drive AXI port 4 awurgent BIT
#define UMCTL_AXI_Urgent_Control__arurgent_4                         (BIT(8))                       // Drive AXI port 4 arurgent BIT
#define UMCTL_AXI_Urgent_Control__awurgent_3                         (BIT(7))                       // Drive AXI port 3 awurgent BIT
#define UMCTL_AXI_Urgent_Control__arurgent_3                         (BIT(6))                       // Drive AXI port 3 arurgent BIT
#define UMCTL_AXI_Urgent_Control__awurgent_2                         (BIT(5))                       // Drive AXI port 2 awurgent BIT
#define UMCTL_AXI_Urgent_Control__arurgent_2                         (BIT(4))                       // Drive AXI port 2 arurgent BIT
#define UMCTL_AXI_Urgent_Control__awurgent_1                         (BIT(3))                       // Drive AXI port 1 awurgent BIT
#define UMCTL_AXI_Urgent_Control__arurgent_1                         (BIT(2))                       // Drive AXI port 1 arurgent BIT
#define UMCTL_AXI_Urgent_Control__awurgent_0                         (BIT(1))                       // Drive AXI port 0 awurgent BIT
#define UMCTL_AXI_Urgent_Control__arurgent_0                         (BIT(0))                       // Drive AXI port 0 arurgent BIT
#define UMCTL_AXI_Poison_Control                                     (BASE_MC6C_REG_CORT1 + 0x00004816) // 0x11004816
#define UMCTL_AXI_Poison_Control__awpoison_5                         (BIT(11))                      // Drive AXI port 5 awpoison BIT
#define UMCTL_AXI_Poison_Control__arpoison_5                         (BIT(10))                      // Drive AXI port 5 arpoison BIT
#define UMCTL_AXI_Poison_Control__awpoison_4                         (BIT(9))                       // Drive AXI port 4 awpoison BIT
#define UMCTL_AXI_Poison_Control__arpoison_4                         (BIT(8))                       // Drive AXI port 4 arpoison BIT
#define UMCTL_AXI_Poison_Control__awpoison_3                         (BIT(7))                       // Drive AXI port 3 awpoison BIT
#define UMCTL_AXI_Poison_Control__arpoison_3                         (BIT(6))                       // Drive AXI port 3 arpoison BIT
#define UMCTL_AXI_Poison_Control__awpoison_2                         (BIT(5))                       // Drive AXI port 2 awpoison BIT
#define UMCTL_AXI_Poison_Control__arpoison_2                         (BIT(4))                       // Drive AXI port 2 arpoison BIT
#define UMCTL_AXI_Poison_Control__awpoison_1                         (BIT(3))                       // Drive AXI port 1 awpoison BIT
#define UMCTL_AXI_Poison_Control__arpoison_1                         (BIT(2))                       // Drive AXI port 1 arpoison BIT
#define UMCTL_AXI_Poison_Control__awpoison_0                         (BIT(1))                       // Drive AXI port 0 awpoison BIT
#define UMCTL_AXI_Poison_Control__arpoison_0                         (BIT(0))                       // Drive AXI port 0 arpoison BIT
#define UMCTL_AXI_Autopre_Control                                    (BASE_MC6C_REG_CORT1 + 0x00004818) // 0x11004818
#define UMCTL_AXI_Autopre_Control__awautopre_5                       (BIT(11))                      // Drive AXI port 5 awautopre BIT
#define UMCTL_AXI_Autopre_Control__arautopre_5                       (BIT(10))                      // Drive AXI port 5 arautopre BIT
#define UMCTL_AXI_Autopre_Control__awautopre_4                       (BIT(9))                       // Drive AXI port 4 awautopre BIT
#define UMCTL_AXI_Autopre_Control__arautopre_4                       (BIT(8))                       // Drive AXI port 4 arautopre BIT
#define UMCTL_AXI_Autopre_Control__awautopre_3                       (BIT(7))                       // Drive AXI port 3 awautopre BIT
#define UMCTL_AXI_Autopre_Control__arautopre_3                       (BIT(6))                       // Drive AXI port 3 arautopre BIT
#define UMCTL_AXI_Autopre_Control__awautopre_2                       (BIT(5))                       // Drive AXI port 2 awautopre BIT
#define UMCTL_AXI_Autopre_Control__arautopre_2                       (BIT(4))                       // Drive AXI port 2 arautopre BIT
#define UMCTL_AXI_Autopre_Control__awautopre_1                       (BIT(3))                       // Drive AXI port 1 awautopre BIT
#define UMCTL_AXI_Autopre_Control__arautopre_1                       (BIT(2))                       // Drive AXI port 1 arautopre BIT
#define UMCTL_AXI_Autopre_Control__awautopre_0                       (BIT(1))                       // Drive AXI port 0 awautopre BIT
#define UMCTL_AXI_Autopre_Control__arautopre_0                       (BIT(0))                       // Drive AXI port 0 arautopre BIT
#define UMCTL_Priority_Credit_Counter                                (BASE_MC6C_REG_CORT1 + 0x0000481c) // 0x1100481c
#define UMCTL_Priority_Credit_Counter__hpr_credit_cnt_6_0            (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)) // Number of available High Priority read CAM slots
#define UMCTL_Priority_Credit_Counter__lpr_credit_cnt_6_0            (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // Number of available Low Priority read CAM slots
#define UMCTL_Write_Credit_Counter                                   (BASE_MC6C_REG_CORT1 + 0x0000481e) // 0x1100481e
#define UMCTL_Write_Credit_Counter__wr_credit_cnt_6_0                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // Number of available write CAM slots
#define Retry_RAM_Write_Data_RAM_Control_Timing                      (BASE_MC6C_REG_CORT1 + 0x00004900) // 0x11004900
#define Retry_RAM_Write_Data_RAM_Control_Timing__RTY_RAM_MTSEL_1_0   (BIT(12)|BIT(13))              // RTY_RAM MTSEL_1_0
#define Retry_RAM_Write_Data_RAM_Control_Timing__RTY_RAM_WTSEL_1_0   (BIT(10)|BIT(11))              // RTY_RAM WTSEL_1_0
#define Retry_RAM_Write_Data_RAM_Control_Timing__RTY_RAM_RTSEL_1_0   (BIT(8)|BIT(9))                // RTY_RAM RTSEL_1_0
#define Retry_RAM_Write_Data_RAM_Control_Timing__Write_Data_RAM_KP_2_0 (BIT(4)|BIT(5)|BIT(6))         // Write Data RAM KP_2_0
#define Retry_RAM_Write_Data_RAM_Control_Timing__Write_Data_RAM_WCT_1_0 (BIT(2)|BIT(3))                // Write Data RAM WCT_1_0
#define Retry_RAM_Write_Data_RAM_Control_Timing__Write_Data_RAM_RCT_1_0 (BIT(0)|BIT(1))                // Write Data RAM RCT_1_0
#define RRB_1_RAM_RRB_0_RAM_Control_Timing                           (BASE_MC6C_REG_CORT1 + 0x00004902) // 0x11004902
#define RRB_1_RAM_RRB_0_RAM_Control_Timing__RRB_1_RAM_KP_2_0         (BIT(12)|BIT(13)|BIT(14))      // RRB_1 RAM KP_2_0
#define RRB_1_RAM_RRB_0_RAM_Control_Timing__RRB_1_RAM_WCT_1_0        (BIT(10)|BIT(11))              // RRB_1 RAM WCT_1_0
#define RRB_1_RAM_RRB_0_RAM_Control_Timing__RRB_1_RAM_RCT_1_0        (BIT(8)|BIT(9))                // RRB_1 RAM RCT_1_0
#define RRB_1_RAM_RRB_0_RAM_Control_Timing__RRB_0_RAM_KP_2_0         (BIT(4)|BIT(5)|BIT(6))         // RRB_0 RAM KP_2_0
#define RRB_1_RAM_RRB_0_RAM_Control_Timing__RRB_0_RAM_WCT_1_0        (BIT(2)|BIT(3))                // RRB_0 RAM WCT_1_0
#define RRB_1_RAM_RRB_0_RAM_Control_Timing__RRB_0_RAM_RCT_1_0        (BIT(0)|BIT(1))                // RRB_0 RAM RCT_1_0
#define RRB_3_RAM_RRB_2_RAM_Control_Timing                           (BASE_MC6C_REG_CORT1 + 0x00004904) // 0x11004904
#define RRB_3_RAM_RRB_2_RAM_Control_Timing__RRB_3_RAM_KP_2_0         (BIT(12)|BIT(13)|BIT(14))      // RRB_3 RAM KP_2_0
#define RRB_3_RAM_RRB_2_RAM_Control_Timing__RRB_3_RAM_WCT_1_0        (BIT(10)|BIT(11))              // RRB_3 RAM WCT_1_0
#define RRB_3_RAM_RRB_2_RAM_Control_Timing__RRB_3_RAM_RCT_1_0        (BIT(8)|BIT(9))                // RRB_3 RAM RCT_1_0
#define RRB_3_RAM_RRB_2_RAM_Control_Timing__RRB_2_RAM_KP_2_0         (BIT(4)|BIT(5)|BIT(6))         // RRB_2 RAM KP_2_0
#define RRB_3_RAM_RRB_2_RAM_Control_Timing__RRB_2_RAM_WCT_1_0        (BIT(2)|BIT(3))                // RRB_2 RAM WCT_1_0
#define RRB_3_RAM_RRB_2_RAM_Control_Timing__RRB_2_RAM_RCT_1_0        (BIT(0)|BIT(1))                // RRB_2 RAM RCT_1_0
#define RRB_5_RAM_RRB_4_RAM_Control_Timing                           (BASE_MC6C_REG_CORT1 + 0x00004906) // 0x11004906
#define RRB_5_RAM_RRB_4_RAM_Control_Timing__RRB_5_RAM_KP_2_0         (BIT(12)|BIT(13)|BIT(14))      // RRB_5 RAM KP_2_0
#define RRB_5_RAM_RRB_4_RAM_Control_Timing__RRB_5_RAM_WCT_1_0        (BIT(10)|BIT(11))              // RRB_5 RAM WCT_1_0
#define RRB_5_RAM_RRB_4_RAM_Control_Timing__RRB_5_RAM_RCT_1_0        (BIT(8)|BIT(9))                // RRB_5 RAM RCT_1_0
#define RRB_5_RAM_RRB_4_RAM_Control_Timing__RRB_4_RAM_KP_2_0         (BIT(4)|BIT(5)|BIT(6))         // RRB_4 RAM KP_2_0
#define RRB_5_RAM_RRB_4_RAM_Control_Timing__RRB_4_RAM_WCT_1_0        (BIT(2)|BIT(3))                // RRB_4 RAM WCT_1_0
#define RRB_5_RAM_RRB_4_RAM_Control_Timing__RRB_4_RAM_RCT_1_0        (BIT(0)|BIT(1))                // RRB_4 RAM RCT_1_0

// DDR PHY
#define DPHY_ID                                                      (BASE_DFI_REGISTERS + 0x00000000) // 0x10128000
#define DPHY_ID__RSVD                                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_ID__DFI_ARCH_ID                                         (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // DFI Architecture Revision.
#define DPHY_ID__DFI_MAJOR_ID                                        (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)) // DFI Major Revision.
#define DPHY_ID__DFI_MINOR_ID                                        (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // DFI Minor Revision.
#define DPHY_PHY_USER0                                               (BASE_DFI_REGISTERS + 0x00000004) // 0x10128004
#define DPHY_PHY_USER0__RSVD                                         (BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_PHY_USER0__STS_RDLAT_TRAIN                              (BIT(20))                      // RDLAT Training Status.
#define DPHY_PHY_USER0_1__RSVD                                       (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)) // RSVD.
#define DPHY_PHY_USER0__DFI_INIT_ST_RST                              (BIT(7))                       // DFI Init State Reset.
#define DPHY_PHY_USER0_2__RSVD                                       (BIT(5)|BIT(6))                // RSVD.
#define DPHY_PHY_USER0__DFI_INIT_ST_FC                               (BIT(4))                       // DFI Init State Set to Frequency Change.
#define DPHY_PHY_USER0_3__RSVD                                       (BIT(3))                       // RSVD.
#define DPHY_PHY_USER0__CA_STROBE_PULSE                              (BIT(2))                       // CA Training Strobe Pulse.
#define DPHY_PHY_USER0__CA_TRAIN_PULSE                               (BIT(1))                       // CA Training Pulse.
#define DPHY_PHY_USER0__WL_DQS_PULSE                                 (BIT(0))                       // Write Leveling Pulse.
#define DPHY_FLAG                                                    (BASE_DFI_REGISTERS + 0x0000000c) // 0x1012800c
#define DPHY_FLAG__RSVD                                              (BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_FLAG__ERR_CA_TRAIN                                      (BIT(20))                      // CA Training Error.
#define DPHY_FLAG__ERR_PADCAL                                        (BIT(19))                      // Pad Calibration Error.
#define DPHY_FLAG__ERR_RDLVL                                         (BIT(18))                      // Read Leveling Error.
#define DPHY_FLAG__ERR_RDLVL_GATE                                    (BIT(17))                      // Read Gate Training Error.
#define DPHY_FLAG__ERR_WRLVL                                         (BIT(16))                      // Write Leveling Error.
#define DPHY_FLAG_1__RSVD                                            (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_DQ_PAD_CTRL0                                            (BASE_DFI_REGISTERS + 0x00000010) // 0x10128010
#define DPHY_DQ_PAD_CTRL0__DQ_FORCE_TERM_EN                          (BIT(31))                      // PHY DQ Force Termination Enable.
#define DPHY_DQ_PAD_CTRL0__DQ_PD                                     (BIT(30))                      // DQ Weak Pull Down Enable.
#define DPHY_DQ_PAD_CTRL0__QSP_PD                                    (BIT(29))                      // DQS Weak Pull Down Enable.
#define DPHY_DQ_PAD_CTRL0__QSN_PD                                    (BIT(28))                      // DQSB Weak Pull Down Enable.
#define DPHY_DQ_PAD_CTRL0__DQ_VREF_SEL                               (BIT(26)|BIT(27))              // DQ Reference Voltage Select.
#define DPHY_DQ_PAD_CTRL0__QS_VREF_SEL                               (BIT(24)|BIT(25))              // QS Reference Voltage Select.
#define DPHY_DQ_PAD_CTRL0__RSVD                                      (BIT(23))                      // RSVD.
#define DPHY_DQ_PAD_CTRL0__DQ_PU                                     (BIT(22))                      // DQ Weak Pull Up Enable.
#define DPHY_DQ_PAD_CTRL0__QSP_PU                                    (BIT(21))                      // DQS Weak Pull Up Enable.
#define DPHY_DQ_PAD_CTRL0__QSN_PU                                    (BIT(20))                      // DQSB Weak Pull Up Enable.
#define DPHY_DQ_PAD_CTRL0_1__RSVD                                    (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // RSVD.
#define DPHY_DQ_PAD_CTRL0__DQ_FORCE_RECEN                            (BIT(15))                      // DQ_DQS Force Receiver Enable.
#define DPHY_DQ_PAD_CTRL0_2__RSVD                                    (BIT(14))                      // RSVD.
#define DPHY_DQ_PAD_CTRL0__DQ_RCVTYPE                                (BIT(12)|BIT(13))              // DDR DQ and DM Receiver Type.
#define DPHY_DQ_PAD_CTRL0__DM_PWRDWN                                 (BIT(11))                      // DM Pad Power Down.
#define DPHY_DQ_PAD_CTRL0__DQ_PWRDWN                                 (BIT(10))                      // DQ Pad Power Down.
#define DPHY_DQ_PAD_CTRL0__QS_PWRDWN                                 (BIT(9))                       // QS Pad Power Down.
#define DPHY_DQ_PAD_CTRL0__DQ_MODE                                   (BIT(8))                       // Digital Loopback Mode.
#define DPHY_DQ_PAD_CTRL0__QS_RCVTYPE                                (BIT(6)|BIT(7))                // DQS Receiver type.
#define DPHY_DQ_PAD_CTRL0_3__RSVD                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // RSVD.
#define DPHY_DQ_PAD_CTRL2                                            (BASE_DFI_REGISTERS + 0x00000014) // 0x10128014
#define DPHY_DQ_PAD_CTRL2__DQ_ZD                                     (BIT(31))                      // DQ ZD.
#define DPHY_DQ_PAD_CTRL2__RSVD                                      (BIT(29)|BIT(30))              // RSVD.
#define DPHY_DQ_PAD_CTRL2__DQ_ZNR                                    (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // DQ ZNR.
#define DPHY_DQ_PAD_CTRL2_1__RSVD                                    (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DPHY_DQ_PAD_CTRL2__DQ_ZPR                                    (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // DQ ZPR.
#define DPHY_DQ_PAD_CTRL2__DQ_ZNDRV                                  (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // DQ ZNDRV.
#define DPHY_DQ_PAD_CTRL2__DQ_ZPDRV                                  (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // DQ ZPDRV.
#define DPHY_DQ_PAD_CTRL2__DQ_ZNTRM                                  (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // DQ ZNTRM.
#define DPHY_DQ_PAD_CTRL2__DQ_ZPTRM                                  (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // DQ ZPTRM.
#define DPHY_DQ_PAD_CTRL4                                            (BASE_DFI_REGISTERS + 0x00000018) // 0x10128018
#define DPHY_DQ_PAD_CTRL4__RSVD                                      (BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DQ_PAD_CTRL4__DQ_ZNRU                                   (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // Data ZNR Upper.
#define DPHY_DQ_PAD_CTRL4_1__RSVD                                    (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_DQ_PAD_CTRL4__LPDDR4X_NMOS_PU                           (BIT(11))                      // NMOS_PU for LPDDR4X.
#define DPHY_DQ_PAD_CTRL4__DQ_RCV_TUNE                               (BIT(8)|BIT(9)|BIT(10))        // Data Output Driver Tune.
#define DPHY_DQ_PAD_CTRL4__DQ_RCV_NTAIL                              (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // Data Receiver NTAIL.
#define DPHY_DQ_PAD_CTRL4__DQ_RCV_LTTEN                              (BIT(3))                       // Data Receiver LTT _Low_Tap Termination_ Enable.
#define DPHY_DQ_PAD_CTRL4__DQ_RCV_HTTEN                              (BIT(2))                       // Data Receiver HTT _High_Tap Termination_ Enable.
#define DPHY_DQ_PAD_CTRL4__PUN_PWRDN                                 (BIT(1))                       // Pullup Driver Powerdown.
#define DPHY_DQ_PAD_CTRL4__QS_LOC_SEL                                (BIT(0))                       // DQS Location Select.
#define DPHY_CK_PAD_CTRL0                                            (BASE_DFI_REGISTERS + 0x00000020) // 0x10128020
#define DPHY_CK_PAD_CTRL0__RSVD                                      (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_CK_PAD_CTRL0__CK_FORCE_OE                               (BIT(15))                      // CK Force Output Enable.
#define DPHY_CK_PAD_CTRL0__CK_RECEN                                  (BIT(14))                      // CK Receiver Enable.
#define DPHY_CK_PAD_CTRL0_1__RSVD                                    (BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // RSVD.
#define DPHY_CK_PAD_CTRL0__CK_PWRDWN                                 (BIT(8))                       // CK Pads Power Down.
#define DPHY_CK_PAD_CTRL0_2__RSVD                                    (BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)) // RSVD.
#define DPHY_CK_PAD_CTRL0__CK_SEL                                    (BIT(0))                       // Clock Select.
#define DPHY_CK_PAD_CTRL2                                            (BASE_DFI_REGISTERS + 0x00000024) // 0x10128024
#define DPHY_CK_PAD_CTRL2__RSVD                                      (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_CK_PAD_CTRL2__CK_ZNDRV                                  (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // CK ZNDRV.
#define DPHY_CK_PAD_CTRL2__CK_ZPDRV                                  (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // CK ZPDRV.
#define DPHY_CK_PAD_CTRL2_1__RSVD                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)) // RSVD.
#define DPHY_CK_PAD_CTRL6                                            (BASE_DFI_REGISTERS + 0x0000002c) // 0x1012802c
#define DPHY_CK_PAD_CTRL6__RSVD                                      (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_CK_PAD_CTRL6__ALERTN_RECEN                              (BIT(10))                      // ALERT_n Receiver Enable.
#define DPHY_CK_PAD_CTRL6__ALERTN_PD                                 (BIT(9))                       // ALERT_n Pulldown.
#define DPHY_CK_PAD_CTRL6__ALERTN_PU                                 (BIT(8))                       // ALERT_n Pullup.
#define DPHY_CK_PAD_CTRL6__ALERTN_ZNTRM                              (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // ALERT_n ZNTRM.
#define DPHY_CK_PAD_CTRL6__ALERTN_ZPTRM                              (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // ALERT_n ZPTRM.
#define DPHY_ADCM_PAD_CTRL0                                          (BASE_DFI_REGISTERS + 0x00000030) // 0x10128030
#define DPHY_ADCM_PAD_CTRL0__RSVD                                    (BIT(30)|BIT(31))              // RSVD.
#define DPHY_ADCM_PAD_CTRL0__ADCM_PD                                 (BIT(29))                      // ADCM Pulldown Enable.
#define DPHY_ADCM_PAD_CTRL0_1__RSVD                                  (BIT(28))                      // RSVD.
#define DPHY_ADCM_PAD_CTRL0__ADCM_QS_VREF_SEL                        (BIT(26)|BIT(27))              // Address and Control and DDR clock QS VREF Select.
#define DPHY_ADCM_PAD_CTRL0__ADCM_VREF_SEL                           (BIT(24)|BIT(25))              // Address and Control and DDR clock VREF Select.
#define DPHY_ADCM_PAD_CTRL0_2__RSVD                                  (BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define DPHY_ADCM_PAD_CTRL0__RESETB_OE_DIS                           (BIT(13))                      // Reset Pad Output Enable Disable.
#define DPHY_ADCM_PAD_CTRL0__ADCM_FORCE_OE                           (BIT(12))                      // ADCM Force Output Enable.
#define DPHY_ADCM_PAD_CTRL0__ADCM_RECEN                              (BIT(11))                      // ADCM Receiver Enable.
#define DPHY_ADCM_PAD_CTRL0__ODT_PWRDWN                              (BIT(10))                      // ODT Pads Power Down_ 0_ Normal operation_ 1_ Power down _disable output drivers and termination.
#define DPHY_ADCM_PAD_CTRL0__ADCM_PWRDWN                             (BIT(9))                       // Address Pads Power Down.
#define DPHY_ADCM_PAD_CTRL0__ADCM_MODE                               (BIT(8))                       // ADCM Receiver MODE.
#define DPHY_ADCM_PAD_CTRL0__PHY_ADCM_RCVTYPE                        (BIT(6)|BIT(7))                // DDR Address and Control and Clock Receiver Type.
#define DPHY_ADCM_PAD_CTRL0_3__RSVD                                  (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // RSVD.
#define DPHY_ADCM_PAD_CTRL2                                          (BASE_DFI_REGISTERS + 0x00000034) // 0x10128034
#define DPHY_ADCM_PAD_CTRL2__ADCM_ZD                                 (BIT(31))                      // ADCM ZD.
#define DPHY_ADCM_PAD_CTRL2__RSVD                                    (BIT(29)|BIT(30))              // RSVD.
#define DPHY_ADCM_PAD_CTRL2__ADCM_ZNR                                (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // ADCM ZNR.
#define DPHY_ADCM_PAD_CTRL2_1__RSVD                                  (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DPHY_ADCM_PAD_CTRL2__ADCM_ZPR                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // This is used to tune each driver finger to a certain strength_ such as 240 ohms.
#define DPHY_ADCM_PAD_CTRL2__ADCM_ZNDRV                              (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // ADCM ZNDRV.
#define DPHY_ADCM_PAD_CTRL2__ADCM_ZPDRV                              (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // ADCM ZPDRV.
#define DPHY_ADCM_PAD_CTRL2__ADCM_ZNTRM                              (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // ADCM ZNTRM.
#define DPHY_ADCM_PAD_CTRL2__ADCM_ZPTRM                              (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // ADCM ZPTRM.
#define DPHY_ADCM_PAD_CTRL4                                          (BASE_DFI_REGISTERS + 0x00000038) // 0x10128038
#define DPHY_ADCM_PAD_CTRL4__RSVD                                    (BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_ADCM_PAD_CTRL4__ADCM_ZNRU                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // ADCM ZNR Upper.
#define DPHY_ADCM_PAD_CTRL4_1__RSVD                                  (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_ADCM_PAD_CTRL4__ADCM_RCV_TUNE                           (BIT(8)|BIT(9)|BIT(10))        // ADCM Output Driver Tune.
#define DPHY_ADCM_PAD_CTRL4__ADCM_RCV_NTAIL                          (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // ADCM  Receiver NTAIL.
#define DPHY_ADCM_PAD_CTRL4__ADCM_RCV_LTTEN                          (BIT(3))                       // Receiver LTT _Low_Tap Termination_ Enable.
#define DPHY_ADCM_PAD_CTRL4__ADCM_RCV_HTTEN                          (BIT(2))                       // Receiver HTT _High_Tap Termination_ Enable.
#define DPHY_ADCM_PAD_CTRL4_2__RSVD                                  (BIT(0)|BIT(1))                // RSVD.
#define DPHY_DFI_CTRL0                                               (BASE_DFI_REGISTERS + 0x00000060) // 0x10128060
#define DPHY_DFI_CTRL0__CTRL_DELAY                                   (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // DDR_PHY Control Delay.
#define DPHY_DFI_CTRL0__ADMUX_SEL                                    (BIT(26)|BIT(27))              // Address Pinmux Select.
#define DPHY_DFI_CTRL0__DQS_OE_WIDE                                  (BIT(25))                      // DQS Wide Output Enable.
#define DPHY_DFI_CTRL0__DM_DISTRM                                    (BIT(24))                      // DM Disable Termination.
#define DPHY_DFI_CTRL0__DDRMODE                                      (BIT(23))                      // Address_Command Section Data Rate Select.
#define DPHY_DFI_CTRL0__OEAC_AO                                      (BIT(22))                      // Address Command Output Enable Always On.
#define DPHY_DFI_CTRL0__PHY_2TO1_ON_D1                               (BIT(21))                      // _2TO1 Mode on D1.
#define DPHY_DFI_CTRL0__RSVD                                         (BIT(20))                      // RSVD.
#define DPHY_DFI_CTRL0__DDR_TYPE                                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // DDR Type.
#define DPHY_DFI_CTRL0_1__RSVD                                       (BIT(14)|BIT(15))              // RSVD.
#define DPHY_DFI_CTRL0__RDLAT                                        (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // DDR_PHY Read Latency.
#define DPHY_DFI_CTRL0__WRDELAY                                      (BIT(6)|BIT(7))                // DFI Write Data Delay.
#define DPHY_DFI_CTRL0_2__RSVD                                       (BIT(4)|BIT(5))                // RSVD.
#define DPHY_DFI_CTRL0__ADMUX_SEL_HI                                 (BIT(2)|BIT(3))                // Address Pinmux Select Upper.
#define DPHY_DFI_CTRL0__RESETN_DELAY                                 (BIT(0)|BIT(1))                // RESETN Control Delay.
#define DPHY_DFI_CTRL2                                               (BASE_DFI_REGISTERS + 0x00000064) // 0x10128064
#define DPHY_DFI_CTRL2__RSVD                                         (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DFI_CTRL2__DDR4_NO_TERM                                 (BIT(15))                      // DDR4 No Read Termination.
#define DPHY_DFI_CTRL2__POD_READ_MODE                                (BIT(14))                      // POD Read Mode.
#define DPHY_DFI_CTRL2__EN_RDQ_SEL_U                                 (BIT(13))                      // Enable RDQ_SEL Upper.
#define DPHY_DFI_CTRL2__DFI_READ_ROTATION                            (BIT(12))                      // DFI Read Data Rotation Mode.
#define DPHY_DFI_CTRL2__DQ_RECEN_TGL_MODE                            (BIT(11))                      // DQ Receiver Toggle Mode.
#define DPHY_DFI_CTRL2__RDRST_MODE                                   (BIT(10))                      // RDRST Reset Mode.
#define DPHY_DFI_CTRL2__RDRST_DLY                                    (BIT(8)|BIT(9))                // RDRST Reset Delay.
#define DPHY_DFI_CTRL2_1__RSVD                                       (BIT(7))                       // RSVD.
#define DPHY_DFI_CTRL2__DQ_RECEN_LEN                                 (BIT(4)|BIT(5)|BIT(6))         // Programmable DQ_DQS Receiver Enable Length.
#define DPHY_DFI_CTRL2_2__RSVD                                       (BIT(2)|BIT(3))                // RSVD.
#define DPHY_DFI_CTRL2__DQ_RECEN_DLY                                 (BIT(0)|BIT(1))                // Programmable DQ_DQS Receiver Enable Delay.
#define DPHY_DFI_CTRL4                                               (BASE_DFI_REGISTERS + 0x00000068) // 0x10128068
#define DPHY_DFI_CTRL4__DMSYNC_RSVD                                  (BIT(29)|BIT(30)|BIT(31))      // DMSYNC RSVD Registers.
#define DPHY_DFI_CTRL4__MC_WRST_DIS                                  (BIT(28))                      // DMSYNC WRST Disable.
#define DPHY_DFI_CTRL4__RSVD                                         (BIT(27))                      // RSVD.
#define DPHY_DFI_CTRL4__MC_WCK_EN                                    (BIT(26))                      // MC_SYNC2_EN Disable.
#define DPHY_DFI_CTRL4__ASYNC_MODE_EN                                (BIT(25))                      // Async Mode Enable.
#define DPHY_DFI_CTRL4__WRST_LD_PHASE                                (BIT(24))                      // Write Reset LD Phase.
#define DPHY_DFI_CTRL4_1__RSVD                                       (BIT(23))                      // RSVD.
#define DPHY_DFI_CTRL4__MC_WCKG_DLY                                  (BIT(20)|BIT(21)|BIT(22))      // WCK Gate Delay.
#define DPHY_DFI_CTRL4_2__RSVD                                       (BIT(18)|BIT(19))              // RSVD.
#define DPHY_DFI_CTRL4__MC_WRST_SEL                                  (BIT(16)|BIT(17))              // Write Reset Select.
#define DPHY_DFI_CTRL4_3__RSVD                                       (BIT(14)|BIT(15))              // RSVD.
#define DPHY_DFI_CTRL4__RDRST_OE_DLY                                 (BIT(12)|BIT(13))              // RDRST By Output Enable Reset Delay.
#define DPHY_DFI_CTRL4_4__RSVD                                       (BIT(9)|BIT(10)|BIT(11))       // RSVD.
#define DPHY_DFI_CTRL4__OESDELAY                                     (BIT(8))                       // DFI Write Strobe Output Enable Delay.
#define DPHY_DFI_CTRL4__OEDELAY                                      (BIT(6)|BIT(7))                // DFI Write Data Output Enable Delay.
#define DPHY_DFI_CTRL4_5__RSVD                                       (BIT(3)|BIT(4)|BIT(5))         // RSVD.
#define DPHY_DFI_CTRL4__MC_SYNC2_EN                                  (BIT(2))                       // Sync Enable2 for DDR_PHY.
#define DPHY_DFI_CTRL4__MC_SYNC_EN                                   (BIT(1))                       // Sync Enable for DDR_PHY.
#define DPHY_DFI_CTRL4__MC_SYNC_RSTN                                 (BIT(0))                       // Sync Reset for DDR_PHY.
#define DPHY_DFI_CTRL6                                               (BASE_DFI_REGISTERS + 0x0000006c) // 0x1012806c
#define DPHY_DFI_CTRL6__RSVD                                         (BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DFI_CTRL6__RDRST_HW_DIS                                 (BIT(17))                      // H_W Read Reset Disable.
#define DPHY_DFI_CTRL6__RDRST_FW                                     (BIT(16))                      // Read Reset Firmware.
#define DPHY_DFI_CTRL6_1__RSVD                                       (BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_DFI_CTRL6__DFI_CLK_GATE                                 (BIT(9))                       // DFI Clock Gate feature enable_ If enabled_ DFI Dymanic Frequency Change flow is hijacked to issue synchronzation after clock recovers_ This field must be set to 0 to perform Dymanic Frequency Change.
#define DPHY_DFI_CTRL6__FSP_WR                                       (BIT(8))                       // Frequency Set Point _ Read Write Access.
#define DPHY_DFI_CTRL6_2__RSVD                                       (BIT(7))                       // RSVD.
#define DPHY_DFI_CTRL6__PIPE_OUT_BYP                                 (BIT(4)|BIT(5)|BIT(6))         // Pipeline Out Bypass.
#define DPHY_DFI_CTRL6_3__RSVD                                       (BIT(3))                       // RSVD.
#define DPHY_DFI_CTRL6__PIPE_IN_BYP                                  (BIT(0)|BIT(1)|BIT(2))         // Pipeline In Bypass.
#define DPHY_WL_CTRL0                                                (BASE_DFI_REGISTERS + 0x00000070) // 0x10128070
#define DPHY_WL_CTRL0__RSVD                                          (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DPHY_WL_CTRL0__WL_DQS_PULSE                                  (BIT(28))                      // Write Leveling Pulse.
#define DPHY_WL_CTRL0_1__RSVD                                        (BIT(25)|BIT(26)|BIT(27))      // RSVD.
#define DPHY_WL_CTRL0__WL_DQ_OUT                                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)) // Write Leveling Status.
#define DPHY_WL_CTRL0__WL_TRN_SETUP_ADJ                              (BIT(14)|BIT(15))              // Write Leveling Setup Margin Adjustment.
#define DPHY_WL_CTRL0__WL_TRN_HOLDT_ADJ                              (BIT(12)|BIT(13))              // Write Leveling Hold Margin Adjustment.
#define DPHY_WL_CTRL0_2__RSVD                                        (BIT(10)|BIT(11))              // RSVD.
#define DPHY_WL_CTRL0__WL_TRN_QS_NOCLR                               (BIT(9))                       // Write Level Training Do Not Clear DQ_DQS Delay.
#define DPHY_WL_CTRL0_3__RSVD                                        (BIT(6)|BIT(7)|BIT(8))         // RSVD.
#define DPHY_WL_CTRL0__WL_TRN_CK_NOCLR                               (BIT(5))                       // Write Level Training Do Not Clear CK Delay.
#define DPHY_WL_CTRL0__WL_TRN_CK_DIS                                 (BIT(4))                       // Write Level Training Clock Disable.
#define DPHY_WL_CTRL0_4__RSVD                                        (BIT(1)|BIT(2)|BIT(3))         // RSVD.
#define DPHY_WL_CTRL0__WL_EN                                         (BIT(0))                       // Write Leveling Enable.
#define DPHY_QSG_CTRL0                                               (BASE_DFI_REGISTERS + 0x00000080) // 0x10128080
#define DPHY_QSG_CTRL0__RSVD                                         (BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_QSG_CTRL0__QSG_CLR                                      (BIT(16))                      // DQS Gate Clear.
#define DPHY_QSG_CTRL0_1__RSVD                                       (BIT(15))                      // RSVD.
#define DPHY_QSG_CTRL0__QSG_ALL_CYC_DLY                              (BIT(12)|BIT(13)|BIT(14))      // DQS Gate Common Cycle Delay.
#define DPHY_QSG_CTRL0__QSG_WIN_SIZE                                 (BIT(10)|BIT(11))              // DQS Gate Window Size.
#define DPHY_QSG_CTRL0__QSG_TRN_TAP_RNG                              (BIT(8)|BIT(9))                // DQS Gate Training Tap Range.
#define DPHY_QSG_CTRL0_2__RSVD                                       (BIT(6)|BIT(7))                // RSVD.
#define DPHY_QSG_CTRL0__QSG_BY3_MODE                                 (BIT(5))                       // DQS Gate BY3 Mode.
#define DPHY_QSG_CTRL0__QSG_L                                        (BIT(4))                       // DQS Gate Legacy.
#define DPHY_QSG_CTRL0__QSG_GLITCH_DET_EN                            (BIT(3))                       // DQS Gate Glitch Detect Enable.
#define DPHY_QSG_CTRL0__QSG_LATE_WIN                                 (BIT(2))                       // DQS Gate Pipeline Select.
#define DPHY_QSG_CTRL0__QSG_EN                                       (BIT(0)|BIT(1))                // DQS Gate Enable.
#define DPHY_QSG_D0_CTRL                                             (BASE_DFI_REGISTERS + 0x00000090) // 0x10128090
#define DPHY_QSG_D0_CTRL__RSVD                                       (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_QSG_D0_CTRL__QSG_Dx_TAP_DLY_NB                          (BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // DQS Gate Data_x_ Tap Delay Next Byte.
#define DPHY_QSG_D0_CTRL_1__RSVD                                     (BIT(19))                      // RSVD.
#define DPHY_QSG_D0_CTRL__QSG_Dx_PH_DLY_NB                           (BIT(16)|BIT(17)|BIT(18))      // DQS Gate Data_x_ Phase Delay Next Byte.
#define DPHY_QSG_D0_CTRL_2__RSVD                                     (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_QSG_D0_CTRL__QSG_Dx_TAP_DLY                             (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // DQS Gate Data_x_ Tap Delay.
#define DPHY_QSG_D0_CTRL_3__RSVD                                     (BIT(3))                       // RSVD.
#define DPHY_QSG_D0_CTRL__QSG_Dx_PH_DLY                              (BIT(0)|BIT(1)|BIT(2))         // DQS Gate Data_x_ Phase Delay.
#define DPHY_QSG_D1_CTRL                                             (BASE_DFI_REGISTERS + 0x00000094) // 0x10128094
#define DPHY_QSG_D1_CTRL__RSVD                                       (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_QSG_D1_CTRL__QSG_Dx_TAP_DLY_NB                          (BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // DQS Gate Data_x_ Tap Delay Next Byte.
#define DPHY_QSG_D1_CTRL_1__RSVD                                     (BIT(19))                      // RSVD.
#define DPHY_QSG_D1_CTRL__QSG_Dx_PH_DLY_NB                           (BIT(16)|BIT(17)|BIT(18))      // DQS Gate Data_x_ Phase Delay Next Byte.
#define DPHY_QSG_D1_CTRL_2__RSVD                                     (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_QSG_D1_CTRL__QSG_Dx_TAP_DLY                             (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // DQS Gate Data_x_ Tap Delay.
#define DPHY_QSG_D1_CTRL_3__RSVD                                     (BIT(3))                       // RSVD.
#define DPHY_QSG_D1_CTRL__QSG_Dx_PH_DLY                              (BIT(0)|BIT(1)|BIT(2))         // DQS Gate Data_x_ Phase Delay.
#define DPHY_QSG_D2_CTRL                                             (BASE_DFI_REGISTERS + 0x00000098) // 0x10128098
#define DPHY_QSG_D2_CTRL__RSVD                                       (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_QSG_D2_CTRL__QSG_Dx_TAP_DLY_NB                          (BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // DQS Gate Data_x_ Tap Delay Next Byte.
#define DPHY_QSG_D2_CTRL_1__RSVD                                     (BIT(19))                      // RSVD.
#define DPHY_QSG_D2_CTRL__QSG_Dx_PH_DLY_NB                           (BIT(16)|BIT(17)|BIT(18))      // DQS Gate Data_x_ Phase Delay Next Byte.
#define DPHY_QSG_D2_CTRL_2__RSVD                                     (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_QSG_D2_CTRL__QSG_Dx_TAP_DLY                             (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // DQS Gate Data_x_ Tap Delay.
#define DPHY_QSG_D2_CTRL_3__RSVD                                     (BIT(3))                       // RSVD.
#define DPHY_QSG_D2_CTRL__QSG_Dx_PH_DLY                              (BIT(0)|BIT(1)|BIT(2))         // DQS Gate Data_x_ Phase Delay.
#define DPHY_QSG_D3_CTRL                                             (BASE_DFI_REGISTERS + 0x0000009c) // 0x1012809c
#define DPHY_QSG_D3_CTRL__RSVD                                       (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_QSG_D3_CTRL__QSG_Dx_TAP_DLY_NB                          (BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // DQS Gate Data_x_ Tap Delay Next Byte.
#define DPHY_QSG_D3_CTRL_1__RSVD                                     (BIT(19))                      // RSVD.
#define DPHY_QSG_D3_CTRL__QSG_Dx_PH_DLY_NB                           (BIT(16)|BIT(17)|BIT(18))      // DQS Gate Data_x_ Phase Delay Next Byte.
#define DPHY_QSG_D3_CTRL_2__RSVD                                     (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_QSG_D3_CTRL__QSG_Dx_TAP_DLY                             (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // DQS Gate Data_x_ Tap Delay.
#define DPHY_QSG_D3_CTRL_3__RSVD                                     (BIT(3))                       // RSVD.
#define DPHY_QSG_D3_CTRL__QSG_Dx_PH_DLY                              (BIT(0)|BIT(1)|BIT(2))         // DQS Gate Data_x_ Phase Delay.
#define DPHY_RDLVL_CTRL0                                             (BASE_DFI_REGISTERS + 0x000000b0) // 0x101280b0
#define DPHY_RDLVL_CTRL0__RSVD                                       (BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_RDLVL_CTRL0__RDLVL_PHSEL_RST                            (BIT(11))                      // Read Leveling PHSEL Reset.
#define DPHY_RDLVL_CTRL0__RDLVL_RDQ_OR                               (BIT(10))                      // Read Leveling Read Data OR.
#define DPHY_RDLVL_CTRL0__RDLVL_REYE_DIS                             (BIT(9))                       // Read Leveling Read Eye Training Disable.
#define DPHY_RDLVL_CTRL0__RDLVL_RPTR_DIS                             (BIT(8))                       // Read Leveling RDLAT Training Disable.
#define DPHY_RDLVL_CTRL0__RDLVL_WAIT_DLLLOCK                         (BIT(7))                       // Read Leveling Wait for DLL Lock.
#define DPHY_RDLVL_CTRL0_1__RSVD                                     (BIT(6))                       // RSVD.
#define DPHY_RDLVL_CTRL0__RDLVL_PWIN                                 (BIT(4)|BIT(5))                // Read Leveling PHSEL Filter Window.
#define DPHY_RDLVL_CTRL0_2__RSVD                                     (BIT(2)|BIT(3))                // RSVD.
#define DPHY_RDLVL_CTRL0__RDLVL_RDLAT_OFF                            (BIT(0)|BIT(1))                // Read Leveling RDLAT Calibration Offset.
#define DPHY_CAL_PAD_CTRL0                                           (BASE_DFI_REGISTERS + 0x000000c0) // 0x101280c0
#define DPHY_CAL_PAD_CTRL0__CAL_INTERVAL                             (BIT(30)|BIT(31))              // Calibration Pad Interval.
#define DPHY_CAL_PAD_CTRL0__CAL_VOH_SEL                              (BIT(29))                      // Calibration Voltage Output High Select.
#define DPHY_CAL_PAD_CTRL0__CAL_ZNR                                  (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // CAL ZNR.
#define DPHY_CAL_PAD_CTRL0__CAL_ODT_SEL                              (BIT(21)|BIT(22)|BIT(23))      // Calibration ODT Select.
#define DPHY_CAL_PAD_CTRL0__CAL_ZPR                                  (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // CAL ZPR.
#define DPHY_CAL_PAD_CTRL0__PCAL_EN                                  (BIT(15))                      // PMOS Calibration Enable.
#define DPHY_CAL_PAD_CTRL0__NCAL_EN                                  (BIT(14))                      // NMOS Calibration Enable.
#define DPHY_CAL_PAD_CTRL0__CAL_VREF_DIV_EN                          (BIT(13))                      // CAL_VREF divider enable.
#define DPHY_CAL_PAD_CTRL0__CAL_OUT2                                 (BIT(12))                      // Calibration Output.
#define DPHY_CAL_PAD_CTRL0__RSVD                                     (BIT(10)|BIT(11))              // RSVD.
#define DPHY_CAL_PAD_CTRL0__CAL_AVG                                  (BIT(8)|BIT(9))                // Calibration Hardware Average.
#define DPHY_CAL_PAD_CTRL0_1__RSVD                                   (BIT(7))                       // RSVD.
#define DPHY_CAL_PAD_CTRL0__CAL_ZNR_OFFSET                           (BIT(4)|BIT(5)|BIT(6))         // CAL ZNR Offset.
#define DPHY_CAL_PAD_CTRL0_2__RSVD                                   (BIT(3))                       // RSVD.
#define DPHY_CAL_PAD_CTRL0__CAL_ZPR_OFFSET                           (BIT(0)|BIT(1)|BIT(2))         // CAL ZPR Offset.
#define DPHY_CAL_PAD_CTRL2                                           (BASE_DFI_REGISTERS + 0x000000c4) // 0x101280c4
#define DPHY_CAL_PAD_CTRL2__RSVD                                     (BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_CAL_PAD_CTRL2__CAL_WAIT                                 (BIT(16)|BIT(17)|BIT(18))      // Pad Calibration Initial Wait.
#define DPHY_CAL_PAD_CTRL2_1__RSVD                                   (BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_CAL_PAD_CTRL2__CAL_OUT                                  (BIT(6))                       // Calibration Output.
#define DPHY_CAL_PAD_CTRL2_2__RSVD                                   (BIT(5))                       // RSVD.
#define DPHY_CAL_PAD_CTRL2__CAL_DONE                                 (BIT(4))                       // Pad Calibration Done.
#define DPHY_CAL_PAD_CTRL2__CAL_ERROR                                (BIT(3))                       // Pad Calibration Error.
#define DPHY_CAL_PAD_CTRL2_3__RSVD                                   (BIT(1)|BIT(2))                // RSVD.
#define DPHY_CAL_PAD_CTRL2__CAL_REQ                                  (BIT(0))                       // Pad Auto Calibration Request.
#define DPHY_DLL_VREG_CTRL                                           (BASE_DFI_REGISTERS + 0x000000c8) // 0x101280c8
#define DPHY_DLL_VREG_CTRL__RSVD                                     (BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DLL_VREG_CTRL__VREG_BYPASS                              (BIT(14))                      // DLL VREG Bypass.
#define DPHY_DLL_VREG_CTRL__VREG_LP                                  (BIT(13))                      // DLL VREG Process.
#define DPHY_DLL_VREG_CTRL__VREG_PU                                  (BIT(12))                      // DLL VREG Power Up.
#define DPHY_DLL_VREG_CTRL__DLL_VREG_TESTMON_EN                      (BIT(11))                      // DLL VREG Test Mode Enable.
#define DPHY_DLL_VREG_CTRL__DLL_VREG_TESTMON                         (BIT(8)|BIT(9)|BIT(10))        // DLL_VREG Test Mode.
#define DPHY_DLL_VREG_CTRL_1__RSVD                                   (BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)) // RSVD.
#define DPHY_DLL_VREG_CTRL__DLL_VREG_SEL                             (BIT(0)|BIT(1)|BIT(2))         // DLL VREG Select.
#define DPHY_VREF_CTRL0                                              (BASE_DFI_REGISTERS + 0x000000cc) // 0x101280cc
#define DPHY_VREF_CTRL0__VDAC_TSTPT_SEL                              (BIT(30)|BIT(31))              // PMVDAC Test Point Select.
#define DPHY_VREF_CTRL0__RSVD                                        (BIT(29))                      // RSVD.
#define DPHY_VREF_CTRL0__VDAC_VREF_RNGE_H                            (BIT(28))                      // PMVDAC VREF Range Hi Bit.
#define DPHY_VREF_CTRL0__VDAC_VREF_SEL                               (BIT(27))                      // PMVDAC Source Voltage Select.
#define DPHY_VREF_CTRL0__VDAC_VREF_RNGE_DRV                          (BIT(26))                      // PMVDAC VREF Range Based on VDDO_DRV for LPDDR4X mode.
#define DPHY_VREF_CTRL0__VDAC_VREF_CTRL                              (BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)) // PMVDAC VREF Control based on VDDQ for non_LPDDR4X mode.
#define DPHY_VREF_CTRL0__VDAC_VREF_RNGE                              (BIT(19))                      // PMVDAC VREF Range based on VDDQ for non_LPDDR4X mode.
#define DPHY_VREF_CTRL0__VDAC_REFBUF_BYP                             (BIT(18))                      // PMVDAC Reference Buffer Bypass.
#define DPHY_VREF_CTRL0__VDAC_REFBUF_TRI                             (BIT(17))                      // PMVDAC Reference Buffer Enable.
#define DPHY_VREF_CTRL0__VDAC_PU                                     (BIT(16))                      // PMVDAC Power Up.
#define DPHY_VREF_CTRL0__RSVD_REG                                    (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD ports for PMVDACWHOB1.
#define DPHY_VREF_CTRL0__VDAC_VREF_CTRL_DRV                          (BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)) // PMVDAC VREF Control based on VDDO_DRV for LPDDR4X mode.
#define DPHY_VREF_CTRL0__VREFDRV_EN                                  (BIT(1))                       // PMVREF Output Drive Enable_ only used with PMVREFWHOB1 or later version.
#define DPHY_VREF_CTRL0__VREFINT_EN                                  (BIT(0))                       // Internal VREF Enable.
#define DPHY_CAT_CTRL0                                               (BASE_DFI_REGISTERS + 0x000000d0) // 0x101280d0
#define DPHY_CAT_CTRL0__CA_TRAIN_EN                                  (BIT(31))                      // CA Training Enable.
#define DPHY_CAT_CTRL0__CA_TRAIN_P0_ACCESS                           (BIT(30))                      // CA Training P0 Access.
#define DPHY_CAT_CTRL0__CA_TRAIN_MARGIN_SEL                          (BIT(28)|BIT(29))              // CA Training Margin Register Select.
#define DPHY_CAT_CTRL0__CA_TRAIN_FORCE_DFI40                         (BIT(27))                      // CA Training Force DFI4_0 Mode.
#define DPHY_CAT_CTRL0__CA_TRAIN_VREF_BEST_SEL                       (BIT(26))                      // Best VREF Selection Mode.
#define DPHY_CAT_CTRL0__CA_TRAIN_PATTERN_F                           (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)) // CA Training Pattern Falling.
#define DPHY_CAT_CTRL0__CA_TRAIN_CSN                                 (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // CA Training Chip Select.
#define DPHY_CAT_CTRL0__RSVD                                         (BIT(10)|BIT(11))              // RSVD.
#define DPHY_CAT_CTRL0__CA_TRAIN_PATTERN_R                           (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // CA Training Pattern Rising.
#define DPHY_CAT_STAT0                                               (BASE_DFI_REGISTERS + 0x000000d4) // 0x101280d4
#define DPHY_CAT_STAT0__DQ_STAT1                                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // DQ Status for DQ16 to DQ31.
#define DPHY_CAT_STAT0__DQ_STAT0                                     (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // DQ Status for DQ0 to DQ15.
#define DPHY_CAT_STAT2                                               (BASE_DFI_REGISTERS + 0x000000d8) // 0x101280d8
#define DPHY_CAT_STAT2__DQ_STAT3                                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // DQ Status for DQ48 to DQ63.
#define DPHY_CAT_STAT2__DQ_STAT2                                     (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // DQ Status for DQ32 to DQ47.
#define DPHY_CAT_STAT4                                               (BASE_DFI_REGISTERS + 0x000000dc) // 0x101280dc
#define DPHY_CAT_STAT4__CA_VREF_WIN                                  (BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // CA Training Eye Window Threshold.
#define DPHY_CAT_STAT4__CA_VREF_STEP                                 (BIT(24)|BIT(25))              // CA Training VREF Step Size.
#define DPHY_CAT_STAT4__CA_VREF_MODE                                 (BIT(23))                      // CA VREF Training Mode Select.
#define DPHY_CAT_STAT4__CA_VREF_DATA                                 (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // CA VREF Data.
#define DPHY_CAT_STAT4__RSVD                                         (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_CAT_STAT4__DQ_STAT4                                     (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)) // DQ Status for DQ64 to DQ71.
#define DPHY_CAT_MARG0                                               (BASE_DFI_REGISTERS + 0x000000e0) // 0x101280e0
#define DPHY_CAT_MARG0__RSVD                                         (BIT(30)|BIT(31))              // RSVD.
#define DPHY_CAT_MARG0__CA3_MARGIN                                   (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // CA3 Margin Status.
#define DPHY_CAT_MARG0_1__RSVD                                       (BIT(22)|BIT(23))              // RSVD.
#define DPHY_CAT_MARG0__CA2_MARGIN                                   (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // CA2 Margin Status.
#define DPHY_CAT_MARG0_2__RSVD                                       (BIT(14)|BIT(15))              // RSVD.
#define DPHY_CAT_MARG0__CA1_MARGIN                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // CA1 Margin Status.
#define DPHY_CAT_MARG0_3__RSVD                                       (BIT(6)|BIT(7))                // RSVD.
#define DPHY_CAT_MARG0__CA0_MARGIN                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // CA0 Margin Status.
#define DPHY_CAT_MARG2                                               (BASE_DFI_REGISTERS + 0x000000e4) // 0x101280e4
#define DPHY_CAT_MARG2__RSVD                                         (BIT(30)|BIT(31))              // RSVD.
#define DPHY_CAT_MARG2__CA7_MARGIN                                   (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // CA7 Margin Status.
#define DPHY_CAT_MARG2_1__RSVD                                       (BIT(22)|BIT(23))              // RSVD.
#define DPHY_CAT_MARG2__CA6_MARGIN                                   (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // CA6 Margin Status.
#define DPHY_CAT_MARG2_2__RSVD                                       (BIT(14)|BIT(15))              // RSVD.
#define DPHY_CAT_MARG2__CA5_MARGIN                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // CA5 Margin Status.
#define DPHY_CAT_MARG2_3__RSVD                                       (BIT(6)|BIT(7))                // RSVD.
#define DPHY_CAT_MARG2__CA4_MARGIN                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // CA4 Margin Status.
#define DPHY_CAT_MARG4                                               (BASE_DFI_REGISTERS + 0x000000e8) // 0x101280e8
#define DPHY_CAT_MARG4__RSVD                                         (BIT(31))                      // RSVD.
#define DPHY_CAT_MARG4__CA_VREF_DATA_START                           (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // CA Training VREF Start.
#define DPHY_CAT_MARG4_1__RSVD                                       (BIT(23))                      // RSVD.
#define DPHY_CAT_MARG4__CA_VREF_DATA_END                             (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // CA Training VREF End.
#define DPHY_CAT_MARG4_2__RSVD                                       (BIT(14)|BIT(15))              // RSVD.
#define DPHY_CAT_MARG4__CA9_MARGIN                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // CA9 Margin Status.
#define DPHY_CAT_MARG4_3__RSVD                                       (BIT(6)|BIT(7))                // RSVD.
#define DPHY_CAT_MARG4__CA8_MARGIN                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // CA8 Margin Status.
#define DPHY_CAT_MCTL                                                (BASE_DFI_REGISTERS + 0x000000ec) // 0x101280ec
#define DPHY_CAT_MCTL__RSVD                                          (BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_CAT_MCTL__CA_VREF_DATA_BEST                             (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // CA Training VREF Best.
#define DPHY_CAT_MCTL_1__RSVD                                        (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define DPHY_CAT_MCTL__CA_VREF_FAST_TRA                              (BIT(12))                      // CA VREF Fast Training Mode.
#define DPHY_CAT_MCTL__CA_VREF_RES_SEL                               (BIT(11))                      // CA VREF Training Result Select.
#define DPHY_CAT_MCTL__CA_VREF_THSD                                  (BIT(8)|BIT(9)|BIT(10))        // CA VREF Training Threshold.
#define DPHY_CAT_MCTL_2__RSVD                                        (BIT(6)|BIT(7))                // RSVD.
#define DPHY_CAT_MCTL__CA_TRAIN_X16                                  (BIT(4)|BIT(5))                // CA Training X16 Device.
#define DPHY_CAT_MCTL__CA_TRAIN_SETUP_ADJ                            (BIT(2)|BIT(3))                // CA Training Setup Margin Adjustment.
#define DPHY_CAT_MCTL__CA_TRAIN_HOLDT_ADJ                            (BIT(0)|BIT(1))                // CA Training Hold Margin Adjustment.
#define DPHY_APB_CTRL0                                               (BASE_DFI_REGISTERS + 0x000000f0) // 0x101280f0
#define DPHY_APB_CTRL0__RSVD                                         (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_APB_CTRL0__APB_WAIT                                     (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // APB Interface Wait Cycles.
#define DPHY_MONITOR                                                 (BASE_DFI_REGISTERS + 0x000000f4) // 0x101280f4
#define DPHY_MONITOR__RSVD                                           (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_MONITOR__MON_SEL                                        (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // DDR_PHY Bridge Monitor Signal Select.
#define DPHY_ADCM_RESERVE                                            (BASE_DFI_REGISTERS + 0x000000f8) // 0x101280f8
#define DPHY_ADCM_RESERVE__RSVD                                      (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_ADCM_RESERVE__DATA_RESERVE                              (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // Data Reserve.
#define DPHY_ADCM_RESERVE_1__RSVD                                    (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_ADCM_RESERVE__ADCM_RESERVE                              (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)) // ADCM Reserve.
#define DPHY_DLL0_CTRL                                               (BASE_DFI_REGISTERS + 0x00000100) // 0x10128100
#define DPHY_DLL0_CTRL__RSVD                                         (BIT(30)|BIT(31))              // RSVD.
#define DPHY_DLL0_CTRL__DLL_PHSEL1_NB                                (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // DLL Falling Edge Phase Select Next Byte.
#define DPHY_DLL0_CTRL_1__RSVD                                       (BIT(22)|BIT(23))              // RSVD.
#define DPHY_DLL0_CTRL__DLL_PHSEL0_NB                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // DLL Rising Edge Phase Select Next Byte.
#define DPHY_DLL0_CTRL_2__RSVD                                       (BIT(14)|BIT(15))              // RSVD.
#define DPHY_DLL0_CTRL__DLL_PHSEL1                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // DLL Falling Edge Phase Select.
#define DPHY_DLL0_CTRL_3__RSVD                                       (BIT(6)|BIT(7))                // RSVD.
#define DPHY_DLL0_CTRL__DLL_PHSEL0                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // DLL Rising Edge Phase Select.
#define DPHY_DLL1_CTRL                                               (BASE_DFI_REGISTERS + 0x00000104) // 0x10128104
#define DPHY_DLL1_CTRL__RSVD                                         (BIT(30)|BIT(31))              // RSVD.
#define DPHY_DLL1_CTRL__DLL_PHSEL1_NB                                (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // DLL Falling Edge Phase Select Next Byte.
#define DPHY_DLL1_CTRL_1__RSVD                                       (BIT(22)|BIT(23))              // RSVD.
#define DPHY_DLL1_CTRL__DLL_PHSEL0_NB                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // DLL Rising Edge Phase Select Next Byte.
#define DPHY_DLL1_CTRL_2__RSVD                                       (BIT(14)|BIT(15))              // RSVD.
#define DPHY_DLL1_CTRL__DLL_PHSEL1                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // DLL Falling Edge Phase Select.
#define DPHY_DLL1_CTRL_3__RSVD                                       (BIT(6)|BIT(7))                // RSVD.
#define DPHY_DLL1_CTRL__DLL_PHSEL0                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // DLL Rising Edge Phase Select.
#define DPHY_DLL2_CTRL                                               (BASE_DFI_REGISTERS + 0x00000108) // 0x10128108
#define DPHY_DLL2_CTRL__RSVD                                         (BIT(30)|BIT(31))              // RSVD.
#define DPHY_DLL2_CTRL__DLL_PHSEL1_NB                                (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // DLL Falling Edge Phase Select Next Byte.
#define DPHY_DLL2_CTRL_1__RSVD                                       (BIT(22)|BIT(23))              // RSVD.
#define DPHY_DLL2_CTRL__DLL_PHSEL0_NB                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // DLL Rising Edge Phase Select Next Byte.
#define DPHY_DLL2_CTRL_2__RSVD                                       (BIT(14)|BIT(15))              // RSVD.
#define DPHY_DLL2_CTRL__DLL_PHSEL1                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // DLL Falling Edge Phase Select.
#define DPHY_DLL2_CTRL_3__RSVD                                       (BIT(6)|BIT(7))                // RSVD.
#define DPHY_DLL2_CTRL__DLL_PHSEL0                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // DLL Rising Edge Phase Select.
#define DPHY_DLL3_CTRL                                               (BASE_DFI_REGISTERS + 0x0000010c) // 0x1012810c
#define DPHY_DLL3_CTRL__RSVD                                         (BIT(30)|BIT(31))              // RSVD.
#define DPHY_DLL3_CTRL__DLL_PHSEL1_NB                                (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // DLL Falling Edge Phase Select Next Byte.
#define DPHY_DLL3_CTRL_1__RSVD                                       (BIT(22)|BIT(23))              // RSVD.
#define DPHY_DLL3_CTRL__DLL_PHSEL0_NB                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // DLL Rising Edge Phase Select Next Byte.
#define DPHY_DLL3_CTRL_2__RSVD                                       (BIT(14)|BIT(15))              // RSVD.
#define DPHY_DLL3_CTRL__DLL_PHSEL1                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // DLL Falling Edge Phase Select.
#define DPHY_DLL3_CTRL_3__RSVD                                       (BIT(6)|BIT(7))                // RSVD.
#define DPHY_DLL3_CTRL__DLL_PHSEL0                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // DLL Rising Edge Phase Select.
#define DPHY_DLL_CTRL0                                               (BASE_DFI_REGISTERS + 0x00000120) // 0x10128120
#define DPHY_DLL_CTRL0__RSVD                                         (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DLL_CTRL0__DLL_RESET                                    (BIT(23))                      // DLL Reset.
#define DPHY_DLL_CTRL0__DLL_LOCK                                     (BIT(22))                      // DLL lock status.
#define DPHY_DLL_CTRL0_1__RSVD                                       (BIT(18)|BIT(19)|BIT(20)|BIT(21)) // RSVD.
#define DPHY_DLL_CTRL0__DLL_DELAY_LOAD                               (BIT(17))                      // DLL Delay Load.
#define DPHY_DLL_CTRL0__DLL_UPDT_EN                                  (BIT(16))                      // DLL Update Enable.
#define DPHY_DLL_CTRL0__DLL_2GHZ_MODE                                (BIT(15))                      // DLL 2GHz Mode.
#define DPHY_DLL_CTRL0__DLL_AUTO_UPDT_EN                             (BIT(14))                      // DLL Auto Update Enable.
#define DPHY_DLL_CTRL0__DLL_BYPS_EN                                  (BIT(13))                      // DLL Bypass Enable.
#define DPHY_DLL_CTRL0__DLL_TEST_EN                                  (BIT(12))                      // DLL Test Mode Enable.
#define DPHY_DLL_CTRL0__DLL_FORCE_LOCK                               (BIT(11))                      // DLL Force Lock.
#define DPHY_DLL_CTRL0__DLL_GAIN2X                                   (BIT(10))                      // DLL Gain 2x.
#define DPHY_DLL_CTRL0_2__RSVD                                       (BIT(9))                       // RSVD.
#define DPHY_DLL_CTRL0__DLL_FAST_LOCK                                (BIT(8))                       // DLL Fast Lock Enable.
#define DPHY_DLL_CTRL0_3__RSVD                                       (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)) // RSVD.
#define DPHY_DLL_CTRL2                                               (BASE_DFI_REGISTERS + 0x00000124) // 0x10128124
#define DPHY_DLL_CTRL2__RSVD                                         (BIT(31))                      // RSVD.
#define DPHY_DLL_CTRL2__DLL_PERI_UPDT_SEL_DLL_RST                    (BIT(30))                      // DLL Periodic Update Select _ DLL Reset.
#define DPHY_DLL_CTRL2__DLL_PERI_UPDT_SEL_REF                        (BIT(29))                      // DLL Periodic Update Select _ Refresh.
#define DPHY_DLL_CTRL2__DLL_PERI_UPDT_SEL_ZQ                         (BIT(28))                      // DLL Periodic Update Select _ ZQ Calibration.
#define DPHY_DLL_CTRL2__DLL_PERI_UPDT_DLY                            (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // DLL Auto Update Delay.
#define DPHY_DLL_CTRL2__DLL_PERI_UPDT_LEN                            (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)) // DLL Auto Update Length.
#define DPHY_DLL_CTRL2_1__RSVD                                       (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_DLL_CTRL2__DLL_DLY_TEST                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // DLL Delay Test.
#define DPHY_DLL_TST_OUT                                             (BASE_DFI_REGISTERS + 0x0000012c) // 0x1012812c
#define DPHY_DLL_TST_OUT__RSVD                                       (BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DLL_TST_OUT__DLL_S_DELAY_VAL                            (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)) // DLL Slave Delay Output.
#define DPHY_DLL_TST_OUT_1__RSVD                                     (BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_DLL_TST_OUT__DLL_DLY_OUT                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)) // DLL Delay Output.
#define DPHY_QS0_DLY_CTRL                                            (BASE_DFI_REGISTERS + 0x00000160) // 0x10128160
#define DPHY_QS0_DLY_CTRL__RSVD                                      (BIT(31))                      // RSVD.
#define DPHY_QS0_DLY_CTRL__QSC_DLY_NB                                (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // QS Output Clock Delay Next Byte.
#define DPHY_QS0_DLY_CTRL_1__RSVD                                    (BIT(23))                      // RSVD.
#define DPHY_QS0_DLY_CTRL__QS_DLY_NB                                 (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // QS Output Delay Next Byte.
#define DPHY_QS0_DLY_CTRL_2__RSVD                                    (BIT(15))                      // RSVD.
#define DPHY_QS0_DLY_CTRL__QSC_DLY                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)) // QS Output Clock Delay.
#define DPHY_QS0_DLY_CTRL_3__RSVD                                    (BIT(7))                       // RSVD.
#define DPHY_QS0_DLY_CTRL__QS_DLY                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // QS Output Delay.
#define DPHY_QS1_DLY_CTRL                                            (BASE_DFI_REGISTERS + 0x00000164) // 0x10128164
#define DPHY_QS1_DLY_CTRL__RSVD                                      (BIT(31))                      // RSVD.
#define DPHY_QS1_DLY_CTRL__QSC_DLY_NB                                (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // QS Output Clock Delay Next Byte.
#define DPHY_QS1_DLY_CTRL_1__RSVD                                    (BIT(23))                      // RSVD.
#define DPHY_QS1_DLY_CTRL__QS_DLY_NB                                 (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // QS Output Delay Next Byte.
#define DPHY_QS1_DLY_CTRL_2__RSVD                                    (BIT(15))                      // RSVD.
#define DPHY_QS1_DLY_CTRL__QSC_DLY                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)) // QS Output Clock Delay.
#define DPHY_QS1_DLY_CTRL_3__RSVD                                    (BIT(7))                       // RSVD.
#define DPHY_QS1_DLY_CTRL__QS_DLY                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // QS Output Delay.
#define DPHY_QS2_DLY_CTRL                                            (BASE_DFI_REGISTERS + 0x00000168) // 0x10128168
#define DPHY_QS2_DLY_CTRL__RSVD                                      (BIT(31))                      // RSVD.
#define DPHY_QS2_DLY_CTRL__QSC_DLY_NB                                (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // QS Output Clock Delay Next Byte.
#define DPHY_QS2_DLY_CTRL_1__RSVD                                    (BIT(23))                      // RSVD.
#define DPHY_QS2_DLY_CTRL__QS_DLY_NB                                 (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // QS Output Delay Next Byte.
#define DPHY_QS2_DLY_CTRL_2__RSVD                                    (BIT(15))                      // RSVD.
#define DPHY_QS2_DLY_CTRL__QSC_DLY                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)) // QS Output Clock Delay.
#define DPHY_QS2_DLY_CTRL_3__RSVD                                    (BIT(7))                       // RSVD.
#define DPHY_QS2_DLY_CTRL__QS_DLY                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // QS Output Delay.
#define DPHY_QS3_DLY_CTRL                                            (BASE_DFI_REGISTERS + 0x0000016c) // 0x1012816c
#define DPHY_QS3_DLY_CTRL__RSVD                                      (BIT(31))                      // RSVD.
#define DPHY_QS3_DLY_CTRL__QSC_DLY_NB                                (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)) // QS Output Clock Delay Next Byte.
#define DPHY_QS3_DLY_CTRL_1__RSVD                                    (BIT(23))                      // RSVD.
#define DPHY_QS3_DLY_CTRL__QS_DLY_NB                                 (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // QS Output Delay Next Byte.
#define DPHY_QS3_DLY_CTRL_2__RSVD                                    (BIT(15))                      // RSVD.
#define DPHY_QS3_DLY_CTRL__QSC_DLY                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)) // QS Output Clock Delay.
#define DPHY_QS3_DLY_CTRL_3__RSVD                                    (BIT(7))                       // RSVD.
#define DPHY_QS3_DLY_CTRL__QS_DLY                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // QS Output Delay.
#define DPHY_DATA0_DLY_CTRL                                          (BASE_DFI_REGISTERS + 0x00000180) // 0x10128180
#define DPHY_DATA0_DLY_CTRL__RSVD                                    (BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DATA0_DLY_CTRL__DATA_DLY_NB                             (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // Data Byte Output Delay Next Byte.
#define DPHY_DATA0_DLY_CTRL_1__RSVD                                  (BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_DATA0_DLY_CTRL__DATA_DLY                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // Data Byte Output Delay.
#define DPHY_DATA1_DLY_CTRL                                          (BASE_DFI_REGISTERS + 0x00000184) // 0x10128184
#define DPHY_DATA1_DLY_CTRL__RSVD                                    (BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DATA1_DLY_CTRL__DATA_DLY_NB                             (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // Data Byte Output Delay Next Byte.
#define DPHY_DATA1_DLY_CTRL_1__RSVD                                  (BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_DATA1_DLY_CTRL__DATA_DLY                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // Data Byte Output Delay.
#define DPHY_DATA2_DLY_CTRL                                          (BASE_DFI_REGISTERS + 0x00000188) // 0x10128188
#define DPHY_DATA2_DLY_CTRL__RSVD                                    (BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DATA2_DLY_CTRL__DATA_DLY_NB                             (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // Data Byte Output Delay Next Byte.
#define DPHY_DATA2_DLY_CTRL_1__RSVD                                  (BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_DATA2_DLY_CTRL__DATA_DLY                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // Data Byte Output Delay.
#define DPHY_DATA3_DLY_CTRL                                          (BASE_DFI_REGISTERS + 0x0000018c) // 0x1012818c
#define DPHY_DATA3_DLY_CTRL__RSVD                                    (BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DATA3_DLY_CTRL__DATA_DLY_NB                             (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)) // Data Byte Output Delay Next Byte.
#define DPHY_DATA3_DLY_CTRL_1__RSVD                                  (BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_DATA3_DLY_CTRL__DATA_DLY                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)) // Data Byte Output Delay.
#define DPHY_DQ_DDRMODE                                              (BASE_DFI_REGISTERS + 0x00000198) // 0x10128198
#define DPHY_DQ_DDRMODE__RSVD                                        (BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DQ_DDRMODE__DQ_DDRMODE                                  (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)) // DQ DDRMODE.
#define DPHY_DLL0_PHRNG                                              (BASE_DFI_REGISTERS + 0x000001c0) // 0x101281c0
#define DPHY_DLL0_PHRNG__RSVD                                        (BIT(30)|BIT(31))              // RSVD.
#define DPHY_DLL0_PHRNG__DLL_PHSEL1_RANGE_NB                         (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // DLL Falling Edge Phase Select Next Byte.
#define DPHY_DLL0_PHRNG_1__RSVD                                      (BIT(22)|BIT(23))              // RSVD.
#define DPHY_DLL0_PHRNG__DLL_PHSEL0_RANGE_NB                         (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // DLL Rising Edge Phase Select Next Byte.
#define DPHY_DLL0_PHRNG_2__RSVD                                      (BIT(14)|BIT(15))              // RSVD.
#define DPHY_DLL0_PHRNG__DLL_PHSEL1_RANGE                            (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // DLL Falling Edge Phase Select.
#define DPHY_DLL0_PHRNG_3__RSVD                                      (BIT(6)|BIT(7))                // RSVD.
#define DPHY_DLL0_PHRNG__DLL_PHSEL0_RANGE                            (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // DLL Rising Edge Phase Select.
#define DPHY_DLL1_PHRNG                                              (BASE_DFI_REGISTERS + 0x000001c4) // 0x101281c4
#define DPHY_DLL1_PHRNG__RSVD                                        (BIT(30)|BIT(31))              // RSVD.
#define DPHY_DLL1_PHRNG__DLL_PHSEL1_RANGE_NB                         (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // DLL Falling Edge Phase Select Next Byte.
#define DPHY_DLL1_PHRNG_1__RSVD                                      (BIT(22)|BIT(23))              // RSVD.
#define DPHY_DLL1_PHRNG__DLL_PHSEL0_RANGE_NB                         (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // DLL Rising Edge Phase Select Next Byte.
#define DPHY_DLL1_PHRNG_2__RSVD                                      (BIT(14)|BIT(15))              // RSVD.
#define DPHY_DLL1_PHRNG__DLL_PHSEL1_RANGE                            (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // DLL Falling Edge Phase Select.
#define DPHY_DLL1_PHRNG_3__RSVD                                      (BIT(6)|BIT(7))                // RSVD.
#define DPHY_DLL1_PHRNG__DLL_PHSEL0_RANGE                            (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // DLL Rising Edge Phase Select.
#define DPHY_DLL2_PHRNG                                              (BASE_DFI_REGISTERS + 0x000001c8) // 0x101281c8
#define DPHY_DLL2_PHRNG__RSVD                                        (BIT(30)|BIT(31))              // RSVD.
#define DPHY_DLL2_PHRNG__DLL_PHSEL1_RANGE_NB                         (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // DLL Falling Edge Phase Select Next Byte.
#define DPHY_DLL2_PHRNG_1__RSVD                                      (BIT(22)|BIT(23))              // RSVD.
#define DPHY_DLL2_PHRNG__DLL_PHSEL0_RANGE_NB                         (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // DLL Rising Edge Phase Select Next Byte.
#define DPHY_DLL2_PHRNG_2__RSVD                                      (BIT(14)|BIT(15))              // RSVD.
#define DPHY_DLL2_PHRNG__DLL_PHSEL1_RANGE                            (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // DLL Falling Edge Phase Select.
#define DPHY_DLL2_PHRNG_3__RSVD                                      (BIT(6)|BIT(7))                // RSVD.
#define DPHY_DLL2_PHRNG__DLL_PHSEL0_RANGE                            (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // DLL Rising Edge Phase Select.
#define DPHY_DLL3_PHRNG                                              (BASE_DFI_REGISTERS + 0x000001cc) // 0x101281cc
#define DPHY_DLL3_PHRNG__RSVD                                        (BIT(30)|BIT(31))              // RSVD.
#define DPHY_DLL3_PHRNG__DLL_PHSEL1_RANGE_NB                         (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)) // DLL Falling Edge Phase Select Next Byte.
#define DPHY_DLL3_PHRNG_1__RSVD                                      (BIT(22)|BIT(23))              // RSVD.
#define DPHY_DLL3_PHRNG__DLL_PHSEL0_RANGE_NB                         (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // DLL Rising Edge Phase Select Next Byte.
#define DPHY_DLL3_PHRNG_2__RSVD                                      (BIT(14)|BIT(15))              // RSVD.
#define DPHY_DLL3_PHRNG__DLL_PHSEL1_RANGE                            (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)) // DLL Falling Edge Phase Select.
#define DPHY_DLL3_PHRNG_3__RSVD                                      (BIT(6)|BIT(7))                // RSVD.
#define DPHY_DLL3_PHRNG__DLL_PHSEL0_RANGE                            (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)) // DLL Rising Edge Phase Select.
#define DPHY_CA0_DLY_CTRL                                            (BASE_DFI_REGISTERS + 0x00000200) // 0x10128200
#define DPHY_CA0_DLY_CTRL__RSVD                                      (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DPHY_CA0_DLY_CTRL__CAC_DLY_NCA                               (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // CA Output Clock Delay Next CA.
#define DPHY_CA0_DLY_CTRL_1__RSVD                                    (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DPHY_CA0_DLY_CTRL__CA_DLY_NCA                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // CA Output Delay Next CA.
#define DPHY_CA0_DLY_CTRL_2__RSVD                                    (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define DPHY_CA0_DLY_CTRL__CAC_DLY                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // CA Output Clock Delay.
#define DPHY_CA0_DLY_CTRL_3__RSVD                                    (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DPHY_CA0_DLY_CTRL__CA_DLY                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // CA Output Delay.
#define DPHY_CA1_DLY_CTRL                                            (BASE_DFI_REGISTERS + 0x00000204) // 0x10128204
#define DPHY_CA1_DLY_CTRL__RSVD                                      (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DPHY_CA1_DLY_CTRL__CAC_DLY_NCA                               (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // CA Output Clock Delay Next CA.
#define DPHY_CA1_DLY_CTRL_1__RSVD                                    (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DPHY_CA1_DLY_CTRL__CA_DLY_NCA                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // CA Output Delay Next CA.
#define DPHY_CA1_DLY_CTRL_2__RSVD                                    (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define DPHY_CA1_DLY_CTRL__CAC_DLY                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // CA Output Clock Delay.
#define DPHY_CA1_DLY_CTRL_3__RSVD                                    (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DPHY_CA1_DLY_CTRL__CA_DLY                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // CA Output Delay.
#define DPHY_CA2_DLY_CTRL                                            (BASE_DFI_REGISTERS + 0x00000208) // 0x10128208
#define DPHY_CA2_DLY_CTRL__RSVD                                      (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DPHY_CA2_DLY_CTRL__CAC_DLY_NCA                               (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // CA Output Clock Delay Next CA.
#define DPHY_CA2_DLY_CTRL_1__RSVD                                    (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DPHY_CA2_DLY_CTRL__CA_DLY_NCA                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // CA Output Delay Next CA.
#define DPHY_CA2_DLY_CTRL_2__RSVD                                    (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define DPHY_CA2_DLY_CTRL__CAC_DLY                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // CA Output Clock Delay.
#define DPHY_CA2_DLY_CTRL_3__RSVD                                    (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DPHY_CA2_DLY_CTRL__CA_DLY                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // CA Output Delay.
#define DPHY_CA3_DLY_CTRL                                            (BASE_DFI_REGISTERS + 0x0000020c) // 0x1012820c
#define DPHY_CA3_DLY_CTRL__RSVD                                      (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DPHY_CA3_DLY_CTRL__CAC_DLY_NCA                               (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // CA Output Clock Delay Next CA.
#define DPHY_CA3_DLY_CTRL_1__RSVD                                    (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DPHY_CA3_DLY_CTRL__CA_DLY_NCA                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // CA Output Delay Next CA.
#define DPHY_CA3_DLY_CTRL_2__RSVD                                    (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define DPHY_CA3_DLY_CTRL__CAC_DLY                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // CA Output Clock Delay.
#define DPHY_CA3_DLY_CTRL_3__RSVD                                    (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DPHY_CA3_DLY_CTRL__CA_DLY                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // CA Output Delay.
#define DPHY_CA4_DLY_CTRL                                            (BASE_DFI_REGISTERS + 0x00000210) // 0x10128210
#define DPHY_CA4_DLY_CTRL__RSVD                                      (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DPHY_CA4_DLY_CTRL__CAC_DLY_NCA                               (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // CA Output Clock Delay Next CA.
#define DPHY_CA4_DLY_CTRL_1__RSVD                                    (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DPHY_CA4_DLY_CTRL__CA_DLY_NCA                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // CA Output Delay Next CA.
#define DPHY_CA4_DLY_CTRL_2__RSVD                                    (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define DPHY_CA4_DLY_CTRL__CAC_DLY                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // CA Output Clock Delay.
#define DPHY_CA4_DLY_CTRL_3__RSVD                                    (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DPHY_CA4_DLY_CTRL__CA_DLY                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // CA Output Delay.
#define DPHY_AD0_DLY_CTRL                                            (BASE_DFI_REGISTERS + 0x00000220) // 0x10128220
#define DPHY_AD0_DLY_CTRL__RSVD                                      (BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_AD0_DLY_CTRL__AD0C_DLY                                  (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // AD0 Output Clock Delay.
#define DPHY_AD0_DLY_CTRL_1__RSVD                                    (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DPHY_AD0_DLY_CTRL__AD0_DLY                                   (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // AD0 Output Delay.
#define DPHY_CK0_DLY_CTRL                                            (BASE_DFI_REGISTERS + 0x00000230) // 0x10128230
#define DPHY_CK0_DLY_CTRL__RSVD                                      (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DPHY_CK0_DLY_CTRL__CKC_DLY_NEXT                              (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // CK Output Clock Delay Next.
#define DPHY_CK0_DLY_CTRL_1__RSVD                                    (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DPHY_CK0_DLY_CTRL__CK_DLY_NEXT                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // CK Output Delay Next.
#define DPHY_CK0_DLY_CTRL_2__RSVD                                    (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define DPHY_CK0_DLY_CTRL__CKC_DLY                                   (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // CK Output Clock Delay.
#define DPHY_CK0_DLY_CTRL_3__RSVD                                    (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DPHY_CK0_DLY_CTRL__CK_DLY                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // CK Output Delay.
#define DPHY_QSG_D0_OUT                                              (BASE_DFI_REGISTERS + 0x00000290) // 0x10128290
#define DPHY_QSG_D0_OUT__RSVD                                        (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_QSG_D0_OUT__QSG_Dx_OUTP_NB                              (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // DQS Gate Data_x_ Calibration Out P Next Byte.
#define DPHY_QSG_D0_OUT_1__RSVD                                      (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define DPHY_QSG_D0_OUT__QSG_Dx_OUTN_NB                              (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // DQS Gate Data_x_ Calibration Out N Next Byte.
#define DPHY_QSG_D0_OUT_2__RSVD                                      (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_QSG_D0_OUT__QSG_Dx_OUTP                                 (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // DQS Gate Data_x_ Calibration Out P.
#define DPHY_QSG_D0_OUT_3__RSVD                                      (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define DPHY_QSG_D0_OUT__QSG_Dx_OUTN                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // DQS Gate Data_x_ Calibration Out N.
#define DPHY_QSG_D1_OUT                                              (BASE_DFI_REGISTERS + 0x00000294) // 0x10128294
#define DPHY_QSG_D1_OUT__RSVD                                        (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_QSG_D1_OUT__QSG_Dx_OUTP_NB                              (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // DQS Gate Data_x_ Calibration Out P Next Byte.
#define DPHY_QSG_D1_OUT_1__RSVD                                      (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define DPHY_QSG_D1_OUT__QSG_Dx_OUTN_NB                              (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // DQS Gate Data_x_ Calibration Out N Next Byte.
#define DPHY_QSG_D1_OUT_2__RSVD                                      (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_QSG_D1_OUT__QSG_Dx_OUTP                                 (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // DQS Gate Data_x_ Calibration Out P.
#define DPHY_QSG_D1_OUT_3__RSVD                                      (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define DPHY_QSG_D1_OUT__QSG_Dx_OUTN                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // DQS Gate Data_x_ Calibration Out N.
#define DPHY_QSG_D2_OUT                                              (BASE_DFI_REGISTERS + 0x00000298) // 0x10128298
#define DPHY_QSG_D2_OUT__RSVD                                        (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_QSG_D2_OUT__QSG_Dx_OUTP_NB                              (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // DQS Gate Data_x_ Calibration Out P Next Byte.
#define DPHY_QSG_D2_OUT_1__RSVD                                      (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define DPHY_QSG_D2_OUT__QSG_Dx_OUTN_NB                              (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // DQS Gate Data_x_ Calibration Out N Next Byte.
#define DPHY_QSG_D2_OUT_2__RSVD                                      (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_QSG_D2_OUT__QSG_Dx_OUTP                                 (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // DQS Gate Data_x_ Calibration Out P.
#define DPHY_QSG_D2_OUT_3__RSVD                                      (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define DPHY_QSG_D2_OUT__QSG_Dx_OUTN                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // DQS Gate Data_x_ Calibration Out N.
#define DPHY_QSG_D3_OUT                                              (BASE_DFI_REGISTERS + 0x0000029c) // 0x1012829c
#define DPHY_QSG_D3_OUT__RSVD                                        (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_QSG_D3_OUT__QSG_Dx_OUTP_NB                              (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // DQS Gate Data_x_ Calibration Out P Next Byte.
#define DPHY_QSG_D3_OUT_1__RSVD                                      (BIT(20)|BIT(21)|BIT(22)|BIT(23)) // RSVD.
#define DPHY_QSG_D3_OUT__QSG_Dx_OUTN_NB                              (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // DQS Gate Data_x_ Calibration Out N Next Byte.
#define DPHY_QSG_D3_OUT_2__RSVD                                      (BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_QSG_D3_OUT__QSG_Dx_OUTP                                 (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // DQS Gate Data_x_ Calibration Out P.
#define DPHY_QSG_D3_OUT_3__RSVD                                      (BIT(4)|BIT(5)|BIT(6)|BIT(7))  // RSVD.
#define DPHY_QSG_D3_OUT__QSG_Dx_OUTN                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // DQS Gate Data_x_ Calibration Out N.
#define DPHY_DQN_BYTE_SEL                                            (BASE_DFI_REGISTERS + 0x00000300) // 0x10128300
#define DPHY_DQN_BYTE_SEL__RSVD                                      (BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DQN_BYTE_SEL__DQN_BYTE_SEL                              (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // DQ Byte Select.
#define DPHY_DQN_RDDLY_CTRL0                                         (BASE_DFI_REGISTERS + 0x00000310) // 0x10128310
#define DPHY_DQN_RDDLY_CTRL0__RSVD                                   (BIT(31))                      // RSVD.
#define DPHY_DQN_RDDLY_CTRL0__DQ7_RDDLY                              (BIT(28)|BIT(29)|BIT(30))      // DQ7 Read Delay.
#define DPHY_DQN_RDDLY_CTRL0_1__RSVD                                 (BIT(27))                      // RSVD.
#define DPHY_DQN_RDDLY_CTRL0__DQ6_RDDLY                              (BIT(24)|BIT(25)|BIT(26))      // DQ6 Read Delay.
#define DPHY_DQN_RDDLY_CTRL0_2__RSVD                                 (BIT(23))                      // RSVD.
#define DPHY_DQN_RDDLY_CTRL0__DQ5_RDDLY                              (BIT(20)|BIT(21)|BIT(22))      // DQ5 Read Delay.
#define DPHY_DQN_RDDLY_CTRL0_3__RSVD                                 (BIT(19))                      // RSVD.
#define DPHY_DQN_RDDLY_CTRL0__DQ4_RDDLY                              (BIT(16)|BIT(17)|BIT(18))      // DQ4 Read Delay.
#define DPHY_DQN_RDDLY_CTRL0_4__RSVD                                 (BIT(15))                      // RSVD.
#define DPHY_DQN_RDDLY_CTRL0__DQ3_RDDLY                              (BIT(12)|BIT(13)|BIT(14))      // DQ3 Read Delay.
#define DPHY_DQN_RDDLY_CTRL0_5__RSVD                                 (BIT(11))                      // RSVD.
#define DPHY_DQN_RDDLY_CTRL0__DQ2_RDDLY                              (BIT(8)|BIT(9)|BIT(10))        // DQ2 Read Delay.
#define DPHY_DQN_RDDLY_CTRL0_6__RSVD                                 (BIT(7))                       // RSVD.
#define DPHY_DQN_RDDLY_CTRL0__DQ1_RDDLY                              (BIT(4)|BIT(5)|BIT(6))         // DQ1 Read Delay.
#define DPHY_DQN_RDDLY_CTRL0_7__RSVD                                 (BIT(3))                       // RSVD.
#define DPHY_DQN_RDDLY_CTRL0__DQ0_RDDLY                              (BIT(0)|BIT(1)|BIT(2))         // DQ0 Read Delay.
#define DPHY_DQN_RDDLY_CTRL2                                         (BASE_DFI_REGISTERS + 0x00000314) // 0x10128314
#define DPHY_DQN_RDDLY_CTRL2__RSVD                                   (BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DQN_RDDLY_CTRL2__DM_RDDLY                               (BIT(0)|BIT(1)|BIT(2))         // DM Read Delay.
#define DPHY_DQN_WDQ0_DLY                                            (BASE_DFI_REGISTERS + 0x00000320) // 0x10128320
#define DPHY_DQN_WDQ0_DLY__RSVD                                      (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DPHY_DQN_WDQ0_DLY__DQ1C_WDQDLY                               (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // DQ1 Clock Write Delay.
#define DPHY_DQN_WDQ0_DLY_1__RSVD                                    (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DPHY_DQN_WDQ0_DLY__DQ1D_WDQDLY                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // DQ1 Data Write Delay.
#define DPHY_DQN_WDQ0_DLY_2__RSVD                                    (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define DPHY_DQN_WDQ0_DLY__DQ0C_WDQDLY                               (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // DQ0 Clock Write Delay.
#define DPHY_DQN_WDQ0_DLY_3__RSVD                                    (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DPHY_DQN_WDQ0_DLY__DQ0D_WDQDLY                               (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // DQ0 Data Write Delay.
#define DPHY_DQN_WDQ2_DLY                                            (BASE_DFI_REGISTERS + 0x00000324) // 0x10128324
#define DPHY_DQN_WDQ2_DLY__RSVD                                      (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DPHY_DQN_WDQ2_DLY__DQ3C_WDQDLY                               (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // DQ3 Clock Write Delay.
#define DPHY_DQN_WDQ2_DLY_1__RSVD                                    (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DPHY_DQN_WDQ2_DLY__DQ3D_WDQDLY                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // DQ3 Data Write Delay.
#define DPHY_DQN_WDQ2_DLY_2__RSVD                                    (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define DPHY_DQN_WDQ2_DLY__DQ2C_WDQDLY                               (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // DQ2 Clock Write Delay.
#define DPHY_DQN_WDQ2_DLY_3__RSVD                                    (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DPHY_DQN_WDQ2_DLY__DQ2D_WDQDLY                               (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // DQ2 Data Write Delay.
#define DPHY_DQN_WDQ4_DLY                                            (BASE_DFI_REGISTERS + 0x00000328) // 0x10128328
#define DPHY_DQN_WDQ4_DLY__RSVD                                      (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DPHY_DQN_WDQ4_DLY__DQ5C_WDQDLY                               (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // DQ5 Clock Write Delay.
#define DPHY_DQN_WDQ4_DLY_1__RSVD                                    (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DPHY_DQN_WDQ4_DLY__DQ5D_WDQDLY                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // DQ5 Data Write Delay.
#define DPHY_DQN_WDQ4_DLY_2__RSVD                                    (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define DPHY_DQN_WDQ4_DLY__DQ4C_WDQDLY                               (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // DQ4 Clock Write Delay.
#define DPHY_DQN_WDQ4_DLY_3__RSVD                                    (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DPHY_DQN_WDQ4_DLY__DQ4D_WDQDLY                               (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // DQ4 Data Write Delay.
#define DPHY_DQN_WDQ6_DLY                                            (BASE_DFI_REGISTERS + 0x0000032c) // 0x1012832c
#define DPHY_DQN_WDQ6_DLY__RSVD                                      (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DPHY_DQN_WDQ6_DLY__DQ7C_WDQDLY                               (BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // DQ7 Clock Write Delay.
#define DPHY_DQN_WDQ6_DLY_1__RSVD                                    (BIT(21)|BIT(22)|BIT(23))      // RSVD.
#define DPHY_DQN_WDQ6_DLY__DQ7D_WDQDLY                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)) // DQ7 Data Write Delay.
#define DPHY_DQN_WDQ6_DLY_2__RSVD                                    (BIT(13)|BIT(14)|BIT(15))      // RSVD.
#define DPHY_DQN_WDQ6_DLY__DQ6C_WDQDLY                               (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // DQ6 Clock Write Delay.
#define DPHY_DQN_WDQ6_DLY_3__RSVD                                    (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DPHY_DQN_WDQ6_DLY__DQ6D_WDQDLY                               (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // DQ6 Data Write Delay.
#define DPHY_DQN_WDM_DLY                                             (BASE_DFI_REGISTERS + 0x00000330) // 0x10128330
#define DPHY_DQN_WDM_DLY__RSVD                                       (BIT(13)|BIT(14)|BIT(15)|BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DQN_WDM_DLY__DMC_WDQDLY                                 (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)) // DM Clock Write Delay.
#define DPHY_DQN_WDM_DLY_1__RSVD                                     (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DPHY_DQN_WDM_DLY__DMD_WDQDLY                                 (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)) // DM Data Write Delay.
#define DPHY_DFC_ADDR_REG0                                           (BASE_DFI_REGISTERS + 0x00000390) // 0x10128390
#define DPHY_DFC_ADDR_REG0__RSVD                                     (BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DFC_ADDR_REG0__DFC_ADDR1                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)) // DFC Address 1.
#define DPHY_DFC_ADDR_REG0_1__RSVD                                   (BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_DFC_ADDR_REG0__DFC_ADDR0                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // DFC Address 0.
#define DPHY_DFC_ADDR_REG2                                           (BASE_DFI_REGISTERS + 0x00000394) // 0x10128394
#define DPHY_DFC_ADDR_REG2__RSVD                                     (BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_DFC_ADDR_REG2__DFC_ADDR3                                (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)) // DFC Address 3.
#define DPHY_DFC_ADDR_REG2_1__RSVD                                   (BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_DFC_ADDR_REG2__DFC_ADDR2                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)) // DFC Address 2.
#define DPHY_DFC_DATA_REG0                                           (BASE_DFI_REGISTERS + 0x000003a0) // 0x101283a0
#define DPHY_DFC_DATA_REG0__DFC_DATA_HI                              (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // DFC Data Register Hi.
#define DPHY_DFC_DATA_REG0__DFC_DATA_LO                              (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // DFC Data Register Low.
#define DPHY_DFC_DATA_REG1                                           (BASE_DFI_REGISTERS + 0x000003a4) // 0x101283a4
#define DPHY_DFC_DATA_REG1__DFC_DATA_HI                              (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // DFC Data Register Hi.
#define DPHY_DFC_DATA_REG1__DFC_DATA_LO                              (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // DFC Data Register Low.
#define DPHY_DFC_DATA_REG2                                           (BASE_DFI_REGISTERS + 0x000003a8) // 0x101283a8
#define DPHY_DFC_DATA_REG2__DFC_DATA_HI                              (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // DFC Data Register Hi.
#define DPHY_DFC_DATA_REG2__DFC_DATA_LO                              (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // DFC Data Register Low.
#define DPHY_DFC_DATA_REG3                                           (BASE_DFI_REGISTERS + 0x000003ac) // 0x101283ac
#define DPHY_DFC_DATA_REG3__DFC_DATA_HI                              (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // DFC Data Register Hi.
#define DPHY_DFC_DATA_REG3__DFC_DATA_LO                              (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // DFC Data Register Low.
#define DPHY_LB_CTRL0                                                (BASE_DFI_REGISTERS + 0x000003c0) // 0x101283c0
#define DPHY_LB_CTRL0__RSVD                                          (BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_LB_CTRL0__LB_DQ_COMP_DLY1                               (BIT(24)|BIT(25)|BIT(26)|BIT(27)) // Loopback DQ Comparison Delay 1.
#define DPHY_LB_CTRL0_1__RSVD                                        (BIT(23))                      // RSVD.
#define DPHY_LB_CTRL0__LB_TEST_SYNC2_EN                              (BIT(22))                      // Loopback Test SYNC2_EN.
#define DPHY_LB_CTRL0__LB_COMP_STS_SUB_SEL                           (BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)) // Loopback Comparison Status SUBPHY Select.
#define DPHY_LB_CTRL0__LB_QS_LOC_SEL                                 (BIT(16))                      // Loopback DQS Location Select.
#define DPHY_LB_CTRL0__LB_AD_DDRMODE                                 (BIT(15))                      // Loopback Address DDR Mode.
#define DPHY_LB_CTRL0_2__RSVD                                        (BIT(12)|BIT(13)|BIT(14))      // RSVD.
#define DPHY_LB_CTRL0__LB_DQ_COMP_DLY                                (BIT(8)|BIT(9)|BIT(10)|BIT(11)) // Loopback DQ Comparison Delay.
#define DPHY_LB_CTRL0_3__RSVD                                        (BIT(5)|BIT(6)|BIT(7))         // RSVD.
#define DPHY_LB_CTRL0__LB_EN                                         (BIT(4))                       // Loopback Enable.
#define DPHY_LB_CTRL0__LB_STS_SEL                                    (BIT(0)|BIT(1)|BIT(2)|BIT(3))  // Loopback Status Register Select.
#define DPHY_LB_STS0                                                 (BASE_DFI_REGISTERS + 0x000003c4) // 0x101283c4
#define DPHY_LB_STS0__LB_STS_HI                                      (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // Loopback Status High.
#define DPHY_LB_STS0__LB_STS_LO                                      (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // Loopback Status Low.
#define DPHY_LB_CNT0                                                 (BASE_DFI_REGISTERS + 0x000003c8) // 0x101283c8
#define DPHY_LB_CNT0__RSVD                                           (BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_LB_CNT0__LB_CNT_HI                                      (BIT(16)|BIT(17)|BIT(18)|BIT(19)) // Loopback Counter High.
#define DPHY_LB_CNT0__LB_CNT_LO                                      (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // Loopback Counter Low.
#define DPHY_LB_SEED0                                                (BASE_DFI_REGISTERS + 0x000003d0) // 0x101283d0
#define DPHY_LB_SEED0__LB_SEED_1                                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // Loopback Seed 1.
#define DPHY_LB_SEED0__LB_SEED_0                                     (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // Loopback Seed 0.
#define DPHY_LB_SEED2                                                (BASE_DFI_REGISTERS + 0x000003d4) // 0x101283d4
#define DPHY_LB_SEED2__LB_SEED_3                                     (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // Loopback Seed 3.
#define DPHY_LB_SEED2__LB_SEED_2                                     (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // Loopback Seed 2.
#define DPHY_LB_SWEEP_0                                              (BASE_DFI_REGISTERS + 0x000003e0) // 0x101283e0
#define DPHY_LB_SWEEP_0__RSVD                                        (BIT(29)|BIT(30)|BIT(31))      // RSVD.
#define DPHY_LB_SWEEP_0__LB_SWEEP_BIT_EN                             (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)|BIT(25)|BIT(26)|BIT(27)|BIT(28)) // _1_ enable the corresponding BIT for auto write path delay line sweeping.
#define DPHY_LB_SWEEP_0_1__RSVD                                      (BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // RSVD.
#define DPHY_LB_SWEEP_0__LB_SWEEP_7                                  (BIT(7))                       // Loopback Sweep DLL PHSEL.
#define DPHY_LB_SWEEP_0__LB_SWEEP_6                                  (BIT(6))                       // Loopback Sweep Output Delay2.
#define DPHY_LB_SWEEP_0__LB_SWEEP_5                                  (BIT(5))                       // Loopback Sweep Output Delay1.
#define DPHY_LB_SWEEP_0__LB_SWEEP_4                                  (BIT(4))                       // Loopback Sweep Output Delay0.
#define DPHY_LB_SWEEP_0__LB_SWEEP_3                                  (BIT(3))                       // _1_ Enable lpbk test when LPBK DDRMODE_1 and LOC_SEL_1.
#define DPHY_LB_SWEEP_0__LB_SWEEP_2                                  (BIT(2))                       // _1_ Enable lpbk test when LPBK DDRMODE_0 and LOC_SEL_1.
#define DPHY_LB_SWEEP_0__LB_SWEEP_1                                  (BIT(1))                       // _1_ Enable lpbk test when LPBK DDRMODE_1 and LOC_SEL_0.
#define DPHY_LB_SWEEP_0__LB_SWEEP_0                                  (BIT(0))                       // _1_ Enable lpbk test when LPBK DDRMODE_0 and LOC_SEL_0.
#define DPHY_LB_CTRL2                                                (BASE_DFI_REGISTERS + 0x000003e4) // 0x101283e4
#define DPHY_LB_CTRL2__RSVD                                          (BIT(25)|BIT(26)|BIT(27)|BIT(28)|BIT(29)|BIT(30)|BIT(31)) // RSVD.
#define DPHY_LB_CTRL2__LB_OUT_DISABLE1                               (BIT(16)|BIT(17)|BIT(18)|BIT(19)|BIT(20)|BIT(21)|BIT(22)|BIT(23)|BIT(24)) // _1_disable the corresponding _24_16_ subphy data output.
#define DPHY_LB_CTRL2__LB_OUT_DISABLE                                (BIT(0)|BIT(1)|BIT(2)|BIT(3)|BIT(4)|BIT(5)|BIT(6)|BIT(7)|BIT(8)|BIT(9)|BIT(10)|BIT(11)|BIT(12)|BIT(13)|BIT(14)|BIT(15)) // _1_disable the corresponding _15_0_ subphy data output.

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static Error_t LPDDR4_init(void);
static void Dram_SetupInfo(void);
static void Dram_SetupStatus(uint32_t status);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//----------------------------------------------------------------------------------
/**
    @brief  One-time initialization of Dram

    @param[in]  pData       Dram initialization parameters

    @return     Error_t     cEcNoError: Dram init successful
                            cEcInvalidParameter: Input parameter is NULL
                            cEcHalDramInitFail:Dram init failure
**/
//----------------------------------------------------------------------------------
Error_t Dram_OneTimeInit(DramParamTable_t* pData)
{
    if ((LPDDR4_init() != cEcNoError) || (Dram_BasicTest() != cEcNoError))
    {
        Debug_Log(cLogDram, cLogInfo, ("DDR initialization fail.\n"));

        return cEcError;
    }

    /// Setup the DDR information variable
    Dram_SetupInfo();
    Dram_SetupStatus(DRAM_INIT_INDICATOR_GOOD);

    Debug_Log(cLogDram, cLogInfo, ("DDR initialization done.\n"));

    return cEcNoError;
}

Error_t LPDDR4_init(void)
{
    bool timeOut = false;
    uint32_t cnt;

    Debug_Log(cLogDram, cLogInfo, ("LPDDR4_init\n"));

    REG32_WRITE(0x1011304c, REG32_READ(0x1011304c) | BIT(20));
    REG32_WRITE(0x1011304c, REG32_READ(0x1011304c) | BIT(16) & (~BIT(17)));
    for (cnt = 0; cnt < 0x80000; cnt++);
    REG32_WRITE(0x1011304c, REG32_READ(0x1011304c) | BIT(18));

    //  AXI_DCTRL_INIT;
    REG32_WRITE(DBG1, DBG1__dis_dq);
    REG32_WRITE(PWRCTL, PWRCTL__selfref_en);
    Mrvl_WaitUntil(((REG32_READ(STAT)) == 0x00000000), 20000, &timeOut);
    if (timeOut)
    {
        return cEcTimeOut;
    }

    REG32_WRITE(MSTR, 0xC1080020); //x32 SDRAM device, 1 rank, burst length 16, FULL DQ bus wdth to SDRAM, LPDDR4
    REG32_WRITE(MRCTRL0, 0x4000d010); //Select ranks 0)
    REG32_WRITE(MRCTRL1, 0x0001fafb);
    REG32_WRITE(MRCTRL2, 0x80254c60);
    REG32_WRITE(DERATEEN, 0x00000404);
    REG32_WRITE(DERATEINT, 0xacf63e3a);
    REG32_WRITE(DERATECTL, 0x00000000);
    REG32_WRITE(PWRCTL, 0x00000180);
    REG32_WRITE(PWRTMG, 0x00221701);
    REG32_WRITE(HWLPCTL, 0x00a10001);
    REG32_WRITE(RFSHCTL0, 0x006022d0);
    REG32_WRITE(RFSHCTL1, 0x00030006);
    REG32_WRITE(RFSHCTL2, 0x00090000);
    REG32_WRITE(RFSHCTL3, 0x00000000);
    REG32_WRITE(RFSHTMG, 0x800a8001);
    REG32_WRITE(RFSHTMG1, 0x00610000);
    REG32_WRITE(CRCPARCTL0, 0x00000000);
    REG32_WRITE(CRCPARCTL1, 0x00000000);
    REG32_WRITE(INIT0, 0x0003000d);
    REG32_WRITE(INIT1, 0x00020008);
    REG32_WRITE(INIT2, 0x00002305);
    REG32_WRITE(INIT3, 0x00740037);
    REG32_WRITE(INIT4, 0x00330000);
    REG32_WRITE(INIT5, 0x0005000c);
    REG32_WRITE(INIT6, 0x0006004d);
    REG32_WRITE(INIT7, 0x0000004d);
    REG32_WRITE(DIMMCTL, 0x00000020);
    REG32_WRITE(RANKCTL, 0x0000e7a9);
    REG32_WRITE(DRAMTMG0, 0x2121482d);
    REG32_WRITE(DRAMTMG1, 0x00090901);
    REG32_WRITE(DRAMTMG2, 0x09121a1d);
    REG32_WRITE(DRAMTMG3, 0x00f0f006);
    REG32_WRITE(DRAMTMG4, 0x140F0914);
    REG32_WRITE(DRAMTMG5, 0x08081111);
    REG32_WRITE(DRAMTMG6, 0x0b01000a);
    REG32_WRITE(DRAMTMG7, 0x00000b03);
    REG32_WRITE(DRAMTMG8, 0x01010101);
    REG32_WRITE(DRAMTMG9, 0x4000000d);
    REG32_WRITE(DRAMTMG11, 0x0101001e);
    REG32_WRITE(DRAMTMG12, 0x00020000);
    REG32_WRITE(DRAMTMG13, 0x0e100002);
    REG32_WRITE(DRAMTMG14, 0x00000134);
    REG32_WRITE(DRAMTMG15, 0x00000000);
    REG32_WRITE(ZQCTL0, 0x442f0021);
    REG32_WRITE(ZQCTL1, 0x03600070);
    REG32_WRITE(ZQCTL2, 0x00000000);
    REG32_WRITE(DFITMG0, 0x039f810e);
    REG32_WRITE(DFITMG1, 0x00090202);
    REG32_WRITE(DFILPCFG0, 0x07f1f021);
    REG32_WRITE(DFILPCFG1, 0x00000001);
    REG32_WRITE(DFIUPD0, 0x40400018);
    REG32_WRITE(DFIUPD1, 0x009100fd);
    REG32_WRITE(DFIUPD2, 0x00000000);
    REG32_WRITE(DFIMISC, 0x00000041);
    REG32_WRITE(DFITMG2, 0x00001f0e);
    REG32_WRITE(DBICTL, 0x00000001);
    REG32_WRITE(DFIPHYMSTR, 0x00000000);
    REG32_WRITE(ADDRMAP0, 0x00001f1f);
    REG32_WRITE(ADDRMAP1, 0x00080808);
    REG32_WRITE(ADDRMAP2, 0x00000000);
    REG32_WRITE(ADDRMAP3, 0x00000000);
    REG32_WRITE(ADDRMAP4, 0x00001f1f);
    REG32_WRITE(ADDRMAP5, 0x07070707);
    REG32_WRITE(ADDRMAP6, 0x0F070707);
    REG32_WRITE(ADDRMAP7, 0x00000f0f);
    REG32_WRITE(ADDRMAP8, 0x00003f3f);
    REG32_WRITE(ADDRMAP9, 0x07070707);
    REG32_WRITE(ADDRMAP10, 0x07070707);
    REG32_WRITE(ADDRMAP11, 0x001f1f07);
    REG32_WRITE(ODTCFG, 0x03110b58);
    REG32_WRITE(ODTMAP, 0x00000000);
    REG32_WRITE(SCHED, 0x19391102);
    REG32_WRITE(SCHED1, 0x00000036);
    REG32_WRITE(PERFHPR1, 0xb100b9bd);
    REG32_WRITE(PERFLPR1, 0xdc00ac6f);
    REG32_WRITE(PERFWR1, 0x2e008b07);
    REG32_WRITE(DBG0, 0x00000000);
    REG32_WRITE(DBG1, 0x00000000);
    REG32_WRITE(DBGCMD, 0x00000000);
    REG32_WRITE(SWCTL, 0x00000001);
    REG32_WRITE(SWCTLSTATIC, 0x00000000);
    REG32_WRITE(POISONCFG, 0x00100011);
    REG32_WRITE(PCCFG, 0x00000101);
    REG32_WRITE(PCFGR_0, 0x00003277);
    REG32_WRITE(PCFGW_0, 0x000020d7);
    REG32_WRITE(PCTRL_0, 0x00000001);
    REG32_WRITE(PCFGQOS0_0, 0x00220003);
    REG32_WRITE(PCFGQOS1_0, 0x04f10033);
    REG32_WRITE(PCFGWQOS0_0, 0x01100e05);
    REG32_WRITE(PCFGWQOS1_0, 0x008505a4);
    REG32_WRITE(PCFGR_1, 0x000010d0);
    REG32_WRITE(PCFGW_1, 0x0000209a);
    REG32_WRITE(PCTRL_1, 0x00000001);
    REG32_WRITE(PCFGQOS0_1, 0x00110002);
    REG32_WRITE(PCFGQOS1_1, 0x059607f1);
    REG32_WRITE(PCFGWQOS0_1, 0x01100d07);
    REG32_WRITE(PCFGWQOS1_1, 0x01ed03ec);
    REG32_WRITE(PCFGR_2, 0x000041e1);
    REG32_WRITE(PCFGW_2, 0x00000281);
    REG32_WRITE(PCTRL_2, 0x00000001);
    REG32_WRITE(PCFGQOS0_2, 0x00100007);
    REG32_WRITE(PCFGQOS1_2, 0x050c0321);
    REG32_WRITE(PCFGWQOS0_2, 0x01110c0b);
    REG32_WRITE(PCFGWQOS1_2, 0x00750619);
    REG32_WRITE(PCFGR_3, 0x00001302);
    REG32_WRITE(PCFGW_3, 0x000010ca);
    REG32_WRITE(PCTRL_3, 0x00000001);
    REG32_WRITE(PCFGQOS0_3, 0x00100003);
    REG32_WRITE(PCFGQOS1_3, 0x007103b2);
    REG32_WRITE(PCFGWQOS0_3, 0x01000e08);
    REG32_WRITE(PCFGWQOS1_3, 0x0024019f);
    REG32_WRITE(PCFGR_4, 0x00001334);
    REG32_WRITE(PCFGW_4, 0x0000539b);
    REG32_WRITE(PCTRL_4, 0x00000001);
    REG32_WRITE(PCFGQOS0_4, 0x00120002);
    REG32_WRITE(PCFGQOS1_4, 0x04fa0479);
    REG32_WRITE(PCFGWQOS0_4, 0x01100a09);
    REG32_WRITE(PCFGWQOS1_4, 0x00ab0494);
    REG32_WRITE(PCFGR_5, 0x00006260);
    REG32_WRITE(PCFGW_5, 0x00005027);
    REG32_WRITE(PCTRL_5, 0x00000001);
    REG32_WRITE(PCFGQOS0_5, 0x00000001);
    REG32_WRITE(PCFGQOS1_5, 0x06980043);
    REG32_WRITE(PCFGWQOS0_5, 0x01100b06);
    REG32_WRITE(PCFGWQOS1_5, 0x011d0283);
    REG32_WRITE(DERATEEN_1, 0x00000404);
    REG32_WRITE(DERATEINT_1, 0xacf63e3a);
    REG32_WRITE(PWRTMG_1, 0x00221701);
    REG32_WRITE(RFSHCTL0_1, 0x006022d0);
    REG32_WRITE(RFSHTMG_1, 0x800a8001);
    REG32_WRITE(RFSHTMG1_1, 0x00610000);
    REG32_WRITE(INIT3_1, 0x00740037);
    REG32_WRITE(INIT4, 0x00330000);
    REG32_WRITE(INIT6_1, 0x0006004d);
    REG32_WRITE(INIT7_1, 0x0000004d);
    REG32_WRITE(RANKCTL_1, 0x0000a7a9);
    REG32_WRITE(DRAMTMG0_1, 0x2121482d);
    REG32_WRITE(DRAMTMG1_1, 0x00090901);
    REG32_WRITE(DRAMTMG2_1, 0x09121a1d);
    REG32_WRITE(DRAMTMG3_1, 0x00f0f006);
    REG32_WRITE(DRAMTMG4_1, 0x140f0914);
    REG32_WRITE(DRAMTMG5_1, 0x08081111);
    REG32_WRITE(DRAMTMG6_1, 0x0b01000a);
    REG32_WRITE(DRAMTMG7_1, 0x00000b03);
    REG32_WRITE(DRAMTMG8_1, 0x01010101);
    REG32_WRITE(DRAMTMG9_1, 0x4000000d);
    REG32_WRITE(DRAMTMG11_1, 0x0101001e);
    REG32_WRITE(DRAMTMG12_1, 0x00020000);
    REG32_WRITE(DRAMTMG13_1, 0x0e100002);
    REG32_WRITE(DRAMTMG14_1, 0x00000134);
    REG32_WRITE(DRAMTMG15_1, 0x00000000);
    REG32_WRITE(ZQCTL0_1, 0x442f0021);
    REG32_WRITE(DFITMG0_1, 0x039f810e);
    REG32_WRITE(DFITMG1_1, 0x00090202);
    REG32_WRITE(DFITMG2_1, 0x00001f0e);
    REG32_WRITE(ODTCFG_1, 0x03110b58);

    REG32_WRITE((BASE_MC6C_REG_CORT1 + 0x00004800), 0x80000000);
    REG32_WRITE((BASE_MC6C_REG_CORT1 + 0x00004900), 0x35350135);
    REG32_WRITE((BASE_MC6C_REG_CORT1 + 0x00004904), 0x35353535);
    REG32_WRITE(DBG1, 0x00000000);
    REG32_WRITE(PWRCTL, 0x00000180);
    REG32_WRITE(SWCTL, 0x00000000);
    REG32_WRITE(DFIMISC, 0x00000060);

    Debug_Log(cLogDram, cLogInfo, ("LPDDR4:DFI_INIT\n"));
    REG32_WRITE(DPHY_DQ_PAD_CTRL0, 0x0A0021C0);
    REG32_WRITE(DPHY_DQ_PAD_CTRL2, 0x03033340);
    REG32_WRITE(DPHY_DQ_PAD_CTRL4, 0x00000394);
    REG32_WRITE(DPHY_CK_PAD_CTRL2, 0x00003300);
    REG32_WRITE(DPHY_ADCM_PAD_CTRL0, 0x00000100);
    REG32_WRITE(DPHY_ADCM_PAD_CTRL2, 0x03033300);
    REG32_WRITE(DPHY_VREF_CTRL0,  0x00000000);
    REG32_WRITE(DPHY_DFI_CTRL0, 0x080b0a81);
    REG32_WRITE(DPHY_DFI_CTRL2, 0x00003170);
    REG32_WRITE(DPHY_DFI_CTRL4, 0x03120081);
    REG32_WRITE(DPHY_DFI_CTRL6, 0x00010044);
    REG32_WRITE(DPHY_DLL0_CTRL, 0x20202020);
    //REG32_WRITE(DPHY_DLL_CTRL0, 0x00800000);
    //REG32_WRITE(DPHY_DLL_CTRL0, 0x00000000);
    //while (!(REG32_READ(DPHY_DLL_CTRL0) & 0x00400000));
    REG32_WRITE(DPHY_DLL_CTRL0, 0x00002100);//[13] DLL_BYPS_EN
    REG32_WRITE(DPHY_DLL_CTRL2, REG32_READ(DPHY_DLL_CTRL2) & 0xFFFFF800 | 0x0000003F); // [10:0]DLL_DLY_TEST this value need to adjust manually
    REG32_WRITE(DPHY_DLL_CTRL0, 0x00010000);
    REG32_WRITE(DPHY_DLL_CTRL0, 0x00000000);
    REG32_WRITE(DPHY_DLL_CTRL2, ((REG32_READ(DPHY_DLL_CTRL2) & 0xfffff800) | 0x100));
    Mrvl_WaitUntil(((REG32_READ(DFISTAT)) & 0x00000001), 20000, &timeOut);
    if (timeOut)
    {
        return cEcTimeOut;
    }

    REG32_WRITE(DFIMISC, ((REG32_READ(DFIMISC)) | 0x00000001)); //DFIMISC
    REG32_WRITE(SWCTL, 0x00000001); //SWCTL
    Mrvl_WaitUntil(((REG32_READ(STAT)) & 0x1), 20000, &timeOut);
    if (timeOut)
    {
        return cEcTimeOut;
    }

    Debug_Log(cLogDram, cLogInfo, ("LPDDR4 init done\n"));

    return cEcNoError;
}

//----------------------------------------------------------------------------------
/**
    @brief Get Ddr size from the hardware information

    @param[in]  void

    @return     uint64_t      Return the DDR size.
**/
//----------------------------------------------------------------------------------
uint64_t Dram_GetSize(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr();

    ASSERT(pFwCfg != NULL);

    return (uint64_t)pFwCfg->ddrInfo.size * MBYTE;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//----------------------------------------------------------------------------------
/**
    @brief The basic writing and reding test for Ddr.

    @param[in]  void

    @return     Error_t  cEcNoError: if pass the test
                         cEcHalDramInitFail: if test faield
**/
//----------------------------------------------------------------------------------
Error_t Dram_BasicTest(void)
{
    uint32_t byteCount = 1024;
    uint8_t* pAddr = (uint8_t*)DIRECT_DRAM_ADDR;

    MEM_SET(pAddr, 0x5A, byteCount);

    while (byteCount--)
    {
        if (*pAddr != 0x5A)
        {
            Debug_Log(cLogDram, cLogInfo, ("Address 0x%x, Value 0x%x != Expected 0x5A\n", pAddr, *pAddr));
            return cEcError;
        }
        pAddr++;
    }

    return cEcNoError;
}

//----------------------------------------------------------------------------------
/**
    @brief Update DDR informations to firmware configuration.

    @param[in]  void

    @return     Error_t     always return cEcNoError
**/
//----------------------------------------------------------------------------------
static void Dram_SetupInfo(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr();

    ASSERT(pFwCfg != NULL);

    pFwCfg->ddrInfo.size = 1024;
    pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
}

//----------------------------------------------------------------------------------
/**
    @brief Update DDR status to firmware configuration.

    @param[in]  status  DDR init status

    @return     void
**/
//----------------------------------------------------------------------------------
static void Dram_SetupStatus(uint32_t status)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr();

    ASSERT(pFwCfg != NULL);

    pFwCfg->ddrInfo.status = status;
    pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
}

