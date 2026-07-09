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
#pragma once

//=============================================================================
//!
//! @file   Taa.h
//! @brief  Middle Layer to interact with TAA between the upper layer firmware and HAL
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "DeviceTypes.h"
#include "HalTaa.h"
#include "MessageTypes.h"
#include "HalTimer.h"
#include "FirmwareConfig.h"
#if (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
#include "Fio.h"
#endif
/**********************************************************************************
* *                                                                               *
* Constant Definitions *                                                          *
* *                                                                               *
***********************************************************************************/

/**********************************************************************************
* *                                                                               *
* Macros Definitions *                                                            *
* *                                                                               *
***********************************************************************************/
#define TAA_SUBMISSION_QUEUE_ENTRY_CNT                      (512)
#define TAA_SUBMISSION_QUEUE_PROC_CNT                       (TAA_SUBMISSION_QUEUE_ENTRY_CNT - 1)
#define TAA_SUBMISSION_QUEUE_SIZE                           (TAA_SUBMISSION_QUEUE_ENTRY_CNT * sizeof(TaaSqEntry_t) + sizeof(HalFwQueueMgr_t))

#define TAA_COMPLETION_QUEUE_ENTRY_CNT                      (512)
#define TAA_COMPLETION_QUEUE_SIZE                           (TAA_COMPLETION_QUEUE_ENTRY_CNT * sizeof(TaaCqEntry_t) + sizeof(HalFwQueueMgr_t))

#define TAA_COMM_COUNTER_SQ_ENTRY_CNT                       (1)
#define TAA_COMM_COUNTER_SQ_SIZE                            (TAA_COMM_COUNTER_SQ_ENTRY_CNT * sizeof(TaaCommCounterSqEntry_t) + sizeof(HalFwQueueMgr_t))  // using fixed len

#define TAA_COMM_COUNTER_CQ_ENTRY_CNT                       (1)
#define TAA_COMM_COUNTER_CQ_SIZE                            (TAA_COMM_COUNTER_CQ_ENTRY_CNT * sizeof(TaaCommCounterCqEntry_t) + sizeof(HalFwQueueMgr_t))

#define TAA_ALERT_FIFO_INTERRUPT_THRESHOLD                  (1)
#define TAA_ALERT_FIFO_QUEUE_ENTRY_CNT                      (1)
#define TAA_ALERT_FIFO_QUEUE_SIZE                           (TAA_ALERT_FIFO_QUEUE_ENTRY_CNT * sizeof(TaaAlertMsgFifo_t) + sizeof(HalFwQueueMgr_t))

#define TAA_RL_QUEUE_TIMEOUT_IN_MS                          (10000)
#define TAA_COUNTER_QUEUE_TIMEOUT_IN_MS                     (10000)

#if (_GENERATION_ == GENERATION_VAIL_B0)
#define TAA_ADDR_CONVERT(ADDR)                              ((uint64_t)ADDR)
#else
#define TAA_ADDR_CONVERT(ADDR)                              ((((uint64_t)(ADDR) & (uint64_t)B_36) ? ((uint64_t)((uint64_t)(ADDR) | (uint64_t)B_37)) : ((uint64_t)(ADDR))))
#endif

#define TAA_COUNTER_VAL       (1)
#define TAA_COUNTER_TH_H      (DWORD_MASK)
#define TAA_COUNTER_TH_L      (0)

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
typedef struct
{
    HalFwQueueMgr_t* pNormalSq;
    HalFwQueueMgr_t* pNormalCq;
    HalFwQueueMgr_t* pFastCounterSq;
    HalFwQueueMgr_t* pFastCounterCq;
    HalFwQueueMgr_t* pAlertFifo;
    HalFwQueueMgr_t* pFcAlertFifo;
} TaaQueueMgr_t;


#if ((_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN))

enum
{
    cTaaOp_LutRandomWrite = 0,             //  0/< Random Write Function
    cTaaOp_LutRandomRead,                  //  1/< Random Read Function
    cTaaOp_LutRandomExchange,              //  2/< Random Exchange Function
    cTaaOp_LutRandomSetReturn,             //  3/< Random Set Return Function
    cTaaOp_LutListWrite,                   //  4/< Write List Function
    cTaaOp_LutListRead,                    //  5/< Read List Function
    cTaaOp_LutListExchange,                //  6/< List Exchange Function
    cTaaOp_LutListSet,                     //  7/< List Set Return Function
    cTaaOp_LutCount
} ;
enum
{
    cTaaOp_LookupRoot = 0,                 //  0/< Lookup Root table random taa.
    cTaaOp_Write,                          //  1/< Write host data.
    cTaaOp_TrimRoot,                       //  2/< Trim Lookup root.
    cTaaOp_Trim4K,                         //  3/< Trim 4K
    cTaaOp_Trim72K,                        //  4/< Trim 64K/72K.
    cTaaOp_Skip,                           //  5/< Write link, root, .. don't need handle CQ.
    cTaaOp_P2LCheck,                       //  6/< Test and check valid LAA of P2L.
    cTaaOp_AcrUpdate,                      //  7/< Test set and return.ACR table update to L2P table.
    cTaaOp_CmdCount
};


//-----------------------------------------------------------------------------
#endif

//-----------------------------------------------------------------------------
//  Public Exported Variable Reference
//-----------------------------------------------------------------------------

extern TaaQueueMgr_t            gTaaQueueMgr;
extern TaaCommCounterCtx_t*     gPReadCommCtx;
extern TaaCommCounterCtx_t*     gPWriteCommCtx;
extern TaaCommCounterCtx_t*     gPFcReadCommCtx;
extern TaaCommCounterCtx_t*     gPFcWriteCommCtx;
extern TaaTreatCounterCtx_t*    gPTreatCtx;

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
/**
 *   Initial communcation counter.
 *
 *   @param[in]  counterValue         Counter initial value
 *   @param[in]  highThreshold        Counter value upper bound
 *   @param[in]  lowThreshold         Counter value lower bound
 *
 *   @return    TaaCommCounterCtx_t   Counter context
 */
TaaCommCounterCtx_t* Taa_InitCommuncationCounter(uint32_t counterValue, uint32_t highThreshold, uint32_t lowThreshold, uint32_t countercnt);

/**
 *   @brief Communication counter update
 *
 *   @param[in]  counterAddr         Counter address that randomly at any location in memory
 *   @param[in]  taaFunction         TAA function encoding
 *   @param[in]  opValue             Counter Operand Value, update counter by opValue value
 *
 *   @return     none
 */
//-----------------------------------------------------------------------------
void CommunicationCouterUpdate(uint64_t counterAddr, TaaFuncEncoding_t taaFunction, uint32_t opValue);

/**
 *   @brief Fast communication counter update
 *
 *   @param[in]  counterAddr       Counter address that randomly at any location in memory
 *   @param[in]  taaFunction       TAA function encoding
 *   @param[in]  opValue           Counter operand value, update counter by opValue value
 *
 *   @return     none
*/
void FastCommunicationCouterUpdate(uint64_t counterAddr, TaaFuncEncoding_t taaFunction, uint32_t opValue);

/**
 *   @brief TAA queue operation - Wait until any completion happens for application.
 *
 *   @param[in]  void
 *
 *   @return     Pointer to the availabe TAA completion queue
 */
TaaCqEntry_t* TaaQueueWaitCompletion(void);

/**
 *   @brief TAA counter completion queue operation - wait until any completion happens for application.
 *
 *   @param[in]  void
 *
 *   @return     Pointer to the availabe TAA counter completion queue
 */
TaaCqEntry_t* TaaCounterQueueWaitCompletion(void);

/**
 *   @brief Conmmunication counter clear threshold alert message flag
 *
 *   @param[in]  counterAddr     Counter address that randomly at any location in memory
 *
 *   @return     none
 */
void ClearCommunicationAlertFifoFlag(uint64_t counterAddr);

/**
 *    @brief Fast conmmunication counter clear threshold alert message flag
 *
 *   @param[in]  counterAddr     Counter address that randomly at any location in memory
 *   @param[in]  opValue         Counter operand value
 *
 *   @return     none
 */
void ClearFastCommunicationAlertFifoFlag(uint64_t counterAddr);

/**
 *   @brief Communication counter reset to specific value
 *
 *   @param[in]  counterAddr      Counter address that randomly at any location in memory
 *   @param[in]  opValue          Counter operand value, used to load counter to specific value
 *
 *   @return     none
*/
void ResetCommunicationCouter(uint64_t counterAddr, uint32_t opValue);

/**
 *   @brief Fast communication counter reset
 *
 *   @param[in]  counterAddr     Counter address that randomly at any location in memory
 *   @param[in]  opValue         Counter operand value
 *
 *   @return     none
 */
void ResetFastCommunicationCouter(uint64_t counterAddr, uint32_t opValue);

/**
 *   Initialize TAA queue
 *   -Initial commnuncation and treatement conuter in core 0
 *
 *   @param[in]        void
 *
 *   @return               none
 */
void                  Taa_InitQueueAndCounter(void);

// uint64_t              Taa_Addr_Convert(uint64_t addr);

void                  AplTaa_RandomWrite(uint64_t addr0, uint32_t value);
uint32_t              AplTaa_RandomRead(uint64_t addr0);
void                  AplTaa_RandomExchange(uint64_t addr0, uint32_t value);
void                  AplTaa_RandomTestSetReturn(uint64_t addr0, uint32_t expValue, uint32_t newVaule);

void                  AplTaa_ListWrite(uint64_t addr0, uint64_t addr1, uint32_t listCount);
void                  AplTaa_ListRead(uint64_t addr0, uint64_t addr1, uint32_t listCount);
void                  AplTaa_ListExchage(uint64_t addr0, uint64_t addr1, uint64_t addr2, uint32_t listCount);
void                  AplTaa_ListTestCheck(uint64_t addr0, uint64_t addr1, uint32_t listCount);
void                  AplTaa_ListTestSet(uint64_t addr0, uint64_t addr1, uint64_t addr2, uint32_t listCount);
void                  AplTaa_ListTestSetReturn(uint64_t addr0, uint64_t addr1, uint64_t addr2, uint64_t addr3, uint32_t listCount);

TaaCommCounterCtx_t*  AplTaa_CreateCommCounter(void);
void                  AplTaa_SetCommCounter(TaaCommCounterCtx_t* commCtx, uint32_t lowerBound, uint32_t upperBound, uint32_t value);
void                  AplTaa_ClearAlert(uint64_t counterAddr, uint32_t isFastCouter);
ATTR_ALWAYS_INLINE void AplTaa_CounterIncrease(TaaCommCounterCtx_t* commCtx, uint32_t value, uint32_t isFastCounter);
void                  AplTaa_CounterDecrease(TaaCommCounterCtx_t* commCtx, uint32_t value, uint32_t isFastCounter);
void                  AplTaa_CounterLoadValue(TaaCommCounterCtx_t* commCtx, uint32_t value, uint32_t isFastCounter);
TaaTreatCounterCtx_t* AplTaa_CreateTreatCounter(void);
void                  AplTaa_SetTreatCounter(TaaTreatCounterCtx_t* treatCtx, uint32_t lowerBound, uint32_t upperBound, uint32_t value, uint32_t direction, uint32_t deltaRate);
void                  AplTaa_CheckAlertFifo(void);

void CheckCommnucationTreatmentAlertFifo(void);
//-----------------------------------------------------------------------------
//  Inline function reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Inline function declaration
//-----------------------------------------------------------------------------
