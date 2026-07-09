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

// GET EROM version
Status_t BcmErom_GetEromVersionInfo( uint8_t* versionInfo, uint8_t* platformInfo, uint8_t* eromInfo );

// PBKDF
Status_t BcmErom_Pbkdf(uint32_t *pPassword, uint32_t *pSalt, uint32_t pwLenByte, uint32_t saltLenByte, uint32_t c, uint32_t hash_alg,
		uint32_t mkLenByte, uint32_t *pMk);

// Key Management
Status_t BcmErom_GenerateKek(uint32_t rangeId, uint32_t *pPassword, uint32_t passwordLenByte, uint32_t *pKekWrap);
Status_t BcmErom_RewrapKek(uint32_t rangeId, uint32_t *pOldPassword, uint32_t oldPasswordLenByte, uint32_t *pNewPassword,
		              uint32_t newPasswordLenByte, uint32_t *pOldKekWrap, uint32_t *pNewKekWrap);
Status_t BcmErom_GenerateMek(uint32_t rangeId, uint32_t *pPassword, uint32_t passwordLenByte, uint32_t *pKekWrap, uint32_t *pMekWrap);

// MAES
Status_t BcmErom_MaesOneTimeInit(MaesMode_t inChannelIpMode, MaesMode_t outChannelIpMode, MaesIvMode_t ivMode);
Status_t BcmErom_MaesResetShm(void);
Status_t BcmErom_MaesGetRangeWriteEnable(uint32_t range, AesWriteEnable_t* enable);
Status_t BcmErom_MaesSetRangeWriteEnable(uint32_t range, AesWriteEnable_t enable);
Status_t BcmErom_MaesGetRangeReadEnable(uint32_t range, AesReadEnable_t* enable);
Status_t BcmErom_MaesSetRangeReadEnable(uint32_t range, AesReadEnable_t enable);
Status_t BcmErom_MaesSetRangeBypass(uint32_t range, AesRangeBypass_t bypass);
Status_t BcmErom_MaesGetLbaRange(uint32_t range, uint32_t* lbaL, uint32_t* lbaH, uint32_t* lbaCountL, uint32_t* lbaCountH);
Status_t BcmErom_MaesSetLbaRange(uint32_t range, uint32_t lbaL, uint32_t lbaH, uint32_t lbaCountL, uint32_t lbaCountH);
Status_t BcmErom_MaesSetRangeMek(uint32_t rangeId, uint32_t *pPassword, uint32_t passwordLenByte, uint32_t *pMekWrap, uint32_t *pKekWrap);
Status_t BcmErom_Maes_GetContextSize(uint32_t *pContextSizeByte, uint32_t *pContextNumBlock);
Status_t BcmErom_MaesSaveContext(uint32_t blockId, uint32_t *pTimeStamp, uint32_t *pMaesContextWrap);
Status_t BcmErom_MaesLoadContext(uint32_t blockId, uint32_t *pTimeStamp, uint32_t *pMaesContextWrap);
Status_t BcmErom_MaesSetRlut(uint32_t namespaceIndex, uint32_t startRangeIndex, uint32_t rangeCount);
Status_t BcmErom_MaesDumpRangeInfo(uint32_t rangeIndex, Range_Info_t *pRangeInfo);
Status_t BcmErom_MaesDumpAesEngineRegInfo(Aes_Engine_Reg_Info_t *pAesEngineRegInfo);
Status_t BcmErom_MaesSetRangeRecord(AesRangeRecordEnable_t rangeRecord, AesRangeRecordEnable_t globalRangeRecord);

// MRE
Status_t BcmErom_MreOneTimeInit(MaesIvMode_t ivMode);
Status_t BcmErom_MrePrepareEncryptWithRangeMek(void);
Status_t BcmErom_MreZeroize(void);

// PKI
Status_t BcmErom_PkiGetPortAccessStatus(UartDebugPort_t *pUartDebugStatus, PortAccess_t *pUartPortStatus, PortAccess_t *pSocJtagStatus,
		                           PortAccess_t *pBcmJtagStatus, uint32_t *pNumChangesRemain);
Status_t BcmErom_PkiRequestChallenge(RequestType_t requestType, uint32_t *pChallenge);
Status_t BcmErom_PkiVerifyResponseToChallenge(RequestType_t requestType, uint32_t *pResponseToChallenge);

// RSA OAEP
Status_t BcmErom_RsaOaepEncrypt(PkcsKeySel_t pkcsKeySel, HashAlg_t hashAlg, uint32_t *pPublicModulus, uint32_t *pPublicExponent,
								uint32_t *pMessage, uint32_t messageLenByte,
								uint32_t *pAdditionalInput, uint32_t additionalInputLenByte,
								uint32_t *pCipherText, LinkedListNode_t *pAdditionalInputLinkedList);
Status_t BcmErom_RsaOaepDecrypt(PkcsKeySel_t pkcsKeySel, HashAlg_t hashAlg, uint32_t *pPrivateModulus, uint32_t *pPrivateExponent,
								uint32_t *pCipherText, uint32_t *pAdditionalInput, uint32_t additionalInputLenByte,
								uint32_t *pDecryptedText, uint32_t *pDecryptedTextLenByte, LinkedListNode_t *pAdditionalInputLinkedList);

// Unit Test Suite
Status_t Bcm_HmacTest(uint32_t padMode);
Status_t BcmApi_HmacTest(uint32_t padMode);
Status_t BcmApi_PbkdfTest(void);
Status_t BcmApi_KmTest(void);
Status_t BcmApi_ContextTest(void);
Status_t BcmApi_EncryptDataBufferTest(void);
Status_t BcmApi_RngTest(void);

