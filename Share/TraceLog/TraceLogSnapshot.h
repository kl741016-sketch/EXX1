/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*
* @file TraceLogSnapshot.h
*
* The TraceLog module header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalSflash.h"
#include "TraceLogBlock.h"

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
typedef struct _tagTracelogSnapshot_t
{
    TracelogInfo_t      info;
    uint32_t            crc;
    uint32_t            adminMode;
    uint8_t             reserved[SFLASH_SIZE_PAGE - (sizeof(TracelogInfo_t) + 3 * sizeof(uint32_t))];
    uint32_t            initCnt;
} TracelogSnapshot_t;
COMPILE_ASSERT((sizeof(TracelogSnapshot_t) == SFLASH_SIZE_PAGE), "shall be SFLASH_SIZE_PAGE:256 bytes size");

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief  save trace log snapshot.

    @details
            - save trace log snapshot to Nor flash.
    @return     Error_t
**/
//-----------------------------------------------------------------------------
Error_t TracelogSnapshot_NorWrite(void);

//-----------------------------------------------------------------------------
/**
    @brief  read trace log snapshot.

    @details
            - read trace log snapshot from Nor flash.
    @return     Error_t
**/
//-----------------------------------------------------------------------------
Error_t TracelogSnapshot_NorRead(void);

