#pragma once
/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//-----------------------------------------------------------------------------
//  This is Plp.h
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildCommon.h"
#include "HalApb.h"
#include "RegApb.h"
#include "SysTypes.h"
#include "MemoryMapShared.h"
#include "MessageTypes.h"
#include "Telemetry.h"
#if (PLP_SERVICE_TEST)
#include "HalTimer.h"
#endif
//-----------------------------------------------------------------------------
//  Definitions: feature/function switch
//-----------------------------------------------------------------------------
#if (_PLP_ != PLP_NONE)
#define SILERGY_SY72025                 0
#define MPS_MP5515                      1
#define MPS_MP5516                      2
#define NON_MP5515                      3
#define PLP_CAPACITANCE_FROM_I2C        TRUE
#define PLP_CHECK24                     TRUE
#define PLP_IC_CHECK_BIT                4
#define PLP_IC_CHECK_REGISTER           0x0F
// Temp use "Generation" to distinguish PMIC, need to use "NAND type" in future
// #if (_GENERATION_ == GENERATION_VAIL_B0)
// #if (_NAND_ == TSB_BICS6_CTLC_1024G)
// #define PLP_IC                          NON_MP5515
// #else
// #define PLP_IC                          MPS_MP5515
// #endif
// #else
// #define PLP_IC                          MPS_MP5515
// #endif
#define PLP_IC_FW                       gPlpIc
#define PLP_CHECK_FLUSH_NAND_TYPE_SLC   TRUE
#else
#define PLP_IC                          DWORD_MASK
#define PLP_CHECK_FLUSH_NAND_TYPE_SLC   FALSE
#endif
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
/// @brief PLP
#define PLP_NOPLOSS                     TRUE
#define PLP_PLOSS                       FALSE

#define PLP_CHARGE                      TRUE
#define PLP_DISCHARGE                   FALSE

#define PLP_HWCHECK_OK                  TRUE
#define PLP_HWCHECK_FAIL                FALSE
#define PLP_I2C_MTP                     DISABLE

#define DATA_SECTION_PLP_SET_CHARGE_DONE_BMP ATTR_SECTION(plp_set_charge_done_bmp_data)

#if (LOADER != DISABLE)
#define PLP_MAIN_SERVICE_CORE           CPU_FUNC_HOST_MAIN
#else
#define PLP_MAIN_SERVICE_CORE           CPU_FUNC_EXTRA_MAIN
#endif
#if (PLP_SERVICE_TEST)
#define PLP_SPOR_FLUSH_SERVICE_CORE     PLP_IRQ_SERVICE_CORE
#define PLP_SPOR_FTL_SERVICE_CORE       CPU_FUNC_LUT_MAIN
// #define PLP_SPOR_GET_LBA_STATUS_CORE    CPU_FUNC_DATA1_MAIN
#endif
#define PLP_IRQ_SERVICE_CORE            CPU_FUNC_BUFF_MAIN
#define PLP_AGING_SERVICE_CORE          CPU_FUNC_LUT_MAIN
#define PLP_TESTPIN_INT                 6
#define PLP_TESTPIN_STRPG               9
#define PLP_TESTPIN_PLOSS               10

#define PLP_I2C_MAX_DATA_BYTE           8
#define I2C_PLP_ADDRESS                 gPlpI2cAddr //To Do : Need to check layout to decide this address value

//#if (PLP_IC != MPS_MP5515)
#define PLP_REGULAR_VOLTAGE             28000   //mV
#define PLP_DISCHARGE_VOLTAGE           (PLP_REGULAR_VOLTAGE - gPlpDisVol2)
#define PLP_DISCHARGE_TIMEOUT_MS        (((PLP_DISC_HIGH_BDY_CAP * PLP_DISCHARGE_VOLTAGE / gPlpDisChrgCurr) * 1200 / 1000))
#define PLP_CHARGE_TIMEOUT_MS           (((PLP_DISC_HIGH_BDY_CAP * gPlpChrgVol    / gPlpChrgCurr) / 1000) * 1200 / 1000)
#define PLP_DEFAULT_DIS_VOL1            27150   //mV
#define PLP_DEFAULT_DIS_VOL2            25800   //mV If need to change, need to consider PGS interrupt and emergency captest trigger
//#else
#define PLP_DISCHARGE_TIMEOUT_MS_5515        5000
#define PLP_CHARGE_TIMEOUT_MS_5515           1500
//#endif

#define PLP_TIMEOUT_US                  5000
#define PLP_PLOSS_TIMEOUT_MS            500

#define PLP_CKECK24_SEC                 (24 * 60 * 60)
#define PLP_PGS_NOT_OK_CHK_SEC          60


#define PLP_VOLTAGE_THRE_SILERGY             PLP_SILERGY_BU_VOLTAGE_THRE

#define PLP_VOLTAGE_THRE_5515                PLP_MP5515_BU_VOLTAGE_THRE

#define PLP_VOLTAGE_THRE_5516                PLP_MP5516_BU_VOLTAGE_THRE


#define PLP_HWCHECK_FILTER_IC_DISCHARGE_PULSE_TH    100000  // 100ms

#define PLP_DETECT_SIZE                 8
#define PLP_CAPTEST_CHK_TIME            (4000) // ms
// for PLP Formula Calculate E = P X t = (C * V^2) * t / 2
//*************************Expample*******************************//
// 1) If HW test Result is t = 34ms and E = 98mj, P is 2.88
// 2) Target Design E = 190mj from 25.05 to 7.05 V & IC Discharge time measure t = 130ms so P = 1.46
// so from 1) R/W E = 98mj use 2) PLP IC Loading P = 1.46 we can have t = 67ms <---- this is the low boundary for IC Measure Time
//****************************************************************//
// the key to have low boundary is R/W Loading "E" & PLP IC Loading "P"
#if (_MODEL_TYPE_ == TYPE_E3S)
    #define PLP_DISC_HIGH_BDY_MS            360   // ms (1320*5*0.05455), vol1=28.066(V), vol2=26.576(V))
    #define PLP_DISC_HIGH_BDY_MS_5516       180   // ms
    #define PLP_DISC_LOW_BDY_MS             230   // ms ( 845*5*0.05455)
    #define PLP_DISC_LOW_BDY_MS_5516        110   // ms
    #define PLP_DISC_HIGH_BDY_CAP           940  // uF (100%)
    #define PLP_DISC_LOW_BDY_CAP            540   // uF (0.8 * 0.8 * 0.9)
    #define PLP_DISC_HIGH_BDY_ENERGY        475   // mJ
    #define PLP_DISC_LOW_BDY_ENERGY         212   // Oscilloscope measurement PLP worstCase E(mJ)
    #define PLP_AG_HIGH_BOUND               1128  // (1.2 * 0.9)
    #define PLP_AG_LOW_BOUND                799   // (0.85) more stricter, no * 0.9
#else
    #define PLP_DISC_HIGH_BDY_MS            360   // ms (1320*5*0.05455), vol1=28.066(V), vol2=26.576(V))
    #define PLP_DISC_HIGH_BDY_MS_5516       180   // ms
    #define PLP_DISC_LOW_BDY_MS             230   // ms ( 845*5*0.05455)
    #define PLP_DISC_LOW_BDY_MS_5516        110   // ms
    #define PLP_DISC_HIGH_BDY_CAP           1320  // uF (100%)
    #define PLP_DISC_LOW_BDY_CAP            760   // uF (0.8 * 0.8 * 0.9)
    #define PLP_DISC_HIGH_BDY_ENERGY        475   // mJ
    #define PLP_DISC_LOW_BDY_ENERGY         212   // Oscilloscope measurement PLP worstCase E(mJ)
    #define PLP_AG_HIGH_BOUND               1584
    #define PLP_AG_LOW_BOUND                1122
#endif




/*____________________________________________________________________*\
 |   _____   _______   _        ______   ______     _____   __     __ |
 |  / ____| |__   __| | |      |  ____| |  ___ \   / ____\  \ \   / / |
 | | (___      | |    | |      | |____  | |___) | / /  ___   \ \_/ /  |
 |  \___ \     | |    | |      |  ____| |  _  _/  | ( (_  |   \   /   |
 |  ____) |  __| |__  | |____  | |____  | | \ \   \ \___| |    | |    |
 | |_____/  |_______| |______| |______| |_|  \_\   \_____/     |_|    |
 |____________________________________________________________________|
\*                                                                    */

// Register address define
//|===============Register Name===========|Address|default value|MTP Storge|
#define PLP_REGISTER_SILERGY_MTP_CONTROL    0x00 //    0x00     |     N    |
#define PLP_REGISTER_SILERGY_LSW            0x01 //    0xB9     |     Y    |
#define PLP_REGISTER_SILERGY_DC2DC          0x02 //    0xC7     |     Y    |
#define PLP_REGISTER_SILERGY_BUCK_OFF       0x03 //    0x37     |     Y    |
#define PLP_REGISTER_SILERGY_VDIS1          0x04 //    0x46     |     Y    |
#define PLP_REGISTER_SILERGY_VDIS2          0x05 //    0x2F     |     Y    |
#define PLP_REGISTER_SILERGY_SWITCH_FREQ    0x06 //    0x11     |     Y    |
#define PLP_REGISTER_SILERGY_TDIS_H         0x07 //    0x00     |     N    |
#define PLP_REGISTER_SILERGY_TDIS_L         0x08 //    0x00     |     N    |
#define PLP_REGISTER_SILERGY_LSC            0x09 //    0x00     |     N    |
#define PLP_REGISTER_SILERGY_BUS            0x0A //    0x00     |     N    |
#define PLP_REGISTER_SILERGY_OVP            0x0B //    0x17     |     Y    |
#define PLP_REGISTER_SILERGY_IN             0x0C //    0x00     |     N    |
#define PLP_REGISTER_SILERGY_STR            0x0D //    0x00     |     N    |
#define PLP_REGISTER_SILERGY_TIMF           0x0E //    0x00     |     Y    |
#define PLP_REGISTER_SILERGY_TSTEP          0x0F //    0x11     |     Y    |

// Register offset define
//================0x00h MTP===============|offset|   bits  |default value|description|
#define PLP_SILERGY_MTP_WRITE_CTRL_OFST     0   //   [0]   | 0           |
#define PLP_SILERGY_MTP_WRITE_STS_OFST      2   //   [2]   |             |Read only

//================0x01h LSP ==============|offset|   bits  |default value|description|
#define PLP_SILERGY_LSP_EN_OFST             0   //   [0]   | 1           |Input Load Switch & PLP Enable Control
#define PLP_SILERGY_LSP_IN_OVP_EN_OFST      1   //   [1]   | 0           |IN OVP Clamp Enable Control
#define PLP_SILERGY_LSP_THER_BUCK_OFST      2   //   [2]   | 0           |Thermal condition Buck on/off control
#define PLP_SILERGY_LSP_LS_CURR_LIM_OFST    3   //  [5:3]  | 111         |Load Switch Current Limit
#define PLP_SILERGY_LSP_LS_SD_CTRL_OFST     6   //   [6]   | 0           |Load Switch Soft Shutdown control
#define PLP_SILERGY_LSP_ADC_EN_OFST         7   //   [7]   | 1           |ADC enable control

//================0x02h DCP===============|offset|   bits  |default value|description|
#define PLP_SILERGY_DCP_PLP_EN_OFST         0   //   [0]   | 1           |PLP Enable Control
#define PLP_SILERGY_DCP_BOOST_CURR_OFST     1   //  [3:1]  | 011         |Boost Peak current control
#define PLP_SILERGY_DCP_IDIS_CURR_OFST      6   //  [7:6]  | 11          |Capacitance measurement discharge current control

//================0x03h BUCK OFF VOL======|offset|   bits  |default value|description|
#define PLP_SILERGY_OFF_VOL_OFST            0   //  [7:0]  | 00110111    |Boost Peak current control

//================0x04h VDIS1=============|offset|   bits  |default value|description|
#define PLP_SILERGY_VDIS1_VDIS_OFST         0   //  [7:0]  | 01000110    |10.5 V

//================0x05h VDIS2=============|offset|   bits  |default value|description|
#define PLP_SILERGY_VDIS2_VDIS_OFST         0   //  [7:0]  | 00101111    |7.05 V

//================0x06h SF================|offset|   bits  |default value|description|
#define PLP_SILERGY_SF_FREQ_OFST            0   //  [0:1]  | 01          |PLP switching frequency
#define PLP_SILERGY_SF_ESR_DET_THRE_OFST    2   //  [3:2]  | 00          |ESR detection threshold
#define PLP_SILERGY_SF_MODE_OFST            4   //   [4]   | 1           |Boost CV/Burst mode select, 0 : Burst, 1 : CV
#define PLP_SILERGY_SF_CAP_TEST_EN_OFST     5   //   [5]   | 0           |Capacitance Measurement Enable control
#define PLP_SILERGY_SF_REVRSE_BLK_EN_OFST   6   //   [6]   | 0           |Reverse blocking enable control
#define PLP_SILERGY_SF_CAP_PRE_CHR_EN_OFST  7   //   [7]   | 0           |Super Capacitor Pre-charge Enable Bit

//================0x07h TIMERH============|offset|   bits  |default value|description|
#define PLP_SILERGY_TIMERH_OFST             0   //  [7:0]  | 00000000    |

//================0x08h TIMERL============|offset|   bits  |default value|description|
#define PLP_SILERGY_TIMERL_OFST             0   //  [7:0]  | 00000000    |

//================0x09h LSC===============|offset|   bits  |default value|description|
#define PLP_SILERGY_LSC_ESR_STATUS_OFST     0   //   [0]   | 0           |0= ESR test pass(test value < threshold) ,1= ESR test fail(test value > threshold)
#define PLP_SILERGY_LSC_BOOST_LATCH_OFST    1   //   [1]   | 0           |0= boost not latch, 1= boost latch
#define PLP_SILERGY_LSC_VALUE_OFST          2   //  [7:2]  | 000000      |Load Switch current

//================0x0Ah BUS===============|offset|   bits  |default value|description|
#define PLP_SILERGY_BUS_VOL_OFST            0   //  [7:0]  | 00000000    |BUS voltage

//================0x0Bh OVP===============|offset|   bits  |default value|description|
#define PLP_SILERGY_STR_OVP_VOL_OFST        0   //  [4:0]  | 10111       |STR voltage

//================0x0Ch VIN===============|offset|   bits  |default value|description|
#define PLP_SILERGY_IN_VOL_OFST             0   //  [7:0]  | 00000000    |IN voltage

//================0x0Dh STR===============|offset|   bits  |default value|description|
#define PLP_SILERGY_STR_VOL_OFST            0   //  [7:0]  | 00000000    |STR voltage

//================0x0Eh TIMF==============|offset|   bits  |default value|description|
#define PLP_SILERGY_TIMEF_OFST              0   //  [6:0]  | 0000000     |Burst mode fal time fault threshold
#define PLP_SILERGY_TIMEF_7_OFST            7   //   [7]   | 0           |0= STR fall time pass (Test value > setting threshold) //\
                                                                          1= STR fall time fault(Test value < setting threshold)

//================0x0Fh TSTEP=============|offset|   bits  |default value|description|
#define PLP_SILERGY_TSTEP_OFST              0   //  [7:0]  | 00000001    |PLP soft start time step setting register, SS time = 256 × T step


//0x03h BUCK OFF VOLTAGE
#define PLP_SILERGY_OFF_MIN_VOL             0     // mV
#define PLP_SILERGY_OFF_MAX_VOL             12240 // mV
#define PLP_SILERGY_OFF_DEFAULT_VOL         2640  // mV
#define PLP_SILERGY_OFF_VOL_STEP            48    // mV
#define PLP_SILERGY_GET_OFF_VOL(S)          (S * PLP_SILERGY_OFF_VOL_STEP) //mV
#define PLP_SILERGY_SET_OFF_VOL_STEP(V)     (V/PLP_SILERGY_OFF_VOL_STEP)

//0x04h & 0x05h VDIS1 & VDIS2
#define PLP_SILERGY_VDIS_MIN                0x64     // 15000 mV
#define PLP_SILERGY_VDIS_MAX                0xB7     // 27450 mV
#define PLP_SILERGY_VDIS_DEFAULT            10500 // mV
#define PLP_SILERGY_VDIS_STEP               150   // mV
#define PLP_SILERGY_GET_VDIS(S)             (S * PLP_SILERGY_VDIS_STEP) //mV
#define PLP_SILERGY_SET_VDIS_STEP(V)        (V/PLP_SILERGY_VDIS_STEP)
#define PLP_SILERGY_INVALID_VDIS(S)         ((S)%(PLP_SILERGY_VDIS_STEP))
//0x07h & 0x08h TIMER
#define PLP_SILERGY_TIMERH_MIN              0       // uS
#define PLP_SILERGY_TIMERH_MAX              8160000 // uS
#define PLP_SILERGY_TIMERL_MIN              0       // uS
#define PLP_SILERGY_TIMERL_MAX              31875   // uS
#define PLP_SILERGY_TIMERH_STEP             32000   // uS
#define PLP_SILERGY_TIMERL_STEP             125     // uS
#define PLP_SILERGY_GET_TIMERH(S)           (S * PLP_SILERGY_TIMERH_STEP) //uS
#define PLP_SILERGY_GET_TIMERL(S)           (S * PLP_SILERGY_TIMERL_STEP) //uS

//0x09h LSC Value
#define PLP_SILERGY_LSC_MIN                 0       // mA
#define PLP_SILERGY_LSC_MAX                 9450    // mA
#define PLP_SILERGY_LSC_STEP                150     // mA
#define PLP_SILERGY_GET_LSC(S)              (S * PLP_SILERGY_LSC_STEP)  //mA

//0x0Ah BUS Voltage
#define PLP_SILERGY_BUS_VOL_MIN             0       // mV
#define PLP_SILERGY_BUS_VOL_MAX             16000   // mV
#define PLP_SILERGY_BUS_VOL_STEP            64      // mV
#define PLP_SILERGY_GET_BUS_VOL(S)          (S * PLP_SILERGY_BUS_VOL_STEP)  //mV

//0x0Bh STR OVP Voltage
#define PLP_SILERGY_STR_OVP_VOL_MIN         7       // V
#define PLP_SILERGY_STR_OVP_VOL_MAX         38      // V
#define PLP_SILERGY_STR_OVP_VOL_STEP        1       // V
#define PLP_SILERGY_GET_STR_OVP_VOL(S)      (S * PLP_SILERGY_STR_OVP_VOL_STEP)  //V
#define PLP_SILERGY_SET_STR_OVP_VOL_STEP(V) ((V - PLP_SILERGY_STR_OVP_VOL_MIN) / PLP_SILERGY_STR_OVP_VOL_STEP)

//0x0Ch IN Voltage
#define PLP_SILERGY_IN_VOL_MIN              0       // mV
#define PLP_SILERGY_IN_VOL_MAX              16000   // mV
#define PLP_SILERGY_IN_VOL_STEP             64      // mV
#define PLP_SILERGY_GET_IN_VOL(S)           (S * PLP_SILERGY_IN_VOL_STEP)  //mV

//0x0Dh STR Voltage
#define PLP_SILERGY_STR_VOL_MIN             0       // mV
#define PLP_SILERGY_STR_VOL_MAX             36000   // mV
#define PLP_SILERGY_STR_VOL_STEP            150     // mV
#define PLP_SILERGY_GET_STR_VOL(S)          (S * PLP_SILERGY_STR_VOL_STEP)  //mV

//0x0Eh TIMF
#define PLP_SILERGY_TIMF_MIN                0       // mS
#define PLP_SILERGY_TIMF_MAX                5080    // mS
#define PLP_SILERGY_TIMF_STEP               40      // mS
#define PLP_SILERGY_GET_TIMF(S)             (S * PLP_SILERGY_TIMF_STEP) //mS
#define PLP_SILERGY_SET_TIMF_STEP(T)        (T /PLP_SILERGY_TIMF_STEP)

//0x0Fh TSTEP
#define PLP_SILERGY_TSTEP_MIN               250     // uS
#define PLP_SILERGY_TSTEP_MAX               63750   // uS
#define PLP_SILERGY_TSTEP_STEP              250     // mS
#define PLP_SILERGY_GET_TSTEP(S)            ( (S == 0 ? PLP_SILERGY_TSTEP_MIN : (S * PLP_SILERGY_TIMF_STEP)) )//mS
#define PLP_SILERGY_SET_TSTEP_STEP(T)       (T / PLP_SILERGY_TIMF_STEP)

//Other formula
#define PLP_SILERGY_WAIT_DISC_TIME(C,V,I)   (C * V / I)   // uF * mV / mA = uS
#define PLP_SILERGY_CAP_TEST_CAL(I,T,V1,V2) (I*T/(V1-V2)) // I(uA) * t(mS) / V(mV)

// Need to check
#define PLP_SILERGY_CAP_TEST_TOL            30  // 85% tol: 30uF
#define PLP_SILERGY_CAP_TEST_LOW_BDY_TOL    7   // 85% tol: 7uF

#define PLP_SILERGY_BU_VOLTAGE_THRE         28.5  // V Need to check

#define PLP_SILERGY_R_DISCHARGE             5   // 5kohm

#define PLP_SILERGY_BOOST_TIMEOUT           1000 * 1000 //(us), need to check

#define PLP_SILERGY_PRECHARGE_CURRENT       (160) //mA
/*_____________________________________________________*\
 |  _      _   _______   ______   ______   _   ______  |
 | | \    / | |  ___  \ |  ____| |  ____| | | |  ____| |
 | |  \  /  | | (___) | | |____  | |____  | | | |____  |
 | |   \/   | |  _____/ |____  | |____  | | | |____  | |
 | | |\  /| | | |        ____| |  ____| | | |  ____| | |
 | |_| \/ |_| |_|       |______| |______| |_| |______| |
 |_____________________________________________________|
\*                                                     */

#define PLP_REGISTER_MP5515_SYSCTRL1        0x01
#define PLP_REGISTER_MP5515_SYSCTRL2        0x20
#define PLP_REGISTER_MP5515_SYSCTRL3        0x21
#define PLP_REGISTER_MP5515_SYSCTRL4        0x22

#define PLP_REGISTER_MP5515_IRQ1            0x02
#define PLP_REGISTER_MP5515_IRQ2            0x03
#define PLP_REGISTER_MP5515_IRQ1_MASK       0x04
#define PLP_REGISTER_MP5515_IRQ2_MASK       0x05
#define PLP_REGISTER_MP5515_CAP_THRE        0x06
#define PLP_REGISTER_MP5515_TEMP_THRE       0x07
#define PLP_REGISTER_MP5515_ADC_SEL         0x09

#define PLP_REGISTER_MP5515_IN_VOLH         0x0A
#define PLP_REGISTER_MP5515_IN_VOLL         0x0B
#define PLP_REGISTER_MP5515_IN_CURH         0x0C
#define PLP_REGISTER_MP5515_IN_CURL         0x0D
#define PLP_REGISTER_MP5515_TEMP_VOLH       0x0E
#define PLP_REGISTER_MP5515_TEMP_VOLL       0x0F
#define PLP_REGISTER_MP5515_BU1_VOLH        0x12
#define PLP_REGISTER_MP5515_BU1_VOLL        0x13
#define PLP_REGISTER_MP5515_BU2_VOLH        0x14
#define PLP_REGISTER_MP5515_BU2_VOLL        0x15

#define PLP_REGISTER_MP5515_CAP_TIMEL       0x16
#define PLP_REGISTER_MP5515_CAP_TIMEH       0x17
#define PLP_REGISTER_MP5515_VIN_REC_CTRL    0x1B

// 0x01h Sys Control 1
#define PLP_MP5515_ENCH                     BIT(0)
#define PLP_MP5515_START_ADC                BIT(2)
#define PLP_MP5515_START_CAP                BIT(3)
// 0x02h Interrupt1 Status
#define PLP_MP5515_TEMP_WARN                BIT(0)
#define PLP_MP5515_PGS_NOT_OK               BIT(2)
#define PLP_MP5515_INPUT_OVER_VOLTAGE       BIT(3)
#define PLP_MP5515_INPUT_OVER_CURRENT       BIT(4)
#define PLP_MP5515_ADC_DONE                 BIT(6)
#define PLP_MP5515_CAP_TEST_DONE            BIT(7)
// 0x04h Interrupt1 Mask Control
#define PLP_MP5515_TEMP_WARN_MASK           BIT(0)
#define PLP_MP5515_PGS_NOT_OK_MASK          BIT(2)
#define PLP_MP5515_INPUT_OVER_VOLTAGE_MASK  BIT(3)
#define PLP_MP5515_INPUT_OVER_CURRENT_MASK  BIT(4)
#define PLP_MP5515_ADC_DONE_MASK            BIT(6)
#define PLP_MP5515_CAP_TEST_DONE_MASK       BIT(7)
#define PLP_MP5515_IRQ1_MASK_CONTROL        (PLP_MP5515_CAP_TEST_DONE_MASK | PLP_MP5515_ADC_DONE_MASK | PLP_MP5515_INPUT_OVER_CURRENT_MASK | PLP_MP5515_INPUT_OVER_VOLTAGE_MASK | PLP_MP5515_TEMP_WARN_MASK)
// 0x05h Interrupt2 Mask Control
#define PLP_MP5515_IC_TJ_WARN_MASK          BIT(3)
#define PLP_MP5515_IC_TJ_SHUTDOWN_MASK      BIT(4)
#define PLP_MP5515_ISOFET_OFF_MASK          BIT(5)
#define PLP_MP5515_SAS_DIS_MASK             BIT(6)
#define PLP_MP5515_IRQ2_MASK_CONTROL        (PLP_MP5515_SAS_DIS_MASK | PLP_MP5515_ISOFET_OFF_MASK | PLP_MP5515_IC_TJ_SHUTDOWN_MASK | PLP_MP5515_IC_TJ_WARN_MASK)
// 0x06h Backup Cap Threshold
#define PLP_MP5515_ICH                      0x0 // 0.5A
#define PLP_MP5515_PGS_THRE_BASIC           80
#define PLP_MP5515_PGS_THRE                 0xE // 85%(0x5) Max: 95%(0xF) Min: 80%(0x0)
// 0x09h ADC Source Select
#define PLP_MP5515_ADC_VIN                  BIT(0)
#define PLP_MP5515_ADC_CIN                  BIT(1)
#define PLP_MP5515_ADC_TEMP                 BIT(2)
#define PLP_MP5515_ADC_VBACKUP              BIT(4)
// 0x1Bh VIN Recover Control
#define PLP_MP5515_VIN_REC_MODE             BIT(0)
// 0x20h Sys Control 2
#define PLP_MP5515_BUCK_FSW                 (BIT(1) | BIT(2) | BIT(3))  // 1.25MHz


#define PLP_MP5515_CAP_TEST_TOL             30  // 85% tol: 30uF
#define PLP_MP5515_CAP_TEST_LOW_BDY_TOL     7   // 85% tol: 7uF

#define PLP_MP5515_BU_VOLTAGE_THRE          27  // V

#define PLP_MP5515_R_DISCHARGE              5   // 5kohm

#define PLP_MP5515_BOOST_TIMEOUT            1000 * 1000 //(us), need to check

#define PLP_MP5515_BU_VOLTAGE_CAL(value)               (value * 401 / 10 / 1023)
#define PLP_MP5515_CAP_TEST_CAL_PARAM(value1, value2)  ((double)value2 / (double)value1 - 1)   // x for Taylor series
#define PLP_MP5515_CAP_TEST_CAL(t, x)                  (t / (PLP_MP5515_R_DISCHARGE * (x - (x * x / 2) + (x * x * x / 3))))   // MP5515 Capacitance formula, use Taylor series instead of ln()
#define PLP_MP5515_PRECHARGE_CURRENT       (350) //mA

/*_____________________________________________________*\
 |  _      _   _______   ______   ______   _   ______  |
 | | \    / | |  ___  \ |  ____| |  ____| | | |  ____| |
 | |  \  /  | | (___) | | |____  | |____  | | | |____  |
 | |   \/   | |  _____/ |____  | |____  | | | |  __  | |
 | | |\  /| | | |        ____| |  ____| | | | | |__| | |
 | |_| \/ |_| |_|       |______| |______| |_| |______| |
 |_____________________________________________________|
\*                                                     */

// Register address define
#define PLP_REGISTER_MP5516_MTP             0x00
#define PLP_REGISTER_MP5516_EFUSE           0x01
#define PLP_REGISTER_MP5516_PLP             0x02
#define PLP_REGISTER_MP5516_VSTRG1          0x04
#define PLP_REGISTER_MP5516_VSTRG2          0x05
#define PLP_REGISTER_MP5516_STRG            0x06
#define PLP_REGISTER_MP5516_TIMER1          0x07
#define PLP_REGISTER_MP5516_TIMER2          0x08
#define PLP_REGISTER_MP5516_STATUS          0x09
#define PLP_REGISTER_MP5516_VIN_ADC         0x0D
#define PLP_REGISTER_MP5516_IIN_ADC         0x0E
#define PLP_REGISTER_MP5516_EFUSE_CTRL1     0x0F
#define PLP_REGISTER_MP5516_PLP_CTRL3       0x13
#define PLP_REGISTER_MP5516_PLP_CTRL4       0x14

// Register offset define
//================0x00h MTP===============|offset|   bits  |default value|description|
#define PLP_MP5516_MTP_WRITE_CTRL_OFST      0   //   [0]   | 0           |
#define PLP_MP5516_MTP_WRITE_STS_OFST       2   //   [2]   |             |Read only

//================0x01h EFUSE=============|offset|   bits  |default value|description|
#define PLP_MP5516_EFUSE_EN_OFST            0   //   [0]   | 1           |
#define PLP_MP5516_EFUSE_ILIM_OFST          3   //  [5:3]  | 111         |

//================0x02h PLP===============|offset|   bits  |default value|description|
#define PLP_MP5516_PLP_ENCH                 0   //   [0]   | 1           |
#define PLP_MP5516_PLP_ICHARGE_OFST         1   //  [3:1]  | 001         |
#define PLP_MP5516_PLP_IDIS_CAP_TEST_OFST   6   //  [7:6]  | 11          |

//================0x04h VSTRG1============|offset|   bits  |default value|description|
#define PLP_MP5516_VSTRG1_VSTRG_OFST        0   //  [7:0]  | 46H         |10.5 V

//================0x05h VSTRG2============|offset|   bits  |default value|description|
#define PLP_MP5516_VSTRG2_VSTRG_OFST        0   //  [7:0]  | 2FH         |7.05 V

//================0x06h STRG==============|offset|   bits  |default value|description|
#define PLP_MP5516_STRG_FSW_OFST            0   //  [0:1]  | 01          |
#define PLP_MP5516_STRG_ESR_TH_OFST         2   //  [2:3]  | 00          |
#define PLP_MP5516_STRG_CAP_EN_OFST         5   //   [5]   | 0           |
#define PLP_MP5516_STRG_PGS_MODE_OFST       7   //   [7]   | 0           |

//================0x07h TIMER1============|offset|   bits  |default value|description|
#define PLP_MP5516_TIMER1_TIMER_H_OFST      0   //  [7:0]  | 00H         |

//================0x08h TIMER2============|offset|   bits  |default value|description|
#define PLP_MP5516_TIMER2_TIMER_L_OFST      0   //  [7:0]  | 00H         |

//================0x09h STATUS============|offset|   bits  |default value|description|
#define PLP_MP5516_STATUS_ESR_ERR_OFST      0   //   [0]   | 0           |
#define PLP_MP5516_STATUS_STRG_OPEN_OFST    1   //   [1]   | 0           |
#define PLP_MP5516_STATUS_PGS_OFST          2   //   [2]   | 0           |
#define PLP_MP5516_STATUS_PGB_OFST          3   //   [3]   | 0           |
#define PLP_MP5516_STATUS_OT_OFST           4   //   [4]   | 0           |
#define PLP_MP5516_STATUS_CAPTEST_ERR_OFST  5   //   [5]   | 0           |
#define PLP_MP5516_STATUS_OV_OFST           6   //   [6]   | 0           |
#define PLP_MP5516_STATUS_ILIM_OFST         7   //   [7]   | 0           |

//================0x0Dh VIN===============|offset|   bits  |default value|description|
#define PLP_MP5516_VIN_ADC_OFST             0   //  [7:0]  | 00H         |

//================0x0Eh IIN===============|offset|   bits  |default value|description|
#define PLP_MP5516_IIN_ADC_OFST             0   //  [7:0]  | 00H         |

//================0x0Fh EFUSE_CTRL1=======|offset|   bits  |default value|description|
#define PLP_MP5516_EFUSE_CTRL1_EN_OFST      4   //   [4]   | 1           |

//================0x13h PLP_CTRL3=========|offset|   bits  |default value|description|
#define PLP_MP5516_PLP_CTRL3_CLBK_EN_OFST   0   //   [0]   | 0           |

//================0x14h PLP_CTRL4=====================|offset|   bits   |default value|description|
#define PLP_MP5516_PLP_CTRL4_VS_TH_CLBK_OFST             0   // [1:0]   | 00          |
#define PLP_MP5516_PLP_CTRL4_MAX_RLS_TIM_ER_CLBK_OFST    2   // [7:2]   | 010000      | 1.6 (ms)

//0x04h & 0x05h VSTRG
#define PLP_MP5516_MIN_STRG_VOLTAGE_STEP    0x64  // 15.0  V
#define PLP_MP5516_MAX_STRG_VOLTAGE_STEP    0xB7  // 27.45 V
#define PLP_MP5516_STEP_VOLTAGE             150   // mV
#define PLP_MP5516_SET_VSTRG_STEP(V)        (V/PLP_MP5516_STEP_VOLTAGE)
#define PLP_MP5516_GET_VSTRG(S)             (S * PLP_MP5516_STEP_VOLTAGE)   //mV
#define PLP_MP5516_INVALID_STRG_VOLTAGE(S)  ((S)%(PLP_MP5516_STEP_VOLTAGE))     //!=0 -> invalid

//0x07h & 0x08h TIMER
#define PLP_MP5516_COUNT_FREQ               500 //(Hz)
#define PLP_MP5516_CAL_DIS_TIME(H, L)       (1000 * 1 / PLP_MP5516_COUNT_FREQ * MAKE_U16(H, L)) //mS

//0x0Dh VIN
#define PLP_MP5516_VIN_LSB                  50  //(mV)
#define PLP_MP5516_GET_VIN_VOLTAGE(V)       (V * PLP_MP5516_VIN_LSB) // (mV)

//0x0Eh IIN
#define PLP_MP5516_GET_IIN_CURRENT(Ilsb, I) (Ilsb * I) // (mA)

//Other formula
#define PLP_MP5516_WAIT_DISC_TIME(C,V,I)    (C * V / I)   // uF * mV / mA = uS
#define PLP_MP5516_CAP_TEST_CAL(I,T,V1,V2)  (I*T/(V1-V2)) // I(uA) * t(mS) / V(mV)

// Need to check
#define PLP_MP5516_CAP_TEST_TOL             30  // 85% tol: 30uF
#define PLP_MP5516_CAP_TEST_LOW_BDY_TOL     7   // 85% tol: 7uF

#define PLP_MP5516_BU_VOLTAGE_THRE          28  // V

#define PLP_MP5516_R_DISCHARGE              5   // 5kohm

#define PLP_MP5516_BOOST_TIMEOUT            1000 * 1000 //(us), need to check
#define PLP_MP5516_PRECHARGE_CURRENT       (150) //mA
#if (PLP_SERVICE_TEST)
//-----------------------------------------------------------------------------
//  SPOR related definitions:
//-----------------------------------------------------------------------------
#define PLP_SPOR_MINISRU_NEW                    (gPlpSPORInfo.blk == WORD_MASK)
// #define PLP_SPI_AREA_CNT                        (5) // Write buffer, LBA list, RAID buffer, P2L data, P2L Info

#define PLP_TAG_PLP                             0x54504C50 // TPLP
#define PLP_TAG_WRITE                           0x57425546 // WBUF
#define PLP_TAG_LBA                             0x4C42414C // LBAL
#define PLP_TAG_RAID                            0x52414944 // RAID
#define PLP_TAG_P2LData                         0x50324C44 // P2LD
#define PLP_TAG_P2LINFO                         0x50324C49 // P2LI
#define PLP_TAG_FTLRAID                         0x46544C52 // FTLR

#define PLP_TAG_PLPSIMAIN                       0x57525349 // WRSI
#define PLP_TAG_PLPSIPLST                       0x54534C50 // PLST
#define PLP_TAG_PLPSIPURU                       0x55525550 // PURU
#define PLP_TAG_PLPSIPELS                       0x534C4550 // PELS
#define PLP_TAG_PLPSISECU                       0x53434553 // SECU
#define PLP_TAG_PLPSIFIRM                       0x4649524D // FIRM
#define PLP_TAG_PLPSIRUND                       0x444E5552 // RUND
#define PLP_TAG_PLPSISRUT                       0x54555253 // SRUT
#define PLP_TAG_PLPSIRUTB                       0x42545552 // RUTB
#define PLP_TAG_PLPSIRUVC                       0x43565552 // RUVC
#define PLP_TAG_PLPSITRIM                       0x4D495254 // TRIM
#define PLP_TAG_PLPSIPUMG                       0x474D5550 // PUMG
#define PLP_TAG_PLPSITELE                       0x454C4554 // TELE
#define PLP_TAG_PLPSILBAL                       0x4C41424C // LBAL
#define PLP_TAG_PLPSIPASS                       0x53534150 // PASS

#define PLP_MRK_SLOT0                           0x4D524B30 //<MRK0
#define PLP_MRK_SLOT1                           0x4D524B31 //<MRK1
#define PLP_MRK_TAG                             0x4D4B     //<MK

#define PLP_CAP_WARNING_TAG                     0x5741524E     //<WARN
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#define SPOR_STAGE_WAIT(STAGE)                   \
{                                                \
    while(smPlpSporStage != (STAGE)){Buffer_ProcMediaDone();}   \
}
#define SPOR_STAGE_WAIT_SEND(STAGE)                   \
{                                                \
    while(smPlpSporStage != (STAGE)){Buffer_ProcMediaDone();Buffer_ProcMediaReq();}   \
}
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#define SPOR_STAGE_WAIT(STAGE)                   \
{                                                \
    while(smPlpSporStage != (STAGE)){Lut_ProcMediaDone();}   \
}
#define SPOR_STAGE_WAIT_SEND(STAGE)                   \
{                                                \
    while(smPlpSporStage != (STAGE)){Lut_ProcMediaDone();Lut_ProcMediaReq();}   \
}
#endif
#define SPOR_STAGE_SET(STAGE)                    \
{                                                \
    smPlpSporStage = (STAGE);                    \
}

#define PLP_HEADER_AREA_SIZE               (12)

#define PLP_NORMAL_STREAM_CNT              (3)         // NORMAL_STREAM_COUNT
#define PLP_GC_STREAM_CNT                  (1)         // GC_STREAM_COUNT
#define PLP_LBALIST_CNT                    (1)
#define PLP_GC_ACROSS_SRU_STREAM           (1)
#define PLP_TOTAL_STREAM_CNT               (PLP_NORMAL_STREAM_CNT + PLP_GC_STREAM_CNT)

#define PLP_HDR_AREA_CNT                   (PLP_NORMAL_STREAM_CNT + PLP_LBALIST_CNT)          // host data related area
#define PLP_P2LD_AREA_CNT                  (PLP_TOTAL_STREAM_CNT + PLP_GC_ACROSS_SRU_STREAM)  // P2L Data related area (MAX_STREAM_NUM) + PLP_GC_ACROSS_SRU_STREAM
#define PLP_P2LI_AREA_CNT                  (PLP_TOTAL_STREAM_CNT + PLP_GC_ACROSS_SRU_STREAM)  // P2L Info related area (MAX_STREAM_NUM) + PLP_GC_ACROSS_SRU_STREAM
#define PLP_RAID_AREA_CNT                  (PLP_TOTAL_STREAM_CNT + PLP_GC_ACROSS_SRU_STREAM)  // HostRAID related area (MAX_STREAM_NUM) + PLP_GC_ACROSS_SRU_STREAM
#define PLP_LUTRAID_AREA_CNT               (6)         // LUT related area
#define PLP_PLPSI_AREA_CNT                 (11)        // PLP SI related area (SI_PLP_AREA_COUNT)
#define PLP_AREA_TOTAL_CNT                 (PLP_HDR_AREA_CNT + PLP_P2LD_AREA_CNT + PLP_P2LI_AREA_CNT + PLP_RAID_AREA_CNT + PLP_LUTRAID_AREA_CNT + PLP_PLPSI_AREA_CNT)

// PLP Marker Related
#define PLP_MRK_BUF_CNT                    (30)
#define PLP_MRK_SYS_CNT                    (10)
#define PLP_MRK_VAC_CNT                    (20)
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define PLP_MRK_ST_FREQ                    (48) // every 4 stream record one time at multi stream mode
#else
#define PLP_MRK_ST_FREQ                    (24) // every 4 stream record one time at multi stream mode
#endif
//-----------------------------------------------------------------------------
//  Statistic related definitions:
//-----------------------------------------------------------------------------
#define PLP_STATISTICS_SLOT_CNT                   (8)
#define PLP_MARKER_VERSION                        (0x10)
#define PLP_CAP_TEST_PERIOD                       (86400) // (sec) 24hr
#define PLP_CAP_TEST_PERIOD_VUC                   (10)    // (sec) 10sec
#define PLP_CAP_EMERGENCY_CHK_PERIOD              (6)     // (sec) 6sec
//-----------------------------------------------------------------------------
//  plp partial rebuild definitions:
//-----------------------------------------------------------------------------
#define PLP_HISTORY_SIZE                          (8192)
#define PLP_HISTORY_SECTOR                        (2)

//-----------------------------------------------------------------------------
//  Private data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief PLP SPI AREA
typedef enum
{
    PlpWriteBuff = 0,
    PlpLbaList   = PlpWriteBuff + PLP_NORMAL_STREAM_CNT,
    PlpP2LData,
    PlpP2LInfo     = PlpP2LData + PLP_P2LD_AREA_CNT,
    PlpRaidBuff    = PlpP2LInfo + PLP_P2LI_AREA_CNT,
    PlpFtlRaidBuff = PlpRaidBuff + PLP_RAID_AREA_CNT,
    PlpSi          = PlpFtlRaidBuff + PLP_LUTRAID_AREA_CNT,
    PlpAreaMax
} PlpSpiArea_t;

/// @brief PLP SPOR STAGE
typedef enum
{
    PlpSPORStart,
    PlpMiniSruRelated = PlpSPORStart,
    PlpWriteRelated,
    PlpFtlRelated,
    PlpHostRaidRelated,
    PlpLutBe,
    PlpBlockRaid,
    PlpSpi,
    PlpSporFakeRecoverVac,
    PlpSporFakeSyncVac,
    PlpSporFakeVacChk,
    PlpSporFakeLut,
    PlpSPOREnd
} PlpSporStage_t;

/// @brief PLP SPOR shared memory type
typedef enum
{
    PlpSPORInfo,
    PlpStateInfo,
} PlpSporSmType_t;

typedef enum
{
    PlpFull,
} PlpSporState_t;

typedef enum
{
    // Reset WDT cas
    PlpMrkRaidParityOut,
    PlpMrkFlushBufIdx60,
    PlpMrkSyncSysinfoEvery48Jobs,
    PlpMrkOnlyResetWDT = PlpMrkSyncSysinfoEvery48Jobs,
    // All Core enter PLP serviceLoop
    PlpMrkStartHost,
    PlpMrkStartDa0,
    PlpMrkStartBuff,
    PlpMrkStartDa1,
    PlpMrkStartBE0,
    PlpMrkStartBE1,
    PlpMrkStartLut,
    PlpMrkStartBE2,
    PlpMrkStartAdm,
    PlpMrkStartEx,
    PlpMrkTimeOut,
    PlpMrkExpired,
    // Media
    PlpMrkWaitIPCCStart,
    PlpMrkWaitIPCC,
    PlpMrkFilterJob,
    PlpMrkProcRead,
    PlpMrkMediaWait,
    PlpMrkMediaWAD,
    // Buffer
    PlpMrkBufferWaitBeDone,
    PlpMrkSetGcLastBufIdx,
    PlpMrkSetPlpType,
    PlpMrkGetRaid,
    PlpMrkBufChkLutIpc,
    PlpMrkBufCleanWaitPool,
    PlpMrkResetSN,
    PlpMrkProcGcAcr,
    PlpMrkProcGcSpor,
    PlpMrkProcGcBuf,
    PlpMrkChkGcRead1,
    PlpMrkChkGcRead2,
    PlpMrkModifyReq,
    PlpMrkNoXferDoneVac,
    PlpMrkFlushBufIdx,
    PlpMrkFlush,
    PlpMrkP2LSt,
    PlpMrkP2L,
    PlpMrkSporWrite,
    PlpMrkBufWhileLoop,
    PlpMrkRaidRead,
    PlpMrkRaidReadStart,
    PlpMrkRaidReadClr,
    PlpMrkRaidReadHost,
    PlpMrkRaidReadLut,
    PlpMrkRaidReadSend,
    PlpMrkRaidWriteStart,
    PlpMrkRaidWriteSend,
    PlpMrkFlushDummy,
    PlpMrkPlpRaidWrite,
    PlpMrkPlpRaidFree,
    PlpMrkSaveRaidInfo,
    PlpMrkBufBeCmplt,
    PlpMrkSpi,
    PlpMrkSpiDone,
    PlpMrkWriteFail,
    PlpMrkReadFail,
    // Lut
    PlpMrkMiniSruTag,
    PlpMrkLutWaitBeDone,
    PlpMrkGetMiniSru,
    PlpMrkPushFioHaltPool,
    PlpMrkPendingJob,
    PlpMrkPendingJobLoop,
    PlpMrkPendingUpVac,
    PlpMrkPendingJobGcLoop,
    PlpMrkSporFtl,
    PlpMrkClrVac30Pu,
    PlpMrkClrVac,
    PlpMrkSsLog,
    PlpMrkSaveSysinfoPlmtl,
    PlpMrkSaveSysinfoRu1,
    PlpMrkSaveSysinfoRu2,
    PlpMrkSaveSysinfoDone,
    PlpMrkLutWhileLoop,
    PlpMrkFtlRaidStart,
    PlpMrkFtlRaidEnd,
    PlpMrkSyncSysinfo,
    PlpMrkSyncSysinfoStartArea,
    PlpMrkSyncFtlLastLogError,
    // Sysinfo Area Start
    PlpMrkSysinfoMain = PlpMrkSyncSysinfoStartArea,
    PlpMrkSysinfoPList,
    PlpMrkSysinfoPuRuPlBmp,
    PlpMrkSysinfoPersEvtLog,
    PlpMrkSysinfoSecurity,
    PlpMrkSysinfoFirmware,
    PlpMrkSysinfoRuNode,
    PlpMrkSysinfoRuVac,
    PlpMrkSysinfoTrimEsn,
    PlpMrkSysinfoPuMgr,
    PlpMrkSysinfoTelemetry,
    PlpMrkSyncSysinfoEndArea = PlpMrkSysinfoTelemetry,
    // Sysinfo Area End
    PlpMrkSyncSysinfoDone,
    PlpMrkLutBeCmplt,
    PlpMrkPlpDone,
    PlpMrkEnd = PlpMrkPlpDone,
    PlpMrkCnt
} PlpMarker_t;
#endif

/// @brief PLP IC
typedef enum
{
    SilergySy72025,
    MpsMp5515,
    MpsMp5516
} PlpIc_t;

/// @brief PLP HW Check Mode
typedef enum
{
    PlpHwCheckModeCharge = 0x01,
    PlpHwCheckModeCTest,
    PlpHwCheckModeTest
} PlpHwCheckMode_t;

typedef enum
{
    PlpFlushCheckSlc,
    PlpFlushCheckTlc
} PlpCheckFlushNandType_t;

typedef enum
{
    PlpCapTestForce = 0,
    PlpCapTestIssue,
    PlpCapTestDone,
    PlpCapTestWait
} PlpChargeMode_t;

typedef enum
{
    PlpCapTest,
    PlpleakCurrTest
} PlpTestType_t;

typedef enum
{
    PlpMonDumpInfo,
    PlpMonReadVoltage,
    PlpMonCapTest,
    PlpMonMfgTest,
    PlpMonSetRegVal,
    #if (PLP_SERVICE_TEST)
    PlpMonPowerLoss,
    PlpMonDeletSpi,
    PlpMonStat,
    #endif
} PlpMonCmd_t;

// PLP_IC_FW == SILERGY_SY72025
//MTP
typedef enum
{
    PlpMtpWriteNotBusySilergy,
    PlpMtpWriteBusySilergy
} PlpMtpStatusSilergy_t;

//Load Switch parameter
typedef enum
{
    PlpLspCurrSilergy_0,  //1.2 A
    PlpLspCurrSilergy_1,  //2.0 A
    PlpLspCurrSilergy_2,  //2.5 A
    PlpLspCurrSilergy_3,  //3.0 A
    PlpLspCurrSilergy_4,  //3.5 A
    PlpLspCurrSilergy_5,  //4.0 A
    PlpLspCurrSilergy_6,  //4.5 A
    PlpLspCurrSilergy_7,  //6.2 A
    PlpLspCurrSilergy_Cnt
} PlpLspSilergy_t;

//DC2DC
typedef enum
{
    PlpChrgCurrSilergy_0,       //300  mA
    PlpChrgCurrSilergy_1,       //500  mA
    PlpChrgCurrSilergy_2,       //600  mA
    PlpChrgCurrSilergy_3,       //800  mA
    PlpChrgCurrSilergy_4,       //1000 mA
    PlpChrgCurrSilergy_5,       //1500 mA
    PlpChrgCurrSilergy_6,       //2000 mA
    PlpChrgCurrSilergy_7,       //2500 mA
    PlpChrgCurrSilergy_Cnt
} PlpChrgCurrSilergy_t;

typedef enum
{
    PlpCapTestCurrSilergy_0,    //2240  uA
    PlpCapTestCurrSilergy_1,    //5270  uA
    PlpCapTestCurrSilergy_2,    //10000 uA
    PlpCapTestCurrSilergy_3,    //20000 uA
    PlpCapTestCurrSilergy_Cnt
} PlpCapTestCurrSilergy_t;

//Switch Frequency
typedef enum
{
    PlpSfFreqSilergy_0,     //250 kHz
    PlpSfFreqSilergy_1,     //500 kHz
    PlpSfFreqSilergy_2,     //1   MHz
    PlpSfFreqSilergy_3      //1.5 MHz
} PlpSfFreqSilergy_t;

typedef enum
{
    PlpSfEsrThresSilergy_0, //50  mV
    PlpSfEsrThresSilergy_1, //100 mV
    PlpSfEsrThresSilergy_2, //150 mV
    PlpSfEsrThresSilergy_3  //200 mV
} PlpSfEsrThresSilergy_t;
// PLP_IC_FW == MPS_MP5516
//0x00h MTP
typedef enum
{
    PlpMtpWriteNotBusy5516,
    PlpMtpWriteBusy5516
} PlpMtpStatus5516_t;

//0x01h EFUSE
typedef enum
{
    PlpEfuseCurr5516_0,  //1.2 A
    PlpEfuseCurr5516_1,  //2.0 A
    PlpEfuseCurr5516_2,  //2.5 A
    PlpEfuseCurr5516_3,  //3.0 A
    PlpEfuseCurr5516_4,  //3.5 A
    PlpEfuseCurr5516_5,  //4.0 A
    PlpEfuseCurr5516_6,  //4.5 A
    PlpEfuseCurr5516_7,  //6.0 A
    PlpEfuseCurr5516_Cnt
} PlpEfuseCurrLim5516_t;

//0x02h PLP
typedef enum
{
    PlpChrgCurr5516_0,   //0.8  A
    PlpChrgCurr5516_1,   //1.15 A
    PlpChrgCurr5516_2,   //1.5  A
    PlpChrgCurr5516_3,   //1.85 A
    PlpChrgCurr5516_4,   //2.2  A
    PlpChrgCurr5516_5,   //2.55 A
    PlpChrgCurr5516_6,   //2.9  A
    PlpChrgCurr5516_7,   //3.25 A
    PlpChrgCurr5516_Cnt
} PlpChrgCurr5516_t;

typedef enum
{
    PlpCapTestCurr5516_0,  //2  mA
    PlpCapTestCurr5516_1,  //5  mA
    PlpCapTestCurr5516_2,  //10 mA
    PlpCapTestCurr5516_3,  //20 mA
    PlpCapTestCurr5516_Cnt
} PlpCapTestCurr5516_t;

//0x06h STRG
typedef enum
{
    PlpStrgFsw5516_0,  // 300  kHz
    PlpStrgFsw5516_1,  // 600  kHz
    PlpStrgFsw5516_2,  // 900  kHz
    PlpStrgFsw5516_3,  // 1200 kHz
} PlpStrgFsw5516_t;

typedef enum
{
    PlpStrgEsrTh5516_0,  // 50  mV
    PlpStrgEsrTh5516_1,  // 100 mV
    PlpStrgEsrTh5516_2,  // 150 mV
    PlpStrgEsrTh5516_3,  // 200 mV
} PlpStrgEsrTh5516_t;

//0x14h PLP CTRL4
typedef enum
{
    PlpCtrl4VsThClbk5516_0,  // 95.0 %
    PlpCtrl4VsThClbk5516_1,  // 92.5 %
    PlpCtrl4VsThClbk5516_2,  // 90.0 %
    PlpCtrl4VsThClbk5516_3,  // 87.5 %
} PlpCtrl4VsThClbk5516_t;

#if (CHK_FW_TYPE(FW_NORMAL))
typedef enum
{
    cMFCmd_Sucess                    = 0x00,
    cMFCmd_PlpFailCircuit            = 0x15, //15h I2C bus fault to PMIC
    cMFCmd_PlpFailCompleteCorrectly  = 0x16, //16h
    cMFCmd_PlpFailLeakTest           = 0x17, //17h
    cMFCmd_PlpFailTimeOut            = 0x18, //18h
    cMFCmd_PlpNoSupport              = 0x19, //19h
} PmicStatusCode_t;
#endif

enum
{
    cPlpShutDownTypeFail = 0,
    cPlpShutDownTypeBoth,
    cPlpShutDownTypePor,
    cPlpShutDownTypeSpor,
};

typedef enum
{
    PmicCallFailParams              = 0x80000001,
    PmicCallFailI2C,
    PmicCallFailInitialCharge,
    PmicCallFailVoltageBoost,
    PmicCallFailCapacitance,
} PmicReturnCode_t;

typedef struct
{
    uint32_t DisChargeTime;
    uint32_t ChargeTime;
} CapInfo_t;

typedef struct
{
    uint32_t backVol1       :16;
    uint32_t backVol2       :16;
    uint32_t disChargeTime  :16;
    uint32_t capacitance    :16;
} capTResult_t;

typedef struct
{
    uint32_t disChargeElapseTime:16;
    uint32_t capacitorVoltage:16;
} VoltageReadResult_t;

typedef struct
{
    uint64_t         cmd        :8;             //00h
    uint64_t         subCmd     :8;             //01h
    uint64_t         length     :32;            //02h
    uint64_t         rsvd       :16;            //06h
    union
    {
        uint32_t all[3];
        struct
        {
            uint32_t testVol1            :16;    //08h
            uint32_t testVol2            :16;    //0Ah
            uint32_t rsvd1[2];
        } capTestCmd;
        struct
        {
            uint32_t numOfReading       :8;     //08h
            uint32_t unUsed             :8;     //09h
            uint32_t readingInterval    :16;    //0Ah
            uint32_t maxPermisleakCurr;         //0Ch
            uint32_t maxPermisLeakESR;          //10h
        } leakCurrCmd;
    };
    uint32_t rsvd1;
} tMF_CMD_PLP_Hdr;
COMPILE_ASSERT(sizeof(tMF_CMD_PLP_Hdr) == 24, "sizeof(tMF_CMD_PLP_Hdr) shall be 24 bytes!");

typedef struct
{
    uint64_t         status     :8;         //00h
    uint64_t         subStatus  :8;         //01h
    uint64_t         length     :32;        //02h
    uint64_t         rsvd       :16;        //06h
    union
    {
        uint32_t all[23];
        struct
        {
            uint32_t capacitance;           //08h
            uint32_t startVol;              //0Ch
            uint32_t testVol;               //10h
            uint32_t chargeTime;            //14h
            uint32_t chargeCurr;            //18h
            uint32_t disChargeTime;         //1ch
            uint32_t totalTestTime;         //20h
            uint32_t dischargeCurr;         //24h
            uint32_t testRunCount;          //28h, Number of times capacitor test has been run
            PmicReturnCode_t returnCode;    //2Ch
            uint32_t rsvd1[13];
        } capTResult;
        struct
        {
            uint32_t leakCurr;              //08h
            uint32_t equResis;              //0Ch
            PmicReturnCode_t returnCode;    //10h
            VoltageReadResult_t result[20]; //14h ~ 62h
        } leakTResult;
    };
    uint32_t rsvd2;
} tMF_RES_PLP_Hdr;
COMPILE_ASSERT(sizeof(tMF_RES_PLP_Hdr) == 104, "sizeof(tMF_RES_PLP_Hdr) shall be 104 bytes!");

typedef struct
{
    tMF_CMD_PLP_Hdr*    pCmd;
    tMF_RES_PLP_Hdr*    pRes;
    uint32_t            destStep   : 8;
    uint32_t            currStep   : 8;
    uint32_t            operate    : 8;
    uint32_t            testDone   : 1;
    uint32_t            rsvd       : 7;
} plpMfgTest;
COMPILE_ASSERT(sizeof(plpMfgTest) == 12, "sizeof(plpMfgTest) shall be 12 bytes!");

// Aging structure
typedef struct
{
    union
    {
        uint32_t allPlpCharaMeasure;
        struct
        {
            uint32_t   capacitance    :1;
            uint32_t   testVol1       :1;
            uint32_t   chargeTime     :1;
            uint32_t   rsvd           :29;
        }plpCharaMeasure;
    };
    union
    {
        uint32_t allPlpCharaParam;
        struct
        {
            uint16_t   testVol2;
            uint16_t   testVol1;

        }plpCharaParam;
    };

} tAG_CMD_PLP;
COMPILE_ASSERT(sizeof(tAG_CMD_PLP) == 8, "sizeof(tAG_CMD_PLP) shall be 8 bytes!");
typedef struct
{
    uint16_t     status;
    uint16_t     staticCap;
    uint16_t     testVol1;
    uint16_t     chargeTime;
} tAG_RES_PLP;
COMPILE_ASSERT(sizeof(tAG_RES_PLP) == 8, "sizeof(tAG_RES_PLP) shall be 8 bytes!");
typedef struct
{
    tAG_CMD_PLP*     pCmd;
    tAG_RES_PLP*     pRes;
} plpAging;
COMPILE_ASSERT(sizeof(plpAging) == 8, "sizeof(plpAging) shall be 14 bytes!");
#if (PLP_SERVICE_TEST)
typedef struct
{
    uint16_t  blk;
    uint16_t  page;
    uint16_t  die;
    uint16_t  plane;
    uint32_t  raidReq[3]; // 12 bytes
} PlpSPORInfo_t;
COMPILE_ASSERT(sizeof(PlpSPORInfo_t) == 20, "sizeof(PlpSPORInfo_t) shall be 20 bytes!");
typedef struct
{
    Paa_t    startPaa;
    uint32_t auCnt;   // Number of au in plp block
    uint32_t tag;
} PlpAreaInfo_t;
COMPILE_ASSERT(sizeof(PlpAreaInfo_t) == 12, "sizeof(PlpAreaInfo_t) shall be 12 bytes!");

typedef struct
{
    uint32_t normalSD;
    uint32_t plpSD;
} PlpSDInfo_t;
COMPILE_ASSERT(sizeof(PlpSDInfo_t) == 8, "sizeof(PlpSDInfo_t) shall be 8 bytes!");

typedef struct
{
    uint32_t validTag;
    uint32_t SN;
} PlpNorTag_t;
COMPILE_ASSERT(sizeof(PlpNorTag_t) == 8, "sizeof(PlpNorTag_t) shall be 8 bytes!");

typedef struct
{
    uint32_t  bmp;
    uint32_t  remainCnt :8;
    uint32_t  raidPu    :8;
    uint32_t  rsvd      :16;
} SISlcBadBlock_t;
COMPILE_ASSERT(sizeof(SISlcBadBlock_t) == 8, "shall be equal to 8B");

typedef union
{
    struct
    {
        uint8_t       header[PLP_HEADER_AREA_SIZE];
        PlpAreaInfo_t body[PLP_AREA_TOTAL_CNT];
        SISlcBadBlock_t siSlcbadblkbmp;
    };
    struct
    {
        uint32_t        stateTag;
        uint32_t        miniSru;
        uint8_t         plpType;
        uint8_t         plpLastRaidDie;
        uint16_t        plpLastRaidWl;
        PlpAreaInfo_t   areaWriteBuffer[PLP_NORMAL_STREAM_CNT]; //   0 - 2
        PlpAreaInfo_t   areaLBAList;                            //   3
        PlpAreaInfo_t   areaP2LD[PLP_P2LD_AREA_CNT];            //   4 - 8
        PlpAreaInfo_t   areaP2LI[PLP_P2LI_AREA_CNT];            //   9 - 13
        PlpAreaInfo_t   areaRAID[PLP_RAID_AREA_CNT];            //  14 - 18
        PlpAreaInfo_t   areaFTLP[PLP_LUTRAID_AREA_CNT];         //  19 - 24
        PlpAreaInfo_t   areaPLPSI[PLP_PLPSI_AREA_CNT];          //  25 - 35
        SISlcBadBlock_t miniSruBadBlkBmp;
    };
} PlpStateInfo_t;
COMPILE_ASSERT(sizeof(PlpStateInfo_t) == 452, "sizeof(PlpStateInfo_t) shall be 452 bytes!");

typedef struct
{
    uint64_t id: 8;
    uint64_t timeDelta: 27;
    uint64_t rsvd: 29;
} PlpMarkerInfo_t;
COMPILE_ASSERT(sizeof(PlpMarkerInfo_t) == 8, "sizeof(PlpMarkerInfo_t) shall be 8 bytes!");

typedef struct
{
    uint64_t timeStamp;
    uint8_t  id;
    uint8_t  fwRevision[16];
    uint8_t  plpMrkVer;
    uint16_t validTag;
    uint32_t SN;
} PlpMarkerHeader_t;
COMPILE_ASSERT(sizeof(PlpMarkerHeader_t) == 32, "sizeof(PlpMarkerHeader_t) shall be 32 bytes!");

typedef struct
{
    uint8_t id;
    uint8_t timeDelta[4];
    uint8_t rsvd[23];
    uint8_t checkSum[4];
} PlpMarkerEntry_t;
COMPILE_ASSERT(sizeof(PlpMarkerEntry_t) == 32, "sizeof(PlpMarkerEntry_t) shall be 32 bytes!");
#endif

#if (PLP_TRACELOG)
typedef struct
{
    uint32_t backVol1       :16;
    uint32_t backVol2       :16;
    uint32_t disChargeTime  :16;
    uint32_t capacitance    :16;
    uint32_t disChargeCurr  :16;
    uint32_t chargeCurr     :16;
    uint32_t plpIc;
} TracelogPlpInit_t;
COMPILE_ASSERT(sizeof(TracelogPlpInit_t) == 16, "sizeof(TracelogPlpInit_t) shall be 16 bytes!");

typedef struct
{
    uint32_t        stateTag;
    uint32_t        miniSru;
    uint8_t         plpType;
    uint8_t         plpLastRaidDie;
    uint16_t        plpLastRaidWl;
} TracelogPlpState_t;
COMPILE_ASSERT(sizeof(TracelogPlpState_t) == 12, "sizeof(TracelogPlpState_t) shall be 12 bytes!");

typedef struct
{
    uint32_t idx;
    Paa_t    startPaa;
    uint32_t auCnt;   // Number of au in plp block
    uint32_t tag;
} TracelogPlpArea_t;
COMPILE_ASSERT(sizeof(TracelogPlpArea_t) == 16, "sizeof(TracelogPlpArea_t) shall be 16 bytes!");

typedef struct
{
    uint32_t stream;
    uint32_t updateIdx;
    uint32_t lastTblDie;
    uint32_t flushCnt;
    uint32_t totalFlushCnt;
} TracelogPlpP2L_t;
COMPILE_ASSERT(sizeof(TracelogPlpP2L_t) == 20, "sizeof(TracelogPlpP2L_t) shall be 20 bytes!");

typedef struct
{
    uint32_t raidGroup;
    uint32_t doneCnt;
    uint32_t wl;
    uint32_t sRu;
} TracelogPlpRaid_t;
COMPILE_ASSERT(sizeof(TracelogPlpRaid_t) == 16, "sizeof(TracelogPlpP2L_t) shall be 16 bytes!");

typedef struct
{
    uint32_t stream;
    uint32_t puIdx;
    uint32_t sru;
    uint32_t ofst;
    uint32_t page;
    uint32_t flushCnt;
} TracelogPlpPlmt_t;
COMPILE_ASSERT(sizeof(TracelogPlpPlmt_t) == 24, "sizeof(TracelogPlpPlmt_t) shall be 24 bytes!");

typedef struct
{
    uint32_t id;
    uint32_t time;
} TracelogPlpMrk_t;
COMPILE_ASSERT(sizeof(TracelogPlpPlmt_t) == 24, "sizeof(TracelogPlpPlmt_t) shall be 24 bytes!");

typedef struct
{
    uint32_t dw[10];
} TracelogPlpCommon_t;
COMPILE_ASSERT(sizeof(TracelogPlpCommon_t) == 40, "sizeof(TracelogPlpCommon_t) shall be 40 bytes!");

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)
void Plp_TraceLogRecordPlpInit(capTResult_t* capTResult);
#endif
#if (_CPU_FUNC_ == PLP_SPOR_FLUSH_SERVICE_CORE)
extern void Plp_TraceLogRecordPlpState(void);
extern void Plp_TraceLogRecordPlpArea(uint32_t idx, PlpAreaInfo_t* areaInfo);
extern void Plp_TraceLogRecordPlpP2L(uint32_t stream, uint32_t updateIdx, uint32_t lastTblDie, uint32_t flushCnt, uint32_t totalFlushCnt);
extern void Plp_TraceLogRecordPlpRaid(uint32_t raidGroup, uint32_t doneCnt, uint32_t wl, uint32_t sRu);
extern void Plp_TraceLogRecordPlpPlmt(uint32_t stream, uint32_t puIdx, uint32_t ofst, uint32_t sru, uint32_t page, uint32_t flsuhCnt);
extern void Plp_TraceLogRecordPlpMrk(uint32_t id, uint32_t time);
#endif
#endif
//-----------------------------------------------------------------------------
//  Public data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#if (_PLP_ != PLP_NONE)
#define PLP_GET_STATUS(CPUID)                   smPlpChargeStatus[CPUID]
#define PLP_SET_STATUS(CPUID, S)                {BEGIN_CS; smPlpChargeStatus[CPUID] = S; END_CS;}
#define PLP_CHECK_STATUS(S)                     (PLP_GET_STATUS((HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId()))== (S))
#else
#define PLP_GET_STATUS()                        PLP_CHARGE
#define PLP_SET_STATUS(CPUID, S)
#endif

#define PLP_GPIO_READ_INTPUT_SPG                (HalGpio_ReadPin(PLP_TESTPIN_SPG))       //((HAL_GPIO_ReadAllPin() & BIT(1)) >> 1)
#define PLP_GPIO_READ_INTPUT_C_HEALTH           (HalGpio_ReadPin(PLP_TESTPIN_HEALTH))    //((HAL_GPIO_ReadAllPin() & BIT(6)) >> 6)
#define PLP_GPIO_READ_INTPUT_PLOSS              (HalGpio_ReadPin(PLP_TESTPIN_PLOSS))     //(PLOSS# Power Loss)
#define PLP_GPIO_READ_OUTPUT_ENCON              (HalGpio_ReadOutPin(PLP_TESTPIN_ENCON))  //((HAL_GPIO_ReadAllOutPin() & BIT(12)) >> 12)
#define PLP_GPIO_READ_OUTPUT_C_TEST             (HalGpio_ReadOutPin(PLP_TESTPIN_C_TEST)) //((HAL_GPIO_ReadAllOutPin() & BIT(4)) >> 4)

#define PLP_GPIO_WRITE_OUTPUT_ENCON(value)      (HalGpio_WritePin(PLP_TESTPIN_ENCON, value))
#define PLP_GPIO_WRITE_OUTPUT_C_TEST(value)     (HalGpio_WritePin(PLP_TESTPIN_C_TEST, value))

#define PLP_CAL_CURRENT(V,C,T)                  ((V*C/T) / 1000)
#define PLP_CAL_RESISTANCE(V,I)                 (V/I)

#define PLP_CAP_TEST_DEFAULT_TEST_VOLTAGE_SILERGY       (30 * 1000)  //mV
#define PLP_CAP_TEST_SET_TEST_VOLTAGE_SILERGY           (31 * 1000) //mV

#define PLP_CAP_TEST_DEFAULT_TEST_VOLTAGE       (PLP_VOLTAGE_THRE * 1000) //mV
#define PLP_CAP_TEST_SET_TEST_VOLTAGE           (PLP_VOLTAGE_THRE * 1000) //mV

#define PLP_CAP_TEST_DEFAULT_CHECK_VOLTAGE      (PLP_VOLTAGE_THRE * 1000) //mV

#define PLP_LEAKAGE_TEST_DEFAULT_READ_COUNT     20
#define PLP_LEAKAGE_TEST_COUNT                  100
#define PLP_LEAKAGE_TEST_COUNT_PER_SEC          100 // in hundredths of a second
// #if (PLP_IC == MPS_MP5515)
#define PLP_LEAKAGE_TEST_MAX_LEAK_CURRENT_5515      (175000)    //nA, Mp5515 internal leakage current ~= 100 uA, \
                                                                  100 + (28V/(510K+15K)) ~= 153 uA + 15% range
#define PLP_LEAKAGE_TEST_MAX_EQU_RESISTANCE_5515    (160000)    //ohms, = 28V / PLP_LEAKAGE_TEST_MAX_LEAK_CURRENT
// #else //TBD
#define PLP_LEAKAGE_TEST_MAX_LEAK_CURRENT_TBD       (DWORD_MASK)
#define PLP_LEAKAGE_TEST_MAX_EQU_RESISTANCE_TBD     (0)
// #endif
#define PLP_LEAKAGE_TEST_TOTAL_VOL_DROP(V0, V1) (V0 - V1)
#define PLP_LEAKAGE_TEST_AVG_VOL(V0, V1)        ((V0 + V1) >> 1)
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
#if (PLP_SERVICE_TEST)
#if (_CPU_FUNC_ == PLP_SPOR_FLUSH_SERVICE_CORE || _CPU_FUNC_ == PLP_SPOR_FTL_SERVICE_CORE)
   extern TimerTick_t gPlpTickPloss;
//    #if (_PLP_ == PLP_EXT)
//    extern uint32_t gExtPlpDone;
//    #endif
#endif
#endif
//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
#if (_PLP_ != PLP_NONE)
extern volatile uint32_t smPlpChargeStatus[PLP_INIT_DONE_SIZE / sizeof(uint32_t)];
extern uint32_t gPlpCapTestCnt;
Error_t Plp_OneTimeInit(InitBootMode_t initMode);
Error_t Plp_SecTimeInit(InitBootMode_t initMode);
bool    Plp_Ploss(void);
#if CO_SUPPORT_DEVICE_SELF_TEST
uint32_t Plp_DSTGetCap();
#endif
#if (_CPU_FUNC_ == PLP_IRQ_SERVICE_CORE)
extern  bool     gPlpIrq;
#endif
#if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)||((CHK_FW_TYPE(FW_AGING))&&(_CPU_FUNC_ == PLP_AGING_SERVICE_CORE))
extern  uint16_t gPlpDisChrgCurr;
extern  uint16_t gPlpChrgCurr;
extern  uint16_t gPlpDisVol1;
extern  uint16_t gPlpDisVol2;
extern  uint16_t gPlpChrgVol;

uint8_t Plp_VscHwCheck(MsgVsc_t* pMsg);
void    Plp_ForeceWaitCapTestDone(capTResult_t* capTResult);
void    Plp_MfgTest(plpMfgTest* plpMfg);
void    Plp_MfgTestDump(plpMfgTest* plpMfg);
void    Plp_MonHandler(PlpMonCmd_t plpMonCmdOp, uint8_t param0, uint32_t param1, uint32_t param2, uint32_t param3);
void    Plp_Aging(plpAging* plpAg);
Error_t Plp_DeviceSelfTest();
#endif
#if (_CPU_FUNC_ == PLP_MAIN_SERVICE_CORE)
Error_t      Plp_GetI2cIssueCapTest(void);
capTResult_t Plp_GetI2cDoneCapTest(void);
#endif

#if (PLP_SERVICE_TEST)
#if (_CPU_FUNC_ == PLP_SPOR_FLUSH_SERVICE_CORE || _CPU_FUNC_ == PLP_SPOR_FTL_SERVICE_CORE)
void    Spor_OneTimeInit(InitBootMode_t initMode);
extern  PlpSPORInfo_t  gPlpSPORInfo;
extern  PlpStateInfo_t gPlpStateInfo;
#endif
#endif
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
void    Spor_ErasePlpNor(uint8_t shutdownType, InitBootMode_t initMode);
void    Spor_ReleaseOldPlpBlock(InitBootMode_t initMode);
#endif
#endif
/* End of File */
