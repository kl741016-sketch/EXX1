/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
#pragma once
#include "MemIo.h"
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
extern uint32_t  gAvailablePrpEntries; //for 2Data used

#if (PERFORMANCE_TUNING_ENABLE == TRUE)
    extern uint32_t gHwllFlag;
#endif
extern uint32_t gTTFlag;
extern uint32_t gUNCTFlag;
/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define GET_DMSG_INDEX_FROM_PTR(P)    ((MsgData_t*)P - gDataMsgPool)
#define GET_DMSG_PTR_FROM_INDEX(I)    ((MsgData_t*)&gDataMsgPool[I])

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
#define DATA_INTER_RSVD_MSG_CNT (8)
#define MAX_DATA_MSG_COUNT (384)
#define MAX_DATA_UNC_COUNT (32)

typedef enum
{
    DMSG_POOL_FREE = 0,             // 0
    DMSG_POOL_WAIT,
    DMSG_POOL_UPDATE_L2P,
    DMSG_POOL_L2P_DONE,
    DMSG_POOL_UPDATE_FRAG,
    DMSG_POOL_WAIT_RES_AVA,         // 5
    DMSG_POOL_WAIT_PRP_XFER,
    DMSG_POOL_WAIT_BLK_REL,
    DMSG_POOL_WAIT_IPCC_BUF,
    DMSG_POOL_WAIT_IPCC_HP,
    DMSG_POOL_WAIT_MCOD_PROC,       // 10
    DMSG_POOL_WAIT_WORKLOADLOG,
    DMSG_POOL_WAIT_TRIM_DONE,
    DMSG_POOL_COUNT
} tDMSG_POOL;

typedef enum
{
    DMSG_CMD_COMPLETE = 0,
    DMSG_CMD_POSTPONE,
    DMSG_CMD_HALT,
    DMSG_CMD_UNC,
    DMSG_CMD_WAIT_COMPLETE
} tDMSG_CMD_STATUS;



/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
//#ifdef KIC_IMPROVE_PUSH_POP
#define DATAMSG_NMREQ_MASK (BITS(DMSG_POOL_WAIT_PRP_XFER, DMSG_POOL_WAIT))
#define DATAMSG_MISCREQ_MASK (BITS(DMSG_POOL_WAIT_IPCC_HP, DMSG_POOL_WAIT_BLK_REL))
//#endif /* KIC_IMPROVE_PUSH_POP */

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

typedef struct
{
    MsgData_t*           head[DMSG_POOL_COUNT];
    MsgData_t*           tail[DMSG_POOL_COUNT];
    volatile uint32_t    msgCnt[DMSG_POOL_COUNT];
    volatile uint32_t    nmPerfBmp;
    volatile uint32_t    miscReqBmp;
} tDMSG_INFO;

/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
extern volatile  tDMSG_INFO gDataMsgInfo;
extern MsgData_t* gDataMsgPool;
/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    Data_InitMsg_Service_info
**/
//-----------------------------------------------------------------------------
#if ((_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN))
static inline void Data_InitMsg_Service_info(MsgRW_t *pMsg)
{
    MEM_CLR(&pMsg->rd.all32, sizeof(uint32_t));
}

//-----------------------------------------------------------------------------
/**
    Push Datane core msg into tail

    @param[in]  msg pool
    @param[in]  pointer of msg
**/
//-----------------------------------------------------------------------------
#define DATA_MSG_DEBUG (FALSE)
#if DATA_MSG_DEBUG == TRUE
#define DataMsg_PushTail(pool, pMsg) DataMsg_PushTail_Debug(__FUNCTION__, __LINE__, pool, pMsg)
#endif
#if DATA_MSG_DEBUG == TRUE
static inline void DataMsg_PushTail_Debug(CSTR func, uint32_t line, tDMSG_POOL pool, MsgData_t *pMsg)
#else
static inline void DataMsg_PushTail(tDMSG_POOL pool, MsgData_t *pMsg)
#endif
{
    #if DATA_MSG_DEBUG == TRUE
    if ((pool == DMSG_POOL_FREE) && (gDataMsgInfo.msgCnt[DMSG_POOL_FREE] == MAX_DATA_MSG_COUNT))
    {
        D_PRINTF("%s.%d pushTail\n", func, line);
        ASSERT(0);
    }
    #endif
    if (gDataMsgInfo.tail[pool] == NULL)
    {
        gDataMsgInfo.head[pool] = gDataMsgInfo.tail[pool] = pMsg;
    }
    else
    {
        gDataMsgInfo.tail[pool]->next = pMsg;
        gDataMsgInfo.tail[pool]       = pMsg;
    }
    gDataMsgInfo.msgCnt[pool]++;

//#ifdef KIC_IMPROVE_PUSH_POP
    //BIT_SET(gDataMsgInfo.miscReqBmp, ( BIT(pool) & DATAMSG_MISCREQ_MASK) );
// #else /* KIC_IMPROVE_PUSH_POP */
//     if ((pool >= DMSG_POOL_WAIT) && (pool < DMSG_POOL_WAIT_MCOD_PROC))
//     {
//         BIT_SET(gDataMsgInfo.miscReqBmp, BIT(pool));
//     }
// #endif /* KIC_IMPROVE_PUSH_POP */
    if (BIT(pool) & DATAMSG_NMREQ_MASK)
    {
        BIT_SET(gDataMsgInfo.nmPerfBmp, BIT(pool));
    }
    else if (BIT(pool) & DATAMSG_MISCREQ_MASK)
    {
        BIT_SET(gDataMsgInfo.miscReqBmp, BIT(pool));
    }
    #if (WORKLOADLOG_ENABLE == TRUE)
    else if (pool == DMSG_POOL_WAIT_WORKLOADLOG)
    {
        BIT_SET(gDataMsgInfo.miscReqBmp, BIT(pool));
    }
    #endif

}

//-----------------------------------------------------------------------------
/**
    push Datane core msg into head

    @param[in]  msg pool
    @param[in]  pointer of msg
**/
//-----------------------------------------------------------------------------
static inline void DataMsg_PushHead(tDMSG_POOL pool, MsgData_t *pMsg)
{
    if (gDataMsgInfo.head[pool] == NULL)
    {
        gDataMsgInfo.head[pool] = gDataMsgInfo.tail[pool] = pMsg;
    }
    else
    {
        pMsg->next              = gDataMsgInfo.head[pool];
        gDataMsgInfo.head[pool] = pMsg;
    }
    gDataMsgInfo.msgCnt[pool]++;

#ifdef KIC_IMPROVE_PUSH_POP
    BIT_SET(gDataMsgInfo.miscReqBmp, ( BIT(pool) & DATAMSG_MISCREQ_MASK) );
#else /* KIC_IMPROVE_PUSH_POP */
    if ((pool >= DMSG_POOL_WAIT) && (pool < DMSG_POOL_WAIT_RES_AVA))
    {
        BIT_SET(gDataMsgInfo.miscReqBmp, BIT(pool));
    }
#endif /* KIC_IMPROVE_PUSH_POP */

}

//-----------------------------------------------------------------------------
/**
    pop Datane core msg from head

    @param[in]  msg pool

    @return pointer of msg
**/
//-----------------------------------------------------------------------------
static inline MsgData_t *DataMsg_PopHead(tDMSG_POOL pool)
{
    MsgData_t* pMsg = NULL;

    if (gDataMsgInfo.msgCnt[pool])
    {
        pMsg = gDataMsgInfo.head[pool];

        if (pMsg == gDataMsgInfo.tail[pool])
        {
            gDataMsgInfo.head[pool] = gDataMsgInfo.tail[pool] = NULL;
            if (BIT(pool) & DATAMSG_NMREQ_MASK)
            {
                BIT_CLR(gDataMsgInfo.nmPerfBmp, BIT(pool));
            }
        }
        else
        {
            gDataMsgInfo.head[pool] = pMsg->next;
        }

        pMsg->next = NULL;

        gDataMsgInfo.msgCnt[pool]--;
    }

    if ((pool == DMSG_POOL_FREE) && (pMsg != NULL))
    {
        MEM_CLR((void*)pMsg, sizeof(IPCCHp2Da_t));
    }

    return pMsg;
}

#endif
void         Data_MsgInitQueue(void);
void         DataMsg_DumpInfo(uint32_t level);
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
extern void ReadLatencyMonitor(uint16_t msgIdx);
#endif
