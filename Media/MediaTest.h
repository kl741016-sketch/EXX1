// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//
//! @file MediaTest.h
//! @brief Media Test Header file.
//!
//=============================================================================
#pragma once

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalDsm.h"
#include "Media.h"
#include "MediaUtil.h"
#if(LOADER == DISABLE)
#include "NvmeSRSVendorCmd.h"
#endif

//-----------------------------------------------------------------------------
//  Constant definitions:
//-----------------------------------------------------------------------------
#define MEDIA_TEST_TIMEOUT                                 (10*1000000)  ///< 10 second
#define MEDIA_FW_INFO_DUMP_CMD_TIMEOUT                     (10*1000000)  ///< 10 second
#define MEDIA_FW_INFO_DUMP_TIMEOUT                         (400*1000000) ///< 400 second
#define MEDIA_FW_PERFORMANCE_RECORDER_NUM                  (200)         ///< 200

#define ReadLevelG_COL 42
#define ReadLevel_COL  21
#define ReadLevel_MaxCnt (ReadLevel_COL*6+ReadLevelG_COL) ///readlevel; A~F:6*21; G:1*42; maxCnt=6*21+42=168
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define GET_GP_FROM_CMD(CMD)                              (((CMD) >> 4) & 0xF)
#define GET_OP_FROM_CMD(CMD)                              ((CMD) & 0x3)
#define GET_PLANE_FROM_CMD(CMD)                           (1 << ((CMD >> 2) & 0x3))

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief FCL Test Commands Opration Code definition.
typedef enum
{
    cMediaFclTestSingleAccess = 0x0,                              ///< Singe access
    cMediaFclTestMultipleAccessOneByOne,                          ///< Multiple access one by one
    cMediaFclTestMultipleAccess,                                  ///< Multiple access at the same time
    cMediaFclTestConfigure,                                       ///< Configure
    cMediaFclTestRandomRead,                                      ///< Random Read
    cMediaFclTestGetFeature,                                      ///< Get Feature
    cMediaFclTestSetFeature,                                      ///< Set Feature
    //Add other FCL test commands here
    cMediaFclTestCmdShiftRead=0x8,                                ///< Cmd Shift Read
    cMediaFclTestCmdHsbRetryRead,
    cMediaFclTestCmdFsbRetryRead,
    cMediaFclTestCmdVthRetryRead,
    cMediaFclTestCmdVthSimpleAnalysis,
    cMediaFclTestCmdBlockDiagnosis,
    cMediaFclTestCmdColumnDiagnosis
} FclTestCmdOpCode_t;

///@brief Suspend Type
typedef enum
{
    cMediaFclTestReadSuspendErase = 0,         // Read operation suspend erase operation
    cMediaFclTestReadSuspendProgram,           // Read operation suspend program operation
    cMediaFclTestProgramSuspendErase,          // Program opeartion suspend erase operation
    cMediaFclTestSuspendEnd
} FclSuspendType;

/// @brief FCL Test Sub Commands Opration Code definition.
typedef enum
{
    cMediaFclTestRead,                                            ///< READ operation
    cMediaFclTestWrite,                                           ///< WRITE opreation
    cMediaFclTestErase,                                           ///< ERASE opreation
    cMediaFclTestReadDataOut,                                     ///< READ DATA OUT operation
    cMediaFclTestRetryRead = 5,                                   ///< Retry Read
    cMediaFclTestNandResponse = 7                                 ///< Command Response
} FclTestSubCmdCode_t;

/// @brief FTL Test Commands Opration Code definition.
typedef enum
{
    cMediaFtlPerfMode,                               ///< ftl performance mode setting
    cMediaFtlDump,                                   ///< ftl dump
} FtlTestCmdOpCode_t;

typedef enum
{
    cMediaFtlErase,                                  ///< ftl erase disk
    cMediaFtlScanDefect,                             ///< ftl scan defect block
    cMediaFtlClearDefect,                            ///< ftl clear defect lut
    cMediaFtlL2p,                                    ///< ftl clear l2p
}FtlDiskOpCode_t;

typedef enum
{
    cMediaFtlWritePerf,                              ///< process write performance
    cMediaFtlReadPerf,                               ///< process read performance
    cMediaFtlSLCPerf,                                ///< process SLC performance
}FtlPerfOpCode_t;

typedef enum
{
    cMediaFtlDumpCmd,                                ///< dump ftl command context
    cMediaFtlDumpDefect,                              ///< dump ftl defect lut
    cMediaFtlDumpL2p,                                ///< dump mapping lut
    cMediaFtlDumpDerived,                            ///< dump Derived information
}FtlDumpOpCode_t;

/// @brief FTL Test Commands Opration Code definition.
typedef enum
{
    cMediaNandCharCmdStart= 0x100                                     ///< Singe access

    //Add other FCL test commands here
} NandCharCmdOpCode_t;

/// @brief Media Info Dump Type
typedef enum
{
    cMediaInfoFtlDump          = BIT(0),           ///< Bds Dump Reg
    cMediaInfoFclDump          = BIT(1),            ///< Bds Dump Bus Monitor
    cMediaInfoTaaQueueDump     = BIT(2),            ///< Bds Dump Bus Monitor
    cMediaInfoFlcInfoDump      = BIT(3)            ///< Bds Dump Bus Monitor
} MediaInfoDumpType_t;
/// @brief Media Test Command Attribute.
typedef union
{
    uint32_t dw;
    struct
    {
        uint32_t xlcMode                                  : 1; ///< [    0] XLC mode (0:non-SLC mode, 1:SLC mode)
        NandCmdMode_t nandCmdMode                         : 3; ///< [ 3: 1] NAND commmand mode(0:Normal, 1:Long mode, 2:Page buffer to Host, 3: Cell to Page buffer, etc...)
        uint32_t enDisableDataCompare                     : 1; ///< [    4] Enable/Disable Data compare during Read operation (0:Disable, 1:Enable)
        uint32_t disableFillBuffer                        : 1; ///< [    5] Disable Filling Data to Buffer
        uint32_t notiQueueEnable                          : 1; ///< [    6] 0: Not use Notification Queue, 1: Use Notification Queue
        uint32_t eccScanEnable                            : 1; ///< [    7] 0: No Ecc Scan, 1: Ecc Scan
        uint32_t skipWaitComplete                         : 1; ///< [    8] Skip wait cmd complete
        uint32_t suspendEnable                            : 1; ///< [    9]
        uint32_t dumpEnable                               : 1; ///< [   10]
        uint32_t srsEnable                                : 1; ///< [   11] whether the Cmd is SRS Cmd , 0 : no , 1 : yes
        uint32_t fsbDlaEnable                             : 1; ///< [   12] whether FSB w/ DLA, 0 : no , 1 : yes
        uint32_t llrNum                                   : 2; ///< [14:13] LLR Table Number
        uint32_t dumpAllInfo                              : 1; ///< [   15] Block diagnosis wl operation set
        uint32_t Sb_Dump                                  : 1; ///< [   16] Dump Sb data
        uint32_t DiagOPMode                               : 1; ///< [   17] Manual mode:0 / Descriptor Mode: 1
        uint32_t resetBit                                 : 1; ///< [   18] Block Diagnosis reset data
        uint32_t debugMode                                : 1; ///< [   19] log print
        uint32_t MMH                                      : 1; ///< [   20] MMH
        uint32_t plBmp                                    : 4; ///< [24:21] plane bit map
        uint32_t raidEnable                               : 1; ///< [   25] RAID enable
        uint32_t RSVD0_DW0                                : 6; ///< [31:26] Reserved for the future
    } bits;
} FclTestCmdAttribute_t;

/// @brief FCL Test Command structure.
typedef union ATTR_PACKED
{
    uint32_t dw[8];
    struct
    {
        // dw 0
        uint32_t cmd                                      :8;  ///< [ 7: 0] Command
        uint32_t planes                                   :3;  ///< [10: 8] # of Plane to operate
        uint32_t channel                                  :5;  ///< [15:11] Channel
        uint32_t ce                                       :4;  ///< [29:16] CE
        uint32_t lun                                      :4;  ///< [23:20] LUN
        uint32_t subPage                                  :4;  ///< [27:24] SubPage in an WL
        uint32_t chainType                                :2;  ///< [29:28] Chain Type
        uint32_t auFormat                                 :2;  ///< [30:31]

        // dw 1
        uint32_t wl                                       :16; ///< [15: 0] Wordline(WL) in a Block
        uint32_t plane                                    :3;  ///< [18:16] Plane in a LUN
        uint32_t block                                    :13; ///< [31:19] Block in a Plane
        // dw 2
        uint32_t xferCnt                                  :16; ///< [15: 0] Transfer unit (AU/Block count or bytes)
        uint32_t startOffset                              :16; ///< [31:16] Start offset (AU/Block or bytes)
        // dw 3
        FclTestCmdAttribute_t attribute;                       ///< [31: 0] Attribute
        // dw 4
        union
        {
            struct
            {
                uint32_t index                            :16; ///< [15: 0] index
                uint32_t value                            :16; ///< [31:16] value
            } b0;

            MediaRaidInfo_t raidInfo;                          ///< RAID command configuration
        } u;
        // dw 5
        uint32_t bufferAddress;                                ///< [31: 0] Buffer address
        // dw 6
        uint32_t cmdshiftRd;                                   ///< [31: 0] cmd shift Read value
        // dw 7
        uint32_t hostBuffer;                                   ///< [31: 0] host prp buffer
        // dw 8
        uint32_t dacVal;                                       ///< [31: 0] Column Diagnosis Specific Voltage

    } field;
} FclTestCmd_t;

/// @brief FTL Test Command structure.
typedef union
{
    uint32_t dw[6];
    struct
    {
        /* data */
    } field;

} FtlTestCmd_t;

/// @brief Nand Characterization Test Command structure.
typedef union
{
    uint32_t dw[6];
    struct
    {
        /* data */
    } field;
} NandCharCmd_t;

typedef struct
{
    uint32_t blockPlaneOffset;  ///< current supper block Plane Offset
    uint32_t blockCnt;          ///< current supper block count
    uint32_t page;              ///< current page num
    uint32_t blockPlane;        ///< current block num
    uint32_t lun;               ///< current lun  num
    uint32_t ce;                ///< current ce num
    uint32_t channel;           ///< current channel num
} DescEntryPara_t;

typedef enum
{
    SRSCmdDisnable = 0x00,
    SRSCmdEnable   = 0x01,
} SRSCmdEnable_t;

typedef struct ATTR_PACKED
{
    uint8_t ch_F;
    uint8_t ch_S;
    uint8_t ch_B;
    uint8_t pass;
    uint8_t rsvd0;
    uint16_t fbc;
    uint8_t llrNum;
    uint32_t data[1024];
} SbCompInfo_t;
COMPILE_ASSERT(sizeof(SbCompInfo_t) == (4104), "SbCompInfo_t size shall be (4104) bytes");

typedef struct
{
    /// dw0
    uint8_t cmdType;
    uint8_t cmdSts ;
    union
    {
        uint8_t die;
        struct
        {
            uint8_t channel     : 4;
            uint8_t ce          : 2;
            uint8_t lun         : 2;
        };
    } b;
    uint8_t rsvd;
    /// dw1
    uint32_t paaAddr;

} NandCmdResponse_t;
COMPILE_ASSERT(sizeof(NandCmdResponse_t) == (8), "NandCmdResponse_t size shall be (8) bytes");

typedef struct
{
    uint32_t dataBuf[9][1146*4];

} SoftBitDump_t;
COMPILE_ASSERT(sizeof(SoftBitDump_t) == (18336*9), "SoftBitDump_t size shall be (165024) bytes");

#if (LOADER == DISABLE)
extern NandCmdResponse_t gNandCmdResponse;
extern uint32_t *mediaDiagnosisBuffAddr;
#endif
//-----------------------------------------------------------------------------
//  Extern data & function proto-type definitions
//-----------------------------------------------------------------------------

void AplNfif_DumpInfo(void);
void Media_TestThrough(void);
void Media_TestThrough_Erase(uint32_t channelCount, uint32_t ceCount, uint32_t lunCount, uint32_t blockCout);
void Media_EccScanDump(FclTestCmd_t* pFclTestCmd);
void Media_FctPowerCreditTest(FclTestCmd_t *pFclTestCmd);

//-----------------------------------------------------------------------------
/**
    @brief Media process the FCL test command

    @param[in]  pFtlTestCmd         the pointer point to the FC. test command which
                                    is still reside in the IPC queue

    @return     Error Code
**/
//-----------------------------------------------------------------------------
Error_t MediaTest_ProcessFclTestCmd(FclTestCmd_t* pFclTestCmd);

//-----------------------------------------------------------------------------
/**
    @brief Media process Nand Block diagnosis

    @param[in]  pFtlTestCmd         the pointer point to the FC. test command which
                                    is still reside in the IPC queue

    @return     Error Code
**/
//-----------------------------------------------------------------------------
Error_t MediaTest_DirectMode_DistributionRead(FclTestCmd_t* pFclTestCmd);

//-----------------------------------------------------------------------------
/**
    @brief Media process Nand Column diagnosis

    @param[in]  pFtlTestCmd         the pointer point to the FC. test command which
                                    is still reside in the IPC queue

    @return     Error Code
**/
//-----------------------------------------------------------------------------
Error_t MediaTest_DirectMode_ColumnDiagnosis(FclTestCmd_t* pFclTestCmd);

//-----------------------------------------------------------------------------
/**
    @brief The TLC mode test cases for FCL part on HW platform

    @param[in]  ch                           Channel ID
    @param[in]  writeBufAddr                 Buffer address used for test write
    @param[in]  readBufAddr                  Buffer address used for test read
    @param[in]  bSinglePlane                 Single plane or multi plane operation
    @param[in]  bDataCompare                 Whether data compare bewteen write data and read data

    @return     Error code
**/
//-----------------------------------------------------------------------------
Error_t Media_FclSingleTlcEprTestCase(uint32_t ch, uint32_t ce, uint32_t writeBufAddr, uint32_t readBufAddr, bool bSinglePlane, bool bDataCompare);

//-----------------------------------------------------------------------------
/**
    @brief The TLC mode test cases for FCL part for having edged page type tlc block

    @param[in]  ch                           Channel ID
    @param[in]  writeBufAddr                 Buffer address used for test write
    @param[in]  readBufAddr                  Buffer address used for test read
    @param[in]  bSinglePlane                 Single plane or multi plane operation
    @param[in]  bDataCompare                 Whether data compare bewteen write data and read data

    @return     Error code
**/
//-----------------------------------------------------------------------------
Error_t Media_FclSingleTlcEprTestCaseEdgedPage(uint32_t ch, uint32_t ce, uint32_t writeBufAddr, uint32_t readBufAddr, bool bSinglePlane, bool bDataCompare);

//-----------------------------------------------------------------------------
/**
    @brief The IWL test cases for FCL part for having edged page type tlc block

    @param[in]  ch                           Channel ID
    @param[in]  writeBufAddr                 Buffer address used for test write
    @param[in]  readBufAddr                  Buffer address used for test read
    @param[in]  bSlcMode                     Is Slc operation
    @param[in]  bDataCompare                 Whether data compare bewteen write data and read data

    @return     Error code
**/
//-----------------------------------------------------------------------------
Error_t Media_FclSingleEprTestCaseEdgedPageForIwl(uint32_t ch, uint32_t ce, uint32_t writeBufAddr, uint32_t readBufAddr, bool bSlcMode, bool bDataCompare);
//-----------------------------------------------------------------------------
/**
    @brief The DSM abort request/completion queue test case on HW platform

    @param[in] bTestEnable              Enable or Disable this test case
    @param[in]  ch                      Channel ID
    @param[in] writeBuffer              The write buffer address for the test case
    @param[in] enableArq                Enable or disable abort request queue
    @param[in] bmAbortType              The type of abort bitmap

    @return     Error code
**/
//-----------------------------------------------------------------------------
Error_t Media_DsmAbortTestCase(bool bTestEnable, uint32_t ch, uint32_t writeBuffer, bool enableArq, DsmAbortbitmapType_t bmAbortType);

//-----------------------------------------------------------------------------
/**
    @brief The FCT Soft Reset feature test case on HW platform

    @param[in] operation            data operation
                                    - 0:erase
                                    - 1:write
                                    - 2:erase

    @return    none
**/
//-----------------------------------------------------------------------------
void Media_FctSoftResetTest(uint32_t operation);

//-----------------------------------------------------------------------------
/**
    @brief Media process Nand diagnosis Descriptor Mode Function

    @param[in]  pFtlTestCmd         the pointer point to the FC. test command which
                                    is still reside in the IPC queue

    @return    none
**/
//-----------------------------------------------------------------------------
void Media_EnterDiagModeEntry(FclTestCmd_t *pFclTestCmd);
void Media_PreDis(FclTestCmd_t *pFclTestCmd);
void DisToggleA(FclTestCmd_t* pFclTestCmd);
void DisToggleB(FclTestCmd_t* pFclTestCmd);
void Media_ResetPreCondition(FclTestCmd_t *pFclTestCmd);
void Media_MdaAesDecryptionTest(uint32_t nsid, uint32_t lba, uint32_t stream);

#if 0
//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Configure the nand interface speed.

    @param[in|out] ifSpeed         NAND interface speed
                                   4:200MT/s
                                   5:266MT/s
                                   6:333MT/s
                                   7:400MT/s
                                   8:533MT/s
                                   9:666MT/s
                                   10:800MT/s
                                   11:1066MT/s
                                   12:1200MT/s
                                   13:1600MT/s
                                   others:200MT/s
    @return None
**/
//-----------------------------------------------------------------------------
void Media_ConfigureNandPackage(uint32_t ifSpeed);
#endif
