/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MiniDump.h"
#include "FullDump.h"
#include "BuildCommon.h"
#include "HalFwQueueMgr.h"
#include "HalDram.h"

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    #include "SysInfo.h"
#else
    #include "SysInfoTypes.h"
#endif

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define ALL_CPU_BOOT_FINISH                 (0x3FF)
#define ALL_CPU_RECORD_FINISH               (0x3FF)
#define SAVE_DEBUG_DUMP                     (0xFFFF)
#define FAIL_DURING_BOOT_TIME               (0x00)
#define DD_WAIT_TIME                        (60000000) // 60s
#define DD_NO_ERROR                         (0xFFFFFFFF)
#define DD_LED_PATTERN_IDX_SHIFT            (0x02)
#define MD_SECTOR_COUNT                     (125)
#define MD_MAX_NUM                          (0x02)
#define FD_PAE_64BIT_MASK                   (0xFFFFFFFFFF000000)
#define FD_PAE_32BIT_MASK                   (0xFF000000)
#define FD_PAE_REMAP_SIZE                   (0x7000000)
#define FW_PAE_BUFSHIFT                     (0x1000000)

#if (_CLUSTER_ != CLUSTER_ID2)
#define MINIDUMP                            (smMiniDumpR8)
#define PLPEXDUMP                           (smPlpExDumpR8)
#else
#define MINIDUMP                            (smMiniDumpM7)
#define PLPEXDUMP                           (smPlpExDumpM7)
#endif
// Plp Ex dump related
#define PLPEXDUMP_SIGNATURE                 (0x504C5045) // "PLPE"
#define PLPEXDUMP_VERSION                   (0x0001)     // version 1
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef enum
{
    DebugNormal,
    DebugPlpEx,
} DebugDumpType_t;

typedef enum{
    PlpExDumpHeader,
    R8CPURegister,
    M7CPURegister,
    PlpExDumpIpcSqMgr,
    PlpExDumpIpcCqMgr,
    HWRegister,
    PlpExDumpStackData,
    PlpExDumpPoolInfo,
    PlpExDumpPlpVariables,
    PlpExDumpGcVariables,
    PlpExDumpTypeCnt,
}PlpexDumpType_t;
//-----------------------------------------------------------------------------
//  ########################### Mini dump format #############################
//-----------------------------------------------------------------------------
#pragma pack(1)
typedef union
{
    uint8_t all[HW_DDR_MINIDUMP_SIZE];
    struct
    {
        // Mini dump header
        MiniDumpHeader_t        header;

        // Mini dump body
        R8CPURegister_t         CPU0Reg;
        R8CPURegister_t         CPU1Reg;
        R8CPURegister_t         CPU2Reg;
        R8CPURegister_t         CPU3Reg;
        R8CPURegister_t         CPU4Reg;
        R8CPURegister_t         CPU5Reg;
        R8CPURegister_t         CPU6Reg;
        R8CPURegister_t         CPU7Reg;
        M7CPURegister_t         CPU8Reg;
        M7CPURegister_t         CPU9Reg;
        M7RegisterMaps_t        comM7Reg;

        #if (LOADER == DISABLE)
        HalFwQueueMgr64B_t      IpcSqMgr0[HOST_SQ_NUM];     //host
        HalFwQueueMgr64B_t      IpcSqMgr1[DATA0_SQ_NUM];    //Data0
        HalFwQueueMgr64B_t      IpcSqMgr2[BUFFER_SQ_NUM];   //Buffer
        HalFwQueueMgr64B_t      IpcSqMgr3[DATA1_SQ_NUM];    //Data1
        HalFwQueueMgr64B_t      IpcSqMgr4[BE0_SQ_NUM];      //media
        HalFwQueueMgr64B_t      IpcSqMgr5[BE1_SQ_NUM];
        HalFwQueueMgr64B_t      IpcSqMgr6[LUT_SQ_NUM];      //Lut
        HalFwQueueMgr64B_t      IpcSqMgr7[BE2_SQ_NUM];
        HalFwQueueMgr64B_t      IpcSqMgr8[ADMIN_SQ_NUM];    //admin
        HalFwQueueMgr64B_t      IpcSqMgr9[EXTRA_SQ_NUM];    //extra

        HalFwQueueMgr64B_t      IpcCqMgr0[HOST_CQ_NUM];     //host
        HalFwQueueMgr64B_t      IpcCqMgr1[DATA0_CQ_NUM];    //Data0
        HalFwQueueMgr64B_t      IpcCqMgr2[BUFFER_CQ_NUM];   //Buffer
        HalFwQueueMgr64B_t      IpcCqMgr3[DATA1_CQ_NUM];    //Data1
        HalFwQueueMgr64B_t      IpcCqMgr4[BE0_CQ_NUM];      //media
        HalFwQueueMgr64B_t      IpcCqMgr5[BE1_CQ_NUM];
        HalFwQueueMgr64B_t      IpcCqMgr6[LUT_CQ_NUM];      //Lut
        HalFwQueueMgr64B_t      IpcCqMgr7[BE2_CQ_NUM];
        HalFwQueueMgr64B_t      IpcCqMgr8[ADMIN_CQ_NUM];    //admin
        HalFwQueueMgr64B_t      IpcCqMgr9[EXTRA_CQ_NUM];    //extra
        #endif
        HWRegister_t            HWReg;

        #if (LOADER == DISABLE)
        //pool
        PoolInfo_t              PoolInfo;
        #endif

        //Static Information
        StaticInfo_t            StaticInfo;

        //Dram TrainingData
        DED_TrainingData_t      TrainingData;

        //TraceLog Data
        uint8_t                 rsvd[12];
        uint8_t                 TraceLogData[MINIDUMP_TRACELOG_SIZE];
    };

}MiniDump_t;
#pragma pack()
COMPILE_ASSERT((sizeof(MiniDump_t) == HW_DDR_MINIDUMP_SIZE), "MiniDump shall be 512000 bytes size");

//-----------------------------------------------------------------------------
//  ########################### DFI data dump format #############################
//-----------------------------------------------------------------------------

typedef struct
{
    uint32_t DQN_WDQ0; //10120320h
    uint32_t DQN_WDQ2; //10120324h
    uint32_t DQN_WDQ4; //10120328h
    uint32_t DQN_WDQ6; //1012032Ch
    uint32_t DQN_WDM;  //10120330h

}Byte_WriteDelay_t;

typedef struct
{
    uint32_t clock;
    uint32_t vendor[4];
    uint32_t timingmode;
    uint32_t CAwindows;
    uint32_t DPHY_CK0_DELAY;
    uint32_t DPHY_CK1_DELAY;
    uint32_t DPHY_AD0_DELAY;

    uint32_t DPHY_CA0_DELAY;
    uint32_t DPHY_CA1_DELAY;
    uint32_t DPHY_CA2_DELAY;
    uint32_t DPHY_CA3_DELAY;
    uint32_t DPHY_CA4_DELAY;

    uint32_t DPHY_QS0_DELAY;
    uint32_t DPHY_QS1_DELAY;
    uint32_t DPHY_QS2_DELAY;
    uint32_t DPHY_QS3_DELAY;
    uint32_t DPHY_QS4_DELAY;

    uint32_t DPHY_VERF_CTRL0;
    uint32_t DPHY_APB;
    uint32_t DPHY_VERF_CTRL3;

    uint32_t DPHY_DLL0;
    uint32_t DPHY_DLL1;
    uint32_t DPHY_DLL2;
    uint32_t DPHY_DLL3;
    uint32_t DPHY_DLL4;

    Byte_WriteDelay_t Byte0;
    Byte_WriteDelay_t Byte1;
    Byte_WriteDelay_t Byte2;
    Byte_WriteDelay_t Byte3;
    Byte_WriteDelay_t Byte4;
    Byte_WriteDelay_t Byte5;
    Byte_WriteDelay_t Byte6;
    Byte_WriteDelay_t Byte7;
    Byte_WriteDelay_t Byte8;

} DFIData_t;

//-----------------------------------------------------------------------------
//  ########################### Full dump format #############################
//-----------------------------------------------------------------------------
typedef union
{
    uint8_t all[HW_DDR_FULLDUMP_SIZE];
    struct
    {
        // Full dump header
        FullDumpHeader_t header;

        // Full dump body
        //DTCM
        uint8_t     C0C0_DTCM[C0C0_SIZE];
        uint8_t     C0C1_DTCM[C0C1_SIZE];
        uint8_t     C0C2_DTCM[C0C2_SIZE];
        uint8_t     C0C3_DTCM[C0C3_SIZE];
        uint8_t     C1C0_DTCM[C1C0_SIZE];
        uint8_t     C1C1_DTCM[C1C1_SIZE];
        uint8_t     C1C2_DTCM[C1C2_SIZE];
        uint8_t     C1C3_DTCM[C1C3_SIZE];
        uint8_t     C2C0_DTCM[C2C0_SIZE];
        uint8_t     C2C1_DTCM[C2C1_SIZE];

        // IDS
        uint8_t     idsAllData[DD_IDS_SIZE];

        // HW Register
        NvmeHWReg_t nvmeHwReg;
        Mcod_t      mcodHwReg;
        Taa_t       taaHwReg;
        Xor64_t     xorHwReg;
        Dsm_t       dsmHwReg;
        Dsm_t       dsmFppHwReg;
        Ecu_t       ecuHwReg;
        Flc_t       flcHwReg;
        Nfid_t      nfidHwReg[16];
        Bds_t       bdsHwReg;
        Fct_t       fctHwReg;
    };

}FullDump_t;

//-----------------------------------------------------------------------------
//  ########################### Debug Dump Info #############################
//-----------------------------------------------------------------------------
typedef struct
{
    // Full dump Info
    uint8_t            badBlock[SI_PARTITION_FULLDUMP_COUNT];
    uint32_t           symbol;
    FullDumpNandInfo_t fullDumpInfo;
    uint8_t            lastMiniDumpIdx;
    uint8_t            rdMiniDumpIdx;
    uint8_t            adminMode:     1;
    uint8_t            noFailOccurred:1;
    uint8_t            fullDumpExist: 1;
    uint8_t            killSysInfo:   1;
    uint8_t            loaderFlush:   1;
    uint8_t            rsvd:          3;
    uint32_t           initCnt;

}DebugDumpInfo_t;

//  ########################### Plp exception dump format #############################
//-----------------------------------------------------------------------------
typedef struct
{
    uint32_t  StackData[32];
    uint32_t  FileName[8];
    uint32_t  Line;
    uint32_t  ReturnAddress;
    uint32_t  StackPointer;
    uint32_t  Reserved;
} PlpExDumpStackData_t;
COMPILE_ASSERT(sizeof(PlpExDumpStackData_t) == 176, "sizeof(PlpExDumpStackData_t) shall be 176 bytes!");

typedef struct
{
    uint32_t  GcActInfo;
    uint32_t  AcrTaaBufMgr[2];
    uint32_t  GcL2pMsgInfo_msgCnt[8];
} PlpExDumpGcVariablesLut_t;
COMPILE_ASSERT(sizeof(PlpExDumpGcVariablesLut_t) == 44, "sizeof(PlpExDumpGcVariablesLut_t) shall be 60 bytes!");

typedef struct
{
    uint32_t  GcActInfo[2];
    uint32_t  GcActInfo_actBmp[9];
    uint32_t  GcBufMgr_freeBmp[16];
    uint16_t  GcNextPu;
    uint16_t  P2LNextPu;
    uint32_t  P2LCheck[7];
    uint8_t   P2LPendJobCount;
    uint8_t   GcInfMgr;
    uint16_t  reserved;
    uint32_t  GcStateInfo[8];
    uint32_t  GcStateInfo_pP2lJob[36];
    uint32_t  GcInfInfo[4];
} PlpExDumpGcVariablesBuffer_t;
COMPILE_ASSERT(sizeof(PlpExDumpGcVariablesBuffer_t) == 336, "sizeof(PlpExDumpGcVariablesBuffer_t) shall be 320 bytes!");

typedef struct
{
    PlpExDumpGcVariablesBuffer_t GcVariablesBuffer;
    PlpExDumpGcVariablesLut_t    GcVariablesLut;
} PlpExDumpGcVariables_t;
COMPILE_ASSERT(sizeof(PlpExDumpGcVariables_t) == 380, "sizeof(PlpExDumpGcVariables_t) shall be 380 bytes!");

typedef struct
{
    uint32_t PlpTickPloss[2];
    uint16_t GcLastBufIdx;
    uint8_t  PlpSporStage;
    uint8_t  reserved;
    uint8_t  FtlRaidGroup[6];
    uint8_t  PlpCoreStat[10];
    uint8_t  PlpBeCheck[3];
    uint8_t  reserved1;
} PlpExDumpPlpVariablesShared_t;
COMPILE_ASSERT(sizeof(PlpExDumpPlpVariablesShared_t) == 32, "sizeof(PlpExDumpPlpVariablesShared_t) shall be 32 bytes!");

typedef struct
{
    uint16_t PlpLutMediaReqCnt;
    uint16_t PlpMediaReqCnt[_MEDI_CORES_];
    uint32_t LogQueueMgr[12];
    uint32_t PlpSPORInfo[2];
} PlpExDumpPlpVariablesLut_t;
COMPILE_ASSERT(sizeof(PlpExDumpPlpVariablesLut_t) == 64, "sizeof(PlpExDumpPlpVariablesLut_t) shall be 64 bytes!");

typedef struct
{
    uint8_t  PlpP2LDCnt[17];
    uint8_t  reserved[3];
    uint8_t  PlpP2LICnt[17];
    uint8_t  reserved1[3];
    uint32_t PlpRaidReadBMP;
    uint16_t LBAListOffset;
    uint16_t LBAListEntry;
    uint16_t LBAListFlushCnt;
    uint16_t PlpBufferMediaReqCnt;
    uint16_t PlpHostDataCnt;
    uint16_t PlpMediaReqCnt[_MEDI_CORES_];
    uint32_t PlpSPORInfo[2];
    uint32_t PlpStateInfo[192];
} PlpExDumpPlpVariablesBuffer_t;
COMPILE_ASSERT(sizeof(PlpExDumpPlpVariablesBuffer_t) == 836, "sizeof(PlpExDumpPlpVariablesBuffer_t) shall be 836 bytes!");

typedef struct
{
    PlpExDumpPlpVariablesBuffer_t PlpVariableBuffer;
    PlpExDumpPlpVariablesLut_t    PlpVariableLut;
    PlpExDumpPlpVariablesShared_t PlpVariableShared;
} PlpExDumpPlpVariables_t;
COMPILE_ASSERT(sizeof(PlpExDumpPlpVariables_t) == 932, "sizeof(PlpExDumpPlpVariables_t) shall be 932 bytes!");

typedef struct
{
    HalFwQueueMgr64B_t IpcSqMgrData0 [7];
    HalFwQueueMgr64B_t IpcSqMgrData1 [7];
    HalFwQueueMgr64B_t IpcSqMgrBuffer[6];
    HalFwQueueMgr64B_t IpcSqMgrMedia [15];
    HalFwQueueMgr64B_t IpcSqMgrLut   [9];
    HalFwQueueMgr64B_t IpcSqMgrAdmin;
    HalFwQueueMgr64B_t IpcSqMgrExtra;
} PlpExDumpIpcSqMgr_t;
COMPILE_ASSERT(sizeof(PlpExDumpIpcSqMgr_t) == 3312, "sizeof(PlpExDumpIpcSqMgr_t) shall be 3312 bytes!");

typedef struct
{
    HalFwQueueMgr64B_t IpcCqMgrData0 [4];
    HalFwQueueMgr64B_t IpcCqMgrData1 [4];
    HalFwQueueMgr64B_t IpcCqMgrHost  [13];
    HalFwQueueMgr64B_t IpcCqMgrBuffer[8];
    HalFwQueueMgr64B_t IpcCqMgrMedia [12];
    HalFwQueueMgr64B_t IpcCqMgrLut   [7];
} PlpExDumpIpcCqMgr_t;
COMPILE_ASSERT(sizeof(PlpExDumpIpcCqMgr_t) == 3456, "sizeof(PlpExDumpIpcCqMgr_t) shall be 3456 bytes!");
typedef struct
{
    uint32_t signature;
    uint32_t reason[7];
    uint32_t powerOnSeconds[2];
    uint32_t fwRevision[4];
    uint8_t  version;
    uint8_t  cpuID;
    uint8_t  status;
    uint8_t  reserved;
} PlpExDumpHeader_t;
COMPILE_ASSERT(sizeof(PlpExDumpHeader_t) == 60, "sizeof(PlpExDumpHeader_t) shall be 60 bytes!");
typedef union
{
    // uint8_t all[HW_DDR_PLPEXDUMP_SIZE];
    struct
    {
        PlpExDumpHeader_t       PlpExDumpHeader;
        R8CPURegister_t         CpuR8_regDump[8];
        M7CPURegister_t         CpuM7_regDump[2];
        PlpExDumpIpcSqMgr_t     IpcSqMgr;
        PlpExDumpIpcCqMgr_t     IpcCqMgr;
        HWRegister_t            HWReg;
        PlpExDumpStackData_t    stackData[10];
        PlpExDumpPoolInfo_t     PoolInfo;
        PlpExDumpPlpVariables_t PlpVariables;
        PlpExDumpGcVariables_t  GcVariables;
        uint32_t                reserved[465];
    } d;

}PlpExDump_t;
COMPILE_ASSERT(sizeof(PlpExDump_t) == HW_DDR_PLPEXDUMP_SIZE, "sizeof(PlpExDump_t) shall be 20480 bytes!");

extern MiniDump_t*     smMiniDumpR8;
extern MiniDump_t*     smMiniDumpM7;
extern FullDump_t*     smFullDumpR8;
extern FullDump_t*     smFullDumpM7;
extern DebugDumpInfo_t smDebugDumpInfo;
extern PlpExDump_t*    smPlpExDumpR8;
extern PlpExDump_t*    smPlpExDumpM7;

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
void DebugDump_PlpExDump        (void);
void DebugDump_InfoClear        (void);
void DebugDump_AddInitCnt       (void);
void DebugDump_Recovery         (bool ksi);
void DebugDump_MiniDumpNorRead  (uint32_t bufAddr, uint32_t flashAddr, uint32_t size, uint32_t offset);
void DebugDump_MiniDumpNorWrite (uint32_t bufAddr, uint32_t flashAddr, uint32_t writeSize, uint32_t eraseCnt, uint32_t offset);
void DebugDump_Trigger          (FailBitmapSymbolName_t symbol, uint32_t exceptionAddress, uint32_t stackPointer, Cstr_t file, uint32_t line);
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
void DebugDump_PrintPlpExDump   (uint8_t area);
#endif
#if (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
void DebugDump_AllocatePlpExDump(void);
#endif
