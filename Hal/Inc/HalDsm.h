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
* @file HalDsm.h
*
* <Pure HAL API definition for DSM HW control>
*
***********************************************************************************/
#pragma once

#ifdef __cplusplus
extern "C"
{
#endif

#pragma pack(push, enterHalDsmh)
#pragma pack(1)

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalFct.h"
#include "HalFctDump.h"
#include "HalFwQueueMgr.h"
#include "MrvlGen.h"
#include "MemorySection.h"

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
/*
Max Number of Table Entry = NCH x NLJP x LJQD + SFD = 16*16*8+150
Where:
NCH = Number of Channel
NLJP = Number of LUN Job Processor per Channel
LJQD = Depth of LUN Job Queue per LUN Job Processor
SFD = Depth of Skip FIFO
*/
#define DSM_AIM_ENTRY_NUM_MAX                       2198
#define DSM_GET_TOTAL_QUEUE_SIZE(realQsize)         ((realQsize) + sizeof(HalFwQueueMgr_t)) //realQsize is Byte unit
#define DSM_QUEUE_ALIGN                             8
#define DSM_INVALID_VALUE                           0xFFFFFFFF
#define DSM_ACTIVE_ARQ_NUM_MAX                      16
#define DSM_SKIP_DESC_NUM                           150
#define DSM_AXI_READ_ERROR_BITS                     13
#define DSM_AXI_WRITE_ERROR_BITS                    19

#define DSM_CQ_PHASE_BIT_POS                        15               // The Phase_bit position in completion queue


// ATTR_ALWAYS_INLINE void* HalDsm_PopCqEntryUsePhaseBit(HalFwQueueMgr_t* pBuffInfo, uint32_t dwCount)
#define HALDSM_POP_CQ_ENTRY(P_BUFFER, DW_CNT) \
({ \
    uint32_t *pCurEntry = (uint32_t *)((uint32_t)(P_BUFFER) + sizeof(HalFwQueueMgr_t) + (P_BUFFER->cq.fwRdPtr * sizeof(uint32_t))); \
    if (GET_BIT(*pCurEntry, DSM_CQ_PHASE_BIT_POS) == P_BUFFER->cq.fwPhaseTag) \
    { \
        if ((P_BUFFER->cq.fwRdPtr + DW_CNT) >= P_BUFFER->cq.queueSize) \
        { \
            P_BUFFER->cq.fwRdPtr = (P_BUFFER->cq.fwRdPtr + DW_CNT) - P_BUFFER->cq.queueSize; \
            P_BUFFER->cq.fwPhaseTag = ~(P_BUFFER->cq.fwPhaseTag); \
        } \
        else \
        { \
            P_BUFFER->cq.fwRdPtr = (P_BUFFER->cq.fwRdPtr + DW_CNT); \
        } \
    } \
    else \
    { \
        pCurEntry = NULL; \
    } \
    (void *)pCurEntry; \
})

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief Dsm Dump Type
typedef enum
{
    cDsmDumpReg                   = BIT(0),              ///< Dump Reg
    cDsmDumpBusMonitor            = BIT(1),              ///< Dump Bus Monitor
    cDsmDumpSq                    = BIT(2),              ///< Dump Sq
    cDsmDumpCq                    = BIT(3),              ///< Dump Cq
    cDsmDumpArq                   = BIT(4),              ///< Dump Arq
    cDsmDumpAcq                   = BIT(5),              ///< Dump Acq
    cDsmDumpArqLut                = BIT(6),              ///< Dump Abort Request Queue Lut
    cDsmDumpAimMem                = BIT(7),              ///< Dump Aim Mem
    cDsmDumpAimLut                = BIT(8),              ///< Dump Aim Lut
    cDsmDumpAdtt                  = BIT(9),              ///< Dump Adtt
    cDsmDumpSdtt                  = BIT(10),             ///< Dump Sdtt
    cDsmDumpAimEctLut             = BIT(11),             ///< Dump Aim Ect Lut
    cDsmDumpRaidBuffCtrlTable     = BIT(12),             ///< Dump Raid Buff Ctrl Table
    cDsmDumpSkippedFifoStatsMem   = BIT(13),             ///< Dump Skipped Fifo Stats Mem
    cDsmDumpSkippedDescriptorLut  = BIT(14),             ///< Dump Skipped Descriptor Lut
    cDsmDumpSkippedDescriptorMem  = BIT(15)              ///< Dump Skipped Descriptor Mem
} DsmDumpType_t;

/// @brief DSM Track Completion Queue Status
typedef enum
{
    cDsmTrackSuccess = 0,          ///< DSM track status success
    cDsmTrackFailure               ///< DSK track status failure
} DsmTrackCompQStatus_t;

/// @brief DSM Abort Completion Status
typedef enum
{
    cDsmAbortSttSuccess = 0x0,           ///< DSM request mode abort success
    cDsmAbortSttAbandon = 0x1,           ///< DSM request mode abort abandon
    cDsmAbortSttTimeoutErr = 0x4,        ///< DSM request mode abort timeout error
    cDsmAbortSttSearchErr = 0x5,         ///< DSM request mode abort search error
    cDsmAbortSttArqErr = 0x8,            ///< DSM request mode abort occur abort request queue error
    cDsmAbortSttAcqErr = 0xA,            ///< DSM request mode abort occur abort completion queue error
    cDsmAbortSttEnd
} DsmAbortStt_t;

/// @brief Queue Pack Description
typedef enum
{
    cDsmPackTypeSq = 0,                    ///<SQ Pack
    cDsmPackTypeCq,                        ///<CQ Pack
    cDsmPackTypeArq,                       ///<Abort Request Queue
    cDsmPackTypeAcq,                       ///<Abort Completion Queue
    cDsmPackTypeEnd
} DsmQueueCategory_t;

/// @brief SQ CQ PACK ID
typedef enum
{
    cDsmSqCqPackId0 = 0,            ///<SQ/CQ Pack ID 0
    cDsmSqCqPackId1,                ///<SQ/CQ Pack ID 1
    cDsmSqCqPackId2,                ///<SQ/CQ Pack ID 2
    cDsmSqCqPackId3,                ///<SQ/CQ Pack ID 3
    cDsmSqCqPackId4,                ///<SQ/CQ Pack ID 4
    cDsmSqCqPackId5,                ///<SQ/CQ Pack ID 5
    cDsmSqCqPackId6,                ///<SQ/CQ Pack ID 6
    cDsmSqCqPackId7,                ///<SQ/CQ Pack ID 7
    cDsmSqCqPackId8,                ///<SQ/CQ Pack ID 8
    cDsmSqCqPackId9,                ///<SQ/CQ Pack ID 9
    cDsmSqCqPackId10,               ///<SQ/CQ Pack ID 10
    cDsmSqCqPackId11,               ///<SQ/CQ Pack ID 11
    cDsmSqCqPackIdEnd
} DsmSqCqPackId_t;

/// @brief QUEUE TYPE
typedef enum
{
    cDsmSqDescripterQueue = 0,       ///<Descriptor queue
    cDsmSqHlbaDataQueue,             ///<Hlba data queue
    cDsmSqAuxDataQueue,              ///<AUX data queue
    cDsmSqEcConfigureQueue,          ///<Ec configure queue
    cDsmCqTrackCompletionQueue,      ///<Track Completion queue
    cDsmCqAuxDataQueue,              ///<Aux data queue
    cDsmCqAdminDataQueue,            ///<Admin Data queue
    cDsmCqNotificationQueue,         ///<Notification queue
    cDsmCqErrorQueue,                ///<Error queue
    cDsmAbortReqQueue,               ///<Abort Request Queue
    cDsmAbortCmplQueue,              ///<Abort Completion Queue
    cDsmQueueTypeEnd
} DsmQueueType_t;

/// @brief Abort bitmap TYPE
typedef enum
{
    cDsmImmediateAbortBitmap = 0,       ///<Immediate Abort Bitmap
    cDsmPendingAbortBitmap,             ///<Pending Abort Bitmap
    cDsmSelectiveAbortBitmap,           ///<Selective Abort Bitmap
    cDsmChBaseAbortBtimapTypeEnd
} DsmChBasedAbortBitmapType_t;

/// @brief DSM queue mode
typedef enum
{
    cDsmQueueUsingPointer = 0,          ///< FW write wr_ptr to increment DSM Queue
    cDsmQueueUsingEntryNum,             ///< FW use entry_inc_num to increment DSM Queue entry number
    cDsmQueueuModeEnd
}DsmQueueMode_t;

/// @brief Abort bitmap TYPE
typedef enum
{
    cDsmLunAbortBitmap = 0,              ///<LUN Abort Bitmap
    cDsmProgramAbortBitmap,              ///<Program Abort Bitmap
    cDsmLunBaseAbortBtimapTypeEnd
} DsmLunBasedAbortBitmapType_t;

/// @brief Abort bitmap access TYPE
typedef enum
{
    cDsmAbortBitmapSet = 0,               ///<Abort Bitmap Set
    cDsmAbortBitmapClear,                 ///<Abort Bitmap Clear
    cDsmAbortBitmapAccTypeEnd
} DsmAbortBitmapAccType_t;

/// @brief ABORT PACK ID
typedef enum
{
    cDsmAbortQid0 = 0,               ///< ABORT Request/Completion Queue id 0
    cDsmAbortQid1,                   ///< ABORT Request/Completion Queue id 1
    cDsmAbortQid2,                   ///< ABORT Request/Completion Queue id 2
    cDsmAbortQid3,                   ///< ABORT Request/Completion Queue id 3
    cDsmAbortQidEnd
} DsmAbortQueueId_t;

/// @brief ABORT Granularity
typedef enum
{
    cDsmAbortDescriptorLevel = 0,    ///< Specify the abort is descriptor level
    cDsmAbortTrackLevel,             ///< Specify the abort is track level
    cDsmAbortLevelEnd
} DsmAbortGranularity_t;

/// @brief SQ QUEUE TYPE
typedef enum
{
    cDsmImmediateAbort = 0,          ///<Immediate Abort Bitmap
    cDsmPendingAbort,                ///<Pending Abort Bitmap
    cDsmSelectiveAbort,              ///<Selective Abort Bitmap
    cDsmLunAbort,                    ///<LUN Abort Bitmap
    cDsmProgramAbort ,               ///<Program Abort Bitmap
    cDsmAbortbimmapTypeEnd
} DsmAbortbitmapType_t;

/// @brief Interaction mode
typedef enum
{
    cDsmInteractionPointer = 0,       ///< Pointer Interaction
    cDsmInteractionCounter,           ///< Counter Interaction
    cDsmInteractionEnd
} DsmInteractionMode_t;

/// @brief Tick Timer Select Type
typedef enum
{
    cDsmTickTimer0 = 0,               ///< FCT Tick Timer 0
    cDsmTickTimer1,                   ///< FCT Tick Timer 1
    cDsmTickTimer2,                   ///< FCT Tick Timer 2
    cDsmTickTimer3,                   ///< FCT Tick Timer 3
    cDsmTickTimer4,                   ///< FCT Tick Timer 4
    cDsmTickTimer5,                   ///< FCT Tick Timer 5
    cDsmTickTimer6,                   ///< FCT Tick Timer 6
    cDsmTickTimer7,                   ///< FCT Tick Timer 7
    cDsmTickTimer8,                   ///< FCT Tick Timer 8
    cDsmTickTimer9,                   ///< FCT Tick Timer 9
    cDsmTickTimer10,                  ///< FCT Tick Timer 10
    cDsmTickTimer11,                  ///< FCT Tick Timer 11
    cDsmTickTimer12,                  ///< FCT Tick Timer 12
    cDsmTickTimer13,                  ///< FCT Tick Timer 13
    cDsmTickTimer14,                  ///< FCT Tick Timer 14
    cDsmTickTimer15,                  ///< FCT Tick Timer 15
    cDsmTickTimerResolution,          ///< FCT Tick Timer Resolution
    cDsmTickTimerEnd
} DsmTickTimerSel_t;

/*  Track Configuration. This indicates the range of track IDs and the maximum number of descriptors in each track
    The following setting are for Bravera SC5:
    * cTrk2048VsDesc4, descriptors: 1 ---  4, track id: 0 --- 2047; FW needs to assign 28672 bytes track memory for legacy track memory mode.
    * cTrk1024VsDesc8, descriptors: 1 ---  8, track id: 0 --- 1023; FW needs to assign 20480 bytes track memory for legacy track memory mode.
    * cTrk512VsDesc16, descriptors: 1 --- 16, track id: 0 --- 511; (default);FW needs to assign 16384 bytes track memory
    * cTrk256VsDesc32, descriptors: 1 --- 32, track id: 0 --- 255; FW needs to assign 14336 bytes track memory
    * cTrk128VsDesc64, descriptors: 1 --- 64, track id: 0 --- 127; FW needs to assign 13312 bytes track memory
    * cTrk64VsDesc128, descriptors: 1 -- 128, track id: 0 --- 63; FW needs to assign 12800 bytes track memory
    * cTrk32VsDesc256, descriptors: 1 -- 256, track id: 0 --- 31; FW needs to assign 12544 bytes track memory
    * cTrk8VsDesc1024, descriptors: 1 - 1024, track id: 0 --- 7; FW needs to assign 12352 bytes track memory
*/
typedef enum
{
    cTrk2048VsDesc4 = 0,          ///<Max Track NUM is 2048,Max Number of FCT Descriptor Per Track is 4
    cTrk1024VsDesc8,              ///<Max Track NUM is 1024,Max Number of FCT Descriptor Per Track is 8
    cTrk512VsDesc16,              ///<Max Track NUM is 512,Max Number of FCT Descriptor Per Track is 16
    cTrk256VsDesc32,              ///<Max Track NUM is 256,Max Number of FCT Descriptor Per Track is 32
    cTrk128VsDesc64,              ///<Max Track NUM is 128,Max Number of FCT Descriptor Per Track is 64
    cTrk64VsDesc128,              ///<Max Track NUM is 64,Max Number of FCT Descriptor Per Track is 128
    cTrk32VsDesc256,              ///<Max Track NUM is 32,Max Number of FCT Descriptor Per Track is 256
    cTrk8VsDesc1024,              ///<Max Track NUM is 8,Max Number of FCT Descriptor Per Track is 1024
    cTrkVsDescEnd
} DsmTrkNumVsDescNum_t;

/// @brief Random Scrambler Seed Generation Format
typedef enum
{
    cRssGenFmtRa = 0,                      ///< Row Address[31:0]
    cRssGenFmtPartialRaPlss,               ///< {Row Address[29:0], PLSS[1:0]}
    cRssGenFmtRaAussIdx,                   ///< {Row Address[31-n:0], AUSS IDX[n-1:0]}
    cRssGenFmtPartialRaPlssAussIdx,        ///< {Row Address[29-n:0], PLSS[1:0], AUSS IDX[n-1:0]}
    cRssGenFmtWholeRaPlss,                 ///< {Row Address[31:0], PLSS[1:0]} Only for 1333B0
    cRssGenFmtPartialRaPlssAussIdx1 = 6,   ///< {RA[31-n:0] + PLSS[1:0], AUSS IDX[n-1:0]} Only for 1333B0
    cRssGenFmtRaEnd
} DsmRssGenFmt_t;

/// @brief Random Scrambler Seed Generation AUSS IDX Length
typedef enum
{
    cAussIdxLen1bit = 0,             ///< Reserve 1 bit for AUSS IDX
    cAussIdxLen2bit,                 ///< Reserve 2 bit for AUSS IDX
    cAussIdxLen3bit,                 ///< Reserve 3 bit for AUSS IDX
    cAussIdxLen4bit,                 ///< Reserve 4 bit for AUSS IDX
    cAussIdxLenEnd
} DsmRssGenAussIdxLen_t;

/// @brief HLBA queue entry size
typedef enum
{
    cDsmHlbaQueueEntrySizeVar = 0, ///< Host LBA data queue size is variable, it depend on the ECU AU format
    cDsmHlbaQueueEntrySize4Bytes,  ///< Host LBA data queue size is 4bytes
    cDsmHlbaQueueEntrySize8Bytes,  ///< Host LBA data queue size is 8bytes
    cDsmHlbaQueueEntrySizeEnd
} DsmHlbaQueueSize_t;

/// @brief AUX queue entry size
typedef enum
{
    cDsmAuxQueueEntrySizeVar = 0, ///< AUX data queue size is variable, it depend on the ECU AU format
    cDsmAuxQueueEntrySize4Bytes,  ///< AUX data queue size is 4bytes
    cDsmAuxQueueEntrySize8Bytes,  ///< AUX data queue size is 8bytes
    cDsmAuxQueueEntrySize12Bytes, ///< AUX data queue size is 12bytes
    cDsmAuxQueueEntrySizeEnd
} DsmAuxQueueSize_t;

/// @brief FCT descriptor Queue
typedef union
{
    uint32_t dw[10];

    struct
    {
        // dw 0
        uint32_t TRACK_ID                                 :11; ///< [10: 0] TRACK ID
        uint32_t RSVD0_DW0                                :5;  ///< [15:11] Reserved
        uint32_t LUN_ID                                   :4;  ///< [19:16] LUN ID
        uint32_t VOL_ID                                   :4;  ///< [23:20] VOLUME ID
        uint32_t DEV_ID                                   :4;  ///< [27:24] DEVICE ID
        uint32_t CH_ID                                    :4;  ///< [31:28] CHANNEL_ID

        // dw 1
        uint32_t DETP                                     :4;  ///< [ 3: 0] Descriptor Type(0:Read  1:Program  2:Erase  4:Admin Read  5:Admin Write  8:Zero Read C:Erase Examine Read  Else:Reserved)
        uint32_t RSVD0_DW1                                :4;  ///< [ 7: 4] Reserved
        uint32_t ISOLATION_SET_ID                         :6;  ///< [13: 8] Isolation Set ID
        uint32_t RSVD1_DW1                                :2;  ///< [15:14] Reserved
        uint32_t HOST_CMD_INDEX                           :10; ///< [25:16] Host CMD Index
        uint32_t RSVD2_DW1                                :6;  ///< [31:26] Reserved

        // dw 2
        uint32_t RSVD0_DW2                                :12; ///< [11:  0] Reserved
        uint32_t DQL                                      :1;  ///< [    12] Descriptor Queue Lock
        uint32_t TSD                                      :1;  ///< [    13] Successful Track Completion Status Disable
        uint32_t LD                                       :1;  ///< [    14] Last Descriptor
        uint32_t FD                                       :1;  ///< [    15] First Descriptor
        uint32_t PRI                                      :1;  ///< [    16] Descriptor Priority
        uint32_t DC                                       :2;  ///< [18: 17] Descriptor Chain(0:No Chain/End of Chain  1:Channel Chain  2:Target Chain  3:LUN Chain)
        uint32_t CAM                                      :1;  ///< [    19] Reserved
        uint32_t RAM                                      :1;  ///< [    20] Random Row Address
        uint32_t SAE                                      :1;  ///< [    21] Selective Abort Enable
        uint32_t RIM                                      :2;  ///< [23: 22] RAID ID Incremental Mode(0:Continue Increment  1:1-Plane Increment  2:2-Plane Increment  3:4-Plane Increment)
        uint32_t NAGD                                     :2;  ///< [25: 24] Number of Additional Generic Data(0:0 Dword  1:1 Dword  2:2 Dwords  3:3 Dwords)
        uint32_t RSVD2_DW2                                :2;  ///< [27: 26] Reserved
        uint32_t RH                                       :1;  ///< [    28] Remote Host Control
        uint32_t ETN                                      :1;  ///< [    29] ECU Transfer Done Notification
        uint32_t ASE                                      :1;  ///< [    30] AU Decoding Status Enable
        uint32_t EC                                       :1;  ///< [    31] Error Correction Configuration Enable

        // dw 3
        uint32_t NUM_PL                                   :4;  ///< [ 3: 0] Number of Plane(0:1plane  1:2planes  2:3planes  3:4planes  4:5planes  5:6planes  6:7planes  7:8planes  Else:Reserved)
        uint32_t RSVD0_DW3                                :2;  ///< [ 5: 4] Reserved
        uint32_t NPLV                                     :2;  ///< [ 7: 6] Number of Page Level(0:1 page level  1:2 page level  2:3 page level  3:4 page level  )
        uint32_t TRANSFER_DATA_SIZE                       :8;  ///< [15: 8] Transfer Data Size(0/1/8:Number of AU  4/5:NAND Admin Data Size  Else:Reserved)
        uint32_t ST_RAID_ID                               :11; ///< [26:16] Start RAID ID
        uint32_t RSVD1_DW3                                :1;  ///< [   27] Reserved
        uint32_t RAID_CMD                                 :4;  ///< [31:28] RAID Command(0:Normal Transfer  2:XOR Transfer  3:XOR Only  4:Parity Out  5:Parity Release  6:XOR Transfer with Parity Out  Else:Invalid Setting)

        // dw 4
        uint32_t RSVD0_DW4                                :12;  ///< [11: 0] Reserved
        uint32_t ST_AUSS_IDX                              :4;   ///< [15:12] Start AU Scrambler Seed Index
        uint32_t PESS                                     :8;   ///< [23:16] Program-Erase Cycle Scrambler Seed
        uint32_t PLSS                                     :8;   ///< [31:24] Page Level Scrambler Seed

        // dw 5-6
        union //ATTR_PACKED
        {
            struct
            {
                uint64_t RSVD0_DW5                        :3;  ///< [ 2: 0] Reserved
                uint64_t HLC                              :1;  ///< [    3] Host LBA Compare Enable
                uint64_t MMH                              :2;  ///< [ 5: 4] Media Metadata Handling Mode
                uint64_t RSVD1_DW5                        :1;  ///< [    6] Reserved
                uint64_t MMC                              :1;  ///< [    7] Media Metadata Compare Enable
                uint64_t HWL                              :1;  ///< [    8] Hardware Linked List Enable
                uint64_t RSVD2_DW5                        :1;  ///< [    9] Reserved
                uint64_t JU                               :1;  ///< [   10] SSD Jump
                uint64_t RSVD3_DW5                        :1;  ///< [   11] Reserved
                uint64_t SEG_SEL                          :4;  ///< [15:12] Segment Select
                uint64_t START_SSD_PT                     :16; ///< [31:16] Start SSD Pointer
                uint64_t ST_AU_ID                         :8;  ///< [39:32] Start AU ID
                uint64_t RSVD4_DW5                        :24; ///< [63:40] Reserved
            } operate;

            uint64_t NAND_ADMIN_DATA;                       ///< [63: 0] Set Parameter
        } descriptorType;

        // dw 7
        uint32_t IT_ID                                    :4;  ///< [ 3: 0] Interleave ID
        uint32_t RSVD0_DW7                                :2;  ///< [ 5: 4] Reserved
        uint32_t ITG                                      :2;  ///< [ 7: 6] Interleave ID Granularity(0:1 Plane  1:2 Planes  2:4 Planes  3:8 Planes )
        uint32_t LI                                       :1;  ///< [    8] LUN Interleave
        uint32_t LAD                                      :1;  ///< [    9] LUN Abort Deactivation
        uint32_t JSE                                      :1;  ///< [   10] Job Execution Status Enable
        uint32_t RSVD1_DW7                                :1;  ///< [   11] Reserved
        uint32_t EEP                                      :3;  ///< [14:12] Exceptional Operation Lookup Table Entry Pointer
        uint32_t RSVD2_DW7                                :1;  ///< [   15] Reserved
        uint32_t AU_FMT                                   :5;  ///< [20:16] AU Format
        uint32_t RSVD3_DW7                                :1;  ///< [   21] Reserved
        uint32_t PCC                                      :2;  ///< [23:22] Power Credit Control(0:No Action  1:Consume  2:Return  3:Consume and Return)
        uint32_t PC_PTR                                   :4;  ///< [27:24] Power Credit Pointer
        uint32_t PW_ADJ                                   :4;  ///< [31:28] Phase Wait Time Adjustment Value

        // dw 8
        uint32_t MICRO_SEQ_PT                             :13; ///< [12: 0] Micro Sequence Pointer
        uint32_t RSVD0_DW8                                :3;  ///< [15:13] Reserved
        uint32_t EE_IMMUNE                                :8;  ///< [23:16] Exceptional Event Immune
        uint32_t EE_ENABLE                                :8;  ///< [31:24] Exceptional Event Enable

        // dw 9
        uint32_t GDS                                      :16; ///< [15: 0] Generic Data Select
        uint32_t COL_ADDR                                 :16; ///< [31:16] Column Address
    } field;
} DsmDescEntryBase_t;
COMPILE_ASSERT((10*4) == sizeof(DsmDescEntryBase_t), "sizeof(DsmDescEntryBase_t) shall be (10 * 4) bytes!");

/// @brief NAND Row Address(s)
typedef uint32_t DsmRowAdress_t;

/// @brief Additional Generic Data
typedef uint32_t DsmAgd_t;

/// @brief FCT SQ Pack AUX DATA Queue
typedef uint32_t DsmSqAuxDataEntryBase_t;

/// @brief FCT SQ Pack AUX DATA Queue
typedef uint32_t DsmHlbaDataEntryBase_t;

//FCT SQ Pack
/// @brief FCT SQ Pack EC Configure Queue
typedef union
{
    uint32_t dw[3];
    struct
    {
        //dw 0
        uint32_t RRT                                      :3;  ///< [ 2: 0] Read Retry Type
        uint32_t RSVD0_DW0                                :1;  ///< [    3] Reserved
        uint32_t IDU                                      :1;  ///< [    4] Descriptor Command ID Usage
        uint32_t DIA                                      :1;  ///< [    5] Deep Retry Initial Accumulation
        uint32_t DBM                                      :1;  ///< [    6] Deep Retry Bin Index Generation Mode
        uint32_t DIE                                      :1;  ///< [    7] Deep Retry In-Line Decoder Enable
        uint32_t AU_EID                                   :3;  ///< [10: 8] AU Execution ID
        uint32_t RSVD1_DW0                                :1;  ///< [   11] Reserved
        uint32_t ST_DREM_IDX                              :3;  ///< [14:12] Start Deep Retry External Memory Index
        uint32_t RSVD2_DW0                                :1;  ///< [   15] Reserved
        uint32_t RR_DCMD_ID                               :13; ///< [28:16] Read Retry Descriptor Command ID
        uint32_t RSVD3_DW0                                :3;  ///< [31:29] Reserved

        //dw 1-2
        union ATTR_PACKED
        {
            struct
            {
                uint64_t BIN_TO_SPLIT                     :48; ///< [47: 0] Bin to Split
                uint64_t SPLIT_FLAG                       : 1; ///< [   48] Split All Flag
                uint64_t RSVD0_DW1                        :15; ///< [63:49] Reserved
            } binIndexAlgorithmMode;
            struct
            {
                uint64_t BIBL                             :4;  ///< [3: 0] Bin Index Bit Location
                uint64_t RSVD0_DW1                        :60; ///< [63:4] Reserved
            } binIndexDirectMode;

            struct
            {
                uint64_t PG_OFFSET                        : 4; ///< [ 3: 0] Page Offset
                uint64_t ASBL                             : 3; ///< [ 6: 4] Aggressor State Bit Location
                uint64_t RSVD0_DW1                        :57; ///< [63: 7] Reserved
            } aggressorState;

            uint64_t RSVD0_DW1;                                ///< [63:0] Reserved
        };

    } field;
} DsmEcConfigureEntry_t;
COMPILE_ASSERT((3*4) == sizeof(DsmEcConfigureEntry_t), "sizeof(DsmEcConfigureEntry_t) shall be (3 * 4) bytes!");

/// @brief SQ Desc TYPE
typedef enum
{
    cDsmDescTypeRead = 0,               ///<Read Type
    cDsmDescTypeWrite,                  ///<Write Type
    cDsmDescTypeErase,                  ///<Erase  Type
    cDsmDescTypeAdminRead = 4,          ///<Admin Read Type
    cDsmDescTypeAdminWrite,             ///<Admin Write Type
    cDsmDescTypeQueueFill = 7,          ///<Queue Fill Type
    cDsmDescTypeZeroRead,               ///<Zero Read Type
    cDsmDescTypeEraseExamineRead = 12,  ///<Erase Examine Read Type
    cDsmDescTypeEnd
} DsmDescType_t;

/// @brief Number of Additional Generic Data
typedef enum
{
    cDsmDescNoAgd = 0,               ///<No Additional Generic Data
    cDsmDesc4Agd,                    ///<4 Additional Generic Data
    cDsmDesc8Agd,                    ///<8 Additional Generic Data
    cDsmDesc12Agd,                   ///<12 Additional Generic Data
} DsmDescNagd_t;

/// @brief RAID ID Incremental Mode
typedef enum
{
    cDsmDescRaidIdContinueIncreMode = 0,              ///< 0 Continue Increment
    cDsmDescRaidId1PlaneIncreMode,                    ///< 1 PlaneIncrement
    cDsmDescRaidId2PlaneIncreMode,                    ///< 2 PlaneIncrement
    cDsmDescRaidId4PlaneIncreMode,                    ///< 4 PlaneIncrement
} DsmDescRaidIdIncreMode_t;

/// @brief Row Address Mode
typedef enum
{
    cDsmDescIncreRowAddrMode = 0,                 ///< Incremental Row Address Mode
    cDsmDescRandomRowAddrMode,                    ///< Random Row Address Mode
} DsmDescRowAddrMode_t;

/// @brief Column Address Mode
typedef enum
{
    cDsmDescSingleColumnAddrMode = 0,             ///< Incremental Column Address Mode
    cDsmDescRandomColumnAddrMode,                 ///< Random Column Address Mode
} DsmDescColumnAddrMode_t;

/// @brief Descriptor Chain
typedef enum
{
    cDsmDescNoChainOrEndChain = 0,              ///< No Chain / End of Chain
    cDsmDescChannelChain,                       ///< Channel Chain
    cDsmDescTargetChain,                        ///< Target Chain
    cDsmDescLunChain,                           ///< Lun Chain
} DsmDescChainType_t;

/// @brief Descriptor Priority
typedef enum
{
    cDsmDescLowPriority = 0,              ///< Descriptor Low Priority
    cDsmDescHighPriority,                 ///< Descriptor High Priority
} DsmDescPriorityMode_t;

/// @brief First Descriptor
typedef enum
{
    cDsmDescNoFristDesc = 0,                 ///<Not the first descriptor in a Track
    cDsmDescFristDesc,                       ///<The first descriptor in a Track
} DsmDescFirstDescConfig_t;

/// @brief Last Descriptor
typedef enum
{
    cDsmDescNoLastDesc = 0,                 ///<Not the Last descriptor in a Track
    cDsmDescLastDesc,                       ///<The Last descriptor in a Track
} DsmDescLastDescConfig_t;

/// @brief RAID Command
typedef enum
{
    cDsmDescRaidNormalXfer = 0,                     ///<Transfer data from the source to the destination without involving any RAID operation
    cDsmDescRaidXorXfer = 2,                        ///<While transferring AU from the source to destination, XOR the transferred AU with the existing RAID Parity of the targeted RAID Stripe to generate a new RAID Parity.
    cDsmDescRaidXorOnly,                            ///<Read the AU from the source and XOR it with the existing RAID Parity of the targeted RAID Stripe to generate a new RAID Parity.
    cDsmDescRaidParityOutWithRelease,               ///<Transfer data (parity) from the targeted RAID Buffer Slot(s) to the destination. for release operation, the hardware deallocates internal resource related to the targeted RAID Stripe after the transfer is completed. The RAID ID that is associated to the RAID Stripe is released.
    cDsmDescRaidParityRelease,                      ///<Deallocate internal resource related to the targeted RAID Stripe. The RAID ID that is associated to the RAID Stripe is released
    cDsmDescRaidXorXferWithParityOutWithRelease,    ///<While transferring data from the source to destination, for release operation, the hardware deallocates internal resource related to the targeted RAID Stripe after the RAID Parity is transferred. The RAID ID that is associated to the RAID Stripe is released
    cDsmDescRaidParityOutWithoutRelease =12,        ///<Transfer data (parity) from the targeted RAID Buffer Slot(s) to the destination. After the transfer is completed, the hardware keeps targeted RAID Buffer Slot(s).the hardware keeps the RAID Buffer Slot that is used by the targeted RAID Stripe. The RAID ID that is associated to the RAID Stripe is not released.
    cDsmDescRaidDualParityOut,                      ///<Transfer the RAID Parity to both source and destination. Once transfer is completed, deallocate internal resource related to the targeted RAID Stripe. The RAID ID that is associated to the RAID Stripe is released
    cDsmDescRaidXorXferWithParityOutWithoutRelease, ///<Transfer data (parity) from the targeted RAID Buffer Slot(s) to the destination.the hardware keeps the RAID Buffer Slot that is used by the targeted RAID Stripe. The RAID ID that is associated to the RAID Stripe is not released
    cDsmDescRaidXorXferWithDualParityOut,           ///<XOR the transferred data and Transfer data (parity) from the targeted RAID Buffer Slot(s) to both source and destination.
} DsmDescRaidCommandType_t;

/// @brief Number of Page Level
typedef enum
{
    cDsmDescNand1PageLevel = 0,                   ///<1 Page Level
    cDsmDescNand2PageLevel,                       ///<2 Page Level
    cDsmDescNand3PageLevel,                       ///<3 Page Level
    cDsmDescNand4PageLevel,                       ///<4 Page Level
} DsmDescNandPageLevelConfig_t;

/// @brief Number of Plane
typedef enum
{
    cDsmDesc1Plane = 0,                    ///<1 Plane
    cDsmDesc2Planes,                       ///<2 Plane
    cDsmDesc3Planes,                       ///<3 Plane
    cDsmDesc4Planes,                       ///<4 Plane
    cDsmDesc5Planes,                       ///<5 Plane
    cDsmDesc6Planes,                       ///<6 Plane
    cDsmDesc7Planes,                       ///<7 Plane
    cDsmDesc8Planes,                       ///<8 Plane
} DsmDescNumberPlaneConfig_t;

/// @brief Power Credit Control
typedef enum
{
    cDsmDescPowerCreditNoActionMode = 0,                    ///<Power Credit NoAction Mode
    cDsmDescPowerCreditConsumeMode,                         ///<Power Credit Consume Mode
    cDsmDescPowerCreditReturnMode,                          ///<Power Credit Return Mode
    cDsmDescPowerCreditConsumeAndReturnMode,                ///<Power Credit Consume And Return Mode
} DsmDescPowerCreditControlMode_t;

/// @brief Interleave ID Granularity
typedef enum
{
    cDsmDesc1PlaneInterLeaveGranule = 0,               ///<1 Plane Interleave Id Granularity
    cDsmDesc2PlaneInterLeaveGranule,                   ///<2 Plane Interleave Id Granularity
    cDsmDesc4PlaneInterLeaveGranule,                   ///<3 Plane Interleave Id Granularity
    cDsmDesc8PlaneInterLeaveGranule,                   ///<4 Plane Interleave Id Granularity
} DsmDescInterleaveIdGranularityCongfig_t;

/// @brief HW Module ID used in Error Queue entry
typedef enum
{
    cDsmErrorMidSdm = 0,                                ///< FCT Descriptor Manager (DSM) – Stimulate Descriptor Manager
    cDsmErrorMidCsm,                                    ///< FCT Descriptor Manager (DSM) – Completion Status Manager
    cDsmErrorMidNfid = 4,                               ///< NFID
    cDsmErrorMidEncoder = 8,                            ///< ECU - Encoder
    cDsmErrorMidDecoder = 0xC,                          ///< ECU - Decoder
} DsmErrorMid_t;

/// @brief DSM ATT Set Size
typedef enum
{
    cDsmAimAttSet1AuPerSlot = 0,                        ///< Each ATT slot contain 1 AUs for each ATT entry
    cDsmAimAttSet2AuPerSlot,                            ///< Each ATT slot contain 2 AUs for each ATT entry
    cDsmAimAttSet4AuPerSlot,                            ///< Each ATT slot contain 4 AUs for each ATT entry
    cDsmAimAttSet8AuPerSlot,                            ///< Each ATT slot contain 8 AUs for each ATT entry
    cDsmAimAttSet16AuPerSlot,                           ///< Each ATT slot contain 16 AUs for each ATT entry
    cDsmAimAttSet32AuPerSlot,                           ///< Each ATT slot contain 32 AUs for each ATT entry
    cDsmAimAttSet64AuPerSlot,                           ///< Each ATT slot contain 64 AUs for each ATT entry
    cDsmAimAttSetEnd,
} DsmAimAttSetSize_t;

//FCT CQ Pack
/// @brief FCT CQ Pack Track completion queue
typedef union
{
    uint32_t dw;
    struct
    {
        uint32_t TRACK_ID                                 :11; ///< [10: 0] Track ID
        uint32_t RSVD0_DW0                                :4;  ///< [14:11] Reserved
        uint32_t PHASE_BIT                                :1;  ///< [   15] Phase Bit
        uint32_t RSVD1_DW0                                :12; ///< [27:16] Reserved
        uint32_t TRK_STATUS                               :4;  ///< [31:28] Track Status
    } field;
} DsmTrackCompletionEntry_t;
COMPILE_ASSERT(4 == sizeof(DsmTrackCompletionEntry_t), "sizeof(DsmTrackCompletionEntry_t) shall be (2 * 4) bytes!");

/// @brief FCT CQ Pack Track AUX DATA queue
typedef union
{
    uint32_t dw[3];
    struct
    {
        //dw 0
        uint32_t DCMD_ID                                  :13; ///< [12: 0] Descriptor Command ID
        uint32_t RSVD0_DW0                                :2;  ///< [14:13] Reserved
        uint32_t PHASE_BIT                                :1;  ///< [   15] Phase Bit
        uint32_t AU_ID                                    :8;  ///< [23:16] AU ID
        uint32_t RSVD1_DW0                                :8;  ///< [31:24] Reserved

        //dw 1
        uint32_t AUX_DATA[2];                                     ///< Auxiliary Data
    } field;
} DsmCqAuxDataEntryBase_t;
COMPILE_ASSERT((3 * 4) == sizeof(DsmCqAuxDataEntryBase_t), "sizeof(DsmCqAuxDataEntryBase_t) shall be (3 * 4) bytes!");

typedef uint32_t DsmCqAuxDataEntryVar_t;

/// @brief FCT CQ Pack Track Admin DATA queue
typedef union
{
    uint32_t dw[3];
    struct
    {
        //dw 0
        uint32_t DCMD_ID                                  :13; ///< [12: 0] Descriptor Command ID
        uint32_t RSVD0_DW0                                :2;  ///< [14:13] Reserved
        uint32_t PHASE_BIT                                :1;  ///< [   15] Phase Bit
        uint32_t RSVD1_DW0                                :16; ///< [31:16] Reserved

        //dw 1-2
        uint32_t ADMIN_DATA[2];                                 ///< NAND Admin Data
    } field;
} DsmCqAdminDataEntry_t;
COMPILE_ASSERT((3 * 4) == sizeof(DsmCqAdminDataEntry_t), "sizeof(DsmCqAdminDataEntry_t) shall be (3 * 4) bytes!");

/// @brief FCT CQ Pack Notification queue
typedef union
{
    uint32_t dw[4];
    struct
    {
        //dw 0
        struct
        {
            uint32_t DCMD_ID                              :13; ///< [12: 0] Descriptor Command ID
            uint32_t RSVD0                                : 2; ///< [14:13] Reserved
            uint32_t PHASE_BIT                            : 1; ///< [15] Phase Bit
            uint32_t LUN_ID                               : 4; ///< [19:16] LUN ID
            uint32_t VOL_ID                               : 4; ///< [23:20] Volume ID
            uint32_t DEV_ID                               : 4; ///< [27:24] Device ID
            uint32_t CH_ID                                : 4; ///< [31:28] Channel ID
        } dw0;

        // dw 1
        union
        {
            struct
            {
                uint32_t NOTI_CODE                        :4;  ///< [ 3: 0] Notification Code
                                                               ///< 0h:ECU AU Decoding Status
                uint32_t DPE                              :2;  ///< [ 5: 4] Data Path Error Detected
                uint32_t EOL                              :1;  ///< [    6] Error Over-Limit
                uint32_t EP                               :1;  ///< [    7] Erase Page
                uint32_t CW0_IDEC_INVOLVE                 :1;  ///< [    8] Codeword 0 Inline Decoder involved
                uint32_t CW0_IDEC_RESULT                  :1;  ///< [    9] Codeword 0 Inline Decoder Result
                uint32_t CW0_IDEC_ABORT                   :1;  ///< [   10] Codeword 0 Inline Decoder Abort
                uint32_t RSVD1                            :1;  ///< [   11] Reserved
                uint32_t CW0_RDEC_INVOLVE                 :1;  ///< [   12] Codeword 0 Retry Decoder involved
                uint32_t CW0_RDEC_RESULT                  :1;  ///< [   13] Codeword 0 Retry Decoder Result
                uint32_t RSVD2                            :2;  ///< [15:14] Reserved
                uint32_t CW1_IDEC_INVOLVE                 :1;  ///< [   16] Codeword 1 Inline Decoder involved
                uint32_t CW1_IDEC_RESULT                  :1;  ///< [   17] Codeword 1 Inline Decoder Result
                uint32_t CW1_IDEC_ABORT                   :1;  ///< [   18] Codeword 1 Inline Decoder Abort
                uint32_t RSVD3                            :1;  ///< [   19] Reserved
                uint32_t CW1_RDEC_INVOLVE                 :1;  ///< [   20] Codeword 1 Retry Decoder involved
                uint32_t CW1_RDEC_RESULT                  :1;  ///< [   21] Codeword 1 Retry Decoder Result
                uint32_t RSVD4                            :2;  ///< [23:22] Reserved
                uint32_t AU_ID                            :8;  ///< [31:24] AU ID
            } auDecStt; //NOTI_CODE = 0h (ECU  AU Decoding Status)
            struct
            {
                uint32_t NOTI_CODE                        :4;  ///< [ 3: 0] Notification Code
                                                               ///< 1h:ECU  Data Transfer Done
                                                               ///< 4h:NIFD  Job Execution Status
                                                               ///< 6h:NFID  Micro Sequence Notification
                                                               ///< 8h:DSM – Skipped FIFO Statistic Notifications
                uint32_t RSVD5                            :28; ///< [31: 4] Reserved
            } common;
        } dw1;
        //dw 2-3
        union
        {
            struct
            {
                uint32_t DE_ASSERT_ERR_CNT                 :11; ///< [10: 0] De-asserted Error Count
                uint32_t RSVD6                             : 5; ///< [15:11] Reserved
                uint32_t ASSERT_ERR_CNT                    :11; ///< [26:16] Asserted Error Count
                uint32_t RSVD7                             : 5; ///< [31:27] Reserved
                uint32_t ROW_ADDR;                              ///< [31: 0] Row Address
            } auDecStt; //NOTI_CODE=0h(ECU  AU Decoding Status)
            struct
            {
                uint32_t RSVD8[2];                              ///< [63: 0] Reserved
            } progDataXferDone; //NOTI_CODE=1h(ECU  Program Data Transfer Done)

            struct
            {
                uint32_t STATUS_CHK_HISTORY                : 8; ///< [ 7: 0] Status Check History
                uint32_t RSVD9                             : 8; ///< [15: 8] Reserved
                uint32_t NAND_STAUTS                       : 8; ///< [23:16] NAND Status
                uint32_t EXCEPT_EVENT_HISTORY              : 8; ///< [31:24] Exceptional Event History
                uint32_t SPH                               : 6; ///< [ 5: 0] Status Polling Time
                uint32_t RSVD10                            :10; ///< [15: 6] Reserved
                uint32_t SUSPENDED_CNT                     : 8; ///< [23:16] Suspended Count
                uint32_t RSVD11                            : 8; ///< [31:24] Reserved
            } jobExeStt; //NOTI_CODE=4h(NFID  Job Execution Status)
            struct
            {
                uint32_t CUR_PHASE_PTR                     :13; ///< [12: 0] Current Phase Pointer
                uint32_t EXE                               : 2; ///< [14:13] Executed
                uint32_t MM                                : 1; ///< [   15] Manual Mode
                uint32_t LJP_ID                            : 4; ///< [19:16] LJP ID
                uint32_t RSVD12                            : 4; ///< [23:20] Reserved
                uint32_t EXT_STT                           : 8; ///< [31:24] Execution State
                uint32_t TIME_STAMP                        :16; ///< [15: 0] Time Stamp
                uint32_t JOB_INDEX                         : 8; ///< [23:16] Job Index
                uint32_t USEQ_MSG                          : 8; ///< [31:24] Micro Sequence Message
            } msNoti; //NOTI_CODE=6h(NFID  Micro Sequence Notification)
            struct
            {
                uint32_t TOTAL_CNT                         : 8; ///< [7 : 0] Total Count
                uint32_t RSVD13                            : 8; ///< [15: 8] Reserved
                uint32_t LUN_CNT                           : 8; ///< [23:16] LUN Count
                uint32_t RSVD14                            : 8; ///< [31:24] Reserved
                uint32_t RSVD15;                                ///< [31: 0] Reserved
            } skipFifoStatisticNoti; //NOTI_CODE=8h(DSM – Skipped FIFO Statistic Notification)
            struct
            {
                uint32_t RSVD16[2];                              ///< [63: 0] Reserved
            } aimDeallocNoti; //NOTI Code=9h(DSM – AIM Deallocation Notification)
        } dw2to3;
    };
} DsmNotiEntry_t;
COMPILE_ASSERT((4 * 4) == sizeof(DsmNotiEntry_t), "sizeof(DsmNotiEntry_t) shall be (4 * 4) bytes!");

typedef union
{
    uint32_t dw[3];
    struct
    {
        uint32_t STT_CHK_HIST                               :8;         ///< [ 7: 0] Status Check History, 0h=Succeed, 1h=Failure
        uint32_t RSVD0                                      :8;         ///< [15: 8] Reserved
        uint32_t NAND_STT                                   :8;         ///< [23:16] NAND Status
        uint32_t EXCEPT_EVENT_HIST                          :8;         ///< [31:24] Exceptional Event History.
                                                                        ///< Bit0 = Cache Read
                                                                        ///< Bit1 = Erase Suspend
                                                                        ///< Bit2 = Interleave Plane Read
                                                                        ///< Bit3 = Erase Background Read
                                                                        ///< Bit4 = Data-In Suspend
                                                                        ///< Bit7 = Program Suspend
                                                                        ///< Else = Reserved
        uint32_t SPH                                        :6;         ///< [ 5: 0] Status Polling History
        uint32_t RSVD1                                      :10;        ///< [15: 6] Reserved
        uint32_t SUSPEND_CNT                                :8;         ///< [23:16]Suspended Count
        uint32_t RSVD2                                      :8;         ///< [31:24] Reserved
        uint32_t RSVD3;                                                 ///< [31: 0] Reserved
    } nandSttFail; //ERC=STC=4h, NAND Status Failure
    struct
    {
        uint32_t CUR_PHASE_PTR                              :13;        ///< [12: 0] Current Phase Pointer
        uint32_t EXE                                        :2;         ///< [14:13] The Phase pointed by CUR_PHASE_PTR is executed or not
        uint32_t MM                                         :1;         ///< [   15] Manual Mode, 0h = Doesn’t enter Manual Mode, 1h = Enters Manual Mode
        uint32_t LJP_ID                                     :4;         ///< [19:16] LUN Job Processor ID
        uint32_t NRST                                       :3;         ///< [22:20] NAND Reset
                                                                        ///< 0h NAND reset is not performed
                                                                        ///< 1h NAND reset is performed and completed
                                                                        ///< 3h NAND reset is performed but failed due to NAND issue.
                                                                        ///< 4h NAND reset is performed but failed due to Job Memory Error
                                                                        ///< 5h NAND reset is performed but failed due to Operation Memory Error
                                                                        ///< 6h NAND reset is performed but failed due to Bus Control Table parity error
                                                                        ///< Else Reserved
        uint32_t PPL                                        :1;         ///< [   23] Phase Processor Lock
        uint32_t EXE_STATE                                  :8;         ///< [31:24] Execution State
                                                                        ///< Bit 0 = Cache Read
                                                                        ///< Bit 1 = Erase Suspend
                                                                        ///< Bit 2 = Interleave Plane Read
                                                                        ///< Bit 3 = Erase Background Read
                                                                        ///< Bit 4 = Data-In Suspend
                                                                        ///< Bit 7 = Program Suspend
                                                                        ///< Else = Reserved
        uint32_t ACCESS_ADDR                                :20;        ///< [19: 0] Access Address
        uint32_t RSVD4                                      :12;        ///< [31:20] Reserved
        uint32_t ACCESS_DATA;                                           ///< [31: 0] Access Data
    } memErr; //ERC=STC=5h, Memory Error

    struct
    {
        uint32_t CUR_PHASE_PTR                              :13;        ///< [12: 0] Current Phase Pointer
        uint32_t EXE                                        :2;         ///< [14:13] The Phase pointed by CUR_PHASE_PTR is executed or not
        uint32_t MM                                         :1;         ///< [   15] Manual Mode, 0h = Doesn’t enter Manual Mode, 1h = Enters Manual Mode
        uint32_t LJP_ID                                     :4;         ///< [19:16] LUN Job Processor ID
        uint32_t NRST                                       :3;         ///< [22:20] NAND Reset
                                                                        ///< 0h NAND reset is not performed
                                                                        ///< 1h NAND reset is performed and completed
                                                                        ///< 3h NAND reset is performed but failed due to NAND issue.
                                                                        ///< 4h NAND reset is performed but failed due to Job Memory Error
                                                                        ///< 5h NAND reset is performed but failed due to Operation Memory Error
                                                                        ///< 6h NAND reset is performed but failed due to Bus Control Table parity error
                                                                        ///< Else Reserved
        uint32_t PPL                                        :1;         ///< [   23] Phase Processor Lock
        uint32_t EXE_STATE                                  :8;         ///< [31:24] Execution State
                                                                        ///< Bit 0 = Cache Read
                                                                        ///< Bit 1 = Erase Suspend
                                                                        ///< Bit 2 = Interleave Plane Read
                                                                        ///< Bit 3 = Erase Background Read
                                                                        ///< Bit 4 = Data-In Suspend
                                                                        ///< Bit 7 = Program Suspend
                                                                        ///< Else = Reserved
        uint32_t RSVD5[2];                                              ///< Reserved
    } dataPathErr; //ERC=STC=6h, Data Path Error

    struct
    {
        uint32_t CUR_PHASE_PTR                              :13;        ///< [12: 0] Current Phase Pointer
        uint32_t EXE                                        :2;         ///< [14:13] The Phase pointed by CUR_PHASE_PTR is executed or not
        uint32_t MM                                         :1;         ///< [   15] Manual Mode, 0h = Doesn’t enter Manual Mode, 1h = Enters Manual Mode
        uint32_t LJP_ID                                     :4;         ///< [19:16] LUN Job Processor ID
        uint32_t NRST                                       :3;         ///< [22:20] NAND Reset
                                                                        ///< 0h NAND reset is not performed
                                                                        ///< 1h NAND reset is performed and completed
                                                                        ///< 3h NAND reset is performed but failed due to NAND issue.
                                                                        ///< 4h NAND reset is performed but failed due to Job Memory Error
                                                                        ///< 5h NAND reset is performed but failed due to Operation Memory Error
                                                                        ///< 6h NAND reset is performed but failed due to Bus Control Table parity error
                                                                        ///< Else Reserved
        uint32_t PPL                                        :1;         ///< [   23] Phase Processor Lock
        uint32_t EXE_STATE                                  :8;         ///< [31:24] Execution State
                                                                        ///< Bit 0 = Cache Read
                                                                        ///< Bit 1 = Erase Suspend
                                                                        ///< Bit 2 = Interleave Plane Read
                                                                        ///< Bit 3 = Erase Background Read
                                                                        ///< Bit 4 = Data-In Suspend
                                                                        ///< Bit 7 = Program Suspend
                                                                        ///< Else = Reserved
        uint32_t RSVD6[2];                                              ///< Reserved
    } aborted; //ERC=STC=8h, Aborted

    struct
    {
        uint32_t asyncSttMsg[3];                                        ///< The definition of this field depends on the Asynchronous Status Message Code field
    } asyncErr;
} NfidJobSttMsg_t;
COMPILE_ASSERT((3 * 4) == sizeof(NfidJobSttMsg_t), "sizeof(NfidJobSttMsg_t) shall be (3 * 4) bytes!");

typedef union
{
    uint32_t dw[4];

    struct
    {
        uint32_t ACCESS_ADDR                                :20;        ///< [19: 0] Access Address
        uint32_t RSVE0                                      :2;         ///< [21:20] Reserved
        uint32_t DTI                                        :1;         ///< [   22] Data Transfer Initiated
        uint32_t IAI                                        :1;         ///< [   23] Invalid AU ID
        uint32_t AU_ID                                      :8;         ///< [31:24] AU ID
        uint32_t ACCESS_DATA[2];                                        ///< Access Data
        uint32_t RSVD1;                                                 ///< Reserved
    } memErr; //ERC=STC=5h, Memory Error

    union
    {
        struct
        {
            uint32_t EST                                    :4;         ///< [ 3: 0] Error Source Type
                                                                        ///< 0h = Media Metadata – Internal Buffer Error
                                                                        ///< 1h = Media Metadata – Checking Failure
                                                                        ///< 4h = Host User Data – Internal Buffer Error
                                                                        ///< 5h = Host User Data – Checking Failure
                                                                        ///< Else = Reserved

            uint32_t RSVD2                                  :4;         ///< [ 7: 4] Reserved
            uint32_t HU_INDEX                               :6;         ///< [13: 8] Host User Data Index
            uint32_t RSVD3                                  :7;         ///< [20:14] Reserved
            uint32_t IES                                    :1;         ///< [   21] Invalid Error Syndrome
            uint32_t DTI                                    :1;         ///< [   22] Data Transfer Initiated
            uint32_t IAI                                    :1;         ///< [   23] Invalid AU ID
            uint32_t AU_ID                                  :8;         ///< [31:24] AU ID
            uint32_t ERR_SYNDROME[3];                                   ///< Error Syndrome
        } mpecc; //ERCA=STCA=1h, MPECC

        /*
        1. ERCA=STCA=0h (Media Metadata)
            EST:
            - 0h = Internal Buffer Error
            - Else = Reserved
        2. ERCA=STCA=2h (Host LBA)
            EST:
            - 0h = Internal Buffer Error
            - 1h = Comparison Failure
            - Else = Reserved
        3. ERCA=STCA=3h (Scrambler), 4h (Media CRC)
            EST:
            - 1h = Data Path Protection Error
            - Else = Reserved
        4. ERCA=STCA=5h (RAID)
            EST:
            - 0h = Internal AXI Buffer Error
            - 1h = Internal RAID Buffer – CRC Error
            - 5h = External RAID Buffer – CRC Error
            - 6h = External RAID Buffer – AXI Read Error
            - 7h = External RAID Buffer – AXI Write Error
            - Else = Reserved
        5. ERCA=STCA=6h (LDPC)
            EST:
            - 0h = Internal Buffer Error
            - 1h = Code Memory
            - Else = Reserved
        6. ERCA=STCA=8h (Data DMA)
            - 0h = Internal AXI Buffer Error
            - 2h = AXI Read Error
            - Else = Reserved
        7. ERCA=STCA=Bh (SSD Entry)
            - 0h = Internal Buffer Error
            - 1h = Invalid SSD Address – AIM Error
            - 2h = Invalid SSD Address – SSD Corruption
            - 3h = Invalid SSD Address – Segment Error
            - 4h = Invalid SSD Address – SSD Shortage
            - Else = Reserved
        */
        struct
        {
            uint32_t EST                                    :4;         ///< [ 3: 0] Error Source Type, 0h = Internal Buffer Error, Else = Reserved
            uint32_t RSVD4                                  :18;        ///< [21: 4] Reserved
            uint32_t DTI                                    :1;         ///< [   22] Data Transfer Initiated
            uint32_t IAI                                    :1;         ///< [   23] Invalid AU ID
            uint32_t AU_ID                                  :8;         ///< [31:24] AU ID
            uint32_t RSVD5[3];                                          ///< Reserved
        } other; //STCA=0h(Media Metadata), 2h(Host LBA), 3h(Scrambler), 4h(Media CRC), 5h(RAID), 6h(LDPC), 8h(DMA Data), Bh(SSD Entry)
    } dataPathErr; //ERC=STC=6h, Data Path Error

    struct
    {
        uint32_t RSVD6                                      :23;        ///< [22: 0] Reserved
        uint32_t IAI                                        :1;         ///< [   23] Invalid AU ID
        uint32_t AU_ID                                      :8;         ///< [31:24] AU ID
        uint32_t RSVD7[3];                                              ///< Reserved
    } aborted; //ERC=STC=8h, Aborted
} EcuEncSttMsg_t;
COMPILE_ASSERT((4 * 4) == sizeof(EcuEncSttMsg_t), "sizeof(EcuEncSttMsg_t) shall be (4 * 4) bytes!");

typedef union
{
    uint32_t dw[3];
    struct
    {
        uint32_t DRE                                        :1;         ///< [    0] Deep Retry Transfer Error
                                                                        ///< 0h = Data is transferred successfully
                                                                        ///< 1h = Data is corrupted during the transfer
        uint32_t RSVD0                                      :3;         ///< [ 3: 1] Reserved
        uint32_t DPE                                        :2;         ///< [ 4: 5] Data Path Error Detected
                                                                        ///< 0h = No Error
                                                                        ///< 1h = BDS Memory Error
                                                                        ///< 2h = BDS AXI Read Error
                                                                        ///< 3h = LDPC Decoder Internal Buffer Error
        uint32_t OLI                                        :1;         ///< [    6] Over-Limit Indicator
                                                                        ///< Syndrome Over-Limit (SOL)
                                                                        ///< Error Over-Limit (EOL)
        uint32_t EP                                         :1;         ///< [    7] Erase Page
                                                                        ///< 0h = Not from an erase page
                                                                        ///< 1h = From an erase page
        uint32_t CW0_STT_FLAG                               :8;         ///< [15: 8] Codeword 0 Status Flag
                                                                        ///< bit8 = In-Line Decoder Involved
                                                                        ///< bit9 = In-Line Decoder Result
                                                                        ///< bit10 = In-Line Decoder Abort
                                                                        ///< bit11 = Reserved
                                                                        ///< bit12 = Retry Decoder Involved
                                                                        ///< bit13 = Retry Decoder Result
                                                                        ///< bit14 = Retry Decoder Abort
                                                                        ///< bit15 = Reserved
        uint32_t CW1_STT_FLAG                               :8;         ///< [23:16] Codeword 1 Status Flag, the bit defination is the same as CW0_STT_FLAG, this filed is invalid if the AU only contains 1 codeword
        uint32_t AU_ID                                      :8;         ///< [31:24] AU ID
        uint32_t DE_ASSERT_ERR_CNT_SYND_W                   :11;        ///< [10: 0] De-asserted Error Count / Syndrome Weight
        uint32_t RSVD1                                      :5;         ///< [15:11] Reserved
        uint32_t ASSERT_ERR_CNT_S_VALUE                     :11;        ///< [26:16] Asserted Error Count / S-Value
        uint32_t RSVD2                                      :5;         ///< [31:27] Reserved
        uint32_t ROW_ADDR;                                              ///< [31: 0] Row Address
    } decFail; //ERC=STC=4h, Decoding Failure

    struct
    {
        uint32_t ACCESS_ADDR                                :20;        ///< [19: 0] Access Address
        uint32_t RSVD3                                      :2;         ///< [21:20] Reserved
        uint32_t DTI                                        :1;         ///< [   22] Data Transfer Initiated
        uint32_t IAI                                        :1;         ///< [   23] Invalid AU ID
        uint32_t AU_ID                                      :8;         ///< [31:24] AU ID
        uint32_t ACCESS_DATA[2];                                        ///< Acess data
    } memErr; //ERC=STC=5h, Memory Error

    union
    {
        struct
        {
            uint32_t EST                                    :4;         ///< [ 3: 0] Error Source Type
                                                                        ///< 1h = Media Metadata – Checking Failure
                                                                        ///< 4h = Media User Data – Internal Buffer Error
                                                                        ///< 5h = Media User Data – Checking Failure
                                                                        ///< Else = Reserved
            uint32_t RSVD4                                  :3;         ///< [ 6: 4] Reserved
            uint32_t EP                                     :1;         ///< [    7] Erase Page
                                                                        ///< 0h = Not from an erase page
                                                                        ///< 1h = From an erase page
            uint32_t DPE                                    :2;         ///< [ 9: 8] Reserved
                                                                        ///< 0h = No Error
                                                                        ///< 1h = BDS Memory Error
                                                                        ///< 2h = BDS AXI Read Error
                                                                        ///< 3h = LDPC Decoder Internal Buffer Error
            uint32_t RSVD5                                  :12;        ///< [21:10] Reserved
            uint32_t DTI                                    :1;         ///< [   22] Data Transfer Initiated
            uint32_t IAI                                    :1;         ///< [   23] Invalid AU ID
            uint32_t AU_ID                                  :8;         ///< [31:24] AU ID
            uint32_t RSVD6[2];                                          ///< Reserved
        } mediaCrc; //STCA=4h(Media CRC)
        struct
        {
            uint32_t EST                                    :4;         ///< [ 3: 0] Error Source Type, 2h = Deposit Error, Else = Reserved
            uint32_t RSVD7                                  :4;         ///< [ 7: 4] Reserved
            uint32_t HCMD_ID                                :10;        ///< [17: 8] Host Command Index
            uint32_t RSVD8                                  :4;         ///< [21:18] Reserved
            uint32_t DTI                                    :1;         ///< [   22] Data Transfer Initiated
            uint32_t IAI                                    :1;         ///< [   23] Invalid AU ID
            uint32_t AU_ID                                  :8;         ///< [31:24] AU ID
            uint32_t RSVD9[2];                                          ///< Reserved
        } hwll; //STCA=Ah(Hardware Linked List)
        struct
        {
            uint32_t EST                                    :4;         ///< [ 3: 0] Error Source Type
                                                                        ///< 2h = Before Decoding
                                                                        ///< 3h = After Decoding
                                                                        ///< 5h = After Data Transfer
                                                                        ///< Ch = Before Completion
                                                                        ///< Fh = Reporting
                                                                        ///< Else = Reserved
            uint32_t RSVD10                                 :4;         ///< [ 7: 4] Reserved
            uint32_t TAG_ID                                 :5;         ///< [12: 8] Host Command Index
            uint32_t RSVD11                                 :9;         ///< [21:13] Reserved
            uint32_t DTI                                    :1;         ///< [   22] Data Transfer Initiated
            uint32_t IAI                                    :1;         ///< [   23] Invalid AU ID
            uint32_t AU_ID                                  :8;         ///< [31:24] AU ID
            uint32_t RSVD12[2];                                         ///< Reserved
        } tagMem; //STCA=Ch(Tag Memory)

        /*
        1. ERCA=STCA=0h (Media Metadata)
            EST:
            - 0h = Internal Buffer Error
            - 1h = Comparison Failure
            - 3h = AU Information Memory – AXI Write Error
            - Else = Reserved
        2. ERCA=STCA=1h (MPECC)
            - 4h = Host User Data – Internal Buffer Error
            - Else = Reserved
        3. ERCA=STCA=2h (Host LBA)
            EST:
            - 0h = Internal Buffer Error
            - Else = Reserved
        4. ERCA=STCA=3h (Scrambler)
            EST:
            - 1h = Data Path Protection Error
            - Else = Reserved
        5. ERCA=STCA=5h (RAID)
            EST:
            - 0h = Internal AXI Buffer Error
            - 1h = Internal RAID Buffer – CRC Error
            - 5h = External RAID Buffer – CRC Error
            - 6h = External RAID Buffer – AXI Read Error
            - 7h = External RAID Buffer – AXI Write Error
            - Else = Reserved
        6. ERCA=STCA=6h (LDPC)
            EST:
            - 1h = Code Memory
            - Else = Reserved
        7. ERCA=STCA=7h (LLR GEN)
            - 3h = AXI Write Error
            - Else = Reserved
        8. ERCA=STCA=8h (Data DMA)
            - 0h = Internal AXI Buffer Error
            - 3h = AXI Write Error
            - Else = Reserved
        9. ERCA=STCA=9h (BDS)
            - 8h = Export – AXI Write Error
            - Ch = Private Resource – Max Violation
            - Else = Reserved
        10. ERCA=STCA=Bh (SSD Entry)
            - 0h = Internal Buffer Error
            - 1h = Invalid SSD Address – AIM Error
            - 2h = Invalid SSD Address – SSD Corruption
            - 3h = Invalid SSD Address – Segment Error
            - 4h = Invalid SSD Address – SSD Shortage
            - Else = Reserved
        */
        struct
        {
            uint32_t EST                                    :4;         ///< [ 3: 0] Error Source Type, 0h = Internal Buffer Error, Else = Reserved
            uint32_t RSVD4                                  :18;        ///< [21: 4] Reserved
            uint32_t DTI                                    :1;         ///< [   22] Data Transfer Initiated
            uint32_t IAI                                    :1;         ///< [   23] Invalid AU ID
            uint32_t AU_ID                                  :8;         ///< [31:24] AU ID
            uint32_t RSVD13[2];                                         ///< Reserved
        } other; //STCA=0h(Media Metadata), 1h(MPECC), 2h(Host LBA), 3h(Scrambler), 5h(RAID), 6h(LDPC), 7h(LLR GEN), 8h(DMA Data), 9h(BDS), Bh(SSD Entry)
    } dataPathErr; //ERC=STC=6h, Data Path Error
    struct
    {
        uint32_t RSVD14                                     :23;        ///< [22: 0] Reserved
        uint32_t IAI                                        :1;         ///< [   23] Invalid AU ID
        uint32_t AU_ID                                      :8;         ///< [31:24] AU ID
        uint32_t RSVD15[2];                                             ///< Reserved
    } aborted; //ERC=STC=8h, Aborted
} EcuDecSttMsg_t;
COMPILE_ASSERT((3 * 4) == sizeof(EcuDecSttMsg_t), "sizeof(EcuDecSttMsg_t) shall be (3 * 4) bytes!");

/// @brief FCT CQ Pack Error queue
typedef union
{
    uint32_t dw[6];
    struct
    {
        //dw 0
        union
        {
            struct
            {
                uint32_t RSVD0                                    :15;  ///< [14: 0] Reserved
                uint32_t PHASE_BIT                                : 1;  ///< [   15] Phase Bit
                uint32_t RSVD1                                    :16;  ///< [31:16] Reserved
            } asyncErr; //ERC=7h
            struct                                                     ///< Status Code = Others
            {
                uint32_t DCMD_ID                                  :13; ///< [12: 0] Descriptor Command ID
                uint32_t RSVD2                                    :2;  ///< [14:13] Reserved
                uint32_t PHASE_BIT                                :1;  ///< [   15] Phase Bit
                uint32_t LUN_ID                                   :4;  ///< [19:16] LUN ID
                uint32_t VOL_ID                                   :4;  ///< [23:20] Volume ID
                uint32_t DEV_ID                                   :4;  ///< [27:24] Device ID
                uint32_t CH_ID                                    :4;  ///< [31:28] Channel ID
            } syncErr; //ERC!=7h
        } dw0;

        //dw 1
        union
        {
            struct
            {
                uint32_t ERC                                        :4;     ///< [ 3: 0] Error Code
                uint32_t ERCA                                       :4;     ///< [ 7: 4] Error Code Appendix
                uint32_t MID                                        :4;     ///< [11: 8] Module ID
                uint32_t ERR_MSG0                                   :17;    ///< [28:12] Error Message 0
                uint32_t RF                                         :1;     ///< [29] Resource Release Flag
                uint32_t DF                                         :1;     ///< [30] Descriptor Command ID Flag
                uint32_t RFC                                        :1;     ///< [31] RAID Flow Corruption
            } common;
            union
            {
                struct
                {
                    uint32_t ERC                                        :4;   ///< [ 3: 0] Error Code
                    uint32_t ERCA                                       :4;   ///< [ 7: 4] Error Code Appendix
                    uint32_t MID                                        :4;   ///< [11: 8] Module ID
                    uint32_t ASYNC_STT_MSG_CODE                         :8;   ///< [19:12] Asynchronous Status Message Code
                    uint32_t NUM_OF_REMAINING_AU                        :8;   ///< [27:20] Number of remaining AU
                    uint32_t RSVD3                                      :1;   ///< [28] Reserved
                    uint32_t RF                                         :1;   ///< [29] Resource Release Flag
                    uint32_t DF                                         :1;   ///< [30] Descriptor Command ID Flag
                    uint32_t RFC                                        :1;   ///< [31] RAID Flow Corruption
                } asyncErr; //ERC=7h
                struct
                {
                    uint32_t ERC                                        :4;   ///< [ 3: 0] Error Code
                    uint32_t ERCA                                       :4;   ///< [ 7: 4] Error Code Appendix
                    uint32_t MID                                        :4;   ///< [11: 8] Module ID
                    uint32_t RSVD4                                      :8;   ///< [19:12] Reserved
                    uint32_t NUM_OF_REMAINING_AU                        :8;   ///< [27:20] Number of remaining AU
                    uint32_t RSVD5                                      :1;   ///< [28] Reserved
                    uint32_t RF                                         :1;   ///< [29] Resource Release Flag
                    uint32_t DF                                         :1;   ///< [30] Descriptor Command ID Flag
                    uint32_t RFC                                        :1;   ///< [31] RAID Flow Corruption
                } syncErr; //ERC=4h/5h/6h/8h
            } nfid; //MID=4h

            struct
            {
                    uint32_t ERC                                        :4;     ///< [ 3: 0] Error Code
                    uint32_t ERCA                                       :4;     ///< [ 7: 4] Error Code Appendix
                    uint32_t MID                                        :4;     ///< [11: 8] Module ID
                    uint32_t RAID_OP                                    :4;     ///< [15:12] RAID Operation
                    uint32_t RAID_ID                                    :11;    ///< [26:16] RAID ID
                    uint32_t RSVD6                                      :1;     ///< [27] Reserved
                    uint32_t LAST_ABORT_AU                              :1;     ///< [28] Last Aborted AU
                    uint32_t RF                                         :1;     ///< [29] Resource Release Flag
                    uint32_t DF                                         :1;     ///< [30] Descriptor Command ID Flag
                    uint32_t RFC                                        :1;     ///< [31] RAID Flow Corruption
            } ecu; //MID=8h,Ch

            struct
            {
                    uint32_t ERC                                        :4;     ///< [ 3: 0] Error Code
                    uint32_t ERCA                                       :4;     ///< [ 7: 4] Error Code Appendix
                    uint32_t MID                                        :4;     ///< [11: 8] Module ID
                    uint32_t RSVD7                                      :17;    ///< [28:12] Reserved
                    uint32_t RF                                         :1;     ///< [29] Resource Release Flag
                    uint32_t DF                                         :1;     ///< [30] Descriptor Command ID Flag
                    uint32_t RFC                                        :1;     ///< [31] RAID Flow Corruption
            } dsm; //MID=0h,1h
        } dw1;

        //dw 2-5
        union
        {
            uint32_t errMsg1[4];                                                ///< Error Message 1
            NfidJobSttMsg_t nfidSttMsg;                                         ///< MID=4h, Status Message field of the Job Status
            EcuEncSttMsg_t EncSttMsg;                                           ///< MID=8h, Status Message field of the Encoder Status
            EcuDecSttMsg_t DecSttMsg;                                           ///< MID=Ch, Status Message field of the Decoder Status
            union
            {
                struct
                {
                    uint32_t ACCESS_ADDR                                :20;    ///< [19: 0]Access Address
                    uint32_t RSVD8                                      :4;     ///< [23:20]Reserved
                    uint32_t HW_STT                                     :4;     ///< [27:24]HW Status
                                                                                ///< 0h = None
                                                                                ///< 1h = Stimulate Descriptor Manager is locked
                                                                                ///< 2h = ECT Deallocation Failure
                                                                                ///< 3h = Abort Incomplete
                                                                                ///< 4h = NFID Completion
                                                                                ///< 5h = NFID Abort Not Found
                                                                                ///< 8h = ECU Completion
                                                                                ///< 9h = ECU Abort Not Found
                                                                                ///< Ch = Table Update Incomplete
                                                                                ///< Else = Reserved
                    uint32_t RSVD9                                      :4;     ///< [31:28]Reserved
                    uint32_t ACCESS_DATA[2];
                    uint32_t ERR_ENTRY_VEC                              :4;     ///< [ 3: 0]Error Entry Vector, only valid when HW_STT=Ch
                    uint32_t RSVD10                                     :20;    ///< [23: 4]Reserved
                    uint32_t AU_ID                                      :8;     ///< [31:24]AU ID, only valid when HW_STT=8h
                } memErr; //ERC=5h
                struct
                {
                    uint32_t ERR_SRC_TYPE                               :4;     ///< [ 3: 0]Error Source Type
                    uint32_t RSVD11                                     :4;     ///< [ 7: 4]Reserved
                    uint32_t SQ_PACK_ID                                 :4;     ///< [11: 8]FCT Submisstion Queue Pack ID
                    uint32_t RSVD12                                     :20;    ///< [31:12]Reserved
                    uint32_t RD_PTR                                     :16;    ///< [15: 0]Read Pointer
                    uint32_t XFER_SIZE                                  :5;     ///< [20:16]Transfer Size
                    uint32_t RSVD13                                     :11;    ///< [31:21]Reserved
                    uint32_t RSVD14[2];                                         ///< Reserved
                } sqDataPathErr; //ERC=6h and ERCA=1h/2h/3h
                struct
                {
                    uint32_t ERR_SRC_TYPE                               :4;     ///< [ 3: 0]Error Source Type
                    uint32_t RSVD15                                     :4;     ///< [ 7: 4]Reserved
                    uint32_t CQ_PACK_ID                                 :4;     ///< [11: 8]FCT Submisstion Queue Pack ID
                    uint32_t RSVD16                                     :20;    ///< [31:12]Reserved
                    uint32_t RSVD17[3];                                         ///< Reserved
                } cqDataPathErr; //ERC=6h and ERCA=8h/9h/Bh/Ch/Dh
                struct
                {
                    uint32_t ERR_SRC_TYPE                               :4;     ///< [ 3: 0]Error Source Type
                    uint32_t RSVD18                                     :28;    ///< [31: 4]Reserved
                    uint32_t RSVD19[3];                                         ///< Reserved
                } nfidSttXferDataPathErr; //ERC=6h and ERCA=Eh
                struct
                {
                    uint32_t RSVD20[4];
                } aborted; //ERC=8h
                union
                {
                    struct
                    {
                        uint32_t ACCESS_ADDR                                :20;    ///< [19: 0]Access Address
                        uint32_t RSVD21                                     :12;    ///< [31:20]Reserved
                        uint32_t ACCESS_DATA[2];
                        uint32_t RSVD22;                                            ///< Reserved
                    } sdmErr; //ERCA=4h, Skipped Descriptor Memory Error
                    struct
                    {
                        uint32_t RSVD23                                      :8;     ///< [ 7: 0]Reserved
                        uint32_t SQ_PACK_ID                                  :4;     ///< [11: 8]FCT Submisstion Queue Pack ID
                        uint32_t RSVD24                                      :20;    ///< [31:12]Reserved
                        uint32_t RD_PTR                                      :16;    ///< [15: 0]Read Pointer
                        uint32_t XFER_SIZE                                   :5;     ///< [20:16]Transfer Size
                        uint32_t RSVD25                                      :11;    ///< [31:21]Reserved
                        uint32_t RSVD26[2];                                         ///< Reserved
                    } descFetchErr; //ERCA=7h, FCT Descriptor Fetching Failure
                } asyncErr; //ERC=7h, Asynchronous Error
            } dsm; //MID=0h/1h
        } dw2to5;
    } field;
} DsmErrorEntry_t;
COMPILE_ASSERT((6 * 4) == sizeof(DsmErrorEntry_t), "sizeof(DsmErrorEntry_t) shall be (6 * 4) bytes!");

/// @brief Abort  Request queue
typedef union
{
    uint32_t dw;
    struct
    {
        //dw 0
        uint32_t DCMD_ID                                  :13; ///< [12: 0] Descriptor Command ID
        uint32_t RSVD0_DW0                                :1;  ///< [   13] Reserved
        uint32_t AG                                       :1;  ///< [   14] Abort Granularity
        uint32_t RR                                       :1;  ///< [   15] Read Retry
        uint32_t RR_DCMD_ID                               :13; ///< [28:16] Read Retry Descriptor Command ID
        uint32_t RSVD1_DW0                                :3;  ///< [31:29] Reserved
    } field;
} DsmArqEntry_t;
COMPILE_ASSERT(4 == sizeof(DsmArqEntry_t), "sizeof(DsmArqEntry_t) shall be 4 bytes!");

/// @brief Abort Completion queue
typedef union
{
    uint32_t dw;
    struct
    {
        union
        {
            // The status message for the abort request/completion queue error
            struct
            {
                uint32_t EST                                :4;  ///< [3: 0] Error source type
                uint32_t RSVD0_DW0                          :4;  ///< [7 :4] Reserved
                uint32_t QID                                :3;  ///< [10:8] Queue ID
                uint32_t RSVD1_DW0                          :4;  ///< [14:11] Reserved
                uint32_t PHASE_BIT                          :1;  ///< [15] Phase Bit
                uint32_t RSVD2_DW0                          :12; ///< [27:16] Reserved
                uint32_t STATUS                             :4;  ///< [31:28] Status Code
            } abortQueueErr;

            // The status message for the others
            struct
            {
                uint32_t DCMD_ID                            :13; ///< [12: 0] Descriptor Command ID
                uint32_t RSVD0_DW0                          :1;  ///< [   13] Reserved
                uint32_t AG                                 :1;  ///< [   14] Abort Granularity
                uint32_t PHASE_BIT                          :1;  ///< [   15] Phase Bit
                uint32_t NUM_ABT_DES                        :11; ///< [26:16] Number of Aborted Descriptor
                uint32_t RSVD1_DW0                          :1;  ///< [   27] Reserved
                uint32_t STATUS                             :4;  ///< [31:28] Status Code
            } others;
        };
    } field;
} DsmAcqEntry_t;
COMPILE_ASSERT(4 == sizeof(DsmAcqEntry_t), "sizeof(DsmAcqEntry_t) shall be 4 bytes!");

/// @brief set the abort CH for Immediate/Pending/Selective Abort Bitmap
typedef union
{
    uint32_t dw;
    struct
    {
        //dw 0
        uint32_t CH_ENABLE                                :16;  ///< [15: 0] Abort Enable Bits,Each bit of this field corresponds to a NAND Channel (i.e. Channel ID).
        uint32_t RSVD0_DW0                                :16;  ///< [31:16] Reserved
    } field;
} DsmAbortBitmapChSelect_t;
COMPILE_ASSERT(4 == sizeof(DsmAbortBitmapChSelect_t), "sizeof(DsmAbortBitmapChSelect_t) shall be 4 bytes!");

/// @brief set the abort LUN for LUN/Program Abort Bitmap
typedef struct
{
    uint64_t LUN_ENABLE;                                        ///< Abort Enable Bits,Each bit of this field corresponds to a LUN within the NAND Channel that corresponds to this field
} DsmAbortBitmapLunSeclect_t;

/// @brief Track Status Header Table
typedef union
{
    uint32_t dw[2];
    struct
    {
        //dw 0
        uint32_t NODP                                     :11;  ///< [10: 0] Number of Descriptor Processed
        uint32_t RSVD0_DW0                                :5;   ///< [15:11] Reserved
        uint32_t NODR                                     :11;  ///< [26:16] Number of Descriptor Received
        uint32_t RSVD1_DW0                                :2;   ///< [28:27] Reserved
        uint32_t NE                                       :1;   ///< [   29] NFID Error
        uint32_t EE                                       :1;   ///< [   30] ECU Error
        uint32_t VALID                                    :1;   ///< [   31] Entry Valid

        //dw 1
        uint32_t ERR_DESC_ID                              :11;  ///< [10: 0] Error Descriptor ID
        uint32_t RSVD0_DW1                                :5;   ///< [15:11] Reserved
        uint32_t ERR_AU_ID                                :8;   ///< [23:16] Error AU ID
        uint32_t RSVD1_DW1                                :7;   ///< [30:24] Reserved
        uint32_t SM                                       :1;   ///< [   31] Source Module
    } field;
} DsmTrackStatusHeaderTable_t;
COMPILE_ASSERT((2 * 4) == sizeof(DsmTrackStatusHeaderTable_t), "sizeof(DsmTrackStatusHeaderTable_t) shall be (2 * 4) bytes!");

/// @brief AIM Deallocation Request Structure
typedef union
{
    uint32_t dw;
    struct
    {
        uint32_t DCMD_ID                                  :13;   ///< [12: 0] Descriptor Command ID
        uint32_t RSVD0_DW0                                :11;   ///< [23:13] Reserved
        uint32_t CQ_ID                                    :4;    ///< [27:24] FCQ ID
        uint32_t RSVD1_DW0                                :3;    ///< [30:28] Reserved
        uint32_t NE                                       :1;    ///< [31:31] Notificaion Enable
    } field;
} DsmAimDeallocation_t;
COMPILE_ASSERT(4 == sizeof(DsmAimDeallocation_t), "sizeof(DsmAimDeallocation_t) shall be 4 bytes!");

/// @brief Common Information Table(CIT)
typedef union
{
    uint32_t dw[6];
    struct
    {
        //dw 0
        uint32_t DTYP                                     :4;   ///< [03:00] Descriptor Type (DTYP)
        uint32_t FSQID                                    :4;   ///< [07:04] FCT Submission Queue Pack ID (FSQID)
        uint32_t ISI                                      :6;   ///< [13:08] Isolation Set ID
        uint32_t RSVD0_DW0                                :2;   ///< [15:14] Reserved
        uint32_t LUN                                      :4;   ///< [19:16] LUN ID
        uint32_t VOL_ID                                   :4;   ///< [23:20] Volume ID (VOL ID
        uint32_t DEV_ID                                   :4;   ///< [27:24] Device ID (DEV ID)
        uint32_t CH_ID                                    :4;   ///< [31:28] Channel ID (CH ID)

        //dw 1
        uint32_t HOST_CMD_INDEX                           :10;  ///< [09:00] Host Command Index (Host CMD Index)
        uint32_t RSVD0_DW1                                :5;   ///< [15:10] Reserved
        uint32_t HLC                                      :1;   ///< [   23] Host LBA Compare Enable (HLC)
        uint32_t PESS                                     :8;   ///< [21:16] Program-Erase Cycle Scrambler Seed (PESS)
        uint32_t MMH                                      :2;   ///< [25:24] Media Metadata Handling Mode (MMH)
        uint32_t RSVD2_DW1                                :1;   ///< [   26] Reserved
        uint32_t MMC                                      :1;   ///< [   27] Media Metadata Compare Enable (MMC)
        uint32_t TSD                                      :1;   ///< [   28] Successful Track Completion Status Disable (TSD)
        uint32_t ETN                                      :1;   ///< [   29] ECU Transfer Done Notification (ETN)
        uint32_t ASE                                      :1;   ///< [   30] AU Decoding Status Enable (ASE)
        uint32_t HWL                                      :1;   ///< [   31] Hardware Linked List Enable (HWL)

        //dw 2
        uint32_t ST_AU_ID                                 :8;   ///< [07:00] Start AU ID (ST AU ID)
        uint32_t NUM_AU                                   :8;   ///< [15:08] Number of AU (NUM AU)
        uint32_t AU_FMT                                   :5;   ///< [20:16] AU Format (AU FMT)
        uint32_t RSVD0_DW2                                :11;  ///< [31:21] Reserved

        //dw 3
        uint32_t ECT_PTR                                  :24;  ///< [23:00] Error Correction Table Entry Pointer & Pointer Valid (ECT PTR & PV)
        uint32_t RSVD0_DW3                                :8;   ///< [31:24] Reserved

        //dw 4
        uint32_t DESC_SSO;                                     ///< Descriptor Sub-Segment Offset

        //dw 5
        uint32_t DESC_SSD_PTR                             :16;  ///< [15:00] Descriptor SSD Pointer
        uint32_t NEXT_AIMIDX                              :12;  ///< [27:16] Next AU Information Memory Index (Next AIMidx)
        uint32_t RSVD0_DW5                                :4;   ///< [31:28] Reserved
    } field;
} DsmCitEntry_t;
COMPILE_ASSERT((6 * 4) == sizeof(DsmCitEntry_t), "sizeof(DsmCitEntry_t) shall be (6 * 4) bytes!");

/// @brief AU Transfer Table(ATT)
typedef union
{
    uint32_t dw[4];
    struct
    {
        //dw 0
        uint32_t rowAddr;                                         ///< Row Address

        //dw 1
        uint32_t SS_SFT_DATA                              :8;   ///< [07:00] Scrambler Seed Shift Data
        uint32_t RSVD0_DW1                                :4;   ///< [11:08] Reserved
        uint32_t SS_SFT_LEN                               :4;   ///< [15:12] Scrambler Seed Shift Length (SS SFT LEN)
        uint32_t RAID_ID                                  :11;  ///< [26:16] RAID ID
        uint32_t RSVD1_DW1                                :1;   ///< [   27] Reserved
        uint32_t RAID_OP                                  :4;   ///< [31:28] RAID Operation (RAID OP)

        //dw 2 3
        uint64_t auSsdAddrInfo;                                 ///< AU SSD Address Information
    } field;
} DsmAttBaseEntry_t;
COMPILE_ASSERT((4 * 4) == sizeof(DsmAttBaseEntry_t), "sizeof(DsmAttBaseEntry_t) shall be (4 * 4) bytes!");

typedef uint32_t DsmAttStartHlba_t;
typedef uint32_t DsmAttAuxData_t;

/// @brief Error Correction Table (ECT)
typedef union
{
    uint32_t dw[4];
    struct
    {
        //dw 0
        uint32_t RRT                                      :3;   ///< [02:00] Read Retry Type (RRT)
        uint32_t RSVD0_DW0                                :2;   ///< [04:03] Reserved
        uint32_t DIA                                      :1;   ///< [   05] Deep Retry Initial Accumulation (DIA)
        uint32_t DBM                                      :1;   ///< [   06] Deep Retry Bin Index Generation Mode (DBM)
        uint32_t DIE                                      :1;   ///< [   07] Deep Retry In-Line Decoder Enable (DIE)
        uint32_t RSVD1_DW0                                :4;   ///< [11:08] Reserved
        uint32_t ST_DREM_IDX                              :3;   ///< [14:12] Start Deep Retry External Memory Index (ST DREM IDX)
        uint32_t RSVD2_DW0                                :1;   ///< [   15] Reserved
        uint32_t FW_DCMD_ID                               :13;  ///< [28:16] Firmware Descriptor Command ID (FW DCMD ID)
        uint32_t RSVD3_DW0                                :3;   ///< [31:29] Reserved

        //dw 1
        uint32_t RR_ST_AU_ID                              :8;   ///< [07:00] Read Retry Start AU ID (RR ST AU ID)
        uint32_t RSVD0_DW1                                :24;  ///< [31:08] Reserved

        // dw 2-3
        union
        {
            struct
            {
                union
                {
                    struct
                    {
                        uint64_t VOLT_REF_TAG             :49; ///< [48:00] Voltage Reference Tag
                        uint64_t RSVD0_DW2                :15; ///< [63:49] Reserved
                    }algorithMode;
                    struct
                    {
                        uint64_t BLBL                     :4;  ///< [03:00] Bin Index Bit Location (BIBL)
                        uint64_t RSVD0_DW2                :60; ///< [63:04] Reserved
                    }directMode;
                };
            } binIndex;

            struct
            {
                uint64_t ICIC_TAG                         :7;  ///< [06:00] Inter-Cell Interference Cancellation Tag (ICIC Tag)
                uint64_t RSVD0_DW2                        :57; ///< [63:07] Reserved
            } aggreState;

            uint64_t RSVD0_DW2;                                 ///< Reserved
        };
    } dw2n3;
} DsmEctEntry_t;
COMPILE_ASSERT((4 * 4) == sizeof(DsmEctEntry_t), "sizeof(DsmEctEntry_t) shall be (4 * 4) bytes!");

/// @brief Skipped FIFO Statistic Memory Structure
typedef union
{
    uint32_t dw;
    struct
    {
        uint32_t DCMD_ID                                  :13;  ///< [12: 0] Descriptor Command ID
        uint32_t RSVD0_DW0                                :19;  ///< [31: 9] Reserved
    } field;
} DsmSkippedFifoStatisticMemory_t;
COMPILE_ASSERT(4 == sizeof(DsmSkippedFifoStatisticMemory_t), "sizeof(DsmSkippedFifoStatisticMemory_t) shall be 4 bytes!");

/// @brief AU Informaion Memory configuration data structure
typedef struct ATTR_PACKED
{
    uint64_t citBaseAddr                                    :40;  ///< The base address of Common Information Table
    uint64_t aimNumEntry                                    :12;  ///< The total number of AIM Entries
    uint64_t reserved0                                      :12;  ///< Reserved
    uint32_t citMemSize;                                          ///< The memory size of the CIT memory
    uint64_t attBaseAddr                                    :40;  ///< The base address of AU Transfer Table
    uint64_t attEntrySize                                   :4;   ///< The size of ATT entry, 4-9 DWs
    uint64_t attSetSize                                     :4;   ///< The number of AU(ATT entries) supported per AIM entry, valid:0-6, Reserved:7-15
    uint64_t reserved1                                      :16;  ///< Reserved
    uint32_t attMemSize;                                          ///< The memory size of the ATT memory
    uint64_t ectBaseAddr                                    :40;  ///< The base address of Eorror Correction Table
    uint64_t ectNumEntry                                    :16;  ///< The number of ECT Entries, maximum is 128
    uint64_t reserved2                                      :8;   ///< Reserved
    uint32_t ectMemSize;                                          ///< The memory size of the ECT memory
} DsmAimConfig_t;
COMPILE_ASSERT((9 * 4) == sizeof(DsmAimConfig_t), "sizeof(DsmAimConfig_t) shall be (9 * 4) bytes!");

/// @brief define the type of the local information used by HAL
typedef struct
{
    uint32_t trkLenCfg                                      :3;    ///< Track Configuration
    uint32_t rsvd                                           :29;   ///< Reserved
} DsmMgr_t;
COMPILE_ASSERT(4 == sizeof(DsmMgr_t), "sizeof(DsmMgr_t) shall be 4 bytes!");

/// @brief Define the type of trace port data used by HAL
typedef struct
{
    uint32_t tpDataDw0;                                             ///< Trace Port Data DW0
    uint32_t tpDataDw1;                                             ///< Trace Port Data DW1
    uint32_t tpDataDw2;                                             ///< Trace Port Data DW2
    uint32_t tpDataDw3;                                             ///< Trace Port Data DW3
} DsmTracePortData_t;
COMPILE_ASSERT(16 == sizeof(DsmTracePortData_t), "sizeof(DsmTracePortData_t) shall be 16 bytes!");

/// @brief Memory mode
typedef enum
{
    cDsmMemorySleepMode = 0,                            ///<Sleep Mode
    cDsmMemoryDeepSleepMode,                            ///<Deep Sleep Mode
    cDsmMemoryShutDownMode                              ///<Shut Down Mode
} DsmMemoryModeSel_t;

/// @brief abort table list
typedef enum
{
    cDsmAbortTABLE0 = 0,                          ///<Abort table 0
    cDsmAbortTABLE1,                              ///<Abort table 1
    cDsmAbortTABLE2,                              ///<Abort table 2
    cDsmAbortTABLE3,                              ///<Abort table 3
    cDsmAbortTABLE4,                              ///<Abort table 4
    cDsmAbortTABLE5,                              ///<Abort table 5
    cDsmAbortTABLE6,                              ///<Abort table 6
    cDsmAbortTABLE7,                              ///<Abort table 7
    cDsmAbortTABLE8,                              ///<Abort table 8
    cDsmAbortTABLE9,                              ///<Abort table 9
    cDsmAbortTABLE10,                             ///<Abort table 10
    cDsmAbortTABLE11,                             ///<Abort table 11
    cDsmAbortTABLE12,                             ///<Abort table 12
    cDsmAbortTABLE13,                             ///<Abort table 13
    cDsmAbortTABLE14,                             ///<Abort table 14
    cDsmAbortTABLE15                              ///<Abort table 15
} DsmAbortTableSel_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DCMD_ID                    :13;      ///<BIT [12:0] DCMD ID
        uint32_t ABORT_TYPE                 :1;       ///<BIT [13] ABORT TYPE
        uint32_t ABORT_SUCC                 :1;       ///<BIT [14] ABORT SUCCESS
        uint32_t ABORT_FOUND                :1;       ///<BIT [15] ABORT FOUND
        uint32_t ASSOCIATED_ID              :2;       ///<BIT [17:16] ASSOCIATED ID
        uint32_t NUM_DESC_ABORTED           :11;      ///<BIT [28:18] NUMBER OF DESCRIPTORS TO BE ABORTED
        uint32_t ENTYR_TIMEOUT_HIT          :1;       ///<BIT [29] ENTYR TIMEOUT HIT
        uint32_t ENTYR_DONE                 :1;       ///<BIT [30] ENTTY DONE
        uint32_t INTERNAL_MEM_SEARCH_ERR    :1;       ///<BIT [31] INTERNAL MEM SEARCH ERROR
    } b;
} DsmAbortTableData_t;

/// @brief DSM memory list
typedef enum
{
    cDsmTrackAuMemory = 0,                            ///<Track AU Memory
    cDsmSkipStatisticMemory,                          ///<Skip Statistic Memory
    cDsmRaidBufferIdMemory,                           ///<RAID Buffer ID Memory
    cDsmSkipDescriptorMemory                          ///<Skip Descriptor Memory
} DsmErrInjectionMemoryType_t;

/// @brief DSM Trace Port
typedef enum
{
    cDsmSequencerAdapter = 0,                         ///<Sequencer Adapter
    cDsmStartDescriptorManager,                       ///<Start Descriptor Manager
    cDsmLUNAvailableCounter,                          ///<LUN Available Counter
    cDsmSkipDescriptorManager,                        ///<Skip Descriptor Manager
    cDsmCompleteStatusManager,                        ///<Complete Status Manager
    cDsmAimCam,                                       ///<AU Information Memory Lookup Table
    cDsmEcConfigCam,                                  ///<EC Config CAM
    cDsmRaidFlowControl,                              ///<RAID Flow Control
    cDsmAbortManager,                                 ///<Abort Manager
    cDsmAuFormatRequest,                              ///<AU Format Request
    cDsmPowerCreditManager,                           ///<Power Credit Manager
    cDsmAimDeallocationManager,                       ///<AIM Deallocation Manager
    cDsmDabWrite,                                     ///<DAB Write
    cDsmDabRead,                                      ///<DAB read
    cDsmDrcArbiter,                                   ///<DRC Arbiter
    cDsmFlc                                           ///<FLC
} DsmTracePortType_t;

/// @brief Dsm queue pointer type
typedef struct
{
    uint32_t wrPtr;                                    ///< write pointer
    uint32_t rdPtr;                                    ///< read pointer
} DsmQueuePtrType_t;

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
//----------------------------------------------------------------------------------
/**
    @brief DSM Reset.
    The DSM goes into the initial state by resetting state machines, counters, and status
    registers when the firmware writes a 1h to this bit. Other submodules that are part
    of the NAND flash controller including ECU, Flash Interface Driver, and Flow Controller
    are also reset. This bit is automatically cleared at the next clock cycle.
    As the same reset operation is performed when the DSM is enabled by calling HalDsm_Enable,
    do NOT use this bit unless absolutely necessary.

    @param[in]  enable                    TRUE: Do reset
                                          FALSE: Clear the reset bit

    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_Reset(bool enable);

//----------------------------------------------------------------------------------
/**
    @brief Get the track ID and the descriptor ID of the given DCMD_ID.

    @param[in]  dCmdId                    The DCMD_ID
    @param[out] pTrkId                    The Track ID in dCmdId
    @param[out] pDescId                   The Descirtor ID in dCmdId

    @return                               The error code
**/
//----------------------------------------------------------------------------------
Error_t HalDsm_GetTrkIdAndDescId(uint32_t dCmdId, uint32_t *pTrkId, uint32_t *pDescId);

//----------------------------------------------------------------------------------
/**
    @brief Get the DCMD_ID according to the given track ID and descriptor ID.

    @param[in] trackId                    The Track ID
    @param[in] descriptorId              The Descirtor ID

    @return                              DCMD_ID
                                         -Non 0xFFFFFFFF: Valid DCMD_ID
                                         -0xFFFFFFFF: Invalid DCMD_ID
**/
//----------------------------------------------------------------------------------
uint32_t HalDsm_GetFwDcmdId(uint32_t trackId, uint32_t descriptorId);

//----------------------------------------------------------------------------------
/**
    @brief LUN Available Counter Configuration

    @param[in]  normalPriJobThresh        The firmware programs the normal priority job threshold to indicate number of jobs for high priority
                                          and normal descriptors. Only high priority descriptors can be sent after threshold is reached. Valid
                                          entries include 0h - 8h (Maximum LUN Job Queue Depth). Others reserved.
    @param[in]  dje                       Number of Dedicated Job Memory Entry. Total Number of Job Memory entry that is reserved to each LUN.
                                          At least 1 entry must be reserved to each LUN. This is a 0 based value.
                                          Firmware must ensure NFID register NFID_JBM_NUM_ETRY >= DSM_LAC_NUM_DJE * 16 (# of LJP per Channel)
                                          - 0h: 1 entry reserved
                                          - 1h: 2 entries reserved
                                          - 2h: 3 entries reserved
                                          - 3h: 4 entries reserved
                                          - 4h: 5 entries reserved
                                          - 5h: 6 entries reserved
                                          - 6h: 7 entries reserved
                                          - 7h: 8 entries reserved

    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_ConfigureLunAvailableCounter(uint32_t normalPriJobThresh, uint32_t dje);

//----------------------------------------------------------------------------------
/**
    @brief  Programs the row increment value

    @param[in]  incrementValue            The increment value

    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_SetRowIncrement(uint32_t incrementValue);

//----------------------------------------------------------------------------------
/**
    @brief Enable Skip fifo,and if enabled,configure the related feature.

    @param[in]  skipEnable                Skip Fifo enbale
                                          - 0h: Skip Fifo is disabled. Descriptors are sent in order and not skipped.
                                          - 1h: Descriptors are sent to skipped FIFO once NFID lun job processors are full.
                bcEnable                  Broadcast notification enable
                                          - TRUE: Enable Skip Descriptor Manager notification broadcast.
                                          - FALSE: Disable skip Descriptor Manager notification broadcast.
                skipTickTimerSel          Skip Descriptor Memory Skip Tick Timer Select
                                          - cDsmTickTimer0: FCT Tick Timer 0
                                          - cDsmTickTimer1: FCT Tick Timer 1
                                          - cDsmTickTimer2: FCT Tick Timer 2
                                          - cDsmTickTimer3: FCT Tick Timer 3
                descPriority              Descriptors(in Skip Descriptor FIFO) Priority
                                          - 0h: based on received order.
                                          - 1h: based on weighted round robin arbitration of high priority and normal descriptors.
                skipMemEntrySize          Skip Memory entry size, this must be programmed to the largest Job Memory Entry Size
                                          among all NAND Channels (refer to NFID_JBM_ETRY_SIZE)
                                          - Ah: 10 DWs
                                          - Bh: 11 DWs
                                          - Ch: 12 DWs
                                            ......
                                          - 12h: 18 DWs
                                          - Other: Reserved
                lpWt                      Low Priority Arbitration Weight
                hpWt                      High Priority Arbitration Weight

    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_ConfigureSkipDescMgr(uint32_t skipEnable, bool bcEnable, DsmTickTimerSel_t skipTickTimerSel, uint32_t descPriority,uint32_t skipMemEntrySize, uint32_t lpWt, uint32_t hpWt);

//----------------------------------------------------------------------------------
/**
    @brief Set the threshold and time limit which will trigger Skip Descriptor FIFO flushing

    @param[in]  threshold                 Threshold value of descriptors in Skip Descriptor FIFO(0-150)
    @param[in]  timeLimit                 The number of pulse signal (i.e. tick signal) that is generated by a Tick Timer.
                                          e.g.the selected Tick Timer can generate a pulse signal every 10
                                          microseconds and the Flash Time Limit is 3h, the time-out condition
                                          is 30 microseconds.

    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_SetSkipFifoFlushThresAndTimeLimit(uint32_t threshold, uint32_t timeLimit);

//----------------------------------------------------------------------------------
/**
    @brief Set AU Information Memory related registers, including CIT/ATT/ECT memory address,
    AIM/ECT entry count, ATT entry size/count, and do the checking of the memory size.

    @param[in]  aimInfo                   Data structure contains all AIM settings

    @return                               The Error code
                                          - cEcHalFctDsmAimEntryNumOutOfRange
                                          - cEcHalFctDsmAimMemSizeTooSmall
                                          - cEcInvalidParameter:the input parameters aimInfo.attEntrySize is equal to 4.
                                          - cEcNoError
**/
//----------------------------------------------------------------------------------
Error_t HalDsm_ConfigAuInfoMem(DsmAimConfig_t aimInfo);

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Maximum Power Credit Global Configuration

    @param[in]  maxNum                    The maximum number of available power credit
                                          that can be used for NFID activities in FCT.

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalDsm_SetMaxGlobalPowerCredit(uint32_t maxNum);

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Get Maximum Power Credit Global Configuration

    @return uint32_t                      Maximum Power Credit Global
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetMaxGlobalPowerCredit(void);

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Maximum Power Credit Channel Configuration

    @param[in]  channel                   Channel num (0~15)
                maxValue                  The maximum power credit value for channel

    @return     Error_t                   The error code
                                          - cEcInvalidParameter: Invalid channel number
                                          - cEcNoError: the configuration operation succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetMaxPowerCreditPerChannel(uint32_t channel, uint32_t maxValue);

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Get Maximum Power Credit Channel Configuration

    @param channel                        Channel num (0~15)
    @return uint32_t                      Channel Maximum Power Credit
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetMaxChannelPowerCredit(uint32_t channel);

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Maximum Power Credit Isolation Set Configuration

    @param[in]  setNum                    The set number (0~63)
                maxValue                  The maximum power credit value for the Isolation Set

    @return     Error_t                   The error code
                                          - cEcInvalidParameter: invalid set number
                                          - cEcNoError: the configuration operation succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetMaxPowerCreditPerIsolation(uint32_t setNum, uint32_t maxValue);

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Get Maximum Power Credit Isolation Set Configuration

    @param setNum                         The set number (0~63)
    @return uint32_t                      Isolation Set Maximum Power Credit
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetMaxIsolationPowerCredit(uint32_t setNum);

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Maximum Power Credit Configuration.
    The DSM provides 16 DSM_PWM_PCR_* registers for firmware to define the Power Credit, this
    Credit value corresponds to the content of descriptor field Pointer Credit Pointer PC PTR x

    @param[in]  creditId                  The Credit register index (0~15)
                value                     Power Credit value

    @return     Error_t                   The error code
                                          - cEcInvalidParameter: invalid credit index
                                          - cEcNoError: the configuration operation succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ConfigurePowerCredit(uint32_t creditId, uint16_t value);

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Get Maximum Power Credit Configuration.
    The DSM provides 16 DSM_PWM_PCR_* registers for firmware to define the Power Credit, this
    Credit value corresponds to the content of descriptor field Pointer Credit Pointer PC PTR x

    @param creditId                       The Credit register index (0~15)
    @return uint32_t                      The value of Credit register
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetConfigurePowerCredit(uint32_t creditId);

//----------------------------------------------------------------------------------
/**
    @brief DSM Power Credit Reset. DSM Power Credit Reset will reset all Power credit
    counters - including the Global counter, Channel counters, and Isolation set counters
    to 0 This is an auto clear register.

    @param[in]  enable                    TRUE: Do reset
                                          FALSE: no reset
    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_PowerCreditReset(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Get Power Credit Global Count.

    @param[in] none

    @return    uint32_t                  Power Credit Global Value
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetPowerCreditGlobalValue(void);

//-----------------------------------------------------------------------------
/**
    @brief Get Power Credit Channel Count

    @param[in] channelNum                channel number(0-15)

    @return    uint32_t                  Power Credit Channel Value
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetPowerCreditChannelValue(uint32_t channelNum);

//-----------------------------------------------------------------------------
/**
    @brief Get Power Credit Isolation Set Count

    @param[in] setNum                    set number(0-63)

    @return    uint32_t                  Power Credit Isolation Set Value
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetPowerCreditIsolationSetValue(uint32_t setNum);

//-----------------------------------------------------------------------------
/**
    @brief Set the base address and size of the queue per queue type, this API
    will access HW register to check if the Pointer Posting feature is enabled,
    so please make sure <HalDsm_EnableQueuePackPointerPosting> is called prior
    to this interface

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  queueType                 Queue Type
    @param[in]  pBuffInfo                 The pointer point to the memory(queue information memory + HW queue)
    @param[in]  buffSize                  Buffer Size = (sizeof(HalFwQueueMgr_t) + HW queue size),
                                          buffer unit size is per DW

    @return                               error code
                                          - cEcInvalidParameter:the pBuffInfo is NULL
                                          - cEcNoError: No error
                                          - cEcNotAligned: the queueSize shall be entry allign
                                          - cEcHalFctDsmInvalidQueueType: Invalid queue type
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalDsm_SetQueueAddrAndSize(DsmSqCqPackId_t packId, DsmQueueType_t queueType, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize);

//-----------------------------------------------------------------------------
/**
    @brief Set the Descriptor queue Weight

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  weight                    the value of Descriptor Fifo Weight to configure

    @return     Error_t                   cEcInvalidParameter: invalid packId number
                                          cEcNoError: Configuration scceed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetDescQueueWeight(DsmSqCqPackId_t packId, uint32_t weight);

//-----------------------------------------------------------------------------
/**
    @brief Set the SQ/ARQ Pack associated CQ/ACQ Pack

    @param[in]  queuePack                 0:SQ, 2:Abort Queue, other:invalid
    @param[in]  sqPackId                  SQ ID:[0-11], ARQ ID:[0-3]
    @param[in]  cqPackId                  CQ ID:[0-11], ACQ ID:[0-3]

    @return     Error_t                   cEcInvalidParameter: invalid packId number
                                          cEcHalFctDsmInvalidPackType:invalid pack Type
                                          cEcNoError: Configuration scceed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetSqPackAssociatedCqPack(DsmQueueCategory_t queuePack, DsmSqCqPackId_t sqPackId, DsmSqCqPackId_t cqPackId);

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable Pointer Posting, When the Pointer Posting feature is enabled,
    all the queues that are under the FCT SQ/CQ Pack are equipped with a Queue Header.

    @param[in]  queueCateg                DSM queue type
                                          cDsmPackTypeSq: Enable or Disable pointer posting for all FCT SQ pack and abort request queue.
                                          cDsmPackTypeCq: Enable or Disable pointer posting for all FCT CQ pack and abort completion queue.
    @param[in]  enable                    FALSE: disable
                                          TRUE: enable

    @return                               None
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_EnableQueuePackPointerPosting(DsmQueueCategory_t queueCateg, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief DSM support two methods for interaction, one is pointer mode, anther
    one is counter mode, It's FW choise to select which mode for interaction.

    @param[in]  InteractionMode           cDsmInteractionPointer:Pointer mode, cDsmInteractionCounter:Counter mode, other:invalid

    @return     error                     cEcNoError: No error
                                          cEcHalFctDsmInvalidQueueType: Invalid Pack type: cEcHalFctDsmInvalidQueueType
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SelectInteractionMode(DsmInteractionMode_t InteractionMode);

//-----------------------------------------------------------------------------
/**
    @brief This API is seting the register reporting mode for FCT CQ track completion
    queue and error queue.

    @param[in]  enable                    Enable or Disable CQ register reporting mode.
                                          true: Track  completion status is reported through registers.
                                          fale: Track completion sttaus is reproted through completion queue

    @return     None
**/
//-----------------------------------------------------------------------------
void HalDsm_EnableCqRegisterReportingMode(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Set the Entry Threshold and Tick Timer Select for a type of Queue
    to support Pointer Posting feature.
    This configuration are shared among the same type of Queues of all FCT SQ Packs.

    @param[in]  queueType                 Queue type select
    @param[in]  entryThreshold            Entry Threshold Data
    @param[in]  tickSel                   Tick Timer Select

    @return     error                     No error: cEcNoError
                                          Invalid Pack type: cEcHalFctDsmInvalidQueueType
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetPtrPostEntryThresAndTickSel(DsmQueueType_t queueType, uint32_t entryThreshold, DsmTickTimerSel_t tickSel);

//-----------------------------------------------------------------------------
/**
    @brief Increase the Valid Entry Count of the Descriptor queue in SQ pack.

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  value                     Increase the valid entry counter with value

    @return     Error_t                   error code
                                          - cEcNoError:No error
                                          - cEcInvalidParameter:Invalid packId
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_IncreaseDescQueueValidEntryCount(DsmSqCqPackId_t packId, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Get the Valid count(entry number) of the Track Completion Queue per CQ pack ID.

    @param[in]  packId                    Pack ID in the range of 0-11

    @return                               error code
                                          - The valid entry count
                                          - DSM_INVALID_VALUE:Invalid packId
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetCqTrkCmplFifoVcnt(DsmSqCqPackId_t packId);

//-----------------------------------------------------------------------------
/**
    @brief Get the Valid count(entry number) of the Notification Queue per CQ pack ID.

    @param[in]  packId                    Pack ID in the range of 0-11

    @return                               error code
                                          - The valid entry count
                                          - DSM_INVALID_VALUE:Invalid packId
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetCqNotiFifoVcnt(DsmSqCqPackId_t packId);

//-----------------------------------------------------------------------------
/**
    @brief Get the Valid count(entry number) of the Error Queue per CQ pack ID.

    @param[in]  packId                    Pack ID in the range of 0-11

    @return                               error code
                                          - The valid entry count
                                          - DSM_INVALID_VALUE:Invalid packId
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetCqErrorFifoVcnt(DsmSqCqPackId_t packId);

//-----------------------------------------------------------------------------
/**
    @brief Check if the Track Completion Queue interrupt is asserted according to
    the Pack ID.

    @param[in]  packId                    Pack ID in the range of 0-11

    @return     bool                      - TRUE: the Track Completion Queue Interrupt is asserted
                                          - FALSE: no Track Completion Queue Interrupt
**/
//-----------------------------------------------------------------------------
bool HalDsm_IsTrkComplQueueIntr(DsmSqCqPackId_t packId);

//-----------------------------------------------------------------------------
/**
    @brief Check if the Abort Completion Queue interrupt is asserted according to
    the Pack ID.

    @param[in]  packId                    Abort Pack ID in the range of 0-3

    @return     bool                      - TRUE: the Abort Completion Queue Interrupt is asserted
                                          - FALSE: no Abort Completion Queue Interrupt
**/
//-----------------------------------------------------------------------------
bool HalDsm_IsAcqSttIntr(DsmAbortQueueId_t packId);

//-----------------------------------------------------------------------------
/**
    @brief Check if the Abort Completion Queue AXI write error interrupt is asserted
    according to the Pack ID.

    @param[in]  packId                    Abort Pack ID in the range of 0-3

    @return     bool                      - TRUE: the Abort Completion Queue AXI error Interrupt is asserted
                                          - FALSE: no Abort Completion Queue AXI error Interrupt
**/
//-----------------------------------------------------------------------------
bool HalDsm_IsAcqAxiWriteErrIntr(DsmAbortQueueId_t packId);

//-----------------------------------------------------------------------------
/**
    @brief Check if the Error Queue interrupt is asserted according to
    the Pack ID.

    @param[in]  packId                    Pack ID in the range of 0-11

    @return     bool                      - TRUE: the Error Queue Interrupt is asserted
                                          - FALSE: no Error Queue Interrupt
**/
//-----------------------------------------------------------------------------
bool HalDsm_IsErrorQueueIntr(DsmSqCqPackId_t packId);

//-----------------------------------------------------------------------------
/**
    @brief Check if the Notification Queue interrupt is asserted according to
    the Pack ID.

    @param[in]  packId                    Pack ID in the range of 0-11

    @return     bool                      - TRUE: the Notification Queue Interrupt is asserted
                                          - FALSE: no Notification Queue Interrupt
**/
//-----------------------------------------------------------------------------
bool HalDsm_IsNotiQueueIntr(DsmSqCqPackId_t packId);

//-----------------------------------------------------------------------------
/**
    @brief Set the CQ Track Completion Queue interrupt related parameters.
    If firmware have enabled the completion queue interupt feature, then when the the number of valid
    queue entry is larger than or equal fo the entry threshold that is associated to the queue,or When the pulse
    signal that is generated by the Tick Timer is detected and the queue is not empty that will trigger
    HW interrupt, firmware can read this interrupt through DSM_CQP_INTR register.

    @param[in] packId                     Pack ID in the range of 0-11
    @param[in]  queueType                 Primary queue type belongs to CQ pack
    @param[in]  enable                    True: Enable the interrupt, False: Disable the interrupt

    @return                               error code
                                          - cEcNoError:no error
                                          - cEcInvalidParameter:invalid pack id
                                          - cEcHalFctDsmInvalidQueueType:invalid queue type
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetCqInterrupt(DsmSqCqPackId_t packId, DsmQueueType_t queueType, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Every abort completion queue has its associated interrupt and interrupt
    mask. The interrupt can be set by 2 events, the first event occurs when the number
    of valid queue entry is larger than or equal to the Entry Threshold that is
    associated to the queue; the second event occurs when the hardware detects
    a pulse signal (i.e. tick signal) that is generated by a Tick Timer. This API is
    using to configure the abort completion queue interrupt setting.

    @param[in]  acqId                   Abort completion queue ID
    @param[in]  enable                    True: Enable the interrupt, False: Disable the interrupt

    @return                               error code
                                          - cEcNoError:no error
                                          - cEcHalFctDsmInvalidQueueType:invalid queue type

**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetAcqInterrupt(DsmAbortQueueId_t acqId, bool enable);

//----------------------------------------------------------------------------------
/**
    @brief This API is used to configure the entry threshold and tick timer for the completion queue.

    @param[in]  queueType                 Primary queue type belongs to CQ pack
    @param[in]  entryThresh               Entry Threshold value
    @param[in]  tickSel                   Tick Timer Select

    @return                               error code
                                          - cEcNoError:no error
                                          - cEcHalFctDsmInvalidQueueType:invalid queue type
**/
//----------------------------------------------------------------------------------
Error_t HalDsm_SetCqAcqTickSelAndEntryThreshold(DsmQueueType_t queueType, uint32_t entryThresh, DsmTickTimerSel_t tickSel);

//----------------------------------------------------------------------------------
/**
    @brief This field is valid only when DSM_AUX_SIZE is not equal to 0. This field provides bit-unit masking
    for bit 31 to 0 during auxiliary data or metadata comparison. When set to 1h, each bit prevents the
    comparison of the corresponding bit between reference data and auxiliary data or metadata. For example,
    bit 31 of Reference data is compared with bit 31 of auxiliary data or metadata, if bit 31 of this field is cleared
    to 0h. This comparison is masked if bit 31 of this field is set to 1h. Similarly, bit 0 comparison is masked by
    setting bit 0 of this field, AUX data sizes can up to 12 bytes, MASK_AUXD_1 is the masking for first dword AUX data
    MASK_AUXD_2 is the masking for second dword AUX data, MASK_AUXD_1 is the masking for third dword AUX data.

    @param[in]  sqAuxDataCmpMask1                 The mask of AUX/META DATA[31:0]
    @param[in]  sqAuxDataCmpMask2                 The mask of AUX/META DATA[63:32]
    @param[in]  sqAuxDataCmpMask3                 The mask of AUX/META DATA[95:64]

    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_SetSqAuxFifoDataCmpMask(uint32_t sqAuxDataCmpMask1, uint32_t sqAuxDataCmpMask2, uint32_t sqAuxDataCmpMask3);

//----------------------------------------------------------------------------------
/**
    This function is used by upper layer to request buffer from Descriptor queue.

    @param[in]  pBuffInfo                 The pointer point to the buffer(queue information memory + HW queue)
    @param[in]  reqDwCnt                  Requested buffer size, DW Unit

    @return                               - Pointer to the allocated buffer
                                          - NULL, request failed
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t* HalDsm_RequestDescQueueBuffer(HalFwQueueMgr_t* pBuffInfo, uint32_t reqDwCnt);

//-----------------------------------------------------------------------------
/**
    @brief This function is used by upper layer to check buffer from Descriptor queue.

    @param pBuffInfo
    @param reqDwCnt
    @return uint32_t
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalDsm_CheckDescQueueBuffer(HalFwQueueMgr_t *pBuffInfo, uint32_t reqDwCnt);

//----------------------------------------------------------------------------------
/**
    @brief This function is used by upper layer to push the Data to the Extention Queues in SQ packs
    or the Abort Request queue

    @param[in]  pBuffInfo                 The pointer point to the buffer(queue information memory + HW queue)
    @param[in]  dataDwCnt                 Data size need to be pushed, DW Unit

    @return                               The status of the push operation
                                          - TRUE: operation succeed
                                          - FALSE: operation failed/pBuffInfo is NULL
**/
//----------------------------------------------------------------------------------
ATTR_ALWAYS_INLINE bool HalDsm_PushDataToExtSqOrAbortQueue(HalFwQueueMgr_t* pBuffInfo, const uint32_t* pData, uint32_t dataDwCnt);

//-----------------------------------------------------------------------------
/**
    @brief Set the Tick Timer and set the Timer Threshold value for Abort or Abort Completion Queue.

    @param[in]  queueType                 Queue Type 9: Abort Queue 10:Abort Completion Queue
    @param[in]  tickSel                   Tick Timer Select
    @param[in]  threshold                 Threshold value

    @return     error                     cEcNoError ：No error, OK or Passed
                                          cEcHalFctDsmInvalidQueueType ：Invalid queue type
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetQueueTickSelAndTimeLimitThres(DsmQueueType_t queueType, DsmTickTimerSel_t tickSel,uint32_t threshold);

//-----------------------------------------------------------------------------
/**
    @brief Access the following abort bitmap memory: Immediate Abort Bitmap (IABM), Pending Abort Bitmap (PABM),
    and Selective Abort Bitmap (SABM). All the bitmaps are 32-bit wide and each bitmap has 2 different regions
    in DSM register space which are read/write-one-set region and read/write-one-clear region. This API accesses
    these regions by using different access type (Set/Get/Clear). Each bit from LSB in abort bitmap data indidates
    the corresponding channel from channel 0 to channel 15.

    @param[in]  abortBitmapType           The abort bitmap type:
                                          - 0:cDsmImmediateAbortBitmap
                                          - 1:cDsmPendingAbortBitmap
                                          - 2:cDsmSelectiveAbortBitmap
    @param[in]  chBitMap                  The abort bitmap data,and the data means which channel to be operated
    @param[in]  accType                   Set or Get or Clear the chBitMap

    @return     Error_t                   - cEcInvalidParameter: the parameter type is incorrect
                                          - cEcOutOfRange
                                          - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_AccessAbortBitmapPerCh(DsmChBasedAbortBitmapType_t abortBitmapType, DsmAbortBitmapChSelect_t chBitMap, DsmAbortBitmapAccType_t accType);

//-----------------------------------------------------------------------------
/**
    @brief Access the following abort bitmap memory: LUN Abort Bitmap (LABM) and Program Abort Bitmap (PABM).
    All the bitmaps are 64-bit wide and each bitmap has 2 different regions in DSM register space which are
    read/write-one-set region and read/write-one-clear region. This API accesses these regions by using
    different access type (Set/Get/Clear). Each bit from LSB in abort bitmap data indidates the corresponding
    lun in Nandflash from lun 0 to lun 63.

    @param[in]  abortBitmapType           The abort bitmap type:
                                          - 0h:cDsmLunAbortBitmap
                                          - 1h:cDsmProgramAbortBitmap
    @param[in]  channel                   The channel id (0-15)
    @param[in]  lunBitMap                 The abort bitmap data,and the data means which lun to be operated
    @param[in]  accType                   Set or Get or Clear the chBitMap

    @return     Error_t                   - cEcInvalidParameter: the parameter type is incorrect
                                          - cEcOutOfRange
                                          - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_AccessAbortBitmapPerLun(DsmLunBasedAbortBitmapType_t abortBitmapType, uint32_t channel, DsmAbortBitmapLunSeclect_t lunBitMap, DsmAbortBitmapAccType_t accType);

//-----------------------------------------------------------------------------
/**
    @brief Update the Write pointer of the Extention Queue belongs to SQ pack or ARQ(Abort Request Queue)

    @param[in]  pBuffInfo                 The pointer point to the buffer(queue information memory + HW queue)
    @param[in]  dwCount                   Double-Word count

    @return     error                     - cEcInvalidParameter:the pBuffInfo is NULL
                                          - cEcInvalidParameter: the input dwCount of the buffer is larger than requested
                                          - cEcIllegalRequest: The current request is illegal
                                          - cEcNoError: Update operation succeed
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalDsm_UpdateExtSqWrPtr(HalFwQueueMgr_t* pBuffInfo, uint32_t dwCount);

//-----------------------------------------------------------------------------
/**
    @brief Update the Write pointer of the Descriptor Queue

    @param[in]  pBuffInfo                 The pointer point to the buffer(queue information memory + HW queue)
    @param[in]  dwCount                   Double-Word count

    @return                               - cEcInvalidParameter:the pBuffInfo is NULL
                                          - cEcInvalidParameter: the input dwCount of the buffer is larger than requested
                                          - cEcIllegalRequest: The current request is illegal
                                          - cEcNoError: Update operation succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_UpdateDescQueueWrPtr(HalFwQueueMgr_t* pBuffInfo, uint32_t dwCount);

//-----------------------------------------------------------------------------
/**
    @brief Update current read pointer of the Queue belongs to CQ Pack or ACQ(Abort Completion Queue)

    @param[in]  pBuffInfo                 The pointer point to the buffer(queue information memory + HW queue)
    @param[in]  dwCount                   Double-Word count

    @return     error                     - cEcInvalidParameter:the pBuffInfo is NULL
                                          - cEcInvalidParameter: the input dwCount of the buffer is larger than popped
                                          - cEcIllegalRequest: The current request is illegal
                                          - cEcNoError: Update operation succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_UpdateCqRdPtr(HalFwQueueMgr_t* pBuffInfo, uint32_t dwCount);

//-----------------------------------------------------------------------------
/**
    @brief Get current read pointer of the Queue belongs to CQ Pack

    @param[in]  pBuffInfo                 The pointer point to the buffer(queue information memory + HW queue)

    @return                               The read pointer of the Queue in CQ Pack
                                          DSM_INVALID_VALUE:the pBuffInfo is NULL
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetCqRdPtr(HalFwQueueMgr_t* pBuffInfo);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to config track ID's range and the max number of
    descriptors for each track.

    @param[in]  trkDescType              Configure the Descritpor and track length
                                         - 0: 2048 tracks, 4 descriptors
                                         - 1: 1024 tracks, 8 descriptors
                                         - 2: 512 tracks, 16 descriptors
                                         - 3: 256 tracks, 32 descriptors
                                         - 4: 128 tracks, 64 descriptors
                                         - 5: 64 tracks, 128 descriptors
                                         - 6: 32 tracks, 256 descriptors
                                         - 7: 8 tracks, 1024 descriptors

    @return                              None
**/
//-----------------------------------------------------------------------------
void HalDsm_SetTrkAndDescNum(DsmTrkNumVsDescNum_t trkDescType);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to config raw scrambler seed generation format

    @param[in]  rssGenFmt                Configure the raw scrambler seed generation format
                                         - 0: Row Address[31:0]
                                         - 1: {Row Address[28:0], PLSS[1:0]}
                                         - 2: {Row Address[28:0], AUSS IDX}
                                         - 3: {Row Address[28:0], PLSS[1:0], AUSS IDX}
    @param[in]  aussIdxLen               Configure the raw scrambler seed generation auss idx length
                                         - 0: Reserve 1 bit for AUSS IDX
                                         - 1: Reserve 2 bit for AUSS IDX
                                         - 2: Reserve 3 bit for AUSS IDX
                                         - 3: Reserve 4 bit for AUSS IDX (Reset Value)

    @return                             cEcInvalidParameter
                                        cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetRawScramblerSeedGenerationFormat(DsmRssGenFmt_t rssGenFmt, DsmRssGenAussIdxLen_t aussIdxLen);

//-----------------------------------------------------------------------------
/**
    @brief This function is used to check whether there is new entry in the track completion
    queue through checking the phase bit, if yes retrun the new entry address to the upper layer,
    otherwise, return null.

    @param[in]  pBuffInfo                   The pointer point to the buffer(queue header information + queue memory)
    @param[in]  dwCount                     DW count to pop, typically (entry size / 4)

    @return                                 The pointer point to the new entry in current completion queue
                                            - NULL: There is no new entry in current completion queue/ input pBuffInfo is null
                                            - Other: There is new netry in current completion queue
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void* HalDsm_PeekCqEntryUsePhaseBit(HalFwQueueMgr_t* pBuffInfo, uint32_t dwCount);

//-----------------------------------------------------------------------------
/**
    @brief This function is used to check whether there is new entry in the track completion
    queue through checking the phase bit, if yes retrun the new entry address to the upper layer,
    otherwise, return null.

    @param[in]  pBuffInfo                   The pointer point to the buffer(queue header information + queue memory)
    @param[in]  dwCount                     DW count to pop, typically (entry size / 4)

    @return                                 The pointer point to the new entry in current completion queue
                                            - NULL: There is no new entry in current completion queue/input pBuffInfo is null
                                            - Other: There is new netry in current completion queue
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void* HalDsm_PopCqEntryUsePhaseBit(HalFwQueueMgr_t* pBuffInfo, uint32_t dwCount);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the extension SQ current availiable buffer size.

    @param[in]  pBuffInfo              The pointer point to the buffer(queue information memory + HW queue)

    @return                            0xFFFFFFFF:input pointer is null
                                       others:The available Size,DW Unit
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalDsm_GetExtSqAvailableSize(HalFwQueueMgr_t const *pBuffInfo);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the CQ current availiable buffer size.

    @param[in]  pBuffInfo              The pointer point to the buffer(queue information memory + HW queue)

    @return                            0xFFFFFFFF:input pointer is null
                                       others:The available Size,DW Unit
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetCqAvailableSize(HalFwQueueMgr_t const* pBuffInfo);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable the tick timer and resolution timer

    @param[in]  tickSel                   Tick timer selection in the range of 0-16
    @param[in]  isEnable                  Enable the timer
                                          - FALSE: Disable
                                          - TRUE: Enable

    @return     Error_t                   - cEcInvalidParameter: the parameter type is incorrect
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_EnableDsmTickTimer(DsmTickTimerSel_t tickSel, bool isEnable);

//-----------------------------------------------------------------------------
/**
    @brief Reset the tick timer and resolution timer

    @param[in]  tickSel                   Tick timer selection in the range of 0-16

    @return     Error_t                   - cEcInvalidParameter: the parameter type is incorrect
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ResetDsmTickTimer(DsmTickTimerSel_t tickSel);

//-----------------------------------------------------------------------------
/**
    @brief Set threshold of the tick timer and resolution timer

    @param[in]  tickSel                   Tick timer selection in the range of 0-16
    @param[in]  threshold                 Timer threshold
                                          - Resolution Timer: Unit is clock cycle
                                          - Tick Timer 0~15: Unit is Resolution timer pulse

    @return     Error_t                   - cEcInvalidParameter: the parameter type is incorrect
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetDsmTickTimerThreshold(DsmTickTimerSel_t tickSel, uint32_t threshold);

//-----------------------------------------------------------------------------
/**
    @brief Get/Set ECT CAM data for debugging purpose

    @param[in]  pData                   The data to be set or got
    @param[in]  addr                    ECT CAM Access Address
    @param[in]  isRead                  Read or Write
                                        - FALSE: Write
                                        - TRUE : Read

    @return     Error_t                 cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_AimEctCpuAccess(uint32_t* pData, uint8_t addr, bool isRead);

//-----------------------------------------------------------------------------
/**
    @brief Get/Set Skip FIFO data for debugging purpose

    @param[in]  pData0                  The low data to be set or got
    @param[in]  pData1                  The high data to be set or got
    @param[in]  addr                    Skip FIFO access address
    @param[in]  isRead                  Read or Write
                                        - FALSE: Write
                                        - TRUE : Read

    @return     Error_t                 cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SkipFifoCpuAccess(uint32_t *pData0, uint32_t *pData1, uint8_t addr, bool isRead);

//-----------------------------------------------------------------------------
/**
    @brief Dealloate AIM data entry

    @param[in]  dCmdId                  The DCMD ID to be deallocated in AIM
    @param[in]  cqId                    The completion queue pack ID for notification
    @param[in]  isNotification          Notification
                                        - FALSE: don't send notification
                                        - TRUE : send notification

    @return                             None
**/
//-----------------------------------------------------------------------------
void HalDsm_SetAimDeallcData(uint16_t dCmdId, uint8_t cqId, bool isNotification);

//-----------------------------------------------------------------------------
/**
    @brief Get AIM Deallocation FIFO Status

    @param[in]  pAvailCnt               AIM Deallocation FIFO Avail Counter
    @param[in]  pRptr                   AIM Deallocation FIFO READ Pointer
    @param[in]  pWptr                   AIM Deallocation FIFO Write Pointer

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_GetAimDeallcStatus(uint8_t* pAvailCnt, uint8_t* pRptr, uint8_t* pWptr);

//-----------------------------------------------------------------------------
/**
    @brief Read/Write AIM LUT for debugging purpose

    @param[in]  pData                   The data to be set or got
    @param[in]  addr                    AIM LUT Access Address
    @param[in]  isRead                  Read or Write
                                        - FALSE: Write
                                        - TRUE : Read

    @return     Error_t                 cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_AimLutCpuAccess(uint32_t* pData, uint32_t addr, bool isRead);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable abort queue

    @param[in]  queueType               Abort Request Queue or Abort Completion Queue
    @param[in]  enable                  Disable or Enable the queue
                                        - FALSE: Disable
                                        - TRUE : Enable
    @param[in]  bitMap                  Disable or Enable the queue id bitmap
                                        bit0:Abort Request Queue or Abort Completion Queue 0
                                        bit1:Abort Request Queue or Abort Completion Queue 1
                                        bit2:Abort Request Queue or Abort Completion Queue 2
                                        bit3:Abort Request Queue or Abort Completion Queue 3

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcHalFctDsmInvalidQueueType
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_EnableAbortQueue(DsmQueueType_t queueType, bool enable, uint32_t bitMap);

//-----------------------------------------------------------------------------
/**
    @brief reset abort queue

    @param[in]  queueType               Abort Request Queue or Abort Completion Queue
    @param[in]  bitMap                  Reset the queue id bitmap
                                        bit0:Abort Request Queue or Abort Completion Queue 0
                                        bit1:Abort Request Queue or Abort Completion Queue 1
                                        bit2:Abort Request Queue or Abort Completion Queue 2
                                        bit3:Abort Request Queue or Abort Completion Queue 3

    @return     Error_t                 The Error code
                                        - cEcHalFctDsmInvalidQueueType:invalid parameter queueType
                                        - cEcInvalidParameter: invalid parameter bitMap
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ResetAbortQueue(DsmQueueType_t queueType, uint32_t bitMap);

//-----------------------------------------------------------------------------
/**
    @brief Get valid counter per abort queue ID

    @param[in]  qId                     Abort Queue ID

    @return                             The number of valid counter
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetAbortCqVcnt(DsmAbortQueueId_t qId);

//-----------------------------------------------------------------------------
/**
    @brief Get abort request or completion queue interrupt

    @param[in]  queueType               Abort Queue type
                                        - cDsmAbortReqQueue
                                        - cDsmAbortCmplQueue

    @return                             The interrupt data
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetAbortRqCqInt(DsmQueueType_t queueType);

//-----------------------------------------------------------------------------
/**
    @brief Set DSM abort request time out limit and timer tick select

    @param[in]  tickSel                 Select the tick timer
    @param[in] timeoutThr               The global time limit for abort request queues

    @return     Error_t                 cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_AbortRequestTimeOutSetting(DsmTickTimerSel_t tickSel, uint32_t timeoutThr);

//-----------------------------------------------------------------------------
/**
    @brief Configure Skipped FIFO Memory settings

    @param[in]  upperBound              Upper bound of skipped fifo statistic memory
    @param[in]  lowerBound              Lower bound of skipped fifo statistic memory
    @param[in]  isNotify                Disable or Enable the notification
                                        - FALSE: Disable notification
                                        - TRUE : Enable notification

    @return     Error_t                 The Error code
                                        - cEcIllegalRequest
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetSkipFifoNoti(uint8_t upperBound, uint8_t lowerBound, bool isNotify);

//-----------------------------------------------------------------------------
/**
    @brief Configure available number of active lun job processor by channel

    @param[in]  channel                 Channel number (0 - 15)
    @param[in]  numOfActLunJobProc      Available number of active lun job processor for certain channel

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetNumOfActiveLjp(uint32_t channel, uint32_t numOfActLunJobProc);

//-----------------------------------------------------------------------------
/**
    @brief Number of jobs can be stored in job memory per channel, this value must be less than
    or equal to rNfid[channel].nfidJobMemoryEntry.b.NFID_JBM_NUM_ETR.

    @param[in]  channel                 Channel number (0 - 15)
    @param[in]  numOfJobMem             Number of jobs can be stored in job memory for certain channel

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetJobNumInJobMem(uint32_t channel, uint32_t numOfJobMem);

//-----------------------------------------------------------------------------
/**
    @brief Number of Available Job Slot for each LUN Job Processor.

    @param[in]  numOfJs                 Number of available job slots for each LUN Job Processor
                                        This is a 0's based value. 0h: 1 slot; 1h: 2 slots; ..... 8h: 9 slots. 9h-Fh: Reserved.
                                        The maximum number of Available Job Slot is 8h.

    @return     Error_t                 The Error code
                                        - cEcOutOfRange
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetNumberOfAvailJobSlot(uint32_t numOfJs);

//-----------------------------------------------------------------------------
/**
    @brief Configure STDM settings.

    @param[in]  isLock                  Lock STDM
                                        - FALSE: No lock
                                        - TRUE : lock

    @return                             None
**/
//-----------------------------------------------------------------------------
void HalDsm_SetStdmLock(bool isLock);

//-----------------------------------------------------------------------------
/**
    @brief DSM Top Channel Mapping configuration

    @param[in]  channel                 The logical channel
    @param[in]  chMapTable              The mapped physical channel

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetChannelMapTable(uint32_t channel, uint32_t chMapTable);

//-----------------------------------------------------------------------------
/**
    @brief DSM setup host LBA data queue entry size and AUX data queue entry size

    @param[in]  channel                 The logical channel
    @param[in]  chMapTable              The mapped physical channel

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetLbaAndAuxQueueEntrySize(DsmHlbaQueueSize_t hlbaQueueEntrySize, DsmAuxQueueSize_t auxQueueEntrySize);

//-----------------------------------------------------------------------------
/**
    @brief Submission Queue pack enable or disable

    @param[in]  sqId                    Submission queue pack id
    @param[in]  isEnable                Enable or Disable the submission queue pack.
                                        - TRUE  : Enable
                                        - FALSE : Disable

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SqPackResume(DsmSqCqPackId_t sqId, bool isEnable);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to reset the SQ/CQ Pack read and write pointer to 0. SQ resume is used when DSM hit SQ pack AXI read error.
    After resume,DSM will re-fetch descriptor from SQ pack again. FW can reset the pointer if FW want DSM to read from
    entry 0. Otherwise, FW don’t need to.

    @param[in]  queuePack                 0:SQ, 1:CQ, other:invalid
    @param[in]  packId                    SQ/CQ ID:[0-11], ARQ ID:[0-3]
    @param[in]  enDisable                 TRUE: reset read and write pointer associated the packId
                                          FALSE: not reset

    @return     Error_t                   cEcInvalidParameter: invalid packId number
                                          cEcNoError: Configuration scceed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ResetSqCqRdAndWrPtr(DsmQueueCategory_t queuePack, DsmSqCqPackId_t packId, bool enDisable);
//-----------------------------------------------------------------------------
/**
    @brief Completion Queue and Error Queue enable or disable

    @param[in]  cqId                    Completion queue pack id
    @param[in]  isEnable                Enable or Disable the submission queue pack.
                                        - TRUE  : Enable
                                        - FALSE : Disable
    @param[in]  isCompQueue             Conduct operation on completion queue or error queue.
                                        - TRUE  : Conduct operation on Error Queue: [11: 0]
                                        - FALSE : Conduct operation on COMP Queue: [27:16]

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetCqPackErrQueueEnable(DsmSqCqPackId_t cqId, bool isEnable, bool isErrQueue);

//----------------------------------------------------------------------------------
/**
    @brief Skip Descriptor Manager Statistic notification associate CQ for channel 0-7,8-15

    @param[in]  cqCh0to7                  The associate CQ for channel 0 - 7.
    @param[in]  cqCh8to15                 The associate CQ for channel 8 - 15.

    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_SetSdmStatNotiAcq(uint32_t cqCh0to7, uint32_t cqCh8to15);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the DSM inforamtion.

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @param[in] dumpFlag         Each Bit of this value stands for:
                                BIT(0): Dump REG info
                                BIT(1): Dump Bus monitor info
                                BIT(2): Dump Sq info
                                BIT(3): Dump Cq info
                                BIT(4): Dump Arq info
                                BIT(5): Dump Acq info
                                BIT(6): Dump Aim info
                                BIT(7): Dump AimLut info
                                BIT(8): Dump Adtt info
                                BIT(9): Dump Sdtt info
                                BIT(10): Default Dump all module
    @return                            None
**/
//-----------------------------------------------------------------------------
void HalDsm_DumpInfo(FctPrintf_t printf, uint32_t dumpFlag);

//-----------------------------------------------------------------------------
/**
    @brief This register is used to disable LUN Available Counter auto-triggering Skip
    Descriptor Manager to release descriptors.This register is for debugging purpose only.

    @param[in] enDisable                        Enable or Disable LAC flush
                                                true: Disable
                                                false: Enable
    @return None
**/
//-----------------------------------------------------------------------------
void HalDsm_EnDisableLunAvailableCounterFlush(bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Get DSM Submission Queue Pack Interrupt status,This register is set when
    a SQ Pack encounters AXI read error.when call API HalDsm_SqPackResume, this
    interrupt status will be cleared.

    @param[in] None

    @return    uint32_t                         Interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetSqIntStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief DSM Submission Queue Pack Interrupt mask

    @param[in] sqId                      Pack ID in the range of 0-11
    @param[in] isMask                    Mask the submission queue pack Interrupt.
                                         - TRUE  : mask
                                         - FALSE : not mask

    @return     Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetSqIntMask(DsmSqCqPackId_t sqId, bool isMask);

//-----------------------------------------------------------------------------
/**
    @brief Get DSM Completion Queue Pack Interrupt status,This register is set when
    a SQ Pack encounters AXI write error.call API HalDsm_SetCqPackErrQueueEnable to
    clear the interrupt status.If want get more error information, call API HalDsm_GetCqPackError

    @param[in] None

    @return    uint32_t                         Interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetCqIntStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief DSM Completion Queue Pack Interrupt mask

    @param[in] cqId                      Pack ID in the range of 0-11
    @param[in] isMask                    Mask the Completion queue pack Interrupt.
                                         - TRUE  : mask
                                         - FALSE : not mask

    @return     Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetCqIntMask(DsmSqCqPackId_t cqId, bool isMask);

//-----------------------------------------------------------------------------
/**
    @brief used to control the AXI burst size that DSM will use to fetch descriptors. It
    need be bigger than or equal to the max descriptor size (in DW)

    @param[in] dwCount                   maximum burst lengh,valid range is 11 DWs ~21 DWs

    @return    Error_t                   The Error code
                                         - cEcInvalidParameter
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetAxiBurstLenDescQueue(uint32_t dwCount);

//-----------------------------------------------------------------------------
/**
    @brief Get DSM Completion Queue Pack Error.When CQ Pack encounters AXI write error,
    the HW sets the bit when it detect error regarding to the corresponding queue.

    @param[in] None

    @return    uint32_t                         correspond cq
                                                - 1: Track Completion Queue error
                                                - 2: Error Queue error
                                                - 4: Notification Queue error
                                                - 8: AUX Extraction Queue error
                                                - 16: Admin Queue error
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetCqPackError(void);

//-----------------------------------------------------------------------------
/**
    @brief Get DSM Track Completion Queue data when enable register reproting mode.

    @param[in] None

    @return    DsmTrackCompletionEntry_t        track completion queue data
**/
//-----------------------------------------------------------------------------
DsmTrackCompletionEntry_t HalDsm_GetTrkCmplQueueDataRrm(void);

//-----------------------------------------------------------------------------
/**
    @brief Get DSM Error Queue data when enable register reproting mode.

    @param[in] None

    @return    Error_t          cEcNoError: get Error queue data succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_GetErrorQueueDataRrm(DsmErrorEntry_t *pErrQueueData);

//-----------------------------------------------------------------------------
/**
    @brief Configure the skip descriptor memory power Control.This is not used for regular FW sequence, but it contains
    memory shut down mode, sleep mode, etc which are controls to the memory for power down.

    @param[in] isUsePreSetValue          Use pre-defined RTSEL/WTSEL values or not
                                         true:use pre-defined RTSEL/WTSEL values
                                         false:not use pre-defined RTSEL/WTSEL values
    @param[in] rtselValue                RTSEL value
    @param[in] wtselValue                WTSEL value
    @param[in] memoryMode                memory mode select
                                         - cDsmMemorySleepMode:select sleep mode
                                         - cDsmMemoryDeepSleepMode:select deep sleep mode
                                         - cDsmMemoryShutDownMode:select shut down mode
    @param[in] enable1BitErrReport       enable skip memory 1 bit error report
                                         true:enable
                                         false:disable

    @return    Error_t                   cEcInvalidParameter: invalid memory power mode
                                         cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ConfigureSkipDescriptorMemoryPowerCtrl(bool isUsePreSetValue, uint32_t rtselValue, uint32_t wtselValue, DsmMemoryModeSel_t memoryMode, bool
enable1BitErrReport);

//-----------------------------------------------------------------------------
/**
    @brief Configure the skip descriptor memory access.This access method is designed for debugging
    purpose. The firmware shall not access the Skipped Descriptor Memory when there is on-going traffic.
    After configuration, firmware can call API HalDsm_GetSkipDescriptorMemoryData/HalDsm_WriteSkipDescriptorMemoryData
    to write/read data.

    @param[in] enable                    enable CPU access for Skip Descriptor Memory
                                         true:enable
                                         false:disable
    @param[in] accessDirection           access Direction
                                         0:read
                                         1:write
    @param[in] enAddrAutoIncrement       enable Access Address Automatic Increment
                                         true:enable
                                         false:disable
    @param[in] accessAddr                CPU access address for Skip Descriptor Memory

    @return    Error_t                   cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SkipDescriptorMemoryCpuAccess(bool enable, uint32_t accessDirection, bool enAddrAutoIncrement, uint32_t
accessAddr);

//-----------------------------------------------------------------------------
/**
    @brief when direction is read. get the Skip Descriptor Memory Data.

    @param[in] none

    @return    uint64_t                  data in Skip Descriptor Memory
**/
//-----------------------------------------------------------------------------
uint64_t HalDsm_GetSkipDescriptorMemoryData(void);

//-----------------------------------------------------------------------------
/**
    @brief when direction is write. set the Skip Descriptor Memory Data.

    @param[in] data                     data to write into Skip Descriptor Memory

    @return    Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_WriteSkipDescriptorMemoryData(uint64_t data);

//-----------------------------------------------------------------------------
/**
    @brief Configure the RAID buffer memory power Control.This is not used for regular FW sequence, but it contains
    memory shut down mode, sleep mode, etc which are controls to the memory for power down.

    @param[in] isUsePreSetValue          Use pre-defined RTSEL/WTSEL values or not
                                         true:use pre-defined RTSEL/WTSEL values
                                         false:not use pre-defined RTSEL/WTSEL values
    @param[in] rtselValue                RTSEL value
    @param[in] wtselValue                WTSEL value
    @param[in] memoryMode                memory mode select
                                         - cDsmMemorySleepMode:select sleep mode
                                         - cDsmMemoryDeepSleepMode:select deep sleep mode
                                         - cDsmMemoryShutDownMode:select shut down mode

    @return    Error_t                   cEcInvalidParameter: invalid memory power mode
                                         cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ConfigureRaidBufferMemoryPowerCtrl(bool isUsePreSetValue, uint32_t rtselValue, uint32_t wtselValue, DsmMemoryModeSel_t
memoryMode);

//-----------------------------------------------------------------------------
/**
    @brief Configure the RAID buffer memory access.This access method is designed for debugging purpose.
    After configuration, firmware can call API HalDsm_GetRaidBufferMemoryData/HalDsm_WriteRaidBufferMemoryData
    to write/read data.

    @param[in] rtselValue                access Direction
                                         0:read
                                         1:write
    @param[in] enLock                    If the firmware uses the lock for the current access, it must initiate
                                         another access without the lock to unlock the RAID buffer Table later.
                                         true:lock
                                         false:disable
    @param[in] enAddrAutoIncrement       enable Access Address Automatic Increment
                                             true:enable
                                             false:disable
    @param[in] accessAddr                CPU access address for RAID buffer Memory(address is same as RAID ID)

    @return    Error_t                   cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_RaidBufferCtrlTableCpuAccess(uint32_t accessDirection, bool enLock, bool enAddrAutoIncrement, uint32_t accessAddr);

//-----------------------------------------------------------------------------
/**
    @brief when direction is read. get the RAID buffer Data.

    @param[in] none

    @return    uint32_t                  data in RAID buffer Memory
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetRaidBufferMemoryData(void);

//-----------------------------------------------------------------------------
/**
    @brief when direction is write. set the RAID buffer Data.

    @param[in] data                     data to write into RAID buffer Memory

    @return    Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_WriteRaidBufferMemoryData(uint64_t data);

//-----------------------------------------------------------------------------
/**
    @brief Get RAID Flow Ctrl RAID Blocking Ctrl Status

    @param[in] none

    @return    bool                  RAID Blocking Ctrl Status
                                     - true:done
                                     - false:not done
**/
//-----------------------------------------------------------------------------
bool HalDsm_IsRaidDoneCpuAccessMode(void);

//-----------------------------------------------------------------------------
/**
    @brief Get Read Axi Error Status

    @param[in] None

    @return    uint32_t        Read Axi Error Status
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetReadAxiErrorStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Get Write Axi Error Status

    @param[in] None

    @return    uint32_t        Write Axi Error Status
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetWriteAxiErrorStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Configure the skip Statistic memory access.This access method is designed for debugging
    purpose. The firmware shall not access the Skipped Statistic Memory when there is on-going traffic.
    firmware can call API HalDsm_SetSkipFifoNoti to enable Skip Statistic memory and set the bounds

    @param[in] enable                    enable CPU access for Skip Statistic Memory
                                         true:enable
                                         false:disable
    @param[in] accessDirection           access Direction
                                         0:read
                                         1:write
    @param[in] enAddrAutoIncrement       enable Access Address Automatic Increment
                                         true:enable
                                         false:disable
    @param[in] accessAddr                CPU access address for Skip Statistic Memory(the address indicates
                                         the actual MLUN ID in order starting from CH0. Each CH has 64 MLUN ID,
                                         so index0-63 indicates CH0/MLUN ID 0-63)

    @return    Error_t                   cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SkipStatisticMemoryCpuAccess(bool enable, uint32_t accessDirection, bool enAddrAutoIncrement, uint32_t accessAddr);

//-----------------------------------------------------------------------------
/**
    @brief when direction is read. get the Skip Statistic Memory Data.

    @param[in] none

    @return    uint32_t                  data in Skip Statistic Memory
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetSkipStatisticMemoryData(void);

//-----------------------------------------------------------------------------
/**
    @brief when direction is write. set the Skip Statistic Memory Data.

    @param[in] data                     data to write into Skip Statistic Memory

    @return    Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_WriteSkipStatisticMemoryData(uint32_t data);

//-----------------------------------------------------------------------------
/**
    @brief Configure the Tracki AU Memory access.This access method is designed for debugging
    purpose. The firmware shall not access the Track AU Memory when there is on-going traffic.

    @param[in] enable                    enable CPU access for Track AU Memory
                                         true:enable
                                         false:disable
    @param[in] accessDirection           access Direction
                                         0:read
                                         1:write
    @param[in] enAddrAutoIncrement       enable Access Address Automatic Increment
                                         true:enable
                                         false:disable
    @param[in] accessAddr                CPU access address for Tracking AU Memory,The address  is get from error_queue

    @return    Error_t                   cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_TrackAuMemoryCpuAccess(bool enable, uint32_t accessDirection, bool enAddrAutoIncrement, uint32_t accessAddr);
//-----------------------------------------------------------------------------
/**
    @brief when direction is read. get the Track AU Memory Data.

    @param[in] none

    @return    uint32_t                  data in Track AU Memory
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetTrackAuMemoryData(void);
//-----------------------------------------------------------------------------
/**
    @brief when direction is write. set the Track AU Memory Data.

    @param[in] data                     data to write into Track AU Memory

    @return    Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_WriteTrackAuMemoryData(uint32_t data);

//-----------------------------------------------------------------------------
/**
    @brief Get the data in Abort Request Queue Table,FW can check the content of abort request that is currently being executed

    @param[in] tableSel                  table select
                                         -cDsmAbortTABLE0:select table 0
                                         -cDsmAbortTABLE1:select table 1
                                         -cDsmAbortTABLE2:select table 2
                                         -cDsmAbortTABLE3:select table 3
                                         -cDsmAbortTABLE4:select table 4
                                         -cDsmAbortTABLE5:select table 5
                                         -cDsmAbortTABLE6:select table 6
                                         -cDsmAbortTABLE7:select table 7
                                         -cDsmAbortTABLE8:select table 8
                                         -cDsmAbortTABLE9:select table 9
                                         -cDsmAbortTABLE10:select table 10
                                         -cDsmAbortTABLE11:select table 11
                                         -cDsmAbortTABLE12:select table 12
                                         -cDsmAbortTABLE13:select table 13
                                         -cDsmAbortTABLE14:select table 14
                                         -cDsmAbortTABLE15:select table 15

    @return    uint32_t                   abort request queue data.
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetAbortRequestQueueTableData(DsmAbortTableSel_t tableSel);
//-----------------------------------------------------------------------------
/**
    @brief Clear the AU Format Cache inside DSM. This register is needed when FW chooses to reconfigure the
    AU format contents for a specific AU format ID.

    @param[in]  none

    @return     Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ClearAuFormatCache(void);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to force DSM to abort on-going traffic of AXI write requests

    @param[in]  enable                 abort on-going traffic of AXI write requests
                                       - TRUE: abort
                                       - FALSE: not abort

    @return     Error_t                The Error code
                                       - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ForceAbortOnGoingAxiWriteTraffic(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to force DSM to abort on-going traffic of AXI read requests

    @param[in]  enable                 abort on-going traffic of AXI read requests
                                       - TRUE: abort
                                       - FALSE: not abort

    @return     Error_t                The Error code
                                       - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ForceAbortOnGoingAxiReadTraffic(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Get axi write master port Status

    @param[in] None

    @return    uint32_t             Axi write error master port status
                                    0:not idle
                                    1:idle
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetStatusOfAbortAxiWriteTraffic(void);

//-----------------------------------------------------------------------------
/**
    @brief Get axi write master port Status

    @param[in] None

    @return    uint32_t             Axi read error master port status
                                    0:not idle
                                    1:idle
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetStatusOfAbortAxiReadTraffic(void);

//-----------------------------------------------------------------------------
/**
    @brief Set Async Error Count. HW will increment this count to reduce the total number of
    Skip FIFO entries since DCMD ID is not available to release internal resources. FW needs
    to wait until all pending descriptors are completed to identify the corrupted descriptor (DCMD ID).
    FW will then release Track Status CAM(for SKip FIFO) and allocated AIM entry. Then, it will
    write this register (to decrement the async error count) for the number of reclaimed skip FF entries.

    @param[in] Count                     Async Error Count

    @return     Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetSkipDescFifoAsyncErrorCount(uint32_t count);

//-----------------------------------------------------------------------------
/**
    @brief Get Async Error Count. HW will increment this count to reduce the total number of
    Skip FIFO entries since DCMD ID is not available to release internal resources. FW needs
    to wait until all pending descriptors are completed to identify the corrupted descriptor (DCMD ID).
    FW will then release Track Status CAM(for SKip FIFO) and allocated AIM entry. Then, it will
    write this register (to decrement the async error count) for the number of reclaimed skip FF entries.

    @param[in] NONE

    @return    uint32_t             Async Error Count
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetSkipDescFifoAsyncErrorCount(void);

//-----------------------------------------------------------------------------
/**
    @brief This is used to test the 1 bit or 2 bit error injection for DSM memory. when enable,HW does a write
    operation to the memory. This register will remain 1h until HW does write to the memory(error injected successful).
    When HW does a read operation later on, FW should receive error report indicating
    memory error (MID=0/1, ERCA=4,5,8,C, ERROR code=5h) indicating error injection done and detected.

    @param[in]  memoryType                memory Type
                                          -cDsmTrackAuMemory:Track AU Memory
                                          -cDsmSkipStatisticMemory:Skip Statistic Memory
                                          -cDsmRaidBufferIdMemory:RAID Buffer ID Memory
                                          -cDsmSkipDescriptorMemory:Skip Descriptor Memory
    @param[in]  enable                    enable error injection
                                          true:enable
                                          false:disable

    @param[in]  feNum                     Fe number
                                          -0: Set Fe 1
                                          -1: Set Fe 2

    @return    Error_t                    cEcInvalidParameter: invalid memory type
                                          cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetBitErrInjectionForMemory(DsmErrInjectionMemoryType_t memoryType, bool enable, uint32_t feNum);

//-----------------------------------------------------------------------------
/**
    @brief Configure the Skip Descriptor Tracking Table access.This access method is designed for debugging purpose.

    @param[in] rtselValue                access Direction
                                         0:read
                                         1:write
    @param[in] enLock                    If the firmware uses the lock for the current access, it must initiate
                                         another access without the lock to unlock the Skip Descriptor Trackingr Table later.
                                         true:lock
                                         false:disable
    @param[in] accessAddr                CPU access address for Skip Descriptor Tracking Table Memory

    @return    Error_t                   cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SkipDescriptorTrackingTableCpuAccess(uint32_t accessDirection, bool enLock, uint32_t accessAddr);

//-----------------------------------------------------------------------------
/**
    @brief when direction is read. get the Skip Descriptor Tracking Table Data.

    @param[in] none

    @return    uint32_t                  data in Skip Descriptor Tracking Table Memory
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetSkipDescriptorTrackingTableData(void);

//-----------------------------------------------------------------------------
/**
    @brief when direction is write. set the Skip Descriptor Tracking Table Data.

    @param[in] data                     data to write into Skip Descriptor Tracking Table Memory

    @return    Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_WriteSkipDescriptorTrackingTableData(uint32_t data);

//-----------------------------------------------------------------------------
/**
    @brief Get RAID Flow Ctrl Skip Descriptor Tracking Table Status

    @param[in] none

    @return    bool                  Skip Descriptor Tracking Table Status
                                     - true:done
                                     - false:not done
**/
//-----------------------------------------------------------------------------
bool HalDsm_IsSkipDescriptorTrackingTableDone(void);

//-----------------------------------------------------------------------------
/**
    @brief  Trace Port selection.

    @param[in] dwSel                    dword select, there are 4 dws for DSM Monitor and ELA.
                                        -0:dw 0
                                        -1:dw 1
                                        -2:dw 2
                                        -3:dw 3
    @param[in] signalsel                Trace Port signal select,select signals within each DSM submodule
    @param[in] submoduleSel             Trace Port submodule select,select the DSM submodule
                                        -cDsmSequencerAdapter:Sequencer Adapter
                                        -cDsmStartDescriptorManager:Start Descriptor Manager
                                        -cDsmLUNAvailableCounter:LUN Available Counter
                                        -cDsmSkipDescriptorManager:Skip Descriptor Manager
                                        -cDsmCompleteStatusManager:Complete Status Manager
                                        -cDsmAimCam:AIM CAM
                                        -cDsmEcConfigCam:EC Config CAM
                                        -cDsmRaidFlowControl:RAID Flow Control
                                        -cDsmAbortManager:Abort Manager
                                        -cDsmAuFormatRequest:AU Format Request
                                        -cDsmPowerCreditManager:Power Credit Manager
                                        -cDsmAimDeallocationManager:AIM Deallocation Manager
                                        -cDsmDabWrite:DAB Write
                                        -cDsmDabRead:DAB read
                                        -cDsmDrcArbiter:DRC Arbiter
                                        -cDsmFlc:FLC
    @return    Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_TracePortSelect(uint32_t dwSel, uint32_t signalsel, DsmTracePortType_t submoduleSel);

//-----------------------------------------------------------------------------
/**
    @brief  Trace Port selection.

    @param[in] dwSel                    dword select, there are 4 dws for DSM Monitor and ELA.
                                        -0:dw 0
                                        -1:dw 1
                                        -2:dw 2
                                        -3:dw 3

    @return    uint32_t                 trace port data
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetTracePortData(uint32_t dwSel);

//-----------------------------------------------------------------------------
/**
    @brief Get the current queue pointer value.

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  queueType                 Queue Type

    @return    DsmQueuePtrType_t          Queue pointer value
**/
//-----------------------------------------------------------------------------
DsmQueuePtrType_t HalDsm_GetQueuePointer(DsmSqCqPackId_t packId, DsmQueueType_t queueType);

#pragma pack(pop, enterHalDsmh)
#ifdef __cplusplus
}
#endif
