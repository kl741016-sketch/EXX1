//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Include
//-----------------------------------------------------------------------------
#include "ErrorCodes.h"
#include "HalEhsmCommon.h"
#include "tim_lib.h"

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

/**
 *  @brief
 *  Returns the size of the TIM given at pStartTim. We have to use a struct to
 *  TIM_SizeInfo to return the size however since the there could either be an
 *  encryption header or measure header prepended to the TIM.
 *  Where totalSize is the size of the the whole TIM to be processed,
 *  encryptionSize is the size of the encrypted image to be decrypted and
 *  measureSize is the size of the TIM and measure header.  If any field is
 *  0xffffffff that means that header is not at the head of the TIM image.
 *
 *  @param[in]  pStartOfTim   Pointer to the start of the buffer containing the TIM
 *  @param[out] pSizeInfo     Pointer to a buffer of type TIM_SizeInfo to that
 *                            can filled in
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMGetSize(void* pStartOfTim, TIM_SizeInfo* pSizeInfo);

/**
 *  @brief Checksums current TIM context
 *
 *  @param[in]  pStartOfTim         Pointer to the start of the buffer containing the TIM
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMCheckSum(void* pStartOfTim);

/**
 *  @brief Performs the instruction specified in the instruction block
 *
 *  @param[in]  pInstructionBlock   Pointer to the instruction block to execute
 *  @param[in]  pStartOfTim         Pointer to the start of the buffer containing the TIM
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMProcessInstructionBlock(void* pInstructionBlock, void* pStartOfTim);

/**
 *  @brief Returns a pointer to the start of the next block for processing
 *
 *  @param[in]  pStartOfTim   Address of the beginning of the TIM block
 *  @param[in]  pCurBlockPtr  Opaque pointer to the current block that is being processed.
 *                            A value of NULL means that the API call will return the
 *                            first block in the TIM
 *  @param[out] ppNextBlock   Opaque pointer to the next block to be processed
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIM_GetNextTIMBlock(void* pStartOfTim, void* pCurBlockPtr, void** ppNextBlock);

/**
 *  @brief Retrieves the information of TIM library.
 *
 *  @param[out] pLibInfo    Pointer to the structure of the information of TIM library
 *
 *  @return     void
 */
void HalEhsm_TIMGetLibInfo(TIMLib_Info* pLibInfo);

/// Secure calls
/**
 *  @brief  Verifies the signature stored in the TIM digital signature block stored
 *          in the TIM pointed to by pStartOfTim
 *
 *  @param[in]  pStartOfTim     Pointer to the start of the TIM we wish to verify
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMVerifyTIMDS(void* pStartOfTim);

/**
 *  @brief
 *  Verifies the hash of the image pointed to by the pHashImageBlock
 *  Load address in load image block must be 8-byte aligned
 *
 *  @param[in]  pStartOfTim   Pointer to the start of the TIM we are processing
 *  @param[in]  pHashBlock    Pointer to the beginning of the hash image block for the image
 *                            which we want to verify the hash for
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMHashImage(void* pStartOfTim, void* pHashBlock);

/**
 *  @brief Unwraps the wrapped key with the unique key id specified in keyID
 *
 *  @param[in]  pStartOfTim   Pointer to the start of the TIM we want to search
 *  @param[in]  keyId         Unique key identifier of the key block we want to unwrap
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMUnwrapKey(void* pStartOfTim, uint32_t keyId);

/**
 *  @brief This call reuses the EHSM_SECURE_BOOT_AUTHENTICATE primitive to indirectly see if the key
 *         in pKeyBlock is or is not in the key manifest.
 *
 *  @param[in]  pStartOfTim   Pointer to the start of the TIM we are processing
 *  @param[in]  pKeyBlock     Pointer to the key block
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success.
 */
Error_t HalEhsm_TIMVerifyKey(void* pStartOfTim, void* pKeyBlock);

/**
 *  @brief
 *  Verifies the hash of the image pointed to by the imageAddress and imageSize
 *  Image address must be 8-byte aligned
 *
 *  @param[in]  pHashBlock    Pointer to the beginning of the hash image block for the image
 *                            which we want to verify the hash for
 *  @param[in]  imageAddress  the address of the image that requires to be hash
 *  @param[in]  imageSize     the size of image
 *  @param[in]  endianSwap    0 :  little-endian mode within 32-bit data field
 *                            nonzero: to set HASH engine to operate in big-endian mode within 32-bit data field
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMHashParticularImage(void* pHashBlock, size_t imageAddress, uint32_t imageSize, uint32_t endianSwap);

/**
 *  @brief
 *  Decrypt the Tim pointed to by the pStartofTim and pOutputaddr
 *
 *  @param[in]  pStartofTim    Pointer to the beginning of the Tim
 *  @param[in]  pOutputaddr    Pointer to the End of the Tim
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMDecryptTim(void *pStartofTim, void *pOutputaddr);

/**
 *  @brief
 *  Decrypt the image pointed to by the pStartofTim and pOutputaddr and pDecryptBlock
 *
 *  @param[in]  pStartofTim    Pointer to the beginning of the Tim
 *  @param[in]  pOutputaddr    Pointer to the End of the Tim
 *  @param[in]  pDecryptBlock  Pointer to the block
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMDecryptImage(void *pStartofTim, void *pDecryptBlock, void *pOutputaddr);

/**
 *  @brief
 *  Measure the Tim pointed to by the pStartofTim and schemeId
 *
 *  @param[in]  pStartofTim    Pointer to the beginning of the Tim
 *  @param[in]  schemeId    Pointer to the structure of the information of DICE_SCHEME_ID
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMMeasureTim(void *pStartofTim, DICE_SCHEME_ID schemeId);

/**
 *  @brief
 *  Measure the image pointed to by the pStartofTim and pMeasureImageBlock and pMIH
 *
 *  @param[in]  pStartofTim    Pointer to the beginning of the Tim
 *  @param[in]  pMeasureImageBlock    Pointer to measure image block
 *  @param[in]  pMIH           Pointer to the pMIH
 *  @param[in]  schemeId       Pointer to the structure of the information of DICE_SCHEME_ID
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMMeasureImage(void *pStartofTim, void *pMeasureImageBlock, DICE_SCHEME_ID schemeId, void *pMIH);

/**
 *  @brief
 *  Verify PIE image pointed to by the pStartofTim and pBlockVerifyPieImage and pLockPie
 *
 *  @param[in]  pStartofTim    Pointer to the beginning of the Tim
 *  @param[in]  pBlockVerifyPieImage    Pointer to verify pie image block
 *  @param[in]  pLockPie           Pointer to lockpie
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMVerifyPIEImage(void *pStartofTim, void *pBlockVerifyPieImage, uint32_t *pLockPie);

/**
 *  @brief
 *  Unload PIE image image
 *
 *  @param[in]  void
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMUnloadPIEImage(void);

/**
 *  @brief
 *  Lock PIE image image
 *
 *  @param[in]  void
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMLockPIEImage(void);

/**
 *  @brief
 *  Verify fwloader version pointed to by the pStartofTim
 *
 *  @param[in]  pStartofTim    Pointer to the beginning of the Tim
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMVerifyFWLoaderVersion(void *pStartofTIM);

/**
 *  @brief
 *  Verify fwmain version pointed to by the pStartofTim
 *
 *  @param[in]  pStartofTim    Pointer to the beginning of the Tim
 *
 *  @return     Error_t     cEcInvalidParameter: Input invalid 'freq'
                            cEcNoError: Setup success
 */
Error_t HalEhsm_TIMVerifyFWMainVersion(void *pStartofTIM);

/**
 *  @brief
 *  Get fwmajor minor version pointed to by the pStartofTim
 *
 *  @param[in]  pStartofTim    Pointer to the beginning of the Tim
 *  @param[in]  pFW_Minor      Pointer to the UINT16_T
 *  @param[in]  pFW_Major      Pointer to the UINT16_T
 *
 *  @return     void
 */
void HalEhsm_TIMGetFWMajorMinorVersion(void *pStartofTIM, UINT16_T *pFW_Minor, UINT16_T *pFW_Major);

/**
 *  @brief Issue ehsm hash zerorize command
 *
 *  Issue ehsm hash zerorize command
 *
 *  @return     STATUS_SUCCESS                  If the operation success
 */
uint32_t HalEhsm_TIMEhsmHashZerorize();

/**
 *  @brief Issue ehsm hash initialize command
 *
 *  Issue ehsm hash initialize command
 *
 *  @param[in]  hashAlgorithm                       Ehsm hash algorithm
 *  @return     STATUS_SUCCESS                  If the operation success
 *              cEhsmStatusBadHashAlgorithm         If the hash algorithm selected by BCM_HASH_INIT is illegal
 *              cEhsmStatusHashTimeout              If hash function didn�t finish within the default amount of time
 */
uint32_t HalEhsm_TIMEhsmHashInitialize(HashAlg_t hashAlgorithm);

/**
 *  @brief Issue ehsm hash final command
 *
 *  Issue ehsm hash final command
 *
 *  @param[in]  pImageToHash                        Pointer to the image to hash
 *  @param[in]  imageLength                         The length of the image to hash
 *  @param[out] pDigestOut                          A pointer to a buffer to store the hash result
 *  @return     STATUS_SUCCESS                  If the operation success
 *              cEhsmStatusDmaDataBufferUnaligned   If the address of (ARG0) src %4 != 0
 *              cEhsmStatusBadHashAlgorithm         If the hash algorithm selected by BCM_HASH_INIT is illegal
 *              cEhsmStatusHashTimeout              If hash function didn�t finish within the default amount of time
 */
uint32_t HalEhsm_TIMEhsmHashFinal(uint8_t* pImageToHash, uint32_t imageLength, uint8_t* pDigestOut);

/**
 *  @brief Executing eHSM_Command()
 *
 *  The function pointer for executing eHSM_Command(). It has following process
 *
 *  1. Wait for IROM and eHSM FIFO to become ready
 *  2. Fill arguments in the struct of EHSM_COMMAND to eHSM input registers
 *  3. Trigger eHSM to process eHSM command
 *  4. Wait for eHSM command complete
 *  5. Retrieve the eHSM status and return parameters from eHSM
 *
 *  @return     eHSM error code
 */
uint32_t HalEhsm_TIMTimLibEhsmCommand();

#ifdef  __cplusplus
}
#endif
