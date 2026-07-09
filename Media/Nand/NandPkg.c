// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//
//! @file NandPkg.c
//! @brief Source file for NAND package.o
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "Debug.h"
#include "BuildPkg.h"
#include "NandPkg.h"
#include "HalNfid.h"
#include "HalDsm.h"
#include "HalTimer.h"
#include "HalClock.h"
#include "FclLibDsm.h"
#include "FclLibNfid.h"
#include "MemIo.h"
#include "HalNfid.h"
#include "MemAlloc.h"
#include "Media.h"
#include "MediaTest.h"
#include "RegDsm.h"
#include "FclMgr.h"
#include "SharedVarsSoc.h"
#include "FirmwareConfig.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
#define FC_REST                       0xFF                ///< Rest command
#define FC_SYNC_REST                  0xFC                ///< Synchronous rest command
#define FC_ID_ADDR_ONFI               0x20                ///< ONFI signature id address
#define FC_ID_ADDR_JEDEC              0x40                ///< JEDECT signature id address
#define FC_PAGE_ADDR_ONFI             0x00                ///< ONFI parameter page address
#define FC_PAGE_ADDR_JEDEC            0x40                ///< JEDEC parameter page address
#define FC_ONFI_PARAM_PAGE_SIG        0x49464E4F          ///< ONFI Parameter page signature "ONFI"
#define FC_JEDEC_PARAM_PAGE_SIG       0x4453454A          ///< JEDEC Parameter page signature "JESD"

#define MAX_NAND_FEATURE_CNT          0x6                 ///< Max support nand feature count
#define MAX_NAND_ID_READ_CNT          0x6                 ///< Max suppport nand id read count
#define MAX_NAND_IFCHIP_FEATURE_CNT   0x7                 ///< Max support nand I/F Chip feature count

#define GET_NAND_FEATURE_ADDR(fre, type)   NAND_TGL2_##fre##M_##type##_ADDR
#define GET_NAND_FEATURE_DATA(fre, type)   NAND_TGL2_##fre##M_##type##_PARAM

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NAND Feature Set Information
typedef enum
{
    cNandPkgDriverStrength   = 0,                         ///< Nand feature setting for high speed
    cNandPkgHighSpeedSetting,                             ///< Nand feature setting for driver strength
    cNandPkgHighSpeedEnhSetting,                          ///< High Speed Enhanced setting
    cNandPkgTrainingSetting,                              ///< Nand feature setting for Training Setting
    cNandPkgExtVppSetting,                                ///< Nand feature setting for External VPP setting
    cNandPkgIprSetting,                                   ///< Nand feature setting for IPR setting
    cNandPkgFeatureEnd
}NandPkgFeatureIdx_t;

typedef enum
{
    cIfChipHighSpeedSetting = 0,                         ///< I/F chip setting for driver strength
    cIfChipAddDriverStrength,                            ///< I/F chip setting for driver strength - mod by spec
    cIfChipDriverStrength,                               ///< I/F chip setting for high speed
    cIfChipDQSDelay,                                     ///< I/F chip setting for DQS Delay
    cIfChipHighSpeedEnhSetting,                          ///< I/F chip Enhanced setting
    cIfChipNonTargetODT,                                 ///< I/F chip setting for Non target ODT
    cIfChipIprSetting,                                   ///< Nand feature setting for IPR setting
    cIfChipFeatureEnd
}IfChipFeatureIdx_t;


/// @brief NAND Package Table
typedef struct
{
    NandPkgVendor_t PkgVendorIdx;                         ///< Nand package Vendor Index
    uint8_t nandVendorId;                                 ///< NAND vendor id
    Cstr_t nandVendorName;                                ///< NAND vendor name
} NandPkgTbl_t;

/// @brief NAND Package Feature Type
typedef struct
{
    bool bFeatureEnable;                                  ///< Specify this feature is enable or disable
    uint32_t featureAddr;                                 ///< Specify the feature address to be set
    uint32_t featureData;                                 ///< Specify the feature datas to be set
} NandPkgFeatureType_t;

typedef uint32_t (*NandPkgOpFunc_t)(void* pData);

/// @brief NAND Pkg Operation table
typedef struct
{
    NandPkgOpType_t type;                                   ///< NAND Pkg Operation type
    NandPkgOpFunc_t pPkgOpFunc;                             ///< function pointer to NAND Pkg Operation
} NandPkgOpTbl_t;

/// @brief NAND Pkg Manager
//Nand Pkg manager static global variabe must put in the structure.
typedef struct
{
    NandPkgFeatureType_t nandPkgFeatureInfo[MAX_NAND_FEATURE_CNT];    ///< Nand Package Feature Suppot Information Under Different Nand Frequency
    NandPkgFeatureType_t ifChipFeatureInfo[MAX_NAND_IFCHIP_FEATURE_CNT];
}NandPkgMgr_t;

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
static void NandPkg_InfoOneTimeInit(uint16_t nandIfType, uint16_t nandIfMode, uint16_t nandIfSpeed);
static Cstr_t GetNandPkgVendorName(const uint8_t nandId[], NandPkgVendor_t *pVendorIdx);
static Error_t ReadAllNandTargetId(uint32_t devPerCh, uint32_t numOfCh, NandPkgTopInfo_t *pNandPkgInfo);
static NandPkgIfType_t GetNandIfType(void);
static Error_t InitNandFeatureSetting(uint32_t ifSpeed);
DsmTrackCompletionEntry_t* ReadTrkComplQueue(uint32_t delayTimeUsec);
DsmCqAdminDataEntry_t* ReadAdminComplQueue(uint32_t delayTimeUsec);
static void NandPkg_BackupSMIds(void);
static Error_t ExecutePadCalibration();

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
/// @brief Nand Package Vender Name and Vender Id Information
NandPkgTbl_t gNandPkgList[] =
{
    {cNandPkgVendorTsb,  0x98,   "TSB"       },
    {cNandPkgVendorSkh,  0xAD,   "SKH"       },
    {cNandPkgVendorWd,   0x45,   "WD"        },
    {cNandPkgVendorSam,  0xEC,   "SAM"       },
    {cNandPkgVendorMu,   0x2C,   "MU"        },
    {cNandPkgVendorEnd,  0xFF,   "Not Found "}
};

static const NandPkgOpTbl_t gNandPkgOpTbl[] =
{   ///need sync NandPkgOpType_t///
    {cReset,                          NandPkg_SubmitResetCmd},
    {cReadId,                         NandPkg_SubmitReadIdCmd},
    {cGetFeature,                     NandPkg_SubmitGetFeatureCmd},
    {cSetFeature,                     NandPkg_SubmitSetFeatureCmd},
    {cSpSlcErase,                     NandPkg_SubmitSlcSpErase},
    {cSpTlcErase,                     NandPkg_SubmitTlcSpErase},
    {cMpSlcErase,                     NandPkg_SubmitSlcMpErase},
    {cMpTlcErase,                     NandPkg_SubmitTlcMpErase},
    {cSpHWLLTLCRead,                  NandPkg_SubmitHWLLTlcRead},
    {cSpFWLLTLCRead,                  NandPkg_SubmitFWLLTlcRead},
    {cSpSLCRead,                      NandPkg_SubmitSlcRead},
    {cMpRead,                         NandPkg_SubmitMpRead},
    {cSpSlcWrite,                     NandPkg_SubmitSlcSpWrite},
    {cSpTlcWrite,                     NandPkg_SubmitTlcSpWrite},
    {cMpSlcWrite,                     NandPkg_SubmitSlcMpWrite},
    {cMpTlcWrite,                     NandPkg_SubmitTlcMpWrite},
    {cSpPageRegRead,                  NandPkg_SubmitSpPageRegRead},
    {cSpPageRegWrite,                 NandPkg_SubmitSpPageRegWrite},
#if ((MEDIA_READRETRY==TRUE))
    #if (RR_VTH_TRACK == TRUE)
    {cReadRetrySSR,                   NandPkg_ReadRetrySSR},
    {cReadRetryVthShift,              NandPkg_ReadRetryVthShift},
    #endif
    #if (RR_SOFT_DECODE == TRUE)
    {cHSBRead,                        NandPkg_SubmitTwoBitDecode_TypeTwo},
    {cFSBRead,                        NandPkg_SubmitDeepRetry},
    {cFSBDumpRawData,                 NandPkg_SubmitFSBDumpRawData},
    {cWriteXorAu,                     NandPkg_SubmitWriteXorAu},
    #endif
    {cReadRetryAu,                    NandPkg_ReadRetryAu},
#endif
    {cGetFeaturePerLun,               NandPkg_SubmitGetFeatureLunCmd},
    {cSetFeaturePerLun,               NandPkg_SubmitSetFeatureLunCmd},
    {cZqCalibration,                  NandPkg_SubmitZqCalibrationCmd},
    {cDccTraining,                    NandPkg_DccTraining},
    {cReadDqTraining,                 NandPkg_ReadDqTraining},
    {cWriteDqTrainingWrite,           NandPkg_WriteDqTrainingWrite},
    {cWriteDqTrainingRead,            NandPkg_WriteDqTrainingRead},
    {cIFDccTrainingWrite,             NandPkg_IFDccTrainingWrite},
    {cIFDccTrainingRead,              NandPkg_IFDccTrainingRead},
    {cSetNoBusyTimeFeature,           NandPkg_SubmitSetNoBusyCmd},
    {cSpSlcTouchRead,                 NandPkg_SubmitSlcTouchRead},
    {cBadBlock_Check_Pre,             NandPkg_SubmitBadBlock_Check_Pre},
    {cBadBlock_Check,                 NandPkg_BBCheck},
    {cNandDiagModeEntry,              NandPkg_SubmitDiagRead_Mode_Entry},
    {cDisReadPreDis,                  NandPkg_SubmitDisRead_PreDis},
    {cDisReadDisToggleA,              NandPkg_SubmitDisRead_DisToggleA},
    {cDisReadDisToggleB,              NandPkg_SubmitDisRead_DisToggleB},
    #if(NAND_TEMPERATURE_DETECT == TRUE)
    {cTemperatureRead,                NandPkg_SubmitTemperatureReadCmd},
    #endif
};

static NandPkgMgr_t gNandPkgMgr;         ///< Nand Pkg static variable manager

#if (_NAND_TYPE_ == NAND_3DTLC_2PL)
static BOOL gIfChipEnable;
#endif

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
extern Fcl_t gFcl;

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Handle Nand Pkg Operation.\n

    @param[in] type                   NAND Pkg Operation type
    @param[in] pData                  Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t HandleNandPkgOperation(NandPkgOpType_t type,void *const pData)
{
    return gNandPkgOpTbl[type].pPkgOpFunc(pData);
}

//-----------------------------------------------------------------------------
/**
    NandPkg - Reset the NAND to the default status.\n

    @param[in]  devPerCh        Total device numbers per channel
    @param[in]  numOfCh         Total number of the channel
    @param[in]  command         reset command
                                0xFF: Rest
                                0xFC: Synchronout reset

    @return Error code
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_RstNandTarget(uint32_t devPerCh, uint32_t numOfCh, uint32_t command, NandMode_t mode)
{
    Error_t error = cEcNoError;
    uint32_t sqPendingDwCnt, fclCmdIdx;
    uint8_t channel;
    uint8_t device;
    DsmTrackCompletionEntry_t* pTrkCompletion = NULL;
    FclCmd_t* pRstCmd;

    for (device = 0; device < devPerCh; device++)
    {
        for (channel = CHANNEL_OFFSET; channel < numOfCh; channel++)
        {
            pRstCmd = Fcl_GetFclCmd();

            if (pRstCmd == NULL)
            {
                ASSERT(FALSE);
            }

            pRstCmd->pMediaCtx->u.l2p.fields.channel = channel;
            pRstCmd->pMediaCtx->u.l2p.fields.ce      = device;
            pRstCmd->nandOp                          = cReset;
            pRstCmd->pMediaCtx->dbugMode             = mode;

            sqPendingDwCnt = HandleNandPkgOperation(pRstCmd->nandOp, pRstCmd);
            HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

            if (!sqPendingDwCnt)
            {
                Debug_Log(cLogMediaNandCh, cLogInfo, ("Submit Reset Command Fail! CH:%d CE:%d\n", channel, device));
                error = cEcPkgRstError;
            }
        }

        while (gFclCmdUsedCnt != 0)
        {
            pTrkCompletion = ReadTrkComplQueue(50000);

            if (pTrkCompletion != NULL)
            {
                if (pTrkCompletion->field.TRK_STATUS != cDsmTrackSuccess)
                {
                    // Debug_Log(cLogMediaNandCh, cLogInfo, ("Reset Commnd Track Completion Queue Fail! CH:%d CE:%d, track Status: 0x%X\n", channel, device, pTrkCompletion->field.TRK_STATUS));
                    error |= cEcPkgRstError;
                }
            }
            else
            {
                Debug_Log(cLogMediaNandCh, cLogInfo, ("Reset Commnd Track Completion Queue TimeOut! CH:%d CE:%d\n", channel, device));
                error = cEcPkgRstError;
            }

            fclCmdIdx = pTrkCompletion->field.TRACK_ID - (_CORE_ * MAX_NUM_OF_FCL_CMD);
            pRstCmd   = &gFcl.fclCmd[fclCmdIdx];

            Fcl_ReleaseFclCmd(pRstCmd);
        }
    }

    Debug_Log(cLogMedia, cLogInfo, ("All Nand Package Reset Done, the status is: %s !\n", error ? "FAIL" : "PASS"));

    return error;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - ZQ calibration long.\n

    @param[in]  channel        Target channel
    @param[in]  ce             Target ce
    @param[in]  lun             Target LUN

    @return Error code
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_ZqCalibration(uint8_t channel, uint8_t ce, uint8_t lun)
{
    Error_t error = cEcNoError;
    uint32_t sqPendingDwCnt;
    DsmTrackCompletionEntry_t *pTrkCompletion = NULL;
    FclCmd_t *pRstCmd = Fcl_GetFclCmd();

    if (pRstCmd == NULL)
    {
        ASSERT(0);
    }

    pRstCmd->pMediaCtx->u.l2p.fields.channel = channel;
    pRstCmd->pMediaCtx->u.l2p.fields.ce      = ce;
    pRstCmd->pMediaCtx->u.l2p.fields.lun     = lun;

    sqPendingDwCnt = HandleNandPkgOperation(cZqCalibration, pRstCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    if (!sqPendingDwCnt)
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Submit Command Fail! CH:%d CE:%d LUN:%d\n", channel, ce, lun));
        error = cEcPkgRstError;
    }

    Debug_Log(cLogMediaNandCh, cLogDebug, ("Submit Zq Calibration CH:%d CE:%d LUN:%d\n", channel, ce, lun));

    pTrkCompletion = ReadTrkComplQueue(50000);

    if (pTrkCompletion != NULL)
    {
        if ((pTrkCompletion->field.TRK_STATUS != cDsmTrackSuccess) || (pTrkCompletion->field.TRACK_ID != pRstCmd->attributes.bits.trackId))
        {
            Debug_Log(cLogMediaNandCh, cLogInfo, ("Zq Calibration Completion Queue Fail! CH:%d CE:%d LUN:%d, track Status: 0x%x\n", channel, ce, lun, pTrkCompletion->field.TRK_STATUS));
            error = cEcPkgRstError;
        }
        else
        {
            Debug_Log(cLogMediaNandCh, cLogDebug, ("Set Zq Calibration PASS! CH:%d CE:%d LUN:%d\n", channel, ce, lun));
        }
    }
    else
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Zq Calibration Completion Queue TimeOut! CH:%d CE:%d LUN:%d\n", channel, ce, lun));
        error = cEcPkgRstError;
    }

    Fcl_ReleaseFclCmd(pRstCmd);

    return error;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - This API is using to get feature for the specified channel and specified device.

    @param[in]  channel               The channel number
    @param[in]  device                The device number
    @param[in]  featureAddr           The address of feature to be read
    @param[in|out] pFeature           The feature value pointer

    @return None.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_GetFeaturePerTarget(uint32_t channel, uint32_t device, uint32_t featureAddr, uint32_t *pFeature)
{
    Error_t error = cEcNoError;
    uint32_t readCnt;
    uint32_t sqPendingDwCnt;
    FclCmd_t* pFclCmd = Fcl_GetFclCmd();
    DsmTrackCompletionEntry_t* pCompletion = NULL;
    DsmCqAdminDataEntry_t* pAdminData = NULL;

    if (pFclCmd == NULL)
    {
        ASSERT(FALSE);
    }

    readCnt = 4;
    pFclCmd->attributes.bits.dataRateMode = cDataRateDdr;

    pFclCmd->pMediaCtx->hostCmdIndex = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce = (uint8_t)device;
    pFclCmd->pMediaCtx->auCount = readCnt;
    pFclCmd->genericData[0] = featureAddr;
    pFclCmd->attributes.bits.enSelAbort = 0;

    pFclCmd->nandOp = cGetFeature;
    sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
    if (!sqPendingDwCnt)
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Submit Get Feature Command Fail!\n"));
        error = cEcPkgReadFeatureError;
    }

    pCompletion = ReadTrkComplQueue(50000);
    if (pCompletion != NULL)
    {
        if ((pCompletion->field.TRK_STATUS == cDsmTrackSuccess) && (pCompletion->field.TRACK_ID == pFclCmd->attributes.bits.trackId))
        {
            pAdminData = ReadAdminComplQueue(500);
            *pFeature = pAdminData->field.ADMIN_DATA[0];
        }
        else
        {
            Debug_Log(cLogMediaNandCh, cLogInfo, ("Read Get Feature Commnd Track Completion Queue Fail!, stt 0x%X TID 0x%X, trackId 0x%X\n", pCompletion->field.TRK_STATUS, pCompletion->field.TRACK_ID, pFclCmd->attributes.bits.trackId));
            error = cEcPkgReadFeatureError;
        }
    }
    else
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Read Get Feature Commnd Track Completion TimeOut!\n"));
        error = cEcPkgReadFeatureError;
    }

    Fcl_ReleaseFclCmd(pFclCmd);

    return error;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - This API is using to get feature for the specified channel and specified device.

    @param[in]  channel               The channel number
    @param[in]  device                The device number
    @param[in]  lun                   The lun number
    @param[in]  featureAddr           The address of feature to be read
    @param[in|out] pFeature           The feature value pointer

    @return None.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_GetFeaturePerLun(uint32_t channel, uint32_t device, uint8_t lun, uint32_t featureAddr, uint32_t *pFeature)
{
    Error_t error = cEcNoError;
    uint32_t readCnt = 4;
    uint32_t sqPendingDwCnt;
    FclCmd_t* pFclCmd = Fcl_GetFclCmd();
    DsmTrackCompletionEntry_t* pCompletion = NULL;
    DsmCqAdminDataEntry_t* pAdminData = NULL;

    if (pFclCmd == NULL)
    {
        ASSERT(0);
    }
    pFclCmd->attributes.bits.dataRateMode = cDataRateDdr;//cDataRateSdr;
    pFclCmd->pMediaCtx->hostCmdIndex = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce = (uint8_t)device;
    pFclCmd->pMediaCtx->u.l2p.fields.lun = lun;
    pFclCmd->pMediaCtx->auCount = readCnt;
//    pFclCmd->genericData[0] = (lun & 0x000000FF) | (featureAddr<<8);
    pFclCmd->genericData[0] = featureAddr;

    sqPendingDwCnt = HandleNandPkgOperation(cGetFeaturePerLun, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
    if (!sqPendingDwCnt)
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Submit Get Feature  per Lun Command Fail!\n"));
        error = cEcPkgReadFeatureError;
    }

    pCompletion = ReadTrkComplQueue(50000);
    if (pCompletion != NULL)
    {
        if ((pCompletion->field.TRK_STATUS == cDsmTrackSuccess) && (pCompletion->field.TRACK_ID == pFclCmd->attributes.bits.trackId))
        {
            pAdminData = ReadAdminComplQueue(500);
            *pFeature = pAdminData->field.ADMIN_DATA[0];
        }
        else
        {
            Debug_Log(cLogMediaNandCh, cLogInfo, ("Read Get Feature  per Lun Commnd Track Completion Queue Fail!, stt 0x%x TID 0x%x, trackId 0x%x\n", pCompletion->field.TRK_STATUS, pCompletion->field.TRACK_ID, pFclCmd->attributes.bits.trackId));
            error = cEcPkgReadFeatureError;
        }
    }
    else
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Read Get Feature  per Lun Commnd Track Completion TimeOut!\n"));
        error = cEcPkgReadFeatureError;
    }

    Fcl_ReleaseFclCmd(pFclCmd);

    return error;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - This API is using to set feature for the specified channel and device.

    @param[in]  channel               The channel number
    @param[in]  device                The device number
    @param[in]  featureAddr           The address of feature to be read
    @param[in]  featureVal            The feature value

    @return None.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_SetFeaturePerTarget(uint32_t channel, uint32_t device, uint32_t featureAddr, uint32_t featureVal)
{
    Error_t error = cEcNoError;
    uint32_t readCnt;
    uint32_t sqPendingDwCnt;
    FclCmd_t* pFclCmd = Fcl_GetFclCmd();
    DsmTrackCompletionEntry_t* pCompletion = NULL;

    if (pFclCmd == NULL)
    {
        ASSERT(FALSE);
    }

    readCnt = 4;
    pFclCmd->attributes.bits.dataRateMode = cDataRateDdr;

    pFclCmd->pMediaCtx->hostCmdIndex         = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = (uint8_t)device;
    pFclCmd->pMediaCtx->auCount              = readCnt;
    pFclCmd->genericData[0]                  = featureVal;
    pFclCmd->genericData[1]                  = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.page    = featureAddr;
    pFclCmd->attributes.bits.enSelAbort = 0;

    pFclCmd->nandOp = cSetFeature;
    sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
    if (!sqPendingDwCnt)
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Submit Set Feature Command Fail!\n"));
        error = cEcPkgReadFeatureError;
    }

    pCompletion = ReadTrkComplQueue(50000);
    if (pCompletion != NULL)
    {
        if ((pCompletion->field.TRK_STATUS != cDsmTrackSuccess) || (pCompletion->field.TRACK_ID != pFclCmd->attributes.bits.trackId))
        {
            Debug_Log(cLogMediaNandCh, cLogInfo, ("Read Set Feature Commnd Track Completion Queue Fail!, stt 0x%X\n TID 0x%X, trackId 0x%X", pCompletion->field.TRK_STATUS, pCompletion->field.TRACK_ID, pFclCmd->attributes.bits.trackId));
            error = cEcPkgReadFeatureError;
        }
    }
    else
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Read Set Feature Commnd Track Completion TimeOut!\n"));
        error = cEcPkgReadFeatureError;
    }

    Fcl_ReleaseFclCmd(pFclCmd);

    return error;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - This API is using to set feature for the specified channel and device.

    @param[in]  channel               The channel number
    @param[in]  device                The device number
    @param[in]  featureAddr           The address of feature to be read
    @param[in]  featureVal            The feature value

    @return None.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_SetFeaturePerLun(uint32_t channel, uint32_t device, uint8_t lun, uint32_t featureAddr, uint32_t featureVal)
{
    Error_t error = cEcNoError;
    uint32_t readCnt = 4;
    uint32_t sqPendingDwCnt;
    FclCmd_t* pFclCmd = Fcl_GetFclCmd();
    DsmTrackCompletionEntry_t* pCompletion = NULL;

    if (pFclCmd == NULL)
    {
        ASSERT(0);
    }

    pFclCmd->attributes.bits.dataRateMode    = cDataRateDdr;//cDataRateSdr;
    pFclCmd->pMediaCtx->hostCmdIndex         = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = (uint8_t)device;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = lun;
    pFclCmd->pMediaCtx->auCount              = readCnt;
    pFclCmd->genericData[0]                  = featureVal;
    pFclCmd->pMediaCtx->u.l2p.fields.page    = featureAddr;
    pFclCmd->attributes.bits.enSelAbort           = 0;

    sqPendingDwCnt = HandleNandPkgOperation(cSetFeaturePerLun, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
    if (!sqPendingDwCnt)
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Submit Set Feature Command Fail!\n"));
        error = cEcPkgReadFeatureError;
    }

    pCompletion = ReadTrkComplQueue(50000);
    if (pCompletion != NULL)
    {
        if ((pCompletion->field.TRK_STATUS != cDsmTrackSuccess) || (pCompletion->field.TRACK_ID != pFclCmd->attributes.bits.trackId))
        {
            Debug_Log(cLogMediaNandCh, cLogInfo, ("Read Set Feature Commnd Track Completion Queue Fail!, stt 0x%x\n TID 0x%x, trackId 0x%x", pCompletion->field.TRK_STATUS, pCompletion->field.TRACK_ID, pFclCmd->attributes.bits.trackId));
            error = cEcPkgReadFeatureError;
        }
    }
    else
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Read Set Feature Commnd Track Completion TimeOut!\n"));
        error = cEcPkgReadFeatureError;
    }

    Fcl_ReleaseFclCmd(pFclCmd);

    return error;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - This API is using to set feature with no busy time for the specified channel, device and lun.

    @param[in]  channel               The channel number
    @param[in]  device                The device number
    @param[in]  featureAddr           The address of feature to be read
    @param[in]  featureVal            The feature value

    @return None.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_FeatureSetWoNoBusyTime(uint32_t channel, uint32_t device, uint8_t lun)
{
    Error_t  error   = cEcNoError;
    uint32_t readCnt = 1;
    uint32_t sqPendingDwCnt;
    FclCmd_t* pFclCmd = Fcl_GetFclCmd();
    DsmTrackCompletionEntry_t* pCompletion = NULL;

    if (pFclCmd == NULL)
    {
        ASSERT(0);
    }

    pFclCmd->attributes.bits.dataRateMode    = cDataRateDdr;//cDataRateSdr;
    pFclCmd->pMediaCtx->hostCmdIndex         = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = (uint8_t)device;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = lun;
    pFclCmd->pMediaCtx->auCount              = readCnt;
    pFclCmd->genericData[0]                  = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.page    = NAND_STATUS_CMD2 + lun;
    pFclCmd->attributes.bits.enSelAbort           = 0;

    sqPendingDwCnt = HandleNandPkgOperation(cSetNoBusyTimeFeature, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
    if (!sqPendingDwCnt)
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Submit Set Feature Command Fail!\n"));
        error = cEcPkgReadFeatureError;
    }

    pCompletion = ReadTrkComplQueue(50000);
    if (pCompletion != NULL)
    {
        if ((pCompletion->field.TRK_STATUS != cDsmTrackSuccess) || (pCompletion->field.TRACK_ID != pFclCmd->attributes.bits.trackId))
        {
            Debug_Log(cLogMediaNandCh, cLogInfo, ("Read Set Feature Commnd Track Completion Queue Fail!, stt 0x%x\n TID 0x%x, trackId 0x%x", pCompletion->field.TRK_STATUS, pCompletion->field.TRACK_ID, pFclCmd->attributes.bits.trackId));
            error = cEcPkgReadFeatureError;
        }
    }
    else
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Read Set Feature Commnd Track Completion TimeOut!\n"));
        error = cEcPkgReadFeatureError;
    }

    Fcl_ReleaseFclCmd(pFclCmd);

    return error;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - Nand need to set feature to configure the nand driver strength, toggle\
setting, timing mode etcs when the nand power on.

    @param[in]  featureAddr           The address of feature to be set
    @param[in]  pFeatureData          The pointer of feature data
    @param[in]  bReadBack             Whether the feature data is read back to compare

    @return Error Code.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_SetFeatureForAllChannel(uint32_t featureAddr, void const *pFeatureData, bool bReadBack)
{
    Error_t error = cEcNoError;
    uint32_t errInfo = 0;
    uint32_t setFeatureData = *(uint32_t *)pFeatureData;
    uint32_t getFeatureData;
    uint32_t channel;
    uint32_t device;
    uint8_t  retryCnt = 0;

    for (channel = CHANNEL_OFFSET; channel < gFcl.nandPkgTopoInfo.totalChCnt; channel++)
    {
        for (device = 0; device < gFcl.nandPkgTopoInfo.totalCeCnt; device++)
        {
            for (retryCnt = 0; retryCnt < SET_FEATURE_RETRY_CNT; retryCnt++)
            {
                if (NandPkg_SetFeaturePerTarget(channel, device, featureAddr, setFeatureData) == cEcNoError)
                {
                    getFeatureData = 0;
                    NandPkg_GetFeaturePerTarget(channel, device, featureAddr, &getFeatureData);

                    if (bReadBack)
                    {
                        if (setFeatureData != getFeatureData)
                        {
                            error = cEcNfifFeatureMismatch;

                            if (retryCnt == (SET_FEATURE_RETRY_CNT - 1))
                            {
                                errInfo |= BIT(channel);
                                Debug_Log(cLogMediaNandCh, cLogInfo, ("SET_FEATURE FA:%2Xh CH:%d CE:%d -> Expected:%08Xh != Current:%08Xh\n", featureAddr, channel, device, setFeatureData, getFeatureData));
                            }
                        }
                    }
                }
                else
                {
                    D_PRINTF("!!!!!!!!!! SET_FEATURE ERROR FA:%2Xh CH:%d CE:%d DATA:%x\n", featureAddr, channel, device, setFeatureData);
                }

                if (error == cEcNoError) break; // Successfully

                error = cEcNoError;             // Reset error Info
            }
        }
    }

    if (errInfo)
    {
        D_PRINTF("!!!!!!!!!!!!!!!!!! errInfo.error|%x.%x\n", errInfo, error);
        error = cEcNfifFeatureMismatch;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - Nand need to set feature by LUN to configure the nand driver strength, toggle\
setting, timing mode etcs when the nand power on.

    @param[in]  featureAddr           The address of feature to be set
    @param[in]  pFeatureData          The pointer of feature data
    @param[in]  bReadBack             Whether the feature data is read back to compare

    @return Error Code.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_SetFeatureByLunForAllChannel(uint32_t featureAddr, void const *pFeatureData, bool bReadBack)
{
    Error_t error = cEcNoError;
    uint32_t errInfo = 0;
    uint32_t setFeatureData = *(uint32_t *)pFeatureData;
    uint32_t getFeatureData;
    uint32_t channel;
    uint32_t device;
    uint8_t  lun;
    uint8_t  retryCnt = 0;

    for (channel = CHANNEL_OFFSET; channel < gFcl.nandPkgTopoInfo.totalChCnt; channel++)
    {
        for (device = 0; device < gFcl.nandPkgTopoInfo.totalCeCnt; device++)
        {
            for (lun = 0; lun < gFcl.nandPkgTopoInfo.totalLunCnt; lun++)
            {
                for (retryCnt = 0; retryCnt < SET_FEATURE_RETRY_CNT; retryCnt++)
                {
                    if (NandPkg_SetFeaturePerLun(channel, device, lun, featureAddr, setFeatureData) == cEcNoError)
                    {
                        getFeatureData = 0;
                        NandPkg_GetFeaturePerLun(channel, device, lun,featureAddr, &getFeatureData);
                        if (bReadBack)
                        {
                            if (setFeatureData != getFeatureData)
                            {
                                error = cEcNfifFeatureMismatch;

                                if (retryCnt == (SET_FEATURE_RETRY_CNT - 1))
                                {
                                    errInfo |= BIT(channel);
                                    Debug_Log(cLogMediaNandCh, cLogInfo, ("SET_FEATURE FA:%2Xh CH:%d CE:%d LUN:%d -> Expected:%08Xh != Current:%08Xh\n", featureAddr, channel, device, lun, setFeatureData, getFeatureData));
                                }
                            }
                        }
                    }

                    if (error == cEcNoError) break; // Successfully

                    error = cEcNoError;             // Reset error Info
                }
            }
        }
    }

    if (errInfo) error = cEcNfifFeatureMismatch;

    return error;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - Nand need to set feature by LUN to configure the with no busy time after set feature(tFEAT).

    @param[in]  featureAddr           The address of feature to be set
    @param[in]  pFeatureData          The pointer of feature data
    @param[in]  bReadBack             Whether the feature data is read back to compare

    @return Error Code.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_SetWoNoBusyTimeByLunForAllChannel(void)
{
    Error_t  error   = cEcNoError;
    uint32_t errInfo = 0, channel, device;
    uint8_t  lun;

    for (channel = CHANNEL_OFFSET; channel < gNfInfo.numCh; channel++)
    {
        for (device = 0; device < gNfInfo.numCe; device++)
        {
            for (lun = 0; lun < gNfInfo.numLun; lun++)
            {
                error |= NandPkg_FeatureSetWoNoBusyTime(channel, device, lun);
            }
        }
    }

    if (error != cEcNoError) D_PRINTF("Set Feature with no busy time Fail\n");
    else                     D_PRINTF("Set Feature with no busy time Pass\n");

    return error;
}

#if 0
//-----------------------------------------------------------------------------
/**
    NandPkg - Nand need to set feature to configure the nand driver strength, toggle\
setting, timing mode etcs when the nand power on.

    @param[in]  featureAddr           The address of feature to be set
    @param[in]  pFeatureData          The pointer of feature data
    @param[in]  bReadBack             Whether the feature data is read back to compare

    @return Error Code.
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t NandPkg_ManualSetFeatureForAllChannel(uint32_t featureAddr, void *pFeatureData, bool bReadBack)
{
    Error_t error = cEcNoError;
    uint32_t channel;
    uint32_t device;

    uint8_t  pDataSet[NFID_NAND_FEATURE_PARAM_BYTES] = {GET_BITS((*(uint32_t *)pFeatureData), 7, 0),  GET_BITS((*(uint32_t *)pFeatureData), 15, 8),
                                                        GET_BITS((*(uint32_t *)pFeatureData), 23, 16), GET_BITS((*(uint32_t *)pFeatureData), 31, 24)};//pFeatureData;
    uint8_t  pDateGet[NFID_NAND_FEATURE_PARAM_BYTES];

    ManualIoAddress_t nandAddr = {0};

    for (channel = CHANNEL_OFFSET; channel < gFcl.nandPkgTopoInfo.totalChCnt; channel++)
    {
        for (device = 0; device < gFcl.nandPkgTopoInfo.totalCeCnt; device++)
        {
            nandAddr.channel = channel;
            nandAddr.ce = device;

            FclLib_ManualIoSetFeature(&nandAddr, NFID_MIO_SET_FEATURE, featureAddr, pDataSet);
            MEM_CLR((void*)pDateGet, NFID_NAND_FEATURE_PARAM_BYTES);
            FclLib_ManualIoGetFeature(&nandAddr, NFID_MIO_GET_FEATURE, featureAddr, pDateGet);

            if (bReadBack)
            {
                if (MEM_CMP(pDataSet, pDateGet, sizeof(uint32_t)) != 0)
                {
                    Debug_Log(cLogMedia, cLogError, ("NAND CH[%u] CE[%u] Set feature failure! get value[%02X %02X %02X %02X], Expected value[%02X %02X %02X %02X]\n",
                                                     channel, device, pDateGet[0], pDateGet[1], pDateGet[2], pDateGet[3], pDataSet[0], pDataSet[1], pDataSet[2], pDataSet[3]));
                    error = cEcNfifFeatureMismatch;
                }
            }
        }
    }

    return error;
}
#endif

//-----------------------------------------------------------------------------
/**
    NandPkg - When nand toggle speed is over than 400 Mbps, FW need to set up ZQ Calibration.\n

    @param[in]  void

    @return Error Code
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t NandPkg_ZQCalibrationForAllLun(void)
{
    Error_t error = cEcNoError;
    uint32_t channel = 0;
    uint32_t device;
    uint8_t  lun, totalLunCnt;
    // ManualIoAddress_t nandAddr = {0};

    for (channel = CHANNEL_OFFSET; channel < gFcl.nandPkgTopoInfo.totalChCnt; channel++)
    {
        for (device = 0; device < gFcl.nandPkgTopoInfo.totalCeCnt; device++)
        {
            for (lun = 0; lun < gFcl.nandPkgTopoInfo.totalLunCnt; lun++)
            {
                // nandAddr.channel = channel;
                // nandAddr.ce      = device;
                // nandAddr.lun     = lun;

                // error = FclLib_ManualIoZQCalibration(&nandAddr, NFID_MIO_ZQ_Calibration);
                error |= NandPkg_ZqCalibration(channel, device, lun);
            }
        }
    }

    if (error) Debug_Log(cLogMedia, cLogInfo, ("Set ZQ Calibraion Fail!\n"));
    else       Debug_Log(cLogMedia, cLogInfo, ("Set ZQ Calibration Completion!\n"));

    return error;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - Get default read for A state from ROM. \n

    @param[in]  void

    @return Error Code
**/
//-----------------------------------------------------------------------------
#if (LOADER == DISABLE)
DRAM_CODE Error_t NandPkg_DefaultReadFromROMForAllLun(void)
{
    Error_t error = cEcNoError;
    uint32_t channel = 0;
    uint32_t device;
    uint8_t  lun, totalLunCnt;
    ManualIoAddress_t nandAddr = {0};
    int8_t* pAReadLevelByDie;

    pAReadLevelByDie = (int8_t*)DDR_AllocBuffer("pAReadLevelByDie", 256 * sizeof(int8_t), 8); //ch=16 ce=4 lun=4 16T
    MEM_CLR(pAReadLevelByDie, ALIGN_CEIL(256 * sizeof(int8_t), 8));
    smAReadLevelByDie = (uint32_t)pAReadLevelByDie;

    for (lun = 0; lun < gFcl.nandPkgTopoInfo.totalLunCnt; lun++)
    {
        for (device = 0; device < gFcl.nandPkgTopoInfo.totalCeCnt; device++)
        {
            for (channel = CHANNEL_OFFSET; channel < gFcl.nandPkgTopoInfo.totalChCnt; channel++)
            {
                nandAddr.channel = channel;
                nandAddr.ce      = device;
                nandAddr.lun     = lun;
                //Debug_Log(cLogMedia, cLogInfo, ("CH %2d CE %d LN %d ", channel, device, lun));
                error = FclLib_ManualIoDefaultReadLevel_TLC(&nandAddr,pAReadLevelByDie);
                //error |= NandPkg_ZqCalibration(channel, device, lun);
            }
        }
    }

    if (error) Debug_Log(cLogMedia, cLogInfo, ("Get Default Read Fail!\n"));
    else       Debug_Log(cLogMedia, cLogInfo, ("Get Default Read Completion!\n"));

    return error;
}
#endif

//-----------------------------------------------------------------------------
/**
    NandPkg - When nand is power on, FW shoudle first reset all nand target, then\
get the nand flash topo according to the read id operation, then get the information\
that fw want to get, fininally, should config the nand feature.\n

    @param[in]  None

    @return Error Code
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t NandPkg_SetupNandFlash(uint16_t nandIfType, uint16_t nandIfMode, uint16_t nandIfSpeed)
{
    Error_t error = cEcNoError;
    uint32_t featureCnt;

    // Nand package onetime init.
    NandPkg_InfoOneTimeInit(nandIfType, nandIfMode, nandIfSpeed);

    // Disable I/D Chip
    #if (_NAND_TYPE_ == NAND_3DTLC_2PL)
    gIfChipEnable = FALSE;
    #endif

    // Disvocer nand package and the the nand package information.
    error = NandPkg_DiscoverNandPkg();

    #if (LOADER == DISABLE)
    error |= NandPkg_DefaultReadFromROMForAllLun();
    #endif

    // Set NAND Toggle Speed
    #if (LOADER == DISABLE)
    if (NAND_IF_SPEED_RUN_TIME >= NAND_TGL2_266M)
    {
        // Set ZQ Long Calibration, must execute at lower speed
        error |= NandPkg_ZQCalibrationForAllLun();

        gFcl.nandPkgTopoInfo.nandIfSpeed = NAND_IF_SPEED_RUN_TIME;

        error |= NandPkg_ConfigureNandSpeedValue(gFcl.nandPkgTopoInfo.nandIfSpeed);

        #if ((_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G) || (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G))
        if (NAND_IF_SPEED_RUN_TIME >= NAND_TGL2_400M)
        {
            Debug_Log(cLogMedia, cLogInfo, ("Do NAND training...\n"));
            error |= NandPkg_DataTraining();
        }
        #endif
    }
    else
    #endif
    {
        // Init the nand set feature information
        error |= NandPkg_ConfigureNandIfSpeed(gFcl.nandPkgTopoInfo.nandIfSpeed);

        #if (NAND_SET_FEATURE_WO_BUSYTIME_ENABLE)
            NandPkg_SetWoNoBusyTimeByLunForAllChannel();
        #endif

        if (error == cEcNoError)
            Debug_Log(cLogMedia, cLogInfo, ("SBL Configure NAND Speed Done\n"));
        else
            Debug_Log(cLogMedia, cLogInfo, ("SBL Configure NAND Speed Error!\n"));
    }

    return error;
}

#if 0
//-----------------------------------------------------------------------------
/**
    NandPkg_SetVolumeIdForAllChannel - Configure NAND Volume ID for Micron.

    @param[in]  bReadBack             Whether the feature data is read back to compare

    @return Error Code.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_SetVolumeIdForAllChannel(bool bReadBack)
{
    Error_t error = cEcNoError;
    uint32_t setFeatureData = 0;
    uint32_t getFeatureData;
    uint32_t channelNum;

    for (uint32_t channel = CHANNEL_OFFSET; channel < gFcl.nandPkgTopoInfo.totalChCnt; channel++)
    {
        channelNum = gFcl.nandPkgTopoInfo.chId[channel];
        for (uint32_t device = 0; device < gFcl.nandPkgTopoInfo.totalCeCnt; device++)
        {
            if (cEcNoError == NandPkg_SetFeaturePerTarget(channelNum, device, 0x58, device))
            {
                getFeatureData = 0;
                NandPkg_GetFeaturePerTarget(channelNum, device, 0x58, &getFeatureData);

                if (bReadBack)
                {
                    if (setFeatureData != getFeatureData)
                    {
                        Debug_Log(cLogMediaNandCh, cLogInfo, ("SET_FEATURE FA:0x58 CH:%d CE:%d -> Expected:%08xh != Current:%08xh\n", channelNum, device, setFeatureData, getFeatureData));
                        error = cEcNfifFeatureMismatch;
                    }
                }
            }
        }
    }
    return error;
}
#endif

//-----------------------------------------------------------------------------
/**
    AplNfif - Init NAND Parameter

    @param[in]  void

    @return void.
**/
//-----------------------------------------------------------------------------
void AplNfif_InitParm(void) // Remove it Later
{
    NfInfo_t* pNfInfo;

    pNfInfo = FirmwareConfig_GetNfinfoPtr();

    pNfInfo->pagesPerBlock        = NAND_PAGES_PER_BLOCK;
    pNfInfo->bitsPerCell          = 3;
    pNfInfo->blocksPerLun         = NAND_BLOCKS_PER_LUN;
    pNfInfo->planeAddressBits     = NAND_PLANES_BITS;

    pNfInfo->dataBytesPerPage     = 16384;
    pNfInfo->spareBytesPerPage    = 1952;

    pNfInfo->numProgUnit          = NAND_BITS_PER_CELL;

    #if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
    pNfInfo->numWl                = pNfInfo->pagesPerBlock / pNfInfo->bitsPerCell;
    pNfInfo->wlPerLayer           = NAND_WLS_PER_LAYER;
    #else
    pNfInfo->numWl                = pNfInfo->pagesPerBlock / pNfInfo->bitsPerCell;
    pNfInfo->wlPerLayer           = 4;
    #endif

    pNfInfo->numLayer             = pNfInfo->numWl / pNfInfo->wlPerLayer;

    pNfInfo->bitsWlPerBlock       = LOG2((pNfInfo->pagesPerBlock / pNfInfo->numProgUnit) - 1) + 1;
    pNfInfo->bitsBlocksPerLun     = LOG2(pNfInfo->blocksPerLun  - 1) + 1;
    pNfInfo->lunsPerDevice        = pNfInfo->numLun;

    pNfInfo->sizePage             = pNfInfo->dataBytesPerPage;
    pNfInfo->sizeFullPage         = pNfInfo->dataBytesPerPage + pNfInfo->spareBytesPerPage;
    pNfInfo->sizeFrag             = MAU_SIZE;

    pNfInfo->numFrag              =  pNfInfo->dataBytesPerPage / MAU_SIZE;
    pNfInfo->numPage              =  pNfInfo->pagesPerBlock;
    pNfInfo->numBlockPhysical     =  pNfInfo->blocksPerLun;
    pNfInfo->bitsPlane            = (pNfInfo->planeAddressBits > LOG2(FW_MAX_SUPPORTED_PLANES)) ? LOG2(FW_MAX_SUPPORTED_PLANES) : pNfInfo->planeAddressBits;
    pNfInfo->bitsPerCell          =  pNfInfo->bitsPerCell;

    pNfInfo->numBank              = pNfInfo->numLun * pNfInfo->numCe;
    pNfInfo->numDie               = pNfInfo->numCh * pNfInfo->numCe * pNfInfo->numLun;
    pNfInfo->numPlane             = (1 << pNfInfo->bitsPlane);

    pNfInfo->bitsCh               = LOG2(pNfInfo->numCh   - 1) + 1;
    pNfInfo->bitsCe               = LOG2(pNfInfo->numCe   - 1) + 1;
    pNfInfo->bitsLun              = LOG2(pNfInfo->numLun  - 1) + 1;
    pNfInfo->bitsDie              = LOG2(pNfInfo->numDie  - 1) + 1;
    pNfInfo->bitsPage             = LOG2(pNfInfo->numPage - 1) + 1;
    pNfInfo->bitsFrag             = LOG2(pNfInfo->numFrag - 1) + 1;
    pNfInfo->bitsBank             = pNfInfo->bitsCe + pNfInfo->bitsLun;
    pNfInfo->bitsChCe             = pNfInfo->bitsCh + pNfInfo->bitsCe;

    pNfInfo->maskCh               = (1 << pNfInfo->bitsCh)    - 1;
    pNfInfo->maskCe               = (1 << pNfInfo->bitsCe)    - 1;
    pNfInfo->maskLun              = (1 << pNfInfo->bitsLun)   - 1;
    pNfInfo->maskDie              = (1 << pNfInfo->bitsDie)   - 1;
    pNfInfo->maskPlane            = (1 << pNfInfo->bitsPlane) - 1;
    pNfInfo->maskBank             = (1 << pNfInfo->bitsBank)  - 1;
    pNfInfo->maskFrag             = (1 << pNfInfo->bitsFrag)  - 1;

    //pNfInfo->rawCapacity          = (pNfInfo->numPage * pNfInfo->sizePage / MBYTE) * Pkg_GetUserBlockcount() / KBYTE * pNfInfo->numDie;

    /// 5. Update CRC.
    FirmwareConfig_UpdateCRC();
}

//-----------------------------------------------------------------------------
/**
    NandPkg - Discover nand package and get the nand package informatin.\n

    @param[in]  None

    @return Error code
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_DiscoverNandPkg(void)
{
    Error_t error = cEcNoError;
    NandPkgIfType_t nandIfType;

    // Nand should reset first when the board power on before do any other operations
    #if LOADER == ENABLE
    error = NandPkg_RstNandTarget(MAX_DEVICE_NUM, MAX_FW_CHANNEL_NUM, FC_REST, cNandModPowerOn);
    #endif

    // Scan nand package through scan nand id and get the nand package topo
    error = ReadAllNandTargetId(MAX_DEVICE_NUM, MAX_FW_CHANNEL_NUM, &gFcl.nandPkgTopoInfo);

    // Get the Nand package interface type
    nandIfType = GetNandIfType();

    if (nandIfType != gFcl.nandPkgTopoInfo.nandIfType)
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Read nand interface type mis-match with type defined in %s.h\n", NAND_FULL_NAME));
    }

    NandPkg_BackupSMIds();
    AplNfif_InitParm(); // Refine it When apl nfif done

//    // Read the Nand parameter pages
//    if (nandIfType == cNandPkgIfOnfi)
//    {
//        pParaPageBuf = (uint32_t *)MEM_AllocBuffer(sizeof(NandPkgOnfiParamPage_t), 4);
//    }
//    else if (nandIfType == cNandPkgIfJedec)
//    {
//        pParaPageBuf = (uint32_t *)MEM_AllocBuffer(sizeof(NandPkgJedecParamPage_t), 4);
//    }
//    else
//    {
//        error = cEcError;
//    }
//
//    error |= NandPkg_ReadNandParaPage(nandIfType, pParaPageBuf);
//
//    MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
    return error;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - Nand parameters page contain many useful information, FW can read\
out the nand parameters page through special nand command.\n

    @param[in]  nandIfType                Nand Interface Type.
                                          0: JEDEC
                                          1: ONFI
    @param[in|out] pDataBuffer            The read data buffer.

    @return Error code
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_ReadNandParaPage(NandPkgIfType_t nandIfType, uint32_t const *pDataBuffer)
{
    Error_t error = cEcNoError;
    uint32_t paraAddr;
    uint32_t signature = 0;

    if (nandIfType == cNandPkgIfOnfi)
    {
        paraAddr = FC_PAGE_ADDR_ONFI;
        signature = FC_ONFI_PARAM_PAGE_SIG;
    }
    else if (nandIfType == cNandPkgIfJedec)
    {
        paraAddr = FC_PAGE_ADDR_JEDEC;
        signature = FC_JEDEC_PARAM_PAGE_SIG;
    }

    //Call the read parameter page function API.
    //Read the completion queue phase bit to judge whether this is the new entry.

    if (signature != pDataBuffer[0])
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("%s\n","Not found parameter page!"));
    }

    return error;
}

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
/**
    NandPkg - Onetime initialization for NAND package.\n

    @param[in] None

    @return None
**/
//-----------------------------------------------------------------------------
static void NandPkg_InfoOneTimeInit(uint16_t nandIfType, uint16_t nandIfMode, uint16_t nandIfSpeed)
{
    MEM_CLR((void *)&gFcl.nandPkgTopoInfo, sizeof(gFcl.nandPkgTopoInfo));
    MEM_SET((void *)&gFcl.nandPkgTopoInfo.chId[0], 0xFF, 16);
    gFcl.nandPkgTopoInfo.nandIfType = nandIfType;
    gFcl.nandPkgTopoInfo.nandIfMode = nandIfMode;
    gFcl.nandPkgTopoInfo.nandIfSpeed = nandIfSpeed;
}

/**
    NandPkg - Some feature such as high speed setting, nand driver strength, timing\
mode need to be set when the nand is power on, those features should be init.\n

    @param[in] ifSpeed            Nand interface speed

    @return None
**/
//-----------------------------------------------------------------------------
static Error_t InitNandFeatureSetting(uint32_t ifSpeed)
{
    Error_t error = cEcNoError;

    if (ifSpeed < cNandPkgIfSpeed4)
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Not support the nand frequency less than 100Mhz!\n"));
        error = cEcError;
    }

    switch (ifSpeed)
    {
        case cNandPkgIfSpeed4:
            // Set the nand driver strength setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(100, DRIVER_STRENGTH), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(100, DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureData = GET_NAND_FEATURE_DATA(100, DRIVER_STRENGTH);
            // Set the nand high speed setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(100, HIGH_SPEED_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(100, HIGH_SPEED_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureData = GET_NAND_FEATURE_DATA(100, HIGH_SPEED_SETTING);
            // Set the nand high speed enhanced setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(100, HIGH_SPEED_ENH_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(100, HIGH_SPEED_ENH_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureData = GET_NAND_FEATURE_DATA(100, HIGH_SPEED_ENH_SETTING);
            // Set Trainning settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(100, TRAIN_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(100, TRAIN_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureData = GET_NAND_FEATURE_DATA(100, TRAIN_SETTING);
            // Set External VPP settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(100, EXT_VPP_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(100, EXT_VPP_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureData = GET_NAND_FEATURE_DATA(100, EXT_VPP_SETTING);
            // Set IPR setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(100, IPR_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(100, IPR_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureData = GET_NAND_FEATURE_DATA(100, IPR_SETTING);
            break;

        case cNandPkgIfSpeed5:
            // Set the nand driver strength setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(133, DRIVER_STRENGTH), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(133, DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureData = GET_NAND_FEATURE_DATA(133, DRIVER_STRENGTH);
            // Set the nand high speed setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(133, HIGH_SPEED_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(133, HIGH_SPEED_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureData = GET_NAND_FEATURE_DATA(133, HIGH_SPEED_SETTING);
            // Set the nand high speed enhanced setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(133, HIGH_SPEED_ENH_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(133, HIGH_SPEED_ENH_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureData = GET_NAND_FEATURE_DATA(133, HIGH_SPEED_ENH_SETTING);
            // Set Trainning settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(133, TRAIN_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(133, TRAIN_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureData = GET_NAND_FEATURE_DATA(133, TRAIN_SETTING);
            // Set External VPP settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(133, EXT_VPP_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(133, EXT_VPP_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureData = GET_NAND_FEATURE_DATA(133, EXT_VPP_SETTING);
            // Set IPR setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(133, IPR_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(133, IPR_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureData = GET_NAND_FEATURE_DATA(133, IPR_SETTING);
            break;

        case cNandPkgIfSpeed6:
            // Set the nand driver strength setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(166, DRIVER_STRENGTH), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(166, DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureData = GET_NAND_FEATURE_DATA(166, DRIVER_STRENGTH);
            // Set the nand high speed setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(166, HIGH_SPEED_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(166, HIGH_SPEED_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureData = GET_NAND_FEATURE_DATA(166, HIGH_SPEED_SETTING);
            // Set the nand high speed enhanced setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(166, HIGH_SPEED_ENH_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(166, HIGH_SPEED_ENH_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureData = GET_NAND_FEATURE_DATA(166, HIGH_SPEED_ENH_SETTING);
            // Set Trainning settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(166, TRAIN_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(166, TRAIN_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureData = GET_NAND_FEATURE_DATA(166, TRAIN_SETTING);
            // Set External VPP settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(166, EXT_VPP_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(166, EXT_VPP_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureData = GET_NAND_FEATURE_DATA(166, EXT_VPP_SETTING);
            // Set IPR setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(166, IPR_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(166, IPR_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureData = GET_NAND_FEATURE_DATA(166, IPR_SETTING);
            break;

        case cNandPkgIfSpeed7:
            // Set the nand driver strength setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, DRIVER_STRENGTH), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureData = GET_NAND_FEATURE_DATA(200, DRIVER_STRENGTH);
            // Set the nand high speed setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, HIGH_SPEED_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, HIGH_SPEED_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureData = GET_NAND_FEATURE_DATA(200, HIGH_SPEED_SETTING);
            // Set the nand high speed enhanced setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, HIGH_SPEED_ENH_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, HIGH_SPEED_ENH_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureData = GET_NAND_FEATURE_DATA(200, HIGH_SPEED_ENH_SETTING);
            // Set Trainning settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, TRAIN_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, TRAIN_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureData = GET_NAND_FEATURE_DATA(200, TRAIN_SETTING);
            // Set External VPP settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, EXT_VPP_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, EXT_VPP_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureData = GET_NAND_FEATURE_DATA(200, EXT_VPP_SETTING);
            // Set IPR setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, IPR_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, IPR_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureData = GET_NAND_FEATURE_DATA(200, IPR_SETTING);
            break;

        case cNandPkgIfSpeed8:
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(266, DRIVER_STRENGTH), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(266, DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureData = GET_NAND_FEATURE_DATA(266, DRIVER_STRENGTH);
            // Set the nand high speed setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(266, HIGH_SPEED_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(266, HIGH_SPEED_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureData = GET_NAND_FEATURE_DATA(266, HIGH_SPEED_SETTING);
            // Set the nand high speed enhanced setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(266, HIGH_SPEED_ENH_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(266, HIGH_SPEED_ENH_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureData = GET_NAND_FEATURE_DATA(266, HIGH_SPEED_ENH_SETTING);
            // Set Trainning settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(266, TRAIN_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(266, TRAIN_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureData = GET_NAND_FEATURE_DATA(266, TRAIN_SETTING);
            // Set External VPP settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(266, EXT_VPP_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(266, EXT_VPP_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureData = GET_NAND_FEATURE_DATA(266, EXT_VPP_SETTING);
            // Set IPR setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(266, IPR_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(266, IPR_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureData = GET_NAND_FEATURE_DATA(266, IPR_SETTING);
            break;

        case cNandPkgIfSpeed9:
            // Set the nand driver strength setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(333, DRIVER_STRENGTH), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(333, DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureData = GET_NAND_FEATURE_DATA(333, DRIVER_STRENGTH);
            // Set the nand high speed setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(333, HIGH_SPEED_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(333, HIGH_SPEED_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureData = GET_NAND_FEATURE_DATA(333, HIGH_SPEED_SETTING);
            // Set the nand high speed enhanced setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(333, HIGH_SPEED_ENH_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(333, HIGH_SPEED_ENH_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureData = GET_NAND_FEATURE_DATA(333, HIGH_SPEED_ENH_SETTING);
            // Set Trainning settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(333, TRAIN_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(333, TRAIN_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureData = GET_NAND_FEATURE_DATA(333, TRAIN_SETTING);
            // Set External VPP settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(333, EXT_VPP_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(333, EXT_VPP_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureData = GET_NAND_FEATURE_DATA(333, EXT_VPP_SETTING);
            // Set IPR setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(333, IPR_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(333, IPR_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureData = GET_NAND_FEATURE_DATA(333, IPR_SETTING);
            break;

        case cNandPkgIfSpeed10:
            // Set the nand driver strength setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(400, DRIVER_STRENGTH), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(400, DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureData = GET_NAND_FEATURE_DATA(400, DRIVER_STRENGTH);
            // Set the nand high speed setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(400, HIGH_SPEED_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(400, HIGH_SPEED_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureData = GET_NAND_FEATURE_DATA(400, HIGH_SPEED_SETTING);
            // Set the nand high speed enhanced setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(400, HIGH_SPEED_ENH_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(400, HIGH_SPEED_ENH_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureData = GET_NAND_FEATURE_DATA(400, HIGH_SPEED_ENH_SETTING);
            // Set Trainning settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(400, TRAIN_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(400, TRAIN_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureData = GET_NAND_FEATURE_DATA(400, TRAIN_SETTING);
            // Set External VPP settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(400, EXT_VPP_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(400, EXT_VPP_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureData = GET_NAND_FEATURE_DATA(400, EXT_VPP_SETTING);
            // Set IPR setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(400, IPR_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(400, IPR_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureData = GET_NAND_FEATURE_DATA(400, IPR_SETTING);
            break;

        case cNandPkgIfSpeed11:
            // Set the nand driver strength setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(533, DRIVER_STRENGTH), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(533, DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureData = GET_NAND_FEATURE_DATA(533, DRIVER_STRENGTH);
            // Set the nand high speed setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(533, HIGH_SPEED_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(533, HIGH_SPEED_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureData = GET_NAND_FEATURE_DATA(533, HIGH_SPEED_SETTING);
            // Set the nand high speed enhanced setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(533, HIGH_SPEED_ENH_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(533, HIGH_SPEED_ENH_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureData = GET_NAND_FEATURE_DATA(533, HIGH_SPEED_ENH_SETTING);
            // Set Trainning settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(533, TRAIN_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(533, TRAIN_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureData = GET_NAND_FEATURE_DATA(533, TRAIN_SETTING);
            // Set External VPP settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(533, EXT_VPP_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(533, EXT_VPP_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureData = GET_NAND_FEATURE_DATA(533, EXT_VPP_SETTING);
            // Set IPR setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(533, IPR_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(533, IPR_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureData = GET_NAND_FEATURE_DATA(533, IPR_SETTING);
            break;

        case cNandPkgIfSpeed12:
            // Set the nand driver strength setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(600, DRIVER_STRENGTH), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(600, DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgDriverStrength].featureData = GET_NAND_FEATURE_DATA(600, DRIVER_STRENGTH);
            // Set the nand high speed setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(600, HIGH_SPEED_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(600, HIGH_SPEED_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedSetting].featureData = GET_NAND_FEATURE_DATA(600, HIGH_SPEED_SETTING);
            // Set the nand high speed enhanced setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(600, HIGH_SPEED_ENH_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(600, HIGH_SPEED_ENH_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgHighSpeedEnhSetting].featureData = GET_NAND_FEATURE_DATA(600, HIGH_SPEED_ENH_SETTING);
            // Set Trainning settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(600, TRAIN_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(600, TRAIN_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgTrainingSetting].featureData = GET_NAND_FEATURE_DATA(600, TRAIN_SETTING);
            // Set External VPP settings
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(600, EXT_VPP_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(600, EXT_VPP_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgExtVppSetting].featureData = GET_NAND_FEATURE_DATA(600, EXT_VPP_SETTING);
            // Set IPR setting
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(600, IPR_SETTING), 31);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(600, IPR_SETTING), 7, 0);
            gNandPkgMgr.nandPkgFeatureInfo[cNandPkgIprSetting].featureData = GET_NAND_FEATURE_DATA(600, IPR_SETTING);
            break;
        #if (_NAND_TYPE_ == NAND_3DTLC_2PL)
        case cNandPkgIfSpeed14:
            Debug_Log(cLogCommon, cLogInfo, ("*************cNandPkgIfSpeed14 8TB*************\n"));
            // Set the nand driver strength setting
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, IFC_DRIVER_STRENGTH), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, IFC_DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDriverStrength].featureData = GET_NAND_FEATURE_DATA(200, IFC_DRIVER_STRENGTH);
            // Set the nand high speed setting
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDQSDelay].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, IFC_DQS_DELAY), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDQSDelay].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, IFC_DQS_DELAY), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDQSDelay].featureData = GET_NAND_FEATURE_DATA(200, IFC_DQS_DELAY);
            // Set the nand high speed enhanced setting
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, IFC_HIGH_SPEED_SETTING), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, IFC_HIGH_SPEED_SETTING), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedSetting].featureData = GET_NAND_FEATURE_DATA(200, IFC_HIGH_SPEED_SETTING);
            // Set Trainning settings
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedEnhSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, IFC_HIGH_SPEED_ENH_SETTING), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedEnhSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, IFC_HIGH_SPEED_ENH_SETTING), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedEnhSetting].featureData = GET_NAND_FEATURE_DATA(200, IFC_HIGH_SPEED_ENH_SETTING);
            // Set External VPP settings
            gNandPkgMgr.ifChipFeatureInfo[cIfChipNonTargetODT].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, IFC_NON_TARGET_ODT_SETTING), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipNonTargetODT].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, IFC_NON_TARGET_ODT_SETTING), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipNonTargetODT].featureData = GET_NAND_FEATURE_DATA(200, IFC_NON_TARGET_ODT_SETTING);
            // Set IPR setting
            gNandPkgMgr.ifChipFeatureInfo[cIfChipIprSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, IPR_SETTING), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipIprSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, IPR_SETTING), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipIprSetting].featureData = GET_NAND_FEATURE_DATA(200, IPR_SETTING);
            // Set Modified Driver strength
            gNandPkgMgr.ifChipFeatureInfo[cIfChipAddDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, IFC_ADD_DRIVER_STRENGTH), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipAddDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, IFC_ADD_DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipAddDriverStrength].featureData = GET_NAND_FEATURE_DATA(200, IFC_ADD_DRIVER_STRENGTH);
            break;

        case cNandPkgIfSpeed15:
            // Set the nand driver strength setting
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(600, IFC_DRIVER_STRENGTH), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(600, IFC_DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDriverStrength].featureData = GET_NAND_FEATURE_DATA(600, IFC_DRIVER_STRENGTH);
            // Set the nand high speed setting
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDQSDelay].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(600, IFC_DQS_DELAY), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDQSDelay].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(600, IFC_DQS_DELAY), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDQSDelay].featureData = GET_NAND_FEATURE_DATA(600, IFC_DQS_DELAY);
            // Set the nand high speed enhanced setting
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(600, IFC_HIGH_SPEED_SETTING), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(600, IFC_HIGH_SPEED_SETTING), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedSetting].featureData = GET_NAND_FEATURE_DATA(600, IFC_HIGH_SPEED_SETTING);
            // Set Trainning settings
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedEnhSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(600, IFC_HIGH_SPEED_ENH_SETTING), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedEnhSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(600, IFC_HIGH_SPEED_ENH_SETTING), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedEnhSetting].featureData = GET_NAND_FEATURE_DATA(600, IFC_HIGH_SPEED_ENH_SETTING);
            // Set External VPP settings
            gNandPkgMgr.ifChipFeatureInfo[cIfChipNonTargetODT].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(600, IFC_NON_TARGET_ODT_SETTING), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipNonTargetODT].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(600, IFC_NON_TARGET_ODT_SETTING), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipNonTargetODT].featureData = GET_NAND_FEATURE_DATA(600, IFC_NON_TARGET_ODT_SETTING);
            // Set IPR setting
            gNandPkgMgr.ifChipFeatureInfo[cIfChipIprSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(600, IPR_SETTING), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipIprSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(600, IPR_SETTING), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipIprSetting].featureData = GET_NAND_FEATURE_DATA(600, IPR_SETTING);
            // Set Modified Driver strength
            gNandPkgMgr.ifChipFeatureInfo[cIfChipAddDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(600, IFC_ADD_DRIVER_STRENGTH), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipAddDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(600, IFC_ADD_DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipAddDriverStrength].featureData = GET_NAND_FEATURE_DATA(600, IFC_ADD_DRIVER_STRENGTH);
            break;

        case cNandPkgIfSpeed16:
            Debug_Log(cLogCommon, cLogInfo, ("*************cNandPkgIfSpeed16 16TB*************\n"));
            // Set the nand driver strength setting
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, 16TB_IFC_DRIVER_STRENGTH), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, 16TB_IFC_DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDriverStrength].featureData = GET_NAND_FEATURE_DATA(200, 16TB_IFC_DRIVER_STRENGTH);
            // Set the nand high speed setting
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDQSDelay].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, 16TB_IFC_DQS_DELAY), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDQSDelay].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, 16TB_IFC_DQS_DELAY), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipDQSDelay].featureData = GET_NAND_FEATURE_DATA(200, 16TB_IFC_DQS_DELAY);
            // Set the nand high speed enhanced setting
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, 16TB_IFC_HIGH_SPEED_SETTING), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, 16TB_IFC_HIGH_SPEED_SETTING), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedSetting].featureData = GET_NAND_FEATURE_DATA(200, 16TB_IFC_HIGH_SPEED_SETTING);
            // Set Trainning settings
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedEnhSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, 16TB_IFC_HIGH_SPEED_ENH_SETTING), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedEnhSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, 16TB_IFC_HIGH_SPEED_ENH_SETTING), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipHighSpeedEnhSetting].featureData = GET_NAND_FEATURE_DATA(200, 16TB_IFC_HIGH_SPEED_ENH_SETTING);
            // Set External VPP settings
            gNandPkgMgr.ifChipFeatureInfo[cIfChipNonTargetODT].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, 16TB_IFC_NON_TARGET_ODT_SETTING), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipNonTargetODT].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, 16TB_IFC_NON_TARGET_ODT_SETTING), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipNonTargetODT].featureData = GET_NAND_FEATURE_DATA(200, 16TB_IFC_NON_TARGET_ODT_SETTING);
            // Set IPR setting
            gNandPkgMgr.ifChipFeatureInfo[cIfChipIprSetting].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, IPR_SETTING), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipIprSetting].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, IPR_SETTING), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipIprSetting].featureData = GET_NAND_FEATURE_DATA(200, IPR_SETTING);
            // Set Modified Driver strength
            gNandPkgMgr.ifChipFeatureInfo[cIfChipAddDriverStrength].bFeatureEnable = GET_BIT(GET_NAND_FEATURE_ADDR(200, 16TB_IFC_ADD_DRIVER_STRENGTH), 31);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipAddDriverStrength].featureAddr = GET_BITS(GET_NAND_FEATURE_ADDR(200, 16TB_IFC_ADD_DRIVER_STRENGTH), 7, 0);
            gNandPkgMgr.ifChipFeatureInfo[cIfChipAddDriverStrength].featureData = GET_NAND_FEATURE_DATA(200, 16TB_IFC_ADD_DRIVER_STRENGTH);
            break;

        #endif
        default:
            break;
    }
    return error;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - Get the nand package name according to the nand id.\n

    @param[in]  nandId             NAND ID information
    @param[in|out] pVendorIdx      Nand vendor index

    @return Description string pointer
**/
//-----------------------------------------------------------------------------
static Cstr_t GetNandPkgVendorName(const uint8_t nandId[], NandPkgVendor_t *pVendorIdx)
{
    const NandPkgTbl_t* pTableInfo = gNandPkgList;

    #if (_NAND_TYPE_ == NAND_3DTLC_2PL)
    uint8_t pkgId[3][6] = { {NAND_ID0_4D, NAND_ID1_4D, NAND_ID2_4D, NAND_ID3_4D, NAND_ID4_4D, NAND_ID5_4D},
                            {NAND_ID0_8D, NAND_ID1_8D, NAND_ID2_8D, NAND_ID3_8D, NAND_ID4_8D, NAND_ID5_8D},
                            {NAND_ID0_16D, NAND_ID1_16D, NAND_ID2_16D, NAND_ID3_16D, NAND_ID4_16D, NAND_ID5_16D} };
    #else
    uint8_t pkgId[3][6] = { {NAND_ID0_1D, NAND_ID1_1D, NAND_ID2_1D, NAND_ID3_1D, NAND_ID4_1D, NAND_ID5_1D},
                            {NAND_ID0_2D, NAND_ID1_2D, NAND_ID2_2D, NAND_ID3_2D, NAND_ID4_2D, NAND_ID5_2D},
                            {NAND_ID0_4D, NAND_ID1_4D, NAND_ID2_4D, NAND_ID3_4D, NAND_ID4_4D, NAND_ID5_4D} };
    #endif

    uint8_t idx = 0;

    while (TRUE)
    {
        if ((pTableInfo->nandVendorId == nandId[0]) || (pTableInfo->PkgVendorIdx == cNandPkgVendorEnd))
        {
            *pVendorIdx = pTableInfo->PkgVendorIdx;

            while (MEM_CMP(&pkgId[idx], nandId, 6) != 0)
            {
                if (++idx >= MAX_READID_TYPE_NUM)
                {
                    Debug_Log(cLogMedia, cLogDebug, ("READ ID NUM: 0x%2x 0x%2x 0x%2x 0x%2x 0x%2x 0x%2x\n",
                                nandId[0], nandId[1], nandId[2], nandId[3], nandId[4], nandId[5]));

                    Debug_Log(cLogMedia, cLogDebug, ("pTableInfo->PkgVendorIdx|%d NAME|%s\n", pTableInfo->PkgVendorIdx, pTableInfo->nandVendorName));

                    if (pTableInfo->nandVendorId == nandId[0]) D_PRINTF("Read ID Fail\n");

                    return pTableInfo->nandVendorName;
                }
            }

            #if (_NAND_TYPE_ == NAND_3DTLC_2PL)
            /// ENABLE I/F Chip Feature
            ///TODO:
            if (idx >= 1) gIfChipEnable = ENABLE;
            #endif

            Debug_Log(cLogMedia, cLogDebug, ("READ ID NUM: 0x%2x 0x%2x 0x%2x 0x%2x 0x%2x 0x%2x\n",
                                            nandId[0], nandId[1], nandId[2], nandId[3], nandId[4], nandId[5]));

            return pTableInfo->nandVendorName;
        }
        pTableInfo++;
    }
}

//-----------------------------------------------------------------------------
/**
    NandPkg - Scan the nand topo of the nand target.\n

    @param[in]  devPerCh        Total device numbers per channel
    @param[in]  numOfCh         Total number of the channel
    @param[in|out] pNandPkgInfo Nand package inforamtion pointer

    @return Error Code.
**/
//-----------------------------------------------------------------------------
static Error_t ReadAllNandTargetId(uint32_t devPerCh, uint32_t numOfCh, NandPkgTopInfo_t *pNandPkgInfo)
{
    Error_t error = cEcNoError;
    Cstr_t nandPkgVendorName;
    NandPkgVendor_t nandPkgVendorIdx = cNandPkgVendorEnd;
    uint8_t nandId[6] = {0};
    uint32_t ceNumPerCh[MAX_HW_CHANNEL_NUM] = {0};
    uint32_t findChNum = 0;
    uint32_t firstFindCeNum = 0;
    uint8_t channel;
    uint32_t sqPendingDwCnt;
    uint8_t physicalCeId;
    uint32_t logicCeId;
    DsmTrackCompletionEntry_t* pCompletion = NULL;
    DsmCqAdminDataEntry_t* pAdminData = NULL;
    uint8_t ceRemapVal[MAX_HW_CHANNEL_NUM][cNfidDevIdMax] = {0};

    for (channel = CHANNEL_OFFSET; channel < numOfCh; channel++)
    {
        logicCeId = 0;
        for (physicalCeId = 0; physicalCeId < devPerCh; physicalCeId++)
        {
            FclCmd_t* pReadIdCmd = Fcl_GetFclCmd();

            if (pReadIdCmd == NULL)
            {
                ASSERT(FALSE);
            }

            MEM_CLR(nandId,MAX_NAND_ID_READ_CNT);

            pReadIdCmd->pMediaCtx->u.l2p.fields.channel = channel;
            pReadIdCmd->pMediaCtx->u.l2p.fields.ce = physicalCeId;
            pReadIdCmd->pMediaCtx->auCount = MAX_NAND_ID_READ_CNT;
            pReadIdCmd->genericData[0] = 0x00;                       //Read ID address

            pReadIdCmd->nandOp = cReadId;
            sqPendingDwCnt = HandleNandPkgOperation(pReadIdCmd->nandOp, pReadIdCmd);
            HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
            if (!sqPendingDwCnt)
            {
                Debug_Log(cLogMediaNandCh, cLogInfo, ("Submit Read ID Command Fail!\n"));
                error = cEcPkgReadIdError;
            }

            pCompletion = ReadTrkComplQueue(50000); //Fcl_WaitCompletion();
            if (pCompletion != NULL)
            {
                if ((pCompletion->field.TRK_STATUS == cDsmTrackSuccess) && (pCompletion->field.TRACK_ID == pReadIdCmd->attributes.bits.trackId))
                {
                    pAdminData = ReadAdminComplQueue(50000);
                    MEM_COPY((void *)nandId, (void *)pAdminData->field.ADMIN_DATA, sizeof(nandId));
                }
                else
                {
                    Debug_Log(cLogMediaNandCh, cLogInfo, ("Read Read ID Commnd Track Completion Queue Fail! CH:%d, CE:%d\n", channel, physicalCeId));
                    error = cEcPkgReadIdError;
                }
            }
            else
            {
                Debug_Log(cLogMediaNandCh, cLogInfo, ("Read Read ID Commnd Track Completion TimeOut! CH:%d, CE:%d\n", channel, physicalCeId));
                error = cEcPkgReadIdError;
            }

            nandPkgVendorName = GetNandPkgVendorName(nandId, &nandPkgVendorIdx);

            if (nandPkgVendorIdx != cNandPkgVendorEnd)
            {
                // Debug_Log(cLogMediaNandCh, cLogInfo, ("ID - CH:%2d Logic CE:%d Physical Ce:%d (%2X %2X %2X %2X %2X %2X)  - %s\n",\
                //     channel, logicCeId, physicalCeId, nandId[0], nandId[1], nandId[2], nandId[3], nandId[4], nandId[5], nandPkgVendorName));
                MEM_COPY((void *)pNandPkgInfo->nandId, (void *)nandId, 6);
                ceNumPerCh[channel]++;

                //Update the ce remapping
                ceRemapVal[channel][logicCeId] = (uint8_t)physicalCeId;
                logicCeId++;

                // Update nand verdor ID
                if (!(pNandPkgInfo->PkgVendorIdx))
                {
                    pNandPkgInfo->PkgVendorIdx = nandPkgVendorIdx;
                }
            }

            Fcl_ReleaseFclCmd(pReadIdCmd);
        }

        if ((!firstFindCeNum) && (ceNumPerCh[channel]))
        {
            firstFindCeNum = ceNumPerCh[channel];
        }

        if (ceNumPerCh[channel])
        {
            if (firstFindCeNum != ceNumPerCh[channel])
            {
                error = cEcNfifPkgNotFound;
            }
            findChNum++;
        }
    }

    if ((!findChNum) || (!firstFindCeNum))
    {
        error = cEcNfifPkgNotFound;
    }
    else
    {
        pNandPkgInfo->PkgVendorIdx = cNandPkgVendorTsb;
        // Update found nand package information
        pNandPkgInfo->totalChCnt = (uint16_t)findChNum;
        pNandPkgInfo->chCntBits = (uint16_t)((pNandPkgInfo->totalChCnt == 1) ? 0 : (LOG2(pNandPkgInfo->totalChCnt - 1) + 1));
        pNandPkgInfo->chCntMask  = (uint16_t)(BIT(pNandPkgInfo->chCntBits) - 1);
        pNandPkgInfo->totalCeCnt = (uint16_t)firstFindCeNum;
        pNandPkgInfo->ceCntBits = (uint16_t)((pNandPkgInfo->totalCeCnt == 1) ? 0 : (LOG2(pNandPkgInfo->totalCeCnt-1) + 1));
        pNandPkgInfo->ceCntMask = (uint16_t)(BIT(pNandPkgInfo->ceCntBits) - 1);
        pNandPkgInfo->totalLunCnt = (1 << GET_BITS(pNandPkgInfo->nandId[2], 1, 0));
        pNandPkgInfo->lunCntBits = (uint16_t)((pNandPkgInfo->totalLunCnt == 1) ? 0 : (LOG2(pNandPkgInfo->totalLunCnt - 1) + 1));
        pNandPkgInfo->lunCntMask = (uint16_t)(BIT(pNandPkgInfo->lunCntBits) - 1);

        Debug_Log(cLogMediaNandCh, cLogInfo, ("Read ID Done, Detect Total Channel Number:%d, Device Number:%d Lun Number:%d\n", findChNum, firstFindCeNum, pNandPkgInfo->totalLunCnt));
        // Update the ce remap to the register
        for (channel = CHANNEL_OFFSET; channel < MAX_FW_CHANNEL_NUM; channel++)
        {
            for (NfidCeMappingTbl_t tableIdx = cNfidCeMappingTbl0; tableIdx < cNfidCEMappingTblMax; tableIdx++)
            {
                for (NfidDeviceId_t devId = 0; devId < pNandPkgInfo->totalCeCnt; devId++)
                {
                    // D_PRINTF("ceRemapVal[%d][%d] =%d | %d \n", channel, devId, ceRemapVal[channel][devId], ((~BIT(ceRemapVal[channel][devId])) & U8_ALL_BIT_SET));
                    HalNfid_ConfigureCeRemapping(channel, tableIdx, devId, ((~BIT(ceRemapVal[channel][devId])) & U8_ALL_BIT_SET));
                }
            }

            // device setting
            HalNfid_ConfigureDeviceSetting(channel, pNandPkgInfo->totalCeCnt - 1, 0, pNandPkgInfo->totalLunCnt - 1);
        }
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - Currenly different nand have different nand type, there are have two\
nand type, namely, ONFI and JEDEC, FW can get the nand type through read id opertation.

    @param[in]  None

    @return Nand interface type.
**/
//-----------------------------------------------------------------------------
static NandPkgIfType_t GetNandIfType(void)
{
    Error_t error = cEcNoError;
    NandPkgIfType_t nandIfType = cNandPkgIfEnd;
    uint8_t readNandId[6] = {0};
    uint32_t sqPendingDwCnt;
    FclCmd_t* pReadIdCmd = Fcl_GetFclCmd();
    DsmTrackCompletionEntry_t* pCompletion = NULL;
    DsmCqAdminDataEntry_t* pAdminData = NULL;

    if (pReadIdCmd == NULL)
    {
        ASSERT(FALSE);
    }

    // Only use the channel 0 and ce 0 to get the nand type.
    // Submit the read id command, the address = 0x20(ONFI);
    #if 0
    pReadIdCmd->pMediaCtx->u.l2p.fields.channel = CHANNEL_OFFSET;
    pReadIdCmd->pMediaCtx->u.l2p.fields.ce = 0;
    pReadIdCmd->pMediaCtx->auCount = MAX_NAND_ID_READ_CNT;
    pReadIdCmd->genericData[0] = 0x20;                       //Read ID address

    pReadIdCmd->nandOp = cReadId;
    sqPendingDwCnt = HandleNandPkgOperation(pReadIdCmd->nandOp, pReadIdCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
    if (!sqPendingDwCnt)
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Submit Read ONFI ID Command Fail!\n"));
        error = cEcPkgReadIdError;
    }

    pCompletion = ReadTrkComplQueue(50000);
    if (pCompletion != NULL)
    {
        if ((pCompletion->field.TRK_STATUS == cDsmTrackSuccess) && (pCompletion->field.TRACK_ID == pReadIdCmd->attributes.bits.trackId))
        {
            pAdminData = ReadAdminComplQueue(50000);
            MEM_COPY((void *)readNandId, (void *)pAdminData->field.ADMIN_DATA, sizeof(readNandId));
        }
    }

    if (readNandId[0]=='O' && readNandId[1]=='N' && readNandId[2]=='F' && readNandId[3]=='I')
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("%s\n","Nand Interface Type is : ONFI"));
        Fcl_ReleaseFclCmd(pReadIdCmd);
        return cNandPkgIfOnfi;
    }
    #endif

    // Only use the channel 0 and ce 0 to get the nand type.
    // Submit the read id command, the address = 0x40(JEDEC);
    pReadIdCmd->pMediaCtx->u.l2p.fields.channel = CHANNEL_OFFSET;
    pReadIdCmd->pMediaCtx->u.l2p.fields.ce = 0;
    pReadIdCmd->pMediaCtx->auCount = MAX_NAND_ID_READ_CNT;
    pReadIdCmd->genericData[0] = 0x40;                       //Read ID address

    pReadIdCmd->nandOp = cReadId;
    sqPendingDwCnt = HandleNandPkgOperation(pReadIdCmd->nandOp, pReadIdCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
    if (!sqPendingDwCnt)
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("Submit Read ONFI ID Command Fail!\n"));
        error = cEcPkgReadIdError;
    }

    pCompletion = ReadTrkComplQueue(50000);
    if (pCompletion != NULL)
    {
        if ((pCompletion->field.TRK_STATUS == cDsmTrackSuccess) && (pCompletion->field.TRACK_ID == pReadIdCmd->attributes.bits.trackId))
        {
            pAdminData = ReadAdminComplQueue(50000);
            MEM_COPY((void *)readNandId, (void *)pAdminData->field.ADMIN_DATA, sizeof(readNandId));
        }
    }

    Fcl_ReleaseFclCmd(pReadIdCmd);

    if (readNandId[0]=='J' && readNandId[1]=='E' && readNandId[2]=='D' && readNandId[3]=='E' && readNandId[4]=='C')
    {
        Debug_Log(cLogMediaNandCh, cLogInfo, ("%s\n","Nand Interface Type is : JEDEC"));
        return cNandPkgIfJedec;
    }

    Debug_Log(cLogMediaNandCh, cLogInfo, ("Nand Interface Type Not Found .. %02Xh %02Xh %02Xh %02Xh %02X %02X\n",
         readNandId[0], readNandId[1], readNandId[2], readNandId[3], readNandId[4], readNandId[5]));

    return nandIfType;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - Read the DSM track completion queue untill the status is read back.

    @param[in] delayTimeUsec           The time for read, unit is microsecond

    @return Track competion queue queue entry.
**/
//-----------------------------------------------------------------------------
DsmTrackCompletionEntry_t* ReadTrkComplQueue(uint32_t delayTimeUsec)
{
    DsmTrackCompletionEntry_t *pCompletion;
    TimerTick_t lastTick;

    lastTick = HalTimer_ReadGlobalTimerTick();

    do
    {
        pCompletion = (DsmTrackCompletionEntry_t*)HalDsm_PopCqEntryUsePhaseBit(gFclDsmQueueMgr.cqPacks[0].pTrkCmplQueue, sizeof(DsmTrackCompletionEntry_t) / 4);
        if (pCompletion != NULL)
        {
            HalDsm_UpdateCqRdPtr(gFclDsmQueueMgr.cqPacks[0].pTrkCmplQueue, sizeof(DsmTrackCompletionEntry_t) / 4);

            // FclErrorQueueIntrHandler();
            return pCompletion;
        }

        if (HalTimer_GetElapsedTimeUsec(lastTick) >= delayTimeUsec)
        {
            break;
        }

    } while (TRUE);

    return NULL;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - Read the DSM admin completion queue

    @param[in] delayTimeUsec           The time for read, unit is microsecond

    @return Admin queue entry.
**/
//-----------------------------------------------------------------------------
DsmCqAdminDataEntry_t* ReadAdminComplQueue(uint32_t delayTimeUsec)
{
    DsmCqAdminDataEntry_t *pAdminDataEntry;

    TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();

    do
    {
        pAdminDataEntry = (DsmCqAdminDataEntry_t*)HalDsm_PopCqEntryUsePhaseBit(gFclDsmQueueMgr.cqPacks[0].pAdminDataQueue, sizeof(DsmCqAdminDataEntry_t) / 4);

        if (pAdminDataEntry != NULL)
        {
            HalDsm_UpdateCqRdPtr(gFclDsmQueueMgr.cqPacks[0].pAdminDataQueue, sizeof(DsmCqAdminDataEntry_t) / 4);

            return pAdminDataEntry;
        }

        if (HalTimer_GetElapsedTimeUsec(lastTick) >= delayTimeUsec)
        {
            break;
        }

    } while (TRUE);

    return NULL;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Configure the nand interface speed.

    @param[in|out] ifSpeed         NAND interface speed

    @return None
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_ConfigureNandIfSpeed(uint32_t ifSpeed)
{
    Error_t error = cEcNoError;
    uint32_t featureCnt, featCntMax = 0;
    NandPkgFeatureType_t featureInfo[7]={};

    #if (_NAND_TYPE_ == NAND_3DTLC_2PL)
    if (NAND_IF_CHIP_ENABLE == TRUE)
    {
        featCntMax = MAX_NAND_IFCHIP_FEATURE_CNT;
        Debug_Log(cLogMedia, cLogInfo, ("Config NAND If Speed.\n"));

        //// Set feature operation is issued when Nand toggle speed in power-on.
        if (ifSpeed == NAND_TGL2_200M)
        {
            if (gNandCap == cNandCap_16T) ifSpeed = NAND_TGL2_16TB_IFC_200M;
            else                          ifSpeed = NAND_TGL2_IFC_200M;
        }
        else if(ifSpeed == NAND_TGL2_600M)
            ifSpeed = NAND_TGL2_IFC_600M;
        else
        {
            Debug_Log(cLogMedia, cLogInfo, ("Invalid speed, using 200MHz!\n"));
            ifSpeed = NAND_TGL2_IFC_200M;
        }
        error |= InitNandFeatureSetting(ifSpeed);
        MEM_COPY(&featureInfo[0].bFeatureEnable, &gNandPkgMgr.ifChipFeatureInfo[0].bFeatureEnable, sizeof(NandPkgFeatureType_t) * MAX_NAND_IFCHIP_FEATURE_CNT);
    }
    else
    #endif
    {
        featCntMax = MAX_NAND_FEATURE_CNT;
        error |= InitNandFeatureSetting(ifSpeed);
        MEM_COPY(&featureInfo[0].bFeatureEnable, &gNandPkgMgr.nandPkgFeatureInfo[0].bFeatureEnable, sizeof(NandPkgFeatureType_t) * MAX_NAND_FEATURE_CNT);
    }

    // Set feature to the nand flash
    if (error == cEcNoError)
    {
        for (featureCnt = 0; featureCnt < featCntMax; featureCnt++)
        {
            if (featureInfo[featureCnt].bFeatureEnable)
            {
                if (featureInfo[featureCnt].featureAddr == 0x91)
                {
                    #if (NAND_AIPR_FEATURE == ENABLE)
                    error |= NandPkg_SetFeatureByLunForAllChannel(featureInfo[featureCnt].featureAddr, (void *)&featureInfo[featureCnt].featureData, TRUE);
                    // D_PRINTF("Set FEATURE ADDR.DATA.ERROR|%x.%x.%x\n", featureInfo[featureCnt].featureAddr, featureInfo[featureCnt].featureData, error);
                    #endif
                }
                else if (featureInfo[featureCnt].featureAddr == 0x10)
                {
                    error |= NandPkg_SetFeatureByLunForAllChannel(featureInfo[featureCnt].featureAddr, (void *)&featureInfo[featureCnt].featureData, TRUE);
                    // D_PRINTF("Set FEATURE ADDR.DATA.ERROR|%x.%x.%x\n", featureInfo[featureCnt].featureAddr, featureInfo[featureCnt].featureData, error);
                }
                else
                {
                    error |= NandPkg_SetFeatureForAllChannel(featureInfo[featureCnt].featureAddr, (void *)&featureInfo[featureCnt].featureData, TRUE);
                    // error |= NandPkg_SetFeatureByLunForAllChannel(featureInfo[featureCnt].featureAddr, (void *)&featureInfo[featureCnt].featureData, TRUE);
                    // error |= NandPkg_ManualSetFeatureForAllChannel(gNandPkgMgr.nandPkgFeatureInfo[featureCnt].featureAddr, (void *)&gNandPkgMgr.nandPkgFeatureInfo[featureCnt].featureData, TRUE);
                    // D_PRINTF("Set FEATURE ADDR.DATA.ERROR|%x.%x.%x\n", featureInfo[featureCnt].featureAddr, featureInfo[featureCnt].featureData, error);
                }
            }
        }
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    NandPkg - backup Nand Info to IDS

    @param[in]  None

    @return Nand interface type.
**/
//-----------------------------------------------------------------------------
static void NandPkg_BackupSMIds(void)
{
    smNfInfo = FirmwareConfig_GetNfinfoPtr();

    if(FirmwareConfig_GetFirmwareConfigPtr(true)->bootMode == cInitBootCold || FirmwareConfig_GetFirmwareConfigPtr(true)->bootMode == cInitBootColdFAMode)
    {
        MEM_CLR(smNfInfo, sizeof(NfInfo_t));
        NfInfo_t NandInfo;

        MEM_COPY(NandInfo.id, gFcl.nandPkgTopoInfo.nandId, sizeof(uint8_t) * 6);

        NandInfo.numCh            = gFcl.nandPkgTopoInfo.totalChCnt;
        NandInfo.numCe            = gFcl.nandPkgTopoInfo.totalCeCnt;
        NandInfo.numLun           = gFcl.nandPkgTopoInfo.totalLunCnt;

        NandInfo.numDie           = (gFcl.nandPkgTopoInfo.totalChCnt * gFcl.nandPkgTopoInfo.totalCeCnt * gFcl.nandPkgTopoInfo.totalLunCnt);
        NandInfo.numBank          = (gFcl.nandPkgTopoInfo.totalCeCnt * gFcl.nandPkgTopoInfo.totalLunCnt);

        NandInfo.numPage          = NAND_PAGES_PER_BLOCK;
        NandInfo.numPlane         = NAND_PLANES;
        NandInfo.numBlockLogical  = NAND_BLOCKS_PER_PLANE;
        NandInfo.numBlockPhysical = NAND_BLOCKS_PER_LUN;
        NandInfo.numProgUnit      = NAND_BITS_PER_CELL;
        NandInfo.numFrag          = NAND_AUS_PER_PAGE;

        MEM_COPY(smNfInfo, &NandInfo, sizeof(NfInfo_t));
        /// 5. Update CRC.
        FirmwareConfig_UpdateCRC();
    }

    Debug_Log(cLogMedia, cLogInfo, ("MEDA Backup Nand Information to smIDS\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Configure the nand interface speed.

    @param[in|out] ifSpeed         NAND interface speed
                                   4:200MT/s
                                   5:266MT/s
                                   6:333MT/s
                                   7:400MT/s
                                   8:533MT/s
                                   9:666MT/s
                                   10:800MT/s
                                   11:1066MT/s
                                   12:1200MT/s
                                   13:1600MT/s
                                   others:200MT/s

    @return None
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_ConfigureNandSpeedValue(uint32_t ifSpeed)
{
    NandPhyClockFreq_t freqMhz;
    uint32_t ch;
    Error_t  error = cEcNoError;

    gFcl.nandPkgTopoInfo.nandIfSpeed = (uint16_t)ifSpeed;

    freqMhz = InitNandPhyInfo(ifSpeed);

    HalClock_SetNandPhyClock(freqMhz);

    for (ch = 0; ch < NAND_CHANNELS; ch++)
    {
        if (CLOCK_RATIO == 1)
        {
            HalNfid_SetClockUnitByFreq(ch, freqMhz / 8);
        }
        else
        {
            HalNfid_SetClockUnitByFreq(ch, freqMhz / 4);
        }

        error |= NandPhyInit(ch, NAND_IF_MODE, freqMhz);
    }

    ExecutePadCalibration();

    error |= NandPkg_ConfigureNandIfSpeed(ifSpeed);

    if (error == cEcNoError) Debug_Log(cLogMedia, cLogInfo, ("Configure NAND Speed Done\n"));
    else                     Debug_Log(cLogMedia, cLogInfo, ("Configure NAND Speed Error!\n"));

    return error;
}

static Error_t ExecutePadCalibration()
{
    const uint32_t cPadCaliCh = 1;
    uint32_t       zp         = 0;
    uint32_t       zn         = 0;
    uint32_t       zpnOdt     = 0;
    Error_t        status     = cEcNoError;

    do
    {
        status = HalNfid_NandPhyPadCalibration(cPadCaliCh, cNfidPhyZp, 0, &zp);

        if (status != cEcNoError)
        {
            Debug_Log(cLogMedia, cLogError, ("FclInit_NfidPadCalibration: zp fail 0x%x\n", status));
            break;
        }

        status = HalNfid_NandPhyPadCalibration(cPadCaliCh, cNfidPhyZn, zp, &zn);

        if (status != cEcNoError)
        {
            Debug_Log(cLogMedia, cLogError, ("FclInit_NfidPadCalibration: zn fail 0x%x\n", status));
            break;
        }

        for (uint32_t channel = 0; channel < MAX_HW_CHANNEL_NUM; channel++)
        {
            HalNfid_SetZnrZprPerCh(channel, zn, zp);

            gNfidNandPhyInfo[channel].zn = zn;
            gNfidNandPhyInfo[channel].zp = zp;
        }

        status = HalNfid_ZpnOdtCalibration(cPadCaliCh, &zpnOdt);

        if (status != cEcNoError)
        {
            Debug_Log(cLogMedia, cLogError, ("FclInit_NfidPadCalibration: zpnOdt fail 0x%x\n", status));
            break;
        }

        for (uint32_t channel = 0; channel < MAX_HW_CHANNEL_NUM; channel++)
        {
            HalNfid_SetZpnOdtPerCh(channel, zpnOdt);
            gNfidNandPhyInfo[channel].zpnOdt = zpnOdt;
        }

        Debug_Log(cLogMedia, cLogInfo, ("FclInit_NfidPadCalibration: zp %u, zn %u, zpnOdt %u\n", zp, zn, zpnOdt));
    } while(0);

    return status;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Data Training.

    @return Error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_DataTraining(void)
{
    Error_t error = cEcNoError;
    smMediaReadBuffAddr  = (uint32_t *)DDR_AllocBuffer("mediaReadBuffer" , NAND_PAGE_SIZE, 8);
    smMediaWriteBuffAddr = (uint32_t *)DDR_AllocBuffer("mediaWriteBuffer", NAND_PAGE_SIZE * NAND_SUBPAGES_PER_WL * NAND_PLANES, 8);
    MEM_CLR(smMediaReadBuffAddr , ALIGN_CEIL(NAND_PAGE_SIZE, 8));
    MEM_CLR(smMediaWriteBuffAddr, ALIGN_CEIL(NAND_PAGE_SIZE * NAND_SUBPAGES_PER_WL * NAND_PLANES, 8));

    /// I/F Chip Dcc Training
    #if (_NAND_TYPE_ == NAND_3DTLC_2PL)
    if (NAND_IF_CHIP_ENABLE)
        error |= NandPkg_BuildIfChipDccTraining();
    #endif

    /// CTT Training Flow
    // DCC Training
    error |= NandPkg_BuildDccTraining();

    // // Read DQ Training
    error |= NandPkg_LunReadDqTraining();

    // Write DQ Training
    error |= NandPkg_LunWriteDqTraining();

    if (error == cEcNoError)
        Debug_Log(cLogMedia, cLogInfo, ("NAND Training Done\n"));
    else
        Debug_Log(cLogMedia, cLogInfo, ("NAND Training Error!\n"));

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - I/F Chip Dcc Training.

    @return Error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_BuildIfChipDccTraining(void)
{
    Error_t  error   = cEcNoError;
    uint32_t channel = 0;

    Debug_Log(cLogMedia, cLogInfo, ("Do I/F chip training...\n"));

    MEM_CLR(smMediaReadBuffAddr, NAND_PAGE_SIZE);
    MEM_CLR(smMediaWriteBuffAddr, NAND_PAGE_SIZE);

    for (channel = 0; channel < NAND_CHANNELS; channel++)
    {
        error |= NandPkg_BuildIfChipDccTrainingWrite(channel);
        error |= NandPkg_BuildIfChipDccTrainingRead(channel);
    }

    MEM_CLR(smMediaReadBuffAddr, NAND_PAGE_SIZE);
    MEM_CLR(smMediaWriteBuffAddr, NAND_PAGE_SIZE);

    if (error == cEcNoError)
        Debug_Log(cLogMedia, cLogInfo, ("I/F chip Training Done\n"));
    else
        Debug_Log(cLogMedia, cLogInfo, ("I/F chip Training Error!\n"));

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - I/F Chip Dcc Training for Write.

    @return Error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_BuildIfChipDccTrainingWrite(uint16_t channel)
{
    Error_t  error = cEcNoError;
    uint32_t featureAddr;
    uint32_t setFeatureData, device;
    uint8_t  retryCnt = 0, ceTarget = 0;

    featureAddr    = 0xB4;

    // Set I/F Chip Dcc Training Write Enable
    setFeatureData = 0x4100;
    // error |= NandPkg_SetFeaturePerTarget(channel, 1, featureAddr, setFeatureData);

    // DATA-IN
    for (device = 0; device < NAND_CES; device++)
    {
        if (gNandCap == cNandCap_16T)
            ceTarget = ((device & 1) == 0) ? 0 : 1;

        error |= NandPkg_SetFeaturePerTarget(channel, ceTarget, featureAddr, setFeatureData);

        do
        {
            error |= NandPkg_IFDccDataIn(channel, device);
            if (error != cEcNoError)
            {
                retryCnt++;
                if (retryCnt >= NAND_DCC_TRAIN_RETRY_CNT)
                {
                    Debug_Log(cLogMedia, cLogInfo, ("I/F chip Dcc Training for write is failed\n"));
                    ASSERT(FALSE);
                    break;
                }
            }
        } while (error != cEcNoError);

        error |= NandPkg_SetFeaturePerTarget(channel, ceTarget, featureAddr, 0);
    }

    // Set I/F Chip Dcc Training Write Disable
    // error |= NandPkg_SetFeaturePerTarget(channel, 1, featureAddr, 0);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - I/F Chip Dcc Training for Read.

    @return Error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_BuildIfChipDccTrainingRead(uint16_t channel)
{
    Error_t  error = cEcNoError;
    uint32_t featureAddr;
    uint32_t setFeatureData, device;
    uint8_t  retryCnt = 0, ceTarget = 0;

    featureAddr = 0xB4;

    // Set I/F Chip Dcc Training Read Enable
    setFeatureData = 0x41;
    // error |= NandPkg_SetFeaturePerTarget(channel, 0, featureAddr, setFeatureData);

    // DATA-OUT
    for (device = 0; device < NAND_CES; device++)
    {
        if (gNandCap == cNandCap_16T)
            ceTarget = ((device & 1) == 0) ? 0 : 1;

        error |= NandPkg_SetFeaturePerTarget(channel, ceTarget, featureAddr, setFeatureData);

        do
        {
            error = NandPkg_IFDccTrainingDataOut(channel, device);
            if (error != cEcNoError)
            {
                retryCnt++;
                if (retryCnt >= NAND_DCC_TRAIN_RETRY_CNT)
                {
                    Debug_Log(cLogMedia, cLogInfo, ("I/F chip Dcc Training for read is failed\n"));
                    ASSERT(FALSE);
                    break;
                }
            }
        } while (error != cEcNoError);

        error |= NandPkg_SetFeaturePerTarget(channel, ceTarget, featureAddr, 0);
    }

    // Set Dcc Training Disable
    // error |= NandPkg_SetFeaturePerTarget(channel, 0, featureAddr, 0);

    MEM_CLR(smMediaReadBuffAddr, ALIGN_CEIL((gFcl.flcEcuAuFmtInfo[0].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[0].mediaMetadataSize) * 8, 8));

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - I/F Chip Write Training.

    @return error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_IFDccDataIn(uint32_t channel, uint32_t device)
{
    Error_t error = cEcNoError;
    FclCmd_t* pFclCmd = NULL;
    uint32_t sqPendingDwCnt, ret = cIoStateFail;

    pFclCmd = Fcl_GetFclCmd();

    if (pFclCmd == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("!!!FclCmd allocation Error\n"));
        return ret;
    }

    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;

    ///< NOTE: For page buffer mode, only single plane access is allowed.
    pFclCmd->pMediaCtx->planeCount      = 1;

    pFclCmd->pMediaCtx->ioOpCode             = cIoWrite;
    pFclCmd->pMediaCtx->auCount              = 4;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = device;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.plane   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.block   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.page    = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset  = 0;

    pFclCmd->pMediaCtx->pBuffer              = smMediaWriteBuffAddr;
    pFclCmd->pMediaCtx->status               = cIoStateProcess;
    pFclCmd->pMediaCtx->flowCtrl             = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat           = cMediaAuFmtDccTrain;

    Fcl_FillBufferPendingList((uint32_t)pFclCmd->pMediaCtx->pBuffer, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    sqPendingDwCnt = HandleNandPkgOperation(cIFDccTrainingWrite, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();
    if (pFclCmd != NULL)
    {
        ret = pFclCmd->pMediaCtx->status;
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    else
    {
        Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during Write DQ Training  Data Write pFclCmd == NULL\n"));
    }
    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - I/F Chip DCC Training Toggle out.

    @return error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_IFDccTrainingDataOut(uint32_t channel, uint32_t device)
{
    Error_t error = cEcNoError;
    FclCmd_t* pFclCmd = NULL;
    uint32_t sqPendingDwCnt, ret = cIoStateFail;

    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("!!!FclCmd allocation Error\n"));
        return ret;
    }
    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;

    ///< NOTE: For page buffer mode, only single plane access is allowed.
    pFclCmd->pMediaCtx->planeCount = 1;

    pFclCmd->pMediaCtx->ioOpCode             = cIoRead;
    pFclCmd->pMediaCtx->auCount              = 4;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = device;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.plane   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.block   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.page    = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset  = 0;

    pFclCmd->pMediaCtx->pBuffer    = smMediaReadBuffAddr;
    pFclCmd->pMediaCtx->status     = cIoStateProcess;
    pFclCmd->pMediaCtx->flowCtrl   = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtDccTrain;

    Fcl_FillBufferPendingList((uint32_t)pFclCmd->pMediaCtx->pBuffer, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    //Call Page Register Read Operation
    sqPendingDwCnt = HandleNandPkgOperation(cIFDccTrainingRead, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();
    if (pFclCmd != NULL)
    {
        ret = pFclCmd->pMediaCtx->status;
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    else
    {
        Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during IFDccTrainingDataOut pFclCmd == NULL\n"));
    }
    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Build DCC Training.

    @return error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_BuildDccTraining(void)
{
    Error_t  error = cEcNoError;
    uint32_t channel = 0, device = 0;
    uint32_t featureAddr;
    uint32_t setFeatureData;
    uint8_t  retryCnt = 0;
    Debug_Log(cLogMedia, cLogInfo, ("Dcc Training Start...\n"));
    featureAddr = 0x20;

    for (channel = 0; channel < NAND_CHANNELS; channel++)
    {
        for (device = 0; device < NAND_CES; device++)
        {
            retryCnt = 0;

            // Set Dcc Training Enable
            setFeatureData = 0x1; // Enable Dcc Training
            error |= NandPkg_SetFeaturePerTarget(channel, device, featureAddr, setFeatureData);

            do
            {
                // Issue DCC Traing Command
                error |= NandPkg_DccTrainingDataOut(channel, device);

                if (error != cEcNoError)
                {
                    retryCnt++;

                    if (retryCnt >= NAND_DCC_TRAIN_RETRY_CNT)
                    {
                        Debug_Log(cLogMedia, cLogInfo, ("Dcc Training is failed\n"));
                        ASSERT(FALSE);
                        break;
                    }
                }
            }
            while (error != cEcNoError);

            // Set Dcc Training Disable
            setFeatureData = 0x0;
            error |= NandPkg_SetFeaturePerTarget(channel, device, featureAddr, setFeatureData);

            MEM_CLR(smMediaReadBuffAddr,  (gFcl.flcEcuAuFmtInfo[0].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[0].mediaMetadataSize) * 8);
        }
    }

    if (error == cEcNoError) Debug_Log(cLogMedia, cLogInfo, ("Dcc Training Done.\n"));
    else                     Debug_Log(cLogMedia, cLogInfo, ("!!! Dcc Training is failed...\n"));

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - DCC Training Toggle out.

    @return error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_DccTrainingDataOut(uint32_t channel, uint32_t device)
{
    Error_t error = cEcNoError;
    FclCmd_t* pFclCmd = NULL;
    uint32_t sqPendingDwCnt, ret = cIoStateFail;

    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("!!!FclCmd allocation Error\n"));
        return ret;
    }
    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;

    ///< NOTE: For page buffer mode, only single plane access is allowed.
    pFclCmd->pMediaCtx->planeCount = 1;

    pFclCmd->pMediaCtx->ioOpCode = cIoRead;
    pFclCmd->pMediaCtx->auCount = NAND_AUS_PER_PAGE;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = device;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.plane   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.block   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.page    = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset  = 0;

    pFclCmd->pMediaCtx->pBuffer    = smMediaReadBuffAddr;
    pFclCmd->pMediaCtx->status     = cIoStateProcess;
    pFclCmd->pMediaCtx->flowCtrl   = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtDccTrain;

    Fcl_FillBufferPendingList((uint32_t)pFclCmd->pMediaCtx->pBuffer, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    //Call Page Register Read Operation
    sqPendingDwCnt = HandleNandPkgOperation(cDccTraining, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();
    if (pFclCmd != NULL)
    {
        ret = pFclCmd->pMediaCtx->status;
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    else
    {
        Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during LunDccTraining pFclCmd == NULL\n"));
    }
    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - DCC Training Toggle out.

    @return error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_ReadTraining(uint32_t channel, uint32_t device, uint32_t lun)
{
    Error_t error = cEcNoError;
    FclCmd_t* pFclCmd = NULL;
    uint32_t sqPendingDwCnt, ret = cIoStateFail;

    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("!!!FclCmd allocation Error\n"));
        return ret;
    }
    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;

    pFclCmd->pMediaCtx->planeCount = 1;

    pFclCmd->pMediaCtx->ioOpCode = cIoRead;
    pFclCmd->pMediaCtx->auCount  = 1;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = device;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.block   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.page    = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset  = 0;

    pFclCmd->pMediaCtx->pBuffer    = smMediaReadBuffAddr;
    pFclCmd->pMediaCtx->status     = cIoStateProcess;
    pFclCmd->pMediaCtx->flowCtrl   = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtReadTrain;

    Fcl_FillBufferPendingList((uint32_t)pFclCmd->pMediaCtx->pBuffer, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    //Call Page Register Read Operation
    sqPendingDwCnt = HandleNandPkgOperation(cReadDqTraining, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();
    if (pFclCmd != NULL)
    {
        ret = pFclCmd->pMediaCtx->status;
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    else
    {
        Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during Read DQ Training pFclCmd == NULL\n"));
    }
    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Write DQ Training Data Write.

    @return error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_WriteTrainingDataIn(uint32_t channel, uint32_t device, uint32_t lun)
{
    Error_t error = cEcNoError;
    FclCmd_t* pFclCmd = NULL;
    uint32_t sqPendingDwCnt, ret = cIoStateFail;

    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("!!!FclCmd allocation Error\n"));
        return ret;
    }
    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;

    ///< NOTE: For page buffer mode, only single plane access is allowed.
    pFclCmd->pMediaCtx->planeCount = 1;

    pFclCmd->pMediaCtx->ioOpCode             = cIoWrite;
    pFclCmd->pMediaCtx->auCount              = 1;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = device;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.block   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.page    = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset  = 0;

    pFclCmd->pMediaCtx->pBuffer    = smMediaWriteBuffAddr;
    pFclCmd->pMediaCtx->status     = cIoStateProcess;
    pFclCmd->pMediaCtx->flowCtrl   = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtWriteTrain;

    Fcl_FillBufferPendingList((uint32_t)pFclCmd->pMediaCtx->pBuffer, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    //Call Page Register Read Operation
    sqPendingDwCnt = HandleNandPkgOperation(cWriteDqTrainingWrite, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();
    if (pFclCmd != NULL)
    {
        ret = pFclCmd->pMediaCtx->status;
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    else
    {
        Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during Write DQ Training  Data Write pFclCmd == NULL\n"));
    }
    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg -  Write DQ Training Data Read.

    @return error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_WriteTrainingDataOut(uint32_t channel, uint32_t device, uint32_t lun)
{
    Error_t error = cEcNoError;
    FclCmd_t* pFclCmd = NULL;
    uint32_t sqPendingDwCnt, ret = cIoStateFail;

    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("!!!FclCmd allocation Error\n"));
        return ret;
    }
    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;

    ///< NOTE: For page buffer mode, only single plane access is allowed.
    pFclCmd->pMediaCtx->planeCount = 1;

    pFclCmd->pMediaCtx->ioOpCode = cIoRead;
    pFclCmd->pMediaCtx->auCount  = 1;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = device;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.block   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.page    = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset  = 0;

    pFclCmd->pMediaCtx->pBuffer    = smMediaReadBuffAddr;
    pFclCmd->pMediaCtx->status     = cIoStateProcess;
    pFclCmd->pMediaCtx->flowCtrl   = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtWriteTrain;

    Fcl_FillBufferPendingList((uint32_t)pFclCmd->pMediaCtx->pBuffer, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    //Call Page Register Read Operation
    sqPendingDwCnt = HandleNandPkgOperation(cWriteDqTrainingRead, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();
    if (pFclCmd != NULL)
    {
        ret = pFclCmd->pMediaCtx->status;
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    else
    {
        Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during WriteTrainingDataOut pFclCmd == NULL\n"));
    }
    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - LUN Read DQ Training.

    @return error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_LunReadDqTraining(void)
{
    Error_t error = cEcNoError;
    uint32_t channel = 0, device = 0, lun = 0;

    Debug_Log(cLogMedia, cLogInfo, ("Read DQ Training Start...\n"));

    smMediaWriteBuffAddr[0] = 0xCA35CA35;
    smMediaWriteBuffAddr[1] = 0x35CA35CA;
    smMediaWriteBuffAddr[2] = 0x3535CA35;
    smMediaWriteBuffAddr[3] = 0xCA353535;

    for (channel = 0; channel < NAND_CHANNELS; channel++)
    {
        for (device = 0; device < NAND_CES; device++)
        {
            for (lun = 0; lun < NAND_LUNS; lun++)
            {
                // Read Training
                error |= NandPkg_ReadTraining(channel, device, lun);

                // Read Training Compare
                if (MEM_CMP(&smMediaWriteBuffAddr[0], smMediaReadBuffAddr, NAND_READ_DQ_TRAIN_SIZE) != 0)
                {
                    D_PRINTF("Read Dq Training Fail: CH|%d.CE|%d.LN|%d\n", channel, device, lun);
                    D_PRINTF("Dump Read Dq Training Buffer\n");
                    Debug_DumpMemU32((uint32_t) smMediaReadBuffAddr, NAND_READ_DQ_TRAIN_SIZE);
                    ASSERT(FALSE);
                }

                MEM_CLR(smMediaReadBuffAddr, NAND_READ_DQ_TRAIN_SIZE);
            }
        }
    }


    if (error == cEcNoError) Debug_Log(cLogMedia, cLogInfo, ("Read DQ Training Done.\n"));
    else                     Debug_Log(cLogMedia, cLogInfo, ("!!! Read DQ Training is failed...\n"));

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - LUN Write DQ Training.

    @return error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_LunWriteDqTraining(void)
{
    Error_t error = cEcNoError;
    uint32_t channel = 0, device = 0, lun = 0;
    uint32_t pattern;

    Debug_Log(cLogMedia, cLogInfo, ("Write DQ Training (Tx) Start...\n"));

    MEM_CLR(smMediaWriteBuffAddr, NAND_WRITE_DQ_TRAIN_SIZE);
    MEM_CLR(smMediaReadBuffAddr,  NAND_WRITE_DQ_TRAIN_SIZE);

    SRAND(HalTimer_ReadGlobalTimerTick());
    pattern = RAND();
    MemFillU32(smMediaWriteBuffAddr, pattern, NAND_WRITE_DQ_TRAIN_SIZE);

    // D_PRINTF("Write Training Data Dump\n");
    // Debug_DumpMemU32((uint32_t) smMediaWriteBuffAddr, NAND_WRITE_DQ_TRAIN_SIZE);

    for (channel = 0; channel < NAND_CHANNELS; channel++)
    {
        for (device = 0; device < NAND_CES; device++)
        {
            for (lun = 0; lun < NAND_LUNS; lun++)
            {
                /// BICS5 WORKAROUND:  Issue read status, after write dq training data-out
                // Write Training Write
                NandPkg_WriteTrainingDataIn(channel, device, lun);

                // Write Training Read
                NandPkg_WriteTrainingDataOut(channel, device, lun);

                // Write Training Compare
                if (MEM_CMP(smMediaReadBuffAddr, smMediaWriteBuffAddr, NAND_WRITE_DQ_TRAIN_SIZE) != 0)
                {
                    D_PRINTF("Write Dq Training Fail: CH|%d.CE|%d.LN|%d\n", channel, device, lun);
                    Debug_DumpMemU32((uint32_t)smMediaReadBuffAddr, NAND_WRITE_DQ_TRAIN_SIZE);
                    ASSERT(FALSE);
                }

                MEM_CLR(smMediaReadBuffAddr,  NAND_WRITE_DQ_TRAIN_SIZE);
            }
        }
    }

    if (error == cEcNoError) Debug_Log(cLogMedia, cLogInfo, ("Write DQ Training (Tx) Done.\n"));
    else                     Debug_Log(cLogMedia, cLogInfo, ("!!! Write DQ Training (Tx) is failed...\n"));

    return error;
}

#if (LOADER == DISABLE) && (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Manual Nand Block Diagnosis.

    @return error
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t NandPkg_ManualDistributionRead(uint32_t channel, uint32_t ce, uint32_t lun, uint32_t plane, uint32_t block, uint32_t wl, uint32_t attribute)
{
    Error_t error = cEcNoError;

    ManualIoAddress_t nandAddr = {0};

    nandAddr.channel = channel;
    nandAddr.ce = ce;
    nandAddr.lun = lun;

    Pkg_DistributionRead(&nandAddr, plane, block, wl, attribute);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Manual Nand Column Diagnosis.

    @return error
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t NandPkg_ManualColumnDiagnosis(uint32_t channel, uint32_t ce, uint32_t lun, uint32_t plane, uint32_t block, uint32_t wl, uint32_t attribute, uint32_t dacVal)
{
    Error_t error = cEcNoError;
    ManualIoAddress_t nandAddr = {0};

    nandAddr.channel = channel;
    nandAddr.ce = ce;
    nandAddr.lun = lun;

    Pkg_Column_Diagnosis(&nandAddr, plane, block, wl, attribute, dacVal);

    return error;
}
#endif
