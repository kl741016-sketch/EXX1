#pragma once
// ============================================================================
//
//         Copyright (c) SSSTC Corporation  -  All rights reserved
//
//  This computer program contains confidential and proprietary information,
//  and may NOT be reproduced or transmitted, in whole or in part, in any form,
//  or by any means electronic, mechanical, photo-optical, or otherwise, and
//  may NOT be translated into another language without the express written
//  permission from SSTC Corporation.
//
//
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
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
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 0))
void InitErrorInfoLogList(void);
Error_t GetLogPageError(void* pLogPage, uint64_t transferSize);
#endif
#if (((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 0)) || (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN))
void BuildErrorInfoLogEntry(bool isSpecificCmd, bool isIoCmd, uint32_t cmdId, NvmeSdb_t *pSdb, Error_t error);
#endif

