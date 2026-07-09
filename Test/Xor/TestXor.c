// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file TestXor.c
*
* The XOR test APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "TestXor.h"
#include "MemIo.h"
#include "Debug.h"
#include "HalCpu.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/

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
    @brief Test search command in queue mode.

    @param[in]  addr      the base address of test memory
    @param[in]  pattern   search pattern
    @param[in]  size      memory data size, 64 bytes minimum
    @param[in]  mask      mask bits of search pattern
    @param[in]  width     support 8 bits search and 32 bits search
    @param[in]  mode      1: search mismatch pattern, 0: search match pattern
    @param[in]  limit     0: default search max number is 16, 1 ~ 16: specified a search max value

    @return     Error_t     returns a error code
                            cEcNoError:  test passed
                            cEcError  :  test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_XorSearchCmd(uint64_t addr, uint32_t pattern, uint32_t size, uint32_t mask, XorSearchWidth_t width, XorSearchMode_t mode, uint8_t limit)
{
    if (!TEST_ALIGNED(addr, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address not 4 bytes aligned.\n"));
        return cEcError;
    }

    if (!TEST_ALIGNED(size, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should align to 4 bytes.\n"));
        return cEcError;
    }

    if (size < 64)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should not be less than 64 bytes.\n"));
        return cEcError;
    }
    else if (size >= 0x40000000)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should be less than 0x40000000.\n"));
        return cEcError;
    }

    Error_t error;
    Error_t cmdStatus;
    bool bTimeout = false;
    uint16_t cmdId;
    XorSearchResult_t searchResult;
    XorCommand_t command;
    XorPatternSearchCommand_t searchInfo;
    uint8_t matchCnt = 0;
    uint8_t index;

    searchInfo.address = addr;
    searchInfo.pattern = pattern;
    searchInfo.mask = mask;
    searchInfo.byteCount = size;
    searchInfo.isReverseSearch = 0;
    searchInfo.maxLimit = limit;
    searchInfo.searchWidth = width;
    searchInfo.searchMode = mode;

    command.patternSearch = searchInfo;

    error = HalXor_PushSearchCmd(pXorQueueMgr, &command, &cmdId);
    if (error == cEcNotAligned)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address or size invalid.\n"));

        return cEcError;
    }
    else if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));

        return cEcError;
    }

    Mrvl_WaitUntil(((cmdStatus = HalXor_GetCmdStatus(pXorQueueMgr, cmdId)) != cEcInProgress), 5000 * 1000, &bTimeout);
    if (bTimeout || (cmdStatus == cEcError))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));

        return cEcError;
    }

    HalXor_GetSearchCmdResult(pXorQueueMgr, cmdId, &searchResult);
    matchCnt = (uint8_t)(searchInfo.maxLimit ? MIN(searchInfo.maxLimit, searchResult.patternSearchMatchCount) : searchResult.patternSearchMatchCount);
    matchCnt = (matchCnt > 16) ? 16 : matchCnt;
    Debug_Log(cLogCommon, cLogInfo,("Search count is %d!\n", matchCnt));

    for (index = 0; index < matchCnt; index++)
    {
        Debug_Log(cLogCommon, cLogInfo,("Addr[%d] = 0x%X\n", index, searchResult.patternMatchAddress[index]));
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Test copy command in queue mode.

    @param[in]  srcAddr       the source address of copy data, aligned 4 bytes
    @param[in]  destAddr      the destination address of copy data, aligned 4 bytes
    @param[in]  size          the size of copy data, unit is byte, 64 bytes minimum
    @param[in]  crcEnable     destinate data add CRC behind each block
    @param[in]  hlbaEnable    TRUE：generate a 4byte HLBA after each block data
                              FALSE：does not generate HLBA
    @param[in]  mpeccEnable   TRUE：generate a 12byte MPECC after each block data
                              FALSE：does not generate MPECC
    @param[in]  hlba          If hlbaEnable is true, the newly generated HLBA is specified by this parameter
                              If hlbaEnable is false, this parameter can be any value

    @return     Error_t     returns a error code
                            cEcNoError:  test passed
                            cEcError  :  test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_XorCopyCmd(uint64_t srcAddr, uint64_t destAddr, uint32_t size, bool crcEnable, bool hlbaEnable, bool mpeccEnable, uint32_t hlba)
{
    if (!TEST_ALIGNED(srcAddr, 4) || !TEST_ALIGNED(destAddr, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address not 4 bytes aligned.\n"));
        return cEcError;
    }

    if (!TEST_ALIGNED(size, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should align to 4 bytes.\n"));
        return cEcError;
    }

    if (size < 64)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should not be less than 64 bytes.\n"));
        return cEcError;
    }
    else if (size >= 0x40000000)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should be less than 0x40000000.\n"));
        return cEcError;
    }

    Error_t error;
    bool bTimeout = false;
    uint16_t cmdId;
    XorCommand_t command;
    XorCopyCommand_t copyInfo;
    XorBlockFormat_t format = (XorBlockFormat_t){0};

    format.bcrcEnable = crcEnable;
    format.bcrcSeed = format.bcrcEnable ? cBcrcSeedAllOne : 0;
    format.mpeccEnable = mpeccEnable;
    format.hlba = hlbaEnable ? hlba : 0;
    format.hlbaSize = hlbaEnable ? 4 : 0;

    copyInfo.address.linear.dest = destAddr;
    copyInfo.address.linear.src = srcAddr;
    copyInfo.byteCount = size;
    copyInfo.addrMode = cXorLinearAddressMode;
    copyInfo.isRd1Descramble = 0;
    copyInfo.isWrScramble = 0;
    copyInfo.isDecrypt = 0;
    copyInfo.srcNsId = 0;
    copyInfo.isEncrypt = 0;
    copyInfo.destNsId = 0;
    copyInfo.scrambleSeed = 0;
    copyInfo.rd1BlkFormat = (XorBlockFormat_t){0};
    copyInfo.wrBlkFormat = format;
    copyInfo.blockCount = 1;

    command.copy = copyInfo;

    error = HalXor_PushCopyCmd(pXorQueueMgr, &command, &cmdId);
    if (error == cEcNotAligned)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address or size invalid.\n"));
        return cEcError;
    }
    else if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

    Mrvl_WaitUntil((HalXor_GetCmdStatus(pXorQueueMgr, cmdId) == cEcNoError), 5000 * 1000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }
    Debug_Log(cLogCommon, cLogInfo, ("Command success.\n"));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Test zero bit count command in queue mode.

    @param[in]  address       Address space support 128G(bit[36:0])(must be 4-byte aligned)
    @param[in]  byteCount     Byte count (must be multiple of 4), 64 bytes minimum
    @param[in]  bitValue      Bit value (must be 0 or 1)

    @return     Error_t     returns a error code
                            cEcNoError:  test passed
                            cEcError  :  test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_XorBitCountCmd(uint64_t address, uint32_t byteCount, uint8_t bitValue)
{
    if (!TEST_ALIGNED(address, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address not 4 bytes aligned.\n"));
        return cEcError;
    }

    if (!TEST_ALIGNED(byteCount, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should align to 4 bytes.\n"));
        return cEcError;
    }

    if (byteCount < 64)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should not be less than 64 bytes.\n"));
        return cEcError;
    }
    else if (byteCount >= 0x40000000)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should be less than 0x40000000.\n"));
        return cEcError;
    }

    Error_t error;
    bool bTimeout = false;
    uint16_t cmdId;
    uint32_t result = 0;
    XorCommand_t command;
    XorBitCountCommand_t bitCountCmd;

    bitCountCmd.address = address;
    bitCountCmd.byteCount = byteCount;
    bitCountCmd.bitValue = bitValue;

    command.bitCount = bitCountCmd;

    error = HalXor_PushBitCountCmd(pXorQueueMgr, &command, &cmdId);
    if (error == cEcNotAligned)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address or size invalid.\n"));
        return cEcError;
    }
    else if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

    Mrvl_WaitUntil((HalXor_GetCmdStatus(pXorQueueMgr, cmdId) == cEcNoError), 5000 * 1000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

    result = HalXor_GetBitCountCmdResult(pXorQueueMgr, cmdId);
    if (result == INVALID_XOR_COUNT_NUM)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }
    Debug_Log(cLogCommon, cLogInfo,("Count result is %d\n", result));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Test compare command in queue mode.

    @param[in]  src1             the source address1
    @param[in]  src2             the source address2
    @param[in]  byteCount        Byte count (must be multiple of 4), 64 bytes minimum

    @return     Error_t     returns a error code
                            cEcNoError:  test passed
                            cEcError  :  test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_XorCompareCmd(uint64_t src1, uint64_t src2, uint32_t byteCount)
{
    if (!TEST_ALIGNED(src1, 4) || !TEST_ALIGNED(src2, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address not 4 bytes aligned.\n"));
        return cEcError;
    }

    if (!TEST_ALIGNED(byteCount, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should align to 4 bytes.\n"));
        return cEcError;
    }

    if (byteCount < 64)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should not be less than 64 bytes.\n"));
        return cEcError;
    }
    else if (byteCount >= 0x40000000)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should be less than 0x40000000.\n"));
        return cEcError;
    }

    Error_t error;
    Error_t cmdStatus;
    bool bTimeout = false;
    uint16_t cmdId;
    XorCommand_t command;
    XorCompareCommand_t compareCmd;
    XorBlockFormat_t rd1BlkFormat = {0};
    XorBlockFormat_t rd2BlkFormat = {0};

    compareCmd.addrMode = 1;
    compareCmd.address.linear.src1 = src1;
    compareCmd.address.linear.src2 = src2;
    compareCmd.isRd1Descramble = 0;
    compareCmd.isRd2Descramble = 1;
    compareCmd.isDecrypt = 0;
    compareCmd.srcNsId = 0;
    compareCmd.blockCount = 1;
    compareCmd.byteCount = byteCount;
    compareCmd.scrambleSeed = 0;
    compareCmd.rd1BlkFormat = rd1BlkFormat;
    compareCmd.rd2BlkFormat = rd2BlkFormat;

    command.compare = compareCmd;

    error = HalXor_PushCompareCmd(pXorQueueMgr, &command, &cmdId);
    if (error == cEcNotAligned)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address or size invalid.\n"));
        return cEcError;
    }
    else if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

    Mrvl_WaitUntil(((cmdStatus = HalXor_GetCmdStatus(pXorQueueMgr, cmdId)) != cEcInProgress), 5000 * 1000, &bTimeout);
    if (bTimeout || (cmdStatus == cEcError))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

    if (cmdStatus == cEcMisCompare)
    {
        Debug_Log(cLogCommon, cLogInfo,("Compare result is miscompare.\n"));
    }
    else
    {
        Debug_Log(cLogCommon, cLogInfo,("Compare result is same.\n"));
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Test pattern fill command in queue mode.

    @param[in]  address       destination address, address space support 128G(bit[36:0])(must be 4-byte aligned)
    @param[in]  pattern       32-bit fill pattern
    @param[in]  byteCount     byte count (must be multiple of 4), 64 bytes minimum
    @param[in]  crcEnable     enable CRC in destination buffer
    @param[in]  hlbaEnable    enable HLBA
    @param[in]  mpeccEnable   enable mpecc
    @param[in]  hlba          hlba value

    @return     Error_t     returns a error code
                            cEcNoError:  test passed
                            cEcError  :  test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_XorPatternFillCmd(uint64_t address, uint32_t pattern, uint32_t byteCount, bool crcEnable, bool hlbaEnable, bool mpeccEnable, uint32_t hlba)
{
    if (!TEST_ALIGNED(address, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address not 4 bytes aligned.\n"));
        return cEcError;
    }

    if (!TEST_ALIGNED(byteCount, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should align to 4 bytes.\n"));
        return cEcError;
    }

    if (byteCount < 64)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should not be less than 64 bytes.\n"));
        return cEcError;
    }
    else if (byteCount >= 0x40000000)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should be less than 0x40000000.\n"));
        return cEcError;
    }

    Error_t error;
    bool bTimeout = false;
    uint16_t cmdId;
    XorCommand_t command;
    XorPatternFillCommand_t patternFillCmd;
    XorBlockFormat_t wrBlkFormat = {0};

    wrBlkFormat.mpeccEnable = mpeccEnable;
    wrBlkFormat.bcrcEnable = crcEnable;
    wrBlkFormat.bcrcSeed = crcEnable ? cTstBcrcSeedAllOne : 0;
    wrBlkFormat.hlba = hlbaEnable ? hlba : 0;
    wrBlkFormat.hlbaSize = hlbaEnable ? 4 : 0;

    patternFillCmd.wrBlkFormat = wrBlkFormat;
    patternFillCmd.addrMode = 1;
    patternFillCmd.address.dest = address;
    patternFillCmd.isScramble = 0;
    patternFillCmd.pattern = pattern;
    patternFillCmd.byteCount = byteCount;
    patternFillCmd.scrambleSeed = 0;
    patternFillCmd.blockCount = 1;

    command.patternFill = patternFillCmd;

    error = HalXor_PushPatternFillCmd(pXorQueueMgr, &command, &cmdId);
    if (error == cEcNotAligned)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address or size invalid.\n"));
        return cEcError;
    }
    else if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

    Mrvl_WaitUntil((HalXor_GetCmdStatus(pXorQueueMgr, cmdId) == cEcNoError), 5000 * 1000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

    Debug_Log(cLogCommon, cLogInfo, ("Command success.\n"));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Test general command in queue mode.

    @param[in]  src1         Source address1
    @param[in]  src2         Source address2
    @param[in]  dest         destination address
    @param[in]  operate      0: start a XOR between two buffers, 1: start a OR between two buffers, 2: start a AND between two buffers
    @param[in]  byteCount    byte count (must be multiple of 4), 64 bytes minimum
    @param[in]  crcEnable    enable CRC in destination buffer
    @param[in]  mpeccEnable  enable mpecc in destination buffer

    @return     Error_t     returns a error code
                            cEcNoError:  test passed
                            cEcError  :  test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_XorGeneralCmd(uint64_t src1, uint64_t src2, uint64_t dest, uint8_t operate, uint32_t byteCount, bool crcEnable, bool mpeccEnable)
{
    if (!TEST_ALIGNED(src1, 4) || !TEST_ALIGNED(src2, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address not 4 bytes aligned.\n"));
        return cEcError;
    }

    if (!TEST_ALIGNED(byteCount, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should align to 4 bytes.\n"));
        return cEcError;
    }

    if (byteCount < 64)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should not be less than 64 bytes.\n"));
        return cEcError;
    }
    else if (byteCount >= 0x40000000)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should be less than 0x40000000.\n"));
        return cEcError;
    }

    Error_t error;
    bool bTimeout = false;
    uint16_t cmdId;
    XorCommand_t command;
    XorGeneralCommand_t generalCmd;
    XorBlockFormat_t wrBlkFormat = {0};

    wrBlkFormat.bcrcEnable = crcEnable;
    wrBlkFormat.bcrcSeed = crcEnable ? cBcrcSeedAllOne : 0;
    wrBlkFormat.mpeccEnable = mpeccEnable;
    generalCmd.addrMode = 1;
    generalCmd.address.linear.src1 = src1;
    generalCmd.address.linear.src2 = src2;
    generalCmd.address.linear.dest = dest;
    generalCmd.operate = operate;
    generalCmd.isRd1Descramble = 0;
    generalCmd.isRd2Descramble = 0;
    generalCmd.isWrScramble = 0;
    generalCmd.isDecrypt = 0;
    generalCmd.srcNsId = 0;
    generalCmd.isEncrypt = 0;
    generalCmd.destNsId = 0;
    generalCmd.byteCount = byteCount;
    generalCmd.scrambleSeed = 0;
    generalCmd.rd1BlkFormat = (XorBlockFormat_t){0};
    generalCmd.rd2BlkFormat = (XorBlockFormat_t){0};
    generalCmd.wrBlkFormat = wrBlkFormat;
    generalCmd.blockCount = 1;

    command.generalCmd = generalCmd;

    error = HalXor_PushGeneralCmd(pXorQueueMgr, &command, &cmdId);
    if (error == cEcNotAligned)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address or size invalid.\n"));
        return cEcError;
    }
    else if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

    Mrvl_WaitUntil((HalXor_GetCmdStatus(pXorQueueMgr, cmdId) == cEcNoError), 5000 * 1000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

    Debug_Log(cLogCommon, cLogInfo, ("Command success.\n"));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Test memory self-check command in queue mode.

    @param[in]  src           source address
    @param[in]  patter        32-bit pattern used for compare with source data
    @param[in]  byteCount     byte count (must be multiple of 4), 64 bytes minimum

    @return     Error_t     returns a error code
                            cEcNoError:  test passed
                            cEcError  :  test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_XorMemSelfChkCmd(uint64_t src, uint32_t pattern, uint32_t byteCount)
{
    if (!TEST_ALIGNED(src, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address not 4 bytes aligned.\n"));
        return cEcError;
    }

    if (!TEST_ALIGNED(byteCount, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should align to 4 bytes.\n"));
        return cEcError;
    }

    if (byteCount < 64)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should not be less than 64 bytes.\n"));
        return cEcError;
    }
    else if (byteCount >= 0x40000000)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should be less than 0x40000000.\n"));
        return cEcError;
    }

    Error_t error;
    Error_t cmdStatus;
    bool bTimeout = false;
    uint16_t cmdId;
    XorCommand_t command;
    XorMemSelfCheckCommand_t memSelfCheck;
    XorBlockFormat_t rdBlkFormat = {0};

    memSelfCheck.addrMode = 1;
    memSelfCheck.address.src = src;
    memSelfCheck.isDescramble = 0;
    memSelfCheck.pattern = pattern;
    memSelfCheck.byteCount = byteCount;
    memSelfCheck.scrambleSeed = 0;
    memSelfCheck.blockCount = 1;
    memSelfCheck.rdBlkFormat = rdBlkFormat;

    command.memSelfCheck = memSelfCheck;

    error = HalXor_PushMemSelfCheckCmd(pXorQueueMgr, &command, &cmdId);
    if (error == cEcNotAligned)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address or size invalid.\n"));
        return cEcError;
    }
    else if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

    Mrvl_WaitUntil(((cmdStatus = HalXor_GetCmdStatus(pXorQueueMgr, cmdId)) != cEcInProgress), 5000 * 1000, &bTimeout);
    if (bTimeout || (cmdStatus == cEcError))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

    if (cmdStatus == cEcMisCompare)
    {
        Debug_Log(cLogCommon, cLogInfo,("Memory self-check result  is miscompare.\n"));
    }
    else
    {
        Debug_Log(cLogCommon, cLogInfo,("Memory self-check result  is same.\n"));
    }

    return cEcNoError;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
