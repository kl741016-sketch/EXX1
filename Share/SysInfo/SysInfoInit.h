/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
/***********************************************************************************
*
* @file SysInfoInit.h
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
#include "AgInfoTypes.h"
#include "MemIo.h"
#include "SysInfoCommon.h"
#include "FclFio.h"
//-----------------------------------------------------------------------------
//  Definitions: feature/function switch
//-----------------------------------------------------------------------------

// Media Operation SI_MO
#define SYSINFO_MEDIA_OPERATION_NAND    TRUE

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

// Header Setting
#define SYSINFO_SIZE_MAINHEADER             64      //Byte
#define SYSINFO_SIZE_SUBHEADER              64      //Byte

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define SI_CHECK_HEADER                         (SYSINFO->d.Header.d.MainHeader.d.dwTag==SI_TAG_SYSINFO)
#define SI_CHECK_SUBHEADER(area)                (SYSINFO->d.Header.d.SubHeader[area].d.dwValidTag==gSysInfoMgrNANDTable[area].dwOPTag)

#define SI_SET_ERASEBMP(bankIdx)                {BIT_SET(gSysInfoMgr.bitmapErase, BIT(bankIdx));gSysInfoMgr.status |= SI_S_ERASE_DONE;}
#define SI_CLR_ERASEBMP(bankIdx)                BIT_CLR(gSysInfoMgr.bitmapErase, BIT(bankIdx))
#define SI_CHK_ERASEBMP(bankIdx)                (gSysInfoMgr.bitmapErase & BIT(bankIdx))


#define SI_GET_SDIE_BY_BANK(bank)               (LEH_TO_DIE(gSysInfoMgr.bankMgr.bankEntry[bank].lun, gSysInfoMgr.bankMgr.bankEntry[bank].ce, gSysInfoMgr.bankMgr.bankEntry[bank].ch))
#define SI_GET_IDX_BY_PAA_NEXT(paa, die)        (gSysInfoMgr.bankMgr.bankEntry[SyIn_NandBankIdx(paa, die)].next)
#define SI_GET_NEXT_IDX(str, cnt)               ((str == (cnt - 1)) ? 0 : str + 1)

#define SI_GET_CHS(bank)                        (gSysInfoMgr.bankMgr.bankEntry[bank].ch)

#define SI_DPB                                  (gSysInfoMgr.bankMgr.bankInfo.diePerBank)
#define SI_PRB                                  (gSysInfoMgr.bankMgr.bankInfo.diePerBank * gNfInfo.numPlane)

#if (PLP_SERVICE_TEST)
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define MINISRU_PER_DIE                                 (16)
#else
#define MINISRU_PER_DIE                                 (32)//(MAX_DIE_NUM / MINISRU_GROUP) // ==> (4T, 32/4=8), (8T, 64/4=16), (16T, 128/4=32)
#endif
#define SRU_PER_MINI_CNT                        (gNfInfo.numDie / MINISRU_PER_DIE)
#define MINIRU_TO_DIE(RU, DIE)                  (((RU % SRU_PER_MINI_CNT) * MINISRU_PER_DIE) + DIE)
#define FTL_RU_START                            (SYSINFO_NAND_SBLK_COUNT)
#define MINIRU_TO_SRU(RU)                       ((RU / SRU_PER_MINI_CNT) + FTL_RU_START)
#define SYSINFO_RAID_GROUP_MAX                  MINISRU_PER_DIE * gNfInfo.numPlane
#endif
#define MINISRU_PER_PU                          (MINISRU_PER_DIE - 1)
#define MINISRU_GET_FIRST_DIE(ErrDie)           ((ErrDie) & (~MINISRU_PER_PU))
/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
//  Public data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief SysInfo direction
enum {
    SYSINFO_READ                = 0x001,
    SYSINFO_WRITE,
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
    SYSINFO_ERR_RAIDERROR,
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

// #if _CPU_NAME_ == CPU_CORE
typedef struct {
    tSI_MISC_HISTORY    d;
    tSI_CRC             CRC;
    U64                 history[cSiNumberOfTrunk];
    tSI_BUFFER_PAYLOAD* pSIBuffer;
    Aux_t*              pSIAux;
    // bank info
    tSI_BANK_MGR    bankMgr;
    // nand flash idx
    U16             progDie[cSiNumberOfTrunk];
    Paa_t           progIdx[cSiNumberOfTrunk];
    U16             readDie[cSiNumberOfTrunk];
    Paa_t           readIdx[cSiNumberOfTrunk];
    // bitmap handle
    volatile U32    bitmapErase;
    U32             eraseFlow;
    U32             eraseDone;
    U16             eraseBank;
    U32             status;
    U8              updateFwStatus;

    // R/W Nand Area handle
    U32             opAreaNand;
    U32             areaNandIdx;
    // R/W handle
    U32             dataStep;
    U32             doneJob;
    U32             numJob;
    volatile U64    readBmpIssue;
    volatile U64    readBmpDone;

    U32             timeStamp;
    // quick idx handle
    volatile U32    eraseBmpSector[cSiNumberOfTrunk];
    U16             quickIdx[cSiNumberOfTrunk];
    U16             quickSector[cSiNumberOfTrunk];

    U8              badBank[SI_NAND_MAX_BANK];
    U32             badBankCnt;
    U32             bootFromPLPTag;
} tSI_MGR_INFO;

typedef struct
{
    uint32_t normalSD;
    uint32_t plpSD;
}ShutDownInfo_t;

typedef struct
{
    U32           opAreaNand;
    U32           opAreaMask;
    U32           areaNandIdx;
    U32           areaIdx;
    Paa_t         startPaa;
    // R/W handle
    U32           dataStep;
    U32           doneJob;
    U32           numJob;
    U32           startDie;
    U32           block;
    Paa_t         oldPaa[MINISRU_PER_DIE];
    U32           raidJobCnt;
    U32           raidParityOut;
    U32           raidGroup;
    FioJob_t      localJob;
    U32           errJobBufAddr;
    U32           raidLastJobCnt;
    U32           raidLastDieCnt;
    U32           raidtag;
    volatile U64  readBmpIssue;
    volatile U64  readBmpDone;

    uint32_t       status;
    ShutDownInfo_t shutdownStatus;

}PlpSIInfo_t;
// #endif
extern tSI_PAYLOAD*           smSysInfoR8;
// #if ((_CPU_NAME_ == CPU_CORE) || (_CPU_NAME_ == CPU_HOST))
extern tSI_MGR_INFO           gSysInfoMgr;
// #endif
extern PlpStateInfo_t         gplpStateInfo;
extern PlpSIInfo_t            gPlpSIInfo;
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

Error_t SyIn_OneTimeInit(InitBootMode_t initMode);
void    SyIn_Dump(U16 level);
void    SyIn_BankInit(tSI_BANK_MGR* bankMgr);
U8      SyIn_NandSearch(void);
U8      SyIn_PLPSISearch(void);
// #if SI_QUICKSEARCH == TRUE
    U8  SyIn_NorQIsearch(uint32_t isPlp);
    U8  SyIn_PLPNorQIsearch(void);
// #endif

// #if(_CLUSTER_ == 0 && _CORE_ == 2)
// #if (_CPU_NAME_ == CPU_CORE)
    // #if (SI_QUICKSEARCH == TRUE)
    void     SyIn_NorQIwrite(Paa_t QuickIdx, U16 trunkIdx, U16 sectorStart, U16 sectorCnt, U16 qiDie, SfDeviceIndex_t deviceId, SfDeviceCmdAndAttrTable_t* pSfDevices);
    // #endif

    U16     SyIn_GetFreeBank(U16 trunkIdx);
    U16     SyIn_NandBankIdx(Paa_t pma, U16 die);
    U8      SyIn_NandFullRead(U32 area, U8 mute);
    U8      SyIn_NandFullPLPRead(U32 area, U8 mute);
// #endif
/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
extern tSI_NOR_TBL gSysInfoMgrTable[];