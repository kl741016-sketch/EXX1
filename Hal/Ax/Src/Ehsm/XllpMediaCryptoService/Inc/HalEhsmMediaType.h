//-----------------------------------------------------------------------------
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
//-----------------------------------------------------------------------------

#pragma once

//=============================================================================
//
//! @file
//! @brief BCM Mailbox API
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include
//-----------------------------------------------------------------------------

#include "stdint.h"
#include <limits.h>

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

// The following commented section are the unused enum/struct 

typedef struct _BcmClientVars_t
{
    uint8_t  eromLoaded;
    uint8_t  eromLoadStarted;
} BcmClientVars_t;

typedef enum AesWriteEnable_t
{
    cAesWriteDisable,
    cAesWriteEnable
} AesWriteEnable_t;

typedef enum AesReadEnable_t
{
    cAesReadDisable,
    cAesReadEnable
} AesReadEnable_t;

typedef enum AesRangeBypass_t
{
    cAesOperate,
    cAesBypass
} AesRangeBypass_t;

typedef enum AesRangeValid_t
{
    cAesRangeInvalid,
    cAesRangeValid
} AesRangeValid_t;

typedef enum AesIpMode_t
{
    cAesOperation = 0,
    cAesBypassOperation = 1,
    cAesSelfTestOperation = 4
} AesIpMode_t;

typedef enum AesPortSel_t
{
    cAesPort0 = 0,
    cAesPort1 = 1
} AesPortSel_t;

typedef enum AesIvMode_t
{
    cAesModeNone = 0,
    cAesModeSwap = 1,
    cAesModeXor  = 2,
} AesIvMode_t;

typedef enum AesIvMask_t
{
    cAesMsb16bit = 0,
    cAesMsb32bit = 1,
    cAesMsb48bit = 2,
    cAesMsb64bit = 3,
    cAesLsb16bit = 4,
    cAesLsb32bit = 5,
    cAesLsb48bit = 6,
    cAesLsb64bit = 7
} AesIvMask_t;

typedef enum AesKeyGenMode_t
{
    cAesKeyGenDefault = 0,
    cAesKeyGenRng     = 1,
} AesKeyGenMode_t;

typedef enum AesRangeRecordMode_t
{
    cRecord   = 0,
    cNoRecord = 1,
} AesRangeRecordMode_t;

// configuration for AES engine control rangeRecord
typedef enum AesRangeRecordEnable_t
{
    cRangeRecordDisable = 0,
    cRangeRecordEnable  = 1,
}AesRangeRecordEnable_t;

typedef enum _MreIpMode_t
{
    cMreBypassOperation = 0,
    cMreAesOperation    = 1,
} MreIpMode_t;

typedef enum _MreIvMode_t
{
    cMreIvNone = 0,
    cMreIvSwap = 1,
    cMreIvXor  = 2,
} MreIvMode_t;

typedef enum _MreIvMask_t
{
    cMreIvMaskMsb16 = 0,
    cMreIvMaskMsb32 = 1,
    cMreIvMaskMsb48 = 2,
    cMreIvMaskMsb64 = 3,
    cMreIvMaskLsb16 = 4,
    cMreIvMaskLsb32 = 5,
    cMreIvMaskLsb48 = 6,
    cMreIvMaskLsb64 = 7,
} MreIvMask_t;

typedef struct _SystemState_t
{
    uint32_t lifeCycleState;
    uint32_t debugInfoState;
    uint32_t uartAccessState;
    uint32_t socJtagAccessState;
    uint32_t bcmJtagAccessState;
} SystemState_t;

// definitive list of primitives.  See sched1.c and sched2.c for parsing tables
typedef enum _EromAesPrimitive_t
{
    cBcmEromDummyPrimitive = 800,

    cBcmEromMaesInit,
    cBcmEromMaesSoftRst,
    cBcmEromMaesGetEncIpmode,
    cBcmEromMaesSetEncIpmode,
    cBcmEromMaesGetDecIpmode,
    cBcmEromMaesSetDecIpmode,
    cBcmEromMaesGetRangeWriteEn,
    cBcmEromMaesSetRangeWriteEn,
    cBcmEromMaesGetRangeReadEn,
    cBcmEromMaesSetRangeReadEn,
    cBcmEromMaesGetRangeBypass,
    cBcmEromMaesSetRangeBypass,
    cBcmEromMaesGetRangeValid,
    cBcmEromMaesSetRangeValid,
    cBcmEromMaesGetLbaRange,
    cBcmEromMaesSetLbaRange,
    cBcmEromMaesGetRangeKeySize,
    cBcmEromMaesSetRangeKeySize,
    cBcmEromMaesGetKey,
    cBcmEromMaesSetKey,
    cBcmEromMaesGetXtsKey,
    cBcmEromMaesSetXtsKey,
    cBcmEromMaesGetIV,
    cBcmEromMaesSetIV,
    cBcmEromMaesKeyRamZeroize,
    cBcmEromMaesGetEncStatus,
    cBcmEromMaesGetDecStatus,
    cBcmEromMaesEncSelftest,
    cBcmEromMaesDecSelftest,

    cBcmEromMreInit,
    cBcmEromMreRcSoftReset,
    cBcmEromMreWcSoftReset,
    cBcmEromMreGetRcConfig,
    cBcmEromMreSetRcConfig,
    cBcmEromMreGetWcConfig,
    cBcmEromMreSetWcConfig,
    cBcmEromMreGetRcStreamSkipSize,
    cBcmEromMreSetRcStreamSkipSize,
    cBcmEromMreGetWcStreamSkipSize,
    cBcmEromMreSetWcStreamSkipSize,
    cBcmEromMreGetRcKey1,
    cBcmEromMreSetRcKey1,
    cBcmEromMreGetWcKey1,
    cBcmEromMreSetWcKey1,
    cBcmEromMreGetRcKey2,
    cBcmEromMreSetRcKey2,
    cBcmEromMreGetWcKey2,
    cBcmEromMreSetWcKey2,
    cBcmEromMreGetRcIV,
    cBcmEromMreSetRcIV,
    cBcmEromMreGetWcIV,
    cBcmEromMreSetWcIV,
    cBcmEromMreClearRc,
    cBcmEromMreClearWc,

    cBcmEromLegacyApbWrite,
    cBcmEromLegacyApbRead,
    cBcmEromLegacyApbDmaWrite,
    cBcmEromLegacyApbDmaRead,

    cBcmEromPbkdf,
    cBcmEromGenerateKek,
    cBcmEromRewrapKek,
    cBcmEromGenerateMek,

    cBcmEromMaesOneTimeInit,
    cBcmEromMaesResetShm,
    cBcmEromMaesSetRangeMek,
    cBcmEromMaesGetContextSize,
    cBcmEromMaesSaveContext,
    cBcmEromMaesLoadContext,

    cBcmEromMreOneTimeInit,
    cBcmEromMrePrepareEncrypt,
    cBcmEromMreZeroize,

    cBcmEromPkiGetPortStatus,
    cBcmEromPkiRequestChallenge,
    cBcmEromPkiVerifyResponseToChallenge,

    cBcmEromPkcs1V22Sign,
    cBcmEromPkcs1V22Verify,

    cBcmEromMaesSetRlut,

    cBcmEromPrimitiveLastOne
} EromAesPrimitive_t;

typedef enum _MaesMode_t
{
    ccAesOperation = 0,
    ccAesBypassOperation = 1,
    ccAesSelfTestOperation = 4
} MaesMode_t;

typedef enum _MreMode_t
{
    ccMreAesBypassOperation = 0,
    ccMreAesOperation       = 1
} MreMode_t;

typedef enum _MaesIvMode_t
{
    ccAesModeNone = 0,
    ccAesModeSwap = 1,
    ccAesModeXor  = 2,
} MaesIvMode_t;

typedef enum _RangeLock_t
{
    ccAesRangeLock,
    ccAesRangeUnlock
} RangeLock_t;

typedef enum _UartDebugPort_t
{
    cStatusUartDebugEnable,
    cStatusUartDebugDisable
} UartDebugPort_t;

typedef enum _PortAccess_t
{
    cStatusLocked,
    cStatusUnlocked
} PortAccess_t;

typedef enum _RequestType_t
{
    cBcmJtagLock,
    cBcmJtagUnlock,
    cSocJtagLock,
    cSocJtagUnlock,
    cUartLock,
    cUartUnlock,
    cUartDebugEnable,
    cUartDebugDisable
} RequestType_t;

typedef enum _ProvisionState_t
{
    cNoAuthorization,
    cOneFactorAuthorization,
    cTwoFactorAuthorization,
    cBlockAuthorization
} ProvisionState_t;

typedef enum _AuthorizeSelect_t
{
    cOneFactorSelect,
    cTwoFactorSelect,
} AuthorizeSelect_t;

typedef struct _PortLockPacket_t {
    uint32_t command; //PAYLOAD_COMMAND
    uint32_t hwControl[2];
    uint32_t authToken;
    uint32_t portLockChallenge[11];
} PortLockPacket_t;

typedef struct _PkiPacket_t {
    union {
        PortLockPacket_t portLockPacket;
        uint32_t uartDebugChallenge[15];
    } u;
    RequestType_t requestType;
} PkiPacket_t;

typedef struct _AuthenticationPakcet_t
{
    uint32_t* pModulus;
    uint32_t* pExponent;
    HashAlg_t hashAlgo;                   //ALGORITHM_TYPE - usually ALG_SHA256
    uint32_t* pSig;
    uint32_t  sigLen;
    uint32_t  authenticationToken;        //should match what is in OTP - either zero or something
    uint32_t  installCodeBindingDigest; //if set and in LIFECYCLE_RAW state, code_binding_digest will be installed
} AuthenticationPakcet_t;

typedef struct _AuthenticatedPayload_t
{
    AuthenticationPakcet_t packet_signature;
    uint32_t* pPayload; //address of PAYLOAD_PACKET object in host memory
} AuthenticatedPayload_t;

typedef enum _Otp_Field_t
{
    cOtp_FieldDisabled,
    cOtp_FieldEnabled,
} Otp_Field_t;

typedef struct _Fuse_ScratchMem
{
    uint32_t fuseScratch0;
    uint32_t fuseScratch1;
} Fuse_ScratchMem_t;

typedef struct _Otp_Provision_t
{
    Otp_Field_t fipsMode;
    Otp_Field_t authDownload;
    Otp_Field_t lcsDeployed;
} Otp_Provision_t;

typedef struct _Range_Info_t
{
	uint32_t rangeID;
	uint32_t startLbaL;
	uint32_t startLbaH;
	uint32_t LbaCountL;
	uint32_t LbaCountH;
	uint32_t writeEnable;
	uint32_t readEnable;
	uint32_t bypass;
	uint32_t valid;
	uint32_t key1[8];
	uint32_t key2[8];
	uint32_t iv[4];
} Range_Info_t;

typedef struct _Aes_Engine_Reg_Info_t
{
    uint32_t aesEngine0Config;                ///< 0xA0003800 : AES Engine 0 Configuration
    uint32_t aesEngine0Control;               ///< 0xA0003804 : AES Engine 0 Control
    uint32_t aesEngine0Command;               ///< 0xA0003808 : AES Engine 0 Command
    uint32_t aesEngine0Status;                ///< 0xA0003810 : AES Engine 0 Status
    uint32_t aesEngine0Monitor;               ///< 0xA0003820 : AES Engine 0 Monitor
    uint32_t maesMonSel;                      ///< 0xA0003824 : Monitor Signal Select.
    uint32_t aesEngine1Config;                ///< 0xA0003900 : AES Engine 1 Configuration
    uint32_t aesEngine1Control;               ///< 0xA0003904 : AES Engine 1 Control
    uint32_t aesEngine1Command;               ///< 0xA0003908 : AES Engine 1 Command
    uint32_t aesEngine1Status;                ///< 0xA0003910 : AES Engine 1 Status
    uint32_t aesEngine1Monitor;               ///< 0xA0003920 : AES Engine 1 Monitor
} Aes_Engine_Reg_Info_t;

#ifndef NULL
#define NULL        ((void *)0)             ///< NULL pointer
#endif

#define LOAD_RKEK			(uint32_t*)0xffffffff

//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------
