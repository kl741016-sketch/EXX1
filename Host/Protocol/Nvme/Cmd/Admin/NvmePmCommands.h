//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

#pragma once

//=============================================================================
//
//! @file
//! @brief NVMe Power Management codes
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "NvmeIdentify.h"
#include "NvmeFeatures.h"
#include "KernelUser.h"
#include "DeviceTypes.h"

#define PM_IDLE_STATE_POWER_DOWN (0)
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
/// @brief definition for Power State
typedef enum
{
    cPsHighActive = 0,  ///< PS[0]
    cPsMediumActive,    ///< PS[1]
    cPsLowActive,       ///< PS[2]
    cPsSleep,           ///< PS[3]
    cPsDeepSleep,       ///< PS[4] : end of the supported power state
    cPsPowerOff,
    cPsMaxEntry = 32
} PowerStateLevel_t;

/// @brief definition for Workload Hints
typedef enum
{
    cNoWorkload = 0,    ///< The workload is unkonow or not provided.
    cWorkload_1,        ///< Extended Idle Period with a Burst of Random Writes.
    cWorkload_2,        ///< Heavy Sequential Writes.
    cWorkloadEnd = 7    ///< cWorkload_3~7 are reserved in Spec.
} WorkloadHints_t;

/// @brief power state type
typedef enum
{
    cOperationalState = 0,
    cNonOperationalState = 1
} cPowerStateType;

/// @brief max power scale
typedef enum
{
    cMaxScale10mWatt = 0,       ///< 10 milli watt scale
    cMaxScale100uWatt = 1       ///< 100 micro watt scale
} MaxPowerScale_t;

/// @brief idle power scale
typedef enum
{
    cNotReported       = 0,
    cIdleScale100uWatt = 1,      ///< 100 micro watt scale
    cIdleScale10mWatt  = 2       ///< 10 milli watt scale
} IdlePowerScale_t;

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define NvmePm_GetMaxPowerStateDesc()                   (gNvmePmStateMgr.NPSS)
#define NvmePm_GetAutonomousPmAttribute()               (gNvmePmStateMgr.APSTA)
#define NvmePm_IsEnabledAutoPsTransition()              (gNvmePmStateMgr.isEnabledAutoPsTransition)
#define NvmePm_GetAutonomousPsTransitionTableAddr()     (gNvmePmStateMgr.pApstd)
//#define NvmePm_GetPowerState()                        (gNvmePmStateMgr.currentPsIdx)
//#define NvmePm_SetPowerState(X)                       (gNvmePmStateMgr.currentPsIdx = (X))
//#define NvmePm_GetRequestedPowerState()               (gNvmePmStateMgr.requestedPsInfo.b.PS)

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief PowerManagement Feature - Command Dword 11
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t PS:5;                      ///< Power State (PS)
        uint32_t WH:3;                      ///< Workload Hint (WH)
        uint32_t reaserved:24;
    } b;
} PmFeatureDword11_t;

/// @brief Autonomous Power State Transition - Command Dword 11
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t APSTE:1;                   ///< Autonomous Power State Transition Enable (APSTE)
        uint32_t reserved:31;
    } b;
} AutonomousPsTransitCmd_t;

/// @brief Autonomous Power State transition - Data Structure entry
typedef struct
{
    uint32_t reserved0:3;
    uint32_t ITPS:5;                        ///< Idle Transition Power State (ITPS)
    uint32_t ITPT:24;                       ///< Idle Time Prior to Transition (ITPT)
    uint32_t reserved1;
} AutonomousPsTransitData_t;
COMPILE_ASSERT(sizeof(AutonomousPsTransitData_t) == 8, "SetFeaturesDataStructureAutonomousPowerStateTransition size shall be 8");

/// @brief NVMe Power Management structure
typedef struct
{
    ///< Identify
    uint8_t NPSS;                           ///< Number of Power State Support (bytes[263] of Identify controller data)
    uint8_t APSTA;                          ///< Autonomous Power State Transition Attributes (bytes[265] of Identify controller data)
    uint16_t reserved;

    ///< Power State Management
    uint32_t lastOperationalPs;             ///< last operatational power state which were designated by Host
    uint32_t currentPs;                     ///< crrent power state
    PmFeatureDword11_t requestedPsInfo;     ///< requested Power State by Host (Ps index + workload hint)
    const PowerStateDescriptor_t* pPsd;     ///< pointer of the PSD table

    ///< Autonomous Power State Transition
    bool isEnabledAutoPsTransition;         ///< Autonomous Power State Transition feature status
    AutonomousPsTransitData_t* pApstd;      ///< pointer of the AutonomousPsTransitData struct
} PowerStateMangement_t;

typedef uint32_t NvmePowerState_t;          ///< NVMe power state

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern PowerStateMangement_t gNvmePmStateMgr;       ///< NVMe Power state transition manager
extern PowerStateDescriptor_t PSD[cPsPowerOff];

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
/**
 *  One time initialization for Nvme Power Management module.
 *
 *  @param[in]  initMode    The initialization mode
 *  @return     Error code
 */
void NvmePm_OneTimeInit(InitBootMode_t initMode);

/**
 *  Inquires the power state descriptor information.
 *
 *  @param[in]  pIdentifyPm  The power management part of the Identify buffer
 *  @return     Error code
 */
void NvmePm_InquirePowerStateDescriptorInfo(PowerStateDescriptor_t* pIdentifyPm);

/**
 *  Set Feature Command Handler.
 *
 *  @param[in]  fId           The feature ID (PM / Autonomous PM )
 *  @param[in]  dw11          The power management command Dword 11
 *  @param[in]  ppDataBuffer  The data buffer pointer
 *  @param[in]  pTransferSize The transfer size
 *  @return     Error code
 */
Error_t NvmePm_SetFeatureHandler(uint32_t fId, uint32_t dw11, void** ppDataBuffer, uint32_t* pTransferSize);

/**
 *  Get Feature Command Handler.
 *
 *  @param[in]  fId           The feature ID (PM / Autonomous PM )
 *  @param[in]  pDataBuf      The data buffer pointer
 *  @param[in]  pTransferSize The transfer size
 *  @return     Error code
 */
Error_t NvmePm_GetFeatureHandler(uint32_t fId, void* pDataBuf, uint32_t* pTransferSize);

#if (PM_IDLE_STATE_POWER_DOWN == FEATURE_SUPPORTED)
    /**
     *  Power State Transition Handler.
     *
     *  @param[in]  idleTime      The idle time value
     *  @return     Error code
     */
    void NvmePm_PowerStateTransitionHandler(uint32_t idleTime);

    /**
     *  Gets the idle time For power state transition.
     *
     *  @return     The idle time value
     */
    uint32_t NvmePm_GetIdleTimeForPowerStateTransition(void);
#endif

/**
 *  Defers Power State Transition.
 *
 *  @return     Error code
 */
Error_t NvmePm_DeferredPowerStateTransition(void);

/**
 *  Checks the device idle time.
 *
 *  @return     The device idle time(uSec) prior to power saving mode
 */
uint32_t NvmePm_CheckDeviceIdleTime(void);
