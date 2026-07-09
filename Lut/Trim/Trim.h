#pragma once
/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/


//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "Debug.h"
#include "LutMsg.h"

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

//ftl entry count /taa max cnt = 8192 / 32 = 256
#define Trim_BgTrimCnt (256)
//-----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//  Macros definitions:
// ----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
//void               Trim_LookupRoot(MsgTrim_t* pMsg, uint32_t unc, uint32_t nsId, uint32_t laa, uint32_t cnt, uint32_t rand4K);
void               Trim_ClearPba(MsgTrim_t* pMsg, uint32_t fragId, uint32_t nsId, uint32_t laa, uint8_t value, uint32_t rand4K);
void               Trim_ClearL2P(MsgTrim_t* pMsg, uint32_t fragId, uint32_t nsId, uint32_t laa, uint32_t len, uint32_t unc);
uint32_t           Trim_AddTrimTable(uint32_t nsId, uint32_t laa, uint32_t unc);
void               Trim_BgTrim(void);
void               Trim_MinusReqCnt(MsgTrim_t* pMsg);
void               Trim_MinusNuse(uint16_t taaIdx);
void               Trim_DumpInfo(uint32_t *param);
void               Trim_DumpTrimESN();
void               Trim_BgTrimDone(void);
uint32_t           Trim_SetFragment(uint32_t fragId, uint32_t nsId, uint32_t laa);

//-----------------------------------------------------------------------------
//  Inline function reference
//-----------------------------------------------------------------------------

//! @brief: Trim Dump Info Type--------
enum
{
    TRIM_ADD_TRIM_TABLE = 0,
    TRIM_SN,
    TRIM_DUMP_INFO_MAX
};
