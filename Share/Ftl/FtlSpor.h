#pragma once
/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
//
//=============================================================================
//
//! Flash Translation Layer Manager API header
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "Fio.h"
#include "Taa.h"
#include "HalXorQueue.h"
#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "FtlCommon.h"
#include "NandPkg.h"
#include "Ftl.h"
#include "miniReclainUnitManager.h"
//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
#define SPOR_LINK_DUMP                  (TRUE)
#define FTL_SPOR_ENABLE                 (TRUE)
#define FTL_SPOR_WRITE_FAILED_INGORE    (FALSE)
#define FTL_SPOR_SPLIT_1024_2_CORE      (FALSE)
#define FTL_SPOR_READ_RAID_TEST         (FALSE)
#define FTL_RANDOM_SSLOG_WRITE_FAILED   (FALSE)
#define FTL_RANDOM_LASTLOG_WRITE_FAILED (FALSE)
#define DEBUG_SPOR_START_ADDR           ((0x100000000) * NVM_CAP_124)
                                        //(0x0C0000000)    //  3G

#define FTL_SPOR_IDS_SIZE               (FTL_LOG_SIZE + FTL_READ_SIZE + sizeof(FtlFragPba4B_t) * FTL_RB_BUFFER_CNT * FTL_TAA_MAX_XFER_COUNT)
//--------------- Use for LOG & SS flush info --------------------------
#define FTL_READ_SIZE                   (16 * KBYTE)
#define FTL_FLUSH_SIZE                  (FTL_PLANE_NUM * FTL_READ_SIZE)

#define FTL_LOG_FLUSH_TIME              (1)
#define FTL_LOG_SIZE                    (FTL_FLUSH_SIZE * FTL_LOG_FLUSH_TIME)

#define FTL_16K_LOG_COUNT               (1820)
#define FTL_16K_LOG_PER_ALL             (FTL_PLANE_NUM)
#define FTL_LOG_COUNT                   (FTL_16K_LOG_COUNT * FTL_16K_LOG_PER_ALL)//(FTL_LOG_SIZE / (sizeof(FtlLog_t)))  // 7281
#define SPOR_FRAG_COUNT                 (FTL_FRAG_COUNT)
#define SPOR_GROUP_L2P_COUNT            (FTL_FRAG_COUNT >> FTL_LOG_GROUP_CNT_BIT)
//--------------Use for SS(L2P,Link)---------------
#define FTL_SS_FLUSH_TIME                  (6)
#define FTL_SS_DUMMY_CNT                   (4)

#define FTL_DUMMY_BUF_SIZE                 (FTL_FLUSH_SIZE * FTL_SS_DUMMY_CNT)
#define FTL_TMP_LINK_BUF_SIZE              (MAX(FTL_LINK_SIZE , FTL_FLUSH_SIZE))
#define FTL_SS_FRAG_GROUP_SIZE             ((uint64_t)(SPOR_FRAG_COUNT >> FTL_LOG_GROUP_CNT_BIT) * sizeof(FtlFrag_t))
#define FTL_SS_LINK_GROUP_SIZE             ( FTL_LINK_SIZE  >> FTL_LOG_GROUP_CNT_BIT)
#define FTL_SS_REAL_LINK_GROUP_SIZE        ((FTL_FRAG_COUNT * sizeof(FtlFragLink_t)) >> FTL_LOG_GROUP_CNT_BIT)
#define FTL_SS_MSBP_GROUP_SIZE             ( FTL_MSB_SIZE   >> FTL_LOG_GROUP_CNT_BIT)
//#define FTL_SS_GROUP_SIZE                  (FTL_SS_FRAG_GROUP_SIZE + FTL_SS_LINK_GROUP_SIZE)
//#define FTL_SMALL_LINK_MODE                //(TRUE)//FTL_SS_LINK_GROUP_SIZE < FTL_FLUSH_SIZE)
//#define FTL_SS_SIZE                        (FTL_SS_FLUSH_TIME * FTL_FLUSH_SIZE)  // 64K * 6

#define FTL_MAX_64K_FRAG_COUNT             ((FTL_SS_FRAG_GROUP_SIZE % FTL_FLUSH_SIZE == 0)? (uint32_t)(FTL_SS_FRAG_GROUP_SIZE / FTL_FLUSH_SIZE) : (uint32_t)(FTL_SS_FRAG_GROUP_SIZE / FTL_FLUSH_SIZE) + 1)
#define FTL_MAX_64K_LINK_COUNT             ((FTL_SS_LINK_GROUP_SIZE % FTL_FLUSH_SIZE == 0)? FTL_SS_LINK_GROUP_SIZE / FTL_FLUSH_SIZE : (FTL_SS_LINK_GROUP_SIZE / FTL_FLUSH_SIZE) + 1)
#define FTL_MAX_64K_MSBP_COUNT             ((FTL_SS_MSBP_GROUP_SIZE % FTL_FLUSH_SIZE == 0)? FTL_SS_MSBP_GROUP_SIZE / FTL_FLUSH_SIZE : (FTL_SS_MSBP_GROUP_SIZE / FTL_FLUSH_SIZE) + 1)

#define FTL_MAX_64K_L2P_COUNT              (FTL_MAX_64K_FRAG_COUNT + FTL_MAX_64K_LINK_COUNT + FTL_MAX_64K_MSBP_COUNT) // (32772 * FragmentCntPerSSGroup / 64K)+ 1
#define FTL_MAX_L2P_COUNT                  ((FTL_MAX_64K_L2P_COUNT  % FTL_SS_FLUSH_TIME == 0)? FTL_MAX_64K_L2P_COUNT / FTL_SS_FLUSH_TIME : (FTL_MAX_64K_L2P_COUNT / FTL_SS_FLUSH_TIME) + 1)

#define FTL_LINK_START_16K_IDX             (0)
#define FTL_MSBP_START_16K_IDX             (FTL_MAX_64K_LINK_COUNT) * FTL_PLANE_NUM
#define FTL_FRAG_START_16K_IDX             (FTL_MAX_64K_LINK_COUNT + FTL_MAX_64K_MSBP_COUNT) * FTL_PLANE_NUM
#define FTL_DUMY_START_16K_IDX             (FTL_MAX_64K_FRAG_COUNT + FTL_MAX_64K_LINK_COUNT + FTL_MAX_64K_MSBP_COUNT) * FTL_PLANE_NUM

#define FTL_MAX_SS_COUNT                   (FTL_MAX_L2P_COUNT + 1)
#define FTL_MAX_SS_ALLOC_COUNT             ((FTL_MAX_SS_COUNT % 2 == 0)? FTL_MAX_SS_COUNT : FTL_MAX_SS_COUNT + 1)

//------------Get L2P Addr from Idx---------
// #define L2P_GROUP_START_ADDR(groupIdx)     ((FTL_SS_FRAG_GROUP_SIZE * groupIdx) + gFtlFragStartAddr)
// #define L2P_SS_START_ADDR(gIdx,ssIdx)      (L2P_GROUP_START_ADDR(gIdx) + (ssIdx * FTL_SS_SIZE))
// #define L2P_SS_FLUSH_ADDR(gIdx,ssIdx,fIdx) (L2P_SS_START_ADDR(gIdx,ssIdx) + (fIdx * FTL_FLUSH_SIZE))
// #define L2P_SS_RB_ADDR(gIdx,ssIdx,fIdx,pl) (L2P_SS_FLUSH_ADDR(gIdx,ssIdx,fIdx) + (pl * FTL_READ_SIZE))

#define SPOR_16K_IDX(l2pIdx,fIdx,pl,ofst)    ((uint64_t)(l2pIdx * FTL_SS_FLUSH_TIME + fIdx) * FTL_PLANE_NUM + pl - ofst)
#define SPOR_16K_OFFSET(l2pIdx,fIdx,pl,ofst) (SPOR_16K_IDX(l2pIdx,fIdx,pl,ofst) * FTL_READ_SIZE)

#define SPOR_TMP_LINK_ADDR(gIdx,l2pIdx,fIdx,pl)    ((uint64_t)gSporTmpLinkAddr  +  SPOR_16K_OFFSET(l2pIdx,fIdx,pl,FTL_LINK_START_16K_IDX))
#define SPOR_LINK_ADDR(gIdx,l2pIdx,fIdx,pl)        ((uint64_t)gFtlLink          + (FTL_SS_REAL_LINK_GROUP_SIZE * gIdx) +  SPOR_16K_OFFSET(l2pIdx,fIdx,pl,FTL_LINK_START_16K_IDX))
#define SPOR_MSBP_ADDR(gIdx,l2pIdx,fIdx,pl)        ((uint64_t)gFtlMsbBmp        + (FTL_SS_MSBP_GROUP_SIZE * gIdx)      +  SPOR_16K_OFFSET(l2pIdx,fIdx,pl,FTL_MSBP_START_16K_IDX))
#define SPOR_FRAG_ADDR(gIdx,l2pIdx,fIdx,pl)        (gFtlFragStartAddr           + (FTL_SS_FRAG_GROUP_SIZE * gIdx)      +  SPOR_16K_OFFSET(l2pIdx,fIdx,pl,FTL_FRAG_START_16K_IDX))
#define SPOR_DUMY_ADDR                             ((uint64_t)gSporDummyBufAddr)
//--------------------------------------
//----------Use for Log & ss paa Addr--------------------------------
#define FTL_SSLOG_PBAIDX(ssIdx,fIdx,CNT)  (ssIdx * CNT + fIdx)
//------------------------------------------------------------------

//--------------- SPOR -------------------------------------------
#define FTL_RB_BUFFER_CNT               (256)
#define FTL_DMA_COPY_FRAGMENT_CNT       (4096)
#if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
#define SPOR_RB_SRU_LIST_CNT            (64)
#else
#define SPOR_RB_SRU_LIST_CNT            (32)
#endif

#define FTL_SPOR_TRACELOG6(p1,p2,p3,p4,p5,p6)       (FtlSpor_TraceLog(p1,p2,p3,p4,p5,p6))
#define FTL_SPOR_TRACELOG5(p1,p2,p3,p4,p5)          (FTL_SPOR_TRACELOG6(p1,p2,p3,p4,p5,0xFFFFFFFF))
#define FTL_SPOR_TRACELOG4(p1,p2,p3,p4)             (FTL_SPOR_TRACELOG5(p1,p2,p3,p4,0xFFFFFFFF))
#define FTL_SPOR_TRACELOG3(p1,p2,p3)                (FTL_SPOR_TRACELOG4(p1,p2,p3,0xFFFFFFFF))
#define FTL_SPOR_TRACELOG2(p1,p2)                   (FTL_SPOR_TRACELOG3(p1,p2,0xFFFFFFFF))

#define SPOR_TRACE_ID_INIT_LOG(offset)              (0x100   + offset)
#define SPOR_TRACE_ID_FLUSH_LOG(offset)             (0x200   + offset)
#define SPOR_TRACE_ID_LAST_LOG(offset)              (0x700   + offset)
#define SPOR_TRACE_ID_MASK_LOG(offset)              (0x800   + offset)
#define SPOR_TRACE_ID_ERROR_LOG(offset)             (0x1000  + offset)
#define SPOR_TRACE_ID_FMT_LOG(offset)               (0x2000  + offset)
#define SPOR_TRACE_ID_XOR_LOG(offset)               (0x3000  + offset)
#define SPOR_TRACE_ID_ASSERT_LOG(offset)            (0x4000  + offset)
#define SPOR_TRACE_ID_DUMP_LOG(offset)              (0x5000  + offset)
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  enum definitions:
//-----------------------------------------------------------------------------
enum
{
    FTL_SPOR_REQ_IDLE   = 0,
    FTL_SPOR_REQ_ISSUE  = 1,
    FTL_SPOR_REQ_RUN    = 2,
    FTL_SPOR_REQ_DONE   = 3,
};
enum
{
    FTL_SPOR_PHASE_L2P  = 0,
    FTL_SPOR_PHASE_LOG = 1,
    FTL_SPOR_PHASE_MAX = 2,
};
enum
{
    FTL_RB_IDLE          = 0,
    FTL_RB_READ_SYSINFO,
    FTL_RB_SS,
    FTL_RB_WAIT_SS_DONE,
    FTL_RB_LINK_COPY,
    FTL_RB_LOG,
    FTL_RB_INIT,
    FTL_RB_START,
    FTL_RB_SLC_READ,
    FTL_RB_WAIT_SLC_READ,
    FTL_RB_DONE,
    FTL_RB_LAST_LOG_REBUILD,
    FTL_RB_TABLE_REBUILD,
};
enum
{
    FTL_PLP_LUT = 0,
    FTL_PLP_BUF,
    FTL_PLP_ALL,
    FTL_PLP_MAX
};
enum
{
    SSLOG_W = 0,
    SSLOG_R,
};
enum
{
    SSLOG_TRIM_NORMAL = 0,
    SSLOG_TRIM_FORMAT,
};
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
// typedef struct _FtlLogLsbPba_t
// {
//     union
//     {
//         uint32_t all;
//         struct
//         {
//             uint32_t page     :10;
//             uint32_t plane    : 2;
//             uint32_t block    :10;
//             uint32_t ch       : 4;
//             uint32_t ce       : 2;
//             uint32_t lun      : 1;
//             uint32_t pageType : 2;
//             uint32_t uncRead  : 1;
//         }b;
//     };
// }FtlLogLsbPba_t;
// COMPILE_ASSERT((sizeof(FtlLogLsbPba_t) == 4), "FtlLogLsbPba_t shall be 4 b size");
typedef struct FtlSporTrimInfo
{
    union
    {
        uint32_t all32;
        struct
        {
            uint32_t type              :  1;
            uint32_t formatClearAllCnt : 31;
        }fm;
        struct
        {
            uint32_t type :  1;
            uint32_t size : 31;
        }tr;

    };

}FtlSporTrimInfo_t;
COMPILE_ASSERT((sizeof(FtlSporTrimInfo_t) == 4), "FTL Log shall be 4 b size");
typedef struct ATTR_PACKED FtlLog
{
    //4B
    uint32_t  fragId   : (32 - FTL_ENTRY_COUNT_BIT);         //frag Id :  is AuCnt / Frag Entry Count = 16TB/4KB / 512 = 8388608 = 24 bits
    uint32_t  offset   : FTL_ENTRY_COUNT_BIT;                // only use in Update queueType

    //4B
    union
    {
        uint32_t          all32;
        FtlFragPba4B_t    logLsbPba;         // in update type log
        FtlFragLink_t     link;              // in Free to Root Table pool
        FtlSporTrimInfo_t trimInfo;          // in trim   type log
    };
    union
    {
        uint8_t      all        : 8;
        struct
        {
            uint8_t  acrLog     : 1;
            uint8_t  hsbPage    : 1;
            uint8_t  pbaCnt     : 6;
        };
        struct
        {
            uint8_t  queueType  : 2;
            uint8_t  zero       : 6;
        };
    };

}FtlLog_t;
COMPILE_ASSERT((sizeof(FtlLog_t) == 9), "FTL Log shall be 1 b size");

typedef struct FtlSsLogFlushInfo
{
    //----------------4B---------------
    uint32_t       type           : 1;
    uint32_t       flushTime      : 5;
    uint32_t       MAX_FLUSH_TIME : 5;
    uint32_t       groupIdx       : 2;
    uint32_t       resv           :11;
    //------------------------------------
    Paa_t          *pbaAddr;        //table: save all spor paa
    Paa_t          paa;             //current flush paa
}FtlSsLogFlushInfo_t;
COMPILE_ASSERT((sizeof(FtlSsLogFlushInfo_t) == 12), "FTL Log shall be 24 b size");
typedef struct FtlLogInfo
{
    FtlLog_t* dtcmLog;
    FtlLog_t*    pLog;

    uint32_t*    pLogCnt;
    uint32_t     dtcmIdx     : 16;
    uint32_t     jobIdx      : 8;       // current pLogFlushJob pool Idx
    uint32_t     grpIdx      : 2;
    uint32_t     resv        : 6;
    //-----------------Use for Ss & log flush-------
    uint32_t     ssIdx;                 // save next flush pbaBuffer Idx
    uint32_t     l2pIdx;                // save next flush dram l2p idx
    uint32_t     totalSsLogFlushCnt;
    FtlSsLogFlushInfo_t ssLogInfo[FTL_SPOR_PHASE_MAX];
    //---------------------------------------------
}FtlLogInfo_t;
COMPILE_ASSERT((sizeof(FtlLogInfo_t) == 52), "FTL Log shall be 52 b size");

typedef struct FtlLogAlloc
{
    RebuildMethod_t  method;
    FtlFragPba4B_t*  pPbaAddr;
    FtlLog_t*        pLog;

    uint32_t         logIdx;
    uint32_t         stOffset;
    uint32_t         seqCnt ;
    uint32_t         queueType  :  8;
    uint32_t         resv       : 24;
}FtlLogAlloc_t;
COMPILE_ASSERT((sizeof(FtlLogAlloc_t) == 28), "shall be 28 bytes size");
//---------------------------------------------------------------
typedef struct FtlLogRebuildInfo
{
    FtlFragPba4B_t* pbaBuffer;
    FtlLog_t*       logBuffer;

    FtlLog_t*       dtcmLogBuffer;
    uint32_t        logCnt;
    //----SPOR SS & LOG
    FtlSsLogFlushInfo_t* pInfo;  //
    uint32_t        rbStartSsIdx;  // rebuild start ss Idx
    uint32_t        ssReadReqCnt;// total cnt of Ss need to be read
    uint32_t        rbTotalSlcReadReqCnt;
    //-----slc read issue & done Cnt -----------
    uint32_t        rbReadIssueCnt;
    uint32_t        rbReadDoneCnt;
    uint32_t        rbSlcReadReqCnt;
    //-----current pba Idx ---------------------
    uint32_t        rbL2pIdx;
    uint32_t        rbSsIdx;
    //uint32_t        rbmSru;
    uint32_t        dbgFragId;

    uint32_t        rbFlushIdx       : 4;
    uint32_t        rbGroupIdx       : 2;
    uint32_t        rbState          : 8;
    uint32_t        rbTable          : 1;
    uint32_t        dbgLogMode       : 1;
    uint32_t        resv             :16;
    //-------------------------------------------
}FtlLogRebuildInfo_t;
COMPILE_ASSERT((sizeof(FtlLogRebuildInfo_t) == 60), "shall be 60 bytes size");
// typedef struct FtlSporSruInfo
// {
//     uint16_t  rbSruList[SPOR_RB_SRU_LIST_CNT];//64 Byte
//     uint16_t  listCnt;
//     uint16_t  idx;
// }FtlSporSruInfo_t;


typedef struct FtlSporInfo
{
    //DW0
    uint16_t             reqState[FTL_LOG_GROUP_CNT];
    //DW1
    uint16_t             rbSsGroup[FTL_LOG_GROUP_CNT];
    //DW2,3
    uint32_t             doneSporTag[FTL_LOG_GROUP_CNT];  //done  group Cnt
    //DW4,5
    uint32_t             doneSsTag[FTL_LOG_GROUP_CNT];  //done  group Cnt
    //DW6,7
    uint32_t            lastLogCnt[FTL_LOG_GROUP_CNT];
    //DW8
    FtlFragLink_t*      gFtlLink;
    //miniSRUNode_t*      pMiniSruBuffer;

    FtlLogInfo_t        pLogInfo[FTL_LOG_GROUP_CNT];
    uint32_t            resv;
    //FtlSporSruInfo_t    headSru[FTL_LOG_GROUP_CNT * FTL_SPOR_PHASE_MAX];
}FtlSporInfo_t;
COMPILE_ASSERT((sizeof(FtlSporInfo_t) == 144), "shall be 144 bytes size");
typedef struct SporDebugMgr
{

    uint32_t        dgFlushIssue;
    uint32_t        dgFlushDone;
    FtlFragPba4B_t  dbPba;
    uint32_t        dgPrint;
    uint32_t        fragmentRbTag    : 1;
    uint32_t        checkMode        : 1;
    uint32_t        resv             :30;
    uint32_t        resv2;
    #if FTL_SPOR_DEBUG == TRUE
    FtlFrag_t*      ddrRB;
    FtlFrag_t*      ddrORI;
    FtlFragLink_t*  dgLink;
    uint32_t*       dgTable;
    #endif

    //--------------
    TimerTick_t     dgLastTick;
    TimerTick_t     dgSporStartTick;
    uint32_t        dbgFormatSkipCnt;
    uint32_t        dbgFormatClearCnt;
}SporDebugMgr_t;
COMPILE_ASSERT((sizeof(SporDebugMgr_t) == 48), "shall be 60 bytes size");
#if (LUT_TRACELOG_ENABLE)
// Trace Log Info struct
typedef struct TraceSsLog
{
    uint32_t logId;
    uint32_t rebuildRU;
    uint32_t rebuildPool;
    uint32_t paaIdx;
    uint32_t startSsIdx;
    uint32_t startPaa;
} TraceSsLog_t;
COMPILE_ASSERT((sizeof(TraceSsLog_t) == 24), "shall be 24 bytes size");
#endif
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern FtlLogRebuildInfo_t  gLogRbBuffer;
extern SporDebugMgr_t       gDbgSporMgr;
extern AUXFtl_t*            gSporAuxBufAddr;
extern uint32_t*            gSporDummyBufAddr;
extern FtlFragLink_t*       gSporTmpLinkAddr;
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
extern SlcBadBlock_t*       gSlcBadBlk;
#endif
//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
Error_t          FtlSpor_OneTimeInit(void);
void             FtlSpor_SporProc();
void             FtlSpor_DumpInfo(uint32_t* param);
void             FtlSpor_InitSporInfoAddr();
void             SsLog_FioJobFill(FioReq_t* pReq, Paa_t paa, uint64_t addr, uint8_t update,uint32_t auxAddr, uint8_t css, uint8_t flushType);

void             FtlSpor_ProcMediaReq(void);
void             FtlSpor_ProcMediaDone(void);
void             SsLog_ReadNandJob(Paa_t paa, uint64_t addr, uint8_t flushType, uint8_t css);
void             SsLog_DbgLinkTableCmp(FtlFragLink_t *a, FtlFragLink_t *b ,uint32_t cnt ,uint32_t dg);
void             FTL_UpdatePbaBmp(uint32_t fragId, uint32_t offset, uint32_t cnt, uint32_t msbPba);
void             FTL_UpdateMsb(uint32_t fragId, uint32_t fragEntry, uint32_t msbValue);
uint32_t         FtlSpor_FindLastSsFlushPuCnt(FioReq_t* pReq ,uint32_t dump);
void             FtlSpor_TraceLog(uint32_t logId , uint32_t p2 , uint32_t p3 , uint32_t p4,uint32_t p5,uint32_t p6);
Paa_t            FtlSpor_GetOpenWlParityPaa(uint32_t state, bool isSpor);
//-----------------------------------------------------------------------------
//  Inline function reference
//-----------------------------------------------------------------------------
#if (VPINFO_ENABLE == TRUE)
static void FTL_GetPlaneIdxByPba(FtlFragPba4B_t fragPba4B, uint8_t* plIdx, uint8_t plCnt, uint8_t plBmp , uint32_t die)
{
    for((*plIdx) = 0 ; (*plIdx) < plCnt ; (*plIdx)++)
    {
        if(FTL_GET_PLIDX(plBmp, (*plIdx)) == fragPba4B.b.plane) return;
    }
    *plIdx = 0;
    Debug_Log(cLogFtl ,cLogDebug,("[FTL ][PBA] ERR SRU 0x%2X PU|%2X |PG|%3X Pl = %d is defect plIdx|%4d plBmp|%1X plCnt|%3d\n"
    ,fragPba4B.b.block,die,fragPba4B.b.wl,fragPba4B.b.plane, *plIdx, plBmp, plCnt));
    FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_ASSERT_LOG(90) ,fragPba4B.b.block,die,fragPba4B.b.plane,fragPba4B.b.wl ,*plIdx);
    FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_ASSERT_LOG(90) ,plBmp,plCnt);

    if(plCnt == FTL_PLANE_NUM) ASSERT(0);
}
#endif
static inline uint64_t SsLog_FindSsDramAddr(uint8_t op , uint32_t grpIdx , uint32_t l2pIdx , uint32_t fIdx,uint32_t pl)
{
    uint64_t targetAddr;
    uint32_t flush16kIdx = SPOR_16K_IDX(l2pIdx ,fIdx,pl,0);
    if (l2pIdx > FTL_MAX_64K_L2P_COUNT || fIdx > FTL_SS_FLUSH_TIME)
    {
        Debug_Log(cLogFtl, cLogInfo, ("[SLOG] %d %d\n",l2pIdx , fIdx));
        ASSERT(0);
    }
    if (flush16kIdx < FTL_MSBP_START_16K_IDX)
    {

        if(op == SSLOG_R)  targetAddr = SPOR_TMP_LINK_ADDR(grpIdx , l2pIdx , fIdx , pl);
        else               targetAddr = SPOR_LINK_ADDR(grpIdx , l2pIdx , fIdx , pl);

        // D_PRINTF("[FTL ] LINK flush grpIdx = %u, l2pIdx = %u, fIdx = %u, pl = %u, flush16kIdx = %u, \n", grpIdx, l2pIdx, fIdx, pl, flush16kIdx);
        #if (SPOR_LINK_DUMP == TRUE)
        if(op == SSLOG_R) FTL_SPOR_TRACELOG6(22 , grpIdx ,l2pIdx ,fIdx , pl , U64_TO_U32_L(targetAddr)) ;
        //D_PRINTF("[SPOR][LINK] op %d grp %d linkAddr:%8X tmp:%8X targetAddr:%2X.%8X \n",op , grpIdx,gFtlLink , gSporTmpLinkAddr , FTL_DUMP64(targetAddr));

        // if(op == SSLOG_W)
        // {
        //     for(uint32_t i = 0 ; i < 4 ;i++)
        //     {
        //         uint32_t fragId = (grpIdx == 0)? 0 : FTL_SS_REAL_LINK_GROUP_SIZE / sizeof(FtlFragLink_t);
        //         D_PRINTF("[SPOR][LINK] grp %d fragId %8X tableEntry|%8X\n" ,grpIdx , fragId + i ,gFtlLink[fragId + i].tableEntry);
        //     }
        // }

        #endif
    }
    else if (flush16kIdx < FTL_FRAG_START_16K_IDX)
    {
        targetAddr = SPOR_MSBP_ADDR(grpIdx , l2pIdx , fIdx , pl);
    }
    else if(flush16kIdx < FTL_DUMY_START_16K_IDX)
    {
        targetAddr = SPOR_FRAG_ADDR(grpIdx , l2pIdx , fIdx , pl);

        if(grpIdx == 0 && targetAddr >= gFtlFragStartAddr + (FTL_SS_FRAG_GROUP_SIZE))
        {
            FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_ASSERT_LOG(0) , grpIdx ,l2pIdx ,fIdx , pl , flush16kIdx) ;
            FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_ASSERT_LOG(0) , U64_TO_U32_H(targetAddr), U64_TO_U32_L(targetAddr)) ;
            Debug_Log(cLogFtl,cLogDebug,("[SLOG] %d %d %d %d %d %8X\n",grpIdx , l2pIdx , fIdx , pl , flush16kIdx , targetAddr));
            ASSERT(0);
        }
    }
    else
    {

        //D_PRINTF("[FTL ] FRAG flush grpIdx = %u, l2pIdx = %u, fIdx = %u, pl = %u, flush16kIdx = %u, \n", grpIdx, l2pIdx, fIdx, pl, flush16kIdx);
        targetAddr = SPOR_DUMY_ADDR;//(grpIdx , l2pIdx , fIdx , pl);
        // D_PRINTF("[LOG] Dummy flush/Read in paaIdx %d  addr : 0x%8X.%8X\n" , flush16kIdx , FTL_DUMP64(targetAddr));
    }

    return targetAddr;
}
