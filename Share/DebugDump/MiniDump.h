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
#include "SysTypes.h"
#include "MessageTypes.h"
#include "FwConfig.h"
#if (LOADER == DISABLE)
    #include "ProtocolProcessorIpc.h"
    #include "BufferProcessorIpc.h"
    #include "DataProcessorIpc.h"
    #include "MediaIpc.h"
    #include "LutProcessorIpc.h"
    #include "AdminProcessorIpc.h"
    #include "ExtraProcessorIpc.h"
    #include "DataMsg.h"
    #include "Fio.h"
    #include "BufferMsg.h"
    #include "LutMsg.h"
    #include "FclFio.h"
#endif

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define MINIDUMP_SIGNATURE                  (0x89ABCDEF)
#define MINIDUMP_MAJOR_VERSION              (0x00)
#define MINIDUMP_MINOR_VERSION              (0x01)
#define MINIDUMP_REASON_LENGTH              (96)
#define MINIDUMP_FWREVISION_LENGTH          (16)
#define MINIDUMP_FILE_LENGTH                (100)
#define MINIDUMP_TRACELOG_SIZE              ((10 * 16384) + 16384)

// ITM
#define M7_ITM_STIM_ADDR                    (0xE0000000)
#define M7_ITM_TER_ADDR                     (0xE0000E00)
#define M7_ITM_TPR_ADDR                     (0xE0000E40)
#define M7_ITM_TCR_ADDR                     (0xE0000E80)
#define M7_ITM_PID_ADDR                     (0xE0000FD0)
#define M7_ITM_CID_ADDR                     (0xE0000FF0)

// DWT
#define M7_DWT_CTRL_ADDR                    (0xE0001000)
#define M7_DWT_COMP0_ADDR                   (0xE0001020)
#define M7_DWT_COMP1_ADDR                   (0xE0001030)
#define M7_DWT_COMP2_ADDR                   (0xE0001040)
#define M7_DWT_COMP3_ADDR                   (0xE0001050)
#define M7_DWT_PID_ADDR                     (0xE0001FD0)
#define M7_DWT_CID_ADDR                     (0xE0001FF0)

// FP
#define M7_FP_CTRL_ADDR                     (0xE0002000)
#define M7_FP_COMP_ADDR                     (0xE0002008)
#define M7_FP_PID_ADDR                      (0xE0002FD0)
#define M7_FP_CID_ADDR                      (0xE0002FF0)

// SCS
#define M7_SCS_ADDR                         (0xE000E004)

// ETM
#define M7_ETM_ADDR                         (0xE0041004)

// CTI
#define M7_CTI_ADDR                         (0xE0042000)

// Pro
#define M7_Pro_ENTRY_ADDR                   (0xE00FE000)
#define M7_MEM_TYPE_ADDR                    (0xE00FEFCC)
#define M7_Pro_PID_ADDR                     (0xE00FEFD0)
#define M7_Pro_CID_ADDR                     (0xE00FEFF0)

// PPB
#define M7_PPB_ENTRY_ADDR                   (0xE00FF000)
#define M7_PPB_TYPE_ADDR                    (0xE00FFFCC)
#define M7_PPB_PID_ADDR                     (0xE00FFFD0)
#define M7_PPB_CID_ADDR                     (0xE00FFFF0)

#if (LOADER == DISABLE)
    // IPCC SQ Number
    #define HOST_SQ_NUM                         (cHpNumberOfSqId)
    #define DATA0_SQ_NUM                        (cDa0NumberOfSqId)
    #define BUFFER_SQ_NUM                       (cBufferNumberOfSqId)
    #define DATA1_SQ_NUM                        (cDa1NumberOfSqId)
    #define BE0_SQ_NUM                          (cBeIpcNumberOfSq)
    #define BE1_SQ_NUM                          (cBeIpcNumberOfSq)
    #define LUT_SQ_NUM                          (cLutNumberOfSqId)
    #define BE2_SQ_NUM                          (cBeIpcNumberOfSq)
    #define ADMIN_SQ_NUM                        (cAdNumOfAllSqId)
    #define EXTRA_SQ_NUM                        (cExNumberOfSqId)
    #define TOTAL_SQ_NUM                        (HOST_SQ_NUM + DATA0_SQ_NUM + BUFFER_SQ_NUM + DATA1_SQ_NUM + BE0_SQ_NUM + BE1_SQ_NUM + LUT_SQ_NUM + BE2_SQ_NUM + ADMIN_SQ_NUM + EXTRA_SQ_NUM)

    // IPCC CQ Number
    #define HOST_CQ_NUM                         (cHpNumberOfCqId)
    #define DATA0_CQ_NUM                        (cDa0NumberOfCqId)
    #define BUFFER_CQ_NUM                       (cBufferNumberOfCqId)
    #define DATA1_CQ_NUM                        (cDa1NumberOfCqId)
    #define BE0_CQ_NUM                          (cBeIpcNumberOfCq)
    #define BE1_CQ_NUM                          (cBeIpcNumberOfCq)
    #define LUT_CQ_NUM                          (cLutNumberOfCqId)
    #define BE2_CQ_NUM                          (cBeIpcNumberOfCq)
    #define ADMIN_CQ_NUM                        (cAdNumOfAllCqId)
    #define EXTRA_CQ_NUM                        (cExNumberOfCqId)
    #define TOTAL_CQ_NUM                        (HOST_CQ_NUM + DATA0_CQ_NUM + BUFFER_CQ_NUM + DATA1_CQ_NUM + BE0_CQ_NUM + BE1_CQ_NUM + LUT_CQ_NUM + BE2_CQ_NUM + ADMIN_CQ_NUM + EXTRA_CQ_NUM)

#endif
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//// ********************** Reference FX1_MiniDump.xlsx ***************************
//-----------------------------------------------------------------------------
//  ########################### Mini dump header #############################
//-----------------------------------------------------------------------------
#pragma pack(1)
typedef struct
{
    uint32_t        signature;
    uint16_t        majorVersion;
    uint16_t        minorVersion;
    U8              reason[MINIDUMP_REASON_LENGTH];
    uint64_t        pos;
    U8              fwRevision[MINIDUMP_FWREVISION_LENGTH];
    uint32_t        symbol;
    uint8_t         offset;
    uint8_t         cpuId;
    uint8_t         status;
    uint8_t         rsvd0;
    U8              file[MINIDUMP_FILE_LENGTH];
    uint32_t        line;

}MiniDumpHeader_t;
#pragma pack()
COMPILE_ASSERT((sizeof(MiniDumpHeader_t) == 240), "MiniDumpHeader_t shall be 244 bytes size");

//-----------------------------------------------------------------------------
//  ########################### Mini dump body ###############################
//-----------------------------------------------------------------------------
/// R8 ARM register
#pragma pack(1)
typedef struct
{
    uint32_t        sp;         ///< stack pointer   (r13)
    uint32_t        lr;         ///< link register   (r14)
    uint32_t        pc;         ///< program counter (r15)

    uint32_t        CPSR;       ///< Current program status

    /******c0 registers******/
    /// Op1: 0
    //CRm: c0
    uint32_t        MIDR;       ///< Main ID
    uint32_t        CTR;        ///< Cache type register
    uint32_t        TCMTR;      ///< TCM type register
    uint32_t        MPUIR;      ///< MPU Type register
    uint32_t        MPIDR;      ///< Multiprocessor Affinity
    uint32_t        REVIDR;     ///< Revision ID register

    //CRm: c1
    uint32_t        ID_PFR0;    ///< Processor feature register0
    uint32_t        ID_PFR1;    ///< Processor feature register1
    uint32_t        ID_DFR0;    ///< Debug feature register
    uint32_t        ID_AFR0;    ///< Auxiliary feature register
    uint32_t        ID_MMFR0;   ///< Memory Model Feature Register0
    uint32_t        ID_MMFR1;   ///< Memory Model Feature Register1
    uint32_t        ID_MMFR2;   ///< Memory Model Feature Register2
    uint32_t        ID_MMFR3;   ///< Memory Model Feature Register3

    //CRm: c2
    uint32_t        ID_ISAR0;   ///< Instruction Set Attributes Register0
    uint32_t        ID_ISAR1;   ///< Instruction Set Attributes Register1
    uint32_t        ID_ISAR2;   ///< Instruction Set Attributes Register2
    uint32_t        ID_ISAR3;   ///< Instruction Set Attributes Register3
    uint32_t        ID_ISAR4;   ///< Instruction Set Attributes Register4

    /// Op1: 1
    //CRm: c0
    uint32_t        CCSIDR;     ///< Cache size ID register
    uint32_t        CLIDR;      ///< Cache level ID register
    uint32_t        AIDR;       ///< Auxiliary ID register

    /// Op1: 2
    //CRm: c0
    uint32_t        CSSELR;     ///< Cache size selection register

    /******c1 registers******/
    /// Op1: 0
    //CRm: c0
    uint32_t        SCTLR;      ///< System control
    uint32_t        ACTLR;      ///< Auxiliary Control
    uint32_t        CPACR;      ///< Coprocessor access control

    /******c5 registers******/
    /// Op1: 0
    //CRm: c0
    uint32_t        DFSR;       ///< Data fault status
    uint32_t        IFSR;       ///< Instruction Fault Status

    /******c6 registers******/
    /// Op1: 0
    //CRm: c0
    uint32_t        DFAR;       ///< Data fault address
    uint32_t        IFAR;       ///< Instruction fault address

    //CRm: c1
    uint32_t        DRBAR;      ///< MPU region base address register
    uint32_t        DRSR;       ///< MPU region size and enable register
    uint32_t        DRACR;      ///< MPU region access control register

    //CRm: c2
    uint32_t        RGNR;       ///< MPU memory region number register

    /******c9 registers******/
    /// Op1: 0
    //CRm: c1
    uint32_t        DTCMRR;     ///< DTCM Region register
    uint32_t        ITCMRR;     ///< ITCM Region register

    //CRm: c12
    uint32_t        PMCR;       ///< Performance Monitor Control Register
    uint32_t        PMCNTENSET; ///< Count Enable Set Register
    uint32_t        PMOVSR;     ///< Overflow Flag Status Register

    //CRm: c13
    uint32_t        PMCCNTR;    ///< Cycle Count Register
    uint32_t        PMXEVTYPER; ///< Event Selection Register
    uint32_t        PMXEVCNTR;  ///< Performance Monitor Count Registers

    //CRm: c14
    uint32_t        PMUSERENR;  ///< User Enable Register
    uint32_t        PMINTENSET; ///< Interrupt Enable Set Register
    uint32_t        PMINTENCLR; ///< Interrupt Enable Clear Register

    /******c13 registers******/
    /// Op1: 0
    //CRm: c0
    uint32_t        CONTEXTIDR; ///< Context ID Register
    uint32_t        TPIDRURW;   ///< User Read/Write Software Thread Register
    uint32_t        TPIDRURO;   ///< User Read Only Software Thread Register
    uint32_t        TPIDRPRW;   ///< Privileged Only Software Thread Register

    /******c15 registers******/
    /// Op1: 0
    //CRm: c0
    uint32_t        PCR;        ///< Power control register

    //CRm: c1
    uint32_t        CTDOR;      ///< Cache and TCM Debug Operation register
    uint32_t        RADRLO;     ///< RAM access data register (Low)
    uint32_t        RADRHI;     ///< RAM access data register (High)
    uint32_t        RAECCR;     ///< RAM access ECC register

    //CRm: c2
    uint32_t        D_ECC_ENTRY_0;
    uint32_t        D_ECC_ENTRY_1;
    uint32_t        D_ECC_ENTRY_2;

    //CRm: c3
    uint32_t        I_ECC_ENTRY_0;
    uint32_t        I_ECC_ENTRY_1;
    uint32_t        I_ECC_ENTRY_2;

    //CRm: c4
    uint32_t        DTCM_ECC_ENTRY;

    //CRm: c5
    uint32_t        ITCM_ECC_ENTRY;

    /// Op1: 4
    //CRm: c0
    uint32_t        CBAR;       ///< Configuration base address register
}R8CPURegister_t;
#pragma pack()

/// M7 ARM register
#pragma pack(1)
typedef struct
{
    uint32_t        sp;             ///< stack pointer   (r13)
    uint32_t        lr;             ///< link register   (r14)
    uint32_t        pc;             ///< program counter (r15)

    uint32_t        APSR;           ///< Application program status
    uint32_t        EPSR;           ///< Execution program status
    uint32_t        IPSR;           ///< Interrupt program status

    uint32_t        PRIMASK;
    uint32_t        FAULTMASK;
    uint32_t        BASEPRI;
    uint32_t        CONTROL;

}M7CPURegister_t;
#pragma pack()

/// M7 register for ARM
#pragma pack(1)
typedef struct
{
    /*Cortex-M7 Register Maps*/
    uint32_t        ITM_STIM[31];   ///< E0000000h --> E000007Ch
    uint32_t        ITM_TER;        ///< E0000E00h
    uint32_t        ITM_TPR;        ///< E0000E40h
    uint32_t        ITM_TCR;        ///< E0000E80h
    uint32_t        ITM_PID[8];     ///< E0000FD0h --> E0000FECh
    uint32_t        ITM_CID[4];     ///< E0000FF0h --> E0000FFCh

    uint32_t        DWT_CTRL[8];    ///< E0001000h --> E000101Ch
    uint32_t        DWT_COMP0[3];   ///< E0001020h --> E0001028h
    uint32_t        DWT_COMP1[3];   ///< E0001030h --> E0001038h
    uint32_t        DWT_COMP2[3];   ///< E0001040h --> E0001048h
    uint32_t        DWT_COMP3[3];   ///< E0001050h --> E0001058h
    uint32_t        DWT_PID[8];     ///< E0001FD0h --> E0001FECh
    uint32_t        DWT_CID[4];     ///< E0001FF0h --> E0001FFCh

    uint32_t        FP_CTRL;        ///< E0002000h
    uint32_t        FP_COMP[8];     ///< E0002008h --> E0002024h
    uint32_t        FP_PID[8];      ///< E0002FD0h --> E0002FECh
    uint32_t        FP_CID[4];      ///< E0002FF0h --> E0002FFCh

    uint32_t        SCS[1022];      ///< E000E004h --> E000EFFCh
    uint32_t        ETM[1022];      ///< E0041004h --> E0041FFCh
    uint32_t        CTI[1023];      ///< E0042000h --> E0042FFCh

    uint32_t        Pro_ENTRY[5];   ///< E00FE000h --> E00FE010h
    uint32_t        MEM_TYPE;       ///< E00FEFCCh
    uint32_t        Pro_PID[8];     ///< E00FEFD0h --> E00FEFECh
    uint32_t        Pro_CID[4];     ///< E00FEFF0h --> E00FEFFCh

    uint32_t        PPB_ENTRY[7];   ///< E00FF000h --> E00FF018h
    uint32_t        PPB_TYPE;       ///< E00FFFCCh
    uint32_t        PPB_PID[8];     ///< E00FFFD0h --> E00FFFECh
    uint32_t        PPB_CID[4];     ///< E00FFFF0h --> E00FFFFCh

}M7RegisterMaps_t;
#pragma pack()

#pragma pack(1)
typedef struct
{
    //FE
    uint32_t        pciePfX4StatusCmd;          ///<R10000004h
    uint32_t        pciePfX4DevCtrlDevStatus;   ///<R10000078h
    uint32_t        CregErrFifoCnt;             ///<R15000030h
    uint32_t        CregErrFifoDw0[7];
    uint32_t        CregErrFifoDw1[7];
    uint32_t        CmdfCfg;                    ///<R15010000h
    uint32_t        CmdfEngStatus;              ///<R1501000Ch
    uint32_t        CmdfErrFifoCnt;             ///<R15010070h
    uint32_t        CmdfErrFifoDw0[7];
    uint32_t        CmdfErrFifoDw1[7];
    uint32_t        DATMErrInfoCnt;             ///<R15011084h
    uint32_t        DATMErrMesg1ndDw[15];
    uint32_t        DATMErrMesg2ndDw[15];
    uint32_t        PktmErrFifoCnt;             ///<R15013080h
    uint32_t        PktmErrFifoDw0[15];
    uint32_t        PktmErrFifoDw1[15];
    uint32_t        QarbErrFifoCnt;             ///<R15014020h
    uint32_t        qarbErrFifoDw0[7];
    uint32_t        qarbErrFifoDw1[7];
    uint32_t        FWIAErrFifoCnt;             ///<R1501B900h
    uint32_t        FWIAErrFifoDw0[15];
    uint32_t        FWIAErrFifoDw1[15];
    uint32_t        BsrmCiabmCnt;               ///<R15016020h
    uint32_t        BsrmCabmGbm;                ///<R15016064h
    uint32_t        BsrmPrbmGbm;                ///<R15016068h
    uint32_t        BsrmRdrbmGbm;               ///<R1501606Ch
    uint32_t        BsrmDtdbmGbm;               ///<R15016070h
    uint32_t        BsrmBadbmGbm;               ///<R15016074h
    uint32_t        BsrmCcbmGbm;                ///<R15016078h
    uint32_t        BsrmCirbmGbm;               ///<R1501607Ch
    uint32_t        BsrmAbbmGbm;                ///<R150160B0h

    //I2C Port0
    uint32_t        i2cIrq0;
    uint32_t        i2cStatus0;

    //I2C Port1
    uint32_t        i2cIrq1;
    uint32_t        i2cStatus1;

    //APB
    uint32_t        memRepair;                  ///<R10115078h
    uint32_t        lcsRegValid;                ///<R10115260h
    uint32_t        bootRomStatus;              ///<R10115268h

    //NOR
    bool            norProStatus;               ///Determine whether the device is in the process of writing and erasing
    uint8_t         reserved[7];
}HWRegister_t;
#pragma pack()
COMPILE_ASSERT(sizeof(HWRegister_t) == 640, "sizeof(HWRegister_t) shall be 640 bytes!");

typedef struct
{
    //Host
    uint16_t        HostReqD0Cnt;
    uint16_t        HostReqD1Cnt;
    uint16_t        HostReqLutCnt;
    uint16_t        HostReqAdCnt;

    //Data0
    uint16_t        Data0HostReqCnt;
    uint16_t        Data0HostReleCnt;
    uint16_t        Data0DataXferCnt;
    uint16_t        Data0McodReqCnt;
    uint16_t        Data0TaaReqCnt;
    uint16_t        Data0MediaReqCnt;
    uint16_t        Data0ReqBeCnt[_MEDI_CORES_];
    uint16_t        reserved;
    uint32_t        Data0MsgPoolCnt[7];
    MsgData_t       Data0MsgData[7];
    uint32_t        Data0FioReqCnt[8];
    uint32_t        Data0FioData[96];

    //Data1
    uint16_t        Data1HostReqCnt;
    uint16_t        Data1HostReleCnt;
    uint16_t        Data1DataXferCnt;
    uint16_t        Data1McodReqCnt;
    uint16_t        Data1TaaReqCnt;
    uint16_t        Data1MediaReqCnt;
    uint16_t        Data1ReqBeCnt[_MEDI_CORES_];
    uint16_t        reserved1;
    uint32_t        Data1MsgPoolCnt[7];
    MsgData_t       Data1MsgData[7];
    uint32_t        Data1FioReqCnt[8];
    uint32_t        Data1FioData[96];

    //Buffer
    uint32_t        BufMsgPoolCnt[11];
    BufferMsg_t     BufMsgData[11];
    uint32_t        reserved2;
    uint32_t        BufFioReqCnt[18];
    uint32_t        BufFioData[216];

    //Lut
    uint32_t        LutMsgPoolCnt[8];
    MsgRW_t         LutMsgData[8];
    uint32_t        LutFioReqCnt[10];
    uint32_t        LutFioData[120];
    uint32_t        reserved3;

    //BE0
    uint32_t        Be0FioJobPoolCnt[7];
    uint32_t        Be0FioJobData[98];
    uint32_t        reserved4;

    //BE1
    uint32_t        Be1FioJobPoolCnt[7];
    uint32_t        Be1FioJobData[98];
    uint32_t        reserved5;

    //BE3
    uint32_t        Be3FioJobPoolCnt[7];
    uint32_t        Be3FioJobData[98];

}PlpExDumpPoolInfo_t;
COMPILE_ASSERT(sizeof(PlpExDumpPoolInfo_t) == 5856, "sizeof(PlpExDumpPoolInfo_t) shall be 5856 bytes!");

#if (LOADER == DISABLE)
#pragma pack(1)
typedef struct
{
    //Host
    uint16_t        HostReqD0Cnt;
    uint16_t        HostReqD1Cnt;
    uint16_t        HostReqLutCnt;
    uint16_t        HostReqAdCnt;

    //Data0
    uint16_t        Data0HostReqCnt;
    uint16_t        Data0HostReleCnt;
    uint16_t        Data0DataXferCnt;
    uint16_t        Data0McodReqCnt;
    uint16_t        Data0TaaReqCnt;
    uint16_t        Data0MediaReqCnt;
    uint16_t        Data0ReqBeCnt[_MEDI_CORES_];
    uint8_t         rsvd0[2];
    uint32_t        Data0MsgPoolCnt[DMSG_POOL_COUNT];
    MsgData_t       Data0MsgData[MAX_DATA_MSG_COUNT];
    uint32_t        Data0FioReqCnt[8];
    FioReq_t        Data0FioData[384];

    //Data1
    uint16_t        Data1HostReqCnt;
    uint16_t        Data1HostReleCnt;
    uint16_t        Data1DataXferCnt;
    uint16_t        Data1McodReqCnt;
    uint16_t        Data1TaaReqCnt;
    uint16_t        Data1MediaReqCnt;
    uint16_t        Data1ReqBeCnt[_MEDI_CORES_];
    uint8_t         rsvd1[2];
    uint32_t        Data1MsgPoolCnt[DMSG_POOL_COUNT];
    MsgData_t       Data1MsgData[MAX_DATA_MSG_COUNT];
    uint32_t        Data1FioReqCnt[8];
    FioReq_t        Data1FioData[384];

    //Buffer
    uint32_t        BufMsgPoolCnt[BMSG_POOL_COUNT];
    MsgRW_t         BufMsgData[BUFMSG_CNT];
    uint32_t        BufFioReqCnt[18];
    FioReq_t        BufFioData[768];

    //Lut
    uint32_t        LutMsgPoolCnt[FMSG_POOL_COUNT];
    MsgRW_t         LutMsgData[FTL_MSG_NUM];
    uint32_t        LutFioReqCnt[15];
    FioReq_t        LutFioData[64];

    //BE0
    uint32_t        Be0FioJobPoolCnt[FIO_JOB_POOL_COUNT];
    FioJob_t        Be0FioJobData[272];

    //BE1
    uint32_t        Be1FioJobPoolCnt[FIO_JOB_POOL_COUNT];
    FioJob_t        Be1FioJobData[272];

    //BE3
    uint32_t        Be3FioJobPoolCnt[FIO_JOB_POOL_COUNT];
    FioJob_t        Be3FioJobData[272];

}PoolInfo_t;
#pragma pack()
#endif

#pragma pack(1)
typedef struct
{
    //1 bit error
    uint32_t oneBitErrAddrH;
    uint32_t oneBitErrAddrL;

    //2 bit error
    uint32_t twoBitErrAddrH;
    uint32_t twoBitErrAddrL;
}StaticInfo_t;
#pragma pack()

/// Full dump Nand information
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t endPage     :12;
        uint32_t endBlkIdx   :8;
        uint32_t badBlockCnt :8;
        uint32_t rsvd        :4;
    }b;

}FullDumpNandInfo_t;