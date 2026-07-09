#pragma once
#include "Fio.h"
#include "AgInfoTypes.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "DramTest.h"
#include "Media.h"


// Public 
#define AGING_FAST_TEST                    FALSE
#define AGING_KIC_STYLE                    TRUE
#define AGING_TEST_ITEM_NUM                7

#if AGING_ERDT_EN
    #define AGING_RANDOM_BLK                TRUE
    #define AGING_PLST_SCAN_ERROR           FALSE
    #define AGING_LOOP_NAND_TIME            TRUE
    #define AGING_RELIABILITY               FALSE
    #define AGING_OPERATOR_TYPE             FALSE
    #define AGING_SCAN_KILLER               FALSE
    #define AGING_DWELL_CTRL                FALSE
    #define AGING_ECC_SCAN                  TRUE
#else
    #define AGING_RANDOM_BLK                FALSE // structure not support
    #define AGING_PLST_SCAN_ERROR           TRUE
    #define AGING_LOOP_NAND_TIME            FALSE
    #define AGING_RELIABILITY               FALSE
    #define AGING_OPERATOR_TYPE             TRUE
    #define AGING_SCAN_KILLER               FALSE
    #define AGING_DWELL_CTRL                FALSE
    #define AGING_ECC_SCAN                  FALSE//TRUE
#endif

#define AGING_UARTSWITCH_INIT                 0
#define AGING_UARTSWITCH_RECEIVE_UART_CMD     1
#define AGING_UARTSWITCH_ENTRANCE_AGING       2
#define AGING_UARTSWITCH_AGING_DONE           3

#define AGING_DONE_PASS_VALIDTAG            0xB0
#define AGING_DONE_FAIL_VALIDTAG            0xB1
#define AGING_EOL_VALIDTAG                  0xCC

// NOR 
#define AGING_USEDSECTOR_CNT                      (SFH_TESTBACKUPBUFFER_COUNT - 1)

// DRAM 
#define AGING_DRAM_32GB_END_ADDRESS               (0x1800000000)
#define AGING_DRAM_16GB_END_ADDRESS               (0x1400000000)
#define AGING_DRAM_8GB_END_ADDRESS                (0x1200000000)
#define AGING_DRAM_4GB_END_ADDRESS                (0x1100000000)
#define AGING_DRAM_PHYSICAL_START_ADDRESS         (0x10C0000000)

//AGING Nand Screening
#define AGING_TLC_MODE                      0
#define AGING_SLC_MODE                      1
#define SYSIN_AND_FTLTABLE_SBLK_COUNT       SI_SLC_RU_PER_PU
#if ((_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G) && (!(_NAND_TYPE_ == NAND_3DTLC_4PL)))
#define CE_PER_CHANNEL                      4
#define LUN_PER_CE                          4
#define PLANE_PER_LUN                       2
#else
#define CE_PER_CHANNEL                      2
#define LUN_PER_CE                          2
#define PLANE_PER_LUN                       4
#endif
#define GET_BAD_BLOCK_PANNE_TABLE_IDX(ch,ce,lun,plane)  ( (ch * CE_PER_CHANNEL * LUN_PER_CE * PLANE_PER_LUN) + (ce * LUN_PER_CE * PLANE_PER_LUN) + (lun * PLANE_PER_LUN) + plane )
#define AGING_BAD_BLOCK                     ( 0xFFFF )
#define AGING_ERR_HANDLE_MASK               (FIO_S_UNC_ERR|FIO_S_PROG_ERR|FIO_S_ERASE_ERR|FIO_S_OVER_LMT)

#define INITIAL_BAD_BLOCK                   0xFFFF
#define TLC_ERASE_ERROR_RETRYPASS           0x11
#define TLC_ERASE_ERROR_RETRYFAIL           0x12
#define TLC_PROGRAM_ERROR                   0x21
#define TLC_READ_ERROR_RETRYFAIL            0x35
#define TLC_READ_RETRY_PASS_BASE            0x40

#define SLC_ERASE_ERROR_RETRYPASS           0x8011
#define SLC_ERASE_ERROR_RETRYFAIL           0x8012
#define SLC_PROGRAM_ERROR                   0x8021
#define SLC_READ_ERROR_RETRYFAIL            0x8035
#define SLC_READ_RETRY_PASS_BASE            0x8040

#define AGING_SMALL_BLK_NUM                 25

#define AG_PU_RU_2_BYTEOFST(PU, RU)           ((PU * SI_MAX_RU_PER_PU * SI_MAX_PL_PER_RU + RU * SI_MAX_PL_PER_RU) >> 3)
#define AG_PU_RU_2_BITOFST(RU, PL)            ((RU * SI_MAX_PL_PER_RU + PL) & 0x7)
#define AG_GET_PU_RU_BMP(puId, ruId)          (GET_BITS(SYSINFO->d.PList2.all[AG_PU_RU_2_BYTEOFST(puId, ruId)], AG_PU_RU_2_BITOFST(ruId, (gNfInfo.numPlane-1)), AG_PU_RU_2_BITOFST(ruId, 0)))
#define AG_CLR_PU_RU_PL_BMP(puId, ruId, pl)   (BIT_CLR(SYSINFO->d.PList2.all[AG_PU_RU_2_BYTEOFST(puId, ruId)], BIT(AG_PU_RU_2_BITOFST(ruId, pl))))
#define AG_SET_PU_RU_PL_BMP(puId, ruId, pl)   (BIT_SET(SYSINFO->d.PList2.all[AG_PU_RU_2_BYTEOFST(puId, ruId)], BIT(AG_PU_RU_2_BITOFST(ruId, pl))))
#define AG_CHK_PU_RU_PL_VALID(puId, ruId, pl) (SYSINFO->d.PList2.all[AG_PU_RU_2_BYTEOFST(puId, ruId)] & BIT(AG_PU_RU_2_BITOFST(ruId, pl)))
#define AG_RU_2_BLOCK_IDX(puId, ruId, pl)     (ruId * SI_MAX_PU_PER_RU * SI_MAX_PL_PER_RU + puId * SI_MAX_PL_PER_RU + pl)
#define NORMAL_MODE_BUF_CHAOS                 300
#define ERASEFAILTIME_TABLE(D,PL)             (*(gEraseFailTimeBuf+(D*gNfInfo.numPlane)+PL))

//AGING LED
#define AGING_LED_FLAG                      0x4C
#define AGING_LED_ON                        DWTAG2HEX('L','D','O','N')
#define AGING_LED_OFF                       DWTAG2HEX('L','D','O','F')
#define AGING_LED_MODE_INIT                 DWTAG2HEX('I','N','I','T')
#define AGING_LED_MODE_PRETEST              DWTAG2HEX('P','T','S','T')
#define AGING_LED_MODE_END                  DWTAG2HEX('E','N','D','D')

#if AGING_KIC_STYLE
#define AGING_LED_CHAMBERRUN                DWTAG2HEX('C','M','B','R')
#define AGING_LED_SRAMSELFTEST              DWTAG2HEX('S','R','A','T')
#define AGING_LED_DRAMSELFTEST              DWTAG2HEX('D','R','A','T')
#define AGING_LED_SNFTEST                   DWTAG2HEX('S','N','F','T')
#define AGING_LED_NANDTEST                  DWTAG2HEX('N','A','N','T')
#define AGING_LED_UPDSCREENLOGFAIL          DWTAG2HEX('S','C','N','F')
#define AGING_LED_SELFTESTPASS              DWTAG2HEX('S','F','T','P')
#define AGING_LED_SELFTESTFAIL              DWTAG2HEX('S','F','T','F')
#endif

#define AGING_LED_CHAMBER                   TRUE

typedef enum
{
    AGING_STAGE_PRETEST,
    AGING_STAGE_RUNTIME,
    AGING_STAGE_CNT
}AGING_STAGE_t;

typedef enum
{
    AGING_STEP_PLP_Test,
    AGING_STEP_SRAM_Test,
    AGING_STEP_DRAM_Test,
    AGING_STEP_SNF_Test,
    AGING_STEP_NAND_Test,
    AGING_STEP_Err_Led_Manage
}AGING_STEP_t;

enum
{
    OPERATOR_TYPE_NORMAL,
    OPERATOR_TYPE_FIRST,
    OPERATOR_TYPE_LAST,
    OPERATOR_TYPE_MANUAL,
    //#if AGING_TSB_SUSPEND_METHOD == TRUE //kevin
    OPERATOR_TYPE_SUSPEND,
    //#endif
    #if AGING_ECC_SCAN == TRUE
    OPERATOR_TYPE_ECC,
    #endif
    // #if CO_SUPPORT_AIPR == TRUE
    // OPERATOR_TYPE_AIPR,
    // #endif
    OPERATOR_TYPE_CNT
};

enum
{
    AGING_LED_KIC_SRAM       = 1, // 1
    AGING_LED_KIC_DRAM       = 2, // 2
    AGING_LED_KIC_NOR        = 3, // 3
    AGING_LED_KIC_NAND       = 4, // 4
    AGING_LED_KIC_CNT
};


enum
{
    AGING_MODE_NORMAL=0,
    AGING_MODE_CONTINUTE,
    AGING_MODE_EWR_ONLY,
    AGING_MODE_RERUN,        // Aging rerun with power on/off
    AGING_MODE_RERUN_F,      // Aging rerun with specific fail
    AGING_MODE_CNT
};
//define AGING_Error_Code
typedef enum
{
     ERR_NO_ERROR                   =   0x00,        // 0-0  PASS
     ERR_SCAN_DEFECT                =   0x11,        // 1-1  Build Defect Fail
     ERR_FLASH_ID                   =   0x12,        // 1-2  NAND FLASHID Fail
     ERR_SOC_TYPE                   =   0x14,        // 1-4  SOC TYPE ERROR
     ERR_ERASE_FAILED               =   0x21,        // 2-1  Erase related errors
     ERR_WRITE_FAILED               =   0x22,        // 2-2  Write related errors
     ERR_READ_FAILED                =   0x31,        // 3-1  Read related errors
     ERR_READ_EEPROM_FAILED         =   0x32,        // 3-2  Read related errors
     ERR_CHECKSUM_INVALID           =   0x33,        // 3-3  Read related errors
     ERR_BF2_ERROR                  =   0x34,        // 3-4  BF2 error
     ERR_SYSINFO_CRC_FAIL           =   0x36,        // 3-6  SysInfo CRC check errors
     ERR_AIPR_READ_DISTURB          =   0x42,        // 4-2  Read disturb with AIPR
     ERR_FINALSTAGE_ERROR           =   0x44,        // 4-4
     ERR_UNKNOWN_ERROR              =   0x51,        // 5-1
     ERR_AGING_SETTING_ERROR        =   0x52,        // 5-2
     ERR_MEMORY_ERROR               =   0x53,        // 5-3
     ERR_INITIAL_E2_FAIL            =   0x54,        // 5-4
     ERR_DEFECT_ERROR               =   0x55,        // 5-5 (Plist too many)
     ERR_1st_PF_ECC_OK              =   0x61,        // 6-1
     ERR_2nd_PF_ECC_OK              =   0x62,        // 6-2
     ERR_MAX_RERUN                  =   0x71,        // 7-1  MAX RERUN FAIL
     ERR_PLIST1_FAIL                =   0x72,        // 7-2  SCAN_DEFECT_FAIL
     ERR_DRAM_HT_FAIL               =   0x73,        // 7-3  DRAM_HT_FAIL
     ERR_WAIT_HT_FAIL               =   0x74,        // 7-4  DRAM_HT_FAIL
     ERR_DATA_LOSS_FAIL             =   0x75,        // 7-5  DATA_LOSS_FAIL
     ERR_DRAM_BOUNDARY_FAIL         =   0x76,        // 7-6  DRAM_BOUNDARY_FAIL
     ERR_DEFECT_BY_CH               =   0x81,        // 8-1 (Plist2 too many)
     ERR_PLP_FAIL                   =   0x82,        // 8-2  PLP Fail
     ERR_PC_CNT_FAIL                =   0x83,        // 8-3  PC Cnt != PD Cnt
     ERR_AUX_COMPARE_FAIL           =   0x84,        // 8-4  Aux compare fail
     ERR_DRAM_FAIL                  =   0x92,        // 9-2  DRAM Fail
     ERR_SUPBLK_FAIL                =   0x93,        // 9-3  Supper Blk Fail
     ERR_DATACOMPARE_FAIL           =   0x94,        // 9-4  Data Compare Fail
     ERR_DRAMCAL_FAIL               =   0x95,        // 9-5  DRAMCAL Fail
     ERR_DRAMALL_FAIL               =   0x96,        // 9-6  DRAMALL Fail
     ERR_ORISUPBLK_FAIL             =   0x97,        // 9-7  ORISUPBLK Fail
     ERR_SIDATA_FAIL                =   0x98,        // 9-8  SIDATA Fail
     ERR_DRAMDLL_OVLM               =   0x99,        // 9-9  DRAMDLL OverRange
     ERR_NO_EXE                     =   0xFF,
     ERR_NULL                       =   0x7FFFFFFF
}AgError_t;
typedef enum
{
    STATE_ERASE_FAIL                =   0xAA,
    STATE_ERASE_PASS                =   0xAB,
    STATE_WRITE_FAIL                =   0xBB,
    STATE_WRITE_PASS                =   0xBC,
    STATE_READ_FAIL                 =   0xCC,
    STATE_READ_PASS                 =   0xCD,
    STATE_NULL                      =   0x7FFFFFFF
}AgState_t;
typedef struct
{
    AgError_t       ErrorCode;
    AgState_t       State;
    uint32_t        TotalDefectCnt;
    uint32_t        LoopTime;
    uint16_t        CurrLoopCnt;
    uint16_t        TotalLoopWrite;
    uint16_t        TotalLoopRead;
    uint16_t        TotalLoopErase;
    uint16_t        LogBlock;
    uint16_t        LogBlockIdx;
    uint16_t        MinFreeIdx;
    uint8_t         ReRunCnt;
    uint8_t         PlstUpd;
}AgInfo_t;                           // 32B
COMPILE_ASSERT((sizeof(AgInfo_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct
{
    uint32_t        Total;
    AgDfCnt_t       Detail;
}AgLoopDf_t;                           // 12B
COMPILE_ASSERT((sizeof(AgLoopDf_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct
{
    AGING_STAGE_t   Stage;         // 4B
    AGING_STEP_t    Step;          // 4B
    AgInfo_t        Info;          // 32B
    AgLoopDf_t      LoopDf;        // 12B
    uint32_t        Tick;          // 4B
    uint32_t        WaitDone;      // 4B
  //uint8_t         rsvd[1];       // 1B
}AgingMgr_t;
COMPILE_ASSERT((sizeof(AgingMgr_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct
{
    volatile uint32_t  Flag;
             uint32_t  Mode;
             uint32_t  ErrHiLo;
             uint32_t  ErrLoop;
}AgLedMgr_t;                           // 16B
COMPILE_ASSERT((sizeof(AgLedMgr_t) & 0x3) == 0, "please align to 4 bytes!");

typedef struct
{
    uint16_t block;
    uint8_t  die;
    uint8_t  plane;
}AgReErase_t;
COMPILE_ASSERT(sizeof(AgReErase_t) == 4, "please align to 4 bytes!");

typedef struct
{
    uint32_t agResult;
    uint32_t eolDoneCnt;
    uint32_t validtag;
    uint32_t oneTimeInitStepTime1;
    uint32_t oneTimeInitStepTime2;
}AgNorData_t;
COMPILE_ASSERT(sizeof(AgNorData_t) == 20, "please align to 4 bytes!");
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define AGING_GET_PBLK(BLK, PN)         ((BLK << gNfInfo.bitsPlane) + PN)

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern AgingMgr_t    gAgingMgr;
extern AgLedMgr_t    gAgingLedMgr;
extern uint8_t       gKIC_SelftestLEDRUN;
extern uint8_t       gKIC_SelftestpassLEDFlag;
extern uint32_t      gCurrAgingPeriodicTick;
extern AgNorData_t   gAgNorData;


//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------

void     Aging_Util_NfifGetting(void);
void     Aging_Led_Timer(uint32_t* tick);
void     Aging_TimerHandlerPeriodic(void);
void     Aging_Timer1sIrqHandler(void);

void     Aging_OneTimeInit(InitBootMode_t initMode);
void     Aging_Entrance(uint32_t waitTime, uint32_t doneTag);
void     Aging_ReadNorData(void);
Error_t Dram_AgingNewTest(uint32_t ddrSize, AgingDramTestStep_t step, uint32_t patternSet, uint8_t *pBurstPattern,tScreening_Parameter_DramErrorLog_Hdr *agingDramScreeningErrorInfo,AgingDramActionStepAction_t selfRefreshAction,int32_t temperature);

