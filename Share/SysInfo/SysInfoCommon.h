/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
/***********************************************************************************
*
* @file SysInfoCommon.h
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
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "DeviceTypes.h"
#include "UncTable.h"
//-----------------------------------------------------------------------------
//  Definitions: feature/function switch
//-----------------------------------------------------------------------------
// Media Operation SI_MO
#define SYSINFO_ENABLE                  ENABLE

#define SYSINFO_MEDIA_OPERATION_NOR     TRUE
#define SYSINFO_MEDIA_OPERATION_NAND    TRUE

// Avoid Write Queuinig always wait Lock in case 7
#define SYSINFO_LOCK_WRITEQUEUING       TRUE

#define SI_QUICKSEARCH                  TRUE

#if _CLUSTER_ != 2
    #define SYSINFO                     (smSysInfoR8)
#else
    #define SYSINFO                     (smSysInfoM7)
#endif

#define SYSINFO_DOWNFW_ACTIVE           (0xABABCDCD)
#define SYSINFO_DOWNFW_COMPLETE         (0xFCFCAABB)
#define SI_TAG_QBT                      (0x54544251) // 'QBTT'
#define SI_TAG_SSLOG                    (0x474F4C53) // 'SLOG'
#define SI_TAG_CLSMART                  (0x4D534C43) // 'CLSM'
#define SI_TAG_NOCLSMART                (0x534C434E) // 'NCLS'
#define SI_TAG_RECOVERY                 (0x52435259) // 'RCRY'

#if (SMALL_SIZE_TEST == DISABLE)
#define SI_TAG_NAMESPACE                (0x4E414D00) // 'NAM\0'
#else
#define SI_TAG_NAMESPACE                (0x4E414D01) // 'NAM\1'
#endif

/* GenSIMap section start: OperationArea */
/*===================== MAIN =====================*/
#define SI_AREA_MISC                        B_0
#define SI_AREA_PLSTCNT                     B_1
#define SI_AREA_MPINFO                      B_2
#define SI_AREA_NVME                        B_3
#define SI_AREA_LOGINFO                     B_4
#define SI_AREA_NVEC                        B_5
#define SI_AREA_FTL                         B_6
#define SI_AREA_FDE                         B_7
#define SI_AREA_TCG                         B_8
#define SI_AREA_PLMTMGR                     B_9
#define SI_AREA_VPINFONM                    B_10
#define SI_AREA_PARITYPU                    B_11
#define SI_AREA_DIRECTIVE                   B_12
#define SI_AREA_UNCTBL                      B_13
#define SI_AREA_TLCBADBLK                   B_14
/*===================== BODY =====================*/
#define SI_AREA_PLIST1                      B_15
#define SI_AREA_PLIST2                      B_16
#define SI_AREA_PURUPLBMP                   B_17
#define SI_AREA_PELS                        B_18
#define SI_AREA_SECURITY                    B_19
#define SI_AREA_FIRMWARE                    B_20
#define SI_AREA_RUNODE                      B_21
#define SI_AREA_RUMGRVAC                    B_22
#define SI_AREA_TRIMESN                     B_23
#define SI_AREA_PUMGR                       B_24
#define SI_AREA_TELEMETRY                   B_25
#define SI_AREA_NOR                         B_30
#define SI_AREA_INIT                        B_31

/*================== Mask Area ===================*/
#define SI_AREA_MASK_MAIN                   0x00007FFF
#define SI_AREA_MASK_PLIST                  0x00018000
#define SI_AREA_MASK_PURUPLBMP              0x00020000
#define SI_AREA_MASK_PSTELOG                0x00040000
#define SI_AREA_MASK_SECURITY               0x00080000
#define SI_AREA_MASK_FIRMWARE               0x00100000
#define SI_AREA_MASK_RUNODE                 0x00200000
#define SI_AREA_MASK_RUVAC                  0x00400000
#define SI_AREA_MASK_TRIMESN                0x00800000
#define SI_AREA_MASK_PUMGR                  0x01000000
#define SI_AREA_MASK_TLELMTY                0x02000000
#define SI_AREA_MASK_BODY                   0x03FF8000
#define SI_AREA_MASK_ALL                    0x03FFFFFF
#define SYSINFO_SUBHEADER_MAIN_AREA_CNT     (15)
/* GenSIMap section end: OperationArea */


/* GenSIMap section start: HeaderTag */
#define SI_TAG_SYSINFO                      0x4e495953    // 'SYIN'
#define SI_TAG_MISC                         0x4353494d    // 'MISC'
#define SI_TAG_PLSTCNT                      0x54534c50    // 'PLST'
#define SI_TAG_MPINFO                       0x4e49504d    // 'MPIN'
#define SI_TAG_NVME                         0x654d564e    // 'NVMe'
#define SI_TAG_LOGINFO                      0x49474f4c    // 'LOGI'
#define SI_TAG_NVEC                         0x4345564e    // 'NVEC'
#define SI_TAG_FTL                          0x544c5446    // 'FTLT'
#define SI_TAG_FDE                          0x54454446    // 'FDET'
#define SI_TAG_TCG                          0x54474354    // 'TCGT'
#define SI_TAG_PLMTMGR                      0x544d4c50    // 'PLMT'
#define SI_TAG_VPINFONM                     0x4d4e5056    // 'VPNM'
#define SI_TAG_PARITYPU                     0x55504152    // 'RAPU'
#define SI_TAG_DIRECTIVE                    0x56545244    // 'DRTV'
#define SI_TAG_UNCTBL                       0x54434e55    // 'UNCT'
#define SI_TAG_TLCBADBLK                    0x4b4c4242    // 'BBLK'
#define SI_TAG_PLIST1                       0x31544c50    // 'PLT1'
#define SI_TAG_PLIST2                       0x32544c50    // 'PLT2'
#define SI_TAG_PURUPLBMP                    0x54425250    // 'PRBT'
#define SI_TAG_PELS                         0x534c4550    // 'PELS'
#define SI_TAG_SECURITY                     0x59434553    // 'SECY'
#define SI_TAG_FIRMWARE                     0x4d524946    // 'FIRM'
#define SI_TAG_RUNODE                       0x444e5552    // 'RUND'
#define SI_TAG_RUMGRVAC                     0x43415652    // 'RVAC'
#define SI_TAG_TRIMESN                      0x4d495254    // 'TRIM'
#define SI_TAG_PUMGR                        0x474d5550    // 'PUMG'
#define SI_TAG_TELEMETRY                    0x454c4554    // 'TELE'
/* GenSIMap section end: HeaderTag */

/* GenSIMap section start: HeaderVersion */
#define SI_VER_SYSINFO                      0x00020000    // Version 1.0
#define SI_VER_MISC                         0x00010000    // Version 1.0
#define SI_VER_PLSTCNT                      0x00010000    // Version 1.0
#define SI_VER_MPINFO                       0x00010000    // Version 1.0
#define SI_VER_NVME                         0x00010000    // Version 1.0
#define SI_VER_LOGINFO                      0x00010000    // Version 1.0
#define SI_VER_NVEC                         0x00010000    // Version 1.0
#define SI_VER_FTL                          0x00010000    // Version 1.0
#define SI_VER_FDE                          0x00010000    // Version 1.0
#define SI_VER_TCG                          0x00010000    // Version 1.0
#define SI_VER_PLMTMGR                      0x00010000    // Version 1.0
#define SI_VER_VPINFONM                     0x00010000    // Version 1.0
#define SI_VER_PARITYPU                     0x00010000    // Version 1.0
#define SI_VER_DIRECTIVE                    0x00010000    // Version 1.0
#define SI_VER_UNCTBL                       0x00010000    // Version 1.0
#define SI_VER_TLCBADBLK                    0x00010000    // Version 1.0
#define SI_VER_PLIST1                       0x00010000    // Version 1.0
#define SI_VER_PLIST2                       0x00010000    // Version 1.0
#define SI_VER_PURUPLBMP                    0x00010000    // Version 1.0
#define SI_VER_PELS                         0x00010000    // Version 1.0
#define SI_VER_SECURITY                     0x00010000    // Version 1.0
#define SI_VER_FIRMWARE                     0x00010000    // Version 1.0
#define SI_VER_RUNODE                       0x00010000    // Version 1.0
#define SI_VER_RUMGRVAC                     0x00010000    // Version 1.0
#define SI_VER_TRIMESN                      0x00010000    // Version 1.0
#define SI_VER_PUMGR                        0x00010000    // Version 1.0
#define SI_VER_TELEMETRY                    0x00010000    // Version 1.0
/* GenSIMap section end: HeaderVersion */

/* GenSIMap section start: BackUpDefinition */
#define SYSINFO_NAND_COUNT_ACCUM            (4)
/* GenSIMap section end: BackUpDefinition */

/* GenSIMap section start: SysinfoNandArea */
enum
{
    cSiNandAreaMainIdx = 0,             // 0
    cSiNandAreaPlistIdx,                // 1
    cSiNandAreaPuruplbmpIdx,            // 2
    cSiNandAreaPstelogIdx,              // 3
    cSiNandAreaSecurityIdx,             // 4
    cSiNandAreaFirmwareIdx,             // 5
    cSiNandAreaRunodeIdx,               // 6
    cSiNandAreaRuvacIdx,                // 7
    cSiNandAreaTrimesnIdx,              // 8
    cSiNandAreaPumgrIdx,                // 9
    cSiNandAreaTlelmtyIdx,             // 10
    cSiNandAreaCount,
};

#define SYSINFO_NAND_AREA_MAIN              0x00000001    // BIT(cSiNandAreaMainIdx)
#define SYSINFO_NAND_AREA_PLIST             0x00000002    // BIT(cSiNandAreaPlistIdx)
#define SYSINFO_NAND_AREA_PURUPLBMP         0x00000004    // BIT(cSiNandAreaPuruplbmpIdx)
#define SYSINFO_NAND_AREA_PSTELOG           0x00000008    // BIT(cSiNandAreaPstelogIdx)
#define SYSINFO_NAND_AREA_SECURITY          0x00000010    // BIT(cSiNandAreaSecurityIdx)
#define SYSINFO_NAND_AREA_FIRMWARE          0x00000020    // BIT(cSiNandAreaFirmwareIdx)
#define SYSINFO_NAND_AREA_RUNODE            0x00000040    // BIT(cSiNandAreaRunodeIdx)
#define SYSINFO_NAND_AREA_RUVAC             0x00000080    // BIT(cSiNandAreaRuvacIdx)
#define SYSINFO_NAND_AREA_TRIMESN           0x00000100    // BIT(cSiNandAreaTrimesnIdx)
#define SYSINFO_NAND_AREA_PUMGR             0x00000200    // BIT(cSiNandAreaPumgrIdx)
#define SYSINFO_NAND_AREA_TLELMTY           0x00000400    // BIT(cSiNandAreaTlelmtyIdx)
#define SYSINFO_NAND_AREA_MASK_ALL          0x000007FF
#define SYSINFO_NAND_AREA_MAX_NUM           (32)
/* GenSIMap section end: SysinfoNandArea */

/* GenSIMap section start: AreaCount */
#define SYSINFO_SUBHEADER_CNT               (26)
enum {
    cSiAreaMiscData = 0,    // 0
    cSiAreaPlistCnt,        // 1
    cSiAreaMPInfo,          // 2
    cSiAreaNVMeData,        // 3
    cSiAreaLogInfo,         // 4
    cSiAreaNVEC,            // 5
    cSiAreaFtlData,         // 6
    cSiAreaFdeData,         // 7
    cSiAreaTcgData,         // 8
    cSiAreaPlmtMgr,         // 9
    cSiAreaVpInfoNM,        // 10
    cSiAreaParityPu,        // 11
    cSiAreaDirective,       // 12
    cSiAreaUncTable,        // 13
    cSiAreaTlcBadBlk,       // 14
    cSiAreaPList1,          // 15
    cSiAreaPList2,          // 16
    cSiAreaPuRuPlBmp,       // 17
    cSiAreaPersEvtLog,      // 18
    cSiAreaSecurity,        // 19
    cSiAreaFirmware,        // 20
    cSiAreaRuNodeList,      // 21
    cSiAreaRuMgrVac,        // 22
    cSiAreaTrimEsn,         // 23
    cSiAreaPuMgr,           // 24
    cSiAreaTelemetry,       // 25
    cSiNumberOfArea,
};
COMPILE_ASSERT(cSiNumberOfArea == SYSINFO_SUBHEADER_CNT, "SYSINFO Area count ERROR");
/* GenSIMap section end: AreaCount */

#define SI_JOB_LIMIT                        (16)

#define SI_PLP_AREA_COUNT                   (11)
// #define SI_PLP_AREA                         (SI_AREA_MASK_MAIN | SI_AREA_PURUPLBMP | SI_AREA_PELS | \
//                                             SI_AREA_RUNODE | SI_AREA_RUMGRVAC | SI_AREA_TRIMESN | \
//                                             SI_AREA_PUMGR  | SI_AREA_TELEMETRY )

#define SI_PLP_AREA                         (SI_AREA_MASK_ALL)
#define SI_PLP_AREA_NOFW                    (SI_AREA_MASK_ALL & (~SI_AREA_MASK_FIRMWARE))
#define SI_NORMAL_SHUTDOWN                  DWTAG2HEX('N', 'M', 'S', 'D') // NORMAL SHUTDOWN
#define SI_PLP_SHUTDOWN                     DWTAG2HEX('P', 'L', 'P', 'S') //    PLP SHUTDOWN

// lock default invalid identifier
#define SI_REQUEST_DEFAULT_ID               (DWORD_MASK)

#define SI_TAG_SYNCCORE                     DWTAG2HEX('S', 'Y', 'C', 'R')
//OVERRIDE TAG
#define OVERRIDE_TAG_SI_KSI                 DWTAG2HEX('K', 'L', 'S', 'I')  // 'KLSI'
#define OVERRIDE_TAG_FTL_KFTL               DWTAG2HEX('K', 'F', 'T', 'L')  // 'KFTL'
#define OVERRIDE_TAG_FTL_FORMAT             DWTAG2HEX('F', 'O', 'R', 'M')  // 'FORM'
// MPINFO - Signature
#define STATION_SIGNATURE_AGIN              DWTAG2HEX('A', 'G', 'I', 'N')  // 'AGIN'
#define STATION_SIGNATURE_TEST1             DWTAG2HEX('T', 'S', 'T', '1')  // 'TST1'
#define STATION_SIGNATURE_TEST2             DWTAG2HEX('T', 'S', 'T', '2')  // 'TST2'
#define STATION_SIGNATURE_AVER              DWTAG2HEX('A', 'V', 'E', 'R')  // 'AVER'
#define SI_NAND_INFO_TAG                    DWTAG2HEX('N', 'F', 'T', 'G') //0x4754464E  // 'NFTG'
// GC old bank data
#define SI_GC_ENABLE                        DWTAG2HEX('S', 'I', 'G', 'C')
#define SI_TAG_CRC                          DWTAG2HEX('C', 'R', 'C', 'T')
#define SI_TAG_BPLP                         DWTAG2HEX('B', 'P', 'L', 'P')

#define SI_TAG_XOR                          DWTAG2HEX('X', 'O', 'R', 'S')

// MGR STATUS
#define SI_S_INIT_FROM_MEDIASWAP            B_0
#define SI_S_INIT_FROM_SCRATCH              B_1
#define SI_S_OVERWRITE_RISK                 B_2
#define SI_S_WRITE_FAIL                     B_3
#define SI_S_WRITE                          B_4
#define SI_S_READ_FAIL                      B_5
#define SI_S_ERASE_FAIL                     B_6
#define SI_S_ERASE                          B_7
#define SI_S_ERASE_DONE                     B_8
#define SI_S_MOVE                           B_9
#define SI_S_PLP_BUSY                       B_10
#define SI_S_ESB                            B_11
#define SI_S_GC_ACTIVATE                    B_12
#define SI_S_AREA_NO_MATCH                  B_13
#define SI_S_DATA_REOG                      B_14
#define SI_S_BUSY_MASK                      (SI_S_WRITE      | SI_S_ERASE)
#define SI_S_FAIL_MASK                      (SI_S_WRITE_FAIL | SI_S_ERASE_FAIL)
// PLP STATUS
#define SI_S_PLPSIWRITE_DONE                B_15
#define SI_S_PLPSIREAD_DONE                 B_16
#define SI_S_PLPSIXOR_FAIL                  B_17

// #if (LOADER  == DISABLE)
// #define SI_COPY_BUFFER(dest, source, size)     Mrvl_MemCopy((void*)dest, (void*)source, size);
// #else
#if (LOADER  == DISABLE)
#define SI_COPY_BUFFER(dstAddr, srcAddr, size)                           \
do{                                                                        \
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] == 0)  HalXor_UpdateJobStatus(pXorQueueMgr); \
    HalXor_ProcReq(cXorCopyCmd, (U64)srcAddr, 0, (U64)dstAddr, size, 1, 0, 0, 0, 0, cXorLinearAddressMode, 0, 0); \
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr); \
}while(FALSE)

#define SI_FILL_PATTERN(dstAddr, size, pat) \
do{                                                                        \
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] == 0)  HalXor_UpdateJobStatus(pXorQueueMgr); \
    HalXor_ProcReq(cXorPatternFillCmd, 0, 0, (U64)dstAddr, size, 1, pat, 0, 0, 0, cXorLinearAddressMode, 0, 0); \
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr); \
}while(FALSE)
#else
#define SI_COPY_BUFFER(dstAddr, srcAddr, size)                           \
do{                                                                        \
    uint8_t retry = 3;                                                   \
    bool bTimeout = 0;                                                   \
    XorCopyCommand_t copyCmd = {0};                                      \
    copyCmd.addrMode = cXorLinearAddressMode;                            \
    copyCmd.address.linear.src  = HalCpu_GetAxiAddr((uint64_t)srcAddr);  \
    copyCmd.address.linear.dest = HalCpu_GetAxiAddr((uint64_t)dstAddr);  \
    copyCmd.byteCount  = size;                                           \
    copyCmd.blockCount = 1;                                              \
    do {                                                                 \
        HalXor_StartCopy(&copyCmd);                                      \
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout); \
        if (bTimeout == true)                                                       \
        {                                                                           \
            Debug_Log(cLogCommon, cLogError, ("\nXor copy failed 0x%8x->0x%8x with status 0x%8x.\n", \
                      (uint32_t)srcAddr, (uint32_t)dstAddr, HalXor_GetCommandStatus())); \
            continue;  \
        }              \
        else           \
        {              \
            break;     \
        }              \
    } while(retry--);  \
}while(FALSE)

#define SI_FILL_PATTERN(startAddr, size, pat) \
do{                                             \
    uint64_t tempAddr, endAddr;               \
    bool bTimeout = 0;                        \
    XorPatternFillCommand_t pFillCmd = {0};   \
    pFillCmd.pattern    = pat;                \
    pFillCmd.addrMode   = 1;                  \
    pFillCmd.blockCount = 1;                  \
    endAddr  = startAddr + size;              \
    tempAddr = startAddr;                     \
    while (tempAddr < endAddr)                \
    {                                                           \
        pFillCmd.byteCount    = (size >= 65536) ? 65536 : size; \
        pFillCmd.address.dest = tempAddr;                       \
        HalXor_StartPatternFill(&pFillCmd);                     \
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);          \
        if (bTimeout)                                                                        \
        {                                                                                    \
            Debug_Log(cLogDram, cLogInfo, ("\nXor fill failed @0x%2x%8x status 0x%8x.\n",    \
                (uint32_t)(tempAddr >> 32), (uint32_t)tempAddr, HalXor_GetCommandStatus())); \
            continue;                             \
        }                                         \
        tempAddr += (uint64_t)pFillCmd.byteCount; \
    }                                             \
}while(FALSE)
#endif

#define SI_READ_RID(ch, pl)                 ((gNfInfo.numPlane * (ch)) + (pl))
#define SI_RID2PLANE(rid)                   (rid % gNfInfo.numPlane)

#define SI_SET_READBMP(ch, pl)              BIT_SET(gSysInfoMgr.readBmpIssue, BIT(SI_READ_RID(ch, pl)))
#define SI_CLR_READBMP(ch, pl)              BIT_CLR(gSysInfoMgr.readBmpIssue, BIT(SI_READ_RID(ch, pl)))
#define SI_CHK_READBMP(ch, pl)              (gSysInfoMgr.readBmpIssue & BIT(SI_READ_RID(ch, pl)))

#define SI_SET_READBMPDONE(ch, pl)          BIT_SET(gSysInfoMgr.readBmpDone, BIT(SI_READ_RID(ch, pl)))
#define SI_CLR_READBMPDONE(ch, pl)          BIT_CLR(gSysInfoMgr.readBmpDone, BIT(SI_READ_RID(ch, pl)))
#define SI_CHK_READBMPDONE(ch, pl)          (gSysInfoMgr.readBmpDone & BIT(SI_READ_RID(ch, pl)))

#define SI_SET_PLPREADBMP(ch, pl)           BIT_SET(gPlpSIInfo.readBmpIssue, BIT(SI_READ_RID(ch, pl)))
#define SI_CLR_PLPREADBMP(ch, pl)           BIT_CLR(gPlpSIInfo.readBmpIssue, BIT(SI_READ_RID(ch, pl)))
#define SI_CHK_PLPREADBMP(ch, pl)           (gPlpSIInfo.readBmpIssue & BIT(SI_READ_RID(ch, pl)))

#define SI_SET_PLPREADBMPDONE(ch, pl)       BIT_SET(gPlpSIInfo.readBmpDone, BIT(SI_READ_RID(ch, pl)))
#define SI_CLR_PLPREADBMPDONE(ch, pl)       BIT_CLR(gPlpSIInfo.readBmpDone, BIT(SI_READ_RID(ch, pl)))
#define SI_CHK_PLPREADBMPDONE(ch, pl)       (gPlpSIInfo.readBmpDone & BIT(SI_READ_RID(ch, pl)))
// ========================= PURUPL BITMAP ===========================
#define SI_PU_RU_2_BYTEOFST(PU, RU)           ((PU * SI_MAX_RU_PER_PU * SI_MAX_PL_PER_RU + RU * SI_MAX_PL_PER_RU) >> 3)
#define SI_PU_RU_2_BITOFST(RU, PL)            ((RU * SI_MAX_PL_PER_RU + PL) & 0x7)
#define SI_GET_PU_RU_BMP(puId, ruId)          (GET_BITS(SYSINFO->d.PuRuPlBmp.all[SI_PU_RU_2_BYTEOFST(puId, ruId)], SI_PU_RU_2_BITOFST(ruId, (gNfInfo.numPlane-1)), SI_PU_RU_2_BITOFST(ruId, 0)))
#define SI_CLR_PU_RU_PL_BMP(puId, ruId, pl)   (BIT_CLR(SYSINFO->d.PuRuPlBmp.all[SI_PU_RU_2_BYTEOFST(puId, ruId)], BIT(SI_PU_RU_2_BITOFST(ruId, pl))))
#define SI_SET_PU_RU_PL_BMP(puId, ruId, pl)   (BIT_SET(SYSINFO->d.PuRuPlBmp.all[SI_PU_RU_2_BYTEOFST(puId, ruId)], BIT(SI_PU_RU_2_BITOFST(ruId, pl))))
#define SI_CHK_PU_RU_PL_VALID(puId, ruId, pl) (SYSINFO->d.PuRuPlBmp.all[SI_PU_RU_2_BYTEOFST(puId, ruId)] & BIT(SI_PU_RU_2_BITOFST(ruId, pl)))
#define SI_RU_2_BLOCK_IDX(puId, ruId, pl)     (ruId * SI_MAX_PU_PER_RU * SI_MAX_PL_PER_RU + puId * SI_MAX_PL_PER_RU + pl)
// ===================================================================

#define SI_PRINT_PAA(paa, die, lh)          Debug_Log(cLogSystem, cLogInfo, ("[SI  ] %s [%d.%d.%d.%4X.%3X]\n", lh, DIE_TO_CH(die), DIE_TO_CE(die), DIE_TO_LN(die), paa.b.block, paa.b.page));
#define SI_DIE_GROUP_NUM                    (((gNfInfo.numDie % FIO_MAX_REQ_NUM) == 0) ? (gNfInfo.numDie / FIO_MAX_REQ_NUM) : (gNfInfo.numDie / FIO_MAX_REQ_NUM) + 1)
#define SI_FW_SIZE                          (0x400000) //(0x280000)
#define SI_FW_SIZE_ONEBIN                   (0x1000000) // 16 MB

// FIRMWARE TAG
#define TAG_FW_SLOTINFORMATION              DWTAG2HEX('F', 'W', 'I', 'F')
#define TAG_FW_CONFIGURATION                DWTAG2HEX('F', 'C', 'F', 'G')

// NOR Operation
#if SYSINFO_MEDIA_OPERATION_NOR == TRUE
    #define SYSINFO_NOR_PROG_RETRYCNT       3
    #define SYSINFO_SUBHEADER_CNT_NOR       4
    #define SYSINFO_NOR_ERASE_CNT           2

    #define SYSINFO_NOR_TBL_CNT             (SYSINFO_SUBHEADER_CNT_NOR)

    #define SYSINFO_NOR_CRC32_SIZE          4
    #define SYSINFO_NOR_CRCT_CNT            (SYSINFO_NOR_TBL_CNT + 1)
    #define SYSINFO_NOR_CRCTBL_SIZE         (SYSINFO_NOR_CRC32_SIZE * SYSINFO_NOR_CRCT_CNT)

#endif // NOR Operation

//NAND Configure
#define SI_NAND_MAX_CHANNEL         16
#define SI_NAND_MAX_CE              8
#define SI_NAND_MAX_LUN             8
#define SI_NAND_MAX_PLANE           4

#define SI_NAND_MAX_DIE             (SI_NAND_MAX_CHANNEL * SI_NAND_MAX_CE * SI_NAND_MAX_LUN)
#define SI_NAND_MAX_DEV_PER_CH      (SI_NAND_MAX_CE * SI_NAND_MAX_LUN)
#define SI_NAND_MAX_BANK            32

// NAND Operation
#if SYSINFO_MEDIA_OPERATION_NAND == TRUE
    #define SYSINFO_NAND_SBLK_BEGIN         0

// 4T: 32 die, 8T: 64die, 16T: 128die
#if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
    #define SYSINFO_NAND_SBLK_COUNT         4
#else
    #define SYSINFO_NAND_SBLK_COUNT         4
#endif
    #define SYSINFO_NAND_BODY_PAGE_CNT      (((SYSINFO_CACHE_SIZE - SYSINFO_CACHE_SIZE_MAIN) / gNfInfo.sizePage) / SI_DPB / gNfInfo.numPlane)
    #define SYSINFO_NAND_HEAD_PAGE_CNT      ((SYSINFO_CACHE_SIZE_MAIN / gNfInfo.sizePage) / SI_DPB / gNfInfo.numPlane)

    #define SYSINFO_NAND_BANK_COUNT_MIN     4
    #define SYSINFO_NAND_BANK_COUNT_MAX     (SI_NAND_MAX_BANK)
    #define SYSINFO_NAND_BANK_BAD           TRUE
    #define SYSINFO_NAND_BANK_START         0

    #define SYSINFO_NAND_BANK_BACKUP_SHIFT  SI_DPB

    #define SI_ERASE_CNT                    3

    #define SI_QS_TAG_HEAD                  WTAG2HEX('Q', 'H') // 'QH'
    #define SI_QS_TAG_BODY                  WTAG2HEX('Q', 'B') // 'QB'
    #define SI_MS_NAND_QS_SIZE_DATA         8           // Byte
    #define SI_MS_NAND_QS_SIZE_SFLASH       (SFH_QUICK_IDX_COUNT * SFLASH_SIZE_SECTOR)

    #define SI_PAA_PER_PL                   ((uint32_t)(gNfInfo.numFrag))
    #define SI_PAA_PER_DIE                  ((uint32_t)(gNfInfo.numFrag * gNfInfo.numPlane))

    #define SI_STEP_END_ALL                 (((SYSINFO_CACHE_SIZE        / gNfInfo.sizeFrag) * SYSINFO_NAND_COUNT_ACCUM) / SI_PAA_PER_DIE)
    #define SI_STEP_END_MAIN                ( (SYSINFO_CACHE_SIZE_MAIN   / gNfInfo.sizeFrag)                            / SI_PAA_PER_DIE)
    #define SI_STEP_BUFFER                  ( (SYSINFO_CACHE_BUFFER_SIZE / gNfInfo.sizeFrag)                            / SI_PAA_PER_DIE)
    #define SI_PAGE_STEP_BUFFER             ( (SYSINFO_CACHE_BUFFER_SIZE / gNfInfo.sizeFrag)                            / SI_PAA_PER_PL)
#endif
//-----------------------------------------------------------------------------
//  Private data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

#define SYSINFO_TRUNK_MAX_NUM        (8)
    /// @brief SysInfo Trunk
    enum {
        cSiTrunkMain = 0,
        cSiTrunkBody,
        cSiNumberOfTrunk
    };

/// @brief SysInfo Trunk
enum {
    cSiQuick = 0,
    cSiSearch,
    cSiNumberOfFlow
};


typedef struct {
    U32 dwCRCErrBitMap;
    U32 dwCRCBuffer[SYSINFO_NOR_CRCT_CNT];
} tSI_CRC;

typedef struct {
    U16 diePerBank;     //  2B
    U16 bankTotalCnt;   //  2B
} tSI_BANK_INFO;

typedef struct {
    U32 block;
    U8  ch;        //     B
    U8  ce;
    U8  lun;
    U8  next;
} tSI_BANK;

typedef struct {
    tSI_BANK_INFO   bankInfo;
    tSI_BANK        bankEntry[SYSINFO_NAND_BANK_COUNT_MAX];
} tSI_BANK_MGR;

typedef struct {
    Paa_t   qiPaa;   //  4B
    U16     qiDie;   //  2B
    U16     tag;     //  2B
} tSI_MS_NAND_QS_IDX;

typedef struct {
    U64     history; //  8B
    Paa_t   qiPaa;   //  4B
    U16     qiDie;  //  2B
    U16     tag;     //  2B
} tSI_MS_NAND_QS_HISTORY;
COMPILE_ASSERT(sizeof(tSI_MS_NAND_QS_HISTORY) == 16, "tSI_MS_NAND_QS_HISTORY 16 bytes!");

typedef struct {
    uint16_t dwPageDummy;
    uint16_t dwPageCnt;
    uint32_t dwOffset;
} tSI_NAND_TBL;

typedef struct {
    U16 wStartSector;         ///<
    U16 wSectorCnt;           ///<
    U32 dwOPTag;              ///<
    U32 dwMenAddr;            ///<
    U32 dwCRCOffset;          ///<
} tSI_NOR_TBL;
COMPILE_ASSERT((sizeof(tSI_NOR_TBL) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    U32 wSectorSize;          ///<
    U32 dwUpdateArea;         ///<
    U32 dwOPTag;              ///<
    U32 dwVerNo;              ///<
    U16 ableRead;             ///<
    U16 ableWrite;            ///<
} tSI_NAND_TBL_TAG;
COMPILE_ASSERT((sizeof(tSI_NAND_TBL_TAG) & 0x3) == 0, "please align to 4 bytes!");

typedef struct{
    U32     nandTblMask;
    U32     nandArea;
} tSI_NAND_SYNC;

typedef struct
{
    U32 area;
    U32 areaMask;
    U32 areatag;
} tPLPSI_NAND_TBL_TAG;

#if SYSINFO_TRACELOG_ENABLE
typedef struct{
    U32 remapAddr;
    U32 siMapR8Addr;
    U32 siMapR8Size;    // KB
    U32 siMapM7Addr;
    U32 siMapM7Size;    // KB
} TraceLogSISimapInfo_t;

typedef union{
    uint32_t dw[5];
} SyInLogPara_t;

typedef struct{
    // DW[0]
    uint8_t  opCode;
    uint8_t  subOp;
    uint16_t line;
    // DW[1:7]
    SyInLogPara_t param;
    uint32_t function;
    uint32_t caller;
} TraceLogSICommonLog_t;
COMPILE_ASSERT(sizeof(TraceLogSICommonLog_t) == 32, "TraceLogSICommonLog_t size ERROR");

enum
{
    tLogSiComOpEmptyDetect = 0, // SysInfo SBL initial
    tLogSiComOpNandSearch,
    tLogSiComOpLoadSts = 0x80, // Sysinfo Main initail
    tLogSiComOpDataReorg,
    tLogSiComOpEraseBuild,
    tLogSiComOpEraseBmpInit,
    tLogSiComOpSiSyncFwNand,
    tLogSiComOpBootGc,
    tLogSiComOpSyncAdmin,
    tLogSiComOpLock,
    tLogSiComOpWrDone,
    tLogSiComOpWrFail,
    tLogSiComOpErFail,
    tLogSiComOpCount,
};

typedef struct
{
    // DW[0]
    uint8_t  opCode;
    uint8_t  bankType;
    uint8_t  BankIndex;
    uint8_t  badBankCount;
    // DW[1:7]
    uint32_t opAreaNand;
    uint32_t areaNandIdx;
    uint32_t eraseBMP;
    uint32_t status;
    uint32_t eraseCnt;
    uint32_t function;
    uint32_t caller;
} TraceLogSIBankInfo_t;
COMPILE_ASSERT(sizeof(TraceLogSIBankInfo_t) == 32, "TraceLogSIBankInfo_t size ERROR");

enum
{
    tLogSiOpGetFreeBank = 0,
    tLogSiOpErDone,
    tLogSiOpMarkBadWr,
    tLogSiOpMarkBadEr,
    tLogSiOpCount,
};

typedef struct{
    U32 status;
    U32 area;
    U32 lockUnlock;
    U32 lockMask;
    U32 mainWrPaa;
    U32 mainWrDie;
    U32 bodyWrPaa;
    U32 bodyWrDie;
} TraceLogSISiStatus_t;

enum
{
    SI_AREA_UNLOCK = 0,
    SI_AREA_LOCK,
};

typedef struct{
    U64 fwRevision[2];
    U64 fwSVN[2];
} TraceLogSIFwRevision_t;

typedef struct{
    U32 errArea;
    U32 mask;
    U32 cpuId;
    U32 cnt;
    U32 rand;
    U32 lockIdx;
    U32 lockId;
} TraceLogSIAreaUnlockErr_t;

typedef struct{
    U32 countSI;
    U32 countFW;
} TraceLogSINandAreaInfo_t;

enum
{
    SI_RD_PLP = 0,
    SI_RD_BANK,
};
typedef struct{
    U32 bootMode;
    U32 initTimesCnt;
    U32 siRdSrc;
    U32 siRdErr;
} TraceLogSIBootInfo_t;
#endif