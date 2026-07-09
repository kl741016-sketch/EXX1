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
* @file HalXor.c
*
* The generic XOR(Direct Memory Access Controller) module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "RegXor.h"
#include "HalXor.h"

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/// @brief The range of one scale factor
typedef struct
{
    uint16_t lowerBlksize;     ////< The lower block length in the range,[lowerBlksize,upperBlksize]
    uint16_t upperBlksize;     ////< The upper block length in the range,[lowerBlksize,upperBlksize]
} XorScaleRange_t;

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief Supported scale ranges of separate mode in XOR
static const XorScaleRange_t XorScaleRangeExtender[] =
{
    {   512,    1023},  //0- block length is in the range [512B, 1024B)
    {   1024,   2047},  //1- block length is in the range [1024B, 2048B)
    {   2048,   4095},  //2- block length is in the range [2048B, 4096B)
    {   4096,   8191}   //3- block length is in the range [4096B, 8192B)
};

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#ifdef UT_DEBUG
/// Check input pointer whether null or not
#define UT_CHECK_PTR_NOT_NULL(ptr, returnVal)           do\
{                                                         \
    if ((ptr) == NULL)                                    \
    {                                                     \
        return (returnVal);                               \
    }                                                     \
} while(0)
#else
#define UT_CHECK_PTR_NOT_NULL(ptr, returnVal)
#endif

#define ConvertCRCFormatForSDRAMTest(crcSeed)    ((crcSeed) - 1)

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static void ResetXorSearchControl(void);
static void SetupXorBlkFormat(uint32_t dataSize, XorAddressMode_t addressMode, XorBlockFormat_t rd1BlkFormat, XorBlockFormat_t rd2BlkFormat, XorBlockFormat_t wrBlkFormat);
static void SetupXorForBlockAddress(uint64_t buf1Addr, uint64_t buf2Addr, uint64_t buf3Addr, uint32_t dataSize, XorBlockFormat_t rd1BlkFormat,
                                                                                XorBlockFormat_t rd2BlkFormat, XorBlockFormat_t wrBlkFormat, uint32_t blockCount);
static void SetupXorForLinkList(SsdCfgPara_t rd1, SsdCfgPara_t rd2, SsdCfgPara_t wr, uint32_t dataSize, XorBlockFormat_t rd1BlkFormat,
                                                                                XorBlockFormat_t rd2BlkFormat, XorBlockFormat_t wrBlkFormat, uint32_t blockCount);
static void SetupXorForReversedSearchCmd(uint64_t buf1Addr, uint32_t byteCount);
static uint8_t GetExtendedMatchAddress(uint8_t index);
static void SetHostBlockConfiguration(uint32_t FirstBlockRatio, uint32_t Buf_Host_BlockRatio, uint32_t E2E_Index, uint16_t AppTagMask, uint64_t StorageTagMask);
static void SetWriteBufferDIF(uint64_t RefTag, uint16_t AppTag, uint64_t StorageTag);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief XOR non-command queue interrupt enable/disable.

    @param[in]  enable    TRUE: enable interrupt when xor transfer finish with or without masked errors
                          FALSE: disable interrupt when xor transfer finish with or without masked errors

    @return     void
**/
//-----------------------------------------------------------------------------
void HalXor_EnableXorDoneIntr(bool enable)
{
    if (enable)
    {
        rXor64.intrControlAndStatusInsideDmac.b.DMA_DONE_INT = 1;
        rXor64.intrControlAndStatusInsideDmac.b.DMA_DONE_INT_MASK = 0;
    }
    else
    {
        rXor64.intrControlAndStatusInsideDmac.b.DMA_DONE_INT = 0;
        rXor64.intrControlAndStatusInsideDmac.b.DMA_DONE_INT_MASK = 1;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Starts counting the number of 1 or 0 bits in the specified memory area.

    @param[in]  bitCountCmd     some configuration information of this command, which is determined by the caller

    @return     Error_t         cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                                cEcInvalidParameter: 'bitCountCmd' is NULL(UT check)
                                cEcNoError: configure a command is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_StartCountingZerosOrOnes(XorBitCountCommand_t const* bitCountCmd)
{
    UT_CHECK_PTR_NOT_NULL(bitCountCmd, cEcInvalidParameter);
    if (!TEST_ALIGNED(bitCountCmd->address, 4) || !TEST_ALIGNED(bitCountCmd->byteCount, 4) || bitCountCmd->byteCount < 64)
    {
        return cEcNotAligned;
    }

    /// buffer1 = source, buffer3 = destination
    SetupXorForBlockAddress(bitCountCmd->address, 0, bitCountCmd->address, bitCountCmd->byteCount, (XorBlockFormat_t){ 0 },  (XorBlockFormat_t){ 0 }, (XorBlockFormat_t){ 0 }, 1);

    Searchctrl_t searchctrl;
    searchctrl.all = 0;
    searchctrl.b.ZEROCOUNTEN = 1;
    searchctrl.b.ZEROCOUNTSEL = (bitCountCmd->bitValue == 0) ? 0 : 1;
    rXor64.searchctrl.all = searchctrl.all;

    /// Set up command0 and command1 register values
    Command0And1_t command0And1;
    command0And1.all = 0;
    command0And1.b.XORFUNCSEL = 4;
    command0And1.b.DMAENABLE = 1;
    command0And1.b.STARTCOMMAND = 1;
    rXor64.command0And1.all = command0And1.all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Starts comparing n bytes of two memory areas.

    @param[in]  compareCmd      some configuration information of this command, which is determined by the caller

    @return     Error_t         cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                                cEcInvalidParameter: 'compareCmd' is NULL(UT check)
                                cEcNoError: configure a command is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_StartCompare(XorCompareCommand_t const* compareCmd)
{
    UT_CHECK_PTR_NOT_NULL(compareCmd, cEcInvalidParameter);
    if (compareCmd->addrMode == 1)
    {
        if (!TEST_ALIGNED(compareCmd->address.linear.src1, 4) || !TEST_ALIGNED(compareCmd->address.linear.src2, 4)
            || !TEST_ALIGNED(compareCmd->byteCount, 4) || compareCmd->byteCount < 64)
        {
            return cEcNotAligned;
        }
    }
    else
    {
        if (!TEST_ALIGNED(compareCmd->address.ssd.src1.ssdBase, 4) || !TEST_ALIGNED(compareCmd->address.ssd.src2.ssdBase, 4)
            || !TEST_ALIGNED(compareCmd->byteCount, 4) || compareCmd->byteCount < 64)
        {
            return cEcNotAligned;
        }
    }

    /// buffer1 = source1, buffer2 = source2
    if (compareCmd->addrMode == 1)
    {
        SetupXorForBlockAddress(compareCmd->address.linear.src1, compareCmd->address.linear.src2, 0, compareCmd->byteCount,
                                                compareCmd->rd1BlkFormat,  compareCmd->rd2BlkFormat, (XorBlockFormat_t){0}, compareCmd->blockCount);
    }
    else
    {
        SetupXorForLinkList(compareCmd->address.ssd.src1, compareCmd->address.ssd.src2, (SsdCfgPara_t){0}, compareCmd->byteCount,
                                                compareCmd->rd1BlkFormat, compareCmd->rd2BlkFormat, (XorBlockFormat_t){0}, compareCmd->blockCount);

        rXor64.cfg0Register.b.LLA_PARDIS = compareCmd->address.ssd.parityChk ? 0 : 1;
    }

    /// Configure scramble
    if (compareCmd->isRd1Descramble || compareCmd->isRd2Descramble)
    {
        rXor64.scramblectrl.b.SCRAMBLESEL = 1;
        rXor64.scramblectrl.b.SCRAMBLEEN2 = compareCmd->isRd2Descramble;
        rXor64.scrambleseed = compareCmd->scrambleSeed;
        rXor64.scramblectrl.b.SCRAMBLEEN = 1;
    }

    /// Configure read channel 1 AES
    if (compareCmd->isDecrypt)
    {
        rXor64.cfg0Register.b.RDBUFF_AES_CTRL &= 0x2;
        rXor64.aesNameSpaceAndRangeSelects.b.RD_CH1 = compareCmd->srcNsId;
        rXor64.cfg1Register.b.AESNMSPINLBA = 1;
        rXor64.cfg1Register.b.AES_CLK_EN = 1;
    }

    /// Set up command0 and command 1 register values
    Command0And1_t command0And1;
    command0And1.all = 0;
    command0And1.b.XORFUNCSEL = 3;
    command0And1.b.DMAENABLE = 1;
    command0And1.b.STARTCOMMAND = 1;
    rXor64.command0And1.all = command0And1.all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the Host Block Configuration.

    @param[in]  FirstBlockRatio
    @param[in]  Buf_Host_BlockRatio
    @param[in]  E2E_Index
    @param[in]  AppTagMask

    @return     void
**/
//-----------------------------------------------------------------------------
static void SetHostBlockConfiguration(uint32_t         FirstBlockRatio,
                                             uint32_t Buf_Host_BlockRatio,
                                             uint32_t E2E_Index,
                                             uint16_t AppTagMask,
                                             uint64_t StorageTagMask)
{
    if (FirstBlockRatio & (1 << 8))
    {
        rXor64.e2eControl.b.FIRSTHOSTBLOCK_RATIO_EN = 1;
        rXor64.e2eControl.b.FIRSTHOSTBLOCKRATIO = FirstBlockRatio & 0xFF;
    }
    else
    {
        rXor64.e2eControl.b.FIRSTHOSTBLOCK_RATIO_EN = 0;
    }

    rXor64.e2eControl.b.BUFFHOSTBLOCKRATIO  = Buf_Host_BlockRatio & 0xFF;
    rXor64.e2eControl.b.E2EINDEX = E2E_Index & 0xFF;
    rXor64.applicationTagMaskAndE2eindexExtend.b.E2EINDEX_EXT = (E2E_Index >> 8) & 0xFF;

    rXor64.applicationTagMaskAndE2eindexExtend.b.APPTAGMASK   = AppTagMask;

    rXor64.storageTagMaskLsb = (uint32_t)(StorageTagMask & 0xffffffff);
    rXor64.storageTagMaskMsb = (uint32_t)((StorageTagMask >> 32) & 0xffffffff);
    return;
}
//-----------------------------------------------------------------------------
/**
    @brief Set the Write Buffer DIF

    @param[in]  XorQueueCommand_t   pCmd
    @param[in]  RefTag
    @param[in]  AppTag

    @return     void
**/
//-----------------------------------------------------------------------------
static void SetWriteBufferDIF(uint64_t RefTag, uint16_t AppTag, uint64_t StorageTag)
{
    rXor64.writeBufferApplicationTag.b.WRITE_APP = AppTag;

    rXor64.writeBufferLogicalBlockAddressReferenceTag = (uint32_t)(RefTag & U32_ALL_BIT_SET);
    rXor64.refTagMsb = (uint32_t)((RefTag>>32) & U32_ALL_BIT_SET);

    rXor64.storageTagLsb = (uint32_t)(StorageTag & U32_ALL_BIT_SET);
    rXor64.storageTagMsb = (uint32_t)((StorageTag>>32) & U32_ALL_BIT_SET);

    return;
}

//-----------------------------------------------------------------------------
/**
    @brief Starts copying a memory area region.

    @param[in]  copyCmd         some configuration information of this command, which is determined by the caller

    @return     Error_t         cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                                cEcInvalidParameter: 'copyCmd' is NULL(UT check)
                                cEcNoError: configure a command is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_StartCopy(XorCopyCommand_t const* copyCmd)
{
    UT_CHECK_PTR_NOT_NULL(copyCmd, cEcInvalidParameter);
    if (copyCmd->addrMode == 1)
    {
        if (!TEST_ALIGNED(copyCmd->address.linear.src, 4) || !TEST_ALIGNED(copyCmd->address.linear.dest, 4)
            || !TEST_ALIGNED(copyCmd->byteCount, 4) || copyCmd->byteCount < 64)
        {
            return cEcNotAligned;
        }
    }
    else
    {
        if (!TEST_ALIGNED(copyCmd->address.ssd.src.ssdBase, 4) || !TEST_ALIGNED(copyCmd->address.ssd.dest.ssdBase, 4)
            || !TEST_ALIGNED(copyCmd->byteCount, 4) || copyCmd->byteCount < 64)
        {
            return cEcNotAligned;
        }
    }

    /// buffer1=source, buffer3=destination
    if (copyCmd->addrMode == 1)
    {
        SetupXorForBlockAddress(copyCmd->address.linear.src, 0, copyCmd->address.linear.dest,
            copyCmd->byteCount, copyCmd->rd1BlkFormat, (XorBlockFormat_t){0}, copyCmd->wrBlkFormat, copyCmd->blockCount);
    }
    else
    {
        SetupXorForLinkList(copyCmd->address.ssd.src, (SsdCfgPara_t){0}, copyCmd->address.ssd.dest,
            copyCmd->byteCount, copyCmd->rd1BlkFormat, (XorBlockFormat_t){0}, copyCmd->wrBlkFormat, copyCmd->blockCount);

        rXor64.cfg0Register.b.LLA_PARDIS = copyCmd->address.ssd.parityChk ? 0 : 1;
    }

    /// Configure scramble
    if (copyCmd->isRd1Descramble || copyCmd->isWrScramble)
    {
        rXor64.scramblectrl.b.SCRAMBLESEL = copyCmd->isRd1Descramble ? 1 : 0;
        rXor64.scrambleseed = copyCmd->scrambleSeed;
        rXor64.scramblectrl.b.SCRAMBLECHK = (copyCmd->isRd1Descramble && copyCmd->isWrScramble);
        rXor64.scramblectrl.b.SCRAMBLEEN = 1;
    }

    if (copyCmd->isDecrypt)
    {
        rXor64.cfg0Register.b.RDBUFF_AES_CTRL &= 0x2;  ///< Enable read channel AES mode
        rXor64.aesNameSpaceAndRangeSelects.b.RD_CH1 = copyCmd->srcNsId;
    }

    if (copyCmd->isEncrypt)
    {
        rXor64.cfg0Register.b.WRBUFF_AES_CTRL = 0;   ///< Enable write channel AES mode
        rXor64.aesNameSpaceAndRangeSelects.b.WR_CH = copyCmd->destNsId;
    }

    if (copyCmd->isDecrypt || copyCmd->isEncrypt)
    {
        rXor64.cfg1Register.b.AESNMSPINLBA = 1;
        rXor64.cfg1Register.b.AES_CLK_EN = 1;
    }

    /// Set up command0 and command1 register values
    Command0And1_t command0And1;
    command0And1.all = 0;
    command0And1.b.XORFUNCSEL = 4;
    command0And1.b.DMAENABLE = 1;
    command0And1.b.STARTCOMMAND = 1;
    rXor64.command0And1.all = command0And1.all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Starts filling the specified memory region with a 32-bit pattern.

    @param[in]  patternFillCmd    some configuration information of this command, which is determined by the caller

    @return     Error_t           cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                                  cEcInvalidParameter: 'patternFillCmd' is NULL(UT check)
                                  cEcNoError: configure a command is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_StartPatternFill(XorPatternFillCommand_t* patternFillCmd)
{
    UT_CHECK_PTR_NOT_NULL(patternFillCmd, cEcInvalidParameter);
    if (patternFillCmd->addrMode == 1)
    {
        if (!TEST_ALIGNED(patternFillCmd->address.dest, 4) || !TEST_ALIGNED(patternFillCmd->byteCount, 4) || patternFillCmd->byteCount < 64)
        {
            return cEcNotAligned;
        }
    }
    else
    {
        if (!TEST_ALIGNED(patternFillCmd->address.ssd.dest.ssdBase, 4) || !TEST_ALIGNED(patternFillCmd->byteCount, 4) || patternFillCmd->byteCount < 64)
        {
            return cEcNotAligned;
        }
    }

    bool bcrcEnable = FALSE;

    if (patternFillCmd->wrBlkFormat.bcrcEnable)
    {
        bcrcEnable = TRUE;
    }


    if (patternFillCmd->addrMode == 1)
    {
        SetupXorForBlockAddress(0, 0, patternFillCmd->address.dest, patternFillCmd->byteCount,
                                (XorBlockFormat_t){0}, (XorBlockFormat_t){0}, patternFillCmd->wrBlkFormat, patternFillCmd->blockCount);
    }
    else
    {
        SetupXorForLinkList((SsdCfgPara_t){0}, (SsdCfgPara_t){0}, patternFillCmd->address.ssd.dest,
            patternFillCmd->byteCount, (XorBlockFormat_t){0}, (XorBlockFormat_t){0}, patternFillCmd->wrBlkFormat, patternFillCmd->blockCount);

        rXor64.cfg0Register.b.LLA_PARDIS = patternFillCmd->address.ssd.parityChk ? 0 : 1;
    }

    /// Set up 32-bit pattern
    rXor64.sdramTestPatternSeed = patternFillCmd->pattern;
    rXor64.cfg1Register.b.USE_SD_PAT_SEED = 1;

    /// Configure scramble
    if (patternFillCmd->isScramble)
    {
        rXor64.scramblectrl.b.SCRAMBLESEL = 0;
        rXor64.scrambleseed = patternFillCmd->scrambleSeed;
        rXor64.scramblectrl.b.SCRAMBLEEN = 1;
    }

    if (patternFillCmd->isEncrypt)
    {
        rXor64.cfg0Register.b.WRBUFF_AES_CTRL = 0;   ///< Enable write channel AES mode
        rXor64.aesNameSpaceAndRangeSelects.b.WR_CH = patternFillCmd->destNsId;
        rXor64.cfg1Register.b.AESNMSPINLBA = 1;
        rXor64.cfg1Register.b.AES_CLK_EN = 1;
    }

    // Configure E2E pattern fill
    if(patternFillCmd->E2eInfor.metaSize)
    {
        SetHostBlockConfiguration(patternFillCmd->E2eInfor.FirstBlockRatio,
                                  patternFillCmd->E2eInfor.Buf_Host_BlockRatio,
                                  patternFillCmd->E2eInfor.E2E_Index,
                                  patternFillCmd->E2eInfor.AppTagMask,
                                  patternFillCmd->E2eInfor.StorageTagMask);

        SetWriteBufferDIF(patternFillCmd->E2eInfor.RefTag,
                          patternFillCmd->E2eInfor.AppTag,
                          patternFillCmd->E2eInfor.StorageTag);

        if(patternFillCmd->E2eInfor.StorageTagSize != 0)
        {
            rXor64.command2And3.b.STS_EN  = 1;
            rXor64.e2eControl.b.STS_FIELD = patternFillCmd->E2eInfor.StorageTagSize;
        }
        rXor64.applicationTagMaskAndE2eindexExtend.b.GUARD_SIZE      = patternFillCmd->E2eInfor.GuardSizeSel;
        rXor64.applicationTagMaskAndE2eindexExtend.b.GUARD_BYTE_SWAP = patternFillCmd->E2eInfor.GuardSwap;
        rXor64.cfg0Register.b.HGRD_EN2 = 1;
        rXor64.cfg0Register.b.HAPP_EN2 = 1;
        rXor64.cfg0Register.b.HREF_EN2 = 1;
    }

    /// Set up command0 and command1 register values
    Command0And1_t command0And1;
    command0And1.all = 0;
    command0And1.b.SDRAMTSTWRINCRDIS = 0;    ///< Bit[25]:0x0, Clear 'SDRAM Test Write LBA Increment Disable' flag.
    command0And1.b.SDRAMPATFIXEN = 1;        ///< Bit[27]:0x1, Add ability to zero filed pattern for n consecutive sectors start with LBA
    command0And1.b.SDRAMTSTWREN = 1;
    command0And1.b.SDRAMTESTENABLE = 1;
    command0And1.b.SDRAMTSTPATTERN = bcrcEnable ? 3 : 0;
    command0And1.b.SDRAMTSTLBACRCFRMT = patternFillCmd->wrBlkFormat.bcrcSeed ? ConvertCRCFormatForSDRAMTest(patternFillCmd->wrBlkFormat.bcrcSeed) : 0;
    command0And1.b.XORFUNCSEL = 4;
    command0And1.b.DMAENABLE = 1;
    command0And1.b.STARTCOMMAND = 1;
    rXor64.command0And1.all = command0And1.all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Starts specified memory self-check, compare source data and specified 32-bit pattern according to the size of 4 bytes.

    @param[in]  memChkCmd         some configuration information of this command, which is determined by the caller

    @return     Error_t           cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                                  cEcInvalidParameter: 'memChkCmd' is NULL(UT check)
                                  cEcNoError: configure a command is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_StartMemSelfCheck(XorMemSelfCheckCommand_t* memChkCmd)
{
    UT_CHECK_PTR_NOT_NULL(memChkCmd, cEcInvalidParameter);
    if (memChkCmd->addrMode == 1)
    {
        if (!TEST_ALIGNED(memChkCmd->address.src, 4) || !TEST_ALIGNED(memChkCmd->byteCount, 4) || memChkCmd->byteCount < 64)
        {
            return cEcNotAligned;
        }
    }
    else
    {
        if (!TEST_ALIGNED(memChkCmd->address.ssd.src.ssdBase, 4) || !TEST_ALIGNED(memChkCmd->byteCount, 4) || memChkCmd->byteCount < 64)
        {
            return cEcNotAligned;
        }
    }

    bool bcrcEnable = FALSE;
    if (memChkCmd->rdBlkFormat.bcrcEnable)
    {
        memChkCmd->byteCount += 4;
        memChkCmd->rdBlkFormat.bcrcEnable = 0;
        bcrcEnable = TRUE;
    }

    if (memChkCmd->addrMode == 1)
    {
        SetupXorForBlockAddress(memChkCmd->address.src, 0, 0, memChkCmd->byteCount, memChkCmd->rdBlkFormat,
                                    (XorBlockFormat_t){0}, (XorBlockFormat_t){0}, memChkCmd->blockCount);
    }
    else
    {
        SetupXorForLinkList(memChkCmd->address.ssd.src, (SsdCfgPara_t){0}, (SsdCfgPara_t){0}, memChkCmd->byteCount,
                        memChkCmd->rdBlkFormat, (XorBlockFormat_t){0}, (XorBlockFormat_t){0}, memChkCmd->blockCount);

        rXor64.cfg0Register.b.LLA_PARDIS = memChkCmd->address.ssd.parityChk ? 0 : 1;
    }

    /// Set up 32-bit pattern
    rXor64.sdramTestPatternSeed = memChkCmd->pattern;
    rXor64.cfg1Register.b.USE_SD_PAT_SEED = 1;

    /// Configure scramble
    if (memChkCmd->isDescramble)
    {
        rXor64.scramblectrl.b.SCRAMBLESEL = 1;
        rXor64.scrambleseed = memChkCmd->scrambleSeed;
        rXor64.scramblectrl.b.SCRAMBLEEN = 1;
    }

    /// Set up command0 and command1 register values
    Command0And1_t command0And1;
    command0And1.all = 0;
    command0And1.b.SDRAMTSTWREN = 0;
    command0And1.b.SDRAMTSTINCRDIS = 1;
    command0And1.b.SDRAMTSTPATTERN = bcrcEnable ? 3 : 0;
    command0And1.b.SDRAMTSTLBACRCFRMT = memChkCmd->rdBlkFormat.bcrcSeed;
    //command0And1.b.SDRAMTSTLBACRCFRMT = memChkCmd->rdBlkFormat.bcrcSeed ? ConvertCRCFormatForSDRAMTest(memChkCmd->rdBlkFormat.bcrcSeed) : 0;
    command0And1.b.SDRAMTESTENABLE = 1;
    command0And1.b.XORFUNCSEL = 4;
    command0And1.b.DMAENABLE = 1;
    command0And1.b.STARTCOMMAND = 1;
    rXor64.command0And1.all = command0And1.all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Search pattern in specified memory area.
    @detail:
        find memory address i which satisfy following formula.
            (pattern & (~mask)) == (MEM[i] & (~mask))

    @param[in]  searchCmd       some configuration information of this command, which is determined by the caller

    @return     Error_t         cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                                cEcInvalidParameter: 'searchCmd' is NULL(UT check)
                                cEcNoError: configure a command is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_StartPatternSearch(XorPatternSearchCommand_t const* searchCmd)
{
    UT_CHECK_PTR_NOT_NULL(searchCmd, cEcInvalidParameter);
    if (!TEST_ALIGNED(searchCmd->address, 4) || !TEST_ALIGNED(searchCmd->byteCount, 4) || searchCmd->byteCount < 64)
    {
        return cEcNotAligned;
    }

    uint32_t validSize = 0;

    if (searchCmd->isReverseSearch)
    {
        if ((searchCmd->byteCount % HalXor_GetBurstLen()) >> 2 == 0)
        {
            validSize = (HalXor_GetBurstLen() >> 2) - 1;
        }
        else
        {
            validSize =  ((searchCmd->byteCount % HalXor_GetBurstLen()) >> 2) - 1;
        }

        SetupXorForReversedSearchCmd(searchCmd->address, searchCmd->byteCount);
        rXor64.command0And1.b.SDRAMTESTENABLE = 1;
    }
    else
    {
        SetupXorForBlockAddress(searchCmd->address, 0, searchCmd->address, searchCmd->byteCount,
                                    (XorBlockFormat_t){0}, (XorBlockFormat_t){0}, (XorBlockFormat_t){0}, 1);
    }

    /// Set search pattern
    rXor64.searchpattern      = searchCmd->pattern;
    rXor64.searchpatternmask  = searchCmd->mask;

    /// Configure 8 or 32-bit pattern search mode
    Searchctrl_t searchctrl;
    searchctrl.all = 0;
    searchctrl.b.PATTERNSEARCHEN = 1;
    searchctrl.b.PATTERNSEARCHWIDTH = searchCmd->searchWidth;
    searchctrl.b.PATTERNSEARCHMODE = searchCmd->searchMode;
    searchctrl.b.PATTERNSEARCHLIMIT = searchCmd->maxLimit;
    searchctrl.b.SEARCHADRRVRD = searchCmd->isReverseSearch;
    searchctrl.b.BURSTVALIDSZ = validSize;
    searchctrl.b.SEARCHWREN = 1;
    rXor64.searchctrl.all = searchctrl.all;

    /// Set up command0 and command1 register value and start XOR
    Command0And1_t command0And1;
    command0And1.all = 0;
    command0And1.b.XORFUNCSEL = 4;
    command0And1.b.DMAENABLE = 1;
    command0And1.b.STARTCOMMAND = 1;
    rXor64.command0And1.all = command0And1.all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Starts an XOR/OR/AND operation between two buffers.

    @param[in]  generalCmd      some configuration information of this command, which is determined by the caller

    @return     Error_t         cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                                cEcInvalidParameter: 'generalCmd' is NULL(UT check)
                                cEcNoError: configure a command is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_StartGeneralCmd(XorGeneralCommand_t const* generalCmd)
{
    UT_CHECK_PTR_NOT_NULL(generalCmd, cEcInvalidParameter);
    if (generalCmd->addrMode == 1)
    {
        if (!TEST_ALIGNED(generalCmd->address.linear.src1, 4) || !TEST_ALIGNED(generalCmd->address.linear.src2, 4) \
            || !TEST_ALIGNED(generalCmd->address.linear.dest, 4) || !TEST_ALIGNED(generalCmd->byteCount, 4) || generalCmd->byteCount < 64)
        {
            return cEcNotAligned;
        }
    }
    else
    {
        if (!TEST_ALIGNED(generalCmd->address.ssd.src1.ssdBase, 4) || !TEST_ALIGNED(generalCmd->address.ssd.src2.ssdBase, 4) \
            || !TEST_ALIGNED(generalCmd->address.ssd.dest.ssdBase, 4) || !TEST_ALIGNED(generalCmd->byteCount, 4) || generalCmd->byteCount < 64)
        {
            return cEcNotAligned;
        }
    }

    /// buffer1 = source1, buffer2 = source2, buffer3 = destination
    if (generalCmd->addrMode == 1)
    {
        SetupXorForBlockAddress(generalCmd->address.linear.src1, generalCmd->address.linear.src2, generalCmd->address.linear.dest,
                generalCmd->byteCount, generalCmd->rd1BlkFormat, generalCmd->rd2BlkFormat, generalCmd->wrBlkFormat, generalCmd->blockCount);
    }
    else
    {
        SetupXorForLinkList(generalCmd->address.ssd.src1, generalCmd->address.ssd.src2, generalCmd->address.ssd.dest,
                generalCmd->byteCount, generalCmd->rd1BlkFormat, generalCmd->rd2BlkFormat, generalCmd->wrBlkFormat, generalCmd->blockCount);

        rXor64.cfg0Register.b.LLA_PARDIS = generalCmd->address.ssd.parityChk ? 0 : 1;
    }

    /// Configure scramble
    if (generalCmd->isRd1Descramble || generalCmd->isRd1Descramble || generalCmd->isWrScramble)
    {
        rXor64.scramblectrl.b.SCRAMBLESEL = (generalCmd->isRd1Descramble || generalCmd->isRd2Descramble) ? 1 : 0;
        rXor64.scrambleseed = generalCmd->scrambleSeed;
        rXor64.scramblectrl.b.SCRAMBLECHK = ((generalCmd->isRd1Descramble || generalCmd->isRd1Descramble) && generalCmd->isWrScramble);
        rXor64.scramblectrl.b.SCRAMBLEEN = 1;
    }

    if (generalCmd->isDecrypt)
    {
        rXor64.cfg0Register.b.RDBUFF_AES_CTRL &= 0x2;  ///< Enable read channel 1 AES mode
        rXor64.aesNameSpaceAndRangeSelects.b.RD_CH1 = generalCmd->srcNsId;
    }

    if (generalCmd->isEncrypt)
    {
        rXor64.cfg0Register.b.WRBUFF_AES_CTRL = 0;   ///< Enable write channel AES mode
        rXor64.aesNameSpaceAndRangeSelects.b.WR_CH = generalCmd->destNsId;
    }

    if (generalCmd->isDecrypt || generalCmd->isEncrypt)
    {
        rXor64.cfg1Register.b.AESNMSPINLBA = 1;
        rXor64.cfg1Register.b.AES_CLK_EN = 1;
    }

    /// Set up command0 and command 1 register values
    Command0And1_t command0And1;
    command0And1.all = 0;
    command0And1.b.XORFUNCSEL = generalCmd->operate;     ///< select a type of operate
    command0And1.b.DMAENABLE = 1;
    command0And1.b.STARTCOMMAND = 1;
    rXor64.command0And1.all = command0And1.all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Gets the XOR command executed status.

    @param[in]  void

    @return     Error_t       cEcNoError:  Xor execute success or compare same
                              cEcInProgress:  Xor command execute not completed yet
                              cEcError: Xor execute fail
**/
//-----------------------------------------------------------------------------
Error_t HalXor_GetCommandStatus(void)
{
    if (rXor64.dmacStatus.b.XOROPCMPLT == 0)
    {
        return cEcInProgress;
    }

    if ((rXor64.dmacStatus.all & XOR_STATUS_ERROR) != 0)
    {
        return cEcError;
    }

    if (rXor64.dmacStatus.b.XORCMPRFAIL || rXor64.dmacStatus.b.SDRAMTESTFAIL)
    {
        return cEcMisCompare;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Gets the result of the zero or one count operation.

    @param[in]  void

    @return     uint32_t    number of counted zeroes or ones
**/
//-----------------------------------------------------------------------------
uint32_t HalXor_GetZeroOrOneCount(void)
{
    return rXor64.zerocount;
}

//-----------------------------------------------------------------------------
/**
    @brief Returns number of 32-bit words from the DMA read data matching the search pattern.

    @param[in]  void

    @return     uint32_t    number of hits matching search pattern
**/
//-----------------------------------------------------------------------------
uint32_t HalXor_GetPatternMatchCount(void)
{
    return rXor64.ptrnmatchcount;
}

//-----------------------------------------------------------------------------
/**
    @brief Returns selected matching address of the search pattern

    @param[in]  index       match address index (0-15)

    @return     uint64_t    matching address, move two bits to the left to become the actual memory address
                            XOR_INVALID_ADDR: the parameter of 'index' is not valid
**/
//-----------------------------------------------------------------------------
uint64_t HalXor_GetPatternMatchAddress(uint16_t index)
{
    if (index >= XOR_SEARCH_MAX_NUM)
    {
        return XOR_INVALID_ADDR;
    }

    uint64_t matchAddr;
    uint64_t extendedAddr;

    extendedAddr = (uint64_t)GetExtendedMatchAddress((uint8_t)index);
    if (extendedAddr == XOR_INVALID_ADDR)
    {
        return XOR_INVALID_ADDR;
    }

    matchAddr = ((extendedAddr << 32) | (rXor64.ptrnmatchaddr[index])) << 2;

    return matchAddr;
}

//-----------------------------------------------------------------------------
/**
    @brief Get AXI read burst length for xor read request channel.

    @param[in]  void

    @return     uint32_t    return the burst length(byte)
**/
//-----------------------------------------------------------------------------
uint32_t HalXor_GetBurstLen(void)
{
    return (((rXor64.dabCfgRegister.b.CR_LEN) + 1) * 8 * sizeof(uint32_t));
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Resets the XOR search control.
           Note: resetting the XOR search control causes the XOR write channel to be
           enabled and clearance of the XOR operation complete status.

    @param[in]  void

    @return     void
 **/
//-----------------------------------------------------------------------------
static void ResetXorSearchControl(void)
{
    rXor64.searchctrl.all = 0;  ///< Disable pattern search mode
}

//-----------------------------------------------------------------------------
/**
    @brief Sets up the XOR configuration for the specified address mode and block format.

    @param[in]  dataSize       the data size in one block, not include BCRC
    @param[in]  addressMode    address mode
                               cXorSsdAddressMode: linked List logic provides channel address
                               cXorLinearAddressMode: linear or circular buffer mode
    @param[in]  rd1BlkFormat   the xor data block format in read channel 1
    @param[in]  rd2BlkFormat   the xor data block format in read channel 2
    @param[in]  wrBlkFormat    the xor data block format in write channel

    @return     void
**/
//-----------------------------------------------------------------------------
static void SetupXorBlkFormat(uint32_t dataSize, XorAddressMode_t addressMode, XorBlockFormat_t rd1BlkFormat, XorBlockFormat_t rd2BlkFormat, XorBlockFormat_t wrBlkFormat)
{
    Cfg0Register_t cfg0;
    Cfg1Register_t cfg1;

    cfg0.all = 0;
    cfg0.b.LL1_FIXEDADDR = (uint32_t) addressMode;               ///< Read channel 1 fixed address mode
    cfg0.b.LL2_FIXEDADDR = (uint32_t) addressMode;               ///< Read channel 2 fixed address mode
    cfg0.b.LL3_FIXEDADDR = (uint32_t) addressMode;               ///< Write channel Fixed Address mode
    cfg0.b.RDBUFF_AES_CTRL = 3;                                  ///< Bypass read channel AES mode
    cfg0.b.WRBUFF_AES_CTRL = 3;                                  ///< Bypass write channel AES mode
    cfg0.b.XORMPECCEN = rd1BlkFormat.mpeccEnable ? 1 : 0;        ///< Read channel 1 2 MPECC enable
    cfg0.b.XORLBAEN = (rd1BlkFormat.hlbaSize != 0) ? 1 : 0;      ///< Read channel 1 2 HLBA enbale
    cfg0.b.XORMPECCEN2 = (wrBlkFormat.mpeccEnable) ? 1 : 0;      ///< Write channel MPECC enable
    cfg0.b.XORLBAEN2 = (wrBlkFormat.hlbaSize == 0) ? 0 : 1;      ///< Write channel HLBA enable
    cfg0.b.HLBA_32_EN = (rd1BlkFormat.hlbaSize == 4) ? 1 : 0;    ///< HLBA 4-Byte Or 8-Byte check

    if ((wrBlkFormat.fillPattern) && (wrBlkFormat.bcrcEnable))
    {
        cfg0.b.XORDATAFORMAT = wrBlkFormat.bcrcSeed;
    }
    else
    {
        cfg0.b.XORDATAFORMAT = (rd1BlkFormat.bcrcEnable) ? rd1BlkFormat.bcrcSeed : 0;      ///< Read BCRC enable
    }

    cfg1.all = 0;
    cfg1.b.USE_READ_CH2_LBA = (rd2BlkFormat.hlbaSize == 0) ? 0 : 1;   ///< Enable read channel 2 LBA sourse registers
    cfg1.b.USE_WR_XORDATAFORMAT = (wrBlkFormat.bcrcEnable) ? 1 : 0;   ///< Write BCRC enable
    cfg1.b.HLBA_FIELD_32 = (wrBlkFormat.hlbaSize == sizeof(uint32_t)) ? 1 : 0;    ///< HLBA 4-Byte Or 8-Byte
    cfg1.b.WR_XORDATAFORMAT = (wrBlkFormat.bcrcEnable) ? wrBlkFormat.bcrcSeed : 0;///< Write channel BCRC enable
    cfg1.b.AES_CLK_EN = 1;                                             ///< MRE clock enable

    rXor64.cfg0Register.all  = cfg0.all;
    rXor64.cfg1Register.all  = cfg1.all;
    rXor64.command2And3.all = 0;

    if (wrBlkFormat.sepMode)
    {
        uint32_t separateBlocklength = dataSize;
        separateBlocklength += (wrBlkFormat.bcrcEnable) ? 4 : 0;

        uint32_t scaleFactor;

        /// Calculate xor state factor according as the block length
        for (scaleFactor = 0; scaleFactor < (sizeof(XorScaleRangeExtender) / sizeof(XorScaleRange_t)); scaleFactor++)
        {
            if (XorScaleRangeExtender[scaleFactor].lowerBlksize <= separateBlocklength &&
               separateBlocklength <= XorScaleRangeExtender[scaleFactor].upperBlksize)
            {
                break;
            }
        }
        if (scaleFactor >= (sizeof(XorScaleRangeExtender) / sizeof(XorScaleRange_t)))
        {
            return;
        }

        rXor64.mpeccSeparateModeSelect.b.SCALE_FACTOR = scaleFactor;
        rXor64.mpeccSeparateModeSeparateFieldStartingAddress = (uint32_t)XOR_CONVERT_ADDR(wrBlkFormat.sepModeBaseAddr);
        rXor64.separateBaseAddressExtension.b.SEP_BASE_ADDR_EXT = (uint32_t)(XOR_CONVERT_ADDR(wrBlkFormat.sepModeBaseAddr) >> 32);
        rXor64.mpeccSeparateModeSelect.b.SEP_MODE_EN = wrBlkFormat.sepMode;
    }

    if (rd1BlkFormat .hlbaSize != 0)
    {
        rXor64.readBufferLogicalBlockAddress[0] = rd1BlkFormat.hlba & UINT32_MAX;
        rXor64.readBufferLogicalBlockAddress[1] = (uint32_t)(rd1BlkFormat.hlba >> 32);
    }

    if (rd2BlkFormat .hlbaSize != 0)
    {
        rXor64.readBufferChannel2LogicalBlockAddress[0] = rd2BlkFormat.hlba & UINT32_MAX;
        rXor64.readBufferChannel2LogicalBlockAddress[1] = (uint32_t)(rd2BlkFormat.hlba >> 32);
    }

    rXor64.writeBufferLogicalBlockAddress[0] = wrBlkFormat.hlba & UINT32_MAX;
    rXor64.writeBufferLogicalBlockAddress[1] = (uint32_t)(wrBlkFormat.hlba >> 32);
}

//-----------------------------------------------------------------------------
/**
    @brief Sets up the XOR for a simple linear memory operation.

    @param[in]  buf1Addr       start address for xor read channel 1 operation
    @param[in]  buf2Addr       start address for xor read channel 2 operation
    @param[in]  buf3Addr       start address for xor write channel operation
    @param[in]  dataSize       the data size in one block, not include BCRC
    @param[in]  rd1BlkFormat   the xor data block format in read channel 1
    @param[in]  rd2BlkFormat   the xor data block format in read channel 2
    @param[in]  wrBlkFormat    the xor data block format in write channel
    @param[in]  blockCount     number of blocks

    @return     void
**/
//-----------------------------------------------------------------------------
static void SetupXorForBlockAddress(uint64_t buf1Addr, uint64_t buf2Addr, uint64_t buf3Addr, uint32_t dataSize, XorBlockFormat_t rd1BlkFormat,
                                                                    XorBlockFormat_t rd2BlkFormat, XorBlockFormat_t wrBlkFormat, uint32_t blockCount)
{
    uint32_t rdBlkSize = dataSize;
    uint32_t wrBlkSize = dataSize;

    /// Calculate read channel 1 and read channel 2 block size    /// Ask the question of reload address-----
    rdBlkSize += (rd1BlkFormat.bcrcEnable) ? XOR_BCRC_SIZE : 0;
    rdBlkSize += rd1BlkFormat.hlbaSize;
    rdBlkSize += (rd1BlkFormat.mpeccEnable) ? XOR_MPECC_SIZE : 0;

    /// Calculate write channel block size
    wrBlkSize += (wrBlkFormat.bcrcEnable) ? XOR_BCRC_SIZE : 0;
    wrBlkSize += wrBlkFormat.hlbaSize;
    wrBlkSize += (wrBlkFormat.mpeccEnable) ? XOR_MPECC_SIZE : 0;

    /// Set up buffer 1
    rXor64.linkedList1SubsegmentDescTableBaseAddress = (uint32_t)XOR_CONVERT_ADDR(buf1Addr);                 ///< Buffer 1 address
    rXor64.linkedList1StartIndexOrAddress = (uint32_t)XOR_CONVERT_ADDR(buf1Addr);                            ///< Buffer 1 reload address
    rXor64.linkedList1SsdStartLba = (uint32_t)XOR_CONVERT_ADDR(buf1Addr + rdBlkSize * blockCount - 4);       ///< Buffer 1 limit address

    /// Set up extended buffer 1
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[0].b.LL1_TBLBASEADDREXT = \
                        (uint32_t)(XOR_CONVERT_ADDR(buf1Addr) >> 32);            ///< Buffer 1 extended address
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[0].b.LL1_STARTINDXADDREXT = \
                        (uint32_t)(XOR_CONVERT_ADDR(buf1Addr) >> 32);            ///< Buffer 1 extended reload address
    /// Buffer 1 extended limit address
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[0].b.LL1_STARTLBAEXT = \
                (uint32_t)(XOR_CONVERT_ADDR(buf1Addr + rdBlkSize * blockCount - 4) >> 32);

    /// Set up buffer 2
    rXor64.linkedList2SubsegmentDescTableBaseAddress = (uint32_t)XOR_CONVERT_ADDR(buf2Addr);              ///< Buffer 2 address
    rXor64.subsegmentDesc2StartAddressOrIndex = (uint32_t)XOR_CONVERT_ADDR(buf2Addr);                     ///< Buffer 2 reload address
    rXor64.linkedList2SsdStartLba = (uint32_t)XOR_CONVERT_ADDR(buf2Addr + rdBlkSize * blockCount - 4);    ///< Buffer 2 limit address

    /// Set up extended buffer 2
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[1].b.LL1_TBLBASEADDREXT = \
                        (uint32_t)(XOR_CONVERT_ADDR(buf2Addr) >> 32);            ///< Buffer 2 extended address
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[1].b.LL1_STARTINDXADDREXT = \
                        (uint32_t)(XOR_CONVERT_ADDR(buf2Addr) >> 32);            ///< Buffer 2 extended reload address
    /// Buffer 2 extended limit address
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[1].b.LL1_STARTLBAEXT = \
                (uint32_t)(XOR_CONVERT_ADDR(buf2Addr + rdBlkSize * blockCount - 4) >> 32);

    /// Set up buffer 3
    rXor64.linkedList3SubsegmentDescTableBaseAddress = (uint32_t)XOR_CONVERT_ADDR(buf3Addr);                         ///< Buffer 3 address
    rXor64.subsegmentDesc3StartAddressOrIndex = (uint32_t)XOR_CONVERT_ADDR(buf3Addr);                                ///< Buffer 3 reload address
    rXor64.linkedList3SsdStartLba = (uint32_t)XOR_CONVERT_ADDR(buf3Addr + wrBlkSize * blockCount - 4);               ///< Buffer 3 limit address

    /// setup extended buffer 3
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[2].b.LL1_TBLBASEADDREXT = \
                        (uint32_t)(XOR_CONVERT_ADDR(buf3Addr >> 32));            ///< Buffer 3 extended address
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[2].b.LL1_STARTINDXADDREXT = \
                        (uint32_t)(XOR_CONVERT_ADDR(buf3Addr) >> 32);            ///< Buffer 3 extended reload address
    /// Buffer 3 extended limit address
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[2].b.LL1_STARTLBAEXT = \
                (uint32_t)(XOR_CONVERT_ADDR(buf3Addr + wrBlkSize * blockCount - 4) >> 32);

    /// Setup size
    if (rd1BlkFormat.bcrcEnable || (wrBlkFormat.bcrcEnable && wrBlkFormat.fillPattern))
    {
        dataSize += XOR_BCRC_SIZE;
    }
    rXor64.blockSize = dataSize;
    rXor64.blockCount = blockCount;

    /// Setup read channel and write channel format
    SetupXorBlkFormat(dataSize, cXorLinearAddressMode, rd1BlkFormat, rd2BlkFormat, wrBlkFormat);
    ResetXorSearchControl();
}

//-----------------------------------------------------------------------------
/**
    @brief Sets up the XOR for link list memory operation.

    @param[in]  rd1            sub-segment descriptor table parameters for read channel 1 during link list mode
    @param[in]  rd2            sub-segment descriptor table parameters for read channel 2 during link list mode
    @param[in]  wr             sub-segment descriptor table parameters for write channel during link list mode
    @param[in]  dataSize       the data size in one block, not include BCRC
    @param[in]  rd1BlkFormat   the xor data block format in read channel 1
    @param[in]  rd2BlkFormat   the xor data block format in read channel 2
    @param[in]  wrBlkFormat    the xor data block format in write channel
    @param[in]  blockCount     number of blocks

    @return     void
**/
//-----------------------------------------------------------------------------
static void SetupXorForLinkList(SsdCfgPara_t rd1, SsdCfgPara_t rd2, SsdCfgPara_t wr, uint32_t dataSize, XorBlockFormat_t rd1BlkFormat,
                                                                                XorBlockFormat_t rd2BlkFormat, XorBlockFormat_t wrBlkFormat, uint32_t blockCount)
{
    /// Set up buffer 1
    rXor64.linkedList1SubsegmentDescTableBaseAddress = (uint32_t)XOR_CONVERT_ADDR(rd1.ssdBase);    ///< SSD base address
    rXor64.linkedList1StartIndexOrAddress = rd1.startSsdIndex;                                     ///< Source SSD start index

    /// Set up extended buffer 1
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[0].b.LL1_TBLBASEADDREXT = \
                        (uint32_t)(XOR_CONVERT_ADDR(rd1.ssdBase) >> 32);     ///< Source SSD extended base address

    /// Set up buffer 2
    rXor64.linkedList2SubsegmentDescTableBaseAddress = (uint32_t)XOR_CONVERT_ADDR(rd2.ssdBase);      ///< SSD base address
    rXor64.subsegmentDesc2StartAddressOrIndex = rd2.startSsdIndex;                                   ///< Source SSD start index

    /// Set up extended buffer 2
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[1].b.LL1_TBLBASEADDREXT = \
                        (uint32_t)(XOR_CONVERT_ADDR(rd2.ssdBase) >> 32);     ///< Source SSD extended base address

    /// Set up buffer 3
    rXor64.linkedList3SubsegmentDescTableBaseAddress = (uint32_t)XOR_CONVERT_ADDR(wr.ssdBase);      ///< Destination SSD base address
    rXor64.subsegmentDesc3StartAddressOrIndex = wr.startSsdIndex;                                   ///< Destination SSD start index

    /// Set up extended buffer 3
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[2].b.LL1_TBLBASEADDREXT = \
                        (uint32_t)(XOR_CONVERT_ADDR(wr.ssdBase) >> 32);     ///< Destination SSD extended base address

    /// Set up size
    rXor64.blockSize= dataSize + ((rd1BlkFormat.bcrcEnable) ? XOR_BCRC_SIZE : 0);
    rXor64.blockCount = blockCount;

    /// Setup read channel and write channel format
    SetupXorBlkFormat(dataSize, cXorSsdAddressMode, rd1BlkFormat, rd2BlkFormat, wrBlkFormat);
    ResetXorSearchControl();
}

//-----------------------------------------------------------------------------
/**
    @brief Sets up the XOR for a simple linear memory operation of reversed search command.

    @param[in]  buf1Addr     start address for xor read channel 1 operation
    @param[in]  byteCount    the size of data operation(byte)

    @return     void
**/
//-----------------------------------------------------------------------------
static void SetupXorForReversedSearchCmd(uint64_t buf1Addr, uint32_t byteCount)
{
    uint32_t reversedSize;

    reversedSize = XOR_ROUND_UP(byteCount, HalXor_GetBurstLen());
    /// Set up buffer 1
    rXor64.linkedList1SubsegmentDescTableBaseAddress = (uint32_t)XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4);     ///< Buffer 1 address
    rXor64.linkedList1StartIndexOrAddress = (uint32_t)XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4);   ///< Buffer 1 reload address
    rXor64.linkedList1SsdStartLba = (uint32_t)XOR_REVERSE_ADDR(buf1Addr);                           ///< Buffer 1 limit address

    /// Set up extended buffer 1
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[0].b.LL1_TBLBASEADDREXT = \
                        (uint32_t)(XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4) >> 32);   ///< Buffer 1 extended address
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[0].b.LL1_STARTINDXADDREXT = \
                        (uint32_t)(XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4) >> 32);   ///< Buffer 1 extended reload address
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[0].b.LL1_STARTLBAEXT = \
                        (uint32_t)(XOR_REVERSE_ADDR(buf1Addr) >> 32);                      ///< Buffer 1 extended limit address

    /// Set up buffer 3
    rXor64.linkedList3SubsegmentDescTableBaseAddress = (uint32_t)XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4);     ///< Buffer 3 address
    rXor64.subsegmentDesc3StartAddressOrIndex = (uint32_t)XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4);   ///< Buffer 3 reload address
    rXor64.linkedList3SsdStartLba = (uint32_t)XOR_REVERSE_ADDR(buf1Addr);                           ///< Buffer 3 limit address

    /// Set up extended buffer 3
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[2].b.LL1_TBLBASEADDREXT = \
                        (uint32_t)(XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4) >> 32);   ///< Buffer 3 extended address
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[2].b.LL1_STARTINDXADDREXT = \
                        (uint32_t)(XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4) >> 32);   ///< Buffer 3 extended reload address
    rXor64.linkedList1SubsegmentDescTableExtendedAddress[2].b.LL1_STARTLBAEXT = \
                        (uint32_t)(XOR_REVERSE_ADDR(buf1Addr) >> 32);                      ///< Buffer 3 extended limit address

    /// Set up size
    rXor64.blockSize = reversedSize;
    rXor64.blockCount = 1;

    /// Setup read channel and write channel format
    SetupXorBlkFormat(byteCount, cXorLinearAddressMode, (XorBlockFormat_t){0}, (XorBlockFormat_t){0}, (XorBlockFormat_t){0});
    ResetXorSearchControl();
}

//-----------------------------------------------------------------------------
/**
    @brief XOR get extended match address through specified match index.

    @param[in]  index      the index of matching address

    @return     uint8_t    the extended address
                           XOR_INVALID_ADDR: the parameter of index out of ranges
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint8_t GetExtendedMatchAddress(uint8_t index)
{
    if (index < XOR_SEARCH_MAX_NUM)
    {
        return *((uint8_t*)(((uint32_t)(&(rXor64.patternMatchBaseAddressExtension03[0].all)) + index)));
    }
    else
    {
        return XOR_INVALID_ADDR;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief XOR get ecc error count for specific ecc error type and channel.

    @param[in]  errorType       ecc error type.
    @param[in]  chType          channel type

    @return     XorChannelEccErrorCount_t    the ecc error count
**/
//-----------------------------------------------------------------------------
XorChannelEccErrorCount_t HalXor_GetSbeDbeCount(XorEccErrorType_t errorType,XorChannelType_t chType)
{
    XorChannelEccErrorCount_t count;
    volatile uint32_t* ErrCntReg = (volatile uint32_t*)&rXor64.rdCh1SingleErrCnt;

    count.all = 0;
    if((errorType >= cNumberofXorEccErrorType) || (chType >= cNumberofXorChannel))
    {
        return count;
    }

    ErrCntReg += chType*cNumberofXorEccErrorType + errorType;
    count.all = *ErrCntReg;

    return count;
}

//-----------------------------------------------------------------------------
/**
    @brief XOR clear ecc error count for all ecc error type and channel.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalXor_ClrSbeDbeCount(void)
{
   rXor64.command0And1.b.CLR_ECC_CNTR = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief XOR enable/disable ecc error for specific ecc error type and channel.

    @param[in]  errorType   ecc error type.
    @param[in]  chType      channel type
    @param[in]  state       FALSE:disable TRUE:enable

    @return     Error_t     cEcNoError for success,cEcOutOfRange for failure.
**/
//-----------------------------------------------------------------------------
Error_t HalXor_SetSbeDbeEccEnable(XorEccErrorType_t errorType,XorChannelType_t chType,bool state)
{
    Error_t ret = cEcNoError;

    if(errorType >= cNumberofXorEccErrorType)
    {
        return cEcOutOfRange;
    }

    if(errorType == cXorEccErrorTypeSbe)
    {
        switch(chType)
        {
            case cXorChannelTypeRd1:
            case cXorChannelTypeRd2:
            case cXorChannelTypeWr:
                rXor64.command2And3.b.IGNR_ECC_SINGLE_ERR = state?0:1;
                break;

            default:
                ret = cEcOutOfRange;
                break;
        }
    }
    else
    {
        switch(chType)
        {
            case cXorChannelTypeRd1:
                rXor64.command2And3.b.IGNR_RDFF_DBL_ECC_ERR_B1 = state?0:1;
                break;

            case cXorChannelTypeRd2:
                rXor64.command2And3.b.IGNR_RDFF_DBL_ECC_ERR_B2 = state?0:1;
                break;

            case cXorChannelTypeWr:
                rXor64.command2And3.b.IGNR_WRFF_DBL_ECC_ERR = state?0:1;
                break;

            default:
                ret = cEcOutOfRange;
                break;
        }
    }

    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief XOR get dma error status.

    @param[in]  void

    @return    uint32_t     FALSE:not happened error,TRUE:happened error for each not reserved bit;
                        BIT(0)           reserved
                        BIT(1)           DMAC Compare Fail
                        BIT(2)           SDRAM Test Fail.
                        BIT(3)           the storage Tag field of E2E has an Error(only for Vail B0)
                        BIT(4)           CRC errors weredetected in buffer 1
                        BIT(5)           CRC errors weredetected in buffer 2
                        BIT(6)           the single bit error for all the 3channels (RD1, RD2 and WR)(only for Vail B0)
                        BIT(7)           reserved
                        BIT(8)           indicates a failure in Logical BlockReference tag comparison between the two buffers
                        BIT(9)           indicates a failure in Logical BlockApplication Tag comparison between the two buffers
                        BIT(10)          Indicates a failure in Logical Block Guard comparison between thetwo buffers
                        BIT(11)          Channel 1 has detected a MPECC error
                        BIT(12)          Indicates a LBA error was detected in Buffer 1
                        BIT(13)          Indicates Read Channel 2 has detected a MPECC error
                        BIT(14)          Indicates Read Channel 2 has detected a LBA error
                        BIT(15)          DMAC engine reports End-to-End data protection fail
                        BIT(16)          the AXI bridge has detected a Write time out error
                        BIT(17)          the DAB has detected and error in its write FIFO.
                        BIT(18)          the DAB has received a Write abnormalResponse from AXI
                        BIT(19)          AES Engine Error
                        BIT(20)          AXI Bridge Read Timeout Error
                        BIT(21)          Indicates DAB has received an AXI Read abnormal Response
                        BIT(22)          Indicates DAB has detected an AXI Read burst length error.
                        BIT(23)          reserved
                        BIT(24)          write Channel Double Error has been detected
                        BIT(25)          read Channel1 Double Error has been detected
                        BIT(26)          read Channel2 Double Error has been detected
                        BIT(27)          the Linked List logic(s) detected a parity error onthe SSD.
                        BIT(28)          reserved
                        BIT(29)          reserved
                        BIT(30)          reserved
                        BIT(31)          reserved
**/
//-----------------------------------------------------------------------------
uint32_t HalXor_GetDmaErrorStatus(void)
{
    return (rXor64.dmacStatus.all & XOR_STATUS_ERROR);
}

//-----------------------------------------------------------------------------
/**
    @brief XOR clear dma status.

    @param[in]  errorType    dma/xor error type

    @return     void
**/
//-----------------------------------------------------------------------------
void HalXor_ClrDmaErrorStatus(XorDmaErrorType_t errorType)
{
    rXor64.dmacStatus.all &= ~BIT(errorType);
}

//-----------------------------------------------------------------------------
/**
    @brief XOR get Non-command queue interrupt status.

    @param[in]  void

    @return     bool
                            FALSE:interrupt not happened
                            TRUE:interrupt happened
**/
//-----------------------------------------------------------------------------
bool HalXor_GetNonCmdQueueIntrStatus(void)
{
    return rXor64.intrControlAndStatusInsideDmac.b.DMA_DONE_INT;
}

//-----------------------------------------------------------------------------
/**
    @brief XOR clear Non-command queue interrupt status.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalXor_ClrNonCmdQueueIntrStatus(void)
{
    rXor64.intrControlAndStatusInsideDmac.b.DMA_DONE_INT = 1;
}

