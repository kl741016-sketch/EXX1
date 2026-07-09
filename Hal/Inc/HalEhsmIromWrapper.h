//=============================================================================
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

// BCM controll

/**
 *  @brief Bcm Reset
 *
 *  @param[in]
 *                   void
 */
//Error_t HalEhsm_BcmReset(void);

/**
 *  @brief Bcm Self Test
 *
 *  @param[in]
 *                   engineList
 *                   pDma
 *                   numWords
 */
//Error_t HalEhsm_BcmSelfTest(uint32_t engineList, uint32_t* pDma, uint32_t numWords);

/**
 *  @brief Bcm Configure Dma
 *
 *  @param[in]
 *                   busWidth
 *                   endian
 *                   burstSize
 *                   direction
 */
//Error_t HalEhsm_BcmConfigureDma(uint32_t busWidth, uint32_t endian, uint32_t burstSize, uint32_t direction);

/**
 *  @brief Bcm Get Version Info
 *
 *  @param[in]
 *                   pVer
 */
Error_t HalEhsm_BcmGetVersionInfo(uint8_t* pVer);

/**
 *  @brief Bcm Sleep
 *
 *  @param[in]
 *                   sleepMode
 */
//Error_t HalEhsm_BcmSleep(uint32_t sleepMode);

/**
 *  @brief Bcm Resume
 *
 *  @param[in]
 *                   void
 */
//Error_t HalEhsm_BcmResume(void);

//Advanced Encryption Standard (AES)

/**
 *  @brief Bcm Resume
 *
 *  @param[in]
 *                   void
 */
Error_t HalEhsm_BcmAesZeroize(void);

/**
 *  @brief Bcm Aes Load Key
 *
 *  @param[in]
 *                   sizeBit
 *                   pKey
 *                   keySet
 *                   endianSwap
 */
Error_t HalEhsm_BcmAesLoadKey(AesKeySize_t sizeBit, uint32_t* pKey, uint32_t keySet, uint32_t endianSwap);

/**
 *  @brief Bcm Aes Load Iv
 *
 *  @param[in]
 *                   pIv
 *                   endianSwap
 */
Error_t HalEhsm_BcmAesLoadIv(uint32_t* pIv, uint32_t endianSwap);

/**
 *  @brief Bcm Aes Init
 *
 *  @param[in]
 *                   direction
 *                   keyLenBit
 *                   aesMode
 *                   endianSwap
 */
Error_t HalEhsm_BcmAesInit(AesOp_t direction, AesKeySize_t keyLenBit, AesMode_t aesMode, uint32_t endianSwap);

/**
 *  @brief Bcm Aes Process
 *
 *  @param[in]
 *                   pSrc
 *                   pDst
 *                   dataLenByte
 *                   isNew
 *                   timeOut
 *                   pSrcLL
 *                   pDstLL
 */
Error_t HalEhsm_BcmAesProcess(uint32_t* pSrc, uint32_t* pDst, uint32_t dataLenByte, uint32_t isNew,
                            uint32_t timeOut, uint32_t isFinal, LinkedListNode_t* pSrcLL, LinkedListNode_t* pDstLL);

/**
 *  @brief Bcm Aes Gcm Init
 *
 *  @param[in]
 *                   direction
 *                   aadLenByte
 *                   tagLenByte
 *                   ivLenByte
 *                   ivHi
 *                   ivMi
 *                   ivLo
 *                   endianSwap
 */
Error_t HalEhsm_BcmAesGcmInit(AesOp_t direction, uint32_t aadLenByte, uint32_t tagLenByte,
                                       uint32_t ivLenByte, uint32_t ivHi, uint32_t ivMi, uint32_t ivLo,
                                       uint32_t endianSwap);

/**
 *  @brief Bcm Aes Key Wrap Encrypt Process
 *
 *  @param[in]
 *                   pKey
 *                   keyLenByte
 *                   pResult
 *                   pNewIv
 */
Error_t HalEhsm_BcmAesKeyWrapEncryptProcess(uint32_t* pKey, uint32_t keyLenByte, uint32_t* pResult, uint32_t* pNewIv);

/**
 *  @brief Bcm Aes Key Wrap Decrypt Process
 *
 *  @param[in]
 *                   pWrappedKey
 *                   keyLenByte
 *                   pResult
 *                   pNewIv
 */
Error_t HalEhsm_BcmAesKeyWrapDecryptProcess(uint32_t* pWrappedKey, uint32_t keyLenByte, uint32_t* pResult, uint32_t* pNewIv);

//DES

/**
 *  @brief Bcm Des Zeroize
 *
 *  @param[in]
 *                   void
 */
//Error_t HalEhsm_BcmDesZeroize(void);

/**
 *  @brief Bcm Des Load Key
 *
 *  @param[in]
 *                   pKey
 *                   keySet
 */
//Error_t HalEhsm_BcmDesLoadKey(uint32_t* pKey, uint32_t keySet);

/**
 *  @brief Bcm Des Load Iv
 *
 *  @param[in]
 *                   pIv
 */
//Error_t HalEhsm_BcmDesLoadIv(uint32_t* pIv);

/**
 *  @brief Bcm Des Init
 *
 *  @param[in]
 *                   direction
 *                   desMode
 *                   engMode
 *                   endianSwap
 */
//Error_t HalEhsm_BcmDesInit(uint32_t direction, uint32_t desMode, uint32_t engMode, uint32_t endianSwap);

/**
 *  @brief Bcm Des Process
 *
 *  @param[in]
 *                   pSrc
 *                   pDst
 *                   dataLenByte
 *                   isFinal
 *                   pSrcLL
 *                   pDstLL
 */
//Error_t HalEhsm_BcmDesProcess(uint32_t* pSrc, uint32_t* pDst, uint32_t dataLenByte, uint32_t isFinal, LinkedListNode_t* pSrcLL, LinkedListNode_t* pDstLL);

//HASH/HMAC

/**
 *  @brief Bcm Hash Init
 *
 *  @param[in]
 *                   hashAlg
 *                   endianSwap
 */
Error_t HalEhsm_BcmHashInit(HashAlg_t hashAlg, uint32_t endianSwap);

/**
 *  @brief Bcm Hash Update
 *
 *  @param[in]
 *                   pSrc
 *                   dataLenByte
 *                   pSrcLL
 */
Error_t HalEhsm_BcmHashUpdate(uint32_t* pSrc, uint32_t dataLenByte, LinkedListNode_t* pSrcLL);

/**
 *  @brief Bcm Hash Final
 *
 *  @param[in]
 *                   pSrc
 *                   pDigest
 *                   dataLenByte
 *                   pSrcLL
 */
Error_t HalEhsm_BcmHashFinal(uint32_t* pSrc, uint32_t* pDigest, uint32_t dataLenByte, LinkedListNode_t* pSrcLL);

/**
 *  @brief Bcm Hash Zeroize
 *
 *  @param[in]
 *                   void
 */
Error_t HalEhsm_BcmHashZeroize(void);

/**
 *  @brief Bcm Hash All In One
 *
 *  @param[in]
 *                   void
 */
Error_t HalEhsm_BcmHashAllInOne(HashAlg_t hashAlg, uint32_t* pSrc, uint32_t dataLenByte, uint32_t endianSwap, uint32_t* pDigest, LinkedListNode_t* pSrcLL);

/**
 *  @brief Bcm Hmac Init
 *
 *  @param[in]
 *                   hashAlg
 *                   endianSwap
 */
Error_t HalEhsm_BcmHmacInit(HashAlg_t hashAlg, uint32_t endianSwap);

/**
 *  @brief Bcm Hmac Load Key
 *
 *  @param[in]
 *                   keyLenByte
 *                   pKey
 *                   hashAlg
 *                   endianSwap
 */
Error_t HalEhsm_BcmHmacLoadKey(uint32_t keyLenByte, uint32_t* pKey, HashAlg_t hashAlg, uint32_t endianSwap);

/**
 *  @brief Bcm Hmac Update
 *
 *  @param[in]
 *                   pSrc
 *                   dataLenByte
 *                   pSrcLL
 */
//Error_t HalEhsm_BcmHmacUpdate(uint32_t* pSrc, uint32_t dataLenByte, LinkedListNode_t* pSrcLL);

/**
 *  @brief Bcm Hmac Final
 *
 *  @param[in]
 *                   srcAdr
 *                   digestAdr
 *                   dataLenByte
 *                   srcLLAdr
 */
Error_t HalEhsm_BcmHmacFinal(uint32_t* srcAdr, uint32_t* digestAdr, uint32_t dataLenByte, LinkedListNode_t* srcLLAdr);

/**
 *  @brief Bcm Hmac Zeroize
 *
 *  @param[in]
 *                   void
 */
Error_t HalEhsm_BcmHmacZeroize(void);

/**
 *  @brief Bcm Hmac All In One
 *
 *  @param[in]
 *                   hashAlg
 *                   pKey
 *                   keyLenByte
 *                   pSrc
 *                   dataLenByte
 *                   endianSwap
 *                   pDigest
 *                   pSrcLL
 */
Error_t HalEhsm_BcmHmacAllInOne(HashAlg_t hashAlg, uint32_t* pKey, uint32_t keyLenByte, uint32_t* pSrc,
                                            uint32_t dataLenByte, uint32_t endianSwap, uint32_t* pDigest, LinkedListNode_t* pSrcLL);

/**
 *  @brief Bcm Pbk df
 *
 *  @param[in]
 *                   pPassword
 *                   pSalt
 *                   passwordLenByte
 *                   saltLenByte
 *                   count
 *                   hashAlg
 *                   masterKeyLenByte
 *                   pMasterKey
 */
//Error_t HalEhsm_BcmPbkdf(uint32_t* pPassword, uint32_t* pSalt, uint32_t passwordLenByte, uint32_t saltLenByte,
//                                   uint32_t count, HashAlg_t hashAlg, uint32_t masterKeyLenByte, uint32_t* pMasterKey);

//Cryptography

/**
 *  @brief Bcm Rsassa Pss Verify
 *
 *  @param[in]
 *                   keySel
 *                   hashAlg
 *                   pMod
 *                   pExp
 *                   msgMode
 *                   pMsg
 *                   msgLenByte
 *                   pSig
 *                   pMsgLL
 */
Error_t HalEhsm_BcmRsassaPssVerify(PkcsKeySel_t keySel, HashAlg_t hashAlg, uint32_t* pMod, uint32_t* pExp,
                                DsaMsgMode_t msgMode, uint32_t* pMsg, uint32_t msgLenByte, uint32_t* pSig, LinkedListNode_t* pMsgLL);

/**
 *  @brief Bcm Rsassa Pss Sign
 *
 *  @param[in]
 *                   keySel
 *                   hashAlg
 *                   pMod
 *                   pExp
 *                   pSalt
 *                   saltLenByte
 *                   msgMode
 *                   pMsg
 *                   msgLenByte
 *                   pSig
 *                   pMsgLL
 */
/*
Error_t HalEhsm_BcmRsassaPssSign(PkcsKeySel_t keySel, HashAlg_t hashAlg, uint32_t* pMod, uint32_t* pExp,
                             uint32_t* pSalt, uint32_t saltLenByte, DsaMsgMode_t msgMode, uint32_t* pMsg,
                              uint32_t msgLenByte, uint32_t* pSig, LinkedListNode_t* pMsgLL);
*/

/**
 *  @brief Bcm Ecdsa Verify
 *
 *  @param[in]
 *                   ecAlgo
 *                   pMsg
 *                   msgLenByte
 *                   pVerifyKey
 *                   pDsaSigR
 *                   spDsaSigS
 *                   msgMode
 *                   pMsgLL
 */
//Error_t HalEhsm_BcmEcdsaVerify(EccScheme_t ecAlgo, uint32_t* pMsg, uint32_t msgLenByte, EccPoint_t* pVerifyKey,
//                            uint32_t* pDsaSigR, uint32_t* pDsaSigS, DsaMsgMode_t msgMode, LinkedListNode_t* pMsgLL);

/**
 *  @brief Bcm Ecdsa Sign
 *
 *  @param[in]
 *                   ecAlgo
 *                   pMsg
 *                   msgLenByte
 *                   pRandomK
 *                   randomKWord
 *                   pSignKey
 *                   pDsaSigR
 *                   pDsaSigS
 *                   amcSecMode
 *                   pMsgLL
 *                   pMsgLL
 */
//Error_t HalEhsm_BcmEcdsaSign(EccScheme_t ecAlgo, uint32_t* pMsg, uint32_t msgLenByte, uint32_t* pRandomK,
//                          uint32_t randomKWord, uint32_t* pSignKey, uint32_t* pDsaSigR, uint32_t* pDsaSigS,
//                          AmcSecureMode_t amcSecMode, DsaMsgMode_t msgMode, LinkedListNode_t* pMsgLL);

//DRBG

/**
 *  @brief Bcm Get Entropy
 *
 *  @param[in]
 *                   pOutput
 *                   outputLenWord
 *                   isRawSample
 */
Error_t HalEhsm_BcmGetEntropy(uint32_t* pOutput, uint32_t outputLenWord, EbgSample_t isRawSample);

/**
 *  @brief Bcm Drbg Uninstantiate
 *
 *  @param[in]
 *                   void
 */
//Error_t HalEhsm_BcmDrbgUninstantiate(void);

/**
 *  @brief Bcm Drbg Instantiate
 *
 *  @param[in]
 *                   keySizeBit
 *                   pEentropy
 *                   pPs
 *                   pNonce
 *                   flag
 *                   entropyLenWord
 *                   psLenWord
 *                   nonceLenWord
 */
Error_t HalEhsm_BcmDrbgInstantiate(AesKeySize_t keySizeBit, uint32_t* pEentropy, uint32_t* pPs, uint32_t* pNonce,
                                DrbgMode_t flag, uint32_t entropyLenWord, uint32_t psLenWord, uint32_t nonceLenWord);

/**
 *  @brief Bcm Drbg Generate
 *
 *  @param[in]
 *                   pAi
 *                   pOutput
 *                   outputLenWord
 *                   flag
 *                   pEentropy
 *                   aiLenWord
 *                   entropyLenWord
 */
Error_t HalEhsm_BcmDrbgGenerate(uint32_t* pAi, uint32_t* pOutput, uint32_t outputLenWord, uint32_t flag,
                             uint32_t* pEentropy, uint32_t aiLenWord, uint32_t entropyLenWord);

/**
 *  @brief Bcm Drbg Reseed
 *
 *  @param[in]
 *                   pAi
 *                   pEentropy
 *                   aiLenWord
 *                   entropyLenWord
 */
//Error_t HalEhsm_BcmDrbgReseed(uint32_t* pAi, uint32_t* pEentropy, uint32_t aiLenWord, uint32_t entropyLenWord);

/**
 *  @brief Bcm Gen Ran Bits
 *
 *  @param[in]
 *                   lengthBit
 *                   pRandomBits
 */
Error_t HalEhsm_BcmGenRanBits(uint32_t lengthBit, uint32_t* pRandomBits);

/**
 *  @brief Bcm Aes Key Gen
 *
 *  @param[in]
 *                   keySizeBit
 *                   pOutput
 */
Error_t HalEhsm_BcmAesKeyGen(AesKeySize_t keySizeBit, uint32_t* pOutput);

/**
 *  @brief Bcm Hmac Key Gen
 *
 *  @param[in]
 *                   keyLengthByte
 *                   pOutput
 */
//Error_t HalEhsm_BcmHmacKeyGen(uint32_t keyLengthByte, uint32_t* pOutput);

//One-Time Programmable Memory (OTP)

/**
 *  @brief Set Otp Programming Duration
 *
 *  @param[in]
 *                   nanoSec
 *                   kiloHz
 */
//Error_t HalEhsm_SetOtpProgrammingDuration(uint32_t nanoSec, uint32_t kiloHz);

/**
 *  @brief Lcs Advance
 *
 *  @param[in]
 *                   lcsRequest
 */
Error_t HalEhsm_LcsAdvance(LifeCycleState_t lcsRequest);

/**
 *  @brief Rkek Provision
 *
 *  @param[in]
 *                   genMode
 *                   pRkek
 */
Error_t HalEhsm_RkekProvision(KeyGenOption_t genMode, uint32_t* pRkek);

/**
 *  @brief Boot Port Disable
 *
 *  @param[in]
 *                   disableBitMap
 */
//Error_t HalEhsm_BootPortDisable(DisBootStrap_t disableBitMap);

/**
 *  @brief Secure Boot Provision
 *
 *  @param[in]
 *                   bootSecMode
 *                   dsaAlg
 *                   tokenLenBit
 *                   pKak0Pair
 *                   pKak1Pair
 *                   pKak2Pair
 *                   pKak3Pair
 */
Error_t HalEhsm_SecureBootProvision(BootSecMode_t bootSecMode, DsaSchemeId_t dsaAlg, uint32_t tokenLenBit,
                                            DsaKeyTokenPair_t* pKak0Pair, DsaKeyTokenPair_t* pKak1Pair,
                                           DsaKeyTokenPair_t* pKak2Pair, DsaKeyTokenPair_t* pKak3Pair);

/**
 *  @brief Encrypted Boot Provision
 *
 *  @param[in]
 *                   bootSecMode
 *                   aesAlg
 *                   keyLenBit
 *                   pL0FwAesKey0
 *                   pL0FwAesKey1
 *                   pL0FwAesKey2
 *                   pL0FwAesKey3
 */
Error_t HalEhsm_EncryptedBootProvision(BootSecMode_t bootSecMode, AesSchemeId_t aesAlg, uint32_t keyLenBit,
                                                L0FwAesKey_t* pL0FwAesKey0, L0FwAesKey_t* pL0FwAesKey1,
                                                L0FwAesKey_t* pL0FwAesKey2, L0FwAesKey_t* pL0FwAesKey3);

/**
 *  @brief Measured Boot Provision
 *
 *  @param[in]
 *                   bootSecMode
 *                   genMode
 *                   pUds
 */
//Error_t HalEhsm_MeasuredBootProvision(BootSecMode_t bootSecMode, KeyGenOption_t genMode, uint32_t* pUds);

/**
 *  @brief Debug Port Disable
 *
 *  @param[in]
 *                   port
 */
//Error_t HalEhsm_DebugPortDisable(DisDebugPort_t port);

/**
 *  @brief Irom Security Mode Provision
 *
 *  @param[in]
 *                   modeBitMap
 */
//Error_t HalEhsm_IromSecurityModeProvision(IromSecurityMode_t modeBitMap);

/**
 *  @brief Irom Boot Config Provision
 *
 *  @param[in]
 *                   diable
 */
//Error_t HalEhsm_IromBootConfigProvision(uint32_t diable);

/**
 *  @brief Ebg Health Test Cut-off Value Provisionn
 *
 *  @param[in]
 *                   ebgAdaptiveTestCutoffValue
 *                   ebgRepetitionTestCutoffValue
 */
//Error_t HalEhsm_EbgHealthTestCutoffValueProvisionn(uint32_t ebgAdaptiveTestCutoffValue, uint32_t ebgRepetitionTestCutoffValue);

/**
 *  @brief Oem Block Provision
 *
 *  @param[in]
 *                   oemBlockId
 *                   pInput
 */
Error_t HalEhsm_OemBlockProvision(OemBlockId_t oemBlockId, uint32_t* pInput);

/**
 *  @brief Oem Block Lock
 *
 *  @param[in]
 *                   oemBlockId
 */
Error_t HalEhsm_OemBlockLock(OemBlockId_t oemBlockId);

/**
 *  @brief Oem Block Read
 *
 *  @param[in]
 *                   oemBlockId
 *                   pOutput
 */
Error_t HalEhsm_OemBlockRead(OemBlockId_t oemBlockId, uint32_t* pOutput);

//Boot-time Trust Computing Service

/**
 *  @brief Secure Boot Authentication
 *
 *  @param[in]
 *                   dsaAlg
 *                   keyType
 *                   pPubkey
 *                   verifyMode
 *                   pMsg
 *                   msgLenByte
 *                   pSignature
 *                   pMsgLL
 */
Error_t HalEhsm_SecureBootAuthentication(DsaSchemeId_t dsaAlg, KeyType_t keyType, DsaKeyTokenPair_t* pPubkey,
                                                 DsaMsgMode_t verifyMode, uint32_t* pMsg, uint32_t msgLenByte,
                                                  uint32_t* pSignature, LinkedListNode_t* pMsgLL);

/**
 *  @brief Key Manifest Install
 *
 *  @param[in]
 *                   pKeyManifest
 *                   checksum
 */
//Error_t HalEhsm_KeyManifestInstall(StoredManifestWithToken_t* pKeyManifest, uint32_t checksum);

/**
 *  @brief Key Manifest Lock
 *
 *  @param[in]
 *                   void
 */
//Error_t HalEhsm_KeyManifestLock(void);

/**
 *  @brief Get Cmd Packet Size
 *
 *  @param[in]
 *                   cmdId
 *                   pCmdPacketSizeWord
 */
//Error_t HalEhsm_GetCmdPacketSize(AuthCmdId_t cmdId, uint32_t* pCmdPacketSizeWord);

/**
 *  @brief Get Challenge
 *
 *  @param[in]
 *                   cmdId
 *                   pChallenge
 */
//Error_t HalEhsm_GetChallenge(AuthCmdId_t cmdId, AuthCmdPackage_t* pChallenge);

/**
 *  @brief Auth Cmd
 *
 *  @param[in]
 *                   schemeId
 *                   pPubkey
 *                   pCmdPackage
 *                   pSignature
 */
//Error_t HalEhsm_AuthCmd(DsaSchemeId_t schemeId, DsaKeyTokenPair_t* pPubkey, AuthCmdPackageWithHeader_t* pCmdPackage, uint32_t* pSignature);

/**
 *  @brief Encrypted Boot Load Key
 *
 *  @param[in]
 *                   schemeId
 *                   keyType
 *                   keyId
 *                   pToken
 */
Error_t HalEhsm_EncryptedBootLoadKey(AesSchemeId_t schemeId, KeyType_t keyType, uint32_t keyId, Token_t* pToken);

/**
 *  @brief Encrypted Boot Init
 *
 *  @param[in]
 *                   schemeId
 *                   direction
 *                   ivLenByte
 *                   pIv
 *                   aadLenByte
 *                   tagLenByte
 */
Error_t HalEhsm_EncryptedBootInit(AesSchemeId_t schemeId, AesOp_t direction, uint32_t ivLenByte, uint32_t* pIv, uint32_t aadLenByte, uint32_t tagLenByte);

/**
 *  @brief Encrypted Boot Unwrap Key
 *
 *  @param[in]
 *                   keyType
 *                   skeyId
 *                   pToken
 *                   schemeId
 *                   pIv
 *                   pWrappedKey
 */
Error_t HalEhsm_EncryptedBootUnwrapKey(KeyType_t keyType, uint32_t keyId, Token_t* pToken, AesSchemeId_t schemeId, uint32_t* pIv, uint32_t* pWrappedKey);

/**
 *  @brief Measured BootLoad Uds
 *
 *  @param[in]
 *                   bootType
 */
//Error_t HalEhsm_MeasuredBootLoadUds(MeasuredBootType_t bootType);

/**
 *  @brief Measured BootLoad Uds Lock
 *
 *  @param[in]
 *                   void
 */
//Error_t HalEhsm_MeasuredBootLoadUdsLock(void);

/**
 *  @brief Dice Init
 *
 *  @param[in]
 *                   void
 */
//Error_t HalEhsm_DiceInit(void);

/**
 *  @brief Dice Update
 *
 *  @param[in]
 *                   pMutableFw
 *                   fwLenByte
 *                   pFwLL
 */
//Error_t HalEhsm_DiceUpdate(uint32_t* pMutableFw, uint32_t fwLenByte, LinkedListNode_t* pFwLL);

/**
 *  @brief Dice Final
 *
 *  @param[in]
 *                   pMutableFw
 *                   fwLenByte
 *                   pMeasurement
 *                   pCdi
 *                   pFwLL
 */
//Error_t HalEhsm_DiceFinal(uint32_t* pMutableFw, uint32_t fwLenByte, uint32_t* pMeasurement, uint32_t* pCdi, LinkedListNode_t* pFwLL);

//Pie

/**
 *  @brief Pie Unload
 *
 *  @param[in]
 *                   void
 */
//Error_t HalEhsm_PieUnload(void);

/**
 *  @brief Pie Lock
 *
 *  @param[in]
 *                   void
 */
//Error_t HalEhsm_PieLock(void);

/**
 *  @brief Pie Secure Load
 *
 *  @param[in]
 *                   schemeId
 *                   keyType
 *                   pPubkey
 *                   pPieImage
 *                   pieImageLenByte
 *                   pSignature
 *                   pPieImageLL
 */
//Error_t HalEhsm_PieSecureLoad(DsaSchemeId_t schemeId, KeyType_t keyType, DsaKeyTokenPair_t* pPubkey,
//                                        uint32_t* pPieImage, uint32_t pieImageLenByte, uint32_t* pSignature, LinkedListNode_t* pPieImageLL);

/**
 *  @brief Pie Image Parse And Load
 *
 *  @param[in]
 *                   pInputImage
 *                   pPubKeyBuf
 *                   pubKeyBufSizeWord
 *                   pSignatureBuf
 *                   signatureBufSizeWord
 */
Status_t HalEhsm_PieImageParseAndLoad(uint32_t* pInputImage, uint32_t* pPubKeyBuf, uint32_t pubKeyBufSizeWord, uint32_t* pSignatureBuf, uint32_t signatureBufSizeWord);

#ifdef  __cplusplus
}
#endif
