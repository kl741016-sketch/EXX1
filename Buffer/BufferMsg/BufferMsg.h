/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*
* @file BufferMsg.h
*
* <Header files of Buffer Msg >
*
***********************************************************************************/
#pragma once
#include "MemIo.h"
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
#define BUFMSG_CNT  (NUMBER_OF_HW_IO_CMD + BUFMSG_RSV)
#define BUFMSG_RSV  (2)

typedef enum
{
    BMSG_POOL_FREE = 0,                 // 0
    BMSG_POOL_WAIT_PROC,                // 1
    BMSG_POOL_WAIT_DAMC,                // 2
    BMSG_POOL_WAIT_L2P_UPDATE,          // 3
    BMSG_POOL_WAIT_IPCC,                // 4
    BMSG_POOL_WAIT_ABORT,               // 5
    BMSG_POOL_WR_IDLE,                  // 6
    BMSG_POOL_WAIT_FIO_JOB,             // 7
    BMSG_POOL_HOSTFLUSH_ORDER_CQ,       // 8
    BMSG_POOL_WAIT_WORKLOADLOG,         // 9
    BMSG_POOL_WAIT_UATRIM,              // 10
    BMSG_POOL_WAIT_REXFER,              // 11
    BMSG_POOL_RESET_HANDLE,             // 12
    // BMSG_POOL_WAIT_TCG_UPDATE,       // 13
    BMSG_POOL_COUNT
} tBMSG_POOL;

enum
{
    BMSG_STEP_FREE = 0,
    BMSG_STEP_POP,
    BMSG_STEP_WAIT_PROC,
    BMSG_STEP_WRITE,
    BMSG_STEP_XFER_ISSUE,
    BMSG_STEP_XFER_DONE,
    BMSG_STEP_WAIT_L2P,
    BMSG_STEP_WAIT_FIO,
    BMSG_STEP_WAIT_SEND_CQ,
    BMSG_STEP_SEND_CQ,
    BMSG_STEP_COUNT
};
/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define GET_MSG_IDX_FROM_PTR(M) ((BufferMsg_t*)M - gBufferMsgPool)
#define GET_MSG_PTR_FROM_IDX(I) (&gBufferMsgPool[I])
#define BMSG_INVALID_INDEX      (WORD_MASK)
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef struct
{
    BufferMsg_t*    head[BMSG_POOL_COUNT];
    BufferMsg_t*    tail[BMSG_POOL_COUNT];
    uint32_t        msgCnt[BMSG_POOL_COUNT];
} tBMSG_INFO;
COMPILE_ASSERT((sizeof(tBMSG_INFO) == 4 * 2 * BMSG_POOL_COUNT + BMSG_POOL_COUNT * 4), "4B only for tBMSG_INFO");

typedef struct
{
    BufferMsg_t *head;
    BufferMsg_t *tail;
    uint32_t    listCnt;
} tBMSG_LIST;
COMPILE_ASSERT((sizeof(tBMSG_LIST) == 4 * 3), "4B only for tBMSG_LIST");

typedef enum
{
    BUFFER_REQ_COMPLETE = 0,
    BUFFER_REQ_POSTPONE,
    BUFFER_REQ_HALT
} tBuffer_REQ_STATUS;

typedef enum
{
    BMSG_CMD_COMPLETE = 0,
    BMSG_CMD_POSTPONE,
    BMSG_CMD_HALT,
    BMSG_CMD_SPECIAL_CASE,
    BMSG_CMD_FREE,
} tBMSG_CMD_STATUS;
/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
extern tBMSG_INFO   gBufferMsgInfo;
extern BufferMsg_t* gBufferMsgPool;

/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
void         BufferMsg_InitQueue(void);
uint32_t     BufferMsg_FastPeek(tBMSG_POOL pool);
void         BufferMsg_DumpInfo(uint8_t level);

//-----------------------------------------------------------------------------
/**
    Pop Buffer core msg from head

    @param[in]  msg pool

    @return pointer of msg
**/
//-----------------------------------------------------------------------------
static inline BufferMsg_t* BufferMsg_PopHead(tBMSG_POOL pool)
{
    BufferMsg_t* pMsg = NULL;

    if (gBufferMsgInfo.msgCnt[pool])
    {
        gBufferMsgInfo.msgCnt[pool]--;

        pMsg = gBufferMsgInfo.head[pool];

        if (pMsg == gBufferMsgInfo.tail[pool])
        {
            gBufferMsgInfo.head[pool] = gBufferMsgInfo.tail[pool] = NULL;
        }
        else
        {
            gBufferMsgInfo.head[pool] = pMsg->next;
        }

        pMsg->next = NULL;

        if(pool == BMSG_POOL_FREE) MEM_CLR(pMsg->localParam, (sizeof(BufferMsg_t)- offsetof(BufferMsg_t, localParam)));
    }

    return pMsg;
}

static inline tBMSG_LIST BufferMsg_PopList(tBMSG_POOL pool, uint32_t count)
{
    tBMSG_LIST list = {0};
    BufferMsg_t *pMsg = NULL;

    if (gBufferMsgInfo.msgCnt[pool] >= count)
    {
        gBufferMsgInfo.msgCnt[pool] -= count;

        pMsg = list.head = gBufferMsgInfo.head[pool];

        for(uint32_t idx = 0; idx < count-1; idx++)
        {
            pMsg = pMsg->next;
        }
        list.tail = pMsg;

        if (pMsg == gBufferMsgInfo.tail[pool])
        {
            gBufferMsgInfo.head[pool] = gBufferMsgInfo.tail[pool] = NULL;
        }
        else
        {
            gBufferMsgInfo.head[pool] = pMsg->next;
        }

        pMsg->next = NULL;

        list.listCnt = count;
    }

    return list;
}

static inline BufferMsg_t *BufferMsg_PopSpecific(tBMSG_POOL pool, BufferMsg_t *pMsg)
{
    ASSERT(pMsg != NULL);
    ASSERT(gBufferMsgInfo.msgCnt[pool]);

    if((pMsg == gBufferMsgInfo.head[pool]) && (pMsg == gBufferMsgInfo.tail[pool]))
    {
        gBufferMsgInfo.head[pool] = gBufferMsgInfo.tail[pool] = NULL;
    }
    else if (pMsg == gBufferMsgInfo.head[pool])
    {
        gBufferMsgInfo.head[pool] = pMsg->next;
    }
    else
    {
        uint32_t count = gBufferMsgInfo.msgCnt[pool];
        BufferMsg_t* prevMsg;
        BufferMsg_t* nextMsg;
        prevMsg = nextMsg = gBufferMsgInfo.head[pool];
        for(uint32_t idx = 0; idx < count; idx++)
        {
            if(nextMsg == pMsg)
            {
                if(pMsg == gBufferMsgInfo.tail[pool])
                {
                    prevMsg->next             = NULL;
                    gBufferMsgInfo.tail[pool] = prevMsg;
                }
                else
                {
                    prevMsg->next = nextMsg->next;
                }
                break;
            }
            prevMsg = nextMsg;
            nextMsg = nextMsg->next;
        }
    }

    pMsg->next = NULL;

    gBufferMsgInfo.msgCnt[pool]--;

    return pMsg;
}
//-----------------------------------------------------------------------------
/**
    Push Buffer core msg into tail

    @param[in]  msg pool
    @param[in]  pointer of msg
**/
//-----------------------------------------------------------------------------
static inline void BufferMsg_PushTail(tBMSG_POOL pool, BufferMsg_t *pMsg)
{
    if (gBufferMsgInfo.tail[pool] == NULL)
    {
        gBufferMsgInfo.head[pool] = gBufferMsgInfo.tail[pool] = pMsg;
    }
    else
    {
        gBufferMsgInfo.tail[pool]->next = pMsg;
        gBufferMsgInfo.tail[pool]       = pMsg;
    }
    // if(pool == BMSG_POOL_FREE) ((MsgRW_t*)pMsg)->error = cEcNoError;

    gBufferMsgInfo.msgCnt[pool]++;
}

static inline void BufferMsg_PushList(tBMSG_POOL pool, tBMSG_LIST list)
{
    if (list.listCnt)
    {
        if (gBufferMsgInfo.tail[pool] == NULL)
        {
            gBufferMsgInfo.head[pool] = list.head;
            gBufferMsgInfo.tail[pool] = list.tail;
        }
        else
        {
            gBufferMsgInfo.tail[pool]->next = list.head;
            gBufferMsgInfo.tail[pool] = list.tail;
        }
        gBufferMsgInfo.msgCnt[pool] += list.listCnt;
    }
}

//-----------------------------------------------------------------------------
/**
    Push Buffer core msg into head

    @param[in]  msg pool
    @param[in]  pointer of msg
**/
//-----------------------------------------------------------------------------
static inline void BufferMsg_PushHead(tBMSG_POOL pool, BufferMsg_t *pMsg)
{
    if (gBufferMsgInfo.head[pool] == NULL)
    {
        gBufferMsgInfo.head[pool] = gBufferMsgInfo.tail[pool] = pMsg;
    }
    else
    {
        pMsg->next              = gBufferMsgInfo.head[pool];
        gBufferMsgInfo.head[pool] = pMsg;
    }

    gBufferMsgInfo.msgCnt[pool]++;
}

static inline void BMSG_PushPool(tBMSG_CMD_STATUS cmdStatus, BufferMsg_t *pMsg)
{
    if      (cmdStatus == BMSG_CMD_POSTPONE) BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, pMsg);
    else if (cmdStatus == BMSG_CMD_HALT)     BufferMsg_PushHead(BMSG_POOL_WAIT_PROC, pMsg);
}
