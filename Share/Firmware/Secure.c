// ============================================================================
//
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
/*
    This computer program contains confidential and proprietary information,
    and may NOT be reproduced or transmitted, in whole or in part, in any form,
    or by any means electronic, mechanical, photo-optical, or otherwise, and
    may NOT be translated into another language without the express written
    permission from LITEON Corporation.
*/
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
//
//=============================================================================
//
//! @file
//! @brief description for telemetry code
//!
//=============================================================================
#include "Secure.h"
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------


#include "SysTypes.h"
#include "MemorySection.h"

#include "MemoryMapR8.h"
#include "MemoryMapShared.h"
#include "FirmwareConfig.h"
#include "HalEhsmIromWrapper.h"
#include "MemIo.h"
#include "tar.h"
#include "Mathematics.h"
#include "HalSflash.h"
#include "Cpu.h"
#include "HalNvmeMi.h"

#include "SerialFlash.h"

static Error_t VerifyIceLoaderSign(uint8_t* pBuffer, uint32_t IceLength);
static Error_t FwSignLib_DecryptAuthentication(uint32_t* pSrc, uint32_t* pDst, uint32_t dataLenByte, uint8_t state,  uint32_t* pKey, uint8_t* pIv, uint8_t* Token);
static Error_t FirmwareImage_Verify_ALL_Bin_RSA3(uint8_t* pBuff, uint32_t imageSize);
static Error_t FwSignLib_ImgAuthentication(uint32_t VerifySize);
static Error_t GetWrapKey(TimAesKey_t* TimAESHdr, uint8_t state);
static void    Clear_DDR_BCM_DECRYPTED(void);
static void    Clear_DDR_BCM(void);
static Error_t VerifytimSign(uint8_t*pBuff, uint8_t* TimRsaHdr, uint8_t* pTimDigSign);
static Error_t AES_Decrypt(uint8_t *pBuffer, uint8_t state, uint8_t* AES_HEAD_SRC_ADDR, uint8_t* AES_HEAD_DST_ADDR, uint8_t* AES_Key_ADDR, uint8_t* AES_IV_ADDR, uint8_t* AES_Token_ADDR);
static Error_t FirmwareImage_VerifyTim1(uint8_t* pBuffer, uint32_t* IceLength);
static Error_t FirmwareImage_VerifyTim0(uint8_t* pBuffer);
static Error_t FirmwareImage_VerifyTim(uint8_t* pBuffer);
static Error_t VerifySblSign(TimRSAKey_t* SblRSA, uint32_t FwLength , uint32_t* EncryptionStartAddr);
static Error_t FwCopy(uint32_t dir, uint8_t* pBuffer, uint32_t size);

//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------




    DRAM_DATA uint32_t AESIVKEY[4] = {0};       //sbl, fcl, main using

    DRAM_DATA Token_t token = {
    .tokenLenBit = 64,
    .tokenVal = {
        0x5a5a5a5a,
        0x5a5a5a5a,
        }
    };

    DRAM_DATA DsaKeyTokenPair_t RSA_Public_KEY = {
    .keyId = 3,         //BootROM key container ID in range of [0, 3]
    .tokenLenBit = 64,
    .dsaScheme = cPkcsPssSha256_3K,     // cPkcsPssSha256_3K
    .asym_key.pkcsPubKey.keyLenBit = 3072,
    .asym_key.pkcsPubKey.mod = {0},
    .asym_key.pkcsPubKey.exp = {0},
    .token.tokenLenBit = 64,
    .token.tokenVal = {
        0x5a5a5a5a,
        0x5a5a5a5a,
        }
    };


DRAM_DATA uint32_t Modulus[96] = {
0xEAC999FD,
0x5E5DE95B,
0xD6F0841B,
0x847EF823,
0x75004A66,
0x7EDEA7CD,
0x9D2F2084,
0x3E822EF1,
0xC794050A,
0x4E919AED,
0x824F6407,
0xD224F5A9,
0x8EA86D91,
0x6A5D8520,
0xE6F1A974,
0xCDA26E2A,
0x58EC65A5,
0xFA2D4E18,
0x85E3D599,
0xA153A23B,
0x1162EEBE,
0x5DE3F426,
0x9542943C,
0x82BEC09D,
0xA70DB297,
0x582CDDDA,
0x65902178,
0x559EBD92,
0x22656EF8,
0xFBA3D635,
0x36CDA354,
0x4F396930,
0xBD390167,
0xCE96310F,
0x65D1CF95,
0x1FDF508F,
0x30692D66,
0xDB7B642E,
0xAB57B2C5,
0x7BF8EF4C,
0xC5993ADF,
0x328BB885,
0x2CC51516,
0x9B353BDC,
0xD03495F9,
0x78D70889,
0x7C551F1D,
0xD414848D,
0x47FA68FC,
0x4CDA1E7E,
0xE1A0C7EF,
0x304F25AB,
0x33F97092,
0x8931A5BD,
0xBA6FED3E,
0xD659A9E4,
0x10AC5878,
0x5C1ECC7A,
0xDE12C8E0,
0xB7B12B69,
0x1301D6AA,
0x5958D867,
0x9D297238,
0x1859043F,
0x040233FE,
0x60263042,
0xD417604A,
0x0B808700,
0xD5D54DBE,
0xD0421672,
0xFB2B8019,
0x31F56A08,
0x3787AC00,
0xC5DA81B4,
0x45AA8F9A,
0x695E236B,
0xE23DD213,
0x62C6FFFC,
0xDE2D219E,
0x51C38208,
0xB051D84C,
0x0D8AB6BC,
0x41457B5A,
0x93861048,
0x4AC83B54,
0x73A0712B,
0xA4ED5D1E,
0xA6DA311F,
0xF0EB6990,
0x7658FE3C,
0x2B732B25,
0xE9DD59A0,
0x10B19394,
0x89A3000D,
0x16DAADBA,
0x9B77EE8D,
};

DRAM_DATA uint32_t Exponent[96] = {
0xB01D94C5,
0x000002D8,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
0x00000000,
};

DRAM_DATA uint32_t Message[48] = {
0xD57EAAF3,
0x923037A5,
0x8CCA0889,
0x98A96AFD,
0x1F6E15F0,
0x41EA5194,
0x3602BA80,
0x64AD3CE3,
0xC0785210,
0x822EE03C,
0x916935AD,
0xF578E369,
0xAC2982D8,
0x6CC16C01,
0xD4B6BB6A,
0xF2C7DDBA,
0x76703499,
0x191A825F,
0x558B70C1,
0x36FD54BD,
0xAB14BC8E,
0x8098472F,
0x5742D8C9,
0x39F3EFFA,
0x66E6268B,
0xECB20719,
0x9AF3582D,
0xAC448BED,
0xADC4B013,
0x80195317,
0x117E8A9A,
0xB472486E,
0x02E1790A,
0x52E61001,
0x48FE2B6A,
0x470A33C7,
0x6CA0B0E9,
0x6DB2FEA4,
0x0077E728,
0x2C171C5A,
0xF8CEBBA1,
0xB35D2ED3,
0xCAAB681C,
0x126842C0,
0x862ED88A,
0xD9701375,
0x5E30B471,
0x16BB03C3,
};

DRAM_DATA uint32_t Signature[96] = {
0x9242E850,
0x1C20ACF1,
0x9836AA48,
0x8C0C4A0E,
0xB98D83A4,
0xB75053CE,
0xEF950394,
0xBF5A943E,
0x875D9626,
0xCA778FA7,
0x3BEAE04A,
0xCD0223AB,
0xFEC5AB09,
0x16197D74,
0x9586E546,
0x2E7653A0,
0xE34BB489,
0xA9FDF8C1,
0xD236468D,
0xC8681E3C,
0x5613BDC0,
0x770F52CA,
0x2CDA322C,
0x602C6A60,
0x7B562895,
0xC1666878,
0x62972CC4,
0x234ED68B,
0xE2196038,
0xF5615829,
0x773A989A,
0x4E465F2A,
0x4DF81F27,
0xD0E29AC8,
0xC2139D4C,
0xFC63029E,
0x099D2364,
0x35598CCE,
0xB317187E,
0x24C0C790,
0x79205865,
0x9F0FAC54,
0x43D57AA3,
0x3DA05A63,
0x40F12674,
0xAE16B5BA,
0x1649AB8E,
0xDD226B73,
0xA2C582E6,
0xD8401E1B,
0x40FCD485,
0x1EF32085,
0xAE1818FB,
0xE63615D5,
0x11A1AAB3,
0xC0E65444,
0x92809B17,
0xAA1E8B36,
0xA06AB21A,
0x3A2202E7,
0x6BFE2281,
0xD12AFF6D,
0xD0B1BAE7,
0xACB02EDC,
0x066AEF18,
0xCE86A4CD,
0x9543D239,
0xFAA2B99B,
0x2AD91CD6,
0x0FA2D7B4,
0x0EA083D0,
0x89EC79EE,
0xDEA783D6,
0x237AEA60,
0x3BB46578,
0x823B1425,
0x0ED03186,
0x42E46D74,
0xA8C9D13B,
0xDC3645C2,
0x4A3968BB,
0x0E9FD056,
0x839217A6,
0x9064F46F,
0xDC595779,
0x9A3DB760,
0x46A9013D,
0xE21DC904,
0xF03754A6,
0x4BE9AC29,
0xD46F0D62,
0x76F32D80,
0x1EED5A3C,
0x5D0326A4,
0x9A04FA23,
0x68F31318,
};

IDS_DATA uint8_t gSblSecureBootFail = 0x0;
//-----------------------------------------------------------------------------
//-------- STCM Shared Variables
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//-------- DRAM Shared Variables
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------


DRAM_CODE
static Error_t FirmwareImage_VerifyTim1(uint8_t* pBuffer, uint32_t* IceLength)
{

    Error_t status = cEcNoError;

#if (_FWSIGN_ == FWSIGN_AES )
    TimHeader_t            *TimHdr = (TimHeader_t*)pBuffer;
    TimAesKey_t            *TimAESHdr = (TimAesKey_t*)((uint8_t*)TimHdr + TimHdr->timHeader.blockSize);
    TimKeyUnwrap_t         *TimUnwrapHdr = (TimKeyUnwrap_t*)((uint8_t*)TimAESHdr + TimAESHdr->timHeader.blockSize);
    TimRSAKey_t            *TimRsaHdr = (TimRSAKey_t*)((uint8_t*)TimUnwrapHdr + TimUnwrapHdr->timHeader.blockSize);
    TimLoadCompoundImage_t *TimLoadHdr = (TimLoadCompoundImage_t*)((uint8_t*)TimRsaHdr + TimRsaHdr->timHeader.blockSize);
    TimDecryptKey_t        *TimDecryptHdr = (TimDecryptKey_t*)((uint8_t*)TimLoadHdr + TimLoadHdr->timHeader.blockSize);
    TimVerifyCompound_t    *TimVerifyHdr = (TimVerifyCompound_t*)((uint8_t*)TimDecryptHdr + TimDecryptHdr->timHeader.blockSize);
    TimCoreControl_t       *TimCoreHdr = (TimCoreControl_t*)((uint8_t*)TimVerifyHdr + TimVerifyHdr->timHeader.blockSize);
    TimDigSign_t           *TimDigSignHdr = (TimDigSign_t*)((uint8_t*)TimCoreHdr + TimCoreHdr->timHeader.blockSize);

    if((TimHdr->timHeader.signatureId != TIM_SIGNATURE_HEADER) ||
       (TimAESHdr->timHeader.signatureId != TIM_SIGNATURE_AES_KEY_HEADER) ||
       (TimUnwrapHdr->timHeader.signatureId != TIM_SIGNATURE_AES_UNWRAP)  ||
       (TimRsaHdr->timHeader.signatureId !=  TIM_SIGNATURE_RSA_HEADER) ||
       (TimLoadHdr->timHeader.signatureId !=  TIM_SIGNATURE_COMPOUND_HEADER) ||
       (TimDecryptHdr->timHeader.signatureId !=  TIM_SIGNATURE_AES_DECRYPT) ||
       (TimVerifyHdr->timHeader.signatureId != TIM_SIGNATURE_VERIFY_HEADER) ||
       (TimCoreHdr->timHeader.signatureId != TIM_SIGNATURE_CORE_CONTROL) ||
       (TimDigSignHdr->timHeader.signatureId != TIM_SIGNATURE_SIGN_HEADER))
       {
            Debug_Log(cLogMonitor, cLogInfo,("Fail Check Tim1\n"));

            // D_PRINTF("[debug]pTimHdr->timHeader.signatureId:%x\n", TimHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimAESHdr->timHeader.signatureId:%x\n", TimAESHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimUnwrapHdr->timHeader.signatureId:%x\n", TimUnwrapHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimRsaHdr->timHeader.signatureId:%x\n", TimRsaHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimLoadHdr->timHeader.signatureId:%x\n", TimLoadHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimDecryptHdr->timHeader.signatureId:%x\n", TimDecryptHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimVerifyHdr->timHeader.signatureId:%x\n", TimVerifyHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimCoreHdr->timHeader.signatureId:%x\n", TimCoreHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimDigSignHdr->timHeader.signatureId:%x\n", TimDigSignHdr->timHeader.signatureId);
            status = cEcError;
       }


        Debug_Log(cLogMonitor, cLogInfo,("Doing Verfiy Tim1\n"));
        status = VerifytimSign((uint8_t*)TimHdr, (uint8_t*)TimRsaHdr, (uint8_t*)TimDigSignHdr);
        if(status != cEcError)
        {
            //Get next step AES key
            #if (_FWSIGN_ == FWSIGN_AES )
            status = GetWrapKey(TimAESHdr, Tim1_State);
            #endif

            //LDCO ImageLength is iceload length
            *IceLength = TimLoadHdr->ImageLength;
        }

#elif(_FWSIGN_ == FWSIGN_RSA3 )
    TimHeader_t            *TimHdr = (TimHeader_t*)pBuffer;
    TimRSAKey_t            *TimRsaHdr = (TimRSAKey_t*)((uint8_t*)TimHdr + TimHdr->timHeader.blockSize);
    TimLoadCompoundImage_t *TimLoadHdr = (TimLoadCompoundImage_t*)((uint8_t*)TimRsaHdr + TimRsaHdr->timHeader.blockSize);
    TimVerifyCompound_t    *TimVerifyHdr = (TimVerifyCompound_t*)((uint8_t*)TimLoadHdr + TimLoadHdr->timHeader.blockSize);
    TimCoreControl_t       *TimCoreHdr = (TimCoreControl_t*)((uint8_t*)TimVerifyHdr + TimVerifyHdr->timHeader.blockSize);
    TimDigSign_t           *TimDigSignHdr = (TimDigSign_t*)((uint8_t*)TimCoreHdr + TimCoreHdr->timHeader.blockSize);

    if((TimHdr->timHeader.signatureId != TIM_SIGNATURE_HEADER) ||
       (TimRsaHdr->timHeader.signatureId !=  TIM_SIGNATURE_RSA_HEADER) ||
       (TimLoadHdr->timHeader.signatureId !=  TIM_SIGNATURE_COMPOUND_HEADER) ||
       (TimVerifyHdr->timHeader.signatureId != TIM_SIGNATURE_VERIFY_HEADER) ||
       (TimCoreHdr->timHeader.signatureId != TIM_SIGNATURE_CORE_CONTROL) ||
       (TimDigSignHdr->timHeader.signatureId != TIM_SIGNATURE_SIGN_HEADER))
       {
            Debug_Log(cLogMonitor, cLogInfo,("Fail Check Tim1\n"));

            // D_PRINTF("[debug]pTimHdr->timHeader.signatureId:%x\n", pTimHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimRsaHdr->timHeader.signatureId:%x\n", TimRsaHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimLoadHdr->timHeader.signatureId:%x\n", TimLoadHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimVerifyHdr->timHeader.signatureId:%x\n", TimVerifyHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimCoreHdr->timHeader.signatureId:%x\n", TimCoreHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimDigSignHdr->timHeader.signatureId:%x\n", TimDigSignHdr->timHeader.signatureId);
            status = cEcError;
       }
        Debug_Log(cLogMonitor, cLogInfo,("Doing Verfiy Tim1\n"));
        status = VerifytimSign((uint8_t*)TimHdr, (uint8_t*)TimRsaHdr, (uint8_t*)TimDigSignHdr);


        if(status != cEcError)
        {
            //LDCO ImageLength is iceload length
            *IceLength = TimLoadHdr->ImageLength;
        }
#endif

    return status;
}

DRAM_CODE
static Error_t FirmwareImage_VerifyTim0(uint8_t* pBuffer)
{
    Error_t status = cEcNoError;
#if (_FWSIGN_ == FWSIGN_AES )

    TimHeader_t       *pTimHdr = (TimHeader_t*)pBuffer;
    TimAesKey_t       *TimAESHdr = (TimAesKey_t*)((uint8_t*)pTimHdr + pTimHdr->timHeader.blockSize);
    TimKeyUnwrap_t    *TimUnwrapHdr = (TimKeyUnwrap_t*)((uint8_t*)TimAESHdr + TimAESHdr->timHeader.blockSize);
    TimRSAKey_t       *TimRsaHdr = (TimRSAKey_t*)((uint8_t*)TimUnwrapHdr + TimUnwrapHdr->timHeader.blockSize);
    TimKeyManifest_t  *ManifestHdr = (TimKeyManifest_t*)((uint8_t*)TimRsaHdr + TimRsaHdr->timHeader.blockSize);
    TimLoadLinked_t   *LoadLinkedHdr = (TimLoadLinked_t*)((uint8_t*)ManifestHdr + ManifestHdr->timHeader.blockSize);
    TimDigSign_t      *DigSignHdr = (TimDigSign_t*)((uint8_t*)LoadLinkedHdr + LoadLinkedHdr->timHeader.blockSize);

    if((pTimHdr->timHeader.signatureId != TIM_SIGNATURE_HEADER) ||
       (TimAESHdr->timHeader.signatureId != TIM_SIGNATURE_AES_KEY_HEADER) ||
       (TimRsaHdr->timHeader.signatureId !=  TIM_SIGNATURE_RSA_HEADER) ||
       (ManifestHdr->timHeader.signatureId !=  TIM_SIGNATURE_MANIFEST_HEADER) ||
       (LoadLinkedHdr->timHeader.signatureId != TIM_SIGNATURE_LOADLINKED_HEADER) ||
       (DigSignHdr->timHeader.signatureId != TIM_SIGNATURE_SIGN_HEADER))
       {
            Debug_Log(cLogMonitor, cLogInfo,("Fail Check Tim0\n"));

            // D_PRINTF("[debug]pTimHdr->timHeader.signatureId:%x\n", pTimHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimAESHdr->timHeader.signatureId:%x\n", TimAESHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimRsaHdr->timHeader.signatureId:%x\n", TimRsaHdr->timHeader.signatureId);
            // D_PRINTF("[debug]ManifestHdr->timHeader.signatureId:%x\n", ManifestHdr->timHeader.signatureId);
            // D_PRINTF("[debug]LoadLinkedHdr->timHeader.signatureId:%x\n", LoadLinkedHdr->timHeader.signatureId);
            // D_PRINTF("[debug]DigSignHdr->timHeader.signatureId:%x\n", DigSignHdr->timHeader.signatureId);
            return cEcError;
       }

    uint32_t VerifySize = 0;
    VerifySize = (uint8_t*)pTimHdr - (uint8_t*)DigSignHdr;
    //D_PRINTF("[debug]Verifytim0ign pBuff:%x   pTimDigSign:%x    VerifySize:%x\n", pTimHdr, DigSignHdr, VerifySize);

    Debug_Log(cLogMonitor, cLogInfo,("Doing Verfiy Tim0\n"));
    status = VerifytimSign((uint8_t*)pTimHdr, (uint8_t*)TimRsaHdr, (uint8_t*)DigSignHdr);
    if(status != cEcError)
    {
        #if (_FWSIGN_ == FWSIGN_AES )
        //Get next step AES key
        status = GetWrapKey(TimAESHdr, Tim0_State);
        #endif
    }


#elif(_FWSIGN_ == FWSIGN_RSA3 )
    TimHeader_t       *pTimHdr = (TimHeader_t*)pBuffer;
    TimRSAKey_t       *TimRsaHdr = (TimRSAKey_t*)((uint8_t*)pTimHdr + pTimHdr->timHeader.blockSize);
    TimKeyManifest_t  *ManifestHdr = (TimKeyManifest_t*)((uint8_t*)TimRsaHdr + TimRsaHdr->timHeader.blockSize);
    TimLoadLinked_t   *LoadLinkedHdr = (TimLoadLinked_t*)((uint8_t*)ManifestHdr + ManifestHdr->timHeader.blockSize);
    TimDigSign_t      *DigSignHdr = (TimDigSign_t*)((uint8_t*)LoadLinkedHdr + LoadLinkedHdr->timHeader.blockSize);

    if((pTimHdr->timHeader.signatureId != TIM_SIGNATURE_HEADER) ||
       (TimRsaHdr->timHeader.signatureId !=  TIM_SIGNATURE_RSA_HEADER) ||
       (ManifestHdr->timHeader.signatureId !=  TIM_SIGNATURE_MANIFEST_HEADER) ||
       (LoadLinkedHdr->timHeader.signatureId != TIM_SIGNATURE_LOADLINKED_HEADER) ||
       (DigSignHdr->timHeader.signatureId != TIM_SIGNATURE_SIGN_HEADER))
       {
            Debug_Log(cLogMonitor, cLogInfo,("Fail Check Tim0\n"));

            // D_PRINTF("[debug]pTimHdr->timHeader.signatureId:%x\n", pTimHdr->timHeader.signatureId);
            // D_PRINTF("[debug]TimRsaHdr->timHeader.signatureId:%x\n", TimRsaHdr->timHeader.signatureId);
            // D_PRINTF("[debug]ManifestHdr->timHeader.signatureId:%x\n", ManifestHdr->timHeader.signatureId);
            // D_PRINTF("[debug]LoadLinkedHdr->timHeader.signatureId:%x\n", LoadLinkedHdr->timHeader.signatureId);
            // D_PRINTF("[debug]DigSignHdr->timHeader.signatureId:%x\n", DigSignHdr->timHeader.signatureId);
            return cEcError;
       }


    Debug_Log(cLogMonitor, cLogInfo,("Doing Verfiy Tim0\n"));
    status = VerifytimSign((uint8_t*)pTimHdr, (uint8_t*)TimRsaHdr, (uint8_t*)DigSignHdr);

#endif
    return status;
}

// Only check RSA sign non-AES

DRAM_CODE
Error_t FirmwareImage_VerifySignTim(uint8_t* pBuffer)
{
    Error_t status = cEcNoError;
    uint32_t IceLength;

    uint8_t   *pIceloaderStart = NULL;
    uint8_t   *pTim1Start = NULL;
    TimHeader_t  *pTim0Hdr = (TimHeader_t*)pBuffer;
    TimHeader_t  *pTim1Hdr = NULL;
    status = FirmwareImage_VerifyTim0(pBuffer);
    if(status == cEcNoError)
    {
        Debug_Log(cLogMonitor, cLogInfo,("VerifyTim0 Success, checking Tim1\n"));

        pTim1Start = (uint8_t*)((uint8_t*)pBuffer + pTim0Hdr->signedTimSize);

        status = FirmwareImage_VerifyTim1(pTim1Start, &IceLength);
        if(status == cEcNoError)
        {
            Debug_Log(cLogMonitor, cLogInfo,("VerifyTim1 Success, checking Iceloader\n"));
            pTim1Hdr = (TimHeader_t  *)pTim1Start;
            pIceloaderStart = (uint8_t*)((uint8_t*)pTim1Start + pTim1Hdr->signedTimSize);
            status = VerifyIceLoaderSign((uint8_t* )pIceloaderStart, IceLength);
            if(status == cEcNoError)
            {
                Debug_Log(cLogMonitor, cLogInfo,("Verify IceLoad_State Success\n"));

            }
        }
    }
    return status;

}


DRAM_CODE
static Error_t FirmwareImage_VerifyTim(uint8_t* pBuffer)
{

    TimEncrypted_t    *pTim0Hdr = (TimEncrypted_t*)pBuffer;
    uint8_t        *pDecryptedBuff = NULL;
    TimEncrypted_t    *pTim1Hdr = NULL;
    uint8_t        *pIceloaderStart = NULL;
    uint8_t        *pTim1Start = NULL;
    Error_t status = cEcError;
    uint32_t segMax = 1;
    uint32_t Tim0_shift, Tim1_shift, IceLength;
    uint32_t Step = Tim0_State;

    while(Step < SBL_State)
    {
        D_PRINTF("[debug]Step:%d\n", Step);
        switch (Step)
        {
            case Tim0_State:
                status = Decrypted_AES(pBuffer, Tim0_State);
                if(status == cEcNoError)
                {
                    pDecryptedBuff = (uint8_t*)((uint8_t*)FW_DDR_BCM_DECRYPTED_DST_ADDR + AES_IV_Size + GCM_AAD_Size);

                    status = FirmwareImage_VerifyTim0(pDecryptedBuff);

                    if(status == cEcNoError)
                    {
                            Debug_Log(cLogMonitor, cLogInfo,("VerifyTim0 Success, checking Tim1\n"));
                            Step++;
                    }

                }

                if(status != cEcNoError)
                {
                    return status;
                }
            break;

            case Tim1_State:
                Debug_Log(cLogMonitor, cLogInfo,("checking Tim1\n"));
                Tim0_shift = pTim0Hdr->EncryptedImageSize;
                pTim1Start = (uint8_t*)((uint8_t*)pTim0Hdr + Tim0_shift + pTim0Hdr->timHeader.blockSize);
                //D_PRINTF("[debug]Tim0_shift:%x pTim0Hdr:%x\n", Tim0_shift, pTim0Hdr->timHeader.blockSize);
                status = Decrypted_AES(pTim1Start, Tim1_State);
                if(status == cEcNoError)
                {
                    pDecryptedBuff = (uint8_t*)((uint8_t*)FW_DDR_BCM_DECRYPTED_DST_ADDR + AES_IV_Size + GCM_AAD_Size);
                    status = FirmwareImage_VerifyTim1(pDecryptedBuff, &IceLength);
                    if(status == cEcNoError)
                    {
                        Debug_Log(cLogMonitor, cLogInfo,("VerifyTim1 Success, checking Iceloader\n"));
                        Step++;
                    }
                }

                if(status != cEcNoError)
                {
                    return status;
                }
            break;

            case IceLoad_State:

                pTim1Hdr = (TimEncrypted_t*)pTim1Start;
                Tim1_shift = pTim1Hdr->EncryptedImageSize;
                //D_PRINTF("[debug]Tim1_shift:%x pTim1Hdr:%x\n", Tim1_shift,  pTim1Hdr->timHeader.blockSize);
                pIceloaderStart = (uint8_t*)((uint8_t*)pTim1Start + Tim1_shift + pTim1Hdr->timHeader.blockSize);

                // TimEncrypted_t *TimHeader   = (TimEncrypted_t*)pIceloaderStart;
                // IceLength = TimHeader->EncryptedImageSize;

                status = Decrypted_AES(pIceloaderStart, IceLoad_State);
                if(status == cEcNoError)
                {
                    D_PRINTF("[debug]VerifyIceLoaderSign\n");
                    pDecryptedBuff = (uint8_t*)((uint8_t*)FW_DDR_BCM_DECRYPTED_DST_ADDR + AES_IV_Size + GCM_AAD_Size);
                    status = VerifyIceLoaderSign((uint8_t* )pDecryptedBuff, IceLength);
                    if(status == cEcNoError)
                    {
                        Debug_Log(cLogMonitor, cLogInfo,("Verify IceLoad_State Success\n"));
                        Step++;
                    }
                }

                if(status != cEcNoError)
                {
                    return status;
                }
            break;

            default:
            break;
        }
    }

    return status;
}


DRAM_CODE
Error_t FirmwareImage_UpdateLoader_RSA3(uint8_t *pBuff, DfwActFlag_t *pActFlag, DfwModule_t *pModule, PlpStatusHandle plpGetStatus)
{
    uint32_t                   address, numberOfBytes;
    uint8_t                    ii;
    Error_t                    error = cEcNoError;

    //error = FirmwareImage_VerifyTim((uint8_t*)pBuff);
    #if (_FWSIGN_ == FWSIGN_AES )
    error = FwSignLib_ImgDecrypt(pBuff, Tim0_State);
    #elif (_FWSIGN_ == FWSIGN_RSA3 )
    error = FirmwareImage_VerifySignTim((uint8_t*)pBuff);
    #endif

    if(error == cEcNoError)
    {
        // TODO: Need confirm update iceloader condition
        Debug_Log(cLogFwImage, cLogInfo,("VerifyTim Success\n"));

        //Debug_Log(cLogFwImage, cLogDebug,("Burn %s Loader : from address: 0x%X\n", pModule->tarName, pBuff));

        numberOfBytes   = ((SFH_LOADER_COUNT/2) * SFLASH_SIZE_SECTOR);
        address         = pModule->addr;

        for(ii = 0; ii < 2; ii++)
        {
            error = FirmwareImage_SaveToNor(address, (uint8_t*)pBuff, numberOfBytes);
            address += ((SFH_LOADER_COUNT/2) * SFLASH_SIZE_SECTOR);
        }

    }
    return error;
}


DRAM_CODE
Error_t FirmwareImage_VerifyBootBin_RSA3(uint8_t* pBuffer)
{
    TimLoadImage_t *BootLoadHeader = NULL;
    Error_t status = cEcNoError;
    uint32_t index, segMax;
    uint32_t FwLength = 0;
    uint32_t FW_Start = 0;
    TimRSAKey_t *pSblRsa =NULL;
    segMax = BootImage_GetSegmentNum(pBuffer);
    if(segMax == WORD_MASK)  return cEcError;
    Debug_Log(cLogMonitor, cLogInfo,("Doing Verfiy SBL Sign\n"));
    for(index = 0; index < segMax; index++)
    {
        if(BootImage_GetSegmentHeader(pBuffer, index, &BootLoadHeader, TRUE, &FwLength, &FW_Start, TRUE) != TRUE)
        {
            Debug_Log(cLogMonitor, cLogInfo,("Fail get Segment\n"));
            return cEcError;
        }
    }
    pSblRsa = (TimRSAKey_t *)(pBuffer + FwLength);
    status = VerifySblSign(pSblRsa, FwLength, (uint32_t*)pBuffer);
    D_PRINTF("[debug] status:%d\n",status);
    return status;
}

static Error_t VerifyIceLoaderSign(uint8_t* pBuffer, uint32_t IceLength)
{
    Error_t status = cEcNoError;
    D_PRINTF("[debug] VerifyIceLoaderSign IceLength:%x\n",IceLength);

    if((*(uint32_t *)pBuffer) != ICELOADER_STRAT)
    {
        D_PRINTF("[debug]pBuffer:%x", *(uint32_t *)pBuffer);
        return cEcError;
    }


    uint32_t* pIceEnd = (uint32_t *)(pBuffer + IceLength);
    TimDigSign_t* pTimDigSign =(TimDigSign_t*)((uint8_t *)pIceEnd - sizeof(TimDigSign_t));
    TimRSAKey_t* pIceRSA = (TimRSAKey_t*)((uint8_t *)pTimDigSign - sizeof(TimRSAKey_t));
    uint32_t VerifySize = 0;
    uint32_t* DigSignAdr =NULL;

    if((pTimDigSign->timHeader.signatureId != TIM_SIGNATURE_SIGN_HEADER) ||
        (pIceRSA->timHeader.signatureId != TIM_SIGNATURE_RSA_HEADER))
    {
        Debug_Log(cLogFwImage, cLogWarning,("Iceloader signature tim error !! \n"));
        return cEcError;
    }

    Clear_DDR_BCM();

    MEM_COPY((void*)FW_DDR_BCM_MODULUS_ADDR, &pIceRSA->key[96], 384 );
    MEM_COPY((void*)FW_DDR_BCM_EXPONENT_ADDR, &pIceRSA->key[0], 384 );


    VerifySize = IceLength - BCM_SIGNATURE_SIZE; //signature size = 0x180

    //Find the DS start address
    DigSignAdr = (uint32_t*)((uint8_t*)pTimDigSign + pTimDigSign->timHeader.blockSize - BCM_SIGNATURE_SIZE);

    MEM_COPY((void*)FW_DDR_BCM_MAIN_CODE_ADDR, pBuffer, VerifySize);
    MEM_COPY((void*)FW_DDR_BCM_SIGNATURE_ADDR, DigSignAdr, BCM_SIGNATURE_SIZE);

    #if (_FWSIGN_ == FWSIGN_AES )
    status = FwSignLib_ImgAuthentication(VerifySize);
    if(status != cEcNoError)
    {
        return cEcError;
    }
    #elif  (_FWSIGN_ == FWSIGN_RSA3 )
    status = HalEhsm_BcmRsassaPssVerify(2, 2, (uint32_t*)FW_DDR_BCM_MODULUS_ADDR, (uint32_t*)FW_DDR_BCM_EXPONENT_ADDR, 0 , (uint32_t*)FW_DDR_BCM_MAIN_CODE_ADDR, VerifySize  , (uint32_t*)FW_DDR_BCM_SIGNATURE_ADDR, NULL);

    #endif

    return status;
}

DRAM_CODE
static Error_t VerifySblSign(TimRSAKey_t* SblRSA, uint32_t FwLength , uint32_t* EncryptionStartAddr)
{
    uint32_t VerifySize = 0;    //  SBL + RSAT + DSNT block without DS
    uint32_t* Verify_FW_Address = NULL;
    TimDigSign_t* pTimDigSign = NULL;
    uint32_t* DigSignAdr =NULL;
    uint32_t error;
    Error_t status = cEcNoError;

    if(SblRSA->timHeader.signatureId != TIM_SIGNATURE_RSA_HEADER)
    {
        return cEcError;
    }
    Clear_DDR_BCM();

    MEM_COPY((void*)FW_DDR_BCM_MODULUS_ADDR, &SblRSA->key[96], 384 );
    MEM_COPY((void*)FW_DDR_BCM_EXPONENT_ADDR, &SblRSA->key[0], 384 );


    pTimDigSign = (TimDigSign_t*)((uint8_t*)SblRSA + SblRSA->timHeader.blockSize);
    if(pTimDigSign->timHeader.signatureId != TIM_SIGNATURE_SIGN_HEADER)
    {
        Debug_Log(cLogFwImage, cLogWarning,("SBL signature tim error !! \n"));
        return cEcError;
    }
    VerifySize = FwLength  + SblRSA->timHeader.blockSize + pTimDigSign->timHeader.blockSize - BCM_SIGNATURE_SIZE;  //signature size = 0x180

    //Find the DS start address
    DigSignAdr = (uint32_t*)((uint8_t*)pTimDigSign + pTimDigSign->timHeader.blockSize - BCM_SIGNATURE_SIZE);
    MEM_COPY((void*)FW_DDR_BCM_MAIN_CODE_ADDR, EncryptionStartAddr, VerifySize);
    MEM_COPY((void*)FW_DDR_BCM_SIGNATURE_ADDR, DigSignAdr, BCM_SIGNATURE_SIZE);

    #if (_FWSIGN_ == FWSIGN_AES )
    // check rsa public key hash in OTP
    status = FwSignLib_ImgAuthentication(VerifySize);
    if(status != cEcNoError)
    {
        return cEcError;
    }
    #elif  (_FWSIGN_ == FWSIGN_RSA3 )
    error = HalEhsm_BcmRsassaPssVerify(2, 2, (uint32_t*)FW_DDR_BCM_MODULUS_ADDR, (uint32_t*)FW_DDR_BCM_EXPONENT_ADDR, 0 , (uint32_t*)FW_DDR_BCM_MAIN_CODE_ADDR, VerifySize  , (uint32_t*)FW_DDR_BCM_SIGNATURE_ADDR, NULL);
    if(error != cStatusSuccess)
    {
        Debug_Log(cLogFwImage, cLogInfo,("SBL RSA Verify Error :%d\n", error));
        status = cEcError;
    }
    else
    {
        status = cEcNoError;
    }
    #endif

    return status;
}




DRAM_CODE
Error_t  FirmwareImage_VerifyFCL_RSA3(uint8_t*pBuff)
{
    FclBlockHeader_t          *fclHeader;
    TimRSAKey_t               *pFclRsa = NULL;
    TimDigSign_t              *pTimDigSign = NULL;
    uint32_t                  *DigSignAdr =NULL;
    fclHeader = (FclBlockHeader_t*)pBuff;
    Error_t                    status = cEcNoError;
    uint32_t numberOfBytes, VerifySize, error;

    Debug_Log(cLogMonitor, cLogInfo,("Doing Verfiy FCL\n"));

    numberOfBytes = fclHeader->blkSize + sizeof(FclBlockHeader_t);
    pFclRsa = (TimRSAKey_t *)((uint8_t*)pBuff + numberOfBytes);
    if(pFclRsa->timHeader.signatureId != TIM_SIGNATURE_RSA_HEADER)
    {
        Debug_Log(cLogFwImage, cLogInfo,("FCL RAS Tim header Error! \n"));
        status = cEcError;
    }
    Clear_DDR_BCM();
    MEM_COPY((void*)FW_DDR_BCM_MODULUS_ADDR, &pFclRsa->key[96], 384 );
    MEM_COPY((void*)FW_DDR_BCM_EXPONENT_ADDR, &pFclRsa->key[0], 384 );


    pTimDigSign = (TimDigSign_t*)((uint8_t*)pFclRsa + pFclRsa->timHeader.blockSize);
    if(pTimDigSign->timHeader.signatureId != TIM_SIGNATURE_SIGN_HEADER)
    {
        Debug_Log(cLogFwImage, cLogInfo,("FCL Signature Tim header Error! \n"));
        status = cEcError;
    }
    VerifySize = numberOfBytes + pFclRsa->timHeader.blockSize + pTimDigSign->timHeader.blockSize - BCM_SIGNATURE_SIZE;  //signature size = 0x180

    //Find the DS start address
    DigSignAdr = (uint32_t*)((uint8_t*)pTimDigSign + pTimDigSign->timHeader.blockSize - BCM_SIGNATURE_SIZE);

    MEM_COPY((void*)FW_DDR_BCM_MAIN_CODE_ADDR, pBuff, VerifySize);
    MEM_COPY((void*)FW_DDR_BCM_SIGNATURE_ADDR, DigSignAdr, BCM_SIGNATURE_SIZE);


    #if (_FWSIGN_ == FWSIGN_AES )
    // check rsa public key hash in OTP
    status = FwSignLib_ImgAuthentication(VerifySize);
    if(status != cEcNoError)
    {
        return cEcError;
    }
    #elif  (_FWSIGN_ == FWSIGN_RSA3 )
    error = HalEhsm_BcmRsassaPssVerify(2, 2, (uint32_t*)FW_DDR_BCM_MODULUS_ADDR, (uint32_t*)FW_DDR_BCM_EXPONENT_ADDR, 0 , (uint32_t*)FW_DDR_BCM_MAIN_CODE_ADDR, VerifySize  , (uint32_t*)FW_DDR_BCM_SIGNATURE_ADDR, NULL);
    if(error != cStatusSuccess)
    {
        Debug_Log(cLogFwImage, cLogInfo,("FCL RSA Verify Error :%d\n", error));
        status = cEcError;
    }
    else
    {
        status = cEcNoError;
    }
    #endif
    return status;
}



DRAM_CODE
Error_t  FirmwareImage_VerifyMain_RSA3(uint8_t* pBuff, uint32_t FwLength)
{
    TimRSAKey_t*  pMainRsa = (TimRSAKey_t* )((uint8_t*)pBuff + FwLength);
    TimDigSign_t* pTimDigSign = NULL;
    uint32_t* DigSignAdr =NULL;
    Error_t status = cEcNoError;
    uint32_t VerifySize, error;
    //Debug_Log(cLogMonitor, cLogInfo,("Doing Verfiy Main,  Main Length:%x\n", FwLength));
    if(pMainRsa->timHeader.signatureId != TIM_SIGNATURE_RSA_HEADER)
    {
        Debug_Log(cLogFwImage, cLogWarning,("Main RAS tim error !! \n"));
        status = cEcError;
        return status;
    }

    Clear_DDR_BCM();

    MEM_COPY((void*)FW_DDR_BCM_MODULUS_ADDR, &pMainRsa->key[96], 384 );
    MEM_COPY((void*)FW_DDR_BCM_EXPONENT_ADDR, &pMainRsa->key[0], 384 );

    pTimDigSign = (TimDigSign_t*)((uint8_t*)pMainRsa + pMainRsa->timHeader.blockSize);
    if(pTimDigSign->timHeader.signatureId != TIM_SIGNATURE_SIGN_HEADER)
    {
        Debug_Log(cLogFwImage, cLogWarning,("Main signature tim error !! \n"));
        status = cEcError;
    }

    VerifySize = FwLength + pMainRsa->timHeader.blockSize + pTimDigSign->timHeader.blockSize - BCM_SIGNATURE_SIZE;  //signature size = 0x180
    // D_PRINTF("[debug]Main VerifySize :%x FwLength:%x pMainRsa:%x  pTimDigSign:%x\n", VerifySize,FwLength ,pMainRsa->timHeader.blockSize, pTimDigSign->timHeader.blockSize);
    DigSignAdr = (uint32_t*)((uint8_t*)pTimDigSign + pTimDigSign->timHeader.blockSize - BCM_SIGNATURE_SIZE);

    MEM_COPY((void*)FW_DDR_BCM_MAIN_CODE_ADDR, pBuff, VerifySize);
    MEM_COPY((void*)FW_DDR_BCM_SIGNATURE_ADDR, DigSignAdr, BCM_SIGNATURE_SIZE);

    #if (_FWSIGN_ == FWSIGN_AES )
    // check rsa public key hash in OTP and verify RSA
    status = FwSignLib_ImgAuthentication(VerifySize);
    if(status != cEcNoError)
    {
        return cEcError;
    }
    #elif  (_FWSIGN_ == FWSIGN_RSA3 )
    error = HalEhsm_BcmRsassaPssVerify(2, 2, (uint32_t*)FW_DDR_BCM_MODULUS_ADDR, (uint32_t*)FW_DDR_BCM_EXPONENT_ADDR, 0 , (uint32_t*)FW_DDR_BCM_MAIN_CODE_ADDR, VerifySize  , (uint32_t*)FW_DDR_BCM_SIGNATURE_ADDR, NULL);
    if(error != cStatusSuccess)
    {
        Debug_Log(cLogFwImage, cLogInfo,("MAIN RSA Verify Error :%d\n", error));
        status = cEcError;
    }
    else
    {
        status = cEcNoError;
    }
    #endif
    return status;
}


DRAM_CODE
Error_t Decrypted_AES(uint8_t *pBuff, uint8_t state)
{
    TimEncrypted_t *TimHeader   = (TimEncrypted_t*)pBuff;
    Error_t         error       = cEcError;

    // Temp using EXPONENT/SIGNATURE/DECRYPTED address
    uint8_t* AES_HEAD_SRC_ADDR      = (uint8_t*)FW_DDR_BCM_DECRYPTED_SRC_ADDR;
    uint8_t* AES_HEAD_DST_ADDR      = (uint8_t*)FW_DDR_BCM_DECRYPTED_DST_ADDR;
    uint8_t* AES_Key_ADDR           = (uint8_t*)FW_DDR_BCM_EXPONENT_ADDR;
    uint8_t* AES_IV_ADDR            = (uint8_t*)FW_DDR_BCM_SIGNATURE_ADDR;
    uint8_t* AES_Token_ADDR         = (uint8_t*)FW_DDR_BCM_SIGNATURE_ADDR + 0x10; //sizeof(AES_IV)

    /*
    if((state == SBL_State) || (state == Tim0_State) || (state == Tim1_State))
    {
        if(TimHeader->timHeader.signatureId == TIM_SIGNATURE_AES_HEADER)
        {
            // clear FW_DDR_BCM_DECRYPTED_SRC_ADDR and FW_DDR_BCM_DECRYPTED_DST_ADDR
            MEM_CLR(AES_HEAD_SRC_ADDR, BCM_AES_DECRYPTED_CODE_SRC_SIZE + BCM_AES_DECRYPTED_CODE_DST_SIZE);

            error = AES_Decrpyt(pBuff, state, AES_HEAD_SRC_ADDR, AES_HEAD_DST_ADDR, AES_Key_ADDR, AES_IV_ADDR, AES_Token_ADDR);

            error = AES_Decrypt(pBuff, state, AES_HEAD_SRC_ADDR, AES_HEAD_DST_ADDR, AES_Key_ADDR, AES_IV_ADDR, AES_Token_ADDR);

        }
    }

    else if(state == IceLoad_State)
    {
        if(TimHeader->timHeader.signatureId == TIM_SIGNATURE_AES_HEADER)
        {
            MEM_CLR(AES_HEAD_SRC_ADDR, BCM_AES_DECRYPTED_CODE_SRC_SIZE + BCM_AES_DECRYPTED_CODE_DST_SIZE);
            error = AES_Decrypt(pBuff, state, AES_HEAD_SRC_ADDR, AES_HEAD_DST_ADDR, AES_Key_ADDR, AES_IV_ADDR, AES_Token_ADDR);
        }
    }

    else if(state == FCL_State)
    {
        D_PRINTF("[debug]FCL_State AES decrypted\n");
        MEM_CLR(AES_HEAD_SRC_ADDR, BCM_AES_DECRYPTED_CODE_SRC_SIZE + BCM_AES_DECRYPTED_CODE_DST_SIZE);
        error = AES_Decrypt(pBuff, state, AES_HEAD_SRC_ADDR, AES_HEAD_DST_ADDR, AES_Key_ADDR, AES_IV_ADDR, AES_Token_ADDR);


    }
    else if(state == Main_State)
    {
        D_PRINTF("[debug]Main_State AES decrypted\n");
        MEM_CLR(AES_HEAD_SRC_ADDR, BCM_AES_DECRYPTED_CODE_SRC_SIZE + BCM_AES_DECRYPTED_CODE_DST_SIZE);
        error = AES_Decrypt(pBuff, state, AES_HEAD_SRC_ADDR, AES_HEAD_DST_ADDR, AES_Key_ADDR, AES_IV_ADDR, AES_Token_ADDR);

    }
    */
    if(TimHeader->timHeader.signatureId == TIM_SIGNATURE_AES_HEADER)
    {
        D_PRINTF("[debug]State: %d decrypted\n",state);
        MEM_CLR(AES_HEAD_SRC_ADDR, BCM_AES_DECRYPTED_CODE_SRC_SIZE + BCM_AES_DECRYPTED_CODE_DST_SIZE);
        error = AES_Decrypt(pBuff, state, AES_HEAD_SRC_ADDR, AES_HEAD_DST_ADDR, AES_Key_ADDR, AES_IV_ADDR, AES_Token_ADDR);
    }
    else
    {
        error = cEcError;
    }
    return error;
}


// AES Decrypted  and save to  AES_HEAD_DST_ADDR
DRAM_CODE
static Error_t AES_Decrypt(uint8_t *pBuffer, uint8_t state, uint8_t* AES_HEAD_SRC_ADDR, uint8_t* AES_HEAD_DST_ADDR, uint8_t* AES_Key_ADDR, uint8_t* AES_IV_ADDR, uint8_t* AES_Token_ADDR)
{

    Error_t  status       = cEcError;


    TimEncrypted_t *TimHeader   = (TimEncrypted_t*)pBuffer;
    uint32_t EncrypTimSize = TimHeader->timHeader.blockSize;

    //uint32_t AesKeySize = TimHeader->KeySize;
    uint32_t AesIvSize = TimHeader->IVSize;
    uint32_t AAD_Size = TimHeader->AADSize;

    uint32_t PlainTestLen = TimHeader->EncryptedImageSize;
    uint8_t* AES_Start_ADDR = pBuffer + (EncrypTimSize - AesIvSize - AAD_Size);


    //uint32_t FwLength, FwLength_align;
    uint32_t  AES_align  = 0x10;
    uint32_t DataLenByte = ALIGN_CEIL(PlainTestLen, AES_align) + AesIvSize + AAD_Size;

    MEM_COPY(AES_HEAD_SRC_ADDR, AES_Start_ADDR, DataLenByte);
    MEM_COPY(AES_IV_ADDR, TimHeader->IVData, AesIvSize);
    /*
        if(state == Tim0_State)
        {
            D_PRINTF("[debug]Decrypted_FW_Header_AES Tim0_State\n");


        }
        else if(state == Tim1_State)
        {
            D_PRINTF("[debug]Decrypted_FW_Header_AES Tim1_State\n");

        }
        else if(state == IceLoad_State)
        {
            D_PRINTF("[debug]Decrypted_FW_Header_AES iceLoader_State\n");

            //MEM_COPY(AES_HEAD_SRC_ADDR, AES_Start_ADDR, PlainTestLen);
        }
        else if(state == SBL_State)
        {
            D_PRINTF("[debug]Decrypted_FW_Header_AES SBL_State\n");
            //MEM_COPY(AES_Key_ADDR, AESKET, AesKeySize);
            // MEM_COPY(AESIVKEY, AES_IV_ADDR, AesIvSize);

            ////
            uint32_t* test = AES_IV_ADDR;
            D_PRINTF("[debug]AesIvSize:%d \n", AesIvSize);
            for(uint8_t ii = 0 ; ii < 4 ; ii++)
            {
                D_PRINTF("[debug]%x \n", *(test + ii));
            }
            ////
        }
        else if((state == FCL_State) || (state == Main_State))
        {
            // MEM_COPY(AES_HEAD_SRC_ADDR, pBuffer, DataLenByte);
            // MEM_COPY(AES_IV_ADDR, AESIVKEY, 16);


            uint32_t* test = (uint32_t* )AES_IV_ADDR;
            for(uint8_t ii = 0 ; ii < 4 ; ii++)
            {
                D_PRINTF("[debug] AES_IV_ADDR %x \n", *(test + ii));
            }
        }

    */

    status = FwSignLib_DecryptAuthentication((uint32_t*)AES_HEAD_SRC_ADDR, (uint32_t*)AES_HEAD_DST_ADDR, (PlainTestLen - GCM_Tag_Size), state, (uint32_t*)AES_Key_ADDR,(uint8_t*) AES_IV_ADDR, (uint8_t*)AES_Token_ADDR);

    return status;
}

DRAM_CODE
static Error_t  VerifytimSign(uint8_t*pBuff, uint8_t* TimRsaHdr, uint8_t* pTimDigSign)
{
    Error_t status = cEcNoError;
    uint32_t error;
    uint32_t VerifySize = 0;
    TimRSAKey_t *pTimRsa = (TimRSAKey_t *)TimRsaHdr;
    TimDigSign_t *DigSignHdr;

    Clear_DDR_BCM();

    MEM_COPY((void*)FW_DDR_BCM_MODULUS_ADDR, &pTimRsa->key[96], 384 );
    MEM_COPY((void*)FW_DDR_BCM_EXPONENT_ADDR, &pTimRsa->key[0], 384 );

    VerifySize = pTimDigSign - pBuff + sizeof(TimDigSign_t) - BCM_SIGNATURE_SIZE;
    //D_PRINTF("[debug]Verifytim0ign pBuff:%x   pTimDigSign:%x    VerifySize:%x\n", pBuff, pTimDigSign, VerifySize);

    MEM_COPY((void*)FW_DDR_BCM_MAIN_CODE_ADDR, pBuff, VerifySize);  //FW_DDR_BCM_MAIN_CODE_ADDR is without DS

    DigSignHdr = ( TimDigSign_t *)pTimDigSign;
    MEM_COPY((void*)FW_DDR_BCM_SIGNATURE_ADDR, DigSignHdr->DS, BCM_SIGNATURE_SIZE);


    #if (_FWSIGN_ == FWSIGN_AES )
    //check rsa public key hash in OTP
    status = FwSignLib_ImgAuthentication(VerifySize);
    if(status != cEcNoError)
    {
        return cEcError;
    }
    #elif (_FWSIGN_ == FWSIGN_RSA3 )

    error = HalEhsm_BcmRsassaPssVerify(2, 2, (uint32_t*)FW_DDR_BCM_MODULUS_ADDR, (uint32_t*)FW_DDR_BCM_EXPONENT_ADDR, 0 , (uint32_t*)FW_DDR_BCM_MAIN_CODE_ADDR, VerifySize  , (uint32_t*)FW_DDR_BCM_SIGNATURE_ADDR, NULL);
    if(error != cStatusSuccess)
    {
        Debug_Log(cLogFwImage, cLogInfo,("Tim0 RSA Verify Error :%d\n", error));
        status = cEcError;
    }
    #endif
    return status;
}

DRAM_CODE
static void Clear_DDR_BCM(void)
{
    MEM_CLR((void*)FW_DDR_BCM_MODULUS_ADDR, BCM_MODULUS_SIZE);
    MEM_CLR((void*)FW_DDR_BCM_EXPONENT_ADDR, BCM_EXPONENT_SIZE);
    MEM_CLR((void*)FW_DDR_BCM_MAIN_CODE_ADDR, BCM_MAIN_CODE_SIZE);
    MEM_CLR((void*)FW_DDR_BCM_SIGNATURE_ADDR, BCM_SIGNATURE_SIZE);
}

DRAM_CODE
static void Clear_DDR_BCM_DECRYPTED(void)
{
    MEM_CLR((void*)FW_DDR_BCM_KEY_IV_ADDR, BCM_KEY_IV_SIZE);
    MEM_CLR((void*)FW_DDR_BCM_DECRYPTED_SRC_ADDR, BCM_AES_DECRYPTED_CODE_SRC_SIZE);
    MEM_CLR((void*)FW_DDR_BCM_DECRYPTED_DST_ADDR, BCM_AES_DECRYPTED_CODE_DST_SIZE);
}

DRAM_CODE
void FWSignLib_ClearExit(void)
{
    Clear_DDR_BCM();
    Clear_DDR_BCM_DECRYPTED();
}


DRAM_CODE
static Error_t FwSignLib_DecryptAuthentication(uint32_t* pSrc, uint32_t* pDst, uint32_t dataLenByte, uint8_t state,  uint32_t* pKey, uint8_t* pIv, uint8_t* Token)
{
    Error_t  status;
    status = HalEhsm_BcmAesZeroize();
    if(status != cEcNoError)
    {
        Debug_Log(cLogMonitor, cLogDebug, ("[debug]HalEhsm_BcmAesZeroize error status:%d\n", status));

        return status;
    }

    status = HalEhsm_EncryptedBootInit(cAesGcm256, cAesDecrypt, AES_IV_Size, NULL, 8, 16);
    if(status != cEcNoError)
    {
        Debug_Log(cLogMonitor, cLogDebug, ("[debug]EncryptedBootInit error status:%d\n", status));

        return status;
    }
    MEM_COPY(Token, &token, sizeof(Token_t));

    if(state == Tim0_State)
    {

        HalEhsm_EncryptedBootLoadKey(cAesGcm256, cKak, OTP_AES_KeyID, (Token_t*)Token);

        HalEhsm_BcmAesProcess(pSrc, pDst, dataLenByte, 1, 1000000000, 1, NULL, NULL);

            // uint32_t *test = (uint32_t)pDst;
            // for(uint32_t ii = 0 ; ii < 20 ; ii++)
            // {
            //     D_PRINTF("[debug]Tim0_State first %x\n", *(test + ii));
            // }


    }
    else if(state == Tim1_State)
    {
        HalEhsm_EncryptedBootLoadKey(cAesGcm256, cCsk, tim0_wrap_keyId, (Token_t*)Token);

        HalEhsm_BcmAesProcess(pSrc, pDst, dataLenByte, 1, 1000000000, 1, NULL, NULL);


    }
    else if((state == IceLoad_State) ||  (state == SBL_State) || (state == FCL_State) || (state == Main_State))
    {
        if(state == IceLoad_State)
        {

            HalEhsm_EncryptedBootLoadKey(cAesGcm256, cCsk, tim1_wrap_keyId, (Token_t*)Token);

            HalEhsm_BcmAesProcess(pSrc, pDst, dataLenByte, 1, 1000000000, 1, NULL, NULL);

        }
        else if(state == SBL_State)
        {

            HalEhsm_EncryptedBootLoadKey(cAesGcm256, cCsk, tim1_wrap_keyId, (Token_t*)Token);

            HalEhsm_BcmAesProcess(pSrc, pDst, dataLenByte, 1, 1000000000, 1, NULL, NULL);
        }
        else if(state == FCL_State)
        {

            HalEhsm_EncryptedBootLoadKey(cAesGcm256, cCsk, tim1_wrap_keyId, (Token_t*)Token);

            HalEhsm_BcmAesProcess(pSrc, pDst, dataLenByte, 1, 1000000000, 1, NULL, NULL);
        }
        else if(state == Main_State)
        {

            HalEhsm_EncryptedBootLoadKey(cAesGcm256, cCsk, tim1_wrap_keyId, (Token_t*)Token);

            HalEhsm_BcmAesProcess(pSrc, pDst, dataLenByte, 1, 1000000000, 1, NULL, NULL);

                // uint32_t *test = (uint32_t)pDst;
                // for(uint32_t ii = 0 ; ii < 20 ; ii++)
                // {
                //     D_PRINTF("[debug]Main_State second %x\n", *(test + ii));
                // }

        }
    }

    return status;
}

DRAM_CODE
static Error_t GetWrapKey(TimAesKey_t* TimAESHdr, uint8_t state)
{

    Error_t status = cEcNoError;
    uint8_t* AESIV_KEY = (uint8_t*)FW_DDR_BCM_KEY_IV_ADDR;
    uint8_t* AES_KEY =  AESIV_KEY + 16;
    uint8_t* Token = AES_KEY + 0x100;

    MEM_CLR(AESIV_KEY, BCM_KEY_IV_SIZE);

    // TimAESHdr->Key (key wrap) = 8byte + wrap_key (32btye)
    MEM_COPY(AESIV_KEY, &(TimAESHdr->Key[0]), 8);
    MEM_COPY(AES_KEY, &(TimAESHdr->Key[8]), 32);
    MEM_COPY(Token,  &token, sizeof(Token_t));
    if(state == Tim0_State)
    {
        status = HalEhsm_EncryptedBootUnwrapKey(cKak, OTP_AES_KeyID, (Token_t*)Token, cAesGcm256, (uint32_t*)AESIV_KEY , (uint32_t*)AES_KEY);
        if(status != cStatusSuccess)
        {
            Debug_Log(cLogMonitor, cLogInfo,("Tim0 wrap error status:%d\n",status));
        }
    }
    else if(state == Tim1_State)
    {
        status = HalEhsm_EncryptedBootUnwrapKey(cCsk, tim0_wrap_keyId, (Token_t*)Token, cAesGcm256, (uint32_t*)AESIV_KEY ,  (uint32_t*)AES_KEY );
        if(status != cStatusSuccess)
        {
           Debug_Log(cLogMonitor, cLogInfo,("Tim1 wrap error status:%d\n",status));
        }
    }

    return status;
}


DRAM_CODE
static Error_t FwSignLib_ImgAuthentication(uint32_t VerifySize)
{

    Error_t status = cEcNoError;
    DsaKeyTokenPair_t *pPubkey = (DsaKeyTokenPair_t *)FW_DDR_BCM_KEY_IV_ADDR;
    MEM_CLR(pPubkey, sizeof(DsaKeyTokenPair_t));
    MEM_COPY(pPubkey, &RSA_Public_KEY, sizeof(DsaKeyTokenPair_t));
    MEM_COPY(pPubkey->asym_key.pkcsPubKey.mod ,(void*)FW_DDR_BCM_MODULUS_ADDR, 384 );
    MEM_COPY(pPubkey->asym_key.pkcsPubKey.exp ,(void*)FW_DDR_BCM_EXPONENT_ADDR, 384 );

    status = HalEhsm_SecureBootAuthentication(cPkcsPssSha256_3K, cKak, pPubkey, cMessage, (uint32_t*)FW_DDR_BCM_MAIN_CODE_ADDR, VerifySize, (uint32_t*)FW_DDR_BCM_SIGNATURE_ADDR, NULL);
    return status;
}

DRAM_CODE
uint32_t GetBlockSize(uint8_t *pBuff)
{
    uint32_t numberOfBytes = 0;
    TimEncrypted_t *TimHeader   = (TimEncrypted_t*)pBuff;
    numberOfBytes = TimHeader->EncryptedImageSize + sizeof(TimEncrypted_t);
    return numberOfBytes;
}

DRAM_CODE
static Error_t FirmwareImage_Verify_ALL_Bin_RSA3(uint8_t* pBuff, uint32_t FwLength)
{
    //Find the sign address, because Xmoden will align 128 Byte.
    uint32_t ii;
    uint8_t* pEndBin = (uint8_t *)pBuff + FwLength;
    uint8_t* pBinOffset = pEndBin - 0x80;
    uint8_t* pEndDigSign = pBinOffset;
    for(ii = 0 ; ii< (128/4) ; ii++)
    {
        //D_PRINTF("[debug]%x\n ", *((uint32_t *)pBinOffset + ii));
        // Xmoden will padding 0x1A for every byte, until align 128 Byte
        if((*((uint32_t *)pBinOffset + ii)) ==  0x1A1A1A1A)
        {
            //D_PRINTF("[debug]bin offset:%d,  %x\n", ii, *((uint32_t *)pBinOffset + ii));
            pEndDigSign =  pBinOffset + ii*4 ;
            FwLength = FwLength - 0x80 +  ii*4;
            break;
        }
    }


    TimRSAKey_t*  pMainRsa = (TimRSAKey_t* )(pEndBin);
    TimDigSign_t* pTimDigSign = NULL;
    uint32_t* DigSignAdr =NULL;
    Error_t status = cEcNoError;
    uint32_t VerifySize, error;
    //Debug_Log(cLogMonitor, cLogInfo,("Doing Verfiy Vail.bin,  bin Length:%x\n", FwLength));
    if(pMainRsa->timHeader.signatureId != TIM_SIGNATURE_RSA_HEADER)
    {
        Debug_Log(cLogFwImage, cLogWarning,("Main RAS tim error !! \n"));
        status = cEcError;
    }

    Clear_DDR_BCM();
    MEM_COPY((void*)FW_DDR_BCM_MODULUS_ADDR, &pMainRsa->key[96], 384 );
    MEM_COPY((void*)FW_DDR_BCM_EXPONENT_ADDR, &pMainRsa->key[0], 384 );

    pTimDigSign = (TimDigSign_t*)((uint8_t*)pMainRsa + pMainRsa->timHeader.blockSize);
    if(pTimDigSign->timHeader.signatureId != TIM_SIGNATURE_SIGN_HEADER)
    {
        Debug_Log(cLogFwImage, cLogWarning,("Vail.bin signature tim error !! \n"));
        status = cEcError;
    }

    VerifySize = FwLength - BCM_SIGNATURE_SIZE;  //signature size = 0x180
    // D_PRINTF("[debug]Vail.bin VerifySize :%x FwLength:%x pMainRsa:%x  pTimDigSign:%x\n", VerifySize,FwLength ,pMainRsa->timHeader.blockSize, pTimDigSign->timHeader.blockSize);
    DigSignAdr = (uint32_t*)((uint8_t*)pTimDigSign + pTimDigSign->timHeader.blockSize - BCM_SIGNATURE_SIZE);

    MEM_COPY((void*)FW_DDR_BCM_MAIN_CODE_ADDR, pBuff, VerifySize);
    MEM_COPY((void*)FW_DDR_BCM_SIGNATURE_ADDR, DigSignAdr, BCM_SIGNATURE_SIZE);

    // Do hash first, Do SHA for all the vail.bin


    error = HalEhsm_BcmRsassaPssVerify(cPkcsRsa3k, cSha384, (uint32_t*)FW_DDR_BCM_MODULUS_ADDR, (uint32_t*)FW_DDR_BCM_EXPONENT_ADDR, 0 , (uint32_t*)FW_DDR_BCM_MAIN_CODE_ADDR, VerifySize  , (uint32_t*)FW_DDR_BCM_SIGNATURE_ADDR, NULL);
    if(error != cStatusSuccess)
    {
        Debug_Log(cLogFwImage, cLogInfo,("MAIN RSA Verify Error :%d\n", error));
        status = cEcError;
    }

    return status;
}

DRAM_CODE
Error_t FwVerifyAllBinSign(uint8_t* pBuff, uint32_t FwLength)
{
    Error_t       error ;
    error = FirmwareImage_Verify_ALL_Bin_RSA3(pBuff, FwLength);

    if(error == cEcError)
    {
        Debug_Log(cLogFwImage, cLogInfo,("All vail.bin RSA verify fail\n"));
    }
    return error;
}


DRAM_CODE
Error_t FwSignLib_ImgDecrypt(uint8_t *pBuff, uint8_t state)
{
    Error_t       error = 0;
    uint8_t        *pDecryptedBuff = NULL;
    TimEncrypted_t    *pTim1Hdr = NULL;
    uint8_t        *pTim1Start = NULL;
    uint32_t numberOfBytes, numberOfBytes_align;
    uint32_t Step = state;

    if(Step < SBL_State)
    {
        error = FirmwareImage_VerifyTim((uint8_t*)pBuff);
    }
    else if(Step == SBL_State)
    {
        error = Decrypted_AES(pBuff, state);
        if(error != cEcNoError)
        {
            return cEcError;
        }
        pDecryptedBuff = (uint8_t*)((uint8_t*)FW_DDR_BCM_DECRYPTED_DST_ADDR + AES_IV_Size + GCM_AAD_Size);
        error = FirmwareImage_VerifyBootBin_RSA3((uint8_t*)pDecryptedBuff);
    }
    else if(Step == FCL_State)
    {
        error = Decrypted_AES(pBuff, state);
        if(error != cEcNoError)
        {
            return cEcError;
        }
        pDecryptedBuff = (uint8_t*)((uint8_t*)FW_DDR_BCM_DECRYPTED_DST_ADDR + AES_IV_Size + GCM_AAD_Size);
        error  = FirmwareImage_VerifyFCL_RSA3(pDecryptedBuff);
    }
    else if(Step == Main_State)
    {
        error = Decrypted_AES(pBuff, state);
        if(error != cEcNoError)
        {
            return cEcError;
        }
        pDecryptedBuff = (uint8_t*)((uint8_t*)FW_DDR_BCM_DECRYPTED_DST_ADDR + AES_IV_Size + GCM_AAD_Size);
        numberOfBytes = ((BootRomHeader_t*)pDecryptedBuff)->sourceAddress + ((BootRomHeader_t*)pDecryptedBuff)->blockSize;
        numberOfBytes_align = ALIGN_CEIL(numberOfBytes, 512);

        error = FirmwareImage_VerifyMain_RSA3((uint8_t*)pDecryptedBuff, numberOfBytes_align);
    }
    return error;
}



//-----------------------------------------------------------------------------
/**
    @brief  Verify Main code AES, RSA, Key Hash from Nor

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
#if (_CLUSTER_ != _EX_CLUSTER_)
DRAM_CODE
Error_t Boot_Verify_Main(uint8_t loadFrom, uint32_t* pBuffer)
{
    Error_t state = cEcNoError;
    uint8_t error;
    uint32_t numOfBytes, FwLength, FwLength_align;

    if(loadFrom == FromNand)
    {
        Debug_Log(cLogSystem, cLogInfo, ("Decryted / Verify RSA Main Image form NAND\n"));

        #if (_FWSIGN_ == FWSIGN_AES)
        state = Decrypted_AES((uint8_t *)pBuffer, Main_State);
        if(state != cEcNoError)
        {
            Debug_Log(cLogSystem, cLogInfo, ("Verify Main Image  decryted fail\n"));
            //TODO: security boot failed
            return TRUE;
        }
        BootRomHeader_t* pDecryptedBuff = (BootRomHeader_t*)(FW_DDR_BCM_DECRYPTED_DST_ADDR + AES_IV_Size + GCM_AAD_Size);
        FwLength = pDecryptedBuff->sourceAddress + pDecryptedBuff->blockSize;
        FwLength_align = ALIGN_CEIL(FwLength, 512);

        state = FirmwareImage_VerifyMain_RSA3((uint8_t *)pDecryptedBuff, FwLength_align);
        #elif (_FWSIGN_ == FWSIGN_RSA3)
        BootRomHeader_t* pRSABuff = (BootRomHeader_t*)pBuffer;
        FwLength = pRSABuff->sourceAddress + pRSABuff->blockSize;
        FwLength_align = ALIGN_CEIL(FwLength, 512);
        state = FirmwareImage_VerifyMain_RSA3((uint8_t *)pRSABuff, FwLength_align);
        FwLength = FwLength_align + sizeof(TimRSAKey_t) + sizeof(TimDigSign_t);
        #endif
        if(state != cEcNoError)
        {
            Debug_Log(cLogSystem, cLogInfo, ("Verify Main Image RSA fail\n"));
            //TODO: security boot failed
            return TRUE;
        }
    }


    else if (loadFrom == FromNor)
    {
        typedef struct{
            uint32_t version;
            uint32_t addr;
            uint32_t buffer;
            uint8_t  csum32mismatch;
        }MainInfo_t;
        BEGIN_MULTI_CS(cSpinLockFwDramMemory)
        MainInfo_t MainInfo={0, SFH_ADDR(FW), HW_DDR_R8DWFW_ADDR, 1};

        uint8_t idx;
        SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
        SfDeviceIndex_t deviceId = cSfDeviceIndex0;

        uint8_t *pDecryptedBuff;
        uint8_t slotFailState = cBootSlot_AllPass;
        Debug_Log(cLogSystem, cLogInfo, ("Verify Main Image form NOR\n"));

        numOfBytes = SFH_SECTOR_CNT(FW) * SFLASH_SIZE_SECTOR;
        D_PRINTF("[debug] Verify_Main numOfBytes:%d\n", numOfBytes);

        state = HalSflash_Read(deviceId, (uint8_t*)MainInfo.buffer, MainInfo.addr, numOfBytes, pSfDevices);
        if (state == cEcNoError)
        {
            #if (_FWSIGN_ == FWSIGN_AES)
                error = Decrypted_AES((uint8_t *)MainInfo.buffer, Main_State);
                if (error != cEcNoError)
                {
                    Debug_Log(cLogMediaEcu, cLogWarning, ("[SBL] 0x%01x\n", gSblSecureBootFail));
                    return cEcError;
                }
                BootRomHeader_t * pBootHdr  = (BootRomHeader_t *)(FW_DDR_BCM_DECRYPTED_DST_ADDR + AES_IV_Size + GCM_AAD_Size);
                FwLength = pBootHdr->sourceAddress + pBootHdr->blockSize;
                FwLength_align = ALIGN_CEIL(FwLength, 512);

                state  = FirmwareImage_VerifyMain_RSA3((uint8_t *)pBootHdr, FwLength_align);

            #elif (_FWSIGN_ == FWSIGN_RSA3)
                BootRomHeader_t * pBootHdr = (BootRomHeader_t *)MainInfo.buffer;
                FwLength = pBootHdr->sourceAddress + pBootHdr->blockSize;
                FwLength_align = ALIGN_CEIL(FwLength, 512);
                state  = FirmwareImage_VerifyMain_RSA3((uint8_t *)MainInfo.buffer, FwLength_align);
                FwLength = FwLength_align + sizeof(TimRSAKey_t) + sizeof(TimDigSign_t);
            #endif
        }

        END_MULTI_CS(cSpinLockFwDramMemory)

        #if 0
        // Decryption has failed in slot(s)
        Debug_Log(cLogSystem, cLogInfo,  ("[FW] Slot encrypt fail state: %d\n", slotFailState));
        if (slotFailState)
        {
            // Both slots failed
            if (slotFailState == cBootSlot_BothFail)
            {
                // Raise smbus bit: Secure boot failed status
                gSblSecureBootFail = TRUE;
                Debug_Log(cLogMediaEcu, cLogWarning, ("[SBL] 0x%01x\n", gSblSecureBootFail));
                return cEcError;
            }
            // Only one of the slots failed
            else
            {
                numOfBytes = ALIGN_CEIL(numOfBytes, SFLASH_SIZE_SECTOR);
                // slot 0 failed, use slot 1 to overwrite slot 0
                if (slotFailState == cBootSlot_Slot0Fail)
                {
                    numOfBytes = (SFH_SECTOR_CNT(FW) / 2) * SFLASH_SIZE_SECTOR;
                    error = HalSflash_Read(deviceId, (uint8_t*)MainInfo.buffer, MainInfo.addr, numOfBytes, pSfDevices);
                    // Debug_Log(cLogSystem, cLogInfo, ("[FW] Slot 0 Failed, re-read from slot 1, error = %x\n", error));
                    error = FirmwareImage_SaveToNor(MainInfo.addr, (uint8_t*)MainInfo.buffer, numOfBytes);
                    Debug_Log(cLogSystem, cLogInfo, ("[FW] Copying slot 1 to overwrite to slot 0, error = %x\n", error));

                    error = slotFailState;
                    return error;
                }
                // slot 1 failed, use slot 0 to overwrite slot 1
                else
                {
                    numOfBytes = (SFH_SECTOR_CNT(FW) / 2) * SFLASH_SIZE_SECTOR;
                    error = HalSflash_Read(deviceId, (uint8_t*)MainInfo.buffer, MainInfo.addr, numOfBytes, pSfDevices);
                    // Debug_Log(cLogSystem, cLogInfo, ("[FW] Slot 1 Failed, re-read from slot 0, error = %x\n", error));
                    error = FirmwareImage_SaveToNor(MainInfo.addr, (uint8_t*)MainInfo.buffer, numOfBytes);
                    Debug_Log(cLogSystem, cLogInfo, ("[FW] Copying slot 0 to overwrite to slot 1, error = %x\n", error));

                    error = slotFailState;
                    return error;
                }
            }
        }
        #endif
    }
    return state;
}

DRAM_CODE
static Error_t FwCopy(uint32_t dir, uint8_t* pBuffer, uint32_t size)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t srcAddr, dstAddr, retryCnt = 3, BlockCnt;
    Error_t error = cEcNoError;

    // dir: 0 -> copy Ldpc0 to Ldpc1, 1 -> copy Ldpc1 to Ldpc0
    if(dir)
    {
        srcAddr = SFH_ADDR(FW) + ((SFH_SECTOR_CNT(FW) / 2) * SFLASH_SIZE_SECTOR);
        dstAddr = SFH_ADDR(FW);
    }
    else
    {
        srcAddr = SFH_ADDR(FW);
        dstAddr = SFH_ADDR(FW) + ((SFH_SECTOR_CNT(FW) / 2) * SFLASH_SIZE_SECTOR);
    }

    // Erase
    BlockCnt = (size / BLOCK_SIZE_64K);
    if((error = HalSflash_Erase64KBlock(deviceId, dstAddr, BlockCnt, retryCnt, cWaitForCompletion, pSfDevices)) == cEcNoError)
    {
        // Copy src to dst
        error = HalSflash_Program(deviceId, (void*)pBuffer, dstAddr, size, pSfDevices);
    }

    if(error != cEcNoError)
    {
        D_PRINTF("[FW]: Copy dir[%d] fail\n", dir);
    }
    return error;
}
#endif

DRAM_CODE
void FwSigLib_OneTimeInit(void)
{
    FWSignLib_ClearExit();

    // 1. Do the ehsm self test

    // RSA3K + SHA256
    Error_t error = cEcNoError;
    uint32_t *pExponent = (uint32_t *)FW_DDR_BCM_EXPONENT_ADDR;
    uint32_t *pModulus = (uint32_t *)FW_DDR_BCM_MODULUS_ADDR;
    uint32_t *pMessage = (uint32_t *)FW_DDR_BCM_MAIN_CODE_ADDR;
    uint32_t *pSignature = (uint32_t *)FW_DDR_BCM_SIGNATURE_ADDR;
    uint32_t messageByte = sizeof(Message);

    MEM_COPY(pExponent, Exponent, BCM_EXPONENT_SIZE);
    MEM_COPY(pModulus, Modulus, BCM_MODULUS_SIZE);
    MEM_COPY(pMessage, Message, messageByte);
    MEM_COPY(pSignature, Signature, BCM_SIGNATURE_SIZE);
/*
    Debug_DumpMemU8((uint32_t)pExponent, BCM_EXPONENT_SIZE);
    Debug_DumpMemU8((uint32_t)pModulus, BCM_MODULUS_SIZE);
    Debug_DumpMemU8((uint32_t)pMessage, messageByte);
    Debug_DumpMemU8((uint32_t)pSignature, BCM_SIGNATURE_SIZE);
    D_PRINTF("messageByte|%d\n", messageByte);
*/
    error = HalEhsm_BcmRsassaPssVerify(cPkcsRsa3k, cSha256, pModulus, pExponent, cMessage, pMessage, messageByte, pSignature, NULL);

    if (cEcNoError != error)
    {
        D_PRINTF("HalEhsm_BcmRsassaPssVerify Error (SHA256)!|%d\n", error);
    }
    else
    {
        D_PRINTF("HalEhsm_BcmRsassaPssVerify Success (SHA256)!|%d\n", error);
    }


    // #if (_FWSIGN_ == FWSIGN_AES)
    // // AES-GCM
    // error = cEcNoError;

    // #endif

    FWSignLib_ClearExit();
}
