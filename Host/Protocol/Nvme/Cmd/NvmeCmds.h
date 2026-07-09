// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This file contains information that is confidential and proprietary to Marvell
//  International Ltd. Commercial use of this code is subject to licensing terms
//  and is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
#pragma once

//=============================================================================
//
//! @file  NvmeCmds.h
//! @brief NVMe Command codes
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "HalNvme.h"
#include "HalFwQueueMgr.h"
#include "Host.h"
#include "NvmeSramData.h"
#include "NvmeFetchCmd.h"
#include "NvmeIoCmds.h"
#include "HalTimer.h"
#include "HalNvmeController.h"
#include "TeleInfo.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

extern void NvmeCmd_ProcessCommandTransferDone(void);
extern uint8_t gHostEomActive;
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define NVM_CMD_WRITE                           0x01
#define NVM_CMD_READ                            0x02

#define NVME_ADMIN_CMD_TBL_SIZE                 (0x100)
#define NVME_IO_CMD_TBL_SIZE                    (0x100)
#define NVME_GLOBAL_NAMESPACE_ID                (0xFFFFFFFF)
#define NUMBER_OF_SUPPORTED_NS                  ((NvmeCmd_IsNsMgrEnable())? NUMBER_OF_HW_NS : 1)

#define PRINFO_PRACT                            BIT(3)
#define PRINFO_PRCHK_GUARD                      BIT(2)
#define PRINFO_PRCHK_APP_TAG                    BIT(1)
#define PRINFO_PRCHK_REF_TAG                    BIT(0)
#define PRINFO_PRCHK_MASK                       (0x7)

#define PRP_OFFSET_MASK                         ((1 << (12 + HalNvme_ControllerGetMemoryPageSize(0))) - 1)
#define PRP_ALIGN_MASK                          (0x3)

#define GetHcmdAddressInfoPtr(pHostCmd)         (pHostCmd->IoEntry.addrInfo)
#define GetHcmdAddressInfoPtrFromMsg(pHcmdMsg)  (&pHcmdMsg->rwReq.addrInfo)
#define GetHcmdIdFromMsg(pHcmdMsg)              (pHcmdMsg->rwReq.cmdId)
#define GetHcmdOpcodeFromMsg(pHcmdMsg)          (pHcmdMsg->header.b.opCode)
//#define GetHcmdBufDescPtr(pHostCmd)           (&pHostCmd->bufDesc)
#define GetHcmdHandler(pHostCmd)                (pHostCmd->fptr)
#define GetHcmdXferEntryPtr(pHostCmd)           (&pHostCmd->xferEntry)
#define SetHcmdHandler(pHostCmd, handler)       (pHostCmd->fptr=(HcmdHandler_t)handler)
#define SetIoHcmdXferEntryId(pHostCmd, hwCmdId) (pHostCmd->xferEntry.hostCmdId = hwCmdId)
#define GetIoHcmdXferEntryId(pHostCmd)          (pHostCmd->xferEntry.hostCmdId)
#define SetHcmdId(pHostCmd, hwCmdId)            (pHostCmd->cmdId = hwCmdId)

#define GetCommandHandlerDirect(CMD_TBL, CMD_PTR, CMD_CODE, TBL_SIZE) \
{ \
    if (CMD_CODE < TBL_SIZE) \
    { \
        CMD_PTR->fptr = CMD_TBL[CMD_CODE].fptr; \
        CMD_PTR->attr.all = CMD_TBL[CMD_CODE].attr; \
        if (CMD_PTR->fptr == NULL) \
        { \
            CMD_PTR->error = Nvme_MakeGenericCommandErrorCode(cInvalidCommandOpcode, NO_MORE_STATUS_INFO, DO_NOT_RETRY); \
            CMD_PTR->attr.all = 0; \
        } \
    } \
    else \
    { \
        CMD_PTR->error = Nvme_MakeGenericCommandErrorCode(cInvalidCommandOpcode, NO_MORE_STATUS_INFO, DO_NOT_RETRY); \
        CMD_PTR->attr.all = 0; \
    } \
}

//-----------------------------------------------------------------------------
//  FW Commit
//-----------------------------------------------------------------------------
#define FW_CA0_REPLACE_NOT_ACT           (0x0)
#define FW_CA1_REPLACE_RESET_ACT         (0x1)
#define FW_CA2_NOT_REP_RESET_ACT         (0x2)
#define FW_CA3_REPLACE_IMMED_ACT         (0x3)

/// @brief FW Bootup Mode
enum
{
    BOOT_FW_STATE_NONE                   = 0,
    BOOT_FW_STATE_NOW,
    BOOT_FW_STATE_AFT_RST,
    BOOT_FW_STATE_WAIT_CCEN,
    BOOT_FW_STATE_READY_RBT,
    BOOT_FW_STATE_IMMED_READY
};

/// @brief Reset Mode
enum
{
    REBOOT_MODE_NORMAL                 = 0,
    REBOOT_MODE_PRESET,
    REBOOT_MODE_SAFE
};

//-----------------------------------------------------------------------------
//  Sanitize
//-----------------------------------------------------------------------------
#define SANI_CRYPTO_ERASE                BIT(0)
#define SANI_BLOCK_ERASE                 BIT(1)
#define SANI_OVERWRITE                   BIT(2)

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NVMe Command structure by Spec.
typedef struct
{
    union
    {
        uint32_t DW0;       ///< all flags
        struct
        {
            uint32_t OPC:8;         ///< Opcode DW0 bits[7:0]
            uint32_t FUSE:2;        ///< Fused Operation (00=normal, 01=fused 1st command, 10=fused last command, 11=reserved) DW0 bits[9:8]
            uint32_t reserved0:4;   ///< Reserved DW0 bits[13:10]
            uint32_t PSDT:2;        ///< PRP or SGL for Data Transfer(PSDT) DW0 bits[15:14]
            uint32_t CID:16;        ///< Command Identifier DW0 bits[31:16]
        };
    };

    uint32_t NSID;          ///< Namespace Identifier (DW1)
    uint64_t reserved2;     ///< Reaserved (DW3..2)
    uint64_t MPTR_MSGLP;    ///< Metadata pointer (DW5..4)
    uint64_t PRP1_SGL;      ///< PRP Entry 1 or SGL(DW7..6)
    uint64_t PRP2_SGL;      ///< PRP Entry 2 or SGL (DW9..8)
    uint32_t DW10;          ///< Command specific
    uint32_t DW11;          ///< Command specific
    uint32_t DW12;          ///< Command specific // DW12 or NLB
    uint32_t DW13;          ///< Command specific // DW13 or DSM
    uint32_t DW14;          ///< Command specific
    uint32_t DW15;          ///< Command specific
} NvmeAdminCmd_t;
COMPILE_ASSERT(sizeof(NvmeAdminCmd_t)==64, "NVMe command size shall be 64");

/// @brief NVMe I/O Command structure - Read
typedef struct
{
    uint32_t OPC:8;                                     ///< Opcode DW0[7:0]
    uint32_t FUSE:2;                                    ///< Fused Operation (00=normal, 01=fused 1st command, 10=fused last command, 11=reserved) DW0[9:8]
    uint32_t reserved0:4;                               ///< Reserved DW0[13:10]
    uint32_t PSDT:2;                                    ///< PRP or SGL for Data Transfer(PSDT) DW0[15:14]
    uint32_t CID:16;                                    ///< Command Identifier DW0[31:16]

//#if ((_SOC_ == 1098) || ((_SOC_ == 1320) || (_SOC_ == 1321) || (_SOC_ == 1322)) || (_SOC_ == 1097) || (_SOC_ == 1084) || (_SOC_ == 1100) || (_SOC_ == 1321))
    uint32_t NSID:8;        ///< NAMESPACE ID[7:0]
    uint32_t FID :7;        ///< Function Id[14:8]
    uint32_t PID :1;        ///< Port ID[15]
    uint32_t SQID:8;        ///< Submission Queue Id[23:16]
    uint32_t DW1_rsvd1:2;   ///< reserved[25:24]
    uint32_t EA  :1;        ///< AES Range error status[26]
    uint32_t EC  :1;        ///< Command Structure error status[27]
    uint32_t DW1_rsvd2:2;   ///< reserved[29:28]
    uint32_t CT  :2;        ///< Command Type[31:29]
//#else
//    uint32_t NSID:32;        ///< NAMESPACE ID[31:0]
//#endif

    uint32_t reserved2[2];                              ///< Reserved DW3..2
    uint64_t MPTR_MSGLP;                                ///< Metadata Pointer (DW5..4)
    uint64_t PRP1_SGL1;                                 ///< PRP Entry 1 (DW7..6)
    uint64_t PRP2_SGL1;                                 ///< PRP Entry 2 (DW9..8)

    uint64_t SLBA;                                      ///< Starting LBA (DW11..10)

    uint32_t NLB:16;                                    ///< Number of Logical Blocks (DW12 bits[15:00])
    uint32_t reserved12:10;                             ///< Reserved (DW12 bits[25:16])
    uint32_t PRINFO:4;                                  ///< Protection Information Field (DW12 bits[29:26])
    uint32_t FUA:1;                                     ///< Force Unit Access (DW12 bits[30])
    uint32_t LR:1;                                      ///< Limited Retry (DW12 bits[31])

                                                        /// Dataset Management (DSM): attributes for the dataset the LBA(s) being read are associated with
    uint32_t accessFrequency:4;                         ///< DSM Access Frequency  (DW13 bits[03:00])
    uint32_t accessLatency:2;                           ///< DSM Access Latency    (DW13 bits[05:04])
    uint32_t sequentialRequest:1;                       ///< indicates this command is part of sequential write (DW13 bits[06])
    uint32_t incompressible:1;                          ///< indicates data is not compressible (DW13 bits[07])
    uint32_t reserved13:24;                             ///< Reserved (DW13 bits[31:08])

    uint32_t EILBRT;                                    ///< (Expected) Initial Logical Block Reference Tag (DW14)

    uint32_t ELBAT:16;                                  ///< (Expected) Logical Block Application Tag (DW15 bits[15:0])
    uint32_t ELBATM:16;                                 ///< (Expected) Logical Block Application Tag Mask (DW15 bits[31:16])
} NvmeIoRwCommand_t;
COMPILE_ASSERT(sizeof(NvmeIoRwCommand_t)==64, "NVMe read/write command size shall be 64");

/// @brief NVMe Namespace status
typedef enum NvmeNamespaceStatus_t
{
    cNvmeNamespaceStatusUndefined   = 0,                ///< namespace status undefined
    cNvmeNamespaceStatusBecomingReady,                  ///< namespace becoming ready
    cNvmeNamespaceStatusReady,                          ///< namespace ready
    cNvmeNamespaceStatusError                           ///< namespace error
} NvmeNamespaceStatus_t;

/// @brief NVMe Name space
typedef struct
{
    Hlba_t                  sizeHbu;                    ///< namespace size    (host block unit)
    Hlba_t                  capacityHbu;                ///< namespace capacity (host block size unit)
    uint32_t                nsId    :16;                ///< Namespace ID
    uint32_t                LBAF    : 4;                ///< LBA Format
    uint32_t                MS      : 1;                ///< Meta data Settings
    uint32_t                PI      : 3;                ///< Protection Information
    uint32_t                PIL     : 1;                ///< Protection Information Location
    uint32_t                reserved: 7;                ///< reserved
    uint32_t                attachController[(MAX_SUPPORT_FUNCTION + 31) / 32];        ///< Attached controller, each bit corresponds to one controller
    NvmeNamespaceStatus_t   status;                     ///< namespace status
} NvmeIfMgrNamespace_t;
/*
/// @brief NVMe I/F protocol and command service manager
typedef struct
{
    //NvmeIfMgrNamespace_t*   ns;        ///< namespace size
    //uint32_t                numberOfNamespaces;         ///< Active number of namespaces

    //Error_t  lastError;                                 ///< last error code
    //uint16_t lastErrorByteOffset:8;                     ///< indicate the byte offset of the last erroneous command parameter
    //uint16_t lastErrorBitOffset:8;                      ///< indicate the bit offset of the last erroneous command parameter
    //uint16_t reserved0;                                 ///< for the mem alignment

    Error_t queuedError;                                ///< pending error code, deferred until receive asynch notification command
    uint32_t asyncEventMask;                            ///< Asynchronous event notification mask

    LinkHeadTail_t errorInfoEntryList;                  ///< error info entry list
    uint32_t       errorInfoEntryCount;                 ///< error info entry count

    //uint64_t tNVMCap;
    //uint64_t uNVMCap;

    //uint16_t controllerId[SUPPORTED_FUNCTION_NUM];            ///< controller id //@@ SR-IOV realted field
    uint32_t cmdAbortBitmapAddr[cCluster2][cNumberOfCores];
    uint32_t flrFlagBitmapAddr;                             ///< The address of flr flag in PP core.
    uint32_t ctrlerReset[MAX_SUPPORT_FUNCTION];             ///< Controller reset flag
    uint32_t adminCmdDiscardCnt[MAX_SUPPORT_FUNCTION];      ///< Admin command counter snap when CC.EN clear.
    uint32_t ctrlerReady[MAX_SUPPORT_FUNCTION] ;  ///< Controller rdy bit

    uint32_t resetType;
    bool resetInProgress;

    TimerTick_t startTick;

	// ssstc
	uint32_t fwImageSize;

    uint32_t ccEnSet          :1;
	uint32_t bootNewFwState   :3;
    uint32_t bootNewFwCmdId   :3;
    uint32_t nvmereserved     :25;


} NvmeIfMgr_t;
*/

/// @brief NVMe command decoding table
typedef struct
{
    uint8_t lbaf[(NUMBER_OF_HW_NS + 1) / 2];
} NsFormatInfo_t;

typedef struct
{
    uint32_t nmic[(NUMBER_OF_HW_NS + 31) / 32]; //Namespace Multi-path I/O and Namespace Sharing Capabilities (NMIC)
} NsNmic_t;

typedef struct
{
    NvmeNsMgrNamespace_t  ns[NVME_NUM_OF_NAMESPACES];
    uint32_t enNsMgr : 1;
    uint32_t rsvd    : 31;
} NsInfo_t;

typedef struct
{
    NvmeNsMgrNamespace_t  ns[NVME_NUM_OF_NAMESPACES];
    uint32_t    allocatedNsCnt;
    uint32_t    attachedNsCnt;
    uint64_t    tNVMCap;
    uint64_t    uNVMCap;
} NsMgrInfo_t;

/// @brief Statistics Information NVMe(04h) 
typedef struct
{
    uint64_t totalAdminCmdCnt;     /// non media access type admin cmd cnt
    uint64_t totalCtrlRstCnt;
    uint64_t ps0SetFeatureCnt;     
    uint64_t normalShnCnt;
    uint32_t ctrlRstCnt[2];
    uint32_t totalSubSysRstCnt;
    uint32_t subSysRstCnt[2];
    uint32_t abruptShnCnt;
    uint32_t ctrlNotReady;         /// Controller not ready time (CSTS.RDY = 0)
}Static_Log_NVMe_t;


#if 0
/// @brief Statistics Information PCIe(05h) 
typedef struct
{
    union
    {
        uint32_t all;
        struct
        {
            uint32_t URES                   : 1;
            uint32_t ECRC                   : 1;
            uint32_t MTS                    : 1;
            uint32_t ROS                    : 1;
            uint32_t UCS                    : 1;
            uint32_t CAS                    : 1;
            uint32_t FCPES                  : 1;
            uint32_t PTS                    : 1;
            uint32_t DLPES                  : 1;
            uint32_t Aer_Unc_Err_Sts        : 1;
            uint32_t LTSSM_Timeout_Gen1     : 1;
            uint32_t LTSSM_Timeout_Gen2     : 1;
            uint32_t LTSSM_Timeout_Gen3     : 1;
            uint32_t LTSSM_Timeout_Gen4     : 1;
            uint32_t LTSSM_Timeout_Phase0   : 1;
            uint32_t LTSSM_Timeout_Phase1   : 1;
            uint32_t LTSSM_Timeout_Phase2   : 1;
            uint32_t LTSSM_Timeout_Phase3   : 1;
            uint32_t Retry_Buf_Mem_Overflow : 1;
            uint32_t AXI_Clk_Unexpected     : 1;
            uint32_t AXI_slave_Read         : 1;
            uint32_t AXI_slave_Write        : 1;
            uint32_t ParityCheckErr0        : 1;
            uint32_t ParityCheckErr1        : 1;
            uint32_t ParityCheckErr2        : 1;
            uint32_t ParityCheckErr3        : 1;
            uint32_t rsvd                   : 6;

        }b;
    }errInfoSts;
    uint64_t         num_Warm_Rst;
    uint64_t         num_Hot_Rst;
    uint64_t         num_Func_Rst;
    uint64_t         num_Warm_Rst_DuringCmd; 
    uint64_t         num_Hot_Rst_DuringCmd; 
    uint64_t         num_Func_Rst_DuringCmd;
    uint32_t         num_Warm_Rst_DuringBoot;
    uint32_t         num_Hot_Rst_DuringBoot;
    uint32_t         num_Func_Rst_DuringBoot;
    uint32_t         num_RTS;     // Number of Replay Timer Timeout Status 
    uint32_t         num_RRS;     // Number of REPLAY_NUM Rollover Status
    uint32_t         num_BDS;     // Number of Bad DLLP Status (BDS)
    uint32_t         num_BTS;     // Number of Bad TLP Status  (BTS)
    uint32_t         num_RES;     // Number of Receiver Error Status (RES)
    uint32_t         num_CTS;     // Number of Completion Timeout Status (CTS)
}Static_Log_PCIe_t;
#endif

/// @brief NVMe I/F protocol and command service manager
//typedef struct
typedef union
{
    uint8_t all[7168];
    struct
    {
        NsMgrInfo_t    NsMgr;
        //Error_t  lastError;                                 ///< last error code
        //uint16_t lastErrorByteOffset:8;                     ///< indicate the byte offset of the last erroneous command parameter
        //uint16_t lastErrorBitOffset:8;                      ///< indicate the bit offset of the last erroneous command parameter
        //uint16_t reserved0;                                 ///< for the mem alignment
        Error_t queuedError;                                ///< pending error code, deferred until receive asynch notification command
        uint32_t asyncEventMask;                            ///< Asynchronous event notification mask
        LinkHeadTail_t errorInfoEntryList;                  ///< error info entry list
        uint32_t       errorInfoEntryCount;                 ///< error info entry count
        uint16_t controllerId[SUPPORTED_FUNCTION_NUM];            ///< controller id //@@ SR-IOV realted field
        uint32_t cmdAbortBitmapAddr[cCluster2][cNumberOfCores];
        uint32_t funcEnBitmapAddr;                              ///< The address of flr flag in PP core.
        uint32_t adminCmdCnt[MAX_SUPPORT_FUNCTION];             ///< Admin command counter snap when CC.EN clear.
        uint32_t funcEnFlag[FUNCEN_FLAG_ARRAY_SIZE];
        uint32_t vfCompleteCnt;
        uint32_t activeCmdCnt[MAX_SUPPORT_FUNCTION];
        uint32_t totalCmdCnt[MAX_SUPPORT_FUNCTION];
        uint32_t portTotalCmdCnt[NUMBER_OF_HW_PCIE_PORT];
        uint32_t portActiveCmdCnt[NUMBER_OF_HW_PCIE_PORT];
        uint32_t ctrlReady[(MAX_SUPPORT_FUNCTION + 31) / 32];
        uint32_t nssrFunId[FUNCEN_FLAG_ARRAY_SIZE];
        uint8_t  portReset;      //when bit is set, the port is in reset
        uint8_t  resetType[(MAX_SUPPORT_FUNCTION + 1) / 2];
        uint8_t  preResetType[(MAX_SUPPORT_FUNCTION + 1) / 2];
        bool     resetInProgress;
        TimerTick_t startTick;
        
        // ssstc
        uint32_t fwImageSize;
        uint32_t ccEnSet          :1;
        uint32_t bootNewFwState   :3;
        uint32_t bootNewFwCmdId   :3;
        uint32_t systemRdy        :1;
        uint32_t commitAction     :2;
        uint32_t isMiFwCommit     :1;
        uint32_t isCommitProc     :1;
        uint32_t nvmereserved     :20;
        uint32_t intCmdId[2];  // ADMIN_MAX_INT_CMD_CNT
        uint32_t syncHostReset[FUNCEN_FLAG_ARRAY_SIZE] ;

        // telemetry
        TeleInfo_t tele;
        // Static_Log_NVMe_t nvmeStaticInfo;

        uint32_t queuedErrorId;
    };
} NvmeIfMgr_t;
COMPILE_ASSERT(sizeof(NvmeIfMgr_t) == (7168), "NvmeIfMgr_t size shall be 7168");

/// @brief NVMe command decoding table
typedef struct
{
    uint32_t        cmdCode:8;                            ///< command opcode
    uint32_t        attr:24;                               ///< attribute
    HcmdHandler_t   fptr;                               ///< command handler function pointer
} NvmeCmdTbl_t;

typedef struct
{
    NvmeCmdTbl_t  sIoCmdTbl[NVME_IO_CMD_TBL_SIZE];       ///< NVMe I/O command handler table
    NvmeFwIoCmdFmtExt_t* sFwIoCmd;                             ///< NVMe host IO command from HW(base on the format mode)
    NsInfo_t nsInfo;
    uint32_t writeCacheEnBitmap[2];                      ///< Write cache enable bitmap.(Per function)
    uint32_t ioCmdInUseBmp[NVME_IO_CMD_TBL_SIZE / 32];  ///<Protocol processor Nvme I/O command in use bitmap
    uint32_t fmtNsBmp;
    uint32_t sstatus : 3;
    uint32_t enNsMgr : 1;
    uint32_t rsvd : 28;
} NvmeIoCmdMgr_t;

typedef struct 
{
    uint32_t pi;
    uint32_t PRINFO;
    uint32_t PRACT;
    uint32_t ILBRT;
    uint32_t MS;
    uint32_t metadatasize;
    uint32_t expectPRP1XferSize;
    uint32_t PRP1XferSize;
    uint32_t nlb;
    uint32_t LBAF;
    uint32_t errorStatus;
} TraceLog_PI_Info_t;

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern NvmeIfMgr_t         gNvmeIfMgr;
extern NfInfo_t            gNfInfo;
static const uint32_t cNvmeScratchBufferSize    = (8 * KBYTE);

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
/**
 * Validates the namespace ID of a command.
 * In case the namespace ID is invalid, the pHostCmd->error field will be updated accordingly.
 *
 * @param[in|out] pHostCmd    command to be validated
 */
void NvmeCmds_ValidateNamespaceId(HostCmd_t* pParsedCmd);

//-----------------------------------------------------------------------------
/**
    @ brief Process one command
                 Fetch the command from FW sram, parse the command and dispatch it to the appropriate command queue,
                 If dispatch failed, the command will add to command dispatch pending queue waiting for the further process.

    @param[in]  None

    @return        None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_ProcessCommands(void);

//-----------------------------------------------------------------------------
/**
    Get command handler function pointer from command code (direct mode)

    @param[in]  pHcmdTbl     host command decoding table
    @param[in]  pHostCmd    host command queue pointer
    @param[in]  cmdCode      host command code
    @param[in]  tableSize      host command table size

    @return host command handler function pointer
**/
void NvmeCmd_GetCommandHandlerDirect(const NvmeCmdTbl_t* pHcmdTbl, HostCmd_t* pParsedCmd, uint32_t cmdCode, uint32_t tableSize);

//-----------------------------------------------------------------------------
/**
    @brief Nvme default command handler

    @param[in]  pHostCmd     pointer to host command

    @return        None

**/
//-----------------------------------------------------------------------------
void NvmeCmd_Default(void* pHostCmd);

//-----------------------------------------------------------------------------
/**
    @brief Get NVMe Command data block pointer for last command

    @param[in]  None

    @return        Command data block pointer for last command
**/
//-----------------------------------------------------------------------------
NvmeAdminCmd_t* NvmeCmd_GetAdminCmdPointer(void);

//-----------------------------------------------------------------------------
/**
    @brief Get NVMe SRAM FW IO Command pointer for last command

    @param[in]  None

    @return     NVMe SRAM FW IO Command pointer for last command
**/
//-----------------------------------------------------------------------------
NvmeFwIoCmdFmtExt_t* NvmeCmd_GetFwIoCmdPointer(void);

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable Write Cache

    @param[in]  fid     function ID
    @param[in]  enable  true:enable; false:disable

    @return     None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_EnableWriteCache(uint32_t fid, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Get Write Cache info(enable or disable)

    @param[in]  None

    @return     true:enable; false:disable
**/
//-----------------------------------------------------------------------------
bool NvmeCmd_GetWriteCacheInfo(uint32_t fid);

//-----------------------------------------------------------------------------
/**
    @brief Get the write cache bitmap address

    @param[in]     None

    @return        Pointer to the write cache bitmap
**/
//-----------------------------------------------------------------------------
uint32_t *NvmeCmd_GetWriteCacheBitmap(void);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the Namespace management feature is enable

    @param[in]     None

    @return        true: the NS MGR feature is enabled
                   false:the NS MGR feature is not enabled
**/
//-----------------------------------------------------------------------------
bool NvmeCmd_IsNsMgrEnable(void);

//-----------------------------------------------------------------------------
/**
    @brief Initialize namespace management feature default value

    @param[in]     enable       true: enable namespace management feature
                                falese: disable SRIOV feature

    @return        None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_InitNsMgr(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable namespace management feature

    @param[in]     enable       true: enable namespace management feature
                                falese: disable SRIOV feature

    @return        None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_EnableNsMgr(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the Namespace is write protected

    @param[in]     None

    @return        true: the NS write protected
                   false:the NS is not write protected
**/
//-----------------------------------------------------------------------------
bool NvmeCmd_IsNsWriteProtected(uint32_t nsid);

//-----------------------------------------------------------------------------
/**
    @brief Check Command Structure

    @param[in]     pCmdInfo : F/W IO CMD SRAM DATA
                   pCmd     : Local Host command

    @return        None
**/
//-----------------------------------------------------------------------------

void NvmeCmd_CmdStructChk(NvmeFwIoCmdFmtExt_t* pCmdInfo, HostCmd_t* pCmd);

//-----------------------------------------------------------------------------
/**
    @brief Check Namespace settings

    @param[in]     pCmdInfo : F/W IO CMD SRAM DATA
                   pCmd     : Local Host command

    @return        None
**/
//-----------------------------------------------------------------------------

void NvmeCmd_ValidateNamespaceId(HostCmd_t* pCmd, NvmeFwIoCmdFmtExt_t* pCmdInfo, NsInfo_t* NsTable);
