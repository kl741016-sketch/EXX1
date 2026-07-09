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
#include <string.h>
#include "ErrorCodes.h"
#include "Callbacks.h"
#include "eHSM.h"
#include "tim_lib.h"
#include "HalCpu.h"
#include "HalEhsmTimWrapper.h"
#include "RegWtmBiu.h"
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
extern EHSM_COMMAND cmd;

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Interface functions:
//-----------------------------------------------------------------------------
// Key Management

Error_t HalEhsm_TIMGetSize(void* pStartOfTim, TIM_SizeInfo* pSizeInfo)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_GetSize(pStartOfTim,pSizeInfo))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMCheckSum(void* pStartOfTim)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_CheckSum(pStartOfTim))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMProcessInstructionBlock(void* pInstructionBlock, void* pStartOfTim)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_ProcessInstructionBlock(pInstructionBlock,pStartOfTim))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIM_GetNextTIMBlock(void* pStartOfTim, void* pCurBlockPtr, void** ppNextBlock)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_GetNextTIMBlock(pStartOfTim, pCurBlockPtr, ppNextBlock))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

void HalEhsm_TIMGetLibInfo(TIMLib_Info* pLibInfo)
{
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);
    TIM_GetLibInfo(pLibInfo);
    END_MULTI_CS((uint8_t)cSpinLockEhsm);
}

Error_t HalEhsm_TIMVerifyTIMDS(void* pStartOfTim)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_VerifyTIMDS(pStartOfTim))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMHashImage(void* pStartOfTim, void* pHashBlock)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_HashImage(pStartOfTim, pHashBlock))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMUnwrapKey(void* pStartOfTim, uint32_t keyId)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_UnwrapKey(pStartOfTim, keyId))
    {
        error = cEcError;
    }
    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMVerifyKey(void* pStartOfTim, void* pKeyBlock)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_VerifyKey(pStartOfTim, pKeyBlock))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMHashParticularImage(void* pHashBlock, size_t imageAddress, uint32_t imageSize, uint32_t endianSwap)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_HashParticularImage(pHashBlock,imageAddress,imageSize,endianSwap))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMDecryptTim(void *pStartofTim, void *pOutputaddr)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_DecryptTim(pStartofTim,pOutputaddr))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMDecryptImage(void *pStartofTim, void *pDecryptBlock, void *pOutputaddr)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_DecryptImage(pStartofTim,pDecryptBlock,pOutputaddr))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMMeasureTim(void *pStartofTim, DICE_SCHEME_ID schemeId)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_MeasureTim(pStartofTim,schemeId))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMMeasureImage(void *pStartofTim, void *pMeasureImageBlock, DICE_SCHEME_ID schemeId, void *pMIH)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_MeasureImage(pStartofTim,pMeasureImageBlock,schemeId,pMIH))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMVerifyPIEImage(void *pStartofTim, void *pBlockVerifyPieImage, uint32_t *pLockPie)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_VerifyPIEImage(pStartofTim,pBlockVerifyPieImage,pLockPie))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMUnloadPIEImage(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_UnloadPIEImage())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMLockPIEImage(void)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_LockPIEImage())
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMVerifyFWLoaderVersion(void *pStartofTIM)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_VerifyFWLoaderVersion(pStartofTIM))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

Error_t HalEhsm_TIMVerifyFWMainVersion(void *pStartofTIM)
{
    Error_t error = cEcNoError;
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    if (cStatusSuccess != TIM_VerifyFWMainVersion(pStartofTIM))
    {
        error = cEcError;
    }

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
    return error;
}

void HalEhsm_TIMGetFWMajorMinorVersion(void *pStartofTIM, UINT16_T *pFW_Minor, UINT16_T *pFW_Major)
{
    BEGIN_MULTI_CS((uint8_t)cSpinLockEhsm);

    TIM_GetFWMajorMinorVersion(pStartofTIM,pFW_Minor,pFW_Major);

    END_MULTI_CS((uint8_t)cSpinLockEhsm);
}

uint32_t HalEhsm_TIMEhsmHashZerorize()
{
    memset((void*)(&cmd), 0, sizeof(cmd));
    cmd.opcode = cBcmHashZeroize;
    return HalEhsm_TIMTimLibEhsmCommand();
}

uint32_t HalEhsm_TIMEhsmHashInitialize(HashAlg_t hashAlgorithm)
{
    memset((void*)(&cmd), 0, sizeof(cmd));
    cmd.args[0] = hashAlgorithm;
    cmd.opcode = cBcmHashInit;
    return HalEhsm_TIMTimLibEhsmCommand();
}

uint32_t HalEhsm_TIMEhsmHashFinal(uint8_t* pImageToHash, uint32_t imageLength, uint8_t* pDigestOut)
{
    uint32_t imageAddress = (uint32_t)(pImageToHash);
    uint32_t digestOutAddress = (uint32_t)(pDigestOut);

    memset((void*)(&cmd), 0, sizeof(cmd));
    cmd.args[0] = imageAddress;
    cmd.args[1] = digestOutAddress;
    cmd.args[2] = imageLength;
    cmd.opcode = cBcmHashFinal;
    return HalEhsm_TIMTimLibEhsmCommand();
}

uint32_t HalEhsm_TIMTimLibEhsmCommand()
{
    extern volatile WtmBiu_t rBiu;
    /// eHSM ready flag
    static bool sIsEhsmReady = false;

    if (!sIsEhsmReady)
    {
        /// Initialize phase
        /// Wait for IROM and eHSM FIFO to become ready
        while ((rBiu.commandFifoStatus.b.CMD_STATUS & BIT(0)) != 1);

        /// Write 1 to clear command complete
        rBiu.hostIntrReset.b.SP_CMD_CMPLT = 1;
        sIsEhsmReady = true;
    }

    /// Fill arguments in the struct of EHSM_COMMAND to eHSM input registers
    for (uint8_t i = 0; i < EHSM_NUM_ARGS; i++)
    {
        rBiu.commandParameter[i] = cmd.args[i];
    }

    /// Trigger eHSM to process eHSM command
    rBiu.secureProcessorCommand.b.CMD = cmd.opcode;

    /// Wait for eHSM command complete
    while (rBiu.hostIntrReset.b.SP_CMD_CMPLT != 1);

    /// Write 1 to clear command complete
    rBiu.hostIntrReset.b.SP_CMD_CMPLT = 1;

    /// Retrieve the eHSM status and return parameters from eHSM
    for (uint8_t i = 0; i < EHSM_NUM_ARGS; i++)
    {
        cmd.rtn_parameters[i] = rBiu.commandStatus[i];
    }
    cmd.rtn_status = rBiu.commandReturnStatus;

    return cmd.rtn_status;
}
