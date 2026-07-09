/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

#pragma once
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "SharedVarsSoc.h"
#include "HostAdminVar.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define SANITIZE_TYPE_CMD           (0)
#define SANITIZE_TYPE_LOG           (1)

#define SUP_CRYPTO_ERASE            0x01
#define SUP_BLOCK_ERASE             0x02
#define SUP_OVERWRITE               0x04

#define NVME_SANITIZE_CAP           (SUP_CRYPTO_ERASE | SUP_BLOCK_ERASE | SUP_OVERWRITE)

/**
 * Sanitize Action
 */
#define SANACT_EXIT_FAILURE  0x1
#define SANACT_BLOCK_ERASE   0x2
#define SANACT_OVER_WRITE    0x3
#define SANACT_CRYPTO_ERASE  0x4

/**
 * Sanitize Status
 */
#define SAN_STATUS_INIT      0x0
#define SAN_STATUS_SUCCESS   0x1
#define SAN_STATUS_OPERATION 0x2
#define SAN_STATUS_FAILED    0x3

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------


/**
 * @brief Sanitize state machine
 */
typedef enum
{
    SANITIZE_SYSINFO_ERROR_LOCK = 0,
    SANITIZE_SYSINFO_ERROR_WRITE,
    SANITIZE_SYSINFO_LOCK,
    SANITIZE_SYSINFO_WRITE,
    SANITIZE_2BUFFER,

    #if (TCG_ENABLE)
    SANITIZE_2LUT,
    #else
    SANITIZE_2DATA,
    #endif

    SANITIZE_2HOST,
    SANITIZE_2EXTRA,
    SANITIZE_CPL_2BUFFER,
    SANITIZE_LOCK,
    SANITIZE_WRITE,
    SANITIZE_DONE,
    SANITIZE_COUNT,
}Sanitize_state_t;

typedef enum
{
    SANITIZE_LOG_REQ = 0,
    SANITIZE_LOG_CPL_2BUFFER,
    SANITIZE_LOG_LOCK,
    SANITIZE_LOG_WRITE,
    SANITIZE_LOG_DONE,
    SANITIZE_LOG_COUNT,
}SanitizeLog_state_t;

typedef enum
{
    SANITIZE_PC_NORMAL = 0,
    SANITIZE_PC_DETECT,
    SANITIZE_PC_PROCESS,
    SANITIZE_PC_COUNT,
}SanitizePowerCycle_state_t;

typedef struct nvme_cmd_sanitize
{
    union
    {
        uint32_t sanitizeDW10;   //DWord 10
        struct
        {
            uint32_t sanact       :3;
            uint32_t ause         :1;
            uint32_t owpass       :4;
            uint32_t oipbp        :1;
            uint32_t noDeallocate :1;
            uint32_t rsvd31_10    :22;
        };
    };
    uint32_t overwritePattern;             // DWord 11
}nvme_cmd_sanitize_t;


/// @brief NVMe Admin Command structure - Sanitize
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0
    nvme_cmd_sanitize_t sanitize;
    uint32_t reserved12[4];       ///< DW15..12

} NvmeAdminSanitize_t;
COMPILE_ASSERT(sizeof(NvmeAdminSanitize_t)==64, "NVMe command size shall be 64");

typedef struct
{
    uint32_t cmdId;
    uint32_t nextStep;
    uint16_t sanitizeStatus;
    uint16_t sanitizeInternal;
    uint32_t sanitizeDW10;
    uint32_t overwritePattern;
} TraceLogSanitizeProcess_t;
COMPILE_ASSERT(sizeof(TraceLogSanitizeProcess_t) == 20, "shall be equal to 20");

typedef struct
{
    uint32_t cmdId;
    uint16_t logTask;
    uint16_t sanitizeStatus;
    uint32_t sanitizeProg;
    uint32_t sanitizeDW10;
} TraceLogSanitizeLog_t;
COMPILE_ASSERT(sizeof(TraceLogSanitizeLog_t) == 16, "shall be equal to 16");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
void SanitizeMgrInit(void);
tADMIN_CMD_STATUS  NvmeCmd_ProcessSanitize(HostAdminCmdCtx_t* pHostCmd, IpcAdminStatusEntry_t* pIpcStsEntry);
Error_t CheckLogPage(HostAdminCmdCtx_t* pHostCmd, uint8_t LID);
Error_t SendSanitizeMsg(HostAdminCmdCtx_t* pHostCmd, uint32_t qid, uint32_t opCode, uint8_t type);
Error_t SanitizePowerCycleEvent(HostAdminCmdCtx_t* pHostCmd);
