/***********************************************************************************
*
* @file ErrorCodes.h
*
* Header file for Error Code.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
*                                                                                  *
*  Public Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define TRACELOG_GROUP_OFFSET                   (8)
#define TRACELOG_GROUP_MASK                     (0xFF)
#define TRACELOG_ID_MASK                        (0xFF)

#define TRACELOG_GROUP_ID(x)                    (((x) & TRACELOG_GROUP_MASK) << TRACELOG_GROUP_OFFSET)
#define TRACELOG_ID(x)                          ((x) & TRACELOG_ID_MASK)

// Each group ID of tracelog has it's own macro style (Please Reference EJ5_TraceLog.xlsx)
/*************<< Slot0 >>******************/
#define COMPOSE_HIL_SLOT0_TRACELOG_ID(id)       (TRACELOG_GROUP_ID(0x00) | TRACELOG_ID(id))
#define COMPOSE_HOST_SLOT0_TRACELOG_ID(id)      (TRACELOG_GROUP_ID(0x20) | TRACELOG_ID(id))
#define COMPOSE_BE_SLOT0_TRACELOG_ID(id)        (TRACELOG_GROUP_ID(0x21) | TRACELOG_ID(id))
#define COMPOSE_DATA_SLOT0_TRACELOG_ID(id)      (TRACELOG_GROUP_ID(0x22) | TRACELOG_ID(id))
#define COMPOSE_BUFFER_SLOT0_TRACELOG_ID(id)    (TRACELOG_GROUP_ID(0x23) | TRACELOG_ID(id))
#define COMPOSE_EXTRA_SLOT0_TRACELOG_ID(id)     (TRACELOG_GROUP_ID(0x24) | TRACELOG_ID(id))
#define COMPOSE_ADMIN_SLOT0_TRACELOG_ID(id)     (TRACELOG_GROUP_ID(0x25) | TRACELOG_ID(id))
#define COMPOSE_LUT_SLOT0_TRACELOG_ID(id)       (TRACELOG_GROUP_ID(0x26) | TRACELOG_ID(id))
#define COMPOSE_SYSTEM_SLOT0_TRACELOG_ID(id)    (TRACELOG_GROUP_ID(0x27) | TRACELOG_ID(id))

/*************<< Slot1 >>******************/
#define COMPOSE_HIL_SLOT1_TRACELOG_ID(id)       (TRACELOG_GROUP_ID(0x10) | TRACELOG_ID(id))
#define COMPOSE_HOST_SLOT1_TRACELOG_ID(id)      (TRACELOG_GROUP_ID(0x30) | TRACELOG_ID(id))
#define COMPOSE_BE_SLOT1_TRACELOG_ID(id)        (TRACELOG_GROUP_ID(0x31) | TRACELOG_ID(id))
#define COMPOSE_DATA_SLOT1_TRACELOG_ID(id)      (TRACELOG_GROUP_ID(0x32) | TRACELOG_ID(id))
#define COMPOSE_BUFFER_SLOT1_TRACELOG_ID(id)    (TRACELOG_GROUP_ID(0x33) | TRACELOG_ID(id))
#define COMPOSE_EXTRA_SLOT1_TRACELOG_ID(id)     (TRACELOG_GROUP_ID(0x34) | TRACELOG_ID(id))
#define COMPOSE_ADMIN_SLOT1_TRACELOG_ID(id)     (TRACELOG_GROUP_ID(0x35) | TRACELOG_ID(id))
#define COMPOSE_LUT_SLOT1_TRACELOG_ID(id)       (TRACELOG_GROUP_ID(0x36) | TRACELOG_ID(id))
#define COMPOSE_SYSTEM_SLOT1_TRACELOG_ID(id)    (TRACELOG_GROUP_ID(0x37) | TRACELOG_ID(id))

/***********************************************************************************
*                                                                                  *
*  Public Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
typedef enum
{
    /*************<< Slot0 >>******************/
    //HIL Slot0
    cTrAdminCmdSub                      = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x01),
    cTrVendorCmd                        = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x02),
    cTrIdentifyInfoMfgData              = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x03),
    cTrAdminCmdCom                      = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x04),
    cTrFeEvent                          = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x05),
    cTrHilFwUpdateBoot                  = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x06),
    cTrHilBoot                          = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x07),
    cTrHilBootProcState                 = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x08),
    cTrResetStart                       = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x09),
    cTrResetProcState                   = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x0A),
    cTrLinkUpStart                      = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x0B),
    cTrLinkUpProcState                  = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x0C),
    cTrControllerEnableStart            = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x0D),
    cTrControllerEnableProcState        = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x0E),
    cTrFwUpdateStart                    = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x0F),
    cTrFWUpdateProcState                = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x10),
    cTrAdminDataTransStart              = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x11),
    cTrAdminDataTransProcState          = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x12),
    cTrMediaError                       = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x13),
    cTrDoorbellError                    = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x14),
    cTrPcieAerUncError                  = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x15),
    cTrPcieAerCorError                  = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x16),
    cTrPcieLinkStateChange              = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x17),
    cTrShutdownStart                    = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x18),
    cTrShutdownProcState                = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x19),
    cTrBeStateManagerStart              = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x1A),
    cTrBeStateManagerProcState          = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x1B),
    cTrIoPathCleanerStart               = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x1C),
    cTrIoPathCleanerComplete            = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x1D),
    cTrSmartCheckStart                  = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x1E),
    cTrSmartCheckComplete               = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x1F),
    cTrNamespaceManagement              = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x20),
    cTrNamespaceAttachment              = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x21),
    cTrSmart                            = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x22),
    cTrFwUpdateAuthentication           = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x23),
    cTrOobPcieVdmRxPacket               = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x24),
    cTrOobPcieVdmTxPacket               = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x25),
    cTrOobSmbusRxPacket                 = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x26),
    cTrOobSmbusTxPacket                 = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x27),
    cTrOobSmbusVpdCmd                   = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x28),
    cTrOobSmbusBasicManageCmd           = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x29),
    cTrOobMiControlPriReqMsg            = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x2A),
    cTrOobMiControlPriResMsg            = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x2B),
    cTrOobMiCmdReqMsg                   = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x2C),
    cTrOobMiCmdResMsg                   = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x2D),
    cTrOobMiAdminCmdReqMsg              = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x2E),
    cTrOobMiAdminCmdResMsg              = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x2F),
    cTrOobMiSvcMsg                      = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x30),
    cTrOobMiMCTPCtrlMsg                 = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x31),
    cTrIpcQueueFull                     = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x32),
    cTrIoPathCleanFlushStart            = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x33),
    cTrIoPathCleanFlushComplete         = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x34),
    cTrIoPathCleanEqqbmResetOnly        = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x35),
    cTrPcieClockConfig                  = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x36),
    cTrPcieWrongClockConfig             = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x37),
    cTrSvcMsg                           = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x38),
    cTrOobSmbusReset                    = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x39),
    cTrOobSmbusReg70                    = COMPOSE_HIL_SLOT0_TRACELOG_ID(0x40),


    //Host Slot0
    cTrHostIpcFiberInfo                 = COMPOSE_HOST_SLOT0_TRACELOG_ID(0x00),
    cTrHostInitStepInfo                 = COMPOSE_HOST_SLOT0_TRACELOG_ID(0x01),
    cTrProtocolInitInfo                 = COMPOSE_HOST_SLOT0_TRACELOG_ID(0x02),
    cTrHostCacheInitInfo                = COMPOSE_HOST_SLOT0_TRACELOG_ID(0x03),
    cTrHostDfwOneBinInfo                = COMPOSE_HOST_SLOT0_TRACELOG_ID(0x04),
    cTrHostMiscEventInfo                = COMPOSE_HOST_SLOT0_TRACELOG_ID(0x05),
    cTrHostWuncBmpInfo                  = COMPOSE_HOST_SLOT0_TRACELOG_ID(0x06),

    //BE Slot0
    cTrRsCorrectionExecuted             = COMPOSE_BE_SLOT0_TRACELOG_ID(0x00),
    cTrVthTrackingExecuted              = COMPOSE_BE_SLOT0_TRACELOG_ID(0x01),
    cTrNpdFeatureExecuted               = COMPOSE_BE_SLOT0_TRACELOG_ID(0x02),
    cTrNpdPatrolReadInfo                = COMPOSE_BE_SLOT0_TRACELOG_ID(0x03),
    cTrNpdScanReadInfo                  = COMPOSE_BE_SLOT0_TRACELOG_ID(0x04),
    cTrNpdTouchReadInfo                 = COMPOSE_BE_SLOT0_TRACELOG_ID(0x05),
    cTrNpdReadBackInfo                  = COMPOSE_BE_SLOT0_TRACELOG_ID(0x06),
    cTrNpdRefreshInfo                   = COMPOSE_BE_SLOT0_TRACELOG_ID(0x07),
    cTrMediaInitInfo                    = COMPOSE_BE_SLOT0_TRACELOG_ID(0x20),

    //Data Slot0
    cTrDataInitInfo                     = COMPOSE_DATA_SLOT0_TRACELOG_ID(0x00),

    //Buffer Slot0
    cTrAllocRu                          = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x00),
    cTrReleaseSRu                       = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x01),
    cTrReleaseBlk                       = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x02),
    cTrAllocGc                          = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x03),
    cTrGc                               = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x04),
    cTrShutdownHead                     = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x05),
    cTrOderFlush                        = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x06),
    cTrGetRaid                          = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x07),
    cTrP2lRebuild                       = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x08),
    cTrFillUpInfo                       = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x09),
    cTrFlushinfo                        = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x0A),
    cTrRaid                             = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x0B),
    cTrPlpStateInfo                     = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x0C),
    cTrPlpArea                          = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x0D),
    cTrPlpP2L                           = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x0E),
    cTrPlpRaid                          = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x0F),
    cTrPlpPlmtLog                       = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x10),
    cTrBfSslog                          = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x11),
    cTrGcBack                           = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x12),
    cTrGcNoValid                        = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x13),
    cTrGcBackAfterErrorHandle           = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x14),
    cTrGcStop                           = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x15),
    cTrGcSrcVacIsZero                   = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x16),
    cTrGcSrcRuInfChk                    = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x17),
    cTrGcIdleProcError                  = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x18),
    cTrGcForceStopFsmCheck              = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x19),
    cTrGcNoSrcRu                        = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x1A),
    cTrGcSrcRuDontSetQos                = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x1B),
    cTrGcShutdownPushToPool             = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x1C),
    cTrGcShutdownWFR                    = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x1D),
    cTrPlpMrkLog                        = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x1E),
    cTrShutdownStage                    = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x1F),
    cTrBfInitInfo                       = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x20),
    cTrShutdownHost                     = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x21),
    cTrNPDDummy                         = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x22),
    cTrFakePlpVacRecover                = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x23),
    cTrFakePlpP2lRecover                = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x24),
    cTrFakePlpInfo                      = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x25),
    cTrFakePlpAreaInfo                  = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x26),
    cTrFakePlpMrk                       = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x27),
    cTrFakePlpSpi                       = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x28),
    cTrBuffShutdownType                 = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x29),
    cTrBuffMrkSlotRead                  = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x2A),
    cTrBuffMrkAddr                      = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x2B),
    cTrBuffPlpInfoSlotRead              = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x2C),
    cTrBuffPlpHistory                   = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x2D),
    cTrBuffPlpHistoryWrongSn            = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x2E),
    cTrBuffPlpGcOpenStream              = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x2F),
    cTrBuffPlpRaidRBHead                = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x30),
    cTrBuffPlpBMPGetP2LD                = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x31),
    cTrBuffPlpBMPGetP2LI                = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x32),
    cTrBuffPlpBMPRaidRelease            = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x33),
    cTrBuffPlpBMPRaidNoRelease          = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x34),
    cTrBuffPlpBMPRURelease              = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x35),
    cTrBuffPlpRaidpaaL                  = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x36),
    cTrBuffPlpRaidpaaLStart             = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x37),
    cTrBuffPlpRaidDoneCnt               = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x38),
    cTrBuffPlpFtlRaidSetSru             = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x39),
    cTrBuffPlpGcCloseP2L                = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x3A),
    cTrBuffPlpP2LD                      = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x3B),
    cTrBuffPlpP2LI                      = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x3C),
    cTrBuffPlpP2LSetVac                 = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x3D),
    cTrBuffPlpP2LIHead                  = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x3E),
    cTrBuffPlpP2LDHead                  = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x3F),
    cTrBuffPlpP2LStatus                 = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x40),
    cTrBuffPlpOrderModify               = COMPOSE_BUFFER_SLOT0_TRACELOG_ID(0x41),

    //Extra Slot0
    cTrThmlThrottlingState              = COMPOSE_EXTRA_SLOT0_TRACELOG_ID(0x00),
    cTrPlpCapTestLog                    = COMPOSE_EXTRA_SLOT0_TRACELOG_ID(0x01),
    cTrExtraInitInfo                    = COMPOSE_EXTRA_SLOT0_TRACELOG_ID(0x02),
    cTrPlpCapTestPatrol                 = COMPOSE_EXTRA_SLOT0_TRACELOG_ID(0x03),
    cTrPlpCapTestEmergency              = COMPOSE_EXTRA_SLOT0_TRACELOG_ID(0x04),
    cTrPlpCapTestResultRunTime          = COMPOSE_EXTRA_SLOT0_TRACELOG_ID(0x05),

    //Admin Slot0
    cTrAdminCmdSubmission               = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x00),
    cTrAdminCmdCompletion               = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x01),
    cTrGetAdminIpc                      = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x02),
    cTrUNVMCap                          = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x03),
    cTrAsynStatus                       = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x04),
    cTrCstsCFS                          = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x05),
    cTrSysInfoReady                     = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x06),
    cTrCcShutdown                       = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x07),
    cTrShutdownCpl                      = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x08),
    cTrNSSR                             = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x09),
    cTrAdminSystemReady                 = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x0A),
    cTrCcEnSet                          = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x0B),
    cTrCcEnCpl                          = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x0C),
    cTrCcClear                          = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x0D),
    cTrResetSync                        = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x0E),
    cTrResetDone                        = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x0F),
    cTrNsManaInfo                       = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x10),
    cTrAdminInitInfo                    = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x11),
    cTrPCIeFalling                      = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x12),
    cTrPCIeRising                       = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x13),
    cTrSysCapacityReady                 = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x14),
    cTrIdenCtrLst                       = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x15),
    cTrSanitzeProcess                   = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x16),
    cTrSanitzeLog                       = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x17),

    cTrPfErrStatus                      = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x20),
    cTrPfErrMask                        = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x21),
    cTrPfcap                            = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x22),
    cTrVfcap                            = COMPOSE_ADMIN_SLOT0_TRACELOG_ID(0x23),

    //Lut Slot0
    cTrSiMap                            = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x00),
    cTrBankInfo                         = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x01),
    cTrSysInfoCommon                    = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x02),
    // cTrSysInfoStatus                    = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x02),
    cTrFwRevision                       = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x03),
    cTrShutdownLutHead                  = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x04),
    cTrFtlRebuild                       = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x05),
    cTrQueueInfo                        = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x06),
    cTrTraceLastLog                     = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x07),
    cTrSslog                            = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x08),
    cTrFormat                           = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x09),
    cTrCreateRoot                       = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x0A),
    cTrCreateSend                       = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x0B),
    cTrLutSslog                         = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x0C),
    cTrGcRelBlkDirectly                 = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x0D),
    cTrAcrHitSameLaa                    = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x0E),
    cTrShutdownLutStage                 = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x0F),
    cTrLutInitInfo                      = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x12),
    cTrSIBootStatus                     = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x13),
    cTrFakePlpMediaReq                  = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x14),
    cTrFakePlpMiniSruErase              = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x15),
    cTrFakePlpMiniSruOpen               = COMPOSE_LUT_SLOT0_TRACELOG_ID(0x16),

    //System Service Slot0
    cTrEccOccurred                      = COMPOSE_SYSTEM_SLOT0_TRACELOG_ID(0x00),
    cTrSecFde                           = COMPOSE_SYSTEM_SLOT0_TRACELOG_ID(0x01),
    cTrSecTcg                           = COMPOSE_SYSTEM_SLOT0_TRACELOG_ID(0x02),
    cTrDram2bitError                    = COMPOSE_SYSTEM_SLOT0_TRACELOG_ID(0x03),
    cTrSocInitBmp                       = COMPOSE_SYSTEM_SLOT0_TRACELOG_ID(0x04),

    /*************<< Slot1 >>******************/
    //HIL Slot1
    cTrLogUncUserDataNamespaceFragErr   = COMPOSE_HIL_SLOT1_TRACELOG_ID(0x00),
    cTrMiCrcError                       = COMPOSE_HIL_SLOT1_TRACELOG_ID(0x01),
    cTrSmbusTxAbort                     = COMPOSE_HIL_SLOT1_TRACELOG_ID(0x02),
    cTrMctpDropMsg                      = COMPOSE_HIL_SLOT1_TRACELOG_ID(0x03),
    cTrMediaUnexpectedError             = COMPOSE_HIL_SLOT1_TRACELOG_ID(0x04),
    cTrSmbusClkLow                      = COMPOSE_HIL_SLOT1_TRACELOG_ID(0x05),
    cTrOobPcieVdmIbError                = COMPOSE_HIL_SLOT1_TRACELOG_ID(0x06),

    //Host Slot1
    cTrHostErrInfo                      = COMPOSE_HOST_SLOT1_TRACELOG_ID(0x00),
    cTrHostDfwStatus                    = COMPOSE_HOST_SLOT1_TRACELOG_ID(0x01),
    cTrHostPIErrInfo                    = COMPOSE_HOST_SLOT1_TRACELOG_ID(0x02),

    //BE Slot1
    cTrEraseError                       = COMPOSE_BE_SLOT1_TRACELOG_ID(0x00),
    cTrProgramError                     = COMPOSE_BE_SLOT1_TRACELOG_ID(0x01),
    cTrReadRsCorrectionExeFail          = COMPOSE_BE_SLOT1_TRACELOG_ID(0x02),
    cTrCriticalUncReadError             = COMPOSE_BE_SLOT1_TRACELOG_ID(0x03),
    cTrFdCmdAbort                       = COMPOSE_BE_SLOT1_TRACELOG_ID(0x04),
    cTrReadUnexpectedError              = COMPOSE_BE_SLOT1_TRACELOG_ID(0x05),
    cTrNPDReadError                     = COMPOSE_BE_SLOT1_TRACELOG_ID(0x06),
    cTrReadInvalidParameter             = COMPOSE_BE_SLOT1_TRACELOG_ID(0x07),
    cTrProgramInvalidParameter          = COMPOSE_BE_SLOT1_TRACELOG_ID(0x08),
    cTrEraseInvalidParameter            = COMPOSE_BE_SLOT1_TRACELOG_ID(0x09),
    cTrOtherInvalidParameter            = COMPOSE_BE_SLOT1_TRACELOG_ID(0x0A),

    //Data Slot1
    cTrDataUncCase                      = COMPOSE_DATA_SLOT1_TRACELOG_ID(0x00),
    cTrDataReqError                     = COMPOSE_DATA_SLOT1_TRACELOG_ID(0x01),
    cTrDataRaidRecoveryFail             = COMPOSE_DATA_SLOT1_TRACELOG_ID(0x02),
    cTrDataRaidRecoveryDone             = COMPOSE_DATA_SLOT1_TRACELOG_ID(0x03),
    cTrDataGcEmergencyCheckDone         = COMPOSE_DATA_SLOT1_TRACELOG_ID(0x04),
    cTrDataUnexpectedErr                = COMPOSE_DATA_SLOT1_TRACELOG_ID(0x05),

    //Buffer Slot1
    cTrRaidError                        = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x00),
    cTrGcPushBlkToLeak                  = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x01),
    cTrGcWffWarning                     = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x02),
    cTrGcPushBackToRefresh              = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x03),
    cTrGcForceCloseStop                 = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x04),
    cTrGcWaitP2lJobFinish               = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x05),
    cTrGcRecShutDownDurningErrorHandle  = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x06),
    cTrGcSruAlreadyDurningErrorHandle   = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x07),
    cTrGcSruPFErrorHandleFinish         = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x08),
    cTrGcP2lSrcFinish                   = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x09),
    cTrGcReadErrorHitOpenBuffer         = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x0A),
    cTrGcReadErrorNsIdAndLaa            = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x0B),
    cTrGcOpebBlockPF                    = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x0C),
    cTrGcPFPushToErrorPool              = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x0D),
    cTrGcShutDownGcPauseWhenPF          = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x0E),
    cTrGcPFPushToWriteFailPool          = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x0F),
    cTrGcPFCheckFsm                     = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x10),
    cTrGcPFCheckStatus                  = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x11),
    cTrGcWearLeveling                   = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x12),
    cTrGcShutdownPostPone               = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x13),
    cTrGcShutdownPFHandle               = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x14),
    cTrGcShutdownSRUNotType1            = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x15),
    cTrPushBlkToDefect                  = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x16),
    cTrPushSBlkToDefect                 = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x17),
    cTrUpdateCapSize                    = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x18),
    cTrAvailableSpare                   = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x19),
    cTrBlkErrorInfo                     = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x1A),
    cTrBlkEraseError                    = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x1B),
    cTrRaidRecoveryStart                = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x1C),
    cTrRaidRecoveryEnd                  = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x1D),
    cTrRaidRecoveryErrorXor             = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x1F),
    cTrRaidRecoveryErrorDataOut         = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x20),
    cTrReadErrorSru                     = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x21),
    cTrReadErrorRu                      = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x22),
    cTrGcEnterEmergency                 = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x23),
    cTrGcStopEmergency                  = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x24),
    cTrGcEmergencyWaitXfer              = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x25),
    cTrGcEmergencyWaitL2pIssue          = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x26),
    cTrGcEmergencySendIpccToData        = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x27),
    cTrGcEmergencySendIpccToLut         = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x28),
    cTrGcEmergencyAllcpuCheckDone       = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x29),
    cTrGcEmergencySendToLut             = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x2A),
    cTrGcEmergencyWaitAllL2pDone        = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x2B),
    cTrGcEmergencyLutDisable            = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x2C),
    cTrGcPushToErrorAfterPowerOn        = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x2D),
    cTrGcErrorHandleAfterPowerOn        = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x2E),
    cTrShutdownError                    = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x2F),
    cTrReadModifyWriteError             = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x30),
    cTrFakePlpReqCntError               = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x31),
    cTrPlpBMPWlError                    = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x32),
    cTrBuffPlpBMPRaidNoFind             = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x33),
    cTrBuffPlpP2lDCntFail               = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x34),
    cTrBuffPlpFilterFioFail             = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x35),
    cTrBuffPlpFlushCntError             = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x36),
    cTrBuffPlpRebuildCssError           = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x37),
    cTrFormatWffOrLeakToFree            = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x38),
    cTrFormatAtWff                      = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x39),
    cTrFormatAtGc                       = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x3A),
    cTrFormatAtOpen                     = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x3B),
    cTrFormatMultiAtOpen                = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x3C),
    cTrGcSrcRuDoneAfterFormat           = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x3D),
    cTrGcSrcRuDoAgain                   = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x3E),
    cTrParityProgError                  = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x3F),
    cTrP2lProgError                     = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x40),
    cTrGcStopShutdownGcWhenP2lFail      = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x41),
    cTrPopListError                     = COMPOSE_BUFFER_SLOT1_TRACELOG_ID(0x42),

    //Extra Slot1
    cTrThmlReadStatus                   = COMPOSE_EXTRA_SLOT1_TRACELOG_ID(0x00),

    //Lut Slot1
    cTrAreaUnlockErr                    = COMPOSE_LUT_SLOT1_TRACELOG_ID(0x00),
    cTrNandAreaCntInfo                  = COMPOSE_LUT_SLOT1_TRACELOG_ID(0x01),
    cTrLutGcEmergencyCheckDone          = COMPOSE_LUT_SLOT1_TRACELOG_ID(0x02),
    cTrShutdownLutError                 = COMPOSE_LUT_SLOT1_TRACELOG_ID(0x03),


    //Admin Slot1
    cTrPktmError                        = COMPOSE_ADMIN_SLOT1_TRACELOG_ID(0x02),
    cTrQarbError                        = COMPOSE_ADMIN_SLOT1_TRACELOG_ID(0x03),
    cTrCtrlError                        = COMPOSE_ADMIN_SLOT1_TRACELOG_ID(0x04),
    cTrCmdfError                        = COMPOSE_ADMIN_SLOT1_TRACELOG_ID(0x05),
    cTrDatmError                        = COMPOSE_ADMIN_SLOT1_TRACELOG_ID(0x06),
    cTrStsmError                        = COMPOSE_ADMIN_SLOT1_TRACELOG_ID(0x07),
    cTrFwiaError                        = COMPOSE_ADMIN_SLOT1_TRACELOG_ID(0x08),
    cTrDumpError                        = COMPOSE_ADMIN_SLOT1_TRACELOG_ID(0x09),
    cTrAdminCplTimeout                  = COMPOSE_ADMIN_SLOT1_TRACELOG_ID(0x0A),
    cTrInitAdminMode                    = COMPOSE_ADMIN_SLOT1_TRACELOG_ID(0x0B),

    //SS Slot1
    cTrAdminMode                        = COMPOSE_SYSTEM_SLOT1_TRACELOG_ID(0x00),
}TraceLogId_t;

typedef struct
{
    uint32_t    stepBmp;
} TraceLogAdminInitInfo_t;
typedef struct
{
    uint32_t    stepBmp;
} TraceLogExtraInitInfo_t;
