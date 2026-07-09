//-----------------------------------------------------------------------------
//
// Copyright (c) 2020 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file TSB_3D_TLC.c
//! @brief Source file for Toshiba 3D TLC.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "Media.h"
#include "Fcl.h"
#include "FclLibFlc.h"
#include "FclLibDsm.h"
#include "NandPkgDescTemp.h"
#include "TSB_RRT.h"
#include "NandPkg.h"
#include "SharedVarsSoc.h"
#include "Fio.h"
#include "MediaSsdMgr.h"
#include "Cache.h"

#if ((MEDIA_READRETRY == TRUE))
#include "ReadRetry.h"
#endif
#if (LOADER == DISABLE)
#include "reclainUnitManager.h"
#include "Ftl.h"
#include "SysInfo.h"
#endif

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
#define PLSS0_LSB                                                        (0)
#define PLSS1_LSB                                                        (2)
#define PLSS2_LSB                                                        (4)
#define PLSS3_LSB                                                        (6)

// Use the prefix command as the plss
const uint32_t cTsbTlcPlss = (NAND_PREFIX_BYTE2 << PLSS2_LSB) | (NAND_PREFIX_BYTE1 << PLSS1_LSB) | NAND_PREFIX_BYTE0;

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NAND Operation Micro Sequence type
typedef enum
{
    cMsBusyCheck,
    cMsReset,
    cMsAseDevRst,
    cMsPowerOnReset,
    cMsAseLunRst,
    cMsAseVolLunSel,
    cMsZqCalibration,
    cMsReadId,
    cMsSetFeatureDdr,
    cMsSetFeatureDdrByLUN,
    cMsGetFeatureDdr,
    cMsGetFeatureDdrByLUN,
    cMsDccTrainingPageRegRead,
    cMsLunReadDqTraining,
    cMsLunWriteDqTrainingDataWrite,
    cMsLunWriteDqTrainingDataRead,
    cMsIFDccTrainingDataWrite,
    cMsIFDccTrainingDataRead,
    cMsRegWrite,
    cMsSpTlcCellRead,
    cMsSpSlcCellRead,
    cMsSpSlcRead,
    cMsSpTlcRead,
    cMsRegRead,
    cMsIprRead,
    cMsIprFastRead,
    cMsMpSlcRead,
    cMsMpTlcRead,
    cMsSpElsRead,
    cMsIprElsRead,
    cMsReadRetryTlcOneDesc,
    cMsReadRetrySlcOneDesc,
    cMsSpSlcWrite,
    cMsSpTlcWrite,
    cMsMpSlcWrite,
    cMsMpTlcWrite,
    cMsSpTlcWriteWithPsEnable,
    cMsMpTlcWriteWithPsEnable,
    cMsSpElsWrite,
    cMsMpElsWrite,
    cMsSpSlcErase,
    cMsSpTlcErase,
    cMsMpSlcErase,
    cMsMpTlcErase,
    cMsSpTlcEraseWithEsEnable,
    cMsMpTlcEraseWithEsEnable,
    cMsSpSlcEraseWithEsEnable,
    cMsMpSlcEraseWithEsEnable,
    cMsProgramSuspendLun0,
    cMsProgramSuspendLun1,
    cMsProgramSuspendLun2,
    cMsProgramSuspendLun3,
    cMsProgramResumeLun0,
    cMsProgramResumeLun1,
    cMsProgramResumeLun2,
    cMsProgramResumeLun3,
    cMsEraseSuspend,
    cMsSpSlcEraseResume,
    cMsMpSlcEraseResume,
    cMsSpTlcEraseResume,
    cMsMpTlcEraseResume,
    cMsNoBusySetFeatureByLUN,
    cMsReadRetryTlcSSR,
    cMsReadRetryDlaTlcOneDesc,
    cMsBadBlock_Check_Pre,
    cMsBadBlock_Check,
    cMsDisRead_Mode_Entry,
    cMsDisRead_PreDis,
    cMsDisRead_DisToggleA,
    cMsDisRead_DisToggleB,
    cMsDisRead_DisToggleA_SLC,
    cMsDisRead_DisToggleB_SLC,
    cMsTempRead7C,
    cMsMax
} NandOpMsType_t;

/// @brief NAND Micro Sequence table
typedef struct
{
    NandOpMsType_t type;                                    ///< NAND Micro Sequence operation type
    uint32_t msPtr;                                         ///< Micro Sequence pointer in operation memory
} NandMicroSeqTbl_t;

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
//#define MSP_SLC_PRG_FOR_ERR_HANDLE 122 //single page/SLC program
static const NandMicroSeqTbl_t gMicroSeqTbl[] =
{
    //micro sequence type   pointer
    {cMsBusyCheck,                   USEQ_OP_C_MS_BUSY_CHECK},
    {cMsReset,                       USEQ_OP_C_MS_RESET},
    {cMsAseDevRst,                   USEQ_OP_C_MS_ASE_DEV_RST},
    {cMsPowerOnReset,                USEQ_OP_C_MS_POWER_ON_RESET},
    {cMsAseLunRst,                   USEQ_OP_C_MS_ASE_LUN_RST},
    {cMsAseVolLunSel,                USEQ_OP_C_MS_ASE_VOL_LUN_SEL},
    {cMsZqCalibration,               USEQ_OP_C_MS_ZQ_CALIBRATION},
    {cMsReadId,                      USEQ_OP_C_MS_READ_ID},
    {cMsSetFeatureDdr,               USEQ_OP_C_MS_SET_FEATURE_DDR},
    {cMsSetFeatureDdrByLUN,          USEQ_OP_C_MS_SET_FEATURE_DDR_BY_LUN},
    {cMsGetFeatureDdr,               USEQ_OP_C_MS_GET_FEATURE_DDR},
    {cMsGetFeatureDdrByLUN,          USEQ_OP_C_MS_GET_FEATURE_DDR_BY_LUN},
    {cMsDccTrainingPageRegRead,      USEQ_OP_C_MS_DCC_TRAINING_PAGE_REG_READ},
    {cMsLunReadDqTraining,           USEQ_OP_C_MS_LUN_READ_DQ_TRAINING},
    {cMsLunWriteDqTrainingDataWrite, USEQ_OP_C_MS_LUN_WRITE_DQ_TRAINING_DATA_WRITE},
    {cMsLunWriteDqTrainingDataRead,  USEQ_OP_C_MS_LUN_WRITE_DQ_TRAINING_DATA_READ},
    {cMsIFDccTrainingDataWrite,      USEQ_OP_C_MS_IFDCC_TRAINING_DATA_WRITE},
    {cMsIFDccTrainingDataRead,       USEQ_OP_C_MS_IFDCC_TRAINING_DATA_READ},
    {cMsRegWrite,                    USEQ_OP_C_MS_REG_WRITE},
    {cMsSpTlcCellRead,               USEQ_OP_C_MS_SP_TLC_CELL_READ},
    {cMsSpSlcCellRead,               USEQ_OP_C_MS_SP_SLC_CELL_READ},
    {cMsSpSlcRead,                   USEQ_OP_C_MS_SP_SLC_READ},
    {cMsSpTlcRead,                   USEQ_OP_C_MS_SP_TLC_READ},
    {cMsRegRead,                     USEQ_OP_C_MS_REG_READ},
    {cMsIprRead,                     USEQ_OP_C_MS_IPR_READ},
    {cMsIprFastRead,                 USEQ_OP_C_MS_IPR_FAST_READ},
    {cMsMpSlcRead,                   USEQ_OP_C_MS_MP_SLC_READ},
    {cMsMpTlcRead,                   USEQ_OP_C_MS_MP_TLC_READ},
    {cMsSpElsRead,                   USEQ_OP_C_MS_SP_ELS_READ},
    {cMsIprElsRead,                  USEQ_OP_C_MS_IPR_ELS_READ},
    {cMsReadRetryTlcOneDesc,         USEQ_OP_C_MS_READ_RETRY_TLC_ONE_DESC},
    {cMsReadRetrySlcOneDesc,         USEQ_OP_C_MS_READ_RETRY_SLC_ONE_DESC},
    {cMsSpSlcWrite,                  USEQ_OP_C_MS_SP_SLC_WRITE},
    {cMsSpTlcWrite,                  USEQ_OP_C_MS_SP_TLC_WRITE},
    {cMsMpSlcWrite,                  USEQ_OP_C_MS_MP_SLC_WRITE},
    {cMsMpTlcWrite,                  USEQ_OP_C_MS_MP_TLC_WRITE},
    {cMsSpTlcWriteWithPsEnable,      USEQ_OP_C_MS_SP_TLC_WRITE_WITH_PS_ENABLE},
    {cMsMpTlcWriteWithPsEnable,      USEQ_OP_C_MS_MP_TLC_WRITE_WITH_PS_ENABLE},
    {cMsSpElsWrite,                  USEQ_OP_C_MS_SP_ELS_WRITE},
    {cMsMpElsWrite,                  USEQ_OP_C_MS_MP_ELS_WRITE},
    {cMsSpSlcErase,                  USEQ_OP_C_MS_SP_SLC_ERASE},
    {cMsSpTlcErase,                  USEQ_OP_C_MS_SP_TLC_ERASE},
    {cMsMpSlcErase,                  USEQ_OP_C_MS_MP_SLC_ERASE},
    {cMsMpTlcErase,                  USEQ_OP_C_MS_MP_TLC_ERASE},
    {cMsSpTlcEraseWithEsEnable,      USEQ_OP_C_MS_SP_TLC_ERASE_WITH_ES_ENABLE},
    {cMsMpTlcEraseWithEsEnable,      USEQ_OP_C_MS_MP_TLC_ERASE_WITH_ES_ENABLE},
    {cMsSpSlcEraseWithEsEnable,      USEQ_OP_C_MS_SP_SLC_ERASE_WITH_ES_ENABLE},
    {cMsMpSlcEraseWithEsEnable,      USEQ_OP_C_MS_MP_SLC_ERASE_WITH_ES_ENABLE},
    {cMsProgramSuspendLun0,          USEQ_OP_C_MS_PROGRAM_SUSPEND_LUN0},
    {cMsProgramSuspendLun1,          USEQ_OP_C_MS_PROGRAM_SUSPEND_LUN1},
    {cMsProgramSuspendLun2,          USEQ_OP_C_MS_PROGRAM_SUSPEND_LUN2},
    {cMsProgramSuspendLun3,          USEQ_OP_C_MS_PROGRAM_SUSPEND_LUN3},
    {cMsProgramResumeLun0,           USEQ_OP_C_MS_PROGRAM_RESUME_LUN0},
    {cMsProgramResumeLun1,           USEQ_OP_C_MS_PROGRAM_RESUME_LUN1},
    {cMsProgramResumeLun2,           USEQ_OP_C_MS_PROGRAM_RESUME_LUN2},
    {cMsProgramResumeLun3,           USEQ_OP_C_MS_PROGRAM_RESUME_LUN3},
    {cMsEraseSuspend,                USEQ_OP_C_MS_ERASE_SUSPEND},
    {cMsSpSlcEraseResume,            USEQ_OP_C_MS_SP_SLC_ERASE_RESUME},
    {cMsMpSlcEraseResume,            USEQ_OP_C_MS_MP_SLC_ERASE_RESUME},
    {cMsSpTlcEraseResume,            USEQ_OP_C_MS_SP_TLC_ERASE_RESUME},
    {cMsMpTlcEraseResume,            USEQ_OP_C_MS_MP_TLC_ERASE_RESUME},
    {cMsNoBusySetFeatureByLUN,       USEQ_OP_C_MS_NO_BUSY_SET_FEATURE_BY_LUN},
    {cMsReadRetryTlcSSR,             USEQ_OP_C_MS_READ_RETRY_TLC_SSR},
    {cMsReadRetryDlaTlcOneDesc,      USEQ_OP_C_MS_READ_RETRY_DLA_TLC_ONE_DESC},
    {cMsBadBlock_Check_Pre,          USEQ_OP_C_MS_FAST_IBBSCAN},
    {cMsBadBlock_Check,              USEQ_OP_C_MS_BAD_BLOCK_CHECK},
    {cMsDisRead_Mode_Entry,          USEQ_OP_C_MS_DIS_READ_MODE_ENTRY},
    {cMsDisRead_PreDis,              USEQ_OP_C_MS_DIS_READ_PRE_DIS},
    {cMsDisRead_DisToggleA,          USEQ_OP_C_MS_DIS_READ_DIS_TOGGLE_A},
    {cMsDisRead_DisToggleB,          USEQ_OP_C_MS_DIS_READ_DIS_TOGGLE_B},
    {cMsDisRead_DisToggleA_SLC,      USEQ_OP_C_MS_DIS_READ_DIS_TOGGLE_A_SLC},
    {cMsDisRead_DisToggleB_SLC,      USEQ_OP_C_MS_DIS_READ_DIS_TOGGLE_B_SLC},
    {cMsTempRead7C,                  USEQ_OP_C_MS_TEMP_READ7_C},
    {cMsMax,                         NULL}
};

#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
    #if (NAND_AIPR_FEATURE == ENABLE)
    uint8_t gFeatureCmd[4][4]   ={//TLCL  TLCM  TLCU  SLC           //
                                   {0x89, 0x89, 0x8A, 0x8B},//plane0//
                                   {0x85, 0x85, 0x86, 0x87},//plane1//
                                   {0xA9, 0xA9, 0xAA, 0xAB},//plane2//
                                   {0xA5, 0xA5, 0xA6, 0xA7} //plane3//
                                 };
    uint8_t gFeatureCmdSSR[4][7]={//Ar    Br    Cr    Dr    Er    Fr    Gr            //
                                   {0x89, 0x8A, 0x89, 0x89, 0x8A, 0x89, 0x8A},//plane0//
                                   {0x85, 0x86, 0x85, 0x85, 0x86, 0x85, 0x86},//plane1//
                                   {0xA9, 0xAA, 0xA9, 0xA9, 0xAA, 0xA9, 0xAA},//plane2//
                                   {0xA5, 0xA6, 0xA5, 0xA5, 0xA6, 0xA5, 0xA6} //plane3//
                                 };
    #else
    uint8_t gFeatureCmd[4][4]   ={//TLCL  TLCM  TLCU  SLC           //
                                   {0x89, 0x89, 0x8A, 0x8B},//plane0//
                                   {0x89, 0x89, 0x8A, 0x8B},//plane1//
                                   {0x89, 0x89, 0x8A, 0x8B},//plane2//
                                   {0x89, 0x89, 0x8A, 0x8B} //plane3//
                                 };
    uint8_t gFeatureCmdSSR[4][7]={//Ar    Br    Cr    Dr    Er    Fr    Gr            //
                                   {0x89, 0x8A, 0x89, 0x89, 0x8A, 0x89, 0x8A},//plane0//
                                   {0x89, 0x8A, 0x89, 0x89, 0x8A, 0x89, 0x8A},//plane1//
                                   {0x89, 0x8A, 0x89, 0x89, 0x8A, 0x89, 0x8A},//plane2//
                                   {0x89, 0x8A, 0x89, 0x89, 0x8A, 0x89, 0x8A} //plane3//
                                 };
    #endif
#else
    #if (NAND_AIPR_FEATURE == ENABLE)
    uint8_t gFeatureCmd[2][4]  = {//TLCL  TLCM  TLCU  SLC           //
                                   {0x89, 0x89, 0x8A, 0x8B},//plane0//
                                   {0x85, 0x85, 0x86, 0x87},//plane1//
                                 };
    uint8_t gFeatureCmdSSR[2][7]={//Ar    Br    Cr    Dr    Er    Fr    Gr            //
                                   {0x89, 0x8A, 0x89, 0x89, 0x8A, 0x89, 0x8A},//plane0//
                                   {0x85, 0x86, 0x85, 0x85, 0x86, 0x85, 0x86},//plane1//
                                 };
    #else
    uint8_t gFeatureCmd[2][4]  = {//TLCL  TLCM  TLCU  SLC           //
                                   {0x89, 0x89, 0x8A, 0x8B},//plane0//
                                   {0x89, 0x89, 0x8A, 0x8B},//plane1//
                                 };
    uint8_t gFeatureCmdSSR[2][7]={//Ar    Br    Cr    Dr    Er    Fr    Gr            //
                                   {0x89, 0x8A, 0x89, 0x89, 0x8A, 0x89, 0x8A},//plane0//
                                   {0x89, 0x8A, 0x89, 0x89, 0x8A, 0x89, 0x8A},//plane1//
                                 };
    #endif
#endif

#if FCL_POWERCREDIT_ENABLE
uint8_t gPccAction = cDsmDescPowerCreditConsumeAndReturnMode;
#else
uint8_t gPccAction = cDsmDescPowerCreditNoActionMode;
#endif

// const uint8_t gReadDqTrainingDataArray[1] = {};

FctDescriptor_t gDescFwllSlcSpRead;
FctDescriptor_t gDescHwllTlcSpRead;
FctDescriptor_t gDescFwllTlcSpRead;
FctDescriptor_t gDescTlcSpWrite;
FctDescriptor_t gDescSlcSpWrite;
FctDescriptor_t gDescTlcMpWrite;
FctDescriptor_t gDescSlcMpWrite;
FctDescriptor_t gDescTlcSpErase;
FctDescriptor_t gDescSlcSpErase;
FctDescriptor_t gDescTlcMpErase;
FctDescriptor_t gDescSlcMpErase;
FctDescriptor_t gDescSlcSpTouchRead;


//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Descriptor OneTimeInit

    @param[in] void

    @return void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NandPkg_DescOneTimeInit(void)
{
    /// Init Buffer
    MEM_CLR(&gDescHwllTlcSpRead, sizeof(FctDescriptor_t));
    MEM_CLR(&gDescFwllTlcSpRead, sizeof(FctDescriptor_t));
    MEM_CLR(&gDescFwllSlcSpRead, sizeof(FctDescriptor_t));
    MEM_CLR(&gDescTlcSpWrite,    sizeof(FctDescriptor_t));
    MEM_CLR(&gDescSlcSpWrite,    sizeof(FctDescriptor_t));
    MEM_CLR(&gDescTlcMpWrite,    sizeof(FctDescriptor_t));
    MEM_CLR(&gDescSlcMpWrite,    sizeof(FctDescriptor_t));
    MEM_CLR(&gDescTlcSpErase,    sizeof(FctDescriptor_t));
    MEM_CLR(&gDescSlcSpErase,    sizeof(FctDescriptor_t));
    MEM_CLR(&gDescTlcMpErase,    sizeof(FctDescriptor_t));
    MEM_CLR(&gDescSlcMpErase,    sizeof(FctDescriptor_t));
    MEM_CLR(&gDescSlcSpTouchRead,sizeof(FctDescriptor_t));

    /// DW1
    gDescHwllTlcSpRead.descBase.field.DETP             = cDsmDescTypeRead;
    gDescHwllTlcSpRead.descBase.field.ISOLATION_SET_ID = cDsmDescTypeRead;

    gDescFwllTlcSpRead.descBase.field.DETP             = cDsmDescTypeRead;  // None Zero Read
    gDescFwllTlcSpRead.descBase.field.ISOLATION_SET_ID = cDsmDescTypeRead;

    gDescFwllSlcSpRead.descBase.field.DETP             = cDsmDescTypeRead;  // None Zero Read
    gDescFwllSlcSpRead.descBase.field.ISOLATION_SET_ID = cDsmDescTypeRead;

    gDescSlcSpErase.descBase.field.DETP             = cDsmDescTypeErase;
    gDescSlcSpErase.descBase.field.ISOLATION_SET_ID = cDsmDescTypeErase;

    gDescTlcSpErase.descBase.field.DETP             = cDsmDescTypeErase;
    gDescTlcSpErase.descBase.field.ISOLATION_SET_ID = cDsmDescTypeErase;

    gDescSlcMpErase.descBase.field.DETP             = cDsmDescTypeErase;
    gDescSlcMpErase.descBase.field.ISOLATION_SET_ID = cDsmDescTypeErase;

    gDescTlcMpErase.descBase.field.DETP             = cDsmDescTypeErase;
    gDescTlcMpErase.descBase.field.ISOLATION_SET_ID = cDsmDescTypeErase;

    gDescSlcSpWrite.descBase.field.DETP             = cDsmDescTypeWrite;
    gDescSlcSpWrite.descBase.field.ISOLATION_SET_ID = cDsmDescTypeWrite;

    gDescTlcSpWrite.descBase.field.DETP             = cDsmDescTypeWrite;
    gDescTlcSpWrite.descBase.field.ISOLATION_SET_ID = cDsmDescTypeWrite;

    gDescSlcMpWrite.descBase.field.DETP             = cDsmDescTypeWrite;
    gDescSlcMpWrite.descBase.field.ISOLATION_SET_ID = cDsmDescTypeWrite;

    gDescTlcMpWrite.descBase.field.DETP             = cDsmDescTypeWrite;
    gDescTlcMpWrite.descBase.field.ISOLATION_SET_ID = cDsmDescTypeWrite;

    gDescSlcSpTouchRead.descBase.field.DETP             = cDsmDescTypeRead;
    gDescSlcSpTouchRead.descBase.field.ISOLATION_SET_ID = cDsmDescTypeRead;

    /// DW2
    gDescHwllTlcSpRead.descBase.field.LD   = 1;
    gDescHwllTlcSpRead.descBase.field.FD   = 1;
    gDescHwllTlcSpRead.descBase.field.NAGD = 0;
    gDescHwllTlcSpRead.descBase.field.RAM  = 0;
    gDescHwllTlcSpRead.descBase.field.CAM  = 0;

    gDescFwllTlcSpRead.descBase.field.LD   = 1;
    gDescFwllTlcSpRead.descBase.field.FD   = 1;
    gDescFwllTlcSpRead.descBase.field.NAGD = 0;
    gDescFwllTlcSpRead.descBase.field.RAM  = 0;
    gDescFwllTlcSpRead.descBase.field.CAM  = 0;

    gDescFwllSlcSpRead.descBase.field.LD   = 1;
    gDescFwllSlcSpRead.descBase.field.FD   = 1;
    gDescFwllSlcSpRead.descBase.field.NAGD = 0;
    gDescFwllSlcSpRead.descBase.field.RAM  = 0;
    gDescFwllSlcSpRead.descBase.field.CAM  = 0;

    gDescSlcSpErase.descBase.field.LD   = 1;
    gDescSlcSpErase.descBase.field.FD   = 1;
    gDescSlcSpErase.descBase.field.NAGD = 0;
    gDescSlcSpErase.descBase.field.RAM  = 0;
    gDescSlcSpErase.descBase.field.CAM  = 0;

    gDescTlcSpErase.descBase.field.LD   = 1;
    gDescTlcSpErase.descBase.field.FD   = 1;
    gDescTlcSpErase.descBase.field.NAGD = 0;
    gDescTlcSpErase.descBase.field.RAM  = 0;
    gDescTlcSpErase.descBase.field.CAM  = 0;

    gDescSlcMpErase.descBase.field.LD   = 1;
    gDescSlcMpErase.descBase.field.FD   = 1;
    gDescSlcMpErase.descBase.field.NAGD = 0;
    gDescSlcMpErase.descBase.field.RAM  = 1;
    gDescSlcMpErase.descBase.field.CAM  = 0;

    gDescTlcMpErase.descBase.field.LD   = 1;
    gDescTlcMpErase.descBase.field.FD   = 1;
    gDescTlcMpErase.descBase.field.NAGD = 0;
    gDescTlcMpErase.descBase.field.RAM  = 1;
    gDescTlcMpErase.descBase.field.CAM  = 0;

    gDescSlcSpWrite.descBase.field.LD   = 1;
    gDescSlcSpWrite.descBase.field.FD   = 1;
    gDescSlcSpWrite.descBase.field.NAGD = 0;
    gDescSlcSpWrite.descBase.field.RAM  = 0;
    gDescSlcSpWrite.descBase.field.CAM  = 0;

    gDescTlcSpWrite.descBase.field.LD   = 1;
    gDescTlcSpWrite.descBase.field.FD   = 1;
    gDescTlcSpWrite.descBase.field.NAGD = 0;
    gDescTlcSpWrite.descBase.field.RAM  = 0;
    gDescTlcSpWrite.descBase.field.CAM  = 0;

    gDescSlcMpWrite.descBase.field.LD   = 1;
    gDescSlcMpWrite.descBase.field.FD   = 1;
    gDescSlcMpWrite.descBase.field.NAGD = 0;
    gDescSlcMpWrite.descBase.field.RAM  = 1;
    gDescSlcMpWrite.descBase.field.CAM  = 0;

    gDescTlcMpWrite.descBase.field.LD   = 1;
    gDescTlcMpWrite.descBase.field.FD   = 1;
    gDescTlcMpWrite.descBase.field.NAGD = 0;
    gDescTlcMpWrite.descBase.field.RAM  = 1;
    gDescTlcMpWrite.descBase.field.CAM  = 0;

    gDescSlcSpTouchRead.descBase.field.LD   = 1;
    gDescSlcSpTouchRead.descBase.field.FD   = 1;
    gDescSlcSpTouchRead.descBase.field.NAGD = 0;
    gDescSlcSpTouchRead.descBase.field.RAM  = 0;
    gDescSlcSpTouchRead.descBase.field.CAM  = 0;

    /// DW3
    gDescHwllTlcSpRead.descBase.field.NUM_PL = cDsmDesc1Plane;
    gDescHwllTlcSpRead.descBase.field.NPLV   = cDsmDescNand1PageLevel;

    gDescFwllTlcSpRead.descBase.field.NUM_PL = cDsmDesc1Plane;
    gDescFwllTlcSpRead.descBase.field.NPLV   = cDsmDescNand1PageLevel;

    gDescFwllSlcSpRead.descBase.field.NUM_PL = cDsmDesc1Plane;
    gDescFwllSlcSpRead.descBase.field.NPLV   = cDsmDescNand1PageLevel;

    gDescSlcSpErase.descBase.field.NUM_PL = cDsmDesc1Plane;

    gDescTlcSpErase.descBase.field.NUM_PL = cDsmDesc1Plane;

    gDescSlcSpWrite.descBase.field.NUM_PL = cDsmDesc1Plane;
    gDescSlcSpWrite.descBase.field.NPLV   = cDsmDescNand1PageLevel;

    gDescTlcSpWrite.descBase.field.NUM_PL = cDsmDesc1Plane;
    gDescTlcSpWrite.descBase.field.NPLV   = cDsmDescNand3PageLevel;

    gDescSlcMpWrite.descBase.field.NPLV   = cDsmDescNand1PageLevel;

    gDescTlcMpWrite.descBase.field.NPLV   = cDsmDescNand3PageLevel;

    gDescSlcSpTouchRead.descBase.field.NUM_PL = cDsmDesc1Plane;
    gDescSlcSpTouchRead.descBase.field.NPLV   = cDsmDescNand1PageLevel;

    /// DW4
    gDescSlcSpWrite.descBase.field.PLSS = cTsbTlcPlss;

    gDescTlcSpWrite.descBase.field.PLSS = cTsbTlcPlss;

    gDescSlcMpWrite.descBase.field.PLSS = cTsbTlcPlss;

    gDescTlcMpWrite.descBase.field.PLSS = cTsbTlcPlss;

    /// DW5
    gDescHwllTlcSpRead.descBase.field.descriptorType.operate.SEG_SEL = HWLL_SEG_INDEX;
    gDescHwllTlcSpRead.descBase.field.descriptorType.operate.MMH     = cMMHAuxDrop;
    gDescHwllTlcSpRead.descBase.field.descriptorType.operate.HWL     = ENABLE;

    gDescFwllTlcSpRead.descBase.field.descriptorType.operate.SEG_SEL = GET_FLC_SEG(cFlcSegReadMode);

    gDescFwllSlcSpRead.descBase.field.descriptorType.operate.SEG_SEL = GET_FLC_SEG(cFlcSegReadMode);

    gDescSlcSpWrite.descBase.field.descriptorType.operate.SEG_SEL = GET_FLC_SEG(cFlcSegWriteMode);

    gDescTlcSpWrite.descBase.field.descriptorType.operate.SEG_SEL = GET_FLC_SEG(cFlcSegWriteMode);

    gDescSlcMpWrite.descBase.field.descriptorType.operate.SEG_SEL = GET_FLC_SEG(cFlcSegWriteMode);

    gDescTlcMpWrite.descBase.field.descriptorType.operate.SEG_SEL = GET_FLC_SEG(cFlcSegWriteMode);

    #if (LOADER == DISABLE && RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    if (1)
    {
        gDescSlcSpWrite.descBase.field.descriptorType.operate.JU      = ENABLE;

        gDescTlcSpWrite.descBase.field.descriptorType.operate.JU      = ENABLE;

        gDescSlcMpWrite.descBase.field.descriptorType.operate.JU      = ENABLE;

        gDescTlcMpWrite.descBase.field.descriptorType.operate.JU      = ENABLE;
    }
    #endif

    gDescSlcSpTouchRead.descBase.field.descriptorType.operate.HWL           = DISABLE;
    gDescSlcSpTouchRead.descBase.field.descriptorType.operate.JU            = FALSE;
    gDescSlcSpTouchRead.descBase.field.descriptorType.operate.START_SSD_PT  = 0;

    /// DW7
    gDescHwllTlcSpRead.descBase.field.LI     = 1;
    gDescHwllTlcSpRead.descBase.field.EEP    = 0;
    gDescHwllTlcSpRead.descBase.field.PC_PTR = cDsmDescTypeRead;
    gDescHwllTlcSpRead.descBase.field.PCC    = gPccAction;

    gDescFwllTlcSpRead.descBase.field.LI     = 1;
    gDescFwllTlcSpRead.descBase.field.EEP    = 0;
    gDescFwllTlcSpRead.descBase.field.PC_PTR = cDsmDescTypeRead;
    gDescFwllTlcSpRead.descBase.field.PCC    = gPccAction;

    gDescFwllSlcSpRead.descBase.field.LI     = 1;
    gDescFwllSlcSpRead.descBase.field.EEP    = 0;
    gDescFwllSlcSpRead.descBase.field.PC_PTR = cDsmDescTypeRead;
    gDescFwllSlcSpRead.descBase.field.PCC    = gPccAction;

    gDescSlcSpErase.descBase.field.LI     = 1;
    gDescSlcSpErase.descBase.field.EEP    = cNfidEceLut2;
    gDescSlcSpErase.descBase.field.PC_PTR = cDsmDescTypeErase;
    gDescSlcSpErase.descBase.field.PCC    = gPccAction;

    gDescTlcSpErase.descBase.field.LI     = 1;
    gDescTlcSpErase.descBase.field.EEP    = cNfidEceLut0;
    gDescTlcSpErase.descBase.field.PC_PTR = cDsmDescTypeErase;
    gDescTlcSpErase.descBase.field.PCC    = gPccAction;

    gDescSlcMpErase.descBase.field.LI     = 1;
    gDescSlcMpErase.descBase.field.EEP    = cNfidEceLut3;
    gDescSlcMpErase.descBase.field.PC_PTR = cDsmDescTypeErase;
    gDescSlcMpErase.descBase.field.PCC    = gPccAction;

    gDescTlcMpErase.descBase.field.LI     = 1;
    gDescTlcMpErase.descBase.field.EEP    = cNfidEceLut1;
    gDescTlcMpErase.descBase.field.PC_PTR = cDsmDescTypeErase;
    gDescTlcMpErase.descBase.field.PCC    = gPccAction;

    gDescSlcSpWrite.descBase.field.LI     = 1;
    gDescSlcSpWrite.descBase.field.EEP    = 0;
    gDescSlcSpWrite.descBase.field.PC_PTR = cDsmDescTypeWrite;
    gDescSlcSpWrite.descBase.field.PCC    = gPccAction;

    gDescTlcSpWrite.descBase.field.LI     = 1;
    gDescTlcSpWrite.descBase.field.EEP    = 0;
    gDescTlcSpWrite.descBase.field.PC_PTR = cDsmDescTypeWrite;
    gDescTlcSpWrite.descBase.field.PCC    = gPccAction;

    gDescSlcMpWrite.descBase.field.LI     = 1;
    gDescSlcMpWrite.descBase.field.EEP    = 0;
    gDescSlcMpWrite.descBase.field.PC_PTR = cDsmDescTypeWrite;
    gDescSlcMpWrite.descBase.field.PCC    = gPccAction;

    gDescTlcMpWrite.descBase.field.LI     = 1;
    gDescTlcMpWrite.descBase.field.EEP    = 0;
    gDescTlcMpWrite.descBase.field.PC_PTR = cDsmDescTypeWrite;
    gDescTlcMpWrite.descBase.field.PCC    = gPccAction;

    gDescSlcSpTouchRead.descBase.field.LI     = 1;
    gDescSlcSpTouchRead.descBase.field.EEP    = 0;
    gDescSlcSpTouchRead.descBase.field.PC_PTR = cDsmDescTypeRead;
    gDescSlcSpTouchRead.descBase.field.PCC    = gPccAction;

    /// DW8
    #if (NAND_AIPR_FEATURE == ENABLE)
    gDescHwllTlcSpRead.descBase.field.EE_ENABLE    = BIT(2);
    gDescHwllTlcSpRead.descBase.field.EE_IMMUNE    = 0;
        #if (NAND_FASTREAD_FEATURE == ENABLE)
        gDescHwllTlcSpRead.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsIprFastRead].msPtr;
        #else
        gDescHwllTlcSpRead.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsIprRead].msPtr;
        #endif

    gDescFwllTlcSpRead.descBase.field.EE_ENABLE    = BIT(2);
    gDescFwllTlcSpRead.descBase.field.EE_IMMUNE    = 0;
        #if (NAND_FASTREAD_FEATURE == ENABLE)
        gDescFwllTlcSpRead.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsIprFastRead].msPtr;
        #else
        gDescFwllTlcSpRead.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsIprRead].msPtr;
        #endif


    gDescFwllSlcSpRead.descBase.field.EE_ENABLE    = BIT(2);
    gDescFwllSlcSpRead.descBase.field.EE_IMMUNE    = 0;
    gDescFwllSlcSpRead.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsIprRead].msPtr;

    gDescSlcSpTouchRead.descBase.field.EE_ENABLE    = BIT(2);
    gDescSlcSpTouchRead.descBase.field.EE_IMMUNE    = 0;

    #else
    gDescHwllTlcSpRead.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsSpTlcRead].msPtr;

    gDescFwllTlcSpRead.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsSpTlcRead].msPtr;

    gDescFwllSlcSpRead.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsSpSlcRead].msPtr;
    #endif

    gDescSlcSpTouchRead.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsSpSlcCellRead].msPtr;  ////cMsSpSlcCellRead

    gDescSlcSpErase.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsSpSlcErase].msPtr;

    gDescTlcSpErase.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsSpTlcErase].msPtr;

    gDescSlcMpErase.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsMpSlcErase].msPtr;

    gDescTlcMpErase.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsMpTlcErase].msPtr;

    gDescSlcSpWrite.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsSpSlcWrite].msPtr;

    gDescTlcSpWrite.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsSpTlcWrite].msPtr;

    gDescSlcMpWrite.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsMpSlcWrite].msPtr;

    gDescTlcMpWrite.descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsMpTlcWrite].msPtr;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Get page type.\n

    @param[in] page                 page

    @return page type
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_GetPageType(uint32_t page)
{
    return cTlcPage;
}

//-----------------------------------------------------------------------------
/**
    @brief Get subpage index in wordline\n

    @param[in] page                 page

    @return subpage index
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_GetSubpageIndex(uint32_t page)
{
    return page % cTlcPage;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Set timing mode.

    @param[in] nandIfSpeed      nand interface speed

    @return error type
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SetTimingMode(uint16_t nandIfSpeed)
{
    Error_t error = cEcNoError;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Nand Reset Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitResetCmd(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t* pBuffer = NULL;

    pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, NAND_ADMIN_BASE_DESC_SIZE);

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t channel = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce      = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t microSeq;

        if (pFclCmd->pMediaCtx->dbugMode == cNandModPowerOn) microSeq = gMicroSeqTbl[cMsPowerOnReset].msPtr;
        else                                                 microSeq = gMicroSeqTbl[cMsReset].msPtr;

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, 0, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, cDsmDescTypeErase);
        *pBuffer++ = NAND_DESC_DW2(0, 0, 0, pFclCmd->attributes.bits.enSelAbort, 0, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, 0);
        *pBuffer++ = NAND_DESC_DW3(0, 0, 0, 0, 0);
        *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
        *pBuffer++ = NAND_DESC_ADMIN_DW5(0);
        *pBuffer++ = NAND_DESC_ADMIN_DW6(0);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, 0, 0, 0, NAND_ADMIN_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(0, 0);
        *pBuffer++ = SET_NAND_ROW_ADDR(0, 0, 0, 0);
    }

    return NAND_ADMIN_BASE_DESC_SIZE;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Nand Read ID Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitReadIdCmd(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t* pBuffer = NULL;

    pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, NAND_ADMIN_BASE_DESC_SIZE);
    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t channel = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t microSeq = gMicroSeqTbl[cMsReadId].msPtr;
        uint32_t readIdAddr = pFclCmd->genericData[0];

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, 0, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, cDsmDescTypeAdminRead);
        *pBuffer++ = NAND_DESC_DW2(0, 0, 0, pFclCmd->attributes.bits.enSelAbort, 0, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_READ_ID_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(0, 0, pFclCmd->pMediaCtx->auCount, 0, 0);//xferSize=6 for Read ID
        *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
        *pBuffer++ = NAND_DESC_ADMIN_DW5(0);
        *pBuffer++ = NAND_DESC_ADMIN_DW6(0);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, 0, 0, 0, NAND_ADMIN_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(readIdAddr, 0);
        *pBuffer++ = SET_NAND_ROW_ADDR(0, 0, 0, 0);
    }

    return NAND_ADMIN_BASE_DESC_SIZE;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Nand Get Feature Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitGetFeatureCmd(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t* pBuffer = NULL;
    uint32_t featurAddr;

    pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, NAND_ADMIN_BASE_DESC_SIZE);
    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t channel = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t microSeq = 0;

        microSeq = gMicroSeqTbl[cMsGetFeatureDdr].msPtr;

        featurAddr = pFclCmd->genericData[0];

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, 0, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, cDsmDescTypeAdminRead);
        *pBuffer++ = NAND_DESC_DW2(0, 0, 0, pFclCmd->attributes.bits.enSelAbort, 0, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_GET_FEATURE_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(0, 0, pFclCmd->pMediaCtx->auCount, 0, 0); //xferSize = 4 or 8 depending on SDR or DDR mode
        *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
        *pBuffer++ = NAND_DESC_ADMIN_DW5(0);
        *pBuffer++ = NAND_DESC_ADMIN_DW6(0);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, 0, 0, 0, NAND_ADMIN_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(featurAddr, 0);
        *pBuffer++ = SET_NAND_ROW_ADDR(0, 0, 0, 0);
    }

    return NAND_ADMIN_BASE_DESC_SIZE;
}

#if(NAND_TEMPERATURE_DETECT == TRUE)
//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Temperature sensor read Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitTemperatureReadCmd(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t* pBuffer = NULL;
    uint32_t featurAddr;

    pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, NAND_ADMIN_BASE_DESC_SIZE);
    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t channel = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t microSeq = 0;

        microSeq = gMicroSeqTbl[cMsTempRead7C].msPtr;

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, 0, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(0, 0, cDsmDescTypeAdminRead);
        *pBuffer++ = NAND_DESC_DW2(0, 0, 0, 0, 0, 0, 0, 0, 1, 1, NAND_GET_FEATURE_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(0, 0, pFclCmd->pMediaCtx->auCount, 0, 0); //xferSize = 4 or 8 depending on SDR or DDR mode
        *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
        *pBuffer++ = NAND_DESC_ADMIN_DW5(0);
        *pBuffer++ = NAND_DESC_ADMIN_DW6(0);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, 0, 0, 0, 0, NAND_ADMIN_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(0, 0);
        *pBuffer++ = SET_NAND_ROW_ADDR(0, 0, 0, 0);
        Debug_Log(cLogMedia, cLogDebug, ("[TemperatureReadCmd] ch:0x%X ce:0x%X vol:0x%X\n", channel, ce, vol));
    }

    return NAND_ADMIN_BASE_DESC_SIZE;
}
#endif
//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Nand Set Feature Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSetFeatureCmd(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t* pBuffer = NULL;

    pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, NAND_ADMIN_BASE_DESC_SIZE);
    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t channel = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t microSeq = 0;

        microSeq = gMicroSeqTbl[cMsSetFeatureDdr].msPtr;

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, 0, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, cDsmDescTypeAdminWrite);
        *pBuffer++ = NAND_DESC_DW2(0, 0, 0, pFclCmd->attributes.bits.enSelAbort, 0, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_SET_FEATURE_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(0, 0, pFclCmd->pMediaCtx->auCount, 0, 0); //xferSize = 4 or 8 depending on SDR or DDR mode
        *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
        *pBuffer++ = NAND_DESC_ADMIN_DW5(pFclCmd->genericData[0]);
        *pBuffer++ = NAND_DESC_ADMIN_DW6(pFclCmd->genericData[1]);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, 0, 0, 0, NAND_ADMIN_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(pFclCmd->pMediaCtx->u.l2p.fields.page, 0); //use col address field to transfer Feature Address
        *pBuffer++ = SET_NAND_ROW_ADDR(0, 0, 0, 0);
    }

    return NAND_ADMIN_BASE_DESC_SIZE;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Nand Set Feature Command with no busy time.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSetNoBusyCmd(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t* pBuffer = NULL;

    pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, NAND_ADMIN_BASE_DESC_SIZE);
    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t microSeq = 0;

        microSeq = gMicroSeqTbl[cMsNoBusySetFeatureByLUN].msPtr;

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, cDsmDescTypeAdminWrite);
        *pBuffer++ = NAND_DESC_DW2(0, 0, 0, pFclCmd->attributes.bits.enSelAbort, 0, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_SET_FEATURE_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(0, 0, pFclCmd->pMediaCtx->auCount, 0, 0); //xferSize = 4 or 8 depending on SDR or DDR mode
        *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
        *pBuffer++ = NAND_DESC_ADMIN_DW5(pFclCmd->genericData[0]);
        *pBuffer++ = NAND_DESC_ADMIN_DW6(pFclCmd->genericData[1]);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, 0, 0, 0, NAND_ADMIN_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(pFclCmd->pMediaCtx->u.l2p.fields.page, 0); //use col address field to transfer Feature Address
        *pBuffer++ = SET_NAND_ROW_ADDR(0, 0, 0, 0);
    }

    return NAND_ADMIN_BASE_DESC_SIZE;
}
//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit SLC Single-Plane Erase.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSlcSpErase(void* pData)
{
    FclCmd_t*        pFclCmd = (FclCmd_t *)pData;
    uint32_t         descLen = 11; //GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    FctDescriptor_t* pTemp;
    uint32_t*        pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }

    MEM_COPY(pBuffer, &gDescSlcSpErase, sizeof(uint32_t) * descLen);

    pTemp = (FctDescriptor_t*)pBuffer;

    pTemp->descBase.dw[0]   = NAND_DESC_DW0(pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, 0, pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->attributes.bits.trackId);
    pTemp->dioAdditField[0] = SET_NAND_ROW_ADDR(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.block, pFclCmd->pMediaCtx->u.l2p.fields.plane, 0);

    #if (MEDIA_SUSPEND == FEATURE_SUPPORTED)
    if (pFclCmd->attributes.bits.suspendEnable)
    {
        //pTemp->descBase.field.EE_ENABLE    |= B_1;
        pTemp->descBase.field.MICRO_SEQ_PT  = gMicroSeqTbl[cMsSpSlcEraseWithEsEnable].msPtr;
    }
    #endif

    Debug_Log(cLogMedia, cLogDebug, ("[Sp Slc Erase] %dP TID:%d. ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X\n",
                                pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
                                pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block));

    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
    uint16_t actDie = DESC_GET_OPENROW_IDX(0, LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel));
    MEM_SET(&gOpenRow[actDie], BYTE_MASK, (sizeof(uint32_t)*gNfInfo.numPlane));
    #endif

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit TLC Single-Plane Erase.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitTlcSpErase(void* pData)
{
    FclCmd_t*        pFclCmd = (FclCmd_t *)pData;
    uint32_t         descLen = 11; //GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    FctDescriptor_t* pTemp;
    uint32_t*        pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }

    MEM_COPY(pBuffer, &gDescTlcSpErase, sizeof(uint32_t) * descLen);

    pTemp = (FctDescriptor_t*)pBuffer;

    pTemp->descBase.dw[0]   = NAND_DESC_DW0(pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, 0, pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->attributes.bits.trackId);
    pTemp->dioAdditField[0] = SET_NAND_ROW_ADDR(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.block, pFclCmd->pMediaCtx->u.l2p.fields.plane, 0);

    #if (MEDIA_SUSPEND == FEATURE_SUPPORTED)
    if (pFclCmd->attributes.bits.suspendEnable)
    {
        //pTemp->descBase.field.EE_ENABLE    |= B_1;
        pTemp->descBase.field.MICRO_SEQ_PT  = gMicroSeqTbl[cMsSpTlcEraseWithEsEnable].msPtr;
    }
    #endif

    Debug_Log(cLogMedia, cLogDebug, ("[Sp Tlc Erase] %dP TID:%d. ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X\n",
                            pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
                            pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
                            pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block));
    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
    uint16_t actDie = DESC_GET_OPENROW_IDX(0, LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel));
    MEM_SET(&gOpenRow[actDie], BYTE_MASK, (sizeof(uint32_t)*gNfInfo.numPlane));
    #endif

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit SLC Multi-Plane Erase.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSlcMpErase(void* pData)
{
    FclCmd_t*        pFclCmd = (FclCmd_t *)pData;
    uint32_t         descLen = GET_DESC_LEN_DW(1, pFclCmd->pMediaCtx->planeCount, 0);
    FctDescriptor_t* pTemp;
    uint32_t*        pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t         block   = 0, plane = 0;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }

    MEM_COPY(pBuffer, &gDescSlcMpErase, sizeof(uint32_t) * descLen);

    pTemp = (FctDescriptor_t*)pBuffer;

    pTemp->descBase.dw[0]   = NAND_DESC_DW0(pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, 0, pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->attributes.bits.trackId);
    pTemp->descBase.field.NUM_PL = pFclCmd->pMediaCtx->planeCount - 1;

    //// Multi-Plane SLC-mode only Support 4-Plane Erase
    for (uint8_t idx = 0; idx < pFclCmd->pMediaCtx->planeCount; idx++)
    {
        plane = idx;

        if      (plane == 0) block = pFclCmd->pMediaCtx->u.l2p.fields.block;
        else if (plane == 1) block = pFclCmd->pMediaCtx->u.l2p.fields.blockP1;
        #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
        else if (plane == 2) block = pFclCmd->pMediaCtx->u.l2p.fields.blockP2;
        else if (plane == 3) block = pFclCmd->pMediaCtx->u.l2p.fields.blockP3;
        #endif

        pTemp->dioAdditField[idx] = SET_NAND_ROW_ADDR(pFclCmd->pMediaCtx->u.l2p.fields.lun, block, plane, 0);
    }

    #if (MEDIA_SUSPEND == FEATURE_SUPPORTED)
    if (pFclCmd->attributes.bits.suspendEnable)
    {
        //pTemp->descBase.field.EE_ENABLE    |= B_1;
        pTemp->descBase.field.MICRO_SEQ_PT  = gMicroSeqTbl[cMsMpSlcEraseWithEsEnable].msPtr;
    }
    #endif

    Debug_Log(cLogMedia, cLogDebug, ("[Mp Slc Erase] %dP TID:%d. ch:0x%X ce:0x%X lun:0x%X blockP0:0x%X blockP1:0x%X blockP2:0x%X blockP3:0x%X\n",
                    pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
                    pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
                    pFclCmd->pMediaCtx->u.l2p.fields.block, pFclCmd->pMediaCtx->u.l2p.fields.blockP1, pFclCmd->pMediaCtx->u.l2p.fields.blockP2, pFclCmd->pMediaCtx->u.l2p.fields.blockP3));
    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
    uint16_t actDie = DESC_GET_OPENROW_IDX(0, LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel));
    MEM_SET(&gOpenRow[actDie], BYTE_MASK, (sizeof(uint32_t)*gNfInfo.numPlane));
    #endif

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit TLC Single-Plane Erase.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitTlcMpErase(void* pData)
{
    FclCmd_t*        pFclCmd  = (FclCmd_t *)pData;
    uint32_t         descLen  = GET_DESC_LEN_DW(1, pFclCmd->pMediaCtx->planeCount, 0);
    FctDescriptor_t* pTemp;
    uint32_t*        pBuffer  = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t         plane    = 0;
    uint32_t         idx      = 0;
    uint32_t         plBmp    = pFclCmd->pMediaCtx->u.l2p.fields.plBmp;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }

    MEM_COPY(pBuffer, &gDescTlcMpErase, sizeof(uint32_t) * descLen);

    pTemp = (FctDescriptor_t*)pBuffer;

    pTemp->descBase.dw[0]   = NAND_DESC_DW0(pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, 0, pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->attributes.bits.trackId);
    pTemp->descBase.field.NUM_PL = pFclCmd->pMediaCtx->planeCount - 1;

    for (idx = 0; idx < pFclCmd->pMediaCtx->planeCount; idx++)
    {
        #if ((VPINFO_ENABLE == TRUE)||((_NAND_TYPE_ == NAND_3DTLC_4PL) && (CHK_FW_TYPE(FW_AGING))))
        plane = FFS(plBmp);
        BIT_CLR(plBmp, BIT(plane));
        pTemp->dioAdditField[idx] = SET_NAND_ROW_ADDR(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.block, plane, 0);
        #else
        pTemp->dioAdditField[idx] = SET_NAND_ROW_ADDR(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.block, idx, 0);
        #endif
    }

    #if (MEDIA_SUSPEND_DBG == ENABLE)
    if (pFclCmd->pMediaCtx->notiQueueEnable) pTemp->descBase.field.JSE = 1;
    #endif

    #if (MEDIA_SUSPEND == FEATURE_SUPPORTED)
    if (pFclCmd->attributes.bits.suspendEnable)
    {
        //pTemp->descBase.field.EE_ENABLE    |= B_1;
        pTemp->descBase.field.MICRO_SEQ_PT  = gMicroSeqTbl[cMsMpTlcEraseWithEsEnable].msPtr;
    }
    #endif

    Debug_Log(cLogMedia, cLogDebug, ("[Mp Tlc Erase] idx|%d%dP TID:%d. ch:0x%X ce:0x%X lun:0x%X block:0x%X\n",
            pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
            pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
            pFclCmd->pMediaCtx->u.l2p.fields.block));
    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
    uint16_t         actDie  = 0;
    actDie = DESC_GET_OPENROW_IDX(0, LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel));
    MEM_SET(&gOpenRow[actDie], BYTE_MASK, (sizeof(uint32_t)*gNfInfo.numPlane));
    #endif

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit HWLL TLC Read.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitHWLLTlcRead(void* pData)
{
    FclCmd_t*        pFclCmd  = (FclCmd_t *)pData;
    uint32_t         descLen  = 11; //GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    FctDescriptor_t* pTemp    = NULL;
    uint32_t*        pBuffer  = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t         gds      = 0, plss = 0;
    uint32_t         dataFmt  = pFclCmd->pMediaCtx->dataFormat;
    uint32_t         lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
    uint32_t         plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
    uint32_t         page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
    uint32_t         ofst     = pFclCmd->pMediaCtx->u.l2p.fields.offset;

    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
    Paa_t    paa    = {.all=0};
    uint16_t actDie = 0;
    paa.b.page      = pFclCmd->pMediaCtx->u.l2p.fields.page;
    paa.b.plane     = pFclCmd->pMediaCtx->u.l2p.fields.plane;
    paa.b.block     = pFclCmd->pMediaCtx->u.l2p.fields.block;
    actDie          = DESC_GET_OPENROW_IDX(pFclCmd->pMediaCtx->u.l2p.fields.plane, LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel));
    #endif

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }

    MEM_COPY(pBuffer, &gDescHwllTlcSpRead, sizeof(uint32_t) * descLen);

    pTemp = (FctDescriptor_t*)pBuffer;

    gds  = page % cTlcPage; // Subpage
    page = page / cTlcPage; // WL
    plss = gds + 1;         // One-Based

    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
    if (gOpenRow[actDie] == paa.rough.row)
    {
        pTemp->descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsRegRead].msPtr;
    }
    else
    {
        //u-seq set by One time ini
        gOpenRow[actDie] = paa.rough.row;
    }
    #endif

    pTemp->descBase.dw[0]   = NAND_DESC_DW0(pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, 0, lun, pFclCmd->attributes.bits.trackId);
    pTemp->descBase.dw[9]   = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[dataFmt].ecuFmtXferSize * ofst), gds);
    pTemp->dioAdditField[0] = SET_NAND_ROW_ADDR(lun, pFclCmd->pMediaCtx->u.l2p.fields.block, plane, page);

    pTemp->descBase.field.HOST_CMD_INDEX     = pFclCmd->pMediaCtx->hostCmdIndex;
    pTemp->descBase.field.TRANSFER_DATA_SIZE = pFclCmd->pMediaCtx->auCount;
    pTemp->descBase.field.AU_FMT             = dataFmt;
    pTemp->descBase.field.ST_AUSS_IDX        = ofst;
    pTemp->descBase.field.PLSS               = plss;

    if (pFclCmd->pMediaCtx->zlCmd == 1)
    {
        pTemp->descBase.field.DETP             = cDsmDescTypeZeroRead;
        pTemp->descBase.field.ISOLATION_SET_ID = cDsmDescTypeZeroRead;
        pTemp->descBase.field.PC_PTR           = cDsmDescTypeZeroRead;
    }

    pTemp->descBase.field.descriptorType.operate.ST_AU_ID = pFclCmd->pMediaCtx->auIdx;

    /// IPR ENABLE
    #if (NAND_AIPR_FEATURE == ENABLE)
    pTemp->descBase.field.IT_ID = plane;
    #endif

    /// Raid Setting
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    pTemp->descBase.field.RIM        = pFclCmd->pMediaCtx->raidInfo.rim;
    pTemp->descBase.field.ST_RAID_ID = pFclCmd->pMediaCtx->raidInfo.startRaidId;
    pTemp->descBase.field.RAID_CMD   = pFclCmd->pMediaCtx->raidInfo.raidCmd;
    #endif

    #if (MEDIA_SUSPEND == FEATURE_SUPPORTED)
    if (pFclCmd->attributes.bits.suspendEnable) pTemp->descBase.field.EE_ENABLE |= B_1;
    #endif

    #if (MEDIA_SUSPEND_DBG == ENABLE)
    if (pFclCmd->pMediaCtx->notiQueueEnable) pTemp->descBase.field.JSE = 1;
    #else
    if (pFclCmd->pMediaCtx->notiQueueEnable) pTemp->descBase.field.ASE = 1;
    #endif

    Debug_Log(cLogMedia, cLogDebug, ("[HWLL TLC] %dP TID:%d. HostCmdId:0x%X ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X wl:0x%X offset:0x%X\n",
                                    pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
                                    pFclCmd->pMediaCtx->hostCmdIndex, pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                    pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset));

    #if (MEDIA_ERROR_INJECTION_READ_ENABLE == TRUE) && (!(NPD_FEATURE_TEST))
    FioJob_t *pJob = (FioJob_t *)pFclCmd->jobIdx;
    if ((pJob->reqHdr.op == cReqMediaRead) && (pFclCmd->pMediaCtx->zlCmd != 1) && (((uint32_t)RAND() % smEJFreq) == 0))
    {
        #if METADATA_FUNC_SUPPORT
        if (pJob->reqHdr.auFmt == cMediaAuFmtE2e4KBAux8BHMeta)
        {
            if( ((pFclCmd->pMediaCtx->auCount == 1) && (pFclCmd->pMediaCtx->u.l2p.fields.offset < 3)) ||
                ((pFclCmd->pMediaCtx->auCount == 2) && (pFclCmd->pMediaCtx->u.l2p.fields.offset < 2)) ||
                ((pFclCmd->pMediaCtx->auCount == 3) && (pFclCmd->pMediaCtx->u.l2p.fields.offset < 1)))
            {
                pTemp->descBase.dw[9] = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * pFclCmd->pMediaCtx->u.l2p.fields.offset + 0x8), gds);
                Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] [HWLL TLC READ ERR] JOP:%d %dP TID:%d. CID:%3d ch:0x%1X ce:0x%1X lun:0x%1X plane:0x%1X block:0x%4X wl:0x%4X offset:0x%1X C:0x%1x AuFmt:%d\n",
                                    HalCpu_GetCoreId(), pJob->fid, pJob->reqHdr.op,
                                    pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
                                    pFclCmd->pMediaCtx->hostCmdIndex, pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                    pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset, pFclCmd->pMediaCtx->auCount, pFclCmd->pMediaCtx->dataFormat));
            }
        }
        else
        #endif
        {
            pTemp->descBase.dw[9] = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * pFclCmd->pMediaCtx->u.l2p.fields.offset + 0x8), gds);
            Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] [HWLL TLC READ ERR] JOP:%d %dP TID:%d. CID:%3d ch:0x%1X ce:0x%1X lun:0x%1X plane:0x%1X block:0x%4X wl:0x%4X offset:0x%1X C:0x%1x AuFmt:%d\n",
                                HalCpu_GetCoreId(), pJob->fid, pJob->reqHdr.op,
                                pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
                                pFclCmd->pMediaCtx->hostCmdIndex, pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset, pFclCmd->pMediaCtx->auCount,pFclCmd->pMediaCtx->dataFormat));
        }
    }
    #endif

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit FWLL TLC Read.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitFWLLTlcRead(void* pData)
{
    FclCmd_t*        pFclCmd  = (FclCmd_t *)pData;
    uint32_t         descLen  = 11; //GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    FctDescriptor_t* pTemp    = NULL;
    uint32_t*        pBuffer  = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t         gds      = 0, plss = 0;
    uint32_t         dataFmt  = pFclCmd->pMediaCtx->dataFormat;
    uint32_t         lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
    uint32_t         plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
    uint32_t         page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
    uint32_t         ofst     = pFclCmd->pMediaCtx->u.l2p.fields.offset;

    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
    Paa_t    paa    = {.all=0};
    uint16_t actDie = 0;
    paa.b.page      = pFclCmd->pMediaCtx->u.l2p.fields.page;
    paa.b.plane     = pFclCmd->pMediaCtx->u.l2p.fields.plane;
    paa.b.block     = pFclCmd->pMediaCtx->u.l2p.fields.block;
    actDie          = DESC_GET_OPENROW_IDX(pFclCmd->pMediaCtx->u.l2p.fields.plane, LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel));
    #endif

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }

    MEM_COPY(pBuffer, &gDescFwllTlcSpRead, sizeof(uint32_t) * descLen);

    pTemp = (FctDescriptor_t*)pBuffer;

    gds  = page % cTlcPage; // Subpage
    page = page / cTlcPage; // WL
    plss = gds + 1;         // One-Based

    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
    if (gOpenRow[actDie] == paa.rough.row)
    {
        pTemp->descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsRegRead].msPtr;
    }
    else
    {
        //u-seq set by One time ini
        gOpenRow[actDie] = paa.rough.row;
    }
    #endif

    pTemp->descBase.dw[0]   = NAND_DESC_DW0(pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, 0, lun, pFclCmd->attributes.bits.trackId);
    pTemp->descBase.dw[9]   = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[dataFmt].ecuFmtXferSize * ofst), gds);
    pTemp->dioAdditField[0] = SET_NAND_ROW_ADDR(lun, pFclCmd->pMediaCtx->u.l2p.fields.block, plane, page);

    pTemp->descBase.field.TRANSFER_DATA_SIZE = pFclCmd->pMediaCtx->auCount;
    pTemp->descBase.field.AU_FMT             = dataFmt;
    pTemp->descBase.field.ST_AUSS_IDX        = ofst;
    pTemp->descBase.field.PLSS               = plss;

    pTemp->descBase.field.descriptorType.operate.MMH      = pFclCmd->pMediaCtx->MMH;
    pTemp->descBase.field.descriptorType.operate.ST_AU_ID = pFclCmd->pMediaCtx->auIdx;///u.l2p.fields.offset move to FIO_SET_ERR_BMP()///

    if(pFclCmd->pMediaCtx->ssdResourceLink)
    {
        FclLib_FlcSetSsd(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer);
    }

    /// IPR ENABLE
    #if (NAND_AIPR_FEATURE == ENABLE)
    pTemp->descBase.field.IT_ID = plane;
    #endif

    /// Raid Setting
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    pTemp->descBase.field.RIM        = pFclCmd->pMediaCtx->raidInfo.rim;
    pTemp->descBase.field.ST_RAID_ID = pFclCmd->pMediaCtx->raidInfo.startRaidId;
    pTemp->descBase.field.RAID_CMD   = pFclCmd->pMediaCtx->raidInfo.raidCmd;
    #endif

    #if (MEDIA_SUSPEND == FEATURE_SUPPORTED)
    if (pFclCmd->attributes.bits.suspendEnable) pTemp->descBase.field.EE_ENABLE |= B_1;
    #endif

    #if (MEDIA_SUSPEND_DBG == ENABLE)
    if (pFclCmd->pMediaCtx->notiQueueEnable) pTemp->descBase.field.JSE = 1;
    #else
    if (pFclCmd->pMediaCtx->notiQueueEnable) pTemp->descBase.field.ASE = 1;
    #endif

    // Debug_Log(cLogMedia, cLogDebug, ("[FWLL TLC] %dP TID:%d. HostCmdId:0x%X ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X wl:0x%X offset:0x%X\n",
    //                                 pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
    //                                 pFclCmd->pMediaCtx->hostCmdIndex, pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
    //                                 pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset));

    #if (MEDIA_ERROR_INJECTION_READ_ENABLE == TRUE)
    FioJob_t *pJob = (FioJob_t *)pFclCmd->jobIdx;
    #if (NPD_FEATURE_TEST)
    if ((pJob->reqHdr.op >= cReqMediaNpdPatrolRead && pJob->reqHdr.op <= cReqMediaNpdTypeReadEnd) && (((uint32_t)RAND() % smEJFreq) == 0))
    #else
    if ((pJob->reqHdr.op == cReqMediaRead) && (((uint32_t)RAND() % smEJFreq) == 0))
    #endif
    // if ((pJob->reqHdr.op == cReqMediaReadGc && pJob->sq.css == BUFF2BE_GCREAD) && (((uint32_t)RAND() % smEJFreq) == 0))
    // if ((pJob->reqHdr.op == cReqMediaReadP2l && pJob->sq.css == BUFF2BE_P2LREAD) && (((uint32_t)RAND() % smEJFreq) == 0))
    {
        #if METADATA_FUNC_SUPPORT
        if ((pJob->reqHdr.auFmt != cMediaAuFmtE2e4KBAux8BHMeta) && (pJob->reqHdr.auFmt != cMediaAuFmtNpdPr4KBAux8BHMeta))
        #endif
            pTemp->descBase.dw[9] = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * pFclCmd->pMediaCtx->u.l2p.fields.offset + 0x8), gds);
        Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] [FWLL TLC READ ERR] JOP:%d %dP TID:%d. CID:%3d ch:0x%1X ce:0x%1X lun:0x%1X plane:0x%1X block:0x%4X wl:0x%4X offset:0x%1X C:0x%1x\n",
                                HalCpu_GetCoreId(), pJob->fid, pJob->reqHdr.op,
                                pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
                                pFclCmd->pMediaCtx->hostCmdIndex, pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset, pFclCmd->pMediaCtx->auCount));
    }

    #if (MEDIA_ERROR_INJECTION_RAID_ERR_ENABLE)
    if ((pJob->reqHdr.op == cReqMediaRaidXOR) && (((uint32_t)RAND() % (smEJFreq & 0xFF)) == 0))
    {
        #if METADATA_FUNC_SUPPORT
        if ((pJob->reqHdr.auFmt != cMediaAuFmtE2e4KBAux8BHMeta) && (pJob->reqHdr.auFmt != cMediaAuFmtNpdPr4KBAux8BHMeta))
        #endif
            pTemp->descBase.dw[9] = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * pFclCmd->pMediaCtx->u.l2p.fields.offset + 0x8), gds);
        Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] [FWLL TLC XOR  ERR] JOP:%d %dP TID:%d. CID:%3d ch:0x%1X ce:0x%1X lun:0x%1X plane:0x%1X block:0x%4X wl:0x%4X offset:0x%1X C:0x%1x\n",
                                HalCpu_GetCoreId(), pJob->fid, pJob->reqHdr.op,
                                pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
                                pFclCmd->pMediaCtx->hostCmdIndex, pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset, pFclCmd->pMediaCtx->auCount));
    }
    #endif
    #endif

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit FWLL SLC Read.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSlcRead(void* pData)
{
    FclCmd_t*        pFclCmd = (FclCmd_t *)pData;
    uint32_t         descLen = 11; //GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    FctDescriptor_t* pTemp;
    uint32_t*        pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t         page    = pFclCmd->pMediaCtx->u.l2p.fields.page, gds = 0, plss = 0;

    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
    Paa_t    paa    = {.all=0};
    uint16_t actDie = 0;
    paa.b.page      = pFclCmd->pMediaCtx->u.l2p.fields.page;
    paa.b.plane     = pFclCmd->pMediaCtx->u.l2p.fields.plane;
    paa.b.block     = pFclCmd->pMediaCtx->u.l2p.fields.block;
    actDie          = DESC_GET_OPENROW_IDX(pFclCmd->pMediaCtx->u.l2p.fields.plane, LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel));
    #endif

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }

    MEM_COPY(pBuffer, &gDescFwllSlcSpRead, sizeof(uint32_t) * descLen);

    pTemp = (FctDescriptor_t*)pBuffer;

    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
    if (gOpenRow[actDie] == paa.rough.row)
    {
        pTemp->descBase.field.MICRO_SEQ_PT = gMicroSeqTbl[cMsRegRead].msPtr;
    }
    else
    {
        //u-seq set by One time ini
        gOpenRow[actDie] = paa.rough.row;
    }
    #endif

    gds  = 3;
    plss = 1;    //   align to cTsbTlcPlss

    pTemp->descBase.dw[0]   = NAND_DESC_DW0(pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, 0, pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->attributes.bits.trackId);
    pTemp->descBase.dw[9]   = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * pFclCmd->pMediaCtx->u.l2p.fields.offset), gds);
    pTemp->dioAdditField[0] = SET_NAND_ROW_ADDR(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.block, pFclCmd->pMediaCtx->u.l2p.fields.plane, page);

    pTemp->descBase.field.TRANSFER_DATA_SIZE = pFclCmd->pMediaCtx->auCount;
    pTemp->descBase.field.AU_FMT             = pFclCmd->pMediaCtx->dataFormat;
    pTemp->descBase.field.ST_AUSS_IDX        = pFclCmd->pMediaCtx->u.l2p.fields.offset;
    pTemp->descBase.field.PLSS               = plss;

    pTemp->descBase.field.descriptorType.operate.MMH      = pFclCmd->pMediaCtx->MMH;

    if (pFclCmd->pMediaCtx->ssdResourceLink)
    {
        FclLib_FlcSetSsd(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer);
    }

    /// IPR ENABLE
    #if (NAND_AIPR_FEATURE == ENABLE)
    pTemp->descBase.field.IT_ID = pFclCmd->pMediaCtx->u.l2p.fields.plane;
    #endif

    /// Raid Setting
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    pTemp->descBase.field.RIM        = pFclCmd->pMediaCtx->raidInfo.rim;
    pTemp->descBase.field.ST_RAID_ID = pFclCmd->pMediaCtx->raidInfo.startRaidId;
    pTemp->descBase.field.RAID_CMD   = pFclCmd->pMediaCtx->raidInfo.raidCmd;
    #endif

    #if (MEDIA_SUSPEND == FEATURE_SUPPORTED)
    if (pFclCmd->attributes.bits.suspendEnable) pTemp->descBase.field.EE_ENABLE |= B_1;
    #endif

    if (pFclCmd->pMediaCtx->notiQueueEnable) pTemp->descBase.field.ASE = 1;

    Debug_Log(cLogMedia, cLogDebug, ("[SLC IPR] %dP TID:%d. HostCmdId:0x%X ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X wl:0x%X offset:0x%X CMD|%d STID|%d\n",
                                    pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
                                    pFclCmd->pMediaCtx->hostCmdIndex, pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                    pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset,
                                    pTemp->descBase.field.RAID_CMD, pTemp->descBase.field.ST_RAID_ID));

    #if (MEDIA_ERROR_INJECTION_READ_ENABLE == TRUE)
    FioJob_t *pJob = (FioJob_t *)pFclCmd->jobIdx;
    if (((pJob->reqHdr.op == cReqMediaReadSlc) && (pJob->sq.css == CACHE_PLPSYSINFO)) && (((uint32_t)RAND() % smEJFreq) == 0))
    // if ((pJob->reqHdr.op == cReqMediaReadSlc) && (((uint32_t)RAND() % smEJFreq) == 0))
    {
        #if METADATA_FUNC_SUPPORT
        if (pJob->reqHdr.auFmt != cMediaAuFmtE2e4KBAux8BHMeta)
        #endif
            pTemp->descBase.dw[9] = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * pFclCmd->pMediaCtx->u.l2p.fields.offset + 0x8), gds);
        Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] [FWLL SLC READ ERR] JOP:%d %dP TID:%d. CID:%3d ch:0x%1X ce:0x%1X lun:0x%1X plane:0x%1X block:0x%4X wl:0x%4X offset:0x%1X C:0x%1x\n",
                                HalCpu_GetCoreId(), pJob->fid, pJob->reqHdr.op,
                                pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
                                pFclCmd->pMediaCtx->hostCmdIndex, pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset, pFclCmd->pMediaCtx->auCount));
    }

    // if ((pJob->reqHdr.op == cReqMediaRaidXOR) && (pJob->sq.setErr))
    // {
    //     pTemp->descBase.dw[9] = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * pFclCmd->pMediaCtx->u.l2p.fields.offset+0x8), gds);
    //     Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] [FWLL SLC XOR  ERR] JOP:%d %dP TID:%d. CID:%3d ch:0x%1X ce:0x%1X lun:0x%1X plane:0x%1X block:0x%4X wl:0x%4X offset:0x%1X C:0x%1x\n",
    //                             HalCpu_GetCoreId(), pJob->fid, pJob->reqHdr.op,
    //                             pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
    //                             pFclCmd->pMediaCtx->hostCmdIndex, pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
    //                             pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset, pFclCmd->pMediaCtx->auCount));
    // }
    #endif

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Single Plane Slc Touch Read (without data transfer).\n

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSlcTouchRead(void* pData)
{
    uint32_t            descLen      = 11;
    FclCmd_t*           pFclCmd      = (FclCmd_t *)pData;
    FctDescriptor_t*    pTemp;
    uint32_t*           pBuffer      = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t            channel      = pFclCmd->pMediaCtx->u.l2p.fields.channel;
    uint32_t            ce           = pFclCmd->pMediaCtx->u.l2p.fields.ce;
    uint32_t            lun          = pFclCmd->pMediaCtx->u.l2p.fields.lun;
    uint32_t            block        = pFclCmd->pMediaCtx->u.l2p.fields.block;
    uint32_t            plane        = pFclCmd->pMediaCtx->u.l2p.fields.plane;
    uint32_t            wl           = pFclCmd->pMediaCtx->u.l2p.fields.page / cTlcPage;
    uint32_t            gds          = 3; ///< select Register A2 3
    uint32_t            plss         = 1; ///< cTsbTlcPlss        1


    MEM_COPY(pBuffer, &gDescSlcSpTouchRead , sizeof(uint32_t) * descLen);

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        pTemp = (FctDescriptor_t *)pBuffer;

        // ///< dw0
        pTemp->descBase.dw[0]                    = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);

        // ///< dw3
        pTemp->descBase.field.TRANSFER_DATA_SIZE = 0;

        // ///< dw4
        pTemp->descBase.field.PLSS               = plss;

        // ///< dw7
        pTemp->descBase.field.AU_FMT             = pFclCmd->pMediaCtx->dataFormat;

        // ///< dw9
        pTemp->descBase.dw[9]                    = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * 0), (gds));

        // ///< dw10 (Nand Row Address)
        pTemp->dioAdditField[0]                  = SET_NAND_ROW_ADDR(lun, block, plane, wl);

        /// IPR ENABLE
        #if (NAND_AIPR_FEATURE == ENABLE)
        pTemp->descBase.field.IT_ID = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        #endif

        Debug_Log(cLogMedia, cLogDebug, ("[NPD] Npd_TouchRead_DSM ch.ce.lun.pl.blk wl|%4x.%2x.%2x.%2x.%4x.%4x\n", channel, ce, lun,plane, block,wl));

        #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
        uint16_t actDie = DESC_GET_OPENROW_IDX(0, LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel));
        MEM_SET(&gOpenRow[actDie], BYTE_MASK, (sizeof(uint32_t)*gNfInfo.numPlane));
        #endif

        #if 0
        for (int i = 0; i < 11;i++)
        {
            if(i==10)
            {
                D_PRINTF("Row_Addr=%08X\r\n", pTemp->dioAdditField[0]);
            }
            else
            {
                D_PRINTF("DW[%d]=%X\r\n", i,pTemp->descBase.dw[i]);
            }
        }
        #endif
    }

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Multi Plane Read.\n

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitMpRead(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t ram = 1; //0:Incremental Row Address Mode, 1:Random Row Address Mode
    uint32_t nagd = 0;
    uint32_t descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t dwIndex;
    uint8_t  MMH = pFclCmd->pMediaCtx->MMH;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t offset = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        uint32_t channel = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t microSeq = 0;
        uint32_t gds = 0;
        uint32_t plss = 0;
        uint32_t dwIndex;
        DsmDescType_t dsmType = cDsmDescTypeRead;

        if((cXferHwll == pFclCmd->pMediaCtx->flowCtrl))
        {
            if (pFclCmd->pMediaCtx->zlCmd == 1)
            {
                dsmType = cDsmDescTypeZeroRead;
            }

            // The additional requirment for A1 bitfile
            // Case 1: if ZL read with meta size equal to 0, then MMH must set to 2 or 3
            // Case 2: if HWLL normal read with meta size equal to 0, then MMH must set to 2 or 3
            if (gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].mediaMetadataSize == 0)
            {
                MMH = 3;
            }
        }

        if (pFclCmd->pMediaCtx->xlcMode == cNonSlcMode) ///< TLC mode
        {
            // FIXME add ELS case
            microSeq = gMicroSeqTbl[cMsMpTlcRead].msPtr; // Fill the prefix in the register and pointed by the Micro Sequence
            page = page / cTlcPage;
            uint32_t subPage = pFclCmd->pMediaCtx->u.l2p.fields.page % cTlcPage;
            if (subPage == 0)
            {
                gds = 0;
            }
            else if (subPage == 1)
            {
                gds = 1;
            }
            else
            {
                gds = 2;
            }
            plss = ((subPage + 1) << 2) |(subPage + 1);  // Align to cTsbTlcPlss
        }
        else ///< SLC mode
        {
            // FIXME add ELS case
            microSeq = gMicroSeqTbl[cMsMpSlcRead].msPtr;
            gds = 3;
            plss = 5; //1 << 2 | 1;   Align to cTsbTlcPlss
        }
        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, dsmType, dsmType);

        if (pFclCmd->pMediaCtx->notiQueueEnable)
        {
            *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, (NAND_MP_READ_BASE_DW2 | NAND_DES_DW2_ASE));
        }
        else
        {
            *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_MP_READ_BASE_DW2);
        }

        *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId, pFclCmd->pMediaCtx->auCount, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(plss, 0, offset);

        if (cXferHwll != pFclCmd->pMediaCtx->flowCtrl)
        {
            *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegReadMode), MMH, NAND_MP_READ_BASE_DW5, 0, 0);
            FclLib_FlcSetSsd(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer);
        }
        else
        {
            *pBuffer++ = NAND_DESC_DW5(ENABLE, HWLL_SEG_INDEX, MMH, NAND_MP_READ_BASE_DW5, 0, 0);
        }

        *pBuffer++ = NAND_DESC_DW6(pFclCmd->pMediaCtx->auIdx);
        *pBuffer++ = NAND_DESC_DW7(0, dsmType, gPccAction, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut1, 0, 0, NAND_MP_READ_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8((BIT(2) | (pFclCmd->attributes.bits.suspendEnable << 1)), 0, microSeq);
        //The GDS 0 corresponding to the generic data register is set with 0xA2030201
        *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * offset), gds);

        uint32_t rowAddrCnt = ram ? (pFclCmd->pMediaCtx->planeCount) : 1;

        for (dwIndex = 10; dwIndex < descLen; dwIndex++)
        {
            if ((dwIndex - 10) < rowAddrCnt)
            {
                *pBuffer++ = SET_NAND_ROW_ADDR(lun, block, (plane + (dwIndex - 10)), page);
            }
        }
    }

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit SLC Single-Plane Write.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSlcSpWrite(void* pData)
{
    FclCmd_t*        pFclCmd = (FclCmd_t *)pData;
    uint32_t         descLen = 11; //GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    FctDescriptor_t* pTemp;
    uint32_t*        pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t         page    = pFclCmd->pMediaCtx->u.l2p.fields.page, ssdIndex;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }

    MEM_COPY(pBuffer, &gDescSlcSpWrite, sizeof(uint32_t) * descLen);

    pTemp = (FctDescriptor_t*)pBuffer;

    pTemp->descBase.dw[0]   = NAND_DESC_DW0(pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, 0, pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->attributes.bits.trackId);
    pTemp->descBase.dw[9]   = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * pFclCmd->pMediaCtx->u.l2p.fields.offset), 0);
    pTemp->dioAdditField[0] = SET_NAND_ROW_ADDR(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.block, pFclCmd->pMediaCtx->u.l2p.fields.plane, page);

    pTemp->descBase.field.TRANSFER_DATA_SIZE = pFclCmd->pMediaCtx->auCount;
    pTemp->descBase.field.ST_AUSS_IDX        = pFclCmd->pMediaCtx->u.l2p.fields.offset;
    pTemp->descBase.field.AU_FMT             = pFclCmd->pMediaCtx->dataFormat;

    pTemp->descBase.field.descriptorType.operate.MMH = pFclCmd->pMediaCtx->MMH;

    ssdIndex = FclLib_FlcSetSsd(cFlcSegWriteMode, pFclCmd->pMediaCtx->pBuffer);

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    pTemp->descBase.field.descriptorType.operate.START_SSD_PT = ssdIndex;
    #endif

    /// Raid Setting
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    pTemp->descBase.field.RIM        = pFclCmd->pMediaCtx->raidInfo.rim;
    pTemp->descBase.field.ST_RAID_ID = pFclCmd->pMediaCtx->raidInfo.startRaidId;
    pTemp->descBase.field.RAID_CMD   = pFclCmd->pMediaCtx->raidInfo.raidCmd;
    #endif

    Debug_Log(cLogMedia, cLogDebug, ("[Sp SLC Write] %dP TID:%d. ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X wl:0x%X offset:0x%X\n",
                                    pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
                                    pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                    pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset));

    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
    uint16_t actDie = DESC_GET_OPENROW_IDX(0, LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel));
    MEM_SET(&gOpenRow[actDie], BYTE_MASK, (sizeof(uint32_t)*gNfInfo.numPlane));
    #endif

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit TLC Single-Plane Write.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitTlcSpWrite(void* pData)
{
    FclCmd_t*        pFclCmd  = (FclCmd_t *)pData;
    uint32_t         descLen  = 11; //GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    FctDescriptor_t* pTemp;
    uint32_t*        pBuffer  = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t         page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
    uint32_t         lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun, ssdIndex;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }

    MEM_COPY(pBuffer, &gDescTlcSpWrite, sizeof(uint32_t) * descLen);

    pTemp = (FctDescriptor_t*)pBuffer;

    page = page / cTlcPage;

    #if (MEDIA_SUSPEND == FEATURE_SUPPORTED)
    if (pFclCmd->attributes.bits.suspendEnable)
    {
        //pTemp->descBase.field.EE_ENABLE    |= B_1;
        pTemp->descBase.field.MICRO_SEQ_PT  = gMicroSeqTbl[cMsSpTlcWriteWithPsEnable].msPtr;
        pTemp->descBase.field.EEP           = lun; // lun N mapping to cNfidEceLut N
    }
    #endif

    pTemp->descBase.dw[0]   = NAND_DESC_DW0(pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, 0, pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->attributes.bits.trackId);
    pTemp->descBase.dw[9]   = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * pFclCmd->pMediaCtx->u.l2p.fields.offset), 0);
    pTemp->dioAdditField[0] = SET_NAND_ROW_ADDR(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.block, pFclCmd->pMediaCtx->u.l2p.fields.plane, page);

    pTemp->descBase.field.TRANSFER_DATA_SIZE = pFclCmd->pMediaCtx->auCount;
    pTemp->descBase.field.ST_AUSS_IDX        = pFclCmd->pMediaCtx->u.l2p.fields.offset;
    pTemp->descBase.field.AU_FMT             = pFclCmd->pMediaCtx->dataFormat;

    pTemp->descBase.field.descriptorType.operate.MMH = pFclCmd->pMediaCtx->MMH;

    ssdIndex = FclLib_FlcSetSsd(cFlcSegWriteMode, pFclCmd->pMediaCtx->pBuffer);

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    pTemp->descBase.field.descriptorType.operate.START_SSD_PT = ssdIndex;
    pTemp->descBase.field.RIM        = pFclCmd->pMediaCtx->raidInfo.rim;
    pTemp->descBase.field.ST_RAID_ID = pFclCmd->pMediaCtx->raidInfo.startRaidId;
    pTemp->descBase.field.RAID_CMD   = pFclCmd->pMediaCtx->raidInfo.raidCmd;
    #endif

    Debug_Log(cLogMedia, cLogDebug, ("[Sp TLC Write] %dP TID:%d. ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X wl:0x%X offset:0x%X\n",
                                    pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
                                    pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                    pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset));

    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
    uint16_t actDie = DESC_GET_OPENROW_IDX(0, LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel));
    MEM_SET(&gOpenRow[actDie], BYTE_MASK, (sizeof(uint32_t)*gNfInfo.numPlane));
    #endif

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit SLC Multi-Plane Write.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSlcMpWrite(void* pData)
{
    FclCmd_t*        pFclCmd = (FclCmd_t *)pData;
    uint32_t         descLen = GET_DESC_LEN_DW(1, pFclCmd->pMediaCtx->planeCount, 0);
    FctDescriptor_t* pTemp;
    uint32_t*        pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t         page    = pFclCmd->pMediaCtx->u.l2p.fields.page, block = 0, plane = 0, ssdIndex;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }

    MEM_COPY(pBuffer, &gDescSlcMpWrite, sizeof(uint32_t) * descLen);

    pTemp = (FctDescriptor_t*)pBuffer;

    pTemp->descBase.dw[0]   = NAND_DESC_DW0(pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, 0, pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->attributes.bits.trackId);
    pTemp->descBase.dw[9]   = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * pFclCmd->pMediaCtx->u.l2p.fields.offset), 0);

    pTemp->descBase.field.TRANSFER_DATA_SIZE = pFclCmd->pMediaCtx->auCount;
    pTemp->descBase.field.ST_AUSS_IDX        = pFclCmd->pMediaCtx->u.l2p.fields.offset;
    pTemp->descBase.field.AU_FMT             = pFclCmd->pMediaCtx->dataFormat;
    pTemp->descBase.field.NUM_PL             = pFclCmd->pMediaCtx->planeCount - 1;

    pTemp->descBase.field.descriptorType.operate.MMH = pFclCmd->pMediaCtx->MMH;

    ssdIndex = FclLib_FlcSetSsd(cFlcSegWriteMode, pFclCmd->pMediaCtx->pBuffer);

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    pTemp->descBase.field.descriptorType.operate.START_SSD_PT = ssdIndex;
    pTemp->descBase.field.RIM        = pFclCmd->pMediaCtx->raidInfo.rim;
    pTemp->descBase.field.ST_RAID_ID = pFclCmd->pMediaCtx->raidInfo.startRaidId;
    pTemp->descBase.field.RAID_CMD   = pFclCmd->pMediaCtx->raidInfo.raidCmd;
    #endif

    //// Multi-Plane SLC-mode only Support 4-Plane Erase
    for (uint8_t idx = 0; idx < pFclCmd->pMediaCtx->planeCount; idx++)
    {
        plane = idx;

        if      (plane == 0) block = pFclCmd->pMediaCtx->u.l2p.fields.block;
        else if (plane == 1) block = pFclCmd->pMediaCtx->u.l2p.fields.blockP1;
        #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
        else if (plane == 2) block = pFclCmd->pMediaCtx->u.l2p.fields.blockP2;
        else if (plane == 3) block = pFclCmd->pMediaCtx->u.l2p.fields.blockP3;
        #endif

        pTemp->dioAdditField[idx] = SET_NAND_ROW_ADDR(pFclCmd->pMediaCtx->u.l2p.fields.lun, block, plane, page);
    }

    if (pFclCmd->pMediaCtx->auCount > (NAND_AUS_PER_PAGE * gNfInfo.numPlane)) // prevent RAID XOR hang aftr fake plp
    {
        pTemp->descBase.field.NPLV = cDsmDescNand3PageLevel;
    }
    Debug_Log(cLogMedia, cLogDebug, ("[Mp SLC Write] %dP TID:%d. ch:0x%X ce:0x%X lun:0x%X block:0x%X wl:0x%X offset:0x%X\n",
                                    pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
                                    pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                    pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset));

    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
    uint16_t actDie = DESC_GET_OPENROW_IDX(0, LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel));
    MEM_SET(&gOpenRow[actDie], BYTE_MASK, (sizeof(uint32_t)*gNfInfo.numPlane));
    #endif

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit TLC Multi-Plane Write.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitTlcMpWrite(void* pData)
{
    FclCmd_t*        pFclCmd    = (FclCmd_t *)pData;
    uint32_t         planeCount = pFclCmd->pMediaCtx->planeCount;
    uint32_t         dataFormat = pFclCmd->pMediaCtx->dataFormat;
    uint32_t         ofst       = pFclCmd->pMediaCtx->u.l2p.fields.offset;
    uint32_t         page       = pFclCmd->pMediaCtx->u.l2p.fields.page;
    uint32_t         lun        = pFclCmd->pMediaCtx->u.l2p.fields.lun;
    uint32_t         plBmp      = pFclCmd->pMediaCtx->u.l2p.fields.plBmp;
    uint32_t         plane      = 0;
    uint32_t         idx        = 0;
    uint32_t         ssdIndex   = 0;
    uint32_t         descLen    = GET_DESC_LEN_DW(1, planeCount, 0);
    uint32_t*        pBuffer    = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    FctDescriptor_t* pTemp      = NULL;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }

    MEM_COPY(pBuffer, &gDescTlcMpWrite, sizeof(uint32_t) * descLen);

    pTemp = (FctDescriptor_t*)pBuffer;

    page = page / cTlcPage;

    #if (MEDIA_SUSPEND == FEATURE_SUPPORTED)
    if (pFclCmd->attributes.bits.suspendEnable)
    {
        //pTemp->descBase.field.EE_ENABLE    |= B_1;
        pTemp->descBase.field.MICRO_SEQ_PT  = gMicroSeqTbl[cMsMpTlcWriteWithPsEnable].msPtr;
        pTemp->descBase.field.EEP           = lun; // lun N mapping to cNfidEceLut N
    }
    #endif

    pTemp->descBase.dw[0]   = NAND_DESC_DW0(pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, 0, lun, pFclCmd->attributes.bits.trackId);
    pTemp->descBase.dw[9]   = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[dataFormat].ecuFmtXferSize * ofst), 0);

    pTemp->descBase.field.TRANSFER_DATA_SIZE = pFclCmd->pMediaCtx->auCount;
    pTemp->descBase.field.AU_FMT             = dataFormat;
    pTemp->descBase.field.ST_AUSS_IDX        = ofst;
    pTemp->descBase.field.NUM_PL             = planeCount - 1;

    pTemp->descBase.field.descriptorType.operate.MMH = pFclCmd->pMediaCtx->MMH;

    #if (MEDIA_SUSPEND_DBG == ENABLE)
    if (pFclCmd->pMediaCtx->notiQueueEnable) pTemp->descBase.field.JSE = 1;
    #endif

    ssdIndex = FclLib_FlcSetSsd(cFlcSegWriteMode, pFclCmd->pMediaCtx->pBuffer);

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    pTemp->descBase.field.descriptorType.operate.START_SSD_PT = ssdIndex;
    pTemp->descBase.field.RIM        = pFclCmd->pMediaCtx->raidInfo.rim;
    pTemp->descBase.field.ST_RAID_ID = pFclCmd->pMediaCtx->raidInfo.startRaidId;
    pTemp->descBase.field.RAID_CMD   = pFclCmd->pMediaCtx->raidInfo.raidCmd;
    #endif

    for (idx = 0; idx < planeCount; idx++)
    {
        #if ((VPINFO_ENABLE == TRUE)||((_NAND_TYPE_ == NAND_3DTLC_4PL) && (CHK_FW_TYPE(FW_AGING))))
        plane = FFS(plBmp);
        BIT_CLR(plBmp, BIT(plane));
        pTemp->dioAdditField[idx] = SET_NAND_ROW_ADDR(lun, pFclCmd->pMediaCtx->u.l2p.fields.block, plane, page);
        #else
        pTemp->dioAdditField[idx] = SET_NAND_ROW_ADDR(lun, pFclCmd->pMediaCtx->u.l2p.fields.block, idx, page);
        #endif
    }

    // Debug_Log(cLogMedia, cLogDebug, ("[Mp TLC Write] %dP TID:%d. ch:0x%X ce:0x%X lun:0x%X block:0x%X wl:0x%X offset:0x%X\n",
    //                                 pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
    //                                 pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
    //                                 pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset));

    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
    uint16_t actDie = DESC_GET_OPENROW_IDX(0, LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel));
    MEM_SET(&gOpenRow[actDie], BYTE_MASK, (sizeof(uint32_t)*gNfInfo.numPlane));
    #endif

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Single Plane Page Register Read.\n

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSpPageRegRead(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t ram = 0; // 0: Incremental Row Address Mode, 1: Random Row Address Mode
    uint32_t nagd = 0;
    uint32_t descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t plss = 0;
    uint8_t  MMH = pFclCmd->pMediaCtx->MMH;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t offset = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        uint32_t channel = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t microSeq = 0;
        DsmDescType_t dsmType = cDsmDescTypeRead;
        if ((cXferHwll == pFclCmd->pMediaCtx->flowCtrl) && (pFclCmd->pMediaCtx->zlCmd == 1))
        {
            dsmType = cDsmDescTypeZeroRead;
        }
        Debug_Log(cLogMedia, cLogDebug, ("[RegR] HostCmdId:0x%X ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X page:0x%X offset:0x%X\n",pFclCmd->pMediaCtx->hostCmdIndex, channel, ce, lun, plane, block, page, offset));

        if (pFclCmd->pMediaCtx->xlcMode == cNonSlcMode) ///< TLC mode
        {
            uint32_t subPage = pFclCmd->pMediaCtx->u.l2p.fields.page % cTlcPage;

            page = page / cTlcPage;
            plss = subPage + 1;    //   align to cTsbTlcPlss
        }
        else ///< SLC mode
        {
            plss = 1;              //   align to cTsbTlcPlss
        }

        // Initialize uSeq pointer
        microSeq = gMicroSeqTbl[cMsRegRead].msPtr;

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, dsmType);
        if (pFclCmd->pMediaCtx->notiQueueEnable)
        {
            *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, (NAND_SP_READ_BASE_DW2 | NAND_DES_DW2_ASE));
        }
        else
        {
            *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_SP_READ_BASE_DW2);
        }
        *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId, pFclCmd->pMediaCtx->auCount, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(plss, 0, 0);

        if (cXferHwll != pFclCmd->pMediaCtx->flowCtrl)
        {
            *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegReadMode), MMH, NAND_SP_READ_BASE_DW5, 0, 0);
            FclLib_FlcSetSsd(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer);
        }
        else
        {
            *pBuffer++ = NAND_DESC_DW5(ENABLE, HWLL_SEG_INDEX, MMH, NAND_SP_READ_BASE_DW5, 0, 0);
        }

        *pBuffer++ = NAND_DESC_DW6(pFclCmd->pMediaCtx->auIdx);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 0, 0, NAND_SP_READ_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);

        // The GDS 0 corresponding to the generic data register is set with 0xA2030201
        *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * offset), 0);
        *pBuffer++ = SET_NAND_ROW_ADDR(lun, block, plane, page);
    }
    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit SIngle Plane Page Register Write.\n

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSpPageRegWrite(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t ram = 0; //0:Incremental Row Address Mode, 1:Random Row Address Mode
    uint32_t nagd = 0;
    uint32_t descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t dwIndex;
    uint32_t plss;
    uint8_t  MMH = pFclCmd->pMediaCtx->MMH;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t offset = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        uint32_t channel = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t nandPageLevel = 0;
        uint32_t microSeq = 0;

        Debug_Log(cLogMedia, cLogDebug, ("[RegW] HostCmdId:0x%X ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X page:0x%X offset:0x%X\n",pFclCmd->pMediaCtx->hostCmdIndex, channel, ce, lun, plane, block, page, offset));

        // Initialize uSeq pointer
        microSeq = gMicroSeqTbl[cMsRegWrite].msPtr;
        nandPageLevel = cDsmDescNand1PageLevel;

        page = page / cTlcPage;
        uint32_t subPage = pFclCmd->pMediaCtx->u.l2p.fields.page % cTlcPage;
        plss = subPage + 1;

        FclLib_FlcSetSsd(cFlcSegWriteMode, pFclCmd->pMediaCtx->pBuffer);
        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, cDsmDescTypeWrite);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_SP_WRITE_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId, pFclCmd->pMediaCtx->auCount, nandPageLevel, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(plss, 0, 0);
        *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegWriteMode), MMH, NAND_SP_WRITE_BASE_DW5, 0, 0);
        *pBuffer++ = NAND_DESC_DW6(pFclCmd->pMediaCtx->auIdx);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 0, 0, NAND_SP_WRITE_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8((pFclCmd->attributes.bits.suspendEnable << 1), 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * offset), 0);
        *pBuffer++ = SET_NAND_ROW_ADDR(lun, block, plane, page);

        for (dwIndex = 11; dwIndex < descLen; dwIndex++)
        {
            *pBuffer++ = pFclCmd->genericData[dwIndex - 11];
        }
    }

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Get the micro sequence pointer of Volume-LUN Select assertion event
    , micro sequence pointer of device reset assertion event and micro sequence pointer of
    LUN Reset assertion event.\n

    @param[in|out] pVolLunSel         Micro sequence pointer of Volume-LUN Select assertion event
    @param[in|out] pVolLunSel         Micro sequence pointer of device reset assertion event
    @param[in|out] pVolLunSel         Micro sequence pointer of LUN reset assertion event

    @return None
**/
//-----------------------------------------------------------------------------
void NandPkg_GetAseVolLunSelPointer(uint32_t *pVolLunSel, uint32_t *pDeviceRst, uint32_t *pLunRst)
{
    *pVolLunSel = gMicroSeqTbl[cMsAseVolLunSel].msPtr;
    *pDeviceRst = gMicroSeqTbl[cMsAseDevRst].msPtr;
    *pLunRst = gMicroSeqTbl[cMsAseLunRst].msPtr;
}

//-----------------------------------------------------------------------------

/**
    @brief NandPkg - Submit Nand Get Feature per lun Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitGetFeatureLunCmd(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t* pBuffer = NULL;
    uint32_t featurAddr;

    pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, NAND_ADMIN_BASE_DESC_SIZE);
    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t channel = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t microSeq = 0;

        microSeq = gMicroSeqTbl[cMsGetFeatureDdrByLUN].msPtr;

        featurAddr = pFclCmd->genericData[0];
        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, cDsmDescTypeAdminRead);
        *pBuffer++ = NAND_DESC_DW2(0, 0, 0, pFclCmd->attributes.bits.enSelAbort, 0, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_GET_FEATURE_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(0, 0, pFclCmd->pMediaCtx->auCount, 0, 0); //xferSize = 4 or 8 depending on SDR or DDR mode
        *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
        *pBuffer++ = NAND_DESC_ADMIN_DW5(0);
        *pBuffer++ = NAND_DESC_ADMIN_DW6(0);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, 0, 0, 0, NAND_ADMIN_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(featurAddr, 0);
        *pBuffer++ = SET_NAND_ROW_ADDR(lun, 0, 0, 0);
    }

    return NAND_ADMIN_BASE_DESC_SIZE;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Nand Set Feature by lun Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSetFeatureLunCmd(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t* pBuffer = NULL;

    pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, NAND_ADMIN_BASE_DESC_SIZE);
    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t channel = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t microSeq = 0;

        microSeq = gMicroSeqTbl[cMsSetFeatureDdrByLUN].msPtr;

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, cDsmDescTypeAdminWrite);
        *pBuffer++ = NAND_DESC_DW2(0, 0, 0, pFclCmd->attributes.bits.enSelAbort, 0, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_SET_FEATURE_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(0, 0, pFclCmd->pMediaCtx->auCount, 0, 0); //xferSize = 4 or 8 depending on SDR or DDR mode
        *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
        *pBuffer++ = NAND_DESC_ADMIN_DW5(pFclCmd->genericData[0]);
        *pBuffer++ = NAND_DESC_ADMIN_DW6(pFclCmd->genericData[1]);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, 0, 0, 0, NAND_ADMIN_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(pFclCmd->pMediaCtx->u.l2p.fields.page, 0); //use col address field to transfer Feature Address
        *pBuffer++ = SET_NAND_ROW_ADDR(0, 0, 0, 0);
    }

    return NAND_ADMIN_BASE_DESC_SIZE;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit ZQ calibration Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitZqCalibrationCmd(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t* pBuffer = NULL;
    uint32_t featurAddr;

    pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, NAND_ADMIN_BASE_DESC_SIZE);
    if (NULL == pBuffer)
    {
        //no available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint16_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t microSeq = gMicroSeqTbl[cMsZqCalibration].msPtr;

        featurAddr = (uint32_t) lun;

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, cDsmDescTypeAdminWrite);
        *pBuffer++ = NAND_DESC_DW2(0, 0, 0, pFclCmd->attributes.bits.enSelAbort, 0, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, 0);
        *pBuffer++ = NAND_DESC_DW3(0, 0, 0, 0, 0);
        *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
        *pBuffer++ = NAND_DESC_ADMIN_DW5(0);
        *pBuffer++ = NAND_DESC_ADMIN_DW6(0);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, 0, 0, 0, NAND_ADMIN_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(featurAddr, 0); //use col address field to transfer Feature Address
        *pBuffer++ = SET_NAND_ROW_ADDR(0, 0, 0, 0);
    }

    return NAND_ADMIN_BASE_DESC_SIZE;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Dcc Training.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_DccTraining(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t  ram     = 0; // 0: Incremental Row Address Mode, 1: Random Row Address Mode
    uint32_t  nagd    = 0;
    uint32_t  descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t  plss    = 0;
    uint8_t   MMH     = pFclCmd->pMediaCtx->MMH;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t offset   = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block    = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t microSeq = 0;
        DsmDescType_t dsmType = cDsmDescTypeRead;

        Debug_Log(cLogMedia, cLogDebug, ("%X: %X %X %X %X %X %X %X %4X\n",pFclCmd->pMediaCtx->hostCmdIndex, channel, ce, lun, plane, block, page, offset, dsmType));

        // Initialize uSeq pointer
        microSeq = gMicroSeqTbl[cMsDccTrainingPageRegRead].msPtr;

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, dsmType);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_SP_READ_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId, pFclCmd->pMediaCtx->auCount, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(plss, 0, 0);

        *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegReadMode), MMH, NAND_SP_READ_BASE_DW5, 0, 0);
        FclLib_FlcSetSsd(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer);

        *pBuffer++ = NAND_DESC_DW6(pFclCmd->pMediaCtx->auIdx);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 0, 0, NAND_SP_READ_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);

        // The GDS 0 corresponding to the generic data register is set with 0xA2030201
        *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * offset), 0);
        *pBuffer++ = SET_NAND_ROW_ADDR(lun, block, plane, page);
    }

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit read DQ training

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_ReadDqTraining(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t  ram     = 0; // 0: Incremental Row Address Mode, 1: Random Row Address Mode
    uint32_t  nagd    = 0;
    uint32_t  descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t  plss    = 0;
    uint8_t   MMH     = pFclCmd->pMediaCtx->MMH;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t offset   = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block    = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t microSeq = 0;
        DsmDescType_t dsmType = cDsmDescTypeRead;

        Debug_Log(cLogMedia, cLogDebug, ("%X: %X %X %X %X %X %X %X %4X\n",pFclCmd->pMediaCtx->hostCmdIndex, channel, ce, lun, plane, block, page, offset, dsmType));

        // Initialize uSeq pointer
        microSeq = gMicroSeqTbl[cMsLunReadDqTraining].msPtr;

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, dsmType);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_SP_READ_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId, pFclCmd->pMediaCtx->auCount, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(plss, 0, 0);

        *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegReadMode), MMH, NAND_SP_READ_BASE_DW5, 0, 0);
        FclLib_FlcSetSsd(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer);

        *pBuffer++ = NAND_DESC_DW6(pFclCmd->pMediaCtx->auIdx);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 0, 0, NAND_SP_READ_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);

        // The GDS 0 corresponding to the generic data register is set with 0xA2030201
        *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * offset), 0);
        *pBuffer++ = READ_DQ_ADDR(lun);
    }

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit write DQ training read operation

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_WriteDqTrainingRead(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t  ram     = 0; // 0: Incremental Row Address Mode, 1: Random Row Address Mode
    uint32_t  nagd    = 0;
    uint32_t  descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t  plss    = 0;
    uint8_t   MMH     = pFclCmd->pMediaCtx->MMH;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t offset   = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block    = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t microSeq = 0;
        DsmDescType_t dsmType = cDsmDescTypeRead;

        Debug_Log(cLogMedia, cLogDebug, ("%X: %X %X %X %X %X %X %X %4X\n",pFclCmd->pMediaCtx->hostCmdIndex, channel, ce, lun, plane, block, page, offset, dsmType));

        // Initialize uSeq pointer
        microSeq = gMicroSeqTbl[cMsLunWriteDqTrainingDataRead].msPtr;

        FclLib_FlcSetSsd(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer);
        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, dsmType);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_SP_READ_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId, pFclCmd->pMediaCtx->auCount, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(plss, 0, 0);
        *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegReadMode), MMH, NAND_SP_READ_BASE_DW5, 0, 0);
        *pBuffer++ = NAND_DESC_DW6(pFclCmd->pMediaCtx->auIdx);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 0, 0, NAND_SP_READ_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(0, 0);
        *pBuffer++ = lun;
    }

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit write DQ training

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_WriteDqTrainingWrite(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t  ram     = 0; // 0: Incremental Row Address Mode, 1: Random Row Address Mode
    uint32_t  nagd    = 0;
    uint32_t  descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t  plss    = 0;
    uint8_t   MMH     = pFclCmd->pMediaCtx->MMH;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t offset   = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block    = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t microSeq = 0;
        DsmDescType_t dsmType = cDsmDescTypeWrite;

        Debug_Log(cLogMedia, cLogDebug, ("%X: %X %X %X %X %X %X %X %4X\n",pFclCmd->pMediaCtx->hostCmdIndex, channel, ce, lun, plane, block, page, offset, dsmType));

        // Initialize uSeq pointer
        microSeq = gMicroSeqTbl[cMsLunWriteDqTrainingDataWrite].msPtr;

        FclLib_FlcSetSsd(cFlcSegWriteMode, pFclCmd->pMediaCtx->pBuffer);
        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, dsmType);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_SP_WRITE_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId, pFclCmd->pMediaCtx->auCount, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(cTsbTlcPlss, 0, offset);
        *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegWriteMode), MMH, NAND_SP_WRITE_BASE_DW5, FALSE, 0);
        *pBuffer++ = NAND_DESC_DW6(pFclCmd->pMediaCtx->auIdx);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 0, 0, NAND_SP_WRITE_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(0, 0);
        *pBuffer++ = lun;
    }

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit I/F Chip Dcc write training

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_IFDccTrainingWrite(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t  ram     = 0; // 0: Incremental Row Address Mode, 1: Random Row Address Mode
    uint32_t  nagd    = 0;
    uint32_t  descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t  plss    = 0;
    uint8_t   MMH     = pFclCmd->pMediaCtx->MMH;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t offset   = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block    = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t microSeq = 0;
        DsmDescType_t dsmType = cDsmDescTypeWrite;

        Debug_Log(cLogMedia, cLogDebug, ("%X: %X %X %X %X %X %X %X %4X\n",pFclCmd->pMediaCtx->hostCmdIndex, channel, ce, lun, plane, block, page, offset, dsmType));

        // Initialize uSeq pointer
        microSeq = gMicroSeqTbl[cMsIFDccTrainingDataWrite].msPtr;

        FclLib_FlcSetSsd(cFlcSegWriteMode, pFclCmd->pMediaCtx->pBuffer);
        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, dsmType);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_SP_WRITE_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId, pFclCmd->pMediaCtx->auCount, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(cTsbTlcPlss, 0, offset);
        *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegWriteMode), MMH, NAND_SP_WRITE_BASE_DW5, FALSE, 0);
        *pBuffer++ = NAND_DESC_DW6(pFclCmd->pMediaCtx->auIdx);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 0, 0, NAND_SP_WRITE_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(0, 0);
        *pBuffer++ = SET_NAND_ROW_ADDR(0, 0, 0, 0);
    }

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit I/F Chip Dcc Read training

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_IFDccTrainingRead(void *pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t  ram     = 0; // 0: Incremental Row Address Mode, 1: Random Row Address Mode
    uint32_t  nagd    = 0;
    uint32_t  descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t  plss    = 0;
    uint8_t   MMH     = pFclCmd->pMediaCtx->MMH;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t offset   = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block    = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t microSeq = 0;
        DsmDescType_t dsmType = cDsmDescTypeRead;

        Debug_Log(cLogMedia, cLogDebug, ("%X: %X %X %X %X %X %X %X %4X\n",pFclCmd->pMediaCtx->hostCmdIndex, channel, ce, lun, plane, block, page, offset, dsmType));

        // Initialize uSeq pointer
        // microSeq = gMicroSeqTbl[cMsIFDccTrainingDataRead].msPtr;
        microSeq = gMicroSeqTbl[cMsDccTrainingPageRegRead].msPtr;

        FclLib_FlcSetSsd(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer);
        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, dsmType);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_SP_READ_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId, pFclCmd->pMediaCtx->auCount, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(plss, 0, 0);
        *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegReadMode), MMH, NAND_SP_READ_BASE_DW5, 0, 0);
        *pBuffer++ = NAND_DESC_DW6(pFclCmd->pMediaCtx->auIdx);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 0, 0, NAND_SP_READ_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(0, 0);
        *pBuffer++ = SET_NAND_ROW_ADDR(0, 0, 0, 0);
    }

    return descLen;
}

#if (MEDIA_READRETRY == TRUE)
#if 0
//-----------------------------------------------------------------------------
/**
    @brief NandPkg - One-Bit Read Retry Operation - In micro code, it includes the set Feature operation
    and read operation. The feature address and the voltage data are provided by additional generic data.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_ReadRetry(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t  ram     = 0;  // 0:Incremental Row Address Mode, 1:Random Row Address Mode
    uint32_t  nagd    = 2;  // Set Additional Generic Data (8 Additional Generic Data)
    uint32_t  descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = NULL;
    uint8_t   MMH     = pFclCmd->pMediaCtx->MMH;
    uint8_t   FD = 1, LD = 1;
    FioJob_t* pJob    = (FioJob_t*)pFclCmd->jobIdx;

    pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    if (pBuffer == NULL)
    {
        ASSERT(0);
        return 0;// No available buffer in the Descriptor Queue
    }
    else
    {
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block    = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t offset   = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        uint32_t microSeq = 0;
        uint32_t plss     = 0;
        uint32_t gds      = 0;
        uint32_t pRetryVoltage;
        uint8_t  pFeatureIdx, subPage;

        DsmDescType_t dsmType;

        if ((cXferHwll == pFclCmd->pMediaCtx->flowCtrl) && (pFclCmd->pMediaCtx->zlCmd == 1))
        {
            dsmType = cDsmDescTypeZeroRead;
        }
        else
        {
            dsmType = cDsmDescTypeRead;
        }

        Debug_Log(cLogMedia, cLogDebug, ("%X: %X %X %X %X %X %X %X %4X\n", pFclCmd->pMediaCtx->hostCmdIndex, channel, ce, lun, plane, block, page, offset, dsmType));

        if (pFclCmd->pMediaCtx->xlcMode == cNonSlcMode)
        {   ///TLC mode
            microSeq = gMicroSeqTbl[cMsReadRetryTlcOneDesc].msPtr;
            page = page / cTlcPage; ///page -> WL
            subPage = pFclCmd->pMediaCtx->u.l2p.fields.page % cTlcPage;

            if (subPage == 0)
            {
                gds = 0;
            }
            else if (subPage == 1)
            {
                gds = 1;
            }
            else
            {
                gds = 2;
            }
            plss        = subPage + 1;    // Align to cTsbTlcPlss
            pFeatureIdx = subPage;        // Choose Feature CMD IDX
        }
        else
        {   ///SLC mode
            microSeq    = gMicroSeqTbl[cMsReadRetrySlcOneDesc].msPtr;
            gds         = 3;
            plss        = 1;    // Align to cTsbTlcPlss
            pFeatureIdx = 3;    // Choose Feature CMD IDX
        }

        ///< Set Feature Value
        pRetryVoltage = GET_RETRY_VOLTAGE_STAGE(pFclCmd->pMediaCtx->retryCnt,pFeatureIdx);

        uint8_t pAGD[NFID_NAND_FEATURE_PARAM_BYTES] = {GET_BITS(pRetryVoltage, 7, 0)  , GET_BITS(pRetryVoltage, 15, 8),
                                                       GET_BITS(pRetryVoltage, 23, 16), GET_BITS(pRetryVoltage, 31, 24)};

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, dsmType);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0,
                                   pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, FD, LD, NAND_SP_READ_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId,
                                   pFclCmd->pMediaCtx->auCount, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(plss, 0, offset);

        if (cXferHwll != pFclCmd->pMediaCtx->flowCtrl)
        {
            *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegReadMode), MMH, NAND_SP_READ_BASE_DW5, 0, 0);
            FclLib_FlcSetSsd(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer);
        }
        else
        {
            *pBuffer++ = NAND_DESC_DW5(ENABLE, HWLL_SEG_INDEX, MMH, NAND_SP_READ_BASE_DW5, 0, 0);
        }

        *pBuffer++ = NAND_DESC_DW6(pFclCmd->pMediaCtx->auIdx - pFclCmd->pMediaCtx->u.l2p.fields.offset);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 0, 0, 0x000);
        //*pBuffer++ = NAND_DESC_DW8((BIT(2) | (pFclCmd->attributes.bits.suspendEnable << 1)), 0, microSeq);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        //The GDS 0 corresponding to the generic data register is set with 0xA2030201
        *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * offset), gds);
        *pBuffer++ = SET_NAND_ROW_ADDR(lun, block, plane, page);
        // The Additional Generic Data
        *pBuffer++ = NAND_DESC_AGD0(pAGD[1], pAGD[0], gFeatureCmd[plane][pFeatureIdx], lun);
        *pBuffer++ = NAND_DESC_AGD1(pAGD[3], pAGD[2]);

        Debug_Log(cLogMedia, cLogDebug, ("[RR] %dP TID:%d. HostCmdId:0x%X ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X wl:0x%X offset:0x%X\n",
            pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId,
            pFclCmd->pMediaCtx->hostCmdIndex, pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
            pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset));

    }

    return descLen;
}
#endif
//-----------------------------------------------------------------------------
/**
    @brief NandPkg - One-Bit Read Retry Operation - In micro code, it includes the set Feature operation
    and read operation. The feature address and the voltage data are provided by additional generic data.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_ReadRetryAu(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t  ram     = 0;  // 0:Incremental Row Address Mode, 1:Random Row Address Mode
    uint32_t  nagd    = 2;  // Set Additional Generic Data (8 Additional Generic Data)
    uint32_t  descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t  descTotLen = 0;
    uint32_t* pBuffer = NULL;
    uint32_t  MMH     = pFclCmd->pMediaCtx->MMH;
    uint32_t  FD = 0, LD = 0, AuIdx = 0, AuOffset = 0;
    FioJob_t* pJob    = (FioJob_t*)pFclCmd->jobIdx;

    AuOffset = 1; ///=1 for Au_Read need set MediaSsdMgr_UpdateSSD() in ReadCmdCallback() ///=4 for FIO_F_PAGE_READ///

    for (AuIdx=pRRInfo->scanPaaSIdx[pJob->fid]; AuIdx<=pRRInfo->scanPaaEIdx[pJob->fid]; AuIdx+=AuOffset)
    {
        if ((pJob->pRRData->vth[AuIdx].rr.skip & RR_PMA_CTL_SKIP) == FALSE)
        {
            uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
            uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
            uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
            uint32_t plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
            uint32_t block    = pFclCmd->pMediaCtx->u.l2p.fields.block;
            uint32_t page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
            uint32_t offset   = pFclCmd->pMediaCtx->u.l2p.fields.offset;
            uint32_t microSeq = 0;
            uint32_t plss     = 0;
            uint32_t pess     = 0;
            uint32_t gds      = 0;
            uint32_t pRetryVoltage;
            uint32_t pFeatureIdx, subPage;
            uint32_t *pReq    = NULL;
            uint32_t auSize   = gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize;
            DsmDescType_t dsmType = cDsmDescTypeRead;
            uint32_t sRaidId = 0;

            pReq = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
            if (pReq == NULL)
            {
                // ASSERT(0);
                return 0;// No available buffer in the Descriptor Queue
            }
            pBuffer = pReq;
            descTotLen += descLen;

            if (AuIdx == pRRInfo->scanPaaSIdx[pJob->fid])
                FD = 1;
            else
                FD = 0;

            if (AuIdx == pRRInfo->scanPaaEIdx[pJob->fid])
                LD = 1;
            else
                LD = 0;

            if (cXferHwll==pFclCmd->pMediaCtx->flowCtrl)
            {
                if (pFclCmd->pMediaCtx->zlCmd == 1)
                {
                    dsmType = cDsmDescTypeZeroRead;
                }
            }
            else
            {
                dsmType = cDsmDescTypeRead;
            }

            if (MMH == cMMHLinkList)
            {
                auSize = gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].mediaMetadataSize;
            }

            if (pFclCmd->pMediaCtx->xlcMode == cNonSlcMode)
            {   ///TLC mode
                if (AuIdx == pRRInfo->scanPaaSIdx[pJob->fid])
                    microSeq = gMicroSeqTbl[cMsReadRetryTlcOneDesc].msPtr;
                else
                    microSeq = gMicroSeqTbl[cMsRegRead].msPtr;

                page = page / cTlcPage; ///page -> WL
                subPage = pFclCmd->pMediaCtx->u.l2p.fields.page % cTlcPage;

                if (subPage == 0)
                {
                    gds = 0;
                }
                else if (subPage == 1)
                {
                    gds = 1;
                }
                else
                {
                    gds = 2;
                }
                plss        = subPage + 1;    // Align to cTsbTlcPlss
                pFeatureIdx = subPage;        // Choose Feature CMD IDX
            }
            else
            {   ///SLC mode
                if (AuIdx == pRRInfo->scanPaaSIdx[pJob->fid])
                    microSeq = gMicroSeqTbl[cMsReadRetrySlcOneDesc].msPtr;
                else
                    microSeq = gMicroSeqTbl[cMsRegRead].msPtr;

                gds         = 3;
                plss        = 1;    // Align to cTsbTlcPlss
                pFeatureIdx = 3;    // Choose Feature CMD IDX
            }

            ///< Set Feature Value
            if(pJob->reqHdr.op == cReqMediaReadRetryCmdShiftRd)
            {
                pRetryVoltage = gCmdShiftRd;
            }
            else
            #if (RR_VTH_TRACK == TRUE)
            if(pJob->reqHdr.op == cReqMediaReadRetryVthTrack)
            {
                pRetryVoltage = GET_VTH_VALLEY_VOLTAGE(pJob->fid);
            }
            else
            #endif
            {
                pRetryVoltage = GET_RETRY_VOLTAGE_STAGE((pFclCmd->pMediaCtx->retryCnt + pJob->pRRData->PE3kIdx*MAX_1BRETRY_COUNT), pFeatureIdx);
            }
            uint8_t pAGD[NFID_NAND_FEATURE_PARAM_BYTES] = {GET_BITS(pRetryVoltage,  7,  0), GET_BITS(pRetryVoltage, 15,  8),
                                                           GET_BITS(pRetryVoltage, 23, 16), GET_BITS(pRetryVoltage, 31, 24)};

            *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
            *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, dsmType, dsmType);
            *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0,
                                       pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, FD, LD, NAND_SP_READ_BASE_DW2);
            if (pFclCmd->pMediaCtx->raidInfo.raidCmd)
            {
                sRaidId = (pFclCmd->pMediaCtx->raidInfo.startRaidId + AuIdx - pFclCmd->pMediaCtx->u.l2p.fields.offset);
            }
            *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, sRaidId, AuOffset, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);

            *pBuffer++ = NAND_DESC_DW4(plss, pess, AuIdx);

            if (cXferHwll != pFclCmd->pMediaCtx->flowCtrl)
            {
                *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegReadMode), MMH, NAND_SP_READ_BASE_DW5, 0, 0);
                if(pFclCmd->pMediaCtx->ssdResourceLink)
                {
                    FclLib_FlcSetSsdAu(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer, (AuIdx - pFclCmd->pMediaCtx->u.l2p.fields.offset), AuOffset, auSize);
                    // D_PRINTF("R>SSD%d[%d] %d.%d.%d \n", HalCpu_GetCoreId(),pJob->fid,
                    //          (AuIdx - pFclCmd->pMediaCtx->u.l2p.fields.offset), AuOffset, auSize);
                }
            }
            else
            {
                *pBuffer++ = NAND_DESC_DW5(ENABLE, HWLL_SEG_INDEX, MMH, NAND_SP_READ_BASE_DW5, 0, 0);
            }
            *pBuffer++ = NAND_DESC_DW6(pFclCmd->pMediaCtx->auIdx + AuIdx - pFclCmd->pMediaCtx->u.l2p.fields.offset);
            *pBuffer++ = NAND_DESC_DW7(0, dsmType, gPccAction, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 1, 0, 0x000);
            *pBuffer++ = NAND_DESC_DW8((pFclCmd->attributes.bits.suspendEnable << 1), 0, microSeq);

            #if (MEDIA_ERROR_INJECTION_READ_ENABLE == TRUE)
            #if (MEDIA_ERROR_INJECTION_RAID_ERR_ENABLE == FALSE)
            if ((pFclCmd->pMediaCtx->retryCnt < smEJRrCnt) && (!RR_RAID_JOB(pJob)))
            #else
            if ((pFclCmd->pMediaCtx->retryCnt < smEJRrCnt))
            #endif
            {
                #if (MEDIA_ERROR_INJECTION_RAID_ERR_ENABLE == TRUE)
                SRAND(HalTimer_ReadGlobalTimerTick());
                if (RR_RAID_JOB(pJob) && ((((uint32_t)RAND() % smEJFreq) % 0x10) == 0)) // Random set RAID retry PASS
                {
                    *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * AuIdx), gds);
                }
                else
                #endif
                {
                    // mark specific AU error
                    if (AuIdx == 1 || AuIdx == 3) // set mid 2 AU error
                        *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * AuIdx + 0x8), gds);
                    else
                        *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * AuIdx), gds);
                }
            }
            else
            #endif
            {
            //The GDS 0 corresponding to the generic data register is set with 0xA2030201
            *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * AuIdx), gds);
            }

            *pBuffer++ = SET_NAND_ROW_ADDR(lun, block, plane, page);

            // The Additional Generic Data
            *pBuffer++ = NAND_DESC_AGD0(pAGD[1], pAGD[0], gFeatureCmd[plane][pFeatureIdx], lun);
            *pBuffer++ = NAND_DESC_AGD1(pAGD[3], pAGD[2]);

            // HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
            // Debug_Log(cLogMedia, cLogDebug, ("[RR AU] ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X wl:0x%X offset:0x%X AUIDX|%d\n",
            //                 pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
            //                 pFclCmd->pMediaCtx->u.l2p.fields.plane, pFclCmd->pMediaCtx->u.l2p.fields.block, page, pFclCmd->pMediaCtx->u.l2p.fields.offset, AuIdx));

        }
    }

    return descTotLen;
}

uint32_t NandPkg_SubmitWriteXorAu(void* pData)
{
    FclCmd_t *pFclCmd = (FclCmd_t *)pData;
    FioJob_t *pJob = (FioJob_t *)pFclCmd->jobIdx; // XOR write job
    uint32_t *pBuffer = NULL;
    uint32_t *pDW2 = NULL;
    DsmDescType_t dsmType = cDsmDescTypeWrite;
    uint32_t descLen = 11;
    uint32_t descTotLen = 0;
    uint8_t auIdx = 0;
    uint8_t errCnt = 0;
    uint8_t fd = 0;
    uint32_t ssdIndex = 0;
    uint8_t MMH = pFclCmd->pMediaCtx->MMH;
    uint32_t auSize = gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize;
    uint32_t ch = pFclCmd->pMediaCtx->u.l2p.fields.channel;
    uint32_t ce = pFclCmd->pMediaCtx->u.l2p.fields.ce;
    uint32_t lun = pFclCmd->pMediaCtx->u.l2p.fields.lun;
    uint32_t ofst = pFclCmd->pMediaCtx->u.l2p.fields.offset;

    auSize = (MMH == cMMHLinkList) ? (auSize + gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].mediaMetadataSize) : auSize;

    for (auIdx = 0; auIdx < 4; auIdx++)
    {
        if (FIO_CHK_ERR_BMP(pJob->pRRData, auIdx))
        {
            pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
            descTotLen += descLen;
            fd = (errCnt == 0) ? 1 : 0;

            *pBuffer++ = NAND_DESC_DW0(ch, ce, 0, lun, pFclCmd->attributes.bits.trackId);
            *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, dsmType, dsmType);
            pDW2 = pBuffer;
            *pBuffer++ = NAND_DESC_DW2(0, 0, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, 0, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, fd, 0, NAND_SP_READ_BASE_DW2);
            *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, (pFclCmd->pMediaCtx->raidInfo.startRaidId + auIdx - ofst), 1, cDsmDescNand1PageLevel, cDsmDesc1Plane);
            *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
            ssdIndex = FclLib_FlcSetSsdAu(cFlcSegWriteMode, pFclCmd->pMediaCtx->pBuffer, (auIdx - ofst), 1, auSize);
            // D_PRINTF("R>SSD%d[%d] %d.%d.%d \n", HalCpu_GetCoreId(), pJob->fid, (auIdx - ofst), 1, auSize);
            *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegWriteMode), MMH, NAND_SP_READ_BASE_DW5, 1, ssdIndex);
            *pBuffer++ = NAND_DESC_DW6(auIdx - ofst);
            *pBuffer++ = NAND_DESC_DW7(0, dsmType, gPccAction, pFclCmd->pMediaCtx->dataFormat, 0, 1, 0, 0);
            *pBuffer++ = NAND_DESC_DW8(0, 0, gMicroSeqTbl[cMsSpTlcWrite].msPtr);
            *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * auIdx), 0);
            *pBuffer++ = SET_NAND_ROW_ADDR(0, 0, 0, 0);

            errCnt++;
        }
    }

    *pDW2 |= 0x4000; // set LD = 1

    return descTotLen;
}

#if (RR_VTH_TRACK == TRUE)
//-----------------------------------------------------------------------------
/**
    @brief NandPkg - One-Bit Read Retry Operation - In micro code, it includes the set Feature operation
    and read operation. The feature address and the voltage data are provided by additional generic data.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_ReadRetrySSR(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t  ram     = 0;  // 0:Incremental Row Address Mode, 1:Random Row Address Mode
    uint32_t  nagd    = 2;  // Set Additional Generic Data (8 Additional Generic Data)
    uint32_t  descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = NULL;
    uint8_t   MMH     = pFclCmd->pMediaCtx->MMH;
    uint8_t   FD = 1, LD = 1;
    FioJob_t* pJob    = (FioJob_t*)pFclCmd->jobIdx;         ///pVTJob->fid((255+0)~(255+12))                    ///
    VTInfo_t* pVTInfo = &gVTInfo[pJob->pRRData->VTInfofid]; ///pRRJob[0~255] pRRInfo[0~255] pVTInfo->fid(0~255) ///

    pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    if (pBuffer == NULL)
    {
        // ASSERT(0);
        return 0;// No available buffer in the Descriptor Queue
    }
    else
    {
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block    = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t offset   = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        uint8_t  AuIdx    = pFclCmd->pMediaCtx->auIdx;
        uint32_t microSeq = 0;
        uint32_t plss     = 0;
        uint32_t gds      = 0;
        uint32_t RetryVoltage = 0;
        uint8_t  SSRPageIdx=0, subPage=0;
        DsmDescType_t dsmType = cDsmDescTypeRead;

        if (pFclCmd->pMediaCtx->xlcMode == cNonSlcMode)
        {   ///TLC mode
            microSeq = gMicroSeqTbl[cMsReadRetryTlcSSR].msPtr;
            page = page / cTlcPage; ///page -> WL
            subPage = pFclCmd->pMediaCtx->u.l2p.fields.page % cTlcPage;

            if (subPage == VT_PAGE_LOWER)
            {
                gds = 0;
            }
            else if (subPage == VT_PAGE_MIDDLE)
            {
                gds = 1;
            }
            else
            {
                gds = 2;
            }
            plss       = subPage + 1;                  //Align to cTsbTlcPlss
            SSRPageIdx = pFclCmd->pMediaCtx->retryCnt; //pJob/pVTJob->pRRData->vth[plane].rr.voltage=gVTLevelBySSRMask[lmut][issueCnt];
        }
        else
        {   ///SLC mode no SSR
            Debug_Log(cLogMedia, cLogInfo, ("SSR%d[%d] no for Slc\n", HalCpu_GetCoreId(), pJob->fid));
            return descLen;
        }

        if (pJob->reqHdr.op == cReqMediaReadRetrySSR_F)
        {   ///Fr SSR
            RetryVoltage = (uint32_t)(0x00);
        }
        else if (pJob->reqHdr.op == cReqMediaReadRetrySSR)
        {
            if (subPage==0)
            {   ///low page no SSR
                RetryVoltage = (uint32_t)(0x00);
            }
            else
            {   ///mid page B,D SSR & up page D,F SSR
                if (pVTInfo->ExtDR==TRUE)
                {   ///Extreme DR
                    if      (SSRPageIdx==VT_LEVEL_B) RetryVoltage = (uint32_t)VT_SSRShiftDR_B;
                    else if (SSRPageIdx==VT_LEVEL_D) RetryVoltage = (uint32_t)VT_SSRShiftDR_D;
                    else if (SSRPageIdx==VT_LEVEL_F) RetryVoltage = (uint32_t)VT_SSRShiftDR_F;
                    else                             RetryVoltage = (uint32_t)VT_SSRShift_Inital;
                }
                else
                {   ///Mask level shift
                    RetryVoltage = (uint32_t)VT_SSRShift_Inital;
                }
            }
        }
        else ///if (pJob->reqHdr.op == cReqMediaReadRetrySSR_SVth)///
        {
            RetryVoltage = GET_VTH_VALLEY_VOLTAGE(pJob->fid);///use gVTInfo[x].shiftV[x] as SSR voltage
        }

        uint8_t pAGD[NFID_NAND_FEATURE_PARAM_BYTES] = {GET_BITS(RetryVoltage,  7,  0), GET_BITS(RetryVoltage, 15,  8),
                                                       GET_BITS(RetryVoltage, 23, 16), GET_BITS(RetryVoltage, 31, 24)};

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, dsmType);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0,
                                   pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, FD, LD, NAND_SP_READ_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId,
                                   pFclCmd->pMediaCtx->auCount, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(plss, 0, AuIdx);

        if (cXferHwll != pFclCmd->pMediaCtx->flowCtrl)
        {
            *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegReadMode), MMH, NAND_SP_READ_BASE_DW5, 0, 0);
            FclLib_FlcSetSsd(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer); ///pVTJob->sq.paaCnt=1///
        }
        else
        {
            Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] Error ReadRetrySSR only cXferFwll\n",HalCpu_GetCoreId(),pJob->fid));
        }

        *pBuffer++ = NAND_DESC_DW6(AuIdx);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 0, 0, 0x000);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        //The GDS 0 corresponding to the generic data register is set with 0xA2030201
        *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * AuIdx), gds);
        *pBuffer++ = SET_NAND_ROW_ADDR(lun, block, plane, page);
        // The Additional Generic Data
        *pBuffer++ = NAND_DESC_AGD0(0x00, SSRPageIdx, gFeatureCmdSSR[plane][SSRPageIdx], lun);
        *pBuffer++ = NAND_DESC_AGD2(pAGD[3], pAGD[2], pAGD[1], pAGD[0]);

    }

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - One-Bit Read Retry Operation - In micro code, it includes the set Feature operation
    and read operation. The feature address and the voltage data are provided by additional generic data.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_ReadRetryVthShift(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t  ram     = 0;  // 0:Incremental Row Address Mode, 1:Random Row Address Mode
    uint32_t  nagd    = 2;  // Set Additional Generic Data (8 Additional Generic Data)
    uint32_t  descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = NULL;
    uint8_t   MMH     = pFclCmd->pMediaCtx->MMH;
    uint8_t   FD = 1, LD = 1;
    FioJob_t* pJob    = (FioJob_t*)pFclCmd->jobIdx;         ///pVTJob->fid((255+0)~(255+12))                    ///
    VTInfo_t* pVTInfo = &gVTInfo[pJob->pRRData->VTInfofid]; ///pRRJob[0~255] pRRInfo[0~255] pVTInfo->fid(0~255) ///

    pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    if (pBuffer == NULL)
    {
        // ASSERT(0);
        return 0;// No available buffer in the Descriptor Queue
    }
    else
    {
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block    = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t offset   = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        uint8_t  AuIdx    = pFclCmd->pMediaCtx->auIdx;
        uint32_t microSeq = 0;
        uint32_t plss     = 0;
        uint32_t gds      = 0;
        uint32_t RetryVoltage = 0;
        uint8_t  pFeatureIdx=0, subPage=0, SearchCnt=0;
        DsmDescType_t dsmType= cDsmDescTypeRead;

        if (pFclCmd->pMediaCtx->xlcMode == cNonSlcMode)
        {   ///TLC mode///
            microSeq = gMicroSeqTbl[cMsReadRetryTlcOneDesc].msPtr;
            page = page / cTlcPage; ///page -> WL
            subPage = pFclCmd->pMediaCtx->u.l2p.fields.page % cTlcPage;

            if (subPage == VT_PAGE_LOWER)
            {
                gds = 0;
            }
            else if (subPage == VT_PAGE_MIDDLE)
            {
                gds = 1;
            }
            else
            {
                gds = 2;
            }
            plss        = subPage + 1;  // Align to cTsbTlcPlss
            pFeatureIdx = subPage;      // Choose Feature CMD IDX
        }
        else
        {   ///SLC mode///
            microSeq    = gMicroSeqTbl[cMsReadRetrySlcOneDesc].msPtr;
            subPage     = VT_PAGE_SLC;
            gds         = 3;
            plss        = 1;            // Align to cTsbTlcPlss
            pFeatureIdx = 3;            // Choose Feature CMD IDX
        }

        ///< Set Feature Value
        if(pVTInfo->SearchCnt==0)
            SearchCnt = pVTInfo->SearchCnt;   //use inital state  //
        else
            SearchCnt = pVTInfo->SearchCnt-1; //use previous state//

        if (subPage == VT_PAGE_UPPER)
        {
            if (pVTInfo->ExtDR==TRUE)
            {   //Extreme DR
                RetryVoltage = (uint32_t)((0x00                                                                                         <<24) | ///-- up page///
                                          (gVthTrackShiftDR_G[(pVTInfo->SearchDir[VT_VALLEY_2][SearchCnt]+pFclCmd->pMediaCtx->retryCnt)]<<16) | ///GR up page///
                                          (gVthTrackShiftDR_E[(pVTInfo->SearchDir[VT_VALLEY_1][SearchCnt]+pFclCmd->pMediaCtx->retryCnt)]<< 8) | ///ER up page///
                                          (gVthTrackShift_B[(pVTInfo->SearchDir[VT_VALLEY_0][SearchCnt]  +pFclCmd->pMediaCtx->retryCnt)]    ) );///BR up page///
            }
            else
            {
                RetryVoltage = (uint32_t)((0x00                                                                                       <<24) | ///-- up page///
                                          (gVthTrackShift_G[(pVTInfo->SearchDir[VT_VALLEY_2][SearchCnt]+pFclCmd->pMediaCtx->retryCnt)]<<16) | ///GR up page///
                                          (gVthTrackShift_E[(pVTInfo->SearchDir[VT_VALLEY_1][SearchCnt]+pFclCmd->pMediaCtx->retryCnt)]<< 8) | ///ER up page///
                                          (gVthTrackShift_B[(pVTInfo->SearchDir[VT_VALLEY_0][SearchCnt]+pFclCmd->pMediaCtx->retryCnt)]    ) );///BR up page///
            }
            //D_PRINTF("ShiftUpPage SCnt%d SDir%d.%d.%d Volt:0x%x\n",SearchCnt,
            //         pVTInfo->SearchDir[0][SearchCnt],pVTInfo->SearchDir[1][SearchCnt],pVTInfo->SearchDir[2][SearchCnt],RetryVoltage);
        }
        else if (subPage == VT_PAGE_MIDDLE)
        {
            if (pVTInfo->ExtDR==TRUE)
            {   //Extreme DR
                RetryVoltage = (uint32_t)((gVthTrackShiftDR_F[(pVTInfo->SearchDir[VT_VALLEY_2][SearchCnt]+pFclCmd->pMediaCtx->retryCnt)]<<24) | ///FR mid page///
                                          (0x00                                                                                         <<16) | ///DR low page///
                                          (gVthTrackShift_C[(pVTInfo->SearchDir[VT_VALLEY_1][SearchCnt]  +pFclCmd->pMediaCtx->retryCnt)]<< 8) | ///CR mid page///
                                          (gVthTrackShift_A[(pVTInfo->SearchDir[VT_VALLEY_0][SearchCnt]  +pFclCmd->pMediaCtx->retryCnt)]    ) );///AR mid page///
            }
            else
            {
                RetryVoltage = (uint32_t)((gVthTrackShift_F[(pVTInfo->SearchDir[VT_VALLEY_2][SearchCnt]+pFclCmd->pMediaCtx->retryCnt)]<<24) | ///FR mid page///
                                          (0x00                                                                                       <<16) | ///DR low page///
                                          (gVthTrackShift_C[(pVTInfo->SearchDir[VT_VALLEY_1][SearchCnt]+pFclCmd->pMediaCtx->retryCnt)]<< 8) | ///CR mid page///
                                          (gVthTrackShift_A[(pVTInfo->SearchDir[VT_VALLEY_0][SearchCnt]+pFclCmd->pMediaCtx->retryCnt)]    ) );///AR mid page///
            }
            //D_PRINTF("ShiftMidPage SCnt%d SDir%d.%d.%d Volt:0x%x\n",SearchCnt,
            //         pVTInfo->SearchDir[0][SearchCnt],pVTInfo->SearchDir[1][SearchCnt],pVTInfo->SearchDir[2][SearchCnt],RetryVoltage);
        }
        else if(subPage == VT_PAGE_LOWER)
        {
            RetryVoltage = (uint32_t)((0x00                                                                                       <<24) | ///FR mid page///
                                      (gVthTrackShift_D[(pVTInfo->SearchDir[VT_VALLEY_0][SearchCnt]+pFclCmd->pMediaCtx->retryCnt)]<<16) | ///DR low page///
                                      (0x00                                                                                       << 8) | ///CR mid page///
                                      (0x00                                                                                           ) );///AR mid page///
            //D_PRINTF("ShiftLowPage SCnt%d SDir%d.%d.%d Volt:0x%x\n",SearchCnt,
            //         pVTInfo->SearchDir[0][SearchCnt],pVTInfo->SearchDir[1][SearchCnt],pVTInfo->SearchDir[2][SearchCnt],RetryVoltage);
        }
        else //if(subPage == VT_PAGE_SLC)
        {
            RetryVoltage = (uint32_t)((0x00                                                                                       <<24) | ///--  page///
                                      (0x00                                                                                       <<16) | ///--  page///
                                      (0x00                                                                                       << 8) | ///--  page///
                                      (gVthTrackShift_S[(pVTInfo->SearchDir[VT_VALLEY_0][SearchCnt]+pFclCmd->pMediaCtx->retryCnt)]    ) );///Slc page///
            //D_PRINTF("ShiftSlcPage SCnt%d SDir%d.%d.%d Volt:0x%x\n",SearchCnt,
            //         pVTInfo->SearchDir[0][SearchCnt],pVTInfo->SearchDir[1][SearchCnt],pVTInfo->SearchDir[2][SearchCnt],RetryVoltage);
        }

        uint8_t pAGD[NFID_NAND_FEATURE_PARAM_BYTES] = {GET_BITS(RetryVoltage,  7,  0), GET_BITS(RetryVoltage, 15,  8),
                                                       GET_BITS(RetryVoltage, 23, 16), GET_BITS(RetryVoltage, 31, 24)};

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, dsmType);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0,
                                   pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, FD, LD, NAND_SP_READ_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId,
                                   pFclCmd->pMediaCtx->auCount, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(plss, 0, AuIdx);

        if (cXferHwll != pFclCmd->pMediaCtx->flowCtrl)
        {
            *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegReadMode), MMH, NAND_SP_READ_BASE_DW5, 0, 0);
            FclLib_FlcSetSsd(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer); ///pVTJob->sq.paaCnt=1///
        }
        else
        {
            D_PRINTF("[R] FID%1d[%3d] Error ReadRetryVthShift only cXferFwll\n",HalCpu_GetCoreId(),pJob->fid);
        }

        *pBuffer++ = NAND_DESC_DW6(AuIdx);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 0, 0, 0x000);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        //The GDS 0 corresponding to the generic data register is set with 0xA2030201 for Tlc ucode//Slc ucode not using gds//
        *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * AuIdx), gds);
        *pBuffer++ = SET_NAND_ROW_ADDR(lun, block, plane, page);
        //The Additional Generic Data
        *pBuffer++ = NAND_DESC_AGD0(pAGD[1], pAGD[0], gFeatureCmd[plane][pFeatureIdx], lun);
        *pBuffer++ = NAND_DESC_AGD1(pAGD[3], pAGD[2]);

    }

    return descLen;
}
#endif//(RR_VTH_TRACK == TRUE)

#if (RR_SOFT_DECODE == TRUE)
//-----------------------------------------------------------------------------
/**
    2-Bit Type2
    RRT=1h, 2B Re-read
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitTwoBitDecode_TypeTwo(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    DsmEcConfigureEntry_t EcConfigureEntry;
    Error_t error = cEcNoError;
    uint8_t cwIdx, readCnt, auEid;
    uint32_t pess = 0;

    MEM_CLR((void *)&EcConfigureEntry, sizeof(DsmEcConfigureEntry_t));

    auEid   = 0;
    readCnt = 3;

    for (uint8_t idx = 0; idx < readCnt; idx++)
    {
        /// Issue EC Confiure Queue before Issuing descriptor
        cwIdx = idx;
        EcConfigureEntry.field.RRT        = 1;
        EcConfigureEntry.field.IDU        = (idx == 0) ? 0 : 1 ;
        EcConfigureEntry.field.AU_EID     = auEid++;
        EcConfigureEntry.field.RR_DCMD_ID = HalDsm_GetFwDcmdId(pFclCmd->attributes.bits.trackId, 0);

        Debug_Log(cLogMedia, cLogDebug, ("[EC HSB] RRT|%d.IDU|%d.EID|%d.RR_DCMD_ID|%d\n", EcConfigureEntry.field.RRT, EcConfigureEntry.field.IDU, EcConfigureEntry.field.AU_EID, EcConfigureEntry.field.RR_DCMD_ID));

        /// TODO: have to check EC Configure Queue is full or not
        HalDsm_PushDataToExtSqOrAbortQueue(gFclDsmQueueMgr.sqPacks[0].pEcConfigQueue, (const uint32_t*)&EcConfigureEntry, sizeof(DsmEcConfigureEntry_t) / sizeof(uint32_t));
        error = HalDsm_UpdateExtSqWrPtr(gFclDsmQueueMgr.sqPacks[0].pEcConfigQueue, sizeof(DsmEcConfigureEntry_t) / sizeof(uint32_t));

        if (error != cEcNoError) ASSERT(error);

        NandPkg_SubmitHD_Retry(pData, cwIdx, 0, gVoltageSoftLevel_TLC[0][cwIdx], pess);
    }

    return NULL;
}

//-----------------------------------------------------------------------------
/**
    Deep Retry
    RRT=4h, NPD: TLC 9 read/ SLC 7 read
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitDeepRetry(void* pData)
{
    U8 cwIdx, idx, readCnt, readorder, auEid;
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    Error_t econfig_error = cEcNoError ;
    DsmEcConfigureEntry_t EcConfigureEntry;
    uint32_t pess = 0;
    MEM_CLR((void *)&EcConfigureEntry, sizeof(DsmEcConfigureEntry_t));

    readorder = gDeepRetryNum;

    /*1st(readorder=0):R1,R2,R3-> CWMidx = 3*/
    /*2nd(readorder=1):R4,R5   -> CWMidx = 2*/
    /*3rd(readorder=2):R6,R7   -> CWMidx = 2*/
    readCnt = (readorder == 0) ? 3 : 2;
    auEid   = 0;

    for (idx = 0; idx < readCnt; idx++)
    {
        if (readorder == 0) cwIdx = auEid;
        else                cwIdx = ((readorder + 1) * 2 - 1 + auEid);

        EcConfigureEntry.field.RRT         = 4; //Deep Retry
        EcConfigureEntry.field.IDU         = ((readorder == 0) && (idx == 0)) ? 0 : 1 ; // 0h:not use; 1h:Resourec Linking
        EcConfigureEntry.field.DIA         = ((readorder == 0) && (idx == 0)) ? 1 : 0 ; //Deep RetryInitial Accumulation
        EcConfigureEntry.field.DBM         = 0; //Deep Retry Bin Index Generation Mode, (0h: Algorithm Mode (use MRVL built-in algorithm)/1h: Direct Mode (use read data as the bin index))
        EcConfigureEntry.field.DIE         = 0;
        EcConfigureEntry.field.AU_EID      = auEid++;
        EcConfigureEntry.field.ST_DREM_IDX = ECU_DRT_EXT_MEM_ENTRY; //Start Deep Retry External Memory Index
        EcConfigureEntry.field.RR_DCMD_ID  = HalDsm_GetFwDcmdId(pFclCmd->attributes.bits.trackId, 0); //0x7F8

        /// DW1
        if((cwIdx == 8) && (((pFclCmd->pMediaCtx->u.l2p.fields.page % cTlcPage) == 1) || ((pFclCmd->pMediaCtx->u.l2p.fields.page % cTlcPage) == 2)))
        {
            EcConfigureEntry.field.binIndexAlgorithmMode.SPLIT_FLAG = 1;
        }
        else
        {
            EcConfigureEntry.field.binIndexAlgorithmMode.SPLIT_FLAG = 0;
        }

        EcConfigureEntry.field.binIndexAlgorithmMode.BIN_TO_SPLIT = DEEP_RETRY_VREF_TAG(((pFclCmd->pMediaCtx->xlcMode == cNonSlcMode) ? pFclCmd->pMediaCtx->u.l2p.fields.page % cTlcPage : 0), cwIdx);

        Debug_Log(cLogMedia, cLogDebug, ("[EC FSB] RRT|%d.IDU|%d.DIA|%d.EID|%d.RR_DCMD_ID|%d.DREM|%d.CWMidx|%d.FLAG|%d.BIN|0x%x\n",
                                       EcConfigureEntry.field.RRT, EcConfigureEntry.field.IDU, EcConfigureEntry.field.DIA, EcConfigureEntry.field.AU_EID,
                                       EcConfigureEntry.field.RR_DCMD_ID, EcConfigureEntry.field.ST_DREM_IDX, cwIdx, EcConfigureEntry.field.binIndexAlgorithmMode.SPLIT_FLAG, U64_TO_U32_H(EcConfigureEntry.field.binIndexAlgorithmMode.BIN_TO_SPLIT)));

        HalDsm_PushDataToExtSqOrAbortQueue(gFclDsmQueueMgr.sqPacks[0].pEcConfigQueue, (const uint32_t*)&EcConfigureEntry, sizeof(DsmEcConfigureEntry_t) / sizeof(uint32_t));
        econfig_error = HalDsm_UpdateExtSqWrPtr(gFclDsmQueueMgr.sqPacks[0].pEcConfigQueue, sizeof(DsmEcConfigureEntry_t) / sizeof(uint32_t));

        if (econfig_error != cEcNoError)
        {
            Debug_Log(cLogMedia, cLogInfo, ("R%d_VERF (R1~R7) error:0x%x\n", cwIdx + 1, econfig_error));
            ASSERT(econfig_error);
        }

        NandPkg_SubmitHD_Retry(pData, cwIdx, readorder, gVoltageSoftLevel_TLC[1][cwIdx], pess);
    }

    return NULL;
}

uint32_t NandPkg_SubmitFSBDumpRawData(void* pData)
{
    U8 cwIdx, idx, readCnt, readorder,auEid;
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t pess = 0;
    uint32_t descLen = 0;

    readorder = gDeepRetryNum;
    cwIdx = gDeepRetryNum;
    // D_PRINTF("cwIdx|%d shiftLevel|%d\n ", cwIdx, gVoltageSoftLevel_TLC[1][cwIdx]);
    descLen = NandPkg_SubmitSb_RawRead(pData, cwIdx, readorder, gVoltageSoftLevel_TLC[1][cwIdx], pess);

    return descLen;
}

//-----------------------------------------------------------------------------
/**
    RDEC descriptor
    Issue descriptor
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitHD_Retry(void* pData, U8 cwIdx, U8 readorder, U8 SoftShift, uint32_t pess)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t  ram     = 0;  // 0:Incremental Row Address Mode, 1:Random Row Address Mode
    uint32_t  nagd    = 2;  // Set Additional Generic Data (8 Additional Generic Data)
    uint32_t  descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t  plane, block, page, offset, wl, subPage = 0, microSeq, plss, gds, ssdIndex, layer;
    uint32_t  auSize  = gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize;
    uint32_t  sRaidId = 0;
    uint8_t   FD = 0, LD = 0, EC = 0, IDU = 0;
    uint8_t   MMH     = pFclCmd->pMediaCtx->MMH, AuIdx, chainType, auCnt;
    uint8_t   RL0 = 0, RL1 = 0, RL2 = 0, RL3 = 0;
    FioJob_t* pJob    = (FioJob_t*)pFclCmd->jobIdx;

    DsmDescType_t dsmType = cDsmDescTypeRead;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        // ASSERT(0);
        return 0;
    }

    if (pFclCmd->pMediaCtx->zlCmd == 1)
    {
        // ASSERT(0);
        return 0;
    }

    /// Fill up Descriptor Information about EC, IDU, FD, LD, chainType
    EC  = 1;
    IDU = ((cwIdx) == 0) ? 0 : 1;

    if (readorder == 0)
    {
        FD = ((cwIdx % 3) == 0) ? 1 : 0;
        LD = ((cwIdx % 3) == 2) ? 1 : 0;
    }
    else
    {
        // odd cwIdx: FD = 1/ LD = 0; even cwIdx: FD = 0 / LD = 1
        FD = ((cwIdx % 2) == 1) ? 1 : 0;
        LD = ((cwIdx % 2) == 1) ? 0 : 1;
    }

    chainType = (LD == 1) ? 0 : 3;

    plane   = pFclCmd->pMediaCtx->u.l2p.fields.plane;
    block   = pFclCmd->pMediaCtx->u.l2p.fields.block;
    page    = pFclCmd->pMediaCtx->u.l2p.fields.page;
    offset  = pFclCmd->pMediaCtx->u.l2p.fields.offset;
    AuIdx   = pRRInfo->scanPaaSIdx[pJob->fid];
    auCnt   = 1; // Force equal to 1 pFclCmd->pMediaCtx->auCount;

    if ((page % cTlcPage) == 0) //Lower Page
    {
        if      (cwIdx == 7) page += 1; //SB3 (Middle Page)
        else if (cwIdx == 8) page += 2; //SB4 (Upper Page)
    }
    else if ((page % cTlcPage) == 1) //Middle Page
    {
        if      (cwIdx == 7) page += 1; //SB3 (Upper Page)
        else if (cwIdx == 8) page -= 1; //SB4 (Lower Page)
    }
    else if ((page % cTlcPage) == 2) //Upper Page
    {
        if      (cwIdx == 7) page -= 1; //SB3 (Middle Page)
        else if (cwIdx == 8) page -= 2; //SB4 (Lower Page)
    }

    if ((cwIdx == 7) || (cwIdx == 8))
    {
        /// CW7 and CW8 => Use default volatge (0, 0, 0, 0)
        RL0 = 0;
        RL1 = 0;
        RL2 = 0;
        RL3 = 0;
    }
    else
    {
        #if (RR_VTH_TRACK == TRUE)
        RL0 = gVTInfo[pJob->fid].shiftV[0]; // 0;
        RL1 = gVTInfo[pJob->fid].shiftV[1]; // 0;
        RL2 = gVTInfo[pJob->fid].shiftV[2]; // 0;
        RL3 = gVTInfo[pJob->fid].shiftV[3]; // 0;
        #endif
    }

    if (MMH == cMMHLinkList)
    {
        auSize = gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].mediaMetadataSize;
    }

    if (pFclCmd->pMediaCtx->xlcMode == cNonSlcMode)
    {
        wl       = page / cTlcPage;
        layer    = wl / 4;
        subPage  = page % cTlcPage;

        plss = subPage + 1;    // Align to cTsbTlcPlss

        if (pFclCmd->pMediaCtx->retryCnt == (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT + HSB_2BRETRY_SOFT_COUNT + FSB_WODLA_SOFT_COUNT))
        {
            microSeq = gMicroSeqTbl[cMsReadRetryDlaTlcOneDesc].msPtr;

            if ((layer != 55) && (layer != 111))
            {
                if (subPage == 0)
                {
                    gds = 0;
                    RL2 = RL2 + gDlaOfst_General[0][0];
                }
                else if (subPage == 1)
                {
                    gds = 1;
                    RL0 += gDlaOfst_General[1][0];
                    RL1 += gDlaOfst_General[1][1];
                    RL3 += gDlaOfst_General[1][2];
                }
                else
                {
                    gds = 2;
                    RL0 += gDlaOfst_General[2][0];
                    RL1 += gDlaOfst_General[2][1];
                    RL2 += gDlaOfst_General[2][2];
                }
            }
        }
        else
        {
            Debug_Log(cLogMedia, cLogDebug, ("RRCNT|%d\n", pFclCmd->pMediaCtx->retryCnt));
            microSeq = gMicroSeqTbl[cMsReadRetryTlcOneDesc].msPtr;
        }
    }
    else
    {
        microSeq = gMicroSeqTbl[cMsReadRetrySlcOneDesc].msPtr;
        wl       = page;
        gds      = 3;
        plss     = 1;    // Align to cTsbTlcPlss
        subPage  = 3;    // Choose Feature CMD IDX
    }

    if (subPage == 0)
    {
        RL2 += SoftShift;
    }
    else if (subPage == 1)
    {
        RL0 += SoftShift;
        RL1 += SoftShift;
        RL3 += SoftShift;
    }
    else if (subPage == 2)
    {
        RL0 += SoftShift;
        RL1 += SoftShift;
        RL2 += SoftShift;
    }
    else if (subPage == 3)
    {
        RL0 += SoftShift;
    }

    uint8_t pAGD[NFID_NAND_FEATURE_PARAM_BYTES] = {RL0, RL1, RL2, RL3};

    *pBuffer++ = NAND_DESC_DW0(pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, 0, pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->attributes.bits.trackId);
    *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, dsmType);
    if (cwIdx == 0)
    {
        if (pFclCmd->pMediaCtx->notiQueueEnable)
            *pBuffer++ = NAND_DESC_DEEPRETRY_DW2(EC, IDU, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, chainType, pFclCmd->attributes.bits.descPriority, FD, LD, NAND_READ_BUFFER_BASE_DW2);
        else
            *pBuffer++ = NAND_DESC_DEEPRETRY_DW2(EC, IDU, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, chainType, pFclCmd->attributes.bits.descPriority, FD, LD, NAND_SP_READ_BASE_DW2);

        if (pFclCmd->pMediaCtx->raidInfo.raidCmd)
        {
            sRaidId = (pFclCmd->pMediaCtx->raidInfo.startRaidId + AuIdx - offset);
        }
        *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, sRaidId, auCnt, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);
    }
    else
    {
        *pBuffer++ = NAND_DESC_DEEPRETRY_DW2(EC, IDU, nagd, 0, pFclCmd->attributes.bits.enSelAbort, ram, 0, chainType, pFclCmd->attributes.bits.descPriority, FD, LD, NAND_SP_READ_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(0, 0, auCnt, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);
    }
    *pBuffer++ = NAND_DESC_DW4(plss, pess, AuIdx);

    if (cXferHwll != pFclCmd->pMediaCtx->flowCtrl)
    {
        if (cwIdx == 0)
        {
            ssdIndex = FclLib_FlcSetSsdAu(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer, (AuIdx - offset), 1, auSize);
            *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegReadMode), MMH, NAND_SP_READ_BASE_DW5, 1, ssdIndex);
        }
        else
        {
            *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegReadMode), cMMHAuxDrop, NAND_SP_READ_BASE_DW5, 0, 0);
        }
    }
    else
    {
        *pBuffer++ = NAND_DESC_DW5(ENABLE, HWLL_SEG_INDEX, cMMHAuxDrop, NAND_SP_READ_BASE_DW5, 0, 0);
    }

    *pBuffer++ = NAND_DESC_DW6(pFclCmd->pMediaCtx->auIdx + AuIdx - pFclCmd->pMediaCtx->u.l2p.fields.offset); // AuIdx pFclCmd->pMediaCtx->auIdx
    *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 1, 0, NAND_SP_READ_BASE_DW7);
    *pBuffer++ = NAND_DESC_DW8((pFclCmd->attributes.bits.suspendEnable << 1), 0, microSeq);

    #if (MEDIA_ERROR_INJECTION_READ_ENABLE)
    if ((pFclCmd->pMediaCtx->retryCnt < smEJRrCnt) && (!RR_RAID_JOB(pJob)))
    // if ((pFclCmd->pMediaCtx->retryCnt < smEJRrCnt))
    {
        // mark specific AU error
        if (AuIdx == 1 || AuIdx == 3) // set mid 2 AU error
            *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * AuIdx + 0x8), gds);
        else
            *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * AuIdx), gds);
    }
    else
    #endif
    {
    //The GDS 0 corresponding to the generic data register is set with 0xA2030201
    *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * AuIdx), gds);
    }

    *pBuffer++ = SET_NAND_ROW_ADDR(pFclCmd->pMediaCtx->u.l2p.fields.lun, block, plane, wl);
    // The Additional Generic Data
    *pBuffer++ = NAND_DESC_AGD0(pAGD[1], pAGD[0], gFeatureCmd[plane][subPage], pFclCmd->pMediaCtx->u.l2p.fields.lun);
    *pBuffer++ = NAND_DESC_AGD1(pAGD[3], pAGD[2]);

    Error_t err = cEcNoError;
    err = HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    if (err != cEcNoError) ASSERT(err); // HW FATAL ERROR

    // if (cwIdx == 0)
    // Debug_Log(cLogMedia, cLogDebug, ("[SB] FID|%d.TID|%d.RR|%d.CH|%d.CE|%d.LN|%d.PL|%d.BK|0x%3x.PG|0x%3x.WL|%d.SUB|%d.AUIDX.OFST.AUCNT|%d.%d.%d.FD.LD.EC.IDU|%d.%d.%d.%d.AGD|%2x.%2x.%2x.%2x\n",
    //                                 pJob->fid, pFclCmd->attributes.bits.trackId, pFclCmd->pMediaCtx->retryCnt, pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.lun,
    //                                 plane, block, page, wl, subPage, AuIdx, offset, pFclCmd->pMediaCtx->auCount, FD, LD, EC, IDU,
    //                                 gVTInfo[pJob->fid].shiftV[0], gVTInfo[pJob->fid].shiftV[1], gVTInfo[pJob->fid].shiftV[2], gVTInfo[pJob->fid].shiftV[3]));

    return descLen;
}

//-----------------------------------------------------------------------------
/**
Soft Bit Raw Data
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSb_RawRead(void* pData, U8 cwIdx, U8 readorder, U8 SoftShift, uint32_t pess)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t  ram     = 0;  // 0:Incremental Row Address Mode, 1:Random Row Address Mode
    uint32_t  nagd    = 2;  // Set Additional Generic Data (8 Additional Generic Data)
    uint32_t  descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint32_t  plane, block, page, offset, wl, subPage = 0, microSeq, plss, gds, ssdIndex, layer;
    uint32_t  auSize  = gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize;
    uint32_t  sRaidId = 0;
    uint8_t   FD = 1, LD = 1, EC = 0, IDU = 0, chainType = 0;
    uint8_t   MMH     = pFclCmd->pMediaCtx->MMH, AuIdx, auCnt;
    uint8_t   RL0 = 0, RL1 = 0, RL2 = 0, RL3 = 0;
    FioJob_t* pJob    = (FioJob_t*)pFclCmd->jobIdx;

    DsmDescType_t dsmType = cDsmDescTypeRead;
    // uint8_t AuOffset = 4; ///=1 for Au_Read need set MediaSsdMgr_UpdateSSD() in ReadCmdCallback() ///=4 for FIO_F_PAGE_READ///

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        // ASSERT(0);
        return 0;
    }
    // uint32_t *Temp = pBuffer;  ///< debug use

    plane   = pFclCmd->pMediaCtx->u.l2p.fields.plane;
    block   = pFclCmd->pMediaCtx->u.l2p.fields.block;
    page    = pFclCmd->pMediaCtx->u.l2p.fields.page;
    offset  = pFclCmd->pMediaCtx->u.l2p.fields.offset;
    AuIdx   = pRRInfo->scanPaaSIdx[pJob->fid];  ///< 0
    auCnt   = pFclCmd->pMediaCtx->auCount;

    if ((page % cTlcPage) == 0) //Lower Page
    {
        if      (cwIdx == 7) page += 1; //SB3 (Middle Page)
        else if (cwIdx == 8) page += 2; //SB4 (Upper Page)
    }
    else if ((page % cTlcPage) == 1) //Middle Page
    {
        if      (cwIdx == 7) page += 1; //SB3 (Upper Page)
        else if (cwIdx == 8) page -= 1; //SB4 (Lower Page)
    }
    else if ((page % cTlcPage) == 2) //Upper Page
    {
        if      (cwIdx == 7) page -= 1; //SB3 (Middle Page)
        else if (cwIdx == 8) page -= 2; //SB4 (Lower Page)
    }

    if ((cwIdx == 7) || (cwIdx == 8))
    {
        /// CW7 and CW8 => Use default volatge (0, 0, 0, 0)
        RL0 = 0;
        RL1 = 0;
        RL2 = 0;
        RL3 = 0;
    }
    else
    {
        #if (RR_VTH_TRACK == TRUE)
        RL0 = gVTInfo[pJob->fid].shiftV[0]; // 0;
        RL1 = gVTInfo[pJob->fid].shiftV[1]; // 0;
        RL2 = gVTInfo[pJob->fid].shiftV[2]; // 0;
        RL3 = gVTInfo[pJob->fid].shiftV[3]; // 0;
        #endif
    }

    if (pFclCmd->pMediaCtx->xlcMode == cNonSlcMode)
    {
        wl       = page / cTlcPage;
        layer    = wl / 4;
        subPage  = page % cTlcPage;

        plss = subPage + 1;    // Align to cTsbTlcPlss

        if (pFclCmd->pMediaCtx->retryCnt == (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT + HSB_2BRETRY_SOFT_COUNT + FSB_WODLA_SOFT_COUNT))
        {
            microSeq = gMicroSeqTbl[cMsReadRetryDlaTlcOneDesc].msPtr;

            if ((layer != 55) && (layer != 111))
            {
                if (subPage == 0)
                {
                    gds = 0;
                    RL2 = RL2 + gDlaOfst_General[0][0];
                }
                else if (subPage == 1)
                {
                    gds = 1;
                    RL0 += gDlaOfst_General[1][0];
                    RL1 += gDlaOfst_General[1][1];
                    RL3 += gDlaOfst_General[1][2];
                }
                else
                {
                    gds = 2;
                    RL0 += gDlaOfst_General[2][0];
                    RL1 += gDlaOfst_General[2][1];
                    RL2 += gDlaOfst_General[2][2];
                }
            }
        }
        else
        {
            Debug_Log(cLogMedia, cLogDebug, ("RRCNT|%d\n", pFclCmd->pMediaCtx->retryCnt));
            microSeq = gMicroSeqTbl[cMsReadRetryTlcOneDesc].msPtr;
        }
    }
    else
    {
        microSeq = gMicroSeqTbl[cMsReadRetrySlcOneDesc].msPtr;
        wl       = page;
        gds      = 3;
        plss     = 1;    // Align to cTsbTlcPlss
        subPage  = 3;    // Choose Feature CMD IDX
    }

    if (subPage == 0)
    {
        RL2 += SoftShift;
    }
    else if (subPage == 1)
    {
        RL0 += SoftShift;
        RL1 += SoftShift;
        RL3 += SoftShift;
    }
    else if (subPage == 2)
    {
        RL0 += SoftShift;
        RL1 += SoftShift;
        RL2 += SoftShift;
    }
    else if (subPage == 3)
    {
        RL0 += SoftShift;
    }

    uint8_t pAGD[NFID_NAND_FEATURE_PARAM_BYTES] = {RL0, RL1, RL2, RL3};

    *pBuffer++ = NAND_DESC_DW0(pFclCmd->pMediaCtx->u.l2p.fields.channel, pFclCmd->pMediaCtx->u.l2p.fields.ce, 0, pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->attributes.bits.trackId);
    *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, dsmType);

    if (pFclCmd->pMediaCtx->notiQueueEnable)
        *pBuffer++ = NAND_DESC_DEEPRETRY_DW2(EC, IDU, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, chainType, pFclCmd->attributes.bits.descPriority, FD, LD, NAND_READ_BUFFER_BASE_DW2);
    else
        *pBuffer++ = NAND_DESC_DEEPRETRY_DW2(EC, IDU, nagd, pFclCmd->pMediaCtx->raidInfo.rim, pFclCmd->attributes.bits.enSelAbort, ram, 0, chainType, pFclCmd->attributes.bits.descPriority, FD, LD, NAND_SP_READ_BASE_DW2);

    if (pFclCmd->pMediaCtx->raidInfo.raidCmd)
    {
        sRaidId = (pFclCmd->pMediaCtx->raidInfo.startRaidId + AuIdx - offset);
    }
    *pBuffer++ = NAND_DESC_DW3(pFclCmd->pMediaCtx->raidInfo.raidCmd, sRaidId, auCnt, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);

    *pBuffer++ = NAND_DESC_DW4(plss, pess, AuIdx);

    if (pFclCmd->pMediaCtx->ssdResourceLink)
    {
        FclLib_FlcSetSsd(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer);
    }
    *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegReadMode), cMMHAuxDrop, NAND_SP_READ_BASE_DW5, 0, 0);
    *pBuffer++ = NAND_DESC_DW6(pFclCmd->pMediaCtx->u.l2p.fields.offset); // AuIdx pFclCmd->pMediaCtx->auIdx
    *pBuffer++ = NAND_DESC_DW7(0, 0, 3, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 1, 0, NAND_SP_READ_BASE_DW7);
    *pBuffer++ = NAND_DESC_DW8((pFclCmd->attributes.bits.suspendEnable << 1), 0, microSeq);
    //The GDS 0 corresponding to the generic data register is set with 0xA2030201
    *pBuffer++ = NAND_DESC_DW9(0, gds);
    *pBuffer++ = SET_NAND_ROW_ADDR(pFclCmd->pMediaCtx->u.l2p.fields.lun, block, plane, wl);

    *pBuffer++ = NAND_DESC_AGD0(pAGD[1], pAGD[0], gFeatureCmd[plane][subPage], pFclCmd->pMediaCtx->u.l2p.fields.lun);
    *pBuffer++ = NAND_DESC_AGD1(pAGD[3], pAGD[2]);

    // for (uint8_t ii = 0; ii < descLen;ii++)
    // {
    //     D_PRINTF("DW[%d] %x\n", ii, Temp[ii]);
    // }

    // D_PRINTF("D0:%d D1:%d D2:%d D3:%d\n", pAGD[0], pAGD[1], pAGD[2], pAGD[3]);

    return descLen;
}
//-----------------------------------------------------------------------------
/**
    Deep Retry, Reference Tag value
**/
//-----------------------------------------------------------------------------
uint64_t DEEP_RETRY_VREF_TAG(uint32_t subPage, U8 cwIdx)
{
    uint64_t DEEP_RETRY_VOLTAGE_REG_TAG;

    if(subPage == 0)
    {
        switch(cwIdx)
        {
            case 0:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_LSB_R1;
                break;
            case 1:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_LSB_R2;
                break;
            case 2:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_LSB_R3;
                break;
            case 3:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_LSB_R4;
                break;
            case 4:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_LSB_R5;
                break;
            case 5:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_LSB_R6;
                break;
            case 6:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_LSB_R7;
                break;
            case 7:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_LSB_R8;
                break;
            case 8:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_LSB_R9;
                break;
        }
    }
    else if(subPage == 1)
    {
        switch(cwIdx)
        {
            case 0:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_CSB_R1;
                break;
            case 1:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_CSB_R2;
                break;
            case 2:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_CSB_R3;
                break;
            case 3:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_CSB_R4;
                break;
            case 4:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_CSB_R5;
                break;
            case 5:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_CSB_R6;
                break;
            case 6:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_CSB_R7;
                break;
            case 7:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_CSB_R8;
                break;
            case 8:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_CSB_R9;
                break;
        }
    }
    else if(subPage == 2)
    {
        switch(cwIdx)
        {
            case 0:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_MSB_R1;
                break;
            case 1:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_MSB_R2;
                break;
            case 2:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_MSB_R3;
                break;
            case 3:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_MSB_R4;
                break;
            case 4:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_MSB_R5;
                break;
            case 5:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_MSB_R6;
                break;
            case 6:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_MSB_R7;
                break;
            case 7:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_MSB_R8;
                break;
            case 8:
                DEEP_RETRY_VOLTAGE_REG_TAG = DEEP_RETRY_VOLTAGE_REG_TAG_MSB_R9;
                break;
        }
    }
    else
    {
        ASSERT(0);
    }

    return DEEP_RETRY_VOLTAGE_REG_TAG;
}
#endif//(RR_SOFT_DECODE == TRUE)
#endif//(MEDIA_READRETRY == TRUE)

uint32_t NandPkg_SubmitBadBlock_Check_Pre(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t*)pData;
    uint32_t ram = 0; //0:Incremental Row Address Mode, 1:Random Row Address Mode
    uint32_t nagd = 0;
    uint32_t descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint8_t  MMH = pFclCmd->pMediaCtx->MMH;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t channel = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t microSeq = 0;

        // Debug_Log(cLogMedia, cLogInfo, ("[E] %dP TID:%d ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X\n", pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId, channel, ce, lun, plane, block));
        microSeq = gMicroSeqTbl[cMsBadBlock_Check_Pre].msPtr;

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, cDsmDescTypeErase);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, 0, pFclCmd->attributes.bits.enSelAbort, ram, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_ERASE_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(0, 0, 0, 0, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
        *pBuffer++ = NAND_DESC_DW5(DISABLE, 0, MMH, NAND_ERASE_BASE_DW5, 0, 0);
        *pBuffer++ = NAND_DESC_DW6(0);
        if (pFclCmd->pMediaCtx->xlcMode == cNonSlcMode)
        {   // TLC mode
            *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 1, 0, NAND_ERASE_BASE_DW7);
        }
        else
        {   // SLC mode
            *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut2, 1, 0, NAND_ERASE_BASE_DW7);
        }
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(0 ,0);
        *pBuffer++ = SET_NAND_ROW_ADDR(lun, block, plane, page);
    }
    return descLen;
}


uint32_t NandPkg_BBCheck(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t*)pData;
    uint32_t ram = 0; //0:Incremental Row Address Mode, 1:Random Row Address Mode
    uint32_t nagd = 0;
    uint32_t descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint8_t  MMH = pFclCmd->pMediaCtx->MMH;


    uint32_t channel = pFclCmd->pMediaCtx->u.l2p.fields.channel;
    uint32_t ce = pFclCmd->pMediaCtx->u.l2p.fields.ce;
    uint32_t lun = pFclCmd->pMediaCtx->u.l2p.fields.lun;
    uint32_t plane = pFclCmd->pMediaCtx->u.l2p.fields.plane;
    uint32_t block = pFclCmd->pMediaCtx->u.l2p.fields.block;
    uint32_t microSeq = 0;

    Debug_Log(cLogMedia, cLogDebug, ("[E] %dP TID:%d ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X\n", pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId, channel, ce, lun, plane, block));

    microSeq = gMicroSeqTbl[cMsBadBlock_Check].msPtr;
    *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
    *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, cDsmDescTypeErase);
    *pBuffer++ = NAND_DESC_DW2(0, nagd, 0, pFclCmd->attributes.bits.enSelAbort, ram, 0, pFclCmd->pMediaCtx->chainType, pFclCmd->attributes.bits.descPriority, 1, 1, NAND_ERASE_BASE_DW2);
    *pBuffer++ = NAND_DESC_DW3(0, 0, 0, 0, 0);
    *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
    *pBuffer++ = NAND_DESC_DW5(DISABLE, 0, MMH, NAND_ERASE_BASE_DW5, 0, 0);
    *pBuffer++ = NAND_DESC_DW6(0);
    *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 1, 0, NAND_ERASE_BASE_DW7);
    *pBuffer++ = NAND_DESC_DW8((pFclCmd->attributes.bits.suspendEnable << 1), 0, microSeq);
    *pBuffer++ = NAND_DESC_DW9(0, 0);
    *pBuffer++ = SET_NAND_ROW_ADDR(0, 0, 0, 0);

    return descLen;
}

/*---------Block Diagnosis Distribution Read-------*/
uint32_t NandPkg_SubmitDiagRead_Mode_Entry(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t*)pData;
    uint32_t  ram     = 0; //0:Incremental Row Address Mode, 1:Random Row Address Mode
    uint32_t  nagd     = 0;
    uint32_t  descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block    = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t microSeq = 0;

        Debug_Log(cLogMedia, cLogDebug, ("[E] %dP TID:%d ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X\n", pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId, channel, ce, lun, plane, block));
        microSeq   = gMicroSeqTbl[cMsDisRead_Mode_Entry].msPtr;

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(0, 0, cDsmDescTypeErase);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, 0, 0, ram, 0, 0, 0, 1, 1, NAND_ERASE_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(0, 0, 0, 0, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
        *pBuffer++ = NAND_DESC_DW5(DISABLE, 0, 0, NAND_ERASE_BASE_DW5, 0, 0);
        *pBuffer++ = NAND_DESC_DW6(0);
        if (pFclCmd->pMediaCtx->xlcMode == cNonSlcMode)
        {   // TLC mode
            *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 1, 0, NAND_ERASE_BASE_DW7);
        }
        else
        {   // SLC mode
            *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut2, 1, 0, NAND_ERASE_BASE_DW7);
        }
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(0, 0);
        *pBuffer++ = SET_NAND_ROW_ADDR(lun, block, plane, 0);

    }
    return descLen;
}

uint32_t NandPkg_SubmitDisRead_PreDis(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t*)pData;
    uint32_t ram = 0; //0:Incremental Row Address Mode, 1:Random Row Address Mode
    uint32_t nagd = 0;
    uint32_t descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint8_t  MMH = 0;

    uint8_t gds = 0;

    gds= (uint8_t) pFclCmd->genericData[1];

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block    = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t microSeq = 0;

        Debug_Log(cLogMedia, cLogDebug, ("[E] %dP TID:%d ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X\n", pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId, channel, ce, lun, plane, block));
        microSeq = gMicroSeqTbl[cMsDisRead_PreDis].msPtr;

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(0, 0, cDsmDescTypeErase);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, 0, 0, ram, 0, 0, 0, 1, 1, NAND_ERASE_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(0, 0, 0, 0, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
        *pBuffer++ = NAND_DESC_DW5(DISABLE, 0, MMH, NAND_ERASE_BASE_DW5, 0, 0);
        *pBuffer++ = NAND_DESC_DW6(0);
        if (pFclCmd->pMediaCtx->xlcMode == cNonSlcMode)
        {   // TLC mode
            *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 1, 0, NAND_ERASE_BASE_DW7);
        }
        else
        {   // SLC mode
            *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut2, 1, 0, NAND_ERASE_BASE_DW7);
        }
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(pFclCmd->pMediaCtx->u.l2p.fields.offset, (gds<<8));
        *pBuffer++ = SET_NAND_ROW_ADDR(lun, block, plane, page);
    }
    return descLen;
}
uint32_t NandPkg_SubmitDisRead_DisToggleA(void* pData)
{
    FclCmd_t*pFclCmd  = (FclCmd_t*)pData;
    uint32_t ram      = 0; //0:Incremental Row Address Mode, 1:Random Row Address Mode
    uint32_t nagd     = 0;
    uint32_t descLen  = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t*pBuffer  = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);
    uint8_t  MMH      = 0;

    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        return 0;
    }
    else
    {
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block    = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t microSeq = 0;

        Debug_Log(cLogMedia, cLogDebug, ("[E] %dP TID:%d ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X\n", pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId, channel, ce, lun, plane, block));

        if (pFclCmd->pMediaCtx->xlcMode == cSlcMode)
        {
            microSeq = gMicroSeqTbl[cMsDisRead_DisToggleA_SLC].msPtr;
        }
        else
        {
            microSeq = gMicroSeqTbl[cMsDisRead_DisToggleA].msPtr;
        }

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(0, 0, cDsmDescTypeErase);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, 0, 0, ram, 0, 0, 0, 1, 1, NAND_ERASE_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(0, 0, 0, 0, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(0, 0, 0);
        *pBuffer++ = NAND_DESC_DW5(DISABLE, 0, MMH, NAND_ERASE_BASE_DW5, 0, 0);
        *pBuffer++ = NAND_DESC_DW6(0);
        if (pFclCmd->pMediaCtx->xlcMode == cNonSlcMode)
        {   // TLC mode
            *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 1, 0, NAND_ERASE_BASE_DW7);
        }
        else
        {   // SLC mode
            *pBuffer++ = NAND_DESC_DW7(0, 0, 0, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut2, 1, 0, NAND_ERASE_BASE_DW7);
        }
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        *pBuffer++ = NAND_DESC_DW9(0 ,0);
        *pBuffer++ = SET_NAND_ROW_ADDR(lun, block, plane, page);
    }
    return descLen;
}

uint32_t NandPkg_SubmitDisRead_DisToggleB(void* pData)
{
    FclCmd_t* pFclCmd = (FclCmd_t *)pData;
    uint32_t  ram     = 0; //0:Incremental Row Address Mode, 1:Random Row Address Mode
    uint32_t  nagd    = 0;
    uint32_t  descLen = GET_DESC_LEN_DW(ram, pFclCmd->pMediaCtx->planeCount, nagd);
    uint32_t* pBuffer = HalDsm_RequestDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, descLen);

    uint8_t  MMH = pFclCmd->pMediaCtx->MMH;
    if (pBuffer == NULL)
    {
        // No available buffer in the Descriptor Queue
        // ASSERT(0);
        return 0;
    }
    else
    {
        // uint32_t *Temp = pBuffer; ///< debug use
        uint32_t offset   = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        uint32_t channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        uint32_t ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        uint32_t lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        uint32_t plane    = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        uint32_t block    = pFclCmd->pMediaCtx->u.l2p.fields.block;
        uint32_t page     = pFclCmd->pMediaCtx->u.l2p.fields.page;
        uint32_t microSeq = 0;
        uint32_t plss     = 0;
        uint32_t gds      = 0;
        DsmDescType_t dsmType = cDsmDescTypeRead;

        Debug_Log(cLogMedia, cLogDebug, ("[R] %dP TID:%d. HostCmdId:0x%X ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X wl:0x%X offset:0x%X\n", pFclCmd->pMediaCtx->planeCount, pFclCmd->attributes.bits.trackId, pFclCmd->pMediaCtx->hostCmdIndex, channel, ce, lun, plane, block, page, offset));

        if (pFclCmd->pMediaCtx->xlcMode == cSlcMode)
        {
            microSeq = gMicroSeqTbl[cMsDisRead_DisToggleB_SLC].msPtr;
            gds  = 3;
            plss = 1;    //   align to cTsbTlcPlss
        }
        else
        {
            microSeq = gMicroSeqTbl[cMsDisRead_DisToggleB].msPtr;
            gds  = 0;
            plss = 1;    // Align to cTsbTlcPlss
        }

        *pBuffer++ = NAND_DESC_DW0(channel, ce, 0, lun, pFclCmd->attributes.bits.trackId);
        *pBuffer++ = NAND_DESC_DW1(pFclCmd->pMediaCtx->hostCmdIndex, 0, dsmType);
        *pBuffer++ = NAND_DESC_DW2(0, nagd, 0, 0, ram, 0, 0, 0, 1, 1, NAND_SP_READ_BASE_DW2);
        *pBuffer++ = NAND_DESC_DW3(0, 0, pFclCmd->pMediaCtx->auCount, cDsmDescNand1PageLevel, pFclCmd->pMediaCtx->planeCount - 1);
        *pBuffer++ = NAND_DESC_DW4(plss, 0, offset);

        if (pFclCmd->pMediaCtx->ssdResourceLink)
        {
            *pBuffer++ = NAND_DESC_DW5(DISABLE, GET_FLC_SEG(cFlcSegReadMode), MMH, NAND_SP_READ_BASE_DW5, 0, 0);
            FclLib_FlcSetSsd(cFlcSegReadMode, pFclCmd->pMediaCtx->pBuffer);
        }

        *pBuffer++ = NAND_DESC_DW6(pFclCmd->pMediaCtx->auIdx);
        *pBuffer++ = NAND_DESC_DW7(0, 0, 3, pFclCmd->pMediaCtx->dataFormat, cNfidEceLut0, 1, 0, NAND_SP_READ_BASE_DW7);
        *pBuffer++ = NAND_DESC_DW8(0, 0, microSeq);
        //The GDS 0 corresponding to the generic data register is set with 0xA2030201
        *pBuffer++ = NAND_DESC_DW9((uint16_t)(gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtXferSize * offset), gds);
        *pBuffer++ = SET_NAND_ROW_ADDR(lun, block, plane, page);

        // for (uint8_t ii = 0; ii < descLen;ii++)
        // {
        //     D_PRINTF("DW[%d] %x\n", ii, Temp[ii]);
        // }
    }
    return descLen;
}
