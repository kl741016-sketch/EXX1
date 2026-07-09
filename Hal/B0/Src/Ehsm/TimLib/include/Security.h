//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

#ifndef __SECURITY_H__
#define __SECURITY_H__

#include "TIM.h"
// #include "Typedef.h"


typedef enum
{
    CSUM32 = 4,
    HASH_ALG_SHA160 = 20,
    HASH_ALG_SHA256 = 32,
    HASH_ALG_SHA384 = 48,
    HASH_ALG_SHA512 = 64
} HASH_ALGORITHM_T;

// New types from TIMv4
typedef enum
{
    AES_ALG = 0,
    RSA_ALG = 1,
    ECDSA_ALG = 2,
} KEY_ALGORITHM_T;

typedef enum
{
    AES_ECB      = 0,
    AES_CBC      = 1,
    AES_CTR      = 2,
    AES_XTS      = 3,
    AES_KEY_WRAP = 4,
    AES_CFB      = 5,
    AES_OFB      = 6,
    AES_GCM      = 7,
    AES_CCM      = 8,  //not used, but a placeholder
    AES_BCC      = 9,  //not used, but a placeholder
    AES_NIST_CS2 = 10  //was 5, then 9 - deprecated
} KEY_AES_SUBTYPE_T;

// We need to 4-byte and 8-byte align a ECDSA 521 key
#define ECC_521_ACTUAL_SIZE_IN_BITS 544

// The length of the IV for the unwrap operation is hard coded to 128 bits in eHSM
// at the moment
#define UNWRAP_KEY_IV_LEN      128
#define WRAP_KEY_IV_LEN        64

// Unwrap key descriptor.  Contains the parameters needed to make the
// UnwrapKey() security API call.
typedef struct {
    UINT32_T KeyID; // Key ID from key block or KAK ID
    UINT32_T KeySize; // Key size in bits
    UINT32_T KeySubTypeID; // Subtype of overall algorithm such as AES mode
    UINT32_T TokenSize; // Size of token in bytes
    UINT8_T *pIVData; // Pointer to buffer with IV data for unwrap operation
    UINT8_T *pKey; // Pointer to buffer with key data of length KeySize >> 3
    UINT8_T *pToken; // Pointer to buffer with token data of length TokenSize
} UnwrapKeyDesc;

// Struct of information to pass to functions that verify a digital signature
// for one or multiple images
typedef struct
{
    UINT8_T **pSrcMessageIn;     // Array of pointers of the beginning of the images to verify
    UINT32_T *SrcMessageByteLen; // Array of image lengths
    UINT32_T numImages;             // Number of images to verify
    HASH_ALGORITHM_T hashAlgId;     // Hash algorithm used in signature algoritm
    KEY_ALGORITHM_T keyAlgId;     // Signature algorithm used (RSA, ECDSA, etc.)
    UINT16_T KeySubTypeID;         // Subtype with a specific algorithm such as PKCS 1.5 or 2.2
    UINT32_T keyId;
    UINT8_T *pPackedKey;      // Actual key data
    UINT32_T packedKeyBitLen; // How long the key data is in bits
    UINT8_T *pDSIn;              // Pointer to the digital signature data
    UINT_T TokenSize;          // How large is the token for this digital signature
    UINT8_T *pToken;          // Pointer to token data
    UINT8_T TwoFactor;          // Use two factor verification?
    UINT_T lockPIE;              // Execute the lock PIE (iROM extension) call just before we transfer control
} AuthMesgParams;

// Struct of information to pass to Decrypt message to decrypt an image with
// a encryption information header (EIH)
typedef struct {
    UINT8_T *pinBuffer; // Pointer to the start of the encrypted data including
                        // the Encryption Information Header (EIH)
    UINT32_T ivBytes; // Length of Initial Vector (IV) bytes
    UINT32_T aadBytes; // Length of Additional Authenticated Data (AAD)
    UINT32_T msgBytes; // Size of encrypted data without EIH
    UINT32_T tagBytes; // Length of AES-GCM tag
    KEY_ALGORITHM_T keyAlgId; // Encryption key type, currently just AES
    UINT16_T KeySubTypeID; // Further subtype of the private encryption
    UINT8_T *pkey; // Pointer to the actual key data
    UINT32_T keyId; // key ID from TIM block
    UINT32_T keyBitLen; // Key length in bits
    UINT8_T *poutBuffer; // Output buffer of the unencrypted data
    UINT8_T *pIV; // Pointer to input IV buffer
    UINT32_T outBufferBytes; // Size of uncrypted data plus IV and AAD data
    UINT32_T TokenSize; // How large is the token for this key
    UINT8_T* pToken; // Pointer to token data
    UINT8_T *pMIH; // Pointer to a buffer to copy the MIH to.  NULL is a hint to
                   // the security library to not separate out the MIH during
                   // decryption
} DecryptMesgParams;

// Convenient place holder for private key data no matter which block type it
// comes from
typedef struct {
    uint32_t keyID;
    uint32_t keySizeBits;
    uint16_t keyAlgorithmID;
    uint16_t keySubTypeID;
    uint8_t *pKeyData;
    uint32_t TokenSize;
    uint8_t *pToken;
} DecryptKeyParams;

#endif //__SECURITY_H__
