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
//! @brief mcif Registers
//!
//=============================================================================

// Generated with Dullahan v1.4.4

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
        uint32_t EN                          :4;      ///<BIT [3:0] EN
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} McifCm7ExternalEventEnable1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_2                    :3;      ///<BIT [2:0] rsvd_0_2
        uint32_t ITCMADDR                    :21;     ///<BIT [23:3] itcmaddr
        uint32_t ITCMMASTER                  :4;      ///<BIT [27:24] itcmmaster
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} McifCm7ItcmEccStatus1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECOREVNUM                   :4;      ///<BIT [3:0] ECOREVNUM
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] rsvd_4_31
    } b;
} EcoRevNum1Core0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LOCKUP                      :1;      ///<BIT [0] LOCKUP
        uint32_t SLEEPING                    :1;      ///<BIT [1] SLEEPING
        uint32_t SLEEPDEEP                   :1;      ///<BIT [2] SLEEPDEEP
        uint32_t SLEEPHOLDACKN               :1;      ///<BIT [3] SLEEPHOLDACKn
        uint32_t GATEHCLK                    :1;      ///<BIT [4] GATEHCLK
        uint32_t ETMPWRUPREQ                 :1;      ///<BIT [5] ETMPWRUPREQ
        uint32_t WICENACK                    :1;      ///<BIT [6] WICENACK
        uint32_t WAKEUP                      :1;      ///<BIT [7] WAKEUP
        uint32_t TRCENA                      :1;      ///<BIT [8] TRCENA
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] rsvd_9_31
    } b;
} TempName2Core0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ITCM_ERR_EN                 :3;      ///<BIT [2:0] itcm_err_en
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] rsvd_3_7
        uint32_t D0TCM_ERR_EN                :3;      ///<BIT [10:8] d0tcm_err_en
        uint32_t RSVD_11_15                  :5;      ///<BIT [15:11] rsvd_11_15
        uint32_t D1TCM_ERR_EN                :3;      ///<BIT [18:16] d1tcm_err_en
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] rsvd_19_31
    } b;
} McifCm7TcmEccEnable1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CLKEN                       :1;      ///<BIT [0] CLKEN
        uint32_t FCLKEN                      :1;      ///<BIT [1] FCLKEN
        uint32_t HCLKEN                      :1;      ///<BIT [2] HCLKEN
        uint32_t ETMCLKEN                    :1;      ///<BIT [3] ETMCLKEN
        uint32_t STCLKEN                     :1;      ///<BIT [4] STCLKEN
        uint32_t CPUWAIT                     :1;      ///<BIT [5] CPUWAIT
        uint32_t INITTCMEN                   :2;      ///<BIT [7:6] INITTCMEN
        uint32_t INITRETRYEN                 :2;      ///<BIT [9:8] INITRETRYEN
        uint32_t INITRMWEN                   :2;      ///<BIT [11:10] INITRMWEN
        uint32_t INITAHBPEN                  :1;      ///<BIT [12] INITAHBPEN
        uint32_t NSYSRESET                   :1;      ///<BIT [13] nSYSRESET
        uint32_t NDBGETMRESET                :1;      ///<BIT [14] nDBGETMRESET
        uint32_t SLEEP_EN                    :1;      ///<BIT [15] SLEEP_EN
        uint32_t RAM_CTL                     :16;     ///<BIT [31:16] RAM_CTL
    } b;
} Cortexm7ControlCore0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ICERR                       :22;     ///<BIT [21:0] ICERR
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] rsvd_22_23
        uint32_t ICDET                       :4;      ///<BIT [27:24] ICDET
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} M7IcacheStatusCore0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_2                    :3;      ///<BIT [2:0] rsvd_0_2
        uint32_t D0TCMADDR                   :21;     ///<BIT [23:3] d0tcmaddr
        uint32_t D0TCMMASTER                 :4;      ///<BIT [27:24] d0tcmmaster
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} McifCm7D0tcmEccStatus1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ERRINJ_ITCM                 :8;      ///<BIT [7:0] errinj_itcm
        uint32_t ERRINJ_D0TCM                :7;      ///<BIT [14:8] errinj_d0tcm
        uint32_t RSVD_15                     :1;      ///<BIT [15] rsvd_15
        uint32_t ERRINJ_D1TCM                :7;      ///<BIT [22:16] errinj_d1tcm
        uint32_t RSVD_23_31                  :9;      ///<BIT [31:23] rsvd_23_31
    } b;
} McifCm7ErrorInjection1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ITCM_ERR                    :2;      ///<BIT [1:0] itcm_err
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] rsvd_2_7
        uint32_t D0TCM_ERR                   :2;      ///<BIT [9:8] d0tcm_err
        uint32_t RSVD_10_15                  :6;      ///<BIT [15:10] rsvd_10_15
        uint32_t D1TCM_ERR                   :2;      ///<BIT [17:16] d1tcm_err
        uint32_t RSVD_18_31                  :14;     ///<BIT [31:18] rsvd_18_31
    } b;
} McifCm7TcmErrStatus1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DCERR                       :22;     ///<BIT [21:0] DCERR
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] rsvd_22_23
        uint32_t DCDET                       :4;      ///<BIT [27:24] DCDET
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] rsvd_28_31
    } b;
} M7DcacheStatusCore0_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_6                    :7;      ///<BIT [6:0] rsvd_0_6
        uint32_t INITVTOR                    :25;     ///<BIT [31:7] INITVTOR
    } b;
} Cortexm7VectorOffsetCore0_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFGITCMSZ                   :4;      ///<BIT [3:0] CFGITCMSZ
        uint32_t CFGDTCMSZ                   :4;      ///<BIT [7:4] CFGDTCMSZ
        uint32_t CFGAHBPSZ                   :3;      ///<BIT [10:8] CFGAHBPSZ
        uint32_t CFGBIGEND                   :1;      ///<BIT [11] CFGBIGEND
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t ID0                         :1;      ///<BIT [16] ID0
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} Cortexm7Control1Core0_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DCCMINP                     :8;      ///<BIT [7:0] DCCMINP
        uint32_t DCCMINP2                    :8;      ///<BIT [15:8] DCCMINP2
        uint32_t CTLPPBLOCK                  :4;      ///<BIT [19:16] CTLPPBLOCK
        uint32_t TSCLKCHANGE                 :1;      ///<BIT [20] TSCLKCHANGE
        uint32_t WICENREQ                    :1;      ///<BIT [21] WICENREQ
        uint32_t SLEEPHOLDREQN               :1;      ///<BIT [22] SLEEPHOLDREQn
        uint32_t RSVD_23_31                  :9;      ///<BIT [31:23] rsvd_23_31
    } b;
} Cortexm7Control2Core0_t;

/// @brief 0x54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0_6                    :7;      ///<BIT [6:0] rsvd_0_6
        uint32_t INITVTOR                    :25;     ///<BIT [31:7] INITVTOR
    } b;
} VectorOffsetCore1_t;

/// @brief 0x58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CFGITCMSZ                   :4;      ///<BIT [3:0] CFGITCMSZ
        uint32_t CFGDTCMSZ                   :4;      ///<BIT [7:4] CFGDTCMSZ
        uint32_t CFGAHBPSZ                   :3;      ///<BIT [10:8] CFGAHBPSZ
        uint32_t CFGBIGEND                   :1;      ///<BIT [11] CFGBIGEND
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] rsvd_12_15
        uint32_t ID1                         :1;      ///<BIT [16] ID1
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] rsvd_17_31
    } b;
} M7MemorySizeCfgCore1_t;

/// @brief 0x60
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DCCMINP                     :8;      ///<BIT [7:0] DCCMINP
        uint32_t DCCMINP2                    :8;      ///<BIT [15:8] DCCMINP2
        uint32_t CTLPPBLOCK                  :4;      ///<BIT [19:16] CTLPPBLOCK
        uint32_t TSCLKCHANGE                 :1;      ///<BIT [20] TSCLKCHANGE
        uint32_t WICENREQ                    :1;      ///<BIT [21] WICENREQ
        uint32_t SLEEPHOLDREQN               :1;      ///<BIT [22] SLEEPHOLDREQn
        uint32_t RSVD_23_31                  :9;      ///<BIT [31:23] rsvd_23_31
    } b;
} TempName1Core1_t;

typedef struct
{
    Cortexm7ControlCore0_t cortexm7ControlCore0;                            // 0x0 : i_M7_Control_C0 / CortexM7 Control Core 0.
    Cortexm7VectorOffsetCore0_t cortexm7VectorOffsetCore0;                  // 0x4 : i_M7_VectorOffset_C0 / CortexM7 Vector Offset Core 0.
    Cortexm7Control1Core0_t cortexm7Control1Core0;                          // 0x8 : i_M7_Config1_C0 / CortexM7 Control1 Core 0.
    uint32_t cortexM7Core0SystemTimerCfg;                                   // 0xC : i_M7_CFGSTCALIB_C0 / Cortex M7 Core 0 System Timer Configuration.
    Cortexm7Control2Core0_t cortexm7Control2Core0;                          // 0x10 : i_M7_Config2_C0 / CortexM7 Control2 Core 0.
    uint32_t ecoRevNum0Core0Ecorevnum;                                      // 0x14 : i_M7_ECOREVNUM_0_C0 / ECO REV NUM 0 Core 0.
    EcoRevNum1Core0_t ecoRevNum1Core0;                                      // 0x18 : i_M7_ECOREVNUM_1_C0 / ECO REV NUM 1 Core 0.
    uint8_t rsvd1c[8];                                                      // 0x1C : rsvd_1c / rsvd_1c
    M7IcacheStatusCore0_t m7IcacheStatusCore0;                              // 0x24 : o_M7_ICache_C0 / M7 ICache Status core 0.
    M7DcacheStatusCore0_t m7DcacheStatusCore0;                              // 0x28 : o_M7_DCache_C0 / M7 DCache Status core 0.
    TempName2Core0_t tempName2Core0;                                        // 0x2C : o_M7_Status_C0 / Temp Name 2 core 0.
    McifCm7ExternalEventEnable1_t mcifCm7ExternalEventEnable1;              // 0x30 : i_M7_C0_EVENT / CM7 external event enable.
    McifCm7ErrorInjection1_t mcifCm7ErrorInjection1;                        // 0x34 : i_M7_C0_errinj / CM7 Error Injection.
    McifCm7TcmEccEnable1_t mcifCm7TcmEccEnable1;                            // 0x38 : i_M7_C0_ecc / CM7 TCM ECC Enable
    McifCm7TcmErrStatus1_t mcifCm7TcmErrStatus1;                            // 0x3C : o_M7_C0_sts_tcm_err / CM7 TCM Err Status
    McifCm7ItcmEccStatus1_t mcifCm7ItcmEccStatus1;                          // 0x40 : o_M7_C0_sts_itcm / CM7 ITCM ECC Status
    McifCm7D0tcmEccStatus1_t mcifCm7D0tcmEccStatus1[2];                     // 0x44 : o_M7_C0_sts_d0tcm / CM7 D0TCM ECC Status
    uint8_t rsvd4c[4];                                                      // 0x4C : rsvd_4c / rsvd_4c
    Cortexm7ControlCore0_t cortexm7ControlCore1;                            // 0x50 : i_M7_Control_C1 / CortexM7 Control Core 1.
    VectorOffsetCore1_t vectorOffsetCore1;                                  // 0x54 : i_M7_VectorOffset_C1 / Vector Offset Core 1.
    M7MemorySizeCfgCore1_t m7MemorySizeCfgCore1;                            // 0x58 : i_M7_Config1_C1 / M7 Memory Size Configuration Core 1.
    uint32_t cortexM7Core1SystemTimerCfg;                                   // 0x5C : i_M7_CFGSTCALIB_C1 / Cortex M7 Core 1 System Timer Configuration.
    TempName1Core1_t tempName1Core1;                                        // 0x60 : i_M7_Config2_C1 / Temp Name 1 Core 1.
    uint32_t ecoRevNum0Core1Ecorevnum;                                      // 0x64 : i_M7_ECOREVNUM_0_C1 / ECO REV NUM 0 Core 1.
    EcoRevNum1Core0_t ecoRevNum1Core1;                                      // 0x68 : i_M7_ECOREVNUM_1_C1 / ECO REV NUM 1 Core 1.
    uint8_t rsvd6c[8];                                                      // 0x6C : rsvd_6c / rsvd_6c
    M7IcacheStatusCore0_t m7IcacheStatusCore1;                              // 0x74 : o_M7_ICache_C1 / M7 ICache Status Core 1.
    M7DcacheStatusCore0_t m7DcacheStatusCore1;                              // 0x78 : o_M7_DCache_C1 / M7 DCache Status Core 1.
    TempName2Core0_t tempName2Core1;                                        // 0x7C : o_M7_Status_C1 / Temp Name 2 Core 1.
    McifCm7ExternalEventEnable1_t mcifCm7ExternalEventEnable2;              // 0x80 : i_M7_C1_EVENT / CM7 external event enable.
    McifCm7ErrorInjection1_t mcifCm7ErrorInjection2;                        // 0x84 : i_M7_C1_errinj / CM7 Error Injection.
    McifCm7TcmEccEnable1_t mcifCm7TcmEccEnable2;                            // 0x88 : i_M7_C1_ecc / CM7 TCM ECC Enable
    McifCm7TcmErrStatus1_t mcifCm7TcmErrStatus2;                            // 0x8C : o_M7_C1_sts_tcm_err / CM7 TCM Err Status
    McifCm7ItcmEccStatus1_t mcifCm7ItcmEccStatus2;                          // 0x90 : o_M7_C1_sts_itcm / CM7 ITCM ECC Status
    McifCm7D0tcmEccStatus1_t mcifCm7D0tcmEccStatus2[2];                     // 0x94 : o_M7_C1_sts_d0tcm / CM7 D0TCM ECC Status
} Mcif_t;

COMPILE_ASSERT(offsetof(Mcif_t,cortexm7VectorOffsetCore0)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcif_t,cortexm7Control1Core0)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcif_t,cortexM7Core0SystemTimerCfg)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcif_t,cortexm7Control2Core0)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcif_t,ecoRevNum0Core0Ecorevnum)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcif_t,vectorOffsetCore1)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcif_t,m7MemorySizeCfgCore1)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcif_t,cortexM7Core1SystemTimerCfg)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcif_t,tempName1Core1)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(Mcif_t,ecoRevNum0Core1Ecorevnum)==0x64,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Mcif_t rMcif; ///< 0x14140200
extern volatile Mcif_t rMcifFpp; ///< 0xF4140200
