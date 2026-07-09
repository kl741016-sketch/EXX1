/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
/***********************************************************************************
*
* @file SysInfo.h
*
* The System data file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalSflash.h"
#include "SysInfoTypes.h"
#include "MemIo.h"
#include "Fio.h"
#include "SysInfoCommon.h"
#include "WarmBootStatistics.h"
#if CHK_CODE_TYPE(CODE_MAIN)
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        #include "Raid.h"
        #endif
    #endif
#endif
//-----------------------------------------------------------------------------
//  Definitions: feature/function switch
//-----------------------------------------------------------------------------


#define SYSINFO_DATA_REORG_TEST             (FALSE)
#define SYSINFO_DATA_REORG_CRC              (FALSE)
#define SYSINFO_MUTE_LOG                    (FALSE)
/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

#define SI_SHUTDOWN_WAIT                    (0xAB)
#define SI_SHUTDOWN_CPL                     (0xCC)

//SI Sync Check
#define SYSINFO_CHECK_PASS                  0x50
#define SYSINFO_CHECK_FAIL                  0x46

#define SI_TAG_BANK_MAIN                    DWTAG2HEX('M', 'A', 'I', 'N')//WTAG2HEX('H','M')
#define SI_TAG_BANK_BODY                    DWTAG2HEX('B', 'O', 'D', 'Y')//WTAG2HEX('H','B')
#define SI_TAG_BANK_OBODY                   DWTAG2HEX('O', 'L', 'D', 'B')//WTAG2HEX('O','B')
#define SI_TAG_BANK_FREE                    DWTAG2HEX('F', 'R', 'E', 'E')//WTAG2HEX('F','B')

#define SI_DRAMLOCK_NORMAL          0
#define SI_DRAMLOCK_CHKWAITMSG      B_0
#define SI_DRAMLOCK_DUMMYLOCK       B_1

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/

#define DEBUG_STATIC_FUNCTION (FALSE)

#if (DEBUG_STATIC_FUNCTION == TRUE)
    // #define ASM_FUNC_TAG_LOG(F)    __asm(F)
    #define _STR_IMPL_(...)         #__VA_ARGS__     // stringify argument
    #define _STR_(...)              _STR_IMPL_(__VA_ARGS__) // indirection to expand argument macros
    #define ASM_FUNC_TAG_LOG(F)     __asm("."_STR_(F) "%=:" :)
#else
    #define ASM_FUNC_TAG_LOG(F)    do{}while(0)
#endif

#if (SYSINFO_TRACELOG_ENABLE == TRUE)
#define SYIN_TL_BANK_INFO(OP, TIDX, BIDX)      SyIn_TraceLogBankInfo(OP, TIDX, BIDX, (uint32_t)__current_pc(), (uint32_t)__builtin_return_address(0))
#define SYIN_TL_COMMON_INFO(OP, SUB, PTR_PARA) SyIn_TraceLogCommonInfo(OP, SUB, PTR_PARA, (uint32_t)__current_pc(), (uint16_t)__LINE__, (uint32_t)__builtin_return_address(0))
#else
#define SYIN_TL_BANK_INFO(OP, TIDX, BIDX) do{}while(0)
#define SYIN_TL_COMMON_INFO(OP, PTR_PARA) do{}while(0)
#endif


#define SI_CHECK_HEADER                         (SYSINFO->d.Header.d.MainHeader.d.dwTag==SI_TAG_SYSINFO)
#define SI_CHECK_SUBHEADER(area)                (SYSINFO->d.Header.d.SubHeader[area].d.dwValidTag==gSysInfoMgrNANDTable[area].dwOPTag)
#define SI_SET_SUBHEADER_VALID(area)            (SYSINFO->d.Header.d.SubHeader[area].d.dwValidTag=gSysInfoMgrNANDTable[area].dwOPTag)

#define SI_SET_ERASEBMP(bankIdx)                {BIT_SET(gSysInfoMgr.bitmapErase, BIT(bankIdx));gSysInfoMgr.status |= SI_S_ERASE_DONE;}
#define SI_CLR_ERASEBMP(bankIdx)                BIT_CLR(gSysInfoMgr.bitmapErase, BIT(bankIdx))
#define SI_CHK_ERASEBMP(bankIdx)                (gSysInfoMgr.bitmapErase & BIT(bankIdx))

#define SI_GET_SDIE_BY_BANK(bank)               (LEH_TO_DIE(gSysInfoMgr.bankMgr.bankEntry[bank].lun, gSysInfoMgr.bankMgr.bankEntry[bank].ce, gSysInfoMgr.bankMgr.bankEntry[bank].ch))
#define SI_GET_IDX_BY_PAA_NEXT(paa, die)        (gSysInfoMgr.bankMgr.bankEntry[SyIn_NandBankIdx(paa, die)].next)
#define SI_GET_NEXT_IDX(str, cnt)               ((str == (cnt - 1)) ? 0 : str + 1)

#define SI_GEN_LOCK_ID(cpu, cnt, lockIdx)       ((uint32_t)((((cpu) & BYTE_MASK) << 24) | (((cnt) & BYTE_MASK) << 16) | (RANDOM(BYTE_MASK) << 8) | ((lockIdx) & BYTE_MASK)))
#define SI_GET_LOCK_INDEX(id)                   ((id) & BYTE_MASK)
#define SI_GET_LOCK_RAND(id)                    (((id) >> 8) & BYTE_MASK)
#define SI_GET_LOCK_CNT(id)                     (((id) >> 16) & BYTE_MASK)
#define SI_GET_LOCK_CPU(id)                     (((id) >> 24) & BYTE_MASK)
#define SI_GET_CHS(bank)                        (gSysInfoMgr.bankMgr.bankEntry[bank].ch)

#define SI_DPB                                  (gSysInfoMgr.bankMgr.bankInfo.diePerBank) // 4!!!!!

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
enum
{
    cSiDumpMain = 0,
    cSiDumpMap,
    cSiDumpRuPuBmp,
    cSiDumpRu2Blk,
    cSiDumpArea,
    cSiDumpMax
};

//-----------------------------------------------------------------------------
//  Public data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief SysInfo direction
enum {
    SYSINFO_DDR_LOCK            = 0x001,
    SYSINFO_DDR_UNLOCK,
    SYSINFO_READ,
    SYSINFO_WRITE,
    SYSINFO_WRITE_UNLOCK,
    SYSINFO_OP_CNT,
    SYSINFO_DIR_NULL            = 0x7FFFFFFF
};

/// @brief SysInfo error
enum {
    SYSINFO_ERR_NON = 0,
    SYSINFO_ERR_ERASE,
    SYSINFO_ERR_WRITE,
    SYSINFO_ERR_READ,
    SYSINFO_ERR_READ_HEADER,
    SYSINFO_ERR_NOTEXIST,
    SYSINFO_ERR_UNKNOWN,
    SYSINFO_ERR_NONRESOURCE,
    SYSINFO_ERR_OWRISK,
    SYSINFO_ERR_DRAM_LOCK,
    SYSINFO_ERR_NULL            = 0x7FFFFFFF
};

/// @brief SysInfo synchronize source
enum {
    SI_SYNC_BY_SYSINFO          = 0,
    SI_SYNC_BY_NVME,
    SI_SYNC_BY_NVMELOG,
    SI_SYNC_BY_AGING,
    SI_SYNC_BY_FTL,
    SI_SYNC_BY_SCANDEFECT,
    SI_SYNC_BY_UNCT,
    SI_SYNC_BY_ECNT,
    SI_SYNC_BY_GLIST,
    SI_SYNC_BY_TCG,
    SI_SYNC_BY_FDE,
    #if (PLP_SERVICE_TEST)
    SI_SYNC_BY_SPOR,
    #endif
    SI_SYNC_BY_UART             = 0x10,
    SI_SYNC_BY_NANDBOOT,
    SI_SYNC_BY_NOR              = 0x33
};

/// @brief Status of Update Fw in SI
enum {
    SYSINFO_FW_UPDATE_INIT = 0,
    SYSINFO_FW_UPDATE_PROC,
    SYSINFO_FW_UPDATE_DONE,
};

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
typedef struct{
    tSI_MISC_HISTORY    d;
    tSI_CRC             CRC;
    U64                 history[cSiNumberOfTrunk];
    tSI_BUFFER_PAYLOAD  *pSIBuffer;
    Aux_t               *pSIAux;
    MsgSI_t             *pSIMsg;
    // bank info
    tSI_BANK_MGR        bankMgr;
    // nand flash idx
    U16                 progDie[cSiNumberOfTrunk];
    U16                 readDie[cSiNumberOfTrunk];
    Paa_t               progIdx[cSiNumberOfTrunk];
    Paa_t               readIdx[cSiNumberOfTrunk];
    // bitmap handle
    volatile U32        bitmapErase;
    U32                 eraseFlow;
    U32                 eraseDone;
    U16                 eraseBank;
    U32                 status;
    U8                  updateFwStatus;
    U8                  shutdownStatus;
    // Dram Lock Mask => 1:Area free, 0:locked
    U32                 lockAreaMask;
    U32                 lockAreaProcMask;
    // identifier : CPUID(8) | count(8) | random(8) | lockId(8)
    U32                 lockIdentifier[SYSINFO_NAND_AREA_MAX_NUM];
    U16                 lockIdnext;
    // R/W Nand Area handle
    U32                 opAreaNand;
    U32                 areaNandIdx;
    // R/W handle
    U32                 dataStep;
    U32                 doneJob;
    U32                 numJob;
    volatile U64        readBmpIssue;
    volatile U64        readBmpDone;

    U32                 timeStamp;
    // quick idx handle
    volatile U32        eraseBmpSector[cSiNumberOfTrunk];
    U16                 quickIdx[cSiNumberOfTrunk];
    U16                 quickSector[cSiNumberOfTrunk];

    U8                  BankIdx[cSiNumberOfTrunk];
    U8                  badBank[SI_NAND_MAX_BANK];
    U32                 badBankCnt;
    U32                 ec[SI_NAND_MAX_BANK];
    U32                 bootFromPLPTag;
} tSI_MGR_INFO;

/// Sysinfo Backup Data
typedef union
{
    uint8_t all[WARM_BOOT_STS_SIZE_SYSINFO];
    struct{
        tSI_MISC_HISTORY    d; //176
        uint16_t            progDie[cSiNumberOfTrunk];
        uint16_t            readDie[cSiNumberOfTrunk];
        Paa_t               progIdx[cSiNumberOfTrunk];
        Paa_t               readIdx[cSiNumberOfTrunk];
        // bitmap handle
        uint32_t            bitmapErase;
        uint32_t            eraseBmpSector[cSiNumberOfTrunk];
        uint16_t            quickIdx[cSiNumberOfTrunk];
        uint16_t            quickSector[cSiNumberOfTrunk];

        uint16_t            BankIdx[cSiNumberOfTrunk];
        uint8_t             badBank[SI_NAND_MAX_BANK];
        uint32_t            badBankCnt;
        uint32_t            ec[SI_NAND_MAX_BANK];
    };
} WarmBootBackUpSysInfo_t;
COMPILE_ASSERT(sizeof(WarmBootBackUpSysInfo_t) == WARM_BOOT_STS_SIZE_SYSINFO, "Check the size of structure!");
typedef struct
{
    U32         opAreaNand;
    U32         areaNandIdx;
    U32         areaIdx;
    // R/W handle
    U32         dataStep;
    U32         doneJob;
    U32         numJob;

    // nand flash idx
    Paa_t       endPaa;

    uint32_t     status;

}PlpSIInfo_t;

#endif

extern tSI_PAYLOAD         *smSysInfoR8;
extern tSI_PAYLOAD         *smSysInfoM7;
extern tSI_RU2BLOCK_TABLE  *gRu2BlkTable;
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
extern tSI_MGR_INFO           gSysInfoMgr;
extern PlpSIInfo_t            gPlpSIInfo;
#endif
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

Error_t SyIn_OneTimeInit(InitBootMode_t initMode);
void SyIn_Dump(U32 dumpInfo, U32 level, U32 argv0, U32 argv1);
void SyIn_DumpMain(U32 level);
void SyIn_DumpSiMap(void);
void SyIn_DumpPuRuPlBmp(U32 level, U32 Pu, U32 Ru);
void SyIn_DumpRu2BlockTable(U32 level, U32 Pu, U32 Ru);
void SyIn_DumpAreaRollData(U32 area, U32 offset, U32 size);

void     SyIn_BankInit(tSI_BANK_MGR *bankMgr);
uint8_t  SyIn_Synchronize(U32 dwOperateArea, U8 bDir, U8 bSyncBy, U32 identifier, U32 pCallBack, U8 noComplete);
uint8_t  SyIn_Synchronize_state(U32 dwOperateArea, U8 cmdId, U8 bDir, U8 bSyncBy, U32 identifier, U32 pCallBack, U8 noComplete, U8 state_en, U8 miFlag);
uint8_t  SyIn_NandSearch(Paa_t* paaLast, U16* die, tSI_BANK_MGR* bankMgr, tSI_BUFFER_PAYLOAD* rBuffer, U16 trunkIdx);
void SyIn_ReqWait(bool waitDone);
void SyIn_SyncAdmin(void);
void SyIn_SyncToBank(void);
void     SyIn_NorWrite(void);

void SyIn_TraceLogCommonInfo(uint8_t opCode, uint8_t subOp, SyInLogPara_t *para, uint32_t function, uint16_t line, uint32_t caller);

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)

    void SyIn_TraceLogBankInfo(uint8_t opCode, uint8_t trunkIdx, uint8_t bankIdx, uint32_t function, uint32_t caller);

#if (SI_QUICKSEARCH == TRUE)
    void     SyIn_NorQIwrite(Paa_t QuickIdx, U16 trunkIdx, U16 sectorStart, U16 sectorCnt, U16 qiDie, SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices);
    #endif

    uint16_t SyIn_GetFreeBank(U16 trunkIdx);
    uint16_t SyIn_PickHealthBank(U16 bankIdx);
    void     SyIn_NandErase(U16 bankIdx, U16 force);
    void     SyIn_NandEraseInit(U16 force);
    uint16_t SyIn_NandBankIdx(Paa_t paa, U16 die);

    U8       SyIn_PeekIpccHandler(MsgSI_t* pMsg);
    U8       SyIn_SyncComplete(MsgSI_t* pMsg);
    uint32_t SyIn_DramLock(SiMsgReq_t* siReq, uint8_t flag);
    uint32_t SyIn_DramUnlock(uint32_t operateArea, uint32_t identifier);
    uint32_t SyIn_GetNandLockArea(uint32_t operateArea);

    void     SyIn_NandWriteInit(U32 area, U8 force, MsgSI_t* pMsg);
    uint32_t SyIn_NandPreWrite(uint32_t area);
    void     SyIn_NandPageWrite(MsgSI_t* pMsg);
    void     SyIn_NandFullWrite(U32 dwOperateArea_nand, U8 busyHit, MsgSI_t* pMsg);
    uint8_t  SyIn_NorSynchronize(U8 bDir);
    uint8_t  SyIn_DataPurge(U32 dwOperateArea, U8 dir, U8 force);

    void     SyIn_StoreToStatic(WarmBootBackUpSysInfo_t* ptr);
    void     SyIn_LoadFromStatic(WarmBootBackUpSysInfo_t* ptr);
    void     SyIn_NorQIerase(U16 trunkIdx, U16 sectorStart, U16 sectorCnt, SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices);

    U8       SyIn_NandFullWritePLP(U32 dwOperateArea_nand, U8 busyHit);
    void     SyIn_NandWritePLP(void);
    uint32_t SyIn_NandPreWritePLP(uint32_t area);
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    void     SyIn_PlpRaidFlush(RaidReq_t* pHeadReq);
    void     SyIn_PlpPopPushRaidReq(void);
    #endif
#endif
/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
