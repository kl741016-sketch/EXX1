//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
//#include "ModuleSectionNormal.h"
#include "MemIo.h"
//#include "HldNvme.h"
//#include "NvmeIdentify.h"
//#include "NvmeFeatures.h"
#include "NvmePmCommands.h"
#include "NvmeStatusCodes.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#if (PM_IDLE_STATE_POWER_DOWN == FEATURE_SUPPORTED)
#define GetCurrentPsIdleTime(x)     (APSTD[x].ITPT)
#define GetNextPsIndex(x)           (APSTD[x].ITPS)
#endif
#define IsOperationalPs(x)          (PSD[x].NOPS == 0)
#define GetPsIndex()                (gNvmePmStateMgr.currentPs)

#define MK_PS_DESCRIPTOR(MP, MPS, NOPS, ENLAT, EXLAT, RRT, RRL, RWT, RWL, IDLP, IPS, ACTP, APW, APS) \
        { MP, 0, MPS, NOPS, 0, ENLAT, EXLAT, RRT, 0, RRL, 0, RWT, 0, RWL, 0, IDLP, 0, IPS, 0, ACTP, APW, 0, APS, 0, 0}
#define MK_AUTO_PS_TRANSIT_DATA(ITPS, ITPT)     { 0, ITPS, ITPT, 0}

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static Error_t RequestPowerStateTransition(NvmePowerState_t targetPowerState);
//static DevicePowerMode_t ConvertNvmePowerStateToDevice(uint32_t targetPowerState);

#if (PM_IDLE_STATE_POWER_DOWN == FEATURE_SUPPORTED)
// TODO  extern void HldNvme_CountControllerBusyTime(void);
extern uint32_t TestPmCmd_GetChangedDevicePowerMode(void);
#endif

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
/// @brief Identify - Power State Descriptor Data Sturcture
//static
PowerStateDescriptor_t PSD[cPsPowerOff] =
{
    // This is sample value to test, need to fill actual value based on measurement
    //               MP    MPS NOPS  ENLAT  EXLAT  RRT RRL RWT RWL IDLP  IPS ACTP  APW APS
    //MK_PS_DESCRIPTOR(2500, 0,  0,    0,     0,     0,  0,  0,  0,  500,  2,  2500, 2,  2),  // PSD[0] - cPsHighActive,
    MK_PS_DESCRIPTOR(2500, 0,  0,    0,     0,     0,  0,  0,  0,  550,  2,  0,    0,  0),  // PSD[0] - cPsHighActive,
    MK_PS_DESCRIPTOR(2000, 0,  0,    0,     0,     1,  1,  1,  1,  550,  2,  0,    0,  0),  // PSD[1] - cPsMediumActive,
    MK_PS_DESCRIPTOR(1600, 0,  0,    0,     0,     2,  2,  2,  2,  550,  2,  0,    0,  0),  // PSD[2] - cPsLowActive,
    MK_PS_DESCRIPTOR(1200, 0,  0,    0,     0,     3,  3,  3,  3,  550,  2,  0,    0,  0),  // PSD[3] - cPsSleep,
    MK_PS_DESCRIPTOR(1000, 0,  0,    0,     0,     4,  4,  4,  4,  550,  2,  0,    0,  0),  // PSD[4] - cPsDeepSleep,
};

/// @brief Autonomous Power State Transition - Data Structure entry
static AutonomousPsTransitData_t APSTD[cPsPowerOff] =
{   //                       ITPS     ITPT(mS)
    MK_AUTO_PS_TRANSIT_DATA(    4,       5),     // PSD[0] - cPsHighActive
    MK_AUTO_PS_TRANSIT_DATA(    3,       5),     // PSD[1] - cPsMediumActive,
    MK_AUTO_PS_TRANSIT_DATA(    3,       5),     // PSD[2] - cPsLowActive,
    MK_AUTO_PS_TRANSIT_DATA(    4,      50),     // PSD[3] - cPsSleep,
    MK_AUTO_PS_TRANSIT_DATA(    0,     100),     // PSD[4] - cPsDeepSleep,
};

PowerStateMangement_t gNvmePmStateMgr;
/*
static const DevicePowerMode_t gNvmePsMappingTbl[cPsPowerOff] =
{
    cDevicePmHighActive,        ///< Max performance state (full power up)
    cDevicePmMediumActive,      ///< Mid performance active state (performance throttle mode 0)
    cDevicePmLowActive,         ///< Min performance active state (performance throttle mode 1)
    cDevicePmSleep2,            ///< Low Power comsumtion mode 0~2 (will be mapped by one of the power consumtion modes)
    cDevicePmDeepSleep,         ///< Lowest power consumption (turned most of HW blocks off)
};
*/
//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
#if 0
void NvmePm_OneTimeInit(InitBootMode_t initMode)
{
    PowerStateMangement_t* pPsManager = &gNvmePmStateMgr;

    // Number of Power State Support (bytes[263] of Identify controller data)
    pPsManager->NPSS = (PM_IDLE_STATE_POWER_DOWN == FEATURE_SUPPORTED) ? (uint8_t)cPsPowerOff - 1 : 0; // 0's based

    // Autonomous Power State Transition Attributes (bytes[265] of Identify controller data)
#if (HOST_NVME_FEATURE_IOL != FEATURE_SUPPORTED)
    pPsManager->APSTA = (PM_IDLE_STATE_POWER_DOWN == FEATURE_SUPPORTED) ? ENABLE : DISABLE;     // 1 = Support / 0 = Not support
#else
    pPsManager->APSTA = DISABLE;     // 1 = Support / 0 = Not support
#endif

    // Init Power Management info
    pPsManager->lastOperationalPs =  (uint32_t)cPsHighActive;
    pPsManager->currentPs =  (uint32_t)cPsHighActive;
    pPsManager->requestedPsInfo.b.PS =  (uint32_t)cPsHighActive;
    pPsManager->requestedPsInfo.b.WH =  (uint32_t)cNoWorkload;
    pPsManager->pPsd = PSD;

    // Init Autonomous Power State Transiton info
    pPsManager->isEnabledAutoPsTransition = (pPsManager->APSTA==ENABLE) ? ENABLE : DISABLE;
    pPsManager->pApstd = APSTD;
}

uint32_t NvmePm_CheckDeviceIdleTime(void)
{
    return (uint32_t)((gNvmePmStateMgr.isEnabledAutoPsTransition) ? (APSTD[GetPsIndex()].ITPT*1000) : 100000);
}

void NvmePm_InquirePowerStateDescriptorInfo(PowerStateDescriptor_t* pIdentifyPm)
{
    uint32_t descIndex;
    PowerStateDescriptor_t* pPmStateDesc  = (PowerStateDescriptor_t*)gNvmePmStateMgr.pPsd;

    for (descIndex = 0; descIndex < (uint32_t)cPsPowerOff; descIndex++)
    {
        MEM_COPY(pIdentifyPm++, pPmStateDesc++, sizeof(PowerStateDescriptor_t));
    }
}

Error_t NvmePm_SetFeatureHandler(uint32_t fId, uint32_t dw11, void** ppDataBuffer, uint32_t* pTransferSize)
{
    PowerStateMangement_t* pPsManager = &gNvmePmStateMgr;
    NvmePowerState_t targetPowerState;
    Error_t error;

    error = cEcNoError;

    switch (fId)
    {
        case cPowerManagement:
            // return with error code if host tries to change Power State into invalied index
            if ((dw11 & 0x1f) > pPsManager->NPSS)
            {
                error = cEcInvalidParameter;
                break;
            }
            // set designated target power state
            pPsManager->requestedPsInfo.all = dw11;
            targetPowerState = pPsManager->requestedPsInfo.b.PS;

            if (targetPowerState==(NvmePowerState_t)cPsDeepSleep) break;   // it will be handled by DeferredPsTransiton routine

            if (RequestPowerStateTransition(targetPowerState) == cEcNoError)
            {
                pPsManager->currentPs = targetPowerState;
                if (IsOperationalPs(targetPowerState))
                {
                    pPsManager->lastOperationalPs = targetPowerState;
                }
            }
            else
            {   //@@ Once complete all of the PM code implementiaon, below should be enabled.
                //return MK_NVME_ERROR_CODE(cInternalDeviceError, cGenericCommandStatus, cNoMoreStatusInformation, cDoNotRetry);
            }
            break;
        case cAutonomousPowerStateTransition:
            if (pPsManager->APSTA == DISABLE)
            {
                error = cEcInvalidParameter;
                break;
            }
            pPsManager->isEnabledAutoPsTransition = (dw11&1) ? ENABLE : DISABLE;

            if (pPsManager->isEnabledAutoPsTransition == ENABLE)    //only enable need to transfer data
            {
                // prepare to receive the data (xferBuf and Size)
                *pTransferSize = sizeof(AutonomousPsTransitData_t)*32;
                *ppDataBuffer = NvmePm_GetAutonomousPsTransitionTableAddr();
            }
            break;
        default:
            error = cEcInvalidParameter;
            break;
    }

    if (error != cEcNoError)
    {
        error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    return error;
}

Error_t NvmePm_GetFeatureHandler(uint32_t fId, void* pDataBuf, uint32_t* pTransferSize)
{
    Error_t error;

    error = cEcNoError;

    switch (fId)
    {
        case cPowerManagement:
            break;
        case cAutonomousPowerStateTransition:
            // Autonomous Power State Transition data structure, whose entry structure is defined in Figure 124
            // is returned in the data buffer for that command.
            *pTransferSize = sizeof(AutonomousPsTransitData_t)*32;
            //pDataBuf = NvmePm_GetAutonomousPsTransitionTableAddr();
            MEM_COPY(pDataBuf, NvmePm_GetAutonomousPsTransitionTableAddr(), *pTransferSize);
            break;
        default:
            error = cEcInvalidParameter;
            break;
    }

    if (error != cEcNoError)
    {
        error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    return error;
}

#if (PM_IDLE_STATE_POWER_DOWN == FEATURE_SUPPORTED)
Error_t NvmePm_DeferredPowerStateTransition(void)
{
    uint32_t targetState;
    PowerStateMangement_t* pPmState = &gNvmePmStateMgr;

    targetState = pPmState->requestedPsInfo.b.PS;
    if (pPmState->currentPs != targetState)
    {
        if (RequestPowerStateTransition(targetState) == cEcNoError)
        {
            pPmState->currentPs = targetState;
            //Debug_Log(cLogNvme, cLogInfo, ("idleTime=%6D (%3D)mS : %1X --> %1X\n", idleTime, powerStateIdleTime, pPmState->currentPs, targetPowerState));
            return cEcNoError;
        }
    }

    return cEcError;
}

void NvmePm_PowerStateTransitionHandler(uint32_t idleTime)
{
    PowerStateMangement_t* pPmState = &gNvmePmStateMgr;
    uint32_t targetPowerState;
    uint32_t powerStateIdleTime;

    // if Autonomous Ps transition is disabled, return here
    //if (!HostAplPm_IsDeviceAutonomousPmEnabled())    return;
    //if (!pPmState->isEnabledAutoPsTransition)        return;

    targetPowerState = pPmState->currentPs;
    powerStateIdleTime = 0;

    do
    {
        // Exit the loop if Autonomous Ps transition was disabled.
//        if (!HostAplPm_IsDeviceAutonomousPmEnabled())
//        {
//            break;
//        }

        // check that there is more power state to step down
        while (GetNextPsIndex(targetPowerState) != 0)
        {
            if (idleTime < powerStateIdleTime + GetCurrentPsIdleTime(targetPowerState)) break;

            powerStateIdleTime += GetCurrentPsIdleTime(targetPowerState);
            targetPowerState = GetNextPsIndex(targetPowerState);
        }

        // Exit if target is an operational power state
        if (IsOperationalPs(targetPowerState))
        {
            break;
        }

        // if (targetPowerState!=pPmState->currentPs)
        if ((targetPowerState!=pPmState->currentPs) || (targetPowerState==(uint32_t)cPsSleep))       /// TODO: For now, re-call PowerStateTransition function in case of S2 mode.
        {
            if (RequestPowerStateTransition(targetPowerState) == cEcNoError)
            {
                //Debug_Log(cLogNvme, cLogInfo, ("idleTime=%6D (%3D)mS : %1X --> %1X\n", idleTime, powerStateIdleTime, pPmState->currentPs, targetPowerState));
                //Debug_Log(cLogNvme, cLogInfo, ("%1X->%1X ", pPmState->currentPs, targetPowerState));
                if (targetPowerState!=(uint32_t)cPsDeepSleep)
                {
                    pPmState->currentPs = targetPowerState;
                }
            }

            idleTime = HldNvme_GetHostCmdIdleTime(cNvmeIdleTimeAfterIoCmd);
        }
    } while ((idleTime > 0));

//TODO    HldNvme_CountControllerBusyTime();

    // back to the last operational power state
    if (RequestPowerStateTransition(pPmState->lastOperationalPs) == cEcNoError)
    {
        pPmState->currentPs = pPmState->lastOperationalPs;
    }
}

uint32_t NvmePm_GetIdleTimeForPowerStateTransition(void)
{
    PowerStateMangement_t* pPmState = &gNvmePmStateMgr;

    return GetCurrentPsIdleTime(pPmState->currentPs);
}
#endif
#endif
//-----------------------------------------------------------------------------
//  Private functions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    NvmePm::RequestPowerStateTransition

    @param[in]  target Power State
    @return error code  (Pass:cEcNoError / Fail:cEcError)
**/
//-----------------------------------------------------------------------------
static Error_t RequestPowerStateTransition(NvmePowerState_t targetPowerState)
{
/*    DevicePowerMode_t devicePowerMode;

    devicePowerMode = ConvertNvmePowerStateToDevice(targetPowerState);

    if (devicePowerMode<cDevicePmSleep0)
    {
        return HostAplPm_SetOperationalDevicePowerMode(devicePowerMode);
    }
*/
    return cEcNoError;//HostAplPm_SetNonOperationalDevicePowerMode(devicePowerMode);
}

//-----------------------------------------------------------------------------
/**
    NvmePm::ConvertHostPowerStateToDevice

    @param[in]  NVMe Power State

    @return mapped Device power state
**/
//-----------------------------------------------------------------------------
/*static DevicePowerMode_t ConvertNvmePowerStateToDevice(NvmePowerState_t nvmePowerState)
{
    DevicePowerMode_t devicePowerMode;

    //Device power state convertion
#if (PM_IDLE_STATE_POWER_DOWN == FEATURE_SUPPORTED)
    uint32_t changedDevicePowerMode = TestPmCmd_GetChangedDevicePowerMode();
    devicePowerMode = gNvmePsMappingTbl[nvmePowerState];

    if ((changedDevicePowerMode > (uint32_t)cDevicePmDeepSleep) || (devicePowerMode < cDevicePmSleep0))
    {
        return devicePowerMode;
    }
    else
    {
        return (DevicePowerMode_t)changedDevicePowerMode;
    }
#else
    devicePowerMode = gNvmePsMappingTbl[nvmePowerState];

    return devicePowerMode;
#endif
}
*/
