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
* @file TestXor.h
*
* The XOR test APIs header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "HalXorQueue.h"
#include "Xor.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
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
Error_t Test_XorSearchCmd(uint64_t addr, uint32_t pattern, uint32_t size, uint32_t mask, XorSearchWidth_t width, XorSearchMode_t mode, uint8_t limit);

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
Error_t Test_XorCopyCmd(uint64_t srcAddr, uint64_t destAddr, uint32_t size, bool crcEnable, bool hlbaEnable, bool mpeccEnable, uint32_t hlba);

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
Error_t Test_XorBitCountCmd(uint64_t address, uint32_t byteCount, uint8_t bitValue);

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
Error_t Test_XorCompareCmd(uint64_t src1, uint64_t src2, uint32_t byteCount);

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
Error_t Test_XorPatternFillCmd(uint64_t address, uint32_t pattern, uint32_t byteCount, bool crcEnable, bool hlbaEnable, bool mpeccEnable, uint32_t hlba);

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
Error_t Test_XorGeneralCmd(uint64_t src1, uint64_t src2, uint64_t dest, uint8_t operate, uint32_t byteCount, bool crcEnable, bool mpeccEnable);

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
Error_t Test_XorMemSelfChkCmd(uint64_t src, uint32_t pattern, uint32_t byteCount);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

