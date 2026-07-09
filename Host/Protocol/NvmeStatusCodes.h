//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file NvmeStatusCodes.h
*
* NVMEe status codes definitions and conversion functions implementation.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "ErrorCodes.h"
#include "Debug.h"

#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define STATUS_CODE_OFFSET                  (0)
#define STATUS_CODE_TYPE_OFFSET             (8)
#define MORE_OFFSET                         (11)
#define DO_NOT_RETRY_OFFSET                 (12)

#define STATUS_CODE_MASK                    (0xFF)
#define STATUS_CODE_TYPE_MASK               (0x07)
#define MORE_MASK                           (0x01)
#define DO_NOT_RETRY_MASK                   (0x01)
//#define ERROR_CODE_GROUP_MASK               (0xE000)
//#define ERROR_CODE_GROUP_AND_SUBGROUP_MASK  (0xFF00)

/// @brief Common Status Value definitions (4. System Memory Structures)
/// @brief NVMe Status Code Type(SCT, Page 57, Nvme 1.1a)
#define MAY_RETRY                           (false)       ///< NVMe status field (NDR)
#define DO_NOT_RETRY                        (true)

#define NO_MORE_STATUS_INFO                 (false)       ///< NVMe status field (M)
#define MORE_STATUS_INFO                    (true)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef enum
{
    cGenericCommandStatus   = 0,
    cCommandSpecificStatus  = 1,
    cMediaErrors            = 2,
    cVendorSpecific         = 7
} NvmeStatusCodeType_t;

/// @brief NVMe Status Code - Generic command
typedef enum
{
    /// Admin Command Set
    cSuccessfulCompletion                      = 0x00,
    cInvalidCommandOpcode                      = 0x01,
    cInvalidFieldIncommand                     = 0x02,
    cCommandIdConflict                         = 0x03,
    cDataTransferError                         = 0x04,
    cCommandsAbortedDueToPowerLossNotification = 0x05,
    cInternalDeviceError                       = 0x06,
    cCommandAbortRequested                     = 0x07,
    cCommandAbortedDueToSqDeletion             = 0x08,
    cCommandAbortedDueToFailedFusedCommand     = 0x09,
    cCommandAbortedDueToMissingFusedCommand    = 0x0A,
    cInvalidNamespaceOrFormat                  = 0x0B,
    cCommandSequenceError                      = 0x0C,
    cInvalidSglLastSegmentDescriptor           = 0x0D,
    cInvalidNumberOfSglDescriptors             = 0x0E,
    cDataSglLengthInvalid                      = 0x0F,
    cMetadataSglLengthInvalid                  = 0x10,
    cSglDescriptorTypeInvalid                  = 0x11,
    cInvalidUseOfControllerMemoryBuffer        = 0x12,
    cPrpOffsetInvalid                          = 0x13,
    cAtomicWriteUnitExceeded                   = 0x14,
    cOperationDenied                           = 0x15,     ///< NVMe v1.3a (NVMe1.3a spec changes listed below)
    cSglOffsetInvalid                          = 0x16,     ///< NVMe v1.3a
    cReserved                                  = 0x17,     ///< NVMe v1.3a
    cHostIdentifierInconsistentFormat          = 0x18,     ///< NVMe v1.3a
    cKeepAliveTimeoutExpired                   = 0x19,     ///< NVMe v1.3a
    cKeepAliveTimeoutInvalid                   = 0x1A,     ///< NVMe v1.3a
    cCommandAbortedDuetoPreemptAndAbort        = 0x1B,     ///< NVMe v1.3a
    cSanitizeFailed                            = 0x1C,     ///< NVMe v1.3a
    cSanitizeInProgress                        = 0x1D,     ///< NVMe v1.3a
    cSglDataBlockGranualityInvalid             = 0x1E,     ///< NVMe v1.3a
    cCommandNotSupportedForQueueInCMB          = 0x1F,     ///< NVMe v1.3a
    cNamespaceIsWriteProtected                 = 0x20,     ///< NVMe v1.4

    /// NVM Command Set
    cLbaOutOfRange                             = 0x80,
    cCapacityExceeded                          = 0x81,
    cNamespaceNotReady                         = 0x82,
    cReservationConflict                       = 0x83,
    cFormatInProgress                          = 0x84

    /// Vendor Specific Set
} NvmeGenericCommandStatusCode_t;

/// @brief NVMe Status Code - Command specific
typedef enum
{
    /// Admin Command Set
    cCompletionQueueInvalid                         = 0x00,
    cInvalidQueueIdentifier                         = 0x01,
    cInvalidQueueSize                               = 0x02,
    cAbortCommandLimitExceeded                      = 0x03,
    cAsynchronousEventRequestLimitExceeded          = 0x05,
    cInvalidFirmwareSlot                            = 0x06,
    cInvalidFirmwareImage                           = 0x07,
    cInvalidInterruptVector                         = 0x08,
    cInvalidLogPage                                 = 0x09,
    cInvalidFormat                                  = 0x0A,
    cFirmwareApplicationRequiresConventionalReset   = 0x0B,
    cInvalidQueueDeletion                           = 0x0C,
    cFeatureIdentifierNotSaveable                   = 0x0D,
    cFeatureNotChangeable                           = 0x0E,
    cFeatureNotNamespaceSpecific                    = 0x0F,
    cFirmwareApplicationRequiresNvmSubsystemReset   = 0x10,
    cFirmwareActivationRequiresReset                = 0x11,
    cFirmwareActivationRequiresMaximumTimeViolation = 0x12,
    cFirmwareActivationProhibited                   = 0x13,
    cOverlappingRange                               = 0x14,
    cNamespaceInsufficientCapacity                  = 0x15,
    cNamespaceIdentifierUnavailable                 = 0x16,
    cNamespaceAlreadyAttached                       = 0x18,
    cNamespaceIsPrivate                             = 0x19,
    cNamespaceNotAttached                           = 0x1A,
    cThinProvisioningNotSupported                   = 0x1B,
    cControllerListInvalid                          = 0x1C,
    cDeviceSelftestInProgress                       = 0x1D,     ///< NVMe v1.3a (NVMe1.3a spec changes listed below)
    cBootPartitionWriteProhibited                   = 0x1E,     ///< NVMe v1.3a
    cInvalidControllerIdentifier                    = 0x1F,     ///< NVMe v1.3a
    cInvalidSecondaryControllerState                = 0x20,     ///< NVMe v1.3a
    cInvalidNumberOfcontrollerResources             = 0x21,     ///< NVMe v1.3a
    cInvalidResourceIdentifier                      = 0x22,     ///< NVMe v1.3a

    cStreamResourceAllocationFailed                 = 0x7F,

    /// NVM Comand Set
    cConflictingAttributes                          = 0x80,
    cInvalidProtectionInformation                   = 0x81,
    cAttemptedWriteToReadOnlyRange                  = 0x82

    /// Vendor Specific Set
} NvmeCommandSpecificStatusCode_t;

/// @brief NVMe Status Code - Media error
typedef enum
{
    /// Admin Command Set

    /// NVM Comand Sets
    cWriteFault                         = 0x80,
    cUnrecoveredReadError               = 0x81,
    cEndToEndGuardCheckError            = 0x82,
    cEndToEndApplicationTagCheckError   = 0x83,
    cEndToEndReferenceTagCheckError     = 0x84,
    cCompareFailure                     = 0x85,
    cAccessDenied                       = 0x86,
    cDeallocatedOrUnwrittenLogicalBlock = 0x87,
    cVendorSpecificC0                   = 0xC0,//Error Injection
    cVendorSpecificC1                   = 0xC1,
    cVendorSpecificC2                   = 0xC2
    /// Vendor Specific Set
} NvmeMediaErrorStatusCode_t;

/// @brief Admin Status Value definitions (5. Admin Command Set)
/// @brief Asynchronous Event Request CompletionQ Dword 0 - Asynchronous Event Type
typedef enum
{
    cErrorStatus = 0,
    cSmartHealthStatus = 1,
    cNotice = 2,
    cIoCommandSetSpecificStatus = 6,
    cVendorSpecificStatus = 7,

} AsyncEventCompletionQEventType_t;

/// @brief Asynchronous Event Information Error Status
typedef enum
{
    cWriteToInvalidDoorbellRegister = 0,
    cInvalidDoorbellWriteValue = 1,
    cDiagnosticFailure = 2,
    cPersistentInternalDeviceError = 3,
    cTransientInternalDeviceError = 4,
    cFirmwareImageLoadError = 5,

} AsyncEventInformationErrorStatus_t;

/// @brief Asynchronous Event Information SMART / Health Status
typedef enum
{
    cDeviceReliability = 0,
    cTemperatureAboveThreshold = 1,
    cSpareBelowThreshold = 2,
} AsyncEventInfoSMARTHealthStatus_t;

/// @brief Asynchronous Event Information Notice Status
typedef enum
{
    cNamespaceAttributeChanged = 0,
    cFirmwareActivationStarting = 1,
    cTelemetryLogChanged        = 2,
    cLBAStatusInformationAlert  = 5,

} AsyncEventInfoNoticeStatus_t;

/// @brief Asynchronous Event Information NVM Command Set Specific Status
typedef enum
{
    cReservationLogPageAvailable        = 0,
    cSanitizeOperationCpl               = 1,
    cSanitizeOperationCplWithDeallocate = 2,

} AsyncEventInfoNVMCommandSetSpecificStatus_t;

/// @brief Asynchronous Event Information Vendor Specific Status
typedef enum
{
    cFirmwareAssert = 1,    //Device panic

} AsyncEventInfoVendorSpecificStatus_t;

/// @brief NVMe Error Status Byte Location define
#define ERR_DW0_OFFSET      (0 * 4)
#define ERR_DW1_OFFSET      (1 * 4)
#define ERR_DW2_OFFSET      (2 * 4)
#define ERR_DW3_OFFSET      (3 * 4)
#define ERR_DW4_OFFSET      (4 * 4)
#define ERR_DW5_OFFSET      (5 * 4)
#define ERR_DW6_OFFSET      (6 * 4)
#define ERR_DW7_OFFSET      (7 * 4)
#define ERR_DW8_OFFSET      (8 * 4)
#define ERR_DW9_OFFSET      (9 * 4)
#define ERR_DW10_OFFSET     (10 * 4)
#define ERR_DW11_OFFSET     (11 * 4)
#define ERR_DW12_OFFSET     (12 * 4)

typedef enum
{
    cCriticalWarnSpare          = (B_0),
    cCriticalWarnTemperature    = (B_1),
    cCriticalWarnReliability    = (B_2),
    cCriticalWarnReadOnly       = (B_3),
    cCriticalWarnPlpFail        = (B_4),
} SMARTHealthCriticalWarnings_t;

/// @brief NVM Status Value definitions (6. NVM Command Set)

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @Brief Returns true if error code is one of Media error codes

    @param[in]    errorCode             Error code

    @return                             true if error code is one of Media error, false otherwise
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static bool Nvme_IsMediaErrorCode(Error_t errorCode)
{
    return (((uint32_t)errorCode & ERROR_CODE_GROUP_MASK) == COMPOSE_MEDIA_ERROR_CODE(0, 0)) ? true : false;
}

//-----------------------------------------------------------------------------
/**
    @Brief Returns true if error code is one of Media read error codes

    @param[in]    errorCode             Error code

    @return                             true if error code is one of Media read error, false otherwise
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static bool Nvme_IsMediaReadErrorCode(Error_t errorCode)
{
    return (((uint32_t)errorCode & ERROR_CODE_GROUP_AND_SUBGROUP_MASK) == (cEcMediaReadUnrecoverableError & ERROR_CODE_GROUP_AND_SUBGROUP_MASK)) ? true : false;
}

//-----------------------------------------------------------------------------
/**
    @Brief Returns true if error code is one of AER error codes

    @param[in]    errorCode             Error code

    @return                             true if error code is one of AER codes, false otherwise
 */
ATTR_ALWAYS_INLINE static bool Nvme_IsAerErrorCode(Error_t errorCode)
{
    return (((uint32_t)errorCode & ERROR_CODE_GROUP_AND_SUBGROUP_MASK) == (cEcAerInvalidDoorbellWriteValue & ERROR_CODE_GROUP_AND_SUBGROUP_MASK)) ? true : false;
}

//-----------------------------------------------------------------------------
/**
    @Brief Returns true if error code is one of status codes

    @param[in]    errorCode             Error code

    @return                             true if error code is one of status codes, false otherwise
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static bool Nvme_IsStatusErrorCode(Error_t errorCode)
{
    return (((uint32_t)errorCode & ERROR_CODE_GROUP_MASK) == cEcNvmeStatusCodeBase) ? true : false;
}

//-----------------------------------------------------------------------------
/**
    @Brief Generates global error code from NVMe generic status info

    @param[in]    code                  NVMe command generic status code
    @param[in]    moreInfo              If true than more status information for an NVMe command is available as a part of the
                                        Error Information log that may be retrieved with the Get Log Page command
    @param[in]    doNotRetry            If true then indicates that if the same command is re-submitted it is expected to fail

    @return                             Global error code
**/
//-----------------------------------------------------------------------------
#if _CLUSTER_ == 2
#define ERROR_CODE_DEBUG_ENABLE     (FALSE)
#else
#define ERROR_CODE_DEBUG_ENABLE     (FALSE)
#endif

#if ERROR_CODE_DEBUG_ENABLE == TRUE
#define Nvme_MakeGenericCommandErrorCode(CODE, MOREINFO, DONOTRETRY) __Nvme_MakeGenericCommandErrorCode(CODE, MOREINFO, DONOTRETRY, __FUNCTION__, __LINE__)
#endif

#if ERROR_CODE_DEBUG_ENABLE == TRUE
static Error_t __Nvme_MakeGenericCommandErrorCode(NvmeGenericCommandStatusCode_t code, bool moreInfo, bool doNotRetry, CSTR func, uint32_t line)
#else
static Error_t Nvme_MakeGenericCommandErrorCode(NvmeGenericCommandStatusCode_t code, bool moreInfo, bool doNotRetry)
#endif
{
    Debug_Log(cLogHostEoc, cLogDebug, ("Nvme_MakeGenericCommandErrorCode <ERROR CODE:%X  moreInfo:%X  DNR:%X>\n", code, moreInfo, doNotRetry));
    #if ERROR_CODE_DEBUG_ENABLE == TRUE
    if (code == cInvalidFieldIncommand)
    {
        Debug_Log(cLogHostEoc, cLogAllLevels, ("[%s] Line:%d <ERROR CODE:%X  moreInfo:%X  DNR:%X>\n", func, line, code, moreInfo, doNotRetry));
    }
    #endif
    return (Error_t)((uint32_t)cEcNvmeStatusCodeBase |
                        (code << STATUS_CODE_OFFSET) |
                        (cGenericCommandStatus << STATUS_CODE_TYPE_OFFSET) |
                        (!!(moreInfo) << MORE_OFFSET) |
                        (!!(doNotRetry) << DO_NOT_RETRY_OFFSET));
}

//-----------------------------------------------------------------------------
/**
    @Brief Generates global error code from NVMe generic status info

    @param[in]    code                  NVMe command specific status code
    @param[in]    moreInfo              If true than more status information for an NVMe command is available as a part of the
                                        Error Information log that may be retrieved with the Get Log Page command
    @param[in]    doNotRetry            If true then indicates that if the same command is re-submitted it is expected to fail

    @return                             Global error code
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static Error_t Nvme_MakeCommandSpecificErrorCode(NvmeCommandSpecificStatusCode_t code, bool moreInfo, bool doNotRetry)
{
    Debug_Log(cLogHostEoc, cLogDebug, ("Nvme_MakeCommandSpecificErrorCode <ERROR CODE:%X  moreInfo:%X  DNR:%X>\n", code, moreInfo, doNotRetry));
    return (Error_t)((uint32_t)cEcNvmeStatusCodeBase |
                     (code << STATUS_CODE_OFFSET) |
                     (cCommandSpecificStatus << STATUS_CODE_TYPE_OFFSET) |
                     ((uint32_t)moreInfo << MORE_OFFSET) |
                     ((uint32_t)doNotRetry << DO_NOT_RETRY_OFFSET));
}

//-----------------------------------------------------------------------------
/**
    @Brief Generates global error code from NVMe generic status info

    @param[in]    code                  NVMe media error code
    @param[in]    moreInfo              If true than more status information for an NVMe command is available as a part of the
                                        Error Information log that may be retrieved with the Get Log Page command
    @param[in]    doNotRetry            If true then indicates that if the same command is re-submitted it is expected to fail

    @return                             Global error code
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static Error_t Nvme_MakeMediaErrorCode(NvmeMediaErrorStatusCode_t code, bool moreInfo, bool doNotRetry)
{
    Debug_Log(cLogHostEoc, cLogDebug, ("Nvme_MakeMediaErrorCode <ERROR CODE:%X  moreInfo:%X  DNR:%X>\n", code, moreInfo, doNotRetry));
    return (Error_t)((uint32_t)cEcNvmeStatusCodeBase |
                     (code << STATUS_CODE_OFFSET) |
                     (cMediaErrors << STATUS_CODE_TYPE_OFFSET) |
                     ((uint32_t)moreInfo << MORE_OFFSET) |
                     ((uint32_t)doNotRetry << DO_NOT_RETRY_OFFSET));
}

//-----------------------------------------------------------------------------
/**
    @Brief Returns NVMe generic command status code from global error code

    @param[in]    globalErrorCode       Global error code

    @return                             NVMe status error code
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static NvmeGenericCommandStatusCode_t Nvme_GetGenericCommandStatusFromErrorCode(Error_t errorCode)
{
    ASSERT(Nvme_IsStatusErrorCode(errorCode));
    return (NvmeGenericCommandStatusCode_t)(((uint32_t)errorCode >> STATUS_CODE_OFFSET) & STATUS_CODE_MASK);
}

//-----------------------------------------------------------------------------
/**
    @Brief  Returns NVMe command specific status code from global error code

    @param[in]    globalErrorCode       Global error code

    @return                             NVMe status error code
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static NvmeCommandSpecificStatusCode_t Nvme_GetCommandSpecificStatusFromErrorCode(Error_t errorCode)
{
    ASSERT(Nvme_IsStatusErrorCode(errorCode));
    return (NvmeCommandSpecificStatusCode_t)(((uint32_t)errorCode >> STATUS_CODE_OFFSET) & STATUS_CODE_MASK);
}

//-----------------------------------------------------------------------------
/**
    @Brief Returns NVMe command specific status code from global error code

    @param[in]    globalErrorCode       Global error code

    @return                             NVMe status error code
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static NvmeMediaErrorStatusCode_t Nvme_GetMediaStatusFromErrorCode(Error_t errorCode)
{
    ASSERT(Nvme_IsStatusErrorCode(errorCode));
    return (NvmeMediaErrorStatusCode_t)(((uint32_t)errorCode >> STATUS_CODE_OFFSET) & STATUS_CODE_MASK);
}

//-----------------------------------------------------------------------------
/**
    @Brief Returns NVMe status error code type from global error code

    @param[in]    globalErrorCode       Global error code

    @return                             NVMe status error code type
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static NvmeStatusCodeType_t Nvme_GetStatusTypeFromErrorCode(Error_t errorCode)
{
    ASSERT(Nvme_IsStatusErrorCode(errorCode));
    return (NvmeStatusCodeType_t)(((uint32_t)errorCode >> STATUS_CODE_TYPE_OFFSET) & STATUS_CODE_TYPE_MASK);
}

//-----------------------------------------------------------------------------
/**
    @Brief Returns more log info flag from global error code

    @param[in]    globalErrorCode       Global error code

    @return                             More log information flag
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static bool Nvme_GetMoreInfoFlagFromErrorCode(Error_t errorCode)
{
    ASSERT(Nvme_IsStatusErrorCode(errorCode));
    return (bool)(((uint32_t)errorCode >> MORE_OFFSET) & MORE_MASK);
}

//-----------------------------------------------------------------------------
/**
    @Brief Returns do not retry flag from global error code

    @param[in]    globalErrorCode       Global error code

    @return                             Do not retry flag
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static bool Nvme_GetDoNotRetryFlagFromErrorCode(Error_t errorCode)
{
    ASSERT(Nvme_IsStatusErrorCode(errorCode));
    return (bool)(((uint32_t)errorCode >> DO_NOT_RETRY_OFFSET) & DO_NOT_RETRY_MASK);
}

#ifdef __cplusplus
}
#endif
