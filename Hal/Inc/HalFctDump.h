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
/***********************************************************************************
*
* @file HalFctDump.h
*
* Pure HAL API definition for dump the fct related information.
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define MV_REG_READ_DWORD(base, off)    \
    (*(volatile uint32_t*) ((base) + (off)))

#define MV_REG_WRITE_DWORD(base, off, v)   \
    (*(volatile uint32_t*) ((base) + (off)) = (v))
#define AMOUNT_OF_FCT_MODE_TYPE      6
/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
typedef void (*FctPrintf_t)(Cstr_t fmtStr, ...);

/// @brief fct Module type
typedef enum
{
    cDumpDsm        = BIT(0),                  ///< dump dsm module
    cDumpEcu        = BIT(1),                  ///< dump ecu module
    cDumpFlc        = BIT(2),                  ///< dump flc module
    cDumpNfid       = BIT(3),                  ///< dump nfid module
    cDumpBds        = BIT(4),                  ///< dump bds module
    cDumpFctTop     = BIT(5),                  ///< dump FCT Top module
} FctDumpModuleType_t;

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the FCT inforamtion.

    @param[in] printf           stand for that the 'printf' function will be input as an input parameter
    @param[in] module           Module to Dump
                                0:dump dsm
                                1:dump ecu
                                2:dump flc
                                3:dump nfid
                                4:dump bds
                                5:dump FCT top
                                6:dump all fct module
    @param[in] dumpFlag         Each Bit of this value stands for different meaning for different modules

    @return None.
**/
//-----------------------------------------------------------------------------
void HalFct_DumpFctInfo(FctPrintf_t printf, FctDumpModuleType_t module, uint32_t dumpFlag);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the bds inforamtion.

    @param[in] printf                     stand for that the 'printf' function will be input as an input parameter
    @param[in] address                    start data address to dump
    @param[in] dumpByteSize               byte size to dump

    @return None.
**/
//-----------------------------------------------------------------------------
void HalFct_DumpMemU32(FctPrintf_t printf, uint32_t address, uint32_t dumpByteSize);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the REG inforamtion.

    @param[in] printf                     stand for that the 'printf' function will be input as an input parameter
    @param[in] address                    start data address to dump
    @param[in] endAddr                    end data address to dump

    @return None.
**/
//-----------------------------------------------------------------------------
void HalFct_DumpRegU32(FctPrintf_t printf, uint32_t startAddr, uint32_t endAddr);

#ifdef __cplusplus
}
#endif
