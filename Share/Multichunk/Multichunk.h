/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

#pragma once
#include "SharedVarsSoc.h"

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------
#define  ONE_CHUNK_READ_UNIT   (0x40)
#define  ONE_CHUNK_WRITE_UNIT  (0x40)
//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------
extern ATTR_ALWAYS_INLINE void     MultiChunk_IssueCheck(MsgRW_t* pHostCmd);
extern ATTR_ALWAYS_INLINE void     Multichunk_TransDoneCheck(MsgRW_t* pHcmdQ);
extern ATTR_ALWAYS_INLINE void     Multichunk_Check_Rel(uint16_t cmdIndex);
#if (HOST_FEATURE_MULTI_CHUNK == ENABLE)
extern ATTR_ALWAYS_INLINE void     TransferDataDoneHandleMultiChunk(uint32_t cmdId, MsgRW_t* pHostCmd, uint32_t autoEoc);
#endif
