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
* @file HalNfid.h
*
* <Pure HAL API definition for NFID(NAND FLASH INTERFACE DRIVER) HW control>
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalFctDump.h"
#include "HalClock.h"
#include "RegNfid.h"
#include "HalTimer.h"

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
#define MAX_HW_CHANNEL_NUM        (sizeof(rNfid) / sizeof(Nfid_t))
#define MAX_LJP_NUM                16
#define MAX_COL_ADDR_CNT           8
#define MAX_SUPPORTED_JOBS_PER_CH  128

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief Nfid Dump Type
typedef enum
{
    cNfidDumpReg            = BIT(0),               ///< Nfid Dump Reg
    cNfidDumpBusMonitor     = BIT(1)                ///< Nfid Dump Bus Monitor
} NfidDumpType_t;

///@brief NAND PHY Pad Calibration mode
typedef enum
{
    cNfidPhyZp = 0,                                  ///< Select PMOS to calibration
    cNfidPhyZn,                                      ///< Select NMOS to calibration
    cNfidPhyEnd
} NfidPhyPadCalMode_t;

///@brief Ce Mapping table
typedef enum
{
    cNfidCeMappingTbl0 = 0,                         ///< Ce mapping table index 0
    cNfidCeMappingTbl1,                             ///< Ce mapping table index 1
    cNfidCeMappingTbl2,                             ///< Ce mapping table index 2
    cNfidCeMappingTbl3,                             ///< Ce mapping table index 3
    cNfidCEMappingTblMax
} NfidCeMappingTbl_t;

///@brief Device ID
typedef enum
{
    cNfidDevId0 = 0,                               ///< Device ID 0
    cNfidDevId1,                                   ///< Device ID 1
    cNfidDevId2,                                   ///< Device ID 2
    cNfidDevId3,                                   ///< Device ID 3
    cNfidDevId4,                                   ///< Device ID 4
    cNfidDevId5,                                   ///< Device ID 5
    cNfidDevId6,                                   ///< Device ID 6
    cNfidDevId7,                                   ///< Device ID 7
    cNfidDevId8,                                   ///< Device ID 8
    cNfidDevId9,                                   ///< Device ID 9
    cNfidDevId10,                                  ///< Device ID 10
    cNfidDevId11,                                  ///< Device ID 11
    cNfidDevId12,                                  ///< Device ID 12
    cNfidDevId13,                                  ///< Device ID 13
    cNfidDevId14,                                  ///< Device ID 14
    cNfidDevId15,                                  ///< Device ID 15
    cNfidDefault,                                  ///< Default
    cNfidDevIdMax
} NfidDeviceId_t;

///@brief Exceptional Operation Lookup Table Index
typedef enum
{
    cNfidEceLut0 = 0,                              ///< Exceptional Operation Lookup Table 0
    cNfidEceLut1,                                  ///< Exceptional Operation Lookup Table 1
    cNfidEceLut2,                                  ///< Exceptional Operation Lookup Table 2
    cNfidEceLut3,                                  ///< Exceptional Operation Lookup Table 3
    cNfidEceLut4,                                  ///< Exceptional Operation Lookup Table 4
    cNfidEceLut5,                                  ///< Exceptional Operation Lookup Table 5
    cNfidEceLut6,                                  ///< Exceptional Operation Lookup Table 6
    cNfidEceLut7,                                  ///< Exceptional Operation Lookup Table 7
    cNfidEceLutIdxMax
} NfidEceLutIdx_t;

///@brief CMD Subphy Pull up and Pull down command singal select
typedef enum
{
    cNfidPadCle  = 0,                              ///< CLE PAD
    cNfidPadAle,                                   ///< ALE PAD
    cNfidPadCE04,                                  ///< CE 0 and CE 4
    cNfidPadCE15,                                  ///< CE 1 and CE 5
    cNfidPadCE26,                                  ///< CE 2 and CE 6
    cNfidPadCE37,                                  ///< CE 4 and CE 7
    cNfidPadDqs,                                   ///< DQS PAD
    cNfidPadRe,                                    ///< Re PAD
    cNfidPadMax
} NfidCmdPadSel_t;

///@brief NAND data transfer rate
typedef enum
{
    cNandDataXferRate200MT,                           ///< 200MT/s  -> 100MHz
    cNandDataXferRate266MT,                           ///< 266MT/s  -> 133MHz
    cNandDataXferRate333MT,                           ///< 333MT/s  -> 167MHz
    cNandDataXferRate400MT,                           ///< 400MT/s  -> 200MHz
    cNandDataXferRate533MT,                           ///< 533MT/s  -> 266MHz
    cNandDataXferRate666MT,                           ///< 666MT/s  -> 333MHz
    cNandDataXferRate800MT,                           ///< 800MT/s  -> 400MHz
    cNandDataXferRate1066MT,                          ///< 1066MT/s  -> 533MHz
    cNandDataXferRate1200MT,                          ///< 1200MT/s  -> 600MHz
    cNandDataXferRate1333MT,                          ///< 1333MT/s  -> 666MHz
    cNandDataXferRate1466MT,                          ///< 1466MT/s  -> 733MHz
    cNandDataXferRate1600MT,                          ///< 1600MT/s  -> 800MHz
    cNandDataXferRateEnd
}NandDataXferRate_t;

///@brief Ipr Exception Wait Time select
typedef enum
{
    cNfidIprExcWaitTime0ns  = 0,                         ///< Ipr Exception Wait Time 0 ns
    cNfidIprExcWaitTime100ns,                            ///< Ipr Exception Wait Time 100 ns
    cNfidIprExcWaitTime200ns,                            ///< Ipr Exception Wait Time 200 ns
    cNfidIprExcWaitTime300ns,                            ///< Ipr Exception Wait Time 300 ns
    cNfidIprExcWaitTime400ns,                            ///< Ipr Exception Wait Time 400 ns
    cNfidIprExcWaitTime500ns,                            ///< Ipr Exception Wait Time 500 ns
    cNfidIprExcWaitTime600ns,                            ///< Ipr Exception Wait Time 600 ns
    cNfidIprExcWaitTime700ns,                            ///< Ipr Exception Wait Time 700 ns
    cNfidIprExcWaitTime800ns,                            ///< Ipr Exception Wait Time 800 ns
    cNfidIprExcWaitTime900ns,                            ///< Ipr Exception Wait Time 900 ns
    cNfidIprExcWaitTime1000ns,                           ///< Ipr Exception Wait Time 1000 ns
    cNfidIprExcWaitTime1100ns,                           ///< Ipr Exception Wait Time 1100 ns
    cNfidIprExcWaitTime1200ns,                           ///< Ipr Exception Wait Time 1200 ns
    cNfidIprExcWaitTime1300ns,                           ///< Ipr Exception Wait Time 1300 ns
    cNfidIprExcWaitTime1400ns,                           ///< Ipr Exception Wait Time 1400 ns
    cNfidIprExcWaitTime1500ns,                           ///< Ipr Exception Wait Time 1500 ns
    cNfidIprExcWaitTimeEnd,                              ///< Ipr Exception Wait Time End
}NfidIprExceptionWaitTime_t;

///@brief Ipr Exception Wait Time select
typedef enum
{
    cNfidLjsSearchNextJobsWithSameEeBeforeOrAfterEraseJobs  = 0,                    ///< LJS will schedule next Jobs with matching EE criterion, which came before or after erase jobs
    cNfidLjsSearchNextJobsWithSameEeOnlyBeforeEraseJobs,                            ///< LJS will schedule next Jobs with matching EE criterion, which came only before erase jobs (default)
    cNfidLjsSearchArbOptForEraseRuleEnd,                                            ///< Arbitration options end
}NfidLjsArbOptForEraseRule_t;

///@brief Exceptional Operation Lookup Table
typedef union
{
    uint32_t DW[6];
    struct
    {
        struct
        {
            uint32_t DeacMsPtr                 :16;    ///< Cache Read - Deactivation Micro Sequence Pointer
            uint32_t ActMsPtr                  :16;    ///< Cache Read - Activation Micro Sequence Pointer
        } CR;

        struct
        {
            uint32_t ResMsPtr                  :16;    ///< Program Suspend - Resume
            uint32_t SusMsPtr                  :16;    ///< Program Suspend - Suspend
        } PS;

        struct
        {
            uint32_t ResMsPtr                  :16;    ///< Erase Suspend - Resume
            uint32_t SusMsPtr                  :16;    ///< Erase Suspend - Suspend
        } ES;

        struct
        {
            uint32_t DeacMsPtr                 :16;    ///< Interleave Plane Read - Deactivation Micro Sequence Pointer
            uint32_t ActMsPtr                  :16;    ///< Interleave Plane Read - Activation Micro Sequence Pointer
        } IPR;

        struct
        {
            uint32_t DeacMsPtr                 :16;    ///< Erase Background Read - Deactivation Micro Sequence Pointer
            uint32_t ActMsPtr                  :16;    ///< Erase Background Read - Activation Micro Sequence Pointer
        } EBR;

        struct
        {
            uint32_t ResMsPtr                  :16;    ///< Data-In Suspend - Resume
            uint32_t SusMsPtr                  :16;    ///< Data-In Suspend - Suspend
        }DIS;
    } field;
} NfidEceLut_t;
COMPILE_ASSERT((6 * 4) == sizeof(NfidEceLut_t), "sizeof(NfidEceLut_t) shall be (6*4) bytes!");

///@brief Manual Phase Structure Layout
typedef union
{
    uint32_t dw[2];
    struct
    {
        ///DW0
        uint32_t PTYP                     : 3;        ///<BIT[02:00] Phase Type
        uint32_t Reserved0                : 1;        ///<BIT[03] Reserved
        uint32_t MP_ID                    : 4;        ///<BIT[07:04] Manual Phase ID
        uint32_t PTS0                     : 4;        ///<BIT[11:08] Phase Type Specific 0
        uint32_t Reserved1                :12;        ///<BIT[23:12] Reserved
        uint32_t RAP                      : 3;        ///<BIT[26:24] Row Address Pointer
        uint32_t Reserved2                : 1;        ///<BIT[27] Reserved
        uint32_t RAC                      : 2;        ///<BIT[29:28] Row Address Control
        uint32_t Reserved3                : 1;        ///<BIT[30] Reserved
        uint32_t PRI                      : 1;        ///<BIT[31] Priority

        ///DW1
        struct
        {
            union
            {
                uint16_t Reserved4;                   ///<Reserved

                struct
                {
                    uint16_t JIV          : 8;        ///<BIT[07:00] Job Index Value
                    uint16_t JIC          : 2;        ///<BIT[09:08] Job Index Control
                    uint16_t Reserved5    : 6;        ///<BIT[15:10] Reserved
                }cfg;

                struct
                {
                    uint16_t Reserved6    : 8;        ///<BIT[07:00] Reserved
                    uint16_t PW_PTR       : 6;        ///<BIT[13:08] Phase Wait Time Pointer
                    uint16_t PWA          : 1;        ///<BIT[14] Phase Wait Time Adjustment Enable
                    uint16_t PWC          : 1;        ///<BIT[15] Phase Wait Time Control
                }PhaseWait;
            } pts1;                                    ///<Phase Type Specific 1

            union
            {
                struct
                {
                    uint16_t TPV          : 1;        ///<BIT[00] Task Pointer Valid
                    uint16_t Reserved7    : 2;        ///<BIT[02:01] Reserved
                    uint16_t T_PTR        :13;        ///<BIT[15:03] Task Pointer
                }normal;

                struct
                {
                    uint16_t SFV          : 8;        ///<BIT[07:00] Status Flag Value
                    uint16_t SFC          : 8;        ///<BIT[15:08] Status Flag Control
                }cfg;

                uint16_t Reserved8;                   ///<Reserved
            } pts2;                                    ///<Phase Type Specific 2
        };
    } field;
}NfidManualPhaseCmdFifo_t;
COMPILE_ASSERT((2 * 4) == sizeof(NfidManualPhaseCmdFifo_t), "sizeof(NfidManualPhaseCmdFifo_t) shall be (2*4) bytes!");

///@brief Manual Phase Status Structure Layout
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t SC                       : 4;       ///<BIT[03:00] Status Code
        uint32_t MPID                     : 4;       ///<BIT[07:04] Manual Phase ID
        uint32_t NRST                     :14;       ///<BIT[21:08] NAND Reset
        uint32_t PPL                      : 2;       ///<BIT[23:22] Phase Processor Lock
        uint32_t Reserved                 : 8;       ///<BIT[31:24] Reserved
    } field;
}NfidManualPhaseStatusFifo_t;
COMPILE_ASSERT(sizeof(NfidManualPhaseStatusFifo_t) == 4, "sizeof(NfidManualPhaseStatusFifo_t) shall be 4 bytes!");

///@brief Manual Task Structure Layout
typedef union
{
    uint32_t dw[4];
    struct
    {
        ///DW0
        uint32_t XTYP                     : 2;        ///<BIT[01:00] Transfer Type
        uint32_t Reserved0                : 2;        ///<BIT[03:02] Reserved
        uint32_t MT_ID                    : 4;        ///<BIT[07:04] Manual Task ID
        uint32_t Reserved1                : 4;        ///<BIT[11:08] Reserved
        uint32_t LUN                      : 4;        ///<BIT[15:12] LUN ID
        uint32_t VOL                      : 4;        ///<BIT[19:16] Volume ID
        uint32_t DEV                      : 4;        ///<BIT[23:20] Device ID
        uint32_t XTYP_Spec                : 8;        ///<BIT[31:24] Transfer Type Specific

        ///DW1
        uint32_t Reserved2                : 2;        ///<BIT[01:00] Reserved
        uint32_t CE                       : 1;        ///<BIT[02] Chip Enable
        uint32_t CLE                      : 1;        ///<BIT[03] Command Latch Enable
        uint32_t ALE                      : 1;        ///<BIT[04] Address Latch Enable
        uint32_t WP                       : 1;        ///<BIT[05] Write Protect
        uint32_t WE                       : 2;        ///<BIT[07:06] Write Enable
        uint32_t RE                       : 2;        ///<BIT[09:08] Read Enable
        uint32_t DQS                      : 2;        ///<BIT[11:10] Data Strobe
        uint32_t Reserved3                : 4;        ///<BIT[15:12] Reserved
        uint32_t DR                       : 1;        ///<BIT[16] Data Rate
        uint32_t COT                      : 1;        ///<BIT[17] Controller On-Die Termination Enable
        uint32_t CES                      : 2;        ///<BIT[19:18] CE Mapping Table Select
        uint32_t Reserved4                : 1;        ///<BIT[20] Reserved
        uint32_t PT                       : 1;        ///<BIT[21] Pulse Width Type
        uint32_t Reserved5                : 2;        ///<BIT[23:22] Reserved
        uint32_t PW                       : 6;        ///<BIT[29:24] Pulse Width
        uint32_t Reserved6                : 2;        ///<BIT[31:30] Reserved

        ///DW3-4
        uint32_t DATA[2];                             ///<This field holds the data for this Task when the Transfer Type field of this Task is 0h (i.e. transfer data to NAND)
    } field;
} NfidManualTaskCmdFifo_t;
COMPILE_ASSERT((4 * 4) == sizeof(NfidManualTaskCmdFifo_t), "sizeof(NfidManualTaskCmdFifo_t) shall be (4*4) bytes!");

///@brief Manual Task Status Structure Layout
typedef union
{
    uint32_t DW[3];
    struct
    {
        ///DW0
        uint32_t SC                       : 4;       ///<BIT[03:00] Status Code
        uint32_t MTID                     : 4;       ///<BIT[07:04] Manual Task ID
        uint32_t Reserved0                : 4;       ///<BIT[11:08] NAND Reset
        uint32_t LUN                      : 4;       ///<BIT[15:12] LUN ID
        uint32_t VOL                      : 4;       ///<BIT[19:16] VOL ID
        uint32_t DEV                      : 4;       ///<BIT[23:20] Device ID
        uint32_t XFR                      : 8;       ///<BIT[31:24] Transfer Size

        ///DW1-2
        union
        {
            uint32_t Reserved[2];                    ///< Reserved
            uint32_t DATA[2];                        ///< Status Code = 1h, others reserved
        };
    } field;
} NfidManualTaskStatusFifo_t;
COMPILE_ASSERT((3 * 4) == sizeof(NfidManualTaskStatusFifo_t), "sizeof(NfidManualTaskStatusFifo_t) shall be (3*4) bytes!");

///@brief Manual Task Status Structure Layout
typedef union
{
    uint32_t all;
    struct
    {
        ///DW0
        uint32_t ME                       : 1;       ///<BIT[00] Manual NAND I/O Enable
        uint32_t Reserved0                : 1;       ///<BIT[01] Reserved
        uint32_t CLE                      : 1;       ///<BIT[02] Command Latch Enable
        uint32_t ALE                      : 1;       ///<BIT[03] Address Latch Enable
        uint32_t WP                       : 1;       ///<BIT[04] Write Protect
        uint32_t WE                       : 1;       ///<BIT[05] This bit controls the NAND physical WE pin
        uint32_t Reserved1                : 1;       ///<BIT[06] Reserved
        uint32_t RE                       : 2;       ///<BIT[08:07] This field controls the NAND physical RE and REn pins.
        uint32_t DQS                      : 2;       ///<BIT[10:09] This field controls the NAND physical DQS and DQSn pins
        uint32_t Reserved2                : 1;       ///<BIT[11] Reserved
        uint32_t DOE                      : 1;       ///<BIT[12] Data Output Enable
        uint32_t Reserved3                : 3;       ///<BIT[15:13] Reserved
        uint32_t CE                       : 8;       ///<BIT[23:16] This field specifies the value of physical CE pins after the CE Encoding
        uint32_t Reserved4                : 8;       ///<BIT[31:24] Reserved
    }field;
} NfidManualNandIoCtrl_t;
COMPILE_ASSERT((1 * 4) == sizeof(NfidManualNandIoCtrl_t), "sizeof(NfidManualNandIoCtrl_t) shall be (1*4) bytes!");

///@brief LJP Status Table Entry Structure.
typedef union
{
    uint32_t dw[32];
    struct
    {
        ///DW0
        struct
        {
            uint32_t HW_DCMD_ID           :13;       ///<BIT[12: 0] Hardware Descriptor Command ID.
            uint32_t RSVD0_DW0            :19;       ///<BIT[31:13] Reserved.
        };

        ///DW1
        struct
        {
            uint16_t CUR_PHASE_PTR        :13;       ///< BIT[12: 0] Current Phase Pointer.
            uint16_t RSVD0_DW1            :1;        ///< BIT[13] Reserved.
            uint16_t BUSY                 :1;        ///< BIT[14] Busy.
            uint16_t MM                   :1;        ///< BIT[15] Manual Mode.
            union
            {
                uint8_t all;
                struct
                {
                    uint8_t OFFlag        :1;         ///< BIT[16] Operation Fail Flag
                    uint8_t RSVD1_DW1     :3;         ///< BIT[19:17] Reserved
                    uint8_t LAF           :1;         ///< BIT[20] LUN Abort Flag
                    uint8_t PAF           :1;         ///< BIT[21] Program Abort Flag
                    uint8_t CAF           :1;         ///< BIT[22] Chain Abort Flag
                    uint8_t JAF           :1;         ///< BIT[23] Job Abort Flag
                }statusFlag;
            };
            uint8_t RSVD2_DW1;                        ///< BIT[31:24] Execution State
        };

        ///DW2
        struct
        {
        uint32_t STT_CHECK_HISTORY        :8;         ///< BIT[ 7: 0] Status Check History
        uint32_t RSVD0_DW2                :8;         ///< BIT[15: 8] Reserved.
        uint32_t NSTT                     :8;         ///< BIT[23:16] NAND Status
        uint32_t EEH                      :8;         ///< BIT[31:24] Exceptional Event History
        };

        ///DW3
        struct
        {
            uint32_t SPH                  :6;         ///< BIT[ 5: 0] Status Polling History
            uint32_t RSVD0_DW3            :10;        ///< BIT[15: 6] Reserved.
            uint32_t PSC                  :8;         ///< BIT[23:16] Program Suspended Count
            uint32_t ESC                  :4;         ///< BIT[31:24] Number of Pending Job
        };

        ///DW4
        struct
        {
            uint32_t SU                   :4;         ///< BIT[ 3: 0] Stack Usage
            uint32_t CRAP                 :3;         ///< BIT[ 6: 4] Current Row Address Pointer
            uint32_t RSVD0_DW4            :9;         ///< BIT[15: 7] Reserved.
            uint32_t JIdx                 :8;         ///< BIT[23:16] Job Index
            uint32_t RSVD1_DW4            :9;         ///< BIT[27:24] Reserved.
            uint32_t NPJ                  :4;         ///< BIT[31:28] Number of Pending Job
        };

        ///DW5-6
        uint32_t DW_RSVD[2];                          ///< [63: 0] Reserved.
        ///DW7
        uint32_t LJPSTAT;                             ///< [31: 0] LUN Job Processor States
        ///DW8-13
        uint32_t DW1_RSVD[6];                         ///< [191: 0] Miscellaneous
        ///DW14-15
        uint32_t ADMIN[2];                            ///< [63: 0] NAND Admin Data
        ///DW16-31
        uint32_t MISCELL[6];                          ///< [255: 0] Miscellaneous
    } field;
} NfidLjpStatusTableEntry_t;
COMPILE_ASSERT((32 * 4) == sizeof(NfidLjpStatusTableEntry_t), "sizeof(NfidLjpStatusTableEntry_t) shall be (32 * 4) bytes!");

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief configure the Adjustment Granularities.Since There are 2 Adjustment Granularities (i.e. adjustment time units)
           which are defined in microsecond.One is for Read Type and another is for Non-Read Type.For example, this descriptor
           is a Read Type descriptor and the Adjustment Granularity is configured to 2 microseconds. When Phase Wait Time Adjustment
           Magnitude (PW ADJ) of descriptor is 0h, the Adjustment Value is 2 microseconds. When this field is 2h, the Adjustment Value
           is 6 microseconds.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  rdUnit            adjustment time units for read type, rdUnit value from 0 to 3
                                  'b00 : 1.6 us base (magnitude 4b range: 1~16 cover range:1.6 ~ 25.6 us)
                                  'b01 : 3.2 us base (magnitude 4b range: 1~16 cover range:3.2 ~ 51.2 us)
                                  'b10 : 6.4 us base (magnitude 4b range: 1~16 cover range:6.4 ~ 102.4 us)
                                  'b11 : 12.8 us base (magnitude 4b range: 1~16 cover range:12.8~ 204.8 us)
    @param[in]  nRdUnit           adjustment time units for non read type, nRdUnit value from 0 to 1
                                  'b0 : 51.2 us base (magnitude 4b range: 1~16 cover range:51.8 ~ 819.2 us),
                                  'b1 : 102.4 us base (magnitude 4b range: 1~16 cover range:102.4 ~ 1638.4 us)

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigurePhaseAdjustmentTimeUnits(uint32_t channel,uint32_t rdUnit, uint32_t nRdUnit);

//-----------------------------------------------------------------------------
/**
    @brief Configure Row Address Increment Value for each channel. When Row Address Increment Select (RAIS) field
    is not 0 in the task entry of Micro sequence,the function can further modify (i.e. increase) the targeted
    Row Address before the address is sent to the NAND Interface.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  rail              the starting bit location of the addition in the Row Address.
                                  The valid value of rail is from 0 to 31.
    @param[in]  rair              the number of bits that is involved in the addition and determines
                                  the valid bit length of the selected RAIV.For example, when RAIR is 2,
                                  only the least significant 3-bit of the selected RAIV is valid. This is a 0's based value.
                                  The valid value of rair is from 0 to 31.
    @param[in]  raiv              config the increment value, must be 7 increment values array. The Row
                                  Address Increment Select field not only enables or disables the modification
                                  but also selects the increment value from one of the registers.
                                  The valid value of each raiv is 2-byte.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureRowAddressIncrement(uint32_t channel, uint32_t rail, uint32_t rair, uint16_t const* raiv);

//-----------------------------------------------------------------------------
/**
    @brief Configure the outstanding Jobs into 2 priority classes (i.e. high and low priority classes)
    according to the priority of the Job (refer to the Priority field of the Descriptor). LUN Job
    Scheduler selects the priority class according to the Weighted Round Robin arbitration scheme
    and then selects an outstanding Job within the selected priority class.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  hpWt              high priority classes weight, the valid value of hpWt is from 0 to 7.
    @param[in]  lpWt              low priority classes weight, the valid value of lpWt is from 0 to 7.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureJobsPriorityWeight(uint32_t channel, uint32_t hpWt, uint32_t lpWt);

//-----------------------------------------------------------------------------
/**
    @brief Configure the weight of Read and Program Type Jobs.When there are outstanding Read and Program Type Jobs, the LJS selects
    the Job based on the Weighted Round Robin arbitration scheme. The high priority class still selects the Job in the same order
    as received.The arbitration applies to only the low priority classes.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  enDisable         enable or disable corresponding channel's Weighted Round Robin arbitration scheme
                                  TRUE:enable
                                  FALSE:disable
    @param[in]  rdWt              read type weight, the valid value of rdWt is from 0 to 7.
    @param[in]  pgWt              program type weight, the valid value of pgWt is from 0 to 7.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureReadAndProgramWeight(uint32_t channel, bool enDisable, uint32_t rdWt, uint32_t pgWt);

//-----------------------------------------------------------------------------
/**
    @brief Configure Power Credit wait time to reschedules a retry (i.e. re-submit the request),
    When the Phase Processor can't acquire Power Credit and then rejects the LJP's request and performs the arbitration again.
    If the Phase Process keeps rejecting the LJP's requests and the local timer (which is activated right after the first rejection)
    is larger than or equal to the limitTime, the LJP must send a non-rejectable request to the Phase Processor.Once the non-rejectable
    request has been accepted, the Phase Processor must obtain the specified Power Credit and fulfill the request even if it has to
    wait for the Power Credit to be available.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  waitTime          wait time to re-submit the request, waitTime in us.
    @param[in]  limitTime         time limit to prevent starvation, if reach the limit, the Phase Processor
                                  must accept the non-rejectable request sent by LJP. limitTime in us.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigurePowerCreditWaitTime(uint32_t channel, uint32_t waitTime, uint32_t limitTime);

//-----------------------------------------------------------------------------
/**
    @brief Configure Power Credit wait time to reschedules a retry (i.e. re-submit the request),
    When the Phase Processor can't acquire Power Credit and then rejects the LJP's request and performs the arbitration again.
    If the Phase Process keeps rejecting the LJP's requests and the local timer (which is activated right after the first rejection)
    is larger than or equal to the limitTime, the LJP must send a non-rejectable request to the Phase Processor.Once the non-rejectable
    request has been accepted, the Phase Processor must obtain the specified Power Credit and fulfill the request even if it has to
    wait for the Power Credit to be available.

    @param channel                        channel ID, from 0 to 15.
    @return uint32_t                      wait time
**/
//-----------------------------------------------------------------------------
uint32_t HalNfid_GetConfigurePowerCreditWaitTime(uint32_t channel);

//-----------------------------------------------------------------------------
/**
    @brief Set Clock ratio between NFID Channel Engine clock and NAND PHY clock.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  ratio             clock ratio,the valid value of ratio is from 0 to 1.
                                  0: 1:2
                                  1: 1:4

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetClockRatio(uint32_t channel, uint32_t ratio);

//-----------------------------------------------------------------------------
/**
    @brief Set Single Data Rate Edge select.Transfer 1-byte data on either the positive or negative edge of the pulse.
    When receiving data from the NAND, must specify the sampling pulse edge for DQS and RE to sample the data and the hardware
    can decide to use either DQS or RE signal (refer to the DQS field of this Bus Control) to sample the data.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  reEdge            specify RE signal pulse edge.
                                  1: enable retainment of data byte on positive edge of RE (LGCY)
                                  0: enable retainment of data byte on negative edge of RE (LGCY)
    @param[in]  dqsEdge           specify DQS signal pulse edge.
                                  1: enable retainment of data byte on positive edge of DQS (TGL)
                                  0: enable retainment of data byte on negative edge of DQS (TGL)

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetNfidSdrEdgeSel(uint32_t channel, uint32_t reEdge, uint32_t dqsEdge);

//-----------------------------------------------------------------------------
/**
    @brief Set Burst Limit transfer include transfer size of one transfer round and enable or disable Phase Target Chain
    to chain all the transfer round for per channel. Once the hardware starts the data transfer, it is not able to pause
    the transfer.To support the Exceptional Event that occurs during the data transfer, such as Data-In Suspend Exceptional Event,
    firmware can set the transfer size less than the total transfer size. The transfer size of current transfer round is the
    Burst Length.For example, the total transfer size is 2000 bytes and the Burst Length is 1024 bytes. The hardware first transfers
    1024 bytes and then transfers the remaining 976 bytes. The hardware repeats all the Tasks that are under this Phase are executed
    in each transfer round.However, most of the control fields of this Phase are still executed only once at the first or last transfer
    round.For example, the Row Address Control field is executed before starting the first transfer round and the Phase Jump field is
    executed after last transfer round is completed. The firmware can ask the hardware to chain all the transfer round using Phase Target Chain.
    If the chain is enabled, only the Exceptional Event can break the chain.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  enDisable         Enable or disable the Phase Target Chain.
                                  TRUE:enable
                                  FALSE: disable
    @param[in]  len               Burst limit length in bytes. Recommended to be a mutiple of 4.
                                  In the current implementation, the Burst Length can only be 2KB or 4KB.
                                  The valid value of len is from 0 to (2^12 - 1).

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetBurstLimitTransfer(uint32_t channel, bool enDisable, uint32_t len);

//-----------------------------------------------------------------------------
/**
    @brief Configure the Job Memory Entry Size and the Entry number per Channel ID

    @param[in]  channel           Channel ID, from 0 to 15.
    @param[in]  enDisable         TRUE: Disable using Job Memory as Job Status buffer
                                  FALSE: Enable using Job Memory as Job Status buffer
    @param[in]  entryNum          Number of jobs can be stored in job memory.
                                  - 0h: 16*1 jobs
                                  - 1h: 16*2 jobs
                                  ......
                                  - 7h: 16*8 jobs
    @param[in]  entrySize         Each job memory entry size in DW, this entry size must be larger than or equal to the DSM_NDEV_MAX_MP_NUM register
                                  - Ah: 10 DWs
                                  - Bh: 11 DWs
                                  - Ch: 12 DWs
                                  ......
                                  - 12h: 18 DWs
                                  - Other: Reserved

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureJobMemory(uint32_t channel, uint32_t entryNum, uint32_t entrySize);

//-----------------------------------------------------------------------------
/**
    @brief Configure LUN Bit Mirroring Bitmap access for each channel.When the bit is set, the hardware places the data on
    the NAND data I/O bus (i.e. DQ) in big endian format (bit level).When the bit is cleared, the hardware places the data
    on the NAND data I/O bus (i.e. DQ) in little endian format (bit level).The LUN Bit Mirroring Bitmap is directly mapped
    to NFID register space. A bitmap entry is 2 Dwords. The total number of bitmap entry is 16. Each bitmap entry corresponds
    to a NAND Channel. The entry index is the Channel ID (CH ID).

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  bitmap0To31       LUN Bit mirroring bitmap for mlun_id 0 to 31, 0h: Data xfer within a byte in normal order;
                                                                                1h: Data xfer within a byte in reverse order.
    @param[in]  bitmap32To63      The same as bitmap0To31

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigLunBitMirrorBitmap(uint32_t channel, uint32_t bitmap0To31, uint32_t bitmap32To63);

//-----------------------------------------------------------------------------
/**
    @brief Configure device setting(Number of Host targets in each channel,  Number of NAND target in each Host target,
    Number of LUN in each NAND target )  for each channel during initialization.

    @param[in]  channel           channel ID, from 0 to 15
    @param[in]  devCnt            Number of Host targets in each each channel.
                                  0h: 1 Host target per channel. 1h: 2 Host targets per channel. ... Fh: 16 Host targes per channel.
    @param[in]  volCnt            Number of NAND target in each Host target.
                                  0h: 1 NAND target per Host target. 1h: 2 NAND targets per Host target. ... Fh: 16 NAND targets per Host target.
    @param[in]  lunCnt            Number of LUN in each NAND target.
                                  0h: 1 LUN per NAND target. 1h: 2 LUNs per NAND target. ... Fh: 16 LUNs per NAND target.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureDeviceSetting(uint32_t channel, uint32_t devCnt, uint32_t volCnt, uint32_t lunCnt);

//-----------------------------------------------------------------------------
/**
    @brief Set NFID Phase Time Out Value.\n

    @param[in]  channel            channel ID, from 0 to 15.
    @param[in]  timeOut            Phase time out value, valid from 0 to 63
                                   In case hardware hang on phase due to invalid micro sequence or NAND issue. Unit is ms.

    @return     Error Code
                                   cEcNoError: No error
                                   cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetPhaseTimeOutThr(uint32_t channel, uint32_t timeOut);

//-----------------------------------------------------------------------------
/**
    @brief Set Conditional Wait Phase Dynamic Wait Time Method. There are two method(Incremental and
    Decremental) to adjust.Incremental:the hardware doubles the polling time whenever the Revise Period
    is reached.Decremental:the hardware reduces the polling time by half whenever the Revise Period
    is reached.Only when Phase type is 1h or 2h and Phase Wait Time Control (PWC) is 1h, HW can use the
    related registers which are set value by this function.

    @param[in]  channel            channel ID, from 0 to 15.
    @param[in]  period             Revise Period for the Dynamic Wait Time Method.The period is in terms
                                   of numebr of execution of the Phase.0's based.The valid value of period is from 0 to 15
    @param[in]  minTime            minimum polling time for the Decremental Dynamic Wait Time Method. Unit is 100ns. 0's based.
                                   The valid value of minTime is from 0 to 15
    @param[in]  method             Adjustment Method selection for the Dynamic Wait Time Method.
                                   0 : Decremental
                                   1 : Incremental

    @return     Error Code
                                   cEcNoError: No error
                                   cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetPhaseDynamicWaitTimeMethod(uint32_t channel, uint32_t period, uint32_t minTime, uint32_t method);

//-----------------------------------------------------------------------------
/**
    @brief Set wait time for phase wait time pointer.

    @param[in]  channel            channel ID, from 0 to 15.
    @param[in]  pwtPtr             Phase Wait Time Pointer Field of Phase, the valid value of pwtPtr is from 0 to 63
    @param[in]  waitTime           phase wait time (waitTime x 100ns), the valid value of waitTime is from 0 to (2^20 - 1).

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetPhaseWaitTimePointerWithTime(uint32_t channel, uint32_t pwtPtr, uint32_t waitTime);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable DQS gating

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  enDisable         enable or disable

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableDqsGating(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Set DQS gating Window Edge control

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  isPosEdge         TRUE: Enable QS gating window at RE posedge.
                                  FALSE: Enable QS gating window at RE negedge

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqsGatingWindowEdge(uint32_t channel, bool isPosEdge);

//-----------------------------------------------------------------------------
/**
    @brief Set DQS gating window control

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  value             gating window vaule, from 0 to 127

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqsGatingWindow(uint32_t channel, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Set SDR mode RE to DQS delay control

    @param[in]  channel           channel ID, from 0 to 15
    @param[in]  value             delay value(num NFID clock cycles), from 0 to 7

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetSdrReToDqsDelay(uint32_t channel, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Set RE toggle to NFID advance Data PHY FIFO read pointer delay control.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  value             delay value(num NFID clock cycles), from 0 to 31

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetReToggleDelayToDataFifoRptr(uint32_t channel, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Configure Column Address When the Column Address Mode field of the associated Job
    Memory Entry is 1h (i.e. Random Column Address Mode).the Column Address comes from the
    registers, the firmware need to configure the Column Address Information field with a pointer
    the associated Job Memory Entry.Each channel can support 8 column address.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  index             index from 0 to 7, means each index points to one column address
    @param[in]  colAddr           column address data array for each channel, support 8 column address data
                                  the valid value of ColAddrData is 2-byte

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureColumnAddress(uint32_t channel, uint32_t index, uint16_t colAddr);

//-----------------------------------------------------------------------------
/**
    @brief Set Generic Data Pointer with data. Since the Generic Data Select (GDS) field has
    16 bits and each Generic Data Select is 2 bits and is assigned with a field ID. So each
    Generic Data Select of Descriptor can fill from 0 to 3 and the Generic Data Select pointer
    of Task pointer(from 0 to 7) to data field in the associated register. For example, when
    Generic Data Select pointer is 5,Generic Data Select is 'b1000_0000_0000, and Payload Size
    of Task is 2, so the hardware transfers the data using the data fields from field ID 2 to 3.

    @param[in]  channel           channel ID, from 0 to 15
    @param[in]  gdsPtr            generic data pointer from 0 to 7
    @param[in]  data              generic datas(4-byte) in terms of 4 generic data

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------

Error_t HalNfid_SetGenericDataPointerWithData(uint32_t channel, uint32_t gdsPtr, uint32_t data);

//-----------------------------------------------------------------------------
/**
    @brief Set nfid clock unit through clock frequency. In the current implementation, the Clock
    Unit is defined in terms of 100 picosecond (i.e. 0.1 nanosecond).When the firmware converts
    the clock frequency to the Clock Unit it must be round-down to nearest integer. For example,
    if the clock frequency is 300MHz, the Clock Unit must be programmed to 33 (3.3 nanosecond)
    instead of 34.

    @param[in]  channel            channel ID, from 0 to 15
    @param[in]  freqMhz            clock frequency in Mhz unit, the valid value of freqMhz is from 0 to (2^11 - 1).

    @return     Error Code
                                   cEcNoError: No error
                                   cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetClockUnitByFreq(uint32_t channel, uint32_t freqMhz);

//-----------------------------------------------------------------------------
/**
    @brief Download micro sequence include phase, task and bus control to the operation memory and the bus control memory

    @param[in]  msData           Micro Sequence phase and task source data.
    @param[in]  size             current occupy the operation memory size (byte).

    @return     none
**/
//-----------------------------------------------------------------------------
void HalNfid_DownloadMicroSequence(void* msData, uint32_t size);

//-----------------------------------------------------------------------------
/**
    @brief Cofigure micro sequence memory parity error

    @param[in]  channel            Channel index from 0-15.
    @param[in]  opEnDisable        TRUE: Disable NFID Operation Memory Parity Error
                                   FALSE: Enable NFID Operation Memory Parity Error
    @param[in]  bctEnDisable       TRUE: Disable NFID BCT Memory Parity Error Disable
                                   FALSE: Enable NFID BCT Memory Parity Error Disable

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_CofigureMicroSequenceMemCtrl(uint32_t channel, bool opEnDisable, bool bctEnDisable);

//-----------------------------------------------------------------------------
/**
    @brief The physical CE pins are counted discontinuously, but in the firmware development
    they are counted continuously. Therefore, firmware need to reconfigure the CE remapping.

    @param[in]  channel          Channel index from 0-15.
    @param[in]  table            Ce mapping table
    @param[in]  devId            Table entry for each Ce Mapping Table from 0-16.
    @param[in]  phyCe            remapping vaule of each Table entry for the specify channel.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureCeRemapping(uint32_t channel, NfidCeMappingTbl_t table, NfidDeviceId_t devId, uint32_t phyCe);

//-----------------------------------------------------------------------------
/**
    @brief Set NFID Pull up and down for DQS_C Pad

    @param[in]  channel          Channel index from 0-15.
    @param[in]  upEndisable      TRUE: Enable pull Up for DQS_C Pad.
                                 FALSE: Disable pull up for DQS_C Pad
    @param[in]  downEndisable    TRUE: Enable pull Down for DQS_C Pad.
                                 FALSE: Dsiable pull Down for DQS_C Pad.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqsPadUpAndDown(uint32_t channel, bool upEndisable, bool downEndisable);

//-----------------------------------------------------------------------------
/**
    @brief Different SOC driver strength will influence the signal quality.
    This API is to set the SOC driver strengh for the specified channel

    @param[in]  channel          Channel index from 0-15.
    @param[in]  value            SOC driver strength, BIT[3:0] is valid

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetSocDrvPerCh(uint32_t channel, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Different SOC driver strength will influence the signal quality.
    This API is to get the SOC driver strengh (NFID_C_DRV_SEL only)for the
    specified channel

    @param[in]  channel          Channel index from 0-15.

    @return     NFID_C_DRV_SEL   SOC driver strength, BIT[3:0] is valid
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetSocDrvPerCh(uint32_t channel, uint8_t *data);

//-----------------------------------------------------------------------------
/**
    @brief Set the P/N driver per finger drive strength for the specify channel

    @param[in]  channel          Channel index from 0-15.
    @param[in]  znrVal           ZNR value, BIT[4:0] is valid
    @param[in]  zprVal           ZPR value, BIT[4:0] is valid

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetZnrZprPerCh(uint32_t channel, uint32_t znrVal, uint32_t zprVal);

//-----------------------------------------------------------------------------
/**
    @brief Set ODT Driver Per Finger Drive Strength for the specify channel

    @param[in]  channel          Channel index from 0-15.
    @param[in]  zpnOdtVal        zpnOdtVal, BIT[3:0] is valid

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetZpnOdtPerCh(uint32_t channel, uint32_t zpnOdtVal);

//-----------------------------------------------------------------------------
/**
    @brief The different ODT value will influence the signal quality. This API
    mainly setting the ODT for command, RE and data for sepcify channel.

    @param[in]  channel          Channel index from 0-15.
    @param[in]  cOdtVal          Comamnd odt value, BIT[2:0] is valid
    @param[in]  dOdtVal          Data odt value, BIT[2:0] is valid
    @param[in]  reOdtVal         RE odt value, BIT[2:0] is valid

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetPhyOdtPerCh(uint32_t channel, uint32_t cOdtVal, uint32_t dOdtVal, uint32_t reOdtVal);

//-----------------------------------------------------------------------------
/**
    @brief The different ODT value will influence the signal quality. This API
    gets the dOdtVal for command for sepcified channel.

    @param[in]  channel       Channel index from 0-15.
    @param[in]  pOdt          pointer to Data odt value, BIT[2:0]

    @return     Error Code
                                cEcNoError: No error
                                cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetPhyOdtPerCh(uint32_t channel, uint8_t* pOdt);

//-----------------------------------------------------------------------------
/**

    @brief Reset the NAND DLL for the specify channel

    @param[in]  channel          Channel index from 0-15.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ResetNandDllPerCh(uint32_t channel);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable Power Down Phy for eache Channel or all chanenls.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  enDisable         TRUE: Power Down, FALSE: Normal

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableNandPhyPwrDownCh(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief The NAND PHY requires a correct initalization sequece after power-on-reset(POR)
    before it enters operation mode. During the power-up and POR period, all the
    NAND PHY output driver is disabled. After the POR reset, the firmware must follow
    this sequence to enable and reset the NAND PHY before normal operation starts.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_InitNandPhyPerCh(uint32_t channel);

//-----------------------------------------------------------------------------
/**
    @brief NDPHY asnyc mode enable.
    Set this bit to 1 to start toggle WR_LD0/WR_LD1. Clock must be stable before setting this bit

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            1:Enable, 0:Disable

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableNandPhyAsyncMode(uint32_t channel, uint32_t enable);

//-----------------------------------------------------------------------------
/**
    @brief The NAND PHY Synchronization Reset.
    This signal must be asserted at least once after power-up. This signal should
    be asserted after FCLK and NAND PHY clock are stable, before toggling any output
    on the pads, and after any change to either FCLK or NAND PHY clock

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  value             1:Enable, 0:Disable

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetNandPhySyncResetPerCh(uint32_t channel, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Active high synchronization enable
    This signal must be Glitch-free after FC_SYNC_RST is deasserted, assert this
    signal high for a programmable length of at least three FCLK cycles.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  value             1:Enable, 0:Disable

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetNandPhySyncEnablePerCh(uint32_t channel, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief NAND PHY PAD Output Driver Enable
    Set 1h to turn on all NAND pad output drivers.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            1:Enable, 0:Disable

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableNandPhyOutputDriver(uint32_t channel, uint32_t enable);

//-----------------------------------------------------------------------------
/**
    @brief NFID_NP_WRLD_RST_CFG

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  value             1:Enable, 0:Disable

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_NandPhyWrldRstCfg(uint32_t channel, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Synchronization Reset Phase Select
    The concatenation of {MC_WRST_SEL1, MC_WRST_SEL0} is used to delay the MCK/WCK
    synchronization reset signal. refer to PHY synchronization table: After rising
    edge of FC_SYNC_RST, reset WR_LD0 to 0 and WR_LD1 to 1.
    If DSERMODE=0, set FC_WRST_SEL to 3.
    If DSERMODE=1, set FC_WRST_SEL to 2
    The actual value of this register should be characterized in silicon.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  value

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_NandPhySyncResetPhaseSel(uint32_t channel, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief NDPHY VDAC control

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  vrefPercentage    the percentage of vddq

    @return                       cEcInvalidParameter: the vrefPercentage is out of range
                                  cEcNoError: no error
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigNandPhyVdac(uint32_t channel, uint32_t vrefPercentage);

//-----------------------------------------------------------------------------
/**
    @brief RE Complement (RE_C) Pin Disable.
    Set 0h to enable RE_C. Set 1h to disable RE_C

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  disable           0:enable , 1:disable

    @return                       cEcInvalidParameter: the vrefPercentage is out of range
                                  cEcNoError: no error
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_DisableReComplement(uint32_t channel, uint32_t disable);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable dll bypass for each channel.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  enDisable         TRUE: Apply DLL_DELAY_TEST to all slave DLL.
                                  FALSE: Use delay value from master DLL.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableDllBypassPerCh(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief DLL Test Mode.
    DLL Test Mode 1 = Disable the reference clock to the DLL master. This can save
    power when the DLL master is not needed. 0 = Enable the reference clock to the DLL master.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  enable            TRUE: Apply DLL_DELAY_TEST to all slave DLL.
                                  FALSE: Use delay value from master DLL.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableDllTestModePerCh(uint32_t channel, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Set dll bypass delay for each lun.\n

    @param[in]  channel           channel ID, from 0 to 15
    @param[in]  lun               lun ID, from 0 to 15
    @param[in]  value             delay value,DLL Delay Chain Test for each LUN.
                                  When DLL_BYPASS_EN==1, this field is used to directly control
                                  all slave delay chains. BIT[9:0] is valid.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDllBypassDelayPerLun(uint32_t ch, uint32_t lun, uint32_t value);

//-----------------------------------------------------------------------------
/**
    Set Dll Phase value for each channel.\n

    @param[in]  channel          Channel index from 0-15.
    @param[in]  phsel0           DLL Slave Phase Select 0. Select the phase for slave 0. Slave 0 is used to delay the DQS
                                 falling edge sampling. Intermediate values can be extrapolated. 0x3F = 180 degree 0x1F = 90
                                 degree 0x00 = 0 degree After changing the phase select, wait for at least 34 REFCLK cycles
                                 before updating the slave. BIT[5:0] is valid.
    @param[in]  phsel1           DLL Slave Phase Select 1. Select the phase for slave 1. Slave 1 is used to delay the DQS
                                 rising edge sampling. See DLL_PHSEL0 for more description. BIT[5:0] is valid.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetFlashDllPerCh(uint32_t channel, uint32_t phsel0, uint32_t phsel1);

//-----------------------------------------------------------------------------
/**
    Get Dll Phase value for each channel.\n

    @param[in]  channel          Channel index from 0-15.
    @param[in]  pPhsel0          pointer to DLL Slave Phase Select 0 storage.
    @param[in]  pPhsel1          pointer to DLL Slave Phase Select 1 storage.

    @return     Error Code
                                 cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetFlashDllPerCh(uint32_t channel, uint8_t *pPhsel0, uint8_t *pPhsel1);

//-----------------------------------------------------------------------------
/**
    @brief This function mainly using to calibrate the ZPN ODT value.

    @param[in]  channel                 Channel index from 0-15.
    @param[in/out] pZpnCalVal           The pointer point to the finially calibraited value

    @return     Error Code
                                        cEcNoError: No error
                                        cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ZpnOdtCalibration(uint32_t channel, uint32_t *pZpnCalVal);

//-----------------------------------------------------------------------------
/**
     @brief The purpose of this calibration is to calibration the PAD driver and
    termination PMOS, NMOS mini drivers to external calibration resistors.

    @param[in]  channel                 Channel index from 0-15.
    @param[in]  mode             PMOS or NMOS select
                                 0: Select PMOS to do the calibration
                                 1: Select NMOS to do the calibration
    @param[in]  zpVal            The value of ZPR, BIT[4:0] is valid
    @param[in/out] pCalVal       The finially calibraiton value pointer

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_NandPhyPadCalibration(uint32_t channel, NfidPhyPadCalMode_t mode, uint32_t zpVal, uint32_t *pCalVal);

//-----------------------------------------------------------------------------
/**
    @brief Set DQ/DQS Receiver Settings.

    @param[in] channel                    Channel index from 0-15.
    @param[in] dqRcvSel                   DQ Receiver Type Select. BIT[0] is valid.
                                          0h: enable Differential receiver.
                                          1h: to enable CMOS receiver.
    @param[in] dqsRcvSel                  DQS Receiver Type Select. BIT[0] is valid.
                                          0h: enable Differential receiver.
                                          1h: to enable CMOS receiver.
    @param[in] dqVrefSel                  DQ Reference Voltage Select
    @param[in] dqsVrefSel                 DQS Reference Voltage Select
                                            0h: Single-ended disable. Fully differential. DQS_RCVTYPE must be set to 0h.
                                            1h: Reserved
                                            2h: Single-ended enable.
                                            3h: Reserved

    @return    Error Code
                                          cEcNoError: No error
                                          cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigDqDqsReceiverSetting(uint32_t channel, uint32_t dqRcvSel, uint32_t dqsRcvSel, uint32_t dqVrefSel, uint32_t dqsVrefSel);

//-----------------------------------------------------------------------------
/**
    @brief Configure WE Receiver settings.

    @param[in] channel                    Channel index from 0-15.
    @param[in] rcvSel                     WE Receiver Type Select. BIT[0] is valid.
                                          0h: enable Differential receiver.
                                          1h: to enable CMOS receiver.
    @param[in] vrefSel                    WE Receiver Type Select. BIT[0] is valid.

    @return    Error Code
                                          cEcNoError: No error
                                          cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigWeReceiverSetting(uint32_t channel, uint32_t rcvSel, uint32_t vrefSel);

//-----------------------------------------------------------------------------
/**
    @brief Configure RE Receiver settings.

    @param[in] channel                    Channel index from 0-15.
    @param[in] rcvSel                     RE Receiver Type Select. BIT[0] is valid.
                                          0h: enable Differential receiver.
                                          1h: to enable CMOS receiver.
    @param[in] vrefSel                    RE Receiver Type Select. BIT[0] is valid.

    @return    Error Code
                                          cEcNoError: No error
                                          cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigReReceiverSetting(uint32_t channel, uint16_t rcvSel, uint32_t vrefSel);

//-----------------------------------------------------------------------------
/**
    @brief Configure Command Receiver settings.

    @param[in] channel                    Channel index from 0-15.
    @param[in] rcvSel                     Command (CLE/ALE/CE) Receiver Type Select
                                          0h: enable Differential receiver.
                                          1h: to enable CMOS receiver.
    @param[in] vrefSel                    Command Receiver Type Select. BIT[0] is valid.

    @return    Error Code
                                          cEcNoError: No error
                                          cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigCmdReceiverSetting(uint32_t channel, uint16_t rcvSel, uint32_t vrefSel);

//-----------------------------------------------------------------------------
/**
    @brief The is using for detecting the Bad LUN.

    @param[in]  readTime         Maximum status polling time in read case..
    @param[in]  programTime      Maximum status polling time in program case.
    @param[in]  eraseTime        Maximum status polling time in erase case.
    @param[in]  adminTime        Maximum status polling time in admin case
    @param[in]  suspendTime      Maximum status polling time in suspend case
    @param[in]  phaseTime        Timer is in the Phase Processor

    @return     none
**/
//-----------------------------------------------------------------------------
void HalNfid_SetTimeOutThresholdForBadLunDetect(uint32_t readTime, uint32_t programTime, uint32_t eraseTime,uint32_t adminTime, uint32_t suspendTime, uint32_t phaseTime);

//-----------------------------------------------------------------------------
/**
    @brief This is using for getting LUN Job Processor Status Table through NFID_LJP_STT_* registers.

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpIdx            LUN Job Processor index, from 0 to 15
    @param[in] pSttAddr          LUN Job Processor Status address, when need the detail information, must casts
                                 the pSttAddr to NfidLjpStatusTableEntry_t.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetLunJobProcessorStatus(uint32_t channel, uint32_t ljpIdx, uint32_t* pSttAddr);

//-----------------------------------------------------------------------------
/**
    @brief Check current job memory entry for job entry reservation of manual operation whether it is occupied from Job Memory Entry Occupied Bitmap (EOBM).
    The maximum number of reserved Job Memory Entry is equal to (NFID_JBM_NUM_ETRY - DSM_LAC_NUM_TJE).

    @param[in] channel           Channel index from 0-15.
    @param[in] jobIdx            Job Memory Entry index, from 0 to 127
    @param[in] result            the result of the job entry from EOBM:
                                 1: occupied
                                 0: unoccupied

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_CheckJobMemEntryOccupied(uint32_t channel, uint32_t jobIdx, uint32_t* result);

//-----------------------------------------------------------------------------
/**
    @brief Set current job memory entry for job entry reservation of manual operation to Job Memory Entry Occupied Bitmap (EOBM). when the bit is set,
    it indicates that the corresponding Job Memory Entry is occupied. The maximum number of reserved Job Memory Entry is equal to (NFID_JBM_NUM_ETRY - DSM_LAC_NUM_TJE).

    @param[in] channel           Channel index from 0-15.
    @param[in] jobIdx            Job Memory Entry index, from 0 to 127

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetJobMemEntryOccupiedBitmap(uint32_t channel, uint32_t jobIdx);

//-----------------------------------------------------------------------------
/**
    @brief Clear current job memory entry for job entry reservation of manual operation from Job Memory Entry Occupied Bitmap (EOBM)

    @param[in] channel           Channel index from 0-15.
    @param[in] jobIdx            Job Memory Entry index, from 0 to 127

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ClearJobMemEntryOccupiedBitmap(uint32_t channel, uint32_t jobIdx);

//-----------------------------------------------------------------------------
/**
    @brief Enable or Disable Job Memory Entry Dynamic Reservation for manual operation.Before initiating the reservation, the firmware is
    required to reduce the value of DSM_LAC_NUM_TJE register.The reduce amount depends on the total number of Job Memory Entry that is going
    to be reserved. Since there is only one set of register for the reservation, the firmware shall implement inter-lock mechanism when multiple
    CPUs want to perform the Dynamic Reservation on the same NFID Channel Engine simultaneously.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable reservation
                                 FALSE: NO reservation

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableJobMemEntryDynamicReservation(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Get Job memory entry dynamic reservation status for manual operation, the firmware must poll this function to confirm the completion of the reservation.
    when jobStatus is equal 1, the firmware can obtains the Job Index through HalNfid_GetJobEntryIndex function.

    @param[in] channel           Channel index from 0-15.
    @param[in] jobStatus         job entry status from the register.
                                 0 : reservaton is not completed
                                 1 : reservation is completed

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetJobMemEntryDynamicReservationStatus(uint32_t channel, uint32_t* jobStatus);

//-----------------------------------------------------------------------------
/**
    @brief Get Job memory dynamic reservation entry index for manual operation, this field only valid when jobStatus of HalNfid_GetJobEntryStatus function
    is equal 1h after the reservation is triggerred

    @param[in] channel           Channel index from 0-15.
    @param[in] jobIdx            job memory entry index

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetJobEntryDynamicReservationIndex(uint32_t channel, uint32_t* jobIdx);

//-----------------------------------------------------------------------------
/**
    @brief When Lun job proccessor is idle, whether it need to enter Manual Mode. When LJP enter Manual Mode, it reset the LJP.

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpId             Lun job processor ID from 0-15
    @param[in] enDisable         TRUE: trigger Ljp to Manual Mode.
                                 FALSE: do not enter Manual Mode.

    @return    Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_TriggerLjpToManualMode(uint32_t channel, uint32_t ljpId, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Push manual phase command data to manual phase command fifo that mapped to the NFID register space for manual operation phase level.
    The firmware must ensure there is only one manual phase command. And the entire Manual Phase (2 Dwords) must be written to the
    registers using a burst operation.The firmware can call HalNfid_IsManualPhaseCmdFifoFull function to find out the FIFO status(i.e. full status).
    Every LUN Job Processor has its dedicated MPC and only one fifo.

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpId             Lun job processor ID from 0-15
    @param[in] phaseData         Manual phase entry data

    @return    Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_PushDataToManualPhaseCmdFifo(uint32_t channel, uint32_t ljpId, NfidManualPhaseCmdFifo_t phaseData);

//-----------------------------------------------------------------------------
/**
    @brief Check Manual phase command fifo whether it is full.

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpId             Lun job processor ID from 0-15
    @param[in] pMpcFull          Using for recieve the MPC fifo status.
                                 1: MPC FIFO is full
                                 0: MPC FIFO is not full

    @return    Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_IsManualPhaseCmdFifoFull(uint32_t channel, uint32_t ljpId, uint32_t* pMpcFull);

//-----------------------------------------------------------------------------
/**
    @brief Pop manual phase status entry from Manual Phase Status FIFO. Every LUN Job Processor has its dedicated MPS and only one fifo.

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpId             Lun job processor ID from 0-15
    @param[in] pMpStatus         Manual phase status from the register

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_PopManualPhaseStatusData(uint32_t channel, uint32_t ljpId, NfidManualPhaseStatusFifo_t* pMpStatus);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable manual phase status interrupt

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpId             Lun job processor ID from 0-15
    @param[in] enDisable         TRUE: enable interrupt
                                 FALSE: disable interrupt

    @return    Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableManualPhaseStatusIntr(uint32_t channel, uint32_t ljpId, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Get manual phase status interrupt.The interrupt is set when the MPS FIFO is not empty and is cleared when the MPS FIFO is empty.

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpId             Lun job processor ID from 0-15
    @param[in] pIntr             Manual phase status interrupt from the register
                                 1: MPS fifo is not empty
                                 0: MPS fifo is empty

    @return    Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualPhaseStatusIntr(uint32_t channel, uint32_t ljpId, uint32_t* pIntr);

//-----------------------------------------------------------------------------
/**
    @brief Check Manual phase status fifo whether it is empty.

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpId             Lun job processor ID from 0-15
    @param[in] pMpsEmpty         Using for recieve the MPS fifo status.
                                 1: MPS FIFO is empty
                                 0: MPS FIFO is not empty

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_IsManualPhaseStatusEmpty(uint32_t channel, uint32_t ljpId, uint32_t* pMpsEmpty);

//-----------------------------------------------------------------------------
/**
    @brief Push manual task command data to manual task command fifo(MTC FIFO) that mapped to the NFID register space for manual operation task level.
    As soon as the MTC FIFO is not empty (i.e. contains at least one Manual Task), the Task Manager switches to Manual Mode after it completes the
    on-going Task.If the MTC FIFO is still not empty, the Task Manager remains in the Manual Mode and continues processing the Manual Task(s). Otherwise,
    the Task Manager exits the Manual Mode. It is not recommended to issue the Manual Task while there are pending/on-going FCT Descriptors in the FCT.

    @param[in] channel           Channel index from 0-15.
    @param[in] taskData          Manual task entry data(4DWs)

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_PushDataToManualTaskCmdFifo(uint32_t channel, NfidManualTaskCmdFifo_t taskData);

//-----------------------------------------------------------------------------
/**
    @brief Pop manual task status data from Manual Task Status FIFO.

    @param[in] channel           Channel index from 0-15.
    @param[in] pMtData           Using to recieve Manual task status

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_PopManualTaskStatusData(uint32_t channel, NfidManualTaskStatusFifo_t* pMtData);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable manual task status interrupt

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: enable interrupt
                                 FALSE: disable interrupt

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableManualTaskStatusIntr(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Get manual phase status interrupt.The interrupt is set when the MTS FIFO is not empty and is cleared when the MTS FIFO is empty.

    @param[in] channel           Channel index from 0-15.
    @param[in] pIntr             Manual task status interrupt from the register
                                 1: MTS fifo is not empty
                                 0: MTS fifo is empty

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskStatusIntr(uint32_t channel, uint32_t* pIntr);

//-----------------------------------------------------------------------------
/**
    @brief Get manual task command fifo write pointer

    @param[in] channel           Channel index from 0-15.
    @param[in] pWrPtr            Using to recieve the write pointer

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskCmdWrPtr(uint32_t channel, uint32_t* pWrPtr);

//-----------------------------------------------------------------------------
/**
    @brief Get manual task command fifo read pointer

    @param[in] channel           Channel index from 0-15.
    @param[in] pRdPtr            Using to recieve the read pointer

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskCmdRdPtr(uint32_t channel, uint32_t* pRdPtr);

//-----------------------------------------------------------------------------
/**
    @brief Get manual task status fifo write pointer

    @param[in] channel           Channel index from 0-15.
    @param[in] pWrPtr            Using to recieve the write pointer

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskStatusWrPtr(uint32_t channel, uint32_t* pWrPtr);

//-----------------------------------------------------------------------------
/**
    @brief Get manual task status fifo read pointer

    @param[in] channel           Channel index from 0-15.
    @param[in] pRdPtr            Using to recieve the read pointer

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskStatusRdPtr(uint32_t channel, uint32_t* pRdPtr);

//-----------------------------------------------------------------------------
/**
    @brief Get manual task command fifo valid entry count

    @param[in] channel           Channel index from 0-15.
    @param[in] pVaildCnt         Using to recieve the MTC vaild entry count

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskCmdValidEntryCnt(uint32_t channel, uint32_t* pVaildCnt);

//-----------------------------------------------------------------------------
/**
    @brief Get manual task command fifo avialable entry count

    @param[in] channel           Channel index from 0-15.
    @param[in] pAvailCnt         Using to recieve the MTC avialable entry count

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskCmdAvialEntryCnt(uint32_t channel, uint32_t* pAvailCnt);

//-----------------------------------------------------------------------------
/**
    @brief Get manual task status fifo valid entry count

    @param[in] channel           Channel index from 0-15.
    @param[in] pVaildCnt         Using to recieve the MTS vaild entry count

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskStatusValidEntryCnt(uint32_t channel, uint32_t* pVaildCnt);

//-----------------------------------------------------------------------------
/**
    @brief Get manual task status fifo avialable entry count

    @param[in] channel           Channel index from 0-15.
    @param[in] pAvailCnt         Using to recieve the MTS available entry count

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskStatusAvialEntryCnt(uint32_t channel, uint32_t* pAvailCnt);

//-----------------------------------------------------------------------------
/**
    @brief Configure manual IO through register which are used to control the NAND interface.
    The field of NfidManualNandIOCtrl_t are directly mapping the the NAND interface signal.

    @param[in] channel           Channel index from 0-15.
    @param[in] mioCtrl           NfidManualNandIOCtrl_t data which fields are directly mapping the the NAND interface signal.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigManualIoCtrl(uint32_t channel, NfidManualNandIoCtrl_t mioCtrl);

//-----------------------------------------------------------------------------
/**
    @brief Fill one byte manal IO data to the register. When the ME field of NfidManualNandIOCtrl_t enable, Data
    input to the NAND when DOE field of NfidManualNandIoCtrl_t is 0.

    @param[in] channel           Channel index from 0-15.
    @param[in] data              Manual IO transfer data(1BYTE)

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_FillOneByteManualIoData(uint32_t channel, uint32_t data);

//-----------------------------------------------------------------------------
/**
    @brief Get one byte manual IO data from register. When the ME field of NfidManualNandIoCtrl_t enable, Data output
    from the NAND when DOE field of NfidManualNandIoCtrl_t is 1.

    @param[in] channel           Channel index from 0-15.
    @param[in] jobIndex          job entry index from the register

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetOneByteManualIoData(uint32_t channel, uint32_t* OutputData);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable Phase Processor Lock. When the Phase Processor is locked, it doesn’t accept any request from the LJPs, and
    the LJP stops its internal timer that is used to trigger the Job time-out event. Therefore, the firmware can take its time to handle the error.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: enable phase processor lock
                                 FALSE: disable phase processor lock

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisablePPLock(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Check Phase Processor whether it is in idle.

    @param[in] channel           Channel index from 0-15.
    @param[in] pPpStt            Using to recieve phase processor status
                                 0: idle
                                 1: busy

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_CheckPhaseProcesserStatus(uint32_t channel, uint32_t* pPpStt);

//-----------------------------------------------------------------------------
/**
    @brief Lun Job Processor error handling configuration

    @param[in] channel           Channel index from 0-15.
    @param[in] lae               LUN Abort Enable when error occurs,Only Valid when mme=0
                                 0h: LJP doesn't set internal LUn Abort Flag
                                 1h: LJP sets internal LUN Abort Flag if Job time out occurs
                                 2h: LJP sets internal LUN Abort Flag if Job time out occurs or OP/BCT Memory Parity Error
                                 3h: LJP sets internal LUN Abort Flag if any error occurs
    @param[in] mme               Manual Mode Enable when error occurs
                                 0h: LJP doesn't enter Manual Mode
                                 1h: LJP enters Manual Mode
    @param[in] pae               Program Abort Enable when program failure occurs
                                 0h: LJP doesn't set internal Program Abort Flag
                                 1h: LJP sets internal Program Abort Flag

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_LjpErrorHandlingConfiguration(uint32_t channel, uint32_t lae, uint32_t mme, uint32_t pae);

//-----------------------------------------------------------------------------
/**
    @brief Set Exceptional Operation Lookup Table Entry which contains the physical address of the Exceptional Operations'Micro Sequence
    in the Operation Memory.The table has total 8 entries. Each entry is 6 Dwords and each Dword corresponds to an Exceptional Event.

    @param[in] channel           Channel index from 0-15.
    @param[in] lutIdx            Exceptional Operation Lookup Table Index
    @param[in] eceLut            Exceptional Operation Lookup Table entry, each field of NfidEceLut_t is the physical address
                                 of the Exceptional Operations'Micro Sequence

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetEceLookupTable(uint32_t channel, NfidEceLutIdx_t lutIdx, NfidEceLut_t eceLut);

//-----------------------------------------------------------------------------
/**
    @brief Configure Suspend Exception switching. when enabled, the LJP can move from current exceptional state to another exceptional state.

    @param[in] channel           Channel index from 0-15.
    @param[in] switchBitmap      Only bit[6:0] is valid, when the bit is set, the current exceptional state to another exceptional state
                                 is enabled.
                                 BIT[0]: Enables entering nested exception from Program Suspend to IPR.
                                 BIT[1]: Enables entering nested exception from Program Suspend to Cache Read.
                                 BIT[2]: Enables entering nested exception from Erase Suspend to IPR.
                                 BIT[3]: Enables entering nested exception from Erase Suspend to Program Suspend.
                                 BIT[4]: Enables entering nested exception from Erase Suspend to Cache Read.
                                 BIT[5]: Enables entering nested exception from Data-in Suspend to CR.
                                 BIT[6]: Enables entering nested exception from Data-in Suspend to IPR.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigSuspendExceptionSwitching(uint32_t channel, uint32_t switchBitmap);

//-----------------------------------------------------------------------------
/**
    @brief Configure the Suspend Exceptional Event Immune Bit of the suspended Job, include program suspend and erase suspend state.
    when acculumation timer limit reached, the firmware must control the hardware behavior right before the Resume Exceptional
    Operation is executed.The LJP can set the Suspend Exceptional Event Immune Bit of the suspended Job. It basically disables
    the Suspend Exceptional Event from happening again after the suspended Job is resumed. Otherwise, the LJP resets the Suspend
    Time Limit Timer. It basically allows the suspended Job to be suspended again with another Accumulation Time Limit value after
    the Job is resumed.

    @param[in] channel           Channel index from 0-15.
    @param[in] psImmBit          Set Program Suspend Immune bit when acculumation timer limit reached.
    @param[in] esImmBit          Set Erase Suspend Immune bit when acculumation timer limit reached.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigSuspendedJobImmuneBit(uint32_t channel, uint32_t psImmBit, uint32_t esImmBit);

//-----------------------------------------------------------------------------
/**
    @brief Set the number of time that the current Job enter suspend state, include program suspend and erase suspend state.
    The number of time that the current Job has been suspended hasn’t exceeded the times

    @param[in] channel           Channel index from 0-15.
    @param[in] psTimes           The number of program minnimum times that the job enter suspend state
    @param[in] esTimes           The number of erase minnimum times that the job enter suspend state

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetJobEnterSuspendStateTimes(uint32_t channel, uint32_t psTimes, uint32_t esTimes);

//-----------------------------------------------------------------------------
/**
    @brief Configure NFID Suspend Exceptional State Phase Wait Time Adjustment include program suspend and erase suspend state.
    When exit Suspend state,the LJP adjusts the Phase Wait Time timer of suspended Job by subtracting a adjustment value from
    the current Phase Wait Time timer.The adjustment of the Phase Wait Time is mainly used to cover the suspend and resume
    command latency (i.e. time that is spent during Exception Operations).

    @param[in] channel           Channel index from 0-15.
    @param[in] psWaitTime        Phase Wait Time adjustment for Program Suspend. If 0, ignore the adjustment.
    @param[in] esWaitTime        Phase Wait Time adjustment for Erase Suspend. If 0, ignore the adjustment.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigSuspendPhaseWaitTimeAdjustment(uint32_t channel, uint32_t psWaitTime, uint32_t esWaitTime);

//-----------------------------------------------------------------------------
/**
    @brief Set NFID Suspend Exceptional State Accumulation Time include program suspend and erase suspend state.The LUN Job Processor (LJP)
    used Accumulation Time Limit to prevent starvation or hanging issue for the Suspend Exceptional Event.When the Suspend Time Limit Timer
    goes over the Time Limit, the LJP is forced to exit the Suspend Exceptional State by executing the Resume Exceptional Operation after
    it finishes the on-going Job executed during the Suspend Exceptional State.

    @param[in] channel           Channel index from 0-15.
    @param[in] psAccTime         Program suspend accumulation time limit.Setting of 0 means no time limit.
    @param[in] esAccTime         Erase suspend accumulation time limit. Setting of 0 means no time limit

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetSuspendAccumulationTime(uint32_t channel, uint32_t psAccTime, uint32_t esAccTime);

//-----------------------------------------------------------------------------
/**
    @brief Set NFID Suspend Exceptional State Desired duration Time include program suspend and erase suspend state. When set non-zero,the LJP
    must stay in the Suspend Exceptional State before timer is expired regardless whether the Suspend Exceptional Event has been detected or not.
    When the timer is expired, the LJP is forced to exit the Suspend Exceptional State even if the Suspend Exceptional Event has been detected.
    The LJP doesn’t modify the Suspend Exceptional Event Immune Bit (i.e. set to 1h) of the suspended Job. when set zero, diable the feature.

    @param[in] channel           Channel index from 0-15.
    @param[in] psDurTime         Program Suspend Desired state duration time.Setting of 0 means LJP will exit suspend exceptional state
                                 if next job doesn't meet the criteria once current job is finished
    @param[in] esDurTime         Erase Suspend Desired state duration time. Setting of 0 means LJP will exit suspend exceptional state
                                 if next job doesn't meet the criteria once current job is finished.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetSuspendDesiredDurationTime(uint32_t channel, uint32_t psDurTime, uint32_t esDurTime);

//-----------------------------------------------------------------------------
/**
    @brief Set NFID Exceptional State Time Limit include Cache read, IPR and Data-in Suspend.When the internal timer goes over the Time Limit,
    the LJP sets the Exceptional Event Immune Bit of the Job that is currently being executed to disable further Exceptional Event checking
    for the Job.This enforces the LJP to exit the Exceptional State after it finishes the on-going Job executed during the Exceptional State.

    @param[in] channel           Channel index from 0-15.
    @param[in] crTime            Time limit for Cache Read exceptional event.Setting of 0 means no time limit.
    @param[in] iprTime           Time limit for IPR exceptional event.Setting of 0 means no time limit.
    @param[in] dsusTime          Time limit for Data-in Suspend exceptional event.Setting of 0 means no time limit.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetExceptionTimeLimt(uint32_t channel, uint32_t crTime, uint32_t iprTime, uint32_t dsusTime);

//-----------------------------------------------------------------------------
/**
    @brief Set NFID Suspend Exceptional State Min Wait Time include program suspend and erase suspend state.After a Job is resumed
    from suspend, some NAND Venders require a minimum duration time before this Job can be suspended again.

    @param[in] channel           Channel index from 0-15.
    @param[in] minPsTime         Minimum Wait Time after Program Resume before the next suspend.
    @param[in] minEsTime         Minimum Wait Time after Erase Resume before the next suspend.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetSuspendMinWaitTime(uint32_t channel, uint32_t minPsTime, uint32_t minEsTime);

//-----------------------------------------------------------------------------
/**
    @brief For 1333B0 only, FCT will have the option to select one of the two values(NFID_ECE_OP_MWT_PSUS and NFID_ECE_OP_MWT_PSUS_1) for the parameter tRSPSPD based on program suspend threshold.
    This API is used to another tRSPSPD value and  program suspend threshold for program suspend state on B0.
    FCT will Select NFID_ECE_OP_MWT_PSUS[13:0] which is set in API HalNfid_SetSuspendMinWaitTime when (suspend count < NFID_ECE_OP_MWT_SEL_PSUS_THR[5:0])
    FCT will Select NFID_ECE_OP_MWT_PSUS_1[13:0] which is set in current API when (suspend count >= NFID_ECE_OP_MWT_SEL_PSUS_THR[5:0])

    @param[in] channel           Channel index from 0-15.
    @param[in] psCntThr          Program suspend threshold.Bits[6:0]
    @param[in] minPsTime1        Minimum Wait Time 1 after Program Resume before the next suspend.Bits[14:0],Unit is 100ns.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
                                 cEcUnsupported: Unsupported
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetProgSuspendMinWaitTime1(uint32_t channel, uint32_t psCntThr, uint32_t minPsTime1);

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Set NFID Inquiry limit and Inquiry interval time for a High Priority Program Job or
    a Program Job that is requested out-of-order as part of Erase Suspend for B0

    @param[in] channel           Channel index from 0-15.
    @param[in] inqLimit          Inquiry limit from 0 -511.
    @param[in] inqIntvalTime     Inquiry interval value from 0 -511.(Unit is NFID_CLK_PERIOD)

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
                                 cEcUnsupported: This API is Unsupported
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetInquiryLimitAndIntervalTime(uint32_t channel,uint32_t inqLimit, uint32_t inqIntvalTime);

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Enable or disable LJS Inquiry BDS slot for Second CW when Xfer count >=2 AU on B0 (only applicable when Xfer count are more than 1,
    for 1 CW case it is always set to 0 internally)

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: enable LJS Inquiry BDS slot for Second CW
                                 FALSE: disable LJS Inquiry BDS slot for Second CW

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
                                 cEcUnsupported: This API is Unsupported
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableLjsInquiryBdsSlotForSecondCw(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Set the max numebr of IPR jobs that can be execute at the same time for the IPR Exceptional Event

    @param[in] channel           Channel index from 0-15.
    @param[in] jobNum            The max numebr of IPR jobs

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetIprExceptionJobNumber(uint32_t channel, uint32_t jobNum);

//-----------------------------------------------------------------------------
/**
    @brief Enabel or disable IPR Exceptional Operations. Currently all the NAND Venders don’t require any operation for
    entering and exiting the IPR Exceptional State. The Exceptional Operations are mainly designed to handle the future
    NAND which may require those operations.

    @param[in] channel           Channel index from 0-15.
    @param[in] aeopEndisable     TRUE: Enable IPR Activation Operation.
                                 FALSE: Disable IPR Activation Operation.
    @param[in] deopEndisable     TRUE: Enable IPR Deactivation Operation.
                                 FALSE: Disable IPR Deactivation Operation.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableIprExceptionOp(uint32_t channel, bool aeopEndisable, bool deopEndisable);

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Enable or disable IPR jobs priority (default 0)

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable IPR jobs priority
                                 FALSE: Disable IPR jobs priority

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
                                 cEcUnsupported: This API is Unsupported
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableIprJobPriority(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Set the time to wait for a new IPR after one is finished for the IPR Exceptional Event in units of 100ns

    @param[in] channel           Channel index from 0-15.
    @param[in] waitTime          wait Time(units of 100ns)

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
                                 cEcUnsupported: This API is Unsupported
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetIprExceptionWaitTime(uint32_t channel, NfidIprExceptionWaitTime_t waitTime);

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Select Arbitration option Erase rule under exception event

    @param[in] channel           Channel index from 0-15.
    @param[in] arbiOption        Arbitration Option
                                  cNfidLjsSearchNextJobsWithSameEeBeforeOrAfterEraseJobs:LJS will schedule next Jobs with matching EE criterion, which came before or after erase jobs
                                  cNfidLjsSearchNextJobsWithSameEeOnlyBeforeEraseJobs:LJS will schedule next Jobs with matching EE criterion, which came only before erase jobs (default)

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
                                 cEcUnsupported: This API is Unsupported
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetLjsArbOptForEraseRuleUnderExceEvent(uint32_t channel, NfidLjsArbOptForEraseRule_t arbiOption);

//-----------------------------------------------------------------------------
/**
    @brief Enabel or disable Erase Background Read Interleave ID checking. When set, it ensure the current Job and the next scheduled Job
    Interleave ID(s) shall not overlap.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable EBR Interleave ID Check
                                 FALSE: Disable EBR Interleave ID Check

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableEbrInterIdChecking(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Enabel or disable Data-In Suspend Interleave ID checking.When set, it ensure the current Job and the next scheduled Job
    Interleave ID(s) shall not overlap.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable Data In Suspend Interleave ID Check
                                 FALSE: Disable Data In Suspend Interleave ID Check

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableDiSusInterIdChecking(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Set the Assertion Operations Micro Senquence Pointers when initialization

    @param[in] channel           Channel index from 0-15.
    @param[in] volPtr            Volume select micro sequence pointer
    @param[in] devPtr            Dev Reset micro sequence pointer
    @param[in] lunPtr            Lun Reset  micro sequence pointer

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetAssertOpMsPtr(uint32_t channel, uint32_t volPtr, uint32_t devPtr, uint32_t lunPtr);

//-----------------------------------------------------------------------------
/**
    @brief The NFID abort request has 2 types, weak and strong abort, if the ECU/
    NFID is reporting error, the strong request is used, otherwise, weak abort is
    used. This API is using to configure the weak abort configuration.

    @param[in] channel                  Channel index from 0-15.
    @param[in] enAbmProgramWeakJob      Enable or Disable abort bitmap support program weak abort
                                        TRUE: Weak LUN abort for program jobs only after current job is finished.
                                        FALSE: Weak LUN abort for program jobs even though current job is executed.
    @param[in] enSelWeakJob             Enable or Disable selective weak abort
                                        TRUE: Selective weak abort only after current job is finished.
                                        FALSE: Selective weak abort only even though current job is executed.
    @return     None
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_WeakJobAbortConfiguration(uint32_t channel, bool enAbmProgramWeakJob, bool enSelWeakJob);

//-----------------------------------------------------------------------------
/**
    @brief Configure Volume-LUN Select assertion operation, include Setting the type of ID (i.e. Volume ID or LUN ID) that should be monitored and checked,
    and Enable or disable Volume-LUN select assertion detection.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable Volume-LUN Select Assertion Detection
                                 FALSE: Disable Volume-LUN Select Assertion Detection
    @param[in] vlsId             The type of ID (i.e. Volume ID or LUN ID) that should be monitored and checked
                                 1: Volume
                                 0: LUN

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigVolLunSelAssertOp(uint32_t channel, bool enDisable, uint32_t vlsId);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable LUN Reset Assertion Event. Since not all the NAND supports the LUN Reset, the firmware must enable or
    disable this Assertion Event. If the LUN Reset is available, the LUN Job Processor always choose the LUN Reset over the Device
    Reset unless the Device Reset is necessary. Otherwise, the LUN Job Processor always chooses Device Reset.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable the Lun Reset Assertion Event
                                 FALSE: Disable the Lun Reset Assertion Event

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableLunResetAssertEvent(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Configure Bus Anormaly Event, include enable or disable Transfer Pausing Anomaly Operations and Set the Anomaly Operations
    (i.e. the physical location of the Bus Control Sequence in the Bus Control Table) pointers. Each operation can’t consume more
    than 64 bytes of Bus Control Table that is call Anomaly Operation Region.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable the Transfer Pausing Anomaly Operations
                                 FALSE: Disable the Transfer Pausing Anomaly Operations
    @param[in] outPausePtr       Program+pause pointer, from 1 to 16 entry
    @param[in] outResPtr         Program+pause pointer, from 1 to 16 entry
    @param[in] inPausePtr        Read+pause pointer, from 1 to 16 entry
    @param[in] inResPtr          Read+pause pointer, from 1 to 16 entry

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigBusAnormalyEvent(uint32_t channel, bool enDisable, uint32_t outPausePtr, uint32_t outResPtr, uint32_t inPausePtr, uint32_t inResPtr);

//-----------------------------------------------------------------------------
/**
    @brief Set the transfer to paused at a specific transfer granularity, regardless of the transfer direction.
    For example, the pausing can only occur for every 16 bytes transfer. when FW set the granularity, the hardware
    can avoid NAND violation by accumulating enough data before it initiates the data transfer to the destination.

    @param[in] channel           Channel index from 0-15.
    @param[in] bufSize           0: task manager 1 DW in rd/wr fifo buffer in event of pausing during program or read
                                 1: task manager 2 DW in rd/wr fifo buffer in event of pausing during program or read
                                 2: task manager 4 DW in rd/wr fifo buffer in event of pausing during program or read
                                 3: task manager 8 DW in rd/wr fifo buffer in event of pausing during program or read
                                 4: task manager 16 DW in rd/wr fifo buffer in event of pausing during program or read
                                 5: task manager 32 DW in rd/wr fifo buffer in event of pausing during program or read

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetAnormalyTransferPausingSize(uint32_t channel, uint32_t bufSize);

//-----------------------------------------------------------------------------
/**
    @brief configure the warmup cycle before the data transfer. The warmup cycle is the dummy RE toggles (read direction)
    or DQS toggles (program direction) that should be inserted before the actual data is transferred.

    @param[in] channel           Channel index from 0-15.
    @param[in] rdCycle           Read Warm up cycle number, 0h: 0 warmup cycle; 1h: 1 warmup cycles; 2h: 2 warmup cycles;
                                 3h: 4 warmup cycles; 4h: 8 warmup cycles; 5h: 16 warmup cycles; 6h: 32 warmup cycles; 7h: 64 warmup cycles
    @param[in] wrCycle           Write Warm up cycle number, 0h: 0 warmup cycle; 1h: 1 warmup cycles; 2h: 2 warmup cycles;
                                 3h: 4 warmup cycles; 4h: 8 warmup cycles; 5h: 16 warmup cycles; 6h: 32 warmup cycles; 7h: 64 warmup cycles
    @param[in] enDisable         Enable/Disable warm up cycle DQS(only for B0)
                                 TRUE: enable warm up cycle DQS
                                 FALSE: disable warm up cycle DQS
    @param[in] enDisableInSdr    Enable/Disable warm up cycle in SDR mode(only for B0)
                                 TRUE: enable warm up cycle in SDR mode
                                 FALSE: disable warm up cycle in SDR mode

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigWarmupCycle(uint32_t channel, uint32_t rdCycle, uint32_t wrCycle, bool enDisable, bool enDisableInSdr);

//-----------------------------------------------------------------------------
/**
    @brief NFID Device Chain Configuration, If the CE Reduction is adopted, the firmware can choose Target level (i.e. NAND Host Target
    or NAND Target). Otherwise, the chain is always applied on NAND Target level.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: NAND Host Target level
                                 FALSE:  NAND Target level

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigDeviceChain(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Used to enable or disable the static clock gating for the whole channel.
    Set this bit to 1 to enable Static Clk Gating.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            TRUE:Enable static clock gating for the whole channel
                                  FALSE:Disable static clock gating for the whole channel

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableStaticClkGating(uint32_t channel, uint32_t enable);

//-----------------------------------------------------------------------------
/**
    @brief Used to enable or disable the dynamic clock gating for the whole channel.
    Set this bit to 1 to enable dynamic Clk Gating.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            TRUE:Enable dynamic clock gating for the whole channel
                                  FALSE:Disable dynamic clock gating for the whole channel

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableDynamicClkGating(uint32_t channel, uint32_t enable);

//-----------------------------------------------------------------------------
/**
    @brief Used to NFID soft Reset to reset the whole NFID for a channel.

    @param[in]  channel           channel ID: 0 - 15
                enable            TRUE: Do reset
                                  FALSE: Clear the reset bit

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SoftReset(uint32_t channel, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Used to Force Vol/LUn table inside Phase Processor to Reset.

    @param[in]  channel           channel ID: 0 - 15

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ForceResetLunTableInPhaseProcessor(uint32_t channel);

//-----------------------------------------------------------------------------
/**
    @brief Set Time interval between the BDS allocate Request originating inside Data Manger if
    the first allocate request is not successful. Data manger send BDS Allocate interval when there
    is pending allocate request. Unit is NFID_CLK_PERIOD.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  value             time interval

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDtmAllocateTimeInterval(uint32_t channel, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Time interval between the BDS Inquiry Request originating inside Lun Job Scheduler if
    the first inquiry request is not successful,LUN Job Scheduler send BDS Inquiry interval when
    inquiry didn't suceed. Unit is NFID_CLK_PERIOD.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  value             time interval

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetLjsInquiryTimeInterval(uint32_t channel, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Used to enable or disable Phase target chain automatically once LJP enters Cache Read Exceptional state.
    Scenario is when NAND doesn't allow LUN Interleaving, once it enters Cache Read or DIS exceptional state.
    Used for some NAND vendor (Kioxa) which don't support LUN interleaving once CR is started.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            TRUE:Enable Cache Read Interleave
                                  FALSE:Disable Cache Read Interleave

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableCacheReadInterleave(uint32_t channel, uint32_t enable);

//-----------------------------------------------------------------------------
/**
    @brief Used to enable or disable Enable Phase target chain automatically once LJP enters Data-in Suspend Exceptional state.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            TRUE:Enable Data-in Suspend Interleave
                                  FALSE:Disable Data-in Suspend Interleave

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableDataInSuspendInterleave(uint32_t channel, uint32_t enable);

//-----------------------------------------------------------------------------
/**
    @brief Used to enable or disable Job Memory Error Inject.
    Force memory error for the next read. Once error occurs, self-clear

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            TRUE:Enable Job Memory Error Inject
                                  FALSE:Disable Job Memory Error Inject.

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableJobMemErrInject(uint32_t channel, uint32_t enable);

//-----------------------------------------------------------------------------
/**
    @brief Used to enable or disable Operation Memory Error Inject.
    Force memory error for the next read. Once error occurs, self-clear

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            TRUE:Enable Operation Memory Error Inject
                                  FALSE:Disable Operation Memory Error Inject

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableOperationMemErrInject(uint32_t channel, uint32_t enable);

//-----------------------------------------------------------------------------
/**
    @brief Used to enable or disable BCT Memory Error Inject.
    Force memory error for the next read. Once error occurs, self-clear

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            TRUE:Enable BCT Memory Error Inject
                                  FALSE:Disable BCT Memory Error Inject

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableBctMemErrInject(uint32_t channel, uint32_t enable);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the NFID inforamtion.

    @param[in] printf           stand for that the 'printf' function will be input as an input parameter
    @param[in] dumpFlag         the value stands for:
                                (0): Dump REG info
                                (1): Dump Bus monitor info
                                (2): Dump REG and monitor info
    @return None.
**/
//-----------------------------------------------------------------------------
void HalNfid_DumpInfo(FctPrintf_t printf,uint32_t dumpFlag);

//-----------------------------------------------------------------------------
/**
    @brief Set Common Per-Finger Drive Strength

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  value             Drive Strength

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetPerFingerDriveStrength(uint32_t channel, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable Internal VREF.There is only one VREF bus. If VREF_INT_EN = 1;
    PFVREFWHOA1 will generate 1/2*VDDQ to the VREFD. Please do not apply voltage to PAD's
    node because it might cause conflict with the internal VREF If VREF_INT_EN = 0; VREFD
    will get the VREF level from PAD.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable the Internal VREF
                                 FALSE: Disable the Internal VREF

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableInternalVref(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Asynchronous/SDR Device RE Delay Chain Control. This field controls the RE
    delay chain at 25 ps (typical) per step

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  delayValue        Delay Value

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDeviceReDelayChain(uint32_t channel, uint32_t delayValue);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable DLL Auto Update,When this bit is enabled, the delay information from
    the master DLL will be updated to the slave delay automatically using QSP. The setting of
    UPDATE_EN signal will be ignored when this signal is set.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable the DLL Auto Update
                                 FALSE: Disable the DLL Auto Update

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableDllAutoUpdate(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Configure the DLL Gain Control

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  value             Gain Control value
                                  - 0: 300 - 600 MHz
                                  - 1: 100 - 300 MHz
                                  - 2: < 100MHz

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureDllGainCtrl(uint32_t channel, NandPhyClockFreq_t freqMhz);

//-----------------------------------------------------------------------------
/**
    @brief Get DLL Lock Status.This signal is clocked by an internally-divided clock.
    Synchronize this signal first before using it functionally. If DLL_AUTO_UPDATE_EN=1(enable in API HalNfid_EnDisableDllAutoUpdate),
    the rising edge of DLL_LOCK will update the slave DLL. No initial dummy read or manual update
    is needed

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  pLockStatus       DLL Lock Status
                                  1:DLL is currently locked
                                  0:DLL is not yet locked.

    @return     Error_t           cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetDllLockStatus(uint32_t channel, uint32_t* pLockStatus);

//-----------------------------------------------------------------------------
/**
    @brief Get DLL Master Delay Output,Delay information from the master DLL

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  pDelayOutputData  DLL Master Delay Output

    @return     Error_t           cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetDllMasterDelayOutput(uint32_t channel, uint32_t* pDelayOutputData);

//-----------------------------------------------------------------------------
/**
    @brief set DQx pin write delay.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  dqSel             select DQ(from 0 to 7)
    @param[in]  delayValue        DQ delay(Delay per step is 12ps)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqWrDelay(uint32_t channel, uint32_t dqSel, uint32_t delayValue);

//-----------------------------------------------------------------------------
/**
    @brief Set DQS pin write delay.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  delayValue        DQS delay value(Delay per step is 12ps)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqsWrDelay(uint32_t channel, uint32_t delayValue);

//-----------------------------------------------------------------------------
/**
    @brief Set DQx pin read delay.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  dqSel             select DQ(from 0 to 7)
    @param[in]  delayValue        DQ delay(Delay per step is 12ps)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqRdDelay(uint32_t channel, uint32_t dqSel, uint32_t delayValue);

//-----------------------------------------------------------------------------
/**
    @brief Set DQS pin read delay.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  delayValue        DQS delay value(Delay per step is 12ps)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqsRdDelay(uint32_t channel, uint32_t delayValue);

//-----------------------------------------------------------------------------
/**
    @brief Set data odt delay.The actual ODT value is set using NFID_D_ODT_SEL(set in api HalNfid_SetPhyOdtPerCh).
    The data PHY pull-up and pull-down are disabled one cycle earlier than ODT
    Enable when NFID_DIS_PUPD_ODT1 is set(set in api HalNfid_SetDqDqsPadUpDown).

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  delayValue        data odt delay value(Delay per step is 12ps)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDataOdtDelay(uint32_t channel, uint32_t delayValue);

//-----------------------------------------------------------------------------
/**
    @brief enable or disable the DQ/DQS/DQS_C pull-up or pull-down during a program data cycle

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Maintain the DQ, DQS, and DQS_C pull-up or pull-down enabled
                                 FALSE: Dynamically disable the DQ, DQS, and DQS_C pull-up or pull-down

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqDqsPadUpDown(uint32_t channel, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Set and Get the Receiver Gain

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  padType           0: set/get the data Receiver Gain
                                  1: set/get the command Receiver Gain
                                  2: RE Receiver Gain
    @param[in]  isSet             TRUE: set the Receiver Gain
                                  FALSE: get the Receiver Gain
    @param[in]  *pNPairGainValue  the Gain value for the N Pair to be set or get.
    @param[in]  *pPPairGainValue  the Gain value for the P Pair to be set or get.

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetAndGetReceiverGain(uint32_t channel, uint32_t padType, bool isSet, uint32_t *pNPairGainValue, uint32_t *pPPairGainValue);

//-----------------------------------------------------------------------------
/**
    @brief enable or disable the DQ/DQS/DQS_C Receiver configuration

    @param[in] channel           Channel index from 0-15.
    @param[in] dqReceiverSet     TRUE: Always enable the receiver of DQ
                                 FALSE: Receiver Enable of DQ is controlled by the state machine
    @param[in] dqsReceiverSet    TRUE: Always enable the receiver of DQS
                                 FALSE: Receiver Enable of DQS is controlled by the state machine
    @param[in] dqsCReceiverSet   TRUE: Always enable the receiver of DQS_C
                                 FALSE: Receiver Enable of RE_C is controlled by the state machine
    @param[in] reCReceiverSet    TRUE: Always enable the receiver of RE_C
                                 FALSE: Receiver Enable of DQS is controlled by the state machine
    @param[in] reTReceiverSet    TRUE: Always enable the receiver of RE_T
                                 FALSE: Receiver Enable of DQS_C is controlled by the state machine

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableReceiverConfigure(uint32_t channel, bool dqReceiverSet, bool dqsReceiverSet, bool dqsCReceiverSet, bool reCReceiverSet, bool reTReceiverSet);

//-----------------------------------------------------------------------------
/**
    @brief Get read pointer for the read FIFO,There are a total of 16 entries. This
    is used to read out CKP and CKN

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  pRdPtr            read pointer for the read FIFO

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetReadPtrOfReadFifo(uint32_t channel, uint32_t* pRdPtr);

//-----------------------------------------------------------------------------
/**
    @brief Set command to Pull up or pull down

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  padSel            command pad singal select
                                  - cNfidPadCle:CLE PAD
                                  - cNfidPadAle:ALE PAD
                                  - cNfidPadCE04:CE 0 and CE 4
                                  - cNfidPadCE15:CE 1 and CE 5
                                  - cNfidPadCE26:CE 2 and CE 6
                                  - cNfidPadCE37:CE 3 and CE 7
    @param[in]  upEndisable       TRUE: Enable pull Up for CMD Pad.
                                  FALSE: Disable pull up for CMD Pad
    @param[in]  downEndisable     TRUE: Enable pull Down for CMD Pad.
                                  FALSE: Dsiable pull Down for CMD Pad.

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetCmdPadUpDown(uint32_t channel, NfidCmdPadSel_t padSel, bool upEndisable, bool downEndisable);

//-----------------------------------------------------------------------------
/**
    @brief Set WE to Pull up or pull down

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  upEndisable       TRUE: Enable pull Up for WE Pad.
                                  FALSE: Disable pull up for WE Pad
    @param[in]  downEndisable     TRUE: Enable pull Down for WE Pad.
                                  FALSE: Dsiable pull Down for WE Pad.

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetWePadUpDown(uint32_t channel, bool upEndisable, bool downEndisable);

//-----------------------------------------------------------------------------
/**
    @brief Set Differential Clock Pads Datain Mode

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  padSel            command pad singal select
                                  - cNfidPadDqs:dqs PAD
                                  - cNfidPadRe: Re PAD
    @param[in]  mode              When RECEN=0(set in API HalNfid_EnDisableReceiverConfigure), MODE determines the value of the receiver output.
                                  0: 1
                                  1: 0

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetPadsDatainMode(uint32_t channel, NfidCmdPadSel_t padSel, uint32_t mode);

//-----------------------------------------------------------------------------
/**
    @brief Set RE to Pull up or pull down

    @param[in]  channel              channel ID: 0 - 15
    @param[in]  upEndisableReC       TRUE: Enable pull Up for RE_C Pad.
                                     FALSE: Disable pull up for RE_C Pad
    @param[in]  downEndisableReC     TRUE: Enable pull Down for RE_C Pad.
                                     FALSE: Dsiable pull Down for RE_C Pad.
    @param[in]  upEndisableReT       TRUE: Enable pull Up for RE_T Pad.
                                     FALSE: Disable pull up for RE_T Pad
    @param[in]  downEndisableReT     TRUE: Enable pull Down for RE_T Pad.
                                     FALSE: Dsiable pull Down for RE_T Pad.

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetRePadUpDown(uint32_t channel, bool upEndisableReC, bool downEndisableReC, bool upEndisableReT, bool downEndisableReT);

//-----------------------------------------------------------------------------
/**
    @brief RE pin write delay selection.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  isWrite           true:configure the RE write delay
                                  false:configure the RE read delay
    @param[in]  delayValue        RE delay(Delay per step is 12ps)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureReDelay(uint32_t channel, bool isWrite, uint32_t delayValue);

//-----------------------------------------------------------------------------
/**
    @brief Set WP to Pull up or pull down

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  upEndisable       TRUE: Enable pull Up for WP Pad.
                                  FALSE: Disable pull up for WP Pad
    @param[in]  downEndisable     TRUE: Enable pull Down for WP Pad.
                                  FALSE: Dsiable pull Down for WP Pad.

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetWpPadUpDown(uint32_t channel, bool upEndisable, bool downEndisable);

//-----------------------------------------------------------------------------
/**
    @brief WE pin write delay selection.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  delayValue        WE delay(Delay per step is 12ps)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureWeDelay(uint32_t channel, uint32_t delayValue);

//-----------------------------------------------------------------------------
/**
    @brief disable DQS Complement (DQS_C) Pin

    @param[in] channel           Channel index from 0-15.
    @param[in] disable           TRUE: disable DQS_C
                                 FALSE: enable DQS_C

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_DisableDqsComplementPin(uint32_t channel, bool disable);

//-----------------------------------------------------------------------------
/**
    @brief Configure PHY QS gating window delay.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  delayValue        PHY QS gating window delay(at ~20ps per step)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetPhyQsGatingWindowDelay(uint32_t channel, uint32_t delayValue);

//-----------------------------------------------------------------------------
/**
    @brief set DQ/DQS/Command/RE Deemphasis value, when configure the PHY Drive Strength, By configuring
    registers 'XXX_DRV_SEL' and 'XXX_DRV_SEL_DEEMPHASIS', the Drive Strength can be adjusted.

    @param[in] channel           Channel index from 0-15.
    @param[in] deemphasisValue   deemphasis Value(from 0 to 3)

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDeemphasisValue(uint32_t channel, uint32_t deemphasisValue);

//-----------------------------------------------------------------------------
/**
    @brief set AD0 and AD1-AD5(Address Data Out Phase) pin write/read delay,AD0 has separate delay selection for high-speed loopback purpose

    @param[in] channel           Channel index from 0-15.
    @param[in] isSetAd0          select set AD0
                                 TRUE:set AD0
                                 FALSE:set AD1-AD5
    @param[in] isSetWriteDelay   select set write delay
                                 TRUE:set write delay
                                 FALSE:set read delay
    @param[in] delayValue        delay value(Delay per step is 12ps)

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetAdDelayValue(uint32_t channel, bool isSetAd0, bool isSetWriteDelay, uint32_t delayValue);

//-----------------------------------------------------------------------------
/**
    @brief calibrate external resistor.Please do not set both REXT120_SEL and REXT150_SEL to 1 at the same time.
    Drive Strength can be calculated by = Calibration resistor / DRV_SEL(set in API HalNfid_SetSocDrvPerCh)

    @param[in] channel           Channel index from 0-15.
    @param[in] resistorSel       resistor Select, select calibrate 120 or 150 Ohm
                                 0: 120 Ohm
                                 1: 150 Ohm
    @param[in] targetResistor    target Resistor value, calibrate resistor to this target value
                                 0: 100 Ohm
                                 1: 120 Ohm

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_NandPhyExternalResistorCalibrate(uint32_t channel, uint32_t resistorSel, uint32_t targetResistor);

//-----------------------------------------------------------------------------
/**
    @brief enable or disable the 1.2V VDDQ.control signal to increase the strength of the predriver circuit at 1.2V VDDO

    @param[in] channel           Channel index from 0-15.
    @param[in] enable            TRUE: stronger predriver to support ONFI4.0 NV-DDR3
                                 FALSE: normal predriver to support ONFI4.0 NV-DDR2

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisable1p2Vddq(uint32_t channel, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Select analog voltage to connect to PIN_TST

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  voltageSel        analog voltage to connect to PIN_TST
                                  -0:PIN_TST is tri-state
                                  -1:VREF reference voltage from resistor DAC
                                  -2:VREFD, buffered output of VREF.
                                  -3:NB Nbias voltage from reference buffer (typical 436mV).

    @return                       cEcInvalidParameter: Invalid Parameter
                                  cEcNoError: no error
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigNandPhyVdacVoltage(uint32_t channel, uint32_t voltageSel);

#ifdef __cplusplus
}
#endif
