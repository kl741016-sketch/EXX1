/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
#pragma once

//=============================================================================
//
//! @file
//! @brief Header file for Cache API
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include
//-----------------------------------------------------------------------------
#include "DeviceTypes.h"
#include "DeviceDataFormat.h"
#include "MessageTypes.h"
#include "CacheInc.h"
#include "WarmBootStatistics.h"
#include "FtlCommon.h"

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN && ENABLE_GC == TRUE)
#include "Gc.h"
#elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#include "WarmBootStatistics.h"
#endif
#if (XOR_CQ_ENABLE_CPU == TRUE)
#include "Xor.h"
#include "HalXor.h"
#endif
//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
#define BUFFER_DEFAULT_SIZE         (4 * KBYTE) // (4 * KBYTE + 64 + 4) AU + PI + BCRC

#define BUF_NULL_START              (0)
#define GC_BUF_UNALLOC_IDX          (WORD_MASK)
#define GC_BUF_MAX_IDX              ((GCBUFFER_AU_COUNT)/CACHE_FLUSH_ONE_DIE_CNT)
#define GC_IDX_GROUP_NUM            (GC_BUF_MAX_IDX >> 5)
#define BUF_NULL_CNT                (1)
#define BUF_NULL_END                (BUF_NULL_START + BUF_NULL_CNT - 1)
#define BUF_WR_START                (BUF_NULL_END + 1)

#if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
#define BUFFER_HASH_SHIFT           (8)  // 256 Die
#else
#define BUFFER_HASH_SHIFT           (7)  // 128 Die
#endif

#define BUFFER_HASH_COUNT           (1 << BUFFER_HASH_SHIFT)
#define BUFFER_HASH_MASK            (BUFFER_HASH_COUNT - 1)

#define BUFFER_S_SEQ_IDLE           (0)
#define BUFFER_S_SEQ_READ           (B_0)
#define BUFFER_S_SEQ_WRITE          (B_1)
#define BUFFER_S_SEQ_FILLUP         (B_2)

#define BUFFER_S_SEQ_MASK           (BUFFER_S_SEQ_READ | BUFFER_S_SEQ_WRITE | BUFFER_S_SEQ_FILLUP)
#define MAX_BUF_CNT_PER_PU          (2)
// Cache Frontend Status
#define BUFFER_S_XFER_READ          (B_3)
#define BUFFER_S_XFER_WRITE         (B_4)
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define HOST_STREAM_ID_4K           (0)
#define HOST_STREAM_ID_4K8          (1)
#define HOST_STREAM_ID_4K64         (2)
#define GC_STREAM_ID                (NORMAL_STREAM_COUNT)
#define GC_STREAM_ID_CLOSE          (GC_STREAM_ID + 1)
#define HOST_STREAM_ID_START        (HOST_STREAM_ID_4K)
#define PLMTID(PU,STRM)             ((PU) * MAX_STREAM_NUM + (STRM))
#define BUFADD_TO_IDX(P)            (((P) < (uint64_t)gWBufferStartAddr)? ((((P) - (uint64_t)gWFastBufferStartAddr) / sizeof(WrBuf_t)) + W_FAST_BUF_START_IDX) : (((P) - (uint64_t)gWBufferStartAddr) / sizeof(WrBuf_t)))
#define WBUFFER_GP_COUNT            ((WBUFFER_ENTRY_COUNT - 1) >> 5)
#define GET_WRBUFIDX_FROM_PTR(P)    ((P) - gWrBufNodeAddr)
#define PLMT_BUFFMGR(PID)           (gPlmtBufMgr[(PID)])
#define BUFIDX_OF_PLID(PID)         (gPlmtBufMgr[(PID)].alocIdx)
#define GET_BUFF_HASH_CODE(PAA)     ((PAA) & BUFFER_HASH_MASK)
#define BUFF_HASH_CNT               (gNfInfo.numDie)
#define WBUFF_ADDR(IDX, OFST, STRM) (((IDX) < W_FAST_BUF_START_IDX) ? ((uint64_t)gWBufferStartAddr + (IDX) * WBUFFER_ENTRY_SIZE + (OFST * gStreamSsdSize[STRM])) : ((uint64_t)gWFastBufferStartAddr + ((IDX) - W_FAST_BUF_START_IDX) * WBUFFER_ENTRY_SIZE + (OFST * gStreamSsdSize[STRM])))
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#define GC_BUF_CNT_QUICK_CHECK      (gGcBufMgr.totalCnt)
#define CLR_GC_ACT_BUF_IDX(G,B)     (gGcBufMgr.freeBmp[G] &= ~(BIT(B)))
#define SET_GC_ACT_BUF_IDX(G,B)     (gGcBufMgr.freeBmp[G] |=  (BIT(B)))
#define GC_BUF_ADDR(IDX, OFST, STRM)(((IDX) < GC_BUF_MAX_IDX) ? ((uint32_t)gGCBuffer + (IDX) * WBUFFER_ENTRY_SIZE + (OFST * gStreamSsdSize[STRM])) : ((uint32_t)gWFastBufferStartAddr + ((IDX) - GC_BUF_MAX_IDX) * WBUFFER_ENTRY_SIZE + (OFST * gStreamSsdSize[STRM])))
#endif

#define DATA2BUFF_RELBLK(S,PU)      ((uint32_t)((cBufferOpReleaseBlock) | (S << OP_IPCBITS) | (PU << OTHER_SHIFT)))
#define DATA2BUFF_RELBUFF(B)        ((uint32_t)((cBufferOpReleaseBuff) | ((B) << OP_IPCBITS)))
#define DATA2BUFF_CLOSEWL(S,WL,C)   ((uint32_t)((cBufferOpCloseWL) | ((S) << OP_IPCBITS) | (WL << OTHER_SHIFT) | (C << (OTHER_SHIFT + WL_IPCBITS))))

#if(_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN && RMW_ENABLE)
#define BUF_CHK_RCNT(E, BUFIDX)             ((E.sts >= BUF_STS_FLUSHDONE) && (E.rcnt0 == 0) && (E.rcnt1 == 0) && (gDmaProcCnt[BUFIDX] == 0))
#define BUF_CHK_RCNT_X(E, BUFIDX)           ((E.rcnt0 == 0) && (E.rcnt1 == 0) && (gDmaProcCnt[BUFIDX] == 0))
#define RMW_RCNT_INIT(BUFIDX)               (gDmaProcCnt[BUFIDX] = 0)
#else
#define BUF_CHK_RCNT(E, BUFIDX)             ((E.sts >= BUF_STS_FLUSHDONE) && (E.rcnt0 == 0) && (E.rcnt1 == 0))
#define BUF_CHK_RCNT_X(E, BUFIDX)           ((E.rcnt0 == 0) && (E.rcnt1 == 0))
#define RMW_RCNT_INIT(BUFIDX)
#endif

#if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
    #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
    #define BUFF_LAA_OFST(FG, PL, PG)   ((FG) + (PL)*4 + (PG)*16)
    #else
    #define BUFF_LAA_OFST(FG, PL, PG)   ((FG) + (PL)*4 + (PG)*8)
    #endif
#else
    #define BUFF_LAA_OFST(FG, PL, PG)   ((FG) + (PL) * gNfInfo.numFrag + (PG)* gNfInfo.numFrag * gNfInfo.numPlane)
#endif

#if (VPINFO_ENABLE == TRUE)
    #define BUFF_VPINFO_LAA_OFST(FG, PL, PG, PLCNT)   ((FG) + (PL) * gNfInfo.numFrag + (PG)* gNfInfo.numFrag * PLCNT)
    #define BUFF_VPINFO_OFST(BMP, PL)   ({              \
        uint32_t ofst = 0, pos = 0;                     \
        for (uint32_t i = 0; i < gNfInfo.numPlane; i++) \
        {                                               \
            if (BMP & BIT(i))                           \
            {                                           \
                if (ofst == PL)                         \
                {                                       \
                    break;                              \
                }                                       \
                pos++;                                  \
            }                                           \
            ofst++;                                     \
        }                                               \
        pos;                                            \
    })
#endif
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct
{
    union
    {
        struct
        {
            uint32_t          bufIdx:16;
            uint32_t          ofst  :8; // 4K Based.
            uint32_t          cnt   :8; // 4K Based.
        };
        uint32_t all32;
    };
} WrBuffInfo_t;
typedef struct
{
    uint32_t          freeCnt;
    uint32_t          lastIdx;
} WrBufManager_t;

typedef struct
{
    uint16_t          alocIdx;
} PlmtBufMgr_t;
COMPILE_ASSERT(sizeof(PlmtBufMgr_t) == 2, "2B only for LP");

typedef struct
{
    uint16_t          nextIdx;
} WrBufNode_t;
typedef struct
{
    WrBufNode_t*      head;
    WrBufNode_t*      tail;
    uint32_t          buffCnt:16;
    uint32_t          maxAlocCnt:16;
} WrBufMgr_t;

typedef struct
{
    uint8_t          buff[WBUFFER_ENTRY_SIZE];
} WrBuf_t;

typedef enum
{
    BUF_STS_FREE = 0,
    BUF_STS_USE,
    BUF_STS_FLUSH,
    // BUF_STS_FLUSHING,
    BUF_STS_FLUSHDONE,
    BUF_STS_DELETE,
    BUF_STS_CNT
} tBUF_STATUS;

typedef enum
{
    BUF_DBG_NULL = 0xFFF7,
    BUF_DBG_1,
    BUF_DBG_2,
    BUF_DBG_3,
    BUF_DBG_4,
    BUF_DBG_5,
    BUF_DBG_6,
    BUF_DBG_7,
    BUF_DBG_8,
} tBUF_DBG;
typedef struct
{
    //DW 0
    uint32_t            paaL    :22; //(RU_BITS + PAGE_BITS)
    uint32_t            puIdx   : 8; // 0~255
    uint32_t            rsvd0   : 2;

    //DW 1
    uint32_t            sts     : 3;
    uint32_t            next    :10; // 1~511
    uint32_t            prev    :10; // 1~511
    uint32_t            nextfix : 9;

    //DW 2
    volatile uint32_t   rcnt0;          //Data0 use

    //DW 3
    volatile uint32_t   rcnt1;          //Data1 use
} BuffEntry_t;
COMPILE_ASSERT(sizeof(BuffEntry_t) == 16, "Buff Entry must be 16B only");
typedef struct
{
    //DW 0
    volatile uint32_t   buffIdx;
    volatile uint32_t   hashcnt;
} BuffHash_t;
COMPILE_ASSERT(sizeof(BuffHash_t) == 8, "Buff Hash must be 8B only");
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
typedef struct
{
    uint8_t         infRCnt;
} BuffInfo_t;
COMPILE_ASSERT(sizeof(BuffInfo_t) == 1, "Buff Entry must be 1B only");

typedef struct ATTR_PACKED
{
    //dw 0
    // uint32_t startBufIdx    :16;
    uint32_t readDoneCnt    :16;
    uint32_t minWriteCnt    :16;
    //dw 1
    uint32_t progPu         : 9;    //  128 :  256 :  8
    uint32_t destRu         :12;    //  915 : 1662 : 11
    uint32_t progWl         :10;    // 2430 : 1344 : 12
    uint32_t rsvd1          : 1;
    #if (VPINFO_ENABLE == TRUE)
    //dw 2
    VPINFO_t vpInfo;
    #endif
    uint16_t acrIdx;
} GcBufInfo_t;
#if (VPINFO_ENABLE == TRUE)
COMPILE_ASSERT(sizeof(GcBufInfo_t) == 12, "Gc Buff Info must be 12B only");
#else
COMPILE_ASSERT(sizeof(GcBufInfo_t) == 10, "Gc Buff Info must be 10B only");
#endif

typedef struct
{
    uint32_t*   freeBmp;
    uint32_t    totalCnt;
    uint8_t*    freeCnt;
} GcBufMgr_t;
COMPILE_ASSERT(sizeof(GcBufMgr_t) == 12, "Gc Buff Mgr must be 12B only");

typedef union
{
    uint8_t all[WARM_BOOT_STS_SIZE_BUFMGR];
#if (CHK_FW_TYPE(FW_NORMAL))
    struct{
        PlmtBufMgr_t        plmtBufMgr[2];
    };
#endif
} WarmBootBackUpBufMgr_t;
COMPILE_ASSERT(sizeof(WarmBootBackUpBufMgr_t) == WARM_BOOT_STS_SIZE_BUFMGR, "Check BUF MGR of structure!");
#endif

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
// inline void Buffer_InsertLaa(uint32_t bufIdx, uint32_t ofst, uint32_t laa, uint32_t cnt)
#define BUFFER_INSERT_LAA(OFST, LAA_START, COUNT) \
do{ \
    uint32_t ofst = OFST; \
    uint32_t cnt  = COUNT; \
    while(cnt--) \
    { \
        gBuffLaaTable[ofst++] = LAA_START++; \
    } \
}while(FALSE)

// inline uint16_t BuffMgr_Aloc(uint16_t plmtID, uint32_t paaL, uint32_t puId)
#define BUFFER_ALLOC(PLMGR, PAAL, PUID, GCACT) \
({ \
    uint32_t     buffIdx = BUF_NULL_START; \
    if ((gFastWriteBufBmp) && (GCACT == FALSE)) \
    { \
        buffIdx = GET_FIRST_ACT_BIT_FROM_BMP(gFastWriteBufBmp); \
        gFastWriteBufBmp &= ~(BIT(buffIdx)); \
        buffIdx += W_FAST_BUF_START_IDX; \
        BUFFER_INSERT(buffIdx, PUID, PAAL); \
        PLMGR->alocIdx = buffIdx; \
    } \
    else if (gWrBufCnt) \
    { \
        WrBufNode_t* pBuffNode = gWrBufMgr.head; \
        if (pBuffNode == gWrBufMgr.tail) \
        { \
            gWrBufMgr.head = gWrBufMgr.tail = NULL; \
        } \
        else \
        { \
            gWrBufMgr.head = &gWrBufNodeAddr[pBuffNode->nextIdx]; \
        } \
        pBuffNode->nextIdx = BUF_NULL_START; \
        buffIdx = GET_WRBUFIDX_FROM_PTR(pBuffNode); \
        gWrBufCnt--; \
        BUFFER_INSERT(buffIdx, PUID, PAAL); \
        PLMGR->alocIdx = buffIdx; \
    } \
    buffIdx; \
})

// ATTR_ALWAYS_INLINE void Buffer_Insert(uint16_t buffIdx, uint16_t puId, uint32_t paaL)
#define BUFFER_INSERT(BUFIDX, PUID, PAA_L) \
do{ \
    uint16_t hashCode; \
    BuffEntry_t entry = {0}; \
    entry.paaL      = PAA_L; \
    entry.puIdx     = PUID; \
    entry.sts       = BUF_STS_USE; \
    RMW_RCNT_INIT(BUFIDX);\
    gWrBufInfo[BUFIDX].infRCnt = 0; \
    hashCode = gBuffHashTable[PUID].buffIdx; \
    if (hashCode) \
    { \
        gBuffEntry[hashCode].prev  = BUFIDX; \
        entry.next    = hashCode; \
        entry.nextfix = hashCode; \
    } \
    gBuffEntry[BUFIDX] = entry; \
    gBuffHashTable[PUID].buffIdx = BUFIDX; \
    gBuffHashTable[PUID].hashcnt ++; \
}while(FALSE)
#endif
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern uint8_t*            gWBufferStartAddr;
extern PlmtBufMgr_t*       gPlmtBufMgr;
extern BuffEntry_t*        smBuffEntry;
extern BuffEntry_t*        gBuffEntry;
extern WrBufMgr_t          gWrBufMgr;
extern WrBufNode_t*        gWrBufNodeAddr;
extern uint32_t*           gBuffLaaTable;
extern BuffHash_t*         gBuffHashTable;
extern uint32_t*           gBuffHoldBmp;
#if (VPINFO_ENABLE == TRUE)
extern VPINFO_t*           gBufVpInfo;
#endif

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
extern BuffInfo_t*         gWrBufInfo;
extern uint16_t            gWrBufCnt;
extern uint32_t            gFastWriteBufBmp;
extern uint8_t*            gWFastBufferStartAddr;
extern uint8_t*            gGCBuffer;
extern uint8_t*            gGCAuxBuffer;
extern GcBufMgr_t          gGcBufMgr;
extern GcBufInfo_t*        gGcBufInfo;

#if(RMW_ENABLE)
extern uint8_t*            gDmaProcCnt;
#endif
#endif
extern BuffHash_t*         smBuffHashTable;
extern uint32_t            smBuffLaaTable;
#if (VPINFO_ENABLE == TRUE)
extern uint32_t            smBuffVpInfo;
#endif
//  Interface functions:
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
                    void        BufMgr_OneTimeInit(InitBootMode_t initMode);
                    void        BufMgr_Update_WriteBuf(uint32_t plmtID, uint32_t Nlb);
                    uint16_t    BuffMgr_Aloc(uint16_t plmtID, uint32_t paaL, uint32_t puId);
                    void        Buffer_InsertLaa(uint32_t bufIdx, uint32_t ofst, uint32_t laa, uint32_t cnt);
                    void        BufMgr_DumpInfo(uint8_t level, uint32_t param1);
                    void        Buffer_Delete(uint16_t buffIdx);
                    void        Buffer_Insert(uint16_t buffIdx, uint16_t puId, uint32_t paaL);
                    void        BuffMgr_Release(uint32_t buffIdx);
ATTR_ALWAYS_INLINE  uint16_t    BuffMgr_AlocGcBuf(uint32_t auCount);
ATTR_ALWAYS_INLINE  void        BuffMgr_FreeGcBuf(uint32_t bufIdx);
                    void        BuffMgr_StoreToStatic(WarmBootBackUpBufMgr_t* ptr);
                    void        BuffMgr_LoadFromStatic(WarmBootBackUpBufMgr_t* ptr);
                    void        BufMgr_VarInit(InitBootMode_t initMode);
#endif
#if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN || _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#include "Ftl.h"
                    uint32_t    Buffer_Getofst(uint32_t buffIdx, uint32_t laa, FtlFragPba4B_t* pba4B);
#endif
ATTR_ALWAYS_INLINE  uint16_t    Buffer_Search(uint32_t ru, uint32_t pg, uint32_t puIdx);
// ATTR_ALWAYS_INLINE  uint16_t    Buffer_Search(uint32_t paaL, uint16_t puIdx);
