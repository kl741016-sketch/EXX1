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

// #include "Typedef.h"
#include "Security.h"
#if eHSM == 64
#include "eHSM_64.h"
#else
#include "eHSM_32.h"
#endif

#define EHSM_NUM_ARGS 16 // 0..15
#define EHSM_DIRECTION_DECRYPTION         1
#define EHSM_OUTPUT_LINKED_LIST_SIZE        5

#define KEYDATA_BUFF_SIZE   (32 + EHSM_BYTE_ALIGN)
#define TOKEN_BUFF_SIZE     (64 + EHSM_BYTE_ALIGN)
#define IV_BUFF_SIZE        ((UNWRAP_KEY_IV_LEN / 8) + EHSM_BYTE_ALIGN)
#define ADD_BUFF_SIZE       (16 + EHSM_BYTE_ALIGN)
#define DS_BUFF_SIZE        512                                                                                         // to fit ECDSA_P521_SHA512
#define KEYINFO_BUFF_SIZE   (sizeof(DSA_KEY_TOKEN_PAIR) + (2 * (512 - sizeof(UINT32_T))) + (64 - sizeof(UINT32_T)))     // to fit RSA_4K
#define BAD_KEY_ID           0xFFFFFFFF
#define MEASUREMENT_MAX_SIZE        ((512 / 8) + EHSM_BYTE_ALIGN) // Up to SHA 512

#define EHSM_SHADOW_REG_STATUS_OFFSET    0x100
#define EHSM_SEC_VER_REG_OFFSET          0x124
#define EHSM_SHADOW_REGS_VALID_BIT       1
#define EHSM_LOADER_FW_MASK              0x0000000F

typedef enum _KEY_TYPE
{
    KAK = 0,
    CSK = 1
} KEY_TYPE;

typedef enum _PRIMITIVE
{
    BCM_AES_PROCESS                     = 14,
    BCM_HASH_INIT                       = 18,
    BCM_HASH_ZERORIZE                   = 19,
    BCM_HASH_UPDATE                     = 20,
    BCM_HASH_FINAL                      = 21,
    EHSM_ENCRYPTED_BOOT_LOAD_KEY        = 530,
    EHSM_ENCRYPTED_BOOT_INIT            = 531,
    EHSM_ENCRYPTED_BOOT_UNWRAP_KEY      = 532,
    EHSM_DICE_INIT                      = 542,
    EHSM_DICE_FINAL                     = 544,
    EHSM_SECURE_BOOT_AUTHENTICATION     = 550,
    EHSM_PIE_SECURE_LOAD                = 551,
    EHSM_PIE_UNLOAD                     = 552,
    EHSM_PIE_LOAD_LOCK                  = 559,
    EHSM_HASH_ALL_IN_ONE                = 574
} PRIMITIVE;

typedef enum _DSA_SCHEME_ID
{
    DSA_SCHEME_UNPROVISIONED = 0,
    PKCS_PSS_SHA256_2K = 1,
    PKCS_PSS_SHA256_3K = 2,
    PKCS_PSS_SHA256_4K = 3,
    // deliberately leaving one space for possible future use
    ECDSA_P256_SHA256 = 5,
    ECDSA_P384_SHA384 = 6,
    ECDSA_P521_SHA512 = 7,
    DSA_NOT_SUPPORTED = 0xffffffff, // define this enum type as 32-bit, otherwise stored in memory as 8-bit
} DSA_SCHEME_ID;

typedef enum _DICE_SCHEME_ID
{
    DICE_SCHEME_UNPROVISIONED       = 0,
    DICE_HMAC_SHA2_256                      = 1,
    DICE_HMAC_SHA2_384                      = 2,
    DICE_HMAC_SHA2_512                      = 3,
    DICE_HMAC_SHA3_256                      = 4,
    DICE_HMAC_SHA3_384                      = 5,
    DICE_HMAC_SHA3_512                      = 6,
} DICE_SCHEME_ID;

typedef enum _AES_SCHEME_ID
{
    AES_SCHEME_UNPROVISIONED    = 0,
    AES_CBC_128                 = 1,
    AES_CBC_192                 = 2,
    AES_CBC_256                 = 3,
    AES_CTR_128                 = 4,
    AES_CTR_192                 = 5,
    AES_CTR_256                 = 6,
    AES_GCM_128                 = 7,
    AES_GCM_192                 = 8,
    AES_GCM_256                 = 9,
} AES_SCHEME_ID;

typedef enum _DSA_VERIFY_MODE
{
    VERIFY_OVER_MESSAGE,
    VERIFY_OVER_HASH_DIGEST,
} DSA_VERIFY_MODE;

// Key ID bit field definition
typedef union
{
    UINT32_T all;
    struct
    {
        UINT32_T csk_id : 24; // Customer signing key ID.  Used for keys in the key manifest
        UINT32_T kc_id : 7;   // Key container ID.  Used for keys in the OTP
        UINT32_T AorS : 1;    // Asymmetric or Symmetric.  Used by tooling to assign keys with
                              // the same KC_ID a unique identifier
    } s;
} eHSM_KeyBitFields;
#define EHSM_BAD_KEY_VALUE 0xFFFFFFFF

typedef struct _PKCS_KEY
{
    UINT32_T key_lenBit;
    UINT32_T mod[1]; //attn: the actual array length is decided by key_lenBit
    UINT32_T exp[1]; //attn: the actual array length is decided by key_lenBit
} PKCS_KEY;

typedef struct _EC_PUB_KEY
{
    UINT32_T key_lenBit;
    UINT32_T pt_X[1]; //attn: the actual array length is decided by key_lenBit
    UINT32_T pt_Y[1]; //attn: the actual array length is decided by key_lenBit
} EC_PUB_KEY;

typedef struct _TOKEN
{
    UINT32_T token_lenBit;
    UINT32_T tokenVal[1]; //attn: the actual array length is decided by token_lenBit
} TOKEN;

typedef struct _DSA_KEY_TOKEN_PAIR
{
    UINT32_T keyID;
    UINT32_T token_lenBit;
    DSA_SCHEME_ID dsa_scheme;

    union
    {
        PKCS_KEY pkcs_pubKey;
        EC_PUB_KEY ec_pubKey;
    } asym_key;

    TOKEN token;
} DSA_KEY_TOKEN_PAIR, *PTR_DSA_KEY_TOKEN_PAIR;

// Struct for eHSM primitive setup
typedef struct
{
    UINT32_T args[EHSM_NUM_ARGS];
    UINT32_T opcode;
    UINT32_T rtn_status;
    UINT32_T rtn_parameters[EHSM_NUM_ARGS];
} EHSM_COMMAND;

void eHSM_ClearCommand();
void eHSM_PrepareRSAKeyData(AuthMesgParams *pParams, DSA_KEY_TOKEN_PAIR *pKeybuff);
void eHSM_PrepareECDSAKeyData(AuthMesgParams *pParams, DSA_KEY_TOKEN_PAIR *pKeybuff);

UINT32_T eHSM_IsAligned(UINT32_T addr);
UINT32_T GetMeasurementSize(DICE_SCHEME_ID schemeId);
UINT32_T eHSM_ExtractKeyID(UINT32_T keyId, KEY_TYPE keyType);
UINT32_T GetMeasurement(UINT8_T *pImage, UINT32_T imageLen, UINT8_T *pCDI, DICE_SCHEME_ID schemeId);
UINT32_T eHSM_GetAES_SchemeId(UINT32_T keyBitLen, UINT32_T KeySubTypeId, AES_SCHEME_ID *pSchemeId);
UINT32_T SHA_MessageDigestAllinOne(UINT8_T* pSrcMessageIn, UINT32_T SrcMessageByteLen, UINT8_T* pMsgDigestOut, HASH_ALGORITHM_T HashAlgId, UINT32_T endian_swap);
UINT32_T vsm_fm_helper(AuthMesgParams *pParams, DSA_KEY_TOKEN_PAIR** ppKeyInfo, UINT32_T *pDsSize);
UINT32_T eHSM_GetAsymmetric_KeySize_Bytes(KEY_ALGORITHM_T algorithm, UINT32_T packedbitlength);

UINT32_T eHSM_DICE_Init(DICE_SCHEME_ID schemeId);
UINT32_T eHSM_DICE_Final(UINT8_T *pImage, UINT32_T imageLen, UINT8_T *pCDI, DICE_SCHEME_ID schemeId);
UINT32_T eHSM_EncryptedBoot_Init(DecryptMesgParams *pParams);
UINT32_T eHSM_EncryptedBoot_LoadKey(DecryptMesgParams *pParams);
UINT32_T eHSM_EncryptedBoot_Process(DecryptMesgParams *pParams);
UINT32_T eHSM_Hash_Final(UINT8_T *pSrcMessageIn, UINT8_T *pMsgDigestOut, UINT32_T SrcMessageByteLen, HASH_ALGORITHM_T HashAlgId);
UINT32_T eHSM_Hash_AllinOne(UINT8_T *pSrcMessageIn, UINT8_T *pMsgDigestOut, UINT32_T SrcMessageByteLen, UINT32_T HashAlg, UINT32_T endian_swap);
UINT32_T eHSM_PIE_Unload(void);
UINT32_T eHSM_LockSecurityExtension(void);
UINT32_T eHSM_VerifyLoaderFirmwareVersion(UINT32_T fwLoaderVersion);
UINT32_T eHSM_VerifyMainFirmwareVersion(UINT32_T fwMainVersion);

UINT32_T Lib_UnwrapKey(UnwrapKeyDesc *pUnwrapDesc);
UINT32_T Lib_DecryptMessage(DecryptMesgParams *pParams);
UINT32_T Lib_VerifyScatteredMessage(AuthMesgParams *pParams);
UINT32_T Lib_FirmwareAuthorize(AuthMesgParams *pParams);
UINT32_T Lib_SHA_MessageDigest(UINT8_T* pSrcMessageIn, UINT32_T SrcMessageByteLen, UINT8_T* pMsgDigestOut, HASH_ALGORITHM_T HashAlgId);

KEY_TYPE eHSM_GetKeyType(UINT32_T keyId);
DSA_SCHEME_ID eHSM_GetAsymmetric_SchemeId(KEY_ALGORITHM_T keyAlgId, UINT32_T packedKeyBitLen, UINT32_T *pDsSize);
