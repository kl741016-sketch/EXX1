#pragma once
// #pragma pack(4)
/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//-----------------------------------------------------------------------------
//  This is SysInfoTypes.h
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "HwLimits.h"
#include "DeviceTypes.h"
#include "AgInfoTypes.h"
#include "SysInfoCommon.h"
#include "BuildCommon.h"
#include "LinkList.h"
#include "SharedVarsSoc.h"
#include "Telemetry.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
/* GenSIMap section start: PayloadSize */
/*============================= MAIN =============================*/
#define SI_PAYLOAD_SIZE_HEADER              0x00001000    // 4k
#define SI_PAYLOAD_SIZE_MISC                0x00006000    // 24k
#define SI_PAYLOAD_SIZE_PLSTCNT             0x00001000    // 4k
#define SI_PAYLOAD_SIZE_MPINFO              0x00001000    // 4k
#define SI_PAYLOAD_SIZE_NVME                0x00008000    // 32k
#define SI_PAYLOAD_SIZE_LOGINFO             0x00010000    // 64k
#define SI_PAYLOAD_SIZE_NVEC                0x00001000    // 4k
#define SI_PAYLOAD_SIZE_FTL                 0x00008000    // 32k
#define SI_PAYLOAD_SIZE_FDE                 0x00001000    // 4k
#define SI_PAYLOAD_SIZE_TCG                 0x0000A000    // 40k
#define SI_PAYLOAD_SIZE_PLMTMGR             0x0000D000    // 52k
#define SI_PAYLOAD_SIZE_VPINFONM            0x00002800    // 10k
#define SI_PAYLOAD_SIZE_PARITYPU            0x00001000    // 4k
#define SI_PAYLOAD_SIZE_DIRECTIVE           0x00001000    // 4k
#define SI_PAYLOAD_SIZE_UNCTBL              0x00005000    // 20k
#define SI_PAYLOAD_SIZE_TLCBADBLK           0x00002000    // 8k
/*============================= BODY =============================*/
#define SI_PAYLOAD_SIZE_PLIST1              0x00040000    // 256k
#define SI_PAYLOAD_SIZE_PLIST2              0x00040000    // 256k
#define SI_PAYLOAD_SIZE_PURUPLBMP           0x00040000    // 256k
#define SI_PAYLOAD_SIZE_PELS                0x00180000    // 1536k
#define SI_PAYLOAD_SIZE_SECURITY            0x00020000    // 128k
#define SI_PAYLOAD_SIZE_FIRMWARE            0x00800000    // 8192k
#define SI_PAYLOAD_SIZE_RUNODE              0x00800000    // 8192k
#define SI_PAYLOAD_SIZE_RUMGRVAC            0x00200000    // 2048k
#define SI_PAYLOAD_SIZE_TRIMESN             0x00200000    // 2048k
#define SI_PAYLOAD_SIZE_PUMGR               0x00020000    // 128k
#define SI_PAYLOAD_SIZE_TELEMETRY           0x00040000    // 256k
/* GenSIMap section end: PayloadSize */

/* GenSIMap section start: CacheSize */
#define SYSINFO_CACHE_SIZE_MAIN             0x00080000    // 512k
#define SYSINFO_CACHE_SIZE_PLIST            0x00080000    // 512k
#define SYSINFO_CACHE_SIZE_PURUPLBMP        0x00040000    // 256k
#define SYSINFO_CACHE_SIZE_PSTELOG          0x00180000    // 1536k
#define SYSINFO_CACHE_SIZE_SECURITY         0x00020000    // 128k
#define SYSINFO_CACHE_SIZE_FIRMWARE         0x00800000    // 8192k
#define SYSINFO_CACHE_SIZE_RUNODE           0x00800000    // 8192k
#define SYSINFO_CACHE_SIZE_RUVAC            0x00200000    // 2048k
#define SYSINFO_CACHE_SIZE_TRIMESN          0x00200000    // 2048k
#define SYSINFO_CACHE_SIZE_PUMGR            0x00020000    // 128k
#define SYSINFO_CACHE_SIZE_TLELMTY          0x00040000    // 256k
#define SYSINFO_CACHE_SIZE                  0x01740000    // 23808k
#define SI_FREE_SIZE                        0x00032800    // 202k
/* GenSIMap section end: CacheSize */

/* GenSIMap section start: AreaOffset */
#define SYSINFO_OFFSET_MAIN                 0x00000000    // 0k
#define SYSINFO_OFFSET_PLIST                0x00080000    // 512k
#define SYSINFO_OFFSET_PURUPLBMP            0x00480000    // 4608k
#define SYSINFO_OFFSET_FTLRMP               0x004C0000    // 4864k
#define SYSINFO_OFFSET_AGINGEI              0x005C0000    // 5888k
#define SYSINFO_OFFSET_SECURITY             0x00BC0000    // 12032k
#define SYSINFO_OFFSET_FIRMWARE             0x00C00000    // 12288k
/* GenSIMap section end: AreaOffset */

/* GenSIMap section start: SYSINFO_SUBHEADER_CNT_NAND */
#define SYSINFO_SUBHEADER_CNT_NAND          (22)
/* GenSIMap section end: SYSINFO_SUBHEADER_CNT_NAND */

// Header Setting
#define SYSINFO_SIZE_MAINHEADER             64      //Byte
#define SYSINFO_SIZE_SUBHEADER              64      //Byte

#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define SI_RSVD_FTL_SRU                     (9)
#else
#define SI_RSVD_FTL_SRU                     (15) //(17)
#endif
// ===================== PURUPL BITMAP ======================//
#if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
#define SI_MAX_PU_PER_RU                    (256)
#define SI_MAX_RU_PER_PU                    (1662)
#define SI_MAX_PL_PER_RU                    (4)
#define SI_MAX_SLC_RU_PER_PU                (40)
#define SI_SLC_RU_PER_PU                    (SYSINFO_NAND_SBLK_COUNT + SI_RSVD_FTL_SRU)//(21) //sysInfo(4)+FTL(17)
#else
#define SI_MAX_PU_PER_RU                    (128)
#define SI_MAX_RU_PER_PU                    (916)
#define SI_MAX_PL_PER_RU                    (4)
#define SI_MAX_SLC_RU_PER_PU                (22)
#define SI_SLC_RU_PER_PU                    (22)
#endif

#define SI_MAX_RU_CNT_PER_PU                (21) // (8+1+21+2+2+10+10+1+6) = 61, (20-3)*(64/16)=68;
#define SI_RU_2_BLOCK_COUNT                 (SI_MAX_SLC_RU_PER_PU * SI_MAX_PU_PER_RU * SI_MAX_PL_PER_RU)
//======================v Aging Area v======================//

#define SYSINFO_CACHE_BUFFER_SIZE           MAX((uint32_t)(gNfInfo.sizeFrag * gNfInfo.numCh * gNfInfo.numPlane * gNfInfo.numFrag), SYSINFO_CACHE_SIZE_MAIN)
// #define SYSINFO_CACHE_BUFFER_SIZE           (0x100000) //CH * Plane * Auperpage * AuSize

#define SYSINFO_AUX_BUFFER_SIZE             (SYSINFO_CACHE_BUFFER_SIZE * sizeof(Aux_t) / gNfInfo.sizeFrag)

#define SYSINFO_RU2BLOCKTABLE_SIZE          (KBYTE * 84) // 256die * 4pl * 40block * 2Byte

//PList
#define SI_PLIST_MAX_COUNT          128  // Per Die (4 Planes)
#define SI_PLIST_MAX_COUNT_STEP     128

//GList
#define SI_GLIST_MAX_COUNT          ((SI_PAYLOAD_SIZE_GLIST - sizeof(tSI_GLIST_BRIEF)) / sizeof(tSI_GLIST_ENTRY))
#define SI_GLIST_MAX_TYPE           (3)

//Error Log Configure
#define SI_LOGINFO_TAG_ERROR        0x00525245  // 'ERR '

//Smart AvailSpare Super BLK CNT
#define SI_LOGINFO_TAG_SMART        0x54524D53  // 'SMRT'
#define SI_SMART_SP_SYS_SUP_BLK     SYSINFO_NAND_SBLK_COUNT

#if (_GENERATION_ == GENERATION_JE1 || _GENERATION_ == GENERATION_JE2)
    #define SI_SMART_SP_TTL_SUP_BLK (1824) // 1824 = 1817(14% OP)  (Total Block Count Excluding Last WL) + 3 (SysInfo) + 1 (TCG) + 3 (Spare Block)
    #define SI_SMART_NAND_ENDURANCE (6000)
#elif ((_GENERATION_ == GENERATION_LD1) || (_GENERATION_ == GENERATION_JE3)) /// TODO: need check qlc nand spec
    #define SI_SMART_SP_TTL_SUP_BLK (1824) //
    #define SI_SMART_NAND_ENDURANCE (1500)
#elif ((_GENERATION_ == GENERATION_VAIL_A0) || (_GENERATION_ == GENERATION_VAIL_A1) || (_GENERATION_ == GENERATION_VAIL_B0))// by NPD spec
    #define SI_SMART_NAND_ENDURANCE (10000)
#endif

#define SI_NAND_SLC_ENDURANCE (30000)

#define SI_SMART_SP_MIN_SUP_BLK     (SI_SMART_SP_TTL_SUP_BLK - SI_SMART_SP_SYS_SUP_BLK)

// NandBoot Buffer Init Tag
#define SYSINFO_NANDBOOT_INIT_FLAG  DWTAG2HEX('N', 'B', 'O', 'K')
#define SI_TAG_RU2BLOCKRMP          DWTAG2HEX('R', 'U', '2', 'B')

//NVMe - Set Feature configure
#define SI_FEATURE_TAG              0x52464553  // 'SEFR'

//FTL BuildInfo max size & backup count
#define SI_FTL_BDINFO_SIZE          128         // Byte -- Sync with FtlBuildInfo_t
#define SI_FTL_BDINFO_BKUP_COUNT    10

#define SI_SRU_PER_GROUP            (8)    // 128 / 8
#define SI_FTL_CURRENT_HEADER_CNT   (16)
#define SI_MINI_TOTAL_CNT           (176) // 22 * 8 * 1
#define SI_MINI_POOL_CNT            (6 * 16 / 4) // 16 = miniSRU Pool cnt
#define SI_SSLOG_GROUP_CNT          (4)
#define SI_SSLOG_TYPE_CNT           (2)
//-----------------------------------------------------------------------------
//  Aging constant definitions:
//-----------------------------------------------------------------------------
#define AGING_ERDT_EN                       DISABLE

#define AGING_RISKDATA_SIZE             (178)
#define AGING_AUX_ERRDATA_SIZE          (48)

#define AGING_RAIDDATA_SIZE                 (41)

#define AGING_MAX_LOOP                      250
#define AGING_MAX_RERUN_COUNT               10

#define AGING_ERDT_MAX_LOGBLK               300 // QLC numPhyBlk/Die = 7836; eRDT Blk = 7836/2*15% ~= 588

#define DLL_TUNE_AGING                      DWTAG2HEX('D','R','T','N')
#define DLL_TUNE_AGING_LOOP                 DWTAG2HEX('A','G','L','P')
#define DLL_TUNE_AGING_START                DWTAG2HEX('A','G','S','P')
#define DLL_TUNE_AGING_END                  DWTAG2HEX('F','I','N','S')
#define DLL_THRESHOLD                       DWTAG2HEX('T','H','R','E')
#define DLL_OVERLIMIT                       DWTAG2HEX('O','V','L','M')
#define DLL_BOUNDARY_FAIL                   DWTAG2HEX('F','A','I','L')
#define PAD_CAL_TAG_FAIL                    DWTAG2HEX('F','A','I','L')
#define AGING_DRAM_TEST_END                 DWTAG2HEX('D','R','T','E')
#define AGING_DRAM_BOUNDARY                 DWTAG2HEX('B','O','U','T')
#define AGING_DRAM_BOUNDARY_END             DWTAG2HEX('B','O','U','E')
#define JNL_TAG_TCG_SFHDF                   DWTAG2HEX('T','C','G','S')  // 'TCGS' TCG Sflash Defect
#define JNL_TAG_TCG_RKOTPNG                 DWTAG2HEX('T','C','G','R')  // 'TCGR' TCG Root Key OTP Init Fail
#define AGING_DRAM_CPU2_SYNC                0x5A5A5A5A
#define AGING_DRAM_CPU0_ACK                 0xA5A5A5A5
//-----------------------------------------------------------------------------
//  Spor constant definitions:
//-----------------------------------------------------------------------------
#define MAX_STREAM                          (4)  // MAX_STREAM_NUM
#define GC_CLOSE_SRU_STREAM                 (1)
#define PLP_MAX_STREAM                      (MAX_STREAM + GC_CLOSE_SRU_STREAM)
#define NORMAL_STREAM                       (3)  // NORMAL_STREAM_COUNT
#define MAX_FULL_P2LD_CNT                   (6)  // 16T BiCS5, might have 2 full p2l data when plp
#define MAX_BUF_RSVD_WL_CNT                 (2)  // W_BUF_RSVD_WL_CNT
#define MAX_FAST_BUF_CNT                    (16) // W_FAST_BUF_CNT
#define MAX_PU_STREAM_CNT                   ( SI_MAX_PU_PER_RU * MAX_STREAM)
#define MAX_PU_2WL_CNT                      ((SI_MAX_PU_PER_RU * MAX_BUF_RSVD_WL_CNT) + (MAX_FAST_BUF_CNT))
#define RAID_GROUP_CNT                      (95) // RAID_REQ_NUM_TLC + RAID_REQ_NUM_SLC
//-----------------------------------------------------------------------------
//  Private data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

typedef struct {
    U64      SIHistory_L;                                                       //  8
    U64      SIHistory_H;                                                       //  8
    Paa_t    QSPAANext[SYSINFO_TRUNK_MAX_NUM];                                  //  32
    Paa_t    BodyRec[SYSINFO_NAND_AREA_MAX_NUM];                                //  128B
} tSI_MISC_HISTORY;
COMPILE_ASSERT(sizeof(tSI_MISC_HISTORY) == 176, "tSI_MISC_HISTORY size ERROR");

typedef union {
    U8  all[1176];
    struct {
        U64                     SIHistory_L;                                                       //  8
        U64                     SIHistory_H;                                                       //  8
        Paa_t                   QSPAANext[SYSINFO_TRUNK_MAX_NUM];                                  //  32
        Paa_t                   BodyRec[SYSINFO_NAND_AREA_MAX_NUM];                                //  128B
        tSI_NAND_TBL            NandTbl[SYSINFO_NAND_AREA_MAX_NUM];                                //  256B
        tSI_NAND_SYNC           NandSync[SYSINFO_NAND_AREA_MAX_NUM];                               //  256B
        uint32_t                SIEraseCount[SI_NAND_MAX_BANK];                                    //  128B
        uint8_t                 SIBadBank[SI_NAND_MAX_BANK];                                       //  32B
        uint32_t                SIGcEnable;                                                        //  4B
        uint32_t                SIGcAreaMask;                                                      //  4B
        uint32_t                SiNandAreaCount;                                                   //  4B
        uint32_t                SiAreaMaskAll;                                                      //  4B
        uint32_t                SiAreaMaskBody;                                                     //  4B
    } d;
} tSI_INFO_MGR;
COMPILE_ASSERT(sizeof(tSI_INFO_MGR) <= 1176, "tSI_QS_INFO size ERROR");

///------------------------------///
///--- Header Section Start ---///

/// @brief SysInfo sub-header DWord4
typedef union {
    U32 all;
    struct {
        U8      bCH;    //     1B
        U8      bCE;    //     1B
        U8      bLUN;   //     1B
        U8      bCnt;   //     1B
    }d;
} tSI_SUBHEADER_DW4;

/// @brief SysInfo sub-header DWord5
typedef union {
    U32 all;
    struct {
        U32      vscW : 1;    //     1B
        U32      vscR : 1;    //     1B
        U32      revd : 30;   //     1B
    }d;
} tSI_SUBHEADER_DW5;

/// @brief SysInfo sub-header detail
typedef union {
    U8                      all[SYSINFO_SIZE_SUBHEADER];
    struct {
        U32                 dwLabel;        //     4B
        U32                 dwVerNo;        //     4B
        U32                 dwDataSize;     //     4B
        U32                 dwDataOffset;   //     4B
        tSI_SUBHEADER_DW4   dwDWord4;       //     4B
        tSI_SUBHEADER_DW5   accessCap;      //     4B
        U32                 dwDWord[9];     //     36B
        U32                 dwValidTag;     //     4B
    }d;
} tSI_SUBHEADER;
COMPILE_ASSERT(sizeof(tSI_SUBHEADER) == 64, "64 BYTE Only");

/// @brief SysInfo main header
typedef union {
    U8          all[SYSINFO_SIZE_MAINHEADER];
    struct {
        U32     dwTag;          //     4B
        U32     dwVerNo;        //     4B
        U16     wSize;          //     2B sizeof(tSI_MAINHEADER)
        U16     wSubHeaderSize; //     2B sizeof(tSI_SUBHEADER)
        U16     wSubHeaderCnt;  //     2B
        U16     wReserved;      //     2B
        U32     dwAsicId;       //     4B
        U32     dwRsvd[10];
        U32     dwValidTag;
    } d;
} tSI_MAINHEADER;

/// @brief SysInfo header payload
typedef union {
    U8  all[SI_PAYLOAD_SIZE_HEADER];
    struct {
        tSI_MAINHEADER       MainHeader;
        tSI_SUBHEADER        SubHeader[SYSINFO_SUBHEADER_CNT];
    } d;
} tSI_PAYLOAD_HEADER;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_HEADER) == SI_PAYLOAD_SIZE_HEADER, "tSI_PAYLOAD_HEADER size error");
///--- Header Section End!! ---///
///---------------------------///

///------------------------------///
///--- Security Section Start ---///

typedef struct
{
    uint8_t     cmd;
    uint8_t     ProtocolID;  //0x01, 0x02, or 0x06
    uint16_t    length;      //ByteCnt for NVMe
    uint16_t    ComID;
} sAtaCmd;

typedef struct
{
    sEnabledLockingTable *pLockingRangeTable;
    sAtaCmd              mAtaCmd;            // stored trusted command parameter
    uint32_t             rangeCnt;
    uint32_t             *pHstTxRxBuf;
    uint16_t             siloIdxCmd;         // HiByte: Index, LoByte: Cmd, this parameter is also used to identify whether the Silo command is processing or not!!
    uint16_t             SiloComID;
    uint16_t             mReadLockedStatus;  // b0=1: GlobalRange is Read-Locked, b1~b8=1: RangeN is Read-Locked.
    uint16_t             mWriteLockedStatus; // b0=1: GlobalRange is Write-Locked, b1~b8=1: RangeN is Write-Locked.
    uint8_t              m1667Status;
    uint8_t              mTcgStatus;
    BOOL                 TrimReq;
    BOOL                 TableError;
    BOOL                 FED_RstCacheRegen;
    BOOL                 isLockingSPOwned;
} tcgShareVar_t;

///  @brief structure: Tcg Misc
typedef union {
    U8  all[2 * KBYTE];
    struct
    {
        tcgShareVar_t   shareVar;
        U32             eepProgIdx;                     //   4 bytes
        U32             mId;                            //   4 bytes
        U32             mVer;                           //   4 bytes
        U32             cId;                            //   4 bytes
        U32             cVer;                           //   4 bytes
        U32             eepProgLast;                    //   4 bytes
        U8              PSIDbackup[68];                 //  68 bytes
        U8              rsvZone[11];                    //  11 bytes
        U8              devType;                        //   1 bytes
        char            mIdTxt[4];                      //   4 bytes
        char            mVerTxt[4];                     //   4 bytes
        char            cIdTxt[4];                      //   4 bytes
        char            cVerTxt[4];                     //   4 bytes
        char            preformatId[16];                //  16 bytes
    } d;
} tSI_TCG_MISC;
COMPILE_ASSERT(sizeof(tSI_TCG_MISC) == (2 * KBYTE), "tSI_TCG_MISC size ERROR");

///  @brief structure: Tcg Table
typedef struct
{
    tG1 G1;
    tG2 G2;
    tG3 G3;
} tSI_TCG_TBL;

///  @brief structure: Security Misc
typedef union _tSI_SECURITY_MISC
{
    U8  all[4 * KBYTE];
    struct{
        tSI_TCG_MISC        TcgMisc;
    } d;
} tSI_SECURITY_MISC;

/// @brief structure: Security
typedef union _tSI_PAYLOAD_SECURITY
{
    U8  all[SI_PAYLOAD_SIZE_SECURITY];
    struct{
        tSI_TCG_TBL         TcgcTbl;
        tSI_TCG_TBL         TcgmTbl;
        U32                 TcgMbrDsBmp[TCG_MBRDS_BMP_LEN]; //   4420 Bytes
        tSI_SECURITY_MISC   Misc;                           //   4 KBytes
    } d;
} tSI_PAYLOAD_SECURITY;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_SECURITY) == SI_PAYLOAD_SIZE_SECURITY, "SI_PAYLOAD_SIZE_SECURITY size ERROR");

/// @brief structure: Security
typedef union _tSI_PAYLOAD_FIRMWARE
{
    U8  all[SI_PAYLOAD_SIZE_FIRMWARE];
} tSI_PAYLOAD_FIRMWARE;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_FIRMWARE) == SI_PAYLOAD_SIZE_FIRMWARE, "SI_PAYLOAD_SIZE_FIRMWARE size ERROR");

typedef union _tSI_PAYLOAD_RUNODE
{
    U8  all[SI_PAYLOAD_SIZE_RUNODE];
} tSI_PAYLOAD_RUNODE;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_RUNODE) == SI_PAYLOAD_SIZE_RUNODE, "SI_PAYLOAD_SIZE_RUNODE size ERROR");

///---------------------------///
///--- PList Section Start ---///
/// @brief structure: PList count
typedef struct _tSI_PLIST_CNT
{
    U16     wCount[SI_NAND_MAX_CHANNEL][SI_NAND_MAX_CE][SI_NAND_MAX_LUN];
            //   1024B = 2B * 8 * 8 * 8
} tSI_PLIST_CNT;

// /// @brief structure: PList payload
// typedef struct _tSI_PAYLOAD_PLIST
// {
//     U16     wList[SI_NAND_MAX_CHANNEL][SI_NAND_MAX_CE][SI_NAND_MAX_LUN][SI_PLIST_MAX_COUNT];
//             //   512KB = 512 * 2B * 8 * 8 * 4
// } tSI_PAYLOAD_PLIST;

/// @brief structure: Security
typedef union _tSI_PAYLOAD_PURUPLBMP
{
    U8  all[SI_PAYLOAD_SIZE_PURUPLBMP];
} tSI_PAYLOAD_PURUPLBMP;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_PURUPLBMP) == SI_PAYLOAD_SIZE_PURUPLBMP, "SI_PAYLOAD_SIZE_PURUPLBMP size ERROR");

typedef union _tSI_PAYLOAD_PLIST
{
    U8  all[SI_PAYLOAD_SIZE_PLIST1];
    // struct{
    //     U16     wList[SI_NAND_MAX_CHANNEL][SI_NAND_MAX_CE][SI_NAND_MAX_LUN][SI_PLIST_MAX_COUNT];
    // } d;
} tSI_PAYLOAD_PLIST;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_PLIST) == SI_PAYLOAD_SIZE_PLIST1, "SI_PAYLOAD_SIZE_PLIST1 size ERROR");

#define SI_PART_START(area)                 (SI_PARTITION_##area##_START)
#define SI_PART_COUNT(area)                 (SI_PARTITION_##area##_COUNT)
/// Workload log
#define SI_PARTITION_WLL_START              (0)
#define SI_PARTITION_WLL_COUNT              (25)

/// Tracelog slot 0
#define SI_PARTITION_TLS0_START             (SI_PARTITION_WLL_START + SI_PARTITION_WLL_COUNT)
#define SI_PARTITION_TLS0_COUNT             (8)

/// Tracelog slot 1
#define SI_PARTITION_TLS1_START             (SI_PARTITION_TLS0_START + SI_PARTITION_TLS0_COUNT)
#define SI_PARTITION_TLS1_COUNT             (4)

/// Fulldump
#define SI_PARTITION_FULLDUMP_START         (SI_PARTITION_TLS1_START + SI_PARTITION_TLS1_COUNT)
#define SI_PARTITION_FULLDUMP_COUNT         (74)

#define SI_PARTITION_BLOCK_COUNT            (SI_PARTITION_FULLDUMP_START + SI_PARTITION_FULLDUMP_COUNT)

/// Sysinfo ru2block table reserved space
#define SI_RU2BLOCK_RSVD_SIZE               ((SYSINFO_RU2BLOCKTABLE_SIZE - (SI_RU_2_BLOCK_COUNT * sizeof(U16)) - (SI_PARTITION_BLOCK_COUNT * sizeof(U32)) - (2 * sizeof(U32))) / sizeof(U32))

typedef struct {
     U32 die         : 8;
     U32 plane       : 4;
     U32 datetype    : 3;
     U32 bad         : 1;
     U32 block       :16;
} tSI_PARTITION;
COMPILE_ASSERT(sizeof(tSI_PARTITION) == 4, "tSI_PARTITION size ERROR!");

typedef union _tSI_RU2BLOCK_TABLE
{
    U8  all[SYSINFO_RU2BLOCKTABLE_SIZE];                                            // 84K = 86016
    struct{
        U32           Tag;
        U32           CRC;
        U16           rList[SI_RU_2_BLOCK_COUNT];       /// remap block list        // B6: 20*128*4*2 = 20480, B5:40*256*4*2=81920
        tSI_PARTITION pList[SI_PARTITION_BLOCK_COUNT];  /// partition block list    // 80 * 4 = 320
    } d;
} tSI_RU2BLOCK_TABLE;
COMPILE_ASSERT(sizeof(tSI_RU2BLOCK_TABLE) == SYSINFO_RU2BLOCKTABLE_SIZE, "SYSINFO_RU2BLOCKTABLE_SIZE size ERROR");

///--- PList Section End!! ---///
///---------------------------///

///---------------------------///
///--- GList Section Start ---///
typedef union _tSI_GLIST_STATUS
{
    U8  all8;
    struct{
        U8  type       :2;                // 0, Erase 1, Program 2, Read
        U8  chkRmp     :1;                // Check if the block is remapped.
        U8  rmpStatus  :1;                // Check if the remapped block is fail/pass.
        U8  ring       :1;                // Ring buffer times
        U8  reserved   :3;
    } b;
} tSI_GLIST_STATUS;

typedef struct _tSI_GLIST_ENTRY
{
    tSI_GLIST_STATUS    bStatus;
    U16                 bDie;
    U16                 page;
    U16                 curPhyBlk;        // Current phyBlk
    U16                 nxtPhyBlk;        // Next rmp phyBlk
    U16                 logBlk;           // Mapping logic block
    U16                 eraseCnt;         // EraseCnt
    U16                 pwrOnHrs;         // Get from SMART
    U8                  temperature;      // Get from SOC
} tSI_GLIST_ENTRY; // 16 Byte

typedef struct _tSI_GLIST_BRIEF
{
    U16     wCntBrief[SI_GLIST_MAX_TYPE]; // 0: erase 1: write 2: read
    U16     wCntTotal;                    // including ringed entry
} tSI_GLIST_BRIEF;

// typedef union _tSI_PAYLOAD_GLIST
// {
//     U8  all[SI_PAYLOAD_SIZE_GLIST];
//     struct
//     {
//         tSI_GLIST_BRIEF     GListBrief;
//         tSI_GLIST_ENTRY     GList[SI_GLIST_MAX_COUNT];
//     } d;
// } tSI_PAYLOAD_GLIST;
// COMPILE_ASSERT(sizeof(tSI_PAYLOAD_GLIST) == SI_PAYLOAD_SIZE_GLIST, "tSI_PAYLOAD_GLIST size ERROR");
///--- GList Section End!! ---///
///---------------------------///

///--------------------------///
///--- Misc Section Start ---///
typedef union {
    U8          all[256];
    struct {
        NfInfo_t             NandFlashInfo; // 220B
        U32                  NFInfoTag;     //   4B
        U8                   Reserved[32];   //  32B
    } d;
} tSI_NF_INFO;
COMPILE_ASSERT(sizeof(tSI_NF_INFO) == 256, "tSI_NF_INFO size ERROR");

typedef struct
{
    union
    {
        U64 all;
        struct
        {
            U16 verMajor;
            U16 verMinor;
            U16 verSub;
            U16 verRsvd;
        };
    };
} tFW_CTRL_VER;

typedef struct
{
    U32             tag;                 //  4B
    U8              fwRevision[8];       //  8B
    U8              rsvd[6];             //  6B
    U8              svnRevision[6];      //  6B
    // U8  FW_ID_L[8];
    // U8  FW_ID_H[8];
    U8              internalFWRev[8];    //  8B
    U8              rsvd2[8];            //  8B
    U32             fwCrc;               //  4B
    U32             fwSize;              //  4B
    tFW_CTRL_VER    fwCtrlVer;           //  8B
    U32             rsvd3[18];           // 72B
} tFW_CONFIG;
COMPILE_ASSERT(sizeof(tFW_CONFIG) == 128, "tFW_CONFIG size ERROR"); // change to 128


#pragma pack(1)
typedef struct
{
    U32        tag;                 //   4B
    U32        activeFwSlot:8;      //   1B
    U32        bootFwSlot  :8;      //   1B
    U32        rsrv0       :16;     //   2B
    U32        bootArea;            //   4B
    tFW_CONFIG slotCfg[2];          // 128B * 2 slot = 256B
    U32        crc;                 //   4B
    U32        rsvd1[28];           // 112B
} tFW_SLOT_INFO;
#pragma pack()
COMPILE_ASSERT(sizeof(tFW_SLOT_INFO) == 384, "tFW_SLOT_INFO size ERROR"); // change to 384


#if (PLP_SERVICE_TEST)
typedef struct
{
    uint64_t           wlIdx      : 10; // 810 WL
    uint64_t           sRuIdx     : 11; // BiCS5: 1662 Blk
    uint64_t           raidGroup  :  7; // 42 RaidGroup
    uint64_t           nextIdx    :  7;

    uint64_t           reqDoneCnt :  9; // 64 Die, not sure furture project would be 128 Die or not.
    uint64_t           pool       :  5;
    uint64_t           poolIdx    :  7;
    uint64_t           rsvd       :  8;
} tSI_RAID_INFO;
COMPILE_ASSERT(sizeof(tSI_RAID_INFO) == 8, "tSI_RAID_INFO size ERROR");
#endif

#if (WORKLOADLOG_ENABLE)
typedef struct
{
    uint8_t     badBlk[SI_PARTITION_WLL_COUNT];
    uint8_t     rsvd[3];
    uint32_t    eraseBmp;
    uint32_t    entryCnt;
    uint32_t    intervalTime;
    uint32_t    wrDoneBlkIdx;
    uint32_t    wrDoneBlkCnt;
    uint32_t    wrDonePage;
    uint8_t     eraseDoneBlkId;
    uint8_t     rsvd1[3];

}tSI_WLL_INFO;
COMPILE_ASSERT(sizeof(tSI_WLL_INFO) == 56, "tSI_WLL_INFO size ERROR");
#endif

typedef struct
{
    uint32_t    shutdownCnt;
    uint8_t     comMaxTemp;
    uint8_t     comMinTemp;
    uint8_t     comMaxWllLifeTemp;
    uint8_t     comMinWllLifeTemp;
    uint8_t     socMaxTemp;
    uint8_t     socMinTemp;
    uint8_t     socMaxWllLifeTemp;
    uint8_t     socMinWllLifeTemp;
    uint8_t     nandMaxTemp;
    uint8_t     nandMinTemp;
    uint8_t     nandMaxWllLifeTemp;
    uint8_t     nandMinWllLifeTemp;
    uint32_t    lightThrottleStartCnt;
    uint32_t    heavyThrottleStartCnt;
    uint32_t    thmlThrottlingTime;
    uint8_t     thmlVucFakeTempStart: 1;
    uint8_t     rsvd0:                7;
    S8          thmlVucFakeTemp;
    uint8_t     rsvd1[2];

}tSI_THML_INFO;
COMPILE_ASSERT(sizeof(tSI_THML_INFO) == 32, "tSI_THML_INFO size ERROR");

#define VPD_SIZE     256
typedef struct
{
    uint8_t       vpdData[VPD_SIZE];
    struct {
        uint32_t  vpdInitFlag :  8;
        uint32_t  vpdWriteTime: 24;
    };
}tSI_VPD_INFO;
COMPILE_ASSERT(sizeof(tSI_VPD_INFO) == 260, "tSI_VPD_INFO size ERROR");
typedef struct
{
    uint32_t Mode;
    uint32_t Value;
}tSI_DAS_DW14;
COMPILE_ASSERT(sizeof(tSI_DAS_DW14) == 8, "tSI_DAS_DW14 size ERROR");

/// @brief structure: SysInfo misc
typedef union {
    U8  all[SI_PAYLOAD_SIZE_MISC];
    struct {
        tSI_INFO_MGR            InfoMgr;                                            // 1176B
        tSI_NF_INFO             NandInfo;                                           // 256B
        U32                     VerNo[32];                                          // 128B
        U32                     LogIdx;                                             //   4B
        U32                     ZeroLaaExistTag;                                    //   4B; Use for FDE & TCG
        U8                      FwSecurityVersion[8];                               //   8B
        // U8                      SyInLiteOnModelName[NVME_ID_BYTEMAX_MODELNAME];
        // U8                      SyInLiteOnFWRevision[NVME_ID_BYTEMAX_FWREVISION];
        tFW_SLOT_INFO           FwSlot;                                             // 112B
        U32                     plpTag;                                             //   4B
        U32                     pcCnt;                                              //   4B
        U32                     pdCnt;                                              //   4B
        U32                     okFlag;                                             //   4B
        U32                     ccCnt;                                              //   4B
        U32                     capHealth;                                          //   4B
        S32                     compositeTemp;                                      //   4B
        U32                     znsReBuldTag;                                       //   4B
        U32                     znsBufValid;                                        //   4B
        tSI_DAS_DW14            DASInfo;                                            //   8B
#if (PLP_SERVICE_TEST) // ToDo: Move to plp block
        tSI_RAID_INFO           raidInfo[RAID_GROUP_CNT];                           //   8B * 95 (raidGroupCnt) = 760B
        U32                     sporPbaInfo[MAX_PU_STREAM_CNT];                     //   4B * 256die * 2stream  = 2048B
        U32                     hostDataPba[MAX_PU_2WL_CNT];                        //   4B * 256die * 2wl      = 2048B
        U32                     P2LDataPba[PLP_MAX_STREAM * MAX_FULL_P2LD_CNT];     //   4B * (2stream * 2 + 16)= 40B
        U32                     P2LInfoPba[PLP_MAX_STREAM];                         //   4B * 2stream           =  8B
        U16                     sporHostDataCnt[NORMAL_STREAM];                     //   2B
        U8                      sporFullP2LDCnt[PLP_MAX_STREAM];                    //   1B * 2stream          = 2B
        U8                      sporFullP2LICnt[PLP_MAX_STREAM];                    //   1B * 2stream          = 2B
#endif
#if (WORKLOADLOG_ENABLE)
        tSI_WLL_INFO            wllInfo;                                            //  56B
#endif
        //Thermal
        tSI_THML_INFO           thmlInfo;
        // U32                     ftlCrc;
        // U32                     pumgrCrc;
        // U32                     teleCrc;
        // PLP Patrol cycle time
        U8                      plpPatrolVucTag;
        // VPD
        tSI_VPD_INFO            vpdInfo;
        U32                     totalInitCnt;

    } d;
} tSI_PAYLOAD_MISC;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_MISC) == SI_PAYLOAD_SIZE_MISC, "tSI_PAYLOAD_MISC size ERROR");
///--- Misc Section End!! ---///
///--------------------------///

/// @brief structure: SysInfo tSI_PAYLOAD_PLSTCNT
typedef union {
    U8  all[SI_PAYLOAD_SIZE_PLSTCNT];
    struct {
        tSI_PLIST_CNT           PListCntOrigin;                                 // 1024B
        tSI_PLIST_CNT           PListCntTotal;                                  // 1024B
    } d;
} tSI_PAYLOAD_PLSTCNT;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_PLSTCNT) == SI_PAYLOAD_SIZE_PLSTCNT, "tSI_PAYLOAD_MISC size ERROR");
///--- Misc Section End!! ---///
///--------------------------///

///---------------------------///
///--- TCG Section Start ---///
/// @brief structure: SysInfo misc
typedef struct {
    U8  all[SI_PAYLOAD_SIZE_TCG];
} tSI_PAYLOAD_TCG;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_TCG) == SI_PAYLOAD_SIZE_TCG, "tSI_PAYLOAD_MISC size ERROR");

///--- TCG Section End!! ---///
///--------------------------///

//---shutdown save Info start----//
typedef struct {
    U8  all[SI_PAYLOAD_SIZE_PUMGR];
} tSI_PAYLOAD_PUMGR;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_PUMGR) == SI_PAYLOAD_SIZE_PUMGR, "SI_PAYLOAD_SIZE_PUMGR size ERROR");
typedef struct {
    U8  all[SI_PAYLOAD_SIZE_PLMTMGR];
} tSI_PAYLOAD_PLMTMGR;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_PLMTMGR) == SI_PAYLOAD_SIZE_PLMTMGR, "SI_PAYLOAD_SIZE_PLMTMGR size ERROR");

typedef struct {
    U8  all[SI_PAYLOAD_SIZE_RUMGRVAC];
} tSI_PAYLOAD_RUMGRVAC;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_RUMGRVAC) == SI_PAYLOAD_SIZE_RUMGRVAC, "SI_PAYLOAD_SIZE_RUMGRVAC size ERROR");

typedef struct {
    U8  all[SI_PAYLOAD_SIZE_VPINFONM];
} tSI_PAYLOAD_VPINFONM;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_VPINFONM) == SI_PAYLOAD_SIZE_VPINFONM, "SI_PAYLOAD_SIZE_VPINFONM size ERROR");

typedef struct {
    U8  all[SI_PAYLOAD_SIZE_TRIMESN];
} tSI_PAYLOAD_TRIMESN;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_TRIMESN) == SI_PAYLOAD_SIZE_TRIMESN, "SI_PAYLOAD_SIZE_TRIMESN size ERROR");

typedef struct {
    U8  all[SI_PAYLOAD_SIZE_PARITYPU];
} tSI_PAYLOAD_PARITYPU;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_PARITYPU) == SI_PAYLOAD_SIZE_PARITYPU, "SI_PAYLOAD_SIZE_PARITYPU size ERROR");

typedef struct {
    U8  all[SI_PAYLOAD_SIZE_DIRECTIVE];
} tSI_PAYLOAD_DIRECTIVE;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_PARITYPU) == SI_PAYLOAD_SIZE_DIRECTIVE, "SI_PAYLOAD_SIZE_DIRECTIVE size ERROR");

typedef struct {
    U8  all[SI_PAYLOAD_SIZE_TLCBADBLK];
} tSI_PAYLOAD_TLCBADBLK;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_TLCBADBLK) == SI_PAYLOAD_SIZE_TLCBADBLK, "SI_PAYLOAD_SIZE_TLCBADBLK size ERROR");
///--- shutdown save Info End!! ---///

///--- Telemetry ----------///
#pragma pack(1)
typedef struct
{
    uint64_t      NumberofWriteCommands;//
    uint64_t      TotalWriteSectorCount;//
    uint64_t      NumberofReadCommands;//
    uint64_t      TotalReadSectorCount;//
    uint64_t      NumberofE3DFail;
    uint64_t      NumberofBadSector;//?
    uint64_t      NumberofRetryReadFail;
    uint32_t      PowerCycleCount;//
    uint32_t      PowerOnSeconds;//
    uint32_t      ControllerBusyTime;//

    //uint32_t      NormalBootCount;
    //uint32_t      AbnormalBootCount;
    //uint32_t      UnexpectedShutdownCount;//
    uint8_t       reserved[188];
}tSMART_CLEAR;
#pragma pack()
COMPILE_ASSERT(sizeof(tSMART_CLEAR) == 256, " Telemetry Host/Controller-Initiated Clear Smart be 256");

#pragma pack(1)
typedef struct
{
    uint32_t num_Ctrl_Rst_DuringCmd;
    uint32_t num_nssr_DuringCmd;
    uint64_t num_TrimCmd;
    uint64_t num_E3D_fail;
    uint64_t ctrlBusyTimems;
    uint64_t nlbWrite;
    uint64_t nlbTrim;
} tTELNVMe_LOG;
#pragma pack()
COMPILE_ASSERT(sizeof(tTELNVMe_LOG) == 48, "tSI_PAYLOAD_LOGINFO size ERROR");

typedef union {
    U8  all[SI_PAYLOAD_SIZE_TELEMETRY];
    struct
    {
        tSMART_CLEAR      smartClear;
        tTELNVMe_LOG      tele;                               // 3580 byte
    };
} tSI_PAYLOAD_TELEMETRY;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_TELEMETRY) == SI_PAYLOAD_SIZE_TELEMETRY, "SI_PAYLOAD_SIZE_TELEMETRY size ERROR");
///--- Telemetry End----------///

///--------------------------///
///--- NVMe Section Start ---///
typedef struct {
        U32       Tag;
        U32       SaveFeature[16];        // 4B *   16        =    64B
        U32       timeStampFeat_L;        // Save Time Stamp Related Value
        U32       timeStampFeat_H:16;
        U32       timeStampSV:16;
        U32       writeProtect;
        U32       doorbellStride;

        U16       ActiveBucketTimerThreshold;
        U8        ActiveThresholdA;
        U8        ActiveThresholdB;
        U8        ActiveThresholdC;
        U8        ActiveThresholdD;
        U16       ActiveLatencyConfig;
        U8        ActiveLatencyMinimumWindow;
        U16       DebugLogTriggerEnable;
        U8        DiscardDebugLog;
        U8        LatencyMonitorFeatureEnable;
        U8        Reserve0[3];

        U32       ThermalManagement;
        U32       Reserve1[94];
} tSV_FEA;

#define SEC_PW_SIZE     16      ///< 16 Word = 32 Bytes
typedef struct
{
    U16           TAG;                      //  2 B
    U16           Reserve;                  //  2 B
    U16           UserPw[SEC_PW_SIZE];      // 32 Bytes
    U16           MasterPw[SEC_PW_SIZE];    // 32 Bytes
    U16           MasterRv;                 //  2 Bytes
    U8            Level;                    //  1 Byte
    U8            PwEnable;                 //  1 Byte
    U32           CheckSum;                 //  4 Bytes
} tSECURITY_BACKUP;

/// @brief NVMe Name space
typedef struct
{
    U32                     TAG;                        //            4 B
    U16                     numOfNamespacesAttached;    //            2 B
    U16                     numOfNamespacesCreated;     //            2 B
    U64                     uNVMCAP;
    NvmeNsMgrNamespace_t    ns[NVME_NUM_OF_NAMESPACES];      // 52 * 32 = 1664 B      Total: 1672 B
} tNAMESPACE;

typedef struct
{
    union
    {
        uint8_t all[64];
        struct
        {
            U32             TAG;

        };
    };
}tNvmeSrsVUC;
COMPILE_ASSERT(sizeof(tNvmeSrsVUC)==64, "check SRS VUC size = 64");

typedef struct
{
    union
    {
        uint8_t all[96];
        // struct
        // {
        //     uint32_t    zoneListHead[cZoneStateNum];
        //     uint32_t    zoneListTail[cZoneStateNum];
        //     uint32_t    zoneListCnt[cZoneStateNum];
        // };
    };
}NvmeZoneList_t;
COMPILE_ASSERT(sizeof(NvmeZoneList_t)==96, "check zone brief size = 96");

typedef struct
{
    uint16_t CNTLID;           ///< Controller Identifier Byte[01:00]
    uint16_t PORTID;           ///< Port Identifier Byte[03:02]
    uint8_t  CRT;              ///< Controller Resource Types Byte[04]
    uint8_t  reserved5[27];    ///< Reserved Byte[31:05]
    uint32_t VQFRT;            ///< VQ Resources Flexible Total Byte[35:32]
    uint32_t VQRFA;            ///< VQ Resources Flexible Assigned Byte[39:36]
    uint16_t VQRFAP;           ///< VQ Resources Flexible Allocated to Primary Byte[41:40]
    uint16_t VQPRT;            ///< VQ Resources Private Total Byte[43:42]
    uint16_t VQFRSM;           ///< VQ Resources Flexible Secondary Maximum Byte[45:44]
    uint16_t VQGRAN;           ///< VQ Flexible Resource Preferred Granularity Byte[47:46]
    uint8_t  reserved48[16];   ///< Reserved Byte[63:48]
    uint32_t VIFRT;            ///< VI Resources Flexible Total Byte[67:64]
    uint32_t VIRFA;            ///< VI Resources Flexible Assigned Byte[71:68]
    uint16_t VIRFAP;           ///< VI Resources Flexible Allocated to Primary Byte[73:72]
    uint16_t VIPRT;            ///< VI Resources Private Total Byte[75:74]
    uint16_t VIFRSM;           ///< VI Resources Flexible Secondary Maximum Byte[77:76]
    uint16_t VIGRAN;           ///< VI Flexible Resource Preferred Granularity Byte[79:78]
} NvmePrimaryControllerCaps_t;
COMPILE_ASSERT(sizeof(NvmePrimaryControllerCaps_t) == 80, "Nvme Primary Controller Caps size shall be 80");

typedef struct
{
    uint16_t SCID;             ///< Secondary Controller Identifier Byte[01:00]
    uint16_t PCID;             ///< Primary Controller Identifier Byte[03:02]
    uint8_t  SCS;              ///< Secondary Controller State Byte[04]
    uint8_t  reserved5[3];     ///< Reserved Byte[07:05]
    uint16_t VFN;              ///< Virtual Function Number Byte[09:08]
    uint16_t NVQ;              ///< Number of VQ Flexible Resources Assigned Byte[11:10]
    uint16_t NVI;              ///< Number of VI Flexible Resources Assigned Byte[13:12]
    uint8_t  reserved14[18];   ///< Reserved Byte[31:14]
} NvmeSecondaryControllerEntry_t;
COMPILE_ASSERT(sizeof(NvmeSecondaryControllerEntry_t) == 32, "Nvme Secondary Controller Entry size shall be 32");

typedef struct
{
    U32                            TAG;                                        // 4 B
    NvmePrimaryControllerCaps_t    primaryControllerCap;                       // 80B
    NvmeSecondaryControllerEntry_t secondaryController[NUMBER_OF_MAX_HW_PCIE_VF];  // 32B *32 = 1024B
} VirtualizationManagement_t;
COMPILE_ASSERT(sizeof(VirtualizationManagement_t) == 1108, "Virtualization Management_t size shall be 1108");

/// @brief curr NVMe Name space
typedef struct
{
    U32                      create   :1;
    U32                      delete   :1;
    U32                      reserved :30;
    U32                      nsid     :32;
    U32                      laaE_L;
    U32                      laaE_U;
} tCurrNamespace;

typedef union {
    U8          all[SI_PAYLOAD_SIZE_NVME];
    struct {
        U32                  NvmeTag;                               //                 4
        U32                  rsvd0[103];                            // 103 * 4   =   412
        tNAMESPACE           Namespace;                             //              1672
        tSV_FEA              Feature;                               // 4B *  120 =   480
        tNvmeSrsVUC          SrsVUC;
        SanitizeMgr_t        SanitizeMgr;                                 //                64
        // tSECURITY_BACKUP     SCU_CMD;                               //                76
        // NvmeZoneList_t       ZoneList[NVME_NUM_OF_NAMESPACES];      // 96B * 4 = 384B

        VirtualizationManagement_t VM;                              // 1108B

        U64                  testCapSize;
        tCurrNamespace       currNamespace;
        U32                  Reserved[3902];                        // 4B * 3902 = 15608        Total 32KB

    } d;
} tSI_PAYLOAD_NVME;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_NVME) == SI_PAYLOAD_SIZE_NVME, "tSI_PAYLOAD_NVME size ERROR");
///--- NVMe Section End!! ---///
///--------------------------///

///-------------------------///
///--- Log Section Start ---///
#pragma pack(1)
typedef struct
{
    U32             EOM_Gen_cnt;
}tEOM_LOG;
#pragma pack()
COMPILE_ASSERT(sizeof(tEOM_LOG) == sizeof(U32), "tEOM_LOG size ERROR");

#pragma pack(1)
typedef struct {
    U32 unsafeFlag  :1;
    U32 fwActFlag   :1;     // Persistent Event Log
    U32 reserved    :30;
} tLOG_FLAG;
#pragma pack()
COMPILE_ASSERT(sizeof(tLOG_FLAG) == sizeof(U32), "tSMR_LOG size ERROR");

/// @brief NVMe Admin Get Log Page - Error Information Log Entry (Log Identifier 01h)
#pragma pack(1)
typedef struct
{
    uint64_t errorCount;                         /// a 64-bit incrementing error count (bytes[07:00])
    uint16_t submissionQueueID;                  ///< the Submission Queue Identifier of command the error information is associated with (bytes[09:08])
    uint16_t commandId;                          ///< indicates the Command Identifier of the command that the error is associated with (bytes[11:10])
    uint16_t statusField;                        ///< the Status Field for the command that completed (bytes[13:12])

    ParameterErrorLocation_t paraErrLoc;         /// Parameter Error Location: indicates byte and bit of command parameter error is associated with (byte[15:14])

    uint64_t lba;                                ///< indicates the first LBA that experienced the error condition (bytes[23:16])
    uint32_t nsId;                               ///< indicates the NSID of the namespace that the error is associated with (bytes[27:24])
    uint8_t  vendorSpecificInformationAvailable; ///< provides the log page identifier associated with that page (bytes[28])
    uint8_t  reserved29[3];                      ///< Reserved (bytes[31:29])
    uint64_t commandSpecificInformation;         ///< Command Specific Information (bytes[39:32])
    uint16_t transportTypeSpecificInfo;
    uint8_t  reserved42[14];                     ///< Reserved (bytes[63:42])

    uint32_t Power_on_Sec;                      /// for telemetry using, not in nvme spec
    uint32_t Power_on_cout;                     /// for telemetry using, not in nvme spec

} LogPageErrorInfoEntry_t;
#pragma pack()
COMPILE_ASSERT(sizeof(LogPageErrorInfoEntry_t) == 64, " LogPageErrorInfoEntry_t size shall be 64");

#pragma pack(1)
typedef struct
{
    DlinkEntry_t            dlink;
    LogPageErrorInfoEntry_t errorInformationLogEntry;

}NvmeErrorLogInfoEntry_t;
#pragma pack()
COMPILE_ASSERT(sizeof(NvmeErrorLogInfoEntry_t) == 72, " NvmeErrorLogInfoEntry_t size shall be 72");

#pragma pack(1)
typedef struct {
    U64             ErrorLogTotalCount;
    LinkHeadTail_t  errorInfoEntryList;                  ///< error info entry list
    U32             errorInfoEntryCount;                 ///< error info entry count
    U32             lastErrorLogIndex;
    NvmeErrorLogInfoEntry_t   ErrorLogEntry[NVME_ERROR_LOG_ENTIRIES];
} tERR_LOG;
#pragma pack()
COMPILE_ASSERT(sizeof(tERR_LOG) == ((72 * (NVME_ERROR_LOG_ENTIRIES)) + 24), "tERR_LOG size ERROR");

typedef struct ATTR_PACKED {
    // Smart
    U64 dataUniRd[2];          // 1
    U64 dataUniWr[2];          // 2
    U64 hostRdCmd[2];          // 3
    U64 hostWrCmd[2];          // 4
    U64 ctrlBusyTime[2];       // 5
    U64 pwrCycCnt[2];          // 6
    U64 pwrOnHrs[2];           // 7
    U64 unsafePwrCycCnt[2];    // 8
    U64 medAndDataErrCnt[2];   // 9
    U64 errLogEntryCnt;     // 10
    U64 warnTempTime;       // 11    // SMART Warning  Time
    U64 critTempTime;       // 12    // SMART Critical Time
    U8  reserv_13;          // 13
    U8  percentageUsed;
    U8  ReAssignedSecCnt;            // ReAssignedSectorCount
    U8  PgmFailCnt_W;                // ProgramFailCountWorst
    U8  PgmFailCnt_T;                // ProgramFailCountTotal
    U8  ErsFailCnt_W;                // EraseFailCountWorst
    U8  ErsFailCnt_T;                // EraseFailCountTotal
    U8  WearLvlCnt;                  // WearLevelingCount;
    U32 RsvBlkCnt;          // 14    // ReservedBlockCount;
    U8  UsedRsvBlkCnt_W;             // UsedReservedBlockCountWorst;
    U8  UsedRsvBlkCnt_T;             // UsedReservedBlockCountTotal;
    U64 WCSFlushCnt;
    U64 WCSUnalignedIO;
    U32 WCSLbaMapCnt;
    U8  WCSWearRangeDelta;
    U8  CriticalWarn;
    U16 availableSpare;
    U8  reserv_17[1];
    U64 writtenToNAND[2];   // 18
    U32 overHeatWarnTime;            // WCS SMART Warning  Throttling Time
    U32 overHeatCritTime;            // WCS SMART Critical Throttling Time
    U32 smartCapHealth;
    U64 remainDataUnitRd;
    U64 remainDataUnitWr;

    // Ocp Features
    U32 shutdownTempTime;
    U64 ocpFahLastRecordHours;
    U32 ocpFahLastRecordSec;
    U32 pwrOnSec;
    U64 ocpMediaReadPmaCnt;
    U32 badSysNandBlkCnt;
    U16 badSysNandBlkNorm;
    U32 xorRecoveryCount;
    U32 softEccErrCnt;
    U16 e2eErrorDetected;
    U32 e2eErrorCorrected;
    U8  sysDataPercentageUsed;
    U16 userEraseCntMin;
    U16 userEraseCntMax;
    U32 thermalMt1TransCnt;
    U32 thermalMt2TransCnt;
    U32 thermalMt3TransCnt;
    U32 ocpIncompleteShutdown;
    U8  nvmeShutdownProcessed;
    U8  percentageFreeBlks;
    U8  reserv_18;
    //other
    U32 badPoolBlkCnt;
    U8  unsafePwrflag;
    U32 persLogSmartIntTime;
    U32 dram1BitErrorCount;
    U32 dram2BitErrorCount;
    U32 Sram1BitErrorCount;
    U32 Sram2BitErrorCount;
    U32 reserved[1];

} tSMR_LOG;
COMPILE_ASSERT(sizeof(tSMR_LOG) == (44 * sizeof(U64)), "tSMR_LOG size ERROR");

#pragma pack(1)
typedef struct ATTR_PACKED
{
    // Smart-add
    uint64_t  programFailCount_raw          :48;
    uint64_t  eraseFailCount_raw            :48;

    union
    {
        uint32_t  wearLevelingCount_raw[4];
        struct
        {
            uint32_t  wearLevelingCount     :32;
            uint32_t  wearLevelingEcTotal   :32;
            uint32_t  wearLevelingEcMin     :16;
            uint32_t  wearLevelingEcMax     :16;
            uint32_t  wearLevelingEcAvg     :16;
            uint32_t  reserved0             :16;
        }wll;
    };

    uint64_t  e2eErrorDetectionCount_raw    :48;
    uint64_t  reserved1                     :16;

    uint64_t  crcErrorCount_raw             :48; // SOLIDIGM not support
    uint64_t  mediaWearPercentage_raw       :48; // SOLIDIGM not support

    uint64_t  hostReads_raw                 :48; // SOLIDIGM only
    uint64_t  reserved2                     :16;

    uint64_t  timedWorkload_raw             :48; // SOLIDIGM not support
    uint64_t  reserved3                     :16;

    uint64_t  thermalThrottleStatus_raw     :48; // SOLIDIGM only
    uint64_t  reserved4                     :16;

    uint64_t  retryBufOverflowCount_raw     :48; // SOLIDIGM not support
    uint64_t  pllLockLossCount_raw          :48; // SOLIDIGM not support

    uint64_t  nandBytesWritten_raw          :48;
    uint64_t  reserved5                     :16;

    uint64_t  hostBytesWritten_raw          :48;
    uint64_t  reserved6                     :16;

    uint64_t  hostContextWearUsed_raw       :32; // SOLIDIGM not support

    uint64_t  piGuardFail                   :16;
    uint64_t  piReftagFail                  :16;
    uint64_t  piAppTagFail                  :16;
    uint64_t  reserved7                     :16;

    uint64_t  pcieEcrcErr                   :48;
    uint64_t  reserved8                     :16;

    uint64_t  uncerrSectorCnt               :48;
    uint64_t  reserved9                     :16;

    struct
    {
        uint64_t detectCnt                  :48;
        uint64_t correctionCnt              :48;
    } nandEcc[3];

    uint32_t  gcCnt                         :32;

    uint64_t  raidRecoveryRD0FailCnt        :16;
    uint64_t  raidRecoveryRD1FailCnt        :16;
    uint64_t  raidRecoveryGCFailCnt         :16;
    uint64_t  reserved10                    :16;
    uint64_t  InflightADCmd                 :16;
    uint64_t  InflightRD0Cmd                :16;
    uint64_t  InflightRD1Cmd                :16;
    uint64_t  InflightWCmd                  :16;
    uint32_t  dieFailCnt                    :32;

    struct
    {
        uint32_t  hostReadRefreshCnt        :32;
        uint32_t  patrolReadRefreshCnt      :32;
        uint32_t  readBackRefreshCnt        :32;
        uint32_t  scanReadRefreshCnt        :32;
        uint32_t  readDisturbRefreshCnt     :32;
    }npd;
} tSMRADD_LOG;
#pragma pack()
COMPILE_ASSERT(sizeof(tSMRADD_LOG) == (52 * sizeof(U32)), "tSMRADD_LOG size ERROR");

typedef struct ATTR_PACKED
{
    union{
        uint8_t LatencyMonitorFeatureStatus;
        struct{
            uint8_t LatencyMonitorFeatureEnable : 1; //(default 0x1)
            uint8_t ActiveLatencyMode1 : 1; //Active Latency Config/Active Latency Mode 1 Supported. Mode 1: Max Latency, None Mode1: First Latency (default 0x1)
            uint8_t ActiveLatencyMeasured : 1; // Active Measured Latency Supported (default 0x1)
            uint8_t rsvd0: 5;
        }LatencyMonitorStatus;
    };

    uint8_t reserved0;
    uint16_t ActiveBucketTimer; //The Active Bucket Timer is in 5-minute increments (No default)
    uint16_t ActiveBucketTimerThreshold; //If not set 0, Compare with the Active Bucket Timer. (default 0x7E0)
    uint8_t ActiveThresholdA; //in 5ms increments, IO command latency threshold A (default 0x05)
    uint8_t ActiveThresholdB; //in 5ms increments, IO command latency threshold B (default 0x13)
    uint8_t ActiveThresholdC; //in 5ms increments, IO command latency threshold C (default 0x1E)
    uint8_t ActiveThresholdD; //in 5ms increments, IO command latency threshold D (default 0x2E)
    union{
        uint16_t ActiveLatencyConfig;
        struct{
            uint16_t ActiveLatencyConfReadBucket0 : 1;
            uint16_t ActiveLatencyConfWriteBucket0 : 1;
            uint16_t ActiveLatencyConfDeAllocTrimBucket0 : 1;
            uint16_t ActiveLatencyConfReadBucket1 : 1;
            uint16_t ActiveLatencyConfWriteBucket1 : 1;
            uint16_t ActiveLatencyConfDeAllocTrimBucket1 : 1;
            uint16_t ActiveLatencyConfReadBucket2 : 1;
            uint16_t ActiveLatencyConfWriteBucket2 : 1;
            uint16_t ActiveLatencyConfDeAllocTrimBucket2 : 1;
            uint16_t ActiveLatencyConfReadBucket3 : 1;
            uint16_t ActiveLatencyConfWriteBucket3 : 1;
            uint16_t ActiveLatencyConfDeAllocTrimBucket3 : 1;
            uint16_t rsvd1: 4;
        }ActiveConfig;
    };


    uint8_t ActiveLatencyMinimumWindow; //in 100ms increments. If the Active Latency Minimum Window time has not expired and an event that is configure  will not be update. (default 0x0A)
    uint8_t reserved1[19];
    //32
    union{
        uint32_t ActiveBucketCounter[16];
        struct{
            uint32_t reserved2;
            uint32_t ActiveBucketDeAllocTrimCounter0;
            uint32_t ActiveBucketWriteCounter0;
            uint32_t ActiveBucketReadCounter0;
            uint32_t reserved3;
            uint32_t ActiveBucketDeAllocTrimCounter1;
            uint32_t ActiveBucketWriteCounter1;
            uint32_t ActiveBucketReadCounter1;
            uint32_t reserved4;
            uint32_t ActiveBucketDeAllocTrimCounter2;
            uint32_t ActiveBucketWriteCounter2;
            uint32_t ActiveBucketReadCounter2;
            uint32_t reserved5;
            uint32_t ActiveBucketDeAllocTrimCounter3;
            uint32_t ActiveBucketWriteCounter3;
            uint32_t ActiveBucketReadCounter3;
        }ActiveCounter;
    };
 //96
    union{
        uint64_t ActiveBucketStamp[12];
        struct{
            uint64_t ActiveBucketDeAllocTrimStamp3;
            uint64_t ActiveBucketWriteStamp3;
            uint64_t ActiveBucketReadStamp3;
            uint64_t ActiveBucketDeAllocTrimStamp2;
            uint64_t ActiveBucketWriteStamp2;
            uint64_t ActiveBucketReadStamp2;
            uint64_t ActiveBucketDeAllocTrimStamp1;
            uint64_t ActiveBucketWriteStamp1;
            uint64_t ActiveBucketReadStamp1;
            uint64_t ActiveBucketDeAllocTrimStamp0;
            uint64_t ActiveBucketWriteStamp0;
            uint64_t ActiveBucketReadStamp0;
        }ActiveStamp;
    };
//192
    union{
        uint16_t ActiveBucketLatency[12];
        struct{
            uint16_t ActiveBucketDeAllocTrimLatency3;
            uint16_t ActiveBucketWriteLatency3;
            uint16_t ActiveBucketReadLatency3;
            uint16_t ActiveBucketDeAllocTrimLatency2;
            uint16_t ActiveBucketWriteLatency2;
            uint16_t ActiveBucketReadLatency2;
            uint16_t ActiveBucketDeAllocTrimLatency1;
            uint16_t ActiveBucketWriteLatency1;
            uint16_t ActiveBucketReadLatency1;
            uint16_t ActiveBucketDeAllocTrimLatency0;
            uint16_t ActiveBucketWriteLatency0;
            uint16_t ActiveBucketReadLatency0;
        }ActiveLatency;
    };
//216
    union{
        uint16_t ActiveBucketStampUnit;
        struct{
            uint16_t ActiveBucketReadStampUnit0 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketWriteStampUnit0 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketDeAllocTrimStampUnit0 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketReadStampUnit1 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketWriteStampUnit1 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketDeAllocTrimStampUnit1 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketReadStampUnit2 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketWriteStampUnit2 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketDeAllocTrimStampUnit2 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketReadStampUnit3 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketWriteStampUnit3 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketDeAllocTrimStampUnit3 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t rsvd2 : 4;
        }ActiveStampUnit;
    };
    uint8_t reserved6[22];
//240
    union{
        uint32_t StaticBucketCounter[16];
        struct{
            uint32_t reserved7;
            uint32_t StaticBucketDeAllocTrimCounter0;
            uint32_t StaticBucketWriteCounter0;
            uint32_t StaticBucketReadCounter0;
            uint32_t reserved8;
            uint32_t StaticBucketDeAllocTrimCounter1;
            uint32_t StaticBucketWriteCounter1;
            uint32_t StaticBucketReadCounter1;
            uint32_t reserved9;
            uint32_t StaticBucketDeAllocTrimCounter2;
            uint32_t StaticBucketWriteCounter2;
            uint32_t StaticBucketReadCounter2;
            uint32_t reserved10;
            uint32_t StaticBucketDeAllocTrimCounter3;
            uint32_t StaticBucketWriteCounter3;
            uint32_t StaticBucketReadCounter3;
        }StaticCounter;
    };
//304
    union{
        uint64_t StaticBucketStamp[12];
        struct{
            uint64_t StaticBucketDeAllocTrimStamp3;
            uint64_t StaticBucketWriteStamp3;
            uint64_t StaticBucketReadStamp3;
            uint64_t StaticBucketDeAllocTrimStamp2;
            uint64_t StaticBucketWriteStamp2;
            uint64_t StaticBucketReadStamp2;
            uint64_t StaticBucketDeAllocTrimStamp1;
            uint64_t StaticBucketWriteStamp1;
            uint64_t StaticBucketReadStamp1;
            uint64_t StaticBucketDeAllocTrimStamp0;
            uint64_t StaticBucketWriteStamp0;
            uint64_t StaticBucketReadStamp0;
        }StaticStamp;
    };
//400
    union{
        uint16_t StaticBucketLatency[12];
        struct{
            uint16_t StaticBucketDeAllocTrimLatency3;
            uint16_t StaticBucketWriteLatency3;
            uint16_t StaticBucketReadLatency3;
            uint16_t StaticBucketDeAllocTrimLatency2;
            uint16_t StaticBucketWriteLatency2;
            uint16_t StaticBucketReadLatency2;
            uint16_t StaticBucketDeAllocTrimLatency1;
            uint16_t StaticBucketWriteLatency1;
            uint16_t StaticBucketReadLatency1;
            uint16_t StaticBucketDeAllocTrimLatency0;
            uint16_t StaticBucketWriteLatency0;
            uint16_t StaticBucketReadLatency0;
        }StaticLatency;
    };
//424
    union{
        uint16_t StaticBucketStampUnit;
        struct{
            uint16_t StaticBucketReadStampUnit0 : 1;
            uint16_t StaticBucketWriteStampUnit0 : 1;
            uint16_t StaticBucketDeAllocTrimStampUnit0 : 1;
            uint16_t StaticBucketReadStampUnit1 : 1;
            uint16_t StaticBucketWriteStampUnit1 : 1;
            uint16_t StaticBucketDeAllocTrimStampUnit1 : 1;
            uint16_t StaticBucketReadStampUnit2 : 1;
            uint16_t StaticBucketWriteStampUnit2 : 1;
            uint16_t StaticBucketDeAllocTrimStampUnit2 : 1;
            uint16_t StaticBucketReadStampUnit3 : 1;
            uint16_t StaticBucketWriteStampUnit3 : 1;
            uint16_t StaticBucketDeAllocTrimStampUnit3 : 1;
            uint16_t rsvd3 : 4;
        }StaticStampUnit;
    };

    uint8_t reserved11[22];
//448
    union{
        uint16_t DebugLogTriggerEnable;
        struct{
            uint16_t DebugLogTriggerReadEnable0 :1;
            uint16_t DebugLogTriggerWriteEnable0 :1;
            uint16_t DebugLogTriggerDeAllocTrimEnable0 :1;
            uint16_t DebugLogTriggerReadEnable1 :1;
            uint16_t DebugLogTriggerWriteEnable1 :1;
            uint16_t DebugLogTriggerDeAllocTrimEnable1 :1;
            uint16_t DebugLogTriggerReadEnable2 :1;
            uint16_t DebugLogTriggerWriteEnable2 :1;
            uint16_t DebugLogTriggerDeAllocTrimEnable2 :1;
            uint16_t DebugLogTriggerReadEnable3 :1;
            uint16_t DebugLogTriggerWriteEnable3 :1;
            uint16_t DebugLogTriggerDeAllocTrimEnable3 :1;
            uint16_t rsvd4 : 4;
        }DebugEnable;
    };
//450
    uint16_t DebugLogMeasuredLatency; //in 1ms increments
    uint64_t DebugLogLatencyStamp;
    uint16_t DebugLogPointer; //telemetry or other type debug log
//462
    union{
        uint16_t DebugCounterTriggerSource;
        struct{
            uint16_t DebugCounterTriggerSourceRead0 : 1; //DebugCounterTriggerSource only 1 bit can be set 1.
            uint16_t DebugCounterTriggerSourceWrite0 : 1;
            uint16_t DebugCounterTriggerSourceDeAllocTrim0 : 1;
            uint16_t DebugCounterTriggerSourceRead1 : 1;
            uint16_t DebugCounterTriggerSourceWrite1 : 1;
            uint16_t DebugCounterTriggerSourceDeAllocTrim1 : 1;
            uint16_t DebugCounterTriggerSourceRead2 : 1;
            uint16_t DebugCounterTriggerSourceWrite2 : 1;
            uint16_t DebugCounterTriggerSourceDeAllocTrim2 : 1;
            uint16_t DebugCounterTriggerSourceRead3 : 1;
            uint16_t DebugCounterTriggerSourceWrite3 : 1;
            uint16_t DebugCounterTriggerSourceDeAllocTrim3 : 1;
            uint16_t rsvd5 : 4;
        }DebugSource;
    };
    uint8_t DebugLogStampUnits : 1;
    uint8_t rsvd6 : 7;
    uint8_t reserved12[29];
    uint16_t LogPageVersion;
    uint64_t LogPageGUID[2];
}tOPCLatencyMon_LOG;
COMPILE_ASSERT(sizeof(tOPCLatencyMon_LOG) == 512, " OPC Latency Monitoring size shall be 512");

typedef struct ATTR_PACKED
{
    union{
        uint8_t LatencyMonitorFeatureStatus;
        struct{
            uint8_t LatencyMonitorFeatureEnable : 1; //(default 0x1)
            uint8_t ActiveLatencyMode1 : 1; //Active Latency Config/Active Latency Mode 1 Supported. Mode 1: Max Latency, None Mode1: First Latency (default 0x1)
            uint8_t ActiveLatencyMeasured : 1; // Active Measured Latency Supported (default 0x1)
            uint8_t rsvd0: 5;
        }LatencyMonitorStatus;
    };

    uint8_t reserved0;
    uint16_t ActiveBucketTimer; //The Active Bucket Timer is in 5-minute increments (No default)
    uint16_t ActiveBucketTimerThreshold; //If not set 0, Compare with the Active Bucket Timer. (default 0x7E0)
    uint8_t ActiveThresholdA; //in 5ms increments, IO command latency threshold A (default 0x05)
    uint8_t ActiveThresholdB; //in 5ms increments, IO command latency threshold B (default 0x13)
    uint8_t ActiveThresholdC; //in 5ms increments, IO command latency threshold C (default 0x1E)
    uint8_t ActiveThresholdD; //in 5ms increments, IO command latency threshold D (default 0x2E)
    union{
        uint16_t ActiveLatencyConfig;
        struct{
            uint16_t ActiveLatencyConfFlushBucket0 : 1;
            uint16_t ActiveLatencyConfFlushBucket1 : 1;
            uint16_t ActiveLatencyConfFlushBucket2 : 1;
            uint16_t ActiveLatencyConfFlushBucket3 : 1;
            uint16_t rsvd1: 12;
        }ActiveConfig;
    };


    uint8_t ActiveLatencyMinimumWindow; //in 100ms increments. If the Active Latency Minimum Window time has not expired and an event that is configure  will not be update. (default 0x0A)
    uint8_t reserved1[19];
    //32
    union{
        uint32_t ActiveBucketCounter[16];
        struct{
            uint32_t reserved0[3];
            uint32_t ActiveBucketFlushCounter0;
            uint32_t reserved1[3];
            uint32_t ActiveBucketFlushCounter1;
            uint32_t reserved2[3];
            uint32_t ActiveBucketFlushCounter2;
            uint32_t reserved3[3];
            uint32_t ActiveBucketFlushCounter3;
        }ActiveCounter;
    };
 //96
    union{
        uint64_t ActiveBucketStamp[12];
        struct{
            uint64_t reserved[8];
            uint64_t ActiveBucketFlushStamp3;
            uint64_t ActiveBucketFlushStamp2;
            uint64_t ActiveBucketFlushStamp1;
            uint64_t ActiveBucketFlushStamp0;
        }ActiveStamp;
    };
//192
    union{
        uint16_t ActiveBucketLatency[12];
        struct{
            uint16_t reserved[8];
            uint16_t ActiveBucketFlushLatency3;
            uint16_t ActiveBucketFlushLatency2;
            uint16_t ActiveBucketFlushLatency1;
            uint16_t ActiveBucketFlushLatency0;
        }ActiveLatency;
    };
//216
    union{
        uint16_t ActiveBucketStampUnit;
        struct{
            uint16_t ActiveBucketFlushStampUnit0 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketFlushStampUnit1 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketFlushStampUnit2 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketFlushStampUnit3 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t rsvd2 : 12;
        }ActiveStampUnit;
    };
    uint8_t reserved2[22];
//240
    union{
        uint32_t StaticBucketCounter[16];
        struct{
            uint32_t reserved0[3];
            uint32_t StaticBucketFlushCounter0;
            uint32_t reserved1[3];
            uint32_t StaticBucketFlushCounter1;
            uint32_t reserved2[3];
            uint32_t StaticBucketFlushCounter2;
            uint32_t reserved3[3];
            uint32_t StaticBucketFlushCounter3;
        }StaticCounter;
    };
//304
    union{
        uint64_t StaticBucketStamp[12];
        struct{
            uint64_t reserved[8];
            uint64_t StaticBucketFlushStamp3;
            uint64_t StaticBucketFlushStamp2;
            uint64_t StaticBucketFlushStamp1;
            uint64_t StaticBucketFlushStamp0;
        }StaticStamp;
    };
//400
    union{
        uint16_t StaticBucketLatency[12];
        struct{
            uint16_t reserved[8];
            uint16_t StaticBucketFlushLatency3;
            uint16_t StaticBucketFlushLatency2;
            uint16_t StaticBucketFlushLatency1;
            uint16_t StaticBucketFlushLatency0;
        }StaticLatency;
    };
//424
    union{
        uint16_t StaticBucketStampUnit;
        struct{
            uint16_t StaticBucketFlushStampUnit0 : 1;
            uint16_t StaticBucketFlushStampUnit1 : 1;
            uint16_t StaticBucketFlushStampUnit2 : 1;
            uint16_t StaticBucketFlushStampUnit3 : 1;
            uint16_t rsvd : 12;
        }StaticStampUnit;
    };

    uint8_t reserved3[22];
//448
    union{
        uint16_t DebugLogTriggerEnable;
        struct{
            uint16_t DebugLogTriggerFlushEnable0 :1;
            uint16_t DebugLogTriggerFlushEnable1 :1;
            uint16_t DebugLogTriggerFlushEnable2 :1;
            uint16_t DebugLogTriggerFlushEnable3 :1;
            uint16_t rsvd : 12;
        }DebugEnable;
    };
//450
    uint16_t DebugLogMeasuredLatency; //in 1ms increments
    uint64_t DebugLogLatencyStamp;
    uint16_t DebugLogPointer; //telemetry or other type debug log
//462
    union{
        uint16_t DebugCounterTriggerSource;
        struct{
            uint16_t DebugCounterTriggerSourceFlush0 : 1; //DebugCounterTriggerSource only 1 bit can be set 1.
            uint16_t DebugCounterTriggerSourceFlush1 : 1;
            uint16_t DebugCounterTriggerSourceFlush2 : 1;
            uint16_t DebugCounterTriggerSourceFlush3 : 1;
            uint16_t rsvd : 12;
        }DebugSource;
    };
    uint8_t DebugLogStampUnits : 1;
    uint8_t rsvd : 7;
    uint8_t reserved4[29];
    uint16_t LogPageVersion;
    uint64_t LogPageGUID[2];
}tOPCLatencyMonFlush_LOG;
COMPILE_ASSERT(sizeof(tOPCLatencyMonFlush_LOG) == 512, " OPC Latency Monitoring (FLUSH) size shall be 512");

typedef struct
{
    U8  DSTResult:4;     ///< Self-test Result
    U8  DSTCode:4;       ///< Self-test Code

    U8  Segment;         ///< Segment Number (bytes[1])

    U8  Valid;           ///< Valid Diagnostic Information (bytes[2])

    U8  reserved3;       ///< Reserved  (bytes[3])
    U32 POH[2];          ///< Power On Hours  (bytes[11:4])
    U32 NSID;            ///< Namespace Identifier  (bytes[15:12])
    U32 FLBA[2];         ///< Failing LBA (bytes[23:16])
    U8  CodeType:3;      ///< Status Code Type (bytes[24] bits[2:0])
    U8  reserved24:5;    ///< reserved         (bytes[24] bits[7:3])

    U8  StatusCode;      ///< Status Code (bytes[25])
    U8  reserved26[2];   ///< Vendor Specific (bytes[27:26])

} tDST_LOG_ENTRY;
COMPILE_ASSERT(sizeof(tDST_LOG_ENTRY) == 28, " DST Log Entry size shall be 28");

typedef struct {
    U32             Tag;
    U32             TotalDSTCnt;
    tDST_LOG_ENTRY  DSTLogEntry[20];
    tDST_LOG_ENTRY  DSTResult;
    U8              DSTErr;
    U8              reserved1[11];
} tDST_LOG;
COMPILE_ASSERT(sizeof(tDST_LOG) == ((28 * 21) + 20), "tDST_LOG size ERROR");

typedef struct {
    U16             Identifier;
    U8              Persistence;
    U8              DataSize;
}tData_Entry_header;

//Telemetry Timestamp Debug Event
#pragma pack(1)
typedef struct {
    U8             TimestampClass;
    U8             TimestampEvent;
    U64            Timestamp;
    U8             Reserved10[6];
}tTimestamp_Debug_Entry;
#pragma pack()
COMPILE_ASSERT(sizeof(tTimestamp_Debug_Entry) == (16), "Timestamp Debug Event Class Format size ERROR");


typedef struct {
    U8             PCIeClass;
    U8             PCIeEvent;
    struct{
        U8         StateChanged;
        U8         LinkSpeed;
        U8         LinkWidth;
        U8         Reserved[11];
    }PCIeEventData;
}tPCIe_Debug_Entry;
COMPILE_ASSERT(sizeof(tPCIe_Debug_Entry) == (16), "PCIe Debug Event Class Format size ERROR");

#pragma pack(1)
typedef struct {
    U8            NVMeClass;
    U8            NVMeEvent;
    struct{
        U8       Opcode;
        U16      Status;
        U8       Reserved[11];
    }NVMeEventData;
}tNVMe_Debug_Entry;
#pragma pack()
COMPILE_ASSERT(sizeof(tNVMe_Debug_Entry) == (16), "NVMe Debug Event Class Format size ERROR");



typedef struct {
    U8           ResetClass;
    U8           ResetEvent;
    U8           Reserved[14];
}tReset_Debug_Entry;
COMPILE_ASSERT(sizeof(tReset_Debug_Entry) == (16), "Reset Debug Event Class Format size ERROR");


typedef struct {
    U8           BootClass;
    U8           BootEvent;
    U8           Reserved[14];
}tBoot_Debug_Entry;
COMPILE_ASSERT(sizeof(tBoot_Debug_Entry) == (16), "Boot Debug Event Class Format size ERROR");


typedef struct {
    U8           FirmwareClass;
    U8           FirmwareEvent;
    U8           FirmwareData[14];
}tFirmware_Debug_Entry;
COMPILE_ASSERT(sizeof(tFirmware_Debug_Entry) == (16), "Firmware Debug Event Class Format size ERROR");


typedef struct {
    U8           TemperatureClass;
    U8           TemperatureEvent;
    U8           Reserved[14];
}tTemperature_Debug_Entry;
COMPILE_ASSERT(sizeof(tTemperature_Debug_Entry) == (16), "Temperature Debug Event Class Format size ERROR");


typedef struct {
    U8           MediaClass;
    U8           MediaEvent;
    U8           Reserved[14];
}tMedia_Debug_Entry;
COMPILE_ASSERT(sizeof(tMedia_Debug_Entry) == (16), "Media Debug Event Class Format size ERROR");

#pragma pack(1)
typedef struct {
    U8           MediaClass;
    U8           MediaEvent;
    struct{
        U32     HostWritten;                //Host Terabytes Written
        U32     MediaWritten;               //Media Terabytes Written.
        U32     MediaErased;                //Media Terabytes Erased.
    }CurrentWear;
    U8           Reserved[2];
}tWear_Debug_Entry;
#pragma pack()
COMPILE_ASSERT(sizeof(tWear_Debug_Entry) == (16), "Wear Debug Event Class Format size ERROR");

typedef struct {
    tTimestamp_Debug_Entry     Timestamp_Debug_Entry;
    tPCIe_Debug_Entry          PCIe_Debug_Entry;
    tNVMe_Debug_Entry          NVMe_Debug_Entry;
    tReset_Debug_Entry         Reset_Debug_Entry;
    tBoot_Debug_Entry          Boot_Debug_Entry;
    tFirmware_Debug_Entry      Firmware_Debug_Entry;
    tTemperature_Debug_Entry   Temperature_Debug_Entry;
    tMedia_Debug_Entry         Media_Debug_Entry;
    tWear_Debug_Entry          Wear_Debug_Entry;
}tDebug_Entry;
COMPILE_ASSERT(sizeof(tDebug_Entry) == (144), " Debug Event Class Entry  size ERROR");

#pragma pack(1)
typedef struct {
    U32             Tag;
    U32             dataAvailable;
    U32             dataGenerationNumber;
/*
    U32             reserved8;
    U32             dataBlockSize[3];
    U8              reserved[8];
*/
    tDebug_Entry     Debug_Entry[15];
} tTEL_LOG;
COMPILE_ASSERT(sizeof(tTEL_LOG) == (2172), "tTEL_LOG size ERROR");
#pragma pack()
//COMPILE_ASSERT(sizeof(tTEL_LOG) == (2160), "tTEL_LOG size ERROR");

#pragma pack(1)
typedef struct
{
    U16             FwActivateCount;        // 2B
    NvmeTimeStamp_t timeStamp;              // 8B
    U8              reserved_10_17[8];      // 8B
    U64             powerCycCnt;            // 8B
    U8              preFw[8];               // 8B
    U8              curFw[8];               // 8B
    U8              slotNumber;             // 1B
    U8              commitActType;          // 1B
    U16             result;                 // 2B
    U8              reserved_46_63[18];      // 18B
}tFAH_LOG_ENTRY;
#pragma pack()
COMPILE_ASSERT(sizeof(tFAH_LOG_ENTRY) == (64), "tFAH_LOG_ENTRY size ERROR");

typedef struct ATTR_PACKED tFAH_LOG{
    U16             vaildEntryCount;        // 2B
    NvmeTimeStamp_t timeStamp;              // 8B
    U32             recordFlag;             // 4B
    U32             timeTick;               // 4B
    U32             currHead;               // 4B
    U16             reserved;
    tFAH_LOG_ENTRY  Fah_Entry[20];
}tFAH_LOG;
COMPILE_ASSERT(sizeof(tFAH_LOG) == (1304), "tFAH_LOG size ERROR");

// Persistent Event Log - Event Header
#pragma pack(1)
typedef struct
{
    U8   eventType;
    U8   eventTypeRev;
    U8   eventHeaderLen;
    U8   EHAI_PortIdType:2;
    U8   EHAI_rsvd      :6;
    U16  controllerId;
    U64  eventTimeStamp;
    U16  portId;
    U8   reserved_16_19[4];
    U16  vendorSpecificInfoLen;
    U16  eventLength;
}PersEventHeader_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersEventHeader_t) == 24, " Persistent Log - Event Header");

// Persistent Event Log - SMART / Health Log SnapShot Event Data Format 01h
#pragma pack(1)
typedef struct
{
    PersEventHeader_t header;     // Bytes[23:0]
    U64  vendorInfo;

    U8   smartSnapshot[512];
}PersSmartEvent_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersSmartEvent_t) == 544, " Persistent_SMART_Event_t size shall be 544");

// Persistent Event Log - Firmware Commit Event 02h
#pragma pack(1)
typedef struct
{
    PersEventHeader_t header;     // Bytes[23:0]
    U64  vendorInfo;

    U8   oldFirmwareRev[8];
    U8   newFirmwareRev[8];
    U8   commitAction;
    U8   firmwareSlot;
    U8   statusCodeType;
    U8   statusReturned;
    U16  vendorResultCode;
}PersFirmwareEvent_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersFirmwareEvent_t) == 54, " PersistentFirmwareEvent_t size shall be 54");

// Persistent Event Log - Timestamp Change Event 03h
#pragma pack(1)
typedef struct
{
    PersEventHeader_t header;     // Bytes[23:0]
    U64  vendorInfo;

    U64  preTimestamp;
    U64  milliSeconds;
}PersTimeStampEvent_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersTimeStampEvent_t) == 48, " PersistentTimeStampEvent_t size shall be 48");

// Persistent Event Log -  Controller Reset Information descriptor
#pragma pack(1)
typedef struct
{
    U16  controllerId;
    U8   firmwareActivation;
    U8   progress;
    U8   reserved_04_15[12];
    U32  powerOnCycle;
    U64  powerOnMillisecond;
    U64  controllerTimestamp;
}RestInfoDesc_t;
#pragma pack()
COMPILE_ASSERT(sizeof(RestInfoDesc_t) == 36, " RestInfoDesc_t size shall be 36");

// Persistent Event Log - Power-on or Reset Event 04h
#pragma pack(1)
typedef struct
{
    PersEventHeader_t header;  // Bytes[23:0]
    U64  vendorInfo;

    U8   firmwareRevision[8];
    RestInfoDesc_t descriptor[1];
}PersResetEvent_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersResetEvent_t) == 76, "PersResetEvent_t size shall be 76");

// Persistent Event Log - NVM Subsystem Hardware Error Event 05h
#pragma pack(1)
typedef struct
{
    PersEventHeader_t header;  // Bytes[23:0]
    union
    {
        U64  vendorInfo;
        struct
        {
            U8  unsafeFlag          :1;
            U8  spareFlag           :1;
            U8  tempFlag            :1;
            U8  reliabilityFlag     :1;
            U8  mediaFlag           :1;
            U8  volatileBackupFlag  :1;
            U8  criticalFlag        :1;
            U8  reserved_24         :1;
            U8  reserved_27_25[3];
            U32 reserved_31_28;
         } b;
    };
    U16  hardwareErrorEventCode;
    U8   reserved_31_30[2];
    union
    {
        U8   hardwareErrorInfo[80];
        struct
        {
            U16 linkStat;
        } link;
        struct
        {
            U16 deviceStat;
            U8  aerSupported:1;
            U8  reserved_34:7;
            U8  Reserved_47_35[13];
            U32 aerStat[4];
            U32 aerMask[4];
            U8  aerHeader[16];
            U8  aerTLP[16];
        } pcie;
    };
}PersHardwareEvent_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersHardwareEvent_t) == 116, "PersistentHardwareErrorEvent_t size shall be 116");

// Persistent Event Log - Change Namespace Event 06h
#pragma pack(1)
typedef struct
{
    PersEventHeader_t header;     // Bytes[23:0]
    U64               vendorInfo;

    U32               namespaceManagement;
    U32               reserved_04_07;
    U64               namespaceSize;
    U64               reserved_16_23;
    U64               namespaceCapacity;
    U8                formatLbaSize;
    U8                dataProtectionType;
    U8                nmic;
    U8                reserved_35;
    U32               anaGroupId;
    U16               nvmSetId;
    U16               reserved_42_43;
    U32               namespaceId;
}PersNamespaceEvent_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersNamespaceEvent_t) == 80, "PersistentChangeNamespaceEvent_t size shall be 80");

// Persistent Event Log - Format NVM Start Event 07h
#pragma pack(1)
typedef struct
{
    PersEventHeader_t Header;     // Bytes[23:0]
    U64               vendorInfo;

    U32               namespaceIdentifier;
    U8                formatNvmAttriutes;
    U8                reserved_05_07[3];
    U32               formatNvmCdw10;
}PersFormatStrEvent_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersFormatStrEvent_t) == 44, "PersistentFormatStartEvent_t size shall be 44");

// Persistent Event Log - Format NVM Completion Event 08h
#pragma pack(1)
typedef struct
{
    PersEventHeader_t header;  // Bytes[23:0]
    U64  vendorInfo;

    U32  namespaceIdentifier;
    U8   smallestFormatProgress;
    U8   formatNvmError:1;
    U8   incompleteFormat:1;
    U8   reserved_05_b2_b7:6;
    U16  completionInfo;
    U32  statusField;
}PersFormatCplEvent_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersFormatCplEvent_t) == 44, "PersistentFormatCompletionEvent_t size shall be 44");

// Persistent Event Log - Sanitize Start Event 09h
#pragma pack(1)
typedef struct
{
    PersEventHeader_t header;  // Bytes[23:0]
    U64  vendorInfo;

    U32  saniCAP;
    U32  sanitizeCdw10;
    U32  sanitizeCdw11;
}PersSanitizeStrEvent_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersSanitizeStrEvent_t) == 44, "PersSanitizeStrEvent_t size shall be 44");

// Persistent Event Log - Sanitize Completion Event 0Ah
#pragma pack(1)
typedef struct
{
    PersEventHeader_t header;  // Bytes[23:0]
    U64  vendorInfo;

    U16  sanitizeProgress;
    U16  sanitizeStatus;
    U16  completionInfo;
    U16  reserved_06_07;
}PersSanitizeCplEvent_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersSanitizeCplEvent_t) == 40, "PersSanitizeCplEvent_t size shall be 40");

// Persistent Event Log - Telemetry Log Created Event 0Ch
#pragma pack(1)
typedef struct
{
    PersEventHeader_t header;  // Bytes[23:0]
    U64  vendorInfo;

    U8   telemetryInitLog[512];
}PersTelemetryEvent_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersTelemetryEvent_t) == 544, "PersistentTelemetryLogEvent_t size shall be 544");

// Persistent Event Log - Thermal Excursion 0Dh
#pragma pack(1)
typedef struct
{
    PersEventHeader_t header;  // Bytes[23:0]
    U64  vendorInfo;

    U8   overTemperature;
    U8   threshold;
}PersThermalEvent_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersThermalEvent_t) == 34, "PersistentThermalEvent_t size shall be 34");

// Persistent Event Log - default
#pragma pack(1)
typedef struct
{
    PersEventHeader_t header;  // Bytes[23:0]
    U64  vendorInfo;

    U8   defaultLog[512];
}PersDefaultEvent_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersDefaultEvent_t) == 544, "PersDefaultEvent_t size shall be 544");

#pragma pack(1)
typedef struct
{
    DlinkEntry_t    dlink;
    U8*             pEntryData;
    U32             entrySize;
}PelEntry_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PelEntry_t) == 16, " PelEntry_t size shall be 16");

#pragma pack(1)
typedef struct
{
    U32               PelEntryCount;                                                      //  4B *  1                          =     4B
    U32               LastPelEntryIndex;                                                  //  4B *  1                          =     4B
    LinkHeadTail_t    PelEntryList;                                                       //  8B *  1                          =     8B
    PelEntry_t        PelEntries[SI_PAYLOAD_SIZE_PELS/sizeof(PersDefaultEvent_t)];  // 16B * (0x180000/544) = 16B * 2891 = 46256B
} tPEL_LOG;
#pragma pack()
COMPILE_ASSERT(sizeof(tPEL_LOG) == 46272, "tPEL_LOG size ERROR");

#pragma pack(1)
typedef struct
{
    uint16_t    sanitizeProg;            // Byte 1:0
    union
    {
        uint16_t sanitizeStatus;
        struct
        {
            uint16_t sstatus      :3;    // Byte 3:2
            uint16_t number       :5;
            uint16_t gDataErase   :1;
            uint16_t rsvd         :7;
        };
    };

    uint32_t    sanitizeDW10;            // Byte 7:4
    uint32_t    EstiTimeOverWrite;       // Byte 11:8
    uint32_t    EstiTimeBlockErase;      // Byte 15:12
    uint32_t    EstiTimeCryptoErase;     // Byte 19:16

    uint8_t     reserved_511_20[512-20]; // Byte 511:20
}tSAN_LOG;
#pragma pack()
COMPILE_ASSERT(sizeof(tSAN_LOG) == 512, "tSAN_LOG size ERROR");



#pragma pack(1)
typedef union {
    U8  all[SI_PAYLOAD_SIZE_LOGINFO];
    struct {
        U32             TagError;                           //  4B *  1             =    4B
        U32             TagSmart;                           //  4B *  1             =    4B
        U32             TagSyncCore;                        //  4B *  1             =    4B
        tEOM_LOG        EOM_LOG;                            //  4B *  1             =    4B
        U32             ReservedTag;                        //  4B *  1             =    4B
        tLOG_FLAG       LogFlags;                           //  4B *  1             =    4B
        U32             ReservedFlag[3];                    //  4B *  3             =   12B
        tERR_LOG        LogError;                           // 72B * 129Entry + 20  = 9308B
        tSMR_LOG        LogSmart;                           //  8B * 42             =  336B
        tDST_LOG        LogDST;                             // 608 *  1             =  608B
        tTEL_LOG        LogTEL;                             //144B * 15 + 12        = 2172B
        tFAH_LOG        LogFAH;                             // 64B * 20 + 24        = 1304B
        tPEL_LOG        LogPersistent;                      //                      =46272B
        tSAN_LOG        LogSanitize;                        // 512B
        U32             LogPcieErr[32];                     //  4B *32              =   128B
        tOPCLatencyMon_LOG LogOPCLatencyMonitor;            //512B
        tOPCLatencyMonFlush_LOG LogOPCLatencyMonitorFlush;
        DataOPCLatencyMon_LOG Data0OPCLatencyMonitor;       //71B
        DataOPCLatencyMon_LOG Data1OPCLatencyMonitor;       //71B
        HostOPCLatencyMon_LOG HostOPCLatencyMonitor;        //127B
        HostOPCLatencyMonFlush_LOG HostOPCLatencyMonitorFlush;        //71B
        U32             AfterFirtBoot;                      //4B
        U32             PEL_format_start;
        tSMRADD_LOG     LogSmartAdd;                        //  4B * 24     = 96B

        U32             PEL_LastPelEntryIndex;
        U32             PEL_Generation_Num:16;
        U32             PEL_rsvd          :16;
        U32             ReserveData[792];                   //  4B * 847    = 3388B
    } d;
} tSI_PAYLOAD_LOGINFO;
#pragma pack()
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_LOGINFO) == SI_PAYLOAD_SIZE_LOGINFO, "tSI_PAYLOAD_LOGINFO size ERROR");

///--- Log Section End!! ---///
///-------------------------///

///------------------------------///
///--- ECCTable Section Start ---///
// typedef union _tSI_PAYLOAD_UNCT
// {
//     U8  all[SI_PAYLOAD_SIZE_UNCT];
//     struct
//     {
//         U8  all[SI_PAYLOAD_SIZE_UNCT];
//     } d;
// } tSI_PAYLOAD_UNCT;
// COMPILE_ASSERT(sizeof(tSI_PAYLOAD_UNCT) == SI_PAYLOAD_SIZE_UNCT, "tSI_PAYLOAD_UNCT size ERROR");
///--- ECCTable Section End!! ---///
///------------------------------///

///--------------------------///
///--- NVEC Section Start ---///
typedef union {
    U32 all[8];
    struct{
        U32 EraseTag;
        U32 TempAverEcCnt;
        U32 TempMaxEcCnt;
        U32 TempTotalEcCnt;
        U32 AverEcCnt;
        U32 MaxEcCnt;
        U32 TotalEcCnt;
        U32 AgingEraseCnt;
    }d;
} tERASECNT;

typedef union {
    U8  all[SI_PAYLOAD_SIZE_NVEC];
    struct {
      tERASECNT EraseCnt; // 32Bytes
    } d;
} tSI_PAYLOAD_NVEC;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_NVEC) == SI_PAYLOAD_SIZE_NVEC, "tSI_PAYLOAD_NVEC size ERROR");
///--------------------------///
///--- NVEC Section Start ---///

///----------------------------///
///--- MPInfo Section Start ---///
typedef struct {
    U32     StationSignature;
    U8      FunctionBoard;
    U8      FunctionAging;
    U16     FunctionFinal;
    U16     FunctionFC;
    U16     FunctionOQA;
    U16     FunctionRE;
    U16     FunctionTCG;
} tMP_STATION_CODE;

typedef struct {
    U32     ValidTag;
    U16     TpAvg;                  // 2B
    U16     TrAvg;                  // 2B
    U16     TeAvg;                  // 2B
    U16     TpMax;                  // 2B
    U16     TrMax;                  // 2B
    U16     TeMax;                  // 2B
} tMP_PDINFO_BTM;

typedef struct {
    U32            Tag;                    // 4B// PDIN
    U32            ValidTag;               // 4B
    U32            SOC_Temp;               // 4B//
    U16            Avg_PreliminaryDefect;  // 2B//
    U16            Avg_TotalDefect;        // 2B//
    U16            Avg_GrownDefect;        // 2B//
    U16            Max_Defect;             // 2B// 16B
    tMP_PDINFO_BTM BusyTime;               //16B// 32B
    U16            LastFail_Overall;       // 2B//
    U16            LastFail_Erase;         // 2B//
    U16            LastFail_Prog;          // 2B//
    U16            LastFail_WL;            // 2B//
    U16            LastFail_UNC;           // 2B//
    U16            LastFail_ECC;           // 2B//
    U16            LastFail_Blank;         // 2B//
    U16            LastFail_DataLost;      // 2B// Total 48B
} tMP_STATION_PDINFO;
COMPILE_ASSERT((sizeof(tMP_STATION_PDINFO) & 0x3) == 0, "please align to 4 bytes!");

typedef union {
    U8                      all[SI_PAYLOAD_SIZE_MPINFO];
    struct{
        U32                 AgingSignature;     // start at 0x0
        U8                  AgingMode;
        U8                  P11Msg;
        U16                 AdditionalLength;
        U32                 LoopCurrent;
        U32                 LoopTarget;
        U32                 MaxRetry;
        U32                 PowerCycle;
        U32                 PowerCycleSpec;
        U8                  ThermistorCheck;
        U8                  Reserved1;
        U8                  EccEnabled;
        U8                  EccThreshold;
        U16                 ErrorCode;
        U16                 CurrentCommand;
        U32                 ElapsedTime;
        U8                  NumberOfChannel;
        U8                  NumberOfDevice;
        U16                 NumberOfBlock;
        U16                 NumberOfPage;
        U16                 EccCount;
        U32                 TotalErrorWrite;
        U32                 TotalErrorRead;
        U32                 TotalErrorErase;
        U32                 TotalErrorCompare;
        U32                 TotalLoopWrite;
        U32                 TotalLoopRead;
        U32                 TotalLoopErase;
        U32                 TotalLoopCompare;
        U32                 DefectCountPreliminary;
        U32                 DefectCountTotal;
        U32                 DefectCountGrown;
        U32                 PhysicalTrackNo;
        U32                 GListTimeFirst;
        U32                 GListTimeLast;
        U32                 TimeWholeTest;
        U32                 TimeEnterFinalStage;
        U8                  Reserved2[17];
        U8                  AgingLED;
        U8                  ReAgingCount;
        U8                  HWShortCH;
        U8                  Reserved3[28];
        U8                  SampleTest;
        U8                  FWFeature;
        U8                  Reserved4[14];
        U64                 ReworkVersion;
        U8                  EUI64[8];               // 0xB8
        U8                  SerialNumberDrive[32];  // 0xC0
        U8                  SerialNumberPCBA[32];   // 0xE0
        tMP_STATION_CODE    StationCode[2];
        U32                 StationSignature;
        U16                 Reserved5;
        U16                 LastBlockDefectIndex;
        U32                 VersionNo;
        U16                 AgingCollectDataTemp;
        U8                  Aging1CHEnable;
        U8                  Aging1CHSelect;         // 0x12F
        U32                 TagPSID;    //cPin_Tag
        U8                  PSID[64];   //cPin_val + cPin_salt
        U8                  VUCDisable;
        U8                  Reserved6[119];
        tMP_STATION_PDINFO  Pdinfo;
        U8                  PPID[512];
    } d;
} tSI_PAYLOAD_MPINFO;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_MPINFO) == SI_PAYLOAD_SIZE_MPINFO, "tSI_PAYLOAD_MPINFO size ERROR");
///--- MPInfo Section End!! ---///
///----------------------------///

///--------------------------///
///--- FTL0 Section Start ---///
/// @brief structure: SysInfo FTL0
typedef struct
{
    U32 updateIdx;
    U32 lastDie;
    struct
    {
        U32 flushCnt    : 8;
        U32 totalCnt    :24;
    };
} P2lSysInfo_t; // 2 * 4 = 8 Bytes
COMPILE_ASSERT(sizeof(P2lSysInfo_t) == 12, "16B only for P2L Shutdown Info");

#if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
typedef struct
{
    U32 blk         :10; // 915
    U32 page        :12; // 2430
    U32 die         : 8; // 64
    U32 plane       : 2; // 4
} P2lPbaInfo_t; // 1 * 4 = 4 Bytes
COMPILE_ASSERT(sizeof(P2lPbaInfo_t) == 4, "4B only for SSLog Current Header");
#elif ((_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G) && (_NAND_TYPE_ == NAND_3DTLC_4PL))
typedef struct
{
    U32 blk         :10; // 831
    U32 page        :11; // 1344
    U32 die         : 9; // 256
    U32 plane       : 2; // 4
} P2lPbaInfo_t; // 1 * 4 = 4 Bytes
COMPILE_ASSERT(sizeof(P2lPbaInfo_t) == 4, "4B only for SSLog Current Header");
#else
typedef struct
{
    U32 blk         :11; // 1662
    U32 page        :11; // 1344
    U32 die         : 9; // 256
    U32 plane       : 1; // 2
} P2lPbaInfo_t; // 1 * 4 = 4 Bytes
COMPILE_ASSERT(sizeof(P2lPbaInfo_t) == 4, "4B only for SSLog Current Header");
#endif

typedef struct
{
    U32 blk         : 11;
    U32 page        : 10;
    U32 die         :  9;
    U32 plane       :  2;
} HeaderInfo_t; // 1 * 4 = 8 Bytes
COMPILE_ASSERT(sizeof(HeaderInfo_t) == 4, "4B only for SSLog Current Header");

///--- GC Section Start ---///
/// @brief structure: SysInfo FTL0
typedef struct
{
    // U32 destRuWCnt  : 24;
    U32 stream;
} GcInfo_t;
COMPILE_ASSERT(sizeof(GcInfo_t) == 4, "4B only for GC ShutDown Info");

typedef struct
{
    uint32_t           wlIdx      : 10; // 810 WL
    uint32_t           sRuIdx     : 10; // 915 Blk
    uint32_t           raidGroup  :  6; // 42 RaidGroup
    uint32_t           nextIdx    :  6;

    uint32_t           reqDoneCnt :  7; // 64 Die, not sure furture project would be 128 Die or not.
    uint32_t           pool       :  5;
    uint32_t           poolIdx    : 20;
} Raidbuf_t;
COMPILE_ASSERT(sizeof(Raidbuf_t) == 8, "8B only for Raidbuf");

typedef struct
{
    U16 groupIdx;
    U16 ssIdx;
    U16 l2pIdx;
    U16 totalSsLogFlushCnt;
}LastSsLogInfo_t; // 2 * 4 = 8 Bytes
COMPILE_ASSERT(sizeof(LastSsLogInfo_t) == 8, "8B only for SSLog List Info Header");

typedef struct
{
    Paa_t    startPaa;
    uint32_t auCnt;   // Number of au in plp block
    uint32_t tag;
} FtlRaidAreaInfo_t;
COMPILE_ASSERT(sizeof(FtlRaidAreaInfo_t) == 12, "sizeof(FtlRaidAreaInfo_t) shall be 12 bytes!");
typedef struct SysFtlQueueInfo
{
    uint32_t head;
    uint32_t tail;
    uint32_t cnt;
} SysFtlQueueInfo;
typedef struct SysFtlLogErrorTable
{
    SysFtlQueueInfo queueInfo;
    uint32_t ssLogKey[64];
    Paa_t    ssLogRemapPaa[64];
    Paa_t    ssLogErrorPaa[64];
}SysFtlLogErrorTable_t;
COMPILE_ASSERT(sizeof(SysFtlLogErrorTable_t) == 780, "sizeof(SysFtlLogErrorTable_t) shall be 396 bytes!");
typedef struct
{
    uint32_t            miniSru;
    FtlRaidAreaInfo_t   areaFTLP[6];  // (MINIRU_STATE_POR    ~ MINIRU_STATE_LAST_LOG)  53 - 58
} FtlPorRaid_t;
COMPILE_ASSERT(sizeof(FtlPorRaid_t) == 76, "sizeof(FtlPorRaid_t) shall be 76 bytes!");

typedef struct
{
    uint32_t            miniSru;
    FtlRaidAreaInfo_t   areaFTLP;  // (MINIRU_STATE_POR    ~ MINIRU_STATE_LAST_LOG)  53 - 58
} FtlLLogRaid_t;
COMPILE_ASSERT(sizeof(FtlLLogRaid_t) == 16, "sizeof(FtlLLogRaid_t) shall be 16 bytes!");

typedef union {
    U8          all[SI_PAYLOAD_SIZE_FTL];
    struct
    {
        U32            PorQbtTag;                           //  4B            / 4B =   1
        U32            SporPbtTag;                          //  4B            / 4B =   1
        U32            FtlTableAddr;                        //  4B * 1        / 4B =   1
        U32            LastLogAddr;                         //  4B * 1        / 4B =   1 (4)

        HeaderInfo_t   Info[SI_FTL_CURRENT_HEADER_CNT];     //  4B * 16       / 4B =  16
        U16            Linfo[30];                           //  2B * 30       / 4B =  15
        U32            MiniNode[SI_MINI_TOTAL_CNT];         //  4B * 22 * 8   / 4B = 176
        U32            MiniEraseInfo;                       //  4B * 1        / 4B =   1 (208)

        // U64            hostCnt;                             //  8B * 1        / 4B =   2
        // U64            gcCnt;                               //  8B * 1        / 4B =   2
        // U64            dummyCnt;                            //  8B * 1        / 4B =   2 (0)

        U32             SporTag;                                           //  4B           / 4B =   1
        LastSsLogInfo_t lastSsLogHeader[SI_SSLOG_GROUP_CNT];               //  8B * 4       / 4B =   8
        HeaderInfo_t    SporPaa[SI_SSLOG_GROUP_CNT * SI_SSLOG_TYPE_CNT];   //  4B * 8       / 4B =   8
        HeaderInfo_t    lastLogPaa[SI_SSLOG_GROUP_CNT];                    //  4B * 4       / 4B =   4
        U32             lastLogCnt[SI_SSLOG_GROUP_CNT];                    //  4B * 4       / 4B =   4 (25)

        U32            FtlQueueInfo[6];                     //  4B * 6        / 4B =   6
        U32            SmMaxEsn;                            //  4B * 1        / 4B =   1
        U32            Nuse[32];                            //  4B *32        / 4B =  32 (39)

        P2lPbaInfo_t   P2LInfoPba[4];                       //  4B * 4        / 4B =   4
        P2lSysInfo_t   P2LInfo[4];                          // 12B * 4        / 4B =  12
        GcInfo_t       gcInfo;                              //  4B * 1        / 4B =   1
        U32            gcInitTag;                           //  4B * 1        / 4B =   1 (18)

        U32            SlcBadBlk[272];                      //  8B * 17 * 8   / 4B = 272
        U32            gBadBlockCnt;                        //  4B * 1        / 4B =   1
        U32            porCnt;                              //  4B * 1        / 4B =   1
        U32            sporCnt;                             //  4B * 1        / 4B =   1
        U32            l2pAllocCnt;                         //  4B * 1        / 4B =   1
        U32            plpAllocCnt;                         //  4B * 1        / 4B =   1 (277)

        U64            uncWriteCnt;                         //  8B * 1        / 4B =   2
        U64            uncReadCnt;                          //  8B * 1        / 4B =   2
        U64            uncPlpCnt;                           //  8B * 1        / 4B =   2
        U32            nmEraseMgr[19];                      //  4B * 19       / 4B =  19
        U64            nandCapSize;                         //  8B * 1        / 4B =   2
        U32            errorSruThres;                       //  4B * 1        / 4B =   1
        U32            currHeaderBmp[32];                   //  4B * 8 * 4    / 4B =  32
        U32            currEraseBmp[32];                    //  4B * 32       / 4B =  32
        U32            badDieInfo[12];                      //  4B * 12       / 4B =   8
        U32            readOnlyMode;                        //  4B * 1        / 4B =   1
        U32            initGoodRuCnt;                       //  4B * 1        / 4B =   1
        U32            currOpGoodRuCnt;                     //  4B * 1        / 4B =   1
        U32            ruFOB;                               //  4B * 1        / 4B =   1
        U64            ftlWritePageCnt;                     //  8B *  1       / 4B =   2 (116)
        FtlPorRaid_t   porRaidInfo;
        FtlLLogRaid_t  lLogRaidInfo;
        U32            ftlRootStartIdx[16];
        U32            ftlNsidInfo[3];
        U32            ftlNsidNode[32];
        U32            curMaxEc;
        SysFtlLogErrorTable_t sysFtlLogErrorTable;
        U32            formatCnt;
        U32            formatClearAllCnt;
        U32            nvmeCreateCnt;
        U32            nvmeDeleteCnt;
        U32            backgroudnTrimFragmentCnt;
        U32            sslogPeriodTimes;
        #if (VPINFO_ENABLE == TRUE)
        U32            vpInfo[415];
        U32            eraseVpI[128];
        U32            nvmeNsidCreate[32];
        U32            Reserved[6657]; // 8192-(3+224+37+39+12+277+116) = 7484;
        #else
        U32            nvmeNsidCreate[32];
        U32            Reserved[7200]; // 8192-(3+224+37+39+12+277+116) = 7484;
        #endif
    } d;
} tSI_PAYLOAD_FTL;  //Total = 4B * 8192
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_FTL) == SI_PAYLOAD_SIZE_FTL, "tSI_PAYLOAD_FTL size ERROR");

typedef union {
    U8  all[SI_PAYLOAD_SIZE_PELS];                                    //1536kB
} tSI_PAYLOAD_PELS;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_PELS) == SI_PAYLOAD_SIZE_PELS, "tSI_PAYLOAD_PELS size ERROR");

///--- FTL Section End!! ---///
///--------------------------///

///----------------------///
///--- EraseCnt Start ---///
/// @brief structure: SysInfo EC Cnt
typedef struct tSI_ECNT_BRIEF
{
    U16 BlkCnt;
    U16 AvgEc;
    U16 StartLogBlk;
    U16 EndLogBlk;
    U16 Reserved[4];
} tSI_ECNT_BRIEF;

// typedef union _tSI_PAYLOAD_ECNT
// {
//     U8  all[SI_PAYLOAD_SIZE_ECNT];
//     struct
//     {
//         tSI_ECNT_BRIEF  Brief;
//         U16             EraseCount[(SI_PAYLOAD_SIZE_ECNT - sizeof(tSI_ECNT_BRIEF)) / sizeof(U16)];
//     } d;
// } tSI_PAYLOAD_ECNT;
// COMPILE_ASSERT(sizeof(tSI_PAYLOAD_ECNT) == SI_PAYLOAD_SIZE_ECNT, "tSI_PAYLOAD_ECNT size ERROR");
///--- EraseCnt End!! ---///
///----------------------///

///-----------------------///
///------ FDE Start ------///
typedef struct
{
    U8  all[SI_PAYLOAD_SIZE_FDE];
} tSI_PAYLOAD_FDE;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_FDE) == SI_PAYLOAD_SIZE_FDE, "tSI_PAYLOAD_FDE size ERROR");
///------ FDE End!! ------///
///-----------------------///


///-----------------------///
///------ Aging Start ------///
typedef struct {
    uint32_t Signature;                    // LOOP 0x504F4F4C
    uint32_t Valid;
} AgTag_t;                            // 8B
COMPILE_ASSERT((sizeof(AgTag_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    AgTag_t  Tag;
    uint32_t LoopTime[AGING_MAX_LOOP];
} AgLoopTime_t;                       // 1008B
COMPILE_ASSERT((sizeof(AgLoopTime_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    uint16_t Max;
    uint16_t Min;
    uint16_t Avg;
    uint16_t Stdev;
} AgBtm_t;                            // 2048B
COMPILE_ASSERT((sizeof(AgTag_t) & 0x3) == 0, "please align to 4 bytes!");
typedef struct {
    uint16_t     SOC;
    uint16_t     I2C;
} AgTempIC_t;
COMPILE_ASSERT((sizeof(AgTempIC_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    uint8_t     Erase;
    uint8_t     Write;
    uint8_t     Read;
} AgTempOp_t;

typedef struct {
    uint8_t      Loop;
    AgTempOp_t   Nand;
    AgTempIC_t   IC;
} AgTemp_t;
COMPILE_ASSERT((sizeof(AgTemp_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    uint8_t    Positive[4];
    uint8_t    Negative[4];
} AgDramDll_t;

typedef struct {
    uint8_t    Agei: 2;
    uint8_t    Plst: 2;
    uint8_t    Rsvd: 4;
} AgGbbStatus_t;

#if AGING_ERDT_EN == ENABLE
typedef struct{
    uint16_t      Type;
    uint16_t      Loop;
    uint16_t      ErrType;
    uint8_t       EccStatus;
    uint8_t       RetryCnt;
    uint8_t       ToggleStatus;
    uint8_t       RaidStatus;
    uint8_t       LastWLStatus;
    uint8_t       RetryWLBitMap;
    uint8_t       SuperKiller;
    uint8_t       Duplicate;
    uint16_t      PageErrCnt;              // 16B
    uint8_t       Ch;
    uint8_t       Ce;
    uint8_t       Lun;
    uint8_t       PlaneCnt;
    uint16_t      Page;
    uint16_t      Block;
    uint16_t      PairBlk[3];
    uint16_t      LogBlock;                // 16B
    AgTemp_t      Temperature;
    uint8_t       RepeatedDie;
    uint8_t       Reserved2[6];
    AgGbbStatus_t DbgStatus;               // 16B
    uint8_t       RelsStatus[32];          // loop 0~250 / 8 bit = 0~31
    uint8_t       EccCw[8];
    uint8_t       ToggleCw[8];             // 16B
    uint8_t       ErrLayerMap[12];         // 12B
    uint8_t       Reserved3[4];
} AgErrData_t;                             // 112B
COMPILE_ASSERT(sizeof(AgErrData_t) == 112, "please align to 4 bytes!");
#else
typedef struct{
    uint16_t      Type;
    uint16_t      Loop;
    uint16_t      ErrType;
    uint8_t       EccStatus;
    uint8_t       RetryCnt;
    uint8_t       ToggleStatus;
    uint8_t       RaidStatus;
    uint8_t       LastWLStatus;
    uint8_t       RetryWLBitMap;
    uint8_t       SuperKiller;
    uint8_t       Duplicate;
    uint16_t      PageErrCnt;              // 16B
    uint8_t       Ch;
    uint8_t       Ce;
    uint8_t       Lun;
    uint8_t       PlaneCnt;
    uint16_t      Page;
    uint16_t      Block;
    uint16_t      PairBlk[3];
    uint16_t      LogBlock;                // 16B
    AgTemp_t      Temperature;
    uint8_t       RepeatedDie;
    uint8_t       Reserved2[6];
    AgGbbStatus_t DbgStatus;               // 16B
    uint8_t       RelsStatus[32];          // loop 0~250 / 8 bit = 0~31
    uint8_t       EccCw[8];
    uint8_t       ToggleCw[8];             // 16B
    uint16_t      Distribution[512];
    uint8_t       ErrLayerMap[12];
    uint8_t       Reserved3[4];
} AgErrData_t;///1104B + 32 = 1136B
COMPILE_ASSERT(sizeof(AgErrData_t) == 1136, "please align to 4 bytes!");
#endif

typedef struct{
    uint16_t      Type;
    uint16_t      Loop;
    uint16_t      ErrType;
    uint8_t       RetryCnt;
    uint8_t       PlaneCnt;
    uint16_t      PairBlk[3];
    uint16_t      LogBlock;                // 16B
    Paa_t         Paa;
    uint16_t      ReadErrCnt;
    uint16_t      Reserved;
    AgTemp_t      Temperature;             // 16B
} AgErrDataRelia_t;                        // 32B
COMPILE_ASSERT(sizeof(AgErrDataRelia_t) == 32, "please align to 4 bytes!");

typedef struct{
    AgTag_t     Tag;                  // DLMP 0x504D4C44
    AgDramDll_t DLLResult;            // 8
    uint16_t    DLLMap[4][64][64];    // 32768
} AgDllBL_t;                          // 32784B
COMPILE_ASSERT(sizeof(AgDllBL_t) == 32784, "please align to 4 bytes!");

typedef struct {
    uint16_t           Max;
    uint16_t           Avg;
} AgBusyTimeInfo_t;                   //4B
COMPILE_ASSERT(sizeof(AgBusyTimeInfo_t) == 4, "please align to 4 bytes!");

typedef struct {
    AgTag_t            Tag;
    AgBusyTimeInfo_t   Erase[AGING_MAX_LOOP];
    AgBusyTimeInfo_t   Program[AGING_MAX_LOOP];
    AgBusyTimeInfo_t   Read[AGING_MAX_LOOP];
} AgNandBusytime_t;
COMPILE_ASSERT(sizeof(AgNandBusytime_t) == 3008, "please align to 4 bytes!");

typedef struct {
    uint8_t      Avg[SI_NAND_MAX_CHANNEL][SI_NAND_MAX_CE][SI_NAND_MAX_LUN][2][AGING_ERDT_MAX_LOGBLK];
    uint8_t      Max[SI_NAND_MAX_CHANNEL][SI_NAND_MAX_CE][SI_NAND_MAX_LUN][2][AGING_ERDT_MAX_LOGBLK];
} AgERDTECC_t;
COMPILE_ASSERT((sizeof(AgERDTECC_t) & 0x3) == 0, "please align to 4 bytes!");


typedef struct {
    AgTag_t            Tag;                                // RNDM 0x4D444E52
    uint16_t           Count;
    uint16_t           Ratio;
    uint32_t           GbbCnt;                             // 16B
    uint16_t           RandomBlk[AGING_ERDT_MAX_LOGBLK];   // 1200B
} AgRandomBlkList_t;                                       // 1216B
COMPILE_ASSERT(sizeof(AgRandomBlkList_t) == 616, "please align to 4 bytes!");

typedef struct{
    AgTag_t     Tag;
    uint16_t    PassCnt;
    uint16_t    Reserved[3];
    uint8_t     UID[SI_NAND_MAX_DIE][16];
} AgNandUniqueID_t;
COMPILE_ASSERT((sizeof(AgNandUniqueID_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct{
    AgTag_t     Tag;
    uint16_t    Reserved[4];
    uint16_t    Cnt[SI_NAND_MAX_DIE][SI_NAND_MAX_PLANE];
    uint16_t    RanRmp[SI_NAND_MAX_DIE][SI_NAND_MAX_PLANE][AGING_ERDT_MAX_LOGBLK];
} AgRandomRmpList_t;
COMPILE_ASSERT((sizeof(AgRandomRmpList_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    uint8_t      DieLastErr;
    uint8_t      EraseCnt;
} AgDieInfo_t;

typedef struct {
    AgTag_t     Tag;                          //   8B
    uint8_t     Reserved[8];                  //   8B
    AgDieInfo_t Die[SI_NAND_MAX_DIE];         // 1024B
} AgEraseCnt_t;                               // 1040B
COMPILE_ASSERT((sizeof(AgEraseCnt_t) & 0x3) == 0, "please align to 4 bytes!");
typedef struct{
    uint16_t     Erase;
    uint16_t     Write;
    uint16_t     Read;
    uint16_t     DataLost;
} AgDfCnt_t;
COMPILE_ASSERT(sizeof(AgDfCnt_t) == 0x08, "please align to 4 bytes!");

typedef struct {
    AgTag_t   Tag;
    uint16_t  Target;
    uint16_t  Current;
    uint16_t  GLevel;
    uint16_t  DataCycle;                       //   16B
    uint16_t  CurrCycle;
    uint8_t   OdtSetting;
    uint8_t   SuspendWlCycle;
    uint8_t   OperType;
    uint8_t   OperStep;
    uint8_t   Reserved[2];
    AgDfCnt_t DefectCnt[AGING_MAX_LOOP + 1];  // 2008B
} AgLoop_t;                                   // 2032B
COMPILE_ASSERT(sizeof(AgLoop_t) == 2032, "please align to 4 bytes!");

typedef struct {
    AgTag_t      Tag;
    uint32_t     PlistCntOrigin;
    uint32_t     PlistCntTotal;                    // 16B
    uint16_t     TotalDie;
    uint8_t      MaxRRCnt;
    uint8_t      LoopDieCheck;
    uint8_t      Reserved[12];                     // 16B
    uint32_t     FailDieMap[SI_NAND_MAX_CHANNEL];
    uint32_t     EraseDieMap[SI_NAND_MAX_CHANNEL];
    uint32_t     ProgDieMap[SI_NAND_MAX_CHANNEL];
    uint32_t     ReadDieMap[SI_NAND_MAX_CHANNEL];
    uint32_t     DataLossMap[SI_NAND_MAX_CHANNEL];
} AgErrInfo_t;                                // 192B
COMPILE_ASSERT((sizeof(AgErrInfo_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    AgTag_t      Tag;                              //  8B
    uint32_t     AVS;                              //  4B
    uint32_t     Reserved;
} AgSocType_t;
COMPILE_ASSERT((sizeof(AgSocType_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    AgTag_t      Tag;
    uint16_t     Count;
    uint16_t     RecordError;
    uint8_t      Reserved1[4];
    uint32_t     Time[AGING_MAX_RERUN_COUNT];
    uint8_t      Reserved2[8];
} AgRerun_t;
COMPILE_ASSERT((sizeof(AgRerun_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    AgTag_t     Tag;
    uint32_t    Addr;
    uint32_t    ValueWrite;
    uint32_t    ValueRead;
    uint32_t    ValueRR;
    uint32_t    ErrCode;
    uint32_t    ErrCnt;
    AgTempIC_t  ErrTemperature;
    uint32_t    DLLTag;
    AgDramDll_t DLLAvg;
    AgDramDll_t DLLMax;
    AgDramDll_t DLLDefalut;
    uint32_t    DLLCheckSum;
    uint16_t    DLLFailCnt;
    uint16_t    OpFrequency;
    uint32_t    DLLThresholdTag;
    uint8_t     DLLShift;
    uint8_t     DLLIntervl;
    uint8_t     Reserved1[2];
    uint32_t    TestSeed;
    uint32_t    CALTag;
    uint8_t     PhyCalLsb;
    uint8_t     PhyCalMsb;
    uint8_t     Reserved2[2];
    uint32_t    CALcheckSum;
} AgDram_t;
COMPILE_ASSERT((sizeof(AgDram_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    uint8_t  Average[4][2][2];             //MaxDramByte:4 EdgeType:2 Boundary:2
    uint8_t  Minimum[4][2][2];
    uint32_t Reserved[4];
} AgBoundary_t;
COMPILE_ASSERT((sizeof(AgBoundary_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    AgTag_t      Tag;
    uint32_t     Reserved[2];
    uint32_t     Bitmap[4][4];
} AgBoundaryScan_t;
COMPILE_ASSERT((sizeof(AgBoundaryScan_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    AgTag_t          Tag;                   //DLLD 0x444C4C44
    uint16_t         FailCount;
    uint16_t         PassCount;
    uint32_t         Step;
    AgDramDll_t      Default;
    uint32_t         Reserved2[2];
    AgDramDll_t      Loop[AGING_MAX_LOOP];
    AgTag_t          BndryTag;              //DLLB 0x424C4C44
    uint32_t         Reserved[2];
    AgBoundary_t     Boundary;
    AgBoundaryScan_t ScanFail;
} AgDllData_t;                              //2176B
COMPILE_ASSERT(sizeof(AgDllData_t) == 2176, "please align to 4 bytes!");

typedef struct {
    AgTag_t  Tag;
    uint16_t OpRatio;
    uint16_t OpBlk;
    uint16_t OpThreshold;
    uint8_t  CalPlstTag;
    uint8_t  ErrorCode;
    uint32_t OriDieMap[SI_NAND_MAX_CHANNEL]; // 32B
    uint32_t DieMap[SI_NAND_MAX_CHANNEL];    // 32B
} AgSbkCnt_t;
COMPILE_ASSERT((sizeof(AgSbkCnt_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    uint16_t SOC;
    uint16_t I2C;
    uint8_t  I2CState;
    uint8_t  I2CFailSensor;
    uint8_t  NandMax;
    uint8_t  NandMin;
} AgTempLoop_t;
COMPILE_ASSERT((sizeof(AgTempLoop_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    uint32_t       Tag;                  //   4B
    AgTempIC_t     Max;                  //   4B
    AgTempIC_t     Min;                  //   4B
    AgTempIC_t     Avg;                  //   4B
    AgTempLoop_t   Data[AGING_MAX_LOOP]; //2000B
} AgTempType_t;
COMPILE_ASSERT((sizeof(AgTempType_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    AgTag_t        Tag;                   //   8B
    uint32_t       IdleHigh;              //   4B
    uint32_t       Reserved1;             //   4B
    uint32_t       IdleTag;               //   4B
    AgTempIC_t     IdleMax;               //   4B
    AgTempIC_t     IdleMin;               //   4B
    AgTempIC_t     IdleAvg;               //   4B
    AgTempIC_t     Idle[10];              //  40B
    uint32_t       Reserved2[2];          //   8B
    AgTempType_t   Erase;                 //2016B
    AgTempType_t   Write;                 //2016B
    AgTempType_t   Read;                  //2016B
} AgTemperature_t;                        //6128B
COMPILE_ASSERT((sizeof(AgTemperature_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    AgTag_t      Tag;                          //PLPT 0x54504C50
    uint32_t     FailThreshold;                //  12B
    uint32_t     FailCnt;                      //  16B
    uint16_t     LoopInfo[AGING_MAX_LOOP];
    uint32_t     Reserved1[3];                 // 528B
    uint16_t     Station[4];                   // 536B
    uint8_t      Reserved2[8];                 // 544B
} AgPLP_t;  // 544B
COMPILE_ASSERT((sizeof(AgPLP_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    AgTag_t     Tag;
    uint32_t    Count;
    uint32_t    Reserved;
    Paa_t       Paa[AGING_AUX_ERRDATA_SIZE];
} AgAUX_t;                                      //208B
COMPILE_ASSERT((sizeof(AgAUX_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    Paa_t     Paa;
    uint16_t  BusyTime;
    uint16_t  FailWlCnt;
} AgRiskPaa_t;                                  //8B

typedef struct {
    AgTag_t     Tag;                            //NRST 0x5453524E
    uint32_t    Count;
    uint32_t    Reserved;
    AgRiskPaa_t List[AGING_RISKDATA_SIZE];
} AgNandRisk_t;                                 //1440B
COMPILE_ASSERT((sizeof(AgNandRisk_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    Paa_t       Paa;
    uint16_t    RetryCnt;
    uint16_t    Status;
    uint32_t    PageBitMap;
    uint32_t    Reserved;                       //16B
} AgRaidList_t;
COMPILE_ASSERT((sizeof(AgRaidList_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    AgTag_t      Tag;                           //RAID 0x44494153
    uint32_t     Count;
    uint32_t     Reserved;                      //16B
    AgRaidList_t List[AGING_RAIDDATA_SIZE];
} AgRaid_t;                                     //672B
COMPILE_ASSERT(sizeof(AgRaid_t) == 672, "please align to 4 bytes!");

typedef struct {
    AgTag_t      Tag;                                     //ZPZN 0x4E5A505A
    uint32_t     Reserved[2];
    uint8_t      ZpZnTbl[2][HW_MAX_SUPPORTED_CHANNELS];   //16B
    uint8_t      DllResult[2][HW_MAX_SUPPORTED_CHANNELS]; //16B
} AgNandParam_t;                                           //48B
COMPILE_ASSERT((sizeof(AgNandParam_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct {
    uint16_t         Soc;
    uint16_t         Loop;
} AgThermalList_t;                                  //4B
COMPILE_ASSERT(sizeof(AgThermalList_t) == 4, "please align to 4 bytes!");

typedef struct {
    AgTag_t            Tag;                             // THER 0x52454854
    uint32_t           Count;
    uint32_t           Reserved1;                       // 16B
    AgThermalList_t    List[AGING_MAX_LOOP];            // 1000B
    uint32_t           Reserved2[2];
    uint16_t           ErrTotalDieCnt[SI_NAND_MAX_DIE]; // 1024B
} AgThermal_t;                                          // 2048B
COMPILE_ASSERT((sizeof(AgThermal_t) & 0x3) == 0, "please align to 4 bytes!");

/// @brief structure: SysInfo aging
// typedef union {
//     uint8_t all[SI_PAYLOAD_SIZE_AGING];
//     struct {
//         uint32_t            AgSignature;                          //     4B
//         uint16_t            AgEnable;                             //     2B
//         uint16_t            AgErrorCode;                          //     2B
//         uint32_t            AgElapsedTime;                        //     4B
//         uint16_t            AgIdentify;                           //     2B
//         uint8_t             Reserved;                             //     1B
//         uint8_t             AgMode;                               //     1B
//         uint8_t             AgFwTag[8];                           //     8B
//         uint8_t             AgFwVerNo[8];                         //     8B
//         uint8_t             AgSN[16];                             //    16B
//         uint32_t            AgStatus;                             //     4B
//         uint32_t            ParaFail;                             //     4B
//         uint8_t             Reserved1[8];                         //     8B  //   64
//         AgSbkCnt_t          SbkInfo;                              //    80B  //  144
//         AgSocType_t         SocType;                              //    16B  //  160
//         AgRerun_t           RerunInfo;                            //    64B  //  224
//         AgLoop_t            LoopInfo;                             //  2032B  // 2256
//         AgDram_t            DramInfo;                             //    96B  // 2352
//         AgDllData_t         DramDLL;                              //  2176B  // 4528
//         AgRaid_t            Raid;                                 //   672B  // 5200
//         AgTemperature_t     Temperature;                          //  6128B  //11328
//         AgAUX_t             AuxErrInfo;                           //   208B  //11536
//         AgNandRisk_t        NandRisk;                             //  1440B  //12976
//         AgPLP_t             PLPInfo;                              //   544B  //13520
//         AgErrInfo_t         ErrInfo;                              //   192B  //13712
//         AgNandParam_t       NandParam;                            //    48B  //13760
//         AgThermal_t         ThermalInfo;                          //  2048B  //15808
//         AgAUX_t             SuspendErr;                           //   208B  //16016  Remain: 368 B
//     } d;
// } tSI_PAYLOAD_AGING;
// COMPILE_ASSERT(sizeof(tSI_PAYLOAD_AGING) == SI_PAYLOAD_SIZE_AGING, "tSI_PAYLOAD_AGING size ERROR");
///------ Aging End!! ------///
///-----------------------///

///-----------------------///
///------ UncTable Start ------///
typedef union
{
    U8  all[SI_PAYLOAD_SIZE_UNCTBL];
    struct
    {
        U32            validTag;
        tUNCTblInfo    uncTbl[SUP_NUM_OF_NAMESPACES]; // 40912
        U8             rsvd[44];
    }d;
} tSI_PAYLOAD_UNCTBL;
COMPILE_ASSERT(sizeof(tSI_PAYLOAD_UNCTBL) == SI_PAYLOAD_SIZE_UNCTBL, "tSI_PAYLOAD_UNCTBL size ERROR");

///------ UncTable End!! ------///
///-----------------------///

/* GenSIMap section start: PayloadStructure */
typedef union {
    uint8_t all[SYSINFO_CACHE_SIZE];
    struct {
        /*============================= MAIN =============================*/
        tSI_PAYLOAD_HEADER          Header;                     //    4k
        tSI_PAYLOAD_MISC            MiscData;                   //    24k
        tSI_PAYLOAD_PLSTCNT         PlistCnt;                   //    4k
        tSI_PAYLOAD_MPINFO          MPInfo;                     //    4k
        tSI_PAYLOAD_NVME            NVMeData;                   //    32k
        tSI_PAYLOAD_LOGINFO         LogInfo;                    //    64k
        tSI_PAYLOAD_NVEC            NVEC;                       //    4k
        tSI_PAYLOAD_FTL             FtlData;                    //    32k
        tSI_PAYLOAD_FDE             FdeData;                    //    4k
        tSI_PAYLOAD_TCG             TcgData;                    //    40k
        tSI_PAYLOAD_PLMTMGR         PlmtMgr;                    //    52k
        tSI_PAYLOAD_VPINFONM        VpInfoNM;                   //    10k
        tSI_PAYLOAD_PARITYPU        ParityPu;                   //    4k
        tSI_PAYLOAD_DIRECTIVE       Directive;                  //    4k
        tSI_PAYLOAD_UNCTBL          UncTable;                   //    20k
        tSI_PAYLOAD_TLCBADBLK       TlcBadBlk;                  //    8k
        uint8_t                     Reserved[SI_FREE_SIZE];     //    202k
        /*============================ PLIST =============================*/
        tSI_PAYLOAD_PLIST           PList1;                     //    256k
        tSI_PAYLOAD_PLIST           PList2;                     //    256k
        /*========================== PURUPLBMP ===========================*/
        tSI_PAYLOAD_PURUPLBMP       PuRuPlBmp;                  //    256k
        /*=========================== PSTELOG ============================*/
        tSI_PAYLOAD_PELS            PersEvtLog;                 //    1536k
        /*=========================== SECURITY ===========================*/
        tSI_PAYLOAD_SECURITY        Security;                   //    128k
        /*=========================== FIRMWARE ===========================*/
        tSI_PAYLOAD_FIRMWARE        Firmware;                   //    8192k
        /*============================ RUNODE ============================*/
        tSI_PAYLOAD_RUNODE          RuNodeList;                 //    8192k
        /*============================ RUVAC =============================*/
        tSI_PAYLOAD_RUMGRVAC        RuMgrVac;                   //    2048k
        /*=========================== TRIMESN ============================*/
        tSI_PAYLOAD_TRIMESN         TrimEsn;                    //    2048k
        /*============================ PUMGR =============================*/
        tSI_PAYLOAD_PUMGR           PuMgr;                      //    128k
        /*=========================== TLELMTY ============================*/
        tSI_PAYLOAD_TELEMETRY       Telemetry;                  //    256k
    } d;
} tSI_PAYLOAD;
/* GenSIMap section end: PayloadStructure */

/* GenSIMap section start: BufferPayload */
typedef union {
    uint8_t all[SYSINFO_CACHE_SIZE_MAIN];
    struct {
        /*============================= MAIN =============================*/
        tSI_PAYLOAD_HEADER          Header;                     //    4k
        tSI_PAYLOAD_MISC            MiscData;                   //    24k
        tSI_PAYLOAD_PLSTCNT         PlistCnt;                   //    4k
        tSI_PAYLOAD_MPINFO          MPInfo;                     //    4k
        tSI_PAYLOAD_NVME            NVMeData;                   //    32k
        tSI_PAYLOAD_LOGINFO         LogInfo;                    //    64k
        tSI_PAYLOAD_NVEC            NVEC;                       //    4k
        tSI_PAYLOAD_FTL             FtlData;                    //    32k
        tSI_PAYLOAD_FDE             FdeData;                    //    4k
        tSI_PAYLOAD_TCG             TcgData;                    //    40k
        tSI_PAYLOAD_PLMTMGR         PlmtMgr;                    //    52k
        tSI_PAYLOAD_VPINFONM        VpInfoNM;                   //    10k
        tSI_PAYLOAD_PARITYPU        ParityPu;                   //    4k
        tSI_PAYLOAD_DIRECTIVE       Directive;                  //    4k
        tSI_PAYLOAD_UNCTBL          UncTable;                   //    20k
        tSI_PAYLOAD_TLCBADBLK       TlcBadBlk;                  //    8k
        uint8_t                     Reserved[SI_FREE_SIZE];     //    202k
    } d;
} tSI_BUFFER_PAYLOAD;
/* GenSIMap section end: BufferPayload */
