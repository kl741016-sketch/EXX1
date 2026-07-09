#pragma once
// ============================================================================
//
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
/*
    This computer program contains confidential and proprietary information,
    and may NOT be reproduced or transmitted, in whole or in part, in any form,
    or by any means electronic, mechanical, photo-optical, or otherwise, and
    may NOT be translated into another language without the express written
    permission from LITEON Corporation.
*/
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
//
//=============================================================================
//
//! @file
//! @brief recliamUnit Manager API header
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "Debug.h"
#include "MemIo.h"
#include "BufMgr.h"
#include "BufferMsg.h"
#include "Fio.h"
//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
#define BUFFIDX_BITS 16
#define BUFOFST_BITS 7
#define MSB_BITS     1
#define RMW_STS_BITS 4
#define RMW_BMP_BITS 4
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef enum {
    RMW_CHECK_FTL,                  // 0
    RMW_CHECKING_FTL,               // 1
    RMW_CHECK_FTL_DONE,             // 2
    RMW_CHECK_4k_ON_HOLD_BUFFER,    // 3
    RMW_READ_4k_ON_NAND,            // 4
    RMW_READING_4k_ON_NAND,         // 5
    RMW_NO_4k_DATA,                 // 6
    RMW_STS_END,                    // 7
    RMW_STS_PENDING,                // 8
    RMW_READ_ERR_4k_ON_NAND         // 9
}RMW_sts;

typedef enum{
    startLaa,
    endLaa,
    cntLaa
}RMW_laa;

typedef union _LaaInfo
{
    uint32_t all[4];
    struct
    {
        uint32_t fragId;
        uint32_t puId               :16;
        uint32_t stream             :16;
        uint32_t pba4B;
        uint32_t buffIDX            :BUFFIDX_BITS;
        uint32_t bufOFST            :BUFOFST_BITS;
        uint32_t msb                :MSB_BITS;
        uint32_t get4kSts           :RMW_STS_BITS;
        uint32_t rmwBMP_OR_errCNT   :RMW_BMP_BITS;   // Only used on startLaa to save DTCM space and accelerate, startLaa to record errorcnt
    };
}LaaInfo_t;
// COMPILE_ASSERT((WBUFFER_ENTRY_COUNT - 1     <= MASK(BUFFIDX_BITS)), "WBUFFER_ENTRY_COUNT shall be 65535");
COMPILE_ASSERT((CACHE_FLUSH_ONE_DIE_CNT - 1 <= MASK(BUFOFST_BITS)), "CACHE_FLUSH_ONE_DIE_CNT shall be smaller than 255");
COMPILE_ASSERT((RMW_STS_END                 <= MASK(RMW_STS_BITS)), "RMW_STS_END shall be smaller than 255");
COMPILE_ASSERT((sizeof(LaaInfo_t)           == sizeof(uint32_t)*4), "LaaInfo_t size shall be smaller 12 byte");

typedef struct _RMWmgr
{
    LaaInfo_t laainfo[cntLaa];
}RMWmgr_t;
// ----------------------------------------------------------------------------
//  Macros definitions:
// ----------------------------------------------------------------------------

#define RMW_HOLD_BUFF_ENABLE                (TRUE)
#define RMW_LBA_MAX_BMP                     (BYTE_MASK)

#define RMW_MGR_LAA(msgIdx, laaType)        ((laaType == startLaa) ? pWriteMsg->xferEntry.laa : pWriteMsg->xferEntry.laa + pWriteMsg->xferEntry.nb - 1)
#define RMW_MGR_TRIMLAA(msgIdx, laaType, nb)((laaType == startLaa) ? pWriteMsg->xferEntry.laa : pWriteMsg->xferEntry.laa + nb - 1)
#define RMW_MGR_STRM(msgIdx, laaType)       (gRMWmgr[msgIdx].laainfo[laaType].stream)
#define RMW_MGR_FRAG(msgIdx, laaType)       (gRMWmgr[msgIdx].laainfo[laaType].fragId)
#define RMW_MGR_MSB(msgIdx, laaType)        (gRMWmgr[msgIdx].laainfo[laaType].msb)
#define RMW_MGR_PUID(msgIdx, laaType)       (gRMWmgr[msgIdx].laainfo[laaType].puId)
#define RMW_MGR_PBA(msgIdx, laaType)        (gRMWmgr[msgIdx].laainfo[laaType].pba4B)
#define RMW_MGR_BUFFIDX(msgIdx, laaType)    (gRMWmgr[msgIdx].laainfo[laaType].buffIDX)
#define RMW_MGR_BUFOFST(msgIdx, laaType)    (gRMWmgr[msgIdx].laainfo[laaType].bufOFST)
#define RMW_MGR_BUF(msgIdx, laaType, strm)  (WBUFF_ADDR(RMW_MGR_BUFFIDX(msgIdx, laaType), RMW_MGR_BUFOFST(msgIdx, laaType), strm))
#define RMW_MGR_STS(msgIdx, laaType)        (gRMWmgr[msgIdx].laainfo[laaType].get4kSts)
#define RMW_MGR_BMP(msgIdx)                 (gRMWmgr[msgIdx].laainfo[startLaa].rmwBMP_OR_errCNT)
#define SET_RMW_MGR_BMP(msgIdx, laaType)    (BIT_SET(RMW_MGR_BMP(msgIdx), BIT(laaType)))
#define CLR_RMW_MGR_BMP(msgIdx, laaType)    (BIT_CLR(RMW_MGR_BMP(msgIdx), BIT(laaType)))
#define CHK_RMW_MGR_BMP(msgIdx)             (RMW_MGR_BMP(msgIdx) & 0x3)
#define RMW_MGR_ECT(msgIdx)                 (gRMWmgr[msgIdx].laainfo[endLaa].rmwBMP_OR_errCNT)

#if(RMW_ENABLE == TRUE)
#define RMW_MGR_INIT(msgIdx) MEM_CLR(&gRMWmgr[msgIdx], sizeof(RMWmgr_t))
#define RMW_MGR_SET(msgIdx, laaType) \
do{\
    MEM_CLR(&(gRMWmgr[msgIdx].laainfo[laaType]), sizeof(LaaInfo_t));\
    RMW_MGR_BUFFIDX(msgIdx, laaType) = (buffInfo.bufIdx);\
    RMW_MGR_BUFOFST(msgIdx, laaType) = (buffInfo.ofst + (laaType == startLaa ? 0 : leftCnt - 1));\
    SET_RMW_MGR_BMP(msgIdx, laaType);\
    RMW_MGR_ECT(msgIdx) = 8;\
}while(FALSE)

#define RMW_RERUN_BMP (B_1 | B_5) // RMW_CHECK_FTL(1) RMW_READ_4k_ON_NAND(5)

#define RMW_RERUN(msgIdx, laaNotAlign, laaType)  \
do\
{\
    if (laaNotAlign[laaType])\
        if(BIT(RMW_MGR_STS(msgIdx, laaType)) & RMW_RERUN_BMP)\
            RMWrite_Get4k(msgIdx, laaType);\
}while(FALSE)


//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern RMWmgr_t         gRMWmgr[BUFMSG_CNT];

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
RMW_sts     RMWrite_Get4k(uint32_t msgIdx, RMW_laa laaType);
void        RMWrite_ProcReadCmplt(FioReq_t* pReq);
void        RMWrite_ProcReadReqError(FioReq_t* pReq);
void        RMWrite_CheckAllocWL(FioReq_t* pReq);
bool        RMWrite_CheckOpenWL(FioReq_t* pReq);
void        RMWrite_DumpInfo(void);
#endif