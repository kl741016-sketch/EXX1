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
#define LOAD_RKEK    (uint32_t*)0xffffffff

#define MAES_CONTEXT_SIZE_BYTE 3648

#ifndef NULL
#define NULL        ((void *)0)             ///< NULL pointer
#endif

#define TIM_BLOCK_SIZE_BYTE (0x318)

#define ECC_MAX_COEF_LEN_ECDSA (17)     // 17 words to support NIST Elliptic Curve P521
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

// generic status code
typedef enum _Status_t
{
    cStatusSuccess = 0,

    cStatusApbMiscompare = 6,
    cStatusApbSlaveError = 7,
    cStatusMailboxMiscompare = 8,
    cStatusBadXbarPath = 9,
    cStatusBadSpAccessMode = 10,
    cStatusBadCryptEngine = 11,
    cStatusBadAesMode = 12,
    cStatusBadHashAlgorithm = 13,
    cStatusBadZmodpAlgorithm = 14,
    cStatusBadEcpAlgorithm = 15,
    cStatusBadEcpBitStrength = 16,
    cStatusOtpCorrupted = 17,
    cStatusScratchpadOverflow = 18,
    cStatusBadSignatureLength = 19,
    cStatusSignatureLengthOverflow = 20,
    cStatusHashUpdateLengthError = 21,
    cStatusHashAesLengthError = 22,
    cStatusPublicKeyRevoked = 24,
    cStatusAesInvalidResume = 25,
    cStatusDeprecated = 26,
    cStatusDeprecatedParameter = 27,
    cStatusInvalidOutputLength = 28,
    cStatusInvalidKeySize = 29,
    cStatusMissingEntropy = 30,
    cStatusMissingNonce = 31,
    cStatusLengthNotSeedlen = 32,
    cStatusKeywrapDirectionMismatch = 33,

    cStatusFailure = 255,
    cStatusNoResources = 257,
    cStatusBadDevice = 258,
    cStatusNullBuffer = 259,
    cStatusUnsupportedHw = 260,
    cStatusUnsupportedFunction = 262,
    cStatusUnsupportedParameter = 263,
    cStatusIllegalBlockSize = 267,
    cStatusParameterOutOfRange = 269,
    cStatusNullPointer = 270,
    cStatusOverRunErr = 275,
    cStatusOffsetErr = 276,
    cStatusBadTransferSize = 286,
    cStatusFatalInternalErr = 288,
    cStatusInvalidSignature = 292,
    cStatusIntegerTooLarge = 296,
    cStatusDmaTimeout = 299,
    cStatusDmaBusErr = 300,
    cStatusDmaParityErr = 301,
    cStatusDmaLinkedListAccessError = 302,
    cStatusDmaPauseCompletionTimeout = 303,
    cStatusDmaIdiopathicErr = 304,
    cStatusHashTimeout = 305,
    cStatusAesTimeout = 306,
    cStatusZmodpTimeout = 307,
    cStatusEcTimeout = 308,
    cStatusMctTimeout = 312,
    cStatusEbgTimeout = 313,
    cStatusOtpTimeout = 314,
    cStatusBusErr = 317,
    cStatusDigestMismatch = 320,
    cStatusInsufficientPrivilege = 321,
    cStatusBadEngineID = 354,
    cStatusInvalidToken = 359,
    cStatusPieAlreadyLoaded = 365,
    cStatusBiuMailboxOverrun = 366,
    cStatusInvalidOtpField = 367,
    cStatusPatchPieAlreadyLoaded = 368,
    cStatusApbEngineError = 369,
    cStatusApbTimeout = 370,
    cStatusMctOverflow = 371,
    cStatusMsgLengthOverflow = 372,

    cStatusEcdsaVerifyFailed = 512,
    cStatusInvalidLength = 513,
    cStatusInvalidKeyLength = 514,
    cStatusNullEntropy = 515,
    cStatusNullNonce = 516,
    cStatusInvalidEntropyLength = 517,
    cStatusInvalidHandle = 518,
    cStatusUninitializedInstance = 519,
    cStatusNullInternalPointer = 520,
    cStatusCorruptedHandle = 521,
    cStatusInvalidHandleIndex = 522,
    cStatusInvalidHandleCount = 523,
    cStatusInvalidHandleOffset = 524,
    cStatusInvalidStringLength = 525,
    cStatusStringUnderflow = 526,
    cStatusStringOverflow = 527,
    cStatusNullEntropyBuffer = 528,
    cStatusRequestedLengthTooLarge = 529,
    cStatusDrbgCatastrophicError = 530,
    cStatusDrbgError = 531,
    cStatusNotImplemented = 532,
    cStatusIntTimeout = 533,
    cStatusAesLengthError = 535,
    cStatusAesGcmTagError = 536,
    cStatusAesDataTransferError = 537,
    cStatusZmodpInvalidOperand = 538,
    cStatusZmodpDataTransferError = 539,
    cStatusDesTimeout = 541,
    cStatusDesDataTransferError = 543,
    cStatusDesLengthError = 544,
    cStatusNullEcpPrime = 545,
    cStatusEcpInvalidMode = 546,
    cStatusEcpInvalidZero = 547,
    cStatusEcpZeroOutput = 548,
    cStatusEcpZeroInverse = 549,
    cStatusOtpUncorrectableError = 550,
    cStatusOtpRkekUnavailable = 551,
    cStatusAuthenticationTokenMismatch = 552,
    cStatusCodeBindingDigestMismatch = 553,
    cStatusInvalidPayloadCommand = 554,
    cStatusNotHdEfuseOtp = 555,
    cStatusUnknownAesError = 556,
    cStatusUnknownDesError = 558,
    cStatusUnknownHashError = 559,
    cStatusUnknownZmodpError = 560,
    cStatusUnknownEcpError = 561,
    cStatusRsaLengthMismatchError = 562,
    cStatusInvalidArgument = 563,
    cStatusInvalidTagSize = 564,
    cStatusMnkEccError = 565,
    cStatusIndividualUuidMismatch = 566,
    cStatusUnknownSm4Error = 567,
    cStatusSm4DataTransferError = 568,
    cStatusSm4LengthError = 569,
    cStatusSm4Timeout = 570,

    cStatusInvalidRequest = 601,
    cStatusInvalidKey = 602,
    cStatusInvalidKeyId = 603,
    cStatusInvalidScheme = 604,
    cStatusLifecyclePolicyViolation = 605,
    cStatusOtpProvisionHwFailure = 606,
    cStatusOtpFieldLocked = 607,
    cStatusOtpFieldReadDisabled = 608,
    cStatusOtpFieldAlreadyProvisioned = 609,
    cStatusOtpFieldNotProvisioned = 610,
    cStatusOtpShadowRegMismatch = 611,
    cStatusOtpEccTimeout = 612,
    cStatusOtpShadowingTimeout = 613,
    cStatusOtpEccUncorrectableError = 614,
    cStatusKeyId3Missing = 615,
    cStatusOtpEnableDisableExhausted = 616,
    cStatusOtpUuidNotProvisioned = 617,

    cStatusKmVersionMismatch = 630, // KM = key manifest
    cStatusInvalidCskKeyId = 631,
    cStatusSchemeIdMismatch = 632,
    cStatusUdsLoadDisabled = 633,
    cStatusKeyManifestNotLoaded = 634,
    cStatusKeyManifestAlreadyLoaded = 635,
    cStatusKeyManifestOversize = 636,
    cStatusAuthKeyBindUnprovisioned = 637,
    cStatusChallengeMismatch = 638,
    cStatusInvalidTokenSize = 639,
    cStatusDmaDataBufferUnaligned = 640,
    cStatusKakUnprovisioned = 641,
    cStatusZeroToken = 642,
    cStatusInvalidKcId = 643,
    cStatusInvalidKmVersion = 644,
    cStatusSideLoadKeyFailure = 645,
    cStatusUnsupportedDigestType = 646,
    cStatusInvalidEcPoint = 647,
    cStatusEc521Point0PaddingError = 648,
    cStatusPieOversize = 649,
    cStatusHeapOverflow = 650,
    cStatusInvalidPmStatus = 651,
    cStatusEcpDisable = 652,
    cStatusInvalidChecksum = 653,
    cStatusInvalidAuthCmdPackage = 654,
    cStatusKeyManifestLocked = 655,
    cStatusDisabledInFipsMode = 656,
    cStatusDmaLinkedListUnaligned = 657,
    cStatusDmaLinkedListTrasOversize = 658,

    cStatusInvalidShakeDigestLength = 661,
    cStatusHmacShallNotUseShake = 662,
    cStatusSha3ContextRegAccessError = 663,
    cStatusMemoryU32AccessViolation = 670,
    cStatusEbgHealthTestFailure = 671,
    cStatusEbgRepetitionCountTestFailure = 672,
    cStatusEbgAdaptiveProportionTestFailure = 673,

    cStatusFipsPolicyViolation = 700,

    cStatusUserDefined = 4096,
    cStatusLastOne
} Status_t;

typedef struct _BcmBiu_t
{
    volatile uint32_t primitiveCommandParameter0;                  // 0x0
    volatile uint32_t primitiveCommandParameter1;                  // 0x4
    volatile uint32_t primitiveCommandParameter2;                  // 0x8
    volatile uint32_t primitiveCommandParameter3;                  // 0xc
    volatile uint32_t primitiveCommandParameter4;                  // 0x10
    volatile uint32_t primitiveCommandParameter5;                  // 0x14
    volatile uint32_t primitiveCommandParameter6;                  // 0x18
    volatile uint32_t primitiveCommandParameter7;                  // 0x1c
    volatile uint32_t primitiveCommandParameter8;                  // 0x20
    volatile uint32_t primitiveCommandParameter9;                  // 0x24
    volatile uint32_t primitiveCommandParameter10;                 // 0x28
    volatile uint32_t primitiveCommandParameter11;                 // 0x2c
    volatile uint32_t primitiveCommandParameter12;                 // 0x30
    volatile uint32_t primitiveCommandParameter13;                 // 0x34
    volatile uint32_t primitiveCommandParameter14;                 // 0x38
    volatile uint32_t primitiveCommandParameter15;                 // 0x3c
    volatile uint32_t secureProcessorCommand;                      // 0x40
    uint8_t  reserved_0x44[60];
    volatile uint32_t commandReturnStatus;                         // 0x80
    volatile uint32_t commandStatus0;                              // 0x84
    volatile uint32_t commandStatus1;                              // 0x88
    volatile uint32_t commandStatus2;                              // 0x8c
    volatile uint32_t commandStatus3;                              // 0x90
    volatile uint32_t commandStatus4;                              // 0x94
    volatile uint32_t commandStatus5;                              // 0x98
    volatile uint32_t commandStatus6;                              // 0x9c
    volatile uint32_t commandStatus7;                              // 0xa0
    volatile uint32_t commandStatus8;                              // 0xa4
    volatile uint32_t commandStatus9;                              // 0xa8
    volatile uint32_t commandStatus10;                             // 0xac
    volatile uint32_t commandStatus11;                             // 0xb0
    volatile uint32_t commandStatus12;                             // 0xb4
    volatile uint32_t commandStatus13;                             // 0xb8
    volatile uint32_t commandStatus14;                             // 0xbc
    volatile uint32_t commandStatus15;                             // 0xc0
    volatile uint32_t commandFifoStatus;                           // 0xc4
    volatile uint32_t pjRstInterrupt;                              // 0xc8
    volatile uint32_t pjInterruptMask;                             // 0xcc
    volatile uint32_t hostExceptionAddress;                        // 0xd0
    volatile uint32_t spTrustRegister;                             // 0xd4
    volatile uint32_t wtmIdentification;                           // 0xd8
    volatile uint32_t wtmRevision;                                 // 0xdc
    volatile uint32_t contextStatus;                               // 0xe0
    uint8_t  reserved_0xe4[300];                                   // 0xe4
    volatile uint32_t spInterruptSetRegister;                      // 0x210
    uint8_t  reserved_0x214[4];                                    // 0x214
    volatile uint32_t spInterruptResetRegister;                    // 0x218
    volatile uint32_t spInterruptMask;                             // 0x21c
    volatile uint32_t spControl;                                   // 0x220
    volatile uint32_t spExceptionAddress;                          // 0x224
    volatile uint32_t spExceptionData;                             // 0x228
    volatile uint32_t spExceptionParity;                           // 0x22c
    uint8_t  reserved_0x230[4];
    volatile uint32_t pjInterruptSet;                              // 0x234
    uint8_t  reserved_0x238[16];
    volatile uint32_t trustLevel;                                  // 0x248
    uint8_t  reserved_0x24c[436];
} BcmBiu_t; // Space: 1024 bytes

// the command mailbox, which appears in the Client's memory space
typedef struct _Mailbox_t
{
    uint32_t primitiveCommandParameter0;                  // 0x0 Write Only
    uint32_t primitiveCommandParameter1;                  // 0x4 Write Only
    uint32_t primitiveCommandParameter2;                  // 0x8 Write Only
    uint32_t primitiveCommandParameter3;                  // 0xc Write Only
    uint32_t primitiveCommandParameter4;                  // 0x10 Write Only
    uint32_t primitiveCommandParameter5;                  // 0x14 Write Only
    uint32_t primitiveCommandParameter6;                  // 0x18 Write Only
    uint32_t primitiveCommandParameter7;                  // 0x1c Write Only
    uint32_t primitiveCommandParameter8;                  // 0x20 Write Only
    uint32_t primitiveCommandParameter9;                  // 0x24 Write Only
    uint32_t primitiveCommandParameter10;                 // 0x28 Write Only
    uint32_t primitiveCommandParameter11;                 // 0x2c Write Only
    uint32_t primitiveCommandParameter12;                 // 0x30 Write Only
    uint32_t primitiveCommandParameter13;                 // 0x34 Write Only
    uint32_t primitiveCommandParameter14;                 // 0x38 Write Only: linked-list dma host-read pointer
    uint32_t primitiveCommandParameter15;                 // 0x3c Write Only: linked-list dma host-write pointer
    uint32_t secureProcessorCommand;                      // 0x40 Write Only
    uint8_t  reserved_0x44[60];
    uint32_t commandReturnStatus;                         // 0x80 Read Only
    uint32_t commandStatus0;                              // 0x84 Read Only
    uint32_t commandStatus1;                              // 0x88 Read Only
    uint32_t commandStatus2;                              // 0x8c Read Only
    uint32_t commandStatus3;                              // 0x90 Read Only
    uint32_t commandStatus4;                              // 0x94 Read Only
    uint32_t commandStatus5;                              // 0x98 Read Only
    uint32_t commandStatus6;                              // 0x9c Read Only
    uint32_t commandStatus7;                              // 0xa0 Read Only
    uint32_t commandStatus8;                              // 0xa4 Read Only
    uint32_t commandStatus9;                              // 0xa8 Read Only
    uint32_t commandStatus10;                             // 0xac Read Only
    uint32_t commandStatus11;                             // 0xb0 Read Only
    uint32_t commandStatus12;                             // 0xb4 Read Only
    uint32_t commandStatus13;                             // 0xb8 Read Only
    uint32_t commandStatus14;                             // 0xbc Read Only
    uint32_t commandStatus15;                             // 0xc0 Read Only
    uint32_t commandFifoStatus;                           // 0xc4 Read Only
    uint32_t hostInterruptRegister;                       // 0xc8 Write-to-Clear
    uint32_t hostInterruptMask;                           // 0xcc Write-to-Clear
    uint32_t hostExceptionAddress;                        // 0xd0 Write-to-Clear
    uint32_t spTrustRegister;                             // 0xd4 Read Only
    uint32_t wtmIdentification;                           // 0xd8 Read Only
    uint32_t wtmRevision;                                 // 0xdc Read Only
} Mailbox_t;

typedef struct _BcmCommand_t
{
    uint32_t arg0;
    uint32_t arg1;
    uint32_t arg2;
    uint32_t arg3;
    uint32_t arg4;
    uint32_t arg5;
    uint32_t arg6;
    uint32_t arg7;
    uint32_t arg8;
    uint32_t arg9;
    uint32_t arg10;
    uint32_t arg11;
    uint32_t arg12;
    uint32_t arg13;
    uint32_t arg14;
    uint32_t arg15;
    uint32_t command;
} BcmCommand_t;

typedef struct _BcmStatus_t
{
    uint32_t returnStatus;
    uint32_t arg0;
    uint32_t arg1;
    uint32_t arg2;
    uint32_t arg3;
    uint32_t arg4;
    uint32_t arg5;
    uint32_t arg6;
    uint32_t arg7;
    uint32_t arg8;
    uint32_t arg9;
    uint32_t arg10;
    uint32_t arg11;
    uint32_t arg12;
    uint32_t arg13;
    uint32_t arg14;
    uint32_t arg15;
} BcmStatus_t;

typedef struct _BcmControl_t
{
    BcmCommand_t bcmCommand;
    BcmStatus_t  bcmStatus;
    void*        pBaseBiu;   // pointer to WTM BIU register address in AXI space
} BcmControl_t;

// definitive list of primitives.  See sched1.c and sched2.c for parsing tables
typedef enum _Primitive_t
{
    cBcmCantUse                       = 0,
    cBcmGetVersionInfo                = 2,
    cBcmReset                         = 3,
    cBcmSelfTest                      = 4,
    cBcmConfigureDma                  = 6,

    cBcmAesInit                       = 12,
    cBcmAesZeroize                    = 13,
    cBcmAesProcess                    = 14,
    cBcmAesLoadIv                     = 15,
    cBcmAesLoadKey                    = 16,
    cBcmAesKeyGen                     = 17,
    cBcmHashInit                      = 18,
    cBcmHashZeroize                   = 19,
    cBcmHashUpdate                    = 20,
    cBcmHashFinal                     = 21,
    cBcmHmacInit                      = 22,
    cBcmHmacZeroize                   = 23,
    cBcmHmacUpdate                    = 24,
    cBcmHmacFinal                     = 25,
    cBcmHmacLoadKey                   = 26,
    cBcmHmacKeyGen                    = 27,
    cBcmDrbgGenRanBits                = 28,

    cBcmDrbgReseed                    = 30,

    cBcmSleep                         = 61,

    cBcmDrbgInstantiate               = 64,
    cBcmDrbgGenerate                  = 65,
    cBcmResume                        = 66,

    cBcmAesKeyWrapEncryptProcess      = 130,
    cBcmAesKeyWrapDecryptProcess      = 131,

    cBcmEcdsaSign                     = 135,
    cBcmEcdsaVerify                   = 136,

    cBcmDesInit                       = 157,
    cBcmDesLoadIv                     = 158,
    cBcmDesLoadKey                    = 159,
    cBcmDesProcess                    = 160,
    cBcmDesZeroize                    = 161,
    cBcmAesGcmInit                    = 162,
    cBcmDrbgUninstantiate             = 300,
    cBcmGetEntropy                    = 301,

    cBcmRsassaPssSign                 = 312,
    cBcmRsassaPssVerify               = 314,

    cEhsmLcsAdvance                   = 500,
    cEhsmRkekProvision                = 501,
    cEhsmBootPortDisable              = 502,
    cEhsmSecureBootProvision          = 503,
    cEhsmEncryptedBootProvision       = 504,
    cEhsmMeasuredBootProvision        = 505,
    cEhsmDebugPortDisable             = 506,
    cEhsmIromSecurityModeProvision    = 507,
    cEhsmIromBootConfigProvision      = 508,
    cEhsmOemBlockProvision            = 509,
    cEhsmOemBlockLock                 = 510,
    cEhsmOemBlockRead                 = 511,
    cEhsmEbgHealthTestCutoffValueProvision    = 512,
    cEhsmSetOtpProgrammingDuration    = 513,

    cEhsmEncryptedBootLoadKey         = 530,
    cEhsmEncryptedBootInit            = 531,
    cEhsmEncryptedBootUnwrapKey       = 532,
    cEhsmMeasuredBootLoadUds          = 540,
    cEhsmMeasuredBootLoadUdsLock      = 541,
    cEhsmDiceInit                     = 542,
    cEhsmDiceUpdate                   = 543,
    cEhsmDiceFinal                    = 544,

    cEhsmSecureBootAuthentication     = 550,
    cEhsmPieSecureLoad                = 551,
    cEhsmPieUnload                    = 552,
    cEhsmKeyManifestInstall           = 553,
    cEhsmGetChallenge                 = 554,
    cEhsmAuthCmd                      = 555,
    cEhsmKeyManifestLock              = 556,
    cEhsmPbkdf                        = 557,
    cEhsmGetCmdPacketSize             = 558,
    cEhsmPieLock                      = 559,

    cBcmHashAllInOne                  = 574,
    cBcmHmacAllInOne                  = 575,

    cBcmPrimitiveLastOne
} Primitive_t;

// types of AES modes
typedef enum _AesMode_t
{
    cAesEcb,
    cAesCbc,
    cAesCtr,
    cAesXts,
    cAesKeywrap,
    cAesCfb,        // this used to be NIST_CS2 but not anymore
    cAesOfb,
    cAesGcm
} AesMode_t;

// types of AES ops
typedef enum _AesOp_t
{
    cAesEncrypt = 0,
    cAesDecrypt = 1
} AesOp_t;

// types of HASH algorithm
typedef enum _HashAlg_t
{
    cSha1 = 0,
    cSha224 = 1,
    cSha256 = 2,
    cSha384 = 3,
    cSha512 = 4,
    cSm3 = 5,
    cSha3_224 = 6,
    cSha3_256 = 7,
    cSha3_384 = 8,
    cSha3_512 = 9,
    // cShake128 = 10,
    // cShake256 = 11
} HashAlg_t;

typedef enum AesKeySize_t
{
    cAesKey128bit = 128,
    cAesKey192bit = 192,
    cAesKey256bit = 256,
} AesKeySize_t;

typedef struct _LinkedListNode_t
{
    uint32_t* pTransferAddr; //Note - must be 64-bit aligned address
    uint32_t transferLenWords;
    struct _LinkedListNode_t *pNext; //Note - must be 64-bit aligned address
    uint32_t  reserved;
}LinkedListNode_t;

typedef enum _DrbgMode_t
{
    cDrbgDefault                = 0x0,
    cDrbgPredicationResistance  = 0x1,
    cDrbgDerivationFunction     = 0x2,
    cDrbgCinbinedFeature        = 0x3
}DrbgMode_t;

typedef enum _EbgSample_t
{
    cNormal   = 0,   // Post-processing the raw entropy
    cRaw      = 1,   // Raw ADC digitized entropy from Analog sampling
}EbgSample_t;

//==== key related structure ====

typedef enum _DsaSchemeId_t
{
    cDsaSchemeUnprovisioned = 0,
    cPkcsPssSha256_2K        = 1,
    cPkcsPssSha256_3K        = 2,
    cPkcsPssSha256_4K        = 3,
    cEcdsaP256Sha256         = 5,
    cEcdsaP384Sha384         = 6,
    cEcdsaP512Sha512         = 7
}DsaSchemeId_t;

typedef enum _KeyType_t
{
    cKak,
    cCsk,
}KeyType_t;

typedef enum _PkcsKeySel_t
{
    cPkcsRsa2k = 1,
    cPkcsRsa3k = 2,
    cPkcsRsa4k = 3
} PkcsKeySel_t;

typedef struct _PkcsKey_t
{
    uint32_t keyLenBit;
    uint32_t mod[96]; // the actual array length is derived from key_lenBit
    uint32_t exp[96]; // same array length as defined for mod[]
}PkcsKey_t;

typedef struct _EcPubKey_t
{
    uint32_t keyLenBit;
    uint32_t ptX[1]; // the actual array length is derived from key_lenBit
    uint32_t ptY[1]; // same array length as defined for pt_X[]
}EcPubKey_t;

typedef struct _Token_t
{
    uint32_t tokenLenBit;
    uint32_t tokenVal[2]; // the actual array length is derived from token_lenBit
}Token_t;

typedef struct _DsaKeyTokenPair_t
{
    uint32_t keyId; //BootROM key container ID in range of [0, 3]
    uint32_t tokenLenBit;
    DsaSchemeId_t dsaScheme;
    union
    {
        PkcsKey_t pkcsPubKey;
        EcPubKey_t ecPubKey;
    }asym_key;
    Token_t token;
} DsaKeyTokenPair_t;

typedef struct _L0FwAesKey_t
{
    uint32_t keyId;
    uint32_t aesKey[1]; // the actual array length is derived from keyID
}L0FwAesKey_t;

typedef struct _EcDigitalSignature_t
{
    uint32_t sig_r[1];
    uint32_t sig_s[1];
}EcDigitalSignature_t;

typedef struct _KeyHashWithToken_t
{
    uint32_t keyId;
    uint32_t tokenLenByte;
    uint32_t token[1]; //Array length is defined by tokenLenByte
    uint8_t digest[32]; //SHA256 hash digest of CSK key content
}KeyHashWithToken_t;

typedef struct _StoredManifestWithToken_t
{
    uint32_t keyManifestId;
    uint32_t numberOfKeys;
    KeyHashWithToken_t keyHashWithToken[1]; //Array length is defined by numberOfKeys
}StoredManifestWithToken_t;

typedef enum _DsaMsgMode_t
{
    cMessage,
    cHashDigest  // input the hash digest of the message
}DsaMsgMode_t;

typedef enum _AmcSecureMode_t
{
    cAmcFastMode,
    cAmcSecureMode  // SPA / DPA protection scheme
}AmcSecureMode_t;

typedef enum _EccScheme_t
{
    cEccNistP256Sha256,
    cEccNistP384Sha384,
    cEccNistP512Sha512,

    cEccBrainpoolP256R1Sha256,
    cEccBrainpoolP384R1Sha384,
    cEccBrainpoolP512R1Sha5126,

    // cEccNistP256Sm3,
}EccScheme_t;

typedef struct _EccPoint_t
{
    uint32_t fieldSizeInBits;              //Support P256, P384 and P521
    uint32_t x[ECC_MAX_COEF_LEN_ECDSA];
    uint32_t y[ECC_MAX_COEF_LEN_ECDSA];
}EccPoint_t;

//==== OTP/eHSM related ====

typedef enum _LifeCycleState_t
{
  cLifeCycleStateRaw              = 0,
  cLifeCycleStateProvisioned      = 1,
  cLifeCycleStateDeployed         = 3,
  cLifeCycleStateFailureAnalysis  = 7,
  cLifeCycleStateError
} LifeCycleState_t;

typedef enum _KeyGenOption_t
{
    cSp80090Drbg = 1,
    cOemInput = 2,
}KeyGenOption_t;

typedef enum _DisBootStrap_t
{
    cDisBootStrap0 = 0x1,
    cDisBootStrap1 = 0x2,
    cDisBootStrap2 = 0x4,
    cDisBootStrap3 = 0x8,
    cDisBootStrap4 = 0x10,
    cDisBootStrap5 = 0x20,
    cDisBootStrap6 = 0x40,
}DisBootStrap_t;

typedef enum _BootSecMode_t
{
    cSecureBoot = 1,
    cEncryptedBoot = 2,
    cMeasuredBoot = 4,
    cNonSecureBoot = 9,
    cNonEncryptedBoot = 10,
    cNonMeasuredBoot = 12,
}BootSecMode_t;

typedef enum _AesSchemeId_t
{
//    cAesSchemeUnprovisioned = 0,
    cAesCbc128 = 1,
    cAesCbc192 = 2,
    cAesCbc256 = 3,
    cAesCtr128 = 4,
    cAesCtr192 = 5,
    cAesCtr256 = 6,
    cAesGcm128 = 7,
    cAesGcm192 = 8,
    cAesGcm256 = 9,
}AesSchemeId_t;

typedef enum _DisDebugPort_t
{
    cPersistentDisableUart = 0x1,
    cPersistentDisableSocJtag = 0x2,
    cPersistentDisableBcmJtag = 0x4,
    cPermanentDisableUart = 0x8,
    cPermanentDisableSocJtag = 0x10,
    cPermanentDisableBcmJtag = 0x20
}DisDebugPort_t;

typedef enum _IromSecurityMode_t
{
    cFipsMode = 0x1,
    cAuthCmdViaNonce = 0x2, //Default authentication command protocol - UUID based
    cDisableEcp = 0x4,
    cDisableBcmCrypto = 0x8
}IromSecurityMode_t;

typedef enum _OemBlockId_t
{
    cOemBlock0,
    cOemBlock1,
}OemBlockId_t;

//==== BootTime related ====

typedef enum _AuthCmdId_t
{
    cAuthCmdLoadUds,
    cAuthCmdAdvFaLcs,
    cAuthCmdAdvKakRevocation,
    cAuthCmdAdvKmVersion,
    cAuthCmdAdvLoaderFwVersion,
    cAuthCmdAdvMainFwVersion,
    cAuthCmdEnableUartTemporary,
    cAuthCmdEnableUartPersistent,
    cAuthCmdEnableSocJtagTemporary,
    cAuthCmdEnableSocJtagPersistent,
    cAuthCmdEnableBcmJtagTemporary,
    cAuthCmdEnableBcmJtagPersistent,
}AuthCmdId_t;

typedef struct _AuthCmdPackage_t
{
    AuthCmdId_t cmdID;  //request
    uint32_t challenge[3]; //96-bit UUID if OTP field auth_cmd_mode is not set, 96-bit random challenge otherwise
    uint32_t Reserved[4]; //for future extension
}AuthCmdPackage_t;

typedef struct _PayloadHeader_t
{
    uint32_t magicWord; //magic word = 0x30434D44 = ASCII-"0CMD"
    uint32_t payloadLenByte;
}PayloadHeader_t;

typedef struct _AuthCmdPackageWithHeader_t
{
    PayloadHeader_t payloadHeader;
    AuthCmdPackage_t cmdPackage;
}AuthCmdPackageWithHeader_t;

typedef enum _MeasuredBootType_t
{
    cFrontEndBoot = 0x7EFEFEFE, //FE_BOOT - Use UDS=L0_fw_aes_key3 - NVMe/UART/SPI boot
    cBackEndBoot  = 0x7EBEBEBE  //BE_BOOT - Use OTP UDS - NAND boot
} MeasuredBootType_t;

// The following commented section are the unused enum/struct
/*

typedef struct _BcmClientVars_t
{
    uint8_t  eromLoaded;
    uint8_t  eromLoadStarted;
} BcmClientVars_t;

typedef enum AesEngMode_t
{
    cAesEncryption = 0,
    cAesDecryption = 1,
} AesEngMode_t;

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

typedef enum AesBlkMode_t
{
    cAesBlkModeEcb = 0,
    cAesBlkModeCbc = 1,
    cAesBlkModeCtr = 2,
    cAesBlkModeXts = 3,
} AesBlkMode_t;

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
    cBcmEromDummyPrimitive = 500,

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
*/

//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------
