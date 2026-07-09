//-----------------------------------------------------------------------------
//
// Copyright (c) 2021 Marvell. All rights reserved. The following file is
// subject to the limited use license agreement by and between Marvell and
// you, your employer or other entity on behalf of whom you act. In the
// absence of such license agreement the following file is subject to
// Marvell’s standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief OTP provisioning definitions \n
//!
//=============================================================================

#pragma once

#ifndef _OTP_PROVISION_H_
#define _OTP_PROVISION_H_

#include "stdint.h"
#include <limits.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum OtpError_t
{
    // SYSTEM GENERIC ERROR CODE                    // 0000_xxxxh
    cOtpEcNoError                               = 0x00000000,   ///< No error, OK or Passed
    cOtpEcError                                 = 0x00000001,   ///< Error, Not OK or Failed
    cOtpEcInvalidBhr                            = 0x00000002,   ///< Invalid BHR
    cOtpEcGetListItem                           = 0x00000003,   ///< Failed to find item on ID List
    cOtpEcInvalidOtpImageMapImageChecksum       = 0x00000004,   ///< Invalid image map checksum
    cOtpEcFirstPassHalEhsmLifecycleProvision    = 0x00000005,   ///< Lifecycle advance failure
    cOtpEcHalEhsmLifecycleProvision             = 0x00000006,   ///< Lifecycle advance failure

    cOtpEcRkekRandom                            = 0x00000007,   ///< Rkek random provision failure
    cOtpEcRkekEntries                           = 0x00000008,   ///< Rkek user defined entry options failure
    cOtpEcHalEhsmRkekProvision                  = 0x00000009,   ///< Call to HalEhsm_RkekProvision failure

    cOtpEcInvalidSchemeIdSecureBootProvision    = 0x0000000A,   ///< Invalid DSA scheme ID passed
    cOtpEcSecureBootEntries                     = 0x0000000B,   ///< Secure Boot CFG entry options failure
    cOtpEcHalEhsmSecureBootProvision            = 0x0000000C,   ///< Call to HalEhsm_SecureBootProvision failure

    cOtpEcInvalidSchemeIdEncryptedBootProvision = 0x0000000D,   ///< Call to HalEhsm_EncryptedBootProvision failure
    cOtpEcEncryptedBootEntries                  = 0x0000000E,   ///< Encrypted Boot CFG entry options failure
    cOtpEcHalEhsmEncryptedBootProvision         = 0x0000000F,   ///< Call to HalEhsm_EncryptedBootProvision failure

    cOtpEcUdsRandom                             = 0x00000010,   ///< UDS random provision failure
    cOtpEcUdsEntries                            = 0x00000011,   ///< UDS user defined entry options failure
    cOtpEcHalEhsmMeasuredBootProvision          = 0x00000012,   ///< Call to HalEhsm_MeasuredBootProvision failure

    cOtpEcHalEhsmIromSecurityProvisionFipsMode  = 0x00000013,    ///< Call to HalEhsm_IromSecurityModeProvision failure for FIPS Mode
    cOtpEcHalEhsmIromSecurityProvisionAuthCmd   = 0x00000014,    ///< Call to HalEhsm_IromSecurityModeProvision failure for Auth Command
    cOtpEcHalEhsmIromSecurityProvisionDisEcp    = 0x00000015,    ///< Call to HalEhsm_IromSecurityModeProvision failure for Disable ECP
    cOtpEcHalEhsmIromSecurityProvisionBcmCrypto = 0x00000016,    ///< Call to HalEhsm_IromSecurityModeProvision failure for BCM Crypto

    cOtpEcHalEhsmIromConfigProvision            = 0x00000017,   ///< Call to HalEhsm_IromConfigProvision failure
    cOtpEcHalEhsmEbgHealthTestCutoffValueProvision = 0x00000018,///< Call to HalEhsm_EbgHealthTestCutoffValueProvision failure

    cOtpEcOemBlock0Entries                      = 0x00000019,   ///< OEM Block0 user defined entry options failure
    cOtpEcHalEhsmOemBlock0Provision             = 0x0000001A,   ///< Call to HalEhsm_OemBlockProvision for OEM Block0 failure
    cOtpEcOemBlock1Entries                      = 0x0000001B,   ///< OEM Block1 user defined entry options failure
    cOtpEcHalEhsmOemBlock1Provision             = 0x0000001C,   ///< Call to HalEhsm_OemBlockProvision for OEM Block1 failure

    cOtpEcProgrammingDurationEntries            = 0x0000001D,   ///< OTP Programming entries failure
    cOtpEcHalEhsmSetOtpProgDurationProvision    = 0x0000001E,   ///< Call to HalEhsm_SetOtpProgrammingDurationProvision failure

    cOtpEcHalEhsmOemBlock0LockProvision         = 0x0000001F,   ///< Call to HalEhsm_OemBlockLockProvision for OEM Block0 lock failure
    cOtpEcHalEhsmOemBlock1LockProvision         = 0x00000020,   ///< Call to HalEhsm_OemBlockLockProvision for OEM Block1 lock failure

    cOtpEcHalEhsmDbgPrtDisProvPermanentDisUart  = 0x00000021,   ///< Call to HalEhsm_DebugPortDisableProvision failure for Permament Disable UART
    cOtpEcHalEhsmDbgPrtDisProvPermanentSocJtag  = 0x00000022,   ///< Call to HalEhsm_DebugPortDisableProvision failure for Permament Disable SOC JTAG
    cOtpEcHalEhsmDbgPrtDisProvPermanentBcmJtag  = 0x00000023,   ///< Call to HalEhsm_DebugPortDisableProvision failure for Permanent Disable BCM JTAG
    cOtpEcHalEhsmDbgPrtPersistentDisUart        = 0x00000024,   ///< Call to HalEhsm_DebugPortDisableProvision failure for Persistent Disable UART
    cOtpEcHalEhsmDbgPrtPersistentDisSocJtag     = 0x00000025,   ///< Call to HalEhsm_DebugPortDisableProvision failure for Persistent Disable SOC JTAG
    cOtpEcHalEhsmDbgPrtPersistentDisBcmJtag     = 0x00000026,   ///< Call to HalEhsm_DebugPortDisableProvision failure for Persistent Disable BCM JTAG

    cOtpEcOtpProvisionInvalidParameters         = 0x00000027,   ///< Invalid parameters passed to OtpProvision()
    cOtpEcMissingHeaderBlock                    = 0x00000028,   ///< Header block must be first
    cOtpEcPlatformUnsupported                   = 0x00000029,   ///< OTP map image unsupported for this platform

    cOtpEcHalEhsmBootPortDisableProvision       = 0x0000002A,   ///< Call to HalEhsm_BootPortDisableProvision failure
    cOtpEcEbgHealthEntries                      = 0x0000002B,   ///< EBG Health entries check failure
    cOtpEcMeasuredBootEntries                     = 0x0000002C,   ///< Measured Boot CFG entry options failure
    OTP_ERROR_ID_MAX = INT_MAX, // Forces enum to be 32 bits
} OtpError_t;

// Global functions
extern OtpError_t OtpProvision(uint8_t *pBuffer, uint32_t bufSize);

#ifdef __cplusplus
}
#endif

#endif //#ifndef _OTP_PROVISION_H_
