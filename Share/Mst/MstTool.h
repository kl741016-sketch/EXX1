/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file SBL_ManufactureTool.h
*
* The Header file for Manufacture.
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
#include "BuildCommon.h"
#include "FwConfig.h"
/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
#if _LOADER_NAME_ == LOADER_IceLoader
#define MST_RESP_BUFFER_SIZE    (4096)     ///< maximum number of response buffer size
#else
#define MST_RESP_BUFFER_SIZE    (32768)     ///< maximum number of response buffer size
#endif
#define MST_RESP_OFFSET         (8)

#define NAND_DIAGNOSE_NANDID        0
#define NAND_DIAGNOSE_WIRINGINSPECT 1
#define NAND_DIAGNOSE_IBBSCAN       2

#define WIRINGINSPECT_ERASE_FAIL    0x1
#define WIRINGINSPECT_PROGRAM_FAIL  0x2
#define WIRINGINSPECT_READ_FAIL     0x3


#define DEVICE_MAX_SUPPORT_CHANNEL  16
#define DEVICE_MAX_SUPPORT_CE       4
#define DEVICE_MAX_SUPPORT_LUN      4
#define DEVICE_MAX_SUPPORT_PLANE    4
#define NAND_PAGE_SIZE              0x47A0
#define MAX_NAND_ID_READ_CNT        0x6    //< Max suppport nand id read count  Shawn
#define NAND_CHIP_ID                32
#define IBB_ENTRY_LOG_SIZE          40960  //256(chip) * 4(plane) * 40(max fail block per plane) 
#define IBB_READ_DATA_NOT_FF        0x00
#define IBB_ERASE_FAIL              0x01
#define IBB_READ_FAIL               0x02

#define MFG_MAX_PU_PER_RU  SI_MAX_PU_PER_RU
#define MFG_MAX_RU_PER_PU  SI_MAX_RU_PER_PU
#define MFG_MAX_PL_PER_RU  SI_MAX_PL_PER_RU

#define MFG_PU_RU_2_BYTEOFST(PU, RU) ((PU * MFG_MAX_RU_PER_PU * MFG_MAX_PL_PER_RU + RU * MFG_MAX_PL_PER_RU) >> 3)
#define MFG_PU_RU_2_BITOFST(RU, PL) ((RU * MFG_MAX_PL_PER_RU + PL) & 0x7)
#define MFG_GET_PU_RU_BMP(puId, ruId) (GET_BITS(*(gBadBlkBmp + MFG_PU_RU_2_BYTEOFST(puId, ruId)), MFG_PU_RU_2_BITOFST(ruId, (gNfInfo.numPlane - 1)), MFG_PU_RU_2_BITOFST(ruId, 0)))
#define MFG_CLR_PU_RU_PL_BMP(puId, ruId, pl) (BIT_CLR(*(gBadBlkBmp + MFG_PU_RU_2_BYTEOFST(puId, ruId)), BIT(MFG_PU_RU_2_BITOFST(ruId, pl))))
#define MFG_SET_PU_RU_PL_BMP(puId, ruId, pl) (BIT_SET(*(gBadBlkBmp + MFG_PU_RU_2_BYTEOFST(puId, ruId)), BIT(MFG_PU_RU_2_BITOFST(ruId, pl))))
#define MFG_CHK_PU_RU_PL_VALID(puId, ruId, pl) (*(gBadBlkBmp + MFG_PU_RU_2_BYTEOFST(puId, ruId)) & BIT(MFG_PU_RU_2_BITOFST(ruId, pl)))
#define MFG_RU_2_BLOCK_IDX(puId, ruId, pl) (ruId * MFG_MAX_PU_PER_RU * MFG_MAX_PL_PER_RU + puId * MFG_MAX_PL_PER_RU + pl)
#define MFG_GET_BUF_IDX(IDX) IDX*DEVICE_MAX_SUPPORT_PLANE
#define MFG_IBB_DIE_MAPPING(L,E,H)           (((L) << 6) | ((E) << gNfInfo.bitsCh) | (H))

#define RECORD_BAD_CHIP_BMP(CH,CE,LUN) (resp2->BadChipBmp[CH][(CE / 2)] |= 1 << ((CE % 2) * 4 + LUN))

#define RECORD_IBB_ENTRY(CH,CE,LUN,PLN,BLK,TYPE)                            \
({                                                                          \
    resp3->IBBEntry[gIBBTableOffest].Ch_Ce_lun   = CH << 4 | CE << 2 | LUN; \
    resp3->IBBEntry[gIBBTableOffest].Plane_Block = BLK << 2 | PLN;          \
    resp3->IBBEntry[gIBBTableOffest].ErrType     = TYPE;                    \
    gIBBTableOffest++;                                                      \
})

#define READ_STATUS_71h_PLANE_BASE     1

//#define NAND_AUS_PER_PAGE       4   //Shawn
  //Shawn

typedef enum
{
    cFirmwareName           = 0x00,
    cModelNumber            = 0x01,
    cSerialNumber           = 0x02,
    cPCIeDeviceID           = 0x03,
    cPCIeVendorID           = 0x04,
    cPCIeSubsystemID        = 0x05,
    cPCIeSubsystemVecdorID  = 0x06,
    cEUI64                  = 0x07,
    cTotalNVMeCapacity      = 0x08,
    cThfbLBBlk              = 0x09,
    cThLBBlk                = 0x0A,
    cLimitWETLCCnt          = 0x0B,
    cHostIFSpeed            = 0x0C,
    cNumPCIeLane            = 0x0D,
    cBoardVariation         = 0x0E,
    cPCBSN                  = 0x0F,
    cTotalModifyFlag        ,
} ModifyFlagSelect_t;

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#if ((CHK_FW_TYPE(FW_MAF))||(CHK_FW_TYPE(FW_AGING)))
typedef enum MfCmdSts_t
{
    // Global 0x00...0x0F
    cMFCmd_Sucess                    = 0x00,
    cMFCmd_InvalidCommand            = 0x01,
    cMFCmd_CanNotExecuteCommand      = 0x02,
    cMFCmd_CommandParamSizeIllegal   = 0x03,
    cMFCmd_CommandParamIllegal       = 0x04,
    // Sflash Error
    cMFCmd_SflashWrFail              = 0x0A,
    cMFCmd_SflashRdFail              = 0x0B,
    cMFCmd_SflashErFail              = 0x0C,
    cMFCmd_SflashCmpFail             = 0x0D,
    // SRAM 0x1x
    cMFCmd_SramDataCompareErr        = 0x10,
    // PLP  0x15...0x18
    cMFCmd_PlpFailCircuit            = 0x15,
    cMFCmd_PlpFailCompleteCorrectly  = 0x16,
    cMFCmd_PlpFailLeakTest           = 0x17,
    cMFCmd_PlpFailTimeOut            = 0x18,
    cMFCmd_PlpNoSupport              = 0x19,
    // DRAM 0x2x
    cMFCmd_DramInitialErr            = 0x20,
    cMFCmd_DramDiagnoseFail          = 0x21,
    cMFCmd_DramSelfRefreshFail       = 0x22,
    // Nand flash 0x3x
    cMFCmd_NandWrongConfig           = 0x30,
    cMFCmd_NandBadWiring             = 0x31,
    cMFCmd_NandChipIdMismatch        = 0x32,
    cMFCmd_NandChipIdReadError       = 0x33,
    cMFCmd_NandAllocateBufferFail    = 0x34,
    // Fw download 0x4x
    cMFCmd_FwUpdtErr                 = 0x40,
    cMFCmd_FwBackupBlkUpdtErr        = 0x41,
    cMFCmd_FwFileCrcErr              = 0x42,
    // Screening parameter 0x5x
    cMFCmd_SpSignInvalid             = 0x50,
    // Screening parameter 0x6x
    cMFCmd_ReadEOlDataFail           = 0x60,
    cMFCmd_ReadAgOTIStepFail         = 0x61,
    // TBD 0x6x...0xFx
    cMFCmd_ExecutionErr              = 0xFF
} MfCmdSts_t;
#endif

#if (CHK_FW_TYPE(FW_NORMAL))
typedef enum MfCmdSts111_t
{
    cMFCmd1_Sucess                    = 0x00,
    cMFCmd1_InvalidCommand            = 0x01,
    cMFCmd1_CanNotExecuteCommand      = 0x02,
    cMFCmd1_NandBadWiring             = 0x31
}
MfCmdSts111_t;
#endif
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef uint8_t* (*tMF_CMD_FUNC)(uint8_t*, uint32_t);

/// @brief manufacture command decoding table
typedef struct ATTR_PACKED
{
    uint8_t          cmd;       ///< command identify
    tMF_CMD_FUNC     pFunc;     ///< function pointer to service command
    uint32_t         inlength;  ///< command input length
    uint32_t         outlength; ///< command output length
} tMF_CMD_TBL;

typedef struct ATTR_PACKED
{
    uint8_t          cmd;
    uint8_t          subCmd;
    uint32_t         length;
    uint8_t          reserved[2];
} tMF_CMD_Hdr;
COMPILE_ASSERT(sizeof(tMF_CMD_Hdr) == 8, "tMF_CMD_Hdr size ERROR!");

typedef struct ATTR_PACKED
{
    uint8_t          status;
    uint8_t          subStatus;
    uint32_t         length;
    uint8_t          reserved[2];
} tMF_RES_Hdr;
COMPILE_ASSERT(sizeof(tMF_RES_Hdr) == MST_RESP_OFFSET, "tMF_RES_Hdr size ERROR!");

//========================== Error Response Data Type ============================//
typedef struct ATTR_PACKED
{
    uint32_t errorData;
    uint32_t expectData;
    uint32_t errorAddr;
    uint32_t errorOffset;
    uint8_t  errorAreaData[1024];
} tMF_Err_SramDiag;

typedef struct
{
    uint8_t ErrType;  //01h -> Erase Error ,02h -> Program Error, 03h -> Read Error ,04h ->ReadID ReadID Error
    uint8_t Reserved1[3];
    uint8_t Block;
    uint8_t Channel;
    uint8_t Ce;
    uint8_t Lun;
    uint8_t Reserved2[8];
}WiringFailEntry_t;
COMPILE_ASSERT(sizeof(WiringFailEntry_t) == 16, "16B only for WiringFailEntry_t");

typedef struct ATTR_PACKED
{
    uint32_t  ErrType     :8;
    uint32_t  Ch_Ce_lun   :8;
    uint32_t  Plane_Block :16;  
}IBBEntry_t;
COMPILE_ASSERT(sizeof(IBBEntry_t) == 4, "4B only for IBBEntry_t");

typedef struct  ATTR_PACKED
{
    uint8_t   diagnosBmp;                                                                                     //1
    uint8_t   Reserved1[3];                                                                                   //3
    uint8_t   MaxBitErrorPer4KB[DEVICE_MAX_SUPPORT_CHANNEL][DEVICE_MAX_SUPPORT_CE][DEVICE_MAX_SUPPORT_LUN];   //256
    uint32_t  TotalBitErrorPerPage;                                                                           //4
    uint8_t   PCB_SN[32];                                                                                     //32
    uint8_t   BadChipBmp[DEVICE_MAX_SUPPORT_CHANNEL][4];                                                      //64
    uint64_t  NANDID[DEVICE_MAX_SUPPORT_CHANNEL * DEVICE_MAX_SUPPORT_CE];                                     //512
    uint16_t  IBBperPl[DEVICE_MAX_SUPPORT_CHANNEL * DEVICE_MAX_SUPPORT_CE * DEVICE_MAX_SUPPORT_LUN][DEVICE_MAX_SUPPORT_PLANE];//2048
    uint8_t   Reserved2[144];                                                                                 //144 
    WiringFailEntry_t WiringFailEntry[DEVICE_MAX_SUPPORT_CHANNEL * DEVICE_MAX_SUPPORT_CE * DEVICE_MAX_SUPPORT_LUN * DEVICE_MAX_SUPPORT_PLANE];//16384

}tMF_RES_NAND_Diagnose;
// int (*a)[sizeof(tMF_RES_NAND_Diagnose)] = 1;
COMPILE_ASSERT(sizeof(tMF_RES_NAND_Diagnose) == 19448, "20984B only for NAND_Diagnose_t");

typedef struct  ATTR_PACKED
{
    IBBEntry_t IBBEntry[IBB_ENTRY_LOG_SIZE];
}tMF_RES_IBB_Table;
//int (*a)[sizeof(tMF_RES_NAND_Diagnose)] = 1;
COMPILE_ASSERT(sizeof(tMF_RES_IBB_Table) == 163840, "20984B only for IBBEntry_t");

typedef struct ATTR_PACKED
{
    uint8_t          cmd;
    uint8_t          subCmd;
    uint32_t         length;
    uint16_t         testPattern;
    uint16_t         waitTime;
} tMF_DRAM_SELFREFRESH_CMD_Hdr;
COMPILE_ASSERT(sizeof(tMF_DRAM_SELFREFRESH_CMD_Hdr) == 10, "tMF_DRAM_SELFREFRESH_CMD_Hdr size ERROR!");

typedef struct  ATTR_PACKED
{
    uint8_t   Nand_Chip_ID[8192];
}tMF_RES_NAND_CHIP_ID;
//int (*a)[sizeof(tMF_RES_NAND_Diagnose)] = 1;
COMPILE_ASSERT(sizeof(tMF_RES_NAND_CHIP_ID) == 8192, "8200B only for tMF_RES_NAND_CHIP_ID");
typedef struct ATTR_PACKED
{
    uint8_t          cmd;
    uint8_t          subCmd;
    uint32_t         length;
    uint8_t          reserved[2];
    union
    {
        uint32_t         modifyflag;
        struct
        {
            uint32_t firmwarename       :1;
            uint32_t modelname          :1;
            uint32_t serialnumber       :1;
            uint32_t pcieDID            :1;
            uint32_t pcieVID            :1;
            uint32_t pciesubsystemID    :1;
            uint32_t pciesubsystemVID   :1;
            uint32_t eui64              :1;
            uint32_t totalNVMeCapacity  :1;
            uint32_t thfbLBBlk          :1;
            uint32_t thLBBlk            :1;
            uint32_t limitWEcnt         :1;
            uint32_t hostIFspeed        :1;
            uint32_t numofPCIeLane      :1;
            uint32_t boardVariation     :1;
            uint32_t PCBSN              :1;
            uint32_t reserved           :16;
        }flag;
    };
    uint8_t          firmwarename[8];
    uint8_t          modelname[40];
    uint8_t          serialnumber[20];
    uint8_t          pcieDID[2];
    uint8_t          pcieVID[2];
    uint8_t          pciesubsystemID[2];
    uint8_t          pciesubsystemVID[2];
    uint8_t          eui64[8];
    uint8_t          totalNVMeCapacity[8];
    uint8_t          thfbLBBlk[2];        // the threshold of logical badblock when first boot
    uint8_t          thLBBlk[2];          // the threshold of logical badblock
    uint8_t          limitWEcnt[4];       // limit W/E count of TLC block
    uint8_t          hostIFspeed;         // host I/F speed
    uint8_t          numofPCIeLane;       // number of PCIe lanes
    uint8_t          boardVariation;
    uint8_t          PCBSN[32];
    uint8_t          rsvd[107];
    uint16_t         signature  :8;
    uint16_t         chksum     :8;
} tMF_WPI_CMD_Hdr;
COMPILE_ASSERT(sizeof(tMF_WPI_CMD_Hdr) == 256, "tMF_WPI_CMD_Hdr size ERROR!");

typedef struct ATTR_PACKED
{
    uint8_t         status;
    uint8_t         subStatus;
    uint32_t        length;
    uint32_t        errordata;
    uint32_t        expecteddata;
    uint32_t        erroraddr;
    uint32_t        offset;
} tMF_SNF_Diagnose_Hdr;
COMPILE_ASSERT(sizeof(tMF_SNF_Diagnose_Hdr) == 22, "tMF_SNF_Diagnose_Hdr size ERROR!");

typedef struct ATTR_PACKED
{
    uint16_t         doneCnt;
} tMF_EOL_Hdr;
COMPILE_ASSERT(sizeof(tMF_EOL_Hdr) == 2, "tMF_EOL_Hdr size ERROR!");
//---------------------------PBA format----------------------------------------
typedef union
{
    uint32_t all32;
    struct
    {
        uint32_t clst     : 2;  // Architecture name : cluster or Frag.
        uint32_t pageType : 2;
        uint32_t plane    : 1;
        uint32_t block    : 11;
        uint32_t wl       : 9;
        uint32_t ch       : 4;
        uint32_t ce       : 1;
        uint32_t lun      : 2;
    }b;
    struct
    {
        uint32_t clst     : 2;  // Architecture name : cluster or Frag.
        uint32_t pageType : 2;
        uint32_t plane    : 1;
        uint32_t block    : 11;
        uint32_t wl       : 8;
        uint32_t ch       : 4;
        uint32_t ce       : 2;
        uint32_t lun      : 2;
    }msb;
}MAFPba4B_t;
 COMPILE_ASSERT((sizeof(MAFPba4B_t) == 4), "MAF Fragment Pba shall be 4 Bytes size");
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
void MST_ServiceLoop(void);
#if ((AGING_MST_UART_ENABLE == TRUE) && (CHK_FW_TYPE(FW_AGING)))
extern uint8_t* respBuffer;
#endif

#if((_LOADER_NAME_  == LOADER_SBL)&&(CHK_FW_TYPE(FW_MAF)))
extern uint8_t* SBL_DramBuffer;
#endif