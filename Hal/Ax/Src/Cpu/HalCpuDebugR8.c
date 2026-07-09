// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
//=============================================================================
//!
//! @file   HalDebugR8.c
//! @brief  The Debug module of R8.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "MemorySection.h"
#include "HalCpuDebugR8.h"
#include "MrvlGen.h"
//-----------------------------------------------------------------------------
//  Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------
#define LOAD_DTRRX_TO_R1      (0xEE101E15)
#define LOAD_R1_TO_PC         (0xE1A0F001)
#define UNLOCK                (0xC5ACCE55)
#define RRQ                   (2)
#define HRQ                   (1)

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------

/// @brief 0x88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HALTED                      :1;      ///<BIT [0] HALTED
        uint32_t RESTARTED                   :1;      ///<BIT [1] RESTARTED
        uint32_t RSVD_2                      :11;     ///<BIT [12:2] Reserved
        uint32_t ITRen                       :1;      ///<BIT [13] ITRen
        uint32_t HDBGen                      :1;      ///<BIT [14] HDBGen
        uint32_t MDBGen                      :1;      ///<BIT [15] MDBGen
        uint32_t RSVD_16                     :4;      ///<BIT [19:16] Reserved
        uint32_t ExtDCCmode                  :2;      ///<BIT [21:20] ExtDCCmode
        uint32_t RSVD_22                     :2;      ///<BIT [23:22] Reserved
        uint32_t InstrCompl                  :1;      ///<BIT [24] InstrCompl
        uint32_t PipeAdv                     :1;      ///<BIT [25] PipeAdv.
        uint32_t RSVD_26                     :3;      ///<BIT [28:26] Reserved
        uint32_t TXFULL                      :1;      ///<BIT [29] TXFULL.
        uint32_t RXFULL                      :1;      ///<BIT [30] RXFULL.
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved.
    } b;
} DebugStatusAndCtrl_t;

/// @brief R8 debug register
typedef struct DebugR8_t
{
    uint8_t rsvd0[128];                                               // 0x0 : rsvd_0
    uint32_t debugDataXferReceived;                                   // 0x80: DBGDTRRX
    uint32_t debugInstructionXfer;                                    // 0x84: DBGITR
    DebugStatusAndCtrl_t debugStatusAndCtrl;                          // 0x88: DBGDSCR
    uint8_t rsvd8C[4];                                                // 0x8C: rsvd_8c
    uint32_t debugRunCtrl;                                            // 0x90: DBGDRCR
    uint8_t rsvd94[3868];                                             // 0x94: rsvd_94
    uint32_t debugLockAccess;                                         // 0xFB0: DBGLAR
    uint32_t debugLockStatus;                                         // 0xFB4: DBGLSR
} DebugR8_t;

COMPILE_ASSERT(offsetof(DebugR8_t,debugDataXferReceived)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(DebugR8_t,debugInstructionXfer)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(DebugR8_t,debugStatusAndCtrl)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(DebugR8_t,debugRunCtrl)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(DebugR8_t,debugLockAccess)==0xFB0,"check register structure offset");
COMPILE_ASSERT(offsetof(DebugR8_t,debugLockStatus)==0xFB4,"check register structure offset");

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static volatile DebugR8_t* GetContextAddress(ClusterId_t clusterId, CoreId_t coreId);

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------
volatile DebugR8_t rDebugR8 ATTR_AT(0x18030000);

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------

Error_t HalCpuDebug_LockDebugRegisters(ClusterId_t clusterId, CoreId_t coreId)
{
    if (clusterId >= cCluster2)
    {
        return cEcInvalidParameter;
    }

    volatile DebugR8_t* pRegPtr = GetContextAddress(clusterId, coreId);
    pRegPtr->debugLockAccess = 0x00;

    return cEcNoError;
}

Error_t HalCpuDebug_UnlockDebugRegisters(ClusterId_t clusterId, CoreId_t coreId)
{
    bool bTimeout;

    if (clusterId >= cCluster2)
    {
        return cEcInvalidParameter;
    }

    volatile DebugR8_t* pRegPtr = GetContextAddress(clusterId, coreId);
    pRegPtr->debugLockAccess = UNLOCK;

    Mrvl_WaitUntil(((pRegPtr->debugLockStatus & 0x2) == 0), 100000, &bTimeout);
    if (bTimeout)
    {
        return cEcTimeOut;
    }

    return cEcNoError;
}

Error_t HalCpuDebug_EnableDebugMode(ClusterId_t clusterId, CoreId_t coreId, uint32_t mode, uint32_t ITRen, uint32_t HDBGen)
{
    if (clusterId >= cCluster2)
    {
        return cEcInvalidParameter;
    }

    volatile DebugR8_t* pRegPtr = GetContextAddress(clusterId, coreId);
    pRegPtr->debugStatusAndCtrl.all = ((mode << 20) | (ITRen << 13) | (HDBGen << 14));

    return cEcNoError;
}

Error_t HalCpuDebug_RequestDebugMode(ClusterId_t clusterId, CoreId_t coreId)
{
    bool bTimeout;

    if (clusterId >= cCluster2)
    {
        return cEcInvalidParameter;
    }

    volatile DebugR8_t* pRegPtr = GetContextAddress(clusterId, coreId);
    pRegPtr->debugRunCtrl = HRQ;

    Mrvl_WaitUntil((pRegPtr->debugStatusAndCtrl.all == 0x03084003), 100000, &bTimeout);
    if (bTimeout)
    {
        return cEcTimeOut;
    }

    return cEcNoError;
}

Error_t HalCpuDebug_SetPC(ClusterId_t clusterId, CoreId_t coreId, uint32_t restartAddr)
{
    if (clusterId >= cCluster2)
    {
        return cEcInvalidParameter;
    }

    volatile DebugR8_t* pRegPtr = GetContextAddress(clusterId, coreId);
    pRegPtr->debugDataXferReceived = restartAddr;
    pRegPtr->debugInstructionXfer = LOAD_DTRRX_TO_R1;
    pRegPtr->debugInstructionXfer = LOAD_R1_TO_PC;

    return cEcNoError;
}

Error_t HalCpuDebug_RequestRestart(ClusterId_t clusterId, CoreId_t coreId)
{
    bool bTimeout;

    if (clusterId >= cCluster2)
    {
        return cEcInvalidParameter;
    }

    volatile DebugR8_t* pRegPtr = GetContextAddress(clusterId, coreId);
    pRegPtr->debugStatusAndCtrl.all = BIT(14);
    pRegPtr->debugRunCtrl = RRQ;

    Mrvl_WaitUntil(((pRegPtr->debugStatusAndCtrl.all & 0x00000002) != 0), 100000, &bTimeout);
    if (bTimeout)
    {
        return cEcTimeOut;
    }

    return cEcNoError;
}

Error_t HalCpuDebug_SetDataXferValue(ClusterId_t clusterId, CoreId_t coreId, uint32_t value)
{
    if (clusterId >= cCluster2)
    {
        return cEcInvalidParameter;
    }

    volatile DebugR8_t* pRegPtr = GetContextAddress(clusterId, coreId);
    pRegPtr->debugDataXferReceived = value;

    return cEcNoError;
}

Error_t HalCpuDebug_SetInstruction(ClusterId_t clusterId, CoreId_t coreId, uint32_t value)
{
    if (clusterId >= cCluster2)
    {
        return cEcInvalidParameter;
    }

    volatile DebugR8_t* pRegPtr = GetContextAddress(clusterId, coreId);
    pRegPtr->debugInstructionXfer = value;

    return cEcNoError;
}

Error_t HalCpuDebug_ConfigRunCtrl(ClusterId_t clusterId, CoreId_t coreId, uint32_t value)
{
    if (clusterId >= cCluster2)
    {
        return cEcInvalidParameter;
    }

    volatile DebugR8_t* pRegPtr = GetContextAddress(clusterId, coreId);
    pRegPtr->debugRunCtrl = value;

    return cEcNoError;
}

Error_t HalCpuDebug_ConfigDebugModeCtrl(ClusterId_t clusterId, CoreId_t coreId, uint32_t value)
{
    if (clusterId >= cCluster2)
    {
        return cEcInvalidParameter;
    }

    volatile DebugR8_t* pRegPtr = GetContextAddress(clusterId, coreId);
    pRegPtr->debugStatusAndCtrl.all = value;

    return cEcNoError;
}

uint32_t HalCpuDebug_GetDebugModeStatus(ClusterId_t clusterId, CoreId_t coreId)
{
    if (clusterId >= cCluster2)
    {
        return INVALID_CPU_DEBUG_POINTER;
    }

    volatile DebugR8_t* pRegPtr = GetContextAddress(clusterId, coreId);

    return pRegPtr->debugStatusAndCtrl.all;
}

//-----------------------------------------------------------------------------
//  Private Function Definitions
//-----------------------------------------------------------------------------

/**
 *  @brief Get R8 debug register's base address per coreId & cluster Id.
 *
 *  @param[in]  clusterId      The cluster Id.
 *  @param[in]  coreId         The core Id.
 *  @return     uint32_t*      Register base address.
 */
ATTR_ALWAYS_INLINE static volatile DebugR8_t* GetContextAddress(ClusterId_t clusterId, CoreId_t coreId)
{
    volatile DebugR8_t* pContext = NULL;
    uint32_t baseAddr = (uint32_t)&rDebugR8;

    if (clusterId < cCluster2)
    {
        pContext = (volatile DebugR8_t*)(baseAddr + coreId * 0x2000 + clusterId * 0x20000);
    }

    return pContext;
}
