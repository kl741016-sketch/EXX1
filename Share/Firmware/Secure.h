#pragma once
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



//-----------------------------------------------------------------------------
//  include header files:
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "HalEhsmCommon.h"
#include "TimBlock.h"
#include "FirmwareImage.h"
//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
#define FromNor              0
#define FromNand             1

typedef enum
{
    cBootSlot_AllPass = 0,
    cBootSlot_Slot0Fail,
    cBootSlot_Slot1Fail,
    cBootSlot_BothFail,
} BootSlotErr_t;

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------


    extern uint32_t AESIVKEY[4];       //sbl, fcl, main using

    extern Token_t token;

    extern DsaKeyTokenPair_t RSA_Public_KEY;


    #define First_decryted_size     500
    #define OTP_RSA_KeyID    3
    #define OTP_AES_KeyID    3
    #define tim0_wrap_keyId  2
    #define tim1_wrap_keyId  3

    #define GCM_Tag_Size     16
    #define AES_IV_Size      12
    #define GCM_AAD_Size     8



//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------



//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

Error_t FirmwareImage_UpdateLoader_RSA3(uint8_t*pBuff, DfwActFlag_t* pActFlag, DfwModule_t* pModule, PlpStatusHandle plpGetStatus);
Error_t FirmwareImage_VerifyBootBin_RSA3(uint8_t* pBuffer);
Error_t FirmwareImage_VerifyFCL_RSA3(uint8_t*pBuff);
Error_t Decrypted_AES(uint8_t *pBuff, uint8_t state);
Error_t CheckFwVersion(uint8_t* pBuff);
void    FWSignLib_ClearExit(void);
uint32_t GetBlockSize(uint8_t *pBuff);
Error_t FwVerifyAllBinSign(uint8_t* pBuff, uint32_t FwLength);
Error_t FwSignLib_ImgDecrypt(uint8_t *pBuff, uint8_t state);
Error_t Boot_Verify_Main(uint8_t loadFrom, uint32_t* pBuffer);
Error_t FirmwareImage_VerifySignTim(uint8_t* pBuffer);
Error_t FirmwareImage_VerifyMain_RSA3(uint8_t* pBuff, uint32_t FwLength);
void FwSigLib_OneTimeInit(void);
//-----------------------------------------------------------------------------
//-------- STCM Shared Variables
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//-------- DRAM Shared Variables
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Inline function reference
//-----------------------------------------------------------------------------
