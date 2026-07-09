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
* @file HalMcod.h
*
* Pure HAL API definition for Mcod(Media Command Overlap Detection) HW control.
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
#include "HalCpu.h"
#include "HalFwQueueMgr.h"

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
#define INVALID_MCOD_POINTER                    (0xFFFF)
#define INVALID_QUEUE_SIZE                      (0xFF)
#define INVAILD_MCOD_INPUT_PARAM                (0xFFFF)

#define MAX_MCOD_TABLE_ROW                      (96)
#define MAX_MCOD_TABLE_COLUMN                   (8)
#define MAX_MCOD_TABLE_DWINDEX                  (8)
#define MAX_MCOD_TABLE_SIZE                     (MAX_MCOD_TABLE_ROW * MAX_MCOD_TABLE_COLUMN * MAX_MCOD_TABLE_DWINDEX)
#define MAX_NUMBER_OF_MCOD_SLOTS                (768)
COMPILE_ASSERT(MAX_NUMBER_OF_MCOD_SLOTS == (MAX_MCOD_TABLE_ROW * MAX_MCOD_TABLE_COLUMN), "MAX_NUMBER_OF_MCOD_SLOTS is incoorect");

#define MAX_TIMER_THRESHOLD                     (1023)

//Attention: to avoid redundant instructions, upper layer should guarantee the bit fields correct
///< dest: entry DW0, mcodCmd: McodCmdType_t, opc: 0x1 - write / 0x2 - read, coreId, cmdId, chkRead/chkWrite: 0 - skip / 1 - check
#define UPDATE_MCOD_INSERT_CHECK_CMD_DW0(dest, mcodCmd, opc, coreId, cmdId, chkRead, chkWrite)    \
            {(dest) = (mcodCmd) | ((cmdId) << 2) | ((coreId) << 10) | ((opc) << 14) | ((chkWrite) << 16) | ((chkRead) << 17);}

#define UPDATE_MCOD_INSERT_CHECK_CMD_DW0_NEW(dest, mcodCmd, opc, cmdId, chkRead, chkWrite)    \
            {(dest) = (mcodCmd) | ((cmdId) << 2) | ((opc) << 14) | ((chkWrite) << 16) | ((chkRead) << 17);}

#define MCOD_INSERT_COMMAND(D)                 ((D == cXferD2h) ? 0x18000 : 0x34000)
#define MCOD_INSERT_READ_DW0_TYPE              (0x18000)
#define MCOD_INSERT_TRIM_DW0_TYPE              (0x34000)
#define MCOD_INSERT_GC_DW0_TYPE                (0x34000) //(0x24000)
#define MCOD_INSERT_CHK_CMD_DW0(CMD, CID)      ((CMD) | ((CID) << 2))

///< dest: entry DW0, coreId, cmdId, column: table column, row: table row
#define UPDATE_MCOD_DELETE_CMD_DW0(dest, coreId, cmdId, column, row)    \
            {(dest) = cMcodCmdDelete | ((cmdId) << 2) | ((coreId) << 10) | ((column) << 14) | ((row) << 17);}

#define UPDATE_MCOD_DELETE_CMD_DW0_NEW(dest, cmdId, value)    \
            {(dest) = cMcodCmdDelete | ((cmdId) << 2) | ((value) << 14);}

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief Mcod Queue type
typedef enum
{
    cMcodSq = 0,                    ///<SQ type
    cMcodCq,                        ///<CQ type
} McodQueueType_t;

/// @brief Mcod Queue Id
typedef enum
{
    cMcodQueueId0 = 0,               ///< Mcod Queue Id 0
    cMcodQueueId1,                   ///< Mcod Queue Id 1
    cMcodQueueId2,                   ///< Mcod Queue Id 2
    cMcodQueueId3,                   ///< Mcod Queue Id 3
    cMcodQueueIdEnd
} McodQueueId_t;

/// @brief Mcod Queue Location Sel
typedef enum
{
    cMcodQueueLocationC0core0 = 0,          ///< CPU0 Core0 TCM
    cMcodQueueLocationC0core1,              ///< CPU0 Core1 TCM
    cMcodQueueLocationC0core2,              ///< CPU0 Core2 TCM
    cMcodQueueLocationC0core3,              ///< CPU0 Core3 TCM

    cMcodQueueLocationC1core0,              ///< CPU1 Core0 TCM
    cMcodQueueLocationC1core1,              ///< CPU1 Core1 TCM
    cMcodQueueLocationC1core2,              ///< CPU1 Core2 TCM
    cMcodQueueLocationC1core3,              ///< CPU1 Core3 TCM

    cMcodQueueLocationM7core0,              ///< M7 Core0 TCM
    cMcodQueueLocationM7core1,              ///< M7 Core1 TCM
} McodQueueLocationSel_t;

/// @brief Mcod queue size
typedef enum
{
    cQueueSize40B   = 40,               ///< Queue size 40 bytes
    cQueueSize60B   = 60,               ///< Queue size 60 bytes
    cQueueSize120B  = 120,              ///< Queue size 120 bytes
    cQueueSize240B  = 240,              ///< Queue size 240 bytes
    cQueueSize500B  = 500,              ///< Queue size 500 bytes
    cQueueSize1000B = 1000              ///< Queue size 1000 bytes
} McodQueueSize_t;

/// @brief Mcod Command Type
typedef enum
{
    cMcodCmdInsert = 0,                    ///< Mcod Insert and Search
    cMcodCmdCheck,                         ///< Mcod Check for an old command
    cMcodCmdDelete,                        ///< Mcod Delete an entry
    cMcodCmdTrimInsert,//cMcodCmdUpdate,   ///< Mcod Update buffer/unbuffer
    cMcodCmdTypeEnd
} McodCmdType_t;

///@brief mcod ecc interrupt type
typedef enum
{
    cMcodInterruptTypeBusError        = (0x00),         ///< mcod bus error interrupt.
    cMcodInterruptTypeUndreg,                           ///< mcod undreg error interrupt.
    cMcodInterruptTypeSbe,                              ///< mcod single bit error interrupt,only used for B0
    cMcodInterruptTypeDbe,                              ///< mcod double bit error interrupt,only used for B0
    cNumberOfMcodInterruptType,                         ///< number of mcod interrupt type
}McodInterruptType_t;

///@brief mcod ecc error type,only used for B0.
typedef enum
{
    cMcodEccErrorTypeSbe               = (0x00),        ///< ecc single bit error.
    cMcodEccErrorTypeDbe,                               ///< ecc double bit error.
}McodEccErrorType_t;

///@brief mcod sram_dout range for injecting error,only used for B0.
typedef enum
{
    cMcodSramDout00                    = (0x00),        ///< for sbe,flip sram_dout[0]; for dbe,flip sram_dout[1:0].
    cMcodSramDout64,                                    ///< for sbe,flip sram_dout[64];for dbe,flip sram_dout[65:64].
    cMcodSramDout128,                                   ///< for sbe,flip sram_dout[128];for dbe,flip sram_dout[129:128].
}McodEccSramdout_t;

///@brief mcod interrupt status bitmap.
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t intrBusErrorStatus :1;      ///< BIT [0] bus error interrupt status
        uint32_t intrUndregStatus   :1;      ///< BIT [1] undreg interrupt status
        uint32_t intrSbeStatus      :1;      ///< BIT [2] sbe interrupt status,only used for B0
        uint32_t intrDbeStatus      :1;      ///< BIT [3] deb interrupt status,only used for B0
        uint32_t intrReservedStatus :28;     ///< BIT [31:4] RSVD
    } b;
} McodIntrStatusBitmap_t;

///@brief ecc error Information,only used for B0.
typedef struct
{
    uint32_t lhit0:8;                       ///< ECC Error Hit flag for the sram_dout[63:0],   sbe/dbe is detected during the first sbe/dbe event,one bit for each of eight columns.
    uint32_t lhit1:8;                       ///< ECC Error Hit flag for the sram_dout[128:64], sbe/dbe is detected during the first sbe/dbe event,one bit for each of eight columns.
    uint32_t lhit2:8;                       ///< ECC Error Hit flag for the sram_dout[167:128],sbe/dbe is detected during the first sbe/dbe event,one bit for each of eight columns.
    uint32_t reserved0:8;                   ///< reserved for used.

    uint32_t hit0:8;                        ///< ECC Error Hit flag for the sram_dout[63:0],    the first sbe/dbe Bit Error,one bit for each of eight columns.
    uint32_t hit1:8;                        ///< ECC Error Hit flag for the sram_dout[128:64],  the first sbe/dbe Bit Error,one bit for each of eight columns.
    uint32_t hit2:8;                        ///< ECC Error Hit flag for the sram_dout[167:128], the first sbe/dbe Bit Error,one bit for each of eight columns.
    uint32_t reserved1:8;                   ///< reserved for used.

    uint32_t count:16;                      ///< bit error counter,the total number of sbe/dbe error occurrences.
    uint32_t reserved2:16;                  ///< reserved for used.
}McodEccErrorHitInfo_t;

///@brief dbe Information,only used for B0.
typedef struct
{
    McodEccErrorHitInfo_t hitInfo;          ///< ecc error information;
    uint32_t mpCol:3;                       ///< the Column to select raw SRAM output data when the first DBE happens
    uint32_t mpWord:3;                      ///< the double word to select raw SRAM output data when the first DBE happens
    uint32_t rsvd:26;                       ///< reserved for used
    uint32_t rawData;                       ///< Raw data from SRAM when the first DBE happens
}McodDbeErrorInfo_t;

///@brief sbe Information,only used for B0.
typedef struct
{
    McodEccErrorHitInfo_t hitInfo;          ///< ecc error information;
}McodSbeErrorInfo_t;

/// @brief  SQ entry struct for Insertion/check, Delete, Update command data structure
typedef union
{
    uint32_t dw[5];
    struct
    {
        // dw 0
        McodCmdType_t CMD                                : 2;  ///< [1 : 0] command type
        uint32_t CMD_ID                                  : 8;  ///< [9 : 2] command ID assigned by firmware
        uint32_t CORE_ID                                 : 4;  ///< [13:10] CPU core ID (0 ~ 9)
        uint32_t WRITE                                   : 1;  ///< [14] incoming command is a write command?
        uint32_t READ                                    : 1;  ///< [15] incoming command is a read command?
        uint32_t CHK_WRITE                               : 1;  ///< [16] to detect write command overlap
        uint32_t CHK_READ                                : 1;  ///< [17] to detect read command overlap
        uint32_t RSVD0_DW0                               :14;  ///< [31:18] Reserved

        // dw 1 - dw 2
        //uint32_t LBA_LOW;                                      ///< [31: 0] the lower 32 bits of the command LBA address
        //uint32_t LBA_HIGH;                                     ///< [31: 0] the upper 32 bits of the command LBA address
        uint32_t LAA_LOW;                                      ///< [31: 0] the lower 32 bits of the command LAA address (CCP4 modify)
        uint32_t LAA_HIGH                                  :16;///< [15: 0] the upper 16 bits of the command LAA address(CCP4 modify)
        uint32_t NSID                                           :16;///< [31: 16] Namespace ID (CCP4 modify)

        // dw 3
        uint32_t BLK_CNT;                                      ///< [31:  0] the block count of the command

        // dw 4
        uint32_t RSVD0_DW4;                                    ///< Reserved
    } insertCmd;
    struct
    {
        // dw 0
        McodCmdType_t CMD                                :2;  ///< [1 : 0] command type
        uint32_t CMD_ID                                  :8;  ///< [9 : 2] command ID assigned by firmware
        uint32_t CORE_ID                                 :4;  ///< [13:10] CPU core ID (0 ~ 9)
        uint32_t WRITE                                   :1;  ///< [14] incoming command is a write command?
        uint32_t READ                                    :1;  ///< [15] incoming command is a read command?
        uint32_t CHK_WRITE                               :1;  ///< [16] to detect write command overlap
        uint32_t CHK_READ                                :1;  ///< [17] to detect read command overlap
        uint32_t RSVD0_DW0                               :14;  ///< [31:18] Reserved

        // dw 1 - dw 2
        //uint32_t LBA_LOW;                                      ///< [31: 0] the lower 32 bits of the command LBA address
        //uint32_t LBA_HIGH;                                     ///< [31: 0] the upper 32 bits of the command LBA address
        uint32_t LAA_LOW;                                      ///< [31: 0] the lower 32 bits of the command LAA address (CCP4 modify)
        uint32_t LAA_HIGH                                  :16;///< [15: 0] the upper 16 bits of the command LAA address(CCP4 modify)
        uint32_t NSID                                           :16;///< [31: 16] Namespace ID (CCP4 modify)

        // dw 3
        uint32_t BLK_CNT;                                      ///< [31:  0] the block count of the command

        // dw 4
        uint32_t SEQ_NUM                                 :28;  ///< [27: 0] the sequence number of an old command for re-checking, vaild for check command only, for insertion command this field is reserved.
        uint32_t RSVD0_DW4                               :4;   ///< [31:28] Reserved
    } checkCmd;
    struct
    {
        // dw 0
        McodCmdType_t CMD                                :2;  ///< [1 : 0] command type
        uint32_t CMD_ID                                  :8;  ///< [9 : 2] command ID assigned by firmware
        uint32_t CORE_ID                                 :4;  ///< [13:10] CPU core ID (0 ~ 9)
        uint32_t COL                                     :3;  ///< [16:14] column number for deletion (0 ~ 7)
        uint32_t ROW                                     :7;  ///< [23:17] row number for deletion (0 ~ 95)
        uint32_t RSVD0_DW0                               :8;  ///< [31:24] Reserved

        // dw 1 - dw 4
        uint32_t RSVD_DW[4] ;                                 ///< Reserved
    } delCmd;
    struct
    {
        // dw 0
        McodCmdType_t CMD                                :2;  ///< [1 : 0] command type
        uint32_t CMD_ID                                  :8;  ///< [9 : 2] command ID assigned by firmware
        uint32_t CORE_ID                                 :4;  ///< [13:10] CPU core ID (0 ~ 9)
        uint32_t COL                                     :3;  ///< [16:14] column number to be updated. (0 ~7)
        uint32_t ROW                                     :7;  ///< [23:17] row number to be updated. (0 ~ 95)
        uint32_t BUFF_OR_UNBUFF                          :1;  ///< [24] buff/unbuff
        uint32_t RSVD0_DW0                               :7;  ///< [31:25] Reserved

        // dw 1 - dw 4
        uint32_t RSVD_DW[4] ;                                 ///< Reserved
    } updateCmd;
} McodSqEntry_t;
COMPILE_ASSERT((5*4) == sizeof(McodSqEntry_t), "sizeof(McodSqEntry_t) shall be (5 * 4) bytes!");

typedef union
{
    uint32_t all32;
    struct
    {
        uint32_t STATUS : 4;    ///< [3 : 0] Error Status
        uint32_t LBA_WOD : 1;   ///< [4] LBA write overlap detected
        uint32_t LBA_ROD : 1;   ///< [5] LBA read overlap detected
        uint32_t LAA_WOD : 1;   ///< [6] LAA write overlap detected
        uint32_t LAA_ROD : 1;   ///< [7] LAA read overlap detected
        uint32_t RSVD_DW0 : 10; ///< [17: 8] Reserved
        McodCmdType_t CMD : 2;  ///< [19:18]  returned command type
        uint32_t CMD_ID : 8;    ///< [27:20]  returned command ID Of the CMD
        uint32_t CORE_ID : 4;   ///< [31:28]  returned CPU core ID
    };
} McodCqInfo_t;

/// @brief CQ entry struct for Insertion/Check, Delete/Update status
typedef union
{
    uint32_t dw[5];

    struct
    {
        // dw 0
        uint32_t STATUS                                  :4;  ///< [3 : 0] Error Status
        uint32_t LBA_WOD                                 :1;  ///< [4] LBA write overlap detected
        uint32_t LBA_ROD                                 :1;  ///< [5] LBA read overlap detected
        uint32_t LAA_WOD                                 :1;  ///< [6] LAA write overlap detected
        uint32_t LAA_ROD                                 :1;  ///< [7] LAA read overlap detected
        uint32_t RSVD_DW0                                :10; ///< [17: 8] Reserved
        McodCmdType_t CMD                                :2;  ///< [19:18]  returned command type
        uint32_t CMD_ID                                  :8;  ///< [27:20]  returned command ID Of the CMD
        uint32_t CORE_ID                                 :4;  ///< [31:28]  returned CPU core ID

        // dw 1
        uint32_t IN_SLOT                                 :10;  ///< [9 : 0] slot number where entry is inserted, only valid for insertion command, reserved for check command. upper 7bits (row), lower 3bits (column)
        uint32_t LBA_SLOT                                :10;  ///< [19:10] overlapped LBA slot with the latest sequence number
        uint32_t LAA_SLOT                                :10;  ///< [29:20] overlapped LAA slot with the latest sequence number
        uint32_t RSVD_DW1                                :2;   ///< [31:30] Reserved

        // dw 2
        uint32_t SEQ_NUM                                 :28;  ///< [27: 0] the sequence number of an old command for re-checking, vaild for check command only, for insertion command this field is reserved.
        uint32_t RSVD_DW2                                :4;   ///< [31:28] Reserved

        // dw 3
        uint32_t LBA_WOC                                 :10;  ///< [9 : 0] LBA write overlap count
        uint32_t RSVD0_DW3                               :6;   ///< [15:10] Reserved
        uint32_t LBA_ROC                                 :10;  ///< [25:16] LBA read overlap count
        uint32_t RSVD1_DW3                               :6;   ///< [31:26] Reserved

        // dw 4
        uint32_t LAA_WOC                                 :10;  ///< [9 : 0] LAA write overlap count
        uint32_t RSVD0_DW4                               :6;   ///< [15:10] Reserved
        uint32_t LAA_ROC                                 :10;  ///< [25:16] LAA read overlap count
        uint32_t RSVD1_DW4                               :6;   ///< [31:26] Reserved
    } insertStatus;
    struct
    {
        // dw 0
        uint32_t STATUS                                  :4;  ///< [3 : 0] Error Status
        uint32_t LBA_WOD                                 :1;  ///< [4] LBA write overlap detected
        uint32_t LBA_ROD                                 :1;  ///< [5] LBA read overlap detected
        uint32_t LAA_WOD                                 :1;  ///< [6] LAA write overlap detected
        uint32_t LAA_ROD                                 :1;  ///< [7] LAA read overlap detected
        uint32_t RSVD_DW0                                :10; ///< [17: 8] Reserved
        McodCmdType_t CMD                                :2;  ///< [19:18]  returned command type
        uint32_t CMD_ID                                  :8;  ///< [27:20]  returned command ID Of the CMD
        uint32_t CORE_ID                                 :4;  ///< [31:28]  returned CPU core ID

        // dw 1
        uint32_t RSVD0_DW1                               :10;  ///< [9 : 0] reserved for check command.
        uint32_t LBA_SLOT                                :10;  ///< [19:10] overlapped LBA slot with the latest sequence number
        uint32_t LAA_SLOT                                :10;  ///< [29:20] overlapped LAA slot with the latest sequence number
        uint32_t RSVD1_DW1                               :2;   ///< [31:30] Reserved

        // dw 2
        uint32_t RSVD_DW2;                                      ///< [31:28] Reserved

        // dw 3
        uint32_t LBA_WOC                                 :10;  ///< [9 : 0] LBA write overlap count
        uint32_t RSVD0_DW3                               :6;   ///< [15:10] Reserved
        uint32_t LBA_ROC                                 :10;  ///< [25:16] LBA read overlap count
        uint32_t RSVD1_DW3                               :6;   ///< [31:26] Reserved

        // dw 4
        uint32_t LAA_WOC                                 :10;  ///< [9 : 0] LAA write overlap count
        uint32_t RSVD0_DW4                               :6;   ///< [15:10] Reserved
        uint32_t LAA_ROC                                 :10;  ///< [25:16] LAA read overlap count
        uint32_t RSVD1_DW4                               :6;   ///< [31:26] Reserved
    } checkStatus;
    struct
    {
        // dw 0
        uint32_t STATUS                                  :1;   ///< [0] Error Status, Row or Column address invalid
        uint32_t RSVD0_DW0                               :17;  ///< [17: 1] Reserved
        McodCmdType_t CMD                                :2;   ///< [19:18] returned command
        uint32_t CMD_ID                                  :8;   ///< [27:20] returned command ID
        uint32_t CORE_ID                                 :4;   ///< [31:28] returned CPU core ID

        // dw 1 - dw 4
        uint32_t RSVD_DW[4] ;                                  ///< Reserved
    } delOrUpdateStatus;
} McodCqEntry_t;
COMPILE_ASSERT((5*4) == sizeof(McodCqEntry_t), "sizeof(McodCqEntry_t) shall be (5 * 4) bytes!");

/// @brief Mcod Queue info
typedef struct
{
    McodQueueId_t qId           : 2;            ///< Queue ID
    McodQueueType_t qType       : 1;            ///< Queue Type
    uint32_t qSize              :11;            ///< Queue Size in byte, SQ/CQ: 40B,60B,120B,240B,500B,1000B
    uint32_t qLoc               : 4;            ///< queue location McodQueueLocationSel_t
    uint32_t ptrPostEn          : 1;            ///< Pointer posting enable
    uint32_t reserved           :13;            ///< Reserved
} McodQueueInfo_t;
COMPILE_ASSERT(4 == sizeof(McodQueueInfo_t), "sizeof(McodQueueInfo_t) shall be 4 bytes!");

/// @brief Mcod Bit Error Counts
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TwoBitErrCnt : 16;       ///< Two Bit Error Counts.
        uint32_t OneBitErrCnt : 16;       ///< One Bit Error Counts.
    } b;
} McodBitErrCnt_t;
COMPILE_ASSERT(4 == sizeof(McodBitErrCnt_t), "sizeof(McodBitErrCnt_t) shall be 4 bytes!");

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t seqNum : 28;       ///< sequence number
        uint32_t rsvd   : 4;        ///< reserved.
    } b;
} SeqNum_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t rsvd0  : 4;       ///< reserved.
        uint32_t type   : 4;       ///< search type (r/w).
        uint32_t buffer : 1;       ///< buffer flag.
        uint32_t active : 1;       ///< active flag.
        uint32_t rsvd1  : 22;      ///< reserved.
    } b;
} StatusInfo_t;

typedef struct
{
    uint64_t firstLBA;
    uint64_t lastLBA;
    SeqNum_t seqNum;
    StatusInfo_t status;
} McodTableRowColEntryInfo_t;
COMPILE_ASSERT((6*4) == sizeof(McodTableRowColEntryInfo_t), "sizeof(McodTableRowColEntryInfo_t) shall be (6 * 4) bytes!");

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
    @brief  Map MCOD queue to Cpu/Core
            restriction:
            •Queue0: R8 Cluster0 CPU0, R8 Cluster1 CPU0 and MC0
            •Queue1: R8 Cluster0 CPU1, R8 Cluster1 CPU1 and MC1
            •Queue2: R8 Cluster0 CPU2, R8 Cluster1 CPU2 and MC0
            •Queue3: R8 Cluster0 CPU3, R8 Cluster1 CPU3 and MC1.
            never assign MC cores to more than one queues

    @param[in]  clusterId           0:R8 Cluster0, 1:R8 Cluster1, 2:M7  the core ID Auto match to queue ID, call HalCpu_GetClusterId() to get current CPU ID
    @param[in]  coreId              R8: 0~3, M7: 0/1, call HalCpu_GetCoreId() to get core ID
    @param[in]  queueId             queue Id(0-3)

    @return     Error Code          cEcNoError: No Error
                                    cEcError: Operation Error
                                    cEcInvalidParameter: Invalid Parameter
                                    cEcOutOfRange: entryCount(queueId) is out of range
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_QueueMapToCore(ClusterId_t clusterId, CoreId_t coreId, McodQueueId_t queueId);

//-----------------------------------------------------------------------------
/**
    @brief Enable Mcod Operation

    @param[in]  enable            TURE:  enalbe operation
                                  FLASE: disable operation
    @return     Error Code        cEcNoError: No Error
                                  cEcTimeOut: Timeout Error
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_EnableOperation(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Reset Mcod module.

    @param[in]  none

    @return     None
**/
//-----------------------------------------------------------------------------
void HalMcod_Reset(void);

//-----------------------------------------------------------------------------
/**
    @brief Config LBA range.\n

    @param[in] lbaRange     the lBA Range

    @return    None
**/
//-----------------------------------------------------------------------------
void HalMcod_ConfigLbaRange(uint64_t lbaRange);

//-----------------------------------------------------------------------------
/**
    @brief Config LBA to LAA mapping for MCOD.
           restriction:
           Each bit set in the mask eliminates the corresponding bit of both elements compared.
           The following values are valid: 0x0, 0x1, 0x3, 0x7, 0xF, 0x1F, 0x3F, 0x7F, and 0xFF.

    @param[in] value                     value to be set

    @return    None
**/
//-----------------------------------------------------------------------------
void HalMcod_ConfigLbaToLaaMapping(uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Config Started Sequence number.\n

    @param[in] seqNum                     the started sequcnce number

    @return    Error Code                 cEcNoError: No Error
                                          cEcOutOfRange: out of range
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_ConfigSeqNum(uint32_t seqNum);

//-----------------------------------------------------------------------------
/**
    @brief Get current sequence number.\n

    @param[in] none

    @return    uint32_t current sequence number
**/
//-----------------------------------------------------------------------------
uint32_t HalMcod_GetCurrentSeqNum(void);

//-----------------------------------------------------------------------------
/**
    @brief Mcod configure the Queue (SQ/CQ).

    @param[in]  qInfo               Queue information including queue id, size, etc.
    @param[in]  pQueueMgr           FW queue manager which has queue header and queue buffer.

    @return     Error Code          cEcNoError: No Error
                                    cEcOutOfRange: entryCount(queueId) is out of range
                                    cEcQueueInvalidSize: qSize is not supported
                                    cEcQueueInvalidLocation: qLoc  is unsupported
                                    cEcNotAligned: queueBase is DW unaligned
                                    cEcQueueEntrySizeNotAligned: Queuesize % Entrysize !=0
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_InitQueue(McodQueueInfo_t qInfo, HalFwQueueMgr64B_t* pQueueMgr);

//-----------------------------------------------------------------------------
/**
    @brief Mcod reset SQ/CQ queue.

    @param[in]  queueId             Queue ID
    @param[in]  qType               Queue type should be post queue or consumer queue

    @return     Error Code          cEcNoError: No Error
                                    cEcOutOfRange: out of range
**/
//-----------------------------------------------------------------------------
//Error_t HalMcod_QueueReset(McodQueueId_t queueId, McodQueueType_t qType);

//-----------------------------------------------------------------------------
/**
    @brief request one entry from the SQ

    @param[in]  pQueueMgr       FW queue manager

    @return     McodSqEntry_t*  Pointer to the available MCOD queue entry
**/
//-----------------------------------------------------------------------------
McodSqEntry_t* HalMcod_RequestSqEntry(HalFwQueueMgr64B_t* pQueueMgr);

//----------------------------------------------------------------------------------
/**
    @brief Request multiple entries from the Submission queue.
    - if reqSize <= available Size, return reqSize
    - if reqSize > available Size && partial is true, return avaliable size
    - else return 0

    @param[in]  pQueueMgr                  FW queue manager
    @param[in]  reqSize                    requested size in byte
    @param[in]  partial                    partially output avaliable entries or not
    @param[out]  pAvailInfo                output informations: buffer address and length

    @return     uint32_t                   total available size in Byte Unit
**/
//----------------------------------------------------------------------------------
uint32_t HalMcod_RequestSqEntries(HalFwQueueMgr64B_t* pQueueMgr, uint32_t reqSize, HalFwAvailBufAddr_t* pAvailInfo, bool partial);

//-----------------------------------------------------------------------------
/**
    @brief Total avaliable SQ entries

    @param[in]  pQueueMgr       FW queue manager

    @return     uint32_t        Total avaliable SQ entry size in Byte Unit
**/
//-----------------------------------------------------------------------------
// uint32_t HalMcod_TotalAvaliableSqEntries(HalFwQueueMgr64B_t const* pQueueMgr);

//-----------------------------------------------------------------------------
/**
    @brief Update the SQ Write pointer.

    @param[in]  pQueueMgr                  FW queue manager
    @param[in]  increment                  size in byte

    @return     current write pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalMcod_UpdateSqWrPtr(HalFwQueueMgr64B_t* pQueueMgr, uint32_t increment);

//-----------------------------------------------------------------------------
/**
    @brief Pop one available completion queue

    @param[in]  pQueueMgr       FW queue manager

    @return     McodCqEntry_t*  returns the available addr of the queue
**/
//-----------------------------------------------------------------------------
//McodCqEntry_t* HalMcod_PopCqEntry(HalFwQueueMgr64B_t* pQueueMgr);

//-----------------------------------------------------------------------------
/**
    @brief Pop available Entries completion queue.

    @param[in]  pQueueMgr               Queue manager.
    @param[in]  maxByteCount            maximum byte count to pop.
    @param[out] pAvailInfo              output informations: buffer address and length(bytes)

    @return     uint32_t                total available entry count (bytes)
**/
//-----------------------------------------------------------------------------
uint32_t HalMcod_PopCqEntries(HalFwQueueMgr64B_t* pQueueMgr, uint32_t maxByteCount, HalFwAvailBufAddr_t* pAvailInfo);

//-----------------------------------------------------------------------------
/**
    @brief Total pending CQ entries

    @param[in]  pQueueMgr       FW queue manager

    @return     uint32_t        Total pending CQ entry counts (bytes)
**/
//-----------------------------------------------------------------------------
//uint32_t HalMcod_TotalPendingCqEntries(HalFwQueueMgr64B_t const* pQueueMgr);

//-----------------------------------------------------------------------------
/**
    @brief update the CQ read pointer

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  increment       Target Read pointer in byte (aligned to queue entry)

    @return     uint32_t        Read pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalMcod_UpdateCqRdPtr(HalFwQueueMgr64B_t* pQueueMgr, uint32_t increment);

//-----------------------------------------------------------------------------
/**
    @brief Mcod get SQ read pointer - debug purpose.

    @param[in]  queueId     SQ user id

    @return     uint32_t    Read pointer
**/
//-----------------------------------------------------------------------------
//uint32_t HalMcod_GetSqRdPtr(McodQueueId_t queueId);

//-----------------------------------------------------------------------------
/**
    @brief Mcod get Cq write pointer - debug purpose.

    @param[in]  queueId     Cq user id

    @return     uint32_t    Write pointer
**/
//-----------------------------------------------------------------------------
//uint32_t HalMcod_GetCqWrPtr(McodQueueId_t queueId);

//-----------------------------------------------------------------------------
/**
    @brief Get Mcod table entry by row and column

    @param[in]  row           row index
    @param[in]  column        column index
    @param[in]  pEentryInfo   Mcod table entry by row and column

    @return     Error Code    cEcNoError: No Error
                              cEcOutOfRange: The input parameter out of range
**/
//-----------------------------------------------------------------------------
//Error_t HalMcod_GetTableRowColEntry(uint32_t row, uint32_t column, McodTableRowColEntryInfo_t *pEentryInfo);

//-----------------------------------------------------------------------------
/**
    @brief Backup Mcod Table
           restriction:
           the buffer size should be allocated MAX_MCOD_TABLE_SIZE(unit: DWORD)

    @param[in] pStartAddr   Start address of memory location where the table data is to be stored

    @return    Error Code   cEcNoError: No Error
                            cEcInvalidParameter: The input pointer is null
**/
//-----------------------------------------------------------------------------
//Error_t HalMcod_BackUpTable(uint32_t* pStartAddr);

//-----------------------------------------------------------------------------
/**
    @brief Restore Mcod Table

    @param[in] pStartAddr   Start address of memory location where the table data is holded

    @return    Error Code   cEcNoError: No Error
                            cEcInvalidParameter: The input pointer is null
**/
//-----------------------------------------------------------------------------
//Error_t HalMcod_RestoreTable(uint32_t* pStartAddr);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the Mcod SQ current available entry size.

    @param[in]  pQueueMgr       Queue manager.

    @return                     0xFFFF:input pointer is null
                                others:The available entry Size,byte Unit
**/
//-----------------------------------------------------------------------------
uint32_t HalMcod_GetSqAvailableSize(HalFwQueueMgr64B_t const* pQueueMgr);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the MCOD CQ current available entry size.

    @param[in]  pQueueMgr       Queue manager.

    @return                     0xFFFFFFFF:input pointer is null
                                others:The available entry Size,byte Unit
**/
//-----------------------------------------------------------------------------
//uint32_t HalMcod_GetCqAvailableSize(HalFwQueueMgr64B_t const* pQueueMgr);

//-----------------------------------------------------------------------------
/**
    @brief Clear MCOD table Ecc Status.

    @param[in] none

    @return    N/A
**/
//-----------------------------------------------------------------------------
//void HalMcod_ClearEccStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Abort Mcod Sq entries.

    @param[in]  pQueueMgr               Queue manager.
    @param[in]  reqSize                 Numbers of size to be aborted. (bytes)

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalMcod_AbortSqEntries(HalFwQueueMgr64B_t* pQueueMgr, uint32_t reqSize);

//-----------------------------------------------------------------------------
/**
    @brief Set Mcod debug qulaifier value. (debug purpose)

    @param[in]  value               The value set for Mcod debug qulaifier. The range is between 0 to 15.

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalMcod_SetDebugQualifier(uint32_t value);
#ifdef __cplusplus
}
#endif
