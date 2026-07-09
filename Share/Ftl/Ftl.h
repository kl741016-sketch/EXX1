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
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#include "miniReclainUnitManager.h"

#include "LutMsg.h"
#endif
//-----------------------------------------------------------------------------
//  function define
//-----------------------------------------------------------------------------
#define FTL_ENABLE_POR                  (TRUE)
#define FTL_ENABLE_TRIM                 (TRUE)
#define FTL_MSBCE_ENABLE                (FALSE)
#define FTL_SPOR_DEBUG                  (FALSE)
#define P2L_TAA_READ_FRAG               (FALSE)
#define P2L_TAA_COMPARE                 (TRUE)
#define ACR_TAA_ACCESS_ROOT             (FALSE)
//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
#define FTL_CMD_INDEX                   (512)
#define FTL_STREAM_COUNT                (16)
#define FTL_MAX_PBA_PER_CMD             (3)
#define FTL_REPROGRAM_CMD_INDEX         (0x1FF)
//----------------------------------------------------------------
#define FTL_FLUSH_PAGE                  (32)   // (MutiChunk 128 K / 4K)
#define FTL_MAX_CNT_PER_CMD             (3)    // (FTL_FLUSH_PAGE >> 5)
#define FTL_ALLOC_ADDR_CNT              (FTL_MAX_CNT_PER_CMD + 1)   // update(4) + Root(1)
#define FTL_PBA_BUFFER_CNT              (FTL_FLUSH_PAGE * FTL_CMD_INDEX)
#define FTL_TAA_JOBCNT_IDX(id, WdrCnt)  ((id * FTL_MAX_CNT_PER_CMD) + WdrCnt)
#define FTL_CHK_TAA_BUFFER_CNT          (4)
#define FTL_ACR_TAA_BUFFER_CNT          (4)
//--------------- TAA definitions --------------------------------
#define FTL_TAA_START_CONVERT           (0x1000000000)  // 64G
#define FTL_TAA_START_L2P               (0xC0000000)    //  3G
#define FTL_TAA_JOB_COUNT               (FTL_CMD_INDEX)
#define FTL_TAA_MAX_XFER_COUNT          (32)
#define FTL_TAA_BUFFER_SIZE             (sizeof(FtlFragPba4B_t) * FTL_PBA_BUFFER_CNT)


//--------------- L2P Table definitions --------------------------
#define FTL_L2P_SIZE                    ALIGN_CEIL_U64(((uint64_t)sizeof(FtlFrag_t) * FTL_FRAG_COUNT)       , FTL_ALIGN_64K)
#define FTL_GET_2N_MOD(val, cnt)        (val & (cnt - 1))   // FIXME: USE FTL_GET_PLIDX
#define FTL_PLBMP_MASK                  (0xF)               // For 4 Plane
#define FTL_PLBMP_LASTIDX               (2)                 // For 4 Plane
#define FTL_GET_PLIDX(BMP, PLIDX)       ((CountNumberOfOnes(BMP) == FTL_PLANE_NUM) ? PLIDX : ((FFS((~BMP) & FTL_PLBMP_MASK) <= PLIDX) ? (PLIDX + 1) : (PLIDX)))
#define FTL_FRAG_PBA_DIE_SHIFT          (25)
#define FTL_FRAG_MSBPBA_DIE_SHIFT       (24)

//---------------Fragment definitions-----------------------------
#define FTL_FRAG_ADDR(fragId)           (gFtlFragStartAddr + ((uint64_t)fragId) * sizeof(FtlFrag_t))
#define FTL_PBA_ADDR(fragId,offset)     ((uint64_t)FTL_FRAG_ADDR(fragId) + (offset * sizeof(FtlFragPba4B_t)))
#define FTL_GET_TABLE_ID(rootEntry)     (rootEntry & (FTL_HOST_FRAG_COUNT - 1))
//--------------- Msb CE definitions -----------------------------
#define FTL_GET_BMP_IDX(fragId, offset) (((fragId << FTL_ENTRY_COUNT_BIT) + offset) >> 5)

#define FTL_MSB_SET_BMP(fragId, offset) (gFtlMsbBmp[FTL_GET_BMP_IDX(fragId , offset)] |=  BIT(offset & 31))
#define FTL_MSB_CHK_BMP(fragId, offset) (gFtlMsbBmp[FTL_GET_BMP_IDX(fragId , offset)] &   BIT(offset & 31))
#define FTL_MSB_CLR_BMP(fragId, offset) (gFtlMsbBmp[FTL_GET_BMP_IDX(fragId , offset)] &= ~BIT(offset & 31))

//--------------- GC TAA ACR-----------------------------
#define FTL_FAST_PEEK_CHK_TAA_JOB_CNT() (gAcrTaaMgr.checkCnt)
#define FTL_FAST_PEEK_ACR_TAA_JOB_CNT() (gAcrTaaMgr.listCnt)
//--------------- Frag BitLock definitions -----------------------
#define FTL_FRAG_PER_BMP_BIT            (5)
#define FTL_ROOT_START_ENTRY(N)         (gNsidStartIdx[N])
//--------------- Special Frag Id definitions --------------------
#define FTL_MAX_FRAG_ID                 (0x7FFFFFFF)
#define FTL_UNMAP                       (0xFFFFFFFF)
#define FTL_UNC                         (0xFFFFFFFE)
#define FTL_UNC_READ                    (0xFFFFFFFD)
#define FTL_UNC_PLP                     (0xFFFFFFFC)
#define FTL_UNC_MIN                     (0xFFFFFFFB)
#define FTL_UNMAP_MSB                   (0xFF)
#define FTL_UNC_MSB                     (0xFE)

//--------------- Special Frag Id definitions --------------------
#define FTL_DUMP64(src)                 U64_TO_U32_H(src), U64_TO_U32_L(src)
#define FTL_DEBUG_LOOP(loopCnt)         if(gDebug){if(++loopCnt >= 100000000){D_PRINTF("Log Rebuild Error! Time out\n");break;}}
//----------------------------------------------------------------

//--------------Trim definitions----------------------------------

#define FTL_DMA_PBA_BUFFER              (128)
#define FTL_MIN_DMA_COUNT               (16)
//----------------------------------------------------------------

extern LutMsg_t*  gLutMsgPool;

//--------------- PBA definitions --------------------------------
#define FTL_PBABUF(I,O,W)               ((W == 1)? (&gPbaFastBuffer[(I)]) : (&gPbaBuffer[((I) * FTL_MAX_PBA_PER_CMD) + (O)]))
#define FTL_MSG2OFST(M)                 ((uint32_t)(((LutMsg_t*)(M)) - gLutMsgPool))
#define FTL_OFST2MSG(O)                 ((MsgUpdtL2P_t*)&gLutMsgPool[O])
#define FTL_BLOCK_NUM                   (gNfInfo.numBlockLogical)
#define FTL_PAGE_NUM                    (gNfInfo.numPage)
#define FTL_DIE_NUM                     (gNfInfo.numDie)
#define FTL_CH_NUM                      (gNfInfo.numCh)
#define FTL_CE_NUM                      (gNfInfo.numCe)
#define FTL_PAGE_TYPE_NUM               (gNfInfo.numProgUnit)
#define FTL_PLANE_NUM                   (gNfInfo.numPlane)
#define FTL_FRAG_NUM                    (gNfInfo.numFrag)
#define FTL_DIE_PER_MAXAU               (FTL_FRAG_NUM * FTL_PLANE_NUM * FTL_PAGE_TYPE_NUM)
#define FTL_DIE_BITS                    (gNfInfo.bitsDie)            // bitsCe(7)
#define FTL_CE_BITS                     (gNfInfo.bitsCe)             // bitsCe(3)
#define FTL_CH_BITS                     (gNfInfo.bitsCh)             // bitsCh(4)
#define FTL_PLANE_BITS                  (gNfInfo.bitsPlane)          // bitsPlane(2)
#define FTL_FRAG_BITS                   (gNfInfo.bitsFrag)           // bitsFrag(2)
#define FTL_POR_GRUOP                   (2)

#define PBA_ClST_MASK                   (0xFFFFFFFC)

#if (PLP_SERVICE_TEST)
#define FTL_SPOR_MINISRU_CNT            (2)
    #if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
        #define LBA_CNT_PER_TABLE            (48)
    #else
        #define LBA_CNT_PER_TABLE            (24)
    #endif
#endif
//--------------- TRIM or UNC use --------------------------------
#define FTL_REL_RU_IDX                  (FTL_BLOCK_NUM)

#define FTL_UNC_BIT                     (B_31)
#define FTL_TRIM_COPY_WEIGHT            (32)  // 128K = 32 * 4K
#define FTL_CURRENT_HEADER_NEW(H)       ((gFtlCurHdr[H].blk == MINI_MASK) || ((gFtlCurHdr[H].page >= gNfInfo.numPage) && (gFtlCurHdr[H].die == 0)))
#define FTL_CURRENT_HEADER_SLC_NEW(H)   ((gFtlCurHdr[H].blk == MINI_MASK) || ((gFtlCurHdr[H].page >= gNfInfo.numWl) && (gFtlCurHdr[H].die == 0)))
//--------------Admin LogPage------------
#define FTL_LOGPAGE_ENTRY_COUNT         (4096)
//----------------------------------------------------------------
// #define FTL_TCG_NSID_INIT_START         (FTL_ROOT_TABLE_POOL * FTL_HOST_FRAG_COUNT)
#define FTL_NSID_INIT_START             (FTL_ROOT_TABLE_POOL * FTL_FRAG_COUNT)
#define FTL_NSID_HEAD                   (gFtlNsidInfo.head)
#define FTL_NSID_TAIL                   (gFtlNsidInfo.tail)
#define FTL_NSID_CNT                    (gFtlNsidInfo.cnt)

#define FTL_NODE_PREV(N)                (gFtlNsidNode[N].prevNsid)
#define FTL_NODE_NEXT(N)                (gFtlNsidNode[N].nextNsid)
#define FTL_NODE_SIZE(N)                (gFtlNsidNode[N].nsidSize)
#define FTL_NODE_START(N)               (gNsidStartIdx[N])

//----------------------------------------------------------------
#define FTL_LOG_DEBUG                   FALSE
#define FTL_BIT64(pos)                  (1ULL << ((pos)))
//----------------------------------------------------------------
#define FTL_VAC_TH                      (2000)
#define FTL_SLC_RU_CNT                  (SI_RSVD_FTL_SRU) // 20 - 3 (Bics5)
//------------------------------------------------------------------
#define FTL_FRAG_CLUSTER_BITS           (2)
#define FTL_FRAG_PAGETYPE_BITS          (2)
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define FTL_FRAG_PLANE_BITS             (2)
#define FTL_FRAG_RU_BITS                (10)
#else
#define FTL_FRAG_PLANE_BITS             (1)
#define FTL_FRAG_RU_BITS                (11)
#endif
//---------------- 4T / 8T -----------------
#define FTL_FRAG_WL_BITS                (9)
#define FTL_FRAG_CH_BITS                (4)
#define FTL_FRAG_CE_BITS                (1)
#define FTL_FRAG_LUN_BITS               (2)
//----------------   16T   -----------------
#define FTL_FRAG_16T_WL_BITS            (8)
#define FTL_FRAG_16T_CH_BITS            (4)
#define FTL_FRAG_16T_CE_BITS            (2)
#define FTL_FRAG_16T_LUN_BITS           (2)

#define FTL_FRAG_16T_MSB_BITS           (1)
#define FTL_FRAG_16T_WL_MAX             (192) // 448 - (1 << FTL_FRAG_16T_WL_BITS)
#define FTL_RSVD_PU_BITS                (16 - FTL_FRAG_16T_WL_BITS - FTL_FRAG_16T_MSB_BITS)

#define TLC_BAD_BLOCK_CNT               (2048)
#define FTL_SHUT_RETRY_CNT              (2)
#define FTL_POR_RAID_RETRY_CNT          (5)
#define FTL_POR_RAID_RSVD               (1)

#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define MINISRU_PER_DIE                 (16)
#else
#define MINISRU_PER_DIE                 (32)//(MAX_DIE_NUM / MINISRU_GROUP) // ==> (4T, 32/4=8), (8T, 64/4=16), (16T, 128/4=32)
#endif

#if (SRS_NANDVUC_BLKMGRINFO == TRUE)
#define SLOT_PLANE_BITS                 (1)
#define SLOT_LUN_BITS                   (2)
#define SLOT_NUMBEER(C,L,P)             (C<<(SLOT_PLANE_BITS+SLOT_LUN_BITS)|L<<SLOT_PLANE_BITS|P)
#define RANDOMIZE_KEY_PESS_BITS         (8)
#define RANDOMIZE_KEY_AUID_BITS         (2)
#define PBA_RANDOMIZE_KEY(L,A,E)        (L<<(RANDOMIZE_KEY_PESS_BITS+RANDOMIZE_KEY_AUID_BITS)|A<<RANDOMIZE_KEY_PESS_BITS|E)   ///< L=PLSS, A=AUIDX
#define FTL_SCRAMBLER_PE_TOTAL_COUNT    (256)   ///< Program-Erase Cycle Scrambler Seed Total Count || The same as NPD_SCRAMBLER_TOTAL_COUNT
#endif


//------------_FTL tracelog ----------------------------------
#define FTL_TRACELOG6(p1,p2,p3,p4,p5,p6)       (FTL_TraceLog(p1,p2,p3,p4,p5,p6))
#define FTL_TRACELOG5(p1,p2,p3,p4,p5)          (FTL_TRACELOG6(p1,p2,p3,p4,p5,0xFFFFFFFF))
#define FTL_TRACELOG4(p1,p2,p3,p4)             (FTL_TRACELOG5(p1,p2,p3,p4,0xFFFFFFFF))
#define FTL_TRACELOG3(p1,p2,p3)                (FTL_TRACELOG4(p1,p2,p3,0xFFFFFFFF))
#define FTL_TRACELOG2(p1,p2)                   (FTL_TRACELOG3(p1,p2,0xFFFFFFFF))

#define FTL_VAC_ERROR_ID(offset)                    (0x5000  + offset)
#define FTL_ERROR_TRACE_ID(offset)                  (0x5100  + offset)
#define MINI_ERROR_TRACE_ID(offset)                 (0x5200  + offset)

//-----------------------------------------------------------------
enum
{
    INSERT_IN = 0,
    INSERT_OUT
};

enum
{
    FTL_FREE_TAA_JOB_POOL = 0,
    FTL_PROC_TAA_JOB_POOL,
    FTL_WAIT_TAA_JOB_POOL,
    FTL_MAX_TAA_JOB_POOL
};

enum
{
    FTL_TYPE_TRIM = 0,
    FTL_TYPE_UNC,
    FTL_TYPE_READ,
    FTL_TYPE_WRITE,
    FTL_TYPE_GC,
    FTL_TYPE_BGTRIM,
    FTL_TYPE_MAX
};

enum
{
    FTL_TAA_READ_TO_HOST = 0,
    FTL_TAA_READ_TO_WRITE,
    FTL_TAA_READ_TO_EXCHANGE,
    FTL_TAA_READ_TO_GC,
    FTL_MAX_TAA_READ_SUBOPCODE
};

// //------------------------------------Table Related----------------------------
//! @brief: FTL Link/TagId type with 16 NSID ,trim and free total 18 link types.
enum
{                                     //Link tag is NISD(<FTL_NS_COUNT) if  fragment is in root table
    FTL_TABLE_ID_TRIM = FTL_NS_COUNT, //Link tag is trim if  fragment is in trim pool
    FTL_TABLE_ID_FREE,                //Link tag is free if  fragment is in free pool
    FTL_TABLE_ID_MAX
};

//-----------------------------------------------------------------------------

//! @brief: FTL Dump Info Type-------------
enum
{
    FTL_DUMP_INFO_QUEUE = 0,    // 0
    FTL_DUMP_INFO_DEBUG_MODE,   // 1
    FTL_DUMP_INFO_JOB,          // 2
    FTL_DUMP_INFO_LOG,          // 3
    FTL_DUMP_INFO_NSID,         // 4
    FTL_DUMP_LUT_MAX            // 5
};

//! @brief: FTL Dump Test Info Type--------
enum
{
    FTL_LOG_PAGE_TEST = 0,          // 0
    FTL_UPDATE_ROOT_TABLE_TEST,
    FTL_CLEAR_QUEUEINFO,
    FTL_FORMAT_TEST,
    FTL_VAC_CMP,
    FTL_SLC_BADBLK,                 // 5
    FTL_DUMP_TEST_MAX               // 6
};

//! @brief: FTL Dump Info Type-------------
enum
{
    FTL_DUMP_INFO = 0,      // 0
    FTL_DUMP_FUNC_TEST,
    FTL_DUMP_REBUILD,
    FTL_DUMP_TRIM,
    FTL_DUMP_MAX            // 5
};

//! @brief: FTL TAA TEST Type
enum
{
    FTL_TAA_RANDOM_SET_RETURN,
    FTL_TAA_COUNTER,
    FTL_TAA_MAX_TEST
};

enum
{
    FTL_SLC_READ = 0,
    FTL_SLC_WRITE,
    FTL_SLC_OP_MAX
};
//------------------------------------Log and Rebuild Related--------------------
//! @brief: FTL Rebuild TEST Type
enum
{
    FTL_RB_LOG_CLEAR = 0,             // 0
    FTL_RB_LOG_INSERT,
    FTL_RB_LOG_REBUILD_FRAGMENT,
    FTL_RB_FRAGMENT_REBUILD_TABLE,
    FTL_RB_LOG_PP_CHANGE,
    FTL_RB_READ_SSLOG,           // 5
    FTL_RB_SLC_RW,
    FTL_RB_POR_REBUILD,
    FTL_RB_SHUTDOWN,                  // 8
    FTL_RB_LOG_MAX
};

typedef enum
{
    FTL_RB_METHOD_TAA,
    FTL_RB_METHOD_DMA,
    FTL_RB_METHOD_JUMP,
    FTL_RB_METHOD_TABLE_UNC,
    FTL_RB_METHOD_MAX
}RebuildMethod_t;

typedef enum
{
    cSRU_Vac_Zero,
    cSRU_Can_Mid,
    cSRU_Can_Low,
} FtlSruMoveType_t;

//! @brief: FTL Log Type for SPOR rebuild
enum
{
    FTL_LOG_TYPE_LINK      = 0,
    FTL_LOG_TYPE_TABLE_UNC = 1, //need to Add Table Unc type in log
    FTL_LOG_TYPE_TRIM      = 2,
    FTL_LOG_TYPE_UNC       = 3,
    FTL_LOG_TYPE_UPDATE    = 4,
    FTL_LOG_MAX
};

//! @brief: FTL Rebuild status type for log rebuild fragment
enum
{
    FTL_REBUILD_CMD_FREE = 0,
    FTL_REBUILD_CMD_ISSUE,
    FTL_REBUILD_CMD_MAX
};

enum
{
    FTL_DMA_OP_TRIM,
    FTL_DMA_OP_PAGE_LOG,
    FTL_DMA_OP_NANDBLK_INFO,
};

enum
{
    FTL_PAGE_LOG_VALID,
    FTL_PAGE_LOG_UNMAP,
    FTL_PAGE_LOG_UNC,
    FTL_PAGE_LOG_CNT,
};

typedef enum
{
    FTL_VAC_TYPE_DEFAULT = 0,
    FTL_VAC_TYPE_DEC_HOST,
    FTL_VAC_TYPE_DEC_TRIM,
    FTL_VAC_TYPE_DEC_TRIM_CHK_ESN,
    FTL_VAC_TYPE_DEC_ACR_SRC,
    FTL_VAC_TYPE_DEC_ACR_DEST,          //  5
    FTL_VAC_TYPE_DEC_ACR_DUMMY,         //  6
    FTL_VAC_TYPE_IPC_LBALIST,
    FTL_VAC_TYPE_IPC_MSGDIFF,
    FTL_VAC_TYPE_IPC_MSG,
    FTL_VAC_TYPE_IPC_INSERTDIFF,        // 10
    FTL_VAC_TYPE_IPC_PLP,
    FTL_VAC_TYPE_IPC_INSERT,
    FTL_VAC_TYPE_IPC_CHKDIFF,
    FTL_VAC_TYPE_IPC_CHK,
    FTL_VAC_TYPE_IPC_ACRUPDDIFF,        // 15
    FTL_VAC_TYPE_IPC_ACRUPD,            // 16
    FTL_VAC_TYPE_IPC_CLEAN,
    FTL_VAC_TYPE_IPC_CLEANUART,
    FTL_VAC_TYPE_IPC_GCREL,
    FTL_VAC_TYPE_IPC_RUNC,
    FTL_VAC_TYPE_IPC_MCOD_WOD,
    FTL_VAC_TYPE_MAX                    // 22
} FtlVacType_t;

#if (SRS_NANDVUC_BLKMGRINFO == TRUE)
enum
{
    STOREGE_IN_MEDIA,
    RSVD,
    UNMAPPED,
    TRANSLATION_ERROR,
};
enum
{
    MODLE_4TB  = 8,
    MODLE_8TB  = MODLE_4TB*2,
    MODLE_16TB = MODLE_8TB*2,
};
enum
{
    NAND_TLC_MODE,
    NAND_SLC_MODE
};
#endif

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
enum
{
    cTAA_ReadFrag = 0,
    cTAA_CheckList,
    cTAA_Write,
#if(RMW_ENABLE == TRUE)
    cTAA_ReadL2p,
#endif
    cP2L_CmdCount
};
#endif

enum
{
    cLut_UpdateVac4K,                    //  0/< Write host data.
    cLut_UpdateListVac,                  //  1/< Trim list 128K.
    cLut_AcrUpdate,                      //  2/< Test set and return.ACR table update to L2P table.
    cLut_UpdateTrimVac4K,                //  3/< Write host data.
    cLut_UpdateTrimListVac,              //  4/< Trim list 128K.
    cLut_UpdateBgTrimVac,                //  5/< Backgroud trim vac
    #if (TCG_ENABLE)
    cLut_UpdateTcgVac,                //  6/< update Tcg vac
    #endif
    cLut_CmdCount
};

enum
{
    cLutNoneError = 0,
    cLutEraseError,
    cLutProgramError,
    cLutReadError,
};

enum
{
    cLutNsidHaltCore = 0,
    cLutNsidWait,
    cLutNsidRootIdx,
    cLutNsidSendCQ,
    cLutNsidMaxCreate,
};
enum
{
    cCoreData0,         //0
    cCoreData1,         //1
    cCoreBuffer,        //2
    cCoreMaxCnt,        //3
};
enum
{
    cCoreService = 0,  //0
    cCoreWaitStop,     //1
    cCoreStop,         //2
};
enum
{
    cFmtClrNuse = 0,  //0
    cFmtClrFragId,    //1
    cFmtClrSslogUpd,  //2
    cFmtClrL2PTable,  //3
    cFmtCleMax,       //4
};
enum
{
    POR_LAST_LOG = 0,  //0
    POR_FTL_TABLE,     //1
};

//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
//---------------------------PBA format----------------------------------------
typedef union
{
    uint32_t all32;
    struct
    {
        uint32_t clst     : FTL_FRAG_CLUSTER_BITS;  // Architecture name : cluster or Frag.
        uint32_t pageType : FTL_FRAG_PAGETYPE_BITS;
        uint32_t plane    : FTL_FRAG_PLANE_BITS;
        uint32_t block    : FTL_FRAG_RU_BITS;
        uint32_t wl       : FTL_FRAG_16T_WL_BITS;
        uint32_t msb      : FTL_FRAG_16T_MSB_BITS;
        uint32_t rsvd     : FTL_RSVD_PU_BITS;
    };
}FtlReadFioPba_t;
 COMPILE_ASSERT((sizeof(FtlReadFioPba_t) == 4), "FTL Fragment Pba shall be 4 Bytes size");
typedef union
{
    uint32_t all32;
    struct
    {
        uint32_t clst     : FTL_FRAG_CLUSTER_BITS;  // Architecture name : cluster or Frag.
        uint32_t pageType : FTL_FRAG_PAGETYPE_BITS;
        uint32_t plane    : FTL_FRAG_PLANE_BITS;
        uint32_t block    : FTL_FRAG_RU_BITS;
        uint32_t wl       : FTL_FRAG_WL_BITS;
        uint32_t ch       : FTL_FRAG_CH_BITS;
        uint32_t ce       : FTL_FRAG_CE_BITS;
        uint32_t lun      : FTL_FRAG_LUN_BITS;
    }b;
    struct
    {
        uint32_t clst     : FTL_FRAG_CLUSTER_BITS;  // Architecture name : cluster or Frag.
        uint32_t pageType : FTL_FRAG_PAGETYPE_BITS;
        uint32_t plane    : FTL_FRAG_PLANE_BITS;
        uint32_t block    : FTL_FRAG_RU_BITS;
        uint32_t wl       : FTL_FRAG_16T_WL_BITS;
        uint32_t ch       : FTL_FRAG_16T_CH_BITS;
        uint32_t ce       : FTL_FRAG_16T_CE_BITS;
        uint32_t lun      : FTL_FRAG_16T_LUN_BITS;
    }msb;
}FtlFragPba4B_t;
 COMPILE_ASSERT((sizeof(FtlFragPba4B_t) == 4), "FTL Fragment Pba shall be 4 Bytes size");

//----------------------------------------------------------------

typedef struct _FTLLbaInfo_t
{
    uint32_t lba;
    uint32_t nsId      : 16;
    uint32_t rid       : 16;
}FTLLbaInfo_t;
COMPILE_ASSERT((sizeof(FTLLbaInfo_t) == 8), "FTL FTLLbaInfo_t shall be 8 bytes size");

//---------------------------Fragment format-----------------------------------
typedef struct _FtlRootInfo_t
{
    uint32_t        entry;
    uint32_t        fragId;
}FtlRootInfo_t;
COMPILE_ASSERT((sizeof(FtlRootInfo_t) == 8), "FTL Root Info shall be 8 bytes size");

typedef struct
{
    FtlFragPba4B_t pba[FTL_ENTRY_COUNT];
 }FtlFrag_t;
//  COMPILE_ASSERT((sizeof(FtlFrag_t) == 32768), "FTL Frag shall be 32768 bytes size");

//---------------------------Table queue format--------------------------------
typedef struct FtlQueueInfo
{
    uint32_t head;
    uint32_t tail;
    uint32_t cnt;
} FtlQueueInfo_t;

//! @brief: Ftl Current Header
typedef struct
{
    uint32_t blk    : 11;   //0~2047
    uint32_t page   : 10;   //0~1023
    uint32_t die    :  9;   //0~512
    uint32_t plane  :  2;   //0~3
} FtlHeaderInfo_t; // 8 + 2 + 2 + 2 + 2 = 16 Bytes
COMPILE_ASSERT(sizeof(FtlHeaderInfo_t) == 4, "4B only for SSLog Current Header");

//------------------------------------------------------------------------
typedef struct InvIpccVac // NM & HDM
{
    uint32_t sru     : 11;
    uint32_t count   : 21;
} InvIpccVac_t;
COMPILE_ASSERT((sizeof(InvIpccVac_t) == 4), "shall be 4 bytes size");

typedef struct FtlAdminLogPageEntry
{
    union
    {
        uint32_t all32;
        struct
        {
            uint32_t             ru           :16;
            uint32_t             pu           :8;
            uint32_t             status       :2;
            uint32_t             reserve      :6;
        };
    };
}FtlAdminLogPageEntry_t;
COMPILE_ASSERT((sizeof(FtlAdminLogPageEntry_t) == 4), "shall be 4 bytes size");

typedef union FtlDmaAlloc
{
    uint32_t unc;  // trim    opcode: to check this cmd is unc or trim
    uint32_t logPageIdx;  // LogPage opcode: to check save buffer idx;
}FtlDmaAlloc_t;
COMPILE_ASSERT((sizeof(FtlDmaAlloc_t) == 4), "shall be 4 bytes size");

typedef struct FtlPorTblInfo_t
{
    uint64_t addr;
    uint64_t size;
    uint32_t block;
    uint32_t type           : 16;
    uint32_t flushL2P       :  7;
    uint32_t flushLastLog   :  1;
    uint32_t poolCnt        :  1;
    uint32_t retryCnt       :  7;
}FtlPorTblInfo_t; // 8 * 2 + 4 * 2 = 24
COMPILE_ASSERT((sizeof(FtlPorTblInfo_t) == 24), "POR Info shall be 32 bytes size");
typedef struct FtlCeBmpInfo
{
    uint32_t bmpSetIdx;
    uint32_t mask;
    uint32_t oldMsbBmp;
    uint32_t bmpIdx    : 8;
    uint32_t bmpStIdx  : 8;
    uint32_t bmpEdIdx  : 8;
    uint32_t stFragCnt : 8;
}FtlMsbBmpInfo_t; // 8 * 2 + 4 * 2 = 24
COMPILE_ASSERT((sizeof(FtlMsbBmpInfo_t) == 16), "CeBmp Info shall be 16 bytes size");

typedef struct _FtlCMD_t
{
    union
    {
        uint16_t all16;
        struct
        {
            uint16_t opCode    :  3;
            uint16_t taaIdx    :  9;
            uint16_t unc       :  1;
            uint16_t msb       :  1;
            uint16_t rand4K    :  1;
            uint16_t gc        :  1; // do not use
        };
        #if (ACR_TAA_ACCESS_ROOT) // For gc access root
        struct
        {
            uint16_t reserve1  :  3;
            uint16_t rootBufIdx:  6;
            uint16_t index     :  6;
            uint16_t reserve2  :  1;
        };
        #endif
        struct
        {
            uint16_t reserve3  :  3;
            uint16_t taaBufIdx :  5;
            uint16_t gcMsgIdx  :  8;
        };
    };
}FtlCMD_t;
COMPILE_ASSERT((sizeof(FtlCMD_t) == 2), "FtlCMD_t shall be 2 bytes size");
typedef struct _FtlTaaInfo_t
{
    //DW0
    union
    {
        uint32_t laa;
        uint32_t trimEsn;
        uint32_t startPba;
    };
    //DW1
    union
    {
        uint32_t dw1;
        struct
        {
            uint32_t msgIdx       :  9;
            uint32_t cnt          :  7;
            uint32_t nsId         :  5;
            uint32_t reserve      :  11;
            //uint32_t offset       : 16; // 512 * 32 = 16384 ( 15 bit)
        };
    };

    //DW2
    union
    {
        uint32_t dw2;
        struct
        {
            uint32_t  fragId      : (32 - FTL_ENTRY_COUNT_BIT);
            uint32_t  fragEntry   : FTL_ENTRY_COUNT_BIT;
        };
    };
}FtlTaaInfo_t;
COMPILE_ASSERT((sizeof(FtlTaaInfo_t) == 12), "FtlTrimInfo_t shall be 4 bytes size");

typedef struct AUXFtl
{
    uint32_t laa;
    uint32_t nsId    :5;
    uint32_t reserved:27;
}AUXFtl_t;
COMPILE_ASSERT((sizeof(AUXFtl_t) == 8), "shall be 8 bytes size");

typedef struct _FtlRbInfo_t
{
    Paa_t miniPaa;
    uint32_t status;
}FtlRbInfo_t;
COMPILE_ASSERT((sizeof(FtlRbInfo_t) == 8), "shall be 8 bytes size");

typedef struct _FtlRbReadInfo_t
{
    uint64_t addr;
    uint64_t size;
    Paa_t miniPaa;
    uint32_t rsvd;
}FtlRbReadInfo_t;
COMPILE_ASSERT((sizeof(FtlRbReadInfo_t) == 24), "shall be 8 bytes size");

typedef struct _FtlListFrag_t
{
    uint32_t fragId;
    uint32_t startPba;
    uint16_t entryIdx;
    uint16_t msb;
}FtlListFrag_t;
COMPILE_ASSERT((sizeof(FtlListFrag_t) == 12), "shall be 8 bytes size");
typedef struct _Ftl4KFrag_t
{
    uint32_t fragId;
    uint32_t startPba;
}Ftl4KFrag_t;

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct _TAACMD_t
{
    union
    {
        uint16_t all16;

        struct
        {
            uint16_t opCode   : 2;
            uint16_t rsvd     :14;
        } common;

        #if (P2L_TAA_READ_FRAG == TRUE)
        struct
        {
            uint16_t doNotUse : 2;
            uint16_t buffIdx  : 4;
            uint16_t servId   : 5;
            uint16_t seqCnt   : 5;
        } p2l;
        #else
        struct
        {
            uint16_t doNotUse : 2;
            uint16_t buffIdx  :14;
        } p2l;
        #endif

        struct
        {
            uint16_t doNotUse : 2;
            uint16_t buffIdx  :14;
        } l2p;

        #if (RMW_ENABLE)
        struct
        {
            uint16_t  doNotUse  : 2;
            uint16_t  laatype   : 1;
            uint16_t  msgIdx    :13;
        }rmw;
        #endif
    };
}TAACMD_t;
COMPILE_ASSERT((sizeof(TAACMD_t) == 2), "TAACMD_t shall be 2 bytes size");
#endif

typedef struct
{
    uint32_t  bmp;
    uint8_t   remainCnt;
    uint8_t   raidPu;
    uint16_t  writeFailCnt :5;
    uint16_t  eraseFailCnt :5;
    uint16_t  readFailCnt  :5;
    uint16_t  rsvd         :1;
} SlcBadBlock_t;
COMPILE_ASSERT(sizeof(SlcBadBlock_t) == 8, "shall be equal to 8B");

typedef struct TrimInfo
{
    uint32_t trimEsn;
    uint32_t fragId;
    //DW2
    uint32_t issueCnt :13;
    uint32_t doneCnt  :13;
    uint32_t nsId     : 5;
    uint32_t unc      : 1;
}TrimInfo_t;
COMPILE_ASSERT((sizeof(TrimInfo_t) == 12), "shall be 12 bytes size");

typedef struct UncInfo
{
    uint64_t write;
    uint64_t read;
    uint64_t plp;
}UncInfo_t;
COMPILE_ASSERT((sizeof(UncInfo_t) == 24), "shall be 12 bytes size");

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
/// Ftl Backup Data
typedef union
{
    uint8_t all[WARM_BOOT_STS_SIZE_FTL];
    struct{
        uint32_t            ruVac[1662];    // (B5) Size =  4B * 1662 = 6648 -> 1662
        TrimInfo_t          trimInfo;       // (B5) Size = 12B *    1 =   12 ->    3
        uint32_t            plpInfo[2];     // (B5) Size =  8B *    1 =    8 ->    2
        uint32_t            rsvd[381];
    };
} WarmBootBackUpFtl_t;
COMPILE_ASSERT(sizeof(WarmBootBackUpFtl_t) == WARM_BOOT_STS_SIZE_FTL, "Check Ftl of structure!");
#endif

typedef union
{
    uint32_t all32[2];
    struct
    {
        // ------------ DW0 ------------ //
        uint32_t     prevNsid   :16;
        uint32_t     nextNsid   :16;
        // ------------ DW1 ------------ //
        uint32_t     nsidSize   :16;
        uint32_t     reserved   :16;
    };
} FtlNsidNode_t;
COMPILE_ASSERT(sizeof(FtlNsidNode_t) == 8, "FtlNsidNode_t must be 8 bytes");

#if(SRS_NANDVUC_BLKMGRINFO == TRUE)
typedef struct
{
    uint16_t logicalBlk;

} NandSlotMgr_t;
COMPILE_ASSERT(sizeof(NandSlotMgr_t) == 2, "NandSlotMgr_t must be 2 bytes");
typedef struct
{
    NandSlotMgr_t planeSerialNum[NAND_PLANES];

} NandSlotPl_t;
COMPILE_ASSERT(sizeof(NandSlotPl_t) == 2*NAND_PLANES, "NandSlotPl_t must be 4 bytes");
typedef struct
{
    NandSlotPl_t lunSerialNum[FW_MAX_SUPPORTED_LUNS];
} NandSlotCeMgr_t;
COMPILE_ASSERT(sizeof(NandSlotCeMgr_t) == 2*FW_MAX_SUPPORTED_LUNS*NAND_PLANES, "NandSlotCeMgr_t must be 16 bytes");

typedef struct
{
    NandSlotCeMgr_t ceSerialNum[FW_MAX_SUPPORTED_DEVICES];
} NandSlotChMgr_t;
COMPILE_ASSERT(sizeof(NandSlotChMgr_t) == 2*FW_MAX_SUPPORTED_DEVICES*FW_MAX_SUPPORTED_LUNS*NAND_PLANES, "NandSlotChMgr_t must be 64 bytes");

typedef struct
{
    uint32_t        dataStorageLoc;
    uint32_t        PBA;
    uint32_t        fixedRandomizeKey;
    uint8_t         capacityMode;        ///00h:TLC 01h:pSLC
    uint8_t         defectCnt;
    uint8_t         ceNumber;
    uint8_t         chNumber;
    uint8_t         lunNumber;
    uint8_t         planeNumber;
    uint8_t         slotNumber;
    uint8_t         rsvd;
    union
    {
        uint16_t WL;
        struct
        {
            uint16_t    string      :3;
            uint16_t    layer       :8;
            uint16_t    rsvd        :5;
        }b;
    }WlNumber;

    uint8_t         pageType;            /// 00h:slc 01h:L 02h:M 03h:U
    uint8_t         clusterNum;          /// Au
    uint16_t        slotsNum;
    uint16_t        rsvd1;
    uint32_t        rsvd2;
    NandSlotChMgr_t NBASlot[FW_MAX_SUPPORTED_CHANNELS];
    uint32_t        rsvd3[1024-(8+2*FW_MAX_SUPPORTED_CHANNELS*FW_MAX_SUPPORTED_DEVICES*FW_MAX_SUPPORTED_LUNS*NAND_PLANES/4)];

}NandBlockMgrInfo_t;
COMPILE_ASSERT(sizeof(NandBlockMgrInfo_t) == 4096, "NandBlockMgrInfo_t must be 4096 bytes");
#endif

typedef struct
{
    uint32_t Slot0;
    uint32_t Slot1;
    uint32_t Slot2;
    uint32_t Reserved39[125];
} SRS_PR_CYCLE_t;
COMPILE_ASSERT(sizeof(SRS_PR_CYCLE_t) == 512, "Set_Parameter_PR_CYCLE_t be 512");

#if (LUT_TRACELOG_ENABLE)
typedef struct
{
    uint32_t type;
    uint32_t blk;
    uint32_t page;
    uint32_t die;
    uint32_t plane;
} TraceLogFtlTblRebuild_t;
COMPILE_ASSERT((sizeof(TraceLogFtlTblRebuild_t) == 4 * 5), "20B only for tBMSG_LIST");

typedef struct
{
    uint32_t pool;
    uint32_t queueHead;
    uint32_t queueTail;
    uint32_t queueCnt;
} TraceLogQueueInfo_t;
COMPILE_ASSERT((sizeof(TraceLogQueueInfo_t) == 4 * 4), "16B only for tBMSG_LIST");

typedef struct
{
    uint32_t nsid;
    uint32_t rootAddr;
    uint32_t rootSize;
} TraceLogCreateRoot_t;
COMPILE_ASSERT((sizeof(TraceLogCreateRoot_t) == 4 * 3), "12B only for tBMSG_LIST");
#endif
//-------------------------------------------------------
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern uint64_t                gFtlFragStartAddr;
extern uint32_t*               gFtlTable;
extern uint32_t                gNsidStartIdx[FTL_NS_COUNT];
extern uint32_t*               gFtlMsbBmp;

extern uint8_t                 gDebug;

extern FtlFragPba4B_t*         gFtlReadPba;
extern FtlFragPba4B_t*         gFtlWritePba;

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
extern Pba_t                   gPbaFastBuffer[NUMBER_OF_HW_IO_CMD];
extern Pba_t*                  gPbaBuffer;
extern FtlHeaderInfo_t         gFtlCurHdr[MINIRU_STATE_MAX];
extern PlacementMgr_t*         gPlmtMgr;
extern uint16_t*               gFtlRelRu;
extern FtlNsidNode_t*          gFtlNsidNode;
#endif
extern NfInfo_t                gNfInfo;
extern uint8_t                 gFtlMsbEnable;
extern FtlQueueInfo_t          gFtlQueueInfo[FTL_ROOT_TABLE_POOL];
extern FtlFrag_t*              gFragBuffer;
extern FtlAdminLogPageEntry_t* gAdminLogPageBuffer;
#if(SRS_NANDVUC_BLKMGRINFO)
extern NandBlockMgrInfo_t*     gAdminNandBlockMgrBuffer;
#endif
extern uint16_t                gTaaCnt;
extern uint16_t                gMediaReqCnt[BE_CPU_NUM];
extern FtlFragPba4B_t*         gFtlReadPba;
extern FtlTaaInfo_t*           gFtlTaaInfo;


extern uint32_t                gTimer;
extern FtlFragLink_t*          gFtlLink;
extern TimerTick_t             gLastTickLut;
extern uint32_t                gTimerLut;
extern FtlPorTblInfo_t         gFtlPorInfo;
extern uint32_t*               gTrimESN;
extern uint32_t*               gFtlSRUVac;
extern uint32_t                gNuse[FTL_NS_COUNT];
extern uint32_t                gFormatCleanAll;

extern uint8_t                 gLutProcShutdown;
extern AUXFtl_t*               gFtlAuxBufAddr;
extern SlcBadBlock_t*          gSlcBadBlk;
extern uint8_t                 gStopBgTrim;
extern TrimInfo_t              gTrimInfo;
extern UncInfo_t               gUncInfo;
extern FtlFragPba4B_t*         gUnmap;
extern FtlFragPba4B_t*         gUnc;
extern FtlQueueInfo_t          gFtlNsidInfo;
extern uint8_t                 gPorRaidRetryCnt;
extern uint32_t                gPorReadBadRu[FTL_POR_GRUOP];
extern uint8_t                 gPorReadBadDie[MINISRU_PER_DIE * FTL_POR_GRUOP];

#if (POR_FTL_RAID_RECOV_DEBUG_TEST)
extern uint8_t                 gPorFtlRaidTest[4];
extern Paa_t                   gMiniPaaLastLog;
extern Paa_t                   gMiniPaaFtlTable;
#endif
//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
                    Error_t             FTL_OneTimeInit(InitBootMode_t initMode);
                    void                FTL_InitLink(void);

                    FtlRootInfo_t       FTL_LookUpRootTable(FTLLbaInfo_t lbaInfo);

                    Paa_t               FTL_GetFreePage(uint32_t flushType);
                    void                FTL_DumpInfo(uint32_t* param);
                    void                FTL_UpdateLink(uint32_t tableId, uint32_t fragId , uint32_t lba, uint32_t nsId);

                    uint32_t            FTL_UpdateRootTable(FTLLbaInfo_t lbaInfo);
                    uint8_t             FTL_ProcDma(uint32_t opCode , uint32_t fragId, uint32_t entryS, uint32_t count, FtlDmaAlloc_t dmaAlloc, uint8_t nsId);

                    void                FTL_UpdateL2P(MsgUpdtL2P_t* pMsg, uint32_t wdrCnt, uint32_t* fragId, uint32_t* writeIdx, uint32_t hostCmdId, uint32_t maxWdrCnt);
                    uint8_t             FTL_NandJob(Paa_t paa, uint64_t addr, uint8_t update, uint8_t css, uint8_t flushType);
                    void                FTL_IssueHalXorJob(XorCmdType_t cmd, uint64_t srcAddr ,uint64_t dstAddr , uint32_t byteCount, uint32_t blockCnt,uint32_t pattern ,XorCallBackFunc_t callBackFunc);
                    uint8_t             FTL_UpdateAdminLogPageEntry(uint32_t nsId , uint32_t offset , uint32_t cnt);
                    //void                FTL_LookupRoot(MsgUpdtL2P_t* pMsg);
                    uint8_t             FTL_UpdateNandBlockMgrEntry(uint32_t nsId , uint32_t offset , uint32_t cnt);
                    void                FTL_SsLogPowerOnRebuild();
                    void                FTL_IssueTaaRandom(uint32_t funcId , TaaSqEntry_t* pTaaSq ,uint16_t cmdId ,uint64_t taaAddr, uint32_t value);
//---------------------SsLog.c Used----------
                    void                FTL_IssueTaaRandom(uint32_t funcId , TaaSqEntry_t*  pTaaSq ,uint16_t cmdId ,uint64_t taaAddr, uint32_t value);
                    void                FTL_DumpLink( FtlFragLink_t* link , int index);
                    void                FTL_PreFormat(void);
//---------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
                    tFMSG_CMD_STATUS    FTL_FlushAccessTable(void);
                    uint32_t            FTL_RebuildTable(void);
                    void                FTL_DumpFtlTable(uint16_t pool, uint32_t cnt, uint32_t nsId);
                    void                FTL_StoreToStatic(WarmBootBackUpFtl_t* ptr);
                    void                FTL_LoadFromStatic(WarmBootBackUpFtl_t* ptr);
                    uint32_t            FTL_RebuildStart(void);
                    uint32_t            FTL_RebuildLastLog(void);
                    void                FTL_InitDramTable(void);
                    void                FTL_LoadSysFTLInfo(void);
ATTR_ALWAYS_INLINE  void                FTL_ProcTaaReq(void);
                    void                FTL_CopyBuffer(uint32_t dstAddr, uint32_t srcAddr, uint32_t size);
                    void                FTL_InitVac(void);
                    tFMSG_CMD_STATUS    FTL_ShutHandleTable(void);
                    tFMSG_CMD_STATUS    FTL_ShutDummy(LutAdminCmdMsg_t* pMsg);
                    void                FTL_ChangePorRaidGroup(void);
                    void                FTL_ProcPorRaidRecover(void);
                    void                FTL_ProcPorRaidCloseWl(Paa_t miniPaa, uint8_t flushType);
                    Paa_t               FTL_ProcPorRaid(Paa_t paa, bool Read);
                    void                FTL_UpdateRandomL2P(MsgUpdtL2P_t* pMsg, uint32_t laa, uint32_t fragId, Pba_t* pba, uint32_t opCode);
                    void                FTL_NsidPop(uint16_t nsid);
                    void                FTL_NsidPushTail(uint16_t nsid);
                    void                FTL_NsidCreateRootAddr(uint16_t nsid, uint32_t size);
#endif
                    void                FTL_ReleaseTableBlock(uint8_t pool, uint8_t all);
                    void                FTL_IpccUpdateSruPool(uint16_t sRu, FtlSruMoveType_t type);
                    void                FTL_DecreaseVac(uint16_t ru, uint32_t count, FtlVacType_t type);
                    void                FTL_IssueTaaList(uint32_t funcId , uint16_t cmd ,uint32_t writeLen, uint64_t taaAddr, uint64_t readAddr, uint64_t writeAddr);
                    void                FTL_SaveShutdownInfo(void);
                    uint8_t             FTL_ChkBadBlock(Paa_t paa);
                    void                FTL_SetBadBlock(uint16_t sru, uint16_t die, uint8_t errType);
                    void                FTL_InitPorInfo(void);
                    void                FTL_VacCheck(void);
                    FtlRbInfo_t         FTL_FlashReadTable(uint64_t addr, uint64_t size, Paa_t miniPaa, uint8_t tableType);
                    FtlRbReadInfo_t     FTL_FlashReadFio(uint64_t addr, uint64_t size, Paa_t miniPaa);

                    void                FTL_DumpFtlTable(uint16_t pool, uint32_t cnt, uint32_t nsId);
                    void                FTL_DumpFuncInfo(uint32_t *param);
                    void                FTL_UpdateMsbVac(MsgUpdtMSB_t *pMsg);
                    void                FTL_PushBlockToCandidateAfterRootClear(void);
                    void                FTL_PushBlockToFree(void);
                    Paa_t               FTL_GetNextPage(Paa_t paa);
                    void                FTL_TraceLog(uint32_t logId , uint32_t p2 , uint32_t p3 , uint32_t p4,uint32_t p5,uint32_t p6);
#if (TCG_ENABLE)
                    void                FTL_SanitizePushBlockToFree(void);
#endif

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
ATTR_ALWAYS_INLINE  void                FTL_ProcBufferTaaReq(void);
                    void                FTL_CopyBuffer(uint64_t dstAddr, uint64_t srcAddr, uint32_t size);
#endif

//-----------------------------------------------------------------------------
//  Inline function reference
//-----------------------------------------------------------------------------
static FtlFragPba4B_t FTL_FillPaaWl(FtlFragPba4B_t pba, uint32_t* msbPba, uint16_t wl, uint16_t pu)
{
    if(gFtlMsbEnable)
    {
        pba.msb.wl  = wl;
        *msbPba     = wl >> FTL_FRAG_16T_WL_BITS;
        pba.msb.ch  = DIE_TO_CH(pu);
        pba.msb.ce  = DIE_TO_CE(pu);
        pba.msb.lun = DIE_TO_LN(pu);
    }
    else
    {
        pba.b.wl    = wl;
        *msbPba     = 0;
        pba.b.ch    = DIE_TO_CH(pu);
        pba.b.ce    = DIE_TO_CE(pu);
        pba.b.lun   = DIE_TO_LN(pu);
    }
    return pba;
}

#if (VPINFO_ENABLE == TRUE)
static inline void FTL_FragPba4BToGetNextPba(uint8_t* plIdx, uint8_t plCnt, uint8_t plBmp, FtlFragPba4B_t* startPba, uint32_t taaCnt)
{
    uint8_t frag = startPba->b.clst;

    if(++frag >= FTL_FRAG_NUM)
    {
        frag = 0;
        if(++(*plIdx) >= plCnt)
        {
            uint8_t pageType = startPba->b.pageType;
            *plIdx = 0;

            if(++pageType >= FTL_PAGE_TYPE_NUM)
            {
                pageType = 0;
            }
            startPba->b.pageType = pageType;
        }
        startPba->b.plane = FTL_GET_PLIDX(plBmp, *plIdx);
    }
    startPba->b.clst = frag;
}
#else
static inline void FTL_FragPba4BToGetNextPba(FtlFragPba4B_t*  startPba, uint32_t taaCnt)
{
    uint8_t frag = startPba->b.clst;

    if(++frag >= FTL_FRAG_NUM)
    {
        uint8_t plane = startPba->b.plane;
        frag = 0;
        if(++plane >= FTL_PLANE_NUM)
        {
            uint8_t pageType = startPba->b.pageType;
            plane = 0;

            if(++pageType >= FTL_PAGE_TYPE_NUM)
            {
                pageType = 0;
                if(taaCnt) ASSERT(0);
            }
            startPba->b.pageType = pageType;
        }
        startPba->b.plane        = plane;
    }
    startPba->b.clst             = frag;
}
#endif

#if (VPINFO_ENABLE == TRUE)
#define FTL_MsgPbaToFragmentPba4B(PBA, MSB_PBA, PL_IDX) \
({ \
    FtlFragPba4B_t fragPba4B = {0}; \
    uint16_t wl   = (PBA->paaL.page / FTL_PAGE_TYPE_NUM); \
    uint8_t plNum = (PBA->paaL.ofst >> 2); \
    *PL_IDX = (plNum % PBA->paaL.plCnt); \
    fragPba4B.b.clst     = FTL_GET_2N_MOD(PBA->paaL.ofst, FTL_FRAG_NUM); \
    fragPba4B.b.pageType = ((plNum / PBA->paaL.plCnt) % FTL_PAGE_TYPE_NUM); \
    fragPba4B.b.plane    = FTL_GET_PLIDX(PBA->plBmp, *PL_IDX); \
    fragPba4B.b.block    = PBA->paaL.ru; \
    fragPba4B            = FTL_FillPaaWl(fragPba4B, MSB_PBA, wl, PBA->puIdx); \
    fragPba4B; \
})
#else
#define FTL_MsgPbaToFragmentPba4B(PBA, MSB_PBA) \
({ \
    FtlFragPba4B_t fragPba4B = {0}; \
    uint16_t wl = (PBA->paaL.page / FTL_PAGE_TYPE_NUM); \
    uint8_t plNum = (PBA->paaL.ofst >> FTL_FRAG_BITS); \
    uint8_t plIdx = (plNum & (FTL_PLANE_NUM - 1)); \
    fragPba4B.b.clst     = FTL_GET_2N_MOD(PBA->paaL.ofst, FTL_FRAG_NUM); \
    fragPba4B.b.pageType = ((plNum >> FTL_PLANE_BITS) % FTL_PAGE_TYPE_NUM); \
    fragPba4B.b.plane    = plIdx; \
    fragPba4B.b.block    = PBA->paaL.ru; \
    fragPba4B            = FTL_FillPaaWl(fragPba4B, MSB_PBA, wl, PBA->puIdx); \
    fragPba4B; \
})
#endif

static uint32_t FTL_FillFioPaaAddr(FtlFragPba4B_t pba, uint32_t msbPba)
{
    FtlReadFioPba_t fioPba;

    fioPba.all32 = pba.all32;
    fioPba.msb   = msbPba;
    fioPba.rsvd  = 0;
    return fioPba.all32;
}

// static FtlFragPba4B_t FTL_LogPbaToFragPba4B(FtlLogLsbPba_t logPba ,uint8_t pbaFrag , uint32_t* msbCe)
// {
//     FtlFragPba4B_t fragPba4B;
//     fragPba4B.all32      = logPba.all;
//     fragPba4B.b.clst     = pbaFrag;
//     fragPba4B.b.pageType = logPba.b.pageType;
//     fragPba4B.msb.ce     = (logPba.b.ce & 3);
//     *msbCe               = (logPba.b.ce >> 2);
//     fragPba4B.msb.lun    = logPba.b.lun;
//     return fragPba4B;
// }
// // TODO : Fix Msb Wl
// #define FTL_FRAGPBA2LOGPBA(LOG_PBA, FRAG_PBA, MSB_PBA, UNC_RD) \
// { \
//     LOG_PBA.all         = FRAG_PBA.all32; \
//     LOG_PBA.b.pageType  = FRAG_PBA.b.pageType; \
//     LOG_PBA.b.uncRead   = UNC_RD; \
//     LOG_PBA.b.ce        = FRAG_PBA.msb.ce; \
//     LOG_PBA.b.lun       = FRAG_PBA.msb.lun; \
// }
//-----------------------------------------------------------------------------
/**
    FTL Pop Queue function

    @param[in]  pool  pop queue pool

**/
//-----------------------------------------------------------------------------
static uint32_t FTL_PopQueue(uint32_t pool)
{
    uint32_t offset;
    uint32_t fragId;

    offset = (pool * FTL_FRAG_COUNT + gFtlQueueInfo[pool].head);
    fragId = gFtlTable[offset]; //get fragment Id from Ftl table queue

    if ((gFtlQueueInfo[pool].cnt == 0) || (fragId >= FTL_HOST_FRAG_COUNT))
    {
        FTL_TRACELOG5(FTL_ERROR_TRACE_ID(1) , fragId, pool, gFtlQueueInfo[pool].tail, gFtlQueueInfo[pool].cnt);

        Debug_Log(cLogFtl ,cLogError , ("[FTL] Pop Queue Failed! Because queue cnt is empty or gFtlTable entry is FTL_UNMAP\n"));
        Debug_Log( cLogFtl, cLogInfo, ("[FTL] fragId|%8X offset|%2d pool|%2d head|%2d tail|%2d cnt|%2d gTaaCnt|%2d\n",
            fragId, offset, pool, gFtlQueueInfo[pool].head, gFtlQueueInfo[pool].tail, gFtlQueueInfo[pool].cnt, gTaaCnt ));

        FTL_DumpFtlTable(pool, FTL_HOST_FRAG_COUNT, 0);

        ASSERT(0);
    }

    gFtlTable[offset] = FTL_UNMAP;
    gFtlQueueInfo[pool].cnt--;
    if(++gFtlQueueInfo[pool].head >= FTL_HOST_FRAG_COUNT)  gFtlQueueInfo[pool].head = 0;

    return fragId;
}
static void FTL_PushQueue(uint32_t pool, uint32_t fragId)
{
    uint32_t offset;

    if ((gFtlQueueInfo[pool].cnt >= FTL_HOST_FRAG_COUNT) ||  ((fragId >= FTL_HOST_FRAG_COUNT) && pool != FTL_TRIM_TABLE_POOL))
    {
        FTL_TRACELOG5(FTL_ERROR_TRACE_ID(0) , fragId, pool, gFtlQueueInfo[pool].tail, gFtlQueueInfo[pool].cnt);
        Debug_Log(cLogFtl ,cLogError , ("[FTL] Push Queue Failed! cnt is fill up! fragId|%8X pool|%2d tail|%2d cnt|%2d\n",
            fragId, pool, gFtlQueueInfo[pool].tail, gFtlQueueInfo[pool].cnt));
        ASSERT(FALSE);
    }
    offset = pool * FTL_FRAG_COUNT + gFtlQueueInfo[pool].tail;
    gFtlTable[offset]  = fragId;
    gFtlQueueInfo[pool].cnt++;

    if(++gFtlQueueInfo[pool].tail >= FTL_HOST_FRAG_COUNT)  gFtlQueueInfo[pool].tail = 0;
}

static uint32_t FTL_PopPushQueue(uint32_t srcPool, uint32_t dstPool)
{
    uint32_t fragId;

    fragId = FTL_PopQueue(srcPool);
    FTL_PushQueue(dstPool, fragId);
    return fragId;
}
