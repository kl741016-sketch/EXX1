//-----------------------------------------------------------------------------
//
// Copyright (c) 2017 Marvell International Ltd. and its affiliates.
// All rights reserved.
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
#include "HalEhsmCommon.h"
#include "HalEhsmMediaType.h"

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------

// MAES
Status_t BcmErom_MaesInit(void);
Status_t BcmErom_MaesSetRangeRecord(uint32_t RangeRecord, uint32_t GlobalRangeRecord);
Status_t BcmErom_MaesSoftReset(void);
Status_t BcmErom_MaesGetEncIpMode(AesIpMode_t* ipMode);
Status_t BcmErom_MaesSetEncIpMode(AesIpMode_t ipMode);
Status_t BcmErom_MaesGetDecIpMode(AesIpMode_t* ipMode);
Status_t BcmErom_MaesSetDecIpMode(AesIpMode_t ipMode);
Status_t BcmErom_MaesSetRlut(uint32_t namespaceIndex, uint32_t startRangeIndex, uint32_t rangeCount);
Status_t BcmErom_MaesGetRangeWriteEnable(uint32_t range, AesWriteEnable_t* enable);
Status_t BcmErom_MaesSetRangeWriteEnable(uint32_t range, AesWriteEnable_t enable);
Status_t BcmErom_MaesGetRangeReadEnable(uint32_t range, AesReadEnable_t* enable);
Status_t BcmErom_MaesSetRangeReadEnable(uint32_t range, AesReadEnable_t enable);
Status_t BcmErom_MaesGetRangeBypass(uint32_t range, AesRangeBypass_t* bypass);
Status_t BcmErom_MaesSetRangeBypass(uint32_t range, AesRangeBypass_t bypass);
Status_t BcmErom_MaesGetRangeValid(uint32_t range, AesRangeValid_t* valid);
Status_t BcmErom_MaesSetRangeValid(uint32_t range, AesRangeValid_t valid);
Status_t BcmErom_MaesGetLbaRange(uint32_t range, uint32_t* lbaL, uint32_t* lbaH, uint32_t* lbaCountL, uint32_t* lbaCountH);
Status_t BcmErom_MaesSetLbaRange(uint32_t range, uint32_t lbaL, uint32_t lbaH, uint32_t lbaCountL, uint32_t lbaCountH);
Status_t BcmErom_MaesGetRangeKeySize(uint32_t range, uint32_t* bitSize);
Status_t BcmErom_MaesSetRangeKeySize(uint32_t range, uint32_t bitSize);
Status_t BcmErom_MaesGetKey(uint32_t range, uint32_t* key);
Status_t BcmErom_MaesSetKey(uint32_t range, uint32_t* key);
Status_t BcmErom_MaesGetXtsKey(uint32_t range, uint32_t* xtsKey);
Status_t BcmErom_MaesSetXtsKey(uint32_t range, uint32_t* xtsKey);
Status_t BcmErom_MaesGetIv(uint32_t range, uint32_t* IV);
Status_t BcmErom_MaesSetIv(uint32_t range, uint32_t* IV);
Status_t BcmErom_MaesKeyRamZeroize(void);
Status_t BcmErom_MaesGetEncStatus(uint32_t* steamDone, uint32_t* rangeCheck, uint32_t* parity);
Status_t BcmErom_MaesGetDecStatus(uint32_t* steamDone, uint32_t* rangeCheck, uint32_t* parity);
Status_t BcmErom_MaesEncSelfTest(void);
Status_t BcmErom_MaesDecSelfTest(void);
Status_t BcmErom_MaesFlushRangeRecord(void);

// MRE
Status_t BcmErom_MreInit(void);
Status_t BcmErom_MrePrepareEncryptWithRangeMek(void);
Status_t BcmErom_MrePrepareReEncryptWithRangeMek(void);
Status_t BcmErom_MrePrepareDecryptWithRangeMek(void);
Status_t BcmErom_MreZeroize(void);

// FSK
Status_t Ehsm_FskAuthenticatedInstall(DsaSchemeId_t dsaAlg, KeyType_t keyType, DsaKeyTokenPair_t* pPubkey,
                                      uint32_t* pFsk, uint32_t fskLenByte, uint32_t* pSignature, uint32_t fskOffsetByte);
Status_t Ehsm_FskLock(void);
Status_t BcmApi_FskAuthenticatedInstall(DsaSchemeId_t dsaAlg, KeyType_t keyType, DsaKeyTokenPair_t* pPubkey,
                                      uint32_t* pFsk, uint32_t fskLenByte, uint32_t* pSignature, uint32_t fskOffsetByte);
Status_t BcmApi_FskLock(void);
