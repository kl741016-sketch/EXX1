#pragma once
/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! ACR MGR
//=============================================================================
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "Ftl.h"
// ----------------------------------------------------------------------------
//  Constant definitions:
// ----------------------------------------------------------------------------
#define ACR_MAX_CNT_PER_PU                  (3)
#define ACR_MAX_UPD_JOB_CNT                 (gNfInfo.numDie * ACR_MAX_CNT_PER_PU)
#define ACR_MAX_UPD_JOB_GROUP               (ACR_MAX_UPD_JOB_CNT >> 5)
#define ACR_MAX_FAST_JOB_CNT                (1)
#define ACR_MAX_OLD_INFO_JOB_CNT            (32)
#define ACR_MAX_AU_CNT_PER_OLD_CMD          (24)
#define ACR_MAX_TAA_OPERATE_CNT             (24)
#define ACR_MAX_TAA_RSV_TRIM_CNT            (1)
#define ACR_MAX_TAA_UPD_BUF_CNT             (8)
#define ACR_MAX_TAA_ROOT_BUF_CNT            (16)
#define ACR_MAX_TAA_WRITE_CNT               (3)
#define ACR_MAX_SERVICE_CNT_PER_POOL        (32)
#define ACR_FAST_OLD_PBA_CNT                (32)
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define ACR_MAX_AU_CNT_PER_WL               (48)
#else
#define ACR_MAX_AU_CNT_PER_WL               (24)
#endif
#define ACR_OLD_INFO_DEBUG_MSG              (FALSE)
#define ACR_MSB_CHK_AT_LUT                  (FALSE)
// ----------------------------------------------------------------------------
//  Macros definitions:
// ----------------------------------------------------------------------------
#define ACR_GET_OLD_PTR(I)                  (&gAcrOldPba[I])

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#define ACR_FAST_PEEK_P2L_JOB(POOL)         (gAcrP2LJobInfo.msgCnt[POOL])
#define ACR_FAST_PEEK_FREE_CNT()            (gAcrFreeCnt)
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#define ACR_FAST_PEEK_UPD_TAA_JOB_CNT()     (gAcrTaaBufMgr.listCnt)
#if (ACR_TAA_ACCESS_ROOT == TRUE)
#define ACR_FAST_PEEK_ROOT_TAA_JOB_CNT()    (gAcrTaaRootBufMgr.rootBufCnt)
#endif
#endif
// -----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
// -----------------------------------------------------------------------------

// Acr Upd state
typedef enum
{
    ACR_MCOD_IDLE = 0,          // 0
#if (MCOD_WRITE_ENABLE == TRUE)
    ACR_MCOD_DELETE,            // 1
    ACR_MCOD_INSERT,            // 2
    ACR_MCOD_CHECK,             // 3
    ACR_MCOD_WAIT,              // 4
#endif

#if (ACR_TAA_ACCESS_ROOT == TRUE)
    ACR_ROOT_ACCESS,            // 5
#endif
    ACR_L2P_ISSUE,              // 6
    ACR_IPCC_WAIT,              // 7
    ACR_UPD_CNT                 // 8
} ACR_UPD_STEP;

enum
{
    ACR_OLD_INFO_FREE_POOL = 0,
    ACR_OLD_INFO_GCR_POOL,
    ACR_OLD_INFO_MAX_POOL_CNT,
};

typedef struct
{
    union
    {
        uint8_t param[5];
        struct ATTR_PACKED
        {
            uint8_t         nsId;
            uint32_t        laa;
            // uint32_t        fragId;
        };
    };
} AcrLbaInfo_t;
COMPILE_ASSERT((sizeof(AcrLbaInfo_t) == 5), "5B only for LBA Info");

typedef struct
{
    struct
    {
        uint32_t    laa[ACR_MAX_AU_CNT_PER_WL];
        uint8_t     nsId[ACR_MAX_AU_CNT_PER_WL];
    };
} AcrOldLbaInfo_t;

COMPILE_ASSERT((sizeof(AcrOldLbaInfo_t) == ACR_MAX_AU_CNT_PER_WL * (sizeof(uint32_t) + sizeof(uint8_t)) ), "120B only for OLD LBA Info");

typedef struct
{
    union
    {
        // uint32_t param[3 * MAX_AU_CNT_PER_WL];
        struct
        {
            FtlFragPba4B_t  oldPba[ACR_MAX_AU_CNT_PER_WL];
            uint8_t         oldMsb[ACR_MAX_AU_CNT_PER_WL];
            // uint32_t        fragId[ACR_MAX_AU_CNT_PER_WL];
            #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
            uint32_t        uncBmp[2];
            #else
            uint32_t        uncBmp[1];
            #endif
            uint32_t        laa[ACR_MAX_AU_CNT_PER_WL];
            uint8_t         nsId[ACR_MAX_AU_CNT_PER_WL];
        };
    };
} AcrOldPbaInfo_t;
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
COMPILE_ASSERT((sizeof(AcrOldPbaInfo_t) == ((ACR_MAX_AU_CNT_PER_WL * 10) + 8)), "488B only for Old ADU Info");
#else
COMPILE_ASSERT((sizeof(AcrOldPbaInfo_t) == ((ACR_MAX_AU_CNT_PER_WL * 10) + 4)), "244B only for Old ADU Info");
#endif

typedef struct
{
    union
    {
        uint8_t param[5];
        struct ATTR_PACKED
        {
            uint8_t         newMsb;
            FtlFragPba4B_t  newPba;
        };
    };
} AcrNewPbaInfo_t;
COMPILE_ASSERT((sizeof(AcrNewPbaInfo_t) == 5), "5B only for New ADU Info");

typedef AcrLbaInfo_t    AcrLba;
typedef AcrOldPbaInfo_t AcrOldPba;
typedef AcrNewPbaInfo_t AcrNewPba;

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
typedef struct _AcrP2lJob_t
{
    struct _AcrP2lJob_t*  next;                         //  4   (BYTE)
    uint16_t        pool;                               //  2
    uint16_t        servRu;                             //  2
    uint16_t        upPage          : 8;
    uint16_t        currReadIdx     : 8;
    uint16_t        servPu          : 9;
    uint16_t        srcDone         : 1;
    uint16_t        gcProcDone      : 1;
    uint16_t        rsvd            : 5;
    AcrLba          lbaInfo[ACR_MAX_AU_CNT_PER_OLD_CMD];//120
    uint32_t        validBmp;                           //  4
    FtlFragPba4B_t  oldPba;                             //  4
} AcrP2lJob_t;
COMPILE_ASSERT((sizeof(AcrP2lJob_t) == 140), "140B only for ACR Check Job");

typedef struct
{
    AcrP2lJob_t*    head[ACR_OLD_INFO_MAX_POOL_CNT];
    AcrP2lJob_t*    tail[ACR_OLD_INFO_MAX_POOL_CNT];
    uint32_t        msgCnt[ACR_OLD_INFO_MAX_POOL_CNT];
} AcrP2lJobInfo_t;
COMPILE_ASSERT((sizeof(AcrP2lJobInfo_t) == 24), "24B only for ACR Check Job Info");

#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
typedef struct
{
    uint32_t listBmp;
    uint32_t listCnt;
} AcrTaaBuf_t;
COMPILE_ASSERT((sizeof(AcrTaaBuf_t) == 8), "shall be 8 bytes size");

#if (ACR_TAA_ACCESS_ROOT == TRUE)
typedef struct
{
    uint32_t rootBufBmp;
    uint32_t rootBufCnt;
} AcrTaaRootMgr_t;
COMPILE_ASSERT((sizeof(AcrTaaRootMgr_t) == 8), "shall be 8 bytes size");

typedef struct AcrTaaRootBuf_t
{
    uint32_t    fragId[ACR_MAX_TAA_OPERATE_CNT];
    uint32_t    gcMsgIdx    : 16;
    uint32_t    maxCnt      :  8;
    uint32_t    doneCnt     :  8;
} AcrTaaRootBuf_t;
COMPILE_ASSERT((sizeof(AcrTaaRootBuf_t) == 4 * ACR_MAX_TAA_OPERATE_CNT + 4), "shall be 132 bytes size");
#endif

typedef struct AcrTaaUpdBuf_t
{
    uint64_t       taaAdr[ACR_MAX_TAA_OPERATE_CNT];
    FtlFragPba4B_t oldPba[ACR_MAX_TAA_OPERATE_CNT];
    FtlFragPba4B_t newPba[ACR_MAX_TAA_OPERATE_CNT];
    uint8_t        oldMsb[ACR_MAX_TAA_OPERATE_CNT];
    uint8_t        newMsb[ACR_MAX_TAA_OPERATE_CNT];
} AcrTaaUpdBuf_t;
COMPILE_ASSERT((sizeof(AcrTaaUpdBuf_t) == 18 * ACR_MAX_TAA_OPERATE_CNT), "shall be 576 bytes size");
#endif

typedef struct TaaLaaUpdBuf_t
{
    uint64_t        taaAdr;
    FtlFragPba4B_t  oldPba;
    FtlFragPba4B_t  newPba;
} TaaLaaUpdBuf_t;
COMPILE_ASSERT((sizeof(TaaLaaUpdBuf_t) == 16), "shall be 16 bytes size");

// ----------------------------------------------------------------------------
//  Exported variable reference
// ----------------------------------------------------------------------------
extern AcrOldPba*       gAcrOldPba;
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
extern AcrP2lJob_t*     gAcrP2lJob;
extern uint32_t*        gAcrFreeBmp;
extern AcrP2lJobInfo_t  gAcrP2LJobInfo;
extern AcrOldPba        gFastOldAcrBuf;
extern uint16_t         gAcrFreeCnt;
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
extern AcrTaaUpdBuf_t*  gAcrTaaUpdBuf;
extern AcrTaaBuf_t      gAcrTaaBufMgr;
#if (ACR_TAA_ACCESS_ROOT == TRUE)
extern AcrTaaRootBuf_t* gAcrTaaRootBuf;
extern AcrTaaRootMgr_t  gAcrTaaRootBufMgr;
#endif
extern uint32_t         gMcodCnt;
extern uint32_t         gAcrMaxServiceCnt[ACR_UPD_CNT];
extern uint32_t         gCurrAcrServiceCnt;
extern uint32_t         gFastOldAcrBmp;
extern bool             gAcrUseMcod;
#endif
// ----------------------------------------------------------------------------
//  Exported function reference
// ----------------------------------------------------------------------------
                    void            ACR_OneTimeInit(InitBootMode_t initMode);
                    void            ACR_GlobalVarInit(uint16_t level);
#if   (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
ATTR_ALWAYS_INLINE  void            ACR_PushP2lJobTail(const uint16_t pool, AcrP2lJob_t* pAcrJob);
ATTR_ALWAYS_INLINE  AcrP2lJob_t*    ACR_PopP2lJobHead(const uint16_t pool);
ATTR_ALWAYS_INLINE  void            ACR_UpdateOldInfo(AcrOldPba* pOldAcr, const uint32_t ofst, const uint32_t laa, const uint32_t nsId, const uint32_t upperWl, const FtlFragPba4B_t oldPba, const uint32_t maxCnt);
                    uint16_t        ACR_Allocate();
                    void            ACR_Release(const uint32_t acrIdx);
ATTR_ALWAYS_INLINE  FtlFragPba4B_t  ACR_GetOldPba(const FtlFragPba4B_t startPba, uint32_t readIdx);
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
                    void            ACR_FreeMcodId(const uint16_t mcodIdx);
ATTR_ALWAYS_INLINE  McodGcInfo_t    ACR_GetMcodInfo(void);
ATTR_ALWAYS_INLINE  void            ACR_ProcUpdateReq(void);
                    void            ACR_TaaListBufRel(const uint32_t idx);
#endif
