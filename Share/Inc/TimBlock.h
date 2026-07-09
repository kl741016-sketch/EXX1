// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//
//! @file TimBlock.h
//! @brief Header file of Tim Block.
//!
//=============================================================================

#pragma once

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "BuildCommon.h"
//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------
#define TIM_SIGNATURE_HEADER             0x54494D48                         ///< 'TIMH', TIM identification
#define TIM_SIGNATURE_LOAD_IMAGE         0x4C4F4449                         ///< 'LODI', Load an image to memory
#define TIM_SIGNATURE_HASH_IMAGE         0x48534849                         ///< 'HSHI', Store a hash of image for later verification by the BootROM
#define TIM_SIGNATURE_CORE_CONTROL       0x43435452                         ///< 'CCTR', Provides a Core ID and address to branch execution to
#define TIM_SIGNATURE_RSA_HEADER         0x52534154                         ///< 'RSAT'
#define TIM_SIGNATURE_MANIFEST_HEADER    0x4D414E54                         ///< 'MANT'
#define TIM_SIGNATURE_LOADLINKED_HEADER  0x4C4C544D                         ///< 'LLTM'
#define TIM_SIGNATURE_SIGN_HEADER        0x44534E54                         ///< 'DSNT'
#define TIM_SIGNATURE_COMPOUND_HEADER    0x4C44434F                         ///< 'LDCO', Load Compound image TIM Block
#define TIM_SIGNATURE_VERIFY_HEADER      0x56434F49                         ///< 'VCOI'
#define TIM_SIGNATURE_AES_HEADER         0x45494853                         ///< 'EIHS' 
#define TIM_SIGNATURE_AES_KEY_HEADER     0x41455354                         ///< 'AEST'
#define TIM_SIGNATURE_AES_UNWRAP         0x554E5752
#define TIM_SIGNATURE_AES_DECRYPT        0x44435249                         ///< 'DCRI'
#define ICELOADER_STRAT                  0xFA000000                         /// Tim1 end and Iceloader fw start

#define TIM_UNIQUEID_ICE             0x4D52564C                         ///< 'MRVL', Identify IceLoader
#define TIM_UNIQUEID_SBL             0x53424C44                         ///< 'SBLD', Identify Second Boot loader

#define TIM_LODI_BLK_SIZE            (40)
#define TIM_HSHI_BLK_SIZE            (20)
#define TIM_SEGMENT_OFFSET           (TIM_LODI_BLK_SIZE + TIM_HSHI_BLK_SIZE)

#define FCL_TAG_BLOCK_HEADER         0x484c4346        ///< 'FCLH'
#define FCL_TAG_LDPC_LOAD_HEADER     0x4350444c        ///< 'LDPC'

#define ONEBIN_MAIN_TAG              0x4E424E4F        ///< 'ONBN'

#define DWPD1_TAG                    0x31445057        ///< 'WPD1'
#define DWPD3_TAG                    0x33445057        ///< 'WPD3'

#define MODEL_U2_TAG                 0x3255544D        ///< 'MTU2'
#define MODEL_E3_TAG                 0x3345544D        ///< 'MTE3'

#if _DWPD_ == DWPD3
#define DWPD                         (DWPD3) //(DWPD3_TAG)
#else
#define DWPD                         (DWPD1) //(DWPD1_TAG)
#endif

#if _MODEL_TYPE_ == TYPE_E3S
#define MODEL_TAG                    (MODEL_E3_TAG)
#else
#define MODEL_TAG                    (MODEL_U2_TAG)
#endif

#define TCG_TAG_NONE                 0x454E4F4E        ///< 'NONE'
#define TCG_TAG_OPAL                 0x4C41504F        ///< 'OPAL'
#define TCG_TAG_EDRV                 0x56524445        ///< 'EDRV'
#define TCG_TAG_PRIT                 0x54495250        ///< 'PRIT'

#if _TCG_ == TCG_NONE
#define TCG_TAG                      (TCG_TAG_NONE)
#elif _TCG_ == TCG_OPAL
#define TCG_TAG                      (TCG_TAG_OPAL)
#elif _TCG_ == TCG_EDRV
#define TCG_TAG                      (TCG_TAG_EDRV)
#elif _TCG_ == TCG_PYRITE
#define TCG_TAG                      (TCG_TAG_PRIT)
#endif

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------
/// TIM Block Header
typedef struct TimBlockHeader_t
{
    uint32_t signatureId;           ///< channel number
    uint16_t opCode;                ///< column address
    uint16_t blockSize;             ///< row address
} TimBlockHeader_t;

/// LoadImage TIM Block   (TIMH)
typedef struct TimHeader_t
{
    TimBlockHeader_t timHeader;    ///< Tim Block Header
    uint32_t trusted;              ///< image index
    uint32_t signedTimSize;        ///< media type
    uint32_t unsignedTimSize;      ///< partion
    uint32_t uniqueID;             ///< image length
    uint32_t loadAddress;          ///< source address
    uint32_t reserved;             ///< load address
    uint32_t flags;                ///< PST use
    uint32_t softwareProtVersion;  ///< version prevent rollback
    uint32_t numBlocks;            ///< number blocks
    uint32_t checkSum32;           ///< check sum
} TimHeader_t;

/// LoadImage TIM Block    (LODI)        
typedef struct TimLoadImage_t   
{
    TimBlockHeader_t timHeader;    ///< Tim Block Header
    uint32_t imgaeIndex;           ///< image index
    uint32_t mediaType;            ///< media type
    uint32_t partion;              ///< partion
    uint32_t imageLength;          ///< image length
    uint64_t sourceAddress;        ///< source address
    uint64_t loadAddress;          ///< load address
} TimLoadImage_t;

/// HashImage TIM Block
typedef struct TimHashImage_t
{
    TimBlockHeader_t timHeader;    ///< Tim Block Header
    uint32_t imgaeIndex;           ///< image index
    uint32_t hashAlgorithm;        ///< media type
    uint8_t  hashData[];           ///< partion
} TimHashImage_t;

/// Core Control TIM Block   (CCTR)
typedef struct TimCoreControl_t
{
    TimBlockHeader_t timHeader;    ///< Tim Block Header
    uint32_t coreID;               ///< core ID
    uint32_t reserved0;            ///<
    uint32_t startAddress;         ///< execution address
    uint32_t reserved1;            ///<
} TimCoreControl_t;


/// Verify Compound Image TIM Block   (VCOI)
typedef struct TimVerifyCompound_t
{
    TimBlockHeader_t timHeader;    ///< Tim Block Header
    uint32_t ImageIndex;
}TimVerifyCompound_t;

/// Load Compound image TIM Block  (LDCO)
typedef struct TimLoadCompoundImage_t
{
    TimBlockHeader_t timHeader;    ///< Tim Block Header
    uint32_t ImageIndex;
    uint32_t MediaType;
    uint32_t Partition;
    uint32_t ImageLength;
    uint32_t SourceAddress;
    uint32_t Reserved0;
    uint32_t LoadAddress;
    uint32_t Reserved1;
    uint32_t OffsetToKey;
    uint32_t Reserved2;
}TimLoadCompoundImage_t;

///Decrypt Image TIM Block   (DCRI)
typedef struct TimDecryptKey_t
{
    TimBlockHeader_t timHeader;    ///< Tim Block Header
    uint32_t ImageIndex;
    uint32_t KeyID;
}TimDecryptKey_t;

///RSA Key TIM Block
typedef struct TimRSAKey_t
{
    TimBlockHeader_t timHeader;    ///< Tim Block Header
    uint32_t KeyID;
    uint32_t TokenSize;
    uint16_t KeyAlgorithmID;
    uint16_t KeySubTypeID;
    uint32_t HashAlgorithmID;
    uint32_t keydSize;
    uint32_t key[192]; // RSA_PUBLIC_MODULUS[96] + RSA_PUBLIC_EXPONENT[96]
    uint32_t Token[2]; // Token have 8 Byte
}TimRSAKey_t;

///Key Manifest with Token Block
typedef struct TimKeyManifest_t
{
    TimBlockHeader_t timHeader;    ///< Tim Block Header
    uint32_t Manifest_ID;
    uint32_t NumberOfKeys;
    uint32_t keyID;
    uint32_t TokenSize;
    uint32_t Token;
    uint32_t keyHash[8];
}TimKeyManifest_t;


///Unwrap Key Block
typedef struct TimKeyUnwrap_t
{
    TimBlockHeader_t timHeader;    ///< Tim Block Header
    uint32_t Wrapper_KeyID;
    uint32_t KeyID;
}TimKeyUnwrap_t;


/// LoadLinkedTIM Block
typedef struct TimLoadLinked_t
{
    TimBlockHeader_t timHeader;    ///< Tim Block Header
}TimLoadLinked_t;


//Digital Signature TIM Block 
typedef struct TimDigSign_t
{
    TimBlockHeader_t timHeader;    ///< Tim Block Header
    uint32_t KeyID;
    uint32_t HashAlgorithm;
    uint32_t TIMVersion;
    uint32_t DS[96];//digital signature
}TimDigSign_t;


//Encrypted Image Header SchemeID  (EIHS)
typedef struct TimEncrypted_t    
{
    TimBlockHeader_t timHeader;    ///< Tim Block Header
    uint32_t EncryptedImageSize;
    uint16_t KeyAlgorithmID;
    uint16_t KeySubTypeID;
    uint32_t KeySize;
    uint32_t IVSize;      //12 byte
    uint32_t AADSize;     
    uint32_t TokenSize;   //8 byte
    uint32_t TagLength;
    uint32_t Version;
    uint8_t  Token[8];
    uint8_t  IVData[16];
    //uint8_t  AADData[8];   
}TimEncrypted_t;

// AES Key with Token block for TIM (AEST)
typedef struct TimAesKey_t
{
    TimBlockHeader_t timHeader;    ///< Tim Block Header
    uint32_t keyID;
    uint32_t TokenSize;
    uint16_t KeyAlgorithmID;
    uint16_t KeySubTypeID;
    uint32_t HashAlgorithmID;
    uint32_t KeySize; // num of bits
    uint8_t  Key[40];
    uint32_t Token[2];
}TimAesKey_t;

/// FCL Block Header
typedef struct ATTR_PACKED FclBlockHeader_t
{
    uint32_t tag;
    uint32_t version;
    uint16_t size;
    uint16_t subCnt;
    uint32_t blkSize;
    uint8_t  revision[8];
    uint8_t  date[12];
    uint8_t  rsvd[8];
    uint32_t crc32;
} FclBlockHeader_t;

/// FCL Load Header
typedef struct ATTR_PACKED FclLoadHeader_t
{
    uint32_t tag;
    uint8_t  index;
    uint8_t  reservd;
    uint16_t size;
    uint32_t offset;
    uint32_t length;
} FclLoadHeader_t;

/// FCL Control Header
typedef struct ATTR_PACKED FclControl_t
{
    uint32_t tag;
    uint32_t length;
    union
    {
        uint64_t value;
        struct
        {
            uint32_t start;
            uint32_t end;
        };
    };
} FclControl_t;

typedef struct SubTag_t
{
    uint64_t  subTagName;
    uint32_t  startAddr;
    uint32_t  rsvdStAd;
    uint32_t  binSize;
    uint32_t  endAddr;
    uint32_t  rsvdEdAd;
    uint32_t  crc32;
    uint64_t  rsvd[2];
} SubTag_t;
COMPILE_ASSERT((sizeof(SubTag_t) == 48), "The size of subTag should be 48 byte!");

typedef struct FwCtrlVer_t
{
    union 
    {
        uint64_t all;
        struct 
        {
            uint16_t verMajor;
            uint16_t verMinor;
            uint16_t verSub;
            uint16_t verRsvd;
        };
    };
} FwCtrlVer_t;
COMPILE_ASSERT((sizeof(FwCtrlVer_t) == 8), "The size of FW control version should be 8 byte!");

typedef struct OneBinTag_t
{
    uint32_t    mainTag;        //  4B
    uint32_t    rsvdMainTag;    //  4B
    FwCtrlVer_t CtrlVer;        //  8B
    SubTag_t    fwBin4T;        // 48B
    SubTag_t    fwBin8T;        // 48B
    SubTag_t    fwBin16T;       // 48B
    uint32_t    dwpd;           //  4B
    uint32_t    rsvdDwpd;       //  4B
    uint32_t    modelType;      //  4B
    uint32_t    rsvdModelType;  //  4B
    uint32_t    tcgTag;         //  4B
    uint32_t    rsvdTcgTag;     //  4B
    uint8_t     tagRsvd[3912];
} OneBinTag_t;
COMPILE_ASSERT((sizeof(OneBinTag_t) == 4096), "The size of OneBinTag should be 4096 byte!");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
typedef enum
{
    Tim0_State = 0,
    Tim1_State,
    IceLoad_State,
    SBL_State,
    FCL_State,
    Main_State,
    Whole
}ImgType;

//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------
