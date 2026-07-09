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
#include "HalEhsmIrom.h"
#include "ErrorCodes.h"
#include "HalEhsmIromWrapper.h"
#include "HalCpu.h"
#include "MemorySection.h"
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
//System Oriented
/*
Error_t HalEhsm_BcmReset(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_Reset())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmSelfTest(uint32_t engineList, uint32_t* pDma, uint32_t numWords)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_SelfTest(engineList, pDma, numWords))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmConfigureDma(uint32_t busWidth, uint32_t endian, uint32_t burstSize, uint32_t direction)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_ConfigureDma(busWidth, endian, burstSize, direction))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmGetVersionInfo(uint8_t* pVer)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_GetVersionInfo(pVer))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmSleep(uint32_t sleepMode)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_Sleep(sleepMode))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmResume(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_Resume())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}
*/
//Advanced Encryption Standard (AES)
DRAM_CODE Error_t HalEhsm_BcmAesZeroize(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_AesZeroize())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}
/*
Error_t HalEhsm_BcmAesLoadKey(AesKeySize_t sizeBit, uint32_t* pKey, uint32_t keySet, uint32_t endianSwap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_AesLoadKey(sizeBit, pKey, keySet, endianSwap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmAesLoadIv(uint32_t* pIv, uint32_t endianSwap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_AesLoadIv(pIv, endianSwap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmAesInit(AesOp_t direction, AesKeySize_t keyLenBit, AesMode_t aesMode, uint32_t endianSwap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_AesInit(direction, keyLenBit, aesMode, endianSwap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}
*/
DRAM_CODE Error_t HalEhsm_BcmAesProcess(uint32_t* pSrc, uint32_t* pDst, uint32_t dataLenByte, uint32_t isNew,
    uint32_t timeOut, LinkedListNode_t* pSrcLL, LinkedListNode_t* pDstLL)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_AesProcess(pSrc, pDst, dataLenByte, isNew,
        timeOut, pSrcLL, pDstLL))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}
/*
Error_t HalEhsm_BcmAesGcmInit(AesOp_t direction, uint32_t aadLenByte, uint32_t tagLenByte,
    uint32_t ivLenByte, uint32_t ivHi, uint32_t ivMi, uint32_t ivLo,
    uint32_t endianSwap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_AesGcmInit(direction, aadLenByte, tagLenByte,
        ivLenByte, ivHi, ivMi, ivLo, endianSwap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmAesKeyWrapEncryptProcess(uint32_t* pKey, uint32_t keyLenByte, uint32_t* pResult,
    uint32_t* pNewIv)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_AesKeyWrapEncryptProcess(pKey, keyLenByte, pResult, pNewIv))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmAesKeyWrapDecryptProcess(uint32_t* pWrappedKey, uint32_t keyLenByte, uint32_t* pResult,
    uint32_t* pNewIv)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_AesKeyWrapDecryptProcess(pWrappedKey, keyLenByte, pResult, pNewIv))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

//DES
Error_t HalEhsm_BcmDesZeroize(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_DesZeroize())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmDesLoadKey(uint32_t* pKey, uint32_t keySet)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_DesLoadKey(pKey, keySet))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmDesLoadIv(uint32_t* pIv)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_DesLoadIv(pIv))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmDesInit(uint32_t direction, uint32_t desMode, uint32_t engMode, uint32_t endianSwap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_DesInit(direction, desMode, engMode, endianSwap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmDesProcess(uint32_t* pSrc, uint32_t* pDst, uint32_t dataLenByte, uint32_t isFinal,
    LinkedListNode_t* pSrcLL, LinkedListNode_t* pDstLL)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_DesProcess(pSrc, pDst, dataLenByte, isFinal, pSrcLL, pDstLL))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

//HASH/HMAC
Error_t HalEhsm_BcmHashInit(HashAlg_t hashAlg, uint32_t endianSwap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_HashInit(hashAlg, endianSwap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmHashUpdate(uint32_t* pSrc, uint32_t dataLenByte, LinkedListNode_t* pSrcLL)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_HashUpdate(pSrc, dataLenByte, pSrcLL))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmHashFinal(uint32_t* pSrc, uint32_t* pDigest, uint32_t dataLenByte, LinkedListNode_t* pSrcLL)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_HashFinal(pSrc, pDigest, dataLenByte, pSrcLL))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmHashZeroize(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_HashZeroize())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmHashAllInOne(HashAlg_t hashAlg, uint32_t* pSrc, uint32_t dataLenByte, uint32_t endianSwap,
    uint32_t* pDigest, LinkedListNode_t* pSrcLL)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_HashAllInOne(hashAlg, pSrc, dataLenByte, endianSwap, pDigest, pSrcLL))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmHmacInit(HashAlg_t hashAlg, uint32_t endianSwap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_HmacInit(hashAlg, endianSwap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmHmacLoadKey(uint32_t keyLenByte, uint32_t* pKey, HashAlg_t hashAlg, uint32_t endianSwap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_HmacLoadKey(keyLenByte, pKey, hashAlg, endianSwap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmHmacUpdate(uint32_t* pSrc, uint32_t dataLenByte, LinkedListNode_t* pSrcLL)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_HmacUpdate(pSrc, dataLenByte, pSrcLL))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmHmacFinal(uint32_t* srcAdr, uint32_t* digestAdr, uint32_t dataLenByte, LinkedListNode_t* srcLLAdr)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_HmacFinal(srcAdr, digestAdr, dataLenByte, srcLLAdr))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmHmacZeroize(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_HmacZeroize())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmHmacAllInOne(HashAlg_t hashAlg, uint32_t* pKey, uint32_t keyLenByte, uint32_t* pSrc,
    uint32_t dataLenByte, uint32_t endianSwap, uint32_t* pDigest, LinkedListNode_t* pSrcLL)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_HmacAllInOne(hashAlg, pKey, keyLenByte, pSrc,
        dataLenByte, endianSwap, pDigest, pSrcLL))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmPbkdf(uint32_t* pPassword, uint32_t* pSalt, uint32_t passwordLenByte, uint32_t saltLenByte,
    uint32_t count, HashAlg_t hashAlg, uint32_t masterKeyLenByte, uint32_t* pMasterKey)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_Pbkdf(pPassword, pSalt, passwordLenByte, saltLenByte,
        count, hashAlg, masterKeyLenByte, pMasterKey))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}
*/
//Cryptography

DRAM_CODE uint32_t HalEhsm_BcmRsassaPssVerify(PkcsKeySel_t keySel, HashAlg_t hashAlg, uint32_t* pMod, uint32_t* pExp,
    DsaMsgMode_t msgMode, uint32_t* pMsg, uint32_t msgLenByte, uint32_t* pSig,
    LinkedListNode_t* pMsgLL)
{
    Error_t error = cEcNoError;
    Status_t status = 0;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);
    status = Bcm_RsassaPssVerify(keySel, hashAlg, pMod, pExp, msgMode, pMsg, msgLenByte, pSig, pMsgLL);
     
    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return status;
}
/*
Error_t HalEhsm_BcmRsassaPssSign(PkcsKeySel_t keySel, HashAlg_t hashAlg, uint32_t* pMod, uint32_t* pExp,
    uint32_t* pSalt, uint32_t saltLenByte, DsaMsgMode_t msgMode, uint32_t* pMsg,
    uint32_t msgLenByte, uint32_t* pSig, LinkedListNode_t* pMsgLL)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_RsassaPssSign(keySel, hashAlg, pMod, pExp,
        pSalt, saltLenByte, msgMode, pMsg, msgLenByte, pSig, pMsgLL))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmEcdsaVerify(EccScheme_t ecAlgo, uint32_t* pMsg, uint32_t msgLenByte, EccPoint_t* pVerifyKey,
    uint32_t* pDsaSigR, uint32_t* pDsaSigS, DsaMsgMode_t msgMode, LinkedListNode_t* pMsgLL)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_EcdsaVerify(ecAlgo, pMsg, msgLenByte, pVerifyKey,
        pDsaSigR, pDsaSigS, msgMode, pMsgLL))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmEcdsaSign(EccScheme_t ecAlgo, uint32_t* pMsg, uint32_t msgLenByte, uint32_t* pRandomK,
    uint32_t randomKWord, uint32_t* pSignKey, uint32_t* pDsaSigR, uint32_t* pDsaSigS,
    AmcSecureMode_t amcSecMode, DsaMsgMode_t msgMode, LinkedListNode_t* pMsgLL)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_EcdsaSign(ecAlgo, pMsg, msgLenByte, pRandomK,
        randomKWord, pSignKey, pDsaSigR, pDsaSigS, amcSecMode, msgMode, pMsgLL))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

//DRBG
Error_t HalEhsm_BcmGetEntropy(uint32_t* pOutput, uint32_t outputLenWord, EbgSample_t isRawSample)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_GetEntropy(pOutput, outputLenWord, isRawSample))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmDrbgUninstantiate(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_DrbgUninstantiate())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmDrbgInstantiate(AesKeySize_t keySizeBit, uint32_t* pEentropy, uint32_t* pPs, uint32_t* pNonce,
    DrbgMode_t flag, uint32_t entropyLenWord, uint32_t psLenWord, uint32_t nonceLenWord)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_DrbgInstantiate(keySizeBit, pEentropy, pPs, pNonce,
        flag, entropyLenWord, psLenWord, nonceLenWord))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmDrbgGenerate(uint32_t* pAi, uint32_t* pOutput, uint32_t outputLenWord, uint32_t flag,
    uint32_t* pEentropy, uint32_t aiLenWord, uint32_t entropyLenWord)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_DrbgGenerate(pAi, pOutput, outputLenWord, flag,
        pEentropy, aiLenWord, entropyLenWord))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmDrbgReseed(uint32_t* pAi, uint32_t* pEentropy, uint32_t aiLenWord, uint32_t entropyLenWord)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_DrbgReseed(pAi, pEentropy, aiLenWord, entropyLenWord))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmGenRanBits(uint32_t lengthBit, uint32_t* pRandomBits)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_GenRanBits(lengthBit, pRandomBits))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmAesKeyGen(AesKeySize_t keySizeBit, uint32_t* pOutput)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_AesKeyGen(keySizeBit, pOutput))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BcmHmacKeyGen(uint32_t keyLengthByte, uint32_t* pOutput)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_HmacKeyGen(keyLengthByte, pOutput))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

//One-Time Programmable Memory (OTP)
Error_t HalEhsm_SetOtpProgrammingDuration(uint32_t nanoSec, uint32_t kiloHz)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_SetOtpProgrammingDuration(nanoSec, kiloHz))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_LcsAdvance(LifeCycleState_t lcsRequest)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_LcsAdvance(lcsRequest))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_IromRkekProvision(KeyGenOption_t genMode, uint32_t* pRkek)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_RkekProvision(genMode, pRkek))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BootPortDisable(DisBootStrap_t disableBitMap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_BootPortDisable(disableBitMap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_IromSecureBootProvision(BootSecMode_t bootSecMode, DsaSchemeId_t dsaAlg, uint32_t tokenLenBit,
    DsaKeyTokenPair_t* pKak0Pair, DsaKeyTokenPair_t* pKak1Pair,
    DsaKeyTokenPair_t* pKak2Pair, DsaKeyTokenPair_t* pKak3Pair)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_SecureBootProvision(bootSecMode, dsaAlg, tokenLenBit,
        pKak0Pair, pKak1Pair, pKak2Pair, pKak3Pair))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_IromEncryptedBootProvision(BootSecMode_t bootSecMode, AesSchemeId_t aesAlg, uint32_t keyLenBit,
    L0FwAesKey_t* pL0FwAesKey0, L0FwAesKey_t* pL0FwAesKey1,
    L0FwAesKey_t* pL0FwAesKey2, L0FwAesKey_t* pL0FwAesKey3)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_EncryptedBootProvision(bootSecMode, aesAlg, keyLenBit,
        pL0FwAesKey0, pL0FwAesKey1, pL0FwAesKey2, pL0FwAesKey3))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_IromMeasuredBootProvision(BootSecMode_t bootSecMode, KeyGenOption_t genMode, uint32_t* pUds)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_MeasuredBootProvision(bootSecMode, genMode, pUds))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_DebugPortDisable(DisDebugPort_t port)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_DebugPortDisable(port))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_SecurityModeProvision(IromSecurityMode_t modeBitMap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_IromSecurityModeProvision(modeBitMap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_BootConfigProvision(uint32_t diable)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_IromBootConfigProvision(diable))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_EbgHealthTestCutoffValueProvisionn(uint32_t ebgAdaptiveTestCutoffValue,
    uint32_t ebgRepetitionTestCutoffValue)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_EbgHealthTestCutoffValueProvisionn(ebgAdaptiveTestCutoffValue,
        ebgRepetitionTestCutoffValue))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_IromOemBlockProvision(OemBlockId_t oemBlockId, uint32_t* pInput)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_OemBlockProvision(oemBlockId, pInput))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_OemBlockLock(OemBlockId_t oemBlockId)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_OemBlockLock(oemBlockId))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_OemBlockRead(OemBlockId_t oemBlockId, uint32_t* pOutput)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_OemBlockRead(oemBlockId, pOutput))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}
*/
//Boot-time Trust Computing Service

DRAM_CODE Error_t HalEhsm_SecureBootAuthentication(DsaSchemeId_t dsaAlg, KeyType_t keyType, DsaKeyTokenPair_t* pPubkey,
    DsaMsgMode_t verifyMode, uint32_t* pMsg, uint32_t msgLenByte,
    uint32_t* pSignature, LinkedListNode_t* pMsgLL)
{
    Error_t error = cEcNoError;
    Status_t status = 0;
    
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);
    status = Ehsm_SecureBootAuthentication(dsaAlg, keyType, pPubkey, verifyMode, pMsg, msgLenByte, pSignature, pMsgLL);
 
    if (cStatusSuccess != status)
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}
/*
Error_t HalEhsm_KeyManifestInstall(StoredManifestWithToken_t* pKeyManifest, uint32_t checksum)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_KeyManifestInstall(pKeyManifest, checksum))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_KeyManifestLock(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_KeyManifestLock())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_GetCmdPacketSize(AuthCmdId_t cmdId, uint32_t* pCmdPacketSizeWord)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_GetCmdPacketSize(cmdId, pCmdPacketSizeWord))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_GetChallenge(AuthCmdId_t cmdId, AuthCmdPackage_t* pChallenge)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_GetChallenge(cmdId, pChallenge))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_AuthCmd(DsaSchemeId_t schemeId, DsaKeyTokenPair_t* pPubkey,
    AuthCmdPackageWithHeader_t* pCmdPackage, uint32_t* pSignature)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_AuthCmd(schemeId, pPubkey, pCmdPackage, pSignature))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}
*/
DRAM_CODE Error_t HalEhsm_EncryptedBootLoadKey(AesSchemeId_t schemeId, KeyType_t keyType, uint32_t keyId,
    Token_t* pToken)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_EncryptedBootLoadKey(schemeId, keyType, keyId, pToken))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

DRAM_CODE Error_t HalEhsm_EncryptedBootInit(AesSchemeId_t schemeId, AesOp_t direction, uint32_t ivLenByte,
    uint32_t* pIv, uint32_t aadLenByte, uint32_t tagLenByte)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_EncryptedBootInit(schemeId, direction, ivLenByte,
        pIv, aadLenByte, tagLenByte))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

DRAM_CODE Error_t HalEhsm_EncryptedBootUnwrapKey(KeyType_t keyType, uint32_t keyId, Token_t* pToken,
    AesSchemeId_t schemeId, uint32_t* pIv, uint32_t* pWrappedKey)
{
    Error_t error = cEcNoError;
    Error_t state;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);
    state= Ehsm_EncryptedBootUnwrapKey(keyType, keyId, pToken, schemeId, pIv, pWrappedKey);
    
    if(state != cStatusSuccess)
    {
        error = state;
    }
    // if (cStatusSuccess != Ehsm_EncryptedBootUnwrapKey(keyType, keyId, pToken,
    //     schemeId, pIv, pWrappedKey))
    // {
    //     error = cEcError;
    // }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}
/*
Error_t HalEhsm_MeasuredBootLoadUds(MeasuredBootType_t bootType)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_MeasuredBootLoadUds(bootType))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_MeasuredBootLoadUdsLock(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_MeasuredBootLoadUdsLock())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_DiceInit(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_DiceInit())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_DiceUpdate(uint32_t* pMutableFw, uint32_t fwLenByte, LinkedListNode_t* pFwLL)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_DiceUpdate(pMutableFw, fwLenByte, pFwLL))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_DiceFinal(uint32_t* pMutableFw, uint32_t fwLenByte, uint32_t* pMeasurement,
    uint32_t* pCdi, LinkedListNode_t* pFwLL)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_DiceFinal(pMutableFw, fwLenByte, pMeasurement, pCdi, pFwLL))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

//Pie

Error_t HalEhsm_PieUnload(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_PieUnload())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_PieLock(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_PieLock())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_PieSecureLoad(DsaSchemeId_t schemeId, KeyType_t keyType, DsaKeyTokenPair_t* pPubkey,
    uint32_t* pPieImage, uint32_t pieImageLenByte, uint32_t* pSignature,
    LinkedListNode_t* pPieImageLL)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Bcm_PieSecureLoad(schemeId, keyType, pPubkey,
        pPieImage, pieImageLenByte, pSignature, pPieImageLL))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_PieImageParseAndLoad(uint32_t* pInputImage, uint32_t* pPubKeyBuf, uint32_t pubKeyBufSizeWord,
    uint32_t* pSignatureBuf, uint32_t signatureBufSizeWord)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != Ehsm_PieImageParseAndLoad(pInputImage, pPubKeyBuf, pubKeyBufSizeWord,
        pSignatureBuf, signatureBufSizeWord))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}
*/
