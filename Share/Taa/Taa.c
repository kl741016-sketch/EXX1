// =================================================================================
//
//  Copyright (C) 2021 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
//=============================================================================
//!
//! @file  Taa.c
//! @brief  High level interfaces of DSM
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "AutoInit.h"
#include "SysTypes.h"
#include "SharedVarsSoc.h"
#include "ErrorCodes.h"
#include "MemAlloc.h"
#include "Debug.h"
#include "MemIo.h"
#include "HalCpu.h"
#include "Media.h"
#include "FiberScheduler.h"
#include "SharedRegion.h"
#include "Fio.h"
#include "Cache.h"
#include "Taa.h"
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#include "Ftl.h"
#endif

//-----------------------------------------------------------------------------
//  Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------
TaaQueueMgr_t         gTaaQueueMgr;
// TaaCommCounterCtx_t*  gPReadCommCtx    = NULL;
// TaaCommCounterCtx_t*  gPWriteCommCtx   = NULL;
// TaaCommCounterCtx_t*  gPFcReadCommCtx  = NULL;
// TaaCommCounterCtx_t*  gPFcWriteCommCtx = NULL;
// TaaTreatCounterCtx_t* gPTreatCtx       = NULL;

//-----------------------------------------------------------------------------
//  Imported Data Proto-type Without Header Include
//-----------------------------------------------------------------------------
extern NfInfo_t         gNfInfo;
//-----------------------------------------------------------------------------
//  Imported Function Proto-type Without Header Include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static void Taa_InitQueue(void);
// static void CheckFastCommnucationAlertFifo(void);
// static void CheckCommnucationTreatmentAlertFifo(void);
//  void CheckCommnucationTreatmentAlertFifo(void);
// static void TaaAlertMessageFifoFiber(void);

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------
// void CommunicationCouterUpdate(uint64_t counterAddr, TaaFuncEncoding_t taaFunction, uint32_t opValue)
// {
//     TaaCommCounterSqEntry_t* pCommSq = NULL;

//     pCommSq = (TaaCommCounterSqEntry_t*)HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
//     pCommSq->field.CMD_ID = 10;
//     pCommSq->field.SKIP_CQ = 0;
//     pCommSq->field.FUNCTION = taaFunction;
//     pCommSq->field.ADDR_0 = U64_TO_U32_L(counterAddr);
//     pCommSq->field.ADDR_1 = U64_TO_U32_H(counterAddr);
//     pCommSq->field.COUNT_OP_VAL = opValue;

//     HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);
//     if (pCommSq->field.SKIP_CQ == 0)
//     {
//         TaaCqEntry_t* pTaaCq = TaaQueueWaitCompletion();
//         if (pTaaCq != NULL)
//         {
//             if (pTaaCq->field.CMD_ID != 10)
//             {
//                 D_PRINTF("TAA execute communication counter queue Fail!!\n");
//             }
//         }
//     }
// }

// void ResetCommunicationCouter(uint64_t counterAddr, uint32_t opValue)
// {
//     CommunicationCouterUpdate(counterAddr, cTaaLoad, opValue);
// }

// void FastCommunicationCouterUpdate(uint64_t counterAddr, TaaFuncEncoding_t taaFunction, uint32_t opValue)
// {
//     TaaCommCounterSqEntry_t* pCommSq = NULL;

//     pCommSq = HalTaa_RequestFastCommCounterSqEntry(gTaaQueueMgr.pFastCounterSq);
//     ASSERT(pCommSq != NULL);

//     pCommSq->field.CMD_ID = 10;
//     pCommSq->field.SKIP_CQ = 1;
//     pCommSq->field.FUNCTION = taaFunction;
//     pCommSq->field.ADDR_0 = U64_TO_U32_L(counterAddr);
//     pCommSq->field.ADDR_1 = U64_TO_U32_H(counterAddr);
//     pCommSq->field.COUNT_OP_VAL = opValue;

//     HalTaa_UpdateFastCommCounterSqTailPointer(gTaaQueueMgr.pFastCounterSq, 1);
//     if (pCommSq->field.SKIP_CQ == 0)
//     {
//         TaaCqEntry_t* pTaaCq = TaaCounterQueueWaitCompletion();
//         if (pTaaCq != NULL)
//         {
//             if (pTaaCq->field.CMD_ID != 10)
//             {
//                 D_PRINTF("TAA execute fast communication counter queue Fail!!\n");
//             }
//         }
//     }
// }

// void ResetFastCommunicationCouter(uint64_t counterAddr, uint32_t opValue)
// {
//     FastCommunicationCouterUpdate(counterAddr, cTaaLoad, opValue);
// }

// void ClearCommunicationAlertFifoFlag(uint64_t counterAddr)
// {
//     CommunicationCouterUpdate(counterAddr, cTaaClear, 0x0);
// }

// void ClearFastCommunicationAlertFifoFlag(uint64_t counterAddr)
// {
//     FastCommunicationCouterUpdate(counterAddr, cTaaClear, 0x0);
// }

TaaCqEntry_t* TaaQueueWaitCompletion(void)
{
    TaaCqEntry_t* pTaaCq = NULL;
    TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();
    uint32_t timer;

    do
    {
        timer = HalTimer_GetElapsedTimeMsec(lastTick);
        if (timer > TAA_RL_QUEUE_TIMEOUT_IN_MS)
        {
            D_PRINTF("Communcation TAA queue get completion queue TaaQueueWaitCompletion timeout!!,timer:%X\n",timer);
            break;
        }

        pTaaCq = HalTaa_PopCqEntry(gTaaQueueMgr.pNormalCq,sizeof(TaaCqEntry_t));
        if (pTaaCq != NULL)
        {
            HalTaa_UpdateCqHeadPointer(gTaaQueueMgr.pNormalCq, 1);
            break;
        }
    }
    while (TRUE);

    return pTaaCq;
}

// TaaCqEntry_t* TaaCounterQueueWaitCompletion(void)
// {
//     TaaCqEntry_t* pTaaCq = NULL;
//     TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();
//     uint32_t timer;

//     do
//     {
//         timer = HalTimer_GetElapsedTimeMsec(lastTick);
//         if (timer > TAA_RL_QUEUE_TIMEOUT_IN_MS)
//         {
//             D_PRINTF("Fast communcation TAA counter queue TaaCounterQueueWaitCompletion get completion queue timeout!!,timer:%X\n",timer);
//             break;
//         }

//         pTaaCq = HalTaa_PopFastCommCounterCqEntry(gTaaQueueMgr.pFastCounterCq,sizeof(TaaCqEntry_t));
//         if (pTaaCq != NULL)
//         {
//             HalTaa_UpdateFastCommCounterCqHeadPointer(gTaaQueueMgr.pFastCounterCq, 1);
//             break;
//         }
//     }
//     while (TRUE);

//     return pTaaCq;
// }

// TaaCommCounterCtx_t* Taa_InitCommuncationCounter(uint32_t counterValue, uint32_t highThreshold, uint32_t lowThreshold, uint32_t countercnt)
// {
//     // Initial communcation counter
//     uint32_t alignment = 8, idx = 0;
//     D_PRINTF("Initial communcation counter[%d]\n", countercnt);
//     //TaaCommCounterCtx_t* pCommCtx = (TaaCommCounterCtx_t*)MEM_AllocSids( sizeof(TaaCommCounterCtx_t) * countercnt, alignment);

//     TaaCommCounterCtx_t* pCommCtx = (TaaCommCounterCtx_t*)DDR_AllocBuffer("Taa Communication Counter", sizeof(TaaCommCounterCtx_t) * countercnt, alignment);
//     MEM_CLR((void*)&(pCommCtx[idx]), ALIGN_CEIL(sizeof(TaaCommCounterCtx_t) * countercnt, alignment));
//     D_PRINTF("Taa Counter alloc Addr[%X%X]\n", U64_TO_U32_H((uint64_t)pCommCtx), U64_TO_U32_L((uint64_t)pCommCtx));
//     for (idx = 0; idx < countercnt ; idx++)
//     {
//         if (&(pCommCtx[idx]) == NULL)
//         {
//             D_PRINTF("Allocate communiction counter context fail!!\n");
//         }
//         else
//         {
//             pCommCtx[idx].field.COUNTER_VALID = 0x1;
//             pCommCtx[idx].field.LOW_THRESHOLD = lowThreshold;
//             pCommCtx[idx].field.HIGH_THRESHOLD = highThreshold;
//             pCommCtx[idx].field.COUNTER_VAL = counterValue;
//         }
//     }
//     D_PRINTF("Initial communcation counter[%d]  Addr[%X%X]...........End\n", countercnt, U64_TO_U32_H((uint64_t)pCommCtx), U64_TO_U32_L((uint64_t)pCommCtx));
//     return pCommCtx;
//  }

//-----------------------------------------------------------------------------
//  Private functions
//-----------------------------------------------------------------------------
/**
 *    This fucntion is used to initialize the DSM SQ and CQ packs for current _CORE_
 *
 *   @param[in]                         void
 *
 *   @return                               none
 */
void Taa_InitQueue(void)
{
    Error_t error = cEcNoError;

    gTaaQueueMgr.pNormalSq      = (HalFwQueueMgr_t*)MEM_AllocDtcm(TAA_SUBMISSION_QUEUE_SIZE, 8);
    gTaaQueueMgr.pNormalCq      = (HalFwQueueMgr_t*)MEM_AllocDtcm(TAA_COMPLETION_QUEUE_SIZE, 8);
    gTaaQueueMgr.pFastCounterSq = (HalFwQueueMgr_t*)MEM_AllocDtcm(TAA_COMM_COUNTER_SQ_SIZE , 8);
    gTaaQueueMgr.pFastCounterCq = (HalFwQueueMgr_t*)MEM_AllocDtcm(TAA_COMM_COUNTER_CQ_SIZE , 8);

    MEM_CLR((void*)gTaaQueueMgr.pNormalSq      , TAA_SUBMISSION_QUEUE_SIZE);
    MEM_CLR((void*)gTaaQueueMgr.pNormalCq      , TAA_COMPLETION_QUEUE_SIZE);
    MEM_CLR((void*)gTaaQueueMgr.pFastCounterSq , TAA_COMM_COUNTER_SQ_SIZE);
    MEM_CLR((void*)gTaaQueueMgr.pFastCounterCq , TAA_COMM_COUNTER_CQ_SIZE);

    error |= HalTaa_InitSq(gTaaQueueMgr.pNormalSq, TAA_SUBMISSION_QUEUE_ENTRY_CNT, TRUE);
    error |= HalTaa_InitCq(gTaaQueueMgr.pNormalCq, TAA_COMPLETION_QUEUE_ENTRY_CNT, TRUE);
    error |= HalTaa_InitFastCommCounterSq(gTaaQueueMgr.pFastCounterSq, TAA_COMM_COUNTER_SQ_ENTRY_CNT, TRUE);
    error |= HalTaa_InitFastCommCounterCq(gTaaQueueMgr.pFastCounterCq, TAA_COMM_COUNTER_CQ_ENTRY_CNT, TRUE);
    MEM_COPY((void*)&gNfInfo, (void*)FirmwareConfig_GetNfinfoPtr(), sizeof(NfInfo_t));

    // if (HalCpu_GetClusterId() == 0 && HalCpu_GetCoreId() == 0)
    // {
    //     gTaaQueueMgr.pAlertFifo   = (HalFwQueueMgr_t*)MEM_AllocDtcm(TAA_ALERT_FIFO_QUEUE_SIZE, 8);
    //     gTaaQueueMgr.pFcAlertFifo = (HalFwQueueMgr_t*)MEM_AllocDtcm(TAA_ALERT_FIFO_QUEUE_SIZE, 8);

    //     MEM_CLR((void*)gTaaQueueMgr.pAlertFifo  , TAA_ALERT_FIFO_QUEUE_SIZE);
    //     MEM_CLR((void*)gTaaQueueMgr.pFcAlertFifo, TAA_ALERT_FIFO_QUEUE_SIZE);

    //     error |= HalTaa_InitAlertFifoQueue(gTaaQueueMgr.pAlertFifo, TAA_ALERT_FIFO_QUEUE_ENTRY_CNT, TRUE, TAA_ALERT_FIFO_INTERRUPT_THRESHOLD);
    //     error |= HalTaa_InitFastCommCounterAlertFifoQueue(gTaaQueueMgr.pFcAlertFifo, TAA_ALERT_FIFO_QUEUE_ENTRY_CNT, TRUE, TAA_ALERT_FIFO_INTERRUPT_THRESHOLD);
    // }

    D_PRINTF("[TAA ] TAAQ Init Done:%s\n", (error) ? "FAIL" : "PASS");
}

/**
 *  Initial treatement counter.
 *
 *   @param[in]  void
 *
 *   @return    none
 */
// void Taa_InitTreatmentCounter(void)
// {
//     uint32_t counterCnt = 1;
//     uint32_t alignment = 8;
//     TaaTreatCounterCtx_t* pTreatCtx = (TaaTreatCounterCtx_t*)DDR_AllocBuffer("TreatmentCounter", counterCnt * sizeof(TaaTreatCounterCtx_t), alignment);

//     if (pTreatCtx == NULL)
//     {
//         D_PRINTF("Allocate treatment counter context fail!!\n");
//     }
//     else
//     {
//         MEM_CLR((void*)pTreatCtx, ALIGN_CEIL(counterCnt*sizeof(TaaTreatCounterCtx_t), alignment));
//         gPTreatCtx = pTreatCtx;
//         gPTreatCtx->field.COUNTER_VALID  = 1;
//         gPTreatCtx->field.UP_DOWN_COUNT  = 0;
//         gPTreatCtx->field.INCR_DECR_RATE = 1;
//         gPTreatCtx->field.LOW_THRESHOLD  = 0x6;
//         gPTreatCtx->field.HIGH_THRESHOLD = 0x200;
//         gPTreatCtx->field.COUNTER_VAL    = 0x13;
//     }
// }

/**
 *   TAA fast commnucation alert message fifo operation.
 *
 *   @param[in] void
 *
 *   @return    none
 */
// void CheckFastCommnucationAlertFifo(void)
// {
//     TaaAlertMsgFifo_t* pFcAlertFifo = NULL;
//     uint64_t counterAddr;
//     pFcAlertFifo = HalTaa_PopFastCommCounterAlertFifoCqEntry(gTaaQueueMgr.pFcAlertFifo,sizeof(TaaAlertMsgFifo_t));
//     if (pFcAlertFifo != NULL)
//     {
//         counterAddr = (uint64_t)(pFcAlertFifo->ADDR_1) << 32 | pFcAlertFifo->ADDR_0;
//         HalTaa_UpdateFastCommCounterAlertFifoCqHeadPointer(gTaaQueueMgr.pFcAlertFifo, 1);
//         D_PRINTF("TAA fast communication counter update!!\n");
//     }
// }

/**
 *   TAA commnucation and treatment alert message fifo operation.
 *
 *   @param[in]  void
 *
 *   @return    none
 */
// void CheckCommnucationTreatmentAlertFifo(void)
// {
//     TaaAlertMsgFifo_t* pAlertFifo = NULL;
//     uint64_t counterAddr;

//     pAlertFifo = HalTaa_PopAlertFifoCqEntry(gTaaQueueMgr.pAlertFifo,sizeof(TaaAlertMsgFifo_t));
//     if (pAlertFifo != NULL)
//     {
//         counterAddr = (uint64_t)(pAlertFifo->ADDR_1) << 32 | pAlertFifo->ADDR_0;
//         HalTaa_UpdateAlertFifoCqHeadPointer(gTaaQueueMgr.pAlertFifo, 1);

//         if (counterAddr == (uint64_t)gPTreatCtx)
//         {
//             D_PRINTF("TAA treatment counter update!!\n");
//         }
//         else
//         {
//             D_PRINTF("TAA communication counter update!!\n");
//         }
//     }
// }

/**
 *   Check fast communcation and communcation alert meaasge  fifo fiber
 *
 *   @param[in]      void
 *
 *   @return             none
 */
// void TaaAlertMessageFifoFiber(void)
// {
//     if (gTaaCounterUpdateEnable == 1)
//     {
//         CheckFastCommnucationAlertFifo();  ///< check FastCommunication fifo
//         CheckCommnucationTreatmentAlertFifo();  ///< check Communication fifo
//     }
// }

/**
 *   Initialize TAA queue
 *   -Initial commnuncation and treatement conuter in core 0
 *
 *   @param[in]        void
 *
 *   @return               none
 */
void Taa_InitQueueAndCounter(void)
{
    Taa_InitQueue();

    // if (HalCpu_GetClusterId() == cCluster0 && HalCpu_GetCoreId() == cCore0)
    // {
    //     Taa_InitTreatmentCounter();
    //     // FiberScheduler_RegisterFiber(cTaaAlertMessageFifoFiberId, &TaaAlertMessageFifoFiber, true, 1);
    // }
}

/**
 *   Convert TAA Addr for Errata SSDD-20928
 *
 *   When FW Need TAA to access 0x10 0000 0000 - 0x01 F000 0000
 *
 *   FW Need to Convert it into 0x30 0000 0000 - 0x3F 0000 0000
 *
 *   @param[in]  addr        Taa Access Addr
 *
 *   @return     addr or addr with workaround
*/
// inline uint64_t Taa_Addr_Convert(uint64_t addr)
// {
//     return (((uint64_t)addr & (uint64_t)B_36) ? ((uint64_t)((uint64_t)addr | (uint64_t)B_37)) : ((uint64_t)addr));
// }

/**
 *   Random access function - write command.
 *
 *   @param[in]  dramAddr        DRAM start address (40 bits) to which the value is written.
 *   @param[in]  value           Value to be written to address.
 *
 *   @return     none
*/
// void AplTaa_RandomWrite(uint64_t addr0, uint32_t value)
// {
//     //D_PRINTF("Taa Upd Addr|%X V|%X\n", (uint32_t)addr0, value);

//     TaaSqEntry_t* pTaaSq = NULL;

//     addr0 = TAA_ADDR_CONVERT(addr0);

//     pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
//     pTaaSq->field.FUNCTION           = cTaaRandomWrite;
//     pTaaSq->field.CMD_ID             = 0;
//     pTaaSq->field.ADDR_0             = U64_TO_U32_L(addr0);
//     pTaaSq->field.ADDR_0_HI          = U64_TO_U32_H(addr0);
//     pTaaSq->field.WR_RD_DATA_OR_MASK = value;

//     HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

//     TaaCqEntry_t* pTaaCq = TaaQueueWaitCompletion();

//     if (pTaaCq != NULL)
//     {
//         D_PRINTF("TAA execute list write queue %s!!\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail");
//     }
// }

/**
 *   Random access function - read command.
 *
 *   @param[in]  dramAddr        DRAM start address (40 bits) to which the value is written.
 *
 *   @return     none
*/
// uint32_t AplTaa_RandomRead(uint64_t addr0)
// {
//     TaaSqEntry_t* pTaaSq = NULL;
//     uint32_t      value;

//     addr0 = TAA_ADDR_CONVERT(addr0);

//     pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
//     pTaaSq->field.FUNCTION  = cTaaRandomRead;
//     pTaaSq->field.CMD_ID    = 1;
//     pTaaSq->field.ADDR_0    = U64_TO_U32_L(addr0);
//     pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(addr0);

//     HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

//     TaaCqEntry_t* pTaaCq = TaaQueueWaitCompletion();

//     if (pTaaCq != NULL)
//     {
//         D_PRINTF("TAA execute random read queue %s!! ReadData|%X\n"
//                 , (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail"
//                 , pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA);

//         value = pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA;
//     }
//     else
//     {
//         value = 0xFFFFFFFF;
//     }

//     return value;
// }

/**
 *   Random access function - Exchange command.
 *
 *   @param[in]  dramAddr        DRAM start address (40 bits) to which the value is written.
 *   @param[in]  value           Value to be written to address.
 *
 *   @return     none
 */
// void AplTaa_RandomExchange(uint64_t addr0, uint32_t value)
// {
//     TaaSqEntry_t* pTaaSq = NULL;

//     addr0 = TAA_ADDR_CONVERT(addr0);

//     pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
//     pTaaSq->field.FUNCTION           = cTaaRandomExchange;
//     pTaaSq->field.CMD_ID             = 2;
//     pTaaSq->field.ADDR_0             = U64_TO_U32_L(addr0);
//     pTaaSq->field.ADDR_0_HI          = U64_TO_U32_H(addr0);
//     pTaaSq->field.WR_RD_DATA_OR_MASK = value;

//     HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

//     TaaCqEntry_t* pTaaCq = TaaQueueWaitCompletion();

//     if (pTaaCq != NULL)
//     {
//         D_PRINTF("TAA execute random exchange queue %s!! ReadData|%X NewData|%X\n"
//                     , ((pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail")
//                     , pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA
//                     , *(uint32_t*)addr0);
//     }
// }

/**
 *   Random access function - test set return command. Only queue mode
 *
 *   @param[in]  dramAddr        DRAM start address (40 bits) to which the value is written.
 *   @param[in]  expValue        expect value is compared with the value of DRAM
 *   @param[in]  newVaule        new value is writtrn to DRAM if compare matches
 *
 *   @return     none
 */
// void AplTaa_RandomTestSetReturn(uint64_t addr0, uint32_t expValue, uint32_t newVaule)
// {
//     TaaSqEntry_t* pTaaSq = NULL;

//     addr0 = TAA_ADDR_CONVERT(addr0);

//     pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
//     pTaaSq->field.FUNCTION                       = cTaaTestRandomSetReturn;
//     pTaaSq->field.CMD_ID                         = 3;
//     pTaaSq->field.ADDR_0                         = U64_TO_U32_L(addr0);
//     pTaaSq->field.ADDR_0_HI                      = U64_TO_U32_H(addr0);
//     pTaaSq->field.ADDR_3_OR_RANDOM_REPLACE_ENTRY = newVaule;
//     pTaaSq->field.RAND_EXP_DATA                  = expValue;

//     HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

//     TaaCqEntry_t* pTaaCq = TaaQueueWaitCompletion();

//     if (pTaaCq != NULL)
//     {
//         D_PRINTF("TAA execute random test set return queue %S!!\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail");
//         D_PRINTF("Read Data|%X Dram data|%X\n", pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA, *(uint32_t*)addr0);
//     }
// }

/**
 *   List-based access function - write command.
 *
 *   @param[in]  tcmAddr0         TCM start address (40 bits) that stores the new data.
 *   @param[in]  dramAddr         DRAM start address (40 bits) to which the new data retrieved from srcAddr is written.
 *   @param[in]  listCount        Transfer length (up to 32 entries). Each entry stores 32 bits of data.
 *
 *   @return     none
 */
// void AplTaa_ListWrite(uint64_t addr0, uint64_t addr1, uint32_t len)
// {
//     TaaSqEntry_t* pTaaSq = NULL;

//     addr0 = TAA_ADDR_CONVERT(addr0);
//     addr1 = TAA_ADDR_CONVERT(addr1);

//     pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
//     pTaaSq->field.FUNCTION  = cTaaListWrite;
//     pTaaSq->field.LIST_LEN  = len;
//     pTaaSq->field.CMD_ID    = 4;
//     pTaaSq->field.ADDR_0    = U64_TO_U32_L(addr0);
//     pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(addr0);
//     pTaaSq->field.ADDR_1    = U64_TO_U32_L(addr1);
//     pTaaSq->field.ADDR_1_HI = U64_TO_U32_H(addr1);

//     HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

//     TaaCqEntry_t* pTaaCq = TaaQueueWaitCompletion();

//     if (pTaaCq != NULL)
//     {
//         D_PRINTF("TAA execute list write queue %S!!\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail");
//         D_PRINTF("Rslt|%d.%d -> %X%X.%X%X\n", *(uint32_t*)addr0, *(uint32_t*)addr1, U64_TO_U32_H(addr0), U64_TO_U32_L(addr0), U64_TO_U32_H(addr1), U64_TO_U32_L(addr1));
//     }
// }

/**
 *    List-based access function - read command.
 *
 *   @param[in]  tcmAddr0         TCM start address (40 bits) that stores the data read from dramAddr.
 *   @param[in]  dramAddr         DRAM start address (40 bits) from which the data is read out.Then the data will be stored in tcmAddr0.
 *   @param[in]  listCount        Transfer length (up to 32 entries). Each entry stores 32 bits of data.
 *
 *   @return     none
 */
// void AplTaa_ListRead(uint64_t addr0, uint64_t addr1, uint32_t len)
// {
//     TaaSqEntry_t* pTaaSq = NULL;

//     addr0 = TAA_ADDR_CONVERT(addr0);
//     addr1 = TAA_ADDR_CONVERT(addr1);

//     pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
//     pTaaSq->field.FUNCTION  = cTaaListRead;
//     pTaaSq->field.LIST_LEN  = len;
//     pTaaSq->field.CMD_ID    = 5;
//     pTaaSq->field.ADDR_0    = U64_TO_U32_L(addr0);
//     pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(addr0);
//     pTaaSq->field.ADDR_1    = U64_TO_U32_L(addr1);
//     pTaaSq->field.ADDR_1_HI = U64_TO_U32_H(addr1);

//     HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

//     TaaCqEntry_t* pTaaCq = TaaQueueWaitCompletion();

//     if (pTaaCq != NULL)
//     {
//         D_PRINTF("TAA execute list read queue %S!!\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail");
//     }
// }

/**
 *    List-based access function - read command.
 *
 *   @param[in]  tcmAddr0         TCM start address (40 bits) that stores the old data read from the dramAddr parameter.
 *   @param[in]  dramAddr         DRAM start address (40 bits):
 *                                From which the old data is read out and these old data will be stored in the tcmAddr0 parameter.
 *                                To which the new data retrieved from the newAddr parameter will be written.
 *   @param[in]  newAddr          TCM start address (40 bits) that stores the new data to be written to the desAddr parameter.
 *   @param[in]  listCount        Transfer length (up to 32 entries). Each entry stores 32 bits of data.
 *
 *   @return     none
 */
// void AplTaa_ListExchage(uint64_t addr0, uint64_t addr1, uint64_t addr2, uint32_t len)
// {
//     TaaSqEntry_t* pTaaSq = NULL;

//     addr0 = TAA_ADDR_CONVERT(addr0);
//     addr1 = TAA_ADDR_CONVERT(addr1);
//     addr2 = TAA_ADDR_CONVERT(addr2);

//     pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
//     pTaaSq->field.FUNCTION  = cTaaListExchange;
//     pTaaSq->field.LIST_LEN  = len;
//     pTaaSq->field.CMD_ID    = 6;
//     pTaaSq->field.ADDR_0    = U64_TO_U32_L(addr0);
//     pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(addr0);
//     pTaaSq->field.ADDR_1    = U64_TO_U32_L(addr1);
//     pTaaSq->field.ADDR_1_HI = U64_TO_U32_H(addr1);
//     pTaaSq->field.ADDR_2    = U64_TO_U32_L(addr2);
//     pTaaSq->field.ADDR_2_HI = U64_TO_U32_H(addr2);

//     HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

//     TaaCqEntry_t* pTaaCq = TaaQueueWaitCompletion();

//     if (pTaaCq != NULL)
//     {
//         D_PRINTF("TAA execute list exchage queue %S!!\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail");
//     }
// }

/**
 *   List-based access function - read command.
 *
 *   @param[in]  tcmAddr0         TCM start address (40 bits) where the list of buffer memory addresses resides.
 *   @param[in]  tcmAddr1         TCM start address (40 bits) where the list of expected values resides.
 *   @param[in]  listCount        Transfer length (up to 32 entries). Each entry stores 32 bits of data.
 *
 *   @return     none
 */
// void AplTaa_ListTestCheck(uint64_t addr0, uint64_t addr1, uint32_t len)
// {
//     TaaSqEntry_t* pTaaSq = NULL;

//     addr0 = TAA_ADDR_CONVERT(addr0);
//     addr1 = TAA_ADDR_CONVERT(addr1);

//     pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
//     pTaaSq->field.FUNCTION  = cTaaListTestCheck;
//     pTaaSq->field.LIST_LEN  = len;
//     pTaaSq->field.CMD_ID    = 7;
//     pTaaSq->field.ADDR_0    = U64_TO_U32_L(addr0);
//     pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(addr0);
//     pTaaSq->field.ADDR_1    = U64_TO_U32_L(addr1);
//     pTaaSq->field.ADDR_1_HI = U64_TO_U32_H(addr1);

//     HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

//     TaaCqEntry_t* pTaaCq = TaaQueueWaitCompletion();

//     if (pTaaCq != NULL)
//     {
//         D_PRINTF("TAA execute list test check queue %S!! ListStatus|%X\n"
//             , (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail"
//             ,  pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA);
//     }
// }

/**
 *    List-based access function - read command.
 *
 *   @param[in]  tcmAddr0         TCM start address (40 bits) where the list of buffer memory addresses resides.
 *   @param[in]  tcmAddr1         TCM start address (40 bits) where the list of expected values resides.
 *   @param[in]  tcmAddr2         TCM start address (40 bits) where the list of new values resides.
 *   @param[in]  listCount        Transfer length (up to 32 entries). Each entry stores 32 bits of data.
 *
 *   @return     none
 */
// void AplTaa_ListTestSet(uint64_t addr0, uint64_t addr1, uint64_t addr2, uint32_t len)
// {
//     TaaSqEntry_t* pTaaSq = NULL;

//     addr0 = TAA_ADDR_CONVERT(addr0);
//     addr1 = TAA_ADDR_CONVERT(addr1);
//     addr2 = TAA_ADDR_CONVERT(addr2);

//     pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
//     pTaaSq->field.FUNCTION  = cTaaListTestSet;
//     pTaaSq->field.LIST_LEN  = len;
//     pTaaSq->field.CMD_ID    = 8;
//     pTaaSq->field.ADDR_0    = U64_TO_U32_L(addr0);
//     pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(addr0);
//     pTaaSq->field.ADDR_1    = U64_TO_U32_L(addr1);
//     pTaaSq->field.ADDR_1_HI = U64_TO_U32_H(addr1);
//     pTaaSq->field.ADDR_2    = U64_TO_U32_L(addr2);
//     pTaaSq->field.ADDR_2_HI = U64_TO_U32_H(addr2);

//     HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

//     TaaCqEntry_t* pTaaCq = TaaQueueWaitCompletion();

//     if (pTaaCq != NULL)
//     {
//         D_PRINTF("TAA execute list Test set queue %S!! ListStatus|%X\n"
//                 , (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail"
//                 , pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA);
//     }
// }

/**
 *    List-based access function - read command.
 *
 *   @param[in]  tcmAddr0         TCM start address (40 bits) where the list of buffer memory addresses resides.
 *   @param[in]  tcmAddr1         TCM start address (40 bits) where the list of expected values resides.
 *   @param[in]  tcmAddr2         TCM start address (40 bits) where the list of new values resides.
 *   @param[in]  tcmAddr3         TCM start address (40 bits) where the list of old values resides, when the value of buffer memory
 *                                does not match the expected value
 *   @param[in]  listCount        Transfer length (up to 32 entries). Each entry stores 32 bits of data.
 *
 *   @return     none
 */
// void AplTaa_ListTestSetReturn(uint64_t addr0, uint64_t addr1, uint64_t addr2, uint64_t addr3, uint32_t len)
// {
//     TaaSqEntry_t* pTaaSq = NULL;

//     addr0 = TAA_ADDR_CONVERT(addr0);
//     addr1 = TAA_ADDR_CONVERT(addr1);
//     addr2 = TAA_ADDR_CONVERT(addr2);
//     addr3 = TAA_ADDR_CONVERT(addr3);

//     pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
//     pTaaSq->field.FUNCTION  = cTaaTestListSetReturn;
//     pTaaSq->field.LIST_LEN  = len;
//     pTaaSq->field.CMD_ID    = 9;
//     pTaaSq->field.ADDR_0    = U64_TO_U32_L(addr0);
//     pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(addr0);
//     pTaaSq->field.ADDR_1    = U64_TO_U32_L(addr1);
//     pTaaSq->field.ADDR_1_HI = U64_TO_U32_H(addr1);
//     pTaaSq->field.ADDR_2    = U64_TO_U32_L(addr2);
//     pTaaSq->field.ADDR_2_HI = U64_TO_U32_H(addr2);
//     pTaaSq->field.ADDR_3_OR_RANDOM_REPLACE_ENTRY = U64_TO_U32_L(addr3);
//     pTaaSq->field.ADDR_3_HI = U64_TO_U32_H(addr3);

//     HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

//     TaaCqEntry_t* pTaaCq = TaaQueueWaitCompletion();

//     if (pTaaCq != NULL)
//     {
//         D_PRINTF("TAA execute list test set return %S!! ListStatus|%X\n"
//                                     , (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail"
//                                     , pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA);
//     }
// }

/**
 *    Taa create communication counter & Init.
 *
 *   @param[in]  none.
 *
 *   @return     none
 */
// TaaCommCounterCtx_t* AplTaa_CreateCommCounter(void)
// {
//     TaaCommCounterCtx_t* pCommCtx = (TaaCommCounterCtx_t*)DDR_AllocBuffer("TaaCommCounterCtx_t", sizeof(TaaCommCounterCtx_t), 8);
//     if (pCommCtx == NULL)
//     {
//         D_PRINTF("Allocate communiction counter context fail!!\n");
//     }
//     else
//     {
//         MEM_CLR((void*)pCommCtx, ALIGN_CEIL(sizeof(TaaCommCounterCtx_t), 8));
//         D_PRINTF("Couter Addr|%d\n", (uint32_t)&pCommCtx[0]);
//     }

//     return pCommCtx;
// }

/**
 *    Taa set communication counter info.
 *
 *   @param[in]  none.
 *
 *   @return     none
 */
// void AplTaa_SetCommCounter(TaaCommCounterCtx_t* commCtx, uint32_t lowerBound, uint32_t upperBound, uint32_t value)
// {
//     // Todo: should add DONT CARE value for lower/upper bound

//     commCtx->field.COUNTER_VALID  = 0x1;// TRUE
//     commCtx->field.LOW_THRESHOLD  = lowerBound;
//     commCtx->field.HIGH_THRESHOLD = upperBound;
//     commCtx->field.COUNTER_VAL    = value;
// }

/**
 *    Clear alert message function.
 *
 *   @param[in]  none.
 *
 *   @return     none
 */
// void AplTaa_ClearAlert(uint64_t counterAddr, uint32_t isFastCouter)
// {
//     if (isFastCouter == TRUE)
//     {
//         FastCommunicationCouterUpdate(counterAddr, cTaaClear, 0x0);
//     }
//     else
//     {
//         CommunicationCouterUpdate(counterAddr, cTaaClear, 0x0);
//     }

// }

/**
 *    Taa do element value increase function.
 *
 *   @param[in]  none.
 *
 *   @return     none
 */
// void AplTaa_CounterIncrease(TaaCommCounterCtx_t* commCtx, uint32_t value, uint32_t isFastCounter)
// {
//     //D_PRINTF("VALUE1|%d Addr|%X  ++\n", (uint32_t)(commCtx->field.COUNTER_VAL), (uint32_t)commCtx);

//     if (isFastCounter == TRUE)
//     {
//         FastCommunicationCouterUpdate((uint64_t)commCtx, cTaaIncrement, value);
//     }
//     else
//     {
//         CommunicationCouterUpdate((uint64_t)commCtx, cTaaIncrement, value);
//     }

//     //D_PRINTF("VALUE2|%d Addr|%X   L.H|%X.%X\n", (uint32_t)(commCtx->field.COUNTER_VAL), (uint32_t)commCtx, (uint32_t)(commCtx->field.LOW_THRESHOLD), (uint32_t)(commCtx->field.HIGH_THRESHOLD));
// }

/**
 *    Taa do element value decrease function.
 *
 *   @param[in]  none.
 *
 *   @return     none
 */
// void AplTaa_CounterDecrease(TaaCommCounterCtx_t* commCtx, uint32_t value, uint32_t isFastCounter)
// {
//     //D_PRINTF("VALUE1|%d Addr|%X  --\n", (uint32_t)(commCtx->field.COUNTER_VAL), (uint32_t)commCtx);

//     if (isFastCounter == TRUE)
//     {
//         FastCommunicationCouterUpdate((uint64_t)commCtx, cTaaDecrement, value);
//     }
//     else
//     {
//         CommunicationCouterUpdate((uint64_t)commCtx, cTaaDecrement, value);
//     }

//     //D_PRINTF("VALUE2|%d Addr|%X   L.H|%X.%X\n", (uint32_t)(commCtx->field.COUNTER_VAL), (uint32_t)commCtx, (uint32_t)(commCtx->field.LOW_THRESHOLD), (uint32_t)(commCtx->field.HIGH_THRESHOLD));
// }

/**
 *    Check alert message fifo function.
 *
 *   @param[in]  none.
 *
 *   @return     none
 */
// void AplTaa_CounterLoadValue(TaaCommCounterCtx_t* commCtx, uint32_t value, uint32_t isFastCounter)
// {
//     D_PRINTF("VALUE1|%d Addr|%X\n", (uint32_t)(commCtx->field.COUNTER_VAL), (uint32_t)commCtx);
//     if (isFastCounter == TRUE)
//     {
//         FastCommunicationCouterUpdate((uint64_t)commCtx, cTaaLoad, value);
//     }
//     else
//     {
//         CommunicationCouterUpdate((uint64_t)commCtx, cTaaLoad, value);
//     }
//     D_PRINTF("VALUE2|%d Addr|%X\n", (uint32_t)(commCtx->field.COUNTER_VAL), (uint32_t)commCtx);
// }

/**
 *    Taa create treat counter & Init.
 *
 *   @param[in]  none.
 *
 *   @return     none
 */
// TaaTreatCounterCtx_t* AplTaa_CreateTreatCounter(void)
// {
//     TaaTreatCounterCtx_t* pTreatCtx = (TaaTreatCounterCtx_t*)DDR_AllocBuffer("Taa TreatCounter", sizeof(TaaTreatCounterCtx_t), 8);

//     if (pTreatCtx == NULL)
//     {
//         D_PRINTF("Allocate treat counter context fail!!\n");
//     }
//     else
//     {
//         MEM_CLR((void*)pTreatCtx, ALIGN_CEIL(sizeof(TaaTreatCounterCtx_t), 8));
//         D_PRINTF("Couter Addr|%d\n", (uint32_t)&pTreatCtx[0]);
//     }

//     return pTreatCtx;
// }

/**
 *    Taa set treat counter info.
 *
 *   @param[in]  none.
 *
 *   @return     none
 */
// void AplTaa_SetTreatCounter(TaaTreatCounterCtx_t* treatCtx, uint32_t lowerBound, uint32_t upperBound, uint32_t value, uint32_t direction, uint32_t deltaRate)
// {
//     // Todo: should add DONT CARE value for lower/upper bound...etc
//     treatCtx->field.COUNTER_VALID  = 1; // TRUE
//     treatCtx->field.UP_DOWN_COUNT  = direction; // 1:for increase, 0:for decrease
//     treatCtx->field.INCR_DECR_RATE = deltaRate;
//     treatCtx->field.LOW_THRESHOLD  = lowerBound;
//     treatCtx->field.HIGH_THRESHOLD = upperBound;
//     treatCtx->field.COUNTER_VAL    = value;

//     HalTaa_InitTreatmentCounter((uint64_t)treatCtx, 1, TRUE, 0x500, 0);
// }

/**
 *    Check alert message fifo function.
 *
 *   @param[in]  none.
 *
 *   @return     none
 */
// void AplTaa_CheckAlertFifo(void)
// {
//     TaaAlertMsgFifo_t* pFcAlertFifo = NULL;
//     TaaAlertMsgFifo_t* pAlertFifo = NULL;

//     do
//     {
//         pFcAlertFifo = HalTaa_PopFastCommCounterAlertFifoCqEntry(gTaaQueueMgr.pFcAlertFifo, sizeof(TaaAlertMsgFifo_t));
//         if (pFcAlertFifo != NULL)
//         {
//             HalTaa_UpdateFastCommCounterAlertFifoCqHeadPointer(gTaaQueueMgr.pFcAlertFifo, 1);
//             D_PRINTF("TAA fast communication queue counter %X Hi.Lo|%1X.%1X!!\n"
//             , pFcAlertFifo->ADDR_0
//             , pFcAlertFifo->THRESHOLD_HIGH_HIT
//             , pFcAlertFifo->THRESHOLD_LOW_HIT);

//             break;
//         }

//         pAlertFifo = HalTaa_PopAlertFifoCqEntry(gTaaQueueMgr.pAlertFifo, sizeof(TaaAlertMsgFifo_t));
//         if (pAlertFifo != NULL)
//         {
//             D_PRINTF("TAA treatment counter or command queue counter %X Hi.Lo|%1X.%1X!!\n"
//             , pAlertFifo->ADDR_0
//             , pAlertFifo->THRESHOLD_HIGH_HIT
//             , pAlertFifo->THRESHOLD_LOW_HIT);

//             HalTaa_UpdateAlertFifoCqHeadPointer(gTaaQueueMgr.pAlertFifo, 1);
//             break;
//         }
//     }
//     while (TRUE);
// }
