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
//! @brief BCM IROM API
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include
//-----------------------------------------------------------------------------

#include <stdint.h>
#include "HalEhsmCommon.h"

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

//System Oriented
Status_t Bcm_Reset(void);
Status_t Bcm_SelfTest(uint32_t engineList, uint32_t* pDma, uint32_t numWords);
Status_t Bcm_ConfigureDma(uint32_t busWidth, uint32_t endian, uint32_t burstSize, uint32_t direction);
Status_t Bcm_GetVersionInfo(uint8_t* pVer);
Status_t Bcm_PlatformGetVersionInfo(uint8_t* pVer);
Status_t Bcm_Sleep(uint32_t sleepMode);
Status_t Bcm_Resume(void);
Status_t Ehsm_IromReady(void);


//Advanced Encryption Standard (AES)
Status_t Bcm_AesZeroize(void);
Status_t Bcm_AesLoadKey(AesKeySize_t sizeBit, uint32_t* pKey, uint32_t keySet, uint32_t endianSwap);
Status_t Bcm_AesLoadIv(uint32_t* pIv, uint32_t endianSwap);
Status_t Bcm_AesInit(AesOp_t direction, AesKeySize_t keyLenBit, AesMode_t aesMode, 
                         uint32_t endianSwap);
Status_t Bcm_AesProcess(uint32_t* pSrc, uint32_t* pDst, uint32_t dataLenByte, uint32_t isNew,
                            uint32_t timeOut, uint32_t isFinal, LinkedListNode_t* pSrcLL, LinkedListNode_t* pDstLL);
Status_t Bcm_AesGcmInit(AesOp_t direction, uint32_t aadLenByte, uint32_t tagLenByte, 
                            uint32_t ivLenByte, uint32_t ivHi, uint32_t ivMi, uint32_t ivLo, 
                            uint32_t endianSwap);
Status_t Bcm_AesKeyWrapEncryptProcess(uint32_t* pKey, uint32_t keyLenByte, uint32_t* pResult,
                                          uint32_t* pNewIv);
Status_t Bcm_AesKeyWrapDecryptProcess(uint32_t* pWrappedKey, uint32_t keyLenByte, uint32_t* pResult,
                                          uint32_t* pNewIv);

//DES
Status_t Bcm_DesZeroize(void);
Status_t Bcm_DesLoadKey(uint32_t* pKey, uint32_t keySet);
Status_t Bcm_DesLoadIv(uint32_t* pIv);
Status_t Bcm_DesInit(uint32_t direction, uint32_t desMode, uint32_t engMode, uint32_t endianSwap);
Status_t Bcm_DesProcess(uint32_t* pSrc, uint32_t* pDst, uint32_t dataLenByte, uint32_t isFinal,
                            LinkedListNode_t* pSrcLL, LinkedListNode_t* pDstLL);

//HASH/HMAC
Status_t Bcm_HashInit(HashAlg_t hashAlg, uint32_t endianSwap);
Status_t Bcm_HashUpdate(uint32_t* pSrc, uint32_t dataLenByte, LinkedListNode_t* pSrcLL);
Status_t Bcm_HashFinal(uint32_t* pSrc, uint32_t* pDigest, uint32_t dataLenByte, LinkedListNode_t* pSrcLL);
Status_t Bcm_HashZeroize(void);
Status_t Bcm_HashAllInOne(HashAlg_t hashAlg, uint32_t* pSrc, uint32_t dataLenByte, uint32_t endianSwap,
                            uint32_t* pDigest, LinkedListNode_t* pSrcLL);
Status_t Bcm_HmacInit(HashAlg_t hashAlg, uint32_t endianSwap);
Status_t Bcm_HmacLoadKey(uint32_t keyLenByte, uint32_t* pKey, HashAlg_t hashAlg, uint32_t endianSwap);
Status_t Bcm_HmacUpdate(uint32_t* pSrc, uint32_t dataLenByte, LinkedListNode_t* pSrcLL);
Status_t Bcm_HmacFinal(uint32_t* srcAdr, uint32_t* digestAdr, uint32_t dataLenByte, LinkedListNode_t* srcLLAdr);
Status_t Bcm_HmacZeroize(void);
Status_t Bcm_HmacAllInOne(HashAlg_t hashAlg, uint32_t* pKey, uint32_t keyLenByte, uint32_t* pSrc,
                           uint32_t dataLenByte, uint32_t endianSwap, uint32_t* pDigest, LinkedListNode_t* pSrcLL);

Status_t Ehsm_Pbkdf(uint32_t* pPassword, uint32_t* pSalt, uint32_t passwordLenByte, uint32_t saltLenByte,
                    uint32_t count, HashAlg_t hashAlg, uint32_t masterKeyLenByte, uint32_t* pMasterKey);


//Cryptography
Status_t Bcm_RsassaPssVerify(PkcsKeySel_t keySel, HashAlg_t hashAlg, uint32_t* pMod, uint32_t* pExp, 
                                 DsaMsgMode_t msgMode, uint32_t* pMsg, uint32_t msgLenByte, uint32_t* pSig, 
                                 LinkedListNode_t* pMsgLL);
Status_t Bcm_RsassaPssSign(PkcsKeySel_t keySel, HashAlg_t hashAlg, uint32_t* pMod, uint32_t* pExp,
                               uint32_t* pSalt, uint32_t saltLenByte, DsaMsgMode_t msgMode, uint32_t* pMsg,
                               uint32_t msgLenByte, uint32_t* pSig, LinkedListNode_t* pMsgLL);
Status_t Bcm_EcdsaVerify(EccScheme_t ecAlgo, uint32_t* pMsg, uint32_t msgLenByte, EccPoint_t* pVerifyKey,
                             uint32_t* pDsaSigR, uint32_t* pDsaSigS, DsaMsgMode_t msgMode, LinkedListNode_t* pMsgLL);
Status_t Bcm_EcdsaSign(EccScheme_t ecAlgo, uint32_t* pMsg, uint32_t msgLenByte, uint32_t* pRandomK,
                             uint32_t randomKWord, uint32_t* pSignKey, uint32_t* pDsaSigR, uint32_t* pDsaSigS,
                             AmcSecureMode_t amcSecMode, DsaMsgMode_t msgMode, LinkedListNode_t* pMsgLL);


//DRBG
Status_t Bcm_GetEntropy(uint32_t* pOutput, uint32_t outputLenWord, EbgSample_t isRawSample);
Status_t Bcm_DrbgUninstantiate(void);
Status_t Bcm_DrbgInstantiate(AesKeySize_t keySizeBit, uint32_t* pEentropy, uint32_t* pPs, uint32_t* pNonce, 
                                 DrbgMode_t flag, uint32_t entropyLenWord, uint32_t psLenWord, uint32_t nonceLenWord);
Status_t Bcm_DrbgGenerate(uint32_t* pAi, uint32_t* pOutput, uint32_t outputLenWord, uint32_t flag,
                              uint32_t* pEentropy, uint32_t aiLenWord, uint32_t entropyLenWord);
Status_t Bcm_DrbgReseed(uint32_t* pAi, uint32_t* pEentropy, uint32_t aiLenWord, uint32_t entropyLenWord);
Status_t Bcm_GenRanBits(uint32_t lengthBit, uint32_t* pRandomBits);
Status_t Bcm_AesKeyGen(AesKeySize_t keySizeBit, uint32_t* pOutput);
Status_t Bcm_HmacKeyGen(uint32_t keyLengthByte, uint32_t* pOutput);


//One-Time Programmable Memory (OTP)
Status_t Ehsm_SetOtpProgrammingDuration(uint32_t nanoSec, uint32_t kiloHz);
Status_t Ehsm_LcsAdvance(LifeCycleState_t lcsRequest);
Status_t Ehsm_RkekProvision(KeyGenOption_t genMode, uint32_t* pRkek);
Status_t Ehsm_BootPortDisable(DisBootStrap_t disableBitMap);

Status_t Ehsm_SecureBootProvision(BootSecMode_t bootSecMode, DsaSchemeId_t dsaAlg, uint32_t tokenLenBit, 
                                  DsaKeyTokenPair_t* pKak0Pair, DsaKeyTokenPair_t* pKak1Pair, 
                                  DsaKeyTokenPair_t* pKak2Pair, DsaKeyTokenPair_t* pKak3Pair);
Status_t Ehsm_EncryptedBootProvision(BootSecMode_t bootSecMode, AesSchemeId_t aesAlg, uint32_t keyLenBit, 
                                  L0FwAesKey_t* pL0FwAesKey0, L0FwAesKey_t* pL0FwAesKey1, 
                                  L0FwAesKey_t* pL0FwAesKey2, L0FwAesKey_t* pL0FwAesKey3);
Status_t Ehsm_MeasuredBootProvision(BootSecMode_t bootSecMode, KeyGenOption_t genMode, uint32_t* pUds);

Status_t Ehsm_DebugPortDisable(DisDebugPort_t port);
Status_t Ehsm_IromSecurityModeProvision(IromSecurityMode_t modeBitMap);
Status_t Ehsm_IromBootConfigProvision(uint32_t diable);
Status_t Ehsm_EbgHealthTestCutoffValueProvisionn(uint32_t ebgAdaptiveTestCutoffValue, 
                                                 uint32_t ebgRepetitionTestCutoffValue);

Status_t Ehsm_OemBlockProvision(OemBlockId_t oemBlockId, uint32_t* pInput);
Status_t Ehsm_OemBlockLock(OemBlockId_t oemBlockId);
Status_t Ehsm_OemBlockRead(OemBlockId_t oemBlockId, uint32_t* pOutput);
Status_t Ehsm_OtpWrite(OTP_t otpFieldId, uint32_t* pInput);
Status_t Ehsm_OtpRead(OTP_t otpFieldId, uint32_t* pOutput);
Status_t Ehsm_SetDeviceIdKeySize(uint32_t require_384bit_key);


//Boot-time Trust Computing Service
Status_t Ehsm_SecureBootAuthentication(DsaSchemeId_t dsaAlg, KeyType_t keyType, DsaKeyTokenPair_t* pPubkey,
                                       DsaMsgMode_t verifyMode, uint32_t* pMsg, uint32_t msgLenByte,
                                       uint32_t* pSignature, LinkedListNode_t* pMsgLL);
Status_t Ehsm_KeyManifestInstall(StoredManifestWithToken_t* pKeyManifest, uint32_t checksum);
Status_t Ehsm_KeyManifestLock(void);
Status_t Ehsm_GetCmdPacketSize(AuthCmdId_t cmdId, uint32_t *pCmdPacketSizeWord);
Status_t Ehsm_GetChallenge(AuthCmdId_t cmdId, AuthCmdPackage_t *pChallenge);
Status_t Ehsm_AuthCmd(DsaSchemeId_t schemeId, DsaKeyTokenPair_t* pPubkey, 
                      AuthCmdPackageWithHeader_t* pCmdPackage, uint32_t* pSignature);
Status_t Ehsm_EncryptedBootLoadKey(AesSchemeId_t schemeId, KeyType_t keyType, uint32_t keyId,
                                   Token_t* pToken);
Status_t Ehsm_EncryptedBootInit(AesSchemeId_t schemeId, AesOp_t direction, uint32_t ivLenByte,
                                uint32_t* pIv, uint32_t aadLenByte, uint32_t tagLenByte);
Status_t Ehsm_EncryptedBootUnwrapKey(KeyType_t keyType, uint32_t keyId, Token_t* pToken, 
                                     AesSchemeId_t schemeId, uint32_t* pIv, uint32_t* pWrappedKey);
Status_t Ehsm_MeasuredBootLoadUds(MeasuredBootType_t bootType);
Status_t Ehsm_MeasuredBootLoadUdsLock(void);
Status_t Ehsm_GetMeasurementDigests(uint32_t* pMeasurementDigests, uint32_t numMeasurementDigests);
Status_t Ehsm_DiceInit(void);
Status_t Ehsm_DiceUpdate(uint32_t* pMutableFw, uint32_t fwLenByte, LinkedListNode_t* pFwLL);
Status_t Ehsm_DiceFinal(uint32_t* pMutableFw, uint32_t fwLenByte, uint32_t* pMeasurement,
                        uint32_t* pCdi, LinkedListNode_t* pFwLL);

//Pie
Status_t Bcm_PieUnload(void);
Status_t Bcm_PieLock(void);
Status_t Bcm_PieSecureLoad(DsaSchemeId_t schemeId, KeyType_t keyType, DsaKeyTokenPair_t* pPubkey,
                               uint32_t* pPieImage, uint32_t pieImageLenByte, uint32_t* pSignature,
                               LinkedListNode_t* pPieImageLL);
Status_t Ehsm_PieImageParseAndLoad(uint32_t* pInputImage, uint32_t* pPubKeyBuf, uint32_t pubKeyBufSizeWord,
									uint32_t* pSignatureBuf, uint32_t signatureBufSizeWord);
