
/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

#pragma once
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define ShortDSTTimems    2000 //1600    // Short Device Self-test Time
#define ExtenDSTTimems   60000 //5000 //4600    // Extended Device Self-test Time (EDSTT):
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    uint32_t STC:4;           ///< Self-test Code (DW10 bits[03:00])
    uint32_t reserved10:28;   ///< reserved (DW10 bits[31:4])

    uint32_t reserved11[5]; ///< DW15..11

} NvmeAdminSelfTestCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminSelfTestCommand_t) == 64, "NVMe command size shall be 64");

typedef enum
{
    cDST_SHORT    = 1,
    cDST_EXTENDED = 2,
    cDST_ABORT    = 0x0F,
} Self_test_Code_t;

enum
{
    cDST_INIT                       = 0x0,
    cDST_SHORT_RAM_CHECK            = 0x1,
    cDST_SHORT_SMART_CHECK,
    cDST_SHORT_PLP_CAP_TEST,
    cDST_SHORT_METADATA_VALIDATION,
    cDST_SHORT_NVM_INTEGRITY,
    cDST_EXTEN_DATA_INTEGRITY,
    cDST_EXTEN_MEDIA_CHECK,
    cDST_EXTEN_DRIVE_LIFE,
    cDST_EXTEN_SMART_CHECK,
    cDST_DONE                       = 0xFF
};

typedef enum
{
    cDSTCompleted           = 0,  // Operation completed without error
    cDSTAbort               = 1,  // Operation was aborted by a Device Self-test command
    cDSTAbortReset          = 2,  // Operation was aborted by a Controller Level Reset
    cDSTAbortNamespace      = 3,  // Operation was aborted due to a removal of a namespace from the namespace inventory
    cDSTAbortFormat         = 4,  // Operation was aborted due to the processing of a Format NVM command
    cDSTFatalErr            = 5,  // A fatal error or unknown test error occurred while the controller was executing the device self-test operation and the operation did not complete
    cDSTCompletedFail       = 6,  // Operation completed with a segment that failed and the segment that failed is not known
    cDSTCompletedSegmentNum = 7,  // Operation completed with one or more failed segments and the first segment that failed is indicated in the Segment Number field
    cDSTAbortUnknown        = 8,
    cDSTAbortSanitize       = 9,
    cDSTEntryNotUsed        = 0x0F,  //Entry not used
} Self_test_Result_t;
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern uint32_t    gDeviceSelfTest;
//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
void NvmeDeviceSelfTestInit(void);
void DST_ProcessCenter(void);
void DST_Completion(uint8_t Result);
void DST_callback(IpcAdminStatusEntry_t* pHcmdMsg);
