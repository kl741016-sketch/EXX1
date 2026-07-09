//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

#ifndef __TIM_LIB_H__
#define __TIM_LIB_H__

#include <stdint.h>
#include <stddef.h>
#include "eHSM.h"

#define STR_INDIR(x) #x
#define STR(x) STR_INDIR(x)

#define SECURE_TIM                            1
#define ENCRYPTED_TIM                         2
#define MEASURED_TIM                          4
#define ROOT_TIM                              8

#define TIM_NO_ERROR                          0
#define TIM_HEADER_STRUCT_ID_ERROR            1
#define TIM_CHECKSUM_FAILED                   2
#define TIM_NEXT_BLK_NOT_FOUND                3
#define TIM_IMAGE_NOT_FOUND                   4
#define TIM_IMAGE_HASH_CSUM_MISMATCH          5
#define TIM_IMAGE_HASH_MISMATCH               6
#define TIM_UNWRAPKEY_BLK_NOT_FOUND           7
#define TIM_TOKEN_NOT_FOUND                   8
#define TIM_MEM_ALLOC_FAILED                  9
#define TIM_BUFFER_NOT_ALIGNED                10
#define TIM_UNKNOWN_HASH_ALG                  11
#define TIM_UNKNOWN_DS_ALG                    12
#define TIM_UNKNOWN_KEY_LENGTH                13
#define TIM_UNKNOWN_AES_ALG                   14
#define TIM_KEY_NOT_FOUND                     15
#define TIM_UNTRUSTED_ERROR                   16
#define TIM_SIZE_ERROR                        17
#define TIM_OVERSIZE_ERROR                    18
#define TIM_KEY_UNKNOWALG_ERROR               19
#define TIM_MEASUREMENT_MISMATCH              20
#define TIM_DIGITAL_SIG_UE                    21
#define TIM_KEYID_MISMATCH_ERROR              22
#define TIM_VERIFY_PIE_IMAGE_FAIL             23
#define TIM_LOADER_VERSION_MISMATCH           24
#define TIM_MAIN_FW_VERSION_MISMATCH          25

// Different categories of errors
typedef enum
{
    EHSM_ERRORS     = 0x0000, // Errors directly from eHSM passed through to application
    TIM_ERRORS      = 0x0001, // Errors from TIM library calls
    SECURITY_ERRORS = 0x0002, // Errors from eHSM driver code but not directly from eHSM
} ERROR_MODULE_T;

typedef enum
{
    TIM_OPERATION_HEADER                = 1,
    TIM_OPERATION_LOADIMAGE             = 2,
    TIM_OPERATION_HASHIMAGE             = 3,
    TIM_OPERATION_DSIMAGE               = 4,
    TIM_OPERATION_DECRYPTIMAGE          = 5,
    TIM_OPERATION_DSTIM                 = 6,
    TIM_OPERATION_LOADTIM               = 7,
    TIM_OPERATION_LOADLINKEDTIM         = 8,
    TIM_OPERATION_DECOMPRESSIMAGE       = 9,
    TIM_OPERATION_KEY                   = 10,
    TIM_OPERATION_LINKTOTIM             = 11,
    TIM_OPERATION_CORECONTROL           = 12,
    TIM_OPERATION_TR_MANIFEST           = 13,
    TIM_OPERATION_INS_BLOCK             = 14,
    TIM_OPERATION_FUNC_BLOCK            = 15,
    TIM_OPERATION_DATA_BLOCK            = 16,
    TIM_OPERATION_MEDIA_IOCTL           = 17,
    TIM_OPERATION_KEY_MANIFEST          = 18,
    TIM_OPERATION_JTAG_CONTROL          = 19,
    TIM_OPERATION_KEY_REVOKE            = 20,
    TIM_OPERATION_LOADCOMPOUNDIMAGE     = 21,
    TIM_OPERATION_ENCRYPTED_HEADER      = 22,
    TIM_OPERATION_LOAD_IMG_TO_CORE      = 23,
    TIM_OPERATION_HASH_XIP_IMAGE        = 24,
    TIM_OPERATION_VERIFYCOMPOUNDIMAGE   = 25,
    TIM_OPERATION_LOAD_LINKED_ENC_TIM   = 26,
    TIM_OPERATION_LOAD_ENC_TIM          = 27,
    TIM_OPERATION_INTERNAL_AES_KEY      = 28,
    TIM_OPERATION_VERIFY_PIE            = 29,
    TIM_OPERATION_EIH_WITH_SCHEME       = 30,
    TIM_OPERATION_TIM_DS_NO_TOKEN       = 31,
    TIM_OPERATION_KEY_WITH_TOKEN        = 32,
    TIM_OPERATION_MANIFEST_WITH_TOKEN   = 33,
    TIM_OPERATION_UNWRAP_KEY            = 34,
    TIM_OPERATION_MEASURED_HEADER       = 35,
    TIM_OPERATION_MEASURE_IMAGE         = 36,
    TIM_OPERATION_OPAQUE_DATA           = 37,
    TIM_OPERATION_MANIFEST_VAR_DATA     = 38,

    TIM_OPERATION_MAXOPERATIONS,
} TIM_OPERATION_T;

typedef struct
{
    uint32_t totalSize;
    uint32_t unsignedSize;
    uint32_t encryptionSize;
    uint32_t measureSize;
} TIM_SizeInfo;

typedef struct
{
    uint16_t    majVer;
    uint16_t    buildNum;
    uint16_t    alignLen;
    uint8_t     eHSMArch;
    char        *pArch;
    char        *pArchName;
} TIMLib_Info;

// Non-secure calls
uint32_t TIM_CheckSum(void *pStart);
uint32_t TIM_GetSize(void *pStartTim, TIM_SizeInfo *pSizeInfo);
uint32_t TIM_ProcessInstructionBlock(void *pInsBlock, void *pStartofTIM);
uint32_t TIM_GetNextTIMBlock(void *pStartofTIM, void *pCurBlockPtr, void **pNextBlock);

void TIM_GetLibInfo(TIMLib_Info *plibinfo);

// Secure calls
uint32_t TIM_VerifyTIMDS(void *pStartofTIM);
uint32_t TIM_HashImage(void *pStartofTim, void *pHashBlock);
uint32_t TIM_UnwrapKey(void *pStartofTIM, uint32_t keyID);
uint32_t TIM_VerifyKey(void *pStartofTIM, void *pKeyBlock);
uint32_t TIM_HashParticularImage(void *pHashBlock, size_t imageAddr, uint32_t imgSize, uint32_t endian_swap);
uint32_t TIM_DecryptTim(void *pStartofTim, void *pOutputaddr);
uint32_t TIM_DecryptImage(void *pStartofTim, void *pDecryptBlock, void *pOutputaddr);
uint32_t TIM_MeasureTim(void *pStartofTim, DICE_SCHEME_ID schemeId);
uint32_t TIM_MeasureImage(void *pStartofTim, void *pMeasureImageBlock, DICE_SCHEME_ID schemeId, void *pMIH);
uint32_t TIM_VerifyPIEImage(void *pStartofTim, void *pBlockVerifyPieImage, uint32_t *pLockPie);
UINT32_T TIM_UnloadPIEImage(void);
UINT32_T TIM_LockPIEImage(void);
UINT32_T TIM_VerifyFWLoaderVersion(void *pStartofTIM);
UINT32_T TIM_VerifyFWMainVersion(void *pStartofTIM);
void  TIM_GetFWMajorMinorVersion(void *pStartofTIM, UINT16_T *pFW_Minor, UINT16_T *pFW_Major);

#endif // __TIM_LIB_H__
