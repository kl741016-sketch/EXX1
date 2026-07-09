//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file HalEcu.c
*
* <ECU(Error Correction Unit) control API codes>
*
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "RegEcu.h"
#include "HalEcu.h"
#include "MemoryMapR8.h"
#include "HalApb.h"
#include "MrvlGen.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define META_CRC_SIZE                       0x4            ///< Meta crc size
#define MEDIA_CRC_BASE_SIZE                 0x2            ///< Media crc base size
#define HLBA_BASE_SIZE                      0x4            ///< Hlba base size
#define MPECC_SIZE                          0xC            ///< MPECC siz
#define ECU_RAID_CRC_SIZE_PER_CW            0x4            ///< ECU RAID CRC size
#define MAX_LDPC_CODE_MEMORY_CNT            (0x4)
#define ECU_LDPC_DOWNLAOD_TIMEOUT_NONAXI    (50000)
#define ECU_LDPC_DOWNLAOD_TIMEOUT_AXI       (10000)
#define ECU_MAX_RREM_BUFF_SLOT_NUM          32             ///< The max read retry external memory buffer slot number
#define ECU_MAX_DREM_ENTRY_NUM              8              ///< The max entry number for deep retry external memory
#define ECU_SEED_SRAM_LUT0_ENTRY_NUM        32             ///< ECU scrambler seed loopup table SRAM0 entry count
#define ECU_SEED_SRAM_LUT1_ENTRY_NUM        32             ///< ECU scrambler seed loopup table SRAM1 entry count
#define ECU_SEED_SRAM_LUT2_ENTRY_NUM        64             ///< ECU scrambler seed loopup table SRAM2 entry count
#define ECU_MAX_MEDIA_METADATA_SIZE         468            ///< The maximum value of media metadata size is 468 bytes

#ifdef UT_DEBUG
#define ECU_CHECK_PARAM_LARGER_THAN_THR(inputPara, threshold, returnVal)        do{                                           \
                                                                                    if ((inputPara) >= (threshold))           \
                                                                                    {                                         \
                                                                                        return (returnVal);                   \
                                                                                    }                                         \
                                                                                }while(0)

#define ECU_CHECK_PARAM_EQUAL_TO_THR(inputPara, threshold, returnVal)        do{                                              \
                                                                                if ((inputPara) == (threshold))               \
                                                                                    {                                         \
                                                                                        return (returnVal);                   \
                                                                                    }                                         \
                                                                                }while(0)

#define ECU_CHECK_PARAM_LESS_THAN_THR(inputPara, threshold, returnVal)        do{                                             \
                                                                                    if ((inputPara) <= (threshold))           \
                                                                                    {                                         \
                                                                                        return (returnVal);                   \
                                                                                    }                                         \
                                                                                }while(0)
#else
#define ECU_CHECK_PARAM_LARGER_THAN_THR(inputPara, threshold, returnVal)
#define ECU_CHECK_PARAM_EQUAL_TO_THR(inputPara, threshold, returnVal)
#define ECU_CHECK_PARAM_LESS_THAN_THR(inputPara, threshold, returnVal)
#endif

/***********************************************************************************
*                                                                                  *
* Data type definitions: typedef, struct or class                                  *
*                                                                                  *
***********************************************************************************/
///< @brief ECU manager manage all static variables in HalEcu.c
typedef struct
{
    uint32_t ecuAuFmtValidBitmap;                         ///< Record the ECU AU format selected by FW
    uint32_t ecuMaxCwSize;                                ///< Record the maximum codeword size in all ECU AU format
    uint32_t ecuRaidSlotSize;                             ///< Record the maximum Raid slot size among all active AU formats
} EcuMgr_t;

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
static EcuMgr_t gEcuMgr;

/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/
static void EcuDumpRegInfo(FctPrintf_t printf);
static void EcuMonitorBusDumpPart1(FctPrintf_t printf);
static void EcuMonitorBusDumpPart2(FctPrintf_t printf);
static void EcuMonitorBusDumpPart3(FctPrintf_t printf);
static void EcuMonitorBusDumpPart4(FctPrintf_t printf);
static void EcuMonitorBusDumpPart5(FctPrintf_t printf);
static void EcuMonitorBusDump(FctPrintf_t printf);
static void EcuDecSttCamDump(FctPrintf_t printf);
static uint32_t CalculateEffectiveAuSize(EcuAuFmt_t const *pEcuAuFmt, uint32_t paritySize);
/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Function Proto-type Without Header Include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                              LDPC Module Begin                                   *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief The ROM download feature requires boot-ROM firmware to set up only a small
 number of registers to trigger scheduler downloading from ROM. With this feature, the
 CPU can perform other operations during the download, This API function is to download
 encoder codes and decoder codes using ROM mode.

    @param[in] codeSel                Encoder/Decoder selected.
                                      - cEcuLdpcSelEncoder: Select the encoder codes for download
                                      - cEcuLdpcSelDecoder: Select the decoder codes for download
    @param[in] memSel                 There are four regions where the encoder/decoder code
                                      can be downloaded to, the upper layer shall use memSel
                                      to select which code memory will be used.
    @param[in] romCode                ROM may contain multiple encoder/decoder codes inside
                                      upper layer using romCode to select which codes for download
                                      Currently, there are two codes inside the ROM
                                      - cEcuRomSelA10: A10 Codes
                                      - cEcuRomSelZz9: ZZ9 Codes

    @return Error_t.
                                      cEcNoError:  No Error.
                                      cEcHalFctEcuEncRomDownloadFail:  download LDPC encoder through ROM mode timeout.
                                      cEcHalFctEcuDecRomDownloadFail:  download LDPC decoder through ROM mode timeout.
                                      cEcHalFctEcuInvalidLdpcSel:  input parameter "codeSel" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_DownloadLdpcSchRomMode(EcuLdpcSelType_t codeSel, uint32_t memSel, EcuRomCodeSel_t romCode)
{
    Error_t error = cEcNoError;
    bool bTimeOut = TRUE;

    rEcu.ecuSchDnlCfg.b.ECU_ITR_SCHEDULER_CFG_MODE = 3;                                          ///< Select ROM mode download
    rEcu.ecuSchDnlCfg.b.ECU_ITR_SCHEDULER_CFG_CODE_SEL = GET_BIT(romCode, 0);                    ///< Select rom code

    if (codeSel == cEcuLdpcSelEncoder)
    {
        rEcu.ecuSchDnlCfg.b.ECU_ITR_SCHEDULER_CFG_DEC_ENC_SEL = 0;                               ///< Select encoder

        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_CODESEL_0 = GET_BIT(((memSel) & 0x1), 0);
        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_CODESEL_1 = GET_BIT(((memSel >> 1) & 0x1), 0); ///< Select code slot
        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_MODE_ON = 1;                                    ///< Start encoder code memory clock

        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_INIT = 1;                                       ///< Start encoder code downloading

        for (int32_t clkCnt = 1; clkCnt < ECU_LDPC_DOWNLAOD_TIMEOUT_NONAXI; clkCnt++)
        {
            if (rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_RDY == 1)
            {
                bTimeOut = FALSE;
                break;
            }
        }

        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_MODE_ON = 0;                                    ///< End encoder code downloading

        if (bTimeOut)
        {
            error = cEcHalFctEcuEncRomDownloadFail;
        }

    }
    else if (codeSel == cEcuLdpcSelDecoder)
    {
        rEcu.ecuSchDnlCfg.b.ECU_ITR_SCHEDULER_CFG_DEC_ENC_SEL = 1;                                ///< Select decoder
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_CODESEL_0 = GET_BIT(((memSel) & 0x1), 0);
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_CODESEL_1 = GET_BIT(((memSel >> 1) & 0x1), 0); ///< Select code slot
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_MODE_ON = 1;                                    ///< Start decoder code memory clock
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_INIT = 1;                                       ///< Start decoder code downloading

        for (int32_t clkCnt = 1; clkCnt < ECU_LDPC_DOWNLAOD_TIMEOUT_NONAXI; clkCnt++)
        {
            if (rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_RDY == 1)
            {
                bTimeOut = FALSE;
                break;
            }
        }

        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_MODE_ON = 0;                                    ///< End decoder code memory clock

        if (bTimeOut)
        {
            error = cEcHalFctEcuDecRomDownloadFail;
        }
    }
    else
    {
        error = cEcHalFctEcuInvalidLdpcSel;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Iterative encoder and decoder codes can be downloaded from DDR to code
 memory on the AXI bus, which requires less CPU time and is completed faster than
direct register download. This method also allows firmware to change codes on the
fly, using three active codes for ongoing operations while a fourth code is
downloading on the AXI bus.This API function is to download encoder code and
decoder code using AXI mode.

    @param[in] codeSel               Encoder/Decoder selected.
                                      cEcuLdpcSelEncoder: Select the encoder codes for download
                                      cEcuLdpcSelDecoder: Select the decoder codes for download
    @param[in] memSel                 There are four regions where the encoder/decoder code
                                      can be downloaded to, the upper layer shall use memSel
                                      to select which code memory will be used.
    @param[in] sizeInByte             Encoder/Decoder total bytes to be download
    @param[in] pWriteBuffer           Encoder/Decoder codes source address

    @return Error_t.
                                      cEcNoError:  No Error.
                                      cEcHalFctEcuEncAxiDownloadFail:  download LDPC encoder through AXI mode timeout.
                                      cEcHalFctEcuDecAxiDownloadFail:  download LDPC decoder through AXI mode timeout.
                                      cEcHalFctEcuInvalidLdpcSel:  input parameter "codeSel" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_DownloadLdpcSchAxiMode(EcuLdpcSelType_t codeSel, uint32_t memSel, uint32_t sizeInByte, uint32_t const *pWriteBuffer)
{
    Error_t error = cEcNoError;
    bool bTimeOut = TRUE;

    rEcu.ecuSchDnlCfg.b.ECU_ITR_SCHEDULER_CFG_MODE = 2;                                                        ///< Select axi mode download
    rEcu.ecuSchDnlCfg.b.ECU_ITR_SCHEDULER_CFG_CODE_SEL = 0;
    rEcu.ecuSchDnlCfg.b.ECU_EC_CORE_CODE_FROM_AXI_SZ = LOW16((sizeInByte / (sizeof(uint32_t))));

    rEcu.ecuSchDnlExtCodeBaddr310.b.ECU_EC_CORE_CODE_FROM_AXI_ADDR_15_0 = LOW16(((uint32_t)pWriteBuffer >> 2) & 0xFFFF);   ///< 4-byte address
    rEcu.ecuSchDnlExtCodeBaddr310.b.ECU_EC_CORE_CODE_FROM_AXI_ADDR_31_16 = LOW16(((uint32_t)pWriteBuffer >> 18) & 0xFFFF);
    rEcu.ecuSchDnlExtCodeBaddr3932.b.ECU_EC_CORE_CODE_FROM_AXI_ADDR_39_32 = 0x0;

    if (codeSel == cEcuLdpcSelEncoder)
    {
        rEcu.ecuSchDnlCfg.b.ECU_ITR_SCHEDULER_CFG_DEC_ENC_SEL = 0;                                             ///< Select encoder
        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_CODESEL_0 = GET_BIT(((memSel) & 0x1), 0);
        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_CODESEL_1 = GET_BIT(((memSel >> 1) & 0x1), 0);               ///< Select code slot
        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_MODE_ON = 1;                                                 ///< Start encoder code memory clock

        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_RD_WRB = 0;                                                  ///< Write mode
        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_INIT = 1;                                                    ///< Start encoder code downloading

        for (uint32_t waitCnt = 0; waitCnt < ECU_LDPC_DOWNLAOD_TIMEOUT_AXI; waitCnt++)
        {
            if (rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CFG_AXI_ERROR == 1)
            {
                break;
            }
            if (rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_RDY == 1)
            {
                bTimeOut = FALSE;
                break;
            }
        }

        if (bTimeOut)
        {
            error = cEcHalFctEcuEncAxiDownloadFail;
        }

        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_MODE_ON = 0;                                                 ///< End encoder code memory clock
    }
    else if (codeSel == cEcuLdpcSelDecoder)
    {
        rEcu.ecuSchDnlCfg.b.ECU_ITR_SCHEDULER_CFG_DEC_ENC_SEL = 1;                                             ///< Select decoder
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_CODESEL_0 = GET_BIT(((memSel) & 0x1), 0);
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_CODESEL_1 = GET_BIT(((memSel >> 1) & 0x1), 0);               ///< Select code slot
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_MODE_ON = 1;                                                 ///< Start decoder code memory clock

        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_RD_WRB = 0;                                                  ///< Write mode
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_INIT = 1;                                                    ///< Start decoder code downloading

        for (uint32_t waitCnt = 0; waitCnt < ECU_LDPC_DOWNLAOD_TIMEOUT_AXI; waitCnt++)
        {
            if (rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CFG_AXI_ERROR == 1)
            {
                break;
            }
            if (rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_RDY == 1)
            {
                bTimeOut = FALSE;
                break;
            }
        }

        if (bTimeOut)
        {
            error = cEcHalFctEcuDecAxiDownloadFail;
        }

        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_MODE_ON = 0;                                                 ///< End decoder code memory clock
    }
    else
    {
        error = cEcHalFctEcuInvalidLdpcSel;
    }

   return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Iterative encoder and decoder codes can be downloaded using register
access.This API function is to download encoder code and decoder code using
register mode.

    @param[in] codeSel               Encoder/Decoder selected.
                                      cEcuLdpcSelEncoder: Select the encoder codes for download
                                      cEcuLdpcSelDecoder: Select the decoder codes for download
    @param[in] memSel                 There are four regions where the encoder/decoder code
                                      can be downloaded to, the upper layer shall use memSel
                                      to select which code memory will be used.
    @param[in] sizeInByte             Encoder/Decoder total bytes to be download
    @param[in] pWriteBuffer           Encoder/Decoder codes source address

    @return Error_t.
                                      cEcNoError:  No Error.
                                      cEcHalFctEcuEncRegDownloadFail:  download LDPC encoder through register mode timeout.
                                      cEcHalFctEcuDecRegDownloadFail:  download LDPC decoder through register mode timeout.
                                      cEcHalFctEcuInvalidLdpcSel:  input parameter "codeSel" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_DownloadLdpcSchRegMode(EcuLdpcSelType_t codeSel, uint32_t memSel, uint32_t sizeInByte, uint32_t const *pWriteBuffer)
{
    Error_t error = cEcNoError;
    bool bTimeOut = TRUE;
    uint32_t loop;
    uint32_t loopCnt = sizeInByte / sizeof(uint32_t);

    rEcu.ecuSchDnlCfg.b.ECU_ITR_SCHEDULER_CFG_MODE = 0;                                           ///< Select register mode download

    if (codeSel == cEcuLdpcSelEncoder)
    {
        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_CODESEL_0 = GET_BIT(((memSel) & 0x1), 0);
        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_CODESEL_1 = GET_BIT(((memSel >> 1) & 0x1), 0); ///< Select code slot
        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_MODE_ON = 1;                                    ///< Enable code download
        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_RD_WRB = 0;                                     ///< Write mode
        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_INIT = 1;                                       ///< Initialize to write
        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_RDY = 0;
        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_INIT = 0;                                       ///< Generate a pulse to triggle the write operation

        for (loop = 0; loop < loopCnt; loop++)
        {
            rEcu.ecuSchDnlEncDataEcuItrEncConfigRwdataIo = (((pWriteBuffer[loop] & 0xFFFF) << 16) + (pWriteBuffer[loop] >> 16));
        }

        bTimeOut = TRUE;
        for (uint32_t waitCnt = 0; waitCnt < ECU_LDPC_DOWNLAOD_TIMEOUT_NONAXI; waitCnt++)
        {
            if((rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CFG_CRC_ERROR == 1)||(rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CFG_OVERFLOW_ERROR ==1))
            {
                break;
            }
            if (rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_RDY == 1)
            {
                bTimeOut = FALSE;
                break;
            }
        }

        rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_MODE_ON = 0;                                    ///< Disable the LDPC encoder code downlaod

        if (bTimeOut)
        {
            error = cEcHalFctEcuEncRegDownloadFail;
        }
    }
    else if (codeSel == cEcuLdpcSelDecoder)
    {
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_CODESEL_0 = GET_BIT(((memSel) & 0x1), 0);
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_CODESEL_1 = GET_BIT(((memSel >> 1) & 0x1), 0); ///< Select code slot
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_MODE_ON = 1;                                    ///< Enable code download
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_RD_WRB = 0;                                     ///< Write mode
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_INIT = 1;                                       ///< Initialize to write
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_RDY = 0;
        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_INIT = 0;                                       ///< Generate a pulse to triggle the write operation

        for (loop = 0; loop < loopCnt; loop++)
        {
            rEcu.ecuSchDnlDecDataEcuItrDecConfigRwdataIo = (((pWriteBuffer[loop] & 0xFFFF) << 16) + (pWriteBuffer[loop] >> 16));
        }

        bTimeOut = TRUE;
        for (uint32_t waitCnt = 0; waitCnt < ECU_LDPC_DOWNLAOD_TIMEOUT_NONAXI; waitCnt++)
        {
            if(rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CFG_CRC_ERROR == 1)
            {
                break;
            }
            if (rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_RDY == 1)
            {
                bTimeOut = FALSE;
                break;
            }
        }

        rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_MODE_ON = 0;                                  ///< Disable the LDPC decoder code downlaod

        if (bTimeOut)
        {
            error = cEcHalFctEcuDecRegDownloadFail;
        }
    }
    else
    {
        error = cEcHalFctEcuInvalidLdpcSel;
    }

   return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Iterative Encoder and Decoder code Read out Using Register

    @param[in] codeSel               Encoder/Decoder selected.
                                      cEcuLdpcSelEncoder: Select the encoder codes for read
                                      cEcuLdpcSelDecoder: Select the decoder codes for read
    @param[in] memSel                 There are four region can read for encoders/decoder
                                      so upper layer should using memSel to selected which
                                      code memory for read.
    @param[in] sizeInByte             Encoder/Decoder total bytes to be read out
    @param[in] pReadBuffer            Encoder/Decoder codes read pointer

    @return Error_t.
                                      cEcNoError:  No Error.
                                      cEcHalFctEcuEncRegReadFail:  read LDPC encoder through register mode timeout.
                                      cEcHalFctEcuDecRegReadFail:  read LDPC decoder through register mode timeout.
                                      cEcHalFctEcuInvalidLdpcSel:  input parameter "codeSel" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_ReadLdpcSchRegMode(EcuLdpcSelType_t codeSel, uint32_t memSel, uint32_t sizeInByte, uint32_t *pReadBuffer)
{
    Error_t error = cEcNoError;
    uint32_t loop;
    uint32_t loopCnt = sizeInByte / sizeof(uint32_t);

     rEcu.ecuSchDnlCfg.b.ECU_ITR_SCHEDULER_CFG_MODE = 0;                                            ///< Select axi mode download

     if (codeSel == cEcuLdpcSelEncoder)
     {
         rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_MODE_ON = 1;                                     ///< Enable code download
         rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_RD_WRB = 1;                                      ///< Read mode
         rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_CODESEL_0 = GET_BIT(((memSel) & 0x1), 0);
         rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_CODESEL_1 = GET_BIT(((memSel >> 1) & 0x1), 0);  ///< Select code slot
         rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_INIT = 1;                                        ///< Initialize to write
         rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_INIT = 0;                                        ///< Generate a pulse to triggle the write operation

         for (loop = 0; loop < loopCnt; loop++)
         {
             pReadBuffer[loop] = (uint32_t)rEcu.ecuSchDnlEncDataEcuItrEncConfigRwdataIo;
         }
     }
     else if (codeSel == cEcuLdpcSelDecoder)
     {
         rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_MODE_ON = 1;                                     ///< Enable code download
         rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_RD_WRB = 1;                                      ///< Write mode
         rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_CODESEL_0 = GET_BIT(((memSel) & 0x1), 0);
         rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_CODESEL_1 = GET_BIT(((memSel >> 1) & 0x1), 0);  ///< Select code slot
         rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_INIT = 1;                                        ///< Initialize to write
         rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_INIT = 0;                                        ///< Generate a pulse to triggle the write operation

         for (loop = 0; loop < loopCnt; loop++)
         {
             pReadBuffer[loop] = (uint32_t)rEcu.ecuSchDnlDecDataEcuItrDecConfigRwdataIo;
         }
     }
     else
     {
         error = cEcHalFctEcuInvalidLdpcSel;
     }

     //Disable the LDPC code download
     if (codeSel == cEcuLdpcSelEncoder)
     {
         rEcu.ecuSchDnlEncAcc.b.ECU_ITR_ENC_CONFIG_MODE_ON = 0;                                      ///< Disable the LDPC encoder code downlaod
     }
     else if (codeSel == cEcuLdpcSelDecoder)
     {
         rEcu.ecuSchDnlDecAcc.b.ECU_ITR_DEC_CONFIG_MODE_ON = 0;                                     ///< Disable the LDPC decoder code downlaod
     }

    return error;
}
/***********************************************************************************
*                              LDPC Module  End                                    *
***********************************************************************************/

/***********************************************************************************
*                               ECU Module  Begin                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief ECU One Time Initialization procedure, initialize registers or variables
    those have the fixed value and should be initialized only once

    @param[in]                             None

    @return None.
**/
//-----------------------------------------------------------------------------
void HalEcu_OneTimeInit(void)
{
    gEcuMgr.ecuAuFmtValidBitmap = 0;
    gEcuMgr.ecuMaxCwSize = 0;
    gEcuMgr.ecuRaidSlotSize = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief The FCT supports up to 32 AU Formats which can be configured through
    ECU_AUFMT_* registers. The upper layer FW need prepare the ECU AU format and
    set it to HW registers by calling this interface

    @param[in] auFmtIdx                     The index of the AU format table, the value
                                            shall is 0-31
    @param[in] pAuFmt                       Pointer of ECU AU format table
    @param[in] maxXferAuSize                The max transfer size per AU
    @param[in] paritySize                   LDPC scheduler file parity size

    @return    xferSizePerAu                Transfer size per AU in bytes
                                            Others:  No Error.
                                            0x0:  the ECU AU format table is not correct.
                                            0xFFFFFFFF:  effecive AU size is larger than media AU size,Firmware should check the AU format table.
**/
//-----------------------------------------------------------------------------
uint32_t HalEcu_SetAuFmtTable(uint32_t auFmtIdx,const EcuAuFmt_t *pAuFmt, uint32_t maxXferAuSize, uint32_t paritySize)
{
    volatile EcuAuFmt_t *pHwAuFmtAddr = NULL;
    uint32_t xferSizePerAu;
    uint32_t effectiveAuSize;
    uint32_t socRevision;

    socRevision = HalApb_GetRevision();
    // Check the media metadata is align with 4bytes and max metadata size is 468 bytes
    if ((!TEST_ALIGNED(pAuFmt->field.MEDIA_METADTA_SIZE, 4)) || (pAuFmt->field.MEDIA_METADTA_SIZE > ECU_MAX_MEDIA_METADATA_SIZE))
    {
        return U32_MAX;
    }

    // Calculate the effective AU size of the specified ECU AU format
    effectiveAuSize = CalculateEffectiveAuSize(pAuFmt, paritySize);
    if (effectiveAuSize > maxXferAuSize)
    {
        return U32_MAX;
    }

    // Get the actual transfer size
    xferSizePerAu = ((pAuFmt->field.FA) ? maxXferAuSize : effectiveAuSize);

    // Set the ECU AU format to HW register
    pHwAuFmtAddr = (volatile EcuAuFmt_t *)((uint32_t)(&rEcu.ecuAufmt0Dw0Aufmt0Dword0) + auFmtIdx * ECU_AUFMT_SIZE_DW * sizeof(uint32_t));
    for (uint32_t curDw = 0; curDw < ECU_AUFMT_SIZE_DW; curDw++)
    {
        if (curDw != ECU_AUFMT_CW_SIZE_OFFSET)
        {
            pHwAuFmtAddr->dw[curDw] = pAuFmt->dw[curDw];
        }
    }

    // Update the max CW size of all configured ECU AU format
    uint32_t maxCwSize = pHwAuFmtAddr->field.CODEWORD0_SIZE > pHwAuFmtAddr->field.CODEWORD1_SIZE ? pHwAuFmtAddr->field.CODEWORD0_SIZE : pHwAuFmtAddr->field.CODEWORD1_SIZE;
    uint32_t cw0Align= ALIGN_CEIL((pHwAuFmtAddr->field.CODEWORD0_SIZE + ECU_RAID_CRC_SIZE_PER_CW), 128);
    uint32_t raidSlotSize = (pHwAuFmtAddr->field.NC == 0) ? cw0Align : (cw0Align + ALIGN_CEIL((pHwAuFmtAddr->field.CODEWORD1_SIZE + ECU_RAID_CRC_SIZE_PER_CW), 128));
    if (raidSlotSize > gEcuMgr.ecuRaidSlotSize)
    {
        gEcuMgr.ecuRaidSlotSize = raidSlotSize;
    }

    if (maxCwSize > gEcuMgr.ecuMaxCwSize)
    {
        gEcuMgr.ecuMaxCwSize = maxCwSize;
        rEcu.readRetryExternalMemoryPartitionSize.b.ECU_RRT_MAX_CW_SIZE = (32 * (((maxCwSize + 4) + 31) / 32));// ECU_RRT_MAX_CW_SIZE shall include 4 Bytes CRC, and keep 32-bytes align,
    }

    // Update media AU size
    // Media_WA_R30, ECU AU format reigster can only access with 32-bit
    if (pAuFmt->field.FA)
    {
        pHwAuFmtAddr->dw[3] = (maxXferAuSize << 16) + pAuFmt->field.MEDIA_METADTA_SIZE;
        //A1 required FP bit set if FA is enabled.A0 FP bit is not used as RSVD.
        if (socRevision > SOC_REV_A0)
        {
            pHwAuFmtAddr->dw[1] |= (cEcuEnFitToPage << 31);
        }
    }
    else
    {
        pHwAuFmtAddr->dw[3] = ((pHwAuFmtAddr->field.CODEWORD0_SIZE + pHwAuFmtAddr->field.CODEWORD1_SIZE) << 16) + pAuFmt->field.MEDIA_METADTA_SIZE;
    }

    gEcuMgr.ecuAuFmtValidBitmap |= BIT(auFmtIdx);

    return xferSizePerAu;
}

//-----------------------------------------------------------------------------
/**
    @brief set the threshold that is used for Error Over-Limit Detection

    @param[in] auFormatIndex                The index of the AU format table, the value
                                            shall is 0-31
    @param[in] threshold                    the threshold value

    @return    none
**/
//-----------------------------------------------------------------------------
void HalEcu_SetErrOverLimitThr(uint32_t auFormatIndex, uint32_t threshold)
{
    volatile uint32_t *regPtr = (volatile uint32_t *)(((uint32_t)(&rEcu.ecuAufmt09Aufmt0Dword9) + auFormatIndex * ECU_AUFMT_SIZE_DW * sizeof(uint32_t)));

    *regPtr &=  ~0x7ff;
    *regPtr |= GET_BITS(threshold,10,0);
}

//-----------------------------------------------------------------------------
/**
    @brief All state machines and address pointers are reset. ECU control and
    configuration registers are not reset.

    @param[in]  enDisable             Enable or Disable the ECU soft reset.
                                      TRUE: Assert reset condition
                                      FALSE: Remove reset condition

    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_SoftReset(bool enDisable)
{
    rEcu.ecuTopCtrl.all = ((enDisable) ? 1 : 0);
}

//-----------------------------------------------------------------------------
/**
    @brief ECU scrambler seed generation logic will first generate the raw seed,
    FW can control the generation of the scrambler seed through ECU AU format.
    if FW choose using mixed mode to generate the raw seed, HW will AND/XOR PAL
    and scrambler seed mask, the scrambler seed mask directly come from ECU register,
    this register shall be configured in the initialization.

    @param[in] seedMask               The seed mask while FW select mixed mode to generate the raw seed

    @return None.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_SetScramblerMixedMask(uint32_t mixedMask)
{
    rEcu.ecuControlAndCfg6EcuScrSeedMask = mixedMask;
}

//-----------------------------------------------------------------------------
/**
    @brief ECU scrambler seed generation logic will first generate the raw seed,
    FW can control the generation of the scrambler seed through ECU AU format.
    if FW choose register as raw seed source, the raw seed will come from ECU register
    directly, this register shall be configured in the initialization.

    @param[in] registerSeed           The raw seed value while FW select register mode to generate the raw seed.

    @return None.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_SetScramblerSeedReg(uint32_t registerSeed)
{
    rEcu.ecuControlAndCfg5EcuScrSeedVal = registerSeed;
}

//-----------------------------------------------------------------------------
/**
    @brief scrambler seed lookup table is used to add another layer of randomness
    during the post-process stage of the scrambler seed generation, there are 2
    source of the scrambler seed LUTs, ROM LUT and SRAM LUT, FW can choose any kind
    of lookup table, if FW select SRAM LUT, then FW must initialize the SRAM LUT
    context in the initialization.

    @param[in] SeedLutMode            The scrambler seed lookup table soure.
                                      cEcuScrSeedSelRomLut: Select ROM LUT as scrambler seed lookup table.
                                      cEcuScrSeedSelRamLut: Select SRAM LUT as scrambler seed lookup table.

    @return Error_t
                                      cEcNoError:  No Error.
                                      cEcInvalidParameter:  the input parameter "SeedLutMode" is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_SelScramblerSeedLut(EcuScrSeedLutMode_t SeedLutMode)
{
    if (SeedLutMode >= cEcuScrSeedSelEnd)
    {
        return cEcInvalidParameter;
    }

    rEcu.ecuControlAndCfg4.b.ECU_SCR_SEED_MAP_SEL = SeedLutMode;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief if FW select SRAM LUT, then FW must initialize the SRAM LUT context in
    the initialization, FW shall not access the scrambler seed lookup table when
    there is on-going traffic. This API is using to program the SRAM LUT.

    @param[in] lutIdx                 The accessed scrambler seed lookup table index.
                                      cEcuSelSramLut0: Select SRAM LUT0 to access
                                      cEcuSelSramLut1: Select SRAM LUT1 to access
                                      cEcuSelSramLut2: Select SRAM LUT2 to access
                                      cEcuSelSramLutAll: Select SRAM LUT0, LUT1, LUT2 to access
    @param[in] addrAutoInc            Enable or Disable address auto increase
                                      true: Enable address auto increase
                                      false: Disable address auto increase
    @param[in] startEntry             The start entry of selected SRAM to be writed
    @param[in] wtCnt                  The total count to be write
    @param[in] pData                  The seed lookup table data pointer

    @return Error_t
                                      cEcNoError:  No Error.
                                      cEcInvalidParameter:  the input parameter "lutIdx" or "pData" is invalid.

**/
//-----------------------------------------------------------------------------
Error_t HalEcu_ProgScrSramSeedLut(EcuScrSramLutSel_t lutIdx, bool addrAutoInc, uint32_t startEntry, uint32_t wtCnt, uint32_t const *pData)
{
    if ((lutIdx >= cEcuScrSramLutEnd) || (pData == NULL))
    {
        return cEcInvalidParameter;
    }

    switch (lutIdx)
    {
        case cEcuScrSramLut0:
            if ((startEntry + wtCnt) >= ECU_SEED_SRAM_LUT0_ENTRY_NUM)
            {
                return cEcInvalidParameter;
            }
            rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ID = 0;
            rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ADDR = startEntry;
            break;

        case cEcuScrSramLut1:
            if ((startEntry + wtCnt) >= ECU_SEED_SRAM_LUT1_ENTRY_NUM)
            {
                return cEcInvalidParameter;
            }
            rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ID = 1;
            rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ADDR = startEntry;
            break;

        case cEcuScrSramLut2:
            if ((startEntry + wtCnt) >= ECU_SEED_SRAM_LUT2_ENTRY_NUM)
            {
                return cEcInvalidParameter;
            }
            rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ID = 2;
            rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ADDR = startEntry;
            break;

        default:
            break;
    }

    rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_EN = 1;                              /// Enable the memory access
    rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_RD0_WR1 = 1;                         /// Write
    rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ADDR_AUTO_INC = addrAutoInc ? 1: 0;  /// Enable/Disalbe Address auto increase

    for (uint32_t i = 0; i < wtCnt; i++)
    {
        rEcu.scramblerSeedMemoryControl1ScrLutCpuAccDin = pData[i];                         /// Transfer the data
        if (addrAutoInc == false)
        {
            rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ADDR = startEntry + i;
        }
    }

    rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_EN = 0;                             /// Terminate the memory access

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief if FW select SRAM LUT, then FW must initlize the SRAM LUT context in
    the initialization, FW shall not access the scrambler seed lookup table when
    there is on-going traffic. This API is using to read out the SRAM LUT context.

    @param[in] lutIdx                 The accessed scrambler seed lookup table index.
                                      cEcuSelSramLut0: Select SRAM LUT0 to access
                                      cEcuSelSramLut1: Select SRAM LUT1 to access
                                      cEcuSelSramLut2: Select SRAM LUT2 to access
                                      cEcuSelSramLutAll: Select SRAM LUT0, LUT1, LUT2 to access
    @param[in] addrAutoInc            Enable or Disable address auto increase
                                      true: Enable address auto increase
                                      false: Disable address auto increase
    @param[in] startEntry             The start entry of selected SRAM to be writed
    @param[in] rdCnt                  The total count to be write
    @param[in|out] pData              The seed lookup table data pointer

    @return Error_t
                                      cEcNoError:  No Error.
                                      cEcInvalidParameter:  the input parameter "lutIdx" or "pData" is invalid.

**/
//-----------------------------------------------------------------------------
Error_t HalEcu_ReadScrSramSeedLut(EcuScrSramLutSel_t lutIdx, bool addrAutoInc, uint32_t startEntry, uint32_t rdCnt, uint32_t *pData)
{
    if ((lutIdx >= cEcuScrSramLutEnd) || (pData == NULL))
    {
        return cEcInvalidParameter;
    }

    switch (lutIdx)
    {
        case cEcuScrSramLut0:
            if ((startEntry + rdCnt) >= ECU_SEED_SRAM_LUT0_ENTRY_NUM)
            {
                return cEcInvalidParameter;
            }
            rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ID = 0;
            rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ADDR = startEntry;
            break;

        case cEcuScrSramLut1:
            if ((startEntry + rdCnt) >= ECU_SEED_SRAM_LUT1_ENTRY_NUM)
            {
                return cEcInvalidParameter;
            }
            rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ID = 1;
            rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ADDR = startEntry;
            break;

        case cEcuScrSramLut2:
            if ((startEntry + rdCnt) >= ECU_SEED_SRAM_LUT2_ENTRY_NUM)
            {
                return cEcInvalidParameter;
            }
            rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ID = 2;
            rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ADDR = startEntry;
            break;

        default:
            break;
    }

    rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_EN = 1;                              /// Enable the memory access
    rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_RD0_WR1 = 0;                         /// Read
    rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ADDR_AUTO_INC = addrAutoInc ? 1: 0;  /// Enable/Disalbe Address auto increase

    for (uint32_t i = 0; i < rdCnt; i++)
    {
        pData[i] = rEcu.scramblerSeedMemoryControl2ScrLutCpuAccDout;                        /// Transfer the data
        if (addrAutoInc == false)
        {
            rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_ADDR = startEntry + i;
        }
    }

    rEcu.ecuScsLutCpuAccCtrl.b.SCR_LUT_CPU_ACC_EN = 0;                              /// Terminate the memory access

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief In current implementation, the HW provides options for the FW to disable
    the data transfer in the read direction when the data size is not zero, in the
    case of host user data, the FW can drop the host user data and only transfer
    media metadata, this option is known as media metadata recovery mode

    @param[in] enDisable                Enable or Disable media metadata recovery mode
                                        true: Enable edia metadata recovery mode
                                        false: Disable edia metadata recovery mode

    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_EnDisableMmdRcvrMode(bool enDisable)
{
    rEcu.ecuDecCfg.b.ECU_META_AUX_RCVR = ((enDisable == true) ? 1 : 0);
}

/**
    @brief To better track the existence of erased page (EP), enable this to let FCT report track error
    in case of reading erased page.

    @param[in] enDisable                Enable Track error report for EP detection
                                        False: Disable Track error report for EP
                                        True:  Enable Track error report for EP
    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_EnDisableEpTrkError(bool enDisable)
{
    rEcu.ecuDecCfg.b.EP_ERR_EN = enDisable;
}

/**
    @brief Get the status that  FCT enDisable report track error in case of reading erased page.

    @param[in] None

    @return bool
                                        False: Disable Track error report for EP
                                        True:  Enable Track error report for EP
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE bool  HalEcu_GetEnDisableEpTrkErrorStatus(void)
{
    return (rEcu.ecuDecCfg.b.EP_ERR_EN ? TRUE : FALSE);
}

//-----------------------------------------------------------------------------
/**
    @brief To better track the existence of error out of limit (EOL), enable this to let FCT report track error
    in case of reading pages with error bit out of limit.

    @param[in] enDisable                Enable Track error report for EOL detection
                                        False: Disable Track error report for EOL
                                        True:  Enable Track error report for EOL
    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_EnDisableEolTrkError(bool enDisable)
{
    rEcu.ecuDecCfg.b.EOL_ERR_EN = enDisable;
}

//-----------------------------------------------------------------------------
/**
    @brief The ECU provides the Convergence Profile Adjustment feature which allows
    the firmware to adjust the default threshold which is combined with certain LDPC
    code, this setting will effect the IDEC to select the Rule to perform the 1-bit
    decoding.

    @param[in] enDisable                Enable or Disable fast convergence
                                        False: Disable fast convergence
                                        True: Enable fast convergence
    @param[in] activeIter               The activation time of the adjustment, the CPA Offset is applied to the
                                        default Syndrome Weight Threshold after the activeIter decoding iteration.
    @param[in] cpaOffset                Convergence Profile Adjustment Offset, The CPA Offset is a sign number.
                                        The smaller the value (toward negative), the higher chance that Rule O
                                        is used and lower chance that Rule S is used, vice versa.

    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_SetIdecConvergeProfileAdjust(bool enDisable, uint32_t activeIter, int cpaOffset)
{
    if (enDisable)
    {
        rEcu.idecGlobalConfig0.b.ECU_DEC_IDEC_CPA_TGT_ITER = GET_BITS(activeIter, 3, 0);
        rEcu.idecGlobalConfig0.b.ECU_DEC_IDEC_CPA_OFFSET = GET_BITS(cpaOffset, 4, 0);
        rEcu.idecGlobalConfig0.b.ECU_DEC_IDEC_CFG_CPA_EN = 1;
    }
    else
    {
        rEcu.idecGlobalConfig0.b.ECU_DEC_IDEC_CFG_CPA_EN = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief The ECU IDEC settngs for debugging purpose

    @param[in] coreBmp                  IDEC core enable bitmap for debugging purpose.
    @param[in] halt                     IDEC core halt signal selection for debugging purpose.

    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_SetIdecDebugProfileAdjust(uint32_t coreBmp, bool halt)
{
    rEcu.idecGlobalConfig0.b.ECU_DEC_IDEC_DBG_CORE_EN = GET_BITS(coreBmp, 4, 0);
    rEcu.idecGlobalConfig0.b.ECU_DEC_IDEC_DBG_HALT_SEL = GET_BIT(halt, 0);
}

//-----------------------------------------------------------------------------
/**
    @brief ECU will return the error count to register when enable the ECU Error
    Count Return Mode, the error count returned whether contains the parity data
    error depends on whether the FW have enabled this feature.

    @param[in] retryType                Speicfy the retry type
                                        cEcuSelIdec: Specify IDEC retry
                                        cEcuSelRdec: Specify RDEC retry
    @param[in] enDisable                Enable or Disable ECU error count contain the parity data error count
                                        FALSE: ECU error count contain the parity data error count
                                        TRUE: ECU error count contain the parity data error count
    @return Error_t
                                        cEcNoError:  No Error.
                                        cEcHalFctEcuInvalidRetryMode:  the input parameter "retryType" is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_EnDisableErrCntIncludeParity(EcuRetryType_t retryType, bool enDisable)
{
    Error_t error = cEcNoError;

    if (retryType >= cEcuSelRetryEnd)
    {
        return cEcHalFctEcuInvalidRetryMode;
    }

    switch (retryType)
    {
        case cEcuSelIdec:
            rEcu.idecGlobalConfig0.b.ECU_ITR_IDEC_ERR_CNT_W_PAR = GET_BIT(enDisable, 0);
            break;

        case cEcuSelRdec:
            rEcu.rdecGlobalConfig0.b.ITR_RDEC_ERR_CNT_W_PAR = GET_BIT(enDisable, 0);
            break;

        default:
            error = cEcHalFctEcuInvalidRetryMode;
        break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or Disable IDEC or RDEC early termination.

    @param[in] type                 Specify retry type
    @param[in] enDisable            Enable/Diable IDEC/RDEC early termination
                                    False: Diable IDEC/RDEC early termination
                                    True: Enable IDEC/RDEC early termination
    @return Error_t
                                    cEcNoError:  No Error.
                                    cEcHalFctEcuInvalidRetryMode:  the input parameter "type" is invalid.
                                    cEcUnsupported
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_EnDisableEarlyTerm(EcuRetryType_t type, bool enDisable)
{
    Error_t error = cEcNoError;

    switch (type)
    {
        case cEcuSelIdec:
            error = cEcUnsupported;
            break;

        case cEcuSelFastRetry:
            rEcu.rdecGlobalConfig0.b.ECU_DEC_RDEC_CFG_FRT_EAT_EN = enDisable ? 1: 0;
            break;
        case cEcuSelRdec:
            rEcu.rdecGlobalConfig0.b.ECU_DEC_RDEC_CFG_DRT_EAT_EN = enDisable ? 1 : 0;
            break;

        default:
            error = cEcHalFctEcuInvalidRetryMode;
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief The AU ID Conversion Table is used by the ECU to change the granularity
    of AU ID assignment. The granularity determines the increment value between 2
    consecutive AU ID. The AIC Table has 64 entries, the value in each entry is 0's
    based value. The firmware is required to program this table during initialization.

    @param[in] entryIndex             The entry index of the AU ID conversion table
    @param[in] entryData              The granularity value of current entry

    @return None
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SetAuIdConversionTable(uint32_t entryIndex, uint32_t entryData)
{
    if (entryIndex >= 64)
    {
        return cEcHalFctEcuAicInvalidEntryNum;
    }

    *((volatile uint32_t *)&rEcu.ecuEtcAicTbl07[0] + (entryIndex / 8)) &= ~(0x7 << ((entryIndex % 8) * 4));
    *((volatile uint32_t *)&rEcu.ecuEtcAicTbl07[0] + (entryIndex / 8)) |= GET_BITS(entryData, 2, 0) << ((entryIndex % 8) * 4);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief 1-Bit decoding LLR lookup table coverts the Hard-Decision (HD) bit to
    the LLR. The table index is the value of HD. The content of the table entry
    is the 5-bit LLR. There are total 2 table entries. The entire table is directly
    mapped to ECU register space. The firmware is required to program this table
    if the Retry Decoder is involved in any 1-Bit decoding.

    @param[in] llrDataForHd0             5-bit LLR value for HD=0
    @param[in] llrDataForHd1             5-bit LLR value for HD=1

    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_SetRdec1BitLlrLut(uint32_t llrValForHd0, uint32_t llrValForHd1)
{
    rEcu.rdecGlobalConfig0.b.ECU_DEC_RDEC_LLR_LUT_DW0 = GET_BITS(llrValForHd0, 4, 0);
    rEcu.rdecGlobalConfig0.b.ECU_DEC_RDEC_LLR_LUT_DW1 = GET_BITS(llrValForHd1, 4, 0);
}

//-----------------------------------------------------------------------------
/**
    @brief 2-Bit decoding LLR lookup table converts the Hard Data Hard-Decision
    (HD) bit and Soft-Decision (SD) bit to the LLR. This table is also known as
    Re-Read LLR Lookup Table. The table index is the value of HD and SD
    (the least significant bit of the table index). The content of the table entry
    is the 5-bit LLR. There are total 4 table entries. The entire table is directly
    mapped to ECU register space. The firmware is required to program this table if
    the Retry Decoder is involved in the 2-Bit Re-Read operation.

    @param[in] llrValForHd1Sd1           5-bit LLR value for HD=1 and SD=1
    @param[in] llrValForHd1Sd0           5-bit LLR value for HD=1 and SD=0
    @param[in] llrValForHd0Sd1           5-bit LLR value for HD=0 and SD=1
    @param[in] llrValForHd0Sd0           5-bit LLR value for HD=0 and SD=0

    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_SetRdec2BitLlrLut(uint32_t llrValForHd1Sd1, uint32_t llrValForHd1Sd0, uint32_t llrValForHd0Sd1, uint32_t llrValForHd0Sd0)
{
    rEcu.rdecGlobalConfig1.b.ECU_DEC_RRD_LLR_LUT_DW0 = GET_BITS(llrValForHd0Sd0, 4, 0);
    rEcu.rdecGlobalConfig1.b.ECU_DEC_RRD_LLR_LUT_DW1 = GET_BITS(llrValForHd0Sd1, 4, 0);
    rEcu.rdecGlobalConfig1.b.ECU_DEC_RRD_LLR_LUT_DW2 = GET_BITS(llrValForHd1Sd0, 4, 0);
    rEcu.rdecGlobalConfig1.b.ECU_DEC_RRD_LLR_LUT_DW3 = GET_BITS(llrValForHd1Sd1, 4, 0);
}

//-----------------------------------------------------------------------------
/**
    @brief Deep retry LLR lookup table table converts the Bin Index to the LLR.
    The table index is the value of 6-bit Bin Index. The content of the table
    entry is the 5-bit LLR. There are total 64 table entries. The entire table
    is directly mapped to ECU register space. The firmware is required to program
    this table if the Retry Decoder is involved in the Deep Retry.

    @param[in] entryIndex             The entry index of the deep retry LLR lookup table
    @param[in] llrVal                 The LLR data of current entry

    @return Error Code
                                       cEcNoError:  No Error.
                                       cEcHalFctEcuDrtInvalidEntryNum:  the input parameter "entryIndex" is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_SetRdecDrtLlrLut(uint32_t entryIndex, uint32_t llrVal)
{
    if (entryIndex >= 64)
    {
        return cEcHalFctEcuDrtInvalidEntryNum;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set RDEC retry Q scale.

    @param[in] mode                      Q Scale mode select
    @param[in] val                       Q Scale value to be setting

    @return Error_t
                                         cEcNoError:  No Error.
                                         cEcHalFctEcuInvalidRetryQScale:  the input parameter "mode" is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_SetRdecQScale(EcuRetryQScal_t mode, uint32_t val)
{
    Error_t error = cEcNoError;

    switch (mode)
    {
        case cEcuRdecDeepRetryQScalB:
            rEcu.rdecGlobalConfig2.b.ECU_DEC_RDEC_Q_SCALE_B_DRT = GET_BITS(val, 7, 0);
            break;

        case cEcuRdecDeepRetryQScalA:
            rEcu.rdecGlobalConfig2.b.ECU_DEC_RDEC_Q_SCALE_A_DRT = GET_BITS(val, 3, 0);
            break;

        case cEcuRdecFastRetryQScalB:
            rEcu.rdecGlobalConfig2.b.ECU_DEC_RDEC_Q_SCALE_B_RGL = GET_BITS(val, 7, 0);
            break;

        case cEcuRdecFastRetryQScalA:
            rEcu.rdecGlobalConfig2.b.ECU_DEC_RDEC_Q_SCALE_A_RGL = GET_BITS(val, 3, 0);
            break;

        default:
            error = cEcHalFctEcuInvalidRetryQScale;
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief For 1bit IDEC read retry, there have 4 different LDPC scheduler, each
scheduler have its maximum number of iteration, This API is to set the IDEC
Maximum Number of Iterations.

    @param[in] mode                     Specify the IDEC retry mode
    @param[in] maxIterSetSel            The group set index of maximum number of interation
                                        cEcuMaxIterSet0: Group set 0 of of maximum number of interation
                                        cEcuMaxIterSet1: Group set 1 of of maximum number of interation
                                        cEcuMaxIterSet2: Group set 2 of of maximum number of interation
                                        cEcuMaxIterSet3: Group set 3 of of maximum number of interation
    @param[in] maxIterNum               Maximum Number of Iterations

    @return Error_t
                                        cEcNoError:  No Error.
                                        cEcHalFctEcuInvalidRetryMode:  the input parameter "mode" is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_SetMaxRetryIterNum(EcuRetryMode_t mode, EcuMaxIterSet_t maxIterSetSel, uint32_t maxIterNum)
{
    Error_t error = cEcNoError;

    if (mode >= cEcuRetryEnd)
    {
        return cEcHalFctEcuInvalidRetryMode;
    }

    volatile EcuDecMaxNumIterIdec1b_t *pIdecMaxNumOfIter = (EcuDecMaxNumIterIdec1b_t *)&rEcu.ecuDecMaxNumIterIdec1b + mode;

    switch (maxIterSetSel)
    {
        case cEcuMaxIterSet0:
            pIdecMaxNumOfIter->b.ECU_DEC_MAX_NUM_ITER_IDEC_1B_0 = GET_BITS(maxIterNum, 6, 0);
            break;

        case cEcuMaxIterSet1:
            pIdecMaxNumOfIter->b.ECU_DEC_MAX_NUM_ITER_IDEC_1B_1 = GET_BITS(maxIterNum, 6, 0);
            break;

        case cEcuMaxIterSet2:
            pIdecMaxNumOfIter->b.ECU_DEC_MAX_NUM_ITER_IDEC_1B_2 = GET_BITS(maxIterNum, 6, 0);
            break;

        case cEcuMaxIterSet3:
            pIdecMaxNumOfIter->b.ECU_DEC_MAX_NUM_ITER_IDEC_1B_3 = GET_BITS(maxIterNum, 6, 0);
            break;

        default:
            error = cEcHalFctEcuInvalidRetryMode;
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief RAID is a well-known technique that protects the data and increase the
    reliability of the storage drive at the cost of sacrificing storage space for
    data redundancy, this API is using to enable or disable RAID feature, if upper
    layer wants to enable RAID feature, then FW must call HalEcu_SetRaidNormalMode
    or HalEcu_SetRaidExtendedMode or HalEcu_SetRaidExternalMode to setup the RAID mode

    @param[in] enDisable                        Enable or Disable RAID feature
                                                true: Enable RAID feature
                                                false: Disable RAID feature
    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_EnDisableRaid(bool enDisable)
{
    rEcu.ecuRaidControlAndStatus0.b.ECU_RAID_EN = ((enDisable == true) ? 1 : 0);
}

//-----------------------------------------------------------------------------
/**
    @brief The size of the RAID buffer slot is configured by FW through ECU register
    the slot size must be 128 byte aligned, since the slot size is a global configuration,
    the FW must use the largest AU size among all the valid AU formats when it determines
    the slot size. This API is used to calculate the RAID slot size.

    @param[in] void
    @return RAID slot size.
                                                None zero or None 0xFFFFFFFF: Valid RAID slot size
                                                0xFFFFFFFF:  Invalid RAID slot size
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalEcu_GetRaidSlotSize(void)
{
    return gEcuMgr.ecuRaidSlotSize;
}

//-----------------------------------------------------------------------------
/**
    @brief Get RAID buffer address according to RAID ID

    @param[in] raidId                 raid ID
    @return    RAID buffer of this RAID ID
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalEcu_GetRaidBufferAddr(uint32_t raidId)
{
    uint32_t offset = raidId * HalEcu_GetRaidSlotSize();

    return (RAID_INTERNAL_BUFFER_ADDR + offset);
}

//-----------------------------------------------------------------------------
/**
    @brief HW have internal RAID buffer to support RAID operation, it is 32-bit
    wide SRAM, the total number of RAID buffer slot is configured by FW. The FW
    must ensure that the product of slot size and slot count must be less than
    or equal to 576KB, you could configure the RAID normal mode through this function.
    Note:HalEcu_SetAuFmtTable() shall be called prior to this function.

    @param[in] slotCnt                         The internal RAID buffer slot count for RAID normal mode
    @param[in] enRaidSlotLut                   Enable or Disable RAID slot lookup table
                                               true: Enable slot lookup table
                                               false: Disable RAID slot lookup table
    @param[in] slotSizeInByte                  The RAID Slot Size in byte unit, must be multiple of 128 bytes
    @return Error Code.
                                                cEcNoError: No Error.
                                                cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_SetRaidNormalMode(uint32_t slotCnt, bool enRaidSlotLut, uint32_t slotSizeInByte)
{
    if (!TEST_ALIGNED(slotSizeInByte, 128))
    {
        return cEcInvalidParameter;
    }
    if ((slotCnt < ECU_MIN_INT_RAID_SLOT_NUM) || (slotCnt > ECU_MAX_SLOT_NUM_IN_LUT) || ((slotCnt * gEcuMgr.ecuRaidSlotSize) > ECU_RAID_INTERNAL_BUF_SIZE))
    {
        return cEcInvalidParameter;
    }

    rEcu.ecuRaidControlAndStatus0.b.ECU_RAID_CFG = enRaidSlotLut << 2;
    rEcu.ecuRaidBufferCfg1.b.ECU_RAID_INT_BUF_NUM_SLOT = slotCnt;
    rEcu.ecuRaidBufferCfg2.b.ECU_RAID_BUF_SLOT_SIZE = slotSizeInByte;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief RAID normal mode have internal buffer, but the buffer size only has 576KB,
    so the ECU's internal RAID buffer may only use part of slot lookup table due to
    physical limitation of the internal RAID buffer, the ECU provides the extended mode
    for the FW to extend the RAID buffer to the system, such that the slot lookup table
    can be fully utilized and the number of active RAID stripe can be maximized. This
    function is used to configure the extended mode related parameters.
    Note:HalEcu_SetAuFmtTable() shall be called prior to this function.

    @param[in] extendedAddr                    The base address of external RAID buffer for RAID extended mode
    @param[in] internalSlotCnt                 The internal RAID buffer slot count for RAID extended mode
    @param[in] extendedSlotCnt                 The extended RAID buffer slot count for RAID extended mode
    @param[in] enRaidSlotLut                   Enable or Disable RAID slot lookup table
                                               true: Enable slot lookup table
                                               false: Disable RAID slot lookup table
    @param[in] slotSizeInByte                  The RAID Slot Size in byte unit, must be multiple of 128 bytes

    @return Error Code.
                                                cEcNoError: No Error.
                                                cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_SetRaidExtendedMode(uint64_t extendedAddr, uint32_t internalSlotCnt, uint32_t extendedSlotCnt, bool enRaidSlotLut, uint32_t slotSizeInByte)
{
    if (!TEST_ALIGNED(slotSizeInByte, 128))
    {
        return cEcInvalidParameter;
    }
    if ((extendedSlotCnt == 0) || (internalSlotCnt < ECU_MIN_INT_RAID_SLOT_NUM) || ((internalSlotCnt * gEcuMgr.ecuRaidSlotSize) > ECU_RAID_INTERNAL_BUF_SIZE))
    {
        return cEcInvalidParameter;
    }
    if ((internalSlotCnt + extendedSlotCnt) > ECU_MAX_SLOT_NUM_IN_LUT)
    {
        return cEcInvalidParameter;
    }

    rEcu.ecuRaidControlAndStatus0.b.ECU_RAID_CFG = 1 + (enRaidSlotLut << 2);
    rEcu.ecuRaidBufferCfg3EcuRaidExtBufBaddr310 = (uint32_t)extendedAddr;
    rEcu.ecuRaidBufferCfg4.b.ECU_RAID_EXT_BUF_BADDR_39_32 = (uint32_t)(extendedAddr >> 32);
    rEcu.ecuRaidBufferCfg1.b.ECU_RAID_INT_BUF_NUM_SLOT = internalSlotCnt;
    rEcu.ecuRaidBufferCfg1.b.ECU_RAID_EXT_BUF_NUM_SLOT = extendedSlotCnt;
    rEcu.ecuRaidBufferCfg2.b.ECU_RAID_BUF_SLOT_SIZE = slotSizeInByte;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief ECU support FW provides an external RAID buffer in the system memory
    instead of using the HW internal buffer, the FW must provide the based address
    and size through ECU register and makes sure that the buffer is accessible by
    the ECU. For ECU RAID external mode, the slot lookup table can't be disabled.
    Note:HalEcu_SetAuFmtTable() shall be called prior to this function.

    @param[in] externalAddr                    The base address of external RAID buffer for RAID external mode
    @param[in] internalSlotCnt                 The internal RAID buffer slot count for RAID external mode
    @param[in] externalSlotCnt                 The extended RAID buffer slot count for RAID external mode
    @param[in] slotSizeInByte                  The RAID Slot Size in byte unit, must be multiple of 128 bytes

    @return Error Code.
                                                cEcNoError: No Error.
                                                cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_SetRaidExternalMode(uint64_t externalAddr, uint32_t internalSlotCnt, uint32_t externalSlotCnt, uint32_t slotSizeInByte)
{
    if (!TEST_ALIGNED(slotSizeInByte, 128) || (internalSlotCnt < ECU_MIN_INT_RAID_SLOT_NUM) || ((internalSlotCnt * gEcuMgr.ecuRaidSlotSize) > ECU_RAID_INTERNAL_BUF_SIZE))
    {
        return cEcInvalidParameter;
    }
    if (externalSlotCnt > ECU_MAX_RAID_ID)
    {
        return cEcInvalidParameter;
    }

    rEcu.ecuRaidControlAndStatus0.b.ECU_RAID_CFG = 6;
    rEcu.ecuRaidBufferCfg4.b.ECU_RAID_EXT_BUF_BADDR_39_32 = (uint32_t)(externalAddr >> 32);
    rEcu.ecuRaidBufferCfg3EcuRaidExtBufBaddr310 = (uint32_t)externalAddr;
    rEcu.ecuRaidBufferCfg1.b.ECU_RAID_INT_BUF_NUM_SLOT = internalSlotCnt;
    rEcu.ecuRaidBufferCfg1.b.ECU_RAID_EXT_BUF_NUM_SLOT = externalSlotCnt;
    rEcu.ecuRaidBufferCfg2.b.ECU_RAID_BUF_SLOT_SIZE = slotSizeInByte;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the maximum retry codeword size used to calculate the read retry
    memory size when the upper layer allocates read retry memory.

    @param[in]  void
    @return     The value of max retry codeword size
**/
//-----------------------------------------------------------------------------
uint32_t HalEcu_GetRetryMaxCwSize(void)
{
    return rEcu.readRetryExternalMemoryPartitionSize.b.ECU_RRT_MAX_CW_SIZE;
}

//-----------------------------------------------------------------------------
/**
    @brief The codeword memory entry stores the LDPC codewords that are involved
    in the bin index generation. A codeword memory entry can hold up to 3 LDPC codewords
    that is read from the NAND. This API is used to allocate the external buffer to hold
    the failed codeword in the deep retry.The API HalEcu_GetRetryMaxCwSize must be first
    to get the the worst-case scenario of LDPC Codeword size among all the valid AU Formats.

    Limits:1.Each codeword memory entry address should be 32-bytes aligned.
            2.Codeword memory entry can hold up to 3 LDPC codewords.
            3.Codeword memory only support 8 entries.

    @param[in] cwMemBaseAddr                The buffer address pointer of codeword memory buffer.

    @return Error_t
                                             cEcNoError:  No Error.
                                             cEcNotAligned:  the input parameter "cwMemBaseAddr" is not align with 32-bytes.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SetDeepRetryCwMem(uint64_t cwMemBaseAddr)
{
    if (!(TEST_ALIGNED(cwMemBaseAddr, 32)))
    {
        return cEcNotAligned;
    }

    rEcu.cwmExternalMemoryRegisterLEcuRrtDremBaddrCwmL  = cwMemBaseAddr & U32_MAX;
    rEcu.cwmExternalMemoryRegisterH.b.ECU_RRT_DREM_BADDR_CWM_H =  (cwMemBaseAddr >> 32) & U8_MAX;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief The bin index memory entry stores the bin indexes that are generated
    during the bin index generation. In the current implementation, each bit of
    the failed LDPC codeword requires total 8-bit to store the Bin Indexes. Therefore,
    the size of a bin index memory entry is 8 LDPC Codeword sizes. This API is used
    to set the external buffer address which is used to hold the bin index in the deep retry.
    The API HalEcu_GetRetryMaxCwSize must be first to get the the worst-case scenario of LDPC
    Codeword size among all the valid AU Formats.

    Limits:1.Each bin index memory entry address should be 32-bytes aligned.
            2.Bin index memory entry is 8 LDPC codeword sizes.
            3.Bin index memory only support 8 entries.

    @param[in] binIdxMemBaseAddr                 The bin index memory buffer.

    @return Error_t
                                                 cEcNoError:  No Error.
                                                 cEcNotAligned:  the input parameter "binIdxMemBaseAddr" is not align with 32-bytes.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SetDeepRetryBinIdxMem(uint64_t binIdxMemBaseAddr)
{
    if (!(TEST_ALIGNED(binIdxMemBaseAddr, 32)))
    {
        return cEcNotAligned;
    }

    rEcu.bimExternalMemoryRegisterLEcuRrtDremBaddrBimL = binIdxMemBaseAddr & U32_MAX;
    rEcu.bimExternalMemoryRegisterH.b.ECU_RRT_DREM_BADDR_BIM_H = (binIdxMemBaseAddr >> 32) & U8_MAX;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief When the deep retry is active, after the data has been prepared in the
    target code word memory, the firware can trigger LLT GEN to generate the Bin
    Index, after the Bin Index if generated, the firmware can trigger the ECU to
    collect the Histogram. After all necessary information has been prepared by the FW,
    the FW can trigger the deep retry decoding.
    The above operation including Bin Index Generation, Histogram Collection, Deep Retry
    Decoding must be triggered by FW.

    @param[in] drtExtMemEntryNum                  Specify which deep retry external memory entry number to trigger the opeartion.
                                                  cEcuDrtExtMemEntry0: Deep retry external memory entry number0 to trigger the opeartion.
                                                  cEcuDrtExtMemEntry1: Deep retry external memory entry number1 to trigger the opeartion.
                                                  cEcuDrtExtMemEntry2: Deep retry external memory entry number2 to trigger the opeartion.
                                                  cEcuDrtExtMemEntry3: Deep retry external memory entry number3 to trigger the opeartion.
                                                  cEcuDrtExtMemEntry4: Deep retry external memory entry number4 to trigger the opeartion.
                                                  cEcuDrtExtMemEntry5: Deep retry external memory entry number5 to trigger the opeartion.
                                                  cEcuDrtExtMemEntry6: Deep retry external memory entry number6 to trigger the opeartion.
                                                  cEcuDrtExtMemEntry7: Deep retry external memory entry number7 to trigger the opeartion.
    @param[deepRetrCmdType]                       Deep retry command type.
                                                  cEcuDrtStartDecoding: Start to decoding deep retry for selected entry.
                                                  cEcuDrtStartBinIndexGen: Start to generate the bin index for selected entry.
                                                  cEcuDrtStartHistogramCollect: Start to collect histogram for selected entry.

    @return Error Code.
                                                  cEcNoError:  No Error.
                                                  cEcInvalidCommand:  the input parameter "drtExtMemEntryNum" of "deepRetrCmdType" is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_TriggerDeepRetryStart(EcuDrtExtMemIdx_t drtExtMemEntryNum, EcuDrtCmdType_t deepRetrCmdType)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(drtExtMemEntryNum, cEcuDrtExtMemEntryEnd, cEcInvalidParameter);
    ECU_CHECK_PARAM_LARGER_THAN_THR(deepRetrCmdType, cEcuDrtStartEnd, cEcInvalidParameter);

    volatile uint32_t *pDrtCmdEntryAddr = &rEcu.deepRetryCommandRegister0EcuDecDrtCmdEtry0;
    *(pDrtCmdEntryAddr + drtExtMemEntryNum) = deepRetrCmdType;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief When the deep retry decoding, Bin Index Generation, or Histogram Collection
    has been triggered, the operation status will be reported to HW register, the FW
    could find out if the operation is done through this API

    @param[in] pDoneStt                           deep retry CMD done status.
    @param[in] drtExtMemEntryNum                  Specify get which deep retry done status for deep retry external memory entry number.
                                                  cEcuDrtExtMemEntry0: Get read retry done status for deep retry external memory entry number0
                                                  cEcuDrtExtMemEntry1: Get read retry done status for deep retry external memory entry number1
                                                  cEcuDrtExtMemEntry2: Get read retry done status for deep retry external memory entry number2
                                                  cEcuDrtExtMemEntry3: Get read retry done status for deep retry external memory entry number3
                                                  cEcuDrtExtMemEntry4: Get read retry done status for deep retry external memory entry number4
                                                  cEcuDrtExtMemEntry5: Get read retry done status for deep retry external memory entry number5
                                                  cEcuDrtExtMemEntry6: Get read retry done status for deep retry external memory entry number6
                                                  cEcuDrtExtMemEntry7: Get read retry done status for deep retry external memory entry number7
    @return Error Code.
                                                  cEcNoError:  No Error.
                                                  cEcInvalidParameter:  the input parameter "drtExtMemEntryNum" is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_GetDeepRetryDoneStatus(EcuDecDeepRetryStatusEntry_t *pDoneStt, EcuDrtExtMemIdx_t drtExtMemEntryNum)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(drtExtMemEntryNum, cEcuDrtExtMemEntryEnd, cEcInvalidParameter);
    pDoneStt->dw = (*(&rEcu.deepRetryStatusRegister0EcuDecDrtSttEtry0 + drtExtMemEntryNum));
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief The deep retry decoding status will be returned to HW decoding status
    registers(ECU_DEC_DRT_DEC_STT_*). The HW decoding status are equally divided into
    8 status entries, each status entry is formed by 8 contiguous dwords, every status
    entry is assigned with a DREM index to correlate the DREM entry. FW can access those
    HW decoding status register to check whether the deep retry decoding is success or
    failure, if deep retry is failure, FW can access those register to get more detail
    error information

    @param[in] drtExtMemEntryNum                  Specify get which deep retry decoding status for deep retry external memory entry number.
                                                  cEcuDrtExtMemEntry0: Get read retry decoding status for deep retry external memory entry number0
                                                  cEcuDrtExtMemEntry1: Get read retry decoding status for deep retry external memory entry number1
                                                  cEcuDrtExtMemEntry2: Get read retry decoding status for deep retry external memory entry number2
                                                  cEcuDrtExtMemEntry3: Get read retry decoding status for deep retry external memory entry number3
                                                  cEcuDrtExtMemEntry4: Get read retry decoding status for deep retry external memory entry number4
                                                  cEcuDrtExtMemEntry5: Get read retry decoding status for deep retry external memory entry number5
                                                  cEcuDrtExtMemEntry6: Get read retry decoding status for deep retry external memory entry number6
                                                  cEcuDrtExtMemEntry7: Get read retry decoding status for deep retry external memory entry number7
    @param[out] pDrtStatus                        The deep retry decoding status pointer

    @return Error Code.
                                                  cEcNoError:  No Error.
                                                  cEcInvalidParameter:  the input parameter "drtExtMemEntryNum" is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_GetDeepRetryDecodingStatus(EcuDrtExtMemIdx_t drtExtMemEntryNum ,EcuDeepRetryStatus_t const *pDrtStatus)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(drtExtMemEntryNum, cEcuDrtExtMemEntryEnd, cEcInvalidParameter);
    ECU_CHECK_PARAM_EQUAL_TO_THR(pDrtStatus, NULL, cEcInvalidParameter);

    uint32_t ptableEntry = (uint32_t)&rEcu.deepRetryDecStatusTable0EcuDecDrtDecSttDw0;
    uint32_t pstatusEntry = (uint32_t)&pDrtStatus->DW;
    for (uint32_t i = 0; i < 5; i++)
    {
        *((uint32_t *)(pstatusEntry + i * sizeof(uint32_t))) = *((uint32_t *)(ptableEntry + (drtExtMemEntryNum * 8 + i) * sizeof(uint32_t)));
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief When the deep retry finished its job, FW should handle the deep
retry interrupt and set it to their defalt value (clearing the interrupt).

    @param[in]                                   None.

    @return ECU DRTM interrupt value.
**/
//-----------------------------------------------------------------------------
uint32_t HalEcu_GetAndClrDeepRetryInt(void)
{
    uint32_t regValue = 0;

    // regValue = /* ECU register */.all & ECU_DRTM_INT_MASK;

    // if (regValue != 0)
    // {
    //     /* ECU register */.all = regValue;
    // }

    return regValue;
}

//-----------------------------------------------------------------------------
/**
    @brief The firmware can start the Histogram Collection operation through ECU_DEC_DRT_CMD_ETRY_* registers.
    The status of the operation is reported through ECU_DEC_DRT_STT_ETRY_* register.Once the Histogram Collection
    operation is completed, the firmware can initiate the read operation to read out the Histogram through
    ECU_DEC_DRT_HIST_DATA_ETRY_* registers. This API is used to starts the read Histogram operation

    @param[in] drtExtMemEntryNum                  Specify get which deep retry decoding status for deep retry external memory entry number.
                                                  cEcuDrtExtMemEntry0: Get read retry decoding status for deep retry external memory entry number0
                                                  cEcuDrtExtMemEntry1: Get read retry decoding status for deep retry external memory entry number1
                                                  cEcuDrtExtMemEntry2: Get read retry decoding status for deep retry external memory entry number2
                                                  cEcuDrtExtMemEntry3: Get read retry decoding status for deep retry external memory entry number3
                                                  cEcuDrtExtMemEntry4: Get read retry decoding status for deep retry external memory entry number4
                                                  cEcuDrtExtMemEntry5: Get read retry decoding status for deep retry external memory entry number5
                                                  cEcuDrtExtMemEntry6: Get read retry decoding status for deep retry external memory entry number6
                                                  cEcuDrtExtMemEntry7: Get read retry decoding status for deep retry external memory entry number7
    @param[out] enDisable                         starts the read Histogram operation

    @return Error Code.
                                                  cEcNoError:  No Error.
                                                  cEcInvalidCommand:  the input parameter "drtExtMemEntryNum" is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_StartReadHistogram(EcuDrtExtMemIdx_t drtExtMemEntryNum, bool enDisable)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(drtExtMemEntryNum, cEcuDrtExtMemEntryEnd, cEcInvalidParameter);
    volatile uint32_t *pDrtCmdEntryAddr = (volatile uint32_t*)((uint32_t)&rEcu.deepRetryHistogramCommandRegister0);
    *(pDrtCmdEntryAddr + drtExtMemEntryNum) = enDisable & 0x01;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief The ECU provides hardware assistance to collect a histogram. For example
the firmware issues three re-reads, and the cell voltage value should belong to one
of four regions. Histogram collection calculates the number of bits in each region.

    @param[in] pHistogram                      Histogram pointer.
    @param[in] drtExtMemEntryNum               Specify get which deep retry decoding status for deep retry external memory entry number.
                                               cEcuDrtExtMemEntry0: Get read retry decoding status for deep retry external memory entry number0
                                               cEcuDrtExtMemEntry1: Get read retry decoding status for deep retry external memory entry number1
                                               cEcuDrtExtMemEntry2: Get read retry decoding status for deep retry external memory entry number2
                                               cEcuDrtExtMemEntry3: Get read retry decoding status for deep retry external memory entry number3
                                               cEcuDrtExtMemEntry4: Get read retry decoding status for deep retry external memory entry number4
                                               cEcuDrtExtMemEntry5: Get read retry decoding status for deep retry external memory entry number5
                                               cEcuDrtExtMemEntry6: Get read retry decoding status for deep retry external memory entry number6
                                               cEcuDrtExtMemEntry7: Get read retry decoding status for deep retry external memory entry number7
    @return Error Code.
                                               cEcNoError:  No Error.
                                               cEcInvalidCommand:  the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_CollectHistogram(uint32_t *pHistogram, EcuDrtExtMemIdx_t drtExtMemEntryNum)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(drtExtMemEntryNum, cEcuDrtExtMemEntryEnd, cEcInvalidParameter);
    volatile uint32_t *pDrtCmdEntryAddr = (volatile uint32_t*)((uint32_t)&rEcu.deepRetryHistogramDataRegister0);
    *pHistogram = *(pDrtCmdEntryAddr + drtExtMemEntryNum);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  the firmware can initiate the read operation to read out the Histogram through
    ECU_DEC_DRT_HIST_CMD_ETRY_* registers. When the ECU starts the read operation, it first
    clears its internal done and error registers. It then waits for the firmware to read the
    data through ECU_DEC_DRT_HIST_DATA_ETRY_* registers. The firmware must continue read the data
    (i.e. Histogram) until the hardware sets internal done and error registers (if error occurs during
    read operation). The internal done and error registers are mapped to ECU_DEC_DRT_HIST_STT_ETRY_* registers
    which can be accessed by the firmware.this Api is used to get the status of the read operation to read out the Histogram.

    @param[in] pStatus                         Status pointer.
    @param[in] drtExtMemEntryNum               Specify get which deep retry decoding status for deep retry external memory entry number.
                                               cEcuDrtExtMemEntry0: Get read retry decoding status for deep retry external memory entry number0
                                               cEcuDrtExtMemEntry1: Get read retry decoding status for deep retry external memory entry number1
                                               cEcuDrtExtMemEntry2: Get read retry decoding status for deep retry external memory entry number2
                                               cEcuDrtExtMemEntry3: Get read retry decoding status for deep retry external memory entry number3
                                               cEcuDrtExtMemEntry4: Get read retry decoding status for deep retry external memory entry number4
                                               cEcuDrtExtMemEntry5: Get read retry decoding status for deep retry external memory entry number5
                                               cEcuDrtExtMemEntry6: Get read retry decoding status for deep retry external memory entry number6
                                               cEcuDrtExtMemEntry7: Get read retry decoding status for deep retry external memory entry number7
    @return Error Code.
                                               cEcNoError:  No Error.
                                               cEcInvalidCommand:  the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_GetStatusOfReadHistogramOperation(uint32_t *pStatus, EcuDrtExtMemIdx_t drtExtMemEntryNum)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(drtExtMemEntryNum, cEcuDrtExtMemEntryEnd, cEcInvalidParameter);
    volatile uint32_t *pDrtSttEntryAddr = (volatile uint32_t*)((uint32_t)&rEcu.deepRetryHistogramStatusRegister0);
    *pStatus = *(pDrtSttEntryAddr + drtExtMemEntryNum);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Hardware Linked List Abort on AU Error. When this bit is asserted,
the ECU sends an abort request for the corresponding HWLL when an AU has errors
in the read path.

    @param[in] enDisable                         Configure HWLL abort.
                                                 TRUE: Send an abort request to the HWLL builder.
                                                 FALSE: Do not send an abort request to the HWLL builder.

    @return None.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_EnDisableHwllAbortOnDecError(bool enDisable)
{
    rEcu.hwRrdControlReg.b.ECU_HWLL_ABORT_ON_DEC_ERR = enDisable;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether Hardware Linked List prefetch empty.

    @param[in]   None

    @return      bool   TRUE:  HWLL prefetch empty
                        FALSE: HWLL prefetch not empty
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE bool HalEcu_IsPrefetchEmpty(void)
{
    return (rEcu.hwRrdControlReg.b.ECU_HWLL_PRE_FETCH_Q_EMPTY == 1);
}

//-----------------------------------------------------------------------------
/**
    @brief HW support separate mode for the MEPCC and HLBA, if FW using this mode, then
FW should prepare the separate mode address and size.

    @param[in] baseAddr                         ECU sep mode base address.
    @param[in] stepSize                         ECU sep mode step size.
    @param[in] scaleFactor                      ECU sep mode scale factor.
                                                The scaleFactor must be set to 0-3.

    @return None.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_MpeccSepModeInit(uint32_t baseAddr, uint32_t stepSize, uint32_t scaleFactor)
{
    rEcu.ecuSepModeCfg1EcuSepModeBaseAddr310 = baseAddr;
    rEcu.ecuSepModeCfg2.b.ECU_SEP_MODE_BASE_ADDR_39_32 = 0;
    rEcu.ecuSepModeCfg2.b.ECU_SEP_MODE_STEP_SIZE = GET_BITS(stepSize, 4, 0);
    rEcu.ecuSepModeCfg2.b.ECU_SEP_MODE_SCALE_FACTOR = GET_BITS(scaleFactor, 1, 0);
}

//-----------------------------------------------------------------------------
/**
    @brief When channel arbitraction scheme select fairness mode, the fairness mode
    try to limit the number of AU that can be transferred to a NAND channel(AU Budget),
    FW shall  configure the fairness mode AU budget at the initialize.

    @param[in] auBudget               The AU budget value for fairness mode, the maximum value is 3.

    @return None.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_CfgFairnessMode(uint32_t auBuget)
{
    if (auBuget > 3)
    {
        return cEcInvalidParameter;
    }

    rEcu.ecuControlAndCfg3.b.ECU_ETC_FAIRNESS_AU_BDG = GET_BITS(auBuget, 1, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief For read path, if the SSD linked list is corrupted, HW won't transfer the
    data to system memory, because it may over-writes important data in the system
    memory, in order to solve this problem, FW should setup the data purge buffer,
    for the hardware to dump un-wanted data.
    Notes: The size of the buffer must be larger than or equal to the worst-case
    scenario of AU size among all the valid AU formats.

    @param[in] bufferAddrL                The lower 32-bits data purge buffer address.
    @param[in] bufferAddrH                The higher 8-bits data purge buffer address.

    @return None.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_SetupDataPurgeBuffer(uint32_t bufferAddrL, uint32_t bufferAddrH)
{
    rEcu.ecuSsdErrBaseAddr310EcuRegSsdErrBaseAddr310 = bufferAddrL;
    rEcu.ecuSsdErrBaseAddr3932.b.ECU_REG_SSD_ERR_BASE_ADDR_39_32 = GET_BITS(bufferAddrH, 7, 0);
}

//-----------------------------------------------------------------------------
/**
    @brief The field of MMC in the DSM descriptor queue determines whether the
    hardware should compete the first 12 bytes of the media metadata against with
    the reference data which always came from the AUX data queue in the FCT SQ.
    The firmware can specify which bits should be compared by configuring a reference
    mask. This API is using to configure the media metadata comparison mask.

    @param[in] maskBit0To31               The media metadata mask bit for bit0 to bit32
    @param[in] maskBit32To63              The media metadata mask bit for bit32 to bit63
    @param[in] maskBit64To95              The media metadata mask bit for bit64 to bit95

    @return None.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_SetMediaMetaDataCompMask(uint32_t maskBit0To31, uint32_t maskBit32To63, uint32_t maskBit64To95)
{
    rEcu.mediaMetadataComparisonMask0EcuXfrMmdCompMsk310 = maskBit0To31;
    rEcu.mediaMetadataComparisonMask1EcuXfrMmdCompMsk6332 = maskBit32To63;
    rEcu.mediaMetadataComparisonMask2EcuXfrMmdCompMsk9564 = maskBit64To95;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used for setting core enable bitmap for debugging purpose.

    @param[in] bitmap                     The bitmap for debugging purpose

    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_SetLdpcEncConfig(uint32_t bitmap)
{
    rEcu.ecuEncCfg.b.ECU_ENC_STAGE1_DBG_CORE_EN = GET_BITS(bitmap, 2, 0);
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to set syndrome over-limit threshold for LDPC code 0-4.

    @param[in] thrCode0                   Syndrome Over-Limt Threshold for LDPC code 0
    @param[in] thrCode1                   Syndrome Over-Limt Threshold for LDPC code 1
    @param[in] thrCode2                   Syndrome Over-Limt Threshold for LDPC code 2
    @param[in] thrCode3                   Syndrome Over-Limt Threshold for LDPC code 3

    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_SetLdpcOverLimitThr(uint32_t thrCode0, uint32_t thrCode1, uint32_t thrCode2, uint32_t thrCode3)
{
    rEcu.ecuDecSolThrP0[0].all= (GET_BITS(thrCode1, 10, 0) << 16) | GET_BITS(thrCode0, 10, 0);
    rEcu.ecuDecSolThrP0[1].all = (GET_BITS(thrCode3, 10, 0) << 16) | GET_BITS(thrCode2, 10, 0);
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to Enable/Disable Host Read Notification.

    @param[in] enDisable                        Enable or Disable Host Read Notification
                                                true: Enable Host Read Notification
                                                false: Disable Host Read Notification
    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_EnDisableHostReadNoti(bool enDisable)
{
    rEcu.ecuControlAndCfg2.b.ECU_ETC_HRN_EN = enDisable;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to Enable/Disable HWLL prefetch slots.

    @param[in] enDisable                        Enable or Disable HWLL prefetch slots
                                                true: Enable HWLL prefetch slots
                                                false: Disable HWLL prefetch slots
    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_EnDisableHwllPrefetchSlot(bool enDisable)
{
    rEcu.hwllFetchControlSignals.b.ECU_HWLL_FETCH_ENABLE = enDisable;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to Enable/Disable the HWLL prefetch slot pending clear.

    @param[in] enDisable                        Enable or Disable the HWLL prefetch slot pending clear
                                                true: Enable the prefetch slot HWLL pending clear
                                                false: Disable the prefetch slot HWLL pending clear
    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_EnDisableHwllPrefetchSlotPendingClear(bool enDisable)
{
    rEcu.hwllFetchControlSignals.b.ECU_HWLL_PENDING_CLEAR = enDisable;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to reset hwll prefetch slots.

    @param[in] None
    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_ResetHwllPrefetchSlot(void)
{
    rEcu.hwllFetchControlSignals.b.ECU_HWLL_FETCH_RESET = 1;
    rEcu.hwllFetchControlSignals.b.ECU_HWLL_FETCH_RESET = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to abort hwll prefetch slots.

    @param[in] timeOutUsec       time out period in usec
    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_AbortHwllPrefetchSlot(uint32_t timeOutUsec)
{
    bool bTimeout = false;
    if (timeOutUsec <= 0)
    {
        return cEcInvalidParameter;
    }

    HalEcu_EnDisableHwllPrefetchSlot(DISABLE);
    HalEcu_EnDisableHwllPrefetchSlotPendingClear(ENABLE);
    Mrvl_WaitUntil(rEcu.ecuIntfStt.b.ECU_INTF_CTRL_HWL_ABT_DONE, timeOutUsec, &bTimeout);
    if (bTimeout)
    {
        return cEcTimeOut;
    }
    HalEcu_EnDisableHwllPrefetchSlotPendingClear(DISABLE);
    HalEcu_ResetHwllPrefetchSlot();
    HalEcu_EnDisableHwllPrefetchSlot(ENABLE);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to get the counts and accumulates the number of a specific bit value (i.e. 0 or 1)
    in the data that is read from NAND before LDPC decoding. refer to the AU format fields - ACE, ACS

    @param[in] counterSel       Counter select
                                cEcuAccumCntSel0 :Select accumulation counter 0
                                cEcuAccumCntSel1 :Select accumulation counter 1
                                cEcuAccumCntSel2 :Select accumulation counter 2
                                cEcuAccumCntSel3 :Select accumulation counter 3
    @param[in] pValue           value pointer
    @return Error Code.
                                cEcNoError: No Error.
                                cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_GetAccumCnt(EcuAccumCntSel_t counterSel,uint32_t *pValue)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(counterSel, cEcuAccumCntSelEnd, cEcInvalidParameter);
    volatile uint32_t *pBaseAccOneCnt = &rEcu.n1sAccumulationCounter0EcuXferAccOneCnt0;
    *pValue = *(pBaseAccOneCnt + counterSel);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to get MPECC Error Data Type.

    @param[in] None
    @return MPECC Error status
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalEcu_GetMpeccErrStatus(void)
{
    return rEcu.mpeccStatus0.all;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to Enable/Disable inject ECU DPP error.

    @param[in] enDisable                        Enable or Disable inject decode scrambler DPP error
                                                true: Enable inject decode scrambler DPP error
                                                false: Disable inject decode scrambler DPP error
    @param[in] dppErrInjectType                 Dpp Err Inject Type
                                                cEcuDppErrInjectEncScr  :encode scrambler DPP error.
                                                cEcuDppErrInjectEncMcrc :encode MCRC DPP error.
                                                cEcuDppErrInjectDecScr  :decode scrambler DPP error.
    @return Error Code.
                                cEcNoError: No Error.
                                cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_EnDisableInjectDppErr(bool enDisable ,EcuDppErrInjectType_t dppErrInjectType)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(dppErrInjectType, cEcuDppErrInjectEnd, cEcInvalidParameter);
    if(enDisable)
    {
        rEcu.ecuScrMcrcDppErrInj.all |=(1 << dppErrInjectType);
    }
    else
    {
        rEcu.ecuScrMcrcDppErrInj.all &= ~(1 << dppErrInjectType);
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to get the parity length of LDPC code after LDPC encoding.
    (These registers are just for debugging, so only for code 0 and 1 (code 2 and 3 are missing).

    @param[in] pLdpcParityLen     Ldpc Parity Len pointer.
    @param[in] memSel             Select ldpc code memory
                                    cEcuLdpcCodeSel0 :Select ldpc code memory 0
                                    cEcuLdpcCodeSel1 :Select ldpc code memory 1
    @return Error Code.
                                    cEcNoError: No Error.
                                    cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_GetLdpcParityLen(uint32_t *pLdpcParityLen, EcuLdpcCodeSel_t memSel)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(memSel, cEcuLdpcCodeSel2, cEcInvalidParameter);
    *pLdpcParityLen = (uint32_t)((memSel == 0) ? rEcu.ldpcCode01ParityLength.b.ECU_ITR_PARITY_LEN_0 : rEcu.ldpcCode01ParityLength.b.ECU_ITR_PARITY_LEN_1);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to get the codeword length of LDPC code after LDPC encoding.
    (These registers are just for debugging, so only for code 0 and 1 (code 2 and 3 are missing).

    @param[in] pLdpcCwLen       Ldpc codeword Len pointer.
    @param[in] memSel               Select ldpc code memory
                                    cEcuLdpcCodeSel0 :Select ldpc code memory 0
    @return Error Code.
                                    cEcNoError: No Error.
                                    cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_GetLdpcCwLen(uint32_t *pLdpcCwLen, EcuLdpcCodeSel_t memSel)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(memSel, cEcuLdpcCodeSel2, cEcInvalidParameter);
    *pLdpcCwLen = (uint32_t)((memSel == 0) ? rEcu.ldpcCode01CodewordLength.b.ECU_ITR_CW_LEN_0: rEcu.ldpcCode01CodewordLength.b.ECU_ITR_CW_LEN_1);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  This API is used to set static clock gating of two RDEC engines.
    The ECU provides clock gating feature for the firmware to stop the clock of the Encoder
    and/or Decoder.It can reduce the power consumption of the ECU during the normal operation.
    When the Encoder/Decoder is disabled, its clock is gated off. The Encoder/Decoder is no longer
    considered as available resource. The firmware must enable at least one Encoder and Decoder,
    otherwise, the ECU can not accept any encoding or decoding request.

    @param[in] engineNum                        controls static clock gating for two RDEC engines
                                                cEcuRdecEngineNum0 : disable all RDEC engines
                                                cEcuRdecEngineNum1: enable one RDEC engine
                                                cEcuRdecEngineNum2: enable two RDEC engines
    @return Error Code.
                                                cEcNoError: No Error.
                                                cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_SetRdecEngineNum(EcuRdecEngineNum_t engineNum)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(engineNum, cEcuRdecEngineNumEnd, cEcInvalidParameter);
    rEcu.rdecGlobalConfig0.b.ECU_DEC_RDEC_DBG_CORE_EN = engineNum;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to get the size of ROM code size,there is only one rom in Bravera SC5

    @param[in] selType                          LdpcSelType
                                                cEcuLdpcSelEncoder :Selected the encoder
                                                cEcuLdpcSelDecoder :Selected the decoder
    @param[in] pSize                            RomCodeSize
    @return Error Code.
                                                cEcNoError: No Error.
                                                cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_GetRomCodeSize(EcuLdpcSelType_t selType,uint32_t *pSize)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(selType, cEcuLdpcSelEnd, cEcInvalidParameter);
    if(selType == cEcuLdpcSelEncoder)
    {
        *pSize = (uint32_t)rEcu.ecuSchDnlRomCodeSize.b.ECU_SCH_DNL_ENC_ROM_CODE_SIZE;
    }
    else
    {
        *pSize = (uint32_t)rEcu.ecuSchDnlRomCodeSize.b.ECU_SCH_DNL_DEC_ROM_CODE_SIZE;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  This API is used to Enable or Disable Deep Retry LLR Lookup Table Bypass.
    The firmware can instruct the hardware to bypass the Deep Retry LLR Lookup Table
    through ECU_DEC_DRT_CFG register. If the Deep Retry LLR Lookup Table is bypassed,
    the Bin Index is treated as the LLR. Otherwise, the Deep Retry LLR Lookup Table converts
    the Bin Index to LLR. The generated LLR is directly delivered to the Retry Decoder for decoding.

    @param[in] enDisable                Enable or Disable Deep Retry LLR Lookup Table Bypass
                                        False: Disable Deep Retry LLR Lookup Table Bypass
                                        True: Enable Deep Retry LLR Lookup Table Bypass
    @return None.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_EnDisableDeepRetryLlrLutBypass(bool enDisable)
{
    rEcu.deepRetryCfgRegister.b.ECU_DEC_DRT_CFG = enDisable;
}

//-----------------------------------------------------------------------------
/**
    @brief This table converts the Bin Index to the LLR. The table index is the value of 6-bit Bin Index.
    The content of the table entry is the 5-bit LLR. There are total 64 table entries. The entire table is
    directly mapped to ECU register space which can be accessed through ECU_DEC_DRT_LLR_LUT_* registers. The
    firmware is required to program this table if the Retry Decoder is involved in the Deep Retry.
    This API is used to program Deep Retry LLR Lookup Table
    @param[in] llrLutNum                          select the LLR lookUp table
    @param[in] data                               data
    @return Error Code.
                                                  cEcNoError:  No Error.
                                                  cEcInvalidCommand:  the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_ProgDeepRetryLlrLut(uint32_t llrLutNum, uint32_t data)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(llrLutNum, ECU_MAX_DEEP_RETRY_LLR_LUT_ENTRY_NUM, cEcInvalidParameter);
    volatile uint32_t *pDrtCmdEntryAddr = (volatile uint32_t*)((uint32_t)&rEcu.deepRetryLlrLookupTable0);
    *(pDrtCmdEntryAddr + llrLutNum) = data;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  This API is used to Enable or Disable report an 1-bit SRAM data error even though HW can correct it.
    The HW can correct 1-bit data error in most of SRAMs. By setting this register, the HW will report an 1-bit
    SRAM data error even though it can correct it.

    @param[in] enDisable                Enable report an 1-bit SRAM data error
                                        False: Disable report an 1-bit SRAM data error
                                        True: Enable report an 1-bit SRAM data error
    @return None.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalEcu_EnDisableReport1BitSramDataErr(bool enDisable)
{
    rEcu.ecuMemCtrl.b.ECU_MEM_CTRL = enDisable;
}

//-----------------------------------------------------------------------------
/**
    @brief  This API is used to Enable or Disable ECU abort operation.
    the ECU abort operation include Host Read Notification Port Abort,
    Hardware Linked List Port Abort,Master Port Abort.
    Note:This register only supports 32-bit write operations.

    @param[in] intfCtrlType
                                        BIT[0]: Master Port Abort.
                                        BIT[1]: Hardware Linked List Port Abort.
                                        BIT[2]: Host Read Notification Port Abort.
                                        BIT[0]|BIT[1]: Master Port Abort & Hardware Linked List Port Abort
                                        BIT[0]|BIT[2]: Master Port Abort & Host Read Notification Port Abort
                                        BIT[1]|BIT[2]: Hardware Linked List Port Abort & Host Read Notification Port Abort
                                        BIT[0]|BIT[1]|BIT[2]: Master Port Abort & Hardware Linked List Port Abort & Host Read Notification Port Abort
    @return Error Code.
                                        cEcNoError:  No Error.
                                        cEcInvalidParameter:  the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_IntfCtrlOperation(EcuIntfCtrlType_t intfCtrlType)
{
    rEcu.ecuIntfCtrl.all = intfCtrlType;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  This API is used to get ECU abort operation done status.
    the ECU abort operation include Host Read Notification Port Abort,
    Hardware Linked List Port Abort,Master Port Abort.
    @param[in] intfCtrlType
                                        cEcuIntfCtrlAxi: Master Port Abort.
                                        cEcuIntfCtrlHwll: Hardware Linked List Port Abort.
                                        cEcuIntfCtrlHostReadNoti: Host Read Notification Port Abort.
    @return Error Code.
                                        cEcNoError:  No Error.
                                        cEcInvalidParameter: the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalEcu_GetIntfCtrlOperationStatus(EcuIntfCtrlType_t intfCtrlType)
{
    return (rEcu.ecuIntfStt.all & intfCtrlType);
}

//-----------------------------------------------------------------------------
/**
    @brief  The ECU provides 2 traces. One is from the Encoder and another is from the Decoder.
    Since ECU only has one Trace Port, It can only outputs one trace at a time. The firmware can
    select the trace through ECU_TRP_CFG_SEL_* registers.This API is used to select the trace Type,
    the values for the registers are given by FCT4 spec.

    @param[in] traceType                select the trace
                                        cEcuTraceTypeEncoder:Encoder trace
                                        cEcuTraceTypeDecoder:Decoder trace
    @return Error Code.
                                        cEcNoError:  No Error.
                                        cEcInvalidParameter: the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_SelTraceType(EcuTraceType_t traceType)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(traceType, cEcuTraceTypeEnd, cEcInvalidParameter);
    if(traceType == cEcuTraceTypeEncoder)
    {
        rEcu.ecuTrpCfgSel[0] = 0;
        rEcu.ecuTrpCfgSel[1] = 0;
        rEcu.ecuTrpCfgSel[2] = 0;
        rEcu.ecuTrpCfgSel[3] = 0;
    }
    else
    {
        rEcu.ecuTrpCfgSel[0] = 101;
        rEcu.ecuTrpCfgSel[1] = 102;
        rEcu.ecuTrpCfgSel[2] = 108;
        rEcu.ecuTrpCfgSel[3] = 109;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  This API is used to Enable/Disable AXI Error mask.

    @param[in] enDisable                Enable AXI Error mask
                                        False: Disable AXI Error mask
                                        True: Enable AXI Error mask
    @param[in] axiErrType
                                        cEcuMainAxiReadErr:the main AXI read error
                                        cEcuRaidSwapAxiReadErr:the RAID swap AXI read error
                                        cEcuMainAxiWriteErr:the main AXI write error
                                        cEcuRaidSwapAxiWriteErr:the RAID swap AXI write error
    @return Error Code.
                                        cEcNoError:  No Error.
                                        cEcInvalidParameter: the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_EnDisableAxiErrMask(bool enDisable ,EcuAxiErrType_t axiErrType)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(axiErrType, cEcuAxiErrTypeEnd, cEcInvalidParameter);
    if(enDisable)
    {
        rEcu.ecuIntfCfg.all |=(1 << axiErrType);
    }
    else
    {
        rEcu.ecuIntfCfg.all &= ~(1 << axiErrType);
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to Set Axi related registers.
    @param[in] regIndex                          register index
                                                  cEcuAxiConfigReg1:ECU AXI Configuration 1
                                                  cEcuAxiConfigReg2:ECU AXI Configuration 2
                                                  cEcuAxiConfigReg3:ECU AXI Configuration 3
                                                  cEcuAxiConfigReg4:ECU AXI Configuration 4
                                                  cEcuAxiConfigReg5:ECU AXI Configuration 5
                                                  cEcuAxiConfigReg6:ECU AXI Configuration 6
    @param[in] data                              data
    @return Error Code.
                                                  cEcNoError:  No Error.
                                                  cEcInvalidCommand:  the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_SetAxiReg(EcuAxiConfigRegIndex_t regIndex, EcuAxiCfg_t const *pData)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(regIndex, cEcuAxiConfigRegEnd, cEcInvalidParameter);
    volatile EcuAxiCfg_t *pAxiBaseAddr = (volatile EcuAxiCfg_t*)((uint32_t)&rEcu.ecuAxiCfg1[0]);
    (pAxiBaseAddr + regIndex)->b.MAXRSP = pData->b.MAXRSP;
    (pAxiBaseAddr + regIndex)->b.PROT = pData->b.PROT;
    (pAxiBaseAddr + regIndex)->b.BUFFERABLE = pData->b.BUFFERABLE;
    (pAxiBaseAddr + regIndex)->b.LOCK = pData->b.LOCK;
    (pAxiBaseAddr + regIndex)->b.LEN = pData->b.LEN;
    if(regIndex < 5)
    {
        (pAxiBaseAddr + regIndex)->b.ID = pData->b.ID;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to Get value of Axi related registers.
    @param[in] regIndex                          register index
                                                  cEcuAxiConfigReg1:ECU AXI Configuration 1
                                                  cEcuAxiConfigReg2:ECU AXI Configuration 2
                                                  cEcuAxiConfigReg3:ECU AXI Configuration 3
                                                  cEcuAxiConfigReg4:ECU AXI Configuration 4
                                                  cEcuAxiConfigReg5:ECU AXI Configuration 5
                                                  cEcuAxiConfigReg6:ECU AXI Configuration 6
    @param[in] pData                             data
    @return Error Code.
                                                  cEcNoError:  No Error.
                                                  cEcInvalidCommand:  the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_GetAxiRegConfiguration(EcuAxiConfigRegIndex_t regIndex, EcuAxiCfg_t *pData)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(regIndex, cEcuAxiConfigRegEnd , cEcInvalidParameter);
    volatile EcuAxiCfg_t *pAxiBaseAddr = (volatile EcuAxiCfg_t*)((uint32_t)&rEcu.ecuAxiCfg1[0]);
    *pData = *(pAxiBaseAddr + regIndex);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief the RAID mode is configured when initialization or test the RAID feature. the RAID mode include
    normal mode, extend mode and external mode, when doing the RAID recovery operation in M7 core, firmware
    need to get the RAID mode and according the RAID mode to set he start RAID id.

    @param[in] void

    @return RAID mode.
                                                0: RAID normal mode
                                                1: RAID extend mode
                                                2: RAID external mode
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE EcuRaidMode_t HalEcu_GetRaidMode(void)
{
    return (rEcu.ecuRaidControlAndStatus0.b.ECU_RAID_CFG & 0x3);
}

//-----------------------------------------------------------------------------
/**
    @brief  configure the SEC-DED error report type

    @param[in] secDedErrReportType
                                        cEcuSecDedErrReportOnlyDed:only report DED error
                                        cEcuSecDedErrReportSecAndDed:Report both SEC and DED error
    @return Error Code.
                                        cEcNoError:  No Error.
                                        cEcInvalidParameter: the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_ConfigureSecDedErrReportType(EcuSecDedErrorReportType_t secDedErrReportType)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(secDedErrReportType, cEcuSecDedErrReportTypeEnd, cEcInvalidParameter);

    rEcu.ecuMemCtrl.b.ECU_MEM_CTRL = secDedErrReportType;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Get SEC-DED error interrupt status

    @param[in] none

    @return    error interrupt status
                                        BIT(0):RDEC SRAM DPP interrupt
                                        BIT(1):RAID SRAM DPP interrupt
                                        BIT(2):ROM DPP err
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalEcu_GetSecDedErrIntStatus(void)
{
    return rEcu.ecuIntr.all;
}

//-----------------------------------------------------------------------------
/**
    @brief  Clear SEC-DED error interrupt status

    @param[in] secDedErrType
                                        cEcuSecDedRdecErrIntr:RDEC SRAM DPP error interrupt
                                        cEcuSecDedRaidErrIntr:RAID SRAM DPP error interrupt
                                        cEcuSecLdpRomErrIntr:ROM DPP error interrupt
    @return Error Code.
                                        cEcNoError:  No Error.
                                        cEcInvalidParameter: the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_ClearSecDedErrIntStatus(EcuSecDedIntrType_t secDedErrType)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(secDedErrType, cEcuSecDedErrIntrTypeEnd, cEcInvalidParameter);

    rEcu.ecuIntr.all &= ~secDedErrType;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Enable/Disable SEC-DED error interrupt mask.

    @param[in] enDisable                Enable SEC-DED error mask
                                        False: Disable SEC-DED error mask
                                        True: Enable SEC-DED error mask
    @param[in] secDedErrType
                                        cEcuSecDedRdecErrIntr:RDEC SRAM DPP error interrupt
                                        cEcuSecDedRaidErrIntr:RAID SRAM DPP error interrupt
                                        cEcuSecLdpRomErrIntr:cEcuSecDedRomErrIntr
    @return Error Code.
                                        cEcNoError:  No Error.
                                        cEcInvalidParameter: the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalEcu_EnDisableSecDedErrMask(bool enDisable ,EcuSecDedIntrType_t secDedErrType)
{
    ECU_CHECK_PARAM_LARGER_THAN_THR(secDedErrType, cEcuSecDedErrIntrTypeEnd, cEcInvalidParameter);
    if(enDisable)
    {
        rEcu.ecuIntrMsk.all |= secDedErrType;
    }
    else
    {
        rEcu.ecuIntrMsk.all &= ~secDedErrType;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the ECU inforamtion.

    @param[in] printf           stand for that the 'printf' function will be input as an input parameter
    @param[in] dumpFlag         Each Bit of this value stands for:
                                BIT(0): Dump REG info
                                BIT(1): Dump Bus monitor info
    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalEcu_DumpInfo(FctPrintf_t printf,uint32_t dumpFlag)
{
    if(dumpFlag & cEcuDumpReg)
    {
        EcuDumpRegInfo(printf);
    }
    if(dumpFlag & cEcuDumpBusMonitor)
    {
        EcuMonitorBusDump(printf);
        EcuDecSttCamDump(printf);
    }
}
//-----------------------------------------------------------------------------
/**
    @brief dump the ECU REG inforamtion.

    @param[in] printf           stand for that the 'printf' function will be input as an input parameter

    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void EcuDumpRegInfo(FctPrintf_t printf)
{
    uint32_t i;
    uint32_t ecuRegBaseAddr = (uint32_t)&rEcu;
    printf("##:: [ECU REG] ::##\n");
    printf("Address 0x%X - 0x%X\n", ecuRegBaseAddr, ecuRegBaseAddr + sizeof(rEcu));
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x4), ecuRegBaseAddr + 0x18);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x20), ecuRegBaseAddr + 0x48);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x70), ecuRegBaseAddr + 0x84);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x94), ecuRegBaseAddr + 0x98);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0xC4), ecuRegBaseAddr + 0xC8);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0xD0), ecuRegBaseAddr + 0xE0);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x150), ecuRegBaseAddr + 0x158);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x1C0), ecuRegBaseAddr + 0x1CC);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x200), ecuRegBaseAddr + 0x204);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x220), ecuRegBaseAddr + 0x220);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x300), ecuRegBaseAddr + 0x300);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x80C), ecuRegBaseAddr + 0x810);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x818), ecuRegBaseAddr + 0x81C);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x828), ecuRegBaseAddr + 0x830);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x8C0), ecuRegBaseAddr + 0x8C8);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x910), ecuRegBaseAddr + 0x910);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x930), ecuRegBaseAddr + 0x934);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x984), ecuRegBaseAddr + 0x988);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x990), ecuRegBaseAddr + 0x994);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x99C), ecuRegBaseAddr + 0x9A4);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x1000), ecuRegBaseAddr + 0x1050);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x1144), ecuRegBaseAddr + 0x1180);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x1A4C), ecuRegBaseAddr + 0x1B48);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x224C), ecuRegBaseAddr + 0x234C);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x3000), ecuRegBaseAddr + 0x3008);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x8FF4), ecuRegBaseAddr + 0x9008);
    HalFct_DumpRegU32(printf, (ecuRegBaseAddr + 0x9010), ecuRegBaseAddr + 0x9020);

    const uint8_t auFmtSize = 10 * sizeof(uint32_t);

    for (uint8_t i = 0; i < 32; i++)
    {
        printf("AU format 0x%X address:0x%X ~ 0x%X\n", i,
                  ecuRegBaseAddr + 0xB00 + i * auFmtSize,
                  ecuRegBaseAddr + 0xB24 + i * auFmtSize);

        HalFct_DumpRegU32(printf, ecuRegBaseAddr + 0xB00 + i * auFmtSize, ecuRegBaseAddr + 0xB24 + i * auFmtSize);
    }
}
//-----------------------------------------------------------------------------
/**
    @brief dump the ECU Monitor Bus inforamtion Part 1.
    ECU TEST BUS. For monitor signals, please set 0x17309010, 0x17309014 , 0x17309018 , 0x1730901C
    as monitor signals to following value and read 0x17309030, 0x17309034, 0x17309038, 0x1730903C

    @param[in] printf           stand for that the 'printf' function will be input as an input parameter

    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void EcuMonitorBusDumpPart1(FctPrintf_t printf)
{
    uint32_t loopCnt = 9;
    uint32_t ecuRegBaseAddr = (uint32_t)&rEcu;
    uint32_t signal[4];
    uint32_t I[] = {1, 2, 3, 5, 6, 8, 9, 0xD, 0xF};
    uint32_t N[] = {3, 3, 0, 1, 7, 0, 1,   0,   5};
    printf("##:: [ECU MONITOR BUS DUMP PART 1] ::##\n");
    for (uint32_t i = 0; i < loopCnt; i++)
    {
        for (uint32_t j = 0; j <= N[i]; j++)
        {
            signal[0] = (I[i] << 8) | (j * 4);
            signal[1] = (I[i] << 8) | (j * 4 + 1);
            signal[2] = (I[i] << 8) | (j * 4 + 2);
            signal[3] = (I[i] << 8) | (j * 4 + 3);

            MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9010,signal[0]);
            MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9014,signal[1]);
            MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9018,signal[2]);
            MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x901c,signal[3]);
            printf("Program 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",ecuRegBaseAddr + 0x9010,
                    signal[0], signal[1], signal[2], signal[3]);

            printf("Read 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",ecuRegBaseAddr + 0x9030,
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9030),
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9034),
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9038),
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x903c));
        }
    }
}
//-----------------------------------------------------------------------------
/**
    @brief dump the ECU Monitor Bus inforamtion Part 2.
    ECU TEST BUS. For monitor signals, please set 0x17309010, 0x17309014 , 0x17309018 , 0x1730901C
    as monitor signals to following value and read 0x17309030, 0x17309034, 0x17309038, 0x1730903C

    @param[in] printf           stand for that the 'printf' function will be input as an input parameter

    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void EcuMonitorBusDumpPart2(FctPrintf_t printf)
{
    uint32_t loopCnt = 5;
    uint32_t ecuRegBaseAddr = (uint32_t)&rEcu;
    uint32_t signal[4];
    uint32_t I[] = {0x0,7, 0xB, 0xC, 0xE};
    uint32_t N[] = {1, 20, 1, 1, 1};

    printf("##:: [ECU MONITOR BUS DUMP PART 2] ::##\n");

    for (uint32_t i = 0; i < loopCnt; i++)
    {
        for (uint32_t j = 0; j <= N[i]; j++)
        {
            signal[0] = (I[i] << 8) | j;
            signal[1] = (I[i] << 8) | j;
            signal[2] = (I[i] << 8) | j;
            signal[3] = (I[i] << 8) | j;

            MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9010,signal[0]);
            MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9014,signal[1]);
            MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9018,signal[2]);
            MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x901c,signal[3]);
            printf("Program 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",ecuRegBaseAddr + 0x9010,
                    signal[0], signal[1], signal[2], signal[3]);

            printf("Read 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",ecuRegBaseAddr + 0x9030,
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9030),
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9034),
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9038),
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x903c));
        }
    }
}
//-----------------------------------------------------------------------------
/**
    @brief dump the ECU Monitor Bus inforamtion Part 3.
    ECU TEST BUS. For monitor signals, please set 0x17309010, 0x17309014 , 0x17309018 , 0x1730901C
    as monitor signals to following value and read 0x17309030, 0x17309034, 0x17309038, 0x1730903C

    @param[in] printf           stand for that the 'printf' function will be input as an input parameter

    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void EcuMonitorBusDumpPart3(FctPrintf_t printf)
{
    uint32_t i = 4;
    uint32_t signal[4];
    uint32_t ecuRegBaseAddr = (uint32_t)&rEcu;
    printf("##:: [ECU MONITOR BUS DUMP PART 3] ::##\n");

    for (uint32_t j = 0; j <= 20; j++)
    {
        signal[0] = (i << 8) | j;
        signal[1] = (i << 8) | (j + 128);
        signal[2] = (i << 8) | (j + 128);

        MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9010,signal[0]);
        MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9014,signal[1]);
        MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9018,signal[2]);

        printf("Program 0x%x: 0x%08x 0x%08x 0x%08x \n",ecuRegBaseAddr + 0x9010,
                signal[0], signal[1], signal[2]);

        printf("Read 0x%x: 0x%08x 0x%08x 0x%08x \n",ecuRegBaseAddr + 0x9030,
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9030),
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9034),
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9038));
    }
}
//-----------------------------------------------------------------------------
/**
    @brief dump the ECU Monitor Bus inforamtion Part 4.
    ECU TEST BUS. For monitor signals, please set 0x17309010, 0x17309014 , 0x17309018 , 0x1730901C
    as monitor signals to following value and read 0x17309030, 0x17309034, 0x17309038, 0x1730903C

    @param[in] printf           stand for that the 'printf' function will be input as an input parameter

    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void EcuMonitorBusDumpPart4(FctPrintf_t printf)
{
    uint32_t i = 0xA;
    uint32_t signal[4];
    uint32_t ecuRegBaseAddr = (uint32_t)&rEcu;
    printf("##:: [ECU MONITOR BUS DUMP PART 4] ::##\n");

    for (uint32_t j = 0; j <= 8; j++)
    {
        signal[0] = (i << 8) | (j * 2);
        signal[1] = (i << 8) | (j * 2 + 1);
        signal[2] = (i << 8) | (j * 2);
        signal[3] = (i << 8) | (j * 2 + 1);

        MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9010,signal[0]);
        MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9014,signal[1]);
        MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9018,signal[2]);
        MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x901c,signal[3]);

        printf("Program 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",ecuRegBaseAddr + 0x9010,
                signal[0], signal[1], signal[2], signal[3]);

        printf("Read 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",ecuRegBaseAddr + 0x9030,
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9030),
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9034),
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9038),
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x903c));
    }
}
//-----------------------------------------------------------------------------
/**
    @brief dump the ECU Monitor Bus inforamtion Part 5.
    ECU TEST BUS. For monitor signals, please set 0x17309010, 0x17309014 , 0x17309018 , 0x1730901C
    as monitor signals to following value and read 0x17309030, 0x17309034, 0x17309038, 0x1730903C

    @param[in] printf           stand for that the 'printf' function will be input as an input parameter

    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void EcuMonitorBusDumpPart5(FctPrintf_t printf)
{
    uint32_t i = 0xF;
    uint32_t j = 128;
    uint32_t signal[4];
    uint32_t ecuRegBaseAddr = (uint32_t)&rEcu;
    printf("##:: [ECU MONITOR BUS DUMP PART 5] ::##\n");

    signal[0] = (i << 8) | j;
    signal[1] = (i << 8) | j;
    signal[2] = (i << 8) | j;
    signal[3] = (i << 8) | j;

    MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9010,signal[0]);
    MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9014,signal[1]);
    MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x9018,signal[2]);
    MV_REG_WRITE_DWORD(ecuRegBaseAddr, 0x901c,signal[3]);

    printf("Program 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",ecuRegBaseAddr + 0x9010,
            signal[0], signal[1], signal[2], signal[3]);

    printf("Read 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",ecuRegBaseAddr + 0x9030,
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9030),
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9034),
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x9038),
                    MV_REG_READ_DWORD(ecuRegBaseAddr, 0x903c));
}

//-----------------------------------------------------------------------------
/**
    @brief Dump the ECU Decoder Status CAM.
    The information is this CAM could correlate the tag ID with DCMD ID and AU ID.
    Dump steps:
    1.Set tag ID n (0~31) to dec_status_cam_cpu_acc_addr 501Ch[4:0]
    2.Read dec_status_cam_cpu_acc_data 5020h[25:0]
        a.Bit [25]: Shows whether tag ID n is active or not (0 means this tag is not used)
        b.Bit [24]: Shows whether tag ID n is marked as an abort target or not
        c.Bit [23:11]: DCMD ID of tag ID n
        d.Bit [10:3]: AU ID of tag ID n
        e.Bit [2:0]: AU EID of tag ID n

    @param[in] printf           stands for that the 'printf' function will be input through
                                an input parameter
    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void EcuDecSttCamDump(FctPrintf_t printf)
{
    uint32_t curTagId = 0;
    uint32_t curIdPerLine = 0;
    uint32_t dataPerLine[4] = {0};
    volatile uint32_t* pConfig = (volatile uint32_t*) ((uint32_t)&rEcu + 0x501C);
    volatile uint32_t* pData = (volatile uint32_t*) ((uint32_t)&rEcu + 0x5020);
    printf("##:: [ECU Decoder Status CAM] ::##\n");
    printf("5020h:[25]tag ID n is active or not, [24]tag ID n is marked as an abort target or not\n");
    printf("      [23:11]DCMD ID of tag ID n, [10:3]AU ID of tag ID n, [2:0]AU EID of tag ID n\n");

    for (; curTagId < 32;) //totally 32 tag IDs
    {
        for (; curIdPerLine < 4; curIdPerLine++) //each line print data of 4 tag ID
        {
            *pConfig = curTagId + curIdPerLine;
            dataPerLine[curIdPerLine] = *pData;
        }
        printf("AU Tag 0x%2x - 0x%2x: %x, %x, %x, %x\n", curTagId, (curTagId + 3), dataPerLine[0], dataPerLine[1], dataPerLine[2], dataPerLine[3]);
        curTagId += 4;
        curIdPerLine = 0;
    }
}

DRAM_CODE static void EcuMonitorBusDump(FctPrintf_t printf)
{
    EcuMonitorBusDumpPart1(printf);
    EcuMonitorBusDumpPart2(printf);
    EcuMonitorBusDumpPart3(printf);
    EcuMonitorBusDumpPart4(printf);
    EcuMonitorBusDumpPart5(printf);
}
/***********************************************************************************
*                               ECU Module  End                                    *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Different AU format have different effective AU size, fw should calculate
the effective AU size according to the specify ecu AU format.

    @param[in] pEcuAuFmt                     Ecu AU format pointer.
    @param[in] paritySize                    LDPC parity size

    @return Effective AU size.
**/
//-----------------------------------------------------------------------------
static uint32_t CalculateEffectiveAuSize(EcuAuFmt_t const *pEcuAuFmt, uint32_t paritySize)
{
    uint32_t hlbaSizeInAu = 0;
    uint32_t cwNumPerAu = pEcuAuFmt->field.NC + 1;

    switch (pEcuAuFmt->field.HLH)
    {
        case cEcuHlbaDropNone:
           hlbaSizeInAu = pEcuAuFmt->field.HLSS * HLBA_BASE_SIZE * pEcuAuFmt->field.L2A_RATIO;
           break;

        case cEcuHlbaDropFirst:
           hlbaSizeInAu = pEcuAuFmt->field.HLSS * HLBA_BASE_SIZE;  //Need to confirm whether Vaill support TWO_LBA_EN like WP
           break;

        case cEcuHlbaDropAll:
           hlbaSizeInAu = 0;
           break;

        default:
           break;
    }

    // HOST_USER_DATA_SIZE already include host sector, host metadata, bcrc
     //uint32_t hostMpecc = GET_BIT(pEcuAuFmt->field.MPE, 0) * MPECC_SIZE;

    uint32_t sysDataMpecc = GET_BIT(pEcuAuFmt->field.MPE, 1) * MPECC_SIZE;
    uint32_t metaAuxSize = pEcuAuFmt->field.MEDIA_METADTA_SIZE;
    uint32_t mediaMetaCrcBytes = META_CRC_SIZE * GET_BIT(pEcuAuFmt->field.MCE, 1);
    uint32_t mediaUserCrcBytes = GET_BIT(pEcuAuFmt->field.MCE, 0) * ((GET_BIT(pEcuAuFmt->field.MCS, 0) + 2) * MEDIA_CRC_BASE_SIZE);
    uint32_t paritySizePerCw = (pEcuAuFmt->field.ECD == 1) ? 0 : paritySize;
    uint32_t paritySizePerAU = paritySizePerCw * cwNumPerAu;

    uint32_t totalHostSize = pEcuAuFmt->field.HOST_USER_DATA_SIZE * pEcuAuFmt->field.L2A_RATIO + hlbaSizeInAu;
    uint32_t totalSysSize = metaAuxSize + mediaMetaCrcBytes + sysDataMpecc; //Need to confirm
    uint32_t xferSizePerAu = totalHostSize + totalSysSize + mediaUserCrcBytes + paritySizePerAU;
    uint32_t roundXferSize = xferSizePerAu + (xferSizePerAu % 2);

    return roundXferSize;
}

