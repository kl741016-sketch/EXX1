/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
/***********************************************************************************
*
* @file SysInfo.c
*
* The System data file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemoryMapShared.h"
#include "SysTypes.h"
#include "Debug.h"
#include "MessageTypes.h"
#include "Cache.h"
#include "HalSflash.h"
#include "SerialFlash.h"
#include "DeviceTypes.h"
#include "FirmwareImage.h"
#include "Mathematics.h"
#include "HalApb.h"
#include "RegApb.h"
#include "Xor.h"
#include "SharedVarsSoc.h"
#include "FirmwareConfig.h"
#include "FirmwareInformation.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "WarmBootStatistics.h"
#include "SysInfo.h"
#include "NvmeDirective.h"
#include "DeviceProperty.h"
#include "ExtraProcessorIpc.h"
#if (PLP_SERVICE_TEST)
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#endif

#include "TraceLogRecord.h"

#if CHK_CODE_TYPE(CODE_MAIN)
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        #include "LutMain.h"
        #include "LutProcessorIpc.h"
        #include "LutMsg.h"
        #include "LutDbg.h"
        #include "LutMsgProc.h"
        #include "Fio.h"
        #include "Npd.h"
        #include "miniReclainUnitManager.h"
        #include "Ftl.h"
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        #include "Raid.h"
        #endif
    #elif (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
        #include "ProtocolProcessorIpc.h"
    #elif (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
        #include "AdminProcessorIpc.h"
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        #include "DataProcessorIpc.h"
        #include "DataMsg.h"
    #elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        #include "BufferProcessorIpc.h"
    #endif

    #if (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
    #include "AdminProcessorIpc.h"
    #include "MemoryMapM7.h"
    #endif
    #if (DEBUGDUMP_ENABLE == TRUE)
    #include "DebugDump.h"
    #endif

#endif

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
COMPILE_ASSERT(SYSINFO_CACHE_SIZE <= HW_DDR_SYSINFO_SIZE, "SYSINFO_CACHE_SIZE must less than HW_DDR_SYSINFO_SIZE");
COMPILE_ASSERT(HW_DDR_SLC_RMP_SIZE == SYSINFO_RU2BLOCKTABLE_SIZE, "HW_DDR_SLC_RMP_SIZE must equal SYSINFO_RU2BLOCKTABLE_SIZE");
COMPILE_ASSERT(SI_SLC_RU_PER_PU <= SI_MAX_RU_CNT_PER_PU, "SI_SLC_RU_PER_PU must less than SI_MAX_RU_CNT_PER_PU");

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)

static tSI_NOR_TBL gSysInfoMgrTable[] =
{   //NOR Start Scector                                    Operation Tag
    { SFH_SECTOR(HEADER),    SFH_SECTOR_CNT(HEADER),       SI_TAG_SYSINFO,  },
    { SFH_SECTOR(MPINFO),    SFH_SECTOR_CNT(MPINFO),       SI_TAG_MPINFO,   },
    /*{ SFH_SECTOR(PLTCNT),    SFH_SECTOR_CNT(PLTCNT),       SI_TAG_PLSTCNT,  },*/
    { SFH_SECTOR(PLIST1),    SFH_SECTOR_CNT(PLIST1),       SI_TAG_PLIST1,   },
    { SFH_SECTOR(PLIST2),    SFH_SECTOR_CNT(PLIST2),       SI_TAG_PLIST2,   },
};
COMPILE_ASSERT((sizeof(tSI_NOR_TBL) * SYSINFO_NOR_TBL_CNT) == sizeof(gSysInfoMgrTable), "gSysInfoMgrTable size error!");

tSI_MGR_INFO         gSysInfoMgr;
PlpSIInfo_t          gPlpSIInfo;
PlpStateInfo_t       gPlpInfo;
/* GenSIMap section start: gSysInfoMgrNANDTable */
static tSI_NAND_TBL_TAG gSysInfoMgrNANDTable[] =
{
    {SI_PAYLOAD_SIZE_MISC        , SI_AREA_MISC        , SI_TAG_MISC        , SI_VER_MISC        , TRUE    , TRUE    },
    {SI_PAYLOAD_SIZE_PLSTCNT     , SI_AREA_PLSTCNT     , SI_TAG_PLSTCNT     , SI_VER_PLSTCNT     , TRUE    , TRUE    },
    {SI_PAYLOAD_SIZE_MPINFO      , SI_AREA_MPINFO      , SI_TAG_MPINFO      , SI_VER_MPINFO      , TRUE    , TRUE    },
    {SI_PAYLOAD_SIZE_NVME        , SI_AREA_NVME        , SI_TAG_NVME        , SI_VER_NVME        , TRUE    , TRUE    },
    {SI_PAYLOAD_SIZE_LOGINFO     , SI_AREA_LOGINFO     , SI_TAG_LOGINFO     , SI_VER_LOGINFO     , TRUE    , TRUE    },
    {SI_PAYLOAD_SIZE_NVEC        , SI_AREA_NVEC        , SI_TAG_NVEC        , SI_VER_NVEC        , TRUE    , TRUE    },
    {SI_PAYLOAD_SIZE_FTL         , SI_AREA_FTL         , SI_TAG_FTL         , SI_VER_FTL         , TRUE    , FALSE   },
    {SI_PAYLOAD_SIZE_FDE         , SI_AREA_FDE         , SI_TAG_FDE         , SI_VER_FDE         , FALSE   , FALSE   },
    {SI_PAYLOAD_SIZE_TCG         , SI_AREA_TCG         , SI_TAG_TCG         , SI_VER_TCG         , TRUE    , TRUE    },
    {SI_PAYLOAD_SIZE_PLMTMGR     , SI_AREA_PLMTMGR     , SI_TAG_PLMTMGR     , SI_VER_PLMTMGR     , TRUE    , TRUE    },
    {SI_PAYLOAD_SIZE_VPINFONM    , SI_AREA_VPINFONM    , SI_TAG_VPINFONM    , SI_VER_VPINFONM    , TRUE    , TRUE    },
    {SI_PAYLOAD_SIZE_PARITYPU    , SI_AREA_PARITYPU    , SI_TAG_PARITYPU    , SI_VER_PARITYPU    , TRUE    , TRUE    },
    {SI_PAYLOAD_SIZE_DIRECTIVE   , SI_AREA_DIRECTIVE   , SI_TAG_DIRECTIVE   , SI_VER_DIRECTIVE   , TRUE    , TRUE    },
    {SI_PAYLOAD_SIZE_UNCTBL      , SI_AREA_UNCTBL      , SI_TAG_UNCTBL      , SI_VER_UNCTBL      , TRUE    , TRUE    },
    {SI_PAYLOAD_SIZE_TLCBADBLK   , SI_AREA_TLCBADBLK   , SI_TAG_TLCBADBLK   , SI_VER_TLCBADBLK   , FALSE   , FALSE   },
    {SI_PAYLOAD_SIZE_PLIST1      , SI_AREA_PLIST1      , SI_TAG_PLIST1      , SI_VER_PLIST1      , TRUE    , FALSE   },
    {SI_PAYLOAD_SIZE_PLIST2      , SI_AREA_PLIST2      , SI_TAG_PLIST2      , SI_VER_PLIST2      , TRUE    , FALSE   },
    {SI_PAYLOAD_SIZE_PURUPLBMP   , SI_AREA_PURUPLBMP   , SI_TAG_PURUPLBMP   , SI_VER_PURUPLBMP   , TRUE    , FALSE   },
    {SI_PAYLOAD_SIZE_PELS        , SI_AREA_PELS        , SI_TAG_PELS        , SI_VER_PELS        , TRUE    , FALSE   },
    {SI_PAYLOAD_SIZE_SECURITY    , SI_AREA_SECURITY    , SI_TAG_SECURITY    , SI_VER_SECURITY    , FALSE   , FALSE   },
    {SI_PAYLOAD_SIZE_FIRMWARE    , SI_AREA_FIRMWARE    , SI_TAG_FIRMWARE    , SI_VER_FIRMWARE    , FALSE   , FALSE   },
    {SI_PAYLOAD_SIZE_RUNODE      , SI_AREA_RUNODE      , SI_TAG_RUNODE      , SI_VER_RUNODE      , FALSE   , FALSE   },
    {SI_PAYLOAD_SIZE_RUMGRVAC    , SI_AREA_RUMGRVAC    , SI_TAG_RUMGRVAC    , SI_VER_RUMGRVAC    , FALSE   , FALSE   },
    {SI_PAYLOAD_SIZE_TRIMESN     , SI_AREA_TRIMESN     , SI_TAG_TRIMESN     , SI_VER_TRIMESN     , FALSE   , FALSE   },
    {SI_PAYLOAD_SIZE_PUMGR       , SI_AREA_PUMGR       , SI_TAG_PUMGR       , SI_VER_PUMGR       , TRUE    , TRUE    },
    {SI_PAYLOAD_SIZE_TELEMETRY   , SI_AREA_TELEMETRY   , SI_TAG_TELEMETRY   , SI_VER_TELEMETRY   , TRUE    , TRUE    },
};
/* GenSIMap section end: gSysInfoMgrNANDTable */

/* GenSIMap section start: gSysInfoNandTable */
static tSI_NAND_TBL gSysInfoNandTable[SYSINFO_NAND_AREA_MAX_NUM];
static const tSI_NAND_TBL gSysInfoNandInitTable[SYSINFO_NAND_AREA_MAX_NUM] =
{
    /*{dwPageDummy, dwPageCnt, dwOffset}*/
    {0x00000000, 0x00000020, 0x00000000},    // {   0,   32,      0k}
    {0x00000000, 0x00000020, 0x00080000},    // {   0,   32,    512k}
    {0x00000000, 0x00000010, 0x00100000},    // {   0,   16,   1024k}
    {0x00000000, 0x00000060, 0x00140000},    // {   0,   96,   1280k}
    {0x00000000, 0x00000008, 0x002C0000},    // {   0,    8,   2816k}
    {0x00000000, 0x00000200, 0x002E0000},    // {   0,  512,   2944k}
    {0x00000000, 0x00000200, 0x00AE0000},    // {   0,  512,  11136k}
    {0x00000000, 0x00000080, 0x012E0000},    // {   0,  128,  19328k}
    {0x00000000, 0x00000080, 0x014E0000},    // {   0,  128,  21376k}
    {0x00000000, 0x00000008, 0x016E0000},    // {   0,    8,  23424k}
    {0x00000000, 0x00000010, 0x01700000},    // {   0,   16,  23552k}
};
/* GenSIMap section end: gSysInfoNandTable */
COMPILE_ASSERT((sizeof(tSI_NAND_TBL) * SYSINFO_NAND_AREA_MAX_NUM) == sizeof(gSysInfoNandInitTable), "gSysInfoNandInitTable size error!");

/* GenSIMap section start: nandSync */
tSI_NAND_SYNC nandSync[SYSINFO_NAND_AREA_MAX_NUM] =
{
    /*{nandTblMask                     , nandArea}*/
    {SI_AREA_MASK_MAIN               , SYSINFO_NAND_AREA_MAIN          },
    {SI_AREA_MASK_PLIST              , SYSINFO_NAND_AREA_PLIST         },
    {SI_AREA_MASK_PURUPLBMP          , SYSINFO_NAND_AREA_PURUPLBMP     },
    {SI_AREA_MASK_PSTELOG            , SYSINFO_NAND_AREA_PSTELOG       },
    {SI_AREA_MASK_SECURITY           , SYSINFO_NAND_AREA_SECURITY      },
    {SI_AREA_MASK_FIRMWARE           , SYSINFO_NAND_AREA_FIRMWARE      },
    {SI_AREA_MASK_RUNODE             , SYSINFO_NAND_AREA_RUNODE        },
    {SI_AREA_MASK_RUVAC              , SYSINFO_NAND_AREA_RUVAC         },
    {SI_AREA_MASK_TRIMESN            , SYSINFO_NAND_AREA_TRIMESN       },
    {SI_AREA_MASK_PUMGR              , SYSINFO_NAND_AREA_PUMGR         },
    {SI_AREA_MASK_TLELMTY            , SYSINFO_NAND_AREA_TLELMTY       },
};
/* GenSIMap section end: nandSync */
COMPILE_ASSERT((sizeof(tSI_NAND_SYNC) * SYSINFO_NAND_AREA_MAX_NUM) == sizeof(nandSync), "nandSync size error!");

tPLPSI_NAND_TBL_TAG gPLPSINANDTable[] =
{
    {cSiNandAreaMainIdx     , SI_AREA_MASK_MAIN     , PLP_TAG_PLPSIMAIN},
    {cSiNandAreaPlistIdx    , SI_AREA_MASK_PLIST    , PLP_TAG_PLPSIPLST},
    {cSiNandAreaPuruplbmpIdx, SI_AREA_MASK_PURUPLBMP, PLP_TAG_PLPSIPURU},
    {cSiNandAreaPstelogIdx  , SI_AREA_MASK_PSTELOG  , PLP_TAG_PLPSIPELS},
    {cSiNandAreaSecurityIdx , SI_AREA_MASK_SECURITY , PLP_TAG_PLPSISECU},
    {cSiNandAreaFirmwareIdx , SI_AREA_MASK_FIRMWARE , PLP_TAG_PLPSIFIRM},
    {cSiNandAreaRunodeIdx   , SI_AREA_MASK_RUNODE   , PLP_TAG_PLPSIRUND},
    {cSiNandAreaRuvacIdx    , SI_AREA_MASK_RUVAC    , PLP_TAG_PLPSIRUVC},
    {cSiNandAreaTrimesnIdx  , SI_AREA_MASK_TRIMESN  , PLP_TAG_PLPSITRIM},
    {cSiNandAreaPumgrIdx    , SI_AREA_MASK_PUMGR    , PLP_TAG_PLPSIPUMG},
    {cSiNandAreaTlelmtyIdx  , SI_AREA_MASK_TLELMTY  , PLP_TAG_PLPSITELE},
};
// COMPILE_ASSERT(sizeof(gPLPSINANDTable) == BIT_COUNT(SI_PLP_AREA) * sizeof(tPLPSI_NAND_TBL_TAG), "gPLPSINANDTable size error!");
// COMPILE_ASSERT(sizeof(gLutReqErrorFT) == (sizeof(LutReqDoneHandler_t) * BE_REQ_TYPE_COUNT), "gLutReqErrorFT size ERROR");
#endif

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
// #define CHECK_CRC_AT_STARTUP    DISABLE  ///< Do not check CRC at startup because of startup time

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static void SyIn_RestoreBootInfo(void);
static void SyIn_DataMpScratch(InitBootMode_t initMode);//MP Data Init Function
static void SyIn_LoadStaticData(void);
static void SyIn_DataReorganize(void);
static void SyIn_DataSubHeader(void);
static void SyIn_DataScratch(void);
static void SyIn_InitAlgorithm(void);
static void SyIn_DataArrange(InitBootMode_t initMode);
static U8   SyIn_CheckVersion(void);
static void SyIn_EraseAll(void);
static U8   SyIn_BuildRu2BlockTable(void);
static U8   SyIn_RemapCheckValid(void);
static void SyIn_ClrRmp2PuRuPlBmp(void);
static void SyIn_SyncFwNand(void);
static void SyIn_AreaNandGcCheck(void);
static void SyIn_BadBankLoad(void);
static void SyIn_NandAreaCntCheck(void);


// NOR
void SyIn_NorWrite(void);
static void SyIn_NorInit(void);
static U8   SyIn_NorRead(void);
static U8   SyIn_NorCrcRead(void);

//NAND
       void SyIn_NorQIerase(U16 trunkIdx, U16 sectorStart, U16 sectorCnt, SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices);
static void SyIn_GetFreeSector(U16 trunkIdx, SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices);
static void SyIn_EraseBuild(void);
static void SyIn_EraseBmpInit(void);
// static void SyIn_NandEmptyDetect(void);

static void SyIn_NandPageRead(Paa_t readPaa, U16 backup, U16 mute);
       // void SyIn_NandPageWrite(MsgSI_t* pMsg);

U8     SyIn_CheckSync(U32 dwOperateArea, U8 bDir);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
Paa_t gFastPaaBuffer[SI_NAND_MAX_CHANNEL * SI_NAND_MAX_PLANE];
#endif
/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
extern NfInfo_t gNfInfo;
extern Paa_t*   gFioPaaBuf;

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
void SyIn_TraceLogBankInfo(uint8_t opCode, uint8_t trunkIdx, uint8_t bankIdx, uint32_t function, uint32_t caller)
{
    TraceLogSIBankInfo_t tSIBankInfo = {0};
    tSIBankInfo.opCode    = opCode;
    tSIBankInfo.bankType  = trunkIdx;
    tSIBankInfo.BankIndex = bankIdx;
    tSIBankInfo.badBankCount = gSysInfoMgr.badBankCnt;
    tSIBankInfo.status     = gSysInfoMgr.status;
    tSIBankInfo.eraseBMP   = gSysInfoMgr.bitmapErase;
    tSIBankInfo.opAreaNand = gSysInfoMgr.opAreaNand;
    tSIBankInfo.areaNandIdx = gSysInfoMgr.areaNandIdx;
    tSIBankInfo.function = function;
    tSIBankInfo.caller   = caller;
    tSIBankInfo.eraseCnt = gSysInfoMgr.ec[bankIdx];
    TRACELOG_RECORD_INFO(cTrBankInfo, &tSIBankInfo, sizeof(TraceLogSIBankInfo_t));
}

void SyIn_TraceLogCommonInfo(uint8_t opCode, uint8_t subOp ,SyInLogPara_t* para, uint32_t function, uint16_t line, uint32_t caller)
{
    TraceLogSICommonLog_t tSICommonInfo = {0};
    tSICommonInfo.opCode   = opCode;
    tSICommonInfo.subOp    = subOp;
    tSICommonInfo.line     = line;
    tSICommonInfo.function = function;
    tSICommonInfo.caller   = caller;
    MEM_COPY(tSICommonInfo.param.dw, para, sizeof(SyInLogPara_t));
    TRACELOG_RECORD_INFO(cTrSysInfoCommon, &tSICommonInfo, sizeof(TraceLogSICommonLog_t));
}
#endif
//-------------------------------------------------------------------
// Function     : Error_t SyIn_OneTimeInit(InitBootMode_t initMode)
// Description  : Initial SysInfo
// Input        : N/A
// return       : Error_t
//-------------------------------------------------------------------
DRAM_CODE Error_t SyIn_OneTimeInit(InitBootMode_t initMode)
{
#if (SYSINFO_TRACELOG_ENABLE == ENABLE)
    TraceLogSISimapInfo_t traceLogSISimapInfo = {0};
    traceLogSISimapInfo.remapAddr   = (uint32_t)gRu2BlkTable;
    traceLogSISimapInfo.siMapR8Addr = (uint32_t)smSysInfoR8;
    traceLogSISimapInfo.siMapR8Size = SYSINFO_RU2BLOCKTABLE_SIZE / KBYTE;
    traceLogSISimapInfo.siMapM7Addr = (uint32_t)smSysInfoM7;
    traceLogSISimapInfo.siMapM7Size = HW_DDR_SYSINFO_SIZE / KBYTE;
    TRACELOG_RECORD_INFO(cTrSiMap, &traceLogSISimapInfo, sizeof(TraceLogSISimapInfo_t));
#endif

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) && (_CACHE_ == CACHE_SIMPLE)
    Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] ReMap|0x%x SiMap R8.M7|0x%x.0x%x Size|%X.%X KB\n", gRu2BlkTable, smSysInfoR8, smSysInfoM7, SYSINFO_RU2BLOCKTABLE_SIZE/KBYTE, HW_DDR_SYSINFO_SIZE / KBYTE)); // TraceLogNote SiMap Info

    MEM_CLR(&gSysInfoMgr, sizeof(tSI_MGR_INFO));
    MEM_CLR(&gPlpSIInfo, sizeof(PlpSIInfo_t));
    gSysInfoMgr.eraseBank        = WORD_MASK;
    gSysInfoMgr.lockAreaMask     = DWORD_MASK;
    gSysInfoMgr.lockAreaProcMask = DWORD_MASK;
    MEM_SET((void*)gSysInfoMgr.lockIdentifier, DWORD_MASK, sizeof(U32)*SYSINFO_NAND_AREA_MAX_NUM);

    if((initMode != cInitBootFwUpdated) && (initMode != cInitBootRecovery))
    {
        SyIn_RestoreBootInfo();
    }

    gSysInfoMgr.pSIBuffer = (tSI_BUFFER_PAYLOAD*)DDR_AllocBuffer("SyIn Write Buffer", SYSINFO_CACHE_BUFFER_SIZE,  0x20);
    gSysInfoMgr.pSIAux    = (Aux_t*)DDR_AllocBuffer("SyIn Aux Buffer", SYSINFO_AUX_BUFFER_SIZE,  0x20);
    MEM_CLR(gSysInfoMgr.pSIBuffer , ALIGN_CEIL(SYSINFO_CACHE_BUFFER_SIZE , 0x20));
    MEM_CLR(gSysInfoMgr.pSIAux , ALIGN_CEIL(SYSINFO_AUX_BUFFER_SIZE, 0x20));
    // D_PRINTF("[SyIn] WB|%x...%x Size|%x Cnt|%x Aux|%x...%x size|%x Cnt|%x\n",
    //     gSysInfoMgr.pSIBuffer, gSysInfoMgr.pSIBuffer + SYSINFO_CACHE_BUFFER_SIZE, SYSINFO_CACHE_BUFFER_SIZE, SYSINFO_CACHE_BUFFER_SIZE/gNfInfo.sizeFrag,
    //     gSysInfoMgr.pSIAux, (uint32_t)gSysInfoMgr.pSIAux + SYSINFO_AUX_BUFFER_SIZE, SYSINFO_AUX_BUFFER_SIZE, SYSINFO_AUX_BUFFER_SIZE/sizeof(Aux_t));
    MEM_COPY(gSysInfoNandTable, gSysInfoNandInitTable, sizeof(tSI_NAND_TBL) * SYSINFO_NAND_AREA_MAX_NUM);
    // HalCpu_InsertDataMemoryBarrier();

    SyIn_InitAlgorithm();

    if((initMode != cInitBootFwUpdated) && (initMode != cInitBootRecovery))
    {
        if (gSysInfoMgr.status & SI_S_INIT_FROM_SCRATCH)
        {
            Debug_Log(cLogSysInfo, cLogWarning, ("[SI  ] SI_S_INIT_FROM_SCRATCH status|%x\n", gSysInfoMgr.status));
            SyIn_DataScratch();
            // Temporary Workaround
            SYSINFO->d.MiscData.d.FwSlot.tag = 0;
            Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] SN|%s \n", SYSINFO->d.MPInfo.d.SerialNumberDrive));
            Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] PCBA|%s \n", SYSINFO->d.MPInfo.d.SerialNumberPCBA));
        }
        SyIn_BadBankLoad();
        SyIn_DataReorganize();
        SyIn_EraseBmpInit();

        BEGIN_MULTI_CS(cSpinLockFwDramMemory)
        SyIn_SyncFwNand();
        END_MULTI_CS(cSpinLockFwDramMemory)

        SyIn_AreaNandGcCheck();
        SyIn_DataArrange(initMode);
    }
    SyIn_NandAreaCntCheck();
    // SyIn_DumpSiMap();
#if (SMALL_SIZE_TEST == ENABLE)
    SyIn_SyncAdmin();
#endif

    Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Init End\n"));

#endif
    return cEcNoError;
}

#if ((_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) || (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN))
void SyIn_SyncAdmin(void)
{
    void * pEntry = NULL;

    HalFwQueueMgr64B_t* ipccSqMgr;

    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    ipccSqMgr = gLutIpccSqMgr[cLutAd_SqAdCmd];
    #elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    ipccSqMgr = gBufferIpccSqMgr[cBufferAd_SqCpl];
    #endif

    if((pEntry = HalIpcc_RequestProducerQueueEntry(ipccSqMgr, sizeof(IpcAdminStatusEntry_t))) != NULL)
    {
        ((IpcAdminStatusEntry_t *)pEntry)->param0 = cSysinfoSync;
        ((IpcAdminStatusEntry_t *)pEntry)->opcode = cAdminOpcSysinfoSync;
        HalIpcc_UpdateProducerQueueWrPtr(ipccSqMgr, sizeof(IpcAdminStatusEntry_t));
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[SI  ] Sysinfo sync admin\n"));
    }

    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    SyInLogPara_t cLogPara = {0};
    cLogPara.dw[0] = cSysinfoSync;
    cLogPara.dw[1] = cAdminOpcSysinfoSync;
    cLogPara.dw[2] = _CPU_FUNC_;
    cLogPara.dw[3] = sizeof(IpcAdminStatusEntry_t);
    SYIN_TL_COMMON_INFO(tLogSiComOpSyncAdmin, 0, &cLogPara);
    #endif
}
#endif

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)

static void SyIn_NandAreaCntCheck(void)
{
    ASM_FUNC_TAG_LOG(SyIn_NandAreaCntCheck);

    #if (SYSINFO_TRACELOG_ENABLE == TRUE)
    TraceLogSINandAreaInfo_t traceLogSINandAreaInfo = {0};
    #endif

    if(SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount != cSiNandAreaCount)
    {
        Debug_Log(cLogSysInfo, cLogWarning, ("[SI  ] Detect NandAreaCount no match! SyIn|%x FW|%x\n",SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount, cSiNandAreaCount)); // TraceLogNote Nand Area Count

        #if (SYSINFO_TRACELOG_ENABLE == TRUE)
        traceLogSINandAreaInfo.countSI = SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount;
        traceLogSINandAreaInfo.countFW = cSiNandAreaCount;
        TRACELOG_RECORD_ERROR(cTrNandAreaCntInfo, &traceLogSINandAreaInfo, sizeof(TraceLogSINandAreaInfo_t));
        #endif

        Debug_Log(cLogSysInfo, cLogWarning, ("[SI  ] Please check and update FW version!\n"));
        ASSERT(0); // DebugDumpNote
    }
}
static void SyIn_AreaNandGcCheck(void)
{
    ASM_FUNC_TAG_LOG(SyIn_AreaNandGcCheck);

    if ((SYSINFO->d.MiscData.d.InfoMgr.d.SIGcEnable == SI_GC_ENABLE) && ((gSysInfoMgr.status & SI_S_OVERWRITE_RISK) == 0))
    {
        // Boot Gc
        Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Boot GC|0x%x\n", SYSINFO->d.MiscData.d.InfoMgr.d.SIGcAreaMask));

        SyInLogPara_t cLogPara = {0};
        cLogPara.dw[0] = gSysInfoMgr.status;
        cLogPara.dw[1] = SYSINFO->d.MiscData.d.InfoMgr.d.SIGcAreaMask;
        SYIN_TL_COMMON_INFO(tLogSiComOpBootGc, 0, &cLogPara);

        BIT_CLR(gSysInfoMgr.status, SI_S_GC_ACTIVATE);
        SyIn_NandFullWrite(SYSINFO->d.MiscData.d.InfoMgr.d.SIGcAreaMask, FALSE, NULL);
    }
}

static void SyIn_SyncFwNand(void)
{
    ASM_FUNC_TAG_LOG(SyIn_SyncFwNand);

    uint8_t             *pFwBuffer = (uint8_t*)HW_DDR_R8DWFW_ADDR;
    BootRomHeader_t     *pBootHdr  = (BootRomHeader_t*)HW_DDR_R8DWFW_ADDR;
    ImageHeader_t       *pImageHdr = (ImageHeader_t*)HW_DDR_R8DWFW_ADDR;
    uint32_t            numberOfBytes, crc32Image;
    uint8_t             ii;
    Error_t             error;
    bool                success = false;

    #if (SYSINFO_TRACELOG_ENABLE == TRUE)
    TraceLogSIFwRevision_t traceLogSiFwRevision = {0};
    #endif

    if ((SYSINFO->d.MiscData.d.FwSlot.tag != TAG_FW_SLOTINFORMATION) || (SYSINFO->d.MiscData.d.FwSlot.bootArea == DFW_TAG_NOR_BOOT))
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Tag|%08x FwImageBuffer|0x%x Fw Load from Nor\n", SYSINFO->d.MiscData.d.FwSlot.tag, pFwBuffer));
        error = HalSflash_Read(cSfDeviceIndex0, pFwBuffer, SFH_ADDR(FW), sizeof(BootRomHeader_t), SerailFlash_GetDeviceTable());
        if(error == cEcNoError)
        {
            // Read Bytes with CRC32
            if ((pBootHdr->imageType == cFirmwareImage_Main) && (pBootHdr->blockSize != 0))
            {
                numberOfBytes = pBootHdr->blockSize + pBootHdr->sourceAddress;
                error = HalSflash_Read(cSfDeviceIndex0, pFwBuffer, SFH_ADDR(FW), numberOfBytes + 4, SerailFlash_GetDeviceTable());
            }
        }

        // Init FW buffer, FW information
        MEM_CLR((void*)&SYSINFO->d.Firmware.all, SI_PAYLOAD_SIZE_FIRMWARE);
        MEM_CLR((void*)&SYSINFO->d.MiscData.d.FwSlot, sizeof(tFW_SLOT_INFO));

        numberOfBytes  = pBootHdr->blockSize + pBootHdr->sourceAddress;
        crc32Image     = *((uint32_t*)(pFwBuffer + numberOfBytes));
        #if (_FWSIGN_ == FWSIGN_RSA3)
        numberOfBytes = ALIGN_CEIL(numberOfBytes, 512) + sizeof(TimRSAKey_t) + sizeof(TimDigSign_t);
        #endif
        numberOfBytes += 4; // 4 Byte CRC

        Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] FwImage CRC32|%x\n", crc32Image));

        SYSINFO->d.MiscData.d.FwSlot.tag = DWORD_MASK;
        for (ii = 0; ii < DFW_NVME_SLOT_NUM; ii++)
        {
            #if (_FWSIGN_ == FWSIGN_NONE)
            MEM_COPY(&(SYSINFO->d.Firmware.all[SI_FW_SIZE * ii]), (void*)pFwBuffer, numberOfBytes);
            #else //RSA3
            HalSflash_Read(cSfDeviceIndex0, pFwBuffer, SFH_ADDR(FW), SFH_SECTOR_CNT(FW) * SFLASH_SIZE_SECTOR, SerailFlash_GetDeviceTable());
            MEM_COPY(&(SYSINFO->d.Firmware.all[SI_FW_SIZE * ii]), (void*)pFwBuffer, SFH_SECTOR_CNT(FW) * SFLASH_SIZE_SECTOR);
            #endif
            if(FirmwareImage_CheckFwCrc(&(SYSINFO->d.Firmware.all[SI_FW_SIZE * ii])))
            {
                SYSINFO->d.MiscData.d.FwSlot.tag                       = TAG_FW_SLOTINFORMATION;
                SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].tag           = TAG_FW_CONFIGURATION;
                MEM_COPY(&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwRevision[0],    (void*)&pImageHdr->firmwareInformation.firmwareRevision[0],  8);
                MEM_COPY(&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].svnRevision[0],   (void*)&pImageHdr->firmwareInformation.svnRevision[0],       6);
                MEM_COPY(&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].internalFWRev[0], (void*)&pImageHdr->firmwareInformation.internalFwVersion[0], 8);
                // MEM_COPY(&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_H[0],       (void*)&pImageHdr->firmwareInformation.FWID_H1,         4);
                // MEM_COPY(&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_H[4],       (void*)&pImageHdr->firmwareInformation.FWID_H2,         4);
                //MEM_COPY(&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_L[0],       (void*)&pImageHdr->firmwareInformation.FWID_L1,         4);

                SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwCrc         = crc32Image;
                SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwSize        = numberOfBytes - 4;

                SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwCtrlVer.verMajor = FW_CTRL_VER_MAJOR;
                SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwCtrlVer.verMinor = FW_CTRL_VER_MINOR;
                SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwCtrlVer.verSub   = FW_CTRL_VER_SUB;

                U8 *revision = (U8*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwRevision[0];
                U8 *svn      = (U8*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].svnRevision[0];
                U8 *interRev      = (U8*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].internalFWRev[0];
                Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] FW[%d]: Revision|%c%c%c%c%c%c%c%c, svn|%c%c%c%c%c%c, Internal Revision|%c%c%c%c%c%c%c%c\n", ii,
                    *revision, *(revision + 1), *(revision + 2), *(revision + 3), *(revision + 4), *(revision + 5), *(revision + 6), *(revision + 7),
                    *(svn), *(svn+1), *(svn+2), *(svn+3), *(svn+4), *(svn+5),
                    *(interRev), *(interRev+1), *(interRev+2), *(interRev+3), *(interRev+4), *(interRev+5), *(interRev+6), *(interRev+7)));

                // Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] FW[%d]: Revision|%c%c %c%c %c%c, svn|%c%c%c%c%c%c\n", ii, // TraceLogNote Fw Revision
                //     *revision, *(revision + 1), *(revision + 2), *(revision + 3), *(revision + 4), *(revision + 5),
                //     *(svn), *(svn+1), *(svn+2), *(svn+3), *(svn+4), *(svn+5)));

                SyInLogPara_t cLogPara = {0};
                cLogPara.dw[0] = *((U32*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwRevision[0]);
                cLogPara.dw[1] = *((U32*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].fwRevision[4]);
                cLogPara.dw[2] = *((U32*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].svnRevision[4]);
                cLogPara.dw[3] = *((U16*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].svnRevision[4]);
                cLogPara.dw[4] = numberOfBytes;
                SYIN_TL_COMMON_INFO(tLogSiComOpSiSyncFwNand, ii, &cLogPara);

                #if (SYSINFO_TRACELOG_ENABLE == TRUE)
                MEM_COPY(&traceLogSiFwRevision.fwRevision[ii], revision, 6);
                MEM_COPY(&traceLogSiFwRevision.fwSVN[ii], svn, 6);
                TRACELOG_RECORD_INFO(cTrFwRevision, &traceLogSiFwRevision, sizeof(TraceLogSIFwRevision_t));
                #endif

                // Debug_Log(cLogFwImage, cLogInfo,("FW_ID:%x_%x_%x_%x\n", *(uint32_t*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_H[0], *(uint32_t*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_H[4],
                // *(uint32_t*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_L[0], *(uint32_t*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[ii].FW_ID_L[4] ));
            }
        }

        if (SYSINFO->d.MiscData.d.FwSlot.tag == TAG_FW_SLOTINFORMATION)
        {
            SYSINFO->d.MiscData.d.FwSlot.activeFwSlot                   = DFW_NVME_SLOT1;
            SYSINFO->d.MiscData.d.FwSlot.bootArea                       = DFW_TAG_NAND_BOOT;
            SYSINFO->d.Header.d.SubHeader[cSiAreaFirmware].d.dwValidTag = gSysInfoMgrNANDTable[cSiAreaFirmware].dwOPTag;
            SyIn_NandFullWrite(SI_AREA_FIRMWARE, FALSE, NULL);
            Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] FW Image Update Nand Pass\n"));
        }
    }
}

void SyIn_SyncToBank(void)
{
    if (gSysInfoMgr.bootFromPLPTag == SI_TAG_BPLP)
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Sync PLP block SysInfo to Bank\n"));
        SyIn_Synchronize(SI_PLP_AREA, SYSINFO_WRITE, SI_SYNC_BY_SPOR, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
        // SyIn_NandFullWrite(SI_PLP_AREA, FALSE, NULL);
    }
}

static void SyIn_RestoreBootInfo(void)
{
    ASM_FUNC_TAG_LOG(SyIn_RestoreBootInfo);

    uint8_t trunkIdx;
    tSI_BOOT_INFO* pBootInfo = FirmwareConfig_GetSyInBootInfoPtr();

    for(trunkIdx = cSiTrunkMain; trunkIdx < cSiNumberOfTrunk; trunkIdx++)
    {
        gSysInfoMgr.history[trunkIdx]      = pBootInfo->d.history[trunkIdx];
        gSysInfoMgr.progIdx[trunkIdx].all  = pBootInfo->d.progIdx[trunkIdx];
        gSysInfoMgr.progDie[trunkIdx]      = pBootInfo->d.progDie[trunkIdx];
        gSysInfoMgr.readIdx[trunkIdx].all  = pBootInfo->d.readIdx[trunkIdx];
        gSysInfoMgr.readDie[trunkIdx]      = pBootInfo->d.readDie[trunkIdx];
        gSysInfoMgr.quickIdx[trunkIdx]     = pBootInfo->d.quickIdx[trunkIdx];
        gSysInfoMgr.quickSector[trunkIdx]  = pBootInfo->d.quickSector[trunkIdx];
    }
    // Sync misc
    MEM_COPY(&gSysInfoMgr.d.SIHistory_L, &SYSINFO->d.MiscData.d.InfoMgr.d.SIHistory_L, sizeof(tSI_MISC_HISTORY));

    gSysInfoMgr.status         = pBootInfo->d.mgrBitMap;
    gSysInfoMgr.bootFromPLPTag = pBootInfo->d.bootFromPLPTag;
    pBootInfo->d.mgrBitMap = 0;
    FirmwareConfig_UpdateCRC();
}

void SyIn_StoreToStatic(WarmBootBackUpSysInfo_t* ptr)
{
    uint8_t trunkIdx;


    // SI_COPY_BUFFER((void*)&ptr->d.SIHistory_L, &gSysInfoMgr.d.SIHistory_L, sizeof(tSI_MISC_HISTORY));
    MEM_COPY((void*)&ptr->d.SIHistory_L, &gSysInfoMgr.d.SIHistory_L, sizeof(tSI_MISC_HISTORY));
    for(trunkIdx = cSiTrunkMain; trunkIdx < cSiNumberOfTrunk; trunkIdx++)
    {
        ptr->progDie[trunkIdx] = gSysInfoMgr.progDie[trunkIdx];
        ptr->readDie[trunkIdx] = gSysInfoMgr.readDie[trunkIdx];
        ptr->progIdx[trunkIdx].all    = gSysInfoMgr.progIdx[trunkIdx].all;
        ptr->readIdx[trunkIdx].all    = gSysInfoMgr.readIdx[trunkIdx].all;
        ptr->eraseBmpSector[trunkIdx] = gSysInfoMgr.eraseBmpSector[trunkIdx];
        ptr->quickIdx[trunkIdx]       = gSysInfoMgr.quickIdx[trunkIdx];
        ptr->quickSector[trunkIdx]    = gSysInfoMgr.quickSector[trunkIdx];
        ptr->BankIdx[trunkIdx]        = gSysInfoMgr.BankIdx[trunkIdx];
    }
    ptr->bitmapErase = gSysInfoMgr.bitmapErase;
    ptr->badBankCnt = gSysInfoMgr.badBankCnt;
    // SI_COPY_BUFFER((void*)&ptr->badBank[0], &gSysInfoMgr.badBank[0], sizeof(uint8_t) * SI_NAND_MAX_BANK);
    // SI_COPY_BUFFER((void*)&ptr->ec[0], &gSysInfoMgr.ec[0], sizeof(uint32_t) * SI_NAND_MAX_BANK);
    MEM_COPY((void*)&ptr->badBank[0], &gSysInfoMgr.badBank[0], sizeof(uint8_t) * SI_NAND_MAX_BANK);
    MEM_COPY((void*)&ptr->ec[0], &gSysInfoMgr.ec[0], sizeof(uint32_t) * SI_NAND_MAX_BANK);

    // Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Mgr backup Done\n"));
}

void SyIn_LoadFromStatic(WarmBootBackUpSysInfo_t* ptr)
{
    uint8_t trunkIdx;

    // SI_COPY_BUFFER(&gSysInfoMgr.d.SIHistory_L, (void*)&ptr->d.SIHistory_L, sizeof(tSI_MISC_HISTORY));
    MEM_COPY(&gSysInfoMgr.d.SIHistory_L, (void*)&ptr->d.SIHistory_L, sizeof(tSI_MISC_HISTORY));
    for(trunkIdx = cSiTrunkMain; trunkIdx < cSiNumberOfTrunk; trunkIdx++)
    {
        gSysInfoMgr.progDie[trunkIdx] = ptr->progDie[trunkIdx];
        gSysInfoMgr.readDie[trunkIdx] = ptr->readDie[trunkIdx];
        gSysInfoMgr.progIdx[trunkIdx].all    = ptr->progIdx[trunkIdx].all;
        gSysInfoMgr.readIdx[trunkIdx].all    = ptr->readIdx[trunkIdx].all;
        gSysInfoMgr.eraseBmpSector[trunkIdx] = ptr->eraseBmpSector[trunkIdx];
        gSysInfoMgr.quickIdx[trunkIdx]       = ptr->quickIdx[trunkIdx];
        gSysInfoMgr.quickSector[trunkIdx]    = ptr->quickSector[trunkIdx];
        gSysInfoMgr.BankIdx[trunkIdx]        = ptr->BankIdx[trunkIdx];
    }
    gSysInfoMgr.bitmapErase = ptr->bitmapErase;
    gSysInfoMgr.badBankCnt  = ptr->badBankCnt;
    // SI_COPY_BUFFER(&gSysInfoMgr.badBank[0], (void*)&ptr->badBank[0], sizeof(uint8_t) * SI_NAND_MAX_BANK);
    // SI_COPY_BUFFER(&gSysInfoMgr.ec[0], (void*)&ptr->ec[0], sizeof(uint32_t) * SI_NAND_MAX_BANK);
    MEM_COPY(&gSysInfoMgr.badBank[0], (void*)&ptr->badBank[0], sizeof(uint8_t) * SI_NAND_MAX_BANK);
    MEM_COPY(&gSysInfoMgr.ec[0], (void*)&ptr->ec[0], sizeof(uint32_t) * SI_NAND_MAX_BANK);
    // Make sure Erase bank cont
    SyIn_EraseBmpInit();
    Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Mgr Restore Pass\n"));
    // SyIn_DumpMain(0);
}

static void SyIn_BadBankLoad(void)
{
    ASM_FUNC_TAG_LOG(SyIn_BadBankLoad);

    // //LoadBadBlockMgrTbl
    // #if (SYSINFO_TRACELOG_ENABLE == TRUE)
    // TraceLogSIBankInfo_t traceLogSIBankInfo = {0};
    // #endif

    U32 bankIdx;
    MEM_COPY(&gSysInfoMgr.badBank, &SYSINFO->d.MiscData.d.InfoMgr.d.SIBadBank, SI_NAND_MAX_BANK);
    for (bankIdx = 0; bankIdx < gSysInfoMgr.bankMgr.bankInfo.bankTotalCnt; bankIdx++)
    {
        if (gSysInfoMgr.badBank[bankIdx] == SYSINFO_NAND_BANK_BAD)
        {
            gSysInfoMgr.badBankCnt++; // TraceLogNote Bank Info

            // #if (SYSINFO_TRACELOG_ENABLE == TRUE)
            // traceLogSIBankInfo.badBankCount = gSysInfoMgr.badBankCnt;
            // TRACELOG_RECORD_INFO(cTrBankInfo, &traceLogSIBankInfo, sizeof(TraceLogSIBankInfo_t));
            // #endif
        }

    }
}
// #if(_CLUSTER_ == 0) && (_CORE_ == 2)
//-------------------------------------------------------------------
// Function     : SyIn_DeviceTypeHadler(void)
// Description  : Initial SysInfo
// Input        : N/A
// return       : void
//-------------------------------------------------------------------
static void SyIn_InitAlgorithm(void)
{
    ASM_FUNC_TAG_LOG(SyIn_InitAlgorithm);

    // SyIn_InitAlgorithm (no SyIn_DataSubHeader) when version change
    if (SYSINFO->d.Header.d.MainHeader.d.dwVerNo == SI_VER_SYSINFO || gSysInfoMgr.status & SI_S_INIT_FROM_SCRATCH)
    {
        SyIn_DataSubHeader();
    }
    SyIn_NorInit();
    SyIn_BankInit(&gSysInfoMgr.bankMgr);
}

//-------------------------------------------------------------------
// Function     : SyIn_ReqWait(void)
// Description  : Wait ReqDone
// Input        : N/A
// return       : void
//-------------------------------------------------------------------
void SyIn_ReqWait(bool waitDone)
{
    FioReq_t* pReq;
    MsgReqSq_t msgSq;
    uint32_t result;
    uint8_t mediSqReq, mediaCqReq;
    uint32_t waitBmp, waitPool;

    waitBmp = (BIT(BE_CPU_NUM) -1);
    // Process IPC request
    while(waitBmp)
    {
        for (waitPool = FIO_REQ_POOL_WAIT_BE0_IPC; waitPool < FIO_REQ_POOL_HALT; waitPool++)
        {
            if(gFioReqInfo->reqCnt[waitPool])
            {
                pReq = FIO_PopReqHead(waitPool);

                // MEM_COPY((uint8_t*)(&(msgSq.reqHdr)), (uint8_t*)(&(pReq->hdr)), sizeof(FioReqHeader_t));
                // MEM_COPY((uint8_t*)(&(msgSq.sq)), (uint8_t*)(&(pReq->sq)), sizeof(FioReqSq_t));
                MEM_COPY((void*)&msgSq, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));

                mediSqReq = cLutB0_SqIoCmd + BE_CORE_ID(pReq->reqHdr.die);
                result = LutCore_SendReqMsg(mediSqReq, (void*)&msgSq, sizeof(MsgReqSq_t));

                if (result == cEcError)
                {
                    FIO_PushReqHead(waitPool, pReq); // todo: Pop from List
                }
                else
                {
                    FIO_PushReq(FIO_REQ_POOL_WAIT_DONE, pReq); // todo: Pop from List
                }
            }
            else BIT_CLR(waitBmp, BIT((waitPool - FIO_REQ_POOL_WAIT_BE0_IPC)));
        }
        if (waitDone == FALSE) break;
    }

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_DONE] != 0)
    {
        MsgReqCq_t* pMsg;
        FioReq_t    *pCq;

        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;

            pMsg = HalIpcc_PopConsumerQueueEntry(gLutIpccCqMgr[mediaCqReq], sizeof(MsgReqCq_t));
            if (pMsg != NULL)
            {
                // Debug_Log(cLogSysInfo, cLogDebug, ("ENGINE Receive rid|%x\n", pMsg->reqHdr.rid));

                // #if (NPD_FEATURE_ENABLE)
                // if ((pMsg->reqHdr.op >= cReqMediaNpdPatrolRead) && (pMsg->reqHdr.op <= cReqMediaNpdTypeReadEnd))
                // {
                //     Npd_LutReqDone(pMsg);
                // }
                // else
                // #endif
                {
                    // Need to copy Cq Informatino to gFioReq
                    pCq = &gFioReqBuf[pMsg->reqHdr.rid];

                    // MEM_COPY((uint8_t*)(&(pCq->cq)), (uint8_t*)(&(pMsg->cq)), sizeof(FioReqCq_t));
                    FIO_PopReq(FIO_REQ_POOL_WAIT_DONE, pCq);

                    if (pMsg->reqHdr.status == 0)
                    {
                        gLutReqDoneFT[pCq->sq.css](pCq);
                    }
                    else // Error case
                    {
                        #if (MEDIA_BYPASS_ASSERT == TRUE)
                        if (pMsg->reqHdr.status & FIO_S_ASSERT_ERR)
                        {
                            // Record TraceLog
                            TraceLogRecord_MediaUnexpectedError(&pCq->reqHdr, (sizeof(FioReq_t) - 2 * sizeof(uint32_t)));

                            // Enter admin mode
                            DebugDump_Trigger(MAIN_STOP_MEDIA_UNEXPECTED_ERROR, 0, 0, __FILE__, __LINE__);
                        }
                        #endif

                        gLutReqErrorFT[pCq->sq.css](pCq);
                    }
                }
                HalIpcc_UpdateConsumerQueueRdPtr(gLutIpccCqMgr[mediaCqReq], sizeof(MsgReqCq_t));
            }
        }
        if(waitDone == FALSE) break;
    }
}

//-------------------------------------------------------------------
// Function     : static void SyIn_LoadStaticData(void)
// Description  : Sysinfo Verification
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
static void SyIn_LoadStaticData(void)
{
    ASM_FUNC_TAG_LOG(SyIn_LoadStaticData);

    U16 naSub, norSub, tagMiss;

    Debug_Log(cLogSysInfo, cLogAllLevels, ("[SI  ] LoadStatic\n"));
    MEM_CLR(SYSINFO, SYSINFO_CACHE_SIZE);

    if (SyIn_NorRead() == SYSINFO_ERR_NOTEXIST)
    {
        SyInLogPara_t cLogPara = {0};
        cLogPara.dw[0] = SYSINFO->d.Header.d.MainHeader.d.dwTag;
        SYIN_TL_COMMON_INFO(tLogSiComOpLoadSts, 0, &cLogPara);
        return;
    }

    if (SI_CHECK_HEADER != TRUE)
    {
        SyInLogPara_t cLogPara = {0};
        cLogPara.dw[0] = SYSINFO->d.Header.d.MainHeader.d.dwTag;
        SYIN_TL_COMMON_INFO(tLogSiComOpLoadSts, 1, &cLogPara);
        MEM_CLR(SYSINFO, SYSINFO_CACHE_SIZE);
    }
    else // re-build data
    {
        U16 idx;
        for (naSub = 0; naSub < cSiNumberOfArea; naSub++)
        {
            tagMiss = true;
            for (norSub = 0; norSub < SYSINFO_NOR_TBL_CNT; norSub++)
            {
                if (SYSINFO->d.Header.d.SubHeader[naSub].d.dwValidTag == gSysInfoMgrTable[norSub].dwOPTag)
                {
                    tagMiss = false;
                    break;
                }
            }
            if (tagMiss) SYSINFO->d.Header.d.SubHeader[naSub].d.dwValidTag = 0;
        }
        SYSINFO->d.Header.d.MainHeader.d.dwValidTag = SI_TAG_SYSINFO;

        SyInLogPara_t cLogPara = {0};
        cLogPara.dw[0] = SYSINFO->d.Header.d.MainHeader.d.dwTag;
        cLogPara.dw[1] = tagMiss;
        SYIN_TL_COMMON_INFO(tLogSiComOpLoadSts, 2, &cLogPara);
    }
}

//-------------------------------------------------------------------
// Function     : SyIn_DataArrange(void)
// Description  : Initial SysInfo
// Input        : N/A
// return       : void
//-------------------------------------------------------------------
static void SyIn_DataArrange(InitBootMode_t initMode)
{
    ASM_FUNC_TAG_LOG(SyIn_DataArrange);

    // SyIn_DataReorganize();
    if(gSysInfoMgr.status & SI_S_DATA_REOG)
    {
        SyIn_NandFullWrite(SI_AREA_MASK_ALL, FALSE, NULL);
    }
    SyIn_CheckVersion();
    SyIn_DataMpScratch(initMode);//MP Check
    Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] SyIn_DataArrange End\n"));
}

//-------------------------------------------------------------------
// Function     : static void SyIn_DataScratch(void)
// Description  : Sysinfo Init Scratch Data(Main Header)
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
static void SyIn_DataScratch(void)
{
    ASM_FUNC_TAG_LOG(SyIn_DataScratch);

    SyIn_LoadStaticData();

    if (SI_CHECK_HEADER != TRUE)
    {
        Debug_Log(cLogSysInfo, cLogAllLevels, ("[SI  ] IFS\n"));

        MEM_CLR(SYSINFO, SYSINFO_CACHE_SIZE);
        //Header
        SYSINFO->d.Header.d.MainHeader.d.dwTag            = SI_TAG_SYSINFO;
        SYSINFO->d.Header.d.MainHeader.d.dwValidTag       = SI_TAG_SYSINFO;
        SYSINFO->d.Header.d.MainHeader.d.dwVerNo          = SI_VER_SYSINFO;
        SYSINFO->d.Header.d.MainHeader.d.wSize            = sizeof(tSI_MAINHEADER);
        SYSINFO->d.Header.d.MainHeader.d.wSubHeaderSize   = sizeof(tSI_SUBHEADER);
        SYSINFO->d.Header.d.MainHeader.d.wSubHeaderCnt    = cSiNumberOfArea;
        SYSINFO->d.Header.d.MainHeader.d.dwAsicId         = MARVELL_PCIE_DEVICE_ID;

        SyIn_DataSubHeader();
        //SyIn_DataMpScratch(cInitBootCold);
        //backup NfInfo
        SYSINFO->d.Header.d.SubHeader[cSiAreaMiscData].d.dwValidTag = SI_TAG_MISC;
        SYSINFO->d.MiscData.d.NandInfo.d.NFInfoTag        = SI_NAND_INFO_TAG;
        MEM_COPY(&SYSINFO->d.MiscData.d.NandInfo.d.NandFlashInfo, &gNfInfo, sizeof(NfInfo_t));

    }

    SyIn_EraseBuild();

    // Update gSysInfoNandTable
    MEM_COPY(gSysInfoNandTable, gSysInfoNandInitTable, sizeof(tSI_NAND_TBL) * cSiNandAreaCount);
    MEM_COPY(SYSINFO->d.MiscData.d.InfoMgr.d.NandTbl, gSysInfoNandTable , sizeof(tSI_NAND_TBL) * cSiNandAreaCount);
    MEM_COPY((SYSINFO->d.MiscData.d.InfoMgr.d.NandSync), nandSync, sizeof(tSI_NAND_SYNC) * SYSINFO_NAND_AREA_MAX_NUM);
    SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount   = cSiNandAreaCount;
    SYSINFO->d.MiscData.d.InfoMgr.d.SiAreaMaskAll     = SI_AREA_MASK_ALL;
    SYSINFO->d.MiscData.d.InfoMgr.d.SiAreaMaskBody    = SI_AREA_MASK_BODY;
    uint16_t idx;
    for(idx = 0; idx < cSiNandAreaCount; idx++)
    {
        Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] idx|%d Dummy.Page.Offset|0x%x.0x%x.0x%x\n",
            idx, gSysInfoNandTable[idx].dwPageDummy, gSysInfoNandTable[idx].dwPageCnt, gSysInfoNandTable[idx].dwOffset));
    }

    BIT_CLR(gSysInfoMgr.status, SI_S_OVERWRITE_RISK);
    BIT_SET(gSysInfoMgr.status, SI_S_MOVE); // TraceLogNote SysInfo Status

    SyIn_NandFullWrite(SI_AREA_MASK_ALL, FALSE, NULL);
}

//-------------------------------------------------------------------
// Function     : static void SyIn_DataMpScratch(void)
// Description  : Sysinfo Init Scratch Data(MPInfo)
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
static void SyIn_DataMpScratch(InitBootMode_t initMode)
{
    ASM_FUNC_TAG_LOG(SyIn_DataMpScratch);

    if (SYSINFO->d.Header.d.SubHeader[cSiAreaMPInfo].d.dwValidTag != SI_TAG_MPINFO)
    {
        SYSINFO->d.Header.d.SubHeader[cSiAreaMPInfo].d.dwValidTag = SI_TAG_MPINFO;
        MEM_CLR(&SYSINFO->d.MPInfo, sizeof(tSI_PAYLOAD_MPINFO));

        MEM_SET(&SYSINFO->d.MPInfo.d.StationCode[0], BYTE_MASK, sizeof(tMP_STATION_CODE));
        MEM_SET(&SYSINFO->d.MPInfo.d.StationCode[1], BYTE_MASK, sizeof(tMP_STATION_CODE));

        SYSINFO->d.MPInfo.d.StationCode[0].StationSignature = STATION_SIGNATURE_TEST1;
        SYSINFO->d.MPInfo.d.StationCode[1].StationSignature = STATION_SIGNATURE_TEST2;
        SYSINFO->d.MPInfo.d.StationSignature                = STATION_SIGNATURE_AVER;
        SYSINFO->d.MPInfo.d.AgingSignature                  = STATION_SIGNATURE_AGIN;
        // if (SYSINFO->d.Header.d.SubHeader[cSiAreaAgingData].d.dwValidTag == SI_TAG_AGING)
        // {
        //     MEM_COPY(SYSINFO->d.MPInfo.d.SerialNumberDrive, SYSINFO->d.AgingData.d.AgSN, sizeof(U8) * 16);
        //     MEM_COPY(SYSINFO->d.MPInfo.d.SerialNumberPCBA,  SYSINFO->d.AgingData.d.AgSN, sizeof(U8) * 16);
        // }
    }

    if (initMode == cInitBootCold || initMode == cInitBootColdFAMode)
    {
        if (SYSINFO->d.MiscData.d.plpTag != SI_TAG_MISC)
        {
            SYSINFO->d.MiscData.d.plpTag = SI_TAG_MISC;
            SYSINFO->d.MiscData.d.pcCnt = 1;
            SYSINFO->d.MiscData.d.pdCnt = 0;
            SYSINFO->d.MiscData.d.ccCnt = 0;
        }
        else
        {
            SYSINFO->d.MiscData.d.pcCnt++;
            SYSINFO->d.MiscData.d.pdCnt += SYSINFO->d.MiscData.d.okFlag;
        }
    }
    #if CHK_FW_TYPE(FW_NORMAL)
    if(SYSINFO->d.MPInfo.d.AgingSignature != STATION_SIGNATURE_AGIN)
    {
        SfDeviceIndex_t            deviceId = cSfDeviceIndex0;
        SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
        HalSflash_Read(deviceId, (void*)&SYSINFO->d.MPInfo, SFH_ADDR(MPINFO), sizeof(SI_PAYLOAD_SIZE_MPINFO), pSfDevices);
    }
    #endif
    DeviceProperty_t* pDeviceproperty;
    pDeviceproperty = (DeviceProperty_t *)(HW_DDR_R8DP_ADDR);
    MEM_COPY((void*)&SYSINFO->d.MPInfo.d.SerialNumberPCBA[0], (void*)&pDeviceproperty->productInfo.pcbSN.pcbSerialNumber[0], sizeof(SYSINFO->d.MPInfo.d.SerialNumberPCBA));

    SYSINFO->d.MiscData.d.okFlag = FALSE;
}

//-------------------------------------------------------------------
// Function     : static void SYSINFO_HeaderBuild(void)
// Description  : Fill DataSize & DataOffset to SubHeader
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
static void SyIn_DataSubHeader(void)
{
    ASM_FUNC_TAG_LOG(SyIn_DataSubHeader);

    U32 i;

    SYSINFO->d.Header.d.SubHeader[cSiAreaMiscData].d.dwDataSize   = gSysInfoMgrNANDTable[cSiAreaMiscData].wSectorSize;
    SYSINFO->d.Header.d.SubHeader[cSiAreaMiscData].d.dwDataOffset = SI_PAYLOAD_SIZE_HEADER;

    for (i = 1; i < cSiNumberOfArea; i++)
    {
        SYSINFO->d.Header.d.SubHeader[i].d.dwDataSize   = gSysInfoMgrNANDTable[i].wSectorSize;
        SYSINFO->d.Header.d.SubHeader[i].d.dwDataOffset = SYSINFO->d.Header.d.SubHeader[i-1].d.dwDataOffset
                                                          + SYSINFO->d.Header.d.SubHeader[i-1].d.dwDataSize;
        if (i == SYSINFO_SUBHEADER_MAIN_AREA_CNT)
        {
            SYSINFO->d.Header.d.SubHeader[i].d.dwDataOffset += SI_FREE_SIZE;
        }
    }

    // Build SubHeader Tag
    for (i = 0; i < cSiNumberOfArea; i++)
    {
        SYSINFO->d.Header.d.SubHeader[i].d.dwLabel   = gSysInfoMgrNANDTable[i].dwOPTag;
        SYSINFO->d.Header.d.SubHeader[i].d.dwVerNo   = gSysInfoMgrNANDTable[i].dwVerNo;

        SYSINFO->d.Header.d.SubHeader[i].d.accessCap.d.vscR = gSysInfoMgrNANDTable[i].ableRead;
        SYSINFO->d.Header.d.SubHeader[i].d.accessCap.d.vscW = gSysInfoMgrNANDTable[i].ableWrite;
    }
}

//-------------------------------------------------------------------
// Function     : static void SyIn_DataReorganize(void)
// Description  : Write or Read SysInfo
// Input        : OperateArea, Dir
// return       : error or not
//-------------------------------------------------------------------
static void SyIn_DataReorganize(void)
{
    ASM_FUNC_TAG_LOG(SyIn_DataReorganize);

    U64  oldDataBuf, dataAddrOld, dataAddrNew;
    U32  dataSize, subHeadNew, subHeadOld;
    U16  subHeadCntOld, siNandAreaCntOld, bodyCnt;

    #if (SYSINFO_DATA_REORG_CRC == TRUE)
    U32 crc32buff[cSiNumberOfArea] = {0};
    U32 crc32cal = 0;
    #endif

    // DRAM 3G FTL Backup buffer
    oldDataBuf = HW_DDR_GLOBAL_ADDR + 0xC0000000;
    #if (SYSINFO_DATA_REORG_TEST == FALSE)
    if (SYSINFO->d.Header.d.MainHeader.d.dwVerNo != SI_VER_SYSINFO)
    #endif
    {
        subHeadCntOld = SYSINFO->d.Header.d.MainHeader.d.wSubHeaderCnt;
        siNandAreaCntOld = SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount;

        // Calculate CRC
        #if (SYSINFO_DATA_REORG_CRC == TRUE)
        for (subHeadOld = 0; subHeadOld < cSiNumberOfArea; subHeadOld++)
        {
            dataAddrOld = (U64)(((U8*)SYSINFO) + SYSINFO->d.Header.d.SubHeader[subHeadOld].d.dwDataOffset);
            dataSize    = SYSINFO->d.Header.d.SubHeader[subHeadOld].d.dwDataSize;
            crc32buff[subHeadOld] = CalcCrc32((U8*)dataAddrOld, (U32)dataSize);
            #if (SYSINFO_DATA_REORG_TEST == TRUE)
            Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Idx|%d label|%x CRC|%x\n", subHeadOld, SYSINFO->d.Header.d.SubHeader[subHeadOld].d.dwLabel, crc32buff[subHeadOld]));
            Debug_DumpMemU32((U32)dataAddrOld, 32);
            #endif

            SyInLogPara_t cLogPara = {0};
            cLogPara.dw[0] = SYSINFO->d.Header.d.MainHeader.d.dwVerNo;
            cLogPara.dw[1] = SI_VER_SYSINFO;
            cLogPara.dw[2] = subHeadOld;
            cLogPara.dw[3] = SYSINFO->d.Header.d.SubHeader[subHeadOld].d.dwLabel;
            cLogPara.dw[4] = crc32buff[subHeadOld];
            SYIN_TL_COMMON_INFO(tLogSiComOpDataReorg, 0, &cLogPara);
        }
        #endif
        SI_FILL_PATTERN(oldDataBuf, SYSINFO_CACHE_SIZE, 0);
        SI_COPY_BUFFER(oldDataBuf, &SYSINFO->d.Header, SYSINFO_CACHE_SIZE);

        SI_COPY_BUFFER(&gSysInfoMgr.pSIBuffer->d.Header, &SYSINFO->d.Header, SI_PAYLOAD_SIZE_HEADER);
        SI_FILL_PATTERN((U64)(&SYSINFO->d.Header.d.SubHeader), SYSINFO_CACHE_SIZE - sizeof(tSI_MAINHEADER), 0);

        SyIn_DataSubHeader();
        for (subHeadNew = 0; subHeadNew < cSiNumberOfArea; subHeadNew++)
        {
            for (subHeadOld = 0; subHeadOld < subHeadCntOld; subHeadOld++)
            {
                if (SYSINFO->d.Header.d.SubHeader[subHeadNew].d.dwLabel    == gSysInfoMgr.pSIBuffer->d.Header.d.SubHeader[subHeadOld].d.dwLabel &&
                    SYSINFO->d.Header.d.SubHeader[subHeadNew].d.dwDataSize >= gSysInfoMgr.pSIBuffer->d.Header.d.SubHeader[subHeadOld].d.dwDataSize)
                {
                    {
                        dataAddrOld = ((U64)oldDataBuf) + gSysInfoMgr.pSIBuffer->d.Header.d.SubHeader[subHeadOld].d.dwDataOffset;
                        dataAddrNew = ((U64)SYSINFO) + SYSINFO->d.Header.d.SubHeader[subHeadNew].d.dwDataOffset;
                        dataSize    = gSysInfoMgr.pSIBuffer->d.Header.d.SubHeader[subHeadOld].d.dwDataSize;
                        SI_COPY_BUFFER(dataAddrNew, dataAddrOld, dataSize);

                        #if (SYSINFO_DATA_REORG_TEST == TRUE)
                        Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Idx|%d label|%x\n", subHeadNew, SYSINFO->d.Header.d.SubHeader[subHeadNew].d.dwLabel));
                        Debug_DumpMemU32((U32)dataAddrNew, 32);
                        #endif
                        #if (SYSINFO_DATA_REORG_CRC == TRUE)
                        crc32cal = CalcCrc32((U8*)dataAddrNew, dataSize);

                        SyInLogPara_t cLogPara = {0};
                        cLogPara.dw[0] = subHeadNew;
                        cLogPara.dw[1] = subHeadOld;
                        cLogPara.dw[2] = crc32cal;
                        cLogPara.dw[3] = crc32buff[subHeadOld];
                        cLogPara.dw[4] = SYSINFO->d.Header.d.SubHeader[subHeadOld].d.dwLabel;
                        SYIN_TL_COMMON_INFO(tLogSiComOpDataReorg, 1, &cLogPara);
                        if(crc32buff[subHeadOld] != crc32cal)
                        {
                            Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] CRC|%x != OLD|%x\n", crc32cal, crc32buff[subHeadOld]));
                            ASSERT(0); // DebugDumpNote
                        }
                        #endif
                    }

                    if (gSysInfoMgr.pSIBuffer->d.Header.d.SubHeader[subHeadOld].d.dwValidTag == gSysInfoMgrNANDTable[subHeadNew].dwOPTag)
                    {
                        SYSINFO->d.Header.d.SubHeader[subHeadNew].d.dwValidTag = gSysInfoMgrNANDTable[subHeadNew].dwOPTag;
                        SYSINFO->d.Header.d.SubHeader[subHeadNew].d.dwVerNo    = gSysInfoMgr.pSIBuffer->d.Header.d.SubHeader[subHeadOld].d.dwVerNo;

                        SyInLogPara_t cLogPara = {0};
                        cLogPara.dw[0] = subHeadNew;
                        cLogPara.dw[1] = SYSINFO->d.Header.d.SubHeader[subHeadNew].d.dwVerNo;
                        SYIN_TL_COMMON_INFO(tLogSiComOpDataReorg, 2, &cLogPara);

                        Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Vaild SH|%x VerNo|%x\n", subHeadNew, SYSINFO->d.Header.d.SubHeader[subHeadNew].d.dwVerNo));
                    }
                }
            }
        }
        SI_FILL_PATTERN(oldDataBuf, SYSINFO_CACHE_SIZE, 0);
        // AplJournal_Register(JNL_TAG_SI_VERSION, SI_VER_SYSINFO, SYSINFO->d.Header.d.MainHeader.d.dwVerNo, 0);
        SYSINFO->d.Header.d.MainHeader.d.dwVerNo          = SI_VER_SYSINFO;
        SYSINFO->d.Header.d.MainHeader.d.wSubHeaderCnt    = cSiNumberOfArea;
        SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount   = cSiNandAreaCount;
        SYSINFO->d.MiscData.d.InfoMgr.d.SiAreaMaskAll     = SI_AREA_MASK_ALL;
        SYSINFO->d.MiscData.d.InfoMgr.d.SiAreaMaskBody    = SI_AREA_MASK_BODY;
        MEM_COPY((SYSINFO->d.MiscData.d.InfoMgr.d.NandSync), nandSync, sizeof(tSI_NAND_SYNC) * SYSINFO_NAND_AREA_MAX_NUM);

        SyInLogPara_t cLogPara = {0};
        cLogPara.dw[0] = SYSINFO->d.Header.d.MainHeader.d.dwVerNo;
        cLogPara.dw[1] = SYSINFO->d.Header.d.MainHeader.d.wSubHeaderCnt;
        cLogPara.dw[2] = SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount;
        cLogPara.dw[3] = SYSINFO->d.MiscData.d.InfoMgr.d.SiAreaMaskAll;
        cLogPara.dw[4] = SYSINFO->d.MiscData.d.InfoMgr.d.SiAreaMaskBody;
        SYIN_TL_COMMON_INFO(tLogSiComOpDataReorg, 3, &cLogPara);

        Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Update SiNandAreaCount Old|%x New|%x\n", siNandAreaCntOld, SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount));
        // Update gSysInfoNandTable
        MEM_COPY(gSysInfoNandTable, gSysInfoNandInitTable, sizeof(tSI_NAND_TBL) * cSiNandAreaCount);
        MEM_COPY(SYSINFO->d.MiscData.d.InfoMgr.d.NandTbl, gSysInfoNandTable , sizeof(tSI_NAND_TBL) * cSiNandAreaCount);
        // Flush Sysinfo
        // SyIn_NandFullWrite(SI_AREA_MASK_ALL, FALSE, NULL);
        BIT_SET(gSysInfoMgr.status, SI_S_DATA_REOG); // TraceLogNote SysInfo Status
    }
}

//-------------------------------------------------------------------
// Function     : U8 SyIn_Synchronize(U32 dwOperateArea, U8 bDir, U8 bSyncBy)
// Description  : Write or Read SysInfo
// Input        : OperateArea, Dir
// return       : error or not
//-------------------------------------------------------------------
U8 SyIn_CheckSync(U32 dwOperateArea, U8 bDir)
{
    U8 idx;

    if (dwOperateArea & SI_AREA_INIT) return SYSINFO_CHECK_PASS;
    if (bDir == SYSINFO_WRITE)
    {
        for (idx = 0; idx < cSiNumberOfArea; idx++)
        {
            if (BIT(idx) & dwOperateArea)
            {
                if (!SI_CHECK_SUBHEADER(idx))
                {
                    return SYSINFO_CHECK_FAIL;
                }
            }
        }
    }
    return SYSINFO_CHECK_PASS;
}

//-------------------------------------------------------------------
// Function     : U8 SyIn_CheckVersion(void)
// Description  : Write or Read SysInfo
// Input        : OperateArea, Dir
// return       : error or not
//-------------------------------------------------------------------
static U8 SyIn_CheckVersion(void)
{
    ASM_FUNC_TAG_LOG(SyIn_CheckVersion);

    U32 dwSubHeader;
    U32 area = 0;
    U16 showLoop = 100;

    for (dwSubHeader = 0; dwSubHeader < cSiNumberOfArea; dwSubHeader++)
    {
        if (gSysInfoMgrNANDTable[dwSubHeader].dwVerNo != SYSINFO->d.Header.d.SubHeader[dwSubHeader].d.dwVerNo)
        {
            SYSINFO->d.Header.d.SubHeader[dwSubHeader].d.dwVerNo = gSysInfoMgrNANDTable[dwSubHeader].dwVerNo;
            area |= BIT(dwSubHeader);
        }
    }

    if (area)
    {
        // SyIn_DataPurge(area, SYSINFO_WRITE_FORCE, FALSE);
        while (showLoop)
        {
            Debug_Log(cLogSysInfo, cLogAllLevels, ("[SI  ] DetectVersionDiff AREA|%x\n", area));
            showLoop--;
        }
    }
    return SYSINFO_ERR_NON;
}

// #if SYSINFO_MEDIA_OPERATION_NOR == TRUE

//-------------------------------------------------------------------
// Function     : static void SYSINFO_NOR_Table_Init(void)
// Description  : Initial gSysInfoNorTable
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
DRAM_CODE static void SyIn_NorInit(void)
{
    ASM_FUNC_TAG_LOG(SyIn_NorInit);

    tSI_NOR_TBL* pTable;
    U16          backupIdx, subIdx;

    pTable = gSysInfoMgrTable;

    pTable[0].dwMenAddr = (U32)&SYSINFO->all[0];
    for (backupIdx = 1; backupIdx < SYSINFO_NOR_TBL_CNT; backupIdx++)
    {
        for (subIdx = 0; subIdx < cSiNumberOfArea; subIdx++)
        {
            if (pTable[backupIdx].dwOPTag == SYSINFO->d.Header.d.SubHeader[subIdx].d.dwLabel)
            {
                pTable[backupIdx].dwMenAddr = pTable[0].dwMenAddr + SYSINFO->d.Header.d.SubHeader[subIdx].d.dwDataOffset;
            }
        }
    }
}

//-------------------------------------------------------------------
// Function     : static void SYSINFO_NOR_CRC_Init(void)
// Description  : Initial struct gSysInfoCRC
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
DRAM_CODE static U8 SyIn_NorCrcRead(void)
{
    ASM_FUNC_TAG_LOG(SyIn_NorCrcRead);

    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    MEM_CLR(&gSysInfoMgr.CRC, sizeof(tSI_CRC));
    HalSflash_Read(deviceId, (PVOID)(&gSysInfoMgr.CRC.dwCRCBuffer[0]), SFH_ADDR(CRC), (SYSINFO_NOR_TBL_CNT + 1) * SYSINFO_NOR_CRC32_SIZE, pSfDevices);
    if (gSysInfoMgr.CRC.dwCRCBuffer[0] == SI_TAG_CRC) return true;

    return false;
}

//-------------------------------------------------------------------
// Function     : static U8 SYSINFO_NOR_Synchronize(U32 dwOperateArea, U8 bDir)
// Description  : Write or Read SysInfo to NOR
// Input        : OperateArea, Dir
// return       : error or not
//-------------------------------------------------------------------
U8 SyIn_NorSynchronize(U8 bDir)
{
    if (bDir == SYSINFO_WRITE) SyIn_NorWrite();    // Write SysInfo to NOR
    else if (bDir == SYSINFO_READ)                            SyIn_NorRead();     // Read SysInfo to NOR
    else                                                      ASSERT(0);

    return SYSINFO_ERR_NON;
}


//-------------------------------------------------------------------
// Function     : static void SYSINFO_NOR_Write(U32 dwOperateArea, U8 bBackUpStatus)
// Description  : Write SysInfo to NOR
// Input        : OperateArea, bBackUpStatus
// return       : N/A
//-------------------------------------------------------------------
void SyIn_NorWrite(void)
{
    tSI_NOR_TBL* pTable;
    U32          flashAddr, size;
    U16          secCnt;
    S8           i;
    U8           retry;

    pTable      = gSysInfoMgrTable;
    i           = SYSINFO_SUBHEADER_CNT_NOR - 1;
    MEM_CLR(&gSysInfoMgr.CRC, sizeof(tSI_CRC));
    gSysInfoMgr.CRC.dwCRCBuffer[0] = SI_TAG_CRC;

    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    // Program Data at UpdateArea to NOR
    while (i >= 0)
    {
        //FillUp test Data//
        // Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] NOR Area|%3d Mem|0x%8x\n", i, pTable[i].dwMenAddr));
        //CRC//
        gSysInfoMgr.CRC.dwCRCBuffer[i+1] = CalcCrc32((PVOID)pTable[i].dwMenAddr, pTable[i].wSectorCnt * SFLASH_SIZE_SECTOR);

        size      = pTable[i].wSectorCnt * SFLASH_SIZE_SECTOR;
        secCnt    = ALIGN_CEIL(pTable[i].wSectorCnt * SFLASH_SIZE_SECTOR, SFLASH_SIZE_SECTOR) / (SFLASH_SIZE_SECTOR);
        flashAddr = pTable[i].wStartSector * SFLASH_SIZE_SECTOR;
        retry     = SYSINFO_NOR_PROG_RETRYCNT;
        Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] NOR Area|%d Mem|0x%08x Size|0x%08x Addr|0x%08x CRC|0x%08x\n", i, pTable[i].dwMenAddr, size, flashAddr, gSysInfoMgr.CRC.dwCRCBuffer[i+1]));

        while (retry--)
        {
            if(HalSflash_AutoEraseBlock(deviceId, flashAddr, (U32)secCnt, retry, cWaitForCompletion, pSfDevices) == cEcNoError)
            {
                if(HalSflash_Program(deviceId, (PVOID)pTable[i].dwMenAddr, flashAddr, size, pSfDevices) == cEcNoError)
                {
                    if(HalSflash_Compare(deviceId, (PVOID)pTable[i].dwMenAddr, flashAddr, size, pSfDevices) == cEcNoError) break;
                }
            }
        }
        i--;
    }

    // Program CRC to NOR
    retry = SYSINFO_NOR_PROG_RETRYCNT;
    while (retry--)
    {
        if(HalSflash_EraseSector(deviceId, SFH_SECTOR(CRC) * SFLASH_SIZE_SECTOR, SFH_SECTOR_CNT(CRC), retry, pSfDevices) == cEcNoError)
        {
            if(HalSflash_Program(deviceId, (PVOID)gSysInfoMgr.CRC.dwCRCBuffer, SFH_ADDR(CRC), SYSINFO_NOR_CRCTBL_SIZE, pSfDevices) == cEcNoError)
            {
                if (HalSflash_Compare(deviceId, (PVOID)gSysInfoMgr.CRC.dwCRCBuffer, SFH_ADDR(CRC), SYSINFO_NOR_CRCTBL_SIZE, pSfDevices) == cEcNoError)
                {
                    break;
                }
            }
        }
    }
}

//-------------------------------------------------------------------
// Function     : static U8 SyIn_NorRead(U32 dwOperateArea, U8 bBackUpStatus)
// Description  : Read SysInfo in NOR
// Input        : OperateArea, bBackUpStatus
// return       : N/A
//-------------------------------------------------------------------
static U8 SyIn_NorRead(void)
{

    ASM_FUNC_TAG_LOG(SyIn_NorRead);

    tSI_NOR_TBL* pTable;
    U32          dwCRC;
    U8           i, naSub;

    i      = 0;
    pTable = gSysInfoMgrTable;

    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    if (SyIn_NorCrcRead() == false) return SYSINFO_ERR_NOTEXIST;

    while (i <= SYSINFO_SUBHEADER_CNT_NOR - 1)
    {
        HalSflash_Read(deviceId, (void*)pTable[i].dwMenAddr, (pTable[i].wStartSector * SFLASH_SIZE_SECTOR), pTable[i].wSectorCnt * SFLASH_SIZE_SECTOR, pSfDevices);
        dwCRC = CalcCrc32((PVOID)pTable[i].dwMenAddr, pTable[i].wSectorCnt * SFLASH_SIZE_SECTOR);

        if (dwCRC != gSysInfoMgr.CRC.dwCRCBuffer[i+1])
        {
            if (i == 0) return SYSINFO_ERR_NOTEXIST;
            else
            {
                for (naSub = 0; naSub < cSiNumberOfArea; naSub++)
                {
                    if (SYSINFO->d.Header.d.SubHeader[naSub].d.dwValidTag == pTable[i].dwOPTag)
                    {
                        SYSINFO->d.Header.d.SubHeader[naSub].d.dwValidTag = 0;
                    }
                }
            }
        }
        else if (i == 0) //Header
        {
            SyIn_NorInit();
        }

        i++;
    }
    return SYSINFO_ERR_NON;
}

// #endif    // SYSINFO_MEDIA_OPERATION_NOR == TRUE

//-------------------------------------------------------------------
// Function     : static U16 SyIn_NandBankIdx(Pma_t paa, U16 die)
// Description  :
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
U16 SyIn_NandBankIdx(Paa_t paa, U16 die)
{
    U16 bankIdx, dieS;

    for (bankIdx = 0; bankIdx < gSysInfoMgr.bankMgr.bankInfo.bankTotalCnt; bankIdx++)
    {
        dieS = SI_GET_SDIE_BY_BANK(bankIdx);
        if (gSysInfoMgr.bankMgr.bankEntry[bankIdx].block  == paa.b.block)
        {
            if ((die >= dieS) && (die < (dieS + (SI_DPB * SYSINFO_NAND_COUNT_ACCUM))))
            {
                break;
            }
        }
    }
    return bankIdx;
}

//-------------------------------------------------------------------
// Function     : U16 SyIn_GetFreeBank(U16 trunkIdx)
// Description  :
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
U16 SyIn_GetFreeBank(U16 trunkIdx)
{
    U16 bankIdx;

    ASSERT(gSysInfoMgr.bitmapErase); // Check Resource gSysInfoMgr.bitmapErase

    bankIdx = SI_GET_IDX_BY_PAA_NEXT(gSysInfoMgr.progIdx[trunkIdx], gSysInfoMgr.progDie[trunkIdx]);
    while (!(SI_CHK_ERASEBMP(bankIdx))) //Pick already erase bank
    {
        bankIdx = gSysInfoMgr.bankMgr.bankEntry[bankIdx].next;
    }

    SI_CLR_ERASEBMP(bankIdx);

    // update gSysInfoMgr.readIdx[cSiTrunkBody] -> will reserve this bank in SyIn_PickHealthBank()
    if(trunkIdx == cSiTrunkBody)
    {
        gSysInfoMgr.readIdx[trunkIdx] = gSysInfoMgr.progIdx[trunkIdx];
        gSysInfoMgr.readDie[trunkIdx] = gSysInfoMgr.progDie[trunkIdx];
    }

    gSysInfoMgr.progIdx[trunkIdx].all     = 0;
    gSysInfoMgr.progIdx[trunkIdx].b.block = gSysInfoMgr.bankMgr.bankEntry[bankIdx].block;
    gSysInfoMgr.progDie[trunkIdx]         = SI_GET_SDIE_BY_BANK(bankIdx);
    gSysInfoMgr.progDie[trunkIdx]        += (SI_DPB - 1);// adjust to countdown way
    gSysInfoMgr.BankIdx[trunkIdx]         = bankIdx;

    SYIN_TL_BANK_INFO(tLogSiOpGetFreeBank, trunkIdx, bankIdx);

    if(trunkIdx == cSiTrunkBody)
    {
        BIT_SET(gSysInfoMgr.status, SI_S_GC_ACTIVATE); // TraceLogNote SysInfo Status
    }
    Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Trunk|%d New Bank|%d\n", trunkIdx, bankIdx)); // TraceLogNote Bank Info
    return bankIdx;
}

//-------------------------------------------------------------------
// Function     : static U16 SyIn_PickHealthBank(U16 bankIdx)
// Description  :
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
U16 SyIn_PickHealthBank(U16 bankIdx)
{
    U16 idx, cnt = 0;

    for (idx = 0; idx < gSysInfoMgr.bankMgr.bankInfo.bankTotalCnt; idx++)
    {
        if (gSysInfoMgr.badBank[idx]) cnt++;
    }

    ASSERT((gSysInfoMgr.bankMgr.bankInfo.bankTotalCnt - cnt) >= 6); // Per-Erase Plus two current header 3 + 2 = 5

    if (bankIdx == WORD_MASK) bankIdx = SyIn_NandBankIdx(gSysInfoMgr.progIdx[cSiTrunkMain], gSysInfoMgr.progDie[cSiTrunkMain]);

    do //pick health block and pre-erase
    {
        bankIdx = gSysInfoMgr.bankMgr.bankEntry[bankIdx].next;
    } while (gSysInfoMgr.badBank[bankIdx] == TRUE ||
             SI_CHK_ERASEBMP(bankIdx)             ||
             (bankIdx == SyIn_NandBankIdx(gSysInfoMgr.progIdx[cSiTrunkMain], gSysInfoMgr.progDie[cSiTrunkMain])) ||
             (bankIdx == SyIn_NandBankIdx(gSysInfoMgr.progIdx[cSiTrunkBody], gSysInfoMgr.progDie[cSiTrunkBody])) ||
             (bankIdx == SyIn_NandBankIdx(gSysInfoMgr.readIdx[cSiTrunkBody], gSysInfoMgr.readDie[cSiTrunkBody])));

    return bankIdx;
}

static U8 SyIn_BuildRu2BlockTable(void)
{
    ASM_FUNC_TAG_LOG(SyIn_BuildRu2BlockTable);

    U8  retryCnt = SYSINFO_NOR_PROG_RETRYCNT;
    U16 puId, ruId, plane, freeIdx, currIdx, BitCount, match, index;
    U32 error = cEcNoError, size, addrSrc, addrDest, sectorCnt;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    MEM_CLR(gRu2BlkTable, SYSINFO_RU2BLOCKTABLE_SIZE);
    // Build RU2BLOCK remap table
    for(puId = 0; puId < gNfInfo.numDie; puId++)
    {
        for(plane = 0; plane < gNfInfo.numPlane; plane++)
        {
            freeIdx = gNfInfo.numBlockLogical - 1;
            for(ruId = 0; ruId < SI_SLC_RU_PER_PU; ruId++)
            {

                // Test remaping, force remap
                // if ((ruId % 3 == 0) && (puId % 3 == 0) && (plane % 2 == 0))
                // {
                //     SI_CLR_PU_RU_PL_BMP(puId, ruId, plane);
                // }
                // ======================
                currIdx = SI_RU_2_BLOCK_IDX(puId, ruId, plane);
                gRu2BlkTable->d.rList[currIdx] = ruId;
                while(!SI_CHK_PU_RU_PL_VALID(puId, ruId, plane))
                {
                    if(SI_CHK_PU_RU_PL_VALID(puId, freeIdx, plane))
                    {
                        SI_SET_PU_RU_PL_BMP(puId, ruId, plane);
                        SI_CLR_PU_RU_PL_BMP(puId, freeIdx, plane);
                        gRu2BlkTable->d.rList[currIdx] = freeIdx;
                    }
                    if(freeIdx <= SI_SLC_RU_PER_PU)
                    {
                        // Remaping fail!
                        Debug_Log(cLogSysInfo, cLogError, ("[SI  ] Remap Fail Pu.Ru.Pl|%d.%d.%d\n", puId, ruId, plane)); // DebugDumpNote
                        ASSERT(0); // DebugDumpNote
                        break;
                    }
                    freeIdx--;
                }
            }
        }
    }

    // Select partition block
    currIdx  = SI_PARTITION_BLOCK_COUNT;
    BitCount = 1; // search block with least good plane
    while(currIdx)
    {
        for(ruId = gNfInfo.numBlockLogical-1; ruId > SI_SLC_RU_PER_PU; ruId--)
        {
            for(puId = 0; puId < gNfInfo.numDie; puId++)
            {
                if(currIdx)
                {
                    if(BIT_COUNT(SI_GET_PU_RU_BMP(puId, ruId)) == BitCount)
                    {
                        index = SI_PARTITION_BLOCK_COUNT - currIdx;
                        plane = FFS(SI_GET_PU_RU_BMP(puId, ruId));
                        SI_CLR_PU_RU_PL_BMP(puId, ruId, plane);

                        gRu2BlkTable->d.pList[index].die      = puId;
                        gRu2BlkTable->d.pList[index].plane    = plane;
                        gRu2BlkTable->d.pList[index].block    = ruId;
                        // TODO: Fill data type
                        // gRu2BlkTable->d.pList[index].datetype = ruId;
                        BitCount = 1;
                        match    = 1;
                        currIdx--;
                    }
                }
                else break;
            }
        }

        if (match) match = 0;
        else
        {
            if(BitCount == 4)
            {
                // Pop fail!
                Debug_Log(cLogSysInfo, cLogError, ("[SI  ] Remap Fail Pu.Ru.Pl|%d.%d.%d\n", puId, ruId, plane)); // DebugDumpNote
                ASSERT(0);
                break;
            }
            else BitCount++;
        }
    }
    size                     = SYSINFO_RU2BLOCKTABLE_SIZE - offsetof(tSI_RU2BLOCK_TABLE, d.rList);
    gRu2BlkTable->d.CRC      = CalcCrc32((uint8_t*)gRu2BlkTable->all + offsetof(tSI_RU2BLOCK_TABLE, d.rList), size);
    #if (!CHK_FW_TYPE(FW_AGING)) // let AG->Normal can do remap again.
    gRu2BlkTable->d.Tag      = SI_TAG_RU2BLOCKRMP;
    #endif
    Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] Ru2Block Tag.Crc|%x.%x Program:%x\n", gRu2BlkTable->d.Tag, gRu2BlkTable->d.CRC, error));

    // Program Ru2Blk Table to sflash
    size      = SYSINFO_RU2BLOCKTABLE_SIZE;
    addrDest  = SFH_ADDR(REMAP);
    sectorCnt = SFH_SECTOR_CNT(REMAP) / 2;
    while(retryCnt)
    {
        if((error = HalSflash_EraseSector(deviceId, addrDest, sectorCnt, SYSINFO_NOR_PROG_RETRYCNT, pSfDevices)) == cEcNoError)
        {
            Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] HalSflash_Erase 0x%08x sector=%d error=%X\n", addrDest, sectorCnt, error));
            if((error = HalSflash_Program(deviceId, (void*)gRu2BlkTable, addrDest, size, pSfDevices)) == cEcNoError)
            {
                Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] HalSflash_Program 0x%08x size=0x%X error=%X\n", addrDest, size, error));
                if ((error = HalSflash_Compare(deviceId, (void*)gRu2BlkTable, addrDest, size, pSfDevices)) == cEcNoError)
                {
                    Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] CmpPass\n"));
                    addrDest += (sectorCnt * SFLASH_SIZE_SECTOR);
                    retryCnt  = SYSINFO_NOR_PROG_RETRYCNT;
                    if(addrDest >= (SFH_ADDR(REMAP) + (SFH_SECTOR_CNT(REMAP) * SFLASH_SIZE_SECTOR))) break;
                }
                else
                {
                    Debug_Log(cLogSysInfo, cLogError, ("[SI  ] CmpFail|%8x_%8x_%8x\n", addrDest, gRu2BlkTable, size));
                    retryCnt--;
                }
            }
            else
            {
                Debug_Log(cLogSysInfo, cLogError, ("[SI  ] ProgramFail|%8x_%8x_%8x\n", addrDest, gRu2BlkTable, size));
                retryCnt--;
            }
        }
        else
        {
            Debug_Log(cLogSysInfo, cLogError, ("[SI  ] EraseFail|%8x_%8x\n", addrDest, sectorCnt));
            retryCnt--;
        }
    }
    Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Remap result|0x%08x\n", error));
    /// Debug Dump // DebugDumpNote??
    #if 0
    SyIn_DumpRu2BlockTable(0xB, 0, 0);
    SyIn_DumpPuRuPlBmp(0xB, 0, 0);
    #endif

    return error;
}

static U8 SyIn_RemapCheckValid(void)
{
    ASM_FUNC_TAG_LOG(SyIn_RemapCheckValid);

    uint8_t  valid = FALSE;
    uint32_t size, calCrc;
    // verify CRC
    if(gRu2BlkTable->d.Tag == SI_TAG_RU2BLOCKRMP)
    {
        size   = SYSINFO_RU2BLOCKTABLE_SIZE - offsetof(tSI_RU2BLOCK_TABLE, d.rList);
        calCrc = CalcCrc32((uint8_t*)gRu2BlkTable->all + offsetof(tSI_RU2BLOCK_TABLE, d.rList), size);
        if (calCrc == gRu2BlkTable->d.CRC)   valid = TRUE;
    }
    return valid;
}

static void SyIn_ClrRmp2PuRuPlBmp(void)
{
    ASM_FUNC_TAG_LOG(SyIn_ClrRmp2PuRuPlBmp);

    uint32_t puId, plane, ruId, currIdx, rmpId;

    // Re-build PuRuPlBmp from Remap table
    for(puId = 0; puId < gNfInfo.numDie; puId++)
    {
        for(plane = 0; plane < gNfInfo.numPlane; plane++)
        {
            for(ruId = 0; ruId < SI_SLC_RU_PER_PU; ruId++)
            {
                currIdx = SI_RU_2_BLOCK_IDX(puId, ruId, plane);
                rmpId   = gRu2BlkTable->d.rList[currIdx];
                if (rmpId != ruId)
                {
                    SI_SET_PU_RU_PL_BMP(puId, ruId, plane);
                    SI_CLR_PU_RU_PL_BMP(puId, rmpId, plane);
                }
            }
        }
    }

    // Re-build PuRuPlBmp from partition block table
    for(currIdx = 0; currIdx < SI_PARTITION_BLOCK_COUNT; currIdx++)
    {
        puId  = gRu2BlkTable->d.pList[currIdx].die;
        plane = gRu2BlkTable->d.pList[currIdx].plane;
        ruId  = gRu2BlkTable->d.pList[currIdx].block;
        SI_CLR_PU_RU_PL_BMP(puId, ruId, plane);
    }
}

//-------------------------------------------------------------------
// Function     : static void SyIn_EraseBuild(void)
// Description  :
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
static void SyIn_EraseBuild(void)
{
    ASM_FUNC_TAG_LOG(SyIn_EraseBuild);

    U16 bankIdx, healthCnt, selectBank, trunkIdx;
    U32 sectorStart, sectorCnt, error;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    gSysInfoMgr.bitmapErase   = 0;
    gSysInfoMgr.progIdx[cSiTrunkMain].all = 0;
    healthCnt                 = 0;
    selectBank                = WORD_MASK;

    // ============================================== //
    // Check IBB
    // Invalid :
    //   1. Erase NAND flash, build first PURUBMP
    //   2. Scan Defect
    //   3. Store Nor Backup
    // Valid :
    //   1. Copy to PuRuPlBmp
    // ============================================== //
    Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] SyIn_EraseBuild\n"));
    SyInLogPara_t cLogPara = {0};
    cLogPara.dw[0] = SYSINFO->d.Header.d.SubHeader[cSiAreaPList1].d.dwValidTag;
    cLogPara.dw[1] = SYSINFO->d.Header.d.SubHeader[cSiAreaPList2].d.dwValidTag;
    cLogPara.dw[2] = SYSINFO->d.Header.d.SubHeader[cSiAreaPuRuPlBmp].d.dwValidTag;
    cLogPara.dw[3] = gRu2BlkTable->d.Tag;
    cLogPara.dw[4] = gSysInfoMgr.status;
    SYIN_TL_COMMON_INFO(tLogSiComOpEraseBuild, 0, &cLogPara);

    if (!SI_CHECK_SUBHEADER(cSiAreaPList2))
    {
        if (!SI_CHECK_SUBHEADER(cSiAreaPList1))
        {
            SyIn_EraseAll();
            Dbg_ScanDefect();
            SyIn_NorWrite();
        }
        else
        {
            Debug_Log(cLogSysInfo, cLogWarning, ("[SI  ] PList1 IBB Valid\n"));
            MEM_COPY(&SYSINFO->d.PuRuPlBmp.all[0], &SYSINFO->d.PList1.all[0], sizeof(tSI_PAYLOAD_PURUPLBMP));
            MEM_COPY(&SYSINFO->d.PList2.all[0], &SYSINFO->d.PList1.all[0], sizeof(tSI_PAYLOAD_PURUPLBMP));
            SI_SET_SUBHEADER_VALID(cSiAreaPuRuPlBmp);
        }
    }
    else
    {
            Debug_Log(cLogSysInfo, cLogWarning, ("[SI  ] PList2 IBB Valid\n"));
            MEM_COPY(&SYSINFO->d.PuRuPlBmp.all[0], &SYSINFO->d.PList2.all[0], sizeof(tSI_PAYLOAD_PURUPLBMP));
            SI_SET_SUBHEADER_VALID(cSiAreaPuRuPlBmp);
    }

    // ============================================== //
    // Check Remap
    // Valid   : Clear SysInfo remap in PURUPLBmp
    // Invalid : Build Remap
    // ============================================== //
    if(SyIn_RemapCheckValid())
    {
        SyIn_ClrRmp2PuRuPlBmp();
    }
    else
    {
        Debug_Log(cLogSysInfo, cLogWarning, ("[SI  ] Remap Invalid\n"));
        SyIn_BuildRu2BlockTable();
    }

    // Erase Sysinfo all Bank
    BIT_SET(gSysInfoMgr.status, SI_S_ESB);
    for (bankIdx = 0; bankIdx < gSysInfoMgr.bankMgr.bankInfo.bankTotalCnt; bankIdx++)
    {
        BIT_CLR(gSysInfoMgr.status, SI_S_ERASE_DONE);
        BIT_CLR(gSysInfoMgr.status, SI_S_ERASE_FAIL);
        BIT_SET(gSysInfoMgr.status, SI_S_ERASE);
        gSysInfoMgr.eraseBank = bankIdx;
        gSysInfoMgr.eraseFlow = 0;
        gSysInfoMgr.eraseDone = 0;
        while (gSysInfoMgr.eraseFlow != (SI_DPB * SYSINFO_NAND_COUNT_ACCUM))
        {
            SyIn_NandErase(gSysInfoMgr.eraseBank, FALSE);
        }
        SyIn_ReqWait(TRUE);
    }
    BIT_CLR(gSysInfoMgr.status, SI_S_ESB);

    // Initial Bank information
    // MEM_CLR(&gSysInfoMgr.badBank, SI_NAND_MAX_BANK);
    for (bankIdx = 0; bankIdx < gSysInfoMgr.bankMgr.bankInfo.bankTotalCnt; bankIdx++)
    {
        SI_SET_ERASEBMP(bankIdx);
        if (gSysInfoMgr.badBank[bankIdx] != TRUE)
        {
            if (selectBank == WORD_MASK) selectBank = bankIdx;
            healthCnt++;
        }
    }

    MEM_CLR(&cLogPara, sizeof(SyInLogPara_t));
    cLogPara.dw[0] = selectBank;
    cLogPara.dw[1] = healthCnt;
    cLogPara.dw[2] = gSysInfoMgr.bitmapErase;
    SYIN_TL_COMMON_INFO(tLogSiComOpEraseBuild, 1, &cLogPara);

    if (healthCnt == 0 || selectBank == WORD_MASK)
    {
        Debug_Log(cLogSysInfo, cLogError, ("[SI  ] No Health Bank\n")); // DebugDumpNote
        ASSERT(0);
    }

    MEM_COPY(&SYSINFO->d.MiscData.d.InfoMgr.d.SIBadBank, &gSysInfoMgr.badBank, SI_NAND_MAX_BANK);
    SYSINFO->d.Header.d.SubHeader[cSiAreaMiscData].d.dwValidTag = SI_TAG_MISC;

    gSysInfoMgr.progIdx[cSiTrunkMain].b.block = gSysInfoMgr.bankMgr.bankEntry[selectBank].block;
    gSysInfoMgr.progDie[cSiTrunkMain]         = LEH_TO_DIE(gSysInfoMgr.bankMgr.bankEntry[selectBank].lun, gSysInfoMgr.bankMgr.bankEntry[selectBank].ce, gSysInfoMgr.bankMgr.bankEntry[selectBank].ch);
    gSysInfoMgr.progDie[cSiTrunkMain]        += SI_DPB - 1;
    SI_CLR_ERASEBMP(selectBank);

    Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] Main Bank|%d\n", selectBank)); // TraceLogNote Bank Info

    SYIN_TL_BANK_INFO(tLogSiOpGetFreeBank, cSiTrunkMain, selectBank);

    SyIn_GetFreeBank(cSiTrunkBody);

    for (trunkIdx = cSiTrunkMain; trunkIdx < cSiNumberOfTrunk; trunkIdx++)
    {
        gSysInfoMgr.readIdx[trunkIdx].all = 0;
    }

    //SFlash QuickSearch
    #if SI_QUICKSEARCH == TRUE
    sectorStart = SFH_SECTOR(QUICK_IDX);
    sectorCnt   = SFH_SECTOR_CNT(QUICK_IDX);

    error = HalSflash_EraseSector(deviceId, SFH_ADDR(QUICK_IDX), SFH_SECTOR_CNT(QUICK_IDX), SYSINFO_NOR_PROG_RETRYCNT, pSfDevices);
    if(error) Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] QI Erase Fail\n"));
    gSysInfoMgr.history[cSiTrunkMain]        = 0;
    gSysInfoMgr.quickIdx[cSiTrunkMain]       = 0;
    gSysInfoMgr.eraseBmpSector[cSiTrunkMain] = 0;
    gSysInfoMgr.quickSector[cSiTrunkMain]    = sectorCnt - 1;
    SyIn_NorQIerase(cSiTrunkMain, sectorStart, sectorCnt, deviceId, pSfDevices);
    #endif

    MEM_CLR(&cLogPara, sizeof(SyInLogPara_t));
    cLogPara.dw[0] = gSysInfoMgr.history[cSiTrunkMain];
    cLogPara.dw[1] = gSysInfoMgr.quickIdx[cSiTrunkMain];
    cLogPara.dw[2] = gSysInfoMgr.eraseBmpSector[cSiTrunkMain];
    cLogPara.dw[3] = gSysInfoMgr.quickSector[cSiTrunkMain];
    cLogPara.dw[4] = gSysInfoMgr.d.SIHistory_L;
    SYIN_TL_COMMON_INFO(tLogSiComOpEraseBuild, 2, &cLogPara);

    Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] ErasebuildDone\n"));
    gSysInfoMgr.d.SIHistory_L = 1;
}


//-------------------------------------------------------------------
// Function     : static void SyIn_EraseBuild(void)
// Description  :
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
static void SyIn_EraseBmpInit(void)
{
    U16 idx;
    #if (PLP_SERVICE_TEST)
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    #endif

    // ASM_FUNC_TAG_LOG(SyIn_EraseBmpInit);

    if (gSysInfoMgr.readIdx[cSiTrunkMain].all != DWORD_MASK)
    {
        gSysInfoMgr.bitmapErase = 0;
        for (idx = 0; idx < SI_ERASE_CNT; idx++)
        {
            SyIn_NandEraseInit(FALSE);
            while (gSysInfoMgr.eraseFlow != (SI_DPB * SYSINFO_NAND_COUNT_ACCUM))
            {
                SyIn_NandErase(gSysInfoMgr.eraseBank, FALSE);
            }
            SyIn_ReqWait(TRUE);
        }
    }
    #if (PLP_SERVICE_TEST)
    // Init eraseBmpSector
    Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Init ErBmp |%x\n", gSysInfoMgr.eraseBmpSector[cSiTrunkMain]));
    while(BIT_COUNT(gSysInfoMgr.eraseBmpSector[cSiTrunkMain]) < SYSINFO_NOR_ERASE_CNT)
    {
         SyIn_NorQIerase(cSiTrunkMain, SFH_SECTOR(QUICK_IDX), SFH_SECTOR_CNT(QUICK_IDX), deviceId, pSfDevices);
    }
    Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Init ErBmp end|%x\n", gSysInfoMgr.eraseBmpSector[cSiTrunkMain]));

    SyInLogPara_t cLogPara = {0};
    cLogPara.dw[0] = gSysInfoMgr.bitmapErase;
    cLogPara.dw[1] = gSysInfoMgr.eraseBmpSector[cSiTrunkMain];
    cLogPara.dw[2] = U64_TO_U32_L(gSysInfoMgr.history[cSiTrunkMain]);
    cLogPara.dw[3] = U64_TO_U32_H(gSysInfoMgr.history[cSiTrunkMain]);
    cLogPara.dw[4] = gSysInfoMgr.status;
    SYIN_TL_COMMON_INFO(tLogSiComOpEraseBmpInit, 0, &cLogPara);
#endif

    if (gSysInfoMgr.status & SI_S_OVERWRITE_RISK)
    {
        Debug_Log(cLogSysInfo, cLogWarning, ("[SI  ] OVERWRITE_RISK\n"));
        BIT_SET(gSysInfoMgr.status, SI_S_MOVE); // TraceLogNote SysInfo Status

        SyIn_NandFullWrite(SI_AREA_MASK_ALL, FALSE, NULL);
        BIT_CLR(gSysInfoMgr.status, SI_S_OVERWRITE_RISK);
    }
    Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] SyIn_EraseBmpInit\n"));
}

// #if SYSINFO_MEDIA_OPERATION_NAND == TRUE
// #if SI_QUICKSEARCH == TRUE
//-------------------------------------------------------------------
// Description  : erase quick iindex sector
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
void SyIn_NorQIerase(U16 trunkIdx, U16 sectorStart, U16 sectorCnt, SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    Error_t error = cEcNoError;
    U16     eraseSector = gSysInfoMgr.quickSector[trunkIdx];
    U8      retry = sectorCnt;

    while (retry > 0)
    {
        // Erase next sector
        do
        {
            eraseSector = SI_GET_NEXT_IDX(eraseSector, sectorCnt);
        } while ((gSysInfoMgr.eraseBmpSector[trunkIdx] & BIT(eraseSector)) || (gSysInfoMgr.quickSector[trunkIdx] == eraseSector));


        error = HalSflash_EraseSector(deviceId, (sectorStart + eraseSector) * SFLASH_SIZE_SECTOR, 1, SYSINFO_NOR_PROG_RETRYCNT, pSfDevices);
        if (error == cEcNoError)
        {
            BIT_SET(gSysInfoMgr.eraseBmpSector[trunkIdx], BIT(eraseSector));
            break;
        }
        else
        {
            retry--;
        }
    }
}

//-------------------------------------------------------------------
// Description  : get already erase sector
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
static void SyIn_GetFreeSector(U16 trunkIdx, SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    ASM_FUNC_TAG_LOG(SyIn_GetFreeSector);

    Error_t error       = cEcNoError;
    U32     sectorStart = SFH_SECTOR(QUICK_IDX);
    U32     sectorCnt   = SFH_SECTOR_CNT(QUICK_IDX);
    U8      retry       = sectorCnt;

    ASSERT(gSysInfoMgr.eraseBmpSector[trunkIdx]);

    while (retry > 0)
    {
        gSysInfoMgr.history[trunkIdx]++;

        while (!(gSysInfoMgr.eraseBmpSector[trunkIdx] & BIT(gSysInfoMgr.quickSector[trunkIdx]))) //Pick already erase sector
        {
            gSysInfoMgr.quickSector[trunkIdx] = SI_GET_NEXT_IDX(gSysInfoMgr.quickSector[trunkIdx], sectorCnt);
        }

        error = HalSflash_Program(deviceId, (PVOID)&gSysInfoMgr.history[trunkIdx], ((sectorStart + gSysInfoMgr.quickSector[trunkIdx]) * SFLASH_SIZE_SECTOR), sizeof(U64), pSfDevices);
        if (error == cEcNoError)
        {
            BIT_CLR(gSysInfoMgr.eraseBmpSector[trunkIdx], BIT(gSysInfoMgr.quickSector[trunkIdx]));
            gSysInfoMgr.quickIdx[trunkIdx] = SI_MS_NAND_QS_SIZE_DATA;
            break;
        }
        else
        {
            Debug_Log(cLogSysInfo, cLogError, ("[SI  ] SyIn_GetFreeSector program error\n"));
            SyIn_NorQIerase(trunkIdx, sectorStart, sectorCnt, deviceId, pSfDevices);
            retry--;
        }
    }
}

//-------------------------------------------------------------------
// Description  : Program Quick Index
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
void SyIn_NorQIwrite(Paa_t QuickIdx, U16 trunkIdx, U16 sectorStart, U16 sectorCnt, U16 qiDie, SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices)
{
    tSI_MS_NAND_QS_IDX  idx;
    U32                 flashAddr;
    U8                  retry;

    idx.qiPaa  = QuickIdx;
    idx.qiDie  = qiDie;
    idx.tag    = (trunkIdx == cSiTrunkMain) ? SI_QS_TAG_HEAD : SI_QS_TAG_BODY;
    retry      = SYSINFO_NOR_PROG_RETRYCNT;

    if(trunkIdx == cSiTrunkBody) ASSERT(0);
    do
    {
        if (BIT_COUNT(gSysInfoMgr.eraseBmpSector[trunkIdx]) < SYSINFO_NOR_ERASE_CNT && (PLP_CHECK_STATUS(PLP_CHARGE))) //&& PLP_GET_STATUS()
        {
            SyIn_NorQIerase(trunkIdx, sectorStart, sectorCnt, deviceId, pSfDevices);
        }

        if (gSysInfoMgr.quickIdx[trunkIdx] == SFLASH_SIZE_SECTOR || gSysInfoMgr.quickIdx[trunkIdx] == 0)
        {
            SyIn_GetFreeSector(trunkIdx, deviceId, pSfDevices);
        }

        flashAddr = gSysInfoMgr.quickIdx[trunkIdx] + ((sectorStart + gSysInfoMgr.quickSector[trunkIdx]) * SFLASH_SIZE_SECTOR);
        gSysInfoMgr.quickIdx[trunkIdx] += SI_MS_NAND_QS_SIZE_DATA;

        if (HalSflash_Program(deviceId, (PVOID)&idx, flashAddr, SI_MS_NAND_QS_SIZE_DATA, pSfDevices) == cEcNoError)
        {
            if (HalSflash_Compare(deviceId, (PVOID)&idx, flashAddr, SI_MS_NAND_QS_SIZE_DATA, pSfDevices) == cEcNoError) break;
        }
        else
        {
            #if (DEBUGDUMP_ENABLE == ENABLE)
                DebugDump_Trigger(MAIN_STOP_ROOTINFO_WRITE_ERROR, 0, 0, __FILE__, __LINE__);
            #endif
        }
    } while (retry--);
}

// #endif    // SI_QUICKSEARCH == TRUE

//-------------------------------------------------------------------
// Function     : static void SyIn_PaaCreate(U32 dwOperateArea_nand)
// Description  :
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
void SyIn_PaaCreate(Paa_t paaStart, uint32_t rid)
{
    U32     paaIdx = 0, currIdx;
    U16     puId, ruId;
    U8      plane = 0;

    // start paa handle
    ruId = paaStart.b.block;
    puId = LEH_TO_DIE(paaStart.b.lun, paaStart.b.ce, paaStart.b.ch);
    while (paaIdx < (SI_PAA_PER_DIE / SI_PAA_PER_PL))
    {
        paaStart.b.plane = plane;

        // Remaping
        currIdx = SI_RU_2_BLOCK_IDX(puId, ruId, plane);
        paaStart.b.block = gRu2BlkTable->d.rList[currIdx];

        gFioPaaBuf[rid + paaIdx].all = paaStart.all;
        if (++plane == gNfInfo.numPlane) break;
        paaIdx++;
    }
}
uint32_t SyIn_DramUnlock(uint32_t operateArea, uint32_t identifier)
{
    uint32_t result = SYSINFO_ERR_NON;
    uint8_t  lockIndex, lockCnt;

    lockIndex = SI_GET_LOCK_INDEX(identifier);
    lockCnt   = SI_GET_LOCK_CNT(identifier);
    if((gSysInfoMgr.lockIdentifier[lockIndex] == identifier) &&
       ((operateArea & gSysInfoMgr.lockAreaMask) == 0) && (lockCnt == BIT_COUNT(operateArea)))
    {
        #if (SYSINFO_LOCK_WRITEQUEUING == TRUE)
        operateArea = ((operateArea & SI_AREA_MASK_MAIN) != 0) ? (operateArea | SI_AREA_MASK_MAIN) : operateArea;
        operateArea = ((operateArea & SI_AREA_MASK_PLIST) != 0) ? (operateArea | SI_AREA_MASK_PLIST) : operateArea;
        #endif
        gSysInfoMgr.lockAreaMask             |= operateArea;
        gSysInfoMgr.lockIdentifier[lockIndex] = DWORD_MASK;
    }
    else
    {
        // gSysInfoMgr.lockAreaMask |= SI_AREA_MASK_ALL;
        Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Dram Unlock Error Area[%08x] Mask[%08x] ID:%X_%X CNT:%X_%X\n",
        operateArea,
        gSysInfoMgr.lockAreaMask,
        gSysInfoMgr.lockIdentifier[lockIndex],
        identifier,
        lockCnt,
        BIT_COUNT(operateArea)));

        result = SYSINFO_ERR_DRAM_LOCK;
    }

    SyInLogPara_t cLogPara = {0};
    cLogPara.dw[0] = operateArea;
    cLogPara.dw[1] = gSysInfoMgr.lockAreaMask;
    cLogPara.dw[2] = identifier;
    cLogPara.dw[3] = gSysInfoMgr.lockIdentifier[lockIndex];
    cLogPara.dw[4] = result;
    SYIN_TL_COMMON_INFO(tLogSiComOpLock, SI_AREA_UNLOCK, &cLogPara);

    if(result == SYSINFO_ERR_NON)
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Unlock Area[%08x] Mask[%08x]\n", operateArea, gSysInfoMgr.lockAreaMask)); // TraceLogNote SysInfo Status
    }
    else
    {
        Debug_Log(cLogSysInfo, cLogError, ("[SI  ] Wrong Dram Unlock Area[%08x] Mask[%08x] CpuId.Cnt.Rand.lockIdx|%d.%d LockId|%08x\n",  // TraceLogNote
            operateArea, gSysInfoMgr.lockAreaMask, SI_GET_LOCK_CPU(identifier), lockCnt, SI_GET_LOCK_RAND(identifier), lockIndex, identifier));
    }
    return result;
}

uint32_t SyIn_GetNandLockArea(uint32_t operateArea)
{
    uint32_t lockArea = operateArea;

    if(operateArea & SI_AREA_MASK_PLIST)
        lockArea |= SI_AREA_MASK_PLIST;

    return (lockArea | SI_AREA_MASK_MAIN);
}

uint32_t SyIn_DramLock(SiMsgReq_t* siReq, uint8_t flag)
{
    MsgSI_t *pMsg;
    uint32_t result = SYSINFO_ERR_NON;
    uint32_t waitLockMask = DWORD_MASK;
    uint8_t  lockIndex;
    uint32_t operateArea, WaitCnt;

    WaitCnt     = LutMsg_FastPeek(FMSG_POOL_WAIT_SI);
    operateArea = siReq->area; // TraceLogNote
    lockIndex   = gSysInfoMgr.lockIdnext;
    if(flag & SI_DRAMLOCK_CHKWAITMSG)
    {
        while(WaitCnt > 0)
        {
            pMsg = (MsgSI_t*)LutMsg_PopHead(FMSG_POOL_WAIT_SI);
            if(pMsg->siReq.op == SYSINFO_WRITE)
            {
                waitLockMask &= ~(SyIn_GetNandLockArea(pMsg->siReq.area)); // TraceLogNote need record mask SysInfo Status
            }
            else if(pMsg->siReq.op == SYSINFO_DDR_LOCK)
            {
                //Debug_Log(cLogSysInfo, cLogWarning, ("[SI] wait mask:%x area:%x 0\n", waitLockMask, pMsg->siReq.area));
                waitLockMask &= ~(pMsg->siReq.area);
            }
            LutMsg_PushTail(FMSG_POOL_WAIT_SI, (LutMsg_t*)pMsg);
            WaitCnt--;
        }
    }
    //Debug_Log(cLogSysInfo, cLogWarning, ("[SI] wait mask:%x_%x area:%x_%x 1\n", gSysInfoMgr.lockAreaMask, waitLockMask, pMsg->siReq.area, operateArea));
    if(((gSysInfoMgr.lockAreaMask & waitLockMask) & operateArea) == operateArea)
    {
        if((flag & SI_DRAMLOCK_DUMMYLOCK) == 0)
        {
            gSysInfoMgr.lockIdentifier[lockIndex] = siReq->identifier = SI_GEN_LOCK_ID(siReq->outCpuFunc, BIT_COUNT(operateArea), lockIndex);
            #if (SYSINFO_LOCK_WRITEQUEUING == TRUE)
            operateArea = ((operateArea & SI_AREA_MASK_MAIN) != 0) ? (operateArea | SI_AREA_MASK_MAIN) : operateArea;
            operateArea = ((operateArea & SI_AREA_MASK_PLIST) != 0) ? (operateArea | SI_AREA_MASK_PLIST) : operateArea;
            #endif
            gSysInfoMgr.lockAreaMask &= ~(operateArea);
            if(++gSysInfoMgr.lockIdnext == SYSINFO_NAND_AREA_MAX_NUM) gSysInfoMgr.lockIdnext = 0;
            Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Lock area.Mask|%08x.%08x IDX[%d]ID|%x\n", operateArea, gSysInfoMgr.lockAreaMask, lockIndex, gSysInfoMgr.lockIdentifier[lockIndex])); // TraceLogNote SysInfo Status

            SyInLogPara_t cLogPara = {0};
            cLogPara.dw[0] = operateArea;
            cLogPara.dw[1] = gSysInfoMgr.lockAreaMask;
            cLogPara.dw[2] = lockIndex;
            cLogPara.dw[3] = gSysInfoMgr.lockIdentifier[lockIndex];
            cLogPara.dw[4] = waitLockMask;
            SYIN_TL_COMMON_INFO(tLogSiComOpLock, SI_AREA_LOCK, &cLogPara);
        }
    }
    else
    {
        result = SYSINFO_ERR_DRAM_LOCK;
    }

    return result;
}
//-------------------------------------------------------------------
/**
    SysInfo Write Initialization
**/
//-------------------------------------------------------------------
void SyIn_NandWriteInit(U32 area, U8 force, MsgSI_t* pMsg)
{
    U8  nandIdx, trunkIdx;
    U32 pageCount = 0;

    if (((gSysInfoMgr.status & SI_S_WRITE) == FALSE) || force)
    {
        gSysInfoMgr.opAreaNand   = 0;
        gSysInfoMgr.areaNandIdx  = 0;
        gSysInfoMgr.dataStep     = 0;
        gSysInfoMgr.doneJob      = 0;
        gSysInfoMgr.numJob       = 0;
        gSysInfoMgr.status      |= SI_S_WRITE;
        gSysInfoMgr.d.SIHistory_L++;
        if (pMsg) pMsg->siReq.status = cMsgExecuted;

        for(nandIdx = cSiNandAreaMainIdx + 1; nandIdx < cSiNandAreaCount; nandIdx++)
        {
            if ((area & nandSync[nandIdx].nandTblMask) || (gSysInfoMgr.status & SI_S_MOVE))
            {
                gSysInfoMgr.opAreaNand |= nandSync[nandIdx].nandArea;
                pageCount += gSysInfoNandTable[nandIdx].dwPageCnt;
            }
        }
        gSysInfoMgr.opAreaNand |= SYSINFO_NAND_AREA_MAIN;

        // Check Bank Free Size
        for (trunkIdx = 0; trunkIdx < cSiNumberOfTrunk; trunkIdx++)
        {
            U32 count = (trunkIdx == cSiTrunkMain) ? (gSysInfoNandTable[cSiTrunkMain].dwPageCnt / gNfInfo.numPlane) : (pageCount / gNfInfo.numPlane);

            if (((count / SI_DPB) > (gNfInfo.numWl - gSysInfoMgr.progIdx[trunkIdx].b.page)) || (gSysInfoMgr.status & SI_S_MOVE))
            {
                SyIn_GetFreeBank(trunkIdx);
            }
        }
        BIT_CLR(gSysInfoMgr.status, SI_S_MOVE);

        // Check Sysinfo Gc Enable Flag
        if ((gSysInfoMgr.status & SI_S_GC_ACTIVATE) && ((~gSysInfoMgr.opAreaNand) & SYSINFO_NAND_AREA_MASK_ALL))
        {
            SYSINFO->d.MiscData.d.InfoMgr.d.SIGcEnable   = SI_GC_ENABLE;
            SYSINFO->d.MiscData.d.InfoMgr.d.SIGcAreaMask = 0;
            for(nandIdx = cSiNandAreaMainIdx + 1; nandIdx < cSiNandAreaCount; nandIdx++)
            {
                if (!(gSysInfoMgr.opAreaNand & nandSync[nandIdx].nandArea))
                {
                    SYSINFO->d.MiscData.d.InfoMgr.d.SIGcAreaMask |= nandSync[nandIdx].nandTblMask;
                }
            }
            Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] GC Area.Msg.Ebm.s|0x%X.0x%X.0x%X.0x%X\n",
                    SYSINFO->d.MiscData.d.InfoMgr.d.SIGcAreaMask, pMsg, gSysInfoMgr.bitmapErase, gSysInfoMgr.status));
        }
        else
        {
            BIT_CLR(gSysInfoMgr.status, SI_S_GC_ACTIVATE);
            SYSINFO->d.MiscData.d.InfoMgr.d.SIGcEnable   = DWORD_MASK;
            SYSINFO->d.MiscData.d.InfoMgr.d.SIGcAreaMask = 0;
        }
        #if SYSINFO_MUTE_LOG != TRUE
        Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] Area.Nand.Fc.Ds.Msg.Ebm.s|0x%X.0x%X.%d.0x%X.0x%X.0x%X\n",
                area, gSysInfoMgr.opAreaNand, force, pMsg, gSysInfoMgr.bitmapErase, gSysInfoMgr.status));
        #endif
    }
}


uint32_t SyIn_NandPreWrite(uint32_t area)
{
    uint32_t nandIdx;

    if ((gSysInfoMgr.dataStep == 0) && (gSysInfoMgr.numJob == gSysInfoMgr.doneJob))
    {
        nandIdx = LOG2(area);
        if (nandIdx != DWORD_MASK)
        {
            BIT_CLR(gSysInfoMgr.opAreaNand, BIT(nandIdx));
            if (nandIdx == cSiNandAreaMainIdx)
            {
                // Sync misc
                MEM_COPY(&SYSINFO->d.MiscData.d.InfoMgr.d.SIHistory_L, &gSysInfoMgr.d.SIHistory_L, sizeof(tSI_MISC_HISTORY));
                // Dump Misc
                #if SYSINFO_MUTE_LOG != TRUE
                uint8_t idx;
                Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] HS|%X_%X:\n",
                    U64_TO_U32_H(SYSINFO->d.MiscData.d.InfoMgr.d.SIHistory_L),
                    U64_TO_U32_L(SYSINFO->d.MiscData.d.InfoMgr.d.SIHistory_L)));
                for (idx = 0; idx < cSiNumberOfTrunk; idx++)
                {
                    Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] QSPAA[%d][0x%x] Die|%d ch.ce.lu.pl|%d.%d.%d.%d blk.page|%d.%d\n",
                                 idx, gSysInfoMgr.d.QSPAANext[idx].all, LEH_TO_DIE(gSysInfoMgr.d.QSPAANext[idx].b.lun, gSysInfoMgr.d.QSPAANext[idx].b.ce, gSysInfoMgr.d.QSPAANext[idx].b.ch),
                                 gSysInfoMgr.d.QSPAANext[idx].b.ch, gSysInfoMgr.d.QSPAANext[idx].b.ce, gSysInfoMgr.d.QSPAANext[idx].b.lun, gSysInfoMgr.d.QSPAANext[idx].b.plane,
                                 gSysInfoMgr.d.QSPAANext[idx].b.block, gSysInfoMgr.d.QSPAANext[idx].b.page));
                }
                for (idx = 0; idx < cSiNandAreaCount; idx++)
                {
                    Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] Body[%d] PAA|0x%x Die|%d Blk|%d Ch.Ce.Lun|%d.%d.%d Page|%d\n",
                             idx, gSysInfoMgr.d.BodyRec[idx].all, LEH_TO_DIE(gSysInfoMgr.d.BodyRec[idx].b.lun, gSysInfoMgr.d.BodyRec[idx].b.ce, gSysInfoMgr.d.BodyRec[idx].b.ch),
                             gSysInfoMgr.d.BodyRec[idx].b.block, gSysInfoMgr.d.BodyRec[idx].b.ch, gSysInfoMgr.d.BodyRec[idx].b.ce, gSysInfoMgr.d.BodyRec[idx].b.lun,
                             gSysInfoMgr.d.BodyRec[idx].b.page));
                }
                #endif
            }
            gSysInfoMgr.areaNandIdx = nandIdx;
            gSysInfoMgr.dataStep    = gSysInfoNandTable[nandIdx].dwPageCnt * SYSINFO_NAND_COUNT_ACCUM / gNfInfo.numPlane;
            gSysInfoMgr.numJob      = gSysInfoNandTable[nandIdx].dwPageCnt * SYSINFO_NAND_COUNT_ACCUM / gNfInfo.numPlane;
            gSysInfoMgr.doneJob     = 0;
        }
        #if SYSINFO_MUTE_LOG != TRUE
        Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] PreWr Nandarea|0x%x PickNandIdx|%d opAreaNand|0x%x, dataStep|%d\n",
                                         area, nandIdx, gSysInfoMgr.opAreaNand, gSysInfoMgr.dataStep));
        #endif
    }

    // Job Limit
    if ((gSysInfoMgr.numJob - gSysInfoMgr.dataStep - gSysInfoMgr.doneJob) < SI_JOB_LIMIT)
    {
        return gSysInfoMgr.dataStep;
    }
    else
    {
        return 0;
    }

}
//-------------------------------------------------------------------
// Function     : static void SyIn_NandFullWrite(void)
// Description  : Sysinfo Verification
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
void SyIn_NandFullWrite(U32 dwOperateArea_nand, U8 busyHit, MsgSI_t* pMsg)
{
    if (busyHit == FALSE) SyIn_NandWriteInit(dwOperateArea_nand, TRUE, pMsg);

    while (gSysInfoMgr.opAreaNand || gSysInfoMgr.dataStep)
    {
        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE])
        {
            if (gSysInfoMgr.status & SI_S_WRITE_FAIL)
            {
                uint32_t area;
                if (gSysInfoMgr.areaNandIdx == cSiNandAreaMainIdx)
                {
                    area = SI_AREA_MASK_MAIN;
                    SyIn_GetFreeBank(cSiTrunkMain);
                }
                else
                {
                    area = SI_AREA_MASK_BODY;
                    SyIn_GetFreeBank(cSiTrunkBody);
                }
                BIT_CLR(gSysInfoMgr.status, SI_S_WRITE_FAIL);
                SyIn_NandWriteInit(area, TRUE, pMsg);
            }

            if (BIT_COUNT(gSysInfoMgr.bitmapErase) < SI_ERASE_CNT)
            {
                SyIn_NandEraseInit(FALSE);

                while (gSysInfoMgr.eraseFlow != (SI_DPB * SYSINFO_NAND_COUNT_ACCUM))
                {
                    SyIn_NandErase(gSysInfoMgr.eraseBank, FALSE);
                }
                SyIn_ReqWait(TRUE);
            }

            if (SyIn_NandPreWrite(gSysInfoMgr.opAreaNand))
            {
                SyIn_NandPageWrite(pMsg);
            }
            else
            {
                SyIn_ReqWait(TRUE);
            }
        }
        else SyIn_ReqWait(TRUE);
    }
    SyIn_ReqWait(TRUE);
    BIT_CLR(gSysInfoMgr.status, SI_S_WRITE);
}

//-----------------------------------------------------------------------------
/**
    Process SysInfo Write 1 page(die level)
**/
//-----------------------------------------------------------------------------
void SyIn_NandPageWrite(MsgSI_t* pMsg)
{
    U32        sorce, dest, size, waitPool;
    U16        backup, idx, header, die;
    uint32_t   result;
    FioReq_t  *pReq;
    Aux_t     *pAux;

    gSysInfoMgr.dataStep--;
    backup = gSysInfoMgr.dataStep % SYSINFO_NAND_COUNT_ACCUM;
    header = (gSysInfoMgr.areaNandIdx == cSiNandAreaMainIdx) ? cSiTrunkMain : cSiTrunkBody;
    die    = gSysInfoMgr.progDie[header] + (SYSINFO_NAND_BANK_BACKUP_SHIFT * backup);
    //Req//
    pReq                          = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pReq->pMsgHost                = NULL;
    pReq->reqHdr.op                  = cReqMediaWriteSlc;
    pReq->reqHdr.cpuId               = _CPU_FUNC_;

    pReq->sq.css                  = BE_REQ_SI;
    pReq->sq.flag                 = FIO_F_NO_MKERR;
    pReq->sq.paaCnt               = SI_PAA_PER_DIE;
    pReq->reqHdr.auFmt                = cMediaAuFmtE2e4KBAux;
    pReq->reqHdr.die                  = die;

    pReq->sq.cmdIdx               = header; // Temporary record

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    pReq->sq.raidCmd = 0;//RAID_CMD_NON;
    #endif
    gSysInfoMgr.progIdx[header].b.ch    = DIE_TO_CH(die);
    gSysInfoMgr.progIdx[header].b.ce    = DIE_TO_CE(die);
    gSysInfoMgr.progIdx[header].b.lun   = DIE_TO_LN(die);

    SyIn_PaaCreate(gSysInfoMgr.progIdx[header], FIO_GET_BUF_IDX(pReq->reqHdr.rid));
    pReq->sq.paaAddr = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)];

    if (backup == FALSE)
    {
        gSysInfoMgr.progIdx[header].b.page += (gSysInfoMgr.dataStep % (SYSINFO_NAND_COUNT_ACCUM * SI_DPB)) ? 0 : 1;//SLC
        // Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] DataStep|%d DPB|%d result|%d\n", gSysInfoMgr.dataStep, (SYSINFO_NAND_COUNT_ACCUM * SI_DPB), (gSysInfoMgr.dataStep % (SYSINFO_NAND_COUNT_ACCUM * SI_DPB))));
        if (SI_GET_SDIE_BY_BANK(SyIn_NandBankIdx(gSysInfoMgr.progIdx[header], gSysInfoMgr.progDie[header])) == gSysInfoMgr.progDie[header])
        {
            gSysInfoMgr.progDie[header] += SI_DPB;
        }
        gSysInfoMgr.progDie[header]--;
    }

    if (gSysInfoMgr.dataStep == 0)
    {
        Paa_t currPaa;
        currPaa.all                 = gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)].all;
        currPaa.b.block             = gSysInfoMgr.progIdx[header].b.block;
        gSysInfoMgr.d.BodyRec[gSysInfoMgr.areaNandIdx] = currPaa;
        if (((gSysInfoMgr.opAreaNand & (~SYSINFO_NAND_AREA_MAIN)) == 0) || (gSysInfoMgr.areaNandIdx == cSiNandAreaMainIdx))
        {
            // Last non main area || main
            gSysInfoMgr.d.QSPAANext[header] = currPaa;
        }
        if (gSysInfoMgr.areaNandIdx == cSiNandAreaMainIdx)
        {
            // QS
            gSysInfoMgr.readIdx[header] = currPaa;
            gSysInfoMgr.readDie[header] = die;
        }
        #if SYSINFO_MUTE_LOG != TRUE
        Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] Wr(%d) Bank|%d Die|%d Blk.Pg|%d.%d SN|%d\n",
            gSysInfoMgr.areaNandIdx,
            SyIn_NandBankIdx(gSysInfoMgr.progIdx[header], gSysInfoMgr.progDie[header]),
            gSysInfoMgr.readDie[header], gSysInfoMgr.readIdx[header].b.block, gSysInfoMgr.readIdx[header].b.page,
            U64_TO_U32_L(SYSINFO->d.MiscData.d.InfoMgr.d.SIHistory_L)));
        #endif
    }

    size   = pReq->sq.paaCnt * gNfInfo.sizeFrag;
    dest   = (U32)(gSysInfoMgr.pSIBuffer) + (((gSysInfoMgr.dataStep / SYSINFO_NAND_COUNT_ACCUM) % SI_STEP_BUFFER)                                                               * size);
    sorce  = (U32)(SYSINFO)               + (((gSysInfoMgr.dataStep / SYSINFO_NAND_COUNT_ACCUM) - (gSysInfoNandTable[gSysInfoMgr.areaNandIdx].dwPageDummy / gNfInfo.numPlane)) * size) + gSysInfoNandTable[gSysInfoMgr.areaNandIdx].dwOffset;

    if (gSysInfoMgr.dataStep < (gSysInfoNandTable[gSysInfoMgr.areaNandIdx].dwPageDummy * SYSINFO_NAND_COUNT_ACCUM / gNfInfo.numPlane))
    {
        MEM_CLR((void*)dest, size);
    }
    else if(backup) SI_COPY_BUFFER(dest, sorce, size);
    // Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] Wr[%d] Bank|%d ch.ce.lun|%d.%d.%d Die.Blk.Pg|%d.%d.%d Dummy|%d, 0x%08x\n",
    //            gSysInfoMgr.areaNandIdx, SyIn_NandBankIdx(gSysInfoMgr.progIdx[header], gSysInfoMgr.progDie[header]),
    //            gSysInfoMgr.progIdx[header].b.ch , gSysInfoMgr.progIdx[header].b.ce, gSysInfoMgr.progIdx[header].b.lun,
    //            die, gSysInfoMgr.progIdx[header].b.block, gSysInfoMgr.progIdx[header].b.page,
    //            (gSysInfoMgr.dataStep < (gSysInfoNandTable[gSysInfoMgr.areaNandIdx].dwPageDummy * SYSINFO_NAND_COUNT_ACCUM / gNfInfo.numPlane)),
    //            sorce));


    pReq->sq.bufAddr = (dest >> SSD_ADDR_SHIFT);

    pAux             = gSysInfoMgr.pSIAux + (((gSysInfoMgr.dataStep / SYSINFO_NAND_COUNT_ACCUM) % SI_STEP_BUFFER) * SI_PAA_PER_DIE);
    pReq->sq.auxAddr = (uint32_t)pAux;
    // Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Wr[%d] Bank|%d ch.ce.lun|%d.%d.%d Die.Blk.Pg|%d.%d.%d Dummy|%d, Aux|0x%08x\n",
    //            gSysInfoMgr.areaNandIdx, SyIn_NandBankIdx(gSysInfoMgr.progIdx[header], gSysInfoMgr.progDie[header]),
    //            gSysInfoMgr.progIdx[header].b.ch , gSysInfoMgr.progIdx[header].b.ce, gSysInfoMgr.progIdx[header].b.lun,
    //            die, gSysInfoMgr.progIdx[header].b.block, gSysInfoMgr.progIdx[header].b.page,
    //            (gSysInfoMgr.dataStep < (gSysInfoNandTable[gSysInfoMgr.areaNandIdx].dwPageDummy * SYSINFO_NAND_COUNT_ACCUM / gNfInfo.numPlane)),
    //            pAux));
    // Debug_Log(cLogSysInfo, cLogInfo, ("WB DS|%d ST|%d C|%d ACC|%d Ofst|%d src.dst|%x...%x %x...%x aux|%x...%x\n",
    //     gSysInfoMgr.dataStep, SI_STEP_BUFFER, SI_PAA_PER_DIE, SYSINFO_NAND_COUNT_ACCUM,  (((gSysInfoMgr.dataStep / SYSINFO_NAND_COUNT_ACCUM) % SI_STEP_BUFFER) * SI_PAA_PER_DIE),
    //     sorce, sorce+size, dest, dest+size, pAux, pAux + SI_PAA_PER_DIE));

    for (idx = 0; idx < SI_PAA_PER_DIE; idx++)
    {
        pAux[idx].si.offset  = (gSysInfoNandTable[gSysInfoMgr.areaNandIdx].dwOffset / size) + (gSysInfoMgr.dataStep / SYSINFO_NAND_COUNT_ACCUM);
        pAux[idx].si.history = U64_TO_U32_L(SYSINFO->d.MiscData.d.InfoMgr.d.SIHistory_L);
    }
    waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(die);
    FIO_PushReq(waitPool, pReq);
}

//-------------------------------------------------------------------
// Function     : static void SyIn_NandErase(void)
// Description  :
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
void SyIn_NandErase(U16 bankIdx, U16 force)
{
    FioReq_t   *pReq;
    uint32_t    puId, ruId, waitPool;
    uint16_t    area;
    uint8_t     paaIdx, plane;

    if ((gSysInfoMgr.eraseFlow != (SI_DPB * SYSINFO_NAND_BANK_BACKUP_SHIFT)) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 0))
    {
        pReq                = FIO_PopReqHead(FIO_REQ_POOL_FREE);                            // pJob       = FIO_PopJob(FIO_JOB_POOL_FREE);
        pReq->reqHdr.op        = cReqMediaEraseSlc;                                            // pJob->cmd  = FIO_JOB_CMD_ERASE_SLC;
        pReq->reqHdr.die        = SI_GET_SDIE_BY_BANK(bankIdx) + gSysInfoMgr.eraseFlow;         // pJob->die  = SI_GET_SDIE_BY_BANK(bankIdx) + gSysInfoMgr.eraseFlow;
        pReq->reqHdr.cpuId     = _CPU_FUNC_;

        if(gSysInfoMgr.eraseFlow == 0) Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Erase Bank:%d\n", bankIdx));
        uint16_t pl;
        Paa_t    paa;

        paa.all     = 0;
        paa.b.ch    = DIE_TO_CH(pReq->reqHdr.die);
        paa.b.ce    = DIE_TO_CE(pReq->reqHdr.die);
        paa.b.lun   = DIE_TO_LN(pReq->reqHdr.die);
        paa.b.block = gSysInfoMgr.bankMgr.bankEntry[bankIdx].block;
        ruId        = paa.b.block;

        for (pl = 0; pl < gNfInfo.numPlane; pl++)
        {
            paa.b.plane = pl;
            // Remaping
            paa.b.block = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(pReq->reqHdr.die, ruId, pl)];
            gFastPaaBuffer[pl].all = paa.all;
        }
        MEM_COPY(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)], &gFastPaaBuffer[0], sizeof(Paa_t) * gNfInfo.numPlane);

        pReq->sq.paaCnt     = gNfInfo.numPlane;
        pReq->sq.css        = BE_REQ_SI;                                                // pJob->css  = BE_REQ_SI;
        pReq->sq.flag       = FIO_F_NO_MKERR;                                               // pJob->flag = FIO_F_NO_MKERR;
        pReq->reqHdr.auFmt      = 0;                                                            // pJob->auFmt = cAuFormatAuxUser;
        pReq->sq.paaAddr    = (uint32_t)(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)]);
        // pReq->sq.ssdCnt[SSD_WO_CACHE] = 0;

        // D_PRINTF("[SYIN] RID|%d CPU|%d Die.block|%d.%d\n", pReq->reqHdr.rid, pReq->reqHdr.cpuId, pReq->reqHdr.die, gSysInfoMgr.bankMgr.bankEntry[bankIdx].block);

        waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
        FIO_PushReq(waitPool, pReq);

        if (++gSysInfoMgr.eraseFlow == (SI_DPB * SYSINFO_NAND_COUNT_ACCUM)) BIT_CLR(gSysInfoMgr.status, SI_S_ERASE);
    }
}

//-------------------------------------------------------------------
// Function     : static void SyIn_NandErase(void)
// Description  :
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
static void SyIn_EraseAll(void)
{
    ASM_FUNC_TAG_LOG(SyIn_EraseAll);

    uint32_t    numTmpFio = gNfInfo.numDie;
    FioReq_t   *pReqTmp    = (FioReq_t*)(HW_DDR_R8DWFW_ADDR);
    Paa_t      *pTmpPaaBuf = (Paa_t*)(HW_DDR_R8DWFW_ADDR + ALIGN_CEIL((sizeof(FioReq_t) * numTmpFio), 8));
    FioReq_t   *pReq;
    FioReq_t    msgReq;
    uint32_t    tmpFioIdx;
    MsgReqSq_t  msgSq;
    U32         block, die, plane;
    U8          mediSqReq, mediaCqReq;

    Debug_Log(cLogSysInfo, cLogAllLevels, ("[SI  ] Sysinfo Erase all\n"));
    // Set PU RU PL Bitmap
    gSysInfoMgr.eraseFlow = 0;
    MemFillU32((void *)&SYSINFO->d.PuRuPlBmp.all[0], DWORD_MASK, SI_PAYLOAD_SIZE_PURUPLBMP);
    tmpFioIdx = 0;
    for (block = 0; block < gNfInfo.numBlockLogical; block++)
    {
        for (die = 0; die < gNfInfo.numDie; die++)
        {
            // pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
            pReq = &pReqTmp[tmpFioIdx];
            if(pReq == NULL) ASSERT(0);

            msgReq.reqHdr.op     = cReqMediaEraseSlc; //(block < SI_SLC_RU_PER_PU) ? cReqMediaEraseSlc : cReqMediaErase;
            msgReq.reqHdr.cpuId  = _CPU_FUNC_;
            msgReq.reqHdr.die    = die;

            msgReq.sq.paaCnt     = gNfInfo.numPlane;
            msgReq.sq.css        = BE_REQ_SI;//cMcSysInfo
            msgReq.reqHdr.rid    = tmpFioIdx++;
            msgReq.sq.flag       = FIO_F_NO_MKERR | FIO_F_MUTE | FIO_F_NO_TRACELOG;
            msgReq.reqHdr.auFmt  = 0;
            // msgReq.sq.paaAddr    = (uint32_t)(&gFioPaaBuf[FIO_GET_BUF_IDX(msgReq.reqHdr.rid)]);
            msgReq.sq.paaAddr    = (uint32_t)(&pTmpPaaBuf[FIO_GET_BUF_IDX(msgReq.reqHdr.rid)]);

            for (plane = 0; plane < gNfInfo.numPlane; plane++)
            {
                gFastPaaBuffer[plane].all     = 0;
                gFastPaaBuffer[plane].b.ch    = DIE_TO_CH(die);
                gFastPaaBuffer[plane].b.ce    = DIE_TO_CE(die);
                gFastPaaBuffer[plane].b.lun   = DIE_TO_LN(die);
                gFastPaaBuffer[plane].b.plane = plane;
                gFastPaaBuffer[plane].b.block = block;
            }
            MEM_COPY(pReq, &msgReq, sizeof(FioReq_t));

            // MEM_COPY(&gFioPaaBuf[FIO_GET_BUF_IDX(msgReq.reqHdr.rid)], &gFastPaaBuffer[0], sizeof(Paa_t) * gNfInfo.numPlane);
            MEM_COPY(&pTmpPaaBuf[FIO_GET_BUF_IDX(msgReq.reqHdr.rid)], &gFastPaaBuffer[0], sizeof(Paa_t) * gNfInfo.numPlane);
            // MEM_COPY((uint8_t*)(&(msgSq.reqHdr)), (uint8_t*)(&(msgReq.hdr)), sizeof(FioReqHeader_t));
            // MEM_COPY((uint8_t*)(&(msgSq.sq)), (uint8_t*)(&(msgReq.sq)), sizeof(FioReqSq_t));
            MEM_COPY((void*)&msgSq, (void*)&(msgReq.reqHdr), sizeof(MsgReqSq_t));

            // Send Ipc Request
            mediSqReq = cLutB0_SqIoCmd + BE_CORE_ID(msgReq.reqHdr.die);
            while(LutCore_SendReqMsg(mediSqReq, (void*)&msgSq, sizeof(MsgReqSq_t)) != cEcNoError){}

            // Wait Done
            if (++gSysInfoMgr.eraseFlow == numTmpFio)
            {
                while (gSysInfoMgr.eraseFlow)
                {
                    MsgReqCq_t* pMsg = NULL;
                    FioReq_t    msgCq;
                    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
                    {
                        mediaCqReq = cB02Lut_CqReqDone + idx;
                        pMsg       = HalIpcc_PopConsumerQueueEntry(gLutIpccCqMgr[mediaCqReq], sizeof(MsgReqCq_t));
                        if (pMsg != NULL)
                        {
                            // pCq = &gFioReqBuf[pMsg->reqHdr.rid];
                            // pCq = &pReqTmp[pMsg->reqHdr.rid];
                            MEM_COPY(&msgCq, &pReqTmp[pMsg->reqHdr.rid], sizeof(FioReq_t));
                            U8 bitstart = SI_PU_RU_2_BITOFST(block, 0);
                            // Update Plist2
                            // if (pMsg->reqHdr.status)
                            {
                                //pMsg->error -> fail plane bit map
                                for (plane = 0; plane < SI_MAX_PL_PER_RU; plane++)
                                {
                                    if(plane < gNfInfo.numPlane)
                                    {
                                        if ((pMsg->error & BIT(plane)) && (pMsg->reqHdr.status))
                                        {
                                            // gRecordWbkCnt.EIBB[pCq->reqHdr.die][plane]++;
                                            // SI_CLR_PU_RU_PL_BMP(pCq->reqHdr.die, block, plane);
                                            gRecordWbkCnt.EIBB[msgCq.reqHdr.die][plane]++;
                                            SI_CLR_PU_RU_PL_BMP(msgCq.reqHdr.die, block, plane);
                                        }
                                    }
                                    else
                                    {
                                        SI_CLR_PU_RU_PL_BMP(msgCq.reqHdr.die, block, plane);
                                    }
                                }
                            }
                            // FIO_PushReq(FIO_REQ_POOL_FREE, pCq);
                            HalIpcc_UpdateConsumerQueueRdPtr(gLutIpccCqMgr[mediaCqReq], sizeof(MsgReqCq_t));
                            gSysInfoMgr.eraseFlow--;
                        }
                    }
                }
                tmpFioIdx = 0;
                if((block & 0xFF) == 0) D_PRINTF("EraseBlk[%d]\n", block);
            }
        }
    }
    SYSINFO->d.Header.d.SubHeader[cSiAreaPuRuPlBmp].d.dwValidTag = SI_TAG_PURUPLBMP;
    Debug_Log(cLogSysInfo, cLogAllLevels, ("[SI  ] EraseAll Done\n"));
    // SyIn_DumpPuRuPlBmp(0xB, 0, 0);
}

//-------------------------------------------------------------------
// Function     : static void SyIn_NandEraseInit(void)
// Description  :
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
void SyIn_NandEraseInit(U16 force)
{
    U16 bankIdx;
    U16 bank = gSysInfoMgr.eraseBank;

    // #if (SYSINFO_TRACELOG_ENABLE == TRUE)
    // TraceLogSISiStatus_t traceLogSISiStatus = {0};
    // #endif

    bank = SyIn_PickHealthBank(bank);

    if ((gSysInfoMgr.status & SI_S_ERASE) == FALSE)
    {
        BIT_CLR(gSysInfoMgr.status, SI_S_ERASE_DONE);
        BIT_CLR(gSysInfoMgr.status, SI_S_ERASE_FAIL);
        BIT_SET(gSysInfoMgr.status, SI_S_ERASE); // TraceLogNote SysInfo Status

        // #if (SYSINFO_TRACELOG_ENABLE == TRUE)
        // traceLogSISiStatus.status = gSysInfoMgr.status;
        // TRACELOG_RECORD_INFO(cTrSysInfoStatus, &traceLogSISiStatus, sizeof(TraceLogSISiStatus_t));
        // #endif

        gSysInfoMgr.eraseBank = bank;
        gSysInfoMgr.eraseFlow = 0;
        gSysInfoMgr.eraseDone = 0;
    }
}

// #endif  // SYSINFO_MEDIA_OPERATION_NAND == TRUE
// #endif  // _CPU_NAME_ == CPU_CORE

// #if (_CLUSTER_ == 0) && (_CORE_ == 2)
// #if SYSINFO_MEDIA_OPERATION_NAND == TRUE

//-------------------------------------------------------------------
// Function     : static void SyIn_BankInit(tSI_BANK_MGR* bankMgr)
// Description  :
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
void SyIn_BankInit(tSI_BANK_MGR* bankMgr)
{
    U16 bankIdx, areaIdx, block, numDie;
    U8  ch, ce, lun, numCh, numBlk, zoomLun;

    // #if (SYSINFO_TRACELOG_ENABLE == TRUE)
    // TraceLogSIBankInfo_t traceLogSIBankInfo = {0};
    // #endif

    zoomLun = 1; //For bank per block more than 32.
    bankIdx = 0;
    numCh   = gNfInfo.numCh  / SYSINFO_NAND_COUNT_ACCUM;
    numDie  = gNfInfo.numDie / SYSINFO_NAND_COUNT_ACCUM;
    numBlk  = SYSINFO_NAND_SBLK_COUNT;

    bankMgr->bankInfo.diePerBank = numCh; //diePerBank = 4
    //bank init

    if (((numDie / numCh) < SYSINFO_NAND_BANK_COUNT_MIN) && (((numDie / numCh) * SYSINFO_NAND_SBLK_COUNT) < SYSINFO_NAND_BANK_COUNT_MIN))
    {
        bankMgr->bankInfo.diePerBank = 2; // For Ch == 8. If Ch == 4, need more super block.
        numCh = gNfInfo.numCh;
    }
    else if ((SYSINFO_NAND_BANK_COUNT_MAX / (numDie / numCh)) < SYSINFO_NAND_SBLK_COUNT)
    {
        numBlk  = (SYSINFO_NAND_BANK_COUNT_MAX >= (numDie / numCh)) ? SYSINFO_NAND_BANK_COUNT_MAX                          / (numDie / numCh)            : 1;
        zoomLun = (SYSINFO_NAND_BANK_COUNT_MAX <  (numDie / numCh)) ? ((numDie / numCh) + SYSINFO_NAND_BANK_COUNT_MAX - 1) / SYSINFO_NAND_BANK_COUNT_MAX : 1;
    }

    bankMgr->bankInfo.bankTotalCnt = (numDie * numBlk / bankMgr->bankInfo.diePerBank) / zoomLun;

    for (block = 0; block < numBlk; block++)
    {
        for (lun = 0; lun < (gNfInfo.numLun / zoomLun); lun++)
        {
            for (ce = 0; ce < gNfInfo.numCe; ce++)
            {
                for (ch = 0; ch < numCh; ch += (bankMgr->bankInfo.diePerBank * SYSINFO_NAND_COUNT_ACCUM))
                {
                    bankMgr->bankEntry[bankIdx].block = block;
                    bankMgr->bankEntry[bankIdx].ch    = ch;
                    bankMgr->bankEntry[bankIdx].ce    = ce;
                    bankMgr->bankEntry[bankIdx].lun   = lun;
                    bankMgr->bankEntry[bankIdx].next  = (bankIdx + 1);
                    bankIdx++;
                }
            }
        }
    }
    bankMgr->bankEntry[bankIdx - 1].next = 0;

    ASSERT(bankIdx <= SYSINFO_NAND_BANK_COUNT_MAX);
    ASSERT(bankIdx == bankMgr->bankInfo.bankTotalCnt); // DebugDumpNote

    // #if((_CLUSTER_ == 0) && (_CORE_ == 2))
    U32 bankCap = 0, flushSize = 0;

    for (areaIdx = 0; areaIdx < cSiNandAreaCount; areaIdx++)
    {
        flushSize += (gSysInfoNandTable[areaIdx].dwPageCnt * gNfInfo.sizePage);
    }
    bankCap = (gNfInfo.numPage / gNfInfo.bitsPerCell) * gNfInfo.sizePage * bankMgr->bankInfo.diePerBank * gNfInfo.numPlane;
    Debug_Log(cLogSysInfo, cLogInfo,("[SI  ] FS|0x%x BankCap|0x%x BankC|%d BlkC|%d\n", flushSize, bankCap, bankIdx, numBlk)); // TraceLogNote Bank Info

    // #if (SYSINFO_TRACELOG_ENABLE == TRUE)
    // traceLogSIBankInfo.bankFlushSize = flushSize;
    // traceLogSIBankInfo.bankCapacity  = bankCap;
    // traceLogSIBankInfo.bankCount     = bankIdx;
    // traceLogSIBankInfo.blockCount    = numBlk;
    // TRACELOG_RECORD_INFO(cTrBankInfo, &traceLogSIBankInfo, sizeof(TraceLogSIBankInfo_t));
    // #endif

    if (bankCap <= flushSize) ASSERT(0); // DebugDumpNote
    // #endif
}

U8 SyIn_PeekIpccHandler(MsgSI_t* pMsg)
{
    uint8_t localQID, size;

    switch (pMsg->siReq.outCpuFunc) {
        case CPU_FUNC_ADMIN_MAIN:
            localQID = cLutAd_SqAdCmd;
            size     = sizeof(IpcAdminStatusEntry_t);
        break;
        case CPU_FUNC_HOST_MAIN:

        break;
        default:
            return SYSINFO_ERR_NONRESOURCE;
        break;
    }

    if(HalIpcc_PeekProducerQueueEntry(gLutIpccSqMgr[localQID], size))
    {
        return SYSINFO_ERR_NON;
    }
    return SYSINFO_ERR_NONRESOURCE;
}

U8 SyIn_SyncComplete(MsgSI_t* pMsg)
{
    #if (SYSINFO_ENABLE == ENABLE)
        #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    U8 result = SYSINFO_ERR_NON;

    Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] SyIn_SyncDone outOp.Cpu|%d.%d\n", pMsg->siReq.outOpCode, pMsg->siReq.outCpuFunc));

    switch (pMsg->siReq.outCpuFunc) {
        case CPU_FUNC_ADMIN_MAIN:
        {
            IpcAdminStatusEntry_t IpcMsg = {0};

            IpcMsg.hostCmdId = 0;

            if(pMsg->siReq.state_en)
            {
                IpcMsg.state          = TRUE;
                IpcMsg.hostCmdId      = pMsg->siReq.hostCmdId;
                IpcMsg.pCallBackState = (IpcCallbackState_t)pMsg->siReq.pCallBack;
            }
            else
            {
                IpcMsg.pCallBack = (IpcCallback_t)pMsg->siReq.pCallBack;
            }

            IpcMsg.isMiCmd   = pMsg->siReq.isMiCmd;
            IpcMsg.param0    = pMsg->siReq.identifier;
            if(LutCore_SendReqMsg(cLutAd_SqAdCmd, &IpcMsg, sizeof(IpcAdminStatusEntry_t)) != cEcNoError)
            {
                 Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] SyIn_Sync to admin 0\n"));
                return SYSINFO_ERR_NONRESOURCE;
            }
            Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] SyIn_Sync to admin 1\n"));
        }
        break;
        default:
            Debug_Log(cLogSysInfo, cLogError, ("[SI  ] CPL Unknown outOp.Cpu|%d.%d\n", pMsg->siReq.outOpCode, pMsg->siReq.outCpuFunc));
        break;
    }
        #endif
    #endif
    return SYSINFO_ERR_NON;
}

// #endif  // SYSINFO_MEDIA_OPERATION_NAND == TRUE
#endif

// #if CHK_CODE_TYPE(CODE_MAIN)
//-------------------------------------------------------------------
// Function     : U8 SYSINFO_Synchronize(U32 dwOperateArea, U8 bDir)
// Description  : Sysinfo Synchronize
// Input        : OperateArea, Dir
// return       : N/A
//-------------------------------------------------------------------
#if _CLUSTER_ == 2
DRAM_CODE
#endif
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
U8 SyIn_NandFullWritePLP(U32 dwOperateArea_nand, U8 busyHit)
{
    MEM_CLR(&gPlpSIInfo, sizeof(PlpSIInfo_t));
    if (busyHit == FALSE)
    {
        U8  nandIdx;
        U32 pageCount = 0;

        gPlpSIInfo.opAreaNand   = 0;
        gPlpSIInfo.areaNandIdx  = 0;
        gPlpSIInfo.dataStep     = 0;
        gPlpSIInfo.doneJob      = 0;
        gPlpSIInfo.numJob       = 0;
        gPlpSIInfo.status      |= SI_S_WRITE;
        gPlpSIInfo.areaIdx      = SI_PLP_AREA_COUNT - 1;
        for(nandIdx = cSiNandAreaMainIdx + 1; nandIdx < cSiNandAreaCount; nandIdx++)
        {
            if ((dwOperateArea_nand & nandSync[nandIdx].nandTblMask) || (gPlpSIInfo.status & SI_S_MOVE))
            {
                gPlpSIInfo.opAreaNand |= nandSync[nandIdx].nandArea;
            }
        }
        gPlpSIInfo.opAreaNand |= SYSINFO_NAND_AREA_MAIN;
        BIT_CLR(gPlpSIInfo.status, SI_S_MOVE);
    }

    while (gPlpSIInfo.opAreaNand || gPlpSIInfo.dataStep != gPlpSIInfo.numJob)
    {
        SyIn_NandPreWritePLP(gPlpSIInfo.opAreaNand);
        if ((gPlpSIInfo.dataStep != gPlpSIInfo.numJob) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE]))
        {
            SyIn_NandWritePLP();
        }
        SyIn_ReqWait(FALSE);
    }
    SyIn_ReqWait(TRUE);
    BIT_CLR(gPlpSIInfo.status, SI_S_WRITE);
    return SYSINFO_ERR_NON;
}

uint32_t SyIn_NandPreWritePLP(uint32_t area)
{
    uint32_t nandIdx, newDie;
    if (gPlpSIInfo.numJob == gPlpSIInfo.doneJob)
    {
        nandIdx = LOG2(gPlpSIInfo.opAreaNand);
        if (nandIdx != DWORD_MASK)
        {
            BIT_CLR(gPlpSIInfo.opAreaNand, BIT(nandIdx));

            gPlpSIInfo.areaNandIdx = nandIdx;
            gPlpSIInfo.dataStep    = 0;
            gPlpSIInfo.numJob      = (gSysInfoNandTable[nandIdx].dwPageCnt - gSysInfoNandTable[nandIdx].dwPageDummy) / gNfInfo.numPlane;
            gPlpSIInfo.doneJob     = 0;
            if (smFwCommitDownLoadPostpone && gPlpSIInfo.areaIdx == cSiNandAreaFirmwareIdx)
            {
                Debug_Log(cLogSysInfo, cLogInfo, ("[SI  ] Skip FW area\n"));
                gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].tag = PLP_TAG_PLPSIPASS;
                gPlpSIInfo.areaIdx--;
            }
            if(gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa.all == DWORD_MASK)
            {
                gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa.all     = 0;
                #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
                if(gPlpSPORInfo.die == gSlcBadBlk[gPlpSPORInfo.blk].raidPu)
                {
                    newDie = 0;
                    gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa.b.ch    = DIE_TO_CH(newDie);
                    gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa.b.ce    = DIE_TO_CE(newDie);
                    gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa.b.lun   = DIE_TO_LN(newDie);
                    gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa.b.page  = gPlpSPORInfo.page + 1;
                }
                else
                #endif
                {
                    gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa.b.ch    = DIE_TO_CH(gPlpSPORInfo.die);
                    gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa.b.ce    = DIE_TO_CE(gPlpSPORInfo.die);
                    gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa.b.lun   = DIE_TO_LN(gPlpSPORInfo.die);
                    gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa.b.page  = gPlpSPORInfo.page;
                }
                gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa.b.block = gPlpSPORInfo.blk;
                gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa.b.plane = gPlpSPORInfo.plane;
                Debug_Log(cLogSysInfo, cLogDebug, ("Area|%d Die|%d Blk|%d page.pl|%d.%d paa|%x\n",
                         gPlpSIInfo.areaIdx,
                         gPlpSPORInfo.die,
                         gPlpSPORInfo.blk,
                         gPlpSPORInfo.page,
                         gPlpSPORInfo.plane,
                         gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa));
            }
            #if (!(CHK_FW_TYPE(FW_AGING)))
            Lut_SendPlpMarker(PlpMrkSyncSysinfoStartArea + nandIdx);
            #endif
        }
    }
    Debug_Log(cLogSysInfo, cLogDebug, ("[PLPSI] PreWr Nandarea|0x%x PickNandIdx|%d opAreaNand|0x%x, dataStep|%d\n",
                                    area, nandIdx, gPlpSIInfo.opAreaNand, gPlpSIInfo.dataStep));

    return gPlpSIInfo.dataStep;
}

void SyIn_NandWritePLP(void)
{
    uint32_t waitPool, source;
    uint16_t puId, paaIdx, startPlane, planeCount, sRu, die;
    uint32_t size;
    FioReq_t *pReq;
    Paa_t    paa;
    Aux_t    *pAux;

    paa.all     = 0;
    paa.b.lun   = DIE_TO_LN(gPlpSPORInfo.die);
    paa.b.ce    = DIE_TO_CE(gPlpSPORInfo.die);
    paa.b.ch    = DIE_TO_CH(gPlpSPORInfo.die);
    paa.b.plane = gPlpSPORInfo.plane;
    paa.b.page  = gPlpSPORInfo.page;
    paa.b.block = gPlpSPORInfo.blk;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    if (gPlpSPORInfo.die != gSlcBadBlk[gPlpSPORInfo.blk].raidPu)
    #endif
    {
        while (!gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE])
        {
            Debug_Log(cLogSpor, cLogInfo, ("[F] No Free Fio\n"));
            SyIn_ReqWait(TRUE);
        }

        while (FTL_ChkBadBlock(paa))
        {
            if (++gPlpSPORInfo.die == gSlcBadBlk[gPlpSPORInfo.blk].raidPu)
            {
                gPlpSPORInfo.die = 0;
                gPlpSPORInfo.page++;
                paa.b.page = gPlpSPORInfo.page;
                #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
                SyIn_PlpPopPushRaidReq();
                #endif
            }
            paa.b.lun   = DIE_TO_LN(gPlpSPORInfo.die);
            paa.b.ce    = DIE_TO_CE(gPlpSPORInfo.die);
            paa.b.ch    = DIE_TO_CH(gPlpSPORInfo.die);
        }

        //Fill in pReq
        pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
        pReq->pMsgHost        = NULL;
        pReq->reqHdr.op       = cReqMediaWriteSlc;
        pReq->reqHdr.cpuId    = (_CLUSTER_ * 4 + _CORE_);
        pReq->sq.css          = BE_REQ_PLPSI;
        pReq->sq.flag         = FIO_F_NO_MKERR;
        pReq->sq.cmdIdx       = 0;
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        pReq->sq.raidCmd      = RAID_CMD_XOR; // XorXfer
        pReq->sq.raidGroup    = gRaidReqInfo->tail[RAID_REQ_POOL_SLC_PLP]->raidGroup;
        #endif

        pReq->reqHdr.auFmt    = cMediaAuFmtE2e512BAux; //cMediaAuFmtE2e4KB;

        #if(MINISRU_ENABLE == TRUE)
        die                   = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
        pReq->reqHdr.die      = MINIRU_TO_DIE(paa.b.block, die);
        #else
        pReq->reqHdr.die      = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
        #endif

        pAux             = gSysInfoMgr.pSIAux + (((gSysInfoMgr.dataStep / SYSINFO_NAND_COUNT_ACCUM) % SI_STEP_BUFFER) * SI_PAA_PER_DIE);
        pReq->sq.auxAddr = (uint32_t)pAux;

        paaIdx = 0;
        startPlane = paa.b.plane;
        planeCount = (gNfInfo.numPlane); // SLC 4 plane
        #if(MINISRU_ENABLE == TRUE)
        sRu       = MINIRU_TO_SRU(paa.b.block);
        pReq->sRu = paa.b.block;
        paa.b.lun = DIE_TO_LN(pReq->reqHdr.die);
        paa.b.ce  = DIE_TO_CE(pReq->reqHdr.die);
        paa.b.ch  = DIE_TO_CH(pReq->reqHdr.die);
        #else
        sRu       = paa.b.block;
        #endif
        for (uint8_t pl = startPlane; pl < planeCount; pl++)
        {
            paa.b.block = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(pReq->reqHdr.die, sRu, pl)];
            paa.b.plane = pl;
            gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid) + paaIdx].all = paa.all;
            #if (PLP_LOG_MUTE == FALSE)
            if (gPlpSIInfo.dataStep == 0 && pl == 0) Debug_Log(cLogPlp, cLogInfo, ("H.E.L|%2d.%2d.%2d Bk.Pg|%d.%d A|%d\n", paa.b.ch, paa.b.ce, paa.b.lun, paa.b.block, paa.b.page, gPlpSIInfo.areaNandIdx));
            #endif
            paaIdx++;
        }

        pReq->sq.paaAddr      = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)];
        pReq->sq.paaCnt       = SI_PAA_PER_DIE;
        gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].auCnt += gNfInfo.numFrag * gNfInfo.numPlane;
        size                  = pReq->sq.paaCnt * gNfInfo.sizeFrag;
        source                = (U32)(SYSINFO) + (gPlpSIInfo.dataStep * size) + gSysInfoNandTable[gPlpSIInfo.areaNandIdx].dwOffset;
        pReq->sq.bufAddr      = (source >> SSD_ADDR_SHIFT);
        if (++gPlpSPORInfo.die == (gSlcBadBlk[gPlpSPORInfo.blk].raidPu + 1))
        {
            gPlpSPORInfo.die = 0;
            gPlpSPORInfo.page++;
            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
            SyIn_PlpPopPushRaidReq();
            #endif
        }
        gPlpSIInfo.dataStep++;

        waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(die);
        FIO_PushReq(waitPool, pReq);
    }
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    else
    {
        if (++gPlpSPORInfo.die == (gSlcBadBlk[gPlpSPORInfo.blk].raidPu + 1))
        {
            gPlpSPORInfo.die = 0;
            gPlpSPORInfo.page++;
            SyIn_PlpPopPushRaidReq();
        }
    }
    #endif
}
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
void SyIn_PlpRaidFlush(RaidReq_t* pHeadReq)
{
    uint32_t     waitPool;
    uint16_t     destPage, paaIdx, startPlane, planeCount, sRu, die;
    uint8_t      beCoreOfst;
    FioReq_t*    pReq;
    Paa_t        paa;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)

    while(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < 1)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[F] No Free Fio Parity\n"));
        SyIn_ReqWait(TRUE);
    }
    destPage    = pHeadReq->wlIdx;
    paa.all     = 0;
    paa.b.page  = destPage;
    paa.b.block = gPlpSPORInfo.blk;
    //Fill in pReq
    pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pReq->pMsgHost        = NULL;
    pReq->reqHdr.op       = cReqMediaWriteSlc;
    pReq->reqHdr.cpuId    = (_CLUSTER_ * 4 + _CORE_);
    pReq->sq.css          = BE_REQ_PLPSI;
    pReq->sq.flag         = FIO_F_NO_MKERR;
    pReq->sq.cmdIdx       = 1;

    pReq->sq.paaAddr      = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)];

    pReq->reqHdr.auFmt    = cMediaAuFmtE2e512BAux; //cMediaAuFmtE2e4KB;

    pReq->sq.raidCmd      = RAID_CMD_PARITYOUT; // ParityOut
    pReq->sq.raidGroup    = pHeadReq->raidGroup;
    pReq->reqHdr.die      = MINIRU_TO_DIE(gPlpSPORInfo.blk, gSlcBadBlk[gPlpSPORInfo.blk].raidPu);

    paaIdx = 0;
    startPlane = paa.b.plane;
    planeCount = (gNfInfo.numPlane); // SLC 4 plane
    #if(MINISRU_ENABLE == TRUE)
    sRu       = MINIRU_TO_SRU(paa.b.block);
    paa.b.lun = DIE_TO_LN(pReq->reqHdr.die);
    paa.b.ce  = DIE_TO_CE(pReq->reqHdr.die);
    paa.b.ch  = DIE_TO_CH(pReq->reqHdr.die);
    #else
    sRu       = paa.b.block;
    #endif
    for (uint8_t pl = startPlane; pl < planeCount; pl++)
    {
        paa.b.block = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(pReq->reqHdr.die, sRu, pl)];
        paa.b.plane = pl;
        gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid) + paaIdx] = paa;
        paaIdx++;
        Debug_Log(cLogSpor, cLogDebug, ("[RAID ] GP|%d SRU|%2d DIE|%2d CH.CE.LUN|%2d.%1d.%1d Wl|%3d Pl|%1d -> B|%4X PG|%d\n",
            pReq->sq.raidGroup, sRu, pReq->reqHdr.die, paa.b.ch, paa.b.ce, paa.b.lun, paa.b.page, pl, paa.b.block, paa.b.page));
    }
    pReq->sq.paaAddr = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)];
    pReq->sq.paaCnt  = SI_PAA_PER_DIE;
    waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(gPlpSPORInfo.die);
    FIO_PushReq(waitPool, pReq);
    #endif
}
void SyIn_PlpPopPushRaidReq(void)
{
    #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    while(gRaidReqInfo->reqCnt[RAID_REQ_POOL_SLC_FREE]==0)
    {
        Debug_Log(cLogSpor, cLogDebug, ("[F] No Free RAID Req\n"));
        SyIn_ReqWait(TRUE);
    }

    Raid_GetRaidGroup(RAID_REQ_POOL_SLC_PLP, gPlpSPORInfo.blk, gPlpSPORInfo.page, 0);
    #endif
}
#endif
#endif

U8 SyIn_Synchronize(U32 dwOperateArea, U8 bDir, U8 bSyncBy, U32 identifier, U32 pCallBack, U8 noComplete)
{
    #if (SYSINFO_ENABLE == ENABLE)
        #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
            MsgSI_t* pMsg;
            U32      timer = 0;

            pMsg = (MsgSI_t*)LutMsg_PopHead(FMSG_POOL_FREE);

            if (pMsg == NULL)
            {
                // BEGIN_CS1
                // gSysInfoWaitSyn |= dwOperateArea;
                // gMiscEvnet      |= MISC_EVENT_SIUPDATE;
                // END_CS1
                return SYSINFO_ERR_NONRESOURCE;
            }

            MEM_CLR((void*)&pMsg->siReq, sizeof(SiMsgReq_t));
            pMsg->hdr.b.opCode     = cLutOpSI;
            pMsg->siReq.status     = cMsgPosted;
            pMsg->siReq.area       = dwOperateArea; // SI_AREA_FIRMWARE
            pMsg->siReq.op         = bDir;          // SYSINFO_WRITE
            pMsg->siReq.syncby     = bSyncBy;       // SI_SYNC_BY_UNCT
            pMsg->siReq.noCplEn    = noComplete;
            pMsg->siReq.outOpCode  = 0;
            pMsg->siReq.outCpuFunc = _CPU_FUNC_;
            pMsg->siReq.pCallBack  = pCallBack;
            pMsg->siReq.identifier = ((bDir == SYSINFO_DDR_UNLOCK) || (bDir == SYSINFO_WRITE_UNLOCK)) ? identifier : SI_REQUEST_DEFAULT_ID;

            LutMsg_PushTail(FMSG_POOL_WAIT_PROC, (LutMsg_t*) pMsg);
        #endif

        #if (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
            SiMsgReq_t *pSiReq;
            IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
            U32      timer = 0;

            ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
            {
             .opCode           = cLutOpSI,
             .internalOnly     = 0,
             .pCallBack        = NULL,
             .internal.opc     = 0
            };
            pSiReq = (SiMsgReq_t*)ipcAdminCmdEntry.dw;
            pSiReq->status     = cMsgPosted;
            pSiReq->area       = dwOperateArea; // SI_AREA_FIRMWARE
            pSiReq->op         = bDir;          // SYSINFO_WRITE
            pSiReq->syncby     = bSyncBy;       // SI_SYNC_BY_UNCT
            pSiReq->noCplEn    = noComplete;
            pSiReq->outOpCode  = 0;
            pSiReq->outCpuFunc = _CPU_FUNC_;
            pSiReq->pCallBack  = pCallBack;
            pSiReq->identifier = ((bDir == SYSINFO_DDR_UNLOCK) || (bDir == SYSINFO_WRITE_UNLOCK)) ? identifier : SI_REQUEST_DEFAULT_ID;

            if(HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry) != cEcNoError)
            {
                return SYSINFO_ERR_NONRESOURCE;
            }
        #endif

        #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
            MsgSI_t    *pMsg;
            IpcIOMsg_t IoMsg = {0};
            U32      timer = 0;

            pMsg = (MsgSI_t*)&IoMsg;
            pMsg->hdr.b.opCode     = cLutOpSI;
            pMsg->siReq.status     = cMsgPosted;
            pMsg->siReq.area       = dwOperateArea; // SI_AREA_FIRMWARE
            pMsg->siReq.op         = bDir;          // SYSINFO_WRITE
            pMsg->siReq.syncby     = bSyncBy;       // SI_SYNC_BY_UNCT
            pMsg->siReq.noCplEn    = noComplete;
            pMsg->siReq.outOpCode  = 0;
            pMsg->siReq.outCpuFunc = _CPU_FUNC_;
            pMsg->siReq.pCallBack  = pCallBack;
            pMsg->siReq.identifier = ((bDir == SYSINFO_DDR_UNLOCK) || (bDir == SYSINFO_WRITE_UNLOCK)) ? identifier : SI_REQUEST_DEFAULT_ID;

            if (HostProtocol_SendIpccMsg(cHp2Lut_Misc, &IoMsg, sizeof(IpcIOMsg_t)) != cEcNoError)
            {
                return SYSINFO_ERR_NONRESOURCE;
            }
        #endif
        #if (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
            MsgSI_t    *pMsg;
            IpcIOMsg_t  IoMsg = {0};
            U32         timer = 0;
            void       *pEntry;

            pMsg = (MsgSI_t*)&IoMsg;
            pMsg->hdr.b.opCode     = cLutOpSI;
            pMsg->siReq.status     = cMsgPosted;
            pMsg->siReq.area       = dwOperateArea; // SI_AREA_FIRMWARE
            pMsg->siReq.op         = bDir;          // SYSINFO_WRITE
            pMsg->siReq.syncby     = bSyncBy;       // SI_SYNC_BY_UNCT
            pMsg->siReq.noCplEn    = noComplete;
            pMsg->siReq.outOpCode  = 0;
            pMsg->siReq.outCpuFunc = _CPU_FUNC_;
            pMsg->siReq.pCallBack  = pCallBack;
            pMsg->siReq.identifier = ((bDir == SYSINFO_DDR_UNLOCK) || (bDir == SYSINFO_WRITE_UNLOCK)) ? identifier : SI_REQUEST_DEFAULT_ID;
            if((pEntry = HalIpcc_RequestProducerQueueEntry(gExIpccSqMgr[cExLut_SqSyncCmd], sizeof(IpcIOMsg_t))) != NULL)
            {
                MEM_COPY((uint8_t*)pEntry, (uint8_t*)&IoMsg, sizeof(IpcIOMsg_t));
                HalIpcc_UpdateProducerQueueWrPtr(gExIpccSqMgr[cExLut_SqSyncCmd], sizeof(IpcIOMsg_t));
            }
            else
            {
                return SYSINFO_ERR_NONRESOURCE;
            }
        #endif
    #endif
    return SYSINFO_ERR_NON;
}

#if (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
DRAM_CODE uint8_t SyIn_Synchronize_state(U32 dwOperateArea, U8 cmdId, U8 bDir, U8 bSyncBy, U32 identifier, U32 pCallBack, U8 noComplete, U8 state_en, U8 miFlag)
{
    #if (SYSINFO_ENABLE == ENABLE)
    SiMsgReq_t *pSiReq;
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
     .opCode           = cLutOpSI,
     .internalOnly     = 0,
     .pCallBack        = NULL,
     .internal.opc     = 0
    };
    pSiReq = (SiMsgReq_t*)ipcAdminCmdEntry.dw;
    pSiReq->state_en   = state_en;
    pSiReq->hostCmdId  = cmdId;
    pSiReq->status     = cMsgPosted;
    pSiReq->area       = dwOperateArea; // SI_AREA_FIRMWARE
    pSiReq->op         = bDir;          // SYSINFO_WRITE
    pSiReq->syncby     = bSyncBy;       // SI_SYNC_BY_UNCT
    pSiReq->noCplEn    = noComplete;
    pSiReq->outOpCode  = 0;
    pSiReq->outCpuFunc = _CPU_FUNC_;
    pSiReq->isMiCmd    = miFlag;
    pSiReq->pCallBack  = pCallBack;
    pSiReq->identifier = ((bDir == SYSINFO_DDR_UNLOCK) || (bDir == SYSINFO_WRITE_UNLOCK)) ? identifier : SI_REQUEST_DEFAULT_ID;
    if(HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry) != cEcNoError)
    {
        return SYSINFO_ERR_NONRESOURCE;
    }
    #endif
    return SYSINFO_ERR_NON;
}
#endif
//-------------------------------------------------------------------
// Function     : U8 SYSINFO_Synchronize(U32 dwOperateArea, U8 bDir)
// Description  : Sysinfo Synchronize
// Input        : OperateArea, Dir
// return       : N/A
//-------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
// #if (_CLUSTER_ == 0) && (_CORE_ == 2)

// #include "NormSection.h"
DRAM_CODE void SyIn_Dump(U32 dumpInfo, U32 level, U32 argv0, U32 argv1)
{
    switch(dumpInfo)
    {
        case cSiDumpMain:
            SyIn_DumpMain(level);
            break;
        case cSiDumpMap:
            SyIn_DumpSiMap();
            break;
        case cSiDumpRuPuBmp:
            SyIn_DumpPuRuPlBmp(level, argv0, argv1);
            break;
        case cSiDumpRu2Blk:
            SyIn_DumpRu2BlockTable(level, argv0, argv1);
            break;
        case cSiDumpArea:
            SyIn_DumpAreaRollData(level, argv0, argv1); // area, offset, size
            break;
        default:
        break;
    }
}

DRAM_CODE void SyIn_DumpMain(U32 level)
{
    U16 idx, count;
    U32 tag;

    D_PRINTF("[SI  ] BankMgr\n");

    for (idx = 0; idx < gSysInfoMgr.bankMgr.bankInfo.bankTotalCnt; idx++)
    {
        if (idx == SyIn_NandBankIdx(gSysInfoMgr.progIdx[cSiTrunkMain], gSysInfoMgr.progDie[cSiTrunkMain]))
            tag = SI_TAG_BANK_MAIN;
        else if (idx == SyIn_NandBankIdx(gSysInfoMgr.progIdx[cSiTrunkBody], gSysInfoMgr.progDie[cSiTrunkBody]))
            tag = SI_TAG_BANK_BODY;
        else if (idx == SyIn_NandBankIdx(gSysInfoMgr.readIdx[cSiTrunkBody], gSysInfoMgr.readDie[cSiTrunkBody]))
            tag = SI_TAG_BANK_OBODY;
        else
            tag = SI_TAG_BANK_FREE;

        D_PRINTF("[SI  ] [%3X.%d.%d.%d.%2d.%2d] bad[%d] -> %c%c%c%c\n",
                gSysInfoMgr.bankMgr.bankEntry[idx].block,
                 gSysInfoMgr.bankMgr.bankEntry[idx].ch,
                 gSysInfoMgr.bankMgr.bankEntry[idx].ce,
                 gSysInfoMgr.bankMgr.bankEntry[idx].lun,
                 gSysInfoMgr.bankMgr.bankEntry[idx].next,
                 SI_GET_SDIE_BY_BANK(idx),
                 gSysInfoMgr.badBank[idx], (U8)tag, (U8)(tag >> 8), (U8)(tag >> 16), (U8)(tag >> 24));
        /// bad.ec[%d.%d]  gSysInfoMgr.ec[idx] erasecnt
    }

    D_PRINTF("[SI  ] Die/Bank.BankN.BadCnt[%d.%d.%d]\n", SI_DPB, gSysInfoMgr.bankMgr.bankInfo.bankTotalCnt, gSysInfoMgr.badBankCnt);

    D_PRINTF("[SI  ] PI\n");

    for (idx = cSiTrunkMain; idx < cSiNumberOfTrunk; idx++)
    {
        D_PRINTF("[SI  ] %2d [%d.%d.%d.%4X.%3X] SEBM.QS|%X.%d\n", idx, gSysInfoMgr.progDie[idx],
                 gSysInfoMgr.progIdx[idx].b.block,
                 gSysInfoMgr.progIdx[idx].b.page,
                 gSysInfoMgr.eraseBmpSector[idx],
                 gSysInfoMgr.quickSector[idx]);
    }

    D_PRINTF("[SI  ] EBM.EF.ED.EB.status[%X.%d.%d.%d.%X]\n", gSysInfoMgr.bitmapErase,
             gSysInfoMgr.eraseFlow,
             gSysInfoMgr.eraseDone,
             gSysInfoMgr.eraseBank,
             gSysInfoMgr.status);

    D_PRINTF("[SI  ] step.doneJob.numJob[%4d.%4d.%4d]\n", gSysInfoMgr.dataStep,
             gSysInfoMgr.doneJob,
             gSysInfoMgr.numJob);

    D_PRINTF("[SI  ] PC.PD.CC.FLAG[%d.%d.%d.%d]\n", SYSINFO->d.MiscData.d.pcCnt,
             SYSINFO->d.MiscData.d.pdCnt,
             SYSINFO->d.MiscData.d.ccCnt,
             SYSINFO->d.MiscData.d.okFlag);

     D_PRINTF("[SI  ] Lock.proc|%x.%x\n", gSysInfoMgr.lockAreaMask, gSysInfoMgr.lockAreaProcMask);
     D_PRINTF("[SI  ] LockIdx[%d]\n", gSysInfoMgr.lockIdnext);
     for(idx = 0;idx < SYSINFO_NAND_AREA_MAX_NUM;idx++)
     {
         D_PRINTF("[SI  ] [%d]LockID[%08x]\n", idx, gSysInfoMgr.lockIdentifier[idx]);
     }

     count = LutMsg_FastPeek(FMSG_POOL_WAIT_PROC);
     D_PRINTF("[SI  ] FMSG_POOL_WAIT_PROC[%d]\n", count);
     for(idx = 0; idx < count; idx++)
     {
         MsgSI_t *pMsg = (MsgSI_t*)LutMsg_PopHead(FMSG_POOL_WAIT_PROC);
         if(pMsg->hdr.b.opCode == cLutOpSI)
         {
             D_PRINTF("[SI  ] OpCode|%d Req sts.area.op.syncBy|%x.%08x.%x.%x Id|%08x\n", pMsg->hdr.b.opCode, pMsg->siReq.status, pMsg->siReq.area, pMsg->siReq.op, pMsg->siReq.syncby, pMsg->siReq.identifier);
         }
         LutMsg_PushTail(FMSG_POOL_WAIT_PROC, (LutMsg_t*)pMsg);
     }


    count = LutMsg_FastPeek(FMSG_POOL_WAIT_SI);
    D_PRINTF("[SI  ] FMSG_POOL_WAIT_SI[%d]\n", count);
    for(idx = 0; idx < count; idx++)
    {
        MsgSI_t *pMsg = (MsgSI_t*)LutMsg_PopHead(FMSG_POOL_WAIT_SI);
        D_PRINTF("[SI  ] OpCode|%d Req sts.area.op.syncBy|%x.%08x.%x.%x Id|%08x\n", pMsg->hdr.b.opCode, pMsg->siReq.status, pMsg->siReq.area, pMsg->siReq.op, pMsg->siReq.syncby, pMsg->siReq.identifier);
        LutMsg_PushTail(FMSG_POOL_WAIT_SI, (LutMsg_t*)pMsg);
    }

}

DRAM_CODE void SyIn_DumpSiMap(void)
{
    uint32_t index, addr, offset, size, validTag, version;
    uint8_t* label;

    D_PRINTF("[SI  ] Memmap[0x%x]:\n", SYSINFO);
    D_PRINTF("[SI  ] Bit Label   Addr        Offset      Size        Version     ValidTag  Lock\n");
    D_PRINTF("[SI  ] --- ------  ----------  ----------  ----------  ----------  --------  ----\n");

    for(index = 0; index < cSiNumberOfArea; index++)
    {
        label    = (uint8_t*)&SYSINFO->d.Header.d.SubHeader[index].d.dwLabel;
        version  = SYSINFO->d.Header.d.SubHeader[index].d.dwVerNo;
        offset   = SYSINFO->d.Header.d.SubHeader[index].d.dwDataOffset;
        addr     = (uint32_t)SYSINFO + offset;
        size     = SYSINFO->d.Header.d.SubHeader[index].d.dwDataSize;
        validTag = SYSINFO->d.Header.d.SubHeader[index].d.dwValidTag;
        if(index == SYSINFO_SUBHEADER_MAIN_AREA_CNT)
        {
            D_PRINTF("[SI  ] ------------------------------- BODY -------------------------------------\n");
        }
        D_PRINTF("[SI  ] %3d (%c%c%c%c)  0x%08x  0x%08x  0x%08x  0x%08x  %08x  %d\n",
            index, *(label), *(label+1), *(label+2), *(label+3), addr, offset, size, version, validTag, ((gSysInfoMgr.lockAreaMask & BIT(index)) == 0));
    }

}

DRAM_CODE void SyIn_DumpAreaRollData(U32 area, U32 offset, U32 size)
{
    uint32_t addr, AreaOffset, validTag, version;
    uint8_t* label;

    label      = (uint8_t*)&SYSINFO->d.Header.d.SubHeader[area].d.dwLabel;
    AreaOffset = SYSINFO->d.Header.d.SubHeader[area].d.dwDataOffset;
    validTag   = SYSINFO->d.Header.d.SubHeader[area].d.dwValidTag;
    addr       = (uint32_t)SYSINFO + SYSINFO->d.Header.d.SubHeader[area].d.dwDataOffset + offset;
    D_PRINTF("[SI  ] SysInfo Area|%d(%c%c%c%c) Addr|0x%x Offset|0x%x Size|0x%x Tag|0x%08x\n",
            area, *(label), *(label+1), *(label+2), *(label+3), (uint32_t)SYSINFO + AreaOffset, offset, size, validTag);

    Debug_DumpMemU8((uint32_t)addr, size);
}

DRAM_CODE void SyIn_DumpRu2BlockTable(U32 level, U32 Pu, U32 Ru)
{
    U32 block, die, plane;

    D_PRINTF("[SI  ] Ru2Block num Ch.Ce.Lun.Plane|%d.%d.%d.%d Table[0x%x]:", gNfInfo.numCh, gNfInfo.numCe, gNfInfo.numLun, gNfInfo.numPlane, gRu2BlkTable->all);
    if (level == 0xA)
    {
        for (block = 0; block < SI_SLC_RU_PER_PU; block++)
        {
            D_PRINTF("\n Block[%04d]:", block);
            for(die = 0; die < gNfInfo.numDie; die++)
            {
                if((die & 0x7) == 0)
                {
                    D_PRINTF("\n  Die %16d %16d %16d %16d %16d %16d %16d %16d\n",
                        die, die + 1, die + 2, die + 3, die + 4, die + 5, die + 6, die + 7);
                    D_PRINTF("      ================ ================ ================ ================ ================ ================ ================ ================\n");
                    D_PRINTF("      ");
                }

                for(plane = 0; plane < SI_MAX_PL_PER_RU; plane++)
                {
                    U32 currIdx = SI_RU_2_BLOCK_IDX(die, block, plane);
                    D_PRINTF(" %03x", gRu2BlkTable->d.rList[currIdx]);
                }
                D_PRINTF(" ");
            }
        }
    }
    else if (level == 0xB)
    {
        U16 dieIndex[8];
        U16 count = 0;
        for (block = 0; block < SI_SLC_RU_PER_PU; block++)
        {
            D_PRINTF("\n Block[0x%x]:", block);
            for(die = 0; die < gNfInfo.numDie; die++)
            {
                for(plane = 0; plane < gNfInfo.numPlane; plane++)
                {
                    U32 currIdx = SI_RU_2_BLOCK_IDX(die, block, plane);
                    if (gRu2BlkTable->d.rList[currIdx] != block)
                    {
                        dieIndex[count]   = die;
                        count++;
                        break;
                    }
                }
                if ((count == 8) || (die == (gNfInfo.numDie - 1)))
                {
                    U8 idx;
                    D_PRINTF("\n    Die ");
                    for(idx = 0; idx < count; idx++)
                    {
                        D_PRINTF("%16d ", dieIndex[idx]);
                    }
                    D_PRINTF("\n        ");
                    for (idx = 0; idx < count; idx++)
                    {
                        D_PRINTF("================ ");
                    }
                    D_PRINTF("\n        ");
                    for (idx = 0; idx < count; idx++)
                    {
                        for (plane = 0; plane < SI_MAX_PL_PER_RU; plane++)
                        {
                            U32 currIdx = SI_RU_2_BLOCK_IDX(dieIndex[idx], block, plane);
                            D_PRINTF(" %03x", gRu2BlkTable->d.rList[currIdx]);
                        }
                        D_PRINTF(" ");
                    }
                    count = 0;
                }
            }
        }
    }
    D_PRINTF("\n");
    D_PRINTF("[SI  ] Partition Block\n");
    for (block = 0; block < SI_PARTITION_BLOCK_COUNT; block++)
    {
        D_PRINTF("[SI  ] [%2d] Die|%3d ch.ce.lun.pl|%d.%d.%d.%d %04d Dt.Bad|%d.%d\n",
           block,
           gRu2BlkTable->d.pList[block].die,
           DIE_TO_CH(gRu2BlkTable->d.pList[block].die),
           DIE_TO_CE(gRu2BlkTable->d.pList[block].die),
           DIE_TO_LN(gRu2BlkTable->d.pList[block].die),
           gRu2BlkTable->d.pList[block].plane,
           gRu2BlkTable->d.pList[block].block,
           gRu2BlkTable->d.pList[block].datetype,
           gRu2BlkTable->d.pList[block].bad);
    }
}

DRAM_CODE void SyIn_DumpPuRuPlBmp(U32 level, U32 Pu, U32 Ru)
{
    U32 block, die, plane;

    D_PRINTF("[SI  ] PURUPL BITMAP[0x%x]:", SYSINFO->d.PuRuPlBmp.all);
    if(level == 0xA)
    {
        for (block = 0; block < gNfInfo.numBlockLogical; block++)
        {
            D_PRINTF("\n Block[%04d]:", block);
            for (die = 0; die < gNfInfo.numDie; die++)
            {
                if((die & 0xF) == 0)
                {
                    D_PRINTF("\n  Die %4d %4d %4d %4d %4d %4d %4d %4d %4d %4d %4d %4d %4d %4d %4d %4d\n",
                        die, die + 1, die + 2, die + 3, die + 4, die + 5, die + 6, die + 7, die + 8, die + 9, die + 10, die + 11, die + 12, die + 13, die + 14, die + 15);
                    D_PRINTF("      ==== ==== ==== ==== ==== ==== ==== ==== ==== ==== ==== ==== ==== ==== ==== ====\n");
                    D_PRINTF("      ");
                }
                for (plane = 0; plane < SI_MAX_PL_PER_RU; plane++)
                {
                    D_PRINTF("%01d", GET_BIT(SYSINFO->d.PuRuPlBmp.all[SI_PU_RU_2_BYTEOFST(die,block)], SI_PU_RU_2_BITOFST(block,plane)));
                }
                D_PRINTF(" ");
            }
        }
        D_PRINTF("===========================================================\n");
    }
    else if(level == 0xB)
    {
        U32 blockIdx[16];
        U8  bitmap[16];
        U32 bitStart, count = 0, idx;
        for (die = 0; die < gNfInfo.numDie; die++)
        {
            count = 0;
            D_PRINTF("\n  Die[%d]:", die);
            for (block = 0; block < gNfInfo.numBlockLogical; block++)
            {
                bitStart        = SI_PU_RU_2_BITOFST(block, 0);
                blockIdx[count] = block;
                bitmap[count]   = GET_BITS(SYSINFO->d.PuRuPlBmp.all[SI_PU_RU_2_BYTEOFST(die, block)], (bitStart + 3), bitStart);

                if (bitmap[count] != (BIT(gNfInfo.numPlane)-1)) count++;

                if ((count == 16) || ((block == gNfInfo.numBlockLogical - 1) && (count != 0)))
                {
                    D_PRINTF("\n    Blk ");
                    for(idx = 0; idx < count; idx++)
                    {
                        D_PRINTF("%4d ", blockIdx[idx]);
                    }
                    D_PRINTF("\n        ");
                    for (idx = 0; idx < count; idx++)
                    {
                        D_PRINTF("==== ");
                    }
                    D_PRINTF("\n        ");
                    for (idx = 0; idx < count; idx++)
                    {
                        for (plane = 0; plane < SI_MAX_PL_PER_RU; plane++)
                        {
                            D_PRINTF("%01d", GET_BIT(bitmap[idx], plane));
                        }
                        D_PRINTF(" ");
                    }
                    count = 0;
                }
            }
        }
        D_PRINTF("\n===========================================================\n");
    }
    else if (level == 0xC)
    {
        U16 gBlkCnt[4];
        U16 bBlkCnt[4];
        U32 bitStart, idx, plane, min = 0xFFFF;

        for (die = 0; die < gNfInfo.numDie; die++)
        {
            for (plane = 0; plane < gNfInfo.numPlane; plane++)
            {
                gBlkCnt[plane] = 0;
                bBlkCnt[plane] = 0;

                for (block = 0; block < gNfInfo.numBlockLogical; block++)
                {
                    if(GET_BIT(SYSINFO->d.PuRuPlBmp.all[SI_PU_RU_2_BYTEOFST(die, block)], SI_PU_RU_2_BITOFST(block, plane)) )
                    {
                        gBlkCnt[plane]++;
                    }
                    else
                    {
                        bBlkCnt[plane]++;
                    };
                }
            }

            D_PRINTF("Die|%d G|%d %d B|%d %d\n",
                die, gBlkCnt[0], gBlkCnt[1],
                     bBlkCnt[0], bBlkCnt[1]);

            for (plane = 0; plane < gNfInfo.numPlane; plane++)
            {
                if (gBlkCnt[plane] <= min)
                    min = gBlkCnt[plane];
            }
        }
        D_PRINTF("min num of pl gblk|%d\n", min);
    }
    else if (level == 0xD)
    {
        U16 gBlkCnt[4], plBlkCnt[2];
        U32 bitStart, bitMap, idx, plane, min = 0xFFFF, min1 = 0xFFFF;

        for (die = 0; die < gNfInfo.numDie; die++)
        {
            gBlkCnt[3] = 0;
            gBlkCnt[2] = 0;
            gBlkCnt[1] = 0;
            gBlkCnt[0] = 0;

            for (block = 0; block < gNfInfo.numBlockLogical; block++)
            {
                bitStart = SI_PU_RU_2_BITOFST(block, 0);
                bitMap   = GET_BITS(SYSINFO->d.PuRuPlBmp.all[SI_PU_RU_2_BYTEOFST(die, block)], (bitStart + gNfInfo.numPlane - 1), bitStart);
                if (BIT_COUNT(bitMap) == 4)
                {
                    gBlkCnt[3]++;
                }
                else if (BIT_COUNT(bitMap) == 3)
                {
                    gBlkCnt[2]++;
                }
                else if (BIT_COUNT(bitMap) == 2)
                {
                    gBlkCnt[1]++;
                }
                else if (BIT_COUNT(bitMap) == 1)
                {
                    gBlkCnt[0]++;
                }
            }
            D_PRINTF("Die|%d num 1pl.2pl|%d %d\n",
                die, gBlkCnt[0], gBlkCnt[1]);
            if (gBlkCnt[0] + gBlkCnt[1] <= min)
            {
                min         = gBlkCnt[0] + gBlkCnt[1];
                plBlkCnt[0] = gBlkCnt[0];
                plBlkCnt[1] = gBlkCnt[1];
            }
            // if (gBlkCnt[1] <= min1)
            // {
            //     min1        = gBlkCnt[1];

            // }
        }
        D_PRINTF("min 1pl.2pl|%d.%d\n", plBlkCnt[0], plBlkCnt[1]);
    }
    else
    {
        D_PRINTF("===========================================================\n");
        D_PRINTF(" Die[%04d]Ru[%d]: ", Pu, Ru);
        for (plane = 0; plane < SI_MAX_PL_PER_RU; plane++)
        {
            D_PRINTF("%01d", GET_BIT(SYSINFO->d.PuRuPlBmp.all[SI_PU_RU_2_BYTEOFST(Pu, Ru)], SI_PU_RU_2_BITOFST(Ru, plane)));
        }
        D_PRINTF("===========================================================\n");
    }
}
#endif
