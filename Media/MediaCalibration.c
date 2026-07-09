// =================================================================================
//
//  Copyright (C) 2021 Marvell International Ltd.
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
//! @file MediaCalibration.c
//! @brief Source file for Media Calibration.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_CODE_DRAM

#include "MediaCalibration.h"
#include "MemoryMapShared.h"
#include "MediaIpc.h"
#include "Media.h"
#include "MediaTest.h"
#include "HalFctDump.h"
#include "FclLibDsm.h"
#include "FclLibEcu.h"
#include "MediaUtil.h"
#include "FclMgr.h"
#include "HalTimer.h"
#include "NandPkg.h"
#include "Debug.h"
#include "FclLibNfid.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------
const uint8_t  cMaxPhase                 = 0x3F;
      uint8_t  cNumPhase                 = 0x40;
const uint8_t  cMaxSocOdt                = 0x6;
const uint8_t  cMinSocDriverStrength     = 0x2;
const uint8_t  cMaxSocDriverStrength     = 0x6;
const uint8_t  cDeltaSocDriverStrength   = 0x1;
const uint8_t  cNandIfSpeedMin           = NAND_IF_SPEED_MIN;  ///< Minimum Spped supported by NAND
const uint8_t  cNandIfSpeedMax           = NAND_IF_SPEED_MAX;  ///< Max Spped supported by NAND
const uint8_t  cNandIfWriteSpeed         = NAND_IF_SPEED_MIN;  ///< Write Speed
const int      cIntmax                   = INT32_MAX;
const uint8_t  cOdtShift                 = 4;
const uint8_t  cOdtMask                  = 0xF0;

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
// Return the value in var mask and shifted as indicated
#define BIT_FIELD_RD(var, mask, shift)     (((var) & (mask)) >> (shift))
// Return the value in var with the bits in v shifted and masked to be combined into return value
#define BIT_FIELD_WR(var, v, mask, shift)  (((var) & ~(mask)) | (((v) << (shift)) & (mask)))

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct
{
    uint8_t phase0;
    uint8_t phase1;
}PhySetting_t;

typedef struct
{
    uint8_t ifMode;
    uint8_t ifSpeed;
} XferMode_t;

typedef struct
{
    PhySetting_t center;
    uint8_t horizontalSize;
    uint8_t verticalSize;
    int area;
}WindowParams_t;
/// @brief Boundary scan algorithms to get in the eye
typedef enum ScanAlgorithm_t
{
    cWalkThroughCenterHorizontally = 0,
    cWalkThroughCenterOfTopHalf,
    cWalkThroughCenterOfBottomHalf,
    cWalkThroughCenterVertically,
    cWalkThroughCenterOfLeftHalf,
    cWalkThroughCenterOfRightHalf,
    cWalkDiagonallyTopLeft,
    cWalkDiagonallyTopRight,
    cWalkLast
} ScanAlgorithm_t;

typedef struct
{
    XferMode_t mode;
    PhySetting_t phy;
    uint8_t channel;
    struct
    {
        uint8_t socDriveStrength    :4;
        uint8_t socOdt              :4;
    }socParams;
    struct
    {
        uint8_t lun                 :4;
        uint8_t ce                  :4;
        uint8_t NandDriveSelect     :4;
        uint8_t nandOdt             :5; // For Samsung NAND ODT for reads can go to 15
    }deviceParams;
    WindowParams_t window;
    Error_t error;

}DllSwParameters_t;

typedef struct
{
    PhySetting_t border;
    PhySetting_t adj;
    int borderErrorCount;   // border error count place holder
    int adjErrorCount;// adj error count place holder
    uint8_t borderState;
    ScanAlgorithm_t algo;
}bounderyScanCtxt_t;

typedef struct DllSwContext_t DllSwContext_t;

typedef int (*measureReadErrorCounts_t)(DllSwContext_t*);
typedef int* IntPointer_t;
struct DllSwContext_t
{
    MediaCalCmd_t *pCmd; // command options
    bounderyScanCtxt_t *pBScanContext; // only for boundary scan
    void* pDataBuffer;  // source data
    void* pReadBuffer;  // return data
    int **pTotalErrorCountArray;
    int **pRisingEdgeCountArray;
    int **pFallingEdgeCountArray;
    DllSwParameters_t *pResultArray;
    DllSwParameters_t currentSetting;
    DllSwParameters_t originalSetting; // to restore after dllSweep completes
    uint32_t totalCount;  // to store total sweeps we will be doing
    uint32_t sweepCount;  // to store the current sweep no
    int errorCount;  // temp
    int risingErrorCount;  // temp
    int fallingErrorCount; // temp
    int timeElapsedInMilliSecs;
    TimerTick_t timerTick;
    uint32_t physicalChannel;
    uint8_t ceStart;
    uint8_t ceEnd;
    uint8_t lunStart;
    uint8_t lunEnd;
    uint8_t legendStrIdx;
    int auReadCount;
    FclCmd_t *pIoCxt;
    measureReadErrorCounts_t pReadFunction;
};

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
extern NfInfo_t   gNfInfo;
extern FclLibNfidNandPhyInfo_t gNfidNandPhyInfo[MAX_HW_CHANNEL_NUM];

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
static DllSwContext_t context;
const char ifSpeedString[][8] = {
  " 50MT", ///< Speed00-50MT
  "100MT", ///< Speed01-100MT
  "133MT", ///< Speed02-133MT
  "166MT", ///< Speed03-166MT
  "200MT", ///< Speed04-200MT
  "266MT", ///< Speed05-266MT
  "333MT", ///< Speed06-333MT
  "400MT", ///< Speed07-400MT
  "533MT", ///< Speed08-533MT
  "667MT", ///< Speed09-667MT
  "800MT", ///< Speed10-800MT
  "1066MT",///< Speed11-1066MT
  "1200MT",///< Speed12-1200MT
  "1333MT",///< Speed13-1333MT
  "1466MT",///< Speed14-1466MT
  "1600MT",///< Speed15-1600MT
};
static const char *legend [] =
    {
        "    Eye Legend:",
        "    ",
        "          .  -  Not tested",
        "      -+|_X  -  Zero errors",
        "          *  -  Correctable errors",
        "          U  -  Un-correctable errors",
        "          X  -  Center of window",
        "          @  -  default physel setting for this speed, channel",
        "    ",
        "    Note: |, _ - vertical,horizontal size of window",
    };



void* pgDataBuffer;  // source data
void* pgReadBuffer;  // return data
void* pgTotalErrorCountArray;
void* pgRisingEdgeCountArray;
void* pgFallingEdgeCountArray;
void* pgResultArray;
int*  gErrarray;

#define size_legend (sizeof(legend) / sizeof(char *))

#define MINIMUM_EYE_AREA    (100)
#define MAXIMUM_EYE_AREA    (4096)
#define MAX_WINDOW_LENGTH   (64)
#define BORDER_NONE         (0x00)
#define BORDER_ON_LEFT      (0x01)
#define BORDER_ON_TOP       (0x02)
#define BORDER_ON_RIGHT     (0x04)
#define BORDER_ON_BOTTOM    (0x08)
#define CONSEQ_ZERO_COUNT   (3)

#define WRITE_SOC_DRV       (4)
#define WRITE_SOC_ODT       (7)
#define WRITE_NAND_DRV      (4)
#define WRITE_NAND_ODT      (2)

#define MEM_SET_VALUE       (0xFE)
#define DLLSW_ECU_FORMAT    (cMediaAuFmtE2e4KB)

#if (LOADER == DISABLE) && (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)

static void DllSweepPrintPhase1Row(DllSwContext_t *pContext, uint8_t ch, uint16_t phsel0, int* pErrorArray); // Used
static int LunWritePageBuffer(DllSwContext_t *pContext, uint8_t waitJob); // Used
static uint32_t LunReadPageBuffer(DllSwContext_t *pContext); // Used
static void SetSocPhySelects(uint32_t ch, uint16_t phySel0, uint16_t phySel1); // Used

#if 0
static void VerifyInputParameters(DllSwContext_t *pContext);
static void VerifyParamBounds(uint8_t *pStart, uint8_t *pEnd, uint8_t lowBound, uint8_t highBound, const char* pString);
static void CheckAndModifyBounds(uint8_t *pVal, uint8_t lowBound, uint8_t highBound, const char* pString, const char* pString2);
static void InitContext(DllSwContext_t *pContext);
static void AllocateMemory( DllSwContext_t *pContext);
static void SweepParametersAndDoBoundaryScan( DllSwContext_t *pContext);
static bool WriteToAllNandBuffers(DllSwContext_t *pContext);
static void DoChannelSweep(DllSwContext_t *pContext);
static bool SelectReadFunction(DllSwContext_t *pContext);
static void PrintFinalReport( DllSwContext_t *pContext);
void SetSettings(DllSwParameters_t const *pCur);
void SetCurrentSettings(DllSwContext_t const *pContext);
void PrintHeader(const DllSwContext_t *pContext);
static const char* GetErrorString(Error_t error);
static void DoDllSweep(DllSwContext_t* pContext);
static void DoFullDllSweep( DllSwContext_t* pContext);
static void DoBoundaryScanDllSweep(DllSwContext_t* pContext);
static bool  GetAZeroLocation( DllSwContext_t* pContext);
static bool  WalkThroghPhaseSel( DllSwContext_t* pContext, uint8_t *pPhSel);
void PrintEyeDebug(DllSwContext_t const *pContext);
PhySetting_t GetNext(DllSwContext_t* pContext);
static void goNextLeft(DllSwContext_t *pContext);
static void GoNextTop( DllSwContext_t *pContext);
static void GoNextRight(DllSwContext_t *pContext);
static void GoNextBottom(DllSwContext_t *pContext);
static int GetErrorCount(DllSwContext_t *pContext);
static int GetBorderErrorCount(DllSwContext_t *pContext);
static int GetAdjErrorCount(DllSwContext_t *pContext);
static int MeasureChannelReadErrorCount(DllSwContext_t *pContext);
static int MeasureCeReadErrorCount(DllSwContext_t *pContext);
static bool ComparePhySettings(const PhySetting_t a, const PhySetting_t b);
static void MarkEyeAverage(DllSwContext_t *pContext, const IntPointer_t* pErrorArray);
static void DllSweepPrintPhase1Header(const DllSwContext_t *pContext);
static void DllSweepPrintErrorArray( DllSwContext_t *pContext, const IntPointer_t* pErrorArray);
static void DllSweepPrintAllErrorArrays( DllSwContext_t *pContext);
WindowParams_t ProcessEye(const DllSwContext_t *pContext, const IntPointer_t* pErrorArray);
static void ClearArrays(DllSwContext_t const *pContext);
static void DumpBuffer(uint32_t bfrAddr, uint32_t auSize);

static void FreeMemory(const DllSwContext_t *pContext);
static void MemFree(void* pBuffer);
static void SaveSettings(DllSwContext_t *pContext);
static void ChangeNandDriverStrengthForAllChannels(uint32_t drvStrength);
static void ChangeSocOdtForAllChannels(uint16_t odt);
static void ChangeAllNandOdt(uint8_t odt);
static void UpdateTimeElapsed(DllSwContext_t *pContext);
static int MeasureLunReadErrorCount(DllSwContext_t *pContext);
static int WriteReadLunBuffers(DllSwContext_t *pContext);
// static uint32_t LunDccTraining(DllSwContext_t *pContext);
// static uint32_t LunReadDqTraining(DllSwContext_t *pContext);
// static uint32_t LunWriteDqTrainingRx(DllSwContext_t *pContext);
// static int LunWriteDqTrainingWrite(DllSwContext_t *pcontext);
// static uint32_t LunWriteDqTrainingRead(DllSwContext_t *pcontext);
static void SetMemory(void* pDest, uint32_t data, uint32_t nBytes);
static void MeasureError(DllSwContext_t *pContext, uint32_t dataLen);
static void SetXferMode(XferMode_t xferMode);
static void SetNandOdt(uint8_t ch, uint8_t ce, uint8_t odt);
static void SetSocDriverStrengthForAllNandChannels(uint32_t driverStrength);
static PhySetting_t GetSocPhySelects(uint32_t ch);
static uint8_t GetSocPhysicalChannel(uint8_t channel);
static uint16_t GetSocDriverStrength(uint32_t channel);
static uint16_t GetSocOdt(uint32_t physicalChannel);
static XferMode_t GetXferMode(void);
static uint8_t GetNandOdt(uint8_t ch, uint8_t ce);
static uint8_t GetNandDriveStrength(uint8_t ch, uint8_t ce);
static void DisableScrambleMode(bool enable);
static void PrintBuffer(size_t size, const void* source, const void* destination);
static void FillWriteTrainingRxDataPattern(FclCmd_t *pFclCmd);
#endif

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
//  Private functions
//-----------------------------------------------------------------------------
#if 0
//-----------------------------------------------------------------------------
/**
    @brief Get actual channel from nandPkgTopoInfo

    @param[in]  chOffset              channel offset

    @return     channel ID
**/
//-----------------------------------------------------------------------------
uint32_t Media_GetChannelId(uint32_t chOffset)
{
    return gFcl.nandPkgTopoInfo.chId[chOffset];
}

//-----------------------------------------------------------------------------
/**
    @brief MediaCal - Change NAND driver strength for a single NAND channel.

    @param[in] channel              channel
    @param[in] driverStrength       NAND driver strength

    @return none
**/
//-----------------------------------------------------------------------------
 static void ChangeNandDriverStrength(uint32_t Channel, uint32_t driverStrength)
{
    uint8_t ce = 0;
    do
    {
        uint8_t lun = 0;
        // NandPkg_SetFeaturePerTarget(Channel, ce, NAND_DRIVE_FEATURE_ADDR, driverStrength);
        // for all LUNs, do ZQ Calibration
        do
        {
            NandPkg_ZqCalibration(Channel,ce,lun);
        }while(++lun < NAND_LUNS);
    }
    while(++ce < NAND_CES);
}

static void DoAllDeviceZqCalibrationShort(uint32_t Channel, uint32_t driverStrength)
{
    uint8_t ce = 0;
    do
    {
        uint8_t lun = 0;
        // for all LUNs, do ZQ Calibration short
        do
        {
            // NandPkg_ZqCalibrationShort(Channel,ce,lun);
        }while(++lun < NAND_LUNS);
    }
    while(++ce < NAND_CES);
}

//-----------------------------------------------------------------------------
/**
    BoundaryScanDllSweep -- Main entry point for Boundary scan DLL Sweep

    @param[in] const MediaCalCmd_t *pCmd - A pointer to command context

    @return none
**/
//-----------------------------------------------------------------------------
void BoundaryScanDllSweep(MediaCalCmd_t *pCmd)
{
    gbDisableCpuTag = true;
    Debug_Log(cLogMedia, cLogInfo, ("\n\n"));

    //clear the context to clean up last run if any.
    MEM_CLR(&context, sizeof(DllSwContext_t));

    // embed Command parameters into context
    context.pCmd = pCmd;

    // Verify the parameters
    VerifyInputParameters(&context);

    // Init context members needed for memory allocation
    InitContext(&context);

    // Allocate memory for error arrays and result
    AllocateMemory(&context);
    switch(pCmd->opCode)
    {
        case cChannelSweep: // Dllsweep
        case cCeSweep: // Dllsweep
        case cLunSweep: // Dllsweep
        {
            // Save current settings of all parameters
            SaveSettings(&context);

            // Print the run parameters
            Debug_Log(cLogMedia, cLogInfo, ("\nParameters:\n"));
            if(pCmd->opCode == (int)cChannelSweep)
                Debug_Log(cLogMedia, cLogInfo, ("    Op: Channel Sweep\n"));
            else if(pCmd->opCode == (int)cCeSweep)
                Debug_Log(cLogMedia, cLogInfo, ("    Op: CE Sweep\n"));
            else
                Debug_Log(cLogMedia, cLogInfo, ("    Op: Lun Sweep\n"));
            Debug_Log(cLogMedia, cLogInfo, ("    channelMask:0x%02x\n", pCmd->channel));
            if(pCmd->UartPrintEn)
                Debug_Log(cLogMedia, cLogInfo, ("    Eye print:On\n"));
            else
                Debug_Log(cLogMedia, cLogInfo, ("    Eye print:Off\n"));
            if(pCmd->printErrEn)
                Debug_Log(cLogMedia, cLogInfo, ("    Error count print:On\n"));
            else
                Debug_Log(cLogMedia, cLogInfo, ("    Error count print:Off\n"));
            if(pCmd->scramble)
                Debug_Log(cLogMedia, cLogInfo, ("    Scrambler:On\n"));
            else
                Debug_Log(cLogMedia, cLogInfo, ("    Scrambler:Off\n"));
            if(pCmd->fullscan)
                Debug_Log(cLogMedia, cLogInfo, ("    fullscan:On\n"));
            else
                Debug_Log(cLogMedia, cLogInfo, ("    fullscan:Off\n"));
            if( pCmd->ceStart == 0xF)
                Debug_Log(cLogMedia, cLogInfo, ("    CEs:All\n"));
            else
                Debug_Log(cLogMedia, cLogInfo, ("    CEs:[%d-%d]\n", pCmd->ceStart, pCmd->ceEnd));
            if( pCmd->lunStart == 0xF)
                Debug_Log(cLogMedia, cLogInfo, ("    LUNs:All\n"));
            else
                Debug_Log(cLogMedia, cLogInfo, ("    LUNs:[%d-%d]\n", pCmd->lunStart, pCmd->lunEnd));
            if(pCmd->ifSpeedStart || pCmd->ifSpeedEnd)
                Debug_Log(cLogMedia, cLogInfo, ("    IfSpeed:[%d-%d]\n", pCmd->ifSpeedStart, pCmd->ifSpeedEnd));
            else
                Debug_Log(cLogMedia, cLogInfo, ("    IfSpeed:%s (current)\n", ifSpeedString[context.originalSetting.mode.ifSpeed]));

            if(pCmd->socDrvStartVal || pCmd->socDrvEndVal)
                Debug_Log(cLogMedia, cLogInfo, ("    socDrive:[%d-%d]\n", pCmd->socDrvStartVal, pCmd->socDrvEndVal));
            else
                Debug_Log(cLogMedia, cLogInfo, ("    socDrive:%d (current)\n", context.originalSetting.socParams.socDriveStrength));

            if(pCmd->socOdtStart || pCmd->socOdtEnd)
                Debug_Log(cLogMedia, cLogInfo, ("    SocOdt:[%d-%d]\n", pCmd->socOdtStart, pCmd->socOdtEnd));
            else
                Debug_Log(cLogMedia, cLogInfo, ("    SocOdt:%d (current)\n", context.originalSetting.socParams.socOdt));

            if(pCmd->nandDrvStartVal || pCmd->nandDrvEndVal)
                Debug_Log(cLogMedia, cLogInfo, ("    NandDrive:[%d-%d]\n", pCmd->nandDrvStartVal, pCmd->nandDrvEndVal));
            else
                Debug_Log(cLogMedia, cLogInfo, ("    NandDrive:%d (current)\n", context.originalSetting.deviceParams.NandDriveSelect));

            if(pCmd->nandOdtStart || pCmd->nandOdtEnd)
                Debug_Log(cLogMedia, cLogInfo, ("    NandODT:[%d-%d]\n", pCmd->nandOdtStart, pCmd->nandOdtEnd));
            else
                Debug_Log(cLogMedia, cLogInfo, ("    NandODT:%d (current)\n", context.originalSetting.deviceParams.nandOdt));
            if(pCmd->enableRandData)
                Debug_Log(cLogMedia, cLogInfo, ("    dataPattern:Random\n"));
            else
                Debug_Log(cLogMedia, cLogInfo, ("    dataPattern:0x%x\n", pCmd->dataPattern));
            // Call the main function
            SweepParametersAndDoBoundaryScan(&context);
            break;
        }
        // Sets
        case cSetXferSpeed: // Set xfer speed
        {
            XferMode_t mode = GetXferMode();
            Debug_Log(cLogMedia, cLogInfo, ("Setting IfSpeed from %d to %d \n", mode.ifSpeed, pCmd->ifSpeedStart));
            mode.ifSpeed = pCmd->ifSpeedStart;
            SetXferMode( mode );
            break;
        }
        case cSetSocDriveStrength: // Set Soc Drive Strength
        {
            Debug_Log(cLogMedia, cLogInfo, ("Setting SOC drive strength for all channels to %d \n", pCmd->socDrvStartVal));
            SetSocDriverStrengthForAllNandChannels(pCmd->socDrvStartVal);
            break;
        }
        case cSetSocOdt: // Set SOC ODT
        {
            Debug_Log(cLogMedia, cLogInfo, ("Setting SOC ODT all channels to %d \n", pCmd->socOdtStart));
            ChangeSocOdtForAllChannels(pCmd->socOdtStart);
            break;
        }
        case cSetPhySels: // Set PhySels
        {
            uint8_t ch;
            Debug_Log(cLogMedia, cLogInfo, ("Setting SOC PhySel0:%d, PhySel1:%d for all channels\n", pCmd->phSelStart, pCmd->phSelEnd));
            for(ch = 0; ch < NAND_CHANNELS; ch++)
            {
                SetSocPhySelects(Media_GetChannelId(ch), pCmd->phSelStart, pCmd->phSelEnd);
            }
            break;
        }
        case cSetNandDriveStrength: // Set NAND Drive Strength
        {
            Debug_Log(cLogMedia, cLogInfo, ("Setting NAND drive strength for all NANDs to %d \n", pCmd->nandDrvStartVal));
            ChangeNandDriverStrengthForAllChannels(pCmd->nandDrvStartVal);

            break;
        }
        case cSetNandOdt: // Set NAND ODT
        {
            Debug_Log(cLogMedia, cLogInfo, ("Setting NAND ODT for all NANDs to %d \n", pCmd->nandOdtStart));
            ChangeAllNandOdt(pCmd->nandOdtStart);
            break;
        }
        case cWriteBuffer: // WriteBuffer
        {
            context.currentSetting.channel = context.pCmd->channel;
            context.currentSetting.deviceParams.ce = context.pCmd->ceStart;
            if(context.pCmd->ceStart == 0xf)
                context.currentSetting.deviceParams.ce = 0;
            context.currentSetting.deviceParams.lun = context.pCmd->lunStart;
            if(context.pCmd->lunStart == 0xf)
                context.currentSetting.deviceParams.lun = 0;
            Debug_Log(cLogMedia, cLogInfo, ("LunWritePageBuffer Ch:%d(%d) ce:%d Lun:%d\n", context.currentSetting.channel, context.currentSetting.channel, context.currentSetting.deviceParams.ce, context.currentSetting.deviceParams.lun));
            LunWritePageBuffer(&context, 1);
            break;
        }
        case cSetAllParams: // Write all parameters
        {
            uint8_t ch;
            XferMode_t mode = GetXferMode();
            Debug_Log(cLogMedia, cLogInfo, ("Setting IfSpeed from %d to %d \n", mode.ifSpeed, pCmd->ifSpeedStart));
            mode.ifSpeed = pCmd->ifSpeedStart;
            SetXferMode( mode );

            Debug_Log(cLogMedia, cLogInfo, ("Setting SOC drive strength for all channels to %d \n", pCmd->socDrvStartVal));
            SetSocDriverStrengthForAllNandChannels(pCmd->socDrvStartVal);

            Debug_Log(cLogMedia, cLogInfo, ("Setting SOC ODT all channels to %d \n", pCmd->socOdtStart));
            ChangeSocOdtForAllChannels(pCmd->socOdtStart);

            Debug_Log(cLogMedia, cLogInfo, ("Setting NAND drive strength for all NANDs to %d \n", pCmd->nandDrvStartVal));
            ChangeNandDriverStrengthForAllChannels(pCmd->nandDrvStartVal);

            Debug_Log(cLogMedia, cLogInfo, ("Setting NAND ODT for all NANDs to %d \n", pCmd->nandOdtStart));
            ChangeAllNandOdt(pCmd->nandOdtStart);

            Debug_Log(cLogMedia, cLogInfo, ("Setting SOC PhySel0:%d, PhySel1:%d for all channels\n", pCmd->phSelStart, pCmd->phSelEnd));
            for(ch = 0; ch < NAND_CHANNELS; ch++)
                SetSocPhySelects(Media_GetChannelId(ch), pCmd->phSelStart, pCmd->phSelEnd);
            break;
        }
        // Gets
        case cGetXferSpeed: // Get xfer speed
        {
            XferMode_t mode = GetXferMode();
            Debug_Log(cLogMedia, cLogInfo, ("Ifmode: %d IfSpeed:%s(%d) \n", mode.ifMode, ifSpeedString[mode.ifSpeed], mode.ifSpeed));
            break;
        }
        case cGetSocDriveStrength: // Get Soc Drive Strength
        {
            uint8_t ch;
            uint32_t phyCh;
            Debug_Log(cLogMedia, cLogInfo, ("SOC drive strength:\n"));
            for(ch = 0; ch < NAND_CHANNELS; ch++)
            {
                phyCh = ch;
                Debug_Log(cLogMedia, cLogInfo, ("ch:%d(%d) - %d\n", Media_GetChannelId(ch), Media_GetChannelId(phyCh), GetSocDriverStrength(Media_GetChannelId(phyCh))));
            }
            break;
        }
        case cGetSocOdt: // Get SOC ODT
        {
            uint8_t ch;
            uint32_t phyCh;
            Debug_Log(cLogMedia, cLogInfo, ("SOC ODT:\n"));
            for(ch = 0; ch < NAND_CHANNELS; ch++)
            {
                phyCh = ch;
                Debug_Log(cLogMedia, cLogInfo, ("ch:%d(%d) - %d\n", Media_GetChannelId(ch), Media_GetChannelId(phyCh), GetSocOdt(Media_GetChannelId(phyCh))));
            }
            break;
        }
        case cGetPhySels: // Get PhySels
        {
            uint8_t ch;
            uint32_t phyCh;
            PhySetting_t p;
            Debug_Log(cLogMedia, cLogInfo, ("SOC PhySels:\n"));
            for(ch = 0; ch < NAND_CHANNELS; ch++)
            {
                phyCh = ch;
                p = GetSocPhySelects(Media_GetChannelId(ch));
                Debug_Log(cLogMedia, cLogInfo, ("ch:%d(%d) PhSel0:%d, PhSel1:%d\n", Media_GetChannelId(ch), Media_GetChannelId(phyCh), p.phase0, p.phase1));
            }
            break;
        }
        case cGetNandDriveStrength: // Get NAND drive Strength
        {
            uint8_t ch, ce;
            uint8_t phyCh;
            Debug_Log(cLogMedia, cLogInfo, ("NAND Drive Strength:\n"));
            for(ch = 0; ch < NAND_CHANNELS; ch++)
            {
                phyCh = ch;
                for(ce = 0; ce < NAND_CES; ce++)
                {
                    Debug_Log(cLogMedia, cLogInfo, ("ch:%d(%d) ce:%d, Drv:%d\n", Media_GetChannelId(ch), Media_GetChannelId(phyCh), ce, GetNandDriveStrength(Media_GetChannelId(phyCh), ce)));
                }
            }
            break;
        }
        case cGetNandOdt: // Get NAND ODT
        {
            uint8_t ch, ce, i;
            uint8_t phyCh;
            Debug_Log(cLogMedia, cLogInfo, ("NAND ODT:\n"));
            for(ch = 0; ch < NAND_CHANNELS; ch++)
            {
                phyCh = ch;
                for(ce = 0; ce < NAND_CES; ce++)
                {
                    i = GetNandOdt(Media_GetChannelId(phyCh), ce);
                    Debug_Log(cLogMedia, cLogInfo, ("ch:%d ce:%d, ODT:%d\n", Media_GetChannelId(ch),  ce, i));
                }
            }
            break;
        }
        case cReadBuffer:// Read buffer
        {
            context.currentSetting.channel = context.pCmd->channel;
            context.currentSetting.deviceParams.ce = context.pCmd->ceStart;
            if(context.pCmd->ceStart == 0xf)
                context.currentSetting.deviceParams.ce = 0;
            context.currentSetting.deviceParams.lun = context.pCmd->lunStart;
            if(context.pCmd->lunStart == 0xf)
                context.currentSetting.deviceParams.lun = 0;
            Debug_Log(cLogMedia, cLogInfo, ("LunReadPageBuffer Ch:%d(%d) ce:%d Lun:%d\n", context.currentSetting.channel, context.currentSetting.channel, context.currentSetting.deviceParams.ce, context.currentSetting.deviceParams.lun));
            LunReadPageBuffer(&context);
            break;
        }
        case cGetAllParams:// read all parameters
        {
            uint8_t ch, ce, i;
            uint8_t phyCh;
            PhySetting_t p;

            XferMode_t mode = GetXferMode();
            Debug_Log(cLogMedia, cLogInfo, ("Ifmode: %d IfSpeed:%d \n", mode.ifMode, mode.ifSpeed));

            Debug_Log(cLogMedia, cLogInfo, ("SOC drive strength:\n"));
            for(ch = 0; ch < NAND_CHANNELS; ch++)
            {
                phyCh = ch;
                Debug_Log(cLogMedia, cLogInfo, ("ch:%d(%d) - %d\n", Media_GetChannelId(ch), Media_GetChannelId(phyCh), GetSocDriverStrength(Media_GetChannelId(phyCh))));
            }

            Debug_Log(cLogMedia, cLogInfo, ("SOC ODT:\n"));
            for(ch = 0; ch < NAND_CHANNELS; ch++)
            {
                phyCh = ch;
                Debug_Log(cLogMedia, cLogInfo, ("ch:%d(%d)  %d\n", Media_GetChannelId(ch), Media_GetChannelId(phyCh), GetSocOdt(Media_GetChannelId(phyCh))));
            }

            Debug_Log(cLogMedia, cLogInfo, ("SOC PhySels:\n"));
            for(ch = 0; ch < NAND_CHANNELS; ch++)
            {
                phyCh = ch;
                p = GetSocPhySelects(Media_GetChannelId(ch));
                Debug_Log(cLogMedia, cLogInfo, ("ch:%d(%d) PhSel0:%d, PhSel1:%d\n", Media_GetChannelId(ch), Media_GetChannelId(phyCh), p.phase0, p.phase1));
            }

            Debug_Log(cLogMedia, cLogInfo, ("NAND Drive Strength:\n"));
            for(ch = 0; ch < NAND_CHANNELS; ch++)
            {
                phyCh = ch;
                for(ce = 0; ce < NAND_CES; ce++)
                {
                    Debug_Log(cLogMedia, cLogInfo, ("ch:%d(%d) ce:%d, Drv:%d\n", Media_GetChannelId(ch), Media_GetChannelId(phyCh), ce, GetNandDriveStrength(Media_GetChannelId(phyCh), ce)));
                }
            }

            Debug_Log(cLogMedia, cLogInfo, ("NAND ODT:\n"));
            for(ch = 0; ch < NAND_CHANNELS; ch++)
            {
                phyCh = ch;
                for(ce = 0; ce < NAND_CES; ce++)
                {
                    i = GetNandOdt(Media_GetChannelId(phyCh), ce);
                    Debug_Log(cLogMedia, cLogInfo, ("ch:%d(%d) ce:%d, ODT:%d\n", Media_GetChannelId(ch), Media_GetChannelId(phyCh), ce, i));
                }
            }
            break;
        }
        case cWriteReadCompare:
        {
            context.currentSetting.channel = pCmd->channel;
            context.currentSetting.deviceParams.ce = pCmd->ceStart;
            if(pCmd->ceStart == 0xf)
                context.currentSetting.deviceParams.ce = 0;
            context.currentSetting.deviceParams.lun = pCmd->lunStart;
            if(pCmd->lunStart == 0xf)
                context.currentSetting.deviceParams.lun = 0;
            Debug_Log(cLogMedia, cLogInfo, ("WriteReadCompare: Ch:%d(%d) ce:%d Lun:%d\n", context.currentSetting.channel, context.currentSetting.channel, context.currentSetting.deviceParams.ce, context.currentSetting.deviceParams.lun));
            context.errorCount = 0;
            context.risingErrorCount = 0;
            context.fallingErrorCount = 0;
            context.errorCount = 0;
            context.auReadCount = 0;
            LunWritePageBuffer(&context, 1);
            LunReadPageBuffer(&context);
            MeasureError(&context, NAND_PAGE_SIZE);
            // TBD
            //Debug_Log(cLogMedia, cLogInfo, ("ErrorCount by byte compare = %d\n", (NAND_PAGE_SIZE)));
            //Debug_Log(cLogMedia, cLogInfo, ("ErrorCount from ECU = %d UNC:%d\n", HalEcu_GetAuCorrectionCount((uint32_t)NAND_AUS_PER_PAGE), HalEcu_GetCurAuUncorr()));
            PrintBuffer(NAND_PAGE_SIZE,context.pDataBuffer, context.pReadBuffer);
            break;
        }
        case cSetFeatureByLun:
        {
            Debug_Log(cLogMedia, cLogInfo, ("Setting FA=0x%2x for ch = %d, ce = %d, Lun %d to %d \n", pCmd->ifSpeedStart, pCmd->channel, pCmd->ceStart, context.currentSetting.deviceParams.lun, pCmd->dataPattern));
            NandPkg_SetFeaturePerLun(pCmd->channel, context.currentSetting.deviceParams.ce, context.currentSetting.deviceParams.lun, pCmd->ifSpeedStart, pCmd->dataPattern);
            break;
        }
        case cGetFeatureByLun:
        {
            uint32_t driveStrength = 0;
            NandPkg_GetFeaturePerLun(pCmd->channel, context.currentSetting.deviceParams.ce, context.currentSetting.deviceParams.lun, pCmd->ifSpeedStart, &driveStrength);
            Debug_Log(cLogMedia, cLogInfo, ("Getting FA=0x%2x for ch = %d, ce = %d, Lun %d = %d \n", pCmd->ifSpeedStart, pCmd->channel, context.currentSetting.deviceParams.ce, context.currentSetting.deviceParams.lun, driveStrength));
            break;
        }
        case cDllSwSetFeature:
        {
            Debug_Log(cLogMedia, cLogInfo, ("Setting FA=0x%2x for ch = %d, ce = %d to %d \n", pCmd->ifSpeedStart, pCmd->channel, pCmd->ceStart, pCmd->dataPattern));
            NandPkg_SetFeaturePerTarget(pCmd->channel, context.currentSetting.deviceParams.ce, pCmd->ifSpeedStart, pCmd->dataPattern);
            break;
        }
        case cDllSwGetFeature:
        {
            uint32_t driveStrength = 0;
            NandPkg_GetFeaturePerTarget(pCmd->channel, context.currentSetting.deviceParams.ce, pCmd->ifSpeedStart, &driveStrength);
            Debug_Log(cLogMedia, cLogInfo, ("Getting FA=0x%2x for ch = %d, ce = %d = %d \n", pCmd->ifSpeedStart, pCmd->channel, context.currentSetting.deviceParams.ce, driveStrength));
            break;
        }
        case cSingleLunDccTraining:
        {
            /* uint32_t enable  = 0x00110001; // P1=01, P2=00, P3=11h,P4=00
            uint32_t disable = 0;
            DllSwParameters_t* pCur = &(context.currentSetting);

            pCur->channel = context.pCmd->channel;
            pCur->deviceParams.ce = context.pCmd->ceStart;
            if(context.pCmd->ceStart == 0xf)
                pCur->deviceParams.ce = 0;
            pCur->deviceParams.lun = context.pCmd->lunStart;
            if(context.pCmd->lunStart == 0xf)
                pCur->deviceParams.lun = 0;
            Debug_Log(cLogMedia, cLogInfo, ("DccTraining: Ch:%d(%d) ce:%d Lun:%d\n", pCur->channel, pCur->channel, pCur->deviceParams.ce, pCur->deviceParams.lun));
            context.errorCount = 0;
            context.risingErrorCount = 0;
            context.fallingErrorCount = 0;
            context.errorCount = 0;
            context.auReadCount = 0;
            for (pCur->channel = 0; pCur->channel < NAND_CHANNELS; pCur->channel++)
            {
                // skip unwanted channels
                uint32_t channelNum = Media_GetChannelId(pCur->channel);
                if (!(((uint32_t)1 << channelNum) & pCmd->channel))
                {
                    continue;
                }
                context.physicalChannel = channelNum;

                // NandPkg_SetFeaturePerLun(channelNum, pCur->deviceParams.ce, pCur->deviceParams.lun, NAND_DCC_TRAINING_FEATURE_ADDR, enable);
                LunDccTraining(&context);
                // NandPkg_SetFeaturePerLun(channelNum, pCur->deviceParams.ce, pCur->deviceParams.lun, NAND_DCC_TRAINING_FEATURE_ADDR, disable);
            } */

            break;
        }

        case cReadDqTrainingDllsw:
        {
            /* uint32_t enable  = 0x00110001; // P1=01, P2=00, P3=11h,P4=00
            uint32_t disable = 0x00110000;
            DllSwParameters_t* pCur = &(context.currentSetting);

            pCur->channel = context.pCmd->channel;
            pCur->deviceParams.ce = context.pCmd->ceStart;
            if(context.pCmd->ceStart == 0xf)
                pCur->deviceParams.ce = 0;
            pCur->deviceParams.lun = context.pCmd->lunStart;
            if(context.pCmd->lunStart == 0xf)
                pCur->deviceParams.lun = 0;
            Debug_Log(cLogMedia, cLogInfo, ("ReadDqTraining: Ch:%d(%d) ce:%d Lun:%d\n", pCur->channel, pCur->channel, pCur->deviceParams.ce, pCur->deviceParams.lun));
            context.errorCount = 0;
            context.risingErrorCount = 0;
            context.fallingErrorCount = 0;
            context.errorCount = 0;
            context.auReadCount = 0;
            for (pCur->channel = 0; pCur->channel < NAND_CHANNELS; pCur->channel++)
            {
                // skip unwanted channels
                uint32_t channelNum = Media_GetChannelId(pCur->channel);
                if (!(((uint32_t)1 << channelNum) & pCmd->channel))
                {
                    continue;
                }
                context.physicalChannel = channelNum;

                LunReadDqTraining(&context);
            } */
            break;
        }

        case cWriteDqTrainingDllsw:
        {
            /* DllSwParameters_t* pCur = &(context.currentSetting);

            pCur->channel = context.pCmd->channel;
            pCur->deviceParams.ce = context.pCmd->ceStart;
            if(context.pCmd->ceStart == 0xf)
                pCur->deviceParams.ce = 0;
            pCur->deviceParams.lun = context.pCmd->lunStart;
            if(context.pCmd->lunStart == 0xf)
                pCur->deviceParams.lun = 0;
            Debug_Log(cLogMedia, cLogInfo, ("WriteDqTraining: Ch:0x%x ce:%d Lun:%d\n", pCur->channel, pCur->deviceParams.ce, pCur->deviceParams.lun));
            for (pCur->channel = 0; pCur->channel < NAND_CHANNELS; pCur->channel++)
            {
                context.errorCount = 0;
                context.risingErrorCount = 0;
                context.fallingErrorCount = 0;
                context.auReadCount = 0;
                // skip unwanted channels
                uint32_t channelNum = Media_GetChannelId(pCur->channel);
                if (!(((uint32_t)1 << channelNum) & pCmd->channel))
                {
                    continue;
                }
                context.physicalChannel = channelNum;

                LunWriteDqTrainingWrite(&context);
                LunWriteDqTrainingRead(&context);
                MeasureError(&context, 32);
                Debug_Log(cLogMedia, cLogInfo, ("ch:%d(%d) ce:%d lun:%d errors:%d\n", channelNum, channelNum, pCur->deviceParams.ce, pCur->deviceParams.lun, context.errorCount));
                if(context.errorCount)
                {
                    PrintBuffer(32,context.pDataBuffer, context.pReadBuffer);
                }
            } */
            break;
        }
        case cDllSwConfigureOdt:
        {
            const uint32_t matrixOdt[16][2] =   { {0x0040000c, 0x0404000f}, // LSB to MSB: M0, M1, Rtt1, Rtt2
                                                  {0x00000000, 0x00000000},
                                                  {0x00400003, 0x0404000f},
                                                  {0x00000000, 0x00000000},
                                                };
            int i,j,k;
            for (i = 0; i < NAND_CHANNELS; i++)
            {
                for (j = 0; j < NAND_CES; j++)
                {
                    for (k = 0; k < NAND_LUNS; k++)
                    {
                        // NandPkg_ConfigureOdt(Media_GetChannelId(i), j, k, matrixOdt[j][k]);
                    }
                }

            }
            break;
        }
        case cDllSwEnableOdt:
        {
            uint32_t cmdValue  = (0xd5 << 8)| 0x1c;
            int i,j,k;
            for (i = 0; i < NAND_CHANNELS; i++)
            {
                for (j = 0; j < NAND_CES; j++)
                {
                    for (k = 0; k < NAND_LUNS; k++)
                    {
                        // NandPkg_EnDisableOdt(i, j, k, NAND_ODT_FEATURE_ADDR, cmdValue);
                    }
                }

            }
            break;
        }
        case cDllSwDisableOdt:
        {
            uint32_t cmdValue = (0xef << 8) | 0x1b;
            int i,j,k;
            for (i = 0; i < NAND_CHANNELS; i++)
            {
                for (j = 0; j < NAND_CES; j++)
                {
                    for (k = 0; k < NAND_LUNS; k++)
                    {
                        // NandPkg_EnDisableOdt(i, j, k, NAND_ODT_FEATURE_ADDR, cmdValue);
                    }
                }

            }
            break;
        }
        case cZQCalibrationShort:
        {
            Debug_Log(cLogMedia, cLogInfo, ("ZQCalibrationShort to all NAND with %d\n", pCmd->nandDrvStartVal));
            ChangeNandDriverStrengthForAllChannels(pCmd->nandDrvStartVal);
            for (uint8_t channel = 0; channel < NAND_CHANNELS; channel++)
            {
                DoAllDeviceZqCalibrationShort(channel, pCmd->nandDrvStartVal);
            }
            break;
        }
        case cWriteDqTrainingRxDllsw:
        {
            /* DllSwParameters_t* pCur = &(context.currentSetting);

            pCur->channel = context.pCmd->channel;
            pCur->deviceParams.ce = context.pCmd->ceStart;
            if(context.pCmd->ceStart == 0xf)
                pCur->deviceParams.ce = 0;
            pCur->deviceParams.lun = context.pCmd->lunStart;
            if(context.pCmd->lunStart == 0xf)
                pCur->deviceParams.lun = 0;
            Debug_Log(cLogMedia, cLogInfo, ("WriteDqTrainingRx: Ch:%d(%d) ce:%d Lun:%d\n", pCur->channel, pCur->channel, pCur->deviceParams.ce, pCur->deviceParams.lun));
            context.errorCount = 0;
            context.risingErrorCount = 0;
            context.fallingErrorCount = 0;
            context.errorCount = 0;
            context.auReadCount = 0;
            for (pCur->channel = 0; pCur->channel < NAND_CHANNELS; pCur->channel++)
            {
                // skip unwanted channels
                if (!(((uint32_t)1 << pCur->channel) & pCmd->channel))
                {
                    continue;
                }
                context.physicalChannel = pCur->channel;
                uint32_t getFeatureVal = 0;
                uint32_t trainingStatus = LunWriteDqTrainingRx(&context);
                if (trainingStatus == cIoStatePass)
                {
                    // NandPkg_GetFeaturePerLun(pCmd->channel, context.currentSetting.deviceParams.ce, context.currentSetting.deviceParams.lun, NAND_WRITE_TRAINING_RX_FEATURE_ADDR, &getFeatureVal);
                    if (((getFeatureVal >> 4) & 0xFFFF) == 0)
                    {
                        // Debug_Log(cLogMedia, cLogInfo, ("WriteDqTrainingRx->Get feature address %x value %x pass\n",
                        // NAND_WRITE_TRAINING_RX_FEATURE_ADDR, getFeatureVal));
                    }
                    else
                    {
                        // Debug_Log(cLogMedia, cLogInfo, ("WriteDqTrainingRx->Get feature address %x value %x fail\n",
                        // NAND_WRITE_TRAINING_RX_FEATURE_ADDR, getFeatureVal));
                    }
                }
            } */

            break;
        }
        case cOptionHelp:
        {
            Debug_Log(cLogMonitor, cLogInfo, ("dllsw [<option1> <option2> ..]\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    Where options can be:\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    op=<operation>, default = 1 \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        0-ChannelSweep - Consolidates all LUNs in each channel to single eye window\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        1-cCeSweep - Consolidates all LUNs in each CE to single eye window\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        2-cLunSweep - Each lun in a seperate window\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        10-SetXferSpeed - sets xfer speed, accepts if=xx option \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        11-SetSocDriveStrength - sets SOC drive strength, accepts sd=xx option\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        12-SetSocOdt - sets SOC ODT, accepts so=xx option\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        13-SetPhySels -sets SOC PhySelect0&1, accepts ph=[start-end] where 'start' is PhaseSelect0, 'end' is PhySelect1 \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        14-SetNandDriveStrength - sets NAND drive strength, accepts nd=xx option \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        15-SetNandOdt - sets NAND ODT, accepts no=xx option \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        16-WriteBuffer -Writes a random page of data to NAND page buffer, accepts ch=xx, ce=xx, ln=xx options \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        17-SetAllParams - combination of options 10 to 15 \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        20-GetXferSpeed - gets current xfer speed \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        21-GetSocDriveStrength - gets current SOC drive strength\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        22-GetSocOdt - gets current SOC ODT\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        23-GetPhySels -gets current SOC PhySelect0&1\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        24-GetNandDriveStrength - gets current NAND drive strength \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        25-GetNandOdt - gets current NAND ODT\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        26-ReadBuffer -reads data from NAND page buffer, accepts ch=xx, ce=xx, ln=xx options \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        27-GetAllParams - combination of options 20 to 25 \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        28-WriteReadCompare -write-read-compare data from NAND page buffer, accepts ch=xx, ce=xx, ln=xx options \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        48-cWriteDqTrainingRxDllsw -send write training Rx command, accepts ch=xx, ce=xx, ln=xx options \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        49-cZQCalibrationShort -send Zq calibration short command, accepts ch=xx, ce=xx, ln=xx options \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        50-cDllSwEnableOdt -enable set feature ODT\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("        51-cDllSwDisableOdt -disable set feature ODT \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    if=<[start-End]|value>, interface speed 4(200MT)- 8(533MT), default uses current speed\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    ph=<[start-End]|value>, phase range 0-3f max. Default is 0-3F\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    sd=<[start-End]|value>, SOC Drive strength 2-6, default uses current setting\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    so=<[start-End]|value>, SOC ODT 0-7, default uses current setting\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    nd=<[start-End]|value>, NAND drive Select, 2-6, default uses current setting\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    no=<[start-End]|value>, NAND ODT 0-3, default uses current setting(samsung - upto 0xF)\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    ch=<xx>, channel mask in hex, default =1 \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    ce=<[start-End]|value>, Chip Enables, f=all, deault = f\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    ln=<[start-End]|value>, LUNs, f=all, deault = f\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    pr=<0|1> print enable, default =1 \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    ec=<0|1> print error count enable, default = 0 \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    sr=<0|1> scrambler enable, default =1\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    de=<0|1> debug enable, default=0 \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    dp=<dword in hex> data pattern \r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    fs=<0|1>  also print full scan per sweep, default=0\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    sc=<0|1>  0 - Default command options when they are unspecified(default)\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("              1 - Static command options between runs, so no need to specify every time\r\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("    h - this help \r\n\r\n"));
            break;
        }
        default:
        {
            Debug_Log(cLogMedia, cLogInfo, ("Unknown opcode\n"));
            break;
        }
    }
    // Free all allocated memory
    //FreeMemory(&context);

    gbDisableCpuTag = false;

}
#endif

//-----------------------------------------------------------------------------
/**
    Boundary Scan Dll -- Scan Nand Margin

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void BoundaryScanDll(void) // Used
{
    Error_t       error;
    DllSwContext_t Context;

    for (uint32_t phase0 = 0; phase0 < cNumPhase; phase0++)
    {
        for (uint32_t phase1 = 0; phase1 < cNumPhase; phase1++)
        {
            D_PRINTF("Phase0|%3x Phase1|%3x\n", phase0, phase1);
            for (uint8_t ch = 0; ch < gNfInfo.numCh; ch++)
            {
                SetSocPhySelects(ch, phase0, phase1);
            }

            HalCpu_DelayUsec(5);

            uint8_t  au = 0, auCount = 4;
            uint16_t auSize = 4096;
            uint32_t pattern;
            uint8_t* pBuffer = pgDataBuffer;

            do
            {
                SRAND(HalTimer_ReadGlobalTimerTick());
                pattern = RAND();

                MemFillU32(pBuffer, pattern, 4096);

                /// TAG
                MemFillU32(pBuffer, (0x000000 + au), 4);

                pBuffer += auSize;
                au++;
            } while (auCount--);

            for (uint8_t ch = 0; ch < gNfInfo.numCh; ch++)
            {
                Context.currentSetting.channel = ch;
                Context.currentSetting.deviceParams.ce = 0;
                Context.currentSetting.deviceParams.lun = 0;

                // D_PRINTF("Write Page Buffer\n");
                LunWritePageBuffer(&Context, 0);
            }

            for (uint8_t ch = 0; ch < gNfInfo.numCh; ch++)
            {
                Context.currentSetting.channel = ch;
                Context.currentSetting.deviceParams.ce = 0;
                Context.currentSetting.deviceParams.lun = 0;

                // D_PRINTF("Lun Read Error Count\n");
                LunReadPageBuffer(&Context);
            }

            FclCmd_t* pFclCmd = NULL;
            while (gFclCmdUsedCnt != 0)
            {
                pFclCmd = Fcl_CheckCompletion();

                if (pFclCmd != NULL)
                {
                    if (pFclCmd->pMediaCtx->ioOpCode == cIoRead)
                    {
                        uint8_t ch = pFclCmd->pMediaCtx->u.l2p.fields.channel;

                        int* pErrorCount = &gErrarray[(ch * cNumPhase * cNumPhase) + (phase0 * cNumPhase) + phase1];

                        if(pFclCmd->pMediaCtx->status == cIoStatePass)
                        {
                            if(pFclCmd->pMediaCtx->errBitCorCount >= 0)
                            {
                                if ((phase0 == gNfidNandPhyInfo[ch].phsel0) && (phase1 == gNfidNandPhyInfo[ch].phsel1))
                                {
                                    *pErrorCount = DLLSWEEP_CURRENT_SETTING;
                                }
                                else
                                {
                                    *pErrorCount = pFclCmd->pMediaCtx->errBitCorCount;
                                }
                            }
                            else
                            {
                                *pErrorCount = cIntmax;
                            }
                        }
                        else
                        {
                            *pErrorCount = 0xFF;
                        }
                    }

                    Fcl_ReleaseFclCmd(pFclCmd);
                }
            }
        }
    }

    /// PrintFinalReport();
    for (uint8_t ch = 0; ch < gNfInfo.numCh; ch++)
    {
        D_PRINTF("\n");
        D_PRINTF("   ===============================================================================================================================\n");
        D_PRINTF("   |      |          |_________DIE________|___________SOC_____________|___NAND____|    |    |         |_____ Window_____|        |\n");
        D_PRINTF("   | No   | IF-Speed | channel | CE | Lun | Drv | CODT | DODT | REODT | Drv | ODT | Zp | Zn | Zpn ODT | Phase0 | Phase1 | Result |\n");
        D_PRINTF("   ===============================================================================================================================\n");

        D_PRINTF("   %04d    %7d", 0, 1200);

        D_PRINTF("       %2d    %3d   %3d", ch, 0, 0);

        D_PRINTF("   %3d   %3d    %3d     %3d", gNfidNandPhyInfo[ch].socDrv, gNfidNandPhyInfo[ch].cmdOdt, gNfidNandPhyInfo[ch].dataOdt, gNfidNandPhyInfo[ch].reOdt);

        #if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G) && (_NAND_TYPE_ == NAND_3DTLC_2PL)
        if (gNandCap == cNandCap_4T)
            D_PRINTF("    %3d   %3d", NAND_TGL2_200M_DRIVER_STRENGTH_PARAM, ((NAND_TGL2_200M_HIGH_SPEED_SETTING_PARAM & 0xF0) >> 4));
        else if (gNandCap == cNandCap_8T)
            D_PRINTF("    %3d   %3d", (NAND_TGL2_200M_IFC_DRIVER_STRENGTH_PARAM & 0xF), ((NAND_TGL2_200M_IFC_DRIVER_STRENGTH_PARAM & 0xF000) >> 12));
        else if (gNandCap == cNandCap_16T)
            D_PRINTF("    %3d   %3d", (NAND_TGL2_200M_16TB_IFC_DRIVER_STRENGTH_PARAM & 0xF), ((NAND_TGL2_200M_16TB_IFC_DRIVER_STRENGTH_PARAM & 0xF000) >> 12));
        #else
        D_PRINTF("    %3d   %3d", NAND_TGL2_200M_DRIVER_STRENGTH_PARAM, ((NAND_TGL2_200M_HIGH_SPEED_SETTING_PARAM & 0xF0) >> 4));
        #endif

        D_PRINTF("   %3d  %3d    %3d", gNfidNandPhyInfo[ch].zn, gNfidNandPhyInfo[ch].zp, gNfidNandPhyInfo[ch].zpnOdt);

        D_PRINTF("       0x%2x     0x%2x\n", gNfidNandPhyInfo[ch].phsel0, gNfidNandPhyInfo[ch].phsel1);

        for (uint16_t phsel0 = 0; phsel0 < cNumPhase; phsel0++)
        {
            D_PRINTF("\n   phsel0 %2x:", phsel0);

            DllSweepPrintPhase1Row(&Context, ch, phsel0, gErrarray);
        }

        D_PRINTF("\n");
    }

    // for (pCur->deviceParams.NandDriveSelect = (uint8_t)pCmd->nandDrvStartVal; pCur->deviceParams.NandDriveSelect <= (uint8_t)pCmd->nandDrvEndVal; pCur->deviceParams.NandDriveSelect+= DRIVE_STRENGTH_INCREMENT)
    // {
    //     ChangeNandDriverStrengthForAllChannels(pCur->deviceParams.NandDriveSelect);
    //     for (pCur->deviceParams.nandOdt= pCmd->nandOdtStart; pCur->deviceParams.nandOdt <= pCmd->nandOdtEnd; pCur->deviceParams.nandOdt++) // change NAND ODT. range 0 (disabled), 1 (300 ohm), 2 (150 ohm), 3(75 ohm).
    //     {
    //         ChangeAllNandOdt(pCur->deviceParams.nandOdt);
    //         for (pCur->socParams.socDriveStrength = pCmd->socDrvStartVal; pCur->socParams.socDriveStrength <= pCmd->socDrvEndVal; pCur->socParams.socDriveStrength++)
    //         {
    //             SetSocDriverStrengthForAllNandChannels(pCur->socParams.socDriveStrength);
    //             for (pCur->socParams.socOdt = pCmd->socOdtStart; pCur->socParams.socOdt <= pCmd->socOdtEnd; pCur->socParams.socOdt++) // change SOC ODT. range 0 to 7
    //             {
    //                 ChangeSocOdtForAllChannels(pCur->socParams.socOdt);
    //                 // for (pCur->channel = 0; pCur->channel < NAND_CHANNELS; pCur->channel++)
    //                 {
    //                     uint32_t channelNum = Media_GetChannelId(pCur->channel);
    //                     pContext->physicalChannel = channelNum;
    //                     DoChannelSweep(pContext);
    //                 }
    //             }
    //         }

    //     }
    // }
}

#if 0
//-----------------------------------------------------------------------------
/**
    CheckInputParameters -- Checks command parameters for errors.

    @param[in] ediaCalCmd_t *pCmd - A pointer to DllSweep command context

    @return none
**/
//-----------------------------------------------------------------------------
 static void VerifyInputParameters(DllSwContext_t *pContext)
{
    MediaCalCmd_t *pCmd = pContext->pCmd;
    uint8_t start, end;
    //Check opcode and choose the right read function
    if(!SelectReadFunction(pContext))
    {
        return;
    }
    if((pCmd->phSelStart)||(pCmd->phSelEnd))
    {
        start   = pCmd->phSelStart;
        end     = pCmd->phSelEnd;
        VerifyParamBounds(&start, &end, 0, cMaxPhase, "PhaseSel:");
        pCmd->phSelStart = start;
        pCmd->phSelEnd = end;
    }
    if((pCmd->nandDrvStartVal)||(pCmd->nandDrvEndVal))
    {
        start   = pCmd->nandDrvStartVal;
        end     = pCmd->nandDrvEndVal;
        // VerifyParamBounds(&start, &end, NAND_DRIVER_STRENGTH_UNDERDRIVE, NAND_DRIVER_STRENGTH_OVERDRIVE1, "NAND Drive:");
        pCmd->nandDrvStartVal = start;
        pCmd->nandDrvEndVal = end;
    }
    if((pCmd->socDrvStartVal)||(pCmd->socDrvEndVal))
    {
        start   = pCmd->socDrvStartVal;
        end     = pCmd->socDrvEndVal;
        VerifyParamBounds(&start, &end, cMinSocDriverStrength, cMaxSocDriverStrength, "SOC Drive:");
        pCmd->socDrvStartVal = start;
        pCmd->socDrvEndVal = end;
    }
    if((pCmd->nandOdtStart)||(pCmd->nandOdtEnd))
    {
        start   = pCmd->nandOdtStart;
        end     = pCmd->nandOdtEnd;
        VerifyParamBounds(&start, &end, 0, 0x0F, "NAND ODT:");
        pCmd->nandOdtStart = start;
        pCmd->nandOdtEnd = end;
    }
    if((pCmd->socOdtStart)||(pCmd->socOdtEnd))
    {
        start   = pCmd->socOdtStart;
        end     = pCmd->socOdtEnd;
        VerifyParamBounds(&start, &end, 0, cMaxSocOdt, "SOC ODT:");
        pCmd->socOdtStart = start;
        pCmd->socOdtEnd = end;
    }
    if((pCmd->ifSpeedStart)||(pCmd->ifSpeedEnd))
    {
        start   = pCmd->ifSpeedStart;
        end     = pCmd->ifSpeedEnd;
        VerifyParamBounds(&start, &end, cNandIfSpeedMin, cNandIfSpeedMax, "NAND Interface speed:");
        pCmd->ifSpeedStart = start;
        pCmd->ifSpeedEnd = end;
    }
    if(pCmd->ceStart != ALL_CES)
    {
        if (pCmd->ceStart == ALL_CES)
        {
            pCmd->ceStart = (uint8_t)(NAND_CES-1);
        }
        if (pCmd->ceEnd == ALL_CES)
        {
            pCmd->ceEnd = (uint8_t)(NAND_CES-1);
        }
        start   = pCmd->ceStart;
        end     = pCmd->ceEnd;
        VerifyParamBounds(&start, &end, 0, (uint8_t)(NAND_CES-1), "CEs:");
        pCmd->ceStart = start;
        pCmd->ceEnd = end;

    }
    if(pCmd->lunStart != ALL_LUNS)
    {
        if (pCmd->lunStart == ALL_LUNS)
        {
            pCmd->lunStart = (uint8_t)(NAND_LUNS-1);
        }
        if (pCmd->lunEnd == ALL_LUNS)
        {
            pCmd->lunEnd = (uint8_t)(NAND_LUNS-1);
        }
        start   = pCmd->lunStart;
        end     = pCmd->lunEnd;
        VerifyParamBounds(&start, &end, 0, (uint8_t)NAND_LUNS-1, "LUNs:");
        pCmd->lunStart = start;
        pCmd->lunEnd = end;

    }
}

//-----------------------------------------------------------------------------
/**
    VerifyParamBounds -- Parameter bounds checking

    @param[in] uint8_t *pStart      Parameter start vaue
    @param[in] uint8_t *pEnd        Parameter end value
    @param[in] uint8_t lowBound     low bound to check against
    @param[in] uint8_t highBound    high bound to check against
    @param[in] char* pString        descriptive string for parameter

    @return none
**/
//-----------------------------------------------------------------------------
 static void VerifyParamBounds(uint8_t *pStart, uint8_t *pEnd, uint8_t lowBound, uint8_t highBound, const char* pString)
{
    uint8_t temp;
    CheckAndModifyBounds(pStart, lowBound, highBound, pString, "StartVal");
    CheckAndModifyBounds(pEnd, lowBound, highBound, pString, "EndVal");
    if(*pEnd < *pStart)
    {
            Debug_Log(cLogMedia, cLogInfo, ("%s startValue (%d) > end value(%d)!!!!, swapping both \n", pString, *pStart, *pEnd));
            temp = *pStart;
            *pStart = *pEnd;
            *pEnd = temp;
    }
}

//-----------------------------------------------------------------------------
/**
    CheckAndModifyBounds -- Parameter bounds checking

    @param[in] uint8_t *pVal        Parameter to check
    @param[in] uint8_t lowBound     low bound to check against
    @param[in] uint8_t highBound    high bound to check against
    @param[in] char* pString        descriptive string for parameter

    @return none
**/
//-----------------------------------------------------------------------------
 static void CheckAndModifyBounds(uint8_t *pVal, uint8_t lowBound, uint8_t highBound, const char* pString, const char* pString2)
{
    if (*pVal<lowBound)
    {
            Debug_Log(cLogMedia, cLogInfo, ("%s - %s (%d) < low bound (%d)!!!!, limiting to low bound \n", pString, pString2, *pVal, lowBound));
            *pVal = lowBound;
    }
    if (*pVal>highBound)
    {
            Debug_Log(cLogMedia, cLogInfo, ("%s - %s (%d) > high bound (%d)!!!!, limiting to high bound \n", pString, pString2, *pVal, highBound));
            *pVal = highBound;
    }
}

//-----------------------------------------------------------------------------
/**
    InitContext -- Init Context parameters needed before allocating memory
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context
    @return none
**/
//-----------------------------------------------------------------------------
 void InitContext(DllSwContext_t *pContext)
{
    DllSwParameters_t* pCur = &(pContext->currentSetting);
    MediaCalCmd_t *pCmd = pContext->pCmd;

    pContext->sweepCount = 0;
    pContext->legendStrIdx = 0;
    pCur->error = cEcNoError;
    // Check if we need CE specific errorcounts
    if (pCmd->ceStart == ALL_CES)
    {
        pContext->ceStart = 0;
        pContext->ceEnd = (uint8_t)(NAND_CES-1);
    }
    else
    {
        pContext->ceStart = pCmd->ceStart;
        pContext->ceEnd = pCmd->ceEnd;
    }
    // check if we need Lun specific error counts
    if (pCmd->lunStart == ALL_LUNS)
    {
        pContext->lunStart = 0;
        pContext->lunEnd = (uint8_t)(NAND_LUNS-1);
    }
    else
    {
        pContext->lunStart = pCmd->lunStart;
        pContext->lunEnd = pCmd->lunEnd;
    }
}
#endif

void InitCalBuffer(void) // Used
{
    uint32_t dataSetLen, dataLen = (NAND_AUS_PER_PAGE * gFcl.flcEcuAuFmtInfo[DLLSW_ECU_FORMAT].ecuFmtXferSize);
    uint32_t row, len;

    dataSetLen = 4096; //Need to check

    pgDataBuffer            = DDR_AllocBuffer("Init Cal Data Buffer\n", dataLen, 512);
    MEM_CLR(pgDataBuffer ,ALIGN_CEIL(dataLen , 512));
    Debug_Log(cLogMediaState, cLogInfo, ("[FCL ] Cal Data Buf %x @ %x\n", dataLen, pgDataBuffer));

    pgReadBuffer            = DDR_AllocBuffer("Init Cal Read Buffer\n", dataLen, 512);
    MEM_CLR(pgReadBuffer ,ALIGN_CEIL(dataLen , 512));
    Debug_Log(cLogMediaState, cLogInfo, ("[FCL ] Cal Data Buf %x @ %x\n", dataLen, pgReadBuffer));

    // MEM_CLR(pgDataBuffer, dataLen);
    // MEM_CLR(pgReadBuffer, dataLen);

    row = cMaxPhase + 2;
    len = (row * row * sizeof(int)) + (row * (sizeof(int*))); //(row x col) + row ptrs

    pgTotalErrorCountArray  = DDR_AllocBuffer("Init Total Error Count Array\n", len, 8);
    MEM_CLR(pgTotalErrorCountArray ,ALIGN_CEIL(len , 8));
    Debug_Log(cLogMediaState, cLogInfo, ("[FCL ] Cal Data Buf %x @ %x\n", len, pgTotalErrorCountArray));
    pgRisingEdgeCountArray  = DDR_AllocBuffer("Init Rise Edge Count Array\n", len, 8);
    MEM_CLR(pgRisingEdgeCountArray ,ALIGN_CEIL(len , 8));
    Debug_Log(cLogMediaState, cLogInfo, ("[FCL ] Cal Data Buf %x @ %x\n", len, pgRisingEdgeCountArray));
    pgFallingEdgeCountArray = DDR_AllocBuffer("Init Fall Edge Count Array\n", len, 8);
    MEM_CLR(pgFallingEdgeCountArray ,ALIGN_CEIL(len , 8));
    Debug_Log(cLogMediaState, cLogInfo, ("[FCL ] Cal Data Buf %x @ %x\n", len, pgFallingEdgeCountArray));
    pgResultArray           = DDR_AllocBuffer("Init Result Array\n", dataSetLen, 8);
    MEM_CLR(pgResultArray ,ALIGN_CEIL(dataSetLen , 8));
    Debug_Log(cLogMediaState, cLogInfo, ("[FCL ] Error Queue Size %x @ %x\n", dataSetLen, pgResultArray));

    gErrarray = DDR_AllocBuffer("Init Cal Data Buffer\n", 1 * MBYTE, 8);
    MEM_CLR(gErrarray ,ALIGN_CEIL(1 * MBYTE, 8));
    Debug_Log(cLogMediaState, cLogInfo, ("[PAUL ] Debug %x @ %x\n", 1 * MBYTE, gErrarray));
    MEM_SET(gErrarray, 1, 1 * MBYTE);
}

#if 0
//-----------------------------------------------------------------------------
/**
    AllocateMemory -- Allocate all dynamic memory needed for DLL sweep
                      Calculates DllSweep loop counts

    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------
 static void AllocateMemory( DllSwContext_t *pContext)
{
    void* voidPtr;
    int *ptr;
    int **pErrorArray;
    MediaCalCmd_t *pCmd = pContext->pCmd;
    pContext->totalCount = 0;
    uint32_t dataSetLen;
    uint32_t row, len;

    uint32_t dataLen = (NAND_AUS_PER_PAGE * gFcl.flcEcuAuFmtInfo[DLLSW_ECU_FORMAT].ecuFmtXferSize);

    //Allocate memory for data buffers
    pContext->pDataBuffer = pgDataBuffer;
    if(pContext->pCmd->debugEn)
        Debug_Log(cLogMedia, cLogInfo, ("Allocated Data Buffer of %d bytes @ 0x%0x\n", dataLen, pContext->pDataBuffer));
    pContext->pReadBuffer = pgReadBuffer;
    if(pContext->pCmd->debugEn)
        Debug_Log(cLogMedia, cLogInfo, ("Allocated Read Buffer of %d bytes @ 0x%0x\n", dataLen, pContext->pReadBuffer));

    // Fill the data buffer with pattern supplied
    if(!pCmd->enableRandData)
    {
        MemFillU32(pContext->pDataBuffer, pCmd->dataPattern, dataLen );
    }
    else
    {
        // fill data buffer with random(pseudo) data
        MemFillRandomData((uint32_t *)pContext->pDataBuffer, dataLen);
    }

    //Always allocate max irrespctive of passed in Phase0, 1 values in command options
    //to avoid complications in array subscript calculations
    row = cMaxPhase+2;
    len = (row * row * sizeof(int)) + (row * (sizeof(int*))); //(row x col) + row ptrs

    voidPtr = pgTotalErrorCountArray;

    pErrorArray = (int**)voidPtr;

    ptr = ((int *)voidPtr + row);
    //Fill the row starts - Dynamically allocate a multi dimensional array and use subscripts
    for(uint32_t i=0; i<row; i++)
            pErrorArray[i] = ptr + (row*i);

    pContext->pTotalErrorCountArray = (void *) pErrorArray;
    if(pContext->pCmd->debugEn)
        Debug_Log(cLogMedia, cLogInfo, ("Allocated TotalErrorCountArray of %d bytes @ 0x%0x\n", len, pContext->pTotalErrorCountArray));

    voidPtr = pgRisingEdgeCountArray;
    pErrorArray = (int**)voidPtr;

    ptr = ((int *)voidPtr + row);
    //Fill the row starts - Dynamically allocate a multi dimensional array and use subscripts
    for(uint32_t i=0; i<row; i++)
            pErrorArray[i] = ptr + (row*i);

    pContext->pRisingEdgeCountArray = (void *) pErrorArray;
    if(pContext->pCmd->debugEn)
        Debug_Log(cLogMedia, cLogInfo, ("Allocated RisingEdgeCountArray of %d bytes @ 0x%0x\n", len, pContext->pRisingEdgeCountArray));

    voidPtr = pgFallingEdgeCountArray;
    pErrorArray = (int**)voidPtr;

    ptr = ((int *)voidPtr + row);
    //Fill the row starts - Dynamically allocate a multi dimensional array and use subscripts
    for(uint32_t i=0; i<row; i++)
            pErrorArray[i] = ptr + (row*i);

    pContext->pFallingEdgeCountArray = pErrorArray;
    if(pContext->pCmd->debugEn)
        Debug_Log(cLogMedia, cLogInfo, ("Allocated FallingEdgeCountArray of %d bytes @ 0x%0x\n", len, pContext->pFallingEdgeCountArray));

    // Now allocate memory for results
    dataSetLen = (pCmd->ifSpeedEnd - pCmd->ifSpeedStart)+1;
    dataSetLen *= (pCmd->socDrvEndVal - pCmd->socDrvStartVal)+1;
    dataSetLen *= (pCmd->socOdtEnd - pCmd->socOdtStart)+1;
    uint32_t j = (pCmd->nandDrvEndVal - pCmd->nandDrvStartVal);
    // NAND drive value goes in steps of 2.
    if(j)
    {
        j=j/2;
    }
    dataSetLen *= j+1;
    dataSetLen *= (pCmd->nandOdtEnd - pCmd->nandOdtStart)+1;
    j = dataSetLen;  // This is the loop count per channel
    dataSetLen = 0;
    for(uint32_t i = 0; i<NAND_CHANNELS; i++)
    {
        uint32_t channelNum = Media_GetChannelId(i);
        if(pCmd->channel & ((uint32_t)1<<channelNum))
        {
            dataSetLen += j; // Now adjust loop count for no of channels
        }
    }
    if(pCmd->opCode == (uint8_t)cLunSweep)
    {
        // Now adjust loop count for no of Ces and Luns
        dataSetLen *= (pContext->ceEnd - pContext->ceStart)+1;
        dataSetLen *= (pContext->lunEnd - pContext->lunStart)+1;
    }
    else if(pCmd->opCode == (uint8_t)cCeSweep)
    {
        dataSetLen *= (pContext->ceEnd - pContext->ceStart)+1;
    }
    pContext->totalCount = dataSetLen;
    dataSetLen *= sizeof(DllSwParameters_t);

    pContext->pResultArray = pgResultArray;//Need to check array size//MemAlloc(dataSetLen, sizeof(int));
    if(pContext->pCmd->debugEn)
        Debug_Log(cLogMedia, cLogInfo, ("Allocated ResultArray of %d bytes @ 0x%0x\n", dataSetLen, pContext->pResultArray));
}

//-----------------------------------------------------------------------------
/**
    ManualNandTuning -- Logic running the main DLL tuning algorithm

    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------
 static void SweepParametersAndDoBoundaryScan( DllSwContext_t *pContext)
{
    DllSwParameters_t* pCur = &(pContext->currentSetting);
    MediaCalCmd_t *pCmd = pContext->pCmd;

    // initialize time elapsed
    UpdateTimeElapsed(pContext);

    if (!pCmd->scramble)
    {
        DisableScrambleMode(false);
    }
    if(!pCmd->writeAndReadAtSpeed)
        // Now wrtie to the NAND buffers - Reads and compares to make sure data is written right
        if(!WriteToAllNandBuffers(pContext))
            return;

    if(!pCmd->UartPrintEn)
    {
        Debug_Log(cLogMedia, cLogInfo, ("Total no of sweeps: %d\n", pContext->totalCount));
    }
    for (pCur->mode.ifSpeed = pCmd->ifSpeedStart; pCur->mode.ifSpeed <= pCmd->ifSpeedEnd; pCur->mode.ifSpeed++)
    {
        if(GetXferMode().ifSpeed!= pCur->mode.ifSpeed)
        {
            SetXferMode(pCur->mode);
        }
        for (pCur->deviceParams.NandDriveSelect = (uint8_t)pCmd->nandDrvStartVal; pCur->deviceParams.NandDriveSelect <= (uint8_t)pCmd->nandDrvEndVal; pCur->deviceParams.NandDriveSelect+= DRIVE_STRENGTH_INCREMENT)
        {
            ChangeNandDriverStrengthForAllChannels(pCur->deviceParams.NandDriveSelect);
            for (pCur->deviceParams.nandOdt= pCmd->nandOdtStart; pCur->deviceParams.nandOdt <= pCmd->nandOdtEnd; pCur->deviceParams.nandOdt++) // change NAND ODT. range 0 (disabled), 1 (300 ohm), 2 (150 ohm), 3(75 ohm).
            {
                ChangeAllNandOdt(pCur->deviceParams.nandOdt);
                for (pCur->socParams.socDriveStrength = pCmd->socDrvStartVal; pCur->socParams.socDriveStrength <= pCmd->socDrvEndVal; pCur->socParams.socDriveStrength++)
                {
                    SetSocDriverStrengthForAllNandChannels(pCur->socParams.socDriveStrength);
                    for (pCur->socParams.socOdt = pCmd->socOdtStart; pCur->socParams.socOdt <= pCmd->socOdtEnd; pCur->socParams.socOdt++) // change SOC ODT. range 0 to 7
                    {
                        ChangeSocOdtForAllChannels(pCur->socParams.socOdt);
                        for (pCur->channel = 0; pCur->channel < NAND_CHANNELS; pCur->channel++)
                        {
                            uint32_t channelNum = Media_GetChannelId(pCur->channel);
                            if (!(((uint32_t)1 << channelNum) & pCmd->channel))
                            {
                                if(pCmd->debugEn)
                                    Debug_Log(cLogMedia, cLogDebug, ("skipping ch: %d\n", channelNum));
                                continue;
                            }
                            pContext->physicalChannel = channelNum;
                            DoChannelSweep(pContext);
                        }
                    }
                }

            }
        }
    }
    if(!pCmd->UartPrintEn)
    {
        Debug_Log(cLogMedia, cLogInfo, ("Time for %d sweeps: %d secs\n", pContext->totalCount, pContext->timeElapsedInMilliSecs/1000));
    }

    // restore original setup
    pContext->currentSetting = pContext->originalSetting;
    SetSettings(&(pContext->originalSetting));

    PrintFinalReport(pContext);

}

//-----------------------------------------------------------------------------
/**
    FreeMemory -- Frees all dynamic memory allocated for DLL sweep

    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------
 static void FreeMemory(const DllSwContext_t *pContext)
{
    if(pContext->pCmd->debugEn)
        Debug_Log(cLogMedia, cLogInfo, ("Freeing up all allocated memory\n"));
    if(pContext->pDataBuffer)
        MemFree(pContext->pDataBuffer);
    if(pContext->pReadBuffer)
        MemFree(pContext->pReadBuffer);
    if(pContext->pResultArray)
        MemFree(pContext->pResultArray);
    if(pContext->pRisingEdgeCountArray)
        MemFree(pContext->pRisingEdgeCountArray);
    if(pContext->pFallingEdgeCountArray)
        MemFree(pContext->pFallingEdgeCountArray);
    if(pContext->pTotalErrorCountArray)
        MemFree(pContext->pTotalErrorCountArray);

}

//-----------------------------------------------------------------------------
/**
 * SaveSettings - Save SOC and NAND settings to context for later restore
 * Note:only channel 0 settings are stored and while restoring,
 * the stored settings will be restored to all channels
 * @param[in]  const DllSwContext_t *pContext for originalSetting -
 * DllswParameters - SOC, NAND ODT, Dreive strength, NFIF xfer mode, speed

    @return none
**/
//-----------------------------------------------------------------------------

 static void SaveSettings(DllSwContext_t *pContext)
{
    MediaCalCmd_t *pCmd = pContext->pCmd;
    //Note: Only channel 0 settings is stored. All other channesl are expected to be same.
    pContext->originalSetting.mode = GetXferMode();
    pContext->originalSetting.socParams.socDriveStrength = GetSocDriverStrength(pContext->physicalChannel);
    pContext->originalSetting.socParams.socOdt = GetSocOdt(0);
    pContext->originalSetting.deviceParams.nandOdt = GetNandOdt(0,0);
    pContext->originalSetting.deviceParams.NandDriveSelect = GetNandDriveStrength(0,0);
    pContext->originalSetting.phy = GetSocPhySelects(0);

    // if use default
    if((0 == pCmd->ifSpeedStart) && (0 == pCmd->ifSpeedEnd))
    {
        pCmd->ifSpeedStart = pContext->originalSetting.mode.ifSpeed;
        pCmd->ifSpeedEnd = pContext->originalSetting.mode.ifSpeed;
    }
    if((0 == pCmd->socDrvStartVal) && (0 == pCmd->socDrvEndVal))
    {
        pCmd->socDrvStartVal = pContext->originalSetting.socParams.socDriveStrength;
        pCmd->socDrvEndVal = pContext->originalSetting.socParams.socDriveStrength;
    }
    if((0 == pCmd->nandDrvStartVal) && (0 == pCmd->nandDrvEndVal))
    {
        pCmd->nandDrvStartVal = pContext->originalSetting.deviceParams.NandDriveSelect;
        pCmd->nandDrvEndVal = pContext->originalSetting.deviceParams.NandDriveSelect;
    }
    if((0 == pCmd->socOdtStart) && (0 == pCmd->socOdtEnd))
    {
        pCmd->socOdtStart = pContext->originalSetting.socParams.socOdt;
        pCmd->socOdtEnd = pContext->originalSetting.socParams.socOdt;
    }
    if((0 == pCmd->nandOdtStart) && (0 == pCmd->nandOdtEnd))
    {
        pCmd->nandOdtStart =  pContext->originalSetting.deviceParams.nandOdt;
        pCmd->nandOdtEnd = pContext->originalSetting.deviceParams.nandOdt;
    }
    pContext->currentSetting = pContext->originalSetting;
}

//-----------------------------------------------------------------------------
/**
    WriteToAllNandBuffers -- Setup the NAND buffers with the data with slow speed and best SOC, NAND parameters
    to makes sure the data made it to the NAND buffers.
    The data is also read back and verified. A report is also printed to the UART

    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/

 static bool WriteToAllNandBuffers(DllSwContext_t *pContext)
{
    DllSwParameters_t *pCur = &pContext->currentSetting;
    MediaCalCmd_t *pCmd = pContext->pCmd;
    measureReadErrorCounts_t pTempReadFunction;
    bool result = true;

    // Save the original settings
    SaveSettings(pContext);

    // setup slow interface speed and best soc and nand parameters
    pCur->mode = pContext->currentSetting.mode;
    pCur->mode.ifSpeed = cNandIfWriteSpeed;
    pCur->socParams.socDriveStrength = WRITE_SOC_DRV;
    pCur->socParams.socOdt = WRITE_SOC_ODT;
    pCur->deviceParams.nandOdt = WRITE_NAND_ODT;
    pCur->deviceParams.NandDriveSelect = WRITE_NAND_DRV;
    SetSettings(pCur);

    // Store away current read
    pTempReadFunction = pContext->pReadFunction;

    // Do read followed by write for following algo
    pContext->pReadFunction = WriteReadLunBuffers;

    Debug_Log(cLogMedia, cLogInfo, ("NAND Write Report:\n"));
    Debug_Log(cLogMedia, cLogInfo, ("    Channel CE Lun IfSpeed Result\n"));
    for (pCur->channel = 0; pCur->channel < NAND_CHANNELS; pCur->channel++)
    {
        // skip unwanted channels
        uint32_t channelNum = Media_GetChannelId(pCur->channel);
        if (!(((uint32_t)1 << channelNum) & pCmd->channel))
        {
            continue;
        }
        pContext->physicalChannel = channelNum;
        for(pCur->deviceParams.ce = pContext->ceStart; pCur->deviceParams.ce <= pContext->ceEnd; pCur->deviceParams.ce++) // loop all CEs in Channel
        {
            for(pCur->deviceParams.lun=pContext->lunStart; pCur->deviceParams.lun <= pContext->lunEnd; pCur->deviceParams.lun++) // Loop all LUNs in CE
            {
                bounderyScanCtxt_t  bScanContext, *pBScanContext;
                pContext->pBScanContext = &bScanContext;
                pBScanContext = &bScanContext;
                pBScanContext->algo = cWalkThroughCenterHorizontally;
                ClearArrays(pContext);
                pContext->currentSetting.error = cEcNoError;
                while(pBScanContext->algo < cWalkLast)
                {
                    // Also Verifies the data made it to the NAND without errors
                    // after writing.
                    if(GetAZeroLocation(pContext))
                        break;
                    if(pCur->error != cEcNoError)
                    {
                        pContext->currentSetting.error = cEcMioUncorrectable;
                        Debug_Log(cLogMedia, cLogInfo, ("Writing to buffers failed with IO error!!!!!\n"));
                        DllSweepPrintErrorArray(pContext, pContext->pTotalErrorCountArray);
                        result = false;
                        break;
                    }
                    pBScanContext->algo = (ScanAlgorithm_t) ((int)pBScanContext->algo + 1);
                }
                if((pBScanContext->algo >= cWalkLast))
                {
                    pContext->currentSetting.error = cEcError;
                    DllSweepPrintErrorArray(pContext, pContext->pTotalErrorCountArray);
                    Debug_Log(cLogMedia, cLogInfo, ("Writing to buffers failed with all algos!!!!!\n"));
                    result = false;
                }
                Debug_Log(cLogMedia, cLogInfo, ("     %3d  %3d %3d  %s    %s\n", channelNum, pCur->deviceParams.ce, pCur->deviceParams.lun, ifSpeedString[pCur->mode.ifSpeed], GetErrorString(pContext->currentSetting.error)));
                if(pCmd->debugEn)
                {
                    DllSweepPrintErrorArray(pContext, pContext->pTotalErrorCountArray);
                }
            }
        }
    }
    pContext->pReadFunction = pTempReadFunction;
    return result;
}

//-----------------------------------------------------------------------------
/**
    DoChannelSweep -- Sweeps a channel, adjusts error collections based on CE or Lun
    as per the opcode provided

    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/

 static void DoChannelSweep(DllSwContext_t *pContext)
{
    DllSwParameters_t* pCur = &(pContext->currentSetting);
    MediaCalCmd_t *pCmd = pContext->pCmd;
    if(pCmd->opCode == (uint8_t)cChannelSweep)
    {
        DoDllSweep(pContext); // DLL phase sweep
    }
    else
    {
        for(pCur->deviceParams.ce = pContext->ceStart; pCur->deviceParams.ce <= pContext->ceEnd; pCur->deviceParams.ce++) // loop all CEs in Channel
        {
            if(pCmd->opCode == (uint8_t)cCeSweep)
            {
                DoDllSweep(pContext); // DLL phase sweep
            }
            else
            {
                for(pCur->deviceParams.lun = pContext->lunStart; pCur->deviceParams.lun <= pContext->lunEnd; pCur->deviceParams.lun++) // Loop all LUNs in CE
                {
                    if(pCmd->opCode == (uint8_t)cLunSweep)
                    {
                        DoDllSweep(pContext); // DLL phase sweep
                    }
                    else
                    {
                        Debug_Log(cLogMedia, cLogError, ("!!!Unknown opcode (Opcode = %d)\n", pCmd->opCode));
                        return;
                    }
                }
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    SelectReadFunction -- Sets up Read function pointer depending on opcode

    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/

static bool SelectReadFunction(DllSwContext_t *pContext)
{
    MediaCalCmd_t *pCmd = pContext->pCmd;
    if(pCmd->opCode == (uint8_t)cLunSweep)
    {
        if(pCmd->writeAndReadAtSpeed)
        {
            pContext->pReadFunction = &WriteReadLunBuffers;
        }
        else
        {
            pContext->pReadFunction = &MeasureLunReadErrorCount;
        }
    }
    else if(pCmd->opCode == (uint8_t)cCeSweep)
    {
        pContext->pReadFunction = &MeasureCeReadErrorCount;
    }
    else if(pCmd->opCode == (uint8_t)cChannelSweep)
    {
        pContext->pReadFunction = &MeasureChannelReadErrorCount;
    }
    else if(pCmd->opCode == (uint8_t)cOptionHelp) // For help command just return
    {
        return true;
    }
    else
    {
        return false ; //pContext->pReadFunction = &WriteReadLunBuffers;
    }
    return true;
}

//-----------------------------------------------------------------------------
/**
    PrintFinalReport -- Prints final report of all sweeps done

    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/

 static void PrintFinalReport( DllSwContext_t *pContext)
{
    MediaCalCmd_t *pCmd = pContext->pCmd;
    int failCount = 0;
    int passCount = 0;
    int **pErrorArray = pContext->pRisingEdgeCountArray;

    SetMemory(&(pErrorArray[0][0]), MEM_SET_VALUE, (cMaxPhase+2)*(cMaxPhase+2)*sizeof(int));
    // Report generation
    if(0 == pContext->sweepCount)
    {
        Debug_Log(cLogMedia, cLogInfo, ("\n   No results to print!!!!!:\n"));
    }
    Debug_Log(cLogMedia, cLogInfo, ("\n   DLL Sweep Results:\n"));
    for(uint32_t i = 0; i < pContext->sweepCount; i++)
    {
        char special=' ';
        if(i==0)
        {
            if(pCmd->opCode == (uint8_t)cLunSweep)
            {
                Debug_Log(cLogMedia, cLogInfo, ("   ======================================================================================================================\n"));
                Debug_Log(cLogMedia, cLogInfo, ("   |      |          |____SOC_____|___NAND____|         |    |     |__________________ Window__________________|        |\n"));
                Debug_Log(cLogMedia, cLogInfo, ("   | No   | IF-Speed | Drv | ODT  | Drv | ODT | channel | CE | Lun | Phase0 | Phase1 | Horiz | Vertical | Area | Result |\n"));
                Debug_Log(cLogMedia, cLogInfo, ("   ======================================================================================================================\n"));
            }
            else if(pCmd->opCode == (uint8_t)cCeSweep)
            {
                Debug_Log(cLogMedia, cLogInfo, ("   ================================================================================================================\n"));
                Debug_Log(cLogMedia, cLogInfo, ("   |      |          |____SOC_____|___NAND____|         |    |__________________ Window__________________|        |\n"));
                Debug_Log(cLogMedia, cLogInfo, ("   | No   | IF-Speed | Drv | ODT  | Drv | ODT | channel | CE | Phase0 | Phase1 | Horiz | Vertical | Area | Result |\n"));
                Debug_Log(cLogMedia, cLogInfo, ("   ================================================================================================================\n"));
            }
            else if(pCmd->opCode == (uint8_t)cChannelSweep)
            {
                Debug_Log(cLogMedia, cLogInfo, ("   ===========================================================================================================\n"));
                Debug_Log(cLogMedia, cLogInfo, ("   |      |          |____SOC_____|___NAND____|         |__________________ Window__________________|        |\n"));
                Debug_Log(cLogMedia, cLogInfo, ("   | No   | IF-Speed | Drv | ODT  | Drv | ODT | channel | Phase0 | Phase1 | Horiz | Vertical | Area | Result |\n"));
                Debug_Log(cLogMedia, cLogInfo, ("   ===========================================================================================================\n"));
            }

        }
        if(pContext->pResultArray[i].window.center.phase0 == 0 && pContext->pResultArray[i].window.center.phase1 == 0)
        {
            special = '*';
            failCount++;
        }
        else
        {
            passCount++;
        }
        Debug_Log(cLogMedia, cLogInfo, ("   %04d%c    %7s",
                                        i+1,
                                        special,
                                        ifSpeedString[pContext->pResultArray[i].mode.ifSpeed]
                                        ));
        Debug_Log(cLogMedia, cLogInfo, ("   %3d   %3d",
                                        pContext->pResultArray[i].socParams.socDriveStrength,
                                        pContext->pResultArray[i].socParams.socOdt
                                        ));

        Debug_Log(cLogMedia, cLogInfo, ("    %3d    %3d",
                                        pContext->pResultArray[i].deviceParams.NandDriveSelect,
                                        pContext->pResultArray[i].deviceParams.nandOdt
                                        ));

        if(pCmd->opCode == (uint8_t)cLunSweep)
        {
            Debug_Log(cLogMedia, cLogInfo, ("      %1d    %3d   %3d",
                                            pContext->pResultArray[i].channel,
                                            pContext->pResultArray[i].deviceParams.ce,
                                            pContext->pResultArray[i].deviceParams.lun
                                            ));
        }
        else if(pCmd->opCode == (uint8_t)cCeSweep)
        {
            Debug_Log(cLogMedia, cLogInfo, ("      %1d    %3d",
                                            pContext->pResultArray[i].channel,
                                            pContext->pResultArray[i].deviceParams.ce
                                            ));
        }
        else if(pCmd->opCode == (uint8_t)cChannelSweep)
        {
            Debug_Log(cLogMedia, cLogInfo, ("      %1d",
                                            pContext->pResultArray[i].channel
                                            ));
        }
        Debug_Log(cLogMedia, cLogInfo, ("        %2d       %2d       %2d      %2d     %5d   %s\n",
                                        pContext->pResultArray[i].window.center.phase0,
                                        pContext->pResultArray[i].window.center.phase1,
                                        pContext->pResultArray[i].window.horizontalSize,
                                        pContext->pResultArray[i].window.verticalSize,
                                        pContext->pResultArray[i].window.area,
                                        GetErrorString(pContext->pResultArray[i].error)
                                        ));

        if((0 != pContext->pResultArray[i].window.center.phase0) || (0 != pContext->pResultArray[i].window.center.phase1))
            pErrorArray[ pContext->pResultArray[i].window.center.phase0][ pContext->pResultArray[i].window.center.phase1] = DLLSWEEP_WINDOW_CENTER;
    }
    Debug_Log(cLogMedia, cLogInfo, ("\n\n   ------------------------------\n"));
    Debug_Log(cLogMedia, cLogInfo, ("   FailCount = %d\n", failCount));
    Debug_Log(cLogMedia, cLogInfo, ("   PassCount = %d\n", passCount));
    Debug_Log(cLogMedia, cLogInfo, ("   -------------------------------\n"));
    if(pContext->sweepCount > 1)
    {
        uint8_t UartPrintEn = pCmd->UartPrintEn;
        uint8_t printErrEn = pCmd->printErrEn;
        Debug_Log(cLogMedia, cLogInfo, ("\n   Map of all eye centers:\n"));
        pCmd->UartPrintEn = 1;
        pCmd->printErrEn = 0;
        DllSweepPrintErrorArray(pContext, pErrorArray);
        pCmd->UartPrintEn = UartPrintEn;
        pCmd->printErrEn  = printErrEn;
    }
}

//-----------------------------------------------------------------------------
/**
 * SetSettings -- set up soc and nand with passed in settings
 *
    @param[in]  DllSwParameters_t *pCur - A pointer to settings that needs to be set

    @return none
**/
//-----------------------------------------------------------------------------

 void SetSettings(DllSwParameters_t const *pCur)
{
    if(GetXferMode().ifSpeed!= pCur->mode.ifSpeed)
    {
        SetXferMode(pCur->mode);
    }
    ChangeNandDriverStrengthForAllChannels(pCur->deviceParams.NandDriveSelect);
    SetSocDriverStrengthForAllNandChannels(pCur->socParams.socDriveStrength);
    ChangeSocOdtForAllChannels(pCur->socParams.socOdt);
    ChangeAllNandOdt(pCur->deviceParams.nandOdt);
    for (uint8_t ch = 0; ch < NAND_CHANNELS; ch++)
    {
       SetSocPhySelects(Media_GetChannelId(ch), pCur->phy.phase0, pCur->phy.phase1);
    }
}

//-----------------------------------------------------------------------------
/**
 * SetCurrentSettings -- set up soc and nand with current settings in context
 *
    @param[in]  DllSwParameters_t *pCur - A pointer to the context

    @return none
**/
//-----------------------------------------------------------------------------

 void SetCurrentSettings(DllSwContext_t const *pContext)
{
    SetSettings(&pContext->originalSetting);
}

//-----------------------------------------------------------------------------
/**
 * PrintHeader -- Prints all the parameter settings for current sweep
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------

 void PrintHeader(const DllSwContext_t *pContext)
{
    MediaCalCmd_t *pCmd = pContext->pCmd;
    const DllSwParameters_t *pCur = &(pContext->currentSetting);
    if(pCmd->UartPrintEn)
    {
        Debug_Log(cLogMedia, cLogInfo, ("\n    "));
        Debug_Log(cLogMedia, cLogInfo, ("No:%d/%d ", pContext->sweepCount+1, pContext->totalCount ));
        if (!pCmd->scramble)
        {
            Debug_Log(cLogMedia, cLogInfo, ("Scrambler:Off "));
        }
        else
        {
            Debug_Log(cLogMedia, cLogInfo, ("Scrambler:On "));
        }
        Debug_Log(cLogMedia, cLogInfo, ("ifMode:%d ", pCur->mode.ifMode));
        Debug_Log(cLogMedia, cLogInfo, ("ifspeed:%s ", ifSpeedString[pCur->mode.ifSpeed]));
        Debug_Log(cLogMedia, cLogInfo, ("NAND_Drv:%d ", pCur->deviceParams.NandDriveSelect));
        Debug_Log(cLogMedia, cLogInfo, ("Nand_ODT:%d ", pCur->deviceParams.nandOdt));
        Debug_Log(cLogMedia, cLogInfo, ("SOC_Drv:%d ", pCur->socParams.socDriveStrength));
        Debug_Log(cLogMedia, cLogInfo, ("SOC_ODT:%d ", pCur->socParams.socOdt));
        Debug_Log(cLogMedia, cLogInfo, ("ch:%d  ", pCur->channel));
        if(pCmd->opCode >= (uint8_t)cCeSweep)
        {
            Debug_Log(cLogMedia, cLogInfo, ("ce:%d  ", pCur->deviceParams.ce));
        }
        if(pCmd->opCode == (uint8_t)cLunSweep)
        {
            Debug_Log(cLogMedia, cLogInfo, ("lun:%d  \n", pCur->deviceParams.lun));
        }
    }
    else
    {
        Debug_Log(cLogMedia, cLogInfo, ("."));
        if((pContext->sweepCount) && (pContext->sweepCount%60) == 0)
        {
            Debug_Log(cLogMedia, cLogInfo, ("\n"));
            Debug_Log(cLogMedia, cLogInfo, ("%d seconds for sweeps: %d\n", pContext->totalCount, pContext->timeElapsedInMilliSecs/1000));
        }

    }
}

//-----------------------------------------------------------------------------
/**
 * GetErrorString -- Returns a string denoting the error code
 *
    @param[in] Error_t Error code

    @return pointer to a null terminated error desc string
**/
//-----------------------------------------------------------------------------

 static const char* GetErrorString(Error_t error)
{
    switch(error)
    {
        case cEcNoError: return "cEcNoError"; break;
        case cEcMioUncorrectable: return "cEcMioUncorrectable"; break;
        case cEcError: return "cEcError"; break;
        case cEcMediaAllocationInvalidSignature: return "cEcMediaAllocationGeneral"; break;
        case cEcMioTimeoutDetect: return "cEcMioTimeoutDetect"; break;
        default: return "unknown"; break;
    }
}

//-----------------------------------------------------------------------------
/**
 * DoDllSweep -- Chooses between full sweep or boundary scan sweep
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------
bounderyScanCtxt_t gBScanContext;
 static void DoDllSweep(DllSwContext_t* pContext)
{
    bounderyScanCtxt_t *pBScanContext = &gBScanContext;
    pContext->pBScanContext = pBScanContext;
    pBScanContext->algo = cWalkThroughCenterHorizontally;
    pContext->currentSetting.error = cEcNoError;
    pContext->currentSetting.window.area = 0;
    pContext->currentSetting.window.horizontalSize = 0;
    pContext->currentSetting.window.verticalSize = 0;

    ClearArrays(pContext);
    PrintHeader(pContext);
    while(pBScanContext->algo < cWalkLast)
    {
        if(GetAZeroLocation(pContext))
        {
            DoBoundaryScanDllSweep(pContext);
            pContext->pResultArray[pContext->sweepCount] = pContext->currentSetting;
            MarkEyeAverage(pContext, pContext->pTotalErrorCountArray);
            if((pContext->currentSetting.window.area >= MINIMUM_EYE_AREA)&&
            (pContext->currentSetting.window.area <= MAXIMUM_EYE_AREA)&&
            (pContext->currentSetting.window.horizontalSize <= MAX_WINDOW_LENGTH)&&
            (pContext->currentSetting.window.verticalSize <= MAX_WINDOW_LENGTH))
            {
                break;
            }
        }
        pBScanContext->algo++;
    }
    if(pBScanContext->algo >= cWalkLast)
    {
        if (pContext->pCmd->UartPrintEn)
        {
            Debug_Log(cLogMedia, cLogInfo, ("    !!!!BoundaryScan Failed!!!, continuing...  :\n"));
        }
        if(pContext->currentSetting.error == cEcNoError)
        {
            pContext->currentSetting.error = cEcMioUncorrectable;
        }
        pContext->pResultArray[pContext->sweepCount] = pContext->currentSetting;
        MarkEyeAverage(pContext, pContext->pTotalErrorCountArray);
    }
    UpdateTimeElapsed(pContext);
    if (pContext->pCmd->UartPrintEn)
    {
        Debug_Log(cLogMedia, cLogInfo, ("    Window: center.x = %2d, center.y = %2d, Horizontal Size = %3d, Vertical Size = %3d, Area:%5d, seconds Elapsed = %d\n",
                                pContext->currentSetting.window.center.phase1,
                                pContext->currentSetting.window.center.phase0,
                                pContext->currentSetting.window.horizontalSize,
                                pContext->currentSetting.window.verticalSize,
                                pContext->currentSetting.window.area,
                                pContext->timeElapsedInMilliSecs/1000
                                ));
    }
    if((pContext->pCmd->UartPrintEdgeErrorEn))
    {
        DllSweepPrintAllErrorArrays(pContext);
    }
    else
    {
        if (pContext->pCmd->UartPrintEn)
        {
            Debug_Log(cLogMedia, cLogInfo, ("    Eye   :\n"));
        }
        DllSweepPrintErrorArray(pContext, pContext->pTotalErrorCountArray);
    }
    // if full scan is also requested, do it here and print it.
    if(pContext->pCmd->fullscan)
    {
        PhySetting_t ret;
        int **pErrorArray = pContext->pTotalErrorCountArray;

        // clear the arrays
        ClearArrays(pContext);

        DoFullDllSweep(pContext);
        pContext->currentSetting.window  = ProcessEye(pContext, pContext->pTotalErrorCountArray);
        ret = pContext->currentSetting.window.center;
        pErrorArray[ret.phase0][ret.phase1] = DLLSWEEP_WINDOW_CENTER;
        DllSweepPrintErrorArray(pContext, pContext->pTotalErrorCountArray);
    }
    // Incerase the sweep count here. This fuction will be
    // called once per sweep
    pContext->sweepCount++;
}

//-----------------------------------------------------------------------------
/**
 * DoFullDllSweep -- Does complete DLL sweep walking through all values of Phase selects 0,1
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------

 static void DoFullDllSweep( DllSwContext_t* pContext)
{
    PhySetting_t *pPhy;
    pPhy = &(pContext->currentSetting.phy);
    const MediaCalCmd_t *pCmd = pContext->pCmd;
    for ( pPhy->phase0 = (uint8_t)pCmd->phSelStart; pPhy->phase0 <= (uint8_t)pCmd->phSelEnd; pPhy->phase0++)
    {
        for (pPhy->phase1 = (uint8_t)pCmd->phSelStart; pPhy->phase1 <= (uint8_t)pCmd->phSelEnd; pPhy->phase1++)
        {
            if((uint32_t)GetErrorCount(pContext)== U32_MAX)
                return;
        }
    }

}

const char borderStr[][17] = {"BORDER_NONE","BORDER_ON_LEFT","BORDER_ON_TOP"," ","BORDER_ON_RIGHT", " ", " ", " ", "BORDER_ON_BOTTOM"};
    // (using clockwise walk left --> up --> right --> bottom)
    // Legend: '-' errorCount == 0
    //         '*' errorCount != 0
    //         '.' unknown (did not collect error count)
    //         'U' uncorrectable
    //         BORDER is the area where a '-' becomes a '*' in the eye - Border of the eye
    //         adj is the * location next to border
    // ch:0  ifspeed:0 SOC Drv:4 NAND ODT:0
    // phsel1   :0123456789ABCDEF0123456789ABCDEF0123456789ABCDEF0123456789ABCDEF
    // phsel0 06:................................................................
    // phsel0 07:................................................................
    // phsel0 08:..........************************************************......
    // phsel0 09:..........*-------------------------------------------*--**.....
    // phsel0 0A:..........*-...........BORDER_ON_TOP.................-----*.....
    // phsel0 0B:..........*-.............................................-*.....
    // phsel0 0C:..........*-.............................................-*.....
    // phsel0 0D:..........*-.............................................-*.....
    // phsel0 0E:..........*-.............................................-*.....
    // phsel0 0F:..........*-.............................................-*.....
    // phsel0 10:..........*-.............................................-*.....
    // phsel0 11:..........*-.............................................-*.....
    // phsel0 12:..........*-.............................................-*.....
    // phsel0 13:..........*-.............................................-*.....
    // phsel0 14:..........*-B...........................................B-*.....
    // phsel0 15:..........*-O...........................................O-*.....
    // phsel0 16:..........*-R...........................................R-*.....
    // phsel0 17:..........*-D...........................................D-*.....
    // phsel0 18:..........*-E...........................................E-*.....
    // phsel0 19:..........*-R...........................................R-*.....
    // phsel0 1A:..........*-_....................X(average of eye)......_-*.....
    // phsel0 1B:..........*-O...........................................O-*.....
    // phsel0 1C:..........*-N...........................................N-*.....
    // phsel0 1D:..........*-L..........................................._-*.....
    // phsel0 1E:..........*-E...........................................R-*.....
    // phsel0 1F:..........*-F-------------------(border search start)...I-*.....
    // phsel0 20:..........*-T...........................................G-*.....
    // phsel0 21:..........*-............................................H-*.....
    // phsel0 22:..........*-............................................T-*.....
    // phsel0 23:..........*-.............................................-*.....
    // phsel0 24:..........*-.............................................-*.....
    // phsel0 25:..........*-.............................................-*.....
    // phsel0 26:..........*-.............................................-*.....
    // phsel0 27:..........*-.............................................-*.....
    // phsel0 28:..........*-.............................................-*.....
    // phsel0 29:..........*-............................................--*.....
    // phsel0 2A:..........*-..........BORDER_ON_BOTTOM..................-**.....
    // phsel0 2B:..........*----------------------------------------------*......
    // phsel0 2C:..........************************************************......
    // phsel0 2D:................................................................
    // phsel0 2E:................................................................
    // phsel0 2F:................................................................
    // phsel0 30:................................................................
//-----------------------------------------------------------------------------
/**
 * DoBoundaryScanDllSweep -- Does Boundary scan sweep sweep
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------

 static void DoBoundaryScanDllSweep(DllSwContext_t* pContext)
{
    const MediaCalCmd_t *pCmd = pContext->pCmd;
    bounderyScanCtxt_t *pBScanContext = pContext->pBScanContext;
    do
    {
        GetBorderErrorCount(pContext);

        // return doing nothing if a transfer error is detected
        if(pContext->currentSetting.error != cEcNoError)
            return;

        if(pBScanContext->borderErrorCount == 0)
        {
            if(pBScanContext->border.phase1 == pCmd->phSelStart) // reached the edge of matrix
            {
                pBScanContext->borderState = BORDER_ON_LEFT;
                break;
            }
            else
            {
                pBScanContext->border.phase1--;
            }
        }
        else //reached a border
        {
            pBScanContext->border.phase1++;
            pBScanContext->borderState = BORDER_ON_LEFT;
            break;
        }
    }while(1);

    if(BORDER_NONE == (pBScanContext->borderState))
    {
        return;
    }
    PhySetting_t beginWalk = pBScanContext->border;
    uint8_t beginState = pBScanContext->borderState;

    int maxCount = (pCmd->phSelEnd - pCmd->phSelStart)+1;
    maxCount *= maxCount;
    // Now, walk along the border until you go full circle
    do
    {
        pBScanContext->border = GetNext(pContext);
        maxCount--;
        if(!maxCount || (pContext->currentSetting.error != cEcNoError)) return;

    } while (!(ComparePhySettings(beginWalk, pBScanContext->border) && (pBScanContext->borderState == beginState)) );
}

//-----------------------------------------------------------------------------
/**
 * GetAZeroLocation -- Get a zero error location in the matrix, a point in the eye so we can do boundary scan
 *  starting from that location
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return bool returns if we got a zero error location (x, y)
**/
//-----------------------------------------------------------------------------

 static bool  GetAZeroLocation( DllSwContext_t* pContext)
{
    bounderyScanCtxt_t *pBScanContext = pContext->pBScanContext;
    MediaCalCmd_t *pCmd = pContext->pCmd;
    int zeroCount=0;
    //Note: We intentionaly fall through caes below
    switch (pBScanContext->algo)
    {
        case cWalkThroughCenterHorizontally:
            // now let us walk towards right edge from left edge of center
            pBScanContext->border.phase0 = pCmd->phSelStart + (pCmd->phSelEnd - pCmd->phSelStart)/2;
            if(WalkThroghPhaseSel(pContext, &pBScanContext->border.phase1))
                return true;
            if(pContext->currentSetting.error != cEcNoError)
            {
                return false;
            }
            break;
        case cWalkThroughCenterOfTopHalf:
            // now let us walk towards left edge from 1/4 phase0 range
            pBScanContext->algo = cWalkThroughCenterOfTopHalf;
            pBScanContext->border.phase0 = pCmd->phSelStart + (pCmd->phSelEnd - pCmd->phSelStart)/4;
            if(WalkThroghPhaseSel(pContext, &(pBScanContext->border.phase1)))
                return true;
            if(pContext->currentSetting.error != cEcNoError)
            {
                return false;
            }
            break;
        case cWalkThroughCenterOfBottomHalf:
            pBScanContext->algo = cWalkThroughCenterOfBottomHalf;
            // now let us walk towards left edge from 3/4 phase0 range
            pBScanContext->border.phase0 = pCmd->phSelStart + ((pCmd->phSelEnd - pCmd->phSelStart)*3)/4;
            if(WalkThroghPhaseSel(pContext, &(pBScanContext->border.phase1)))
                return true;
            if(pContext->currentSetting.error != cEcNoError)
            {
                return false;
            }
            break;
        case cWalkThroughCenterVertically:
            pBScanContext->algo = cWalkThroughCenterVertically;
            // now let us walk towards right edge from left edge of center
            pBScanContext->border.phase1 = pCmd->phSelStart + (pCmd->phSelEnd - pCmd->phSelStart)/2;
            if(WalkThroghPhaseSel(pContext, &(pBScanContext->border.phase0)))
                return true;
            if(pContext->currentSetting.error != cEcNoError)
            {
                return false;
            }
            break;
        case cWalkThroughCenterOfLeftHalf:
                pBScanContext->algo = cWalkThroughCenterOfLeftHalf;
            // now let us walk towards left edge from 3/4 phase0 range
            pBScanContext->border.phase1 = pCmd->phSelStart + (pCmd->phSelEnd - pCmd->phSelStart)/4;
            if(WalkThroghPhaseSel(pContext, &(pBScanContext->border.phase0)))
                return true;
            if(pContext->currentSetting.error != cEcNoError)
            {
                return false;
            }
            break;
        case cWalkThroughCenterOfRightHalf:
            pBScanContext->algo = cWalkThroughCenterOfRightHalf;
            // now let us walk towards left edge from 3/4 phase0 range
            pBScanContext->border.phase1 = pCmd->phSelStart + ((pCmd->phSelEnd - pCmd->phSelStart)*3)/4;
            if(WalkThroghPhaseSel(pContext, &(pBScanContext->border.phase0)))
                return true;
            if(pContext->currentSetting.error != cEcNoError)
            {
                return false;
            }
            break;
        case cWalkDiagonallyTopLeft:
            pBScanContext->algo = cWalkDiagonallyTopLeft;
            // now let us walk diagonally from top left of matrix
            pBScanContext->border.phase0 = pCmd->phSelStart;
            pBScanContext->border.phase1 = pCmd->phSelStart;
            // check if we had any media errors prior and return if so.
            if(pContext->currentSetting.error != cEcNoError)
            {
                return false;
            }

            GetBorderErrorCount(pContext);

            while(pBScanContext->border.phase0 <= pContext->pCmd->phSelEnd)
            {
                // check if we had any media errors prior and return if so.
                if(pContext->currentSetting.error != cEcNoError)
                {
                    return false;
                }
                GetBorderErrorCount(pContext);
                if(!pBScanContext->borderErrorCount)
                {
                    zeroCount++;
                    if(zeroCount >= CONSEQ_ZERO_COUNT) return true;
                }
                else
                {
                    zeroCount = 0;
                }
                pBScanContext->border.phase0++;
                pBScanContext->border.phase1++;
            }
            break;
        case cWalkDiagonallyTopRight:
            pBScanContext->algo = cWalkDiagonallyTopRight;
            // now let us walk diagonally from top right of matrix
            pBScanContext->border.phase1 = pCmd->phSelEnd;
            pBScanContext->border.phase0 = pCmd->phSelStart;
            GetBorderErrorCount(pContext);

            while(pBScanContext->border.phase0 <= pContext->pCmd->phSelEnd)
            {
                // check if we had any media errors prior and return if so.
                if(pContext->currentSetting.error != cEcNoError)
                {
                    return false;
                }
                GetBorderErrorCount(pContext);
                if(!pBScanContext->borderErrorCount)
                {
                    zeroCount++;
                    if(zeroCount >= CONSEQ_ZERO_COUNT) return true;
                }
                else
                {
                    zeroCount = 0;
                }
                pBScanContext->border.phase0++;
                pBScanContext->border.phase1--;
            };
            break;
        default:
            pBScanContext->algo = cWalkLast;
            break;
    }

    // not found yet, let us give up and do a full scan
    return false;
}

//-----------------------------------------------------------------------------
/**
 * WalkThroghPhaseSel -- Walk through the phase1 values of border to get straight n zero errors
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return bool returns if we got n zero error location (x, y)
**/
//-----------------------------------------------------------------------------

 static bool  WalkThroghPhaseSel( DllSwContext_t* pContext, uint8_t *pPhSel)
{
    bounderyScanCtxt_t *pBScanContext = pContext->pBScanContext;
    MediaCalCmd_t *pCmd = pContext->pCmd;
    int zeroCount=0;
    *pPhSel = pCmd->phSelStart;
    while(*pPhSel <= pCmd->phSelEnd)
    {
        // check if we had any media errors prior and return if so.
        if(pContext->currentSetting.error != cEcNoError)
            return false;
        GetBorderErrorCount(pContext);
        if(!pBScanContext->borderErrorCount)
        {
            zeroCount++;
            if(zeroCount >= CONSEQ_ZERO_COUNT) return true;
        }
        else
        {
            zeroCount = 0;
        }
        (*pPhSel)++;
    }
    return false;
}

//-----------------------------------------------------------------------------
/**
 * PrintEyeDebug -- Prints eye debug info for boundaryscan
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------

 void PrintEyeDebug(DllSwContext_t const *pContext)
{
    if(pContext->pCmd->debugEn)
    {
        static int printHeader=0;
        if(!printHeader)
        {
            printHeader = 1;
            Debug_Log(cLogMedia, cLogInfo, ("\n"));
            Debug_Log(cLogMedia, cLogInfo, ("b.p0 b.p1 b.er a.p0 a.p1 a.er st\n"));

        }
        Debug_Log(cLogMedia, cLogInfo, ("%2x   %2x   %3x   %2x   %2x   %3x   %s\n",
                                        pContext->pBScanContext->border.phase0,
                                        pContext->pBScanContext->border.phase1,
                                        pContext->pBScanContext->borderErrorCount,
                                        pContext->pBScanContext->adj.phase0,
                                        pContext->pBScanContext->adj.phase1,
                                        pContext->pBScanContext->adjErrorCount,
                                        borderStr[pContext->pBScanContext->borderState]));
    }
}

//-----------------------------------------------------------------------------
/**
 * GetNext -- Does next error count for Boundary scan sweep sweep and walks
 * through the boundary
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------

 PhySetting_t GetNext(DllSwContext_t* pContext)
{
    bounderyScanCtxt_t *pBScanContext = pContext->pBScanContext;
    switch(pBScanContext->borderState)
    {
        case BORDER_ON_LEFT:
        {
            goNextLeft(pContext);
            break;
        }
        case BORDER_ON_TOP:
        {
            GoNextTop(pContext);
            break;
        }
        case BORDER_ON_RIGHT:
        {
            GoNextRight(pContext);
            break;
        }
        case BORDER_ON_BOTTOM:
        {
            GoNextBottom(pContext);
            break;
        }
        default:
        {
            break;
        }
    }

    return pBScanContext->border;
}

//-----------------------------------------------------------------------------
/**
 * goNextLeft -- Does next error count for Boundary scan sweep sweep and walks
 * through the left boundary
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------

 static void goNextLeft(DllSwContext_t *pContext)
{
    bounderyScanCtxt_t *pBScanContext = pContext->pBScanContext;
    MediaCalCmd_t *pCmd = pContext->pCmd;
    int** pErrorArray = pContext->pTotalErrorCountArray;
    if(pBScanContext->border.phase1 == pCmd->phSelStart)    // In the left edge?
    {
        if(pBScanContext->border.phase0 > pCmd->phSelStart)
        {
            pBScanContext->border.phase0--;
            pBScanContext->borderErrorCount = pErrorArray[pBScanContext->border.phase0][pBScanContext->border.phase1];
            if(pBScanContext->borderErrorCount < DLLSWEEP_UNC)
                GetBorderErrorCount(pContext);
            if(pBScanContext->borderErrorCount)
            {
                // turn right
                pBScanContext->borderState = BORDER_ON_TOP;
                PrintEyeDebug(pContext);
                pBScanContext->border.phase0++; // just change direction
            }
            else
            {
                PrintEyeDebug(pContext);
            }

        }
        else
        {
            // in the top edge too
            pBScanContext->borderState = BORDER_ON_TOP;
            PrintEyeDebug(pContext);
        }
    }
    else
    {
        // reached top edge?
        if(pBScanContext->border.phase0 > pCmd->phSelStart)
        {
            pBScanContext->border.phase0--;
            pBScanContext->adj = pBScanContext->border;
            pBScanContext->adj.phase1--;
            pBScanContext->borderErrorCount = pErrorArray[pBScanContext->border.phase0][pBScanContext->border.phase1];
            pBScanContext->adjErrorCount = pErrorArray[pBScanContext->adj.phase0][pBScanContext->adj.phase1];
            if(pBScanContext->borderErrorCount < DLLSWEEP_UNC)
                GetBorderErrorCount(pContext);
            if(pBScanContext->adjErrorCount < DLLSWEEP_UNC)
                GetAdjErrorCount(pContext);
            if(pBScanContext->borderErrorCount)
            {
                pBScanContext->borderState = BORDER_ON_TOP;
                PrintEyeDebug(pContext);
                pBScanContext->border.phase0++;
            }
            else
            {
                if(!pBScanContext->adjErrorCount)
                {
                    PrintEyeDebug(pContext);
                    pBScanContext->border=pBScanContext->adj;
                    pBScanContext->borderState = BORDER_ON_BOTTOM;
                }
                else
                {
                    PrintEyeDebug(pContext);
                }
            }
        }
        else
        {
            // in the top edge too
            pBScanContext->borderState = BORDER_ON_TOP;
            PrintEyeDebug(pContext);
        }
    }
}

//-----------------------------------------------------------------------------
/**
 * GoNextTop -- Does next error count for Boundary scan sweep sweep and walks
 * through the top boundary
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------

 static void GoNextTop( DllSwContext_t *pContext)
{
    bounderyScanCtxt_t *pBScanContext = pContext->pBScanContext;
    MediaCalCmd_t *pCmd = pContext->pCmd;
    int** pErrorArray = pContext->pTotalErrorCountArray;
    if(pBScanContext->border.phase0 == pCmd->phSelStart)    // In the top edge?
    {
        if(pBScanContext->border.phase1 < pCmd->phSelEnd)
        {
            pBScanContext->border.phase1++;
            pBScanContext->borderErrorCount = pErrorArray[pBScanContext->border.phase0][pBScanContext->border.phase1];
            if(pBScanContext->borderErrorCount < DLLSWEEP_UNC)
                GetBorderErrorCount(pContext);
            if(pBScanContext->borderErrorCount)
            {
                // turn right
                pBScanContext->borderState = BORDER_ON_RIGHT;
                PrintEyeDebug(pContext);
                pBScanContext->border.phase1--; // just change direction
            }
            else
            {
                PrintEyeDebug(pContext);
            }
        }
        else
        {
            // in the right edge too
            pBScanContext->borderState = BORDER_ON_RIGHT;
            PrintEyeDebug(pContext);
        }
    }
    else
    {
        // reached right edge?
        if(pBScanContext->border.phase1 < pCmd->phSelEnd)
        {
            pBScanContext->border.phase1++;
            pBScanContext->adj = pBScanContext->border;
            pBScanContext->adj.phase0--;
            pBScanContext->borderErrorCount = pErrorArray[pBScanContext->border.phase0][pBScanContext->border.phase1];
            pBScanContext->adjErrorCount = pErrorArray[pBScanContext->adj.phase0][pBScanContext->adj.phase1];
            if(pBScanContext->borderErrorCount < DLLSWEEP_UNC)
                GetBorderErrorCount(pContext);
            if(pBScanContext->adjErrorCount < DLLSWEEP_UNC)
                GetAdjErrorCount(pContext);
            if(pBScanContext->borderErrorCount)
            {
                pBScanContext->borderState = BORDER_ON_RIGHT;
                PrintEyeDebug(pContext);
                pBScanContext->border.phase1--;
            }
            else
            {
                if(!pBScanContext->adjErrorCount)
                {
                    pBScanContext->borderState = BORDER_ON_LEFT;
                    PrintEyeDebug(pContext);
                    pBScanContext->border=pBScanContext->adj;
                }
                else
                {
                    PrintEyeDebug(pContext);
                }
                // else break since we advance to next
            }
        }
        else
        {
            // in the right edge too
            pBScanContext->borderState = BORDER_ON_RIGHT;
            PrintEyeDebug(pContext);
        }
    }
}

//-----------------------------------------------------------------------------
/**
 * GoNextRight -- Does next error count for Boundary scan sweep sweep and walks
 * through the right boundary
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------

 static void GoNextRight(DllSwContext_t *pContext)
{
    bounderyScanCtxt_t *pBScanContext = pContext->pBScanContext;
    MediaCalCmd_t *pCmd = pContext->pCmd;
    int** pErrorArray = pContext->pTotalErrorCountArray;
    if(pBScanContext->border.phase1 == pCmd->phSelEnd)    // In the right edge?
    {
        if(pBScanContext->border.phase0 < pCmd->phSelEnd)
        {
            pBScanContext->border.phase0++;
            pBScanContext->borderErrorCount = pErrorArray[pBScanContext->border.phase0][pBScanContext->border.phase1];
            if(pBScanContext->borderErrorCount < DLLSWEEP_UNC)
                GetBorderErrorCount(pContext);
            if(pBScanContext->borderErrorCount)
            {
                // turn Left
                pBScanContext->borderState = BORDER_ON_BOTTOM;
                PrintEyeDebug(pContext);
                pBScanContext->border.phase0--; // just change direction
            }
            else
            {
                PrintEyeDebug(pContext);
            }
        }
        else
        {
            // in the bottom edge too
            pBScanContext->borderState = BORDER_ON_BOTTOM;
            PrintEyeDebug(pContext);
        }
    }
    else
    {
        // reached right edge?
        if(pBScanContext->border.phase0 < pCmd->phSelEnd)
        {
            pBScanContext->border.phase0++;
            pBScanContext->adj = pBScanContext->border;
            pBScanContext->adj.phase1++;
            pBScanContext->borderErrorCount = pErrorArray[pBScanContext->border.phase0][pBScanContext->border.phase1];
            pBScanContext->adjErrorCount = pErrorArray[pBScanContext->adj.phase0][pBScanContext->adj.phase1];
            if(pBScanContext->borderErrorCount < DLLSWEEP_UNC)
                GetBorderErrorCount(pContext);
            if(pBScanContext->adjErrorCount < DLLSWEEP_UNC)
                GetAdjErrorCount(pContext);
            if(pBScanContext->borderErrorCount)
            {
                pBScanContext->borderState = BORDER_ON_BOTTOM;
                PrintEyeDebug(pContext);
                pBScanContext->border.phase0--;
            }
            else
            {
                if(!pBScanContext->adjErrorCount)
                {
                    pBScanContext->borderState = BORDER_ON_TOP;
                    PrintEyeDebug(pContext);
                    pBScanContext->border=pBScanContext->adj;
                }
                else
                {
                    PrintEyeDebug(pContext);
                }
            }
        }
        else
        {
            // in the bottom edge too
            pBScanContext->borderState = BORDER_ON_BOTTOM;
            PrintEyeDebug(pContext);
        }
    }
}

//-----------------------------------------------------------------------------
/**
 * GoNextBottom -- Does next error count for Boundary scan sweep sweep and walks
 * through the bottom boundary
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------

 static void GoNextBottom(DllSwContext_t *pContext)
{
    bounderyScanCtxt_t *pBScanContext = pContext->pBScanContext;
    MediaCalCmd_t *pCmd = pContext->pCmd;
    int** pErrorArray = pContext->pTotalErrorCountArray;
    if(pBScanContext->border.phase0 == pCmd->phSelEnd)    // In the bottom edge?
    {
        if(pBScanContext->border.phase1 > pCmd->phSelStart)
        {
            pBScanContext->border.phase1--;
            pBScanContext->borderErrorCount = pErrorArray[pBScanContext->border.phase0][pBScanContext->border.phase1];
            if(pBScanContext->borderErrorCount  < DLLSWEEP_UNC)
                GetBorderErrorCount(pContext);
            if(pBScanContext->borderErrorCount)
            {
                // turn Left
                pBScanContext->borderState = BORDER_ON_LEFT;
                PrintEyeDebug(pContext);
                pBScanContext->border.phase1++; // just change direction
            }
            else
            {
                PrintEyeDebug(pContext);
            }
        }
        else
        {
            // in the left edge too
            pBScanContext->borderState = BORDER_ON_LEFT;
            PrintEyeDebug(pContext);
        }
    }
    else
    {
        // reached right edge?
        if(pBScanContext->border.phase1 > pCmd->phSelStart)
        {
            pBScanContext->border.phase1--;
            pBScanContext->adj = pBScanContext->border;
            pBScanContext->adj.phase0++;
            pBScanContext->borderErrorCount = pErrorArray[pBScanContext->border.phase0][pBScanContext->border.phase1];
            pBScanContext->adjErrorCount = pErrorArray[pBScanContext->adj.phase0][pBScanContext->adj.phase1];
            if(pBScanContext->borderErrorCount < DLLSWEEP_UNC)
                GetBorderErrorCount(pContext);
            if(pBScanContext->adjErrorCount < DLLSWEEP_UNC)
                GetAdjErrorCount(pContext);
            if(pBScanContext->borderErrorCount)
            {
                pBScanContext->borderState = BORDER_ON_LEFT;
                PrintEyeDebug(pContext);
                pBScanContext->border.phase1++;
            }
            else
            {
                if(!pBScanContext->adjErrorCount)
                {
                    pBScanContext->borderState = BORDER_ON_RIGHT;
                    PrintEyeDebug(pContext);
                    pBScanContext->border = pBScanContext->adj;
                }
                else
                {
                    PrintEyeDebug(pContext);
                }
            }
        }
        else
        {
            // in the left edge too
            pBScanContext->borderState = BORDER_ON_LEFT;
            PrintEyeDebug(pContext);
        }
    }
}

//-----------------------------------------------------------------------------
/**
 * GetErrorCount -- Sets DLL Phase select values in SOC and calls routine to get error count
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------

 static int GetErrorCount(DllSwContext_t *pContext)
{
    PhySetting_t *pPhySel = &(pContext->currentSetting.phy);
    for(uint8_t ch = 0; ch < NAND_CHANNELS; ch++)
        SetSocPhySelects(ch, pPhySel->phase0, pPhySel->phase1);

    pContext->risingErrorCount = 0;
    pContext->fallingErrorCount = 0;
    pContext->errorCount = 0;
    pContext->auReadCount = 0;
    pContext->currentSetting.error = cEcNoError;

    // try reading 3 times and get average as suggested by Suresh
    for (int i= 0; i<1; i++)
    {
        // get error count and fill array
        pContext->pReadFunction(pContext);
        if(pContext->currentSetting.error != cEcNoError)
        {
            break;
        }
    }
    if((pContext->currentSetting.error != cEcNoError)||(pContext->auReadCount == 0) || (pContext->errorCount == cIntmax))
    {
        pContext->risingErrorCount  = cIntmax;
        pContext->fallingErrorCount = cIntmax;
        pContext->errorCount = cIntmax;
    }
    if( (pPhySel->phase0 > pContext->pCmd->phSelEnd)  ||
        (pPhySel->phase1 > pContext->pCmd->phSelEnd)  ||
        (pPhySel->phase0 < pContext->pCmd->phSelStart)||
        (pPhySel->phase1 < pContext->pCmd->phSelStart))
    {
        Debug_Log(cLogMedia, cLogError, ("!!!subscript out of range %d, %d!!!", pPhySel->phase0, pPhySel->phase1));
    }
    else
    {
        pContext->pRisingEdgeCountArray[pPhySel->phase0][pPhySel->phase1] = pContext->risingErrorCount;
        pContext->pFallingEdgeCountArray[pPhySel->phase0][pPhySel->phase1] = pContext->fallingErrorCount;
        pContext->pTotalErrorCountArray[pPhySel->phase0][pPhySel->phase1] = pContext->errorCount;
    }
    return pContext->errorCount;
}

//-----------------------------------------------------------------------------
/**
 * GetBorderErrorCount -- Sets DLL Phase select values in SOC with border values
 * and calls routine to get error count
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------

 static int GetBorderErrorCount(DllSwContext_t *pContext)
{
   pContext->currentSetting.phy = pContext->pBScanContext->border;
   pContext->pBScanContext->borderErrorCount = GetErrorCount(pContext);
   return pContext->pBScanContext->borderErrorCount;
}

//-----------------------------------------------------------------------------
/**
 * GetAdjErrorCount -- Sets DLL Phase select values in SOC with adj values
 * and calls routine to get error count
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------

 static int GetAdjErrorCount(DllSwContext_t *pContext)
{
   pContext->currentSetting.phy = pContext->pBScanContext->adj;
   pContext->pBScanContext->adjErrorCount = GetErrorCount(pContext);
   return pContext->pBScanContext->adjErrorCount;
}

//-----------------------------------------------------------------------------
/**
 * MeasureChannelReadErrorCount -- Does Write-Read to all luns in channel  and
 * gets error count
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------

 static int MeasureChannelReadErrorCount(DllSwContext_t *pContext)
{
    DllSwParameters_t *pCur = &pContext->currentSetting;
    for(pCur->deviceParams.ce = pContext->ceStart; pCur->deviceParams.ce <= pContext->ceEnd; pCur->deviceParams.ce++) // loop all CEs in Channel
    {
        MeasureCeReadErrorCount(pContext);
    }
    return pContext->errorCount;
}

//-----------------------------------------------------------------------------
/**
 * MeasureCeReadErrorCount -- Does Write-Read to all luns in per ce and
 * gets error count
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------

 static int MeasureCeReadErrorCount(DllSwContext_t *pContext)
{
    DllSwParameters_t *pCur = &pContext->currentSetting;
    for(pCur->deviceParams.lun=pContext->lunStart; pCur->deviceParams.lun <= pContext->lunEnd; pCur->deviceParams.lun++) // Loop all LUNs in CE
    {
        if(pContext->pCmd->writeAndReadAtSpeed)
        {
            LunWritePageBuffer(pContext, 1);
        }
        MeasureLunReadErrorCount(pContext);
    }
    return pContext->errorCount;
}

//-----------------------------------------------------------------------------
/**
 * ComparePhySettings -- Compares two PhySetting_t data structures
 *
    @param[in] const PhySetting_t  a
    @param[in] const PhySetting_t  b
    @return bool true/false - returns if (a == b)
**/
//-----------------------------------------------------------------------------

 static bool ComparePhySettings(const PhySetting_t a, const PhySetting_t b)
{
    return ((a.phase0 == b.phase0) && (a.phase1 == b.phase1));
}

//-----------------------------------------------------------------------------
/**
 * MarkEyeAverage -- Marks the average setting into the result and error array to prepare
 * it for printing
 *
    @param[in] const DllSwContext_t *pContext -- ptr to dll sweep context
    @param[in] int **pErrorArray -- pointer to 2D error array where to mark the point
    @return None
**/
//-----------------------------------------------------------------------------

 static void MarkEyeAverage(DllSwContext_t *pContext, const IntPointer_t* pErrorArray)
{
    // Get the average of eye area and add it to result array and error array
    uint8_t tempX, tempY;
    WindowParams_t ret = ProcessEye(pContext, pErrorArray);
    pContext->pResultArray[pContext->sweepCount].window = ret;
    pContext->currentSetting.window = ret;
    pContext->errorCount = pErrorArray[ret.center.phase0][ret.center.phase1];
    pErrorArray[ret.center.phase0][ret.center.phase1] = DLLSWEEP_WINDOW_CENTER;
    // Now mark the current setting
    pErrorArray[pContext->originalSetting.phy.phase0][pContext->originalSetting.phy.phase1] = DLLSWEEP_CURRENT_SETTING;
}

//-----------------------------------------------------------------------------
/**
 * DllSweepPrintPhase1Header -- Prints Phase Select 1 header in UART
 *
    @param[in] const DllSwContext_t *pContext -- ptr to dll sweep context
    @return None
**/
//-----------------------------------------------------------------------------

 static void DllSweepPrintPhase1Header(const DllSwContext_t *pContext)
{
    MediaCalCmd_t *pCmd = pContext->pCmd;
    // Now print the eye
    if (pCmd->UartPrintEn)
    {
        Debug_Log(cLogMedia, cLogInfo, ("    phsel1   :"));
        for (uint16_t phsel1 = pCmd->phSelStart; phsel1 <= pCmd->phSelEnd; phsel1++)
        {
            if(pCmd->printErrEn)
            {
                Debug_Log(cLogMedia, cLogInfo, ("%3x ", phsel1));
            }
            else
            {
                Debug_Log(cLogMedia, cLogInfo, ("%1x", phsel1%16));
            }
        }
    }
}
#endif

//-----------------------------------------------------------------------------
/**
 * DllSweepPrintPhase1Row -- Prints array for 1 row of Phase Select 1s in UART
 *
    @param[in] const DllSwContext_t *pContext -- ptr to dll sweep context
    @return None
**/
//-----------------------------------------------------------------------------
static void DllSweepPrintPhase1Row(DllSwContext_t *pContext, uint8_t ch, uint16_t phsel0, int* pErrorArray) // Used
{
    MediaCalCmd_t pCmd;
    pCmd.UartPrintEn = 1;
    pCmd.phSelStart = 0;
    pCmd.phSelEnd   = cMaxPhase;

    // Now print the eye
    if (pCmd.UartPrintEn)
    {
         ///< Loop phsel1
        for (uint16_t phsel1 = pCmd.phSelStart; phsel1 < (pCmd.phSelEnd + 1); phsel1++)
        {
            int errorCount = pErrorArray[(ch * cNumPhase * cNumPhase) + (phsel0 * cNumPhase) + phsel1];
            if (pCmd.UartPrintEn)
            {
                if(errorCount == DLLSWEEP_UNC)
                {
                    if(pCmd.printErrEn)
                    {
                        D_PRINTF("UNC ");
                    }
                    else
                    {
                        D_PRINTF("U");
                    }
                }
                else if(errorCount == DLLSWEEP_WINDOW_CENTER)
                {
                    if(pCmd.printErrEn)
                    {
                        D_PRINTF(" X ");
                    }
                    else
                    {
                        D_PRINTF("X");
                    }
                }
                else if(errorCount == DLLSWEEP_WINDOW_HORIZANTAL)
                {
                    if(pCmd.printErrEn)
                    {
                        D_PRINTF("%03x ", 0);
                    }
                    else
                    {
                        D_PRINTF("_");
                    }
                }
                else if(errorCount == DLLSWEEP_WINDOW_VERTICAL)
                {
                    if(pCmd.printErrEn)
                    {
                        D_PRINTF("%03x ", 0);
                    }
                    else
                    {
                        D_PRINTF("|");
                    }
                }
                else if(errorCount == DLLSWEEP_CURRENT_SETTING)
                {
                    if(pCmd.printErrEn)
                    {
                        D_PRINTF("%03x ", errorCount);
                    }
                    else
                    {
                        D_PRINTF("@");
                    }
                }
                else if(errorCount >= 0)
                {
                    // if(pCmd.printErrEn)
                    // {
                    //     D_PRINTF("%03x ", errorCount);
                    // }
                    // else
                    {
                        if(errorCount >= 0xFF)
                        {
                            D_PRINTF("*"); // *
                        }
                        else
                        {
                            D_PRINTF("%c", (errorCount==0) ? ' ' : '-');
                            // D_PRINTF("%2x ", errorCount);
                        }
                    }
                }
                else
                {
                    if(pCmd.printErrEn)
                    {
                        D_PRINTF(" -  ", errorCount);
                    }
                    else
                    {
                        D_PRINTF(".");
                    }
                }
            }
        }
        // D_PRINTF("\n");
        // if(pContext->legendStrIdx < size_legend)
        // {
        //     _DEBUG_PRINTF("%s", legend[pContext->legendStrIdx]);
        //     pContext->legendStrIdx++;
        // }
    }
}

#if 0
//-----------------------------------------------------------------------------
/**
 * DllSweepPrintErrorArray -- Prints the error array in short form
 *     Legend: '-' errorCount == 0
 *             '*' errorCount != 0
 *             '.' unknown (did not collect error count)
 *             'U' uncorrectable
 *             BORDER is the area where a '-' becomes a '*' in the eye - Border of the eye
 *             adj is the * location next to border
 *
    @param[in] const DllSwContext_t *pContext -- ptr to dll sweep context
    @param[in] int **pErrorArray -- pointer to 2D error array where to mark the point
    @return None
**/
//-----------------------------------------------------------------------------

 static void DllSweepPrintErrorArray(DllSwContext_t *pContext, const IntPointer_t* pErrorArray)
{
    MediaCalCmd_t *pCmd = pContext->pCmd;

    // Now print the Phase1 Header once
    DllSweepPrintPhase1Header(pContext);
        ///< Loop phsel0
    for (uint16_t phsel0 = pCmd->phSelStart; phsel0 <= pCmd->phSelEnd; phsel0++)
    {
        if (pCmd->UartPrintEn)
        {
             Debug_Log(cLogMedia, cLogInfo, ("\n    phsel0 %2x:", phsel0));
        }
        // DllSweepPrintPhase1Row(pContext, phsel0, pErrorArray);
    }
    if (pCmd->UartPrintEn)
    {
        Debug_Log(cLogMedia, cLogInfo, ("\n"));
    }
}

//-----------------------------------------------------------------------------
/**
 * DllSweepPrintAllErrorArrays -- Prints all 3 error arrays in short form, side by side
 *     Legend: '-' errorCount == 0
 *             '*' errorCount != 0
 *             '.' unknown (did not collect error count)
 *             'U' uncorrectable
 *             BORDER is the area where a '-' becomes a '*' in the eye - Border of the eye
 *             adj is the * location next to border
 *
    @param[in] const DllSwContext_t *pContext -- ptr to dll sweep context
    @param[in] int **pErrorArray -- pointer to 2D error array where to mark the point
    @return None
**/
//-----------------------------------------------------------------------------

 static void DllSweepPrintAllErrorArrays( DllSwContext_t *pContext)
{
    MediaCalCmd_t *pCmd = pContext->pCmd;

    // Now print the Phase1 Header once
    DllSweepPrintPhase1Header(pContext);
    _DEBUG_PRINTF("    ");
    DllSweepPrintPhase1Header(pContext);
    _DEBUG_PRINTF("    ");
    DllSweepPrintPhase1Header(pContext);
        ///< Loop phsel0
    for (uint16_t phsel0 = pCmd->phSelStart; phsel0 <= pCmd->phSelEnd; phsel0++)
    {
         if (pCmd->UartPrintEn)
         {
             Debug_Log(cLogMedia, cLogInfo, ("\n    phsel0 %2x:", phsel0));
         }
        //  DllSweepPrintPhase1Row(pContext, phsel0, pContext->pTotalErrorCountArray);
        //  _DEBUG_PRINTF("    ");
        //  DllSweepPrintPhase1Row(pContext, phsel0, pContext->pFallingEdgeCountArray);
        //  _DEBUG_PRINTF("    ");
        //  DllSweepPrintPhase1Row(pContext, phsel0, pContext->pRisingEdgeCountArray);
    }
    if (pCmd->UartPrintEn)
    {
        Debug_Log(cLogMedia, cLogInfo, ("\n"));
    }
}

//-----------------------------------------------------------------------------
/**
 * ProcessEye -- Walks through the eye and averages all the points inside the eye
 *
    @param[in] const DllSwContext_t *pContext -- ptr to dll sweep context
    @param[in] int **pErrorArray -- pointer to 2D error array where to mark the point
    @return PhySetting_t -- The average of eye points
**/
//-----------------------------------------------------------------------------

 WindowParams_t ProcessEye(const DllSwContext_t *pContext,  const IntPointer_t* pErrorArray)
{
    const MediaCalCmd_t *pCmd = pContext->pCmd;
    enum BorderScanState_t{ OUTSIDE, ON_BORDER, INSIDE} state;
    WindowParams_t window;
    int count=0;
    int xSum = 0, ySum = 0, temp = cIntmax;
    int tempX = 0; int tempY = 0, tempCount = 0;
    uint16_t phsel0, phsel1 ;
    int locked = 0; // 0 - not locked, 1 - locked, 2 - completed.

    window.center.phase0    = 0;
    window.center.phase1    = 0;
    window.horizontalSize   = 0;
    window.verticalSize     = 0;
    window.area             = 0;

    if(pContext->currentSetting.error != cEcNoError)
        return window;
    ///< Loop phsel0
    for (phsel0 = pCmd->phSelStart; phsel0 <= pCmd->phSelEnd; phsel0++)
    {
        state = OUTSIDE;
        ///< Loop phsel1
        for (phsel1 = pCmd->phSelStart; phsel1 <= pCmd->phSelEnd; phsel1++)
        {
            temp = pErrorArray[phsel0][phsel1];
            switch(state)
            {
                case OUTSIDE:
                    if(temp == 0)
                        state = INSIDE;
                    if(temp > 0)
                        state = ON_BORDER;
                    break;
                case ON_BORDER:
                    if(temp == 0)
                        state = INSIDE;
                    if(temp < 0)
                        state = OUTSIDE;
                    break;
                case INSIDE:
                    // Take care of cases where the border ends with a inside state
                    // Below code is executed when we move from inside to on-border or outside
                    if((temp == DLLSWEEP_UNC)||(temp > 0))
                    {
                        xSum += tempX;
                        ySum += tempY;
                        count += tempCount;
                        tempX = 0;
                        tempY = 0;
                        tempCount = 0;
                    }
                    if(temp == DLLSWEEP_UNC)
                        state = OUTSIDE;
                    if(temp > 0)
                        state = ON_BORDER;
                     break;
               default:
                    Debug_Log(cLogMedia, cLogError, ("wrong state!!!!!!!!\n"));
                    break;
            }
            if(state == INSIDE)
            {
                tempX += phsel0;
                tempY += phsel1;
                tempCount++;
            }
        }
        // if the border ended with inside state but had 0 errors in the end (Meaning we traversed the end of array)
        // then include the sum else discard it since this indicates for this y row, we ended with a zero error in border.
        if((temp == 0)&&(state == INSIDE))
        {
            xSum += tempX;
            ySum += tempY;
            count += tempCount;
        }
        tempX = 0;
        tempY = 0;
        tempCount = 0;
    }
    if(count)
    {
        window.center.phase0 = (uint8_t)(xSum/count);
        window.center.phase1 = (uint8_t)(ySum/count);

        ///< Loop phsel0 to get vertical window width
        state = OUTSIDE;
        locked = 0;
        for (phsel0 = pCmd->phSelStart; phsel0 <= pCmd->phSelEnd; phsel0++)
        {
            temp = pErrorArray[phsel0][window.center.phase1];
            switch(state)
            {
                case OUTSIDE:
                    if(temp == 0)
                        state = INSIDE;
                    if(temp > 0)
                        state = ON_BORDER;
                    break;
                case ON_BORDER:
                    if(temp == 0)
                        state = INSIDE;
                    if(temp < 0)
                        state = OUTSIDE;
                    break;
                case INSIDE:
                    if(temp == DLLSWEEP_UNC)
                        state = OUTSIDE;
                    if(temp > 0)
                        state = ON_BORDER;
                        break;
                default:
                    Debug_Log(cLogMedia, cLogError, ("wrong state!!!!!!!!\n"));
                    break;
            }
            if((locked <2 ) && (state == INSIDE))
            {
                window.verticalSize++;
                pErrorArray[phsel0][window.center.phase1] = DLLSWEEP_WINDOW_VERTICAL;
                if(phsel0 == window.center.phase0)
                {
                    locked = 1;
                }
            }
            else
            {
                if(locked == 0)
                {
                    window.verticalSize = 0;
                }else if(locked == 1)
                {
                    locked = 2;
                }
            }
        }
    }
    ///< Loop phsel0 to get Horizontal window width
    state = OUTSIDE;
    locked = 0;
    for (phsel1 = pCmd->phSelStart; phsel1 <= pCmd->phSelEnd; phsel1++)
    {
        temp = pErrorArray[window.center.phase0][phsel1];
        switch(state)
        {
            case OUTSIDE:
                if(temp == 0)
                    state = INSIDE;
                if(temp > 0)
                    state = ON_BORDER;
                break;
            case ON_BORDER:
                if(temp == 0)
                    state = INSIDE;
                if(temp < 0)
                    state = OUTSIDE;
                break;
            case INSIDE:
                if(temp == DLLSWEEP_UNC)
                    state = OUTSIDE;
                if(temp > 0)
                    state = ON_BORDER;
                    break;
            default:
                Debug_Log(cLogMedia, cLogError, ("wrong state!!!!!!!!\n"));
                break;
        }
        if((locked <2 ) && (state == INSIDE))
        {
            window.horizontalSize++;
            pErrorArray[window.center.phase0][phsel1] = DLLSWEEP_WINDOW_HORIZANTAL;
            if(phsel1 == window.center.phase1)
            {
                locked = 1;
            }
        }
        else
        {
            if(locked == 0)
            {
                window.horizontalSize = 0;
            }
            else if(locked == 1)
            {
                locked = 2;
            }
        }
    }
    window.area = window.horizontalSize * window.verticalSize;
   return window;
}

//-----------------------------------------------------------------------------
/**
 * ClearArrays  - Clears the Error count Arrays

    @param[in] void* pDest          destination address
    @param[in] uint32_t data        data to set to
    @param[in] uint32_t nBytes      size in bytes

    @return None
**/

 static void ClearArrays(DllSwContext_t const *pContext)
{
    uint32_t size = (cMaxPhase+2)*(cMaxPhase+2)*sizeof(int);
    SetMemory(&(pContext->pFallingEdgeCountArray[0][0]), MEM_SET_VALUE, size);
    SetMemory(&(pContext->pRisingEdgeCountArray[0][0]), MEM_SET_VALUE, size);
    SetMemory(&(pContext->pTotalErrorCountArray[0][0]), MEM_SET_VALUE, size);
}

//-----------------------------------------------------------------------------
/**
 * MemAlloc - Variable size memory allocation.\n

    @param[in]   size            byte size of memory to allocate
    @param[in]   align           address align (minimum 4)

    @return  memory pointer (HALT if out of memory)
**/

//static void* MemAlloc(uint32_t size, uint32_t align)
//{
    //return  MEM_AllocSids(size, align);
//    return  MEM_AllocBuffer(size, align);
//}

//-----------------------------------------------------------------------------
/**
 * MemFree -  Memory de-allocation.\n

    @param[in]   void* pBuffer   pointer to previously allocaed memory

    @return  None
**/

 static void MemFree(void* pBuffer)
{
    //MEM_FreeBuffer(pBuffer);
}

//-----------------------------------------------------------------------------
/**
 * Changes drive strength for all channels in SOC
 *
 * @param[in]  drvStrength - the drive strength to be set

    @return none
**/
//-----------------------------------------------------------------------------

 static void ChangeNandDriverStrengthForAllChannels(uint32_t drvStrength)
{
    for (uint8_t channel = 0; channel < NAND_CHANNELS; channel++)
    {
        ChangeNandDriverStrength(Media_GetChannelId(channel), drvStrength);
    }
}

//-----------------------------------------------------------------------------
/**
 * Gets drive strength for CH, CE
 *
 * @param[in]  ch - the Channel
 * @param[in]  ce - the CE

    @return uint8
**/
//-----------------------------------------------------------------------------
 static uint8_t GetNandDriveStrength(uint8_t ch, uint8_t ce)
{
    uint32_t getFeatureData = 0;
    getFeatureData = 0;
    // NandPkg_GetFeaturePerTarget(ch, ce, NAND_DRIVE_FEATURE_ADDR, &getFeatureData);
    return (uint8_t)getFeatureData;
}

//-----------------------------------------------------------------------------
/**
 * Changes drive strength for all channels in SOC
 *
 * @param[in]  drvStrength - the drive strngth to be set

    @return none
**/
//-----------------------------------------------------------------------------

 static void ChangeSocOdtForAllChannels(uint16_t odt)
{
    for(uint8_t ch = 0; ch < NAND_CHANNELS; ch++)
    {
        HalNfid_SetPhyOdtPerCh(Media_GetChannelId(ch), odt, odt, odt);
    }
}
//-----------------------------------------------------------------------------
/**
 * Set Xfer mode
 *
 * @param[in]  pXferMode - pointer to mode and speed

    @return none
**/
//-----------------------------------------------------------------------------

 static void SetXferMode(XferMode_t xferMode)
{
    //Media_ConfigureNandPackage(xferMode.ifSpeed);
}
//-----------------------------------------------------------------------------
/**
 * Get current Xfer mode from SOC -- through golobal variables
 *
 * @param[in]  None
 * @return XferMode_t -- xfer mode and speed
**/
//-----------------------------------------------------------------------------

 static XferMode_t GetXferMode(void)
{
    XferMode_t xferMode;
    uint32_t getFeatureData = 0;

    xferMode.ifMode = (uint8_t)gFcl.nandPkgTopoInfo.nandIfMode;
    xferMode.ifSpeed = (uint8_t)gFcl.nandPkgTopoInfo.nandIfSpeed;
    // Read
    NandPkg_GetFeaturePerTarget(0, 0, 1, &getFeatureData);
    return xferMode;
}

//-----------------------------------------------------------------------------
/**
   ChangeSocDriverStrength Change SOC driver strength for all NAND channel.

    @param[in] driverStrength       SOC driver strength

    @return none
**/

 static void SetSocDriverStrengthForAllNandChannels(uint32_t driverStrength)
{
    for(uint8_t ch = 0; ch < NAND_CHANNELS; ch++)
    {
        HalNfid_SetSocDrvPerCh(Media_GetChannelId(ch), (uint16_t)driverStrength);
    }
}

//-----------------------------------------------------------------------------
/**
   GetSocDriverStrength Change SOC driver strength for a single NAND channel.

    @param[in] channel              channel
    @param[in] driverStrength       SOC driver strength

    @return uint16_t SOC channel Drive strength
**/

 static uint16_t GetSocDriverStrength(uint32_t channel)
{
    uint8_t data;
    HalNfid_GetSocDrvPerCh(channel, &data);
    return (uint16_t)data;
}

//-----------------------------------------------------------------------------
/**
    Get SOC ODT for a single SOC NAND channel.

    @param[in] channel          channel
    @param[in] odtValue         SOC ODT strength

    @return uint16_t -- SOC ODT value
**/

 static uint16_t GetSocOdt(uint32_t channel)
{
    uint8_t data;
    HalNfid_GetPhyOdtPerCh(channel, &data);
    return (uint16_t)data;
}
//-----------------------------------------------------------------------------
/**
    Get SOC Physical channel.

    @param[in] channel              channel

    @return uint32_t PhysicalChannel
**/
// TBD
// static uint8_t GetSocPhysicalChannel(uint8_t channel)
//{
//    return (uint8_t)HalSqcr_GetPhysicalNandChannelNumber(channel);
//}
#endif

//-----------------------------------------------------------------------------
/**
    Set  PhySel0,1 in Soc channel

    @param[in] uint32_t ch          channel
    @param[in] uint16_t             phySel0
    @param[in] uint16_t             phySel1

    @return None
**/

 static void SetSocPhySelects(uint32_t ch, uint16_t phySel0, uint16_t phySel1) // Used
{
    HalNfid_SetFlashDllPerCh(ch, phySel0, phySel1);
}

#if 0
//-----------------------------------------------------------------------------
/**
    Get  PhySel0,1 in Soc channel

    @param[in] uint32_t ch          channel

    @return PhySetting_t
**/

 static PhySetting_t GetSocPhySelects(uint32_t ch)
{
    PhySetting_t ret;
    HalNfid_GetFlashDllPerCh(ch, &(ret.phase0), &(ret.phase1));
    return ret;
}

//-----------------------------------------------------------------------------
/**
    UpdateTimeElapsed  - updates elapsed time

    @param[in] uint32_t pContext          context

    @return none
**/
 static void UpdateTimeElapsed(DllSwContext_t *pContext)
{
    TimerTick_t elapsed;
    if((0 == pContext->timerTick) &&(0 == pContext->timeElapsedInMilliSecs))
    {
        pContext->timerTick = HalTimer_ReadGlobalTimerTick();
    }
    elapsed = HalTimer_GetElapsedTimeMsec(pContext->timerTick);
    if( elapsed < 1000000)
    {
        pContext->timerTick = HalTimer_ReadGlobalTimerTick();
        pContext->timeElapsedInMilliSecs +=(int) elapsed;
    }
}

//-----------------------------------------------------------------------------
/**
    Set  PhySel0,1 in Soc channel

    @param[in] void* pDest          destination address
    @param[in] uint32_t data        data to set to
    @param[in] uint32_t nBytes      size in bytes

    @return None
**/

 static void SetMemory(void* pDest, uint32_t data, uint32_t nBytes)
{
    memset(pDest, (int)data, nBytes);
}

//-----------------------------------------------------------------------------
/**
 * WriteReadLunBuffers -- Does Write then read to media for lun and
 * gets error count
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return int error count
**/
//-----------------------------------------------------------------------------

static int WriteReadLunBuffers(DllSwContext_t *pContext)
{
    int i = LunWritePageBuffer(pContext, 1);
    if(i != 0) return i;
    return MeasureLunReadErrorCount(pContext);
}
#endif

//-----------------------------------------------------------------------------
/**
 * WriteReadLunBuffers -- Does Write then read to media for lun and
 * gets error count
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return int error count
**/
//-----------------------------------------------------------------------------
static int LunWritePageBuffer(DllSwContext_t *pContext, uint8_t waitJob) // Used
{
    Error_t error = cEcNoError;
    FclCmd_t* pFclCmd = NULL;
    // MediaCalCmd_t *pCmd = pContext->pCmd;
    DllSwParameters_t *pCur = &pContext->currentSetting;
    uint32_t sqPendingDwCnt;
    int ret = cIntmax;

    //return ret;
    while (gFclCmdUsedCnt == MAX_NUM_OF_FCL_CMD)
    {
        pFclCmd = Fcl_CheckCompletion();

        if (pFclCmd != NULL)
        {
            Fcl_ReleaseFclCmd(pFclCmd);
        }
    }

    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("!!!FclCmd allocation Error\n"));
        ASSERT(0);
    }

    pContext->pIoCxt = pFclCmd;

    pFclCmd->pMediaCtx->xlcMode     = cNonSlcMode;
    pFclCmd->attributes.bits.nandCmdMode = cNandCmdPageRegHost;

    ///< NOTE: For page buffer mode, only single plane access is allowed.
    pFclCmd->pMediaCtx->planeCount = 1;

    // pFclCmd->attributes.bits.tlcProgStage = NandPkg_GetPageType(0) - 1;
    pFclCmd->pMediaCtx->ioOpCode = cIoWrite;
    pFclCmd->pMediaCtx->auCount  = NAND_AUS_PER_PAGE;

    pFclCmd->pMediaCtx->u.l2p.fields.channel = pCur->channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = pCur->deviceParams.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = pCur->deviceParams.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.block   = 0; // 0x17
    pFclCmd->pMediaCtx->u.l2p.fields.page    = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset  = 0;

    pFclCmd->pMediaCtx->pBuffer            = (uint32_t *)pgDataBuffer;
    pFclCmd->pMediaCtx->status             = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl           = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat         = DLLSW_ECU_FORMAT;
    pFclCmd->pMediaCtx->MMH           = 0;
    pFclCmd->attributes.bits.suspendEnable = 0;
    pFclCmd->pMediaCtx->hostCmdIndex       = 0;

    ///< Fill buffers
    // Media_FillBufferPattern(pFclCmd, TRUE);

    Fcl_FillBufferPendingList((uint32_t)pFclCmd->pMediaCtx->pBuffer, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    ////Call page register write operation
    sqPendingDwCnt = HandleNandPkgOperation(cSpPageRegWrite, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    if (waitJob)
    {
        pFclCmd = Fcl_WaitCompletion();
        if ((pFclCmd != NULL) && (pFclCmd->pMediaCtx->status != cIoStateFail))
        {
            ///< Dump buffer
            // DumpBuffer((uint32_t)pgDataBuffer, gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].mediaMetadataSize);
            ret = 0;
        }
        else
        {
            Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during Dllsw write pFclCmd = 0x%x\n", pFclCmd));
        }

        if (pFclCmd != NULL)
        {
            Fcl_ReleaseFclCmd(pFclCmd);
        }
    }

    return ret;
}

#if 0
static uint32_t LunDccTraining(DllSwContext_t *pContext)
{
    Error_t error = cEcNoError;
    FclCmd_t* pFclCmd = NULL;
    MediaCalCmd_t *pCmd = pContext->pCmd;
    DllSwParameters_t *pCur = &pContext->currentSetting;
    uint32_t sqPendingDwCnt, ret = cIoStateFail;

    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("!!!FclCmd allocation Error\n"));
        return ret;
    }
    pFclCmd->pMediaCtx->debugPrintDisable = 1;
    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;
    pFclCmd->attributes.bits.nandCmdMode = cNandCmdPageRegHost;

    ///< NOTE: For page buffer mode, only single plane access is allowed.
    pFclCmd->pMediaCtx->planeCount = 1;

    pFclCmd->pMediaCtx->ioOpCode = cIoRead;
    pFclCmd->pMediaCtx->auCount = NAND_AUS_PER_PAGE;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = pCur->channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce = pCur->deviceParams.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun = pCur->deviceParams.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.block = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.page = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset = 0;
    pFclCmd->pMediaCtx->pBuffer = (uint32_t *)pContext->pReadBuffer;
    pFclCmd->pMediaCtx->status = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = DLLSW_ECU_FORMAT;

    Fcl_FillBufferPendingList((uint32_t)pContext->pReadBuffer, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    //Call Page Register Read Operation
    sqPendingDwCnt = HandleNandPkgOperation(cDccTraining, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();
    if (pFclCmd != NULL)
    {
        ret = pFclCmd->pMediaCtx->status;
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    else
    {
            Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during LunDccTraining pFclCmd == NULL\n"));
    }
    return ret;
}

static uint32_t LunReadDqTraining(DllSwContext_t *pContext)
{
    Error_t error = cEcNoError;
    FclCmd_t* pFclCmd = NULL;
    MediaCalCmd_t *pCmd = pContext->pCmd;
    DllSwParameters_t *pCur = &pContext->currentSetting;
    uint32_t sqPendingDwCnt, ret = cIoStateFail;

    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("!!!FclCmd allocation Error\n"));
        return ret;
    }

    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;
    pFclCmd->attributes.bits.nandCmdMode = cNandCmdPageRegHost;

    ///< NOTE: For page buffer mode, only single plane access is allowed.
    pFclCmd->pMediaCtx->planeCount = 1;

    pFclCmd->pMediaCtx->ioOpCode = cIoRead;
    pFclCmd->pMediaCtx->auCount = 1;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = pCur->channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce = pCur->deviceParams.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun = pCur->deviceParams.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.block = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.page = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset = 0;
    pFclCmd->pMediaCtx->pBuffer = (uint32_t *)pContext->pReadBuffer;
    pFclCmd->pMediaCtx->status = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = cMediaAuLong2;

    Fcl_FillBufferPendingList((uint32_t)pContext->pReadBuffer, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    //Call Page Register Read Operation
    sqPendingDwCnt = HandleNandPkgOperation(cReadDqTraining, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();
    if (pFclCmd != NULL)
    {
        if(pFclCmd->pMediaCtx->status != cIoStateFail)
        {
            ///< Dump buffer
            DumpBuffer((uint32_t)pContext->pReadBuffer, 32);
            ///< Compare read out data with pre-defined data, Print miscompare if no match
            // Media_BufferCompare((uint8_t *)pContext->pReadBuffer, (uint8_t *)gReadDqTrainingDataArray, sizeof(gReadDqTrainingDataArray));
        }
        else
        {
            Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during LunReadDqTraining 0x%x\n", pFclCmd->pMediaCtx->status));
        }
        ret = pFclCmd->pMediaCtx->status;
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    else
    {
            Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during LunReadDqTraining pFclCmd == NULL\n"));
    }
    return ret;
}

static uint32_t LunWriteDqTrainingRx(DllSwContext_t *pContext)
{
    Error_t error = cEcNoError;
    FclCmd_t* pFclCmd = NULL;
    MediaCalCmd_t *pCmd = pContext->pCmd;
    DllSwParameters_t *pCur = &pContext->currentSetting;
    uint32_t sqPendingDwCnt, ret = cIoStateFail;

    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("!!!FclCmd allocation Error\n"));
        return ret;
    }

    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;
    pFclCmd->attributes.bits.nandCmdMode = cNandCmdPageRegHost;

    ///< NOTE: For page buffer mode, only single plane access is allowed.
    pFclCmd->pMediaCtx->planeCount = 1;

    pFclCmd->pMediaCtx->ioOpCode = cIoWrite;
    pFclCmd->pMediaCtx->auCount = NAND_AUS_PER_PAGE;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = pCur->channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce = pCur->deviceParams.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun = pCur->deviceParams.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.block = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.page = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset = 0;
    pFclCmd->pMediaCtx->pBuffer = (uint32_t *)pContext->pDataBuffer;
    pFclCmd->pMediaCtx->status = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = cMediaAuLong2;

    ///< Fill buffers
    FillWriteTrainingRxDataPattern(pFclCmd);

    Fcl_FillBufferPendingList((uint32_t)pContext->pDataBuffer, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    //Call Page Register Read Operation
    sqPendingDwCnt = HandleNandPkgOperation(cWriteDqTrainingRx, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();
    if (pFclCmd != NULL)
    {
        if(pFclCmd->pMediaCtx->status == cIoStateFail)
        {
            Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during LunWriteDqTrainingRx 0x%x\n", pFclCmd->pMediaCtx->status));
        }
        ret = pFclCmd->pMediaCtx->status;
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    else
    {
        Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during LunWriteDqTrainingRx pFclCmd == NULL\n"));
    }
    return ret;
}

static uint32_t LunWriteDqTrainingRead(DllSwContext_t *pContext)
{
    Error_t error = cEcNoError;
    FclCmd_t* pFclCmd = NULL;
    MediaCalCmd_t *pCmd = pContext->pCmd;
    DllSwParameters_t *pCur = &pContext->currentSetting;
    uint32_t sqPendingDwCnt, ret = cIoStateFail;

    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("!!!FclCmd allocation Error\n"));
        return ret;
    }

    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;
    pFclCmd->attributes.bits.nandCmdMode = cNandCmdPageRegHost;

    ///< NOTE: For page buffer mode, only single plane access is allowed.
    pFclCmd->pMediaCtx->planeCount = 1;

    pFclCmd->pMediaCtx->ioOpCode = cIoRead;
    pFclCmd->pMediaCtx->auCount = 1;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = pCur->channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce = pCur->deviceParams.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun = pCur->deviceParams.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.block = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.page = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset = 0;
    pFclCmd->pMediaCtx->pBuffer = (uint32_t *)pContext->pReadBuffer;
    pFclCmd->pMediaCtx->status = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = cMediaAuLong2;

    Fcl_FillBufferPendingList((uint32_t)pContext->pReadBuffer, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    //Call Page Register Read Operation
    sqPendingDwCnt = HandleNandPkgOperation(cWriteDqTrainingRead, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();
    if (pFclCmd != NULL)
    {
        if(pFclCmd->pMediaCtx->status != cIoStateFail)
        {
            ///< Dump buffer
            DumpBuffer((uint32_t)pContext->pReadBuffer, 32);
        }
        else
        {
            Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during LunWriteDqTrainingRead 0x%x\n", pFclCmd->pMediaCtx->status));
        }
        ret = pFclCmd->pMediaCtx->status;
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    else
    {
            Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during LunWriteDqTrainingRead pFclCmd == NULL\n"));
    }
    return ret;
}

static int LunWriteDqTrainingWrite(DllSwContext_t *pContext)
{
    Error_t error = cEcNoError;
    FclCmd_t* pFclCmd = NULL;
    MediaCalCmd_t *pCmd = pContext->pCmd;
    DllSwParameters_t *pCur = &pContext->currentSetting;
    uint32_t sqPendingDwCnt;
    int ret = cIntmax;

    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("!!!FclCmd allocation Error\n"));
        return 0;
    }
    pContext->pIoCxt = pFclCmd;

    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;
    pFclCmd->attributes.bits.nandCmdMode = cNandCmdPageRegHost;

    ///< NOTE: For page buffer mode, only single plane access is allowed.
    pFclCmd->pMediaCtx->planeCount = 1;

    pFclCmd->attributes.bits.tlcProgStage = NandPkg_GetPageType(0) - 1;
    pFclCmd->pMediaCtx->ioOpCode = cIoWrite;
    pFclCmd->pMediaCtx->auCount = NAND_AUS_PER_PAGE;

    pFclCmd->pMediaCtx->u.l2p.fields.channel = pCur->channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce = pCur->deviceParams.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun = pCur->deviceParams.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.block = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.page = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset = 0;
    pFclCmd->pMediaCtx->pBuffer = (uint32_t *)pContext->pDataBuffer;
    pFclCmd->pMediaCtx->status = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = cMediaAuLong2;

    ///< Fill buffers
    Media_FillBufferPattern(pFclCmd, (bool)pCmd->enableRandData);

    Fcl_FillBufferPendingList((uint32_t)pContext->pDataBuffer, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    ////Call page register write operation
    sqPendingDwCnt = HandleNandPkgOperation(cWriteDqTrainingWrite, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();
    if ((pFclCmd != NULL) && (pFclCmd->pMediaCtx->status != cIoStateFail))
    {
        ///< Dump buffer
        //DumpBuffer((uint32_t)pContext->pDataBuffer, 32);
        ret = 0;

    }
    else
    {
        Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during LunWriteDqTrainingWrite pFclCmd = 0x%x\n", pFclCmd ));
    }
    if (pFclCmd != NULL)
    {
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    return ret;

}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Dump buffer.\n

    @param[in] bfrAddr             The buffer address
    @param[in] auSize              The AU size

    @return none
**/
//-----------------------------------------------------------------------------
static void DumpBuffer(uint32_t bfrAddr, uint32_t auSize)
{
    uint32_t planeCount = 1;
    uint32_t auCount = NAND_AUS_PER_PAGE;

    do
    {
        Debug_DumpMemU32CrossAu(bfrAddr, auSize, 16);
        bfrAddr += auSize; ///< TODO: Need to revisit
    }
    while (--auCount);
}
#endif

//-----------------------------------------------------------------------------
/**
 * MeasureLunReadErrorCount -- Does Write-Read to media per lun and
 * gets error count
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
 static uint32_t LunReadPageBuffer(DllSwContext_t *pContext) // Used
{
    Error_t error = cEcNoError;
    FclCmd_t* pFclCmd = NULL;
    MediaCalCmd_t *pCmd = pContext->pCmd;
    DllSwParameters_t *pCur = &pContext->currentSetting;
    uint32_t sqPendingDwCnt, ret = cIoStateFail;
    // HalCpu_CacheRamEnable(FALSE, cDataCacheRam);
    pFclCmd = Fcl_GetFclCmd();

    if (pFclCmd == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("!!!FclCmd allocation Error\n"));
        ASSERT(0);
    }

    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;
    pFclCmd->attributes.bits.nandCmdMode = cNandCmdNormal;

    ///< NOTE: For page buffer mode, only single plane access is allowed.
    pFclCmd->pMediaCtx->planeCount = 1;

    pFclCmd->pMediaCtx->ioOpCode             = cIoRead;
    pFclCmd->pMediaCtx->auCount              = NAND_AUS_PER_PAGE;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = pCur->channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = pCur->deviceParams.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = pCur->deviceParams.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.block   = 0; // 0x17
    pFclCmd->pMediaCtx->u.l2p.fields.page    = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset  = 0;

    pFclCmd->pMediaCtx->pBuffer        = (uint32_t *)pgReadBuffer;
    pFclCmd->pMediaCtx->status         = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl       = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat     = DLLSW_ECU_FORMAT;
    pFclCmd->pMediaCtx->errBitCorCount = -1;
    pFclCmd->pMediaCtx->notiQueueEnable = 1;

    Fcl_FillBufferPendingList((uint32_t)pFclCmd->pMediaCtx->pBuffer, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    //Call Page Register Read Operation
    sqPendingDwCnt = HandleNandPkgOperation(cSpPageRegRead, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    // pFclCmd = Fcl_WaitCompletion();
    // if (pFclCmd != NULL)
    // {
    //     if(pFclCmd->pMediaCtx->status == cIoStatePass)
    //     {
    //         ///< Dump buffer
    //         // DumpBuffer((uint32_t)pgReadBuffer, gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].mediaMetadataSize);
    //         if(pFclCmd->pMediaCtx->errBitCorCount >= 0)
    //         {
    //             pContext->errorCount = pFclCmd->pMediaCtx->errBitCorCount;
    //             // D_PRINTF("Error Bit Count|0x%x\n", pContext->errorCount);
    //         }
    //         else
    //         {
    //             pContext->errorCount = cIntmax;
    //         }
    //     }
    //     else
    //     {
    //         //Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during Dllsw read 0x%x\n", pFclCmd->pMediaCtx->status));
    //         pContext->errorCount = 0xFF;
    //     }
    //     ret = pFclCmd->pMediaCtx->status;
    //     Fcl_ReleaseFclCmd(pFclCmd);
    // }
    // else
    // {
    //     Debug_Log(cLogMedia, cLogError, ("!!!I/O Error during Dllsw read pFclCmd == NULL\n"));
    //     pContext->errorCount = cIntmax;
    // }
    return ret;
}

#if 0
//-----------------------------------------------------------------------------
/**
 * MeasureLunReadErrorCount -- Does Write-Read to media per lun and
 * gets error count
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context

    @return none
**/
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
 static int MeasureLunReadErrorCount(DllSwContext_t *pContext)
{
    uint8_t ausPerPage          = NAND_AUS_PER_PAGE;
    uint32_t auSize             = gFcl.flcEcuAuFmtInfo[DLLSW_ECU_FORMAT].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[DLLSW_ECU_FORMAT].mediaMetadataSize;
    uint32_t dataBytesPerPage   = NAND_AUS_PER_PAGE * auSize;

    uint32_t status = LunReadPageBuffer(pContext);
    if( status == cIoStatePass)
    {
        pContext->auReadCount += ausPerPage;
    }
    else
    {
        pContext->errorCount = cIntmax;
    }
    return pContext->errorCount;
}

//-----------------------------------------------------------------------------
/**
 * PrintBuffer -- Prints memory buffers side by side
 * gets error count
 *
    @param[in] size_t size -- size in bytes of buffers
    @param[in] const void* source -- buffer1 to be compared
    @param[in] const void* destination -- buffer2 to be compared.
    @return none
**/
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
 static void PrintBuffer(size_t size, const void* source, const void* destination)
{
    unsigned char *src  = (unsigned char *)source;
    unsigned char *dest = (unsigned char *)destination;
    unsigned char c;

    size_t i, count=0;
    _DEBUG_PRINTF("Src  Address: 0x%08x\n", source);
    _DEBUG_PRINTF("Dest Address: 0x%08x\n", destination);
    _DEBUG_PRINTF("  %04x    ", 0);
    for (i = 0; i < size; ++i)
    {
        if(src[i] != dest[i])
        {
            c = '*';
            count++;
        }
        else
        {
            c = ' ';
        }

        _DEBUG_PRINTF("%02X|%02X%c ", src[i], dest[i], c);

        if ((i+1) % 4 == 0 || i+1 == size)
        {
            _DEBUG_PRINTF(" ");
            if ((i+1) % 16 == 0)
            {
                _DEBUG_PRINTF("\n");
                if ((i+1) != size)
                {
                    _DEBUG_PRINTF("  %04x    ", (i+1));
                }
            }
        }
    }
    _DEBUG_PRINTF("Miscompares = 0x%x\n", count);
}

//-----------------------------------------------------------------------------
/**
 * MeasureError -- Compares the wrtiten data with read data and counts errors
 *
    @param[in] const DllSwContext_t *pContext - A pointer to DllSweep context
    @param[in] int dataLen - size of data bufferin bytes
    @return none
**/
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
 static void MeasureError(DllSwContext_t *pContext, uint32_t dataLen)
{
    static uint8_t* writeDataBuff;
    static uint8_t* readDataBuff;
    static uint32_t dataIndex;

    writeDataBuff = (uint8_t*)pContext->pDataBuffer;
    readDataBuff = (uint8_t*)pContext->pReadBuffer;
    for (dataIndex = 0; dataIndex < dataLen; dataIndex += 2)
    {
        if (writeDataBuff[dataIndex] != readDataBuff[dataIndex])
        {
            //rising edge error
            pContext->risingErrorCount++;
        }
        if (writeDataBuff[dataIndex+1] != readDataBuff[dataIndex+1])
        {
            // falling edge error
            pContext->fallingErrorCount++;
        }
    }
    pContext->errorCount = pContext->risingErrorCount + pContext->fallingErrorCount;
}

//-----------------------------------------------------------------------------
/**
 * ChangeAllNandOdt -- Changes all NAND ODT
 *
    @param[in] uint8_t odt
    @return none
**/
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
static void ChangeAllNandOdt(uint8_t odt)
{
    for (uint8_t ch = 0; ch < NAND_CHANNELS; ch++)
    {
        uint8_t phyCh = ch;
        for(uint8_t ce = 0; ce < NAND_CES; ce++)
        {
            SetNandOdt(Media_GetChannelId(phyCh), ce, odt);
        }
    }
}

//-----------------------------------------------------------------------------
/**
 * Set NAND ODT
 *
 * @param[in]  ch         channel
 * @param[in]  ce         device
 * @param[in]  odt        odt value to set (0x0,0x1,0x2,0x3)
**/
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
 static void SetNandOdt(uint8_t ch, uint8_t ce, uint8_t odt)
{
    uint32_t getFeatureData = 0;
    // Read
    // NandPkg_GetFeaturePerTarget(ch, ce, NAND_ODT_FEATURE_ADDR, &getFeatureData);
    // Modify
    getFeatureData = BIT_FIELD_WR(getFeatureData, odt, cOdtMask, cOdtShift);
    // Write
    // NandPkg_SetFeaturePerTarget(ch, ce, NAND_ODT_FEATURE_ADDR, getFeatureData);

    // Read back
    //NandPkg_GetFeaturePerTarget(ch, ce, NAND_ODT_FEATURE_ADDR, &getFeatureData);

    //Debug_Log(cLogMedia, cLogInfo, ("ch:%d ce:%d, ODT:%d\n", ch, ce, (getFeatureData & 0xF0) >> 4));
}

//-----------------------------------------------------------------------------
/**
 * Get NAND ODT
 * @param[in]  ch         channel
 * @param[in]  ce         device
 * @return uint8_t        Nand ODT

 **/
//-----------------------------------------------------------------------------
 static uint8_t GetNandOdt(uint8_t ch, uint8_t ce)
{
    uint32_t getFeatureData = 0;
    uint8_t  odt;
    // NandPkg_GetFeaturePerTarget(ch, ce, NAND_ODT_FEATURE_ADDR, &getFeatureData);
    odt = (uint8_t)getFeatureData;
    odt = BIT_FIELD_RD(odt, cOdtMask, cOdtShift);
    return odt;
}

//-----------------------------------------------------------------------------
/**
 * Disable scramble mode
 *
 * @param[in]  enable    TRUE: default: FALSE: disable scramble
**/
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
static void DisableScrambleMode(bool disable)
{
}

//-----------------------------------------------------------------------------
/**
 * Fill write trining Rx command data pattern with fixed data pattern
 * @param[in]  pFclCmd         FclCmd pointer

 **/
//-----------------------------------------------------------------------------
static void FillWriteTrainingRxDataPattern(FclCmd_t *pFclCmd)
{
    uint32_t *pBuffer = (uint32_t *)pFclCmd->pMediaCtx->pBuffer;
    uint32_t auFormatIdx = pFclCmd->pMediaCtx->dataFormat;
    uint32_t bufferSize = (gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) * pFclCmd->pMediaCtx->auCount;

    for (uint32_t index=0; index < bufferSize ; index += 32)
    {
        ///< The input data shall be wrapped around the data pattern length 32byte
        ///< until a full page data is issued
        // MEM_COPY((void *)(pBuffer+index), (void *)gReadDqTrainingDataArray, sizeof(gReadDqTrainingDataArray));
    }
}
#endif
#endif
