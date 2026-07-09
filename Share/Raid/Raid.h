#pragma once
/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/*******************************************************************************//**
 *
 *  @file
 *
 *  Raid Header file.
 *
 ***********************************************************************************/

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#if (LOADER == DISABLE)
#include "BufMgr.h"
#endif
#include "Fio.h"
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#include "miniReclainUnitManager.h"
#endif
//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
// BiCS6: TLC R/W (NM/HDM) + SLC R/W (miniSRU) => 41 * 48 + 4 * 16 = 1968 + 64 = 2032 < 2047
// BiCS5: TLC R/W (NM/HDM) + SLC R/W (miniSRU) => 83 * 24 + 6 *  8 = 1992 + 48 = 2040 < 2047 (Size of gRaidReqBuf would be larger, if no performance issue remain it same as BiCS6.)
// #if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
//     #define RAID_REQ_NUM_TLC     (39) // TLC R/W (NM/HDM) : 39 * 48 = 1872 (1872 + 160 = 2032 < 2047)
//     #define RAID_REQ_NUM_SLC     (10) // A1: 8 // SLC R/W (miniSRU):  10 * 16 =   160 (160 + 1872 = 2032 < 2047)
// #else
//     #define RAID_REQ_NUM_TLC     (82) // TLC R/W (NM/HDM) : 82 * 24 = 1968 (1968 + 72 = 2040 < 2047)
//     #define RAID_REQ_NUM_SLC     ( 9) // A1: 8 // SLC R/W (miniSRU):  9 * 8 =   72 (72 + 1968 = 2040 < 2047)
// #endif

/*_____________________________________________________________________________
     _     _  _______  ______    __    _  ___   __    _  _______
    | | _ | ||   _   ||    _ |  |  |  | ||   | |  |  | ||       |
    | || || ||  | |  ||   | ||  |   |_| ||   | |   |_| ||    ___|
    |       ||  |_|  ||   |_||_ |       ||   | |       ||   | __
    |       ||   _   ||    __  ||  _    ||   | |  _    ||   ||  |
    |   _   ||  | |  ||   |  | || | |   ||   | | | |   ||   |_| |
    |__| |__||__| |__||___|  |_||_|  |__||___| |_|  |__||_______|
_____________________________________________________________________________*/

// NOTE: This value need to consider the RAID_EXTERNAL_MAX_BUF_CNT in FclLibFctOneTimeInit.c
#define RAID_REQ_NUM_TLC     (22) // NOTE: This value need to consider the RAID_EXTERNAL_MAX_BUF_CNT in FclLibFctOneTimeInit.c
#define RAID_REQ_NUM_SLC     (15) // NOTE: This value need to consider the RAID_EXTERNAL_MAX_BUF_CNT in FclLibFctOneTimeInit.c
#define RAID_REQ_NUM_ALL     (RAID_REQ_NUM_TLC + RAID_REQ_NUM_SLC)

#define RAID_REQ_NUM_BUFF    (20)
#define RAID_REQ_NUM_RECOVER ( 1) // Recover Req (D0/D1)

#define RAID_REQ_RSVD_CNT    ( 8) // RSVD for GC, otherwise encounter QOS issue.

#define RAID_DIE             ( 0) // If change this value, need to check all allocate ru flow
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#define RAID_MAX_REQ_NUM     (RAID_REQ_NUM_BUFF)
#define RAID_REQ_RSVD_PLP    (2)
#elif(_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
#define RAID_MAX_REQ_NUM     (RAID_REQ_NUM_RECOVER)
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#define RAID_MAX_REQ_NUM     (RAID_REQ_NUM_SLC)
#define RAID_REQ_RSVD_PLP    (2)
#endif
#define RAID_GROUP_MASK      (0x7F) // Raid Group use 7 bits

#if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
#define GET_RAID_IDX(G)       (G - RAID_REQ_NUM_BUFF) // Raid Group idx
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
#define GET_RAID_IDX(G)       (G - RAID_REQ_NUM_BUFF - RAID_REQ_NUM_RECOVER) // Raid Group idx
#endif
#define RAID_RECOVERY_DONE    (BYTE_MASK - 2) // BYTE_MASK - 1 is for Reset DataOut

#define RAID_SLC_FCL_START_RAIDID (RAID_REQ_NUM_TLC * NAND_SUBPAGES_PER_WL * NAND_AUS_PER_PAGE * NAND_PLANES)
// ----------------------------------------------------------------------------
//  Macros definitions:
// ----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN || _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
typedef enum
{
    RAID_REQ_POOL_FREE  = MAX_STREAM_NUM, // 4
    #if (PLP_SERVICE_TEST)
    RAID_REQ_POOL_PLP,                    // 5
    #endif
    RAID_REQ_POOL_COUNT                   // 6
} RaidReqPool_t;
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
typedef enum
{
    RAID_REQ_POOL_SLC,                          //  0
    RAID_REQ_POOL_SLC_FREE = MINIRU_STATE_MAX,  //  9 or 10
    #if (PLP_SERVICE_TEST)
    RAID_REQ_POOL_SLC_PLP,                      // 10 or 11
    #endif
    RAID_REQ_POOL_COUNT                         // 11 or 12
} RaidReqPool_t;
#endif

typedef enum
{
    RAID_CMD_NON,                         //  0
    RAID_CMD_XOR,                         //  1
    RAID_CMD_PARITYOUT,                   //  2
    RAID_CMD_XORONLY,                     //  3
    RAID_CMD_COUNT                        //  4
} RaidCmd_t;

typedef struct _RaidReq_t
{
    struct _RaidReq_t* next;

    union
    {
        struct
        {
            uint32_t    wlIdx      : 10; // BiCS6: 810 WL
            uint32_t    sRuIdx     : 12; // BiCS5: 1662 Blk
            uint32_t    raidGroup  :  7; // (41 + 4) RaidGroup
            uint32_t    raidErr    :  1;
            uint32_t    pending    :  1;
            #if (VPINFO_ENABLE)
            uint32_t    fullPlane  :  1;
            #else
            uint32_t    rsvd1      :  1;
            #endif
        };
        struct
        {
            uint32_t    xorReqCnt  : 10;
            uint32_t    doNotUse0  : 22;
        };
    };

    union
    {
        struct
        {
            uint32_t    reqDoneCnt :  9; // BiCS5: 256 Die (16TB)
            uint32_t    procDie    :  9;
            uint32_t    ru         : 14;
        };
        struct
        {
            uint32_t    doNotUse1  : 18;
            uint32_t    xorMaxCnt  : 14;
        };
    };
} RaidReq_t;
COMPILE_ASSERT(sizeof(RaidReq_t) == 12, "shall be equal to 3 DW");

#if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN || _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN ||_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
typedef struct
{
    RaidReq_t*          head[RAID_REQ_POOL_COUNT]; // FIO Req linked list head/tail pointer
    RaidReq_t*          tail[RAID_REQ_POOL_COUNT]; // FIO Req linked list head/tail pointer
    volatile uint32_t reqCnt[RAID_REQ_POOL_COUNT]; // FIO Req list count
} RaidReqInfo_t;
#endif

#if (PLP_SERVICE_TEST)
    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN || _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    COMPILE_ASSERT(sizeof(RaidReqInfo_t) == (72), "shall be equal to 72 DW");
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    COMPILE_ASSERT(sizeof(RaidReqInfo_t) == 144, "shall be equal to  6 DW");
    #endif
#else
    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN || _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    COMPILE_ASSERT(sizeof(RaidReqInfo_t) == 216, "shall be equal to 54 DW");
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    COMPILE_ASSERT(sizeof(RaidReqInfo_t) == 132, "shall be equal to  6 DW");
    #endif
#endif

#if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN || _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN ||_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern RaidReqInfo_t* gRaidReqInfo;
extern RaidReq_t*     gRaidReqBuf;
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN) || (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
extern uint16_t*       gRaidRecoverDieIssueMax; // use for raid recovery (plp block no close wl)
#endif
//extern RaidReq_t*     gRaidReqBuf[RAID_MAX_REQ_NUM];
//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
extern void           Raid_ReqInit(void);
extern void           Raid_ReqInitNoAlloc(void);
extern RaidReq_t*     Raid_PopReqHead(RaidReqPool_t pool);
extern void           Raid_PushReq(RaidReqPool_t pool, RaidReq_t* pRaidReq);
extern uint32_t       Raid_XOR(uint32_t* pMsg, uint32_t css, uint32_t addr, uint32_t die, uint32_t raidGroup, uint32_t cmdId, uint8_t cnt, bool isSpor, bool fmtChg);
extern uint32_t       Raid_XOR_XFER(uint32_t* pMsg, uint32_t css, uint32_t addr, uint32_t die, uint32_t raidGroup, uint32_t cmdId, uint8_t cnt, uint32_t bufaddr, bool isSpor, uint32_t stream);
extern uint32_t       Raid_ParityOut(FioReq_t* pReq, uint32_t addr, uint32_t css, uint32_t die, uint8_t auIdx, bool isSpor, bool fmtChg);
extern uint8_t        Raid_FindRaidGroup(uint32_t stream, uint32_t sRuIdx, uint32_t wlIdx);
extern void           Raid_GetRaidGroup(uint16_t pool, uint16_t block, uint16_t page, uint16_t cnt);
extern uint32_t       Raid_XorOnly(FioReq_t* pXorReq, uint32_t addr, uint32_t css);

#if ((_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN) || (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN))
extern void           Raid_ProcRecovery(FioReq_t* pReq);
// extern void           Raid_ProcIssueSlcRecovery(FioReq_t* pReq, bool isPlp);
extern void           Raid_ProcIssueSlcRecovery(FioReq_t* pReq, uint8_t status, uint8_t stream);
#endif
#endif

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN) || (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
extern void           Raid_DumpInfo(void);
#endif
