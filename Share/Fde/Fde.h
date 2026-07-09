#pragma once
// ============================================================================
//
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
//
//  This computer program contains confidential and proprietary information,
//  and may NOT be reproduced or transmitted, in whole or in part, in any form,
//  or by any means electronic, mechanical, photo-optical, or otherwise, and
//  may NOT be translated into another language without the express written
//  permission from LITEON Corporation.
//
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
//
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#define FDE_KEY_TYPE                0x41323536  // A256
#define FDE_RANGE_NUM               32
#define FDE_RESET_RETRY_CNT         16
#define FDE_KEY_BACKUP_CNT          2
#define FDE_KEY_ARRAY_LEN           8
#define FDE_IV_ARRAY_LEN            4
#define FDE_MEK_BIT                 640
#define LOAD_RKEK                   (uint32_t*)0xffffffff
#define FDE_MAES_ALL_AESKEY_SIZE    80         // 256+256+128 bit
#define BCM_MAES_KEY_SIZE           32         // 256bit
#define BCM_MAES_IV_SIZE            16         // 128bit
#define FDE_MAES_MKEK_BIT           640
#define FDE_MAES_KEY_BIT            256
#define FDE_MAES_UV_BIT             128
//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define FDE_PRINTF(F,args...)       Debug_Log(cLogFde, cLogInfo, ("[FDE] " F, ##args)) ///< Debug message print out
#define FDE_TEST_KEY                FALSE
#define FDE_IPCC_TIMEOUT            20
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef enum
{
    FDE_EC_NOERROR = 0,
    FDE_EC_GENKEY,
    FDE_EC_TAG,
    FDE_EC_CHECKSUM,
    FDE_EC_NAMESPACE,
    FDE_EC_INIT,
    FDE_EC_MEMORY_WRITE,
    FDE_EC_MEMORY_READ,
    FDE_EC_KEYSETTING,
    FDE_EC_NON_USED = 0x7FFFFFFF
} FDE_STATUS_e;

typedef enum
{
    MON_FDE_DUMP,                 // 0
    MON_FDE_MAES_GET_KEY,         // 1
    MON_FDE_SET_TEST_KEY,         // 2
    MON_FDE_RESET_ALL_KEY,        // 3
    MON_FDE_SET_RANGE,            // 4
    MON_FDE_BACKUP_KEY,           // 5
    MON_FDE_DUMP_BACKUP_KEY,      // 6
    MON_FDE_RESTORE_KEY,          // 7
    MON_FDE_MAES_RANGE_LOCK,      // 8
    MON_FDE_AES_ENABLE,           // 9
    MON_FDE_DEVICE_FORMAT,        // A
    MON_FDE_SET_LOCAL_RANGE,      // B
    MON_FDE_DUMP_RANGE,           // C
    MON_FDE_SET_RLUT,             // D
} MON_FDE_DUMP_e;

typedef enum
{
    MSG_FDE_HOST_SET_RANGE = 0,
    MSG_FDE_HOST_GEN_KEY,
    MSG_FDE_HOST_TEST,
    MSG_FDE_LAST
} MSG_FDE_SUBOP_e;

typedef enum
{
    FDE_TRACELOG_KEYSIZE,           // 0
    FDE_TRACELOG_SETKEY,
    FDE_TRACELOG_SETXTS,
    FDE_TRACELOG_SETIV,
    FDE_TRACELOG_FLUSHRECORD,
    FDE_TRACELOG_RLUT,
    FDE_TRACELOG_LBARANGE,
    FDE_TRACELOG_WRENABLE,
    FDE_TRACELOG_RDENABLE,
    FDE_TRACELOG_RANGEVALID,
    FDE_TRACELOG_RANGEBYPASS
} TraceLogFde_e;

/**
 * Result
 */
typedef enum
{
  	CPH_RESULT_SUCCESS,					///< success
  	CPH_RESULT_FAILURE,				    ///< failure
  	CPH_RESULT_HW_ERROR,			    ///< HW error
  	CPH_RESULT_UNEXPECTED_ERROR,		///< unexpected error
  	CPH_RESULT_PARAM_ERROR,				///< paremeter error
  	CPH_RESULT_AUTH_ERROR,			    ///< MAC/Signature error
  	CPH_RESULT_SELF_TEST_ERROR			///< self test error
} CPH_RESULT_e;

typedef struct
{
    uint32_t FDEValidTag;
    uint32_t NumOfNameSpace;
    uint32_t AESKeyType;
} FDE_AREA_HEADER_t;

typedef struct
{
    uint32_t NameSpaceIdx0;
    uint32_t AESKeyType;
    uint32_t AESKey[FDE_KEY_ARRAY_LEN]; // 256 bits
    uint32_t XTSKey[FDE_KEY_ARRAY_LEN]; // 256 bits
    uint32_t IV[FDE_IV_ARRAY_LEN];      // 128 bits
    uint32_t StartLba;
    uint32_t SecCnt;
    uint32_t Checksum;
} FDE_KEY_INFO_t;

typedef struct
{
    uint32_t lbaH;
    uint32_t lbaL;
    uint32_t lbaCntH;
    uint32_t lbaCntL;
} FDE_RANGE_INFO_t;

typedef struct
{
    FDE_AREA_HEADER_t   FdeAreaHeader;    // 12 bytes
    FDE_KEY_INFO_t      FdeKeyInfo[SUP_NUM_OF_NAMESPACES]; // 100 * 32 bytes
    FDE_KEY_INFO_t      FdeKeyInfoBackup;
} FDE_INFO_PAYLOAD_t;

typedef union HlbaData_t
{
    uint32_t raw[2];

    struct
    {
        uint64_t LBA  : (64 - 9);
        uint64_t NSID : 9;
    } b;
} HlbaData_t;


typedef struct
{
    uint32_t  fdeTimeout;                             //  4 bytes
    uint8_t   searchKeyFail[SUP_NUM_OF_NAMESPACES];   // 16 bytes
    uint8_t   genKeyFail[SUP_NUM_OF_NAMESPACES];      // 16 bytes
    uint32_t  maesStatus[SUP_NUM_OF_NAMESPACES];      // 64 bytes
} TraceLogFde_t;

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------
Error_t   Fde_OneTimeInit(void);
Error_t   Fde_FirstTimeInit(void);
Error_t   Fde_SetNSRange(uint8_t nsid, BOOL isResetRange);
Error_t   Fde_SetLocalRange(uint8_t rangeID, uint32_t lbaS, uint32_t lbaCnt, uint32_t rangeCnt, BOOL isResetRange);
Error_t   Fde_SearchKey(uint8_t nsid, FDE_KEY_INFO_t **pAesKeyInfo);
Error_t   Fde_HeaderCheck(void);
Error_t   Fde_ResetAllKey(void);
Error_t   Fde_FormatResetKey(IpcAdminCmdEntry_t* pCmd, uint32_t opCode);
Error_t   Fde_DumpInfo(uint32_t nsid);
uint32_t  Fde_CaculateCheckSum(FDE_KEY_INFO_t *pAesKeyInfo);
void      Fde_MonCmd(MsgMon_t *pMsg);
void      Fde_SetTestKey(uint32_t nsid, uint32_t keyPattern);
Error_t   Fde_GenMek(void);
Error_t   Fde_BackupKey(uint32_t nsid);
Error_t   Fde_RestoreKey(uint32_t nsid);
