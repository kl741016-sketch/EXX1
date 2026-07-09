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
#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
//  Include
//-----------------------------------------------------------------------------
#include "ErrorCodes.h"
#include "HalEhsmCommon.h"
#include "EhsmMedia.h"
#include "HalEhsmMediaType.h"
//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

#define __ALIGNED(x)                     __attribute__((aligned(x)))
#define EHSM_DATA_ALIGN                   8   // DATA to be handled in eHSM should by 8 byte-aligned.

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------

// Key Management

/**
 *  @brief Generate Kek
 *
 *  @param[in]
 *                   rangeId
 *                   pPassword
 *                   passwordLenByte
 *                   pKekWrap
 */
Error_t HalEhsm_KeyManagementGenerateKek(uint32_t rangeId, uint32_t* pPassword, uint32_t passwordLenByte, uint32_t* pKekWrap);

/**
 *  @brief Rewrap Kek
 *
 *  @param[in]
 *                   rangeId
 *                   pOldPassword
 *                   oldPasswordLenByte
 *                   pNewPassword
 *                   newPasswordLenByte
 *                   pOldKekWrap
 *                   pNewKekWrap
 */
Error_t HalEhsm_KeyManagementRewrapKek(uint32_t rangeId, uint32_t* pOldPassword, uint32_t oldPasswordLenByte, uint32_t* pNewPassword, uint32_t newPasswordLenByte, uint32_t* pOldKekWrap, uint32_t* pNewKekWrap);

/**
 *  @brief Generate Mek
 *
 *  @param[in]
 *                   rangeId
 *                   pPassword
 *                   passwordLenByte
 *                   pKekWrap
 *                   pMekWrap
 */
Error_t HalEhsm_KeyManagementGenerateMek(uint32_t rangeId, uint32_t* pPassword, uint32_t passwordLenByte, uint32_t* pKekWrap, uint32_t* pMekWrap);

// Crypto
/**
 *  @brief Hmac Process
 *
 *  @param[in]
 *                   hashId
 *                   pKey
 *                   keyLengthinBytes
 *                   pMessage
 *                   messageLengthInBytes
 *                   pDigest
 */
Error_t HalEhsm_CryptoHmacProcess(HashAlg_t hashId, uint32_t* pKey, uint32_t keyLengthinBytes, uint32_t* pMessage, uint32_t messageLengthInBytes, uint32_t* pDigest);

/**
 *  @brief Hmac Verify
 *
 *  @param[in]
 *                   hashId
 *                   pKey
 *                   keyLengthinBytes
 *                   pMessage
 *                   messageLengthInBytes
 *                   pDigest
 */
Error_t HalEhsm_CryptoHmacVerify(HashAlg_t hashId, uint32_t* pKey, uint32_t keyLengthinBytes, uint32_t* pMessage, uint32_t messageLengthInBytes, const uint32_t* pDigest);

/**
 *  @brief Encrypt Data Buffer
 *
 *  @param[in]
 *                   pDataToEncrypt
 *                   dataLengthInBytes
 *                   pDataCiphertext
 */
Error_t HalEhsm_CryptoEncryptDataBuffer(uint32_t *pDataToEncrypt, uint32_t dataLengthInBytes, uint32_t *pDataCiphertext, uint32_t *pIv);

/**
 *  @brief Decrypt Data Buffer
 *
 *  @param[in]
 *                   pDataToDecrypt
 *                   dataLengthInBytes
 *                   pDataPlaintext
 */
 Error_t HalEhsm_CryptoDecryptDataBuffer(uint32_t *pDataToDecrypt, uint32_t dataLengthInBytes, uint32_t *pDataPlaintext, uint32_t *pIv);

/**
 *  @brief Generate Random Number
 *
 *  @param[in]
 *                   dataLengthInBytes
 *                   pOutputRngData
 */
Error_t HalEhsm_CryptoGenerateRandomNumber(uint32_t dataLengthInBytes, uint32_t* pOutputRngData);
/**
 *  @brief CryptoRsaOaepEncrypt
 *
 *  @param[in]
 *                   void
 */

Error_t HalEhsm_CryptoRsaOaepEncrypt(PkcsKeySel_t pkcsKeySel, HashAlg_t hashAlg, uint32_t *pPublicModulus, uint32_t *pPublicExponent,
                                        uint32_t *pMessage, uint32_t messageLenByte,
                                        uint32_t *pAdditionalInput, uint32_t additionalInputLenByte,
                                        uint32_t *pCipherText, LinkedListNode_t *pAdditionalInputLinkedList);
/**
 *  @brief CryptoRsaOaepDecrypt
 *
 *  @param[in]
 *                   void
 */
Error_t HalEhsm_CryptoRsaOaepDecrypt(PkcsKeySel_t pkcsKeySel, HashAlg_t hashAlg, uint32_t *pPrivateModulus, uint32_t *pPrivateExponent,
                                     uint32_t *pCipherText, uint32_t *pAdditionalInput, uint32_t additionalInputLenByte,
                                     uint32_t *pDecryptedText, uint32_t *pDecryptedTextLenByte, LinkedListNode_t *pAdditionalInputLinkedList);

// MAES

/**
 *  @brief Maes One Time Init
 *
 *  @param[in]
 *                   inChannelIpMode
 *                   outChannelIpMode
 *                   ivMode
 */
Error_t HalEhsm_MaesOneTimeInit(MaesMode_t inChannelIpMode, MaesMode_t outChannelIpMode, MaesIvMode_t ivMode);

/**
 *  @brief Maes Reset Shm
 *
 *  @param[in]
 *                   void
 */
Error_t HalEhsm_MaesResetShm(void);

/**
 *  @brief Maes Set Lba Range
 *
 *  @param[in]
 *                   rangeId
 *                   lbaStartAddress
 *                   lbaCount
 */
Error_t HalEhsm_MaesSetLbaRange(uint32_t rangeId, uint64_t lbaStartAddress, uint64_t lbaCount);

/**
 *  @brief Maes Set Range Lock
 *
 *  @param[in]
 *                   rangeId
 *                   readLock
 *                   writeLock
 */
Error_t HalEhsm_MaesSetRangeLock(uint32_t rangeId, RangeLock_t readLock, RangeLock_t writeLock);

/**
 *  @brief Maes_SetRangeBypas
 *
 *  @param[in]
 *                   void
 */
Error_t HalEhsm_Maes_SetRangeBypass(uint32_t rangeIndex, AesRangeBypass_t bypass);

/**
 *  @brief Maes Set Range Mek
 *
 *  @param[in]
 *                   rangeId
 *                   pPassword
 *                   passwordLenByte
 *                   pMekWrap
 *                   pKekWrap
 */

Error_t HalEhsm_MaesSetRangeMek(uint32_t rangeId, uint32_t* pPassword, uint32_t passwordLenByte, uint32_t* pMekWrap, uint32_t* pKekWrap);

/**
 *  @brief Maes Get Context Size
 *
 *  @param[in]
 *                   pContextSizeByte
 */
Error_t HalEhsm_MaesGetContextSize(uint32_t *pContextSizeByte, uint32_t *pContextNumBlock);

/**
 *  @brief Maes Save Context
 *
 *  @param[in]
 *                   pTimeStamp
 *                   pMaesContextWrap
 */
Error_t HalEhsm_MaesSaveContext(uint32_t blockId, uint32_t *pTimeStamp, uint32_t *pMaesContextWrap);

/**
 *  @brief Maes Load  Context
 *
 *  @param[in]
 *                   pTimeStamp
 *                   pMaesContextWrap
 */
Error_t HalEhsm_MaesLoadContext(uint32_t blockId, uint32_t *pTimeStamp, uint32_t *pMaesContextWrap);

/**
 *  @brief Maes Set Rlut
 *
 *  @param[in]
 *                   namespaceIndex
 *                   startRangeIndex
 *                   rangeCount
 */
Error_t HalEhsm_MaesSetRlut(uint32_t namespaceIndex, uint32_t startRangeIndex, uint32_t rangeCount);

/**
 *  @brief Maes configure rangeRecord and globalRangeRecord on the runtime
 *
 *  @param[in]
 *                   rangeRecord
 *                   globalRangeRecord
 */
Error_t HalEhsm_MaesSetRangeRecord(AesRangeRecordEnable_t rangeRecord, AesRangeRecordEnable_t globalRangeRecord);

// MRE

/**
 *  @brief Mre One Time Init
 *
 *  @param[in]
 *                   ivMode
 */
Error_t HalEhsm_MreOneTimeInit(MaesIvMode_t ivMode);

/**
 *  @brief Mre Encrypt With Range Mek
 */
Error_t HalEhsm_MreEncryptWithRangeMek();

/**
 *  @brief Mre Zeroize
 *
 *  @param[in]
 *                   void
 */
Error_t HalEhsm_MreZeroize(void);

// myself
Error_t HalEhsm_Maes_DumpRangeInfo(uint32_t rangeIndex, Range_Info_t *pRangeInfo);

Error_t HalEhsm_Maes_DumpAesEngineRegInfo(Aes_Engine_Reg_Info_t *pAesEngineRegInfo);

#ifdef  __cplusplus
}
#endif
