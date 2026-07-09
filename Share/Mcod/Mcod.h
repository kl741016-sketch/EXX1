/*
�   **********************************************************
�   (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
�   Confidential.
�   **********************************************************
*/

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
#include "Ipc.h"
#include "HalMcod.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
static const uint32_t cColIndexMask = 0x7;            ///<BIT 0 - BIT 2
static const uint32_t cRowIndexMask = 0x3F8;          ///<BIT 3 - BIT 9
static const uint32_t cRowMaskShiftBit = 3;

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define MAX_MCOD_HOST_CNT           (512)

#define AU_IDX_OFST                 (10)
#define ROW_COL_MASK                (BIT(AU_IDX_OFST) - 1)


#define MAX_MCOD_REQ_NUM            (50)    //MAX MCOD queue size is 1000B, each request/status size is 20B
#define MAX_MCOD_REQ_LUT_CNT        (114)   //MCOD SQ/CQ can both hold up to 50 requests, internal FIFO can hold up to 8 requests

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
// #define MAX_MCOD_INTERNAL_CNT       (255)
#define MAX_MCOD_INTERNAL_CNT       (96)
#define MAX_MCOD_INTERNAL_GROUP_CNT (((MAX_MCOD_INTERNAL_CNT & 31) == 0)? (MAX_MCOD_INTERNAL_CNT >> 5) : ((MAX_MCOD_INTERNAL_CNT >> 5) + 1))
#define MAX_MCOD_FW_CMD_ID          (MAX_MCOD_INTERNAL_CNT)
#elif ((_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN))
#define MAX_MCOD_FW_CMD_ID          (384) // MAX_DATA_MSG_COUNT
#else
#define MAX_MCOD_FW_CMD_ID          (MAX_MCOD_HOST_CNT)
#endif



#define MCOD_INFO2ROW(I)        (((I) & cRowIndexMask) >> cRowMaskShiftBit)
#define MCOD_INFO2COL(I)        ((I) & cColIndexMask)
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef union
{
    uint64_t all;
    struct
    {
        uint32_t row    : 7;    ///< row of mcod table
        uint32_t col    : 3;    ///< column of mcod table
        uint32_t rsvd1  :22;    ///< reserved
        uint32_t seqNum :28;    ///< sequence number
        uint32_t rsvd2  : 4;    ///< reserved
    } b;
} McodFwInfo_t;

typedef union
{
    uint16_t all;
    struct
    {
        uint16_t mcodIdx    : 8;
        uint16_t servAu     : 6;
        uint16_t opMode     : 2;
    } b;
} McodGcInfo_t;
//COMPILE_ASSERT((sizeof(McodGcInfo_t) == 2, "Mcod Gc Info size not match");

typedef enum
{
    cOpNoError = 0,
    cOpError,
    cCmdOverlap,
    cEntryNull
} McodOpStatus_t;

typedef union
{
    uint32_t all;
    struct
    {
        uint32_t      hostCmdId : 10;  ///< Host Command Index 0~511
        McodCmdType_t opMode    : 2; ///< operation mode
        McodQueueId_t qid       : 2;
        uint32_t      gcServAu  : 6;
        uint32_t      rid       : 12;
   } b;
} McodCqMappingInfo_t;
/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
extern HalFwQueueMgr64B_t*  gMcodSqMgr;
extern HalFwQueueMgr64B_t*  gMcodCqMgr;
extern uint32_t             gMcodCmdInfo[MAX_MCOD_FW_CMD_ID];
extern uint16_t             gMcodCmdMap[MAX_MCOD_FW_CMD_ID];

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
extern McodGcInfo_t         gMcodGcInfo[MAX_MCOD_REQ_LUT_CNT];
extern uint32_t             gMcodFreeBmp[MAX_MCOD_INTERNAL_GROUP_CNT];
extern uint16_t             gMcodFreeCnt;
extern uint16_t             gMcodWPtr;
extern uint16_t             gMcodRPtr;
#endif

/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
//-----------------------------------------------------------------------------
/**
    @brief Mcod init

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void McodInit(void);
#endif

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#define MCOD_UPDGCINFO(GC_INFO) \
({ \
    ASSERT(gMcodGcInfo[gMcodWPtr].all == WORD_MASK); \
    gMcodGcInfo[gMcodWPtr].all = GC_INFO.all; \
    if (++gMcodWPtr == MAX_MCOD_REQ_LUT_CNT) gMcodWPtr = 0; \
})
#endif

// //-----------------------------------------------------------------------------
// /**
//  * @brief Mcod insert operation.
//  *
//  * @param[in]   pIoCmdEntry   IO command info pointer
//  *
//  * @return      Error Code    cEcNoError: No Error
//                               cEcError: Error, NULL entry
//  */
// //-----------------------------------------------------------------------------
// Error_t Mcod_Insert(IpcIoCmdEntry_t xferEntry, uint32_t cmdIdx);

#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
#define MCOD_INSERT(XF_ENTRY, QID, INSERT_CNT, MCOD_CNT)                                                      \
({                                                                                                            \
    McodSqEntry_t *pEntry;                                                                                    \
    pEntry = HalMcod_RequestSqEntry(gMcodSqMgr);                                                              \
    Error_t result = cEcNoError;                                                                              \
    if (NULL == pEntry)                                                                                       \
    {                                                                                                         \
        result = cEcError;                                                                                    \
    }                                                                                                         \
    else                                                                                                      \
    {                                                                                                         \
        pEntry->dw[0] = MCOD_INSERT_CHK_CMD_DW0(MCOD_INSERT_COMMAND(XF_ENTRY.direction), XF_ENTRY.hostCmdId); \
        pEntry->insertCmd.BLK_CNT = XF_ENTRY.totalNlb;                                                        \
        pEntry->insertCmd.LAA_LOW = XF_ENTRY.laa;                                                             \
        pEntry->insertCmd.LAA_HIGH = 0;                                                                       \
        pEntry->insertCmd.NSID = XF_ENTRY.nsId;                                                               \
        HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t));                                             \
        INSERT_CNT++;                                                                                         \
        MCOD_CNT++;                                                                                           \
    }                                                                                                         \
    result;                                                                                                   \
})
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#define MCOD_INSERT(XF_ENTRY, GC_INFO, QID) \
({ \
    McodSqEntry_t* pEntry; \
    pEntry = HalMcod_RequestSqEntry(gMcodSqMgr); \
    uint16_t cmdId = (XF_ENTRY.hostCmdId + MAX_MCOD_HOST_CNT); \
    Error_t result = cEcNoError; \
    if (NULL == pEntry) \
    { \
        result = cEcError; \
    } \
    else \
    { \
        pEntry->dw[0] = MCOD_INSERT_CHK_CMD_DW0(MCOD_INSERT_GC_DW0_TYPE, cmdId); \
        pEntry->insertCmd.BLK_CNT = XF_ENTRY.totalNlb; \
        pEntry->insertCmd.LAA_LOW = XF_ENTRY.laa; \
        pEntry->insertCmd.LAA_HIGH = 0; \
        pEntry->insertCmd.NSID = XF_ENTRY.nsId; \
        ASSERT(gMcodCmdInfo[GC_INFO.b.mcodIdx] == DWORD_MASK); \
        ASSERT(gMcodCmdMap[GC_INFO.b.mcodIdx] == WORD_MASK); \
        MCOD_UPDGCINFO(GC_INFO); \
        HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t)); \
    } \
    result; \
})
#else
#define MCOD_INSERT(XF_ENTRY, RID) \
({ \
    McodSqEntry_t* pEntry; \
    pEntry = HalMcod_RequestSqEntry(gMcodSqMgr); \
    Error_t result = cEcNoError; \
    if (NULL != pEntry) \
    { \
        pEntry->dw[0] = MCOD_INSERT_CHK_CMD_DW0(MCOD_INSERT_READ_DW0_TYPE, (RID)); \
        pEntry->insertCmd.BLK_CNT = XF_ENTRY.totalNlb; \
        pEntry->insertCmd.LAA_LOW = XF_ENTRY.laa; \
        pEntry->insertCmd.LAA_HIGH = 0; \
        pEntry->insertCmd.NSID = XF_ENTRY.nsId; \
        HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t)); \
    } \
    else \
    { \
        result = cEcError; \
    } \
    result; \
})
#endif
// //-----------------------------------------------------------------------------
// /**
//  * @brief Mcod delete operation.
//  *
//  * @param[in]   cmdId         command id to be deleted
//  *
//  * @return      Error Code    cEcNoError: No Error
//                               cEcError: Error, NULL entry
//  */
// //-----------------------------------------------------------------------------
// Error_t Mcod_Delete(uint32_t cmdId, uint32_t rid);

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#define MCOD_DELETE(CMDID, MCODIDX, GC_INFO) \
({ \
    McodSqEntry_t* pEntry = HalMcod_RequestSqEntry(gMcodSqMgr); \
    uint16_t cmdId = (CMDID + MAX_MCOD_HOST_CNT); \
    Error_t result = cEcNoError; \
    if (NULL == pEntry) \
    { \
        result = cEcError; \
    } \
    else \
    { \
        UPDATE_MCOD_DELETE_CMD_DW0_NEW(pEntry->dw[0], cmdId, gMcodCmdMap[MCODIDX]) \
        MCOD_UPDGCINFO(GC_INFO); \
        HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t)); \
    } \
    result; \
})
#elif (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
#define MCOD_DELETE(CMDID, DEL_CNT, MCOD_CNT) \
({ \
    McodSqEntry_t* pEntry = HalMcod_RequestSqEntry(gMcodSqMgr); \
    Error_t result = cEcNoError; \
    if (NULL != pEntry) \
    { \
        UPDATE_MCOD_DELETE_CMD_DW0_NEW(pEntry->dw[0], CMDID, gMcodCmdMap[CMDID]) \
        HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t)); \
        DEL_CNT++; \
        MCOD_CNT++; \
    } \
    else \
    { \
        result = cEcError; \
    } \
    result; \
})
#else
#define MCOD_DELETE(CMDID) \
({ \
    McodSqEntry_t* pEntry = HalMcod_RequestSqEntry(gMcodSqMgr); \
    Error_t result = cEcNoError; \
    if (NULL != pEntry) \
    { \
        UPDATE_MCOD_DELETE_CMD_DW0_NEW(pEntry->dw[0], CMDID, gMcodCmdMap[CMDID]) \
        HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t)); \
    } \
    else \
    { \
        result = cEcError; \
    } \
    result; \
})
#endif
// //-----------------------------------------------------------------------------
// /**
//  * @brief Mcod check operation.
//  *
//  * @param[in]   pHostCmd   Pointer of IO command
//  *
//  * @return      Error Code    cEcNoError: No Error
//                               cEcError: Error, NULL entry
//  */
// //-----------------------------------------------------------------------------
// Error_t Mcod_Check(IpcIoCmdEntry_t xferEntry, uint32_t seqNum, uint32_t qid);
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
#define MCOD_CHECK(XF_ENTRY, SEQNUM, QID, MCOD_CNT) \
({ \
    McodSqEntry_t McodCmd = {0}; \
    void* pEntry = HalMcod_RequestSqEntry(gMcodSqMgr); \
    Error_t result = cEcNoError; \
    if (NULL == pEntry) \
    { \
        result = cEcError; \
    } \
    else \
    { \
        UPDATE_MCOD_INSERT_CHECK_CMD_DW0_NEW(McodCmd.dw[0], cMcodCmdCheck, ((XF_ENTRY.direction== cXferD2h) ? 2 : 1), XF_ENTRY.hostCmdId, ((XF_ENTRY.direction== cXferD2h) ? 0 : 1), 1) \
        McodCmd.checkCmd.SEQ_NUM = SEQNUM; \
        McodCmd.checkCmd.BLK_CNT = XF_ENTRY.totalNlb; \
        McodCmd.checkCmd.LAA_LOW = XF_ENTRY.laa; \
        McodCmd.checkCmd.LAA_HIGH = 0; \
        McodCmd.checkCmd.NSID = XF_ENTRY.nsId; \
        MEM_COPY(pEntry, &McodCmd, sizeof(McodSqEntry_t)); \
        HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t)); \
        MCOD_CNT++; \
    } \
    result; \
})
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#define MCOD_CHECK(XF_ENTRY, SEQNUM, GC_INFO) \
({ \
    McodSqEntry_t McodCmd = {0}; \
    void* pEntry = HalMcod_RequestSqEntry(gMcodSqMgr); \
    uint16_t cmdId = (XF_ENTRY.hostCmdId + MAX_MCOD_HOST_CNT); \
    Error_t result = cEcNoError; \
    if (NULL == pEntry) \
    { \
        result = cEcError; \
    } \
    else \
    { \
        UPDATE_MCOD_INSERT_CHECK_CMD_DW0_NEW(McodCmd.dw[0], cMcodCmdCheck, 1, cmdId, 1, 0) \
        McodCmd.checkCmd.SEQ_NUM = SEQNUM; \
        McodCmd.checkCmd.BLK_CNT = XF_ENTRY.totalNlb; \
        McodCmd.checkCmd.LAA_LOW = XF_ENTRY.laa; \
        McodCmd.checkCmd.LAA_HIGH = 0; \
        McodCmd.checkCmd.NSID = XF_ENTRY.nsId; \
        MCOD_UPDGCINFO(GC_INFO); \
        MEM_COPY(pEntry, &McodCmd, sizeof(McodSqEntry_t)); \
        HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t)); \
    } \
    result; \
})
#else
#define MCOD_CHECK(XF_ENTRY, SEQNUM, QID) \
({ \
    McodSqEntry_t McodCmd = {0}; \
    void* pEntry = HalMcod_RequestSqEntry(gMcodSqMgr); \
    Error_t result = cEcNoError; \
    if (NULL != pEntry) \
    { \
        UPDATE_MCOD_INSERT_CHECK_CMD_DW0_NEW(McodCmd.dw[0], cMcodCmdCheck, 2, QID, 0, 1) \
        McodCmd.checkCmd.SEQ_NUM = SEQNUM; \
        McodCmd.checkCmd.BLK_CNT = XF_ENTRY.totalNlb; \
        McodCmd.checkCmd.LAA_LOW = XF_ENTRY.laa; \
        McodCmd.checkCmd.LAA_HIGH = 0; \
        McodCmd.checkCmd.NSID = XF_ENTRY.nsId; \
        MEM_COPY(pEntry, &McodCmd, sizeof(McodSqEntry_t)); \
        HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t)); \
    } \
    else \
    { \
        result = cEcError; \
    } \
    result; \
})
#endif
void    Mcod_UpdateQueue(uint32_t cmdId, uint32_t opc);
uint32_t Mcod_GetIdfromQueue(uint32_t qid);
McodCqMappingInfo_t Mcod_GetCqMapInfoFromQueue(void);

//-----------------------------------------------------------------------------
/**
    @brief Mcod Sq is full

    @param[in]  pQueueMgr       FW queue manager

    @return     true: full
                false: not full
**/
//-----------------------------------------------------------------------------
//bool McodSqIsFull(HalFwQueueMgr64B_t const* pQueueMgr);

//-----------------------------------------------------------------------------
/**
    @brief Enable MCOD firmware flow

    @param[in]  enable       1: enable, 0: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void McodFwEnable(uint32_t enable);

//-----------------------------------------------------------------------------
/**
    @brief Dump MCOD FW debug information about Pp Core.

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void DumpMcodFwInfo(void);
void McodInitOtherCore(void);//(InitBootMode_t initMode);
// void McodInitQueue(void);
#ifdef __cplusplus
}
#endif
