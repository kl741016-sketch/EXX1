/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "DebugDump.h"

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define DD_FIRST_RECORD (0x00)
#define DD_COPY_BUFFER(dest, source, size) Mrvl_MemCopy((void*)dest, (void*)source, size)
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
#if (_CLUSTER_ != CLUSTER_ID2)
void DebugDumpRecord_OneTimeInit        (void);
#endif
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN) && (LOADER == DISABLE)
void DebugDumpRecord_FillFullDump       (void);
#endif
void DebugDumpRecord_FillPlpExDump      (void);
void DebugDumpRecord_FillTracelog       (void);
void DebugDumpRecord_CaptureData        (uint32_t irqId);
void DebugDumpRecord_FillDFIReg         (uint8_t* pBuffer);
void DebugDumpRecord_FillMiniDumpBody   (uint32_t exceptionAddress, uint32_t stackPointer, uint8_t *pBufferAddress);
void DebugDumpRecord_FillMiniDumpHeader (FailBitmapSymbolName_t symbol, Cstr_t file, uint32_t line);

