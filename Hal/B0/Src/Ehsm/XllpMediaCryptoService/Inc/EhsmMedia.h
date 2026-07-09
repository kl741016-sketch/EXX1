//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
#pragma once

//=============================================================================
//
//! @file
//! @brief BCM API
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include
//-----------------------------------------------------------------------------

#include <stdint.h>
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

// Key Management
Status_t BcmApi_KeyManagement_GenerateKek(uint32_t rangeId, uint32_t *pPassword, uint32_t passwordLenByte, uint32_t *pKekWrap);
Status_t BcmApi_KeyManagement_RewrapKek(uint32_t rangeId, uint32_t *pOldPassword, uint32_t oldPasswordLenByte, uint32_t *pNewPassword,
		              uint32_t newPasswordLenByte, uint32_t *pOldKekWrap, uint32_t *pNewKekWrap);
Status_t BcmApi_KeyManagement_GenerateMek(uint32_t rangeId, uint32_t *pPassword, uint32_t passwordLenByte, uint32_t *pKekWrap, uint32_t *pMekWrap);

// Crypto
Status_t BcmApi_Crypto_HmacProcess(HashAlg_t hashId, uint32_t *pKey, uint32_t keyLengthinBytes, uint32_t *pMessage,
                                   uint32_t messageLengthInBytes, uint32_t *pDigest);
Status_t BcmApi_Crypto_HmacVerify(HashAlg_t hashId, uint32_t *pKey, uint32_t keyLengthinBytes, uint32_t *pMessage,
                                   uint32_t messageLengthInBytes, const uint32_t *pDigest);
Status_t BcmApi_Crypto_EncryptDataBuffer(uint32_t *pDataToEncrypt, uint32_t dataLengthInBytes, uint32_t *pDataCiphertext, uint32_t *pIv);
Status_t BcmApi_Crypto_DecryptDataBuffer(uint32_t *pDataToDecrypt, uint32_t dataLengthInBytes, uint32_t *pDataPlaintext, uint32_t *pIv);
Status_t BcmApi_Crypto_GenerateRandomNumber(uint32_t dataLengthInBytes, uint32_t *pOutputRngData);
Status_t BcmApi_Crypto_RsaOaepEncrypt(PkcsKeySel_t pkcsKeySel, HashAlg_t hashAlg, uint32_t *pPublicModulus, uint32_t *pPublicExponent,
                                uint32_t *pMessage, uint32_t messageLenByte,
                                uint32_t *pAdditionalInput, uint32_t additionalInputLenByte,
                                uint32_t *pCipherText, LinkedListNode_t *pAdditionalInputLinkedList);
Status_t BcmApi_Crypto_RsaOaepDecrypt(PkcsKeySel_t pkcsKeySel, HashAlg_t hashAlg, uint32_t *pPrivateModulus, uint32_t *pPrivateExponent,
                                uint32_t *pCipherText, uint32_t *pAdditionalInput, uint32_t additionalInputLenByte,
                                uint32_t *pDecryptedText, uint32_t *pDecryptedTextLenByte, LinkedListNode_t *pAdditionalInputLinkedList);

// MAES
Status_t BcmApi_Maes_OneTimeInit(MaesMode_t inChannelIpMode, MaesMode_t outChannelIpMode, MaesIvMode_t ivMode);
Status_t BcmApi_Maes_ResetShm(void);
Status_t BcmApi_Maes_SetLbaRange(uint32_t rangeId, uint64_t lbaStartAddress, uint64_t lbaCount);
Status_t BcmApi_Maes_SetRangeLock(uint32_t rangeId, RangeLock_t readLock, RangeLock_t writeLock);
Status_t BcmApi_Maes_SetRangeBypass(uint32_t rangeIndex, AesRangeBypass_t bypass);
Status_t BcmApi_Maes_SetRangeMek(uint32_t rangeId, uint32_t *pPassword, uint32_t passwordLenByte, uint32_t *pMekWrap, uint32_t *pKekWrap);
Status_t BcmApi_Maes_GetContextSize(uint32_t *pContextSizeByte, uint32_t *pContextNumBlock);
Status_t BcmApi_Maes_SaveContext(uint32_t blockId, uint32_t *pTimeStamp, uint32_t *pMaesContextWrap);
Status_t BcmApi_Maes_LoadContext(uint32_t blockId, uint32_t *pTimeStamp, uint32_t *pMaesContextWrap);
Status_t BcmApi_Maes_SetRlut(uint32_t namespaceIndex, uint32_t startRangeIndex, uint32_t rangeCount);
Status_t BcmApi_Maes_DumpRangeInfo(uint32_t rangeIndex, Range_Info_t *pRangeInfo);
Status_t BcmApi_Maes_DumpAesEngineRegInfo(Aes_Engine_Reg_Info_t *pAesEngineRegInfo);
Status_t BcmApi_Maes_SetRangeRecord(AesRangeRecordEnable_t rangeRecord, AesRangeRecordEnable_t globalRangeRecord);

// MRE
Status_t BcmApi_Mre_OneTimeInit(MaesIvMode_t ivMode);
Status_t BcmApi_Mre_EncryptWithRangeMek(void);
Status_t BcmApi_Mre_Zeroize(void);
