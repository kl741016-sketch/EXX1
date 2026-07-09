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
#include "HalSflash.h"
#include "SerialFlash.h"
// #include "DeviceTypes.h"
#include "Cache.h"
#include "FirmwareImage.h"
#include "Mathematics.h"
#include "HalApb.h"
#include "RegApb.h"
#include "SharedVarsSoc.h"
#include "FclFio.h"
#include "FclMgr.h"
#include "Media.h"
#include "ReadRetry.h"
#include "FirmwareConfig.h"
#include "CharIo.h"
#include "ErrorCodes.h"
#include "FirmwareImageDataTypes.h"
#include "TimBlock.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfoInit.h"
#if (DEBUGDUMP_ENABLE == ENABLE)
#include "DebugDump.h"
#endif
#include "TraceLogRecord.h"
/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) tSI_PAYLOAD *smSysInfoR8 = (tSI_PAYLOAD *)HW_DDR_R8SYSINFO_ADDR;
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) tSI_PAYLOAD *smSysInfoM7 = (tSI_PAYLOAD *)HW_DDR_M7SYSINFO_ADDR;
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) tSI_RU2BLOCK_TABLE* gRu2BlkTable = (tSI_RU2BLOCK_TABLE*)HW_DDR_R8SLCRMP_ADDR;

// #if ((_CPU_NAME_ == CPU_CORE) || (_CPU_NAME_ == CPU_HOST))
// #if(_CLUSTER_ == 0 && _CORE_ == 2)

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
tSI_MGR_INFO         gSysInfoMgr;
// #endif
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
// COMPILE_ASSERT(sizeof(gLutReqErrorFT) == (sizeof(LutReqDoneHandler_t) * BE_REQ_TYPE_COUNT), "gLutReqErrorFT size ERROR");

typedef enum
{
    RAID_CMD_NON,                         //  0
    RAID_CMD_XOR,                         //  1
    RAID_CMD_PARITYOUT,                   //  2
    RAID_CMD_XORONLY,                     //  3
    RAID_CMD_COUNT                        //  4
} SyInRaidCmd_t;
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

static void SyIn_DataSubHeader(void);
// static void SyIn_DataScratch(void);
static void SyIn_InitAlgorithm(void);
static U8   SyIn_CheckVersion(void);
static U8   SyIn_RestoreRemap(void);
static Error_t SyIn_CheckRemapIntegrity(uint8_t** loadAddr);

//NAND
static void SyIn_NorQIerase(U16 trunkIdx, U16 sectorStart, U16 sectorCnt, SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices);
static void SyIn_GetFreeSector(U16 trunkIdx, SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices);
static void SyIn_NandEmptyDetect(void);
static U8   SyIn_FullSeeker(void);
static U8   SyIn_PLPBlockRead(void);
static U8   SyIn_BankRead(void);
static void SyIn_UpdateBootInfo(void);
// static void SyIn_EraseShutDownInfo(void);

static void SyIn_PreRead(uint32_t area, Paa_t* readPaa, uint16_t* readDie, uint16_t* endDie, uint16_t* dummyPage, uint16_t* bank, uint8_t mute);
static FioJob_t* SyIn_NandPageRead(Paa_t readPaa, U16 die, U16 mute);
static FioJob_t* SyIn_PLPNandPageRead(Paa_t readPaa, U16 die, U16 mute);
static FioJob_t* SyIn_PLPRaidRecovery(FioJob_t* pJob, Paa_t plpPaa, U32 die, U32 startDie, U32 raidGroup);
static FioJob_t* SyIn_ParityOut(FioJob_t* pJob, uint32_t raidBuf, Paa_t raidPaa);
static FioJob_t* SyIn_DataOut(FioJob_t* pJob);
static FioJob_t* SyIn_SaveErrInfo(FioJob_t* pJob);
static uint8_t   SyIn_ChkBadBlock(Paa_t paa);
       U8   SyIn_CheckSync(U32 dwOperateArea, U8 bDir);
/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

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
void Mon_LoaderMonitor(void);

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
#if (_MEDIA_==MEDIA_NAND)
extern NfInfo_t gNfInfo;
#else
NfInfo_t gNfInfo;
#endif
uint32_t gSiNandAreaCount = cSiNandAreaCount;
PlpStateInfo_t gplpStateInfo;
PlpSIInfo_t    gPlpSIInfo;
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
uint32_t*      gRaidSlcReadBuf;
#endif

#if (SYSINFO_TRACELOG_ENABLE == TRUE)
#define SYIN_TL_BANK_INFO(OP, TIDX, BIDX)      SyIn_TraceLogBankInfo(OP, TIDX, BIDX, (uint32_t)__current_pc(), (uint32_t)__builtin_return_address(0))
#define SYIN_TL_COMMON_INFO(OP, SUB, PTR_PARA) SyIn_TraceLogCommonInfo(OP, SUB, PTR_PARA, (uint32_t)__current_pc(), (uint16_t)__LINE__, (uint32_t)__builtin_return_address(0))
#else
#define SYIN_TL_BANK_INFO(OP, TIDX, BIDX) do{}while(0)
#define SYIN_TL_COMMON_INFO(OP, PTR_PARA) do{}while(0)
#endif

void SyIn_TraceLogBankInfo(uint8_t opCode, uint8_t trunkIdx, uint8_t bankIdx, uint32_t function, uint32_t caller)
{
    TraceLogSIBankInfo_t traceLogSIBankInfo = {0};
    traceLogSIBankInfo.opCode    = opCode;
    traceLogSIBankInfo.bankType  = trunkIdx;
    traceLogSIBankInfo.BankIndex = bankIdx;
    traceLogSIBankInfo.badBankCount = gSysInfoMgr.badBankCnt;
    // traceLogSIBankInfo.lockMask = gSysInfoMgr.lockAreaMask;
    traceLogSIBankInfo.status = gSysInfoMgr.status;
    traceLogSIBankInfo.function = function;
    traceLogSIBankInfo.caller = caller;
    // traceLogSIBankInfo.eraseCnt = gSysInfoMgr.ec[bankIdx];
    TRACELOG_RECORD_INFO(cTrBankInfo, &traceLogSIBankInfo, sizeof(TraceLogSIBankInfo_t));
}

void SyIn_TraceLogCommonInfo(uint8_t opCode, uint8_t subOp, SyInLogPara_t *para, uint32_t function, uint16_t line, uint32_t caller)
{
    TraceLogSICommonLog_t tSICommonInfo = {0};
    tSICommonInfo.opCode = opCode;
    tSICommonInfo.subOp = subOp;
    tSICommonInfo.line = line;
    tSICommonInfo.function = function;
    tSICommonInfo.caller = caller;
    MEM_COPY(tSICommonInfo.param.dw, para, sizeof(SyInLogPara_t));
    TRACELOG_RECORD_INFO(cTrSysInfoCommon, &tSICommonInfo, sizeof(TraceLogSIBankInfo_t));
}
//-------------------------------------------------------------------
// Function     : Error_t SyIn_OneTimeInit(InitBootMode_t initMode)
// Description  : Initial SysInfo
// Input        : N/A
// return       : Error_t
//-------------------------------------------------------------------
Error_t SyIn_OneTimeInit(InitBootMode_t initMode)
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

    // #if (_MEDIA_==MEDIA_DRAM) || ((_CLUSTER_ == 0) && (_CORE_ == 2))
    Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] ReMap|0x%x SiMap R8.M7|0x%x.0x%x Size|%X.%X KB\n", gRu2BlkTable, smSysInfoR8, smSysInfoM7, SYSINFO_RU2BLOCKTABLE_SIZE/KBYTE, HW_DDR_SYSINFO_SIZE / KBYTE)); // TraceLogNote SiMap Info
    MEM_CLR(SYSINFO, HW_DDR_SYSINFO_SIZE);
    MEM_CLR(gRu2BlkTable, SYSINFO_RU2BLOCKTABLE_SIZE);
    // #endif

    // #if  (SYSINFO == ENABLE)//(_MEDIA_==MEDIA_NAND)// //&& ((_CLUSTER_ == 0) && (_CORE_ == 2))  &&
    MEM_CLR(&gSysInfoMgr, sizeof(tSI_MGR_INFO));
    gSysInfoMgr.eraseBank = WORD_MASK;

    gSysInfoMgr.pSIBuffer = (tSI_BUFFER_PAYLOAD*)DDR_AllocBuffer("SIBuffer",SYSINFO_CACHE_BUFFER_SIZE,  8);
    gSysInfoMgr.pSIAux    = (Aux_t*)DDR_AllocBuffer("SI Aux Buffer", SYSINFO_AUX_BUFFER_SIZE,  8);
    MEM_CLR(gSysInfoMgr.pSIBuffer, ALIGN_CEIL(SYSINFO_CACHE_BUFFER_SIZE, 8));
    MEM_CLR(gSysInfoMgr.pSIAux   , ALIGN_CEIL(SYSINFO_AUX_BUFFER_SIZE, 8));
    MEM_COPY(gSysInfoNandTable, gSysInfoNandInitTable, sizeof(tSI_NAND_TBL) * SYSINFO_NAND_AREA_MAX_NUM);

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    gRaidSlcReadBuf = (uint32_t*) DDR_AllocBuffer("RaidRBufSlc", MINISRU_PER_DIE * gNfInfo.numPlane * gNfInfo.sizeFullPage, 8);
    MEM_CLR(gRaidSlcReadBuf, ALIGN_CEIL(MINISRU_PER_DIE * gNfInfo.numPlane * gNfInfo.sizeFullPage, 8));
    MEM_CLR(&gPlpSIInfo.raidJobCnt, sizeof(gPlpSIInfo.raidJobCnt));
    MEM_CLR(&gPlpSIInfo.raidLastJobCnt, sizeof(gPlpSIInfo.raidLastJobCnt));
    MEM_CLR((void*)gPlpSIInfo.status, sizeof(uint32_t));
    gPlpSIInfo.raidtag = 0;
    #endif

    SyIn_InitAlgorithm();

    #if (_MEDIA_==MEDIA_NAND)
    if(SyIn_RestoreRemap())
    {
        if (SyIn_FullSeeker() != SYSINFO_ERR_NON)
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] DataScratch\n"));
            gSysInfoMgr.status |= SI_S_INIT_FROM_SCRATCH;
            #if (DEBUGDUMP_ENABLE == ENABLE)
                DebugDump_Trigger(MAIN_STOP_ROOTINFO_READ_ERROR, 0, 0, __FILE__, __LINE__);
            #endif
        }
    }
    else
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] DataScratch\n"));
        gSysInfoMgr.status |= SI_S_INIT_FROM_SCRATCH;
        #if (DEBUGDUMP_ENABLE == ENABLE)
            DebugDump_Trigger(MAIN_STOP_SYSDATA_READ_ERROR, 0, 0, __FILE__, __LINE__);
        #endif
    }
    #endif
    // SyIn_EraseShutDownInfo();
    if (gPlpSIInfo.status == SI_S_PLPSIXOR_FAIL)
    {
        #if (DEBUGDUMP_ENABLE == ENABLE)
            DebugDump_Trigger(MAIN_STOP_ROOTINFO_READ_ERROR, 0, 0, __FILE__, __LINE__);
        #endif
    }


    SyIn_UpdateBootInfo();
    // #endif

    Debug_Log(cLogSysInfo, cLogDebug, ("[SI_I] BootMgrBitMap|%x\n", gSysInfoMgr.status));
    return cEcNoError;
}

static Error_t SyIn_CheckRemapIntegrity(uint8_t** loadAddr)
{
    typedef struct{
        uint32_t addr;
        uint32_t buffer;
        uint8_t  crc32mismatch;
    }rmpInfo_t;
    rmpInfo_t rmpInfo[2]={{SFH_ADDR(REMAP), HW_DDR_R8DWFW_ADDR, 1},
                          {SFH_ADDR(REMAP) + ((SFH_SECTOR_CNT(REMAP) / 2) * SFLASH_SIZE_SECTOR), HW_DDR_R8DWFW_ADDR + ((SFH_SECTOR_CNT(REMAP) / 2) * SFLASH_SIZE_SECTOR), 1}};
    SfDeviceIndex_t            deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    tSI_RU2BLOCK_TABLE* rmpPtr = NULL;
    Error_t error = cEcNoError;
    uint32_t numOfBytes, calCrc;
    uint8_t idx, retry;

    // Check crc
    idx        = 0;
    retry      = 3;
    numOfBytes = SYSINFO_RU2BLOCKTABLE_SIZE;
    Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] Load Remap table\n"));
    while(idx < 2)
    {
        rmpPtr = (tSI_RU2BLOCK_TABLE*)rmpInfo[idx].buffer;
        if(HalSflash_Read(deviceId, (uint8_t*)rmpInfo[idx].buffer, rmpInfo[idx].addr, numOfBytes, pSfDevices) == cEcNoError)
        {
            if(rmpPtr->d.Tag == SI_TAG_RU2BLOCKRMP)
            {
                calCrc = CalcCrc32((uint8_t*)rmpPtr + offsetof(tSI_RU2BLOCK_TABLE, d.rList), (SYSINFO_RU2BLOCKTABLE_SIZE - offsetof(tSI_RU2BLOCK_TABLE, d.rList)));
                if(rmpPtr->d.CRC == calCrc)
                {
                    rmpInfo[idx].crc32mismatch = 0;
                }
                else
                {
                    Debug_Log(cLogSysInfo, cLogError, ("[SI_I] Remap Crc Error|0x%x != 0x%x\n", calCrc, rmpPtr->d.CRC)); //DebugDumpNote // TraceLogNote
                }
            }
            retry = 3;
            idx++;
        }
        else
        {
            if(retry-- == 0)
            {
                retry = 3;
                idx++;
            }
        }
    }


    if(rmpInfo[0].crc32mismatch || rmpInfo[1].crc32mismatch)
    {
        // One corruped
        if(rmpInfo[0].crc32mismatch ^ rmpInfo[1].crc32mismatch)
        {
            if(rmpInfo[1].crc32mismatch)
            {
                // copy 0 to 1
                error = SerialFlash_Copy(rmpInfo[0].addr, rmpInfo[1].addr, ((SFH_SECTOR_CNT(REMAP) / 2) * SFLASH_SIZE_SECTOR));
                Debug_Log(cLogSysInfo, cLogWarning, ("[SI_I] Fix main[%x]\n", error));
                *loadAddr = (uint8_t*)rmpInfo[0].buffer;
            }
            else
            {
                // copy 1 to 0
                error = SerialFlash_Copy(rmpInfo[1].addr, rmpInfo[0].addr, ((SFH_SECTOR_CNT(REMAP) / 2) * SFLASH_SIZE_SECTOR));
                Debug_Log(cLogSysInfo, cLogWarning, ("[SI_I] Fix backup[%x]\n", error));
                *loadAddr = (uint8_t*)rmpInfo[1].buffer;
            }
        }
        // All corruped
        else
        {
            // Error: No Remap exist
            Debug_Log(cLogSysInfo, cLogError, ("[SI_I] (Error)All Remap corrupted\n")); // TraceLogNote? // DebugDumpNote??
            error = cEcError;
        }
    }
    else
    {
        *loadAddr = (uint8_t*)rmpInfo[0].buffer;
    }

    if(error != cEcNoError)
    {
        Debug_Log(cLogSysInfo, cLogError, ("[SI_I] (error)Load Remap fail %x\n", error)); // TraceLogNote // DebugDumpNote
    }
    return error;
}

static U8 SyIn_RestoreRemap(void)
{
    uint32_t size   = SYSINFO_RU2BLOCKTABLE_SIZE;
    uint8_t success = false;
    uint8_t *pBuffer;
    // 1. Read Remap table
    if(SyIn_CheckRemapIntegrity(&pBuffer) == cEcNoError)
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] buffer=0x%x\n", pBuffer));
        SI_COPY_BUFFER(gRu2BlkTable, pBuffer, size);
        success = true;
    }
    Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] Restore Remap %s\n", (success ? "Pass" : "Fail")));

    return success;
}

static void SyIn_UpdateBootInfo(void)
{
    uint8_t trunkIdx;
    tSI_BOOT_INFO* pBootInfo = FirmwareConfig_GetSyInBootInfoPtr();

    for(trunkIdx = cSiTrunkMain; trunkIdx < cSiNumberOfTrunk; trunkIdx++)
    {
        pBootInfo->d.history[trunkIdx]     = gSysInfoMgr.history[trunkIdx];
        pBootInfo->d.progIdx[trunkIdx]     = gSysInfoMgr.progIdx[trunkIdx].all;
        pBootInfo->d.progDie[trunkIdx]     = gSysInfoMgr.progDie[trunkIdx];
        pBootInfo->d.readIdx[trunkIdx]     = gSysInfoMgr.readIdx[trunkIdx].all;
        pBootInfo->d.readDie[trunkIdx]     = gSysInfoMgr.readDie[trunkIdx];
        pBootInfo->d.quickIdx[trunkIdx]    = gSysInfoMgr.quickIdx[trunkIdx];
        pBootInfo->d.quickSector[trunkIdx] = gSysInfoMgr.quickSector[trunkIdx];
    }
    pBootInfo->d.mgrBitMap = gSysInfoMgr.status;
    pBootInfo->d.bootFromPLPTag = gSysInfoMgr.bootFromPLPTag;
    FirmwareConfig_UpdateCRC();
}

// static void SyIn_EraseShutDownInfo(void)
// {
//     SfDeviceIndex_t            deviceId = cSfDeviceIndex0;
//     SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
//     Error_t  error;
//     uint32_t addr     = SFH_SHUTDOWNINFO_BYTE;
//     uint8_t  retryCnt = 3;
//     if(HalSflash_EraseSector(deviceId, addr, SFH_SHUTDOWNINFO_COUNT, retryCnt, pSfDevices) == cEcNoError)
//     {
//         Debug_Log(cLogSysInfo, cLogInfo, ("[SI ] Erase ShutDown Info\n"));
//     }
// }
// #if(_CLUSTER_ == 0) && (_CORE_ == 2)
//-------------------------------------------------------------------
// Function     : SyIn_DeviceTypeHadler(void)
// Description  : Initial SysInfo
// Input        : N/A
// return       : void
//-------------------------------------------------------------------
static void SyIn_InitAlgorithm(void)
{
    SyIn_DataSubHeader();
    SyIn_BankInit(&gSysInfoMgr.bankMgr);
}
//-------------------------------------------------------------------
// Function     : static void SYSINFO_HeaderBuild(void)
// Description  : Fill DataSize & DataOffset to SubHeader
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
static void SyIn_DataSubHeader(void)
{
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
// Function     : static U16 SyIn_NandBankIdx(Paa_t paa, U16 die)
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

static Error_t SyIn_QIEraseAll(void)
{
    Error_t result = cEcNoError;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t histroyIdx, sAddr;

    // reserve last histroy sector
    histroyIdx = 0;
    do
    {
        if(gSysInfoMgr.quickSector[cSiTrunkMain] == (SFH_SECTOR_CNT(QUICK_IDX) - 1))
            gSysInfoMgr.quickSector[cSiTrunkMain] = 0;
        else
            gSysInfoMgr.quickSector[cSiTrunkMain]++;

        sAddr = SFH_ADDR(QUICK_IDX) + gSysInfoMgr.quickSector[cSiTrunkMain] * SFLASH_SIZE_SECTOR;
        if((result = HalSflash_EraseSector(deviceId, sAddr, 1, SYSINFO_NOR_PROG_RETRYCNT, pSfDevices)) == cEcNoError)
        {
            gSysInfoMgr.quickIdx[cSiTrunkMain]    = 0;
        }
        else
        {
            histroyIdx++;
        }
    } while((result != cEcNoError) && (histroyIdx < (SFH_SECTOR_CNT(QUICK_IDX) - 1)));

    return result;
}

static U32 SyIn_PLPNorSlotChk(void)
{
    SfDeviceIndex_t              deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t norAddr0 = SFH_PLPINFO_BYTE;
    uint32_t norAddr1 = SFH_PLPINFO_BYTE + SFLASH_SIZE_SECTOR;
    PlpNorTag_t tag0, tag1;
    HalSflash_Read(deviceId, (void*)&tag0, norAddr0 + sizeof(PlpStateInfo_t) + sizeof(PlpSDInfo_t), sizeof(PlpNorTag_t), pSfDevices);
    HalSflash_Read(deviceId, (void*)&tag1, norAddr1 + sizeof(PlpStateInfo_t) + sizeof(PlpSDInfo_t), sizeof(PlpNorTag_t), pSfDevices);

    if ((tag0.validTag == PLP_TAG_PLP) && (tag1.validTag == PLP_TAG_PLP))
    {
        ASSERT(tag0.SN != DWORD_MASK);
        ASSERT(tag1.SN != DWORD_MASK);
        if (tag0.SN > tag1.SN)
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[SN0]%d.%d\n", tag0.SN, tag1.SN));
            return norAddr0;
        }
        else if (tag1.SN > tag0.SN)
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[SN1]%d.%d\n", tag0.SN, tag1.SN));
            return norAddr1;
        }
        else
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[SN]%d.%d\n", tag0.SN, tag1.SN));
            HalSflash_EraseSector(deviceId, SFH_PLPINFO_BYTE, SFH_PLPINFO_COUNT, 3, pSfDevices);
            ASSERT(0);
        }
    }
    else if (tag0.validTag == PLP_TAG_PLP)
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[TAG0]%d\n", tag0.SN));
        return norAddr0;
    }
    else if (tag1.validTag == PLP_TAG_PLP)
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[TAG1]%d\n", tag1.SN));
        return norAddr1;
    }
    Debug_Log(cLogSysInfo, cLogInfo, ("[SN] ZERO match\n"));
    return norAddr0;
}
//-------------------------------------------------------------------
// Description  : Load header and body
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
static U8 SyIn_FullSeeker(void)
{
    SfDeviceIndex_t              deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    U8  error = SYSINFO_ERR_NOTEXIST;
    uint32_t norAddr = SyIn_PLPNorSlotChk();
    norAddr += sizeof(PlpStateInfo_t);

    #if (SYSINFO_TRACELOG_ENABLE == TRUE)
    TraceLogSIBootInfo_t traceLogSIBootInfo = {0};
    #endif
    
    if (HalSflash_Read(deviceId, (void*)&gPlpSIInfo.shutdownStatus, norAddr, sizeof(gPlpSIInfo.shutdownStatus), pSfDevices) == cEcNoError)
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("ShutDown status PLPSD.NormalSD|%x.%x\n", gPlpSIInfo.shutdownStatus.plpSD, gPlpSIInfo.shutdownStatus.normalSD));
        if (gPlpSIInfo.shutdownStatus.plpSD == SI_PLP_SHUTDOWN)
        {
            error = SyIn_PLPBlockRead(); // SPOR PLP block read
            Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] Read from PLP Block|0x%x\n", error));
            #if (SYSINFO_TRACELOG_ENABLE == TRUE)
            traceLogSIBootInfo.siRdSrc = BIT(SI_RD_PLP);
            traceLogSIBootInfo.siRdErr = BIT(error);
            TRACELOG_RECORD_INFO(cTrSIBootStatus, &traceLogSIBootInfo, sizeof(TraceLogSIBootInfo_t));
            #endif
        }
        else if (gPlpSIInfo.shutdownStatus.normalSD == SI_NORMAL_SHUTDOWN)
        {
            error = SyIn_BankRead(); // Normal Shutdown SysInfo bank read
            Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] Read from SysInfo Bank|0x%x\n", error));
            #if (SYSINFO_TRACELOG_ENABLE == TRUE)
            traceLogSIBootInfo.siRdSrc = BIT(SI_RD_BANK);
            traceLogSIBootInfo.siRdErr = BIT(error);
            TRACELOG_RECORD_INFO(cTrSIBootStatus, &traceLogSIBootInfo, sizeof(TraceLogSIBootInfo_t));
            #endif
        }
        else
        {
            #if (!(CHK_FW_TYPE(FW_AGING)))
            error = SyIn_BankRead();
            Debug_Log(cLogSysInfo, cLogWarning, ("[SI_I] Unexpected status\n"));
            #if (DEBUGDUMP_ENABLE == ENABLE)
                DebugDump_Trigger(MAIN_STOP_PANIC, 0, 0, __FILE__, __LINE__);
            #endif
            #endif
        }
    }

    if (SYSINFO->d.MiscData.d.NandInfo.d.NFInfoTag != SI_NAND_INFO_TAG)
    {
        SYSINFO->d.MiscData.d.NandInfo.d.NFInfoTag = SI_NAND_INFO_TAG;
        MEM_COPY(&SYSINFO->d.MiscData.d.NandInfo.d.NandFlashInfo, &gNfInfo, sizeof(NfInfo_t));
    }

    return error;
}
static U8 SyIn_BankRead(void)
{
    U32 siAreaMaskAll, siRsvdAreaMask = 0;
    U16 idx;
    U8  error = SYSINFO_ERR_NOTEXIST;

    error    = SyIn_NorQIsearch(FALSE);
    if (error) Debug_Log(cLogSysInfo, cLogError, ("[SI_I] QuickSearch NG status|0x%x\n", error));

    if (error == SYSINFO_ERR_UNKNOWN)
    {
    #if SI_QUICKSEARCH == TRUE
        if (SyIn_QIEraseAll() != cEcNoError)
        {
            Debug_Log(cLogSysInfo, cLogError, ("[SI_I] Nor erase all QS sector fail 0x%x\n", error));
        }
        else
        {
            Debug_Log(cLogSysInfo, cLogAllLevels, ("[SI_I] QS Erase Done Current Sector|%d,Idx|%d, HS|0x%x\n",
                gSysInfoMgr.quickSector[cSiTrunkMain], gSysInfoMgr.quickIdx[cSiTrunkMain], gSysInfoMgr.history[cSiTrunkMain]));
        }
    #endif
        error = SyIn_NandSearch();
        if (error) Debug_Log(cLogSysInfo, cLogError, ("[SI_I] HistorySearch NG status|0x%x\n", error));
    }

    if (error == SYSINFO_ERR_NON)
    {
        gSiNandAreaCount = SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount;
        siAreaMaskAll    = SYSINFO->d.MiscData.d.InfoMgr.d.SiAreaMaskAll;
        MEM_COPY(gSysInfoNandTable, SYSINFO->d.MiscData.d.InfoMgr.d.NandTbl, sizeof(tSI_NAND_TBL) * gSiNandAreaCount);
        Debug_Log(cLogSysInfo, cLogDebug, ("NandAreaCount|%x\n",SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount));

        for(idx = 0; idx < gSiNandAreaCount; idx++)
        {
            nandSync[idx].nandArea    = SYSINFO->d.MiscData.d.InfoMgr.d.NandSync[idx].nandArea;
            nandSync[idx].nandTblMask = SYSINFO->d.MiscData.d.InfoMgr.d.NandSync[idx].nandTblMask;
            Debug_Log(cLogSysInfo, cLogDebug, ("[SI_I] idx|%d Dummy.Page.Offset|0x%x.0x%x.0x%x\n",
                idx, gSysInfoNandTable[idx].dwPageDummy, gSysInfoNandTable[idx].dwPageCnt, gSysInfoNandTable[idx].dwOffset));
            Debug_Log(cLogSysInfo, cLogDebug, ("[SI_I] idx|%d nandArea.nandTblMask|0x%x.0x%x\n",
                idx, nandSync[idx].nandArea, nandSync[idx].nandTblMask));
        }
        error = SyIn_NandFullRead(siAreaMaskAll, TRUE);
    }

    return error;
}
static U8 SyIn_PLPBlockRead(void)
{
    U32 siAreaMaskAll, siRsvdAreaMask = 0;
    U16 idx;
    U8  error = SYSINFO_ERR_NOTEXIST;
    U8  plpNorError, plpError = cEcError;


    #if (!(CHK_FW_TYPE(FW_AGING)))
    #if(SYSINFO_PLP_READ == TRUE)
    plpNorError = SyIn_PLPSISearch();

    if(plpNorError == SYSINFO_ERR_NON)
    {
        plpError = SyIn_NandFullPLPRead(gPlpSIInfo.opAreaMask, TRUE);
    }

    if(plpError == cEcNoError)
    {
        error = SyIn_NorQIsearch(TRUE);
        if (error)
        {
            Debug_Log(cLogSysInfo, cLogError, ("[SI_I] QuickSearch NG status|0x%x\n", error));
            #if (DEBUGDUMP_ENABLE == ENABLE)
                DebugDump_Trigger(MAIN_STOP_ROOTINFO_READ_ERROR, 0, 0, __FILE__, __LINE__);
            #endif
        }
        if (error == SYSINFO_ERR_NON)
        {
            gSiNandAreaCount = SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount;
            MEM_COPY(gSysInfoNandTable, SYSINFO->d.MiscData.d.InfoMgr.d.NandTbl, sizeof(tSI_NAND_TBL) * gSiNandAreaCount);
            siAreaMaskAll = SYSINFO->d.MiscData.d.InfoMgr.d.SiAreaMaskAll;
            siRsvdAreaMask = ~(siAreaMaskAll & gPlpSIInfo.opAreaMask) & siAreaMaskAll;
            if (siRsvdAreaMask)
            {
                error = SyIn_NandFullRead(siRsvdAreaMask, TRUE);
            }

            if (error == SYSINFO_ERR_NON)
            {
                BIT_CLR(gPlpSIInfo.status, SI_S_PLPSIREAD_DONE);
                if (!(gPlpSIInfo.status & SI_S_PLPSIREAD_DONE))
                {
                    gSysInfoMgr.bootFromPLPTag = SI_TAG_BPLP;
                }
            }
            else Debug_Log(cLogSysInfo, cLogError, ("[SI_I] Sysinfo Read Reserved Area Error|0x%x\n", error));
        }
        else //unknown , not exist
        {
            if (error == SYSINFO_ERR_UNKNOWN)
            {
                #if (DEBUGDUMP_ENABLE == ENABLE)
                    DebugDump_Trigger(MAIN_STOP_ROOTINFO_READ_ERROR, 0, 0, __FILE__, __LINE__);
                #endif
            }
            if (error == SYSINFO_ERR_NOTEXIST)
            {
                MEM_CLR(SYSINFO, HW_DDR_SYSINFO_SIZE);
                if (SYSINFO->d.MiscData.d.NandInfo.d.NFInfoTag != SI_NAND_INFO_TAG)
                {
                    SYSINFO->d.MiscData.d.NandInfo.d.NFInfoTag = SI_NAND_INFO_TAG;
                    MEM_COPY(&SYSINFO->d.MiscData.d.NandInfo.d.NandFlashInfo, &gNfInfo, sizeof(NfInfo_t));
                }
                return error;
            }
        }
    }
    #endif
    if (error != SYSINFO_ERR_NON)
    #endif
    {
        error    = SyIn_NorQIsearch(FALSE);
        if (error) Debug_Log(cLogSysInfo, cLogError, ("[SI_I] QuickSearch NG status|0x%x\n", error));

        if (error == SYSINFO_ERR_UNKNOWN)
        {
        #if SI_QUICKSEARCH == TRUE
            if (SyIn_QIEraseAll() != cEcNoError)
            {
                Debug_Log(cLogSysInfo, cLogError, ("[SI_I] Nor erase all QS sector fail 0x%x\n", error));
            }
            else
            {
                Debug_Log(cLogSysInfo, cLogAllLevels, ("[SI_I] QS Erase Done Current Sector|%d,Idx|%d, HS|0x%x\n",
                    gSysInfoMgr.quickSector[cSiTrunkMain], gSysInfoMgr.quickIdx[cSiTrunkMain], gSysInfoMgr.history[cSiTrunkMain]));
            }
        #endif
            error = SyIn_NandSearch();
            if (error) Debug_Log(cLogSysInfo, cLogError, ("[SI_I] HistorySearch NG status|0x%x\n", error));
        }

        if (error == SYSINFO_ERR_NON)
        {
            gSiNandAreaCount = SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount;
            siAreaMaskAll    = SYSINFO->d.MiscData.d.InfoMgr.d.SiAreaMaskAll;
            MEM_COPY(gSysInfoNandTable, SYSINFO->d.MiscData.d.InfoMgr.d.NandTbl, sizeof(tSI_NAND_TBL) * gSiNandAreaCount);
            Debug_Log(cLogSysInfo, cLogDebug, ("NandAreaCount|%x\n",SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount));

            for(idx = 0; idx < gSiNandAreaCount; idx++)
            {
                nandSync[idx].nandArea    = SYSINFO->d.MiscData.d.InfoMgr.d.NandSync[idx].nandArea;
                nandSync[idx].nandTblMask = SYSINFO->d.MiscData.d.InfoMgr.d.NandSync[idx].nandTblMask;
                Debug_Log(cLogSysInfo, cLogDebug, ("[SI_I] idx|%d Dummy.Page.Offset|0x%x.0x%x.0x%x\n",
                    idx, gSysInfoNandTable[idx].dwPageDummy, gSysInfoNandTable[idx].dwPageCnt, gSysInfoNandTable[idx].dwOffset));
                Debug_Log(cLogSysInfo, cLogDebug, ("[SI_I] idx|%d nandArea.nandTblMask|0x%x.0x%x\n",
                    idx, nandSync[idx].nandArea, nandSync[idx].nandTblMask));
            }
            error = SyIn_NandFullRead(siAreaMaskAll, TRUE);
        }
    }

    return error;
}
// #if SYSINFO_MEDIA_OPERATION_NAND == TRUE
// #if SI_QUICKSEARCH == TRUE
//-------------------------------------------------------------------
// Description  : erase quick iindex sector
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
static void SyIn_NorQIerase(U16 trunkIdx, U16 sectorStart, U16 sectorCnt, SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices)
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
    Error_t error       = cEcNoError;
    U32     sectorStart = SFH_SECTOR(QUICK_IDX);
    U32     sectorCnt   = SFH_SECTOR_CNT(QUICK_IDX);
    U8      retry       = sectorCnt;

    ASSERT(gSysInfoMgr.eraseBmpSector[trunkIdx]);
    if(trunkIdx == cSiTrunkBody) ASSERT(0);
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
        if ((BIT_COUNT(gSysInfoMgr.eraseBmpSector[trunkIdx]) < SYSINFO_NOR_ERASE_CNT) ) //&& PLP_GET_STATUS()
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
    } while (retry--);
}

// #endif    // SI_QUICKSEARCH == TRUE


static void SyIn_ProcJobComplete(void)
{
    #if (_MEDIA_==MEDIA_NAND)
    FioJob_t   *pJob;

    pJob = Fio_PopJob(FIO_JOB_POOL_DONE);

    #if (PLPSIRECOVERY_ENABLE == TRUE)
    if (pJob->sq.css == CACHE_PLPSYSINFO /*&& gPlpSIInfo.areaNandIdx == cSiNandAreaPumgrIdx*/)
    {
        pJob->reqHdr.status |= FIO_S_UNC_ERR;
    }
    #endif

    if (pJob->sq.css == CACHE_SYSINFO)
    {
        if ((pJob->reqHdr.status & FIO_ERR_HANDLE_MASK) == 0)
        {
            SI_SET_READBMPDONE(DIE_TO_CH(pJob->reqHdr.die) % SI_DPB, SI_RID2PLANE(pJob->reqHdr.rid));
        }
        Fio_PushJob(FIO_JOB_POOL_FREE, pJob);
    }

    if (pJob->sq.css == CACHE_PLPSYSINFO)
    {
        if ((pJob->reqHdr.status & FIO_ERR_HANDLE_MASK) != 0)
        {
            if (gPlpSIInfo.raidtag != SI_TAG_XOR)
            {
                pJob = SyIn_SaveErrInfo(pJob);
                Debug_Log(cLogSysInfo, cLogDebug, ("error bufferAddr|%x paaAddr|%x\n", gPlpSIInfo.errJobBufAddr[pJob->sq.raidGroup], gPlpSIInfo.localJob[pJob->sq.raidGroup].sq.paaAddr));
            }
        }

        if ((pJob->reqHdr.status & FIO_ERR_HANDLE_MASK) == 0 && (gPlpSIInfo.raidtag != SI_TAG_XOR))
        {
            Fio_PushJob(FIO_JOB_POOL_FREE, pJob);
            Debug_Log(cLogSysInfo, cLogDebug, ("[Normal] die|%d SI_RID|%d 2PLANE|%d\n", pJob->reqHdr.die, pJob->reqHdr.rid, SI_RID2PLANE(pJob->reqHdr.rid)));
        }
        else if ((pJob->reqHdr.status & FIO_ERR_HANDLE_MASK) != 0 && (gPlpSIInfo.raidtag == SI_TAG_XOR) && (pJob->sq.raidGroup == 1))
        {
            Paa_t     curPaa;
            FioJob_t* pXorJob    = NULL;
            Fio_PushJob(FIO_JOB_POOL_FREE, pJob);

            uint32_t errDie    = pJob->reqHdr.die;
            uint32_t cmdIdx    = pJob->reqHdr.rid;
            uint32_t raidGroup = pJob->sq.raidGroup;

            gPlpSIInfo.startDie  = MINISRU_GET_FIRST_DIE(errDie);
            curPaa.all           = gPlpSIInfo.localJob.sq.paaAddr;

            if(curPaa.b.page == gplpStateInfo.plpLastRaidWl) gPlpSIInfo.raidParityOut = FALSE;

            Debug_Log(cLogSysInfo, cLogDebug, ("[XOR] error StartDie|%d errDie|%d Paa|%x.%x CH.CE.LUN|%2d.%2d.%2d blk|%d plane|%d page|%3d RGroup|%d fid|%d area|%d\n", gPlpSIInfo.startDie, errDie, pJob->sq.paaAddr, gPlpSIInfo.localJob.sq.paaAddr, DIE_TO_CH(pJob->reqHdr.die), DIE_TO_CE(pJob->reqHdr.die), DIE_TO_LN(pJob->reqHdr.die), curPaa.b.block, curPaa.b.plane, curPaa.b.page, raidGroup, pJob->fid, gPlpSIInfo.areaNandIdx));

            SyIn_PLPRaidRecovery(pXorJob, (Paa_t)pJob->sq.paaAddr, gPlpSIInfo.startDie, errDie, raidGroup);
        }
    }

    if (gPlpSIInfo.raidtag == SI_TAG_XOR)
    {
        if((pJob->sq.css == CACHE_PLPSIRECOVERY) && (pJob->reqHdr.status & FIO_ERR_HANDLE_MASK) == 0)
        {
            Paa_t     raidPaa;
            FioJob_t* pErrJob = (FioJob_t*)&gPlpSIInfo.localJob;
            raidPaa.all = pErrJob->sq.paaAddr;
            if (gPlpSIInfo.raidJobCnt == gplpStateInfo.miniSruBadBlkBmp.remainCnt || (raidPaa.b.page == gplpStateInfo.plpLastRaidWl && gPlpSIInfo.raidParityOut == TRUE))
            {
                uint32_t  raidBuf, die;

                Fio_PushJob(FIO_JOB_POOL_FREE, pJob);

                Debug_Log(cLogSysInfo, cLogDebug, ("[PARITYOUT] error errDie|%d Paa|%x.%x CH.CE.LUN|%2d.%2d.%2d blk|%d plane|%d page|%3d rid|%d RGroup|%d\n",
                                                pErrJob->reqHdr.die, pErrJob->sq.paaAddr, raidPaa.all,
                                                DIE_TO_CH(pErrJob->reqHdr.die), DIE_TO_CE(pErrJob->reqHdr.die), DIE_TO_LN(pErrJob->reqHdr.die),
                                                raidPaa.b.block, raidPaa.b.plane, raidPaa.b.page, pErrJob->reqHdr.rid, pErrJob->sq.raidGroup));
                die         = pErrJob->reqHdr.die;
                raidBuf     = (U32)(gRaidSlcReadBuf) + ((die % MINISRU_PER_DIE) * gNfInfo.sizeFullPage + raidPaa.b.plane * gNfInfo.sizeFullPage);
                SyIn_ParityOut(pErrJob, raidBuf, raidPaa);
            }
            else if (gPlpSIInfo.raidJobCnt != gplpStateInfo.miniSruBadBlkBmp.remainCnt)
            {
                uint32_t errDie = gPlpSIInfo.localJob.reqHdr.die;
                uint32_t die = pJob->reqHdr.die;

                die++;
                SyIn_PLPRaidRecovery(pJob, (Paa_t)pJob->sq.paaAddr, die, errDie, pJob->sq.raidGroup);
            }
        }
        else if (pJob->sq.css == CACHE_PLPRAIDDATAOUT)
        {
            pJob = SyIn_DataOut(pJob);
            Fio_PushJob(FIO_JOB_POOL_FREE, pJob);
        }
        else if((pJob->sq.css == CACHE_PLPRAIDDATAOUT || pJob->sq.css == CACHE_PLPSIRECOVERY) && (pJob->reqHdr.status & FIO_ERR_HANDLE_MASK) != 0)
        {
            if (pJob->sq.css == CACHE_PLPSIRECOVERY)
            {
                Debug_Log(cLogSysInfo, cLogError, ("[XOR] Raid Recovery Fail!! Stop XOR\n"));
            }
            else if (pJob->sq.css == CACHE_PLPRAIDDATAOUT)
            {
                Debug_Log(cLogSysInfo, cLogError, ("[PARITYOUT] Raid ParityOut Fail!! Stop Parityout\n"));
            }
            gPlpSIInfo.status = SI_S_PLPSIXOR_FAIL;
            Fio_PushJob(FIO_JOB_POOL_FREE, pJob);
        }
    }
    else if (gPlpSIInfo.raidtag == SI_TAG_XOR && pJob->sq.raidGroup != 1)
    {
        Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
    }
#endif
}

void SyIn_JobWait(uint32_t jobCnt)
{
    uint32_t    timer, timeout = 1000; //1 sec
    TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();

    #if (_MEDIA_==MEDIA_NAND)
    // Debug_Log(cLogSysInfo, cLogDebug, ("[SI_I] SyInJobWait issue.Done.WaitCnt|%x.%x.%x\n", gFioJobInfo->jobIssueCnt, gFioJobInfo->jobDoneCnt, gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT]));
    while((gFioJobInfo->jobIssueCnt != gFioJobInfo->jobDoneCnt) || (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT]) || (gRRJobCnt[RR_JOB_POOL_BUSY]) || (gPlpSIInfo.raidtag == SI_TAG_XOR) || gFioJobInfo->jobCnt[FIO_JOB_POOL_DONE])
    {
        // if((gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT]))
        // {
        //     Debug_Log(cLogSysInfo, cLogDebug, ("[SI_I] issue.Done.WaitCnt|%x.%x.%x\n", gFioJobInfo->jobIssueCnt, gFioJobInfo->jobDoneCnt, gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT]));
        // }
        if (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT] > 0)
        {
            Media_ProcessJob();
        }

        Fcl_HandleIoCmdCompletion();

        if (gRRJobCnt[RR_JOB_POOL_BUSY] > 0)
        {
            AplReadRetry_Entrance();
        }

        if (gFioJobInfo->jobCnt[FIO_JOB_POOL_DONE])
        {
            SyIn_ProcJobComplete();
        }

        if(gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE] >= jobCnt)
        {
            break;
        }
        #if(1)
        {
            timer = HalTimer_GetElapsedTimeMsec(lastTick);
            if(timer >= timeout)
            {
                Debug_Log(cLogSysInfo, cLogWarning, ("BE NO BACK! readBmpIssue.readBmpDone|%x|%x\n",
                    U64_TO_U32_L(gSysInfoMgr.readBmpIssue),
                    U64_TO_U32_L(gSysInfoMgr.readBmpDone)));
                D_PRINTF("================================================\n");
                Fio_DumpFclInfo(0);
                D_PRINTF("================================================\n");
                Fio_DumpJobInfo(1);
                Mon_LoaderMonitor();
            }
        }
        #endif
    }
    #endif
    // Debug_Log(cLogSysInfo, cLogDebug, ("[SI_I] WAIT COMP issue.Done.WaitCnt|%x.%x.%x\n", gFioJobInfo->jobIssueCnt, gFioJobInfo->jobDoneCnt, gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT]));
}

static void SyIn_PreRead(uint32_t area, Paa_t* readPaa, uint16_t* readDie, uint16_t* endDie, uint16_t* dummyPage, uint16_t* bank, uint8_t mute)
{
    uint32_t nandIdx;

    nandIdx = LOG2(area);
    if (nandIdx != DWORD_MASK)
    {
        BIT_CLR(gSysInfoMgr.opAreaNand, BIT(nandIdx));

        readPaa->all = (nandIdx == cSiNandAreaMainIdx) ? gSysInfoMgr.readIdx[cSiTrunkMain].all : gSysInfoMgr.d.BodyRec[nandIdx].all;
        *readDie     = (nandIdx == cSiNandAreaMainIdx) ? gSysInfoMgr.readDie[cSiTrunkMain]     : LEH_TO_DIE(gSysInfoMgr.d.BodyRec[nandIdx].b.lun, gSysInfoMgr.d.BodyRec[nandIdx].b.ce, gSysInfoMgr.d.BodyRec[nandIdx].b.ch);;
        *endDie      = *readDie + SI_DPB;
        *dummyPage   = gSysInfoNandTable[nandIdx].dwPageDummy;
        *bank        = SyIn_NandBankIdx(*readPaa, *readDie);

        gSysInfoMgr.areaNandIdx  = nandIdx;
        gSysInfoMgr.readBmpIssue = 0;
        gSysInfoMgr.readBmpDone  = 0;
        gSysInfoMgr.dataStep     = 0;
        gSysInfoMgr.numJob       = gSysInfoNandTable[nandIdx].dwPageCnt;
        gSysInfoMgr.doneJob      = 0;

        // if (mute == FALSE)
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] RI[%d-%d.%4X.%3X] DS|%3d NJ|%d NID|%d DPB|%d\n",
                                               *readDie,
                                               *endDie,
                                               readPaa->b.block,
                                               readPaa->b.page,
                                               gSysInfoMgr.dataStep,
                                               gSysInfoMgr.numJob,
                                               gSysInfoMgr.areaNandIdx,
                                               gSysInfoMgr.bankMgr.bankInfo.diePerBank));
        }
    }
}
//-------------------------------------------------------------------
// Function     : static void SyIn_NandFullRead(void)
// Description  : Sysinfo Verification
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
U8 SyIn_NandFullRead(U32 area, U8 mute)
{
    Paa_t readPaa;
    U32  source, dest, size, dummyOffset = 0;
    U16  ch, pl, bank, issueJob = 0, readDie, endDie, dummyPage, readCount = 0;
    U8   plane = 0, nandIdx;

    for(nandIdx = 0; nandIdx < gSiNandAreaCount; nandIdx++)
    {
        if (area & nandSync[nandIdx].nandTblMask)
        {
            gSysInfoMgr.opAreaNand |= nandSync[nandIdx].nandArea;
        }
    }

    gSysInfoMgr.dataStep = gSysInfoMgr.numJob = 0;
    SyIn_JobWait(FIO_JOB_NUM);
    //
    //
    while(gSysInfoMgr.opAreaNand || (gSysInfoMgr.numJob != gSysInfoMgr.dataStep))
    {
        if(gSysInfoMgr.dataStep == gSysInfoMgr.numJob)
        {
            SyIn_PreRead(gSysInfoMgr.opAreaNand, &readPaa, &readDie, &endDie, &dummyPage, &bank, mute);
            if (dummyPage) dummyOffset = (dummyPage * 16 * KBYTE);
        }

        if(dummyPage)
        {
            dummyPage--;
            SI_SET_READBMP(DIE_TO_CH(readDie), readPaa.b.plane);
            SI_SET_READBMPDONE(DIE_TO_CH(readDie), readPaa.b.plane);
        }
        else
        {
            readCount++;
            SyIn_NandPageRead(readPaa, readDie, mute);
        }

        gSysInfoMgr.dataStep++;
        if(++plane == gNfInfo.numPlane)
        {
            plane           = 0;
            readPaa.b.page -= (gSysInfoMgr.dataStep % SI_PRB) ? 0 : 1;
            if (++readDie == endDie)
            {
                readDie = SI_GET_SDIE_BY_BANK(bank);
            }
            issueJob++;
        }
        readPaa.b.plane = plane;

        if (BIT_COUNT(gSysInfoMgr.readBmpIssue) == SI_PRB)
        {
            SyIn_JobWait(FIO_JOB_NUM);
            if (gSysInfoMgr.readBmpIssue != gSysInfoMgr.readBmpDone)
            {
                uint8_t backup = 0, result = BYTE_MASK;

                while(++backup < SYSINFO_NAND_COUNT_ACCUM)
                {
                    Debug_Log(cLogSysInfo, cLogWarning, ("[SI_I] rdBmpIssue.rdBmpDone|0x%x.0x%x\n",
                              U64_TO_U32_L(gSysInfoMgr.readBmpIssue), U64_TO_U32_L(gSysInfoMgr.readBmpDone)));
                    gSysInfoMgr.dataStep -= SI_PRB;
                    readPaa.b.page       += 1;
                    for (ch = 0; ch < SI_DPB; ch++)
                    {
                        for(pl = 0; pl < gNfInfo.numPlane; pl++)
                        {
                            if (SI_CHK_READBMPDONE(ch, pl) == 0)
                            {
                                readPaa.b.plane = pl;
                                SyIn_NandPageRead(readPaa, (SI_GET_SDIE_BY_BANK(bank) + ch + (SYSINFO_NAND_BANK_BACKUP_SHIFT * backup)), mute);
                            }
                            gSysInfoMgr.dataStep++;
                        }
                    }
                    readPaa.b.plane       = 0;
                    readPaa.b.page       -= 1;
                    SyIn_JobWait(FIO_JOB_NUM);
                    if (gSysInfoMgr.readBmpIssue != gSysInfoMgr.readBmpDone) // Only check backup Bmp.
                    {
                        Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] READ Backup|%d fail\n", backup));
                        Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] rdBmpIssue.rdBmpDone|0x%x.0x%x\n",
                              U64_TO_U32_L(gSysInfoMgr.readBmpIssue), U64_TO_U32_L(gSysInfoMgr.readBmpDone)));
                    }
                    else
                    {
                        Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] READ Backup|%d Success\n", backup));
                        result = 0;
                        break;
                    }
                }

                if (result)
                {
                    Debug_Log(cLogSysInfo, cLogError, ("[SI_I] SYSINFO_ERR_READ\n"));
                    return SYSINFO_ERR_READ;
                }
            }

            source = (U32)(gSysInfoMgr.pSIBuffer) + ((gSysInfoMgr.dataStep - SI_PRB) % SI_PAGE_STEP_BUFFER * SI_PAA_PER_PL * gNfInfo.sizeFrag) + dummyOffset;
            dest   = (U32)(SYSINFO)               + ((gSysInfoMgr.dataStep - SI_PRB)                       * SI_PAA_PER_PL * gNfInfo.sizeFrag) + gSysInfoNandTable[gSysInfoMgr.areaNandIdx].dwOffset;
            size   = readCount * SI_PAA_PER_PL * gNfInfo.sizeFrag;

            if (mute == FALSE)
            {
                Debug_Log(cLogSysInfo, cLogDebug, ("[SI_I] Issue.num|%d.%d Copy 0x%x to 0x%x size|0x%x\n", issueJob, gSysInfoMgr.numJob, source, dest, size));
            }
            SI_COPY_BUFFER(dest, source, size);

            gSysInfoMgr.readBmpIssue = 0;
            gSysInfoMgr.readBmpDone  = 0;
            readCount   = 0;
            dummyOffset = 0;
        }
    }

    gSysInfoMgr.dataStep = 0;
    if (area & nandSync[cSiNandAreaMainIdx].nandTblMask)
    {
        return (SYSINFO->d.Header.d.MainHeader.d.dwTag == SI_TAG_SYSINFO) ? SYSINFO_ERR_NON : SYSINFO_ERR_READ_HEADER;
    }
    else return SYSINFO_ERR_NON;

}

U8 SyIn_NandFullPLPRead(U32 area, U8 mute)
{
    // read plp block //
    Paa_t plpPaa, raidPaa;
    U32   source, dest, size, sRu;
    U16   issuejob = 0, readcount = 0, die, paaDie, block, startDie;
    U8    plane = 0, nandarea, dieIdx, areaIdx = SI_PLP_AREA_COUNT;
    Error_t error;

    for (uint8_t idx = 0; idx < areaIdx; idx++)
    {
        Debug_Log(cLogSysInfo, cLogDebug, ("[SI ] NandArea|%x AUCNT[%x] StartPaa|%x\n", gPlpSIInfo.opAreaMask, gplpStateInfo.areaPLPSI[idx].auCnt, gplpStateInfo.areaPLPSI[idx].startPaa.all));
    }

    for(nandarea = 0; nandarea < gSiNandAreaCount; nandarea++)
    {
        if(gPlpSIInfo.opAreaMask & nandSync[nandarea].nandTblMask)
        {
            gPlpSIInfo.opAreaNand |= nandSync[nandarea].nandArea;
        }
    }

    gPlpSIInfo.dataStep = gPlpSIInfo.numJob = 0;
    SyIn_JobWait(FIO_MAX_JOB_NUM);
    while(gPlpSIInfo.opAreaNand || (gPlpSIInfo.numJob != gPlpSIInfo.dataStep))
    {
        if (gPlpSIInfo.status == SI_S_PLPSIXOR_FAIL)
        {
            break;
        }
        if(gPlpSIInfo.dataStep == gPlpSIInfo.numJob)
        {
            areaIdx--;
            if (gplpStateInfo.areaPLPSI[areaIdx].tag == PLP_TAG_PLPSIPASS)
            {
                Debug_Log(cLogSysInfo, cLogInfo, ("[SI_Init] Skip Area|%d \n", areaIdx));
                areaIdx--;
            }
            uint32_t nandIdx;
            nandIdx = LOG2(gPlpSIInfo.opAreaNand);
            if(nandIdx != DWORD_MASK)
            {
                BIT_CLR(gPlpSIInfo.opAreaNand, BIT(nandIdx));
                gPlpSIInfo.areaNandIdx  = nandIdx;
                gPlpSIInfo.dataStep     = 0;
                gPlpSIInfo.numJob       = gSysInfoNandTable[nandIdx].dwPageCnt - gSysInfoNandTable[nandIdx].dwPageDummy;
                plpPaa.all              = 0;
                plpPaa.all = gplpStateInfo.areaPLPSI[areaIdx].startPaa.all;
                if(plpPaa.all == DWORD_MASK)
                {
                    Debug_Log(cLogSysInfo, cLogError, ("[SI_Init] Area|%d Die|%d Blk|%d page.pl|%d.%d paa|%x Error\n",
                                            areaIdx,
                                            die,
                                            plpPaa.b.block,
                                            plpPaa.b.page,
                                            plpPaa.b.plane,
                                            gplpStateInfo.areaPLPSI[areaIdx].startPaa));
                    return SYSINFO_ERR_READ;
                }
                die =  LEH_TO_DIE(plpPaa.b.lun, plpPaa.b.ce, plpPaa.b.ch);
                if (areaIdx == SI_PLP_AREA_COUNT - 1)
                {
                    startDie = MINIRU_TO_DIE(plpPaa.b.block, die);
                    gPlpSIInfo.startPaa.b.ch    = DIE_TO_CH(startDie);
                    gPlpSIInfo.startPaa.b.ce    = DIE_TO_CE(startDie);
                    gPlpSIInfo.startPaa.b.lun   = DIE_TO_LN(startDie);
                    gPlpSIInfo.startPaa.b.plane = plpPaa.b.plane;
                    gPlpSIInfo.startPaa.b.page  = plpPaa.b.page;
                    sRu = MINIRU_TO_SRU(plpPaa.b.block);
                    gPlpSIInfo.startPaa.b.block = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(startDie, sRu, gPlpSIInfo.startPaa.b.plane)];
                }
                Debug_Log(cLogSysInfo, cLogDebug, ("[SI_Init] Area|%d Die|%d Blk|%d page.pl|%d.%d paa|%x\n",
                                        areaIdx,
                                        die,
                                        plpPaa.b.block,
                                        plpPaa.b.page,
                                        plpPaa.b.plane,
                                        gplpStateInfo.areaPLPSI[areaIdx].startPaa));
            }
        }

        readcount++;

        while (SyIn_ChkBadBlock(plpPaa))
        {
            dieIdx = die % MINISRU_PER_DIE;
            // D_PRINTF("bad block|%d die|%d Idx|%d\n", plpPaa.b.block, die, dieIdx);
            gPlpSIInfo.oldPaa[dieIdx].all = plpPaa.all;
            if (++die == gplpStateInfo.miniSruBadBlkBmp.raidPu)
            {
                die = 0;
                plpPaa.b.page += 1;
            }
            plpPaa.b.lun   = DIE_TO_LN(die);
            plpPaa.b.ce    = DIE_TO_CE(die);
            plpPaa.b.ch    = DIE_TO_CH(die);
        }

        SyIn_PLPNandPageRead(plpPaa, die, mute);
        gPlpSIInfo.dataStep++;
        if(++plane == gNfInfo.numPlane)
        {
            plane = 0;
            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
            if (++die == gplpStateInfo.miniSruBadBlkBmp.raidPu)
            #else
            if (++die == MINISRU_PER_DIE)
            #endif
            {
                die = 0;
                plpPaa.b.page += 1;
            }
            plpPaa.b.lun = DIE_TO_LN(die);
            plpPaa.b.ce  = DIE_TO_CE(die);
            plpPaa.b.ch  = DIE_TO_CH(die);
        }
        plpPaa.b.plane = plane;

        SyIn_JobWait(FIO_MAX_JOB_NUM);

        if (readcount == SI_PRB || gPlpSIInfo.dataStep == gPlpSIInfo.numJob)
        {
            source = (U32)(gSysInfoMgr.pSIBuffer) + ((gPlpSIInfo.dataStep - readcount) % SI_PAGE_STEP_BUFFER * SI_PAA_PER_PL * gNfInfo.sizeFrag);
            dest   = (U32)(SYSINFO)               + ((gPlpSIInfo.dataStep - readcount)                       * SI_PAA_PER_PL * gNfInfo.sizeFrag) + gSysInfoNandTable[gPlpSIInfo.areaNandIdx].dwOffset;
            size   = readcount * SI_PAA_PER_PL * gNfInfo.sizeFrag;
            SI_COPY_BUFFER(dest, source, size);

            if (mute == FALSE)
            {
                Debug_Log(cLogSysInfo, cLogDebug, ("[SI_I] num|%d Copy 0x%x to 0x%x size|0x%x\n", gPlpSIInfo.numJob, source, dest, size));
            }
            MEM_CLR(&gPlpSIInfo.raidJobCnt, sizeof(gPlpSIInfo.raidJobCnt));
            // gPlpSIInfo.readBmpIssue = 0;
            // gPlpSIInfo.readBmpDone  = 0;
            gPlpSIInfo.raidGroup    = 0;
            readcount = 0;
        }
    }

    if (SYSINFO->d.Header.d.MainHeader.d.dwTag == SI_TAG_SYSINFO)
    {
        gPlpSIInfo.status = SI_S_PLPSIREAD_DONE;
        return SYSINFO_ERR_NON;
    }
    else
    {
        D_PRINTF("SYSINFO TAG != SI_TAG_SYSINFO| %x.%x\n", SYSINFO->d.Header.d.MainHeader.d.dwTag, SI_TAG_SYSINFO);
        return SYSINFO_ERR_READ;
    }
}

//-------------------------------------------------------------------
// Function     : static void SyIn_PaaCreate(U32 dwOperateArea_nand)
// Description  :
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
void SyIn_PaaCreate(Paa_t paaStart, uint32_t rid)
{
    U32     ruId, puId, currIdx;
    U8      plane = 0;

    ruId  = paaStart.b.block;
    puId  = LEH_TO_DIE(paaStart.b.lun, paaStart.b.ce, paaStart.b.ch);

    // start paa handle
    // Remaping
    currIdx = SI_RU_2_BLOCK_IDX(puId, ruId, paaStart.b.plane);
    paaStart.b.block = gRu2BlkTable->d.rList[currIdx];
    gFioPaaBuf[rid].all = paaStart.all;

}
//-------------------------------------------------------------------
// Function     : static U8 SyIn_NAND_Read(U32 dwOperateArea_nand, Msg_t* pHcmdMsg, U16 update)
// Description  :
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
static FioJob_t* SyIn_NandPageRead(Paa_t readPaa, U16 die, U16 mute)
{
    #if (_MEDIA_==MEDIA_NAND)
    FioJob_t* pJob    = NULL;
    U32       dest;
    Aux_t     *pAux;

    pJob                          = Fio_PopJob(FIO_JOB_POOL_FREE);
    FIO_JobInit(pJob);

    //pJob->ssdList                 = SSD_WO_CACHE;
    pJob->reqHdr.op               = cReqMediaReadSlc;
    pJob->reqHdr.cpuId            = BE_CORE_ID(die);
    pJob->sq.css                  = CACHE_SYSINFO;
    pJob->sq.flag                 = FIO_F_NO_MKERR | FIO_F_AUX;
    if (mute) pJob->sq.flag      |= FIO_F_MUTE;
    pJob->sq.paaCnt               = SI_PAA_PER_PL;

    pJob->reqHdr.auFmt                = cMediaAuFmtE2e4KBAux;
    pJob->reqHdr.die                  = die;

    pJob->reqHdr.readFlowCtrl         = cXferFwll;

    readPaa.b.ch                  = DIE_TO_CH(pJob->reqHdr.die);
    readPaa.b.ce                  = DIE_TO_CE(pJob->reqHdr.die);
    readPaa.b.lun                 = DIE_TO_LN(pJob->reqHdr.die);

    pJob->reqHdr.rid              = (gNfInfo.numPlane * readPaa.b.ch) + readPaa.b.plane;

    SI_SET_READBMP(readPaa.b.ch % SI_DPB, readPaa.b.plane);
    //pJob->sq.paaAddr = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)];

    SyIn_PaaCreate(readPaa, FIO_GET_BUF_IDX(pJob->reqHdr.rid));
    pJob->sq.paaAddr = gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)].all;
    dest = (U32)(gSysInfoMgr.pSIBuffer) + ((gSysInfoMgr.dataStep % SI_PAGE_STEP_BUFFER * SI_PAA_PER_PL * gNfInfo.sizeFrag));
    // dest = (U32)(SYSINFO) + ((gSysInfoMgr.dataStep * SI_PAA_PER_PL * gNfInfo.sizeFrag)) + gSysInfoNandTable[gSysInfoMgr.areaNandIdx].dwOffset;
    pJob->sq.bufAddr = (dest >> SSD_ADDR_SHIFT);

    pAux             = gSysInfoMgr.pSIAux + ((gSysInfoMgr.dataStep % SI_PAGE_STEP_BUFFER) + (readPaa.b.plane * SI_PAA_PER_PL));
    pJob->sq.auxAddr = (uint32_t)pAux;

    if (!mute)
    {
        dest = (U32)(gSysInfoMgr.pSIBuffer) + ((gSysInfoMgr.dataStep % SI_PAGE_STEP_BUFFER * SI_PAA_PER_PL * gNfInfo.sizeFrag));
        Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] Rd Id|%d Ch.Ce.Lun|%d.%d.%d Die.Blk.Pg.pl|%d.%d.%d.%d dest|0x%08x\n",
                                        pJob->reqHdr.rid, readPaa.b.ch, readPaa.b.ce, readPaa.b.lun,
                                        die, readPaa.b.block, readPaa.b.page, readPaa.b.plane, dest));
    }

    Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);

    return pJob;
    #else
    return NULL;
    #endif
}

static FioJob_t* SyIn_PLPNandPageRead(Paa_t plpPaa, U16 die, U16 mute)
{
    #if (_MEDIA_==MEDIA_NAND)
    FioJob_t* pJob    = NULL;
    U32       dest;
    Aux_t     *pAux;
    U16       sRu;
    if(gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE] > 0)
    {
        pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
        FIO_JobInit(pJob);

        pJob->reqHdr.op    = cReqMediaReadSlc;
        pJob->reqHdr.cpuId = BE_CORE_ID(die);
        pJob->sq.css       = CACHE_PLPSYSINFO;
        pJob->sq.flag      = FIO_F_NO_MKERR | FIO_F_AUX;
        if (mute) pJob->sq.flag      |= FIO_F_MUTE;
        pJob->sq.paaCnt    = SI_PAA_PER_PL;

        pJob->reqHdr.auFmt = cMediaAuFmtE2e512BAux;
        pJob->reqHdr.die   = MINIRU_TO_DIE(plpPaa.b.block, die);
        sRu                = MINIRU_TO_SRU(plpPaa.b.block);
        plpPaa.b.lun       = DIE_TO_LN(pJob->reqHdr.die);
        plpPaa.b.ce        = DIE_TO_CE(pJob->reqHdr.die);
        plpPaa.b.ch        = DIE_TO_CH(pJob->reqHdr.die);
        plpPaa.b.block     = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(pJob->reqHdr.die, sRu, plpPaa.b.plane)];
        pJob->reqHdr.rid   = (gNfInfo.numPlane * plpPaa.b.ch) + plpPaa.b.plane;
        pJob->sq.cmdIdx    = 0;

        pJob->reqHdr.readFlowCtrl    = cXferFwll;
        gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)].all = plpPaa.all;
        pJob->sq.paaAddr = gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)].all;

        if (gPlpSIInfo.dataStep == 0 && plpPaa.b.plane == 0)
        {
            gPlpSIInfo.block = sRu;
            Debug_Log(cLogPlp, cLogDebug, ("DIE|%d CH.CE.LUN|%2d.%2d.%2d Blk|%2d page|%2d Pl|%d Paa|%x.%x fid|%d Area|%d\n", pJob->reqHdr.die, plpPaa.b.ch, plpPaa.b.ce, plpPaa.b.lun, plpPaa.b.block, plpPaa.b.page, plpPaa.b.plane, plpPaa, pJob->sq.paaAddr, pJob->fid, gPlpSIInfo.areaNandIdx));
        }

        dest = (U32)(gSysInfoMgr.pSIBuffer) + ((gPlpSIInfo.dataStep % SI_PAGE_STEP_BUFFER * SI_PAA_PER_PL * gNfInfo.sizeFrag));
        pJob->sq.bufAddr = (dest >> SSD_ADDR_SHIFT);

        pAux             = gSysInfoMgr.pSIAux + ((gPlpSIInfo.dataStep % SI_PAGE_STEP_BUFFER) + (plpPaa.b.plane * SI_PAA_PER_PL));
        pJob->sq.auxAddr = (uint32_t)pAux;

        Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
    }
    return pJob;
    #else
    return NULL;
    #endif
}

//-------------------------------------------------------------------
// Function     : static void SyIn_NandEmptyDetect()
// Description  : This function should not be used after read SysInfo data
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
static void SyIn_NandEmptyDetect(void)
{
    FioJob_t*   pJob = NULL;
    Paa_t       paa;
    U16         trunkIdx;
    U16         die, readDie, issueJob, mute = TRUE;
    U8          backup, emptyPaaCnt;

    #if (SYSINFO_TRACELOG_ENABLE == TRUE)
    TraceLogSISiStatus_t traceLogSISiStatus = {0};
    #endif

    Debug_Log(cLogSysInfo, cLogDebug, ("[SI_I] SyIn_NandEmptyDetect\n"));
    SyIn_JobWait(FIO_JOB_NUM);

    for (trunkIdx = cSiTrunkMain; trunkIdx < cSiNumberOfTrunk; trunkIdx++)
    {
        if(gSysInfoMgr.progIdx[trunkIdx].b.page >= gNfInfo.numWl)
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] Trunk|%d Last Page Skip empty detect\n", gSysInfoMgr.progIdx[trunkIdx].b.page));
            continue;
        }

        paa         = gSysInfoMgr.progIdx[trunkIdx];
        emptyPaaCnt = issueJob = die = readDie = 0;
        gSysInfoMgr.dataStep = 0;
        Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] gSysInfoMgr.progDie[%s]|%d SI_DPB|%d\n", ((trunkIdx == cSiTrunkMain) ? "Main" : "Body"), gSysInfoMgr.progDie[trunkIdx], SI_DPB));
       
        SyInLogPara_t cLogPara = {0};
        cLogPara.dw[0] = trunkIdx;
        cLogPara.dw[1] = gSysInfoMgr.progIdx[trunkIdx].all;
        cLogPara.dw[2] = gSysInfoMgr.progDie[trunkIdx];
        cLogPara.dw[3] = SI_DPB;
        cLogPara.dw[4] = gNfInfo.numWl;
        SYIN_TL_COMMON_INFO(tLogSiComOpEmptyDetect, 0, &cLogPara);

        for (backup = 0; backup < SYSINFO_NAND_COUNT_ACCUM; backup++)
        {
            for (die = (gSysInfoMgr.progDie[trunkIdx] - (SI_DPB - 1)); die <= (gSysInfoMgr.progDie[trunkIdx]); die++)
            {
                readDie = die + backup * SI_DPB;
                pJob    = SyIn_NandPageRead(paa, readDie, mute);
                SyIn_JobWait(FIO_JOB_NUM);

                if((pJob->reqHdr.status & FIO_S_BLANK_ERR) || (pJob->reqHdr.status & FIO_S_OVER_LMT))
                {
                    emptyPaaCnt++;
                    // FIO_CLR_ERR_BMP(pJob, cnt);
                    // Debug_Log(cLogSysInfo, cLogDebug, ("[SI] Rd Err|%x.%x\n", pJob->error, pJob->errorInfo));
                }
            }
        }

        if (emptyPaaCnt != (SI_DPB * SYSINFO_NAND_COUNT_ACCUM))//(emptyPaaCnt != (SI_DPB * SI_PAA_PER_DIE * SYSINFO_NAND_COUNT_ACCUM))
        {
            BIT_SET(gSysInfoMgr.status, SI_S_OVERWRITE_RISK); // TraceLogNote SysInfo Status

            SyInLogPara_t cLogPara = {0};
            cLogPara.dw[0] = emptyPaaCnt;
            cLogPara.dw[1] = (SI_DPB * SYSINFO_NAND_COUNT_ACCUM);
            cLogPara.dw[2] = gSysInfoMgr.status;
            SYIN_TL_COMMON_INFO(tLogSiComOpEmptyDetect, 1, &cLogPara);

            // AplJournal_Register(JNL_TAG_SI_SPOR, emptyPaaCnt, 0, 0);
            Debug_Log(cLogSysInfo, cLogWarning, ("[SI_I] Detect OverWriteRisk\n"));
        }

    }
}



// #endif  // SYSINFO_MEDIA_OPERATION_NAND == TRUE
// #endif  // _CPU_NAME_ == CPU_CORE

// #if (CHK_CODE_TYPE(CODE_BOOT) || _CPU_NAME_ == CPU_CORE)
// #if (_CLUSTER_ == 0) && (_CORE_ == 2)
// #if SYSINFO_MEDIA_OPERATION_NAND == TRUE
// #if SI_QUICKSEARCH == TRUE
//-------------------------------------------------------------------
// Description  : Search Quick Index
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
U8 SyIn_NorQIsearch(uint32_t isPlp)
{
    SfDeviceIndex_t              deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    tSI_MS_NAND_QS_HISTORY  history;
    tSI_MS_NAND_QS_IDX *pQuick;
    Paa_t              *quickIdx;
    U64  max = 0;
    U16 *die;
    U32  Idx, secQIStr, secQICnt, tmpAreaCnt;
    S16  lower, upper;
    U8   historyidx, trunkIdx, error = 0, sector = 0;

    pQuick   = (tSI_MS_NAND_QS_IDX*)gSysInfoMgr.pSIBuffer;
    quickIdx = &gSysInfoMgr.readIdx[cSiTrunkMain];
    die      = &gSysInfoMgr.readDie[cSiTrunkMain];
    secQIStr = SFH_SECTOR(QUICK_IDX);
    secQICnt = SFH_SECTOR_CNT(QUICK_IDX);

    // History Check
    for (historyidx = 0; historyidx < secQICnt; historyidx++)
    {
        HalSflash_Read(deviceId, (PVOID)(&history), ((secQIStr + historyidx) * SFLASH_SIZE_SECTOR), sizeof(tSI_MS_NAND_QS_HISTORY), pSfDevices);
        if ((history.history > max) && (history.tag == SI_QS_TAG_HEAD || history.tag == SI_QS_TAG_BODY))
        {
            max    = history.history;
            sector = historyidx;
        }
    }

    if (max == 0) return SYSINFO_ERR_NOTEXIST;

    // Find Quick Index
    gSysInfoMgr.history[cSiTrunkMain]     = max;
    gSysInfoMgr.quickSector[cSiTrunkMain] = sector;
    HalSflash_Read(deviceId, (PVOID)(pQuick), ((secQIStr + sector) * SFLASH_SIZE_SECTOR), SFLASH_SIZE_SECTOR, pSfDevices);
    lower = 1;
    upper = (SFLASH_SIZE_SECTOR / SI_MS_NAND_QS_SIZE_DATA) - 1;
    while (lower <= upper)
    {
        Idx = (lower + upper) / 2;
        if (pQuick[Idx].tag != WORD_MASK)
        {
            if (pQuick[Idx + 1].tag == WORD_MASK || Idx == (SFLASH_SIZE_SECTOR / SI_MS_NAND_QS_SIZE_DATA) - 1)
            {
                break;
            }
            lower = Idx + 1;
        }
        else
        {
            upper = Idx - 1;
        }
        Idx = WORD_MASK;
    }

    if (Idx == WORD_MASK) return SYSINFO_ERR_NOTEXIST;

    if ((pQuick[Idx].tag != SI_QS_TAG_HEAD && pQuick[Idx].tag != SI_QS_TAG_BODY) || pQuick[Idx].qiPaa.all == DWORD_MASK)
    {
        return SYSINFO_ERR_UNKNOWN; // Take Care by Unknown Case
    }
    Debug_Log(cLogSysInfo, cLogDebug, ("[SI_I] Addr|0x%x, Idx|%d Tag|%x, H.B|%x.%x Paa|%x\n", ((secQIStr + sector) * SFLASH_SIZE_SECTOR), Idx, pQuick[Idx].tag, SI_QS_TAG_HEAD, SI_QS_TAG_BODY, pQuick[Idx].qiPaa.all));

    if (quickIdx)
    {
        *die = pQuick[Idx].qiDie;
        quickIdx->all = pQuick[Idx].qiPaa.all;
    }

    gSysInfoMgr.history[cSiTrunkMain]     = max;
    gSysInfoMgr.quickSector[cSiTrunkMain] = sector;
    gSysInfoMgr.quickIdx[cSiTrunkMain]    = (Idx + 1) * SI_MS_NAND_QS_SIZE_DATA;

    if (gSysInfoMgr.quickIdx[cSiTrunkMain] == SFLASH_SIZE_SECTOR)
    {
        SyIn_NorQIerase(cSiTrunkMain, secQIStr, secQICnt, deviceId, pSfDevices);
        SyIn_NorQIwrite(gSysInfoMgr.readIdx[cSiTrunkMain], cSiTrunkMain, secQIStr, secQICnt, pQuick[Idx].qiDie, deviceId, pSfDevices);
    }
    MEM_CLR(pQuick, SFLASH_SIZE_SECTOR);

    // Get All area from Misc
    gSysInfoMgr.progIdx[cSiTrunkMain] = gSysInfoMgr.readIdx[cSiTrunkMain];
    gSysInfoMgr.progDie[cSiTrunkMain] = gSysInfoMgr.readDie[cSiTrunkMain];
    #if(SYSINFO_PLP_READ == TRUE)
    if(gPlpSIInfo.status != SI_S_PLPSIREAD_DONE)
    #endif
    {
        error = SyIn_NandFullRead(SI_AREA_MASK_MAIN, TRUE);
        if (error) return SYSINFO_ERR_UNKNOWN;
    }

    if (SYSINFO->d.Header.d.MainHeader.d.dwTag != SI_TAG_SYSINFO) return SYSINFO_ERR_UNKNOWN;

    // Sync misc
    MEM_COPY(&gSysInfoMgr.d.SIHistory_L, &SYSINFO->d.MiscData.d.InfoMgr.d.SIHistory_L, sizeof(tSI_MISC_HISTORY));
    gSysInfoMgr.progIdx[cSiTrunkBody] = gSysInfoMgr.d.QSPAANext[cSiTrunkBody];
    gSysInfoMgr.progDie[cSiTrunkBody] = LEH_TO_DIE(gSysInfoMgr.d.QSPAANext[cSiTrunkBody].b.lun, gSysInfoMgr.d.QSPAANext[cSiTrunkBody].b.ce, gSysInfoMgr.d.QSPAANext[cSiTrunkBody].b.ch);

    for (trunkIdx = cSiTrunkMain; trunkIdx < cSiNumberOfTrunk; trunkIdx++)
    {
        gSysInfoMgr.progIdx[trunkIdx].b.page += 1;
        gSysInfoMgr.progDie[trunkIdx]        += SI_DPB - 1;
    }

    Debug_Log(cLogSysInfo, cLogDebug, ("Temp NandAreaCount|%x\n",SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount));
    tmpAreaCnt = SYSINFO->d.MiscData.d.InfoMgr.d.SiNandAreaCount;

    {
        // Debug Dump
        uint8_t idx;
        Debug_Log(cLogSysInfo, cLogDebug, ("[SI_I] HS|%X_%X:\n",
            U64_TO_U32_H(SYSINFO->d.MiscData.d.InfoMgr.d.SIHistory_L),
            U64_TO_U32_L(SYSINFO->d.MiscData.d.InfoMgr.d.SIHistory_L)));
        for (idx = 0; idx < cSiNumberOfTrunk; idx++)
        {
            Debug_Log(cLogSysInfo, cLogDebug,("[SI_I] QSPAA[%d][0x%x] Die|%d ch.ce.lu.pl|%d.%d.%d.%d blk.page|%d.%d\n",
                         idx, gSysInfoMgr.d.QSPAANext[idx].all, LEH_TO_DIE(gSysInfoMgr.d.QSPAANext[idx].b.lun, gSysInfoMgr.d.QSPAANext[idx].b.ce, gSysInfoMgr.d.QSPAANext[idx].b.ch),
                         gSysInfoMgr.d.QSPAANext[idx].b.ch, gSysInfoMgr.d.QSPAANext[idx].b.ce, gSysInfoMgr.d.QSPAANext[idx].b.lun, gSysInfoMgr.d.QSPAANext[idx].b.plane,
                         gSysInfoMgr.d.QSPAANext[idx].b.block, gSysInfoMgr.d.QSPAANext[idx].b.page));
        }
        for (idx = 0; idx < tmpAreaCnt; idx++)
        {
            Debug_Log(cLogSysInfo, cLogDebug,("[SI_I] Body[%d] PAA|0x%x Die|%d Blk|%d Ch.Ce.Lun|%d.%d.%d Page|%d\n",
                     idx, gSysInfoMgr.d.BodyRec[idx].all, LEH_TO_DIE(gSysInfoMgr.d.BodyRec[idx].b.lun, gSysInfoMgr.d.BodyRec[idx].b.ce, gSysInfoMgr.d.BodyRec[idx].b.ch),
                     gSysInfoMgr.d.BodyRec[idx].b.block, gSysInfoMgr.d.BodyRec[idx].b.ch, gSysInfoMgr.d.BodyRec[idx].b.ce, gSysInfoMgr.d.BodyRec[idx].b.lun,
                     gSysInfoMgr.d.BodyRec[idx].b.page));
        }
    }
    if (gPlpSIInfo.status != SI_S_PLPSIXOR_FAIL)
    {
        SyIn_NandEmptyDetect();
        if(gSysInfoMgr.status & SI_S_OVERWRITE_RISK)
        {
            if (!isPlp)
            {
                return SYSINFO_ERR_UNKNOWN;
            }
        }
    }

    Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] Find Tk Main QS|%x\n", trunkIdx, gSysInfoMgr.quickIdx[cSiTrunkMain]));
    return SYSINFO_ERR_NON;
}

U8 SyIn_PLPSISearch(void)
{
    Error_t error;
    SfDeviceIndex_t              deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t addr = SyIn_PLPNorSlotChk();
    MEM_CLR(&gplpStateInfo, ALIGN_CEIL(sizeof(PlpStateInfo_t), 8));

    error = HalSflash_Read(deviceId, (void*)&gplpStateInfo, addr, sizeof(PlpStateInfo_t), pSfDevices);
    if(gplpStateInfo.areaPLPSI[cSiNandAreaMainIdx].tag == PLP_TAG_PLPSIMAIN)
    {
        Debug_Log(cLogSysInfo, cLogDebug, ("[SI ] PLPSI TAG[%x] SPAA[%x]\n", gplpStateInfo.areaPLPSI[cSiNandAreaMainIdx].tag, gplpStateInfo.areaPLPSI[cSiNandAreaMainIdx].startPaa));
        for (uint8_t idx = 0; idx < SI_PLP_AREA_COUNT; idx++)
        {
            if (gplpStateInfo.areaPLPSI[idx].tag == PLP_TAG_PLPSIPASS)
            {
                Debug_Log(cLogSysInfo, cLogInfo, ("[SI ] PLPSI SKIP AREA[%x] %x\n", idx, gPlpSIInfo.opAreaMask));
                continue;
            }
            gPlpSIInfo.opAreaMask |= gPLPSINANDTable[idx].areaMask;
        }
        Debug_Log(cLogSysInfo, cLogInfo, ("[SI ] SlcBadBlkBmp = %x | RemainCNT = %d raidPu|%d last WL.Die|%d.%d\n", gplpStateInfo.miniSruBadBlkBmp.bmp, gplpStateInfo.miniSruBadBlkBmp.remainCnt, gplpStateInfo.miniSruBadBlkBmp.raidPu, gplpStateInfo.plpLastRaidWl, gplpStateInfo.plpLastRaidDie));

        gPlpSIInfo.raidGroup = 0;
        error = SYSINFO_ERR_NON;
    }
    else
    {
        D_PRINTF("[SYIN] PLP StateInfo error\n");
        for (uint8_t idx = 0; idx < SI_PLP_AREA_COUNT; idx++)
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[SI ] Idx|%d PLPSI TAG[%x] SPAA[%x]\n", idx, gplpStateInfo.areaPLPSI[idx].tag, gplpStateInfo.areaPLPSI[idx].startPaa));
        }
        error = SYSINFO_ERR_NOTEXIST; // into FA mode
        #if (DEBUGDUMP_ENABLE == ENABLE)
        DebugDump_Trigger(MAIN_STOP_ROOTINFO_READ_ERROR, 0, 0, __FILE__, __LINE__);
        #endif
    }
    return error;
}

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
static FioJob_t* SyIn_PLPRaidRecovery(FioJob_t* pJob, Paa_t raidPaa, U32 startDie, U32 errDie, U32 raidGroup)
{
    uint8_t  dieIdx;
    uint32_t dest;
    uint32_t sRu;

    if (pJob == NULL)
    {
        pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
        FIO_JobInit(pJob);
    }

    if (startDie == errDie) startDie++;

    dieIdx = startDie % MINISRU_PER_DIE;
    while (gplpStateInfo.miniSruBadBlkBmp.bmp & BIT(dieIdx))
    {
        startDie++;
        if (startDie == errDie) startDie++;
        dieIdx = startDie % MINISRU_PER_DIE;
    }

    if(gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE] > 0)
    {
        pJob->reqHdr.op           = cReqMediaRaidXOR;
        pJob->reqHdr.cpuId        = _CPU_FUNC_;
        pJob->reqHdr.cpuId        = BE_CORE_ID(startDie);
        pJob->reqHdr.die          = startDie;
        pJob->reqHdr.auFmt        = cMediaAuFmtE2e4KBAux;
        pJob->sq.cmdIdx           = 0;
        pJob->sq.css              = CACHE_PLPSIRECOVERY;
        pJob->sq.paaCnt           = SI_PAA_PER_PL;
        pJob->sq.raidCmd          = RAID_CMD_XOR;
        pJob->sq.raidGroup        = raidGroup;
        pJob->reqHdr.readFlowCtrl = cXferFwll;
        pJob->sq.flag             = FIO_F_SLC;
        pJob->sq.sAu              = 0;
        pJob->error               = 0;
        pJob->reqHdr.status       = 0;
        pJob->sq.setErr           = 0;
        sRu                 = gPlpSIInfo.block;
        raidPaa.b.ch        = DIE_TO_CH(startDie);
        raidPaa.b.ce        = DIE_TO_CE(startDie);
        raidPaa.b.lun       = DIE_TO_LN(startDie);
        raidPaa.b.block     = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(pJob->reqHdr.die, sRu, raidPaa.b.plane)];

        pJob->sq.paaAddr   = raidPaa.all;
        dest = (U32)(gRaidSlcReadBuf) + (((errDie % MINISRU_PER_DIE) * gNfInfo.sizeFullPage) + gNfInfo.numPlane * gNfInfo.sizeFullPage);;
        pJob->sq.bufAddr = (dest >> SSD_ADDR_SHIFT);

        if (raidPaa.b.page == gplpStateInfo.plpLastRaidWl && pJob->reqHdr.die == gplpStateInfo.plpLastRaidDie)
        {
            gPlpSIInfo.raidParityOut = TRUE;
        }
        else
        {
            gPlpSIInfo.raidJobCnt++;
        }

        // D_PRINTF("Recovery DIE|%d PAA|%x CH.CE.LN|%2d.%2d.%2d Blk|%d Pl|%d page|%d RGroup|%d fid|%d RJC|%d\n", startDie, pJob->sq.paaAddr, raidPaa.b.ch, raidPaa.b.ce, raidPaa.b.lun, raidPaa.b.block, raidPaa.b.plane, raidPaa.b.page, pJob->sq.raidGroup, pJob->fid, gPlpSIInfo.raidJobCnt);
        FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pJob);
    }
    else  ASSERT(gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE]);// SyIn_JobWait(FIO_MAX_JOB_NUM);

    return pJob;
}

static FioJob_t* SyIn_ParityOut(FioJob_t* pErrJob, uint32_t raidBuf, Paa_t raidPaa)
{
    FioJob_t* pJob = NULL;
    pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
    FIO_JobInit(pJob);

    pJob->reqHdr.op           = cReqMediaRaidDataOut;
    pJob->reqHdr.cpuId        = _CPU_FUNC_;
    pJob->reqHdr.die          = pErrJob->reqHdr.die;
    pJob->reqHdr.rid          = pErrJob->reqHdr.rid;
    pJob->sq.css              = CACHE_PLPRAIDDATAOUT;
    pJob->sq.flag             = FIO_F_SLC;
    pJob->sq.cmdIdx           = pErrJob->sq.cmdIdx;
    pJob->sq.paaCnt           = pErrJob->sq.paaCnt;
    pJob->sq.paaAddr          = pErrJob->sq.paaAddr;
    pJob->sq.raidCmd          = RAID_CMD_PARITYOUT;
    pJob->sq.raidGroup        = pErrJob->sq.raidGroup;
    pJob->sq.sAu              = 0;
    pJob->error               = 0;
    pJob->reqHdr.status       = 0;
    pJob->sq.setErr           = 0;
    pJob->reqHdr.auFmt        = cMediaAuFmtE2e512BAux; //cMediaAuFmtE2e4KBAux

    pJob->sq.bufAddr          = (raidBuf >> SSD_ADDR_SHIFT);

    pJob->reqHdr.readFlowCtrl = cXferFwll;
    Debug_Log(cLogSysInfo, cLogDebug, ("[PARITYOUT] OP[%d] die|%d PaaCnt|%d buf|%x PaaAddr|%x fid|%d Group|%d\n", pJob->reqHdr.op, pJob->reqHdr.die, pJob->sq.paaCnt, (U32)(pJob->sq.bufAddr << SSD_ADDR_SHIFT), pJob->sq.paaAddr, pJob->fid, pJob->sq.raidGroup));
    FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pJob);
    return pJob;
}

static FioJob_t* SyIn_SaveErrInfo(FioJob_t* pJob)
{
    Paa_t errorPaa;

    gPlpSIInfo.raidtag = SI_TAG_XOR;
    pJob->sq.raidGroup = 1;
    gPlpSIInfo.errJobBufAddr = 0;

    errorPaa.all = pJob->sq.paaAddr;
    errorPaa.b.block = gPlpSIInfo.block;
    pJob->sq.paaAddr = errorPaa.all;
    MEM_COPY(&(gPlpSIInfo.localJob), pJob, sizeof(FioJob_t));
    gPlpSIInfo.errJobBufAddr = (pJob->sq.bufAddr << SSD_ADDR_SHIFT);
    return pJob;
}

static FioJob_t* SyIn_DataOut(FioJob_t* pJob)
{
    uint32_t ofst, bufAddr, newBuf, oldBuf, copySize, copyCnt = 0;

    bufAddr  = (U32)(pJob->sq.bufAddr << SSD_ADDR_SHIFT);
    ofst     = sizeof(Aux_t);
    copySize = gNfInfo.sizeFrag;

    for (uint8_t idx = 0; idx < pJob->sq.paaCnt; idx++)
    {
        newBuf = bufAddr + (idx * (copySize + sizeof(Aux_t)) + ofst);
        oldBuf = gPlpSIInfo.errJobBufAddr + (idx * copySize);

        MEM_COPY((void*)oldBuf, (void*)newBuf, copySize);
        copyCnt++;
        if (copyCnt == pJob->sq.paaCnt)
        {
            gPlpSIInfo.raidtag = 0;
            gPlpSIInfo.doneJob++;
            Debug_Log(cLogSysInfo, cLogDebug, ("[PARITYOUT] die|%d PLANE|%d RGroup|%d\n", pJob->reqHdr.die, pJob->reqHdr.rid, SI_RID2PLANE(pJob->reqHdr.rid), pJob->sq.raidGroup));
        }
    }
    gPlpSIInfo.raidJobCnt     = 0;
    gPlpSIInfo.raidLastJobCnt = 0;
    gPlpSIInfo.errJobBufAddr  = 0;
    return pJob;
}

static uint8_t SyIn_ChkBadBlock(Paa_t paa)
{
    uint16_t miniRu, miniDie;
    uint8_t chkBadPu; // chkRaidPu;

    miniRu      = paa.b.block;
    miniDie     = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
    chkBadPu    = FALSE;

    if ((miniRu > (SI_RSVD_FTL_SRU * SRU_PER_MINI_CNT)) || (miniDie > (MINISRU_PER_DIE - 1)))
    {
        Debug_Log( cLogFtl,cLogInfo, ("[SYIN] miniRu|%d miniDie|%d\n", miniRu, miniDie));
        ASSERT(0);
    }

    chkBadPu = GET_BIT(gplpStateInfo.miniSruBadBlkBmp.bmp, miniDie);
    return chkBadPu;
}
#endif

// #endif  // #if SI_QUICKSEARCH == TRUE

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
    ASSERT(bankIdx == bankMgr->bankInfo.bankTotalCnt);

    // #if((_CLUSTER_ == 0) && (_CORE_ == 2))
    U32 bankCap = 0, flushSize = 0;

    for (areaIdx = 0; areaIdx < cSiNandAreaCount; areaIdx++)
    {
        flushSize += (gSysInfoNandTable[areaIdx].dwPageCnt * gNfInfo.sizePage);
        // flushSize += (gSysInfoNandTable[areaIdx].dwPaaCnt * gEcuInfo.auFmt[cAuFormatAuxUser].dataSizePerAu);
    }
    bankCap = (gNfInfo.numPage / gNfInfo.bitsPerCell) * gNfInfo.sizePage * bankMgr->bankInfo.diePerBank * gNfInfo.numPlane;
    Debug_Log(cLogSysInfo, cLogInfo, ("[SI_I] FlushSize|%x  BankCnt|%d BankCap|%x\n", flushSize, bankMgr->bankInfo.bankTotalCnt, bankCap)); // TraceLogNote Band Info

    // #if (SYSINFO_TRACELOG_ENABLE == TRUE)
    // traceLogSIBankInfo.bankFlushSize = flushSize;
    // traceLogSIBankInfo.bankCapacity  = bankCap;
    // traceLogSIBankInfo.bankCount     = bankMgr->bankInfo.bankTotalCnt;
    // traceLogSIBankInfo.blockCount    = numBlk;
    // TRACELOG_RECORD_INFO(cTrBankInfo, &traceLogSIBankInfo, sizeof(TraceLogSIBankInfo_t));
    // #endif

    if (bankCap <= flushSize) ASSERT(0); // DebugDumpNote
    // #endif
}

//-------------------------------------------------------------------
// Description  : History Search
// Input        : N/A
// return       : N/A
//-------------------------------------------------------------------
U8 SyIn_NandSearch(void)
{
    FioJob_t* pJob    = NULL;
    Paa_t     scanPaa;
    U32       historyMax;
    U16       page, pageTmp, bankIdx, bankTmp, scanDie;
    U8        error, trunkIdx;
    Aux_t     *pAux;
    tSI_BANK_MGR* bankMgr = &gSysInfoMgr.bankMgr;

    historyMax       = 0;
    bankTmp          = WORD_MASK;
    pageTmp          = WORD_MASK;
    gSysInfoMgr.readIdx[cSiTrunkMain].all = DWORD_MASK;
    scanPaa.all      = 0;
    BIT_SET(gSysInfoMgr.status, SI_S_OVERWRITE_RISK); // TraceLogNote SysInfo Status

    for (bankIdx = 0; bankIdx < bankMgr->bankInfo.bankTotalCnt; bankIdx++)
    {
        scanPaa.b.block = bankMgr->bankEntry[bankIdx].block;
        scanPaa.b.page  = SYSINFO_NAND_HEAD_PAGE_CNT - 1;
        scanDie         = LEH_TO_DIE(bankMgr->bankEntry[bankIdx].lun, bankMgr->bankEntry[bankIdx].ce, bankMgr->bankEntry[bankIdx].ch);

        pJob = SyIn_NandPageRead(scanPaa, scanDie, TRUE);
        SyIn_JobWait(FIO_JOB_NUM);

        if (!((pJob->reqHdr.status & FIO_S_BLANK_ERR) || (pJob->reqHdr.status & FIO_S_UNC_ERR)))
        {
            pAux = (Aux_t*)pJob->sq.auxAddr;

            Debug_Log(cLogSysInfo, cLogAllLevels, ("[SI_I] [%d]Aux|%X Max|%X \n", bankIdx, pAux[0].si.history, historyMax));

            SyInLogPara_t cLogPara = {0};
            cLogPara.dw[0] = bankIdx;
            cLogPara.dw[1] = pJob->reqHdr.status;
            cLogPara.dw[2] = gSysInfoMgr.progDie[bankIdx];
            cLogPara.dw[3] = pAux[0].si.history;
            cLogPara.dw[4] = historyMax;
            SYIN_TL_COMMON_INFO(tLogSiComOpNandSearch, 0, &cLogPara);

            if ((pAux[0].si.history > historyMax) && (pAux[0].si.offset < SI_STEP_END_MAIN))
            {
                historyMax = pAux[0].si.history;
                bankTmp    = bankIdx;
                pageTmp    = scanPaa.b.page;
            }
        }
    }

    if (bankTmp == WORD_MASK)
    {
        Debug_Log(cLogSysInfo, cLogAllLevels, ("[SI_I] Empty ALL\n"));
        return SYSINFO_ERR_NOTEXIST;
    }

    Debug_Log(cLogSysInfo, cLogAllLevels, ("[SI_I] HS TryBank|%2d\n", bankTmp));
    scanPaa.b.block = bankMgr->bankEntry[bankTmp].block;

    gSysInfoMgr.readDie[cSiTrunkMain]        = LEH_TO_DIE(bankMgr->bankEntry[bankTmp].lun, bankMgr->bankEntry[bankTmp].ce, bankMgr->bankEntry[bankTmp].ch);
    gSysInfoMgr.readIdx[cSiTrunkMain]        = scanPaa;
    gSysInfoMgr.readIdx[cSiTrunkMain].b.page = pageTmp;
    for (page = pageTmp; page < (gNfInfo.numPage / gNfInfo.bitsPerCell); page += SYSINFO_NAND_HEAD_PAGE_CNT)
    {
        SYSINFO->d.Header.d.MainHeader.d.dwTag = 0;
        gSysInfoMgr.readDie[cSiTrunkMain]        = LEH_TO_DIE(bankMgr->bankEntry[bankTmp].lun, bankMgr->bankEntry[bankTmp].ce, bankMgr->bankEntry[bankTmp].ch);
        gSysInfoMgr.readIdx[cSiTrunkMain].b.page = page;

        error   = SyIn_NandFullRead(SI_AREA_MASK_MAIN, TRUE);

        if (error == cEcNoError || error == SYSINFO_ERR_NON)
        {
            if (SYSINFO->d.Header.d.MainHeader.d.dwTag == SI_TAG_SYSINFO)
            {
                pageTmp = page;
            }
            else
            {
                break;
            }
        }
        else
        {
            break;
        }
    }


    Debug_Log(cLogSysInfo, cLogAllLevels, ("[SI_I] HS Found Page|%3X\n", pageTmp));

    gSysInfoMgr.readDie[cSiTrunkMain]        = LEH_TO_DIE(bankMgr->bankEntry[bankTmp].lun, bankMgr->bankEntry[bankTmp].ce, bankMgr->bankEntry[bankTmp].ch);
    gSysInfoMgr.readIdx[cSiTrunkMain].b.page = pageTmp;

    // Sync misc
    error = SyIn_NandFullRead(SI_AREA_MASK_MAIN, TRUE);
    MEM_COPY(&gSysInfoMgr.d.SIHistory_L, &SYSINFO->d.MiscData.d.InfoMgr.d.SIHistory_L, sizeof(tSI_MISC_HISTORY));
    gSysInfoMgr.progIdx[cSiTrunkBody] = gSysInfoMgr.d.QSPAANext[cSiTrunkBody];
    gSysInfoMgr.progDie[cSiTrunkBody] = LEH_TO_DIE(gSysInfoMgr.d.QSPAANext[cSiTrunkBody].b.lun, gSysInfoMgr.d.QSPAANext[cSiTrunkBody].b.ce, gSysInfoMgr.d.QSPAANext[cSiTrunkBody].b.ch);

    SyInLogPara_t cLogPara = {0};
    cLogPara.dw[0] = bankTmp;
    cLogPara.dw[1] = pJob->reqHdr.status;
    cLogPara.dw[2] = gSysInfoMgr.readIdx[cSiTrunkMain].all;
    cLogPara.dw[3] = SYSINFO->d.MiscData.d.InfoMgr.d.SIHistory_L;
    cLogPara.dw[4] = SYSINFO->d.MiscData.d.InfoMgr.d.SIHistory_H;
    SYIN_TL_COMMON_INFO(tLogSiComOpNandSearch, 1, &cLogPara);

    for (trunkIdx = cSiTrunkMain; trunkIdx < cSiNumberOfTrunk; trunkIdx++)
    {
        gSysInfoMgr.progIdx[trunkIdx].b.page += 1;
        gSysInfoMgr.progDie[trunkIdx]        += SI_DPB - 1;
    }

    return error;
}

// #endif  // #if SYSINFO_MEDIA_OPERATION_NAND == TRUE
// #endif
// #if (CHK_FW_TYPE(FW_MAF))
tSI_MGR_INFO gSysInfoMgr;

tSI_NOR_TBL gSysInfoMgrTable[] =
{   //NOR Start Scector                                    Operation Tag
    { SFH_SECTOR(HEADER),    SFH_SECTOR_CNT(HEADER),       SI_TAG_SYSINFO,  },
    { SFH_SECTOR(MPINFO),    SFH_SECTOR_CNT(MPINFO),       SI_TAG_MPINFO,   },
    /*{ SFH_SECTOR(PLTCNT),    SFH_SECTOR_CNT(PLTCNT),       SI_TAG_PLSTCNT,  },*/
    { SFH_SECTOR(PLIST1),    SFH_SECTOR_CNT(PLIST1),       SI_TAG_PLIST1,   },
    { SFH_SECTOR(PLIST2),    SFH_SECTOR_CNT(PLIST2),       SI_TAG_PLIST2,   },
};
COMPILE_ASSERT((sizeof(tSI_NOR_TBL) * SYSINFO_NOR_TBL_CNT) == sizeof(gSysInfoMgrTable), "gSysInfoMgrTable size error");


// #endif
