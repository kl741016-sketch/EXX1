/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*
* @file BufferIpc.h
*
* <Header files of Buffer IPC >
*
***********************************************************************************/

#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalIpcc.h"
#include "Ipc.h"
#include "MemAlloc.h"

#include "MessageTypes.h"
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
#define ENABLE_BUFF_MSG_DEBUG_STEP        (FALSE)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// Protocol Processor User Ipc Queue ID type definition
typedef enum
{
    // Lut
    cBufferLut_SqIoCmd,                    /// cIpccQ_Buffer2Lut_IoCmd
    cBufferData0_SqIoCmd,                  /// cIpccQ_Buffer2Lut_IoCmd
    cBufferData1_SqIoCmd,                  /// cIpccQ_Buffer2Lut_IoCmd

    // GC
    cBufferLut_SqGcReq,                    /// cIpccQ_Buffer2Lut_GcReq
    cBufferHp_SqIoCmd,                     /// Map to cIpccQ_Buffer2Hp_IoCmd

    // I/O
    cBufferB0_SqIoCmd,                     ///< Map to cIpccQ_Buffer2B0_IoCmd    , Buffer Core    -> Backend Core Zero
    cBufferB1_SqIoCmd,                     ///< Map to cIpccQ_Buffer2B1_IoCmd    , Buffer Core    -> Backend Core One
    cBufferB2_SqIoCmd,                     ///< Map to cIpccQ_Buffer2B2_IoCmd    , Buffer Core    -> Backend Core Two
    // Reset
    cBufferHp_SqRstCpl,
    //Sanitize
    cBufferAd_SqCpl,
    // Tracelog
    cBufferEx_SqTraceLogCmd,               /// Map to cIpccQ_Buffer2Ex_TraceLogCmd
    // Plp Marker
    cBufferHp_SqPlpMrk,                    ///< Map to cIpccQ_Buffer2Hp_Plpmrk   , Buffer Core    -> ProtocolCore
#if (SUPPORT_READ_ONLY_MODE)
    // Enter read only mode
    cBufferAd_SqReadOnly,                  ///< Map to cIpccQ_Buffer2Ad_ReadOnly , Buffer Core    -> Admin Core
#endif
    cBufferHp_SqIoError,
    cBufferNumberOfSqId                    ///< End of Ipc Index
} BufferIpcSqId_t;

typedef enum
{
    // Monitor
    cHpBuffer_CqMonCmd,                    ///< Map to cIpccQ_Hp2Buffer_IoCmd    , Protocol Core  -> Buffer Core
    // I/O
    cHpBuffer_CqIoCmd,                     ///< Map to cIpccQ_Hp2Buffer_IoCmd    , ProtocolCore   -> Buffer Core
    cLutBuffer_CqIoCmd,                    ///< Map to cIpccQ_Hp2Buffer_IoCmd    , ProtocolCore   -> Buffer Core

    // GC
    cLutBuffer_CqGcReq,                    ///< Map to cIpccQ_Lut2Buffer_GcReq   , Lut Core       -> Buffer Core
    cHpBuffer_CqGcReq,                     ///< Map to cIpccQ_Hp2Buffer_GcReq    , ProtocolCore   -> Buffer Core

    cDa0Buffer_CqIoCmd,                    ///< Map to cIpccQ_Da02Buffer_IoCmd   ,  Data0         -> Buffer Core
    cDa1Buffer_CqIoCmd,                    ///< Map to cIpccQ_Da12Buffer_IoCmd   ,  Data1         -> Buffer Core

    cDa0Buffer_CqOpenWlCmd,                ///< Map to cIpccQ_Da02Buffer_OpenWl  ,  Data0         -> Buffer Core
    cDa1Buffer_CqOpenWlCmd,                ///< Map to cIpccQ_Da12Buffer_OpenWl  ,  Data1         -> Buffer Core
    cAdBuffer_CqIoCmd,
    cB0Buffer_CqReqDone,                   ///< Map to cIpccQ_B02Buffer_ReqCmd   , B0 Core        -> Buffer Core
    cB1Buffer_CqReqDone,                   ///< Map to cIpccQ_B12Buffer_ReqCmd   , B1 Core        -> Buffer Core
    cB2Buffer_CqReqDone,                   ///< Map to cIpccQ_B22Buffer_ReqCmd   , B2 Core        -> Buffer Core
    cExBuffer_CqSyncCmd,                   ///< Map to cIpccQ_Ex2Buffer_IoCmd    , Extra Core     -> Buffer Core
    cHpBuffer_Misc,                        ///< Map to cIpccQ_B22Buffer_ReqCmd   , B2 Core        -> Buffer Core
    cBufferNumberOfCqId,                   ///< End of Ipc Index
} BufferIpcCqId_t;

/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
extern     IpccQueueMgr_t gLocalQueueMgr;

extern     HalFwQueueMgr64B_t* gBufferIpccSqMgr[];
extern     HalFwQueueMgr64B_t* gBufferIpccCqMgr[];

/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
void       BufferCore_IpcInitQueue(void);

Error_t    BufferCore_SendReqMsg(uint32_t localQID, void* pMsg, uint32_t size);
Error_t    BufferCore_SendIpccSqMsg(uint32_t localQID, void* pData, uint32_t size);
BufferMsg_t*  BufferCore_ReceiveMsg(uint32_t localQID, uint32_t size);
void       BufferCore_DumpAllQueue(void);
ATTR_ALWAYS_INLINE void BufferCore_HandleFEIpcMsg(void);
ATTR_ALWAYS_INLINE void BufferCore_HandleSporLutIpc(void);

#if (ENABLE_BUFF_MSG_DEBUG_STEP == TRUE)
#define SET_MSG_STEP(P_MSG, STEPN)        (((MsgRW_t*)P_MSG)->step = STEPN)
#else
#define SET_MSG_STEP(P_MSG, STEPN)
#endif
