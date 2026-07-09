/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/


#pragma once

//=============================================================================
//
//! @file
//! @brief Host Protocol module
//!
//=============================================================================
#include "DeviceTypes.h"
#include "NvmeAdminCommands.h"
#include "NvmeAdminDataTransfer.h"
#include "WarmBootStatistics.h"
#include "NvmeFeatures.h"
#include "NvmeAsynchronousEventRequest.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct
{
    uint8_t   *pAdminXferBuff;
    uint32_t   cAdminXferBuffSize;
    uint32_t   cAdminSSDIdx;
    NvmeSsd_t* ssdTbl;
} AdminCmdResMgr_t;

/// @brief Admin command statistics
typedef struct
{
    uint32_t cmdEventCnt;               ///< total commands event/isr count
    uint32_t cmdFetchCnt;               ///< total commands fetch count
    uint32_t cmdDoneCnt;                ///< total commands done count
    volatile uint32_t ipcReqCnt;   ///< total media request job count
    volatile uint32_t ipcDoneCnt;  ///< total media request done count
    //uint32_t ioXferReqCnt;              ///< total IO Xfer request count
    //uint32_t ioXferDoneCnt;             ///< total IO Xfer done count
    uint32_t currAbortCnt;              ///< current command abort cmd
    uint32_t hardResetCnt;              ///< total hard reset count
    uint32_t softResetCnt;              ///< total soft reset count
    volatile uint32_t adminOverlapCnt;  ///< total admin overlapped count
    uint32_t perfReqCnt;                ///< reserved
} HcmdStatistics_t;


typedef struct
{
    uint64_t   xferSize;
    HostAdminCmdCtx_t *Ctx_address;
}AdminLutInform_t;

typedef struct
{
    //uint64_t     xferSize;
    uint64_t     Offset;
    HostAdminCmdCtx_t *Ctx_address;
    uint32_t     EOM_Size;
    uint8_t      Active;
}AdminEOM_Infrom_t;


typedef struct
{
    AdminDataTransferInfo_t  *pAdminXferInfo;
    void                     *pAdminXferLastBuff;
    void                     *pAdminXferPRP2Buff;
} AdminCmdXferMgr_t;
#if CO_SUPPORT_LOGPAGE_SMART
typedef struct
{
    uint64_t          xferSize;
    uint32_t          core_bmap;
    uint64_t          logPageOffset;
    HostAdminCmdCtx_t *Ctx_address;
} AdminSmartInform_t;
#endif

typedef struct
{
    uint64_t          xferSize;
    uint32_t          core_bmap;
    uint64_t          logPageOffset;
    HostAdminCmdCtx_t *Ctx_address;
} AdminSmartAddInform_t;

typedef struct
{
    uint64_t          xferSize;
    uint32_t          getlog_core_bmap;
    uint32_t          timeout_core_bmap;
    uint64_t          timeout_update_timestamp;
    uint64_t          logPageOffset;
    HostAdminCmdCtx_t *Ctx_address;
} AdminLatMonInform_t;

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/
extern AdminCmdResMgr_t   gAdminCmdResMgr;
extern HcmdStatistics_t   gAdminIfMgr;
extern AdminLutInform_t   gNvmeLutInform;
extern AdminCmdXferMgr_t  gAdminCmdXferMgr;
extern HostAdminCmdCtx_t  *gHostAdminCmd;
extern NvmeIfMgr_t        gNvmeIfMgr;
extern HostIfMgr_t        gHostIfMgr;
extern AdminEOM_Infrom_t  gNvmeEOM_Inform;
#if CO_SUPPORT_LOGPAGE_SMART
extern AdminSmartInform_t gSmartInform;
#endif
extern AdminSmartAddInform_t gSmartAddInform;
//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------

typedef union
{
    uint8_t all[WARM_BOOT_STS_SIZE_ADMIN];
    struct{
        HostAdminCmdCtx_t  gHostAdminCmd[ADMIN_MAX_INT_CMD_CNT];
        NvmeIfMgr_t        gNvmeIfMgr;
        HostIfMgr_t        gHostIfMgr;
        NvmeFeatures_t     currentFeatureValue;
        HostInfo_t         gHostInfo;
        HostAdminCmdCtx_t  gMiAdminCmd[cMaxPortType];
        MiAdminTransferInfo_t gMiAdminInfo[2];  // cMaxPortType == 2
        uint8_t               gMiAdminXferType;
        uint32_t              gAdminCmdBufValidTag;
        uint32_t              gAdminCmdBuf[136]; // admin command buffer
    };
} WarmBootBackUpAdmin_t;
COMPILE_ASSERT(sizeof(WarmBootBackUpAdmin_t) == WARM_BOOT_STS_SIZE_ADMIN, "Check the size of structure!");


void Admin_StoreToStatic(WarmBootBackUpAdmin_t* ptr);
void Admin_LoadFromStatic(WarmBootBackUpAdmin_t* ptr);
