/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

/***********************************************************************************
*                                                                                  *
* Include files                                                        *
*                                                                                  *
***********************************************************************************/
#include "FwConfig.h"
#include "HalTimer.h"

/***********************************************************************************
*                                                                                  *
* FX1 Fail Factor
*                                                                                  *
***********************************************************************************/
typedef enum
{
    MAIN_STOP_HW_ERROR,
    MAIN_STOP_PANIC,
    MAIN_STOP_EXCEPTION,
    MAIN_STOP_MEMORYERROR,
    MAIN_STOP_DOUBLE_MEMORY_ERROR,
    MAIN_STOP_ROOTINFO_READ_ERROR,
    MAIN_STOP_ROOTINFO_WRITE_ERROR,
    MAIN_STOP_PLP_BACKUP_FAILED,
    MAIN_STOP_TOC_READ_ERROR,
    MAIN_STOP_NSID_LBA_READ_ERROR,
    MAIN_STOP_PLP_USERDATA,
    MAIN_STOP_SYSDATA_READ_ERROR,
    MAIN_ERROR_FREE_BLOCK_EXHAUSTED,
    MAIN_STOP_OVERPROVISION_EXHAUSTED,
    MAIN_STOP_ENTER_ADMIN_MOD,
    MAIN_STOP_LASTLOG_REBUILD_ERROR,
    MAIN_STOP_PLP_CAP_FAILED,
    MAIN_STOP_SPOR_INIT_FAILED,
    MAIN_STOP_SPOR_FTL_REBUILD_FAILED,
    MAIN_STOP_POR_REBUILD_ERROR,
    MAIN_STOP_MEDIA_UNEXPECTED_ERROR,
    MAIN_ERROR_CNT

} FailBitmapSymbolName_t;

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define FailBitmap_YES(pos)       BIT(pos)
#define FailBitmap_NO(x)          (0)

/***********************************************************************************
*                                                                                  *
* Mini and Full dump Bitmap                                                        *
*                                                                                  *
***********************************************************************************/
#define FULLDUMPBITMAP            (FailBitmap_YES(MAIN_STOP_HW_ERROR)                               |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_PANIC)                                  |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_EXCEPTION)                              |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_MEMORYERROR)                            |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_DOUBLE_MEMORY_ERROR)                    |\
      /*Bitmap_WriteFullDump*/     FailBitmap_NO (MAIN_STOP_ROOTINFO_READ_ERROR)                    |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_ROOTINFO_WRITE_ERROR)                   |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_PLP_BACKUP_FAILED)                      |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_TOC_READ_ERROR)                         |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_NSID_LBA_READ_ERROR)                    |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_PLP_USERDATA)                           |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_SYSDATA_READ_ERROR)                     |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_ERROR_FREE_BLOCK_EXHAUSTED)                  |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_OVERPROVISION_EXHAUSTED)                |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_ENTER_ADMIN_MOD))                       |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_LASTLOG_REBUILD_ERROR)                  |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_PLP_CAP_FAILED)                         |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_SPOR_INIT_FAILED)                       |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_SPOR_FTL_REBUILD_FAILED)                |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_POR_REBUILD_ERROR)

#define MINIDUMPBITMAP            (FailBitmap_YES(MAIN_STOP_HW_ERROR)                               |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_PANIC)                                  |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_EXCEPTION)                              |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_MEMORYERROR)                            |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_DOUBLE_MEMORY_ERROR)                    |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_ROOTINFO_READ_ERROR)                    |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_ROOTINFO_WRITE_ERROR)                   |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_PLP_BACKUP_FAILED)                      |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_TOC_READ_ERROR)                         |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_NSID_LBA_READ_ERROR)                    |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_PLP_USERDATA)                           |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_SYSDATA_READ_ERROR)                     |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_ERROR_FREE_BLOCK_EXHAUSTED)                  |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_OVERPROVISION_EXHAUSTED)                |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_ENTER_ADMIN_MOD))                       |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_LASTLOG_REBUILD_ERROR)                  |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_PLP_CAP_FAILED)                         |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_SPOR_INIT_FAILED)                       |\
      /*Bitmap_WriteFullDump*/     FailBitmap_YES(MAIN_STOP_SPOR_FTL_REBUILD_FAILED)                |\
      /*Bitmap_WriteMiniDump*/     FailBitmap_YES(MAIN_STOP_POR_REBUILD_ERROR)

//-----------------------------------------------------------------------------
//  ###################### Debug feature information #######################
//-----------------------------------------------------------------------------
typedef struct
{
    // For debug dump
    uint32_t     symbol;
    uint32_t     oneBitErrAddrH;
    uint32_t     oneBitErrAddrL;
    uint32_t     twoBitErrAddrH;
    uint32_t     twoBitErrAddrL;
    uint32_t     hwllRdBufAddr;
    uint32_t     hwllRdBufSize;
    uint16_t     bootFinishBitMap;
    uint16_t     finishRecord;
    union
    {
      uint32_t all;
      struct
      {
            uint32_t occurred    : 1;
            uint32_t FAMode      : 1;
            uint32_t trigger     : 1;
            uint32_t notifyLut   : 1;
            uint32_t wrFinish    : 1;
            uint32_t wllRdFinish : 1;
            uint32_t rsvd        :26;
      };
    };

    #if CO_SUPPORT_ERROR_INJECTION
    void*       pCallBack;
    uint32_t    cmdId;
    #endif
}DebugFeatureInfo_t;

typedef struct
{
    uint32_t     wllRecordBitmap;
    uint32_t     wllSaveOffset;

}WLLRecordInfo_t;

typedef enum
{
    cDD_Write = 0,
    cDD_Read,

}FullDumpNandMode_t;

typedef enum
{
    cOpDebugDumpWrite,
    cOpWorkLoadLogRead,
    cOpWorkLoadLogSaveEntry,
    cOpDebugDumpErase,
    cOpCount
}DebugFeatureOpCode_t;

extern DebugFeatureInfo_t smDebugFeature;

#define BOOT_FINISH(S)  (BIT_SET(smDebugFeature.bootFinishBitMap, BIT(S)))