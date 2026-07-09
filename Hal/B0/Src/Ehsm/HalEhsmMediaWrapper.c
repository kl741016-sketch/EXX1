//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
//=============================================================================
//
//! @file SipIfHalEhsmIrom.c
//! @brief Description
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "HalEhsmMedia.h"
#include "ErrorCodes.h"
#include "HalEhsmMediaWrapper.h"
#include "HalCpu.h"
#include "Debug.h"

//-----------------------------------------------------------------------------
//  Compile options
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Interface functions:
//-----------------------------------------------------------------------------
// Key Management

Error_t HalEhsm_KeyManagementGenerateKek(uint32_t rangeId, uint32_t* pPassword, uint32_t passwordLenByte, uint32_t* pKekWrap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_KeyManagement_GenerateKek(rangeId, pPassword, passwordLenByte, pKekWrap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_KeyManagementRewrapKek(uint32_t rangeId, uint32_t* pOldPassword, uint32_t oldPasswordLenByte, uint32_t* pNewPassword,
    uint32_t newPasswordLenByte, uint32_t* pOldKekWrap, uint32_t* pNewKekWrap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_KeyManagement_RewrapKek(rangeId, pOldPassword, oldPasswordLenByte, pNewPassword,
        newPasswordLenByte, pOldKekWrap, pNewKekWrap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_KeyManagementGenerateMek(uint32_t rangeId, uint32_t* pPassword, uint32_t passwordLenByte, uint32_t* pKekWrap, uint32_t* pMekWrap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_KeyManagement_GenerateMek(rangeId, pPassword, passwordLenByte, pKekWrap, pMekWrap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

// Crypto
Error_t HalEhsm_CryptoHmacProcess(HashAlg_t hashId, uint32_t* pKey, uint32_t keyLengthinBytes, uint32_t* pMessage,
    uint32_t messageLengthInBytes, uint32_t* pDigest)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Crypto_HmacProcess(hashId, pKey, keyLengthinBytes, pMessage, messageLengthInBytes, pDigest))
    {
        error = cEcError;
    }
    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

static uint32_t HashDigestLengthWord(HashAlg_t hashId)
{
    uint32_t hLen=0;
    switch(hashId)
    {
        case cSha1  :
            hLen=5; //000
        break;
        case cSha224:
            hLen=7; //010
        break;
        case cSha256:
            hLen=8; //001
        break;
        case cSha384:
            hLen=12; //101
        break;
        case cSha512:
            hLen=16; //100
        break;
        default:
            hLen=0;
        break;
    }
    return(hLen);
}

Error_t HalEhsm_CryptoHmacVerify(HashAlg_t hashId, uint32_t* pKey, uint32_t keyLengthinBytes, uint32_t* pMessage,
                                                uint32_t messageLengthInBytes, const uint32_t* pDigest)
{
    __ALIGNED(EHSM_DATA_ALIGN) uint32_t bcmApiCalculateDigest[16] = {0};

    Error_t          error = cEcNoError;
    uint32_t digestLenWord = 0;
    uint32_t             i = 0;

    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);
    digestLenWord = HashDigestLengthWord(hashId);
    if(digestLenWord > 16)
    {
        error = cEcError;
    }
    else
    {
        if (cStatusSuccess != BcmApi_Crypto_HmacProcess(hashId, pKey, keyLengthinBytes, pMessage, messageLengthInBytes, bcmApiCalculateDigest))
        {
            error = cEcError;
        }
        else
        {
            //Verify HMAC digest
            for(i = 0;i < digestLenWord; i++)
            {
                if(bcmApiCalculateDigest[i] != pDigest[i])
                {
                    error = cEcError;
                    break;
                }
            }
        }
    }
    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_CryptoEncryptDataBuffer(uint32_t *pDataToEncrypt, uint32_t dataLengthInBytes, uint32_t *pDataCiphertext, uint32_t *pIv)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Crypto_EncryptDataBuffer(pDataToEncrypt, dataLengthInBytes, pDataCiphertext, pIv))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_CryptoDecryptDataBuffer(uint32_t *pDataToDecrypt, uint32_t dataLengthInBytes, uint32_t *pDataPlaintext, uint32_t *pIv)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Crypto_DecryptDataBuffer(pDataToDecrypt, dataLengthInBytes, pDataPlaintext, pIv))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_CryptoGenerateRandomNumber(uint32_t dataLengthInBytes, uint32_t* pOutputRngData)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Crypto_GenerateRandomNumber(dataLengthInBytes,pOutputRngData))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

// MAES

Error_t HalEhsm_MaesOneTimeInit(MaesMode_t inChannelIpMode, MaesMode_t outChannelIpMode, MaesIvMode_t ivMode)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Maes_OneTimeInit(inChannelIpMode, outChannelIpMode, ivMode))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_MaesResetShm(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Maes_ResetShm())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_MaesSetLbaRange(uint32_t rangeId, uint64_t lbaStartAddress, uint64_t lbaCount)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Maes_SetLbaRange(rangeId, lbaStartAddress, lbaCount))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_MaesSetRangeLock(uint32_t rangeId, RangeLock_t readLock, RangeLock_t writeLock)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Maes_SetRangeLock(rangeId, readLock, writeLock))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_MaesSetRangeMek(uint32_t rangeId, uint32_t* pPassword, uint32_t passwordLenByte, uint32_t* pMekWrap, uint32_t* pKekWrap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Maes_SetRangeMek(rangeId, pPassword, passwordLenByte, pMekWrap, pKekWrap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_MaesGetContextSize(uint32_t *pContextSizeByte, uint32_t *pContextNumBlock)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Maes_GetContextSize(pContextSizeByte, pContextNumBlock))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_MaesSaveContext(uint32_t blockId, uint32_t *pTimeStamp, uint32_t *pMaesContextWrap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Maes_SaveContext(blockId, pTimeStamp, pMaesContextWrap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_MaesLoadContext(uint32_t blockId, uint32_t *pTimeStamp, uint32_t *pMaesContextWrap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Maes_LoadContext(blockId, pTimeStamp, pMaesContextWrap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_MaesSetRlut(uint32_t namespaceIndex, uint32_t startRangeIndex, uint32_t rangeCount)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Maes_SetRlut(namespaceIndex, startRangeIndex, rangeCount))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_MaesSetRangeRecord(AesRangeRecordEnable_t rangeRecord, AesRangeRecordEnable_t globalRangeRecord)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Maes_SetRangeRecord(rangeRecord, globalRangeRecord))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

// MRE

Error_t HalEhsm_MreOneTimeInit(MaesIvMode_t ivMode)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Mre_OneTimeInit(ivMode))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_MreEncryptWithRangeMek()
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Mre_EncryptWithRangeMek())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_MreZeroize(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Mre_Zeroize())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_CryptoRsaOaepEncrypt(PkcsKeySel_t pkcsKeySel, HashAlg_t hashAlg, uint32_t *pPublicModulus, uint32_t *pPublicExponent,
                                    uint32_t *pMessage, uint32_t messageLenByte,
                                    uint32_t *pAdditionalInput, uint32_t additionalInputLenByte,
                                    uint32_t *pCipherText, LinkedListNode_t *pAdditionalInputLinkedList)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Crypto_RsaOaepEncrypt(pkcsKeySel, hashAlg, pPublicModulus, pPublicExponent,
                                                       pMessage, messageLenByte, pAdditionalInput, additionalInputLenByte,
                                                       pCipherText, pAdditionalInputLinkedList))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_CryptoRsaOaepDecrypt(PkcsKeySel_t pkcsKeySel, HashAlg_t hashAlg, uint32_t *pPrivateModulus, uint32_t *pPrivateExponent,
                                                 uint32_t *pCipherText, uint32_t *pAdditionalInput, uint32_t additionalInputLenByte,
                                                 uint32_t *pDecryptedText, uint32_t *pDecryptedTextLenByte, LinkedListNode_t *pAdditionalInputLinkedList)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != BcmApi_Crypto_RsaOaepDecrypt(pkcsKeySel, hashAlg, pPrivateModulus, pPrivateExponent,
                                                       pCipherText, pAdditionalInput, additionalInputLenByte,
                                                       pDecryptedText, pDecryptedTextLenByte, pAdditionalInputLinkedList))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_Maes_SetRangeBypass(uint32_t rangeIndex, AesRangeBypass_t bypass)
{
    Error_t error = cEcNoError;
    Status_t status = cStatusSuccess;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);
    status = BcmApi_Maes_SetRangeBypass(rangeIndex, bypass);
    D_PRINTF("BcmApi_Maes_SetRangeBypass status|%d\n", status);
    if (cStatusSuccess != status)
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

// myself
Error_t HalEhsm_Maes_DumpRangeInfo(uint32_t rangeIndex, Range_Info_t *pRangeInfo)
{
    Error_t error = cEcNoError;
    Status_t status = cStatusSuccess;

    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);
    status = BcmApi_Maes_DumpRangeInfo(rangeIndex, pRangeInfo);
    D_PRINTF("HalEhsm_Maes_DumpRangeInfo status|%d\n", status);
    if (cStatusSuccess != status)
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_Maes_DumpAesEngineRegInfo(Aes_Engine_Reg_Info_t *pAesEngineRegInfo)
{
    Error_t error = cEcNoError;
    Status_t status = cStatusSuccess;

    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);
    status = BcmApi_Maes_DumpAesEngineRegInfo(pAesEngineRegInfo);
    D_PRINTF("BcmApi_Maes_DumpAesEngineRegInfo status|%d\n", status);

    if (cStatusSuccess != status)
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}