//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

#ifndef __TIM_H__
#define __TIM_H__

#include <stdint.h>
#include <stddef.h>

//Define the size of local buffer for TIM
#define TIM_LOCAL_BUFFER_SIZE            (sizeof(TIMHEADER_T))

//defines
#define TIM_HEADER_STRUCT_ID            0x54494D48
#define TIM_ENCRYPTED_HEADER_ID         0x45494853
#define TIM_MEASURED_HEADER_ID          0x4D424844
#define TIM_HEADER_OPCODE               0x0001
#define TIM_DIGITAL_SIGNATURE           0x0006
#define TIM_INS_BLK                     0x000E
#define    MAX_IMAGES                   0x10
#define TIM_MAX_IMAGE_SIZE              (16 * 1024)
// Bit 30 of the key id tells us if we can skip looking for a key ID
#define    TIM_SKIP_CHECK_ID_MASK       0x40000000
// Not a hard error but a hint to the caller
#define TIM_LOAD_NEW_TIM                0xFFF8

//Errors
#define EIH_FORMAT_ERROR                0x000B

typedef enum
{
    TIM_NOT_LOADED              = 0,
    TIM_LOAD_SUCCESSFUL         = 1,
    TIM_VERIFY_SUCCESSFUL       = 2,
    TIM_PROCESS_SUCCESSFUL      = 3
} TIM_STATUS_T;

typedef union {
    uint32_t all;
    struct {
        uint32_t fw_minor_version : 10;
        uint32_t fw_major_version : 10;
        uint32_t loader_security_version : 6;
        uint32_t firmware_security_version : 6;
    } b;
} TIM_SOFWARE_PROT_VER_T;

//TIM structure Typedefs
typedef struct __attribute__((packed))
{
    uint32_t     StructID;        // An ASCII signature of 4 characters
    uint16_t     Opcode;          // The Opcode that the BootROM will use.
    uint16_t     StructSize;      // The structure size in bytes
} TIMBLOCKHDR_T, *pTIMBLOCKHDR_T;

// 0x1
typedef struct
{
   TIMBLOCKHDR_T  Hdr;
   uint32_t    Trusted;
   uint32_t    SignedTimSize;
   uint32_t    UnsignedTimSize;
   uint32_t    UniqueID;
   uint64_t    LoadAddress;
   uint32_t    Flags; //PST use
   uint32_t    SoftwareProtVer;
   uint32_t    NumBlocks;
   uint32_t    CheckSum32;
} TIMHEADER_T, *pTIMHEADER_T;

// 0x2
typedef struct
{
   TIMBLOCKHDR_T  Hdr;
   uint32_t    ImageIndex;
   uint32_t    MediaType;
   uint32_t    Partition;
   uint32_t    ImageLength;
   uint64_t    FlashAddress;
   uint64_t    LoadAddress;
} LOADIMAGE_T;

// 0x3
typedef struct
{
   TIMBLOCKHDR_T  Hdr;
   uint32_t    ImageIndex;
   uint32_t    HashAlgorithm;
   uint8_t     pHashData[1];
} HASHIMAGE_T;

//0x4
typedef struct
{
   TIMBLOCKHDR_T Hdr;
   uint32_t   KeyID;
   uint32_t   HashAlgorithmID;
   uint32_t   NumOfImages;
   uint8_t    pPackedData[1];    // Covers Image list and the Digital Signature in that order.
} DIGITALSIGNATUREIMAGE_S;

// 0x5
typedef struct
{
   TIMBLOCKHDR_T  Hdr;
   uint32_t    ImageIndex;
   uint32_t    KeyID;
} DECRYPTIMAGE_S;

// 0x6
typedef struct
{
   TIMBLOCKHDR_T Hdr;
   uint32_t   KeyID;
   uint32_t   HashAlgorithmID;
   uint32_t   TokenSize;
   uint8_t    pPackedData[1];        // Includes: Token, Public Key components, digital signature.
} DIGITALSIGNATURE_T;

// 0x7
typedef struct
{
   TIMBLOCKHDR_T  Hdr;
   uint32_t    MediaType;
   uint32_t    Partition;
   uint64_t    MediaAddress;
} LOADTIM_S;

// 0x8
typedef struct
{
   TIMBLOCKHDR_T  Hdr;
} LOADPACKEDTIM_S;

// 0xA
typedef struct
{
   TIMBLOCKHDR_T Hdr;
   uint32_t   KeyID;
   uint16_t   KeyAlgorithmID;
   uint16_t   KeySubTypeID;
   uint32_t   HashAlgorithmID;
   uint32_t      KeySize;
   uint8_t      Key[1];
} KEY_T;

//0xC
typedef struct
{
   TIMBLOCKHDR_T  Hdr;
   uint64_t    CoreID;
   uint64_t    StartAddress;
} CORECONTROL_T;

//0xD
typedef struct
{
    TIMBLOCKHDR_T  Hdr;
    uint64_t destAddress;
} TR_KEY_MANIFEST_T;

//0x12
typedef struct
{
    uint32_t keyID;
    uint8_t hash[32];
} KEY_HASH_S;

typedef struct
{
    TIMBLOCKHDR_T Hdr;
    uint32_t manifestID;
    uint32_t noOfKeys;
    KEY_HASH_S keyHash[1];
} KEY_MANIFEST_S;

//0x13
typedef struct
{
    TIMBLOCKHDR_T Hdr;
    uint64_t UUID;
    uint32_t LCS;
} JTAGCONTROL_T;

// 0x15
typedef struct
{
   LOADIMAGE_T LoadImage_T;
   uint64_t    OffsetToKey;
} LOADCOMPOUNDIMAGE_T;

// 0x16
// Not a TIM operation. Encrypted images have this block prepended to them
typedef struct
{
    TIMBLOCKHDR_T  Hdr;
    uint32_t encImgSize;
    uint32_t IV_Size;
    uint32_t AAD_Size;
} EIH_S;

// 0x18 - HashXIP_Image
typedef struct
{
    TIMBLOCKHDR_T Hdr;
     uint32_t   KeyID;
     uint32_t   HashAlgorithmID;
     uint64_t   address;
     uint32_t   size;
     uint8_t    hash[1];
} HASH_XIP_IMAGE_T;

// 0x19 - VerifyCompoundImage Block
typedef struct
{
    TIMBLOCKHDR_T Hdr;
    uint32_t      ImageIndex;
} VERIFYCOMPOUNDIMAGE_T;

//0x1A - LoadLinkedEncTIM
typedef struct
{
    TIMBLOCKHDR_T  hdr;
    uint32_t   KeyID;
} LOAD_LINKED_ENC_TIM_T;

//0x1B - LoadEncTIM
typedef struct
{
    TIMBLOCKHDR_T  hdr;
    uint32_t    KeyID;
    uint32_t    MediaType;
    uint32_t    Partition;
    uint64_t    MediaAddress;
} LOAD_ENC_TIM_T;

// Same as VerifyCompundImage except for the last argument
typedef struct
{
    TIMBLOCKHDR_T     Hdr;
    uint32_t          ImageIndex;
    uint32_t          patchErom;
} VERIFYEROMIMAGE_T;

//0x1D verifypieimage
typedef struct
{
    TIMBLOCKHDR_T     Hdr;
    uint32_t          ImageIndex;
    uint32_t          lockPIE;
} VERIFYPIEIMAGE_T;
//
// 0x1e/30
//
// Encrypted Image Header with SchemeID
typedef struct  __attribute__((packed))
{
    TIMBLOCKHDR_T hdr;
    uint32_t EncryptedImageSize;
    uint16_t KeyAlgorithmID;
    uint16_t KeySubTypeID;
    uint32_t KeySize; // num of bits
    uint32_t IVSize;
    uint32_t AADSize;
    uint32_t TokenSize;
    uint32_t TagLength;
    uint32_t Version;
    uint8_t Token[1]; // Token data must be first as BCM/eHSM requires that
                      // the IV and AAD be prepended to the encrypted image
    uint8_t IVData[1];
    uint8_t AADData[1];
} EIH_WITH_ALG_ID_T;

// 0x1f/31
//
// TIM digital signature without a token
typedef struct
{
    TIMBLOCKHDR_T hdr;
    uint32_t KeyID;
    uint32_t HashAlgorithm;
    uint32_t TIMVersion; // Used to store eHSM loader version for comparison
    uint32_t DS[1]; //digital signature information
} TIM_DS_NO_TOKEN_T;

// 0x20/32
//
// Key block with a token.  Can be used with RSA, AES and ECDSA
typedef struct
{
    TIMBLOCKHDR_T Hdr;
    uint32_t KeyID;
    uint32_t TokenSize;
    uint16_t KeyAlgorithmID;
    uint16_t KeySubTypeID;
    uint32_t HashAlgorithmID;
    uint32_t KeySize; // num of bits
    uint32_t Key[1]; // packed key.
    uint32_t Token[1]; // packed token
} KEY_WITH_TOKEN_T;

// This struct needs to be declared packed as the compiler was erroneously
// going from the beginning of keyID and then adding 8 to get to the Token
// pointer trying to optimize the spacing of the struct
typedef struct __attribute__((packed))
{
    uint32_t keyID;
    uint32_t TokenSize;
    uint32_t Token[1]; // uint32_t pointer to token buffer
    uint8_t hash[32];
} KEY_HASH_WITH_TOKEN_T;

// 0x21/33
//
// Key manifest with token stored in manifest
typedef struct __attribute__((packed))
{
    TIMBLOCKHDR_T Hdr;
    uint32_t manifestID;
    uint32_t numOfKeys;
    KEY_HASH_WITH_TOKEN_T keyHash[1];
} KEY_MANIFEST_WITH_TOKEN_T;

// 0x22/34
//
// Unwrap key
typedef struct
{
    TIMBLOCKHDR_T Hdr;
    uint32_t Wrapping_KeyID;
    uint32_t KeyID;
} UNWRAP_KEY_T;

//
// 0x23/35
//
// MeasuredBootHeader
typedef struct
{
    TIMBLOCKHDR_T hdr;
    uint8_t CDI[1];
} MEASURED_BOOT_HDR_T;

//
// 0x24/36
//
// Measure Image
//
typedef struct
{
    TIMBLOCKHDR_T hdr;
    uint32_t ImageIndex;
} MEASURE_IMAGE_T;

// Not yet implemented

// 0x9
typedef struct
{
   TIMBLOCKHDR_T  Hdr;
   uint32_t    ImageIndex;
   uint64_t    DecompressedAddress;
   uint32_t    DecompressAlgo;
} DECOMPRESSIMAGE_S;

//0xB
typedef struct
{
   TIMBLOCKHDR_T Hdr;
} LINKTOTIM_S;

//0x11
typedef struct
{
    TIMBLOCKHDR_T  hdr;
    uint32_t    MediaIOControlType;
    uint32_t    Data[1];
} MEDIA_IOCTL_T;

// 0x14
typedef struct
{
    TIMBLOCKHDR_T  hdr;
    uint32_t    KeyID;
    uint32_t    SlotID;
} KEY_REV_T;

// 0x17
typedef struct
{
    TIMBLOCKHDR_T  hdr;
    uint32_t    ImageIndex;
    uint32_t    MediaType;
    uint32_t    Partition;
    uint32_t    ImageLength;
    uint32_t    CoreID;
    uint32_t    SourceAddress;
    uint32_t    LoadAddress;
} LOAD_IMAGE_TO_CORE_T;

#endif // __TIM_H__
