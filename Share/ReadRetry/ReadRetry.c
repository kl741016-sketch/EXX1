/*

* **********************************************************

* (c) Copyright Kioxia Corporation 2023 All Rights Reserved.

* Confidential.

* **********************************************************

*/
//=============================================================================
//
//! @brief Read Retry
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "Media.h"
#include "FclFio.h"
#include "Cache.h"
#include "SharedVarsSoc.h"
#include "ReadRetry.h"
#include "MediaIpc.h"
#include "FclLibDsm.h"
#include "FclMgr.h"

#if (NPD_FEATURE_ENABLE)
#include "Npd.h"
#endif

#if (MEDIA_DRR_ENABLE) && (LOADER == DISABLE)
#include "DRR.h"

#endif
#if (LOADER == DISABLE)
#include "TraceLogRecord.h"
#endif

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------
static RRStatus_t ReadRetry_Backup(FioJob_t* pRRJob);
static RRStatus_t ReadRetry_Create(FioJob_t* pRRJob);
static RRStatus_t ReadRetry_Release(FioJob_t* pRRJob);
static RRStatus_t ReadRetry_Restore(FioJob_t* pRRJob);

static uint16_t   ReadRetry_SelectPma(FioJob_t* pRRJob);
static void       ReadRetry_Record(FioJob_t* pRRJob);
static void       ReadRetry_IndexBack(FioJob_t* pRRJob);

#if (RR_VTH_TRACK==TRUE)
RRStatus_t Vth_Tracking(FioJob_t* pRRJob);
RRStatus_t Vth_Tracking_BitOperation(FioJob_t* pRRJob);
RRStatus_t Vth_Tracking_ValleySearching(FioJob_t* pRRJob);
void       Vth_Tracking_SelectPma(FioJob_t* pRRJob);
void       Vth_BitCountWithLevelMasks(FioJob_t* pRRJob, VTInfo_t* pVTInfo);
int32_t    Vth_CalculateShiftValue(uint32_t minPnt, int32_t *pDelta, uint8_t levelNum, uint8_t ExtDR, uint16_t Die);
RRStatus_t Vth_Tracking_Wait(FioJob_t* pRRJob);
#endif

#if ((NPD_FEATURE_ENABLE) && (NPD_FEATURE_PATROL_READ_ENABLE))
static void       PatrolRead_SetPassIdx(FioJob_t* pRRJob);
static void       PatrolRead_CheckPassIdx(uint8_t prIdxInfo, FioJob_t* pRRJob);
#endif

#if (RR_SOFT_DECODE)
static RRStatus_t SB_HSB_2Type_ReRead(FioJob_t* pRRJob);
static RRStatus_t SB_FSB_DeepRetry(FioJob_t* pRRJob);
static RRStatus_t SB_FSB_GenIdx(FioJob_t* pRRJob);
static RRStatus_t SB_FSB_Decode(FioJob_t* pRRJob);
static RRStatus_t SB_FSB_Wait(FioJob_t* pRRJob);
#endif

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
static void       ReadRetry_BuildRaidXorWriteReq(FioJob_t *pRRJob);
static void       ReadRetry_BuildRaidReleaseReq(FioJob_t *pRRJob);
static RRStatus_t Raid_XorWriteReq(FioJob_t* pRRJob);
static RRStatus_t Raid_ReleaseReq(FioJob_t* pRRJob);
static RRStatus_t Raid_Wait(FioJob_t* pRRJob);
#endif

uint32_t ReadRetry_DmacBitOperation(uint32_t cmdType, uint32_t mode, uint64_t src1, uint64_t src2, uint64_t dest, uint32_t byteCount, FioJob_t* pRRJob);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
RRInfo_t    *pRRInfo;
FioJob_t    *pRRJobBuf;
FioRRData_t *pRRDataBuf;

uint32_t    gRRJobCnt[RR_JOB_POOL_COUNT];//for Media_ServiceLoop faster//
Pma_t       gFastVthBuf[NAND_AUS_PER_PAGE];

#if (RR_VTH_TRACK==TRUE)
FioJob_t    gVTJob;
VTInfo_t   *gVTInfo;
uint32_t   *gWorkBuf;
uint32_t   *gInversMask;

  #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
  //Bic5                                            //
  //RR Parameter set: D5-Lun-Feature-D0.D1.D2.D3    //
  //D0:ARead(M) D1:CRead(M) D2:DRead(L) D3:FRead(M) //
  //D0:BRead(U) D1:ERead(U) D2:GRead(U) D3:--       //
  //SSR:C9-A0/B1/C2/D3/E4/F5/G6-00-CRAdd-30         //
  //CodeRule: Er    A    B    C    D    E    F    G //
  //L                           Dr                  //
  //M            Ar   Bs   Cr   Ds        Fr        //
  //U                 Br        Ds   Er   Fs   Gr   //

                                          // low mid up  slc //
  uint8_t gVTSSR_MaskCount[VT_PAGE_NUM]   = {0,  2,  2,  0};

                                          // low mid up  slc //
  uint8_t gVTSSR_F_MaskCount[VT_PAGE_NUM] = {0,  1,  1,  0};

                                          // low mid up  slc //
  uint8_t gVTValleyNum[VT_PAGE_NUM]       = {1,  3,  3,  1};

  uint8_t gVTLevelByPageType[VT_PAGE_NUM][VT_VALLEY_NUM] = {
    {VT_LEVEL_D,          0,           0},  //Low Page
    {VT_LEVEL_A, VT_LEVEL_C,  VT_LEVEL_F},  //Mid Page
    {VT_LEVEL_B, VT_LEVEL_E,  VT_LEVEL_G},  //Up  Page
    {VT_LEVEL_S,          0,           0} };//Slc Page

  uint8_t gVTLevelByParamType[VT_PAGE_NUM][VT_VALLEY_NUM] = {
    {     VT_D2,          0,           0},  //Low Page
    {     VT_D0,      VT_D1,       VT_D3},  //Mid Page
    {     VT_D0,      VT_D1,       VT_D2},  //Up  Page
    {     VT_D0,          0,           0} };//Slc Page

  uint8_t gVTLevelBySSRMask[VT_PAGE_NUM][VT_MAX_SSRMASK_CNT] = {
    {         0,          0},               //Low Page
    {VT_LEVEL_B, VT_LEVEL_D},               //Mid Page
    {VT_LEVEL_D, VT_LEVEL_F},               //Up  Page
    {         0,          0} };             //Slc Page

  //uint8_t gVthTrackShift_x[VT_SHIFTREAD_ROW]= //
  //{Dac0, Dac1, Dac2, Dac3, Dac4, Dac5, Dac6}; //
  // DOWN        INI         UP          MOVE   //
  uint8_t gVthTrackShift_A[VT_SHIFTREAD_ROW]=
    {0xE8, 0xF0, 0xF8, 0x00, 0x08, 0x10, 0x18};

  uint8_t gVthTrackShift_B[VT_SHIFTREAD_ROW]=
    {0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10, 0x20};

  uint8_t gVthTrackShift_C[VT_SHIFTREAD_ROW]=
    {0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10, 0x20};

  uint8_t gVthTrackShift_D[VT_SHIFTREAD_ROW]=
    {0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10, 0x20};

  uint8_t gVthTrackShift_E[VT_SHIFTREAD_ROW]=
    {0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10, 0x20};

  uint8_t gVthTrackShift_F[VT_SHIFTREAD_ROW]=
    {0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10, 0x20};

  uint8_t gVthTrackShift_G[VT_SHIFTREAD_ROW]=
    {0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10, 0x20};

  uint8_t gVthTrackShift_S[VT_SHIFTREAD_ROW]=
    {0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10, 0x20};

  uint8_t gVthTrackShiftDR_E[VT_SHIFTREAD_ROW]=
    {0xB0, 0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10};

  uint8_t gVthTrackShiftDR_F[VT_SHIFTREAD_ROW]=
    {0xA0, 0xB0, 0xC0, 0xD0, 0xE0, 0xF0, 0x00};

  uint8_t gVthTrackShiftDR_G[VT_SHIFTREAD_ROW]=
    {0xA0, 0xB0, 0xC0, 0xD0, 0xE0, 0xF0, 0x00};

  #else
  //Bic5                                            //
  //RR Parameter set: D5-Lun-Feature-D0.D1.D2.D3    //
  //D0:ARead(M) D1:CRead(M) D2:DRead(L) D3:FRead(M) //
  //D0:BRead(U) D1:ERead(U) D2:GRead(U) D3:--       //
  //SSR:C9-A0/B1/C2/D3/E4/F5/G6-00-CRAdd-30         //
  //CodeRule: Er    A    B    C    D    E    F    G //
  //L                           Dr                  //
  //M            Ar   Bs   Cr   Ds        Fr        //
  //U                 Br        Ds   Er   Fs   Gr   //

                                          // low mid up  slc //
  uint8_t gVTSSR_MaskCount[VT_PAGE_NUM]   = {0,  2,  2,  0};

                                          // low mid up  slc //
  uint8_t gVTSSR_F_MaskCount[VT_PAGE_NUM] = {0,  1,  1,  0};

                                          // low mid up  slc //
  uint8_t gVTValleyNum[VT_PAGE_NUM]       = {1,  3,  3,  1};

  uint8_t gVTLevelByPageType[VT_PAGE_NUM][VT_VALLEY_NUM] = {
    {VT_LEVEL_D,          0,           0},  //Low Page
    {VT_LEVEL_A, VT_LEVEL_C,  VT_LEVEL_F},  //Mid Page
    {VT_LEVEL_B, VT_LEVEL_E,  VT_LEVEL_G},  //Up  Page
    {VT_LEVEL_S,          0,           0} };//Slc Page

  uint8_t gVTLevelByParamType[VT_PAGE_NUM][VT_VALLEY_NUM] = {
    {     VT_D2,          0,           0},  //Low Page
    {     VT_D0,      VT_D1,       VT_D3},  //Mid Page
    {     VT_D0,      VT_D1,       VT_D2},  //Up  Page
    {     VT_D0,          0,           0} };//Slc Page

  uint8_t gVTLevelBySSRMask[VT_PAGE_NUM][VT_MAX_SSRMASK_CNT] = {
    {         0,          0},               //Low Page
    {VT_LEVEL_B, VT_LEVEL_D},               //Mid Page
    {VT_LEVEL_D, VT_LEVEL_F},               //Up  Page
    {         0,          0} };             //Slc Page

  //uint8_t gVthTrackShift_x[VT_SHIFTREAD_ROW]= //
  //{Dac0, Dac1, Dac2, Dac3, Dac4, Dac5, Dac6}; //
  // DOWN        INI         UP          MOVE   //
  uint8_t gVthTrackShift_A[VT_SHIFTREAD_ROW]=
    {0xE8, 0xF0, 0xF8, 0x00, 0x08, 0x10, 0x18};

  uint8_t gVthTrackShift_B[VT_SHIFTREAD_ROW]=
    {0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10, 0x20};

  uint8_t gVthTrackShift_C[VT_SHIFTREAD_ROW]=
    {0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10, 0x20};

  uint8_t gVthTrackShift_D[VT_SHIFTREAD_ROW]=
    {0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10, 0x20};

  uint8_t gVthTrackShift_E[VT_SHIFTREAD_ROW]=
    {0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10, 0x20};

  uint8_t gVthTrackShift_F[VT_SHIFTREAD_ROW]=
    {0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10, 0x20};

  uint8_t gVthTrackShift_G[VT_SHIFTREAD_ROW]=
    {0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10, 0x20};

  uint8_t gVthTrackShift_S[VT_SHIFTREAD_ROW]=
    {0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10, 0x20};

  uint8_t gVthTrackShiftDR_E[VT_SHIFTREAD_ROW]=
    {0xB0, 0xC0, 0xD0, 0xE0, 0xF0, 0x00, 0x10};

  uint8_t gVthTrackShiftDR_F[VT_SHIFTREAD_ROW]=
    {0xA0, 0xB0, 0xC0, 0xD0, 0xE0, 0xF0, 0x00};

  uint8_t gVthTrackShiftDR_G[VT_SHIFTREAD_ROW]=
    {0xA0, 0xB0, 0xC0, 0xD0, 0xE0, 0xF0, 0x00};

  #endif
#endif

#if ((NPD_FEATURE_ENABLE) && (NPD_FEATURE_PATROL_READ_ENABLE))
uint8_t* gPrIdxTable;
#endif

#if (RR_SOFT_DECODE == TRUE)
static BOOL      gHsbUsed;
static BOOL      gDeepRetryUsed;
static uint16_t  gDeepRetryFid;
       uint8_t   gDeepRetryNum;
       BOOL      gDecodeDone;
       BOOL      gDecodeFail;
       uint32_t* gHSbDecodeBuf;
       uint32_t* gFSbDecodeBuf;

#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
FsbInfo_t gFsbLlrUsed[BE_CPU_NUM];
uint32_t  gFsbLlrCnt;
uint32_t  gFsbLlrHeadIdx;
uint32_t  gFsbLlrTailIdx;
BOOL      gFsbLlrProc;
#endif
#endif

static RRStatus_t (*gCbfReadRetryState[RR_STATE_COUNT])(FioJob_t* pRRJob) =
{
    ReadRetry_Backup,            //0  RR_STATE_BACKUP
    ReadRetry_Create,            //1  RR_STATE_CREATE
    ReadRetry_Release,           //2  RR_STATE_RELEASE
    ReadRetry_Restore,           //3  RR_STATE_RESTORE
    #if (RR_VTH_TRACK == TRUE)
    Vth_Tracking,                //4  VT_STATE_SSR_F
    Vth_Tracking,                //5  VT_STATE_SSR
    Vth_Tracking,                //6  VT_STATE_SHIFT_READ
    Vth_Tracking_BitOperation,   //7  VT_STATE_BIT_OPERATION_FS
    Vth_Tracking_BitOperation,   //8  VT_STATE_BIT_OPERATION
    Vth_Tracking_ValleySearching,//9  VT_STATE_VALLEY_SEARCHING
    Vth_Tracking_Wait,           //10 VT_STATE_WAIT_SSR_F
    Vth_Tracking_Wait,           //11 VT_STATE_WAIT_SSR
    Vth_Tracking_Wait,           //12 VT_STATE_WAIT_SHIFT_READ
    #endif
    #if (RR_SOFT_DECODE == TRUE)
    SB_HSB_2Type_ReRead,         //13 SB_STATE_HSB
    SB_FSB_DeepRetry,            //14 SB_STATE_FSB
    SB_FSB_GenIdx,               //15 SB_STATE_FSB_BIN_IDX_GEN
    SB_FSB_Wait,                 //16 SB_STATE_FSB_BIN_IDX_GEN_WAIT
    SB_FSB_Decode,               //17 SB_STATE_FSB_DECODE
    SB_FSB_Wait,                 //18 SB_STATE_FSB_DECODE_WAIT
    #endif
    #if (RAID_FEATURE_ENABLE == TRUE)
    Raid_XorWriteReq,            //19 RAID_STATE_XORWRITE_REQ
    Raid_Wait,                   //20 RAID_STATE_XORWRITE_WAIT
    Raid_ReleaseReq,             //21 RAID_STATE_RELEASE_REQ
    Raid_Wait                    //22 RAID_STATE_RELEASE_WAIT
    #endif
};

//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    Initial and allocate readretry variables

    @param[in]  initMode

    @return cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t AplReadRetry_OneTimeInit(void)
{
    Debug_Log(cLogMedia, cLogInfo, ("[MEDI] AplReadRetry_OneTimeInit\n"));
    uint16_t idx;

    #if (LOADER == DISABLE)
    pRRInfo    =    (RRInfo_t*)DDR_AllocBuffer("pRRInfo",     sizeof(RRInfo_t),               8);//from MEM_AllocDtcm to DDR_AllocBuffer//
    pRRJobBuf  =    (FioJob_t*)DDR_AllocBuffer("pRRJobBuf",   sizeof(FioJob_t)*RR_MAX_JOB,    8);//from MEM_AllocDtcm to DDR_AllocBuffer//
    pRRDataBuf = (FioRRData_t*)DDR_AllocBuffer("Vth pRRData", sizeof(FioRRData_t)*RR_MAX_JOB, 8);
    #else
    pRRInfo    =    (RRInfo_t*)MEM_AllocSids(                 sizeof(RRInfo_t),               8);
    pRRJobBuf  =    (FioJob_t*)MEM_AllocSids(                 sizeof(FioJob_t)*RR_MAX_JOB,    8);
    pRRDataBuf = (FioRRData_t*)MEM_AllocSids(                 sizeof(FioRRData_t)*RR_MAX_JOB, 8);
    #endif

    MEM_CLR(gRRJobCnt,  sizeof(gRRJobCnt));//gRRJobCnt@DTCM for Media_ServiceLoop faster//
    MEM_CLR(pRRInfo,    ALIGN_CEIL(sizeof(RRInfo_t),                 8));
    MEM_CLR(pRRJobBuf,  ALIGN_CEIL((sizeof(FioJob_t)*RR_MAX_JOB),    8));
    MEM_CLR(pRRDataBuf, ALIGN_CEIL((sizeof(FioRRData_t)*RR_MAX_JOB), 8));

    #if (RR_HISTORY == TRUE) && (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
    smHistoryIdx = (uint8_t*)  DDR_AllocBuffer("HistoryTable",sizeof(uint8_t) * gNfInfo.numDie * gNfInfo.numBlockLogical * NPD_PR_WL_GROUP_NUM * gNfInfo.bitsPerCell , 8);
    MEM_CLR(smHistoryIdx, ALIGN_CEIL(sizeof(uint8_t) * gNfInfo.numDie * gNfInfo.numBlockLogical * NPD_PR_WL_GROUP_NUM * gNfInfo.bitsPerCell, 8));
    #endif

    #if ((NPD_FEATURE_ENABLE) && (NPD_FEATURE_PATROL_READ_ENABLE))
    // gPrIdxTable = (uint8_t*) DDR_AllocBuffer("[PR] Pass Table", sizeof(uint8_t) * FIO_MAX_JOB_NUM, 8);
    // MEM_CLR(gPrIdxTable, ALIGN_CEIL(sizeof(uint8_t) * FIO_MAX_JOB_NUM, 8));
    gPrIdxTable = (uint8_t*) MEM_AllocSids(sizeof(uint8_t) * FIO_MAX_JOB_NUM, 4);
    MEM_CLR(gPrIdxTable, sizeof(uint8_t) * FIO_MAX_JOB_NUM);
    #endif

    for (idx = 0; idx < RR_MAX_JOB; idx++)
    {
        pRRJobBuf[idx].fid = FIO_MAX_JOB_NUM + idx; // RR 272 ~ 295
        pRRJobBuf[idx].pRRData = &pRRDataBuf[idx];

        if (idx == 0)
        {
            pRRJobBuf[idx].prev = NULL;
            pRRJobBuf[idx].next = &pRRJobBuf[idx + 1];
        }
        else if (idx == RR_MAX_JOB - 1)
        {
            pRRJobBuf[idx].prev = &pRRJobBuf[idx - 1];
            pRRJobBuf[idx].next = NULL;
        }
        else
        {
            pRRJobBuf[idx].prev = &pRRJobBuf[idx - 1];
            pRRJobBuf[idx].next = &pRRJobBuf[idx + 1];
        }
    }

    pRRInfo->head[RR_JOB_POOL_FREE]   = &pRRJobBuf[0];
    pRRInfo->tail[RR_JOB_POOL_FREE]   = &pRRJobBuf[RR_MAX_JOB - 1];
    pRRInfo->jobCnt[RR_JOB_POOL_FREE] = RR_MAX_JOB;
    gRRJobCnt[RR_JOB_POOL_FREE]       = RR_MAX_JOB;//for Media_ServiceLoop faster

    #if (RR_VTH_TRACK == TRUE)
    uint8_t  plane, SearchIdx, CellIdx;
    uint8_t* pSSRMask;
    uint8_t* pShiftRead;

    //cMediaAuFmtLong by SetupEcuAuFmt(void)//
    #if (LOADER == DISABLE)
    gVTInfo    = (VTInfo_t*)DDR_AllocBuffer("gVTInfo",    (FIO_MAX_JOB_NUM + RR_MAX_JOB) * sizeof(VTInfo_t), 8);
    #else
    gVTInfo    = (VTInfo_t*)MEM_AllocSids(                (FIO_MAX_JOB_NUM + RR_MAX_JOB) * sizeof(VTInfo_t), 8);
    #endif
    pSSRMask   = (uint8_t* )DDR_AllocBuffer("pSSRMask",   (FIO_MAX_JOB_NUM + RR_MAX_JOB) * VT_PLANE_NUM * HAU_LONGMODE_SIZE * VT_MAX_SSRMASK_CNT, 8);///reduce ddr:gNfInfo.numPlane=2
    pShiftRead = (uint8_t* )DDR_AllocBuffer("pShiftRead", (FIO_MAX_JOB_NUM + RR_MAX_JOB) * VT_PLANE_NUM * HAU_LONGMODE_SIZE * VT_CELL_NUM    , 8);///reduce ddr:gNfInfo.numPlane=2

    MEM_CLR(gVTInfo   , ALIGN_CEIL((FIO_MAX_JOB_NUM + RR_MAX_JOB) * sizeof(VTInfo_t), 8));
    MEM_CLR(pSSRMask  , ALIGN_CEIL((FIO_MAX_JOB_NUM + RR_MAX_JOB) * VT_PLANE_NUM * HAU_LONGMODE_SIZE * VT_MAX_SSRMASK_CNT, 8) );///reduce ddr:gNfInfo.numPlane=2
    MEM_CLR(pShiftRead, ALIGN_CEIL((FIO_MAX_JOB_NUM + RR_MAX_JOB) * VT_PLANE_NUM * HAU_LONGMODE_SIZE * VT_CELL_NUM, 8) );///reduce ddr:gNfInfo.numPlane=2

    for (plane = 0; plane < VT_PLANE_NUM; plane++) ///reduce ddr:gNfInfo.numPlane=2
    {
        for (idx = 0; idx < (FIO_MAX_JOB_NUM + RR_MAX_JOB); idx++)
        {
            gVTInfo[idx].fid              = idx;
            gVTInfo[idx].ssrMask[plane]   = &pSSRMask[(idx + plane * (FIO_MAX_JOB_NUM + RR_MAX_JOB)) * HAU_LONGMODE_SIZE * VT_MAX_SSRMASK_CNT];
            gVTInfo[idx].shiftRead[plane] = &pShiftRead[(idx + plane * (FIO_MAX_JOB_NUM + RR_MAX_JOB)) * HAU_LONGMODE_SIZE * VT_CELL_NUM];
            for(SearchIdx=0;SearchIdx<(VT_ValleySearch_MaxCnt+1);SearchIdx++)
            {
                gVTInfo[idx].SearchDir[VT_VALLEY_0][SearchIdx] = VT_MOVE_INITAL;
                gVTInfo[idx].SearchDir[VT_VALLEY_1][SearchIdx] = VT_MOVE_INITAL;
                gVTInfo[idx].SearchDir[VT_VALLEY_2][SearchIdx] = VT_MOVE_INITAL;
            }
            for(SearchIdx=0;SearchIdx<VT_ValleySearch_Idx;SearchIdx++)
            {
                for(CellIdx=0;CellIdx<VT_DELTA_NUM;CellIdx++)
                {
                    gVTInfo[idx].deltaVal[VT_VALLEY_0][SearchIdx][CellIdx] = 0x7fffffff;
                    gVTInfo[idx].deltaVal[VT_VALLEY_1][SearchIdx][CellIdx] = 0x7fffffff;
                    gVTInfo[idx].deltaVal[VT_VALLEY_2][SearchIdx][CellIdx] = 0x7fffffff;
                }
            }
        }
    }
    gWorkBuf    = (uint32_t *) DDR_AllocBuffer("gWorkBuf", HAU_LONGMODE_SIZE, 8);
    gInversMask = (uint32_t *) DDR_AllocBuffer("gInversMask", HAU_LONGMODE_SIZE, 8);
    MEM_CLR((void *)gWorkBuf,    ALIGN_CEIL(HAU_LONGMODE_SIZE, 8));
    MEM_CLR((void *)gInversMask, ALIGN_CEIL(HAU_LONGMODE_SIZE, 8));

    MEM_SET(gInversMask, BYTE_MASK, HAU_LONGMODE_SIZE);
    #endif

    #if (RR_SOFT_DECODE == TRUE)
    gHsbUsed       = FALSE;
    gDeepRetryUsed = FALSE;
    gDeepRetryFid  = U16_MAX;
    gDecodeDone    = FALSE;
    gDecodeFail    = FALSE;
    gDeepRetryNum  = 0;
    gFSbDecodeBuf   = (uint32_t *) DDR_AllocBuffer("SB DECODE BUFFER", NAND_PAGE_SIZE, 8);
    gHSbDecodeBuf  = (uint32_t *) DDR_AllocBuffer("HSB DECODE BUFFER", NAND_PAGE_SIZE, 8);
    MEM_CLR(gFSbDecodeBuf, ALIGN_CEIL(NAND_PAGE_SIZE, 8));
    MEM_CLR(gHSbDecodeBuf, ALIGN_CEIL(NAND_PAGE_SIZE, 8));
    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
    MEM_CLR(gFsbLlrUsed, sizeof(uint32_t) * BE_CPU_NUM);
    gFsbLlrCnt     = 0;
    gFsbLlrHeadIdx = 0;
    gFsbLlrTailIdx = 0;
    gFsbLlrProc    = FALSE;
    #endif
    #endif

    D_PRINTF("RR JOB ALLOCATE DONE\n");

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Read retry entrance point
**/
//-----------------------------------------------------------------------------
void AplReadRetry_Entrance(void)
{
    FioJob_t*  pRRJob;
    RRStatus_t ret;

    pRRJob = AplReadRetry_PopJob(RR_JOB_POOL_BUSY);

    if ((pRRJob->reqHdr.op < cReqMediaRetryNoBackupStart) || (pRRJob->reqHdr.op > cReqMediaRetryNoBackupEnd))
    {
        if (pRRJob->sq.flag & FIO_F_NO_RR)
        {
            Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] NoRR Flag:0x%4x\n", HalCpu_GetCoreId(), pRRJob->fid, pRRJob->sq.flag));
            MEM_CLR(pRRJob->pRRData, sizeof(FioRRData_t));
            Fio_PushJob(FIO_JOB_POOL_DONE, pRRJob);
            return;
        }

        if ((pRRJob->reqHdr.status & FIO_S_BLANK_ERR) && (!RR_RAID_JOB(pRRJob)))
        {
            Debug_Log(cLogMedia, cLogDebug, ("[R] FID%1d[%3d] NoRR Empty St:0x%4x EM0x%2x\n", HalCpu_GetCoreId(), pRRJob->fid, pRRJob->reqHdr.status, pRRJob->pRRData->errMap[0]));
            MEM_CLR(pRRJob->pRRData, sizeof(FioRRData_t));
            Fio_PushJob(FIO_JOB_POOL_DONE, pRRJob);
            #if ((MEDIA_TRACELOG) && (WORKLOADLOG_ENABLE) && (LOADER == DISABLE))
            {
                if (pRRJob->sq.flag & FIO_F_NO_TRACELOG)
                {
                    Debug_Log(cLogMedia, cLogDebug, ("[R] FID%1d[%3d] NoRR NO Record Tracelog OP:0x%4x CSS:0x%4x\n", HalCpu_GetCoreId(), pRRJob->fid, pRRJob->reqHdr.op, pRRJob->sq.css));
                }
                else
                    ReadRetry_TraceLogRecordReadUncError(pRRJob);
            }
            #endif
            return;
        }

        pRRInfo->rrState[pRRJob->fid] = RR_STATE_BACKUP;
    }

    do
    {
        // D_PRINTF("RR%d[%d] ST%d EM:0x%2x SI:%d EI:%d RC:%d OP:%d rrFG|%x\n",
        //          HalCpu_GetCoreId(), pRRJob->fid, pRRInfo->rrState[pRRJob->fid],
        //          pRRJob->pRRData->errMap[0], pRRInfo->scanPaaSIdx[pRRJob->fid], pRRInfo->scanPaaEIdx[pRRJob->fid],
        //          pRRInfo->rrCount[pRRJob->fid], pRRJob->reqHdr.op, pRRInfo->rrFlag[pRRJob->fid]);

        ret = gCbfReadRetryState[pRRInfo->rrState[pRRJob->fid]](pRRJob);

        if (ret != RR_RET_CONTINUE)
        {
            if (ret == RR_RET_POSTPONE)
            {
                AplReadRetry_PushJob(RR_JOB_POOL_BUSY, pRRJob, RR_JOB_POS_TAIL);
            }
            else if (ret == RR_RET_HALT)
            {
                AplReadRetry_PushJob(RR_JOB_POOL_BUSY, pRRJob, RR_JOB_POS_HEAD);
            }

            //uint16_t   pool;
            //for (pool = FIO_JOB_POOL_FREE; pool < FIO_JOB_POOL_COUNT; pool++)
            //    D_PRINTF("FP[%d]:%d ",pool,gFioJobInfo->jobCnt[pool]);//Fio_DumpJobInfo(0)
            //for (pool = RR_JOB_POOL_FREE; pool < RR_JOB_POOL_COUNT; pool++)
            //    D_PRINTF("RP[%d]:%d ",pool,pRRInfo->jobCnt[pool]);    //AplReadRetry_DumpInfo(0)
            //D_PRINTF("\n");

            break;
        }
    } while (TRUE);
}

//-----------------------------------------------------------------------------
/**
    Read retry restore
**/
//-----------------------------------------------------------------------------
void AplReadRetry_RestoreJob(FioJob_t* pJob)
{
    ReadRetry_Restore(pJob);
}

//-----------------------------------------------------------------------------
/**
    Pop a read retry job from specificed pool

    @param[in]  pool

    @return read retry job
**/
//-----------------------------------------------------------------------------
FioJob_t* AplReadRetry_PopJob(RRPool_t pool)
{
    FioJob_t* pJob;

    pJob = pRRInfo->head[pool];

    if (gRRJobCnt[pool] == 0)
    {
        Debug_Log(cLogMedia, cLogInfo, ("RR_PopJob Error gRRJobCnt[%d]:%d\n", pool, gRRJobCnt[pool]));
        #if (MEDIA_TRACELOG == TRUE)
        Media_TraceLogRecordReadUnexpectedError(pJob, NULL, 0x80);
        #endif
        #if (MEDIA_BYPASS_ASSERT==TRUE)
        pJob->reqHdr.status |= FIO_S_ASSERT_ERR;
        #else
        ASSERT(0);
        #endif
    }

    if (pJob == pRRInfo->tail[pool])
    {
        pRRInfo->head[pool] = pRRInfo->tail[pool] = NULL;
    }
    else
    {
        pRRInfo->head[pool] = pJob->next;
        pJob->next->prev   = NULL;
    }

    pJob->next = pJob->prev = NULL;

    pRRInfo->jobCnt[pool]--;
    gRRJobCnt[pool]--;//for Media_ServiceLoop faster//

    return pJob;
}

//-----------------------------------------------------------------------------
/**
    Push a read retry job into specified pool

    @param[in]  pool
    @param[in]  pJob
    @param[in]  dir     direction (RR_JOB_POS_HEAD/RR_JOB_POS_TAIL)
**/
//-----------------------------------------------------------------------------
void AplReadRetry_PushJob(RRPool_t pool, FioJob_t* pJob, uint32_t dir)
{
    if(gRRJobCnt[pool] >= (FIO_MAX_JOB_NUM + RR_MAX_JOB))
    {
        Debug_Log(cLogMedia, cLogInfo, ("RR_PushJob Error gRRJobCnt[%d]:%d\n", pool,gRRJobCnt[pool]) );
        #if (MEDIA_TRACELOG == TRUE)
        Media_TraceLogRecordReadUnexpectedError(pJob, NULL, 0x81);
        #endif
        #if (MEDIA_BYPASS_ASSERT==TRUE)
        pJob->reqHdr.status |= FIO_S_ASSERT_ERR;
        #else
        ASSERT(0);
        #endif
    }

    if (dir == RR_JOB_POS_TAIL)
    {
        if (pRRInfo->tail[pool] == NULL)
        {
            pRRInfo->head[pool] = pRRInfo->tail[pool] = pJob;
        }
        else
        {
            pRRInfo->tail[pool]->next = pJob;
            pJob->prev               = pRRInfo->tail[pool];
            pRRInfo->tail[pool]       = pJob;
        }
    }
    else
    {
        if (pRRInfo->head[pool] == NULL)
        {
            pRRInfo->head[pool] = pRRInfo->tail[pool] = pJob;
        }
        else
        {
            pRRInfo->head[pool]->prev = pJob;
            pJob->next               = pRRInfo->head[pool];
            pRRInfo->head[pool]       = pJob;
        }
    }

    pRRInfo->jobCnt[pool]++;
    gRRJobCnt[pool]++;//for Media_ServiceLoop faster//
}

//-----------------------------------------------------------------------------
/**
    Dump ReadRetry information
**/
//-----------------------------------------------------------------------------
DRAM_CODE void AplReadRetry_DumpInfo(uint32_t level, uint32_t rrCnt)
{
    RRPool_t  pool;
    FioJob_t* pJob;
    FioJob_t* pErrJob;
    uint16_t  rrFid0Base;
    uint32_t  idx,die;

    D_PRINTF("[RR Info] level:0x%2x\n",level);

    #if (LOADER  == DISABLE)
    D_PRINTF("[SMART] SMART_NAND_ECC_DETECT_CNT |%4x%x\n", U64_TO_U32_H(((uint64_t)SMART_NAND_ECC_DETECT_CNT)), U64_TO_U32_L(((uint64_t)SMART_NAND_ECC_DETECT_CNT)));
    D_PRINTF("[SMART] SMART_NAND_ECC_CORRECT_CNT|%4x%x\n", U64_TO_U32_H(((uint64_t)SMART_NAND_ECC_CORRECT_CNT)), U64_TO_U32_L(((uint64_t)SMART_NAND_ECC_CORRECT_CNT)));
    #endif

    if (level == 0x1)
    {
        for (pool = RR_JOB_POOL_FREE; pool < RR_JOB_POOL_COUNT; pool++)
        {
            D_PRINTF("Pool(%d) Cnt:%d\n", pool, pRRInfo->jobCnt[pool]);

            if (level)
            {
                pJob = pRRInfo->head[pool];

                for (idx = 0; idx < pRRInfo->jobCnt[pool]; idx++)
                {
                    D_PRINTF(" %3d: F[%3d] S[%x] CSS%2d R/S/F[%2d.%x.%x]  SI/EI[%3d.%3d] OP:%d die|%d AUF|%d EBMP|%x VTInfofid[%d] ",
                             idx, pJob->fid, pJob->reqHdr.status, pJob->sq.css,
                             pRRInfo->rrCount[pJob->fid], pRRInfo->rrState[pJob->fid], pRRInfo->rrFlag[pJob->fid],
                             pRRInfo->scanPaaSIdx[pJob->fid],pRRInfo->scanPaaEIdx[pJob->fid],
                             pJob->reqHdr.op, pJob->reqHdr.die, pJob->reqHdr.auFmt,
                             pJob->pRRData->errMap[0],
                             pJob->pRRData->VTInfofid);
                    #if (RAID_FEATURE_ENABLE)
                    D_PRINTF("RAID[%d.%d]", pJob->sq.raidCmd, pJob->sq.raidGroup);
                    #endif
                    D_PRINTF("\n");

                    pJob = pJob->next;
                }
            }
        }
    }

    if (level == 0xA)
    {
        D_PRINTF("Dump All RRJob:\n");
        for (idx = 0; idx < RR_MAX_JOB; idx++)
        {
            pJob = &pRRJobBuf[idx];
            {
                D_PRINTF(" %3d: F[%3d] S[%x] CSS%2d R/S/F[%2d.%x.%x]  SI/EI[%3d.%3d] OP:%d die|%d AUF|%d EBMP|%x VTInfofid[%d] ",
                         idx, pJob->fid, pJob->reqHdr.status, pJob->sq.css,
                         pRRInfo->rrCount[pJob->fid], pRRInfo->rrState[pJob->fid], pRRInfo->rrFlag[pJob->fid],
                         pRRInfo->scanPaaSIdx[pJob->fid],pRRInfo->scanPaaEIdx[pJob->fid],
                         pJob->reqHdr.op, pJob->reqHdr.die, pJob->reqHdr.auFmt,
                         pJob->pRRData->errMap[0],
                         pJob->pRRData->VTInfofid);
                #if (RAID_FEATURE_ENABLE)
                D_PRINTF("RAID[%d.%d]", pJob->sq.raidCmd, pJob->sq.raidGroup);
                #endif
                D_PRINTF("\n");
            }
        }
    }

    #if (MEDIA_ERROR_INJECTION_READ_ENABLE == TRUE)
    if (level == 0xE)
    {
        smEJRrCnt = rrCnt;
    }
    #endif
}

//-----------------------------------------------------------------------------
/**
    Backup error job information and turn error job into read retry job

    @param[in]  RRJob

    @return RRStatus_t
**/
//-----------------------------------------------------------------------------
static RRStatus_t ReadRetry_Backup(FioJob_t* pRRJob)
{
    #if (LOADER == DISABLE)
    uint8_t   ECIdx = 0;

    if (RR_SLC_JOB(pRRJob))
    {
        pRRJob->pRRData->PE3kIdx=0;//SLC not using PE
    }
    else
    {
        ECIdx = SRU_NODE_EC(M_PAA_TO_BLOCK(pRRJob->sq.paaAddr))>>10;
        if     (ECIdx<3)   pRRJob->pRRData->PE3kIdx=0;
        else if(ECIdx<7)   pRRJob->pRRData->PE3kIdx=1;
        else if(ECIdx<10)  pRRJob->pRRData->PE3kIdx=MAX_PE_IDX-1;
        else               pRRJob->pRRData->PE3kIdx=MAX_PE_IDX-1;
    }
    #else
    pRRJob->pRRData->PE3kIdx = 0;
    #endif

    MEM_CLR(&pRRInfo->backup[pRRJob->fid], sizeof(RRBackup_t));

    pRRInfo->backup[pRRJob->fid].readFlowCtrl         = pRRJob->reqHdr.readFlowCtrl;
    pRRInfo->backup[pRRJob->fid].hostCmdIndex         = pRRJob->sq.cmdIdx; //hwll
    pRRInfo->backup[pRRJob->fid].bufAddr              = pRRJob->sq.bufAddr;//fwll
    pRRInfo->backup[pRRJob->fid].cmd                  = pRRJob->reqHdr.op;
    pRRInfo->backup[pRRJob->fid].rrCnt                = 0;
    pRRInfo->backup[pRRJob->fid].plane                = 1;///MediaBuildReadReq() pFclCmd->pMediaCtx->planeCount=1///
    pRRInfo->backup[pRRJob->fid].auFmt                = pRRJob->reqHdr.auFmt;

    // rr job need to use cmd plane //
    pRRJob->reqHdr.op                 = cReqMediaReadRetry;
    pRRJob->pRRData->planeCnt         = FIO_CMD_1PLANE;
    pRRJob->pRRData->VTInfofid        = pRRJob->fid; ///pVTJob[256~268] use gVTInfo[0~255]///

    #if (RR_HISTORY == TRUE)
    pRRInfo->backup[pRRJob->fid].historyIdx = smHistoryIdx[RR_GET_HISTORY_IDX(pRRJob)];
    pRRInfo->rrCount[pRRJob->fid]           = smHistoryIdx[RR_GET_HISTORY_IDX(pRRJob)];
    #else
    pRRInfo->backup[pRRJob->fid].historyIdx = 0;
    pRRInfo->rrCount[pRRJob->fid]           = 0;
    #endif

    pRRInfo->scanPaaSIdx[pRRJob->fid] = 0;
    pRRInfo->scanPaaEIdx[pRRJob->fid] = NAND_AUS_PER_PAGE-1; //pRRJob->sq.paaCnt-1; sq.paaCnt depend on fio bs///limit as 1plane page read///

    pRRInfo->rrState[pRRJob->fid]     = RR_STATE_CREATE;

    #if (RR_SLC_SHIFT_RD==FALSE)
    if(RR_SLC_JOB(pRRJob))
    {
        pRRInfo->rrState[pRRJob->fid] = RR_STATE_RELEASE;
        pRRInfo->rrCount[pRRJob->fid] = MAX_1BRETRY_COUNT_SLC;
    }
    #endif

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    if (RR_RAID_JOB(pRRJob))
    {
        pRRJob->reqHdr.op             = cReqMediaRaidRetry;
        pRRJob->sq.flag              |= FIO_F_NO_VTH_TRACK;
        pRRInfo->rrFlag[pRRJob->fid] |= RR_F_XOR_RETRY;
        if (pRRJob->reqHdr.status&FIO_S_BLANK_ERR)
        {   /// Empty do RAID_STATE_RELEASE_REQ then RR_STATE_RESTORE
            pRRInfo->rrState[pRRJob->fid] = RAID_STATE_RELEASE_REQ;
        }
        else
        {   /// Data do RAID_STATE_XORWRITE_REQ in RR_STATE_RELEASE
            pRRInfo->rrState[pRRJob->fid] = RR_STATE_RELEASE;
        }
    }
    #endif

    return RR_RET_CONTINUE;
}

//-----------------------------------------------------------------------------
/**
    Generate read retry job

    @param[in]  RRJob

    @return RRStatus_t
**/
//-----------------------------------------------------------------------------
static RRStatus_t ReadRetry_Create(FioJob_t* pRRJob)
{
    uint16_t uncCnt = 0;

    // Let Skip As default
    MEM_SET(gFastVthBuf, BYTE_MASK, NAND_AUS_PER_PAGE * sizeof(Pma_t));//use pRRJob->sq.paaCnt may smaller 4
    //-----------------------------------------------------------------------------
    uncCnt = ReadRetry_SelectPma(pRRJob);

    gFastVthBuf[pRRInfo->scanPaaEIdx[pRRJob->fid]].rr.skip |= RR_PMA_CTL_LAST;

    if (uncCnt)
    {
        MEM_COPY(pRRJob->pRRData->vth, gFastVthBuf, NAND_AUS_PER_PAGE * sizeof(Pma_t));//use pRRJob->sq.paaCnt may smaller 4
        if (pRRInfo->rrCount[pRRJob->fid] == (RR_SLC_JOB(pRRJob) ? (MAX_1BRETRY_COUNT_SLC) :
                                                                   (MAX_1BRETRY_COUNT)) )
        {
            #if (RR_VTH_TRACK == TRUE)
            pRRJob->reqHdr.op = cReqMediaReadRetryVthTrack;
            #endif
        }
        else if (pRRInfo->rrCount[pRRJob->fid] == (RR_SLC_JOB(pRRJob) ? (MAX_1BRETRY_COUNT_SLC + MAX_VTH_TRACKING_COUNT_SLC) :
                                                                        (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT)) )
        {
            #if (RR_SOFT_DECODE == TRUE)
            pRRJob->reqHdr.op = cReqMediaHSBReadRetry;
            #endif
        }
        else if (pRRInfo->rrCount[pRRJob->fid] == (RR_SLC_JOB(pRRJob) ? (MAX_1BRETRY_COUNT_SLC + MAX_VTH_TRACKING_COUNT_SLC + HSB_2BRETRY_SOFT_COUNT_SLC) :
                                                                        (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT + HSB_2BRETRY_SOFT_COUNT)) )
        {
            #if (RR_SOFT_DECODE == TRUE)
            pRRJob->reqHdr.op = cReqMediaFSBReadRetry;
            #endif
        }
        else if (pRRInfo->rrCount[pRRJob->fid] == (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT + HSB_2BRETRY_SOFT_COUNT + FSB_WODLA_SOFT_COUNT))
        {
            /// Only TLC will has this case
            #if (RR_SOFT_DECODE == TRUE)
            if (!RR_SLC_JOB(pRRJob))
            {
                pRRJob->reqHdr.op = cReqMediaFSBReadRetry;
            }
            #endif
        }

        FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pRRJob); // media service loop issue RRJob

        #if (RR_HISTORY_INDEX_BACK == TRUE)
        ReadRetry_IndexBack(pRRJob);
        #else
        pRRInfo->rrCount[pRRJob->fid]++;
        #endif

        pRRJob->reqHdr.status &= (~FIO_ERR_RETRY_MASK);
        pRRJob->error         = 0;
        pRRInfo->rrState[pRRJob->fid] = RR_STATE_RELEASE;
        //if (pRRJob->sq.flag & FIO_F_AUX) Media_WaitComplete();
    }
    else
    {
        // Something wrong with ErroJob, didn't find any error bitmap for first RRJob creation
        if (pRRJob->reqHdr.status & FIO_S_BLANK_ERR) // Temp solution
        {
            D_PRINTF("RR_Create%d[%d] Empty do Retry\n", HalCpu_GetCoreId(), pRRJob->fid);
        }
        else
        {
            D_PRINTF("RR_Create%d[%d] Error CMD|%d CSS:%d\n", HalCpu_GetCoreId(), pRRJob->fid, pRRInfo->backup[pRRJob->fid].cmd, pRRJob->sq.css);
            #if (MEDIA_TRACELOG == TRUE)
            Media_TraceLogRecordReadUnexpectedError(pRRJob, NULL, 0x82);
            #endif
            #if (MEDIA_BYPASS_ASSERT==TRUE)
            pRRJob->reqHdr.status |= FIO_S_ASSERT_ERR;
            #else
            ASSERT(0);
            #endif
        }
        pRRInfo->scanPaaEIdx[pRRJob->fid] = pRRJob->sq.paaCnt - 1;
        pRRInfo->rrState[pRRJob->fid] = RR_STATE_RESTORE;

        return RR_RET_CONTINUE;
    }

    return RR_RET_ESCAPE;
}

//-----------------------------------------------------------------------------
/**
    Release read retry job

    @param[in]  RRJob

    @return RRStatus_t
**/
//-----------------------------------------------------------------------------
static RRStatus_t ReadRetry_Release(FioJob_t* pRRJob)
{
    uint16_t  maxRRCnt;

    #if (RR_SOFT_DECODE == TRUE)
    if (pRRJob->reqHdr.op == cReqMediaHSBReadRetry)
    {
        gHsbUsed = FALSE;
    }
    #endif

    if (pRRJob->reqHdr.status & FIO_ERR_RETRY_MASK)
    {
        uint16_t  maxRRCnt;

        #if ((NPD_FEATURE_ENABLE) && (NPD_FEATURE_PATROL_READ_ENABLE))
        if ((pRRJob->sq.flag & FIO_F_PATROL_READ) && (pRRJob->reqHdr.status & FIO_S_OVER_LMT))
        {
            PatrolRead_SetPassIdx(pRRJob);
            D_PRINTF("FID[%d]rrCount[%d]SetPassIdx[%d]\n", pRRJob->fid, pRRInfo->rrCount[pRRJob->fid], gPrIdxTable[pRRJob->fid]);
        }
        #endif

        if (RR_SLC_JOB(pRRJob))
        {   ///Slc mode
            if (pRRJob->sq.flag & FIO_F_NO_VTH_TRACK)          maxRRCnt = MAX_1BRETRY_COUNT_SLC;
            else if (pRRJob->reqHdr.status & FIO_S_BLANK_ERR)  maxRRCnt = MAX_1BRETRY_COUNT_SLC;
            else                                               maxRRCnt = (pRRJob->pRRData->maxRRCnt) ? (pRRJob->pRRData->maxRRCnt) : (RR_MAX_RETRY_COUNT_SLC);
        }
        else
        {   ///Tlc mode
            if (pRRJob->sq.flag & FIO_F_PATROL_READ)           maxRRCnt = MAX_1BRETRY_DRCYCLE_COUNT;
            else if (pRRJob->sq.flag & FIO_F_NO_VTH_TRACK)     maxRRCnt = MAX_1BRETRY_COUNT;
            else if (pRRJob->reqHdr.status & FIO_S_BLANK_ERR)  maxRRCnt = MAX_1BRETRY_COUNT;
            else                                               maxRRCnt = (pRRJob->pRRData->maxRRCnt)? (pRRJob->pRRData->maxRRCnt) : (RR_MAX_RETRY_COUNT);
        }

        // Debug_Log(cLogMedia, cLogDebug, ("FID[%d] RR_Release rrCount:%d maxRRCnt:%d Slc:%d ShiftRdCnt:%d\n", pRRJob->fid, pRRInfo->rrCount[pRRJob->fid],maxRRCnt,
        //         RR_SLC_JOB(pRRJob),(RR_SLC_JOB(pRRJob)? (MAX_1BRETRY_COUNT_SLC):(MAX_1BRETRY_COUNT))));

        if (pRRInfo->rrCount[pRRJob->fid] < maxRRCnt)
        {
            #if (RR_VTH_TRACK == TRUE)
            if (pRRInfo->rrCount[pRRJob->fid] == (RR_SLC_JOB(pRRJob) ? (MAX_1BRETRY_COUNT_SLC) :
                                                                       (MAX_1BRETRY_COUNT)) )
            {
                // Debug_Log(cLogMedia, cLogDebug, ("Change to Vth state rrCnt|%d\n", pRRInfo->rrCount[pRRJob->fid]));
                Vth_Tracking_SelectPma(pRRJob);
                gVTInfo[pRRJob->fid].trackingType = VT_TYPE_BVD;
                pRRInfo->rrState[pRRJob->fid] = VT_STATE_SSR_F;

                return RR_RET_CONTINUE;
            }
            #endif
            #if (RR_SOFT_DECODE == TRUE)
            if (pRRInfo->rrCount[pRRJob->fid] == (RR_SLC_JOB(pRRJob) ? (MAX_1BRETRY_COUNT_SLC + MAX_VTH_TRACKING_COUNT_SLC) :
                                                                       (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT)) )
            {
                // Debug_Log(cLogMedia, cLogDebug, ("Change to HSB ReadRetry state rrCnt|%d\n", pRRInfo->rrCount[pRRJob->fid]));
                pRRInfo->rrState[pRRJob->fid] = SB_STATE_HSB;

                return RR_RET_CONTINUE;
            }
            else if (pRRInfo->rrCount[pRRJob->fid] == (RR_SLC_JOB(pRRJob) ? (MAX_1BRETRY_COUNT_SLC + MAX_VTH_TRACKING_COUNT_SLC + HSB_2BRETRY_SOFT_COUNT_SLC) :
                                                                            (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT + HSB_2BRETRY_SOFT_COUNT)) )
            {
                // Debug_Log(cLogMedia, cLogDebug, ("Change to FSB ReadRetry state rrCnt|%d\n", pRRInfo->rrCount[pRRJob->fid]));
                pRRInfo->rrState[pRRJob->fid] = SB_STATE_FSB;

                return RR_RET_CONTINUE;
            }
            else if (pRRInfo->rrCount[pRRJob->fid] == (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT + HSB_2BRETRY_SOFT_COUNT + FSB_WODLA_SOFT_COUNT))
            {
                /// Only TLC will has this case
                if (!RR_SLC_JOB(pRRJob))
                {
                    // Debug_Log(cLogMedia, cLogDebug, ("Change to FSB ReadRetry state rrCnt|%d\n", pRRInfo->rrCount[pRRJob->fid]));
                    pRRInfo->rrState[pRRJob->fid] = SB_STATE_FSB;

                    return RR_RET_CONTINUE;
                }
            }
            #endif

            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
            if (RR_RAID_JOB(pRRJob))
            {   ///do RAID_STATE_XORWRITE_REQ then RR_STATE_CREATE
                pRRInfo->rrState[pRRJob->fid] = RAID_STATE_XORWRITE_REQ;
            }
            else
            #endif
            {
                pRRInfo->rrState[pRRJob->fid] = RR_STATE_CREATE;
            }

            return RR_RET_CONTINUE;
        }//if (pRRInfo->rrCount[pRRJob->fid] < maxRRCnt)

        #if ((NPD_FEATURE_ENABLE) && (NPD_FEATURE_PATROL_READ_ENABLE))
        if ((pRRJob->sq.flag & FIO_F_PATROL_READ))
        {
            PatrolRead_CheckPassIdx(gPrIdxTable[pRRJob->fid], pRRJob);
        }
        #endif

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        if (RR_RAID_JOB(pRRJob))
        {   ///do RAID_STATE_RELEASE_REQ then RR_STATE_RESTORE
            pRRInfo->rrState[pRRJob->fid] = RAID_STATE_RELEASE_REQ;
        }
        else
        #endif
        {
            pRRInfo->rrState[pRRJob->fid] = RR_STATE_RESTORE;
        }

        pRRJob->error = FIO_GET_ERR_BMP(pRRJob->pRRData, 0);  ///  Fill Wrong AU
        return RR_RET_CONTINUE;

    } //if (pRRJob->reqHdr.status & FIO_ERR_RETRY_MASK)

    #if (RR_SOFT_DECODE == TRUE)
    if (pRRJob->reqHdr.op == cReqMediaFSBReadRetry)
    {
        pRRInfo->rrState[pRRJob->fid] = SB_STATE_FSB_BIN_IDX_GEN;
        uint8_t readCnt = (RR_SLC_JOB(pRRJob)) ? MAX_DEEPRETRY_SLC_READ_NUM : MAX_DEEPRETRY_READ_NUM;

        if (gDeepRetryNum < (readCnt - 1))
        {
            if (pRRInfo->rrCount[pRRJob->fid] == (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT + MAX_2BRETRY_SOFT_COUNT))
            {
                /// Only TLC will has this case
                pRRInfo->rrCount[pRRJob->fid] = (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT + HSB_2BRETRY_SOFT_COUNT + FSB_WODLA_SOFT_COUNT);
            }
            else
            {
                pRRInfo->rrCount[pRRJob->fid] = (RR_SLC_JOB(pRRJob) ? (MAX_1BRETRY_COUNT_SLC + MAX_VTH_TRACKING_COUNT_SLC + HSB_2BRETRY_SOFT_COUNT_SLC) :
                                                                      (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT + HSB_2BRETRY_SOFT_COUNT) );
            }
            FIO_SET_ERR_BMP(pRRJob->pRRData, pRRInfo->scanPaaSIdx[pRRJob->fid]);
        }

        return RR_RET_CONTINUE;
    }
    else if (pRRJob->reqHdr.op == cReqMediaHSBReadRetry)
    {
        /// NOTE: With AUX case, FW need to set MMH to 0, so FW need to copy AUX data from backup buffer to aux buffer
        if (pRRJob->sq.flag & FIO_F_AUX)
        {
            uint32_t* pAuxBuf = (uint32_t*)pRRJob->sq.auxAddr;
            uint32_t  bufferSour = ((uint32_t)pRRJob->sq.bufAddr) << 2;
            uint32_t  auxSour    = ((uint32_t)pRRJob->sq.bufAddr) << 2;
            uint32_t  bufferDest = ((uint32_t)pRRInfo->backup[pRRJob->fid].bufAddr) << 2;
            uint32_t  auSize     = gFcl.flcEcuAuFmtInfo[pRRJob->reqHdr.auFmt].ecuFmtHlbuSize;
            uint8_t   offset     = pRRInfo->scanPaaSIdx[pRRJob->fid] - ((pRRJob->sq.flag & FIO_F_SLC) ? 0 : M_PAA_TO_FRAG(pRRJob->sq.paaAddr));

            pAuxBuf    += (offset * 2);
            auxSour    += ((auSize + 8) * offset);
            MEM_COPY(pAuxBuf, (uint32_t*) auxSour, 8);

            bufferSour += (((auSize + 8) * offset) + 8);
            bufferDest += (auSize * offset);

            // Debug_Log(cLogMedia, cLogInfo, ("[HSB_COPY] FID|%d.AUINFO|%d.%d.%d.AUXBUFF|%x.%x.%x.Val|%x.%x\n",
            //                                 pRRJob->fid, pRRInfo->scanPaaSIdx[pRRJob->fid], M_PAA_TO_FRAG(pRRJob->sq.paaAddr), auSize,
            //                                 pRRJob->sq.auxAddr, pAuxBuf, auxSour, pAuxBuf[0], pAuxBuf[1]));

            MEM_COPY((uint32_t *)bufferDest, (uint32_t *)bufferSour, auSize);
            pRRJob->sq.bufAddr = pRRInfo->backup[pRRJob->fid].bufAddr;
        }
    }

    if (FIO_GET_ERR_BMP(pRRJob->pRRData, 0))
    {
        if (pRRInfo->rrCount[pRRJob->fid] > pRRInfo->backup[pRRJob->fid].rrCnt)
            pRRInfo->backup[pRRJob->fid].rrCnt = pRRInfo->rrCount[pRRJob->fid];

        for (uint8_t pmaIdx = (pRRInfo->scanPaaSIdx[pRRJob->fid] + 1); pmaIdx < NAND_AUS_PER_PAGE; pmaIdx++)
        {   ///search next err Au
            if (FIO_CHK_ERR_BMP(pRRJob->pRRData, pmaIdx))
            {
                pRRInfo->scanPaaSIdx[pRRJob->fid] = pmaIdx;
                pRRInfo->scanPaaEIdx[pRRJob->fid] = NAND_AUS_PER_PAGE - 1;
                break;
            }
        }

        if (pRRInfo->rrCount[pRRJob->fid] > (RR_SLC_JOB(pRRJob) ? (MAX_1BRETRY_COUNT_SLC + MAX_VTH_TRACKING_COUNT_SLC) :
                                                                  (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT)) )
        {   ///cReqMediaHSBReadRetry cReqMediaFSBReadRetry
            pRRInfo->rrCount[pRRJob->fid] = (RR_SLC_JOB(pRRJob) ? (MAX_1BRETRY_COUNT_SLC + MAX_VTH_TRACKING_COUNT_SLC) :
                                                                  (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT) );
            pRRInfo->rrState[pRRJob->fid] = SB_STATE_HSB;
        }
        else
        {   ///cReqMediaReadRetry cReqMediaReadRetryVthTrack
            Debug_Log(cLogMedia, cLogInfo, ("RR_Release%d[%d] JOB status&errMap not macth Jop:%d rrCnt:%d\n",
                      HalCpu_GetCoreId(),pRRJob->fid,pRRJob->reqHdr.op,pRRInfo->rrCount[pRRJob->fid]));
            #if (MEDIA_TRACELOG == TRUE)
            Media_TraceLogRecordReadUnexpectedError(pRRJob, NULL, 0x83);
            #endif
            #if (MEDIA_BYPASS_ASSERT==TRUE)
            pRRJob->reqHdr.status |= FIO_S_ASSERT_ERR;
            #else
            ASSERT(0);
            #endif
        }

        pRRJob->reqHdr.auFmt = pRRInfo->backup[pRRJob->fid].auFmt;

        return RR_RET_CONTINUE;
    }
    #endif

    pRRInfo->rrState[pRRJob->fid] = RR_STATE_RESTORE;
    return RR_RET_CONTINUE;
}

//-----------------------------------------------------------------------------
/**
    Release read retry job

    @param[in]  RRJob

    @return RRStatus_t
**/
//-----------------------------------------------------------------------------
static RRStatus_t ReadRetry_Restore(FioJob_t* pRRJob)
{
    pRRJob->reqHdr.op         = pRRInfo->backup[pRRJob->fid].cmd;
    pRRJob->reqHdr.auFmt      = pRRInfo->backup[pRRJob->fid].auFmt;
    pRRJob->sq.bufAddr        = pRRInfo->backup[pRRJob->fid].bufAddr;
    pRRJob->pRRData->planeCnt = pRRInfo->backup[pRRJob->fid].plane;
    pRRJob->pRRData->maxRRCnt = pRRInfo->rrCount[pRRJob->fid];

    ///need to clear the information in Pass/Fail table
    #if ((NPD_FEATURE_ENABLE) && (NPD_FEATURE_PATROL_READ_ENABLE))
    if ((pRRJob->sq.flag & FIO_F_PATROL_READ))
    {
        MEM_CLR(&gPrIdxTable[pRRJob->fid], sizeof(uint8_t));
        // D_PRINTF("*** CLR FID[%d]TableInfo[0x%x]***\n", pRRJob->fid, gPrIdxTable[pRRJob->fid]);
    }
    #endif

    ///need to record max RRC since RR job will be re-created
    if (pRRInfo->backup[pRRJob->fid].rrCnt > pRRInfo->rrCount[pRRJob->fid])
        pRRInfo->rrCount[pRRJob->fid] = pRRInfo->backup[pRRJob->fid].rrCnt;

    ///record rr info
    ReadRetry_Record(pRRJob);
    pRRJob->pRRData->maxRRCnt = pRRInfo->backup[pRRJob->fid].rrCnt; //pRRInfo->backup[pRRJob->fid].rrCnt=0//

    ///inital pRRInfo
    pRRInfo->scanPaaSIdx[pRRJob->fid] = 0;
    pRRInfo->scanPaaEIdx[pRRJob->fid] = 0;
    pRRInfo->rrState[pRRJob->fid]     = 0;
    pRRInfo->rrCount[pRRJob->fid]     = 0;
    pRRInfo->rrFlag[pRRJob->fid]      = 0;
    MEM_CLR(&pRRInfo->backup[pRRJob->fid], sizeof(RRBackup_t));
    MEM_CLR(pRRJob->pRRData,sizeof(FioRRData_t));

    #if (RR_VTH_TRACK == TRUE)
    ///inital VTInfo
    uint8_t   SearchIdx, CellIdx;
    VTInfo_t* pVTInfo = &gVTInfo[pRRJob->fid];

    pVTInfo->SearchCnt = 0;
    pVTInfo->ExtDR     = 0;
    for(SearchIdx=0;SearchIdx<(VT_ValleySearch_MaxCnt+1);SearchIdx++)
    {
        pVTInfo->SearchDir[VT_VALLEY_0][SearchIdx] = VT_MOVE_INITAL;
        pVTInfo->SearchDir[VT_VALLEY_1][SearchIdx] = VT_MOVE_INITAL;
        pVTInfo->SearchDir[VT_VALLEY_2][SearchIdx] = VT_MOVE_INITAL;
    }
    for(SearchIdx=0;SearchIdx<VT_ValleySearch_Idx;SearchIdx++)
    {
        for(CellIdx=0;CellIdx<VT_DELTA_NUM;CellIdx++)
        {
            pVTInfo->deltaVal[VT_VALLEY_0][SearchIdx][CellIdx] = 0x7fffffff;
            pVTInfo->deltaVal[VT_VALLEY_1][SearchIdx][CellIdx] = 0x7fffffff;
            pVTInfo->deltaVal[VT_VALLEY_2][SearchIdx][CellIdx] = 0x7fffffff;
        }
    }
    //D_PRINTF("RR Restore FID%d SC%d\n",pRRJob->fid,pVTInfo->SearchCnt);
    #endif

    if (pRRJob->fid < FIO_MAX_JOB_NUM)
    {
        Fio_PushJob(FIO_JOB_POOL_DONE, pRRJob);
    }
    else
    {
        Debug_Log(cLogMedia, cLogInfo, ("ReadRetry_Restore Error job fid:%d\n",HalCpu_GetCoreId(),pRRJob->fid));
    }

    return RR_RET_ESCAPE;
}

//-----------------------------------------------------------------------------
/**
    Retry select pma

    @param[in]  RRJob

    @return read retry pma cnt
**/
//-----------------------------------------------------------------------------
static uint16_t ReadRetry_SelectPma(FioJob_t* pRRJob)
{
    uint16_t pmaIdx     = 0;
    uint16_t currSsdIdx = 0;
    uint16_t tailSsdIdx = 0;
    uint16_t uncCnt     = 0;
    uint16_t endIdx     = pRRInfo->scanPaaEIdx[pRRJob->fid];
    uint16_t maxPaaCnt  = 0;

    if (RR_SLC_JOB(pRRJob))
    {   ///Slc mode
        maxPaaCnt = (pRRInfo->rrCount[pRRJob->fid]<(RR_MAX_RETRY_COUNT_SLC - MAX_2BRETRY_SOFT_COUNT_SLC))? RR_MAX_PMA_PER_JOB_1BitR : RR_MAX_PMA_PER_JOB_2BitR;
    }
    else
    {   ///Tlc mode
        maxPaaCnt = (pRRInfo->rrCount[pRRJob->fid]<(RR_MAX_RETRY_COUNT - MAX_2BRETRY_SOFT_COUNT))? RR_MAX_PMA_PER_JOB_1BitR : RR_MAX_PMA_PER_JOB_2BitR;
    }
    gFastVthBuf[0].rr.dbgFlag = 0;  //avoid RR TrkDone enter Busytime handler

    //-----------------------------------------------------------------------------
    for (pmaIdx = pRRInfo->scanPaaSIdx[pRRJob->fid]; pmaIdx <= endIdx; pmaIdx++)
    {
        if (FIO_CHK_ERR_BMP(pRRJob->pRRData, pmaIdx))
        {
            if (uncCnt >= maxPaaCnt) break;

            gFastVthBuf[pmaIdx].rr.voltage = pRRInfo->rrCount[pRRJob->fid]; ///As pRRJob->vth[pmaIdx].rr.voltage
            gFastVthBuf[pmaIdx].rr.srcIdx  = pmaIdx;
            gFastVthBuf[pmaIdx].rr.skip    = FALSE;
            gFastVthBuf[pmaIdx].rr.raid    = FALSE;
            FIO_CLR_ERR_BMP(pRRJob->pRRData, pmaIdx);
            uncCnt++;

            if(uncCnt == 1) pRRInfo->scanPaaSIdx[pRRJob->fid]=pmaIdx;
            pRRInfo->scanPaaEIdx[pRRJob->fid] = pmaIdx;
        }
    }

    return uncCnt;
}

//-----------------------------------------------------------------------------
/**
    Retry record result

    @param[in]  RRJob
**/
//-----------------------------------------------------------------------------
static void ReadRetry_Record(FioJob_t* pRRJob)
{
    uint8_t opCode = pRRJob->reqHdr.op;

    if (pRRJob->reqHdr.status & FIO_ERR_RETRY_MASK)
    {   ///read retry fail
        #if (NPD_FEATURE_PATROL_READ_ENABLE)
        if ((pRRJob->sq.flag & FIO_F_PATROL_READ) && ((pRRJob->reqHdr.status & FIO_S_BLANK_ERR) == 0))
        {
            #if (RR_HISTORY)
            smHistoryIdx[RR_GET_HISTORY_IDX(pRRJob)] = MAX_1BRETRY_DRCYCLE_COUNT - 1;
            Debug_Log(cLogMedia, cLogInfo, ("[RR] Record: Fail FID|%d.HisIdx|%d.HisV|%d.ST|%d\n",  pRRJob->fid, RR_GET_HISTORY_IDX(pRRJob), smHistoryIdx[RR_GET_HISTORY_IDX(pRRJob)], pRRJob->reqHdr.status));
            #endif
        }
        #endif

        #if (NPD_FEATURE_REFRESH_CRITERIA_ENABLE)
        if (opCode == cReqMediaRead)
        {
            // NOTE If host read retry fail, clear refresh flag (include FIO_F_RF_READ_DISTURB), and clear weak block Bmp
            pRRJob->sq.flag &= ~FIO_F_REFRESH;
            for (uint8_t pl = 0; pl < NAND_PLANES; pl++)
            {
                Npd_ClearBlockBmp(cNpdBlkBmpType_Weak, ((NpdPga_t)NPD_PGA_GET_ADDRESS(0, M_PAA_TO_BLOCK(pRRJob->sq.paaAddr), pRRJob->reqHdr.die, pl)));
            }
        }
        else if (opCode >= cReqMediaNpdPatrolRead && opCode < cReqMediaNpdTypeReadEnd)
        {
            if (!(pRRJob->reqHdr.status & FIO_S_BLANK_ERR))
            {
                pRRJob->sq.flag |= FIO_F_RF_CRITERIA;

                if (opCode == cReqMediaNpdPatrolRead)
                {
                    pRRJob->reqHdr.refreshType = cNpdRfType_PatrolRead;
                }
                else if (opCode == cReqMediaNpdReadBack)
                {
                    pRRJob->reqHdr.refreshType = cNpdRfType_ReadBack;
                }
                else if (opCode == cReqMediaNpdScanRead)
                {
                    pRRJob->reqHdr.refreshType = cNpdRfType_ScanRead;
                }
                else
                {
                    pRRJob->reqHdr.refreshType = cNpdRfType_Other;
                }

                if (Npd_CheckBlockBmp(cNpdBlkBmpType_Weak, ((NpdPga_t)NPD_PGA_GET_ADDRESS(0, M_PAA_TO_BLOCK(pRRJob->sq.paaAddr), pRRJob->reqHdr.die, M_PAA_TO_PLANE(pRRJob->sq.paaAddr)))))
                {
                    pRRJob->reqHdr.refreshType |= cNpdRfType_MarkBad;
                }
            }
        }
        #endif

        if ((pRRJob->sq.flag & FIO_F_MUTE) == 0)
        {
            if (!RR_SLC_JOB(pRRJob))
            {
                Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] RR Record:\033[7;31mFAIL\033[m OP%d.CID:%3d.CSS%d.RC%d.ST0x%4x.PAA[D%4x.%2d.%d.%d.%d.%4x.%3x.%d].VTH|%2x.%2x.%2x.%2x\n",
                                                HalCpu_GetCoreId(), pRRJob->fid,
                                                opCode, pRRJob->sq.cmdIdx, pRRJob->sq.css,
                                                pRRInfo->rrCount[pRRJob->fid],
                                                pRRJob->reqHdr.status,
                                                pRRJob->reqHdr.die,
                                                DIE_TO_CH(pRRJob->reqHdr.die),
                                                DIE_TO_CE(pRRJob->reqHdr.die),
                                                DIE_TO_LN(pRRJob->reqHdr.die),
                                                M_PAA_TO_PLANE(pRRJob->sq.paaAddr),
                                                M_PAA_TO_BLOCK(pRRJob->sq.paaAddr),
                                                (M_PAA_TO_WL(pRRJob->sq.paaAddr) * gNfInfo.numProgUnit + M_PAA_TO_SUBPAGES(pRRJob->sq.paaAddr)),
                                                M_PAA_TO_FRAG(pRRJob->sq.paaAddr),
                                                #if (RR_VTH_TRACK == TRUE)
                                                gVTInfo[pRRJob->fid].shiftV[0], gVTInfo[pRRJob->fid].shiftV[1], gVTInfo[pRRJob->fid].shiftV[2], gVTInfo[pRRJob->fid].shiftV[3]));
                                                #else
                                                0, 0, 0, 0));
                                                #endif
            }
            else
            {
                Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] RR Record:\033[7;31mFAIL\033[m OP%d.CID:%3d.CSS%d.RC%d.ST0x%4x.PAA[D%4x.%2d.%d.%d.%d.%4x.%3x.%d].VTH|%2x.%2x.%2x.%2x\n",
                                                HalCpu_GetCoreId(), pRRJob->fid,
                                                opCode, pRRJob->sq.cmdIdx, pRRJob->sq.css,
                                                pRRInfo->rrCount[pRRJob->fid],
                                                pRRJob->reqHdr.status,
                                                pRRJob->reqHdr.die,
                                                ((Paa_t)pRRJob->sq.paaAddr).b.ch,
                                                ((Paa_t)pRRJob->sq.paaAddr).b.ce,
                                                ((Paa_t)pRRJob->sq.paaAddr).b.lun,
                                                ((Paa_t)pRRJob->sq.paaAddr).b.plane,
                                                ((Paa_t)pRRJob->sq.paaAddr).b.block,
                                                ((Paa_t)pRRJob->sq.paaAddr).b.page,
                                                0,
                                                #if (RR_VTH_TRACK == TRUE)
                                                gVTInfo[pRRJob->fid].shiftV[0], gVTInfo[pRRJob->fid].shiftV[1], gVTInfo[pRRJob->fid].shiftV[2], gVTInfo[pRRJob->fid].shiftV[3]));
                                                #else
                                                0, 0, 0, 0));
                                                #endif
            }
        }

        #if (MEDIA_TRACELOG)
        if (opCode >= cReqMediaNpdPatrolRead && opCode < cReqMediaNpdTypeReadEnd)
        {
            #if (NPD_FEATURE_ENABLE)
            ReadRetry_TraceLogRecordNPDReadError(pRRJob);
            #endif
        }
        else
        {
            ReadRetry_TraceLogRecordReadUncError(pRRJob);
        }
        #endif

        #if (LOADER  == DISABLE)
        if (pRRInfo->rrCount[pRRJob->fid] >= RR_MAX_RETRY_COUNT)
        {
            SMART_NAND_ECC_DETECT_CNT++;
        }
        #endif
    }
    else
    {   ///read retry pass
        pRRJob->reqHdr.status &= ~FIO_ERR_RETRY_MASK;

        #if (NPD_FEATURE_REFRESH_CRITERIA_ENABLE)
        if (opCode == cReqMediaRead)
        {
            if (pRRInfo->rrCount[pRRJob->fid] > MAX_1BRETRY_COUNT)
            {
                if (Npd_CheckBlockBmp(cNpdBlkBmpType_Weak, ((NpdPga_t)NPD_PGA_GET_ADDRESS(0, M_PAA_TO_BLOCK(pRRJob->sq.paaAddr), pRRJob->reqHdr.die, M_PAA_TO_PLANE(pRRJob->sq.paaAddr)))))
                {
                    pRRJob->sq.flag |= FIO_F_RF_CRITERIA;
                    pRRJob->reqHdr.refreshType = cNpdRfType_hostRead | cNpdRfType_MarkBad;
                }
                else
                {
                    pRRJob->sq.flag |= FIO_F_RF_CRITERIA;               // if host read retry pass after shift read, set refresh flag
                    pRRJob->reqHdr.refreshType = cNpdRfType_hostRead;   // host read set 1 (low)
                }
            }
        }
        else if (opCode == cReqMediaNpdPatrolRead)
        {
            if ((pRRJob->sq.flag & FIO_F_RF_CRITERIA) && Npd_CheckBlockBmp(cNpdBlkBmpType_Weak, ((NpdPga_t)NPD_PGA_GET_ADDRESS(0, M_PAA_TO_BLOCK(pRRJob->sq.paaAddr), pRRJob->reqHdr.die, M_PAA_TO_PLANE(pRRJob->sq.paaAddr)))))
            {
                pRRJob->reqHdr.refreshType = cNpdRfType_PatrolRead | cNpdRfType_MarkBad;
            }
            else
            {
                pRRJob->reqHdr.refreshType = cNpdRfType_PatrolRead;
            }
        }
        #endif

        #if (RR_HISTORY)
        if ((pRRInfo->rrCount[pRRJob->fid] >= MAX_1BRETRY_COUNT) || (RR_SLC_JOB(pRRJob) && (pRRInfo->rrCount[pRRJob->fid] >= REFRESH_CRITERIA_SLC)))
        {
            //Need to refresh, and history needs to be cleared after refreshing.
            smHistoryIdx[RR_GET_HISTORY_IDX(pRRJob)] = 0;
        }
        else if (pRRInfo->rrCount[pRRJob->fid] > smHistoryIdx[RR_GET_HISTORY_IDX(pRRJob)])
        {
            if (pRRInfo->rrCount[pRRJob->fid] >= MAX_1BRETRY_DRCYCLE_COUNT)
            {
                smHistoryIdx[RR_GET_HISTORY_IDX(pRRJob)] = MAX_1BRETRY_DRCYCLE_COUNT - 1;
            }
            else
            {
                smHistoryIdx[RR_GET_HISTORY_IDX(pRRJob)] = pRRInfo->rrCount[pRRJob->fid] - 1;
            }
        }
        #endif

        if (((pRRJob->sq.flag & FIO_F_MUTE) == 0) && (pRRInfo->rrCount[pRRJob->fid] > 1))
        {
            Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] RR Record:PASS OP%d CSS%d RC%d ST0x%4x FLAG0x%4x CID%3d \n",
                                            HalCpu_GetCoreId(), pRRJob->fid, opCode,
                                            pRRJob->sq.css, pRRInfo->rrCount[pRRJob->fid], pRRJob->reqHdr.status, pRRJob->sq.flag, pRRJob->sq.cmdIdx));
        }

        #if (MEDIA_TRACELOG)
        if (pRRInfo->rrCount[pRRJob->fid] == (RR_SLC_JOB(pRRJob) ? (MAX_1BRETRY_COUNT_SLC + MAX_VTH_TRACKING_COUNT_SLC + HSB_2BRETRY_SOFT_COUNT_SLC) :
                                                                   (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT + HSB_2BRETRY_SOFT_COUNT)) )
        {   ///cReqMediaHSBReadRetry
            ReadRetry_TraceLogRecordReadRSCorrection(pRRJob, cEcNoError, pRRInfo->rrCount[pRRJob->fid]);
        }
        #endif

        #if (LOADER  == DISABLE)
        if (pRRInfo->rrCount[pRRJob->fid] <= MAX_1BRETRY_COUNT)
        {
            SMART_NAND_ECC_CORRECT_CNT++;
        }
        #endif
    }

    #if 0//(CO_SUPPORT_FEATURE_OCP)
    if (!((pRRJob->status & FIO_ERR_RETRY_MASK) == FIO_S_BLANK_ERR)) smOcpReadRetrySoftEccCnt++;
    #endif
}

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
//-----------------------------------------------------------------------------
/**
    @brief Read Retry - Build RAID XOR Write Request

    @param pRRJob
**/
//-----------------------------------------------------------------------------
static void ReadRetry_BuildRaidXorWriteReq(FioJob_t *pRRJob)
{
    if (pRRInfo->jobCnt[RR_JOB_POOL_FREE])
    {
        FioJob_t *pRRWJob = NULL;
        pRRWJob = AplReadRetry_PopJob(RR_JOB_POOL_FREE);
        MEM_CLR(pRRWJob, sizeof(FioReqHeader_t) + sizeof(FioReqSq_t));
        FIO_JobInit(pRRWJob);
        pRRWJob->reqHdr.op = cReqMediaRaidRestore;
        pRRWJob->reqHdr.die = pRRJob->reqHdr.die;
        pRRWJob->reqHdr.auFmt = pRRJob->reqHdr.auFmt;
        pRRWJob->sq.cmdIdx = 0;
        pRRWJob->sq.flag = pRRJob->sq.flag;
        pRRWJob->sq.raidCmd = pRRJob->sq.raidCmd;
        pRRWJob->sq.raidGroup = pRRJob->sq.raidGroup;
        pRRWJob->sq.bufAddr = pRRJob->sq.bufAddr;
        pRRWJob->pRRData->VTInfofid = pRRJob->fid;
        pRRWJob->pRRData->errMap[0] = pRRJob->pRRData->errMap[0];

        pRRWJob->sq.paaCnt = BIT_COUNT(pRRJob->pRRData->errMap[0]);
        if (!RR_SLC_JOB(pRRJob))
        {
            pRRWJob->sq.paaL.page = M_PAA_TO_WL(pRRJob->sq.paaAddr) * gNfInfo.numProgUnit + M_PAA_TO_SUBPAGES(pRRJob->sq.paaAddr);
            pRRWJob->sq.paaL.ru = M_PAA_TO_BLOCK(pRRJob->sq.paaAddr);
            pRRWJob->sq.paaL.ofst = M_PAA_TO_FRAG(pRRJob->sq.paaAddr);
        }
        else
        {
            pRRWJob->sq.paaL.page = ((Paa_t)pRRJob->sq.paaAddr).b.page;
            pRRWJob->sq.paaL.ru = ((Paa_t)pRRJob->sq.paaAddr).b.block;
            pRRWJob->sq.paaL.ofst = 0;
        }


        if (!(pRRWJob->sq.flag & FIO_F_MUTE))
        {
            Debug_Log(cLogMedia, cLogInfo, ("[W] FID%1d[%3d] CID:%3d XorFID%1d[%3d] OP:%d die|%d AUF|%d RAID[%d.%d] VTInfofid[%3d] paaC|%d rrFG|%x errBmp|%x\n",
                    HalCpu_GetCoreId(), pRRJob->fid, pRRJob->sq.cmdIdx,
                    HalCpu_GetCoreId(), pRRWJob->fid,
                    pRRWJob->reqHdr.op, pRRWJob->reqHdr.die, pRRWJob->reqHdr.auFmt,
                    pRRWJob->sq.raidCmd, pRRWJob->sq.raidGroup,
                    pRRWJob->pRRData->VTInfofid,
                    pRRWJob->sq.paaCnt, pRRInfo->rrFlag[pRRJob->fid],
                    pRRWJob->pRRData->errMap[0]));
        }

        FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pRRWJob); // media service loop issue RRJob
    }
    else
    {
        return;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Read Retry - Build RAID Release Request

    @param pRRJob
**/
//-----------------------------------------------------------------------------
static void ReadRetry_BuildRaidReleaseReq(FioJob_t *pRRJob)
{
    if (pRRInfo->jobCnt[RR_JOB_POOL_FREE])
    {
        FioJob_t *pRelJob = NULL;
        pRelJob = AplReadRetry_PopJob(RR_JOB_POOL_FREE);
        MEM_CLR(pRelJob, sizeof(FioReqHeader_t) + sizeof(FioReqSq_t));
        FIO_JobInit(pRelJob);

        pRelJob->reqHdr.op = cReqMediaRaidRelease;
        pRelJob->reqHdr.die = pRRJob->reqHdr.die;
        pRelJob->reqHdr.auFmt = pRRJob->reqHdr.auFmt;
        pRelJob->reqHdr.readFlowCtrl = cXferFwll;
        pRelJob->sq.cmdIdx = 0;
        pRelJob->sq.flag = pRRJob->sq.flag;
        pRelJob->sq.raidCmd = pRRJob->sq.raidCmd;
        pRelJob->sq.raidGroup = pRRJob->sq.raidGroup;
        pRelJob->sq.paaAddr = pRRJob->sq.paaAddr;
        pRelJob->sq.paaCnt = pRRJob->sq.paaCnt;
        pRelJob->pRRData->VTInfofid = pRRJob->fid;


        if (!(pRelJob->sq.flag & FIO_F_MUTE))
        {
            Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] CID:%3d RelFID%1d[%3d] OP:%d die|%d AUF|%d RAID[%d.%d] VTInfofid[%3d] paaC|%d rrFG|%x\n",
                    HalCpu_GetCoreId(), pRRJob->fid, pRRJob->sq.cmdIdx,
                    HalCpu_GetCoreId(), pRelJob->fid,
                    pRelJob->reqHdr.op, pRelJob->reqHdr.die, pRelJob->reqHdr.auFmt,
                    pRelJob->sq.raidCmd, pRelJob->sq.raidGroup,
                    pRelJob->pRRData->VTInfofid,
                    pRelJob->sq.paaCnt, pRRInfo->rrFlag[pRRJob->fid]));
        }

        FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pRelJob); // media service loop issue RRJob
    }
    else
    {
        return;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Read Retry - Raid_XorWriteReq

    @param pRRJob
**/
//-----------------------------------------------------------------------------
static RRStatus_t Raid_XorWriteReq(FioJob_t* pRRJob)
{
    pRRInfo->rrFlag[pRRJob->fid] |= RR_F_XOR_WAIT;
    pRRInfo->rrState[pRRJob->fid] = RAID_STATE_XORWRITE_WAIT;
    ReadRetry_BuildRaidXorWriteReq(pRRJob);
    return RR_RET_HALT;
}

//-----------------------------------------------------------------------------
/**
    @brief Read Retry - Raid_ReleaseReq

    @param pRRJob
**/
//-----------------------------------------------------------------------------
static RRStatus_t Raid_ReleaseReq(FioJob_t* pRRJob)
{
    pRRInfo->rrFlag[pRRJob->fid] |= RR_F_XOR_WAIT;
    pRRInfo->rrState[pRRJob->fid] = RAID_STATE_RELEASE_WAIT;
    ReadRetry_BuildRaidReleaseReq(pRRJob);
    return RR_RET_HALT;
}

//-----------------------------------------------------------------------------
/**
    @brief Read Retry - Raid_Wait

    @param pRRJob
**/
//-----------------------------------------------------------------------------
static RRStatus_t Raid_Wait(FioJob_t* pRRJob)
{
    if (pRRInfo->rrFlag[pRRJob->fid] & RR_F_XOR_WAIT)
    {
        return RR_RET_HALT;
    }
    else
    {
        if(pRRInfo->rrState[pRRJob->fid] == RAID_STATE_XORWRITE_WAIT)
        {
            pRRInfo->rrState[pRRJob->fid] = RR_STATE_CREATE;
        }
        else if(pRRInfo->rrState[pRRJob->fid] == RAID_STATE_RELEASE_WAIT)
        {
            pRRInfo->rrState[pRRJob->fid] = RR_STATE_RESTORE;
        }
        return RR_RET_CONTINUE;
    }
}

#endif

#if RR_HISTORY_INDEX_BACK == TRUE
//-----------------------------------------------------------------------------
/**
    Modify RR count by History

    @param[in]  RRJob
**/
//-----------------------------------------------------------------------------
static void ReadRetry_IndexBack(FioJob_t* pRRJob)
{
    uint8_t  hisValue = pRRInfo->backup[pRRJob->fid].historyIdx;
    uint8_t  rrCnt    = pRRInfo->rrCount[pRRJob->fid];

    if ((hisValue != 0) && (rrCnt <= hisValue))
    {
        if ((hisValue - rrCnt) == 0)
            pRRInfo->rrCount[pRRJob->fid]--;
        else if ((hisValue - rrCnt) == 1)
            pRRInfo->rrCount[pRRJob->fid] = hisValue + 1;
        else
        {
            D_PRINTF("[RR] FID|%d.HisValue|%d.RR|%d.Wrong Idx Back %d\n", pRRJob->fid, hisValue, rrCnt, hisValue - rrCnt);
            #if (MEDIA_TRACELOG == TRUE)
            Media_TraceLogRecordReadUnexpectedError(pRRJob, NULL, 0x84);
            #endif
            #if (MEDIA_BYPASS_ASSERT==TRUE)
            pRRJob->reqHdr.status |= FIO_S_ASSERT_ERR;
            #else
            ASSERT(0);
            #endif
        }
    }
    else
    {
        pRRInfo->rrCount[pRRJob->fid]++;
    }
}
#endif

#if (RR_VTH_TRACK == TRUE)
//-----------------------------------------------------------------------------
/**
    Vth tracking select pma

    @param[in]  pRRJob
**/
//-----------------------------------------------------------------------------
void Vth_Tracking_SelectPma(FioJob_t* pRRJob)
{
    uint32_t pmaIdx;

    for (pmaIdx = pRRInfo->scanPaaSIdx[pRRJob->fid]; pmaIdx <= pRRInfo->scanPaaEIdx[pRRJob->fid]; pmaIdx++)
    {
        if (FIO_CHK_ERR_BMP(pRRJob->pRRData, pmaIdx))
        {
            if (RR_SLC_JOB(pRRJob))
            {
                Paa_t paa;
                paa.all = pRRJob->sq.paaAddr;

                MediaPaaToCtx(paa, &gVTInfo[pRRJob->fid].errPaa);
            }
            else
            {
                MediaReadJobToCtx(pRRJob->reqHdr.die, pRRJob->sq.paaAddr, &gVTInfo[pRRJob->fid].errPaa);
            }

            if (gVTInfo[pRRJob->fid].prePmaIdx != pmaIdx)
            {
                pRRInfo->rrCount[pRRJob->fid] = MAX_1BRETRY_COUNT;
            }

            gVTInfo[pRRJob->fid].prePmaIdx = pmaIdx;
            break;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Vth tracking (4p-tracking, 4p-tracking w/ BVD, SP-tracking)

    @param[in]  pRRJob

    @return RRStatus_t
**/
//-----------------------------------------------------------------------------
RRStatus_t Vth_Tracking(FioJob_t* pRRJob)
{
    FioJob_t *   pVTJob  = NULL;
    VTInfo_t*    pVTInfo = NULL;
    L2pFormat_t  paa;
    uint32_t     state;
    uint8_t      lmut, plane, planeS, planeE;
    uint8_t      type, issueCnt = 0, maxCnt = 0;

    pVTInfo = &gVTInfo[pRRJob->fid];///pVTInfo->fid=pRRJob->fid///gVTInfo[0~255].fid=0~255///
    paa     = pVTInfo->errPaa;
    lmut    = RR_SLC_JOB(pRRJob)? (VT_PAGE_SLC):(paa.fields.page % gNfInfo.bitsPerCell);
    state   = pRRInfo->rrState[pRRJob->fid];
    type    = pVTInfo->trackingType;

    if (state == VT_STATE_SSR_F)
    {
        issueCnt = pVTInfo->ssrMaskCount++;
        maxCnt   = gVTSSR_F_MaskCount[lmut];
    }
    else if (state == VT_STATE_SSR)
    {
        issueCnt = pVTInfo->ssrMaskCount++;
        maxCnt   = gVTSSR_MaskCount[lmut];
    }
    else if (state == VT_STATE_SHIFT_READ)
    {
        issueCnt = pVTInfo->shiftReadCnt++;
        maxCnt   = VT_CELL_NUM;
    }

    //planeS = 0; planeE = gNfInfo.numPlane - 1; ///VT_TYPE_SP
    //planeS = planeE = paa.fields.plane;        ///VT_TYPE_BVD
    planeS = planeE = 0;                         ///reduce ddr

    #if (VT_DEBUG == TRUE)
    D_PRINTF("VthTracking fid:%d c%d e%d n%d p%d b%d pa%d issueCnt%d maxCnt%d\n",pRRJob->fid,
             pVTInfo->errPaa.fields.channel,
             pVTInfo->errPaa.fields.ce,
             pVTInfo->errPaa.fields.lun,
             pVTInfo->errPaa.fields.plane,
             pVTInfo->errPaa.fields.block,
             pVTInfo->errPaa.fields.page,issueCnt,maxCnt);
    #endif

    if (issueCnt != maxCnt)
    {
        if (pRRInfo->jobCnt[RR_JOB_POOL_FREE])
        {
            pVTJob = AplReadRetry_PopJob(RR_JOB_POOL_FREE);///pVTJob[256~268].fid=256~268///
            FIO_JobInit(pVTJob);

            MEM_COPY((uint8_t*)(&(pVTJob->reqHdr)), (uint8_t*)(&(pRRJob->reqHdr)), (sizeof(FioReqHeader_t) + sizeof(FioReqSq_t)));
            pVTJob->pRRData->VTInfofid = pRRJob->fid;                              ///pVTJob[256~268] use gVTInfo[0~255]///
            pVTJob->pRRData->planeCnt  = 1;                                        ///gNfInfo.numPlane VT_TYPE_SP       ///
            pVTJob->reqHdr.auFmt       = cMediaAuFmtLong;                          ///disable scramble & LDPC           ///
            pVTJob->sq.css             = CACHE_AUTO;                               ///CACHE_AUTO                        ///
            pVTJob->sq.flag           |= FIO_F_NO_MKERR | FIO_F_MUTE | FIO_F_NO_RR;///vth no rr                         ///
            pVTJob->sq.sAu             = pRRInfo->scanPaaSIdx[pRRJob->fid];        ///pFclCmd->pMediaCtx->auIdx         ///
            pVTJob->sq.paaCnt          = 1;                                        ///auCount=1                         ///
            pVTJob->reqHdr.readFlowCtrl= cXferFwll;                                ///hwll read vth must fwll mode      ///

            pRRInfo->backup[pVTJob->fid].cmd = pRRInfo->backup[pRRJob->fid].cmd;

            if (state == VT_STATE_SSR_F)
            {
                pVTJob->reqHdr.op                       = cReqMediaReadRetrySSR_F;
                pVTJob->pRRData->vth[planeS].rr.voltage = VT_LEVEL_F;
                for (plane = planeS; plane <= planeE; plane++)
                {
                    pVTJob->sq.bufAddr = (uint64_t)&pVTInfo->ssrMask[planeS][issueCnt * HAU_LONGMODE_SIZE]>>2;///for MediaBuildBuffer():pJob->sq.bufAddr<<2///
                }
                //D_PRINTF("ssrMaskFS@0x%x rr.volt:%d\n",&pVTInfo->ssrMask[planeS][issueCnt * HAU_LONGMODE_SIZE],pVTJob->pRRData->vth[planeS].rr.voltage);
            }
            else if (state == VT_STATE_SSR)
            {
                pVTJob->reqHdr.op                       = cReqMediaReadRetrySSR;
                pVTJob->pRRData->vth[planeS].rr.voltage = gVTLevelBySSRMask[lmut][issueCnt];
                for (plane = planeS; plane <= planeE; plane++)
                {
                    pVTJob->sq.bufAddr = (uint64_t)&pVTInfo->ssrMask[planeS][issueCnt * HAU_LONGMODE_SIZE]>>2;///for MediaBuildBuffer():pJob->sq.bufAddr<<2///
                }
                //D_PRINTF("ssrMask@0x%x rr.volt:%d\n",&pVTInfo->ssrMask[planeS][issueCnt * HAU_LONGMODE_SIZE],pVTJob->pRRData->vth[planeS].rr.voltage);
            }
            else if (state == VT_STATE_SHIFT_READ)
            {
                pVTJob->reqHdr.op                       = cReqMediaReadRetryVthShift;
                pVTJob->pRRData->vth[planeS].rr.voltage = issueCnt;
                pVTJob->sq.flag                        |= FIO_F_VTH_TRACK;
                pVTJob->pRRData->vth[planeS].rr.skip   |= RR_PMA_CTL_LAST;
                for (plane = planeS; plane <= planeE; plane++)
                {
                    pVTJob->sq.bufAddr = (uint64_t)&pVTInfo->shiftRead[planeS][issueCnt * HAU_LONGMODE_SIZE]>>2;///for MediaBuildBuffer():pJob->sq.bufAddr<<2///
                }
                //D_PRINTF("shiftRead@0x%x rr.volt:%d\n",&pVTInfo->shiftRead[planeS][issueCnt * HAU_LONGMODE_SIZE],pVTJob->pRRData->vth[planeS].rr.voltage);
            }

            Fio_PushJob(FIO_JOB_POOL_WAIT, pVTJob); // media service loop issue RRJob
            pRRInfo->rrState[pRRJob->fid] = state;
        }
        else
        {
            if      ((state == VT_STATE_SSR)||(state == VT_STATE_SSR_F))  pVTInfo->ssrMaskCount--;
            else if (state == VT_STATE_SHIFT_READ)                        pVTInfo->shiftReadCnt--;

            ///to do RR wait job resource & return RR_RET_POSTPONE /// //patrol read debug
            else return RR_RET_HALT;
        }
        #if (VT_DEBUG == TRUE)
        D_PRINTF("VthTracking VJobfid:%d VInfofid:%d lmut:%d maxCnt:%d ssrCnt:%d shiftCnt:%d plane%d vol:%d.%d sAu:%d\n",
                 pVTJob->fid,pVTJob->pRRData->VTInfofid,lmut,
                 maxCnt,pVTInfo->ssrMaskCount,pVTInfo->shiftReadCnt,paa.fields.plane,
                 pVTJob->pRRData->vth[0].rr.voltage,pVTJob->pRRData->vth[1].rr.voltage,pRRJob->sq.sAu);
        #endif
    }
    else
    {
        if (state == VT_STATE_SSR_F)
        {
            pVTInfo->ssrMaskCount = 0;
            pRRInfo->rrState[pRRJob->fid] = VT_STATE_WAIT_SSR_F;
        }
        if (state == VT_STATE_SSR)
        {
            pVTInfo->ssrMaskCount = 0;
            pRRInfo->rrState[pRRJob->fid] = VT_STATE_WAIT_SSR;
        }
        else if (state == VT_STATE_SHIFT_READ)
        {
            pVTInfo->shiftReadCnt = 0;
            pRRInfo->rrState[pRRJob->fid] = VT_STATE_WAIT_SHIFT_READ;
        }
        #if 0//(VT_DEBUG == TRUE)
        D_PRINTF("VthTrackingE Jop:%d issueCnt:%d maxCnt:%d\n", pRRJob->reqHdr.op,issueCnt,maxCnt);
        #endif
        return RR_RET_HALT;
    }

    return RR_RET_CONTINUE;
}

//-----------------------------------------------------------------------------
/**
    Vth tracking bit operation

    @param[in]  pRRJob

    @return RRStatus_t
**/
//-----------------------------------------------------------------------------
RRStatus_t Vth_Tracking_BitOperation(FioJob_t* pRRJob)
{
    switch (gVTInfo[pRRJob->fid].trackingType)
    {
        case VT_TYPE:
        case VT_TYPE_BVD:
            #if (LOADER == DISABLE)
            if (XOR_CQ_FREE_FASTPEEK()==0)
            {
                xorTrkInfo.forceUpdCQ = TRUE;
                HalXor_UpdateJobStatus(pXorQueueMgr);
                return RR_RET_HALT;
            }
            #else
            if (HalXor_GetCommandStatus() != cEcNoError)
            {
                return RR_RET_HALT;
            }
            #endif
            else
            {
                Vth_BitCountWithLevelMasks(pRRJob, &gVTInfo[pRRJob->fid]);
            }
            break;
        default:
            break;
    }

    if (pRRInfo->rrState[pRRJob->fid] == VT_STATE_BIT_OPERATION_FS)
    {
        pRRInfo->rrState[pRRJob->fid] = VT_STATE_SSR;
    }
    else
    {
        pRRInfo->rrState[pRRJob->fid] = VT_STATE_VALLEY_SEARCHING;
    }
    return RR_RET_CONTINUE;
}

//-----------------------------------------------------------------------------
/**
    Vth tracking valley searching

    @param[in]  pRRJob

    @return RRStatus_t
**/
//-----------------------------------------------------------------------------
RRStatus_t Vth_Tracking_ValleySearching(FioJob_t* pRRJob)
{
    VTInfo_t *pVTInfo;
    int32_t  *pDelta;
    uint32_t *pCell;
    int32_t   shiftV, MinData;
    uint8_t   lmut, deltaNum, valleyNum, SearchNum;
    uint8_t   MinIdx, deltaIdx, ValleyIdx, idx;
    uint8_t   IdxLow,IdxHig;
    uint16_t  Die;

    pVTInfo   = &gVTInfo[pRRJob->fid];
    lmut      = RR_SLC_JOB(pRRJob)? (VT_PAGE_SLC):(pVTInfo->errPaa.fields.page % gNfInfo.bitsPerCell);

    MEM_CLR(&pVTInfo->shiftV[0], sizeof(uint8_t)*VT_D_NUM);

    /* find min each valley & each search                         */
    /* deltaVal[VT_VALLEY_NUM][VT_ValleySearch_Idx][VT_DELTA_NUM] */
    for (valleyNum = 0; valleyNum < gVTValleyNum[lmut]; valleyNum++)
    {
        //MinIdx MinData inital//
        MinIdx  = 0xFF;
        MinData = 0x7FFFFFFF;

        if(pVTInfo->SearchCnt==0)
            deltaIdx = VT_MOVE_INITAL/VT_DELTA_NUM;   //use inital state//
        else
            deltaIdx = pVTInfo->SearchDir[valleyNum][pVTInfo->SearchCnt-1]/VT_DELTA_NUM; //use previous state//

        pCell  = pVTInfo->cellVal[valleyNum];
        pDelta = pVTInfo->deltaVal[valleyNum][deltaIdx];

        for (deltaNum = 0; deltaNum < VT_DELTA_NUM; deltaNum++)
        {
            pDelta[deltaNum] = DELTA(pCell[deltaNum + 1], pCell[deltaNum]);
            if(MinData>pDelta[deltaNum])
            {
                MinData = pDelta[deltaNum];
                MinIdx  = deltaNum;
            }
        }

        if (MinIdx==0)
            pVTInfo->SearchDir[valleyNum][pVTInfo->SearchCnt] = VT_MOVE_DOWN;
        else if (MinIdx==(VT_DELTA_NUM-1))
            pVTInfo->SearchDir[valleyNum][pVTInfo->SearchCnt] = VT_MOVE_UP;
        else if (MinIdx==0xFF)
            pVTInfo->SearchDir[valleyNum][pVTInfo->SearchCnt] = VT_MOVE_DOWN;//to do RR//
        else
            Debug_Log(cLogMedia, cLogInfo, ("VthSearch err MinIdx:%d valleyNum:%d SearchCnt:%d\n",MinIdx,valleyNum,pVTInfo->SearchCnt));

        #if (VT_DEBUG == TRUE)
        D_PRINTF("VthSearch ExtDR:%d SearchCnt:%d SearchDir(Init:2/Down:0/Up:4)\n",pVTInfo->ExtDR,pVTInfo->SearchCnt);
        D_PRINTF("VthSearch Valley%d S%d MinIdx:%d deltaIdx:%d SearchDir:%d\n",valleyNum,gVTLevelByPageType[lmut][valleyNum],
                 MinIdx,deltaIdx,pVTInfo->SearchDir[valleyNum][pVTInfo->SearchCnt]);
        #endif
    }//for(valleyNum)

    #if 0//(VT_DEBUG == TRUE)
    {
      D_PRINTF("VthSearch SearchCnt:%d valleyNum:%d lmut:%d\n",pVTInfo->SearchCnt,valleyNum,lmut);

      for(valleyNum=0;valleyNum<VT_VALLEY_NUM;valleyNum++)
      {
        D_PRINTF("cellVal ");
        for(idx=0;idx<(VT_CELL_NUM);idx++)
        {
          D_PRINTF("[%d][%d]:%d ",valleyNum,idx,pVTInfo->cellVal[valleyNum][idx]);
        }
        D_PRINTF("\n");
      }

      for(valleyNum=0;valleyNum<VT_VALLEY_NUM;valleyNum++)
      {
        D_PRINTF("SearchDir ");
        for(SearchNum=0;SearchNum<(VT_ValleySearch_MaxCnt+1);SearchNum++)
        {
          D_PRINTF("[%d][%d]:%d ",valleyNum,SearchNum,pVTInfo->SearchDir[valleyNum][SearchNum]);
        }
        D_PRINTF("\n");
      }

      for(valleyNum=0;valleyNum<VT_VALLEY_NUM;valleyNum++)
      {
        for(SearchNum=0;SearchNum<VT_ValleySearch_Idx;SearchNum++)
        {
          D_PRINTF("deltaVal ");
          for(deltaNum=0;deltaNum<VT_DELTA_NUM;deltaNum++)
          {
            D_PRINTF("[%d][%d][%d]:0x%x ",valleyNum,SearchNum,deltaNum,pVTInfo->deltaVal[valleyNum][SearchNum][deltaNum]);
          }
          D_PRINTF("\n");
        }
      }

      for(valleyNum=0;valleyNum<VT_VALLEY_NUM;valleyNum++)
      {
        for(SearchNum=0;SearchNum<VT_ValleySearch_Idx;SearchNum++)
        {
          D_PRINTF("&deltaVal ");
          for(deltaNum=0;deltaNum<VT_DELTA_NUM;deltaNum++)
          {
            D_PRINTF("[%d][%d][%d]:0x%x ",valleyNum,SearchNum,deltaNum,&pVTInfo->deltaVal[valleyNum][SearchNum][deltaNum]);
          }
          D_PRINTF("\n");
        }
      }

    }
    #endif

    pVTInfo->SearchCnt++;

    if (pVTInfo->SearchCnt <= VT_ValleySearch_MaxCnt)
    {
        pRRInfo->rrState[pRRJob->fid] = VT_STATE_SHIFT_READ;
        return RR_RET_CONTINUE;
    }
    else
    {
        /* find min each valley & all search                          */
        /* deltaVal[VT_VALLEY_NUM][VT_ValleySearch_Idx][VT_DELTA_NUM] */
        for (valleyNum=0; valleyNum<gVTValleyNum[lmut]; valleyNum++)
        {
            /* MinIdx MinData ValleyIdx inital */
            ValleyIdx  = 0xFF;
            MinIdx     = 0xFF;
            MinData    = 0x7FFFFFFF;

            for(idx=0; idx<(VT_ValleySearch_Idx*VT_DELTA_NUM); idx++)
            {
                pDelta=(&pVTInfo->deltaVal[valleyNum][0][0]+idx);

                if( MinData>*pDelta )
                {
                    MinData = *pDelta;
                    MinIdx  = idx;
                }

                #if (VT_SpecV1p1 == TRUE)
                ///deltaIdx=[0 1 2 3 4 5]          ///
                ///VT_MOVE_UP:   deltaIdx=[2 3 4 5]///
                ///VT_MOVE_DOWN: deltaIdx=[0 1 2 3]///
                IdxLow = (pVTInfo->SearchDir[valleyNum][0]==VT_MOVE_DOWN)? 0:2;
                IdxHig = (pVTInfo->SearchDir[valleyNum][0]==VT_MOVE_DOWN)? 3:5;
                if( (idx>IdxLow) && (idx<IdxHig) )
                #else
                if( (idx>0)&&(idx<(VT_ValleySearch_Idx*VT_DELTA_NUM-1)) )
                #endif
                {
                    #if (VT_SpecV1p1 == TRUE)
                    if( (*(pDelta-1) > *(pDelta)) && (*(pDelta) <= *(pDelta+1)))
                    #else
                    if( (*(pDelta-1)>*pDelta)&&(*pDelta<*(pDelta+1)) )
                    #endif
                    {
                        ValleyIdx = idx;
                    }
                }
                #if (VT_DEBUG == TRUE)
                D_PRINTF("Valley%d idx%d MinIdx%3d ValleyIdx%3d pDelta:0x%x IdxLow%d IdxHig%d\n",valleyNum,idx,MinIdx,ValleyIdx,*pDelta,IdxLow,IdxHig);
                #endif
            }

            #if (VT_SpecV1p1 == TRUE)
            pDelta=(&pVTInfo->deltaVal[valleyNum][0][0]);
            if (ValleyIdx == 0xFF)
            {
                if ((*(pDelta)>=*(pDelta+1)) && (*(pDelta+1)<*(pDelta+2)))
                    ValleyIdx = 1;
            }
            #endif

            /* Verify MinIdx ValleyIdx */
            if((MinIdx!=ValleyIdx)&&(ValleyIdx!=0xFF))
            {
                MinIdx=ValleyIdx;
                #if (VT_DEBUG == TRUE)
                D_PRINTF("MinIdx=ValleyIdx=%d\n",MinIdx);
                #endif
            }

            /* Calculate Shift Value */
            Die    = LEH_TO_DIE(pVTInfo->errPaa.fields.lun ,pVTInfo->errPaa.fields.ce ,pVTInfo->errPaa.fields.channel );
            shiftV = Vth_CalculateShiftValue(MinIdx,&pVTInfo->deltaVal[valleyNum][0][0],gVTLevelByPageType[lmut][valleyNum],pVTInfo->ExtDR,Die);

            if (shiftV < 0) pVTInfo->shiftV[gVTLevelByParamType[lmut][valleyNum]] = (uint8_t) (BYTE_MASK + shiftV + 1);
            else            pVTInfo->shiftV[gVTLevelByParamType[lmut][valleyNum]] = (uint8_t) shiftV;

        }

        #if (VT_DEBUG == TRUE)
        Debug_Log(cLogMedia, cLogInfo, ("RR%d[%d] Vth lmut:%d ExtDR:%d flag:0x%4x shiftV(D%d.D%d.D%d):0x%2x.0x%2x.0x%2x\n",
                                        HalCpu_GetCoreId(), pRRJob->fid, lmut,pVTInfo->ExtDR,pRRJob->sq.flag,
                                        gVTLevelByParamType[lmut][0],gVTLevelByParamType[lmut][1],gVTLevelByParamType[lmut][2],
                                        pVTInfo->shiftV[gVTLevelByParamType[lmut][0]],
                                        pVTInfo->shiftV[gVTLevelByParamType[lmut][1]],
                                        pVTInfo->shiftV[gVTLevelByParamType[lmut][2]]));
        #endif

        #if (LOADER == DISABLE) && (MEDIA_TRACELOG == TRUE)
        ReadRetry_TraceLogRecordReadVth(pRRJob);
        #endif

        pRRInfo->rrState[pRRJob->fid] = RR_STATE_CREATE;

        return RR_RET_CONTINUE;
    }
}

//-----------------------------------------------------------------------------
/**
    Vth tracking wait track done

    @param[in]  pRRJob

    @return RRStatus_t
**/
//-----------------------------------------------------------------------------
RRStatus_t Vth_Tracking_Wait(FioJob_t* pRRJob)
{
    if(pRRInfo->jobCnt[RR_JOB_POOL_FREE] == RR_MAX_JOB)
    {
        if (pRRInfo->rrState[pRRJob->fid] == VT_STATE_WAIT_SSR_F)
        {
            pRRInfo->rrState[pRRJob->fid] = VT_STATE_BIT_OPERATION_FS;
        }
        else if (pRRInfo->rrState[pRRJob->fid] == VT_STATE_WAIT_SSR)
        {
            pRRInfo->rrState[pRRJob->fid] = VT_STATE_SHIFT_READ;
        }
        else if (pRRInfo->rrState[pRRJob->fid] == VT_STATE_WAIT_SHIFT_READ)
        {
            pRRInfo->rrState[pRRJob->fid] = VT_STATE_BIT_OPERATION;
        }

        return RR_RET_CONTINUE;
    }

    return RR_RET_HALT;
}

uint32_t ReadRetry_DmacBitOperation(uint32_t cmdType, uint32_t mode, uint64_t src1, uint64_t src2, uint64_t dest, uint32_t byteCount, FioJob_t* pRRJob)
{
    uint32_t result = NULL;
    if (cmdType == dmac_XorGeneralCmd)
    {
        #if (LOADER == DISABLE)

        // TODO: XOR Queue Mode operation
        XorCQJobInfo_t *pXorJob=NULL;
        HalXor_ProcReq(cXorGeneralCmd, src1, src2, dest, byteCount, 1, 0, 0, mode, 0, 0, 0, Media_ProcXorCb);
        while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);

        #else

        // TODO: XOR non-Queue Mode operation
        bool bTimeout                  = false;
        XorGeneralCommand_t generalCmd = {0};
        XorBlockFormat_t wrBlkFormat   = {0};
        generalCmd.addrMode            = 1;
        generalCmd.address.linear.src1 = src1;
        generalCmd.address.linear.src2 = src2;
        generalCmd.address.linear.dest = dest;
        generalCmd.operate             = mode; // 0: XOR, 1: OR, 2: AND
        generalCmd.isRd1Descramble     = 0;
        generalCmd.isRd2Descramble     = 0;
        generalCmd.isWrScramble        = 0;
        generalCmd.isDecrypt           = 0;
        generalCmd.srcNsId             = 0;
        generalCmd.isEncrypt           = 0;
        generalCmd.destNsId            = 0;
        generalCmd.byteCount           = 64;
        generalCmd.scrambleSeed        = 0;
        generalCmd.rd1BlkFormat        = (XorBlockFormat_t){0};
        generalCmd.rd2BlkFormat        = (XorBlockFormat_t){0};
        generalCmd.wrBlkFormat         = wrBlkFormat;
        generalCmd.blockCount          = 1;
        HalXor_StartGeneralCmd(&generalCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogDram, cLogInfo, ("\nXor StartGeneralCmd FAIL @0x%8x, @0x%8x with status 0x%8x.\n", (uint32_t)src1, (uint32_t)src2, HalXor_GetCommandStatus()));
            #if (MEDIA_TRACELOG == TRUE)
            Media_TraceLogRecordReadUnexpectedError(pRRJob, NULL, 0x85);
            #endif
            #if (MEDIA_BYPASS_ASSERT==TRUE)
            pRRJob->reqHdr.status |= FIO_S_ASSERT_ERR;
            #else
            ASSERT(0);
            #endif
        }

        #endif
    }
    else if (cmdType == dmac_XorBitCountCmd)
    {
        #if (LOADER == DISABLE)

        // TODO: XOR Queue Mode operation
        XorCQJobInfo_t *pXorJob=NULL;
        HalXor_ProcReq(cXorBitCountCmd, src1, src2, dest, byteCount, 1, 0, mode, 0, 0, 0, 0, Media_ProcXorCb);
        pXorJob = xorTrkInfo.tail[XOR_CQ_POOL_WAIT];///pXorJob pool assign after HalXor_ProcReq before HalXor_UpdateJobStatus///
        while (xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT])  HalXor_UpdateJobStatus(pXorQueueMgr);
        result = pXorJob->jobParam.callBackArg[0];

        #else

        // TODO: XOR non-Queue Mode operation
        bool bTimeout                       = false;
        XorBitCountCommand_t xorBitCountCmd = {0};
        xorBitCountCmd.address              = dest;
        xorBitCountCmd.byteCount            = byteCount;
        xorBitCountCmd.bitValue             = mode; // 0, 1
        HalXor_StartCountingZerosOrOnes(&xorBitCountCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogDram, cLogInfo, ("\nXor CountingZerosOrOnes FAIL @0x%8x with status 0x%8x.\n", dest, HalXor_GetCommandStatus()));
            #if (MEDIA_TRACELOG == TRUE)
            Media_TraceLogRecordReadUnexpectedError(pRRJob, NULL, 0x86);
            #endif
            #if (MEDIA_BYPASS_ASSERT==TRUE)
            pRRJob->reqHdr.status |= FIO_S_ASSERT_ERR;
            #else
            ASSERT(0);
            #endif
        }
        // D_PRINTF("CountingZerosOrOnes PASS result %x\n", HalXor_GetZeroOrOneCount());
        result = HalXor_GetZeroOrOneCount();

        #endif
    }
    else
    {
        Debug_Log(cLogMedia, cLogInfo, ("ReadRetry_DmacBitOperation: cmdType error|%x\n", cmdType));
        #if (MEDIA_TRACELOG == TRUE)
        Media_TraceLogRecordReadUnexpectedError(pRRJob, NULL, 0x87);
        #endif
        #if (MEDIA_BYPASS_ASSERT==TRUE)
        pRRJob->reqHdr.status |= FIO_S_ASSERT_ERR;
        #else
        ASSERT(0);
        #endif
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    Vth tracking bit counts with level masks

    @param[in]  VTINFO
**/
//-----------------------------------------------------------------------------
void Vth_BitCountWithLevelMasks(FioJob_t* pRRJob,VTInfo_t* pVTInfo)
{
    uint8_t* maskData[VT_MAX_SSRMASK_CNT];
    uint8_t* readData;
    uint8_t  dataNum, dataOffset, idx, cellNum;
    uint8_t  plane, planeS, planeE, lmut;
    uint32_t CountOne;
    // XorCQJobInfo_t *pXorJob=NULL;

    lmut    = RR_SLC_JOB(pRRJob)? (VT_PAGE_SLC):(pVTInfo->errPaa.fields.page % gNfInfo.bitsPerCell);

    //planeS  = planeE = pVTInfo->errPaa.fields.plane;///VT_TYPE_BVD
    planeS  = planeE = 0;                             ///reduce ddr

    cellNum = VT_CELL_NUM;
    pVTInfo->ExtDR = 0;

    #if (VT_DEBUG == TRUE)
    D_PRINTF("BitCnt%d[%d] VTInfo[%d] lmut:%d\n",HalCpu_GetCoreId(),pRRJob->fid,pVTInfo->fid,lmut);
    #endif
    for (plane = planeS; plane <= planeE; plane++)
    {
        for (idx = 0; idx < VT_MAX_SSRMASK_CNT; idx++)
        {
            maskData[idx] = &pVTInfo->ssrMask[plane][idx * HAU_LONGMODE_SIZE];
            //D_PRINTF("BitCnt maskData idx:%d\n",idx);
            //Debug_DumpMemU32((uint32_t) maskData[idx], 0x10);//HAU_LONGMODE_SIZE
        }

        if (pRRInfo->rrState[pRRJob->fid]==VT_STATE_BIT_OPERATION_FS)
        {
            /* Low page & Slc no Fr      */
            if( (lmut==0)||(lmut==VT_PAGE_SLC) )
                return;

            /* Mid/Up page Fr : CountOne */
            // HalXor_ProcReq(cXorBitCountCmd, 0, 0, (uint64_t)maskData[0], HAU_LONGMODE_SIZE, 1, 0, dmac_CntOne, 0, 0, 0, 0, Media_ProcXorCb);
            // pXorJob = xorTrkInfo.tail[XOR_CQ_POOL_WAIT];///pXorJob pool assign after HalXor_ProcReq before HalXor_UpdateJobStatus///
            // while (xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT])  HalXor_UpdateJobStatus(pXorQueueMgr);
            // CountOne       = pXorJob->jobParam.callBackArg[0];
            CountOne = ReadRetry_DmacBitOperation(dmac_XorBitCountCmd, dmac_CntOne, 0, 0, (uint64_t)maskData[0], HAU_LONGMODE_SIZE, pRRJob);

            pVTInfo->ExtDR = ( CountOne>(HAU_LONGMODE_SIZE*13/2) )? TRUE : FALSE ; ///HAU_LONGMODE_SIZE*8(B)*13/16=HAU_LONGMODE_SIZE*13/2///
            if ( pVTInfo->ExtDR==TRUE )
                Debug_Log(cLogMedia,cLogInfo,("BitCnt%d[%d] ExtDR:%d lmut:%d\n",HalCpu_GetCoreId(),pRRJob->fid,pVTInfo->ExtDR,lmut));

            #if (VT_DEBUG == TRUE)
            D_PRINTF("BitCnt ExtDR:%d CountOne:%d/%d\n",pVTInfo->ExtDR,CountOne,HAU_LONGMODE_SIZE*13/2);
            #endif
        }
        else
        {
            for (dataNum = 0; dataNum < cellNum; dataNum++)
            {
                dataOffset = dataNum;
                readData   = &pVTInfo->shiftRead[plane][dataNum * HAU_LONGMODE_SIZE];
                //D_PRINTF("BitCnt readData dataNum:%d\n",dataNum);
                //Debug_DumpMemU32((uint32_t) readData, 0x10);//HAU_LONGMODE_SIZE
                switch (lmut)
                {
                    case VT_PAGE_SLC:
                    case VT_PAGE_LOWER:
                        /* Dr  Valley : ShiftRead : CountOne      (Low)       */
                        /* Slc Valley : ShiftRead : CountOne      (Slc)       */
                        // HalXor_ProcReq(cXorBitCountCmd, 0, 0, (uint64_t)readData, HAU_LONGMODE_SIZE, 1, 0, dmac_CntOne, 0, 0, 0, 0, Media_ProcXorCb);
                        // pXorJob = xorTrkInfo.tail[XOR_CQ_POOL_WAIT];///pXorJob pool assign after HalXor_ProcReq before HalXor_UpdateJobStatus///
                        // while (xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT])  HalXor_UpdateJobStatus(pXorQueueMgr);
                        // pVTInfo->cellVal[VT_VALLEY_0][dataOffset]=pXorJob->jobParam.callBackArg[0];
                        pVTInfo->cellVal[VT_VALLEY_0][dataOffset] = ReadRetry_DmacBitOperation(dmac_XorBitCountCmd, dmac_CntOne, 0, 0, (uint64_t)readData, HAU_LONGMODE_SIZE, pRRJob);

                        #if (VT_DEBUG == TRUE)
                        D_PRINTF("BitCnt D/Slc cellVal[%d][%d]:%d\n",VT_VALLEY_0,dataOffset,pVTInfo->cellVal[VT_VALLEY_0][dataOffset]);
                        #endif

                        break;

                    case VT_PAGE_MIDDLE:
                    case VT_PAGE_UPPER:
                        /* Ar Valley : Bs & ShiftRead : CountOne (Mid)       */
                        /* Br Valley : Ds & ShiftRead : CountOne (Up )       */
                        // HalXor_ProcReq(cXorGeneralCmd, (uint64_t)maskData[0], (uint64_t)readData, (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, 1, 0, 0, dmac_And, 0, 0, 0, Media_ProcXorCb);
                        // while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
                        ReadRetry_DmacBitOperation(dmac_XorGeneralCmd, dmac_And, (uint64_t)maskData[0], (uint64_t)readData, (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, pRRJob);

                        // HalXor_ProcReq(cXorBitCountCmd, 0, 0, (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, 1, 0, dmac_CntOne, 0, 0, 0, 0, Media_ProcXorCb);
                        // pXorJob = xorTrkInfo.tail[XOR_CQ_POOL_WAIT];///pXorJob pool assign after HalXor_ProcReq before HalXor_UpdateJobStatus///
                        // while (xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT])  HalXor_UpdateJobStatus(pXorQueueMgr);
                        // pVTInfo->cellVal[VT_VALLEY_0][dataOffset]=pXorJob->jobParam.callBackArg[0];
                        pVTInfo->cellVal[VT_VALLEY_0][dataOffset] = ReadRetry_DmacBitOperation(dmac_XorBitCountCmd, dmac_CntOne, 0, 0, (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, pRRJob);

                        #if (VT_DEBUG == TRUE)
                        D_PRINTF("BitCnt A/B cellVal[%d][%d]:%d\n",VT_VALLEY_0,dataOffset,pVTInfo->cellVal[VT_VALLEY_0][dataOffset]);
                        #endif

                        /* Cr Valley : (Bs ^ Ds) & ShiftRead : CountOne (Mid)*/
                        /* Er Valley : (Ds ^ Fs) & ShiftRead : CountOne (Up )*/
                        // HalXor_ProcReq(cXorGeneralCmd, (uint64_t)maskData[0], (uint64_t)maskData[1], (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, 1, 0, 0, dmac_Xor, 0, 0, 0, Media_ProcXorCb);
                        // while (xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT])  HalXor_UpdateJobStatus(pXorQueueMgr);
                        ReadRetry_DmacBitOperation(dmac_XorGeneralCmd, dmac_Xor, (uint64_t)maskData[0], (uint64_t)maskData[1], (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, pRRJob);

                        // HalXor_ProcReq(cXorGeneralCmd, (uint64_t)gWorkBuf, (uint64_t)readData, (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, 1, 0, 0, dmac_And, 0, 0, 0, Media_ProcXorCb);
                        // while (xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT])  HalXor_UpdateJobStatus(pXorQueueMgr);
                        ReadRetry_DmacBitOperation(dmac_XorGeneralCmd, dmac_And, (uint64_t)gWorkBuf, (uint64_t)readData, (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, pRRJob);

                        // HalXor_ProcReq(cXorBitCountCmd, 0, 0, (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, 1, 0, dmac_CntOne, 0, 0, 0, 0, Media_ProcXorCb);
                        // pXorJob = xorTrkInfo.tail[XOR_CQ_POOL_WAIT];///pXorJob pool assign after HalXor_ProcReq before HalXor_UpdateJobStatus///
                        // while (xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT])  HalXor_UpdateJobStatus(pXorQueueMgr);
                        // pVTInfo->cellVal[VT_VALLEY_1][dataOffset]=pXorJob->jobParam.callBackArg[0];
                        pVTInfo->cellVal[VT_VALLEY_1][dataOffset] = ReadRetry_DmacBitOperation(dmac_XorBitCountCmd, dmac_CntOne, 0, 0, (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, pRRJob);

                        #if (VT_DEBUG == TRUE)
                        D_PRINTF("BitCnt C/E cellVal[%d][%d]:%d\n",VT_VALLEY_1,dataOffset,pVTInfo->cellVal[VT_VALLEY_1][dataOffset]);
                        #endif

                        /* Fr Valley : (~Ds) & ShiftRead : CountOne          */
                        /* Gr Valley : (~Fs) & ShiftRead : CountOne          */
                        // HalXor_ProcReq(cXorGeneralCmd, (uint64_t)maskData[1], (uint64_t)gInversMask, (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, 1, 0, 0, dmac_Xor, 0, 0, 0, Media_ProcXorCb);
                        // while (xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT])  HalXor_UpdateJobStatus(pXorQueueMgr);
                        ReadRetry_DmacBitOperation(dmac_XorGeneralCmd, dmac_Xor, (uint64_t)maskData[1], (uint64_t)gInversMask, (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, pRRJob);

                        // HalXor_ProcReq(cXorGeneralCmd, (uint64_t)gWorkBuf, (uint64_t)readData, (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, 1, 0, 0, dmac_And, 0, 0, 0, Media_ProcXorCb);
                        // while (xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT])  HalXor_UpdateJobStatus(pXorQueueMgr);
                        ReadRetry_DmacBitOperation(dmac_XorGeneralCmd, dmac_And, (uint64_t)gWorkBuf, (uint64_t)readData, (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, pRRJob);

                        // HalXor_ProcReq(cXorBitCountCmd, 0, 0, (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, 1, 0, dmac_CntOne, 0, 0, 0, 0, Media_ProcXorCb);
                        // pXorJob = xorTrkInfo.tail[XOR_CQ_POOL_WAIT];///pXorJob pool assign after HalXor_ProcReq before HalXor_UpdateJobStatus///
                        // while (xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT])  HalXor_UpdateJobStatus(pXorQueueMgr);
                        // pVTInfo->cellVal[VT_VALLEY_2][dataOffset]=pXorJob->jobParam.callBackArg[0];
                        pVTInfo->cellVal[VT_VALLEY_2][dataOffset] = ReadRetry_DmacBitOperation(dmac_XorBitCountCmd, dmac_CntOne, 0, 0, (uint64_t)gWorkBuf, HAU_LONGMODE_SIZE, pRRJob);

                        #if (VT_DEBUG == TRUE)
                        D_PRINTF("BitCnt F/G cellVal[%d][%d]:%d\n",VT_VALLEY_2,dataOffset,pVTInfo->cellVal[VT_VALLEY_2][dataOffset]);
                        #endif

                        break;

                    case VT_PAGE_NUM:
                    default:
                        break;
                }
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Vth tracking calculate shift value

    @param[in]  minPnt, pDelta, type

    @return shiftV
**/
//-----------------------------------------------------------------------------
int32_t Vth_CalculateShiftValue(uint32_t minPnt, int32_t *pDelta, uint8_t levelNum, uint8_t ExtDR, uint16_t Die)
{
    int32_t shiftV,DacStep,divisor;
    int32_t delta_left,delta_min,delta_right;
    int32_t Vmin;
    int8_t  DeltaShift_A=0;
    int8_t* pAReadLevelByDie;

    /*        DAC                                                            */
    /*        Step             delta_left - delta_right                      */
    /* Vmin + ---- * ----------------------------------------------------    */
    /*          2    (delta_left - delta_min) + (delta_right - delta_min)    */
    /*                                                                       */
    /*  convert in order to minimize calculation error                       */
    /*                                                                       */
    /* {             DACStep  * ( delta_left - delta_right )             }   */
    /* {Vmin*2 + ---------------------------------------------------- + 1}/2 */
    /* {         (delta_left - delta_min) + (delta_right - delta_min)    }   */

    switch (levelNum)
    {
        case VT_LEVEL_A:
            DacStep  = VT_DACSTEP_08;
            #if (LOADER == DISABLE)
            /// Compensate Aread for making of Aread>0, smAReadLevelByDie[Die] should be>0   ///
            /// Need Use (int8_t) for +/-value because (int8_t)0xE8=-24 (int16_t)0x00E8=+232 ///
            pAReadLevelByDie=(int8_t*)smAReadLevelByDie;
            DeltaShift_A = (int8_t)pAReadLevelByDie[Die] + (int8_t)gVthTrackShift_A[0];

            if ( (DeltaShift_A<0)&&(pAReadLevelByDie[Die]>0) )
            {
                Vmin = (int8_t)gVthTrackShift_A[minPnt] - (int8_t)DeltaShift_A;
                Debug_Log(cLogMedia,cLogInfo,("Compensate A Vmin[%d]0x%2x.0x%2x AReadLevel[%d]:0x%2x Delta_A:0x%2x\n",
                          minPnt,Vmin,(Vmin+DacStep),Die,pAReadLevelByDie[Die],DeltaShift_A));
            }
            else
            #endif
            {
                Vmin = gVthTrackShift_A[minPnt];
            }

            #if (VT_DEBUG == TRUE)
            D_PRINTF("VthShiftValue A Vmin[%d]0x%2x.0x%2x\n",minPnt,Vmin,gVthTrackShift_A[minPnt+1]);
            #endif
            break;

        case VT_LEVEL_B:
            DacStep  = VT_DACSTEP_16;
            Vmin = gVthTrackShift_B[minPnt];
            #if (VT_DEBUG == TRUE)
            D_PRINTF("VthShiftValue B Vmin[%d]0x%2x.0x%2x\n",minPnt,Vmin,gVthTrackShift_B[minPnt+1]);
            #endif
            break;

        case VT_LEVEL_C:
            DacStep  = VT_DACSTEP_16;
            Vmin = gVthTrackShift_C[minPnt];
            #if (VT_DEBUG == TRUE)
            D_PRINTF("VthShiftValue C Vmin[%d]0x%2x.0x%2x\n",minPnt,Vmin,gVthTrackShift_C[minPnt+1]);
            #endif
            break;

        case VT_LEVEL_D:
            DacStep  = VT_DACSTEP_16;
            Vmin = gVthTrackShift_D[minPnt];
            #if (VT_DEBUG == TRUE)
            D_PRINTF("VthShiftValue D Vmin[%d]0x%2x.0x%2x\n",minPnt,Vmin,gVthTrackShift_D[minPnt+1]);
            #endif
            break;

        case VT_LEVEL_E:
            DacStep  = VT_DACSTEP_16;
            if(ExtDR==TRUE) Vmin = gVthTrackShiftDR_E[minPnt];
            else            Vmin = gVthTrackShift_E[minPnt];
            #if (VT_DEBUG == TRUE)
            D_PRINTF("VthShiftValue E Vmin[%d]0x%2x.0x%2x\n",minPnt,Vmin,gVthTrackShift_E[minPnt+1]);
            #endif
            break;

        case VT_LEVEL_F:
            DacStep  = VT_DACSTEP_16;
            if(ExtDR==TRUE) Vmin = gVthTrackShiftDR_F[minPnt];
            else            Vmin = gVthTrackShift_F[minPnt];
            #if (VT_DEBUG == TRUE)
            D_PRINTF("VthShiftValue F Vmin[%d]0x%2x.0x%2x\n",minPnt,Vmin,gVthTrackShift_F[minPnt+1]);
            #endif
            break;

        case VT_LEVEL_G:
            DacStep  = VT_DACSTEP_16;
            if(ExtDR==TRUE) Vmin = gVthTrackShiftDR_G[minPnt];
            else            Vmin = gVthTrackShift_G[minPnt];
            #if (VT_DEBUG == TRUE)
            D_PRINTF("VthShiftValue G Vmin[%d]0x%2x.0x%2x\n",minPnt,Vmin,gVthTrackShift_G[minPnt+1]);
            #endif
            break;

        case VT_LEVEL_S:
            DacStep  = VT_DACSTEP_16;
            Vmin = gVthTrackShift_S[minPnt];
            #if (VT_DEBUG == TRUE)
            D_PRINTF("VthShiftValue S Vmin[%d]0x%2x.0x%2x\n",minPnt,Vmin,gVthTrackShift_S[minPnt+1]);
            #endif
            break;

        default :
            D_PRINTF("VthShiftValue err minPnt:%d levelNum:%d\n",minPnt,levelNum);
            break;
    }

    delta_left  = pDelta[minPnt - 1];
    delta_min   = pDelta[minPnt + 0];
    delta_right = pDelta[minPnt + 1];

    /* minPnt at endpoint need set delta_left & delta_right  */
    if(minPnt==0)
        delta_left=pDelta[minPnt + 1] + 4*pDelta[minPnt + 0];
    else if(minPnt==(VT_ValleySearch_Idx*VT_DELTA_NUM-1))
        delta_right=pDelta[minPnt - 1] + 4*pDelta[minPnt + 0];

    divisor = (delta_left - delta_min) + (delta_right - delta_min);
    #if (VT_DEBUG == TRUE)
    D_PRINTF("VthShiftValue delta_min[0x%x.0x%x.0x%x]\n",delta_left,delta_min,delta_right);
    #endif

    if (divisor != 0)
    {
        shiftV  = Vmin * 2 + DacStep; /* Vmin */
        shiftV += DacStep * (delta_left - delta_right) / divisor;
        shiftV  = (shiftV + 1) / 2; /* set round bit and div by 2 */
    }
    else
    {
        shiftV = Vmin + DacStep / 2; /*Vmin*/
    }

    return shiftV;
}
#endif

#if (RR_SOFT_DECODE)
static RRStatus_t SB_HSB_2Type_ReRead(FioJob_t* pRRJob)
{
    if (gHsbUsed)
    {
        return RR_RET_POSTPONE;
    }
    else
    {
        // Debug_Log(cLogMedia, cLogDebug, ("[HSB] FID|%d\n", pRRJob->fid));
        uint8_t auFmt = pRRJob->reqHdr.auFmt;
        pRRInfo->rrState[pRRJob->fid] = RR_STATE_CREATE;

        ///Change AU FORMAT, decode type change to ReadRetry
        if (RR_SLC_JOB(pRRJob))
        {
            pRRJob->reqHdr.auFmt = cMediaAuFmtHsbRetry4KBAux;
        }
        else
        {
            #if (METADATA_FUNC_SUPPORT)
            if (auFmt == cMediaAuFmtE2e512BAux || auFmt == cMediaAuFmtE2e4KBAux)
                pRRJob->reqHdr.auFmt = cMediaAuFmtHsbRetry4KBAux;
            else if (auFmt == cMediaAuFmtE2e4KBAux8BHMeta)
                pRRJob->reqHdr.auFmt = cMediaAuFmtHsbRetry4KBAux8BHMeta;
            else
                pRRJob->reqHdr.auFmt = cMediaAuFmtHsbRetry4KBAux64BHMeta;
            #else
            pRRJob->reqHdr.auFmt = cMediaAuFmtHsbRetry4KBAux;
            #endif
        }

        //// MMH = 0
        if (pRRJob->sq.flag & FIO_F_AUX)
        {
            MEM_CLR(gHSbDecodeBuf, NAND_PAGE_SIZE);
            pRRJob->sq.bufAddr = (uint64_t)gHSbDecodeBuf >> 2;
        }

        gHsbUsed = TRUE;

        return RR_RET_CONTINUE;
    }
}

static RRStatus_t SB_FSB_DeepRetry(FioJob_t* pRRJob)
{
    if (gDeepRetryUsed)
    {
        if (gDeepRetryFid == pRRJob->fid)
        {
            uint8_t readCnt = (RR_SLC_JOB(pRRJob)) ? MAX_DEEPRETRY_SLC_READ_NUM : MAX_DEEPRETRY_READ_NUM;

            if (gDeepRetryNum < readCnt)
            {
                pRRInfo->rrState[pRRJob->fid] = RR_STATE_CREATE;
                return RR_RET_CONTINUE;
            }
            else
            {
                Debug_Log(cLogMedia, cLogError, ("[Deep R] Wrong State FID|%d.DeepNum|%d\n", pRRJob->fid, gDeepRetryNum));
                #if (MEDIA_TRACELOG == TRUE)
                Media_TraceLogRecordReadUnexpectedError(pRRJob, NULL, 0x88);
                #endif
                #if (MEDIA_BYPASS_ASSERT==TRUE)
                pRRJob->reqHdr.status |= FIO_S_ASSERT_ERR;
                #else
                ASSERT(0);
                #endif
                return RR_RET_CONTINUE;
            }
        }
        else
        {
            return RR_RET_POSTPONE;
        }
    }
    else
    {
        gDeepRetryFid  = pRRJob->fid;
        gDeepRetryUsed = TRUE;

        //// IN RAID XOR Fail case, buffer is already allocated inclued AUX.
        if ((pRRJob->sq.flag & FIO_F_AUX) && (!(pRRInfo->rrFlag[pRRJob->fid] & RR_F_XOR_RETRY)))
        {
            // Debug_Log(cLogMedia, cLogInfo, ("SET AUX BUFFER\n"));
            MEM_CLR(gFSbDecodeBuf, NAND_PAGE_SIZE);
            pRRJob->sq.bufAddr = (uint64_t)gFSbDecodeBuf >> 2;
        }

        pRRInfo->rrState[pRRJob->fid] = RR_STATE_CREATE;

        return RR_RET_CONTINUE;
    }
}

static RRStatus_t SB_FSB_GenIdx(FioJob_t* pRRJob)
{
    HalEcu_TriggerDeepRetryStart(ECU_DRT_EXT_MEM_ENTRY, cEcuDrtStartBinIndexGen);

    pRRInfo->rrState[pRRJob->fid] = SB_STATE_FSB_BIN_IDX_GEN_WAIT;
    return RR_RET_HALT;
}

#if (LOADER == DISABLE)
#if ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0))
static RRStatus_t SB_FSB_Decode(FioJob_t* pRRJob)
{
    uint8_t llrRec;

    if (RR_SLC_JOB(pRRJob)) llrRec = SB_DeepRetry_Low;
    else                    llrRec = M_PAA_TO_SUBPAGES(pRRJob->sq.paaAddr);

    IpcAdminCmdEntry_t* pEntry = NULL;

    if ((pEntry = (IpcAdminCmdEntry_t*)HALIPCC_REQ_PQ_ENTRY(gBeIpccSqMgr[cBwBy_SqSyncCmd], sizeof(IpcAdminCmdEntry_t))) != NULL)
    {
        pEntry->internal.opc    = cIpcOpcBeSbFsbDecode;
        pEntry->internal.msg[0] = MEDA_NUMBER;
        pEntry->internal.msg[1] = pRRJob->fid;
        pEntry->internal.msg[2] = ECU_DRT_EXT_MEM_ENTRY;
        pEntry->internal.msg[3] = llrRec;
        pEntry->internal.msg[4] = (pRRJob->pRRData->PE3kIdx == (MAX_PE_IDX - 1)) ? 1 : 0;

        HALIPCC_UPDT_PQ_WR_PTR(gBeIpccSqMgr[cBwBy_SqSyncCmd], sizeof(IpcAdminCmdEntry_t));
    }

    pRRInfo->rrState[pRRJob->fid] = SB_STATE_FSB_DECODE_WAIT;
    return RR_RET_HALT;
}
#elif (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
static RRStatus_t SB_FSB_Decode(FioJob_t* pRRJob)
{
    uint8_t   llrRec;
    FsbInfo_t value;

    if (RR_SLC_JOB(pRRJob)) llrRec = SB_DeepRetry_Low;
    else                    llrRec = M_PAA_TO_SUBPAGES(pRRJob->sq.paaAddr);

    value.dw0         = 0;
    value.op          = SB_DeepRetry_DECODE;
    value.cpuId       = MEDA_NUMBER;
    value.entry       = ECU_DRT_EXT_MEM_ENTRY;
    value.llr         = llrRec;
    value.peInterval  = (pRRJob->pRRData->PE3kIdx == (MAX_PE_IDX - 1)) ? 1 : 0;
    value.llrtableCnt = 0;
    SB_FSB_PushLlr(value);

    pRRInfo->rrState[pRRJob->fid] = SB_STATE_FSB_DECODE_WAIT;
    return RR_RET_HALT;
}

FsbInfo_t SB_FSB_PopLlr(void)
{
    FsbInfo_t value;

    #if (MEDIA_BYPASS_ASSERT==FALSE)
    ASSERT(gFsbLlrCnt != 0);
    #endif
    gFsbLlrCnt--;
    value = gFsbLlrUsed[gFsbLlrHeadIdx];
    if(++gFsbLlrHeadIdx >= BE_CPU_NUM) gFsbLlrHeadIdx = 0;
    return value;
}

void SB_FSB_PushLlr(FsbInfo_t value)
{
    #if (MEDIA_BYPASS_ASSERT==FALSE)
    ASSERT(gFsbLlrCnt < BE_CPU_NUM);
    #endif
    gFsbLlrUsed[gFsbLlrTailIdx] = value;
    gFsbLlrCnt++;
    if(++gFsbLlrTailIdx >= BE_CPU_NUM) gFsbLlrTailIdx = 0;
}
#endif

#else
static RRStatus_t SB_FSB_Decode(FioJob_t* pRRJob)
{
    uint8_t   llrRec, peIdx;
    FsbInfo_t value;

    if (RR_SLC_JOB(pRRJob)) llrRec = SB_DeepRetry_Low;
    else                    llrRec = M_PAA_TO_SUBPAGES(pRRJob->sq.paaAddr);

    peIdx = (pRRJob->pRRData->PE3kIdx == (MAX_PE_IDX - 1)) ? 1 : 0;

    ReadRetry_DeepRetryLLRLUT(llrRec, (peIdx * MAX_LLRTABLE_CNT + 0), 7);

    EcuDecDeepRetryStatusEntry_t pDoneStt;
    pDoneStt.dw = 0;
    HalEcu_TriggerDeepRetryStart(ECU_DRT_EXT_MEM_ENTRY, cEcuDrtStartDecoding);

    while (TRUE)
    {
        HalEcu_GetDeepRetryDoneStatus(&pDoneStt, ECU_DRT_EXT_MEM_ENTRY);

        if (pDoneStt.field.DEC_DONE)
        {
            Debug_Log(cLogMedia, cLogInfo, ("Deep Retry - DEC Done Stauts : 0x%x\n", pDoneStt.dw)); //[0] DEC [1] BIDX [4] HIST
            break;
        }
    }

    EcuDeepRetryStatus_t pDrtStatus;
    HalEcu_GetDeepRetryDecodingStatus(ECU_DRT_EXT_MEM_ENTRY, &pDrtStatus);

    if ((pDrtStatus.field.generalInfo.successOrFail.STATUS_CODE == FCT_ERC_DECODE_FAIL) && (pDrtStatus.field.statusMessage.successOrFail.RETRY_DEC_RESULT_CW0))
    {
        gDecodeFail = TRUE;
    }

    gDecodeDone = TRUE;

    pRRInfo->rrState[pRRJob->fid] = SB_STATE_FSB_DECODE_WAIT;
    return RR_RET_HALT;
}

#endif

#if ((LOADER == ENABLE)) || ((LOADER == DISABLE) && (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))
DRAM_CODE void ReadRetry_DeepRetryLLRLUT(uint8_t subPage, uint8_t llrTableCnt, uint8_t X_Read)
{
    if(subPage == 0)
    {
        switch (llrTableCnt)
        {
            case 0:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1+++++
                HalEcu_ProgDeepRetryLlrLut(8, 0x10);  //-15, S1++++
                HalEcu_ProgDeepRetryLlrLut(10, 0x10); //-15, S1+++
                HalEcu_ProgDeepRetryLlrLut(13, 0x16); //-9,  S1++
                HalEcu_ProgDeepRetryLlrLut(6, 0x19);  //-6,  S1+
                HalEcu_ProgDeepRetryLlrLut(4, 0x1C);  //-3,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1E);  //-1,  W1
                HalEcu_ProgDeepRetryLlrLut(1, 0x02);  //2,   W0
                HalEcu_ProgDeepRetryLlrLut(3, 0x04);  //4,   S0
                HalEcu_ProgDeepRetryLlrLut(5, 0x07);  //7,   S0+
                HalEcu_ProgDeepRetryLlrLut(11, 0x0A); //10,  S0++
                HalEcu_ProgDeepRetryLlrLut(7, 0x0F);  //15,  S0+++
                HalEcu_ProgDeepRetryLlrLut(9, 0x0F);  //15,  S0++++
                HalEcu_ProgDeepRetryLlrLut(12, 0x0F); //15,  S0+++++
                break;
            }
            case 1:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1+++++
                HalEcu_ProgDeepRetryLlrLut(8, 0x10);  //-15, S1++++
                HalEcu_ProgDeepRetryLlrLut(10, 0x10); //-15, S1+++
                HalEcu_ProgDeepRetryLlrLut(13, 0x14); //-11, S1++
                HalEcu_ProgDeepRetryLlrLut(6, 0x17);  //-8,  S1+
                HalEcu_ProgDeepRetryLlrLut(4, 0x1A);  //-5,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1D);  //-2,  W1
                HalEcu_ProgDeepRetryLlrLut(1, 0x01);  //1,   W0
                HalEcu_ProgDeepRetryLlrLut(3, 0x04);  //4,   S0
                HalEcu_ProgDeepRetryLlrLut(5, 0x07);  //7,   S0+
                HalEcu_ProgDeepRetryLlrLut(11, 0x0A); //10,  S0++
                HalEcu_ProgDeepRetryLlrLut(7, 0x0E);  //14,  S0+++
                HalEcu_ProgDeepRetryLlrLut(9, 0x0E);  //14,  S0++++
                HalEcu_ProgDeepRetryLlrLut(12, 0x0F); //15,  S0+++++
                break;
            }
            case 2:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1+++++
                HalEcu_ProgDeepRetryLlrLut(8, 0x10);  //-15, S1++++
                HalEcu_ProgDeepRetryLlrLut(10, 0x10); //-15, S1+++
                HalEcu_ProgDeepRetryLlrLut(13, 0x14); //-11, S1++
                HalEcu_ProgDeepRetryLlrLut(6, 0x18);  //-7,  S1+
                HalEcu_ProgDeepRetryLlrLut(4, 0x1A);  //-5,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1D);  //-2,  W1
                HalEcu_ProgDeepRetryLlrLut(1, 0x01);  //1,   W0
                HalEcu_ProgDeepRetryLlrLut(3, 0x04);  //4,   S0
                HalEcu_ProgDeepRetryLlrLut(5, 0x07);  //7,   S0+
                HalEcu_ProgDeepRetryLlrLut(11, 0x0A); //10,  S0++
                HalEcu_ProgDeepRetryLlrLut(7, 0x0E);  //14,  S0+++
                HalEcu_ProgDeepRetryLlrLut(9, 0x0F);  //15,  S0++++
                HalEcu_ProgDeepRetryLlrLut(12, 0x0F); //15,  S0+++++
                break;
            }
            case 3:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1+++++
                HalEcu_ProgDeepRetryLlrLut(8, 0x10);  //-15, S1++++
                HalEcu_ProgDeepRetryLlrLut(10, 0x10); //-15, S1+++
                HalEcu_ProgDeepRetryLlrLut(13, 0x16); //-9,  S1++
                HalEcu_ProgDeepRetryLlrLut(6, 0x19);  //-6,  S1+
                HalEcu_ProgDeepRetryLlrLut(4, 0x1C);  //-3,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1E);  //-1,  W1
                HalEcu_ProgDeepRetryLlrLut(1, 0x02);  //2,   W0
                HalEcu_ProgDeepRetryLlrLut(3, 0x04);  //4,   S0
                HalEcu_ProgDeepRetryLlrLut(5, 0x06);  //6,   S0+
                HalEcu_ProgDeepRetryLlrLut(11, 0x0A); //10,  S0++
                HalEcu_ProgDeepRetryLlrLut(7, 0x0D);  //13,  S0+++
                HalEcu_ProgDeepRetryLlrLut(9, 0x0E);  //14,  S0++++
                HalEcu_ProgDeepRetryLlrLut(12, 0x0D); //13,  S0+++++
                break;
            }
            case 4:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1+++++
                HalEcu_ProgDeepRetryLlrLut(8, 0x10);  //-15, S1++++
                HalEcu_ProgDeepRetryLlrLut(10, 0x10); //-15, S1+++
                HalEcu_ProgDeepRetryLlrLut(13, 0x14); //-11, S1++
                HalEcu_ProgDeepRetryLlrLut(6, 0x17);  //-8,  S1+
                HalEcu_ProgDeepRetryLlrLut(4, 0x1A);  //-5,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1D);  //-2,  W1
                HalEcu_ProgDeepRetryLlrLut(1, 0x01);  //1,   W0
                HalEcu_ProgDeepRetryLlrLut(3, 0x04);  //4,   S0
                HalEcu_ProgDeepRetryLlrLut(5, 0x07);  //7,   S0+
                HalEcu_ProgDeepRetryLlrLut(11, 0x0B); //11,  S0++
                HalEcu_ProgDeepRetryLlrLut(7, 0x0F);  //15,  S0+++
                HalEcu_ProgDeepRetryLlrLut(9, 0x0F);  //15,  S0++++
                HalEcu_ProgDeepRetryLlrLut(12, 0x0F); //15,  S0+++++
                break;
            }
            case 5:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1+++++
                HalEcu_ProgDeepRetryLlrLut(8, 0x10);  //-15, S1++++
                HalEcu_ProgDeepRetryLlrLut(10, 0x10); //-15, S1+++
                HalEcu_ProgDeepRetryLlrLut(13, 0x15); //-10, S1++
                HalEcu_ProgDeepRetryLlrLut(6, 0x18);  //-7,  S1+
                HalEcu_ProgDeepRetryLlrLut(4, 0x1B);  //-4,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1D);  //-2,  W1
                HalEcu_ProgDeepRetryLlrLut(1, 0x01);  //1,   W0
                HalEcu_ProgDeepRetryLlrLut(3, 0x04);  //4,   S0
                HalEcu_ProgDeepRetryLlrLut(5, 0x07);  //7,   S0+
                HalEcu_ProgDeepRetryLlrLut(11, 0x0A); //10,  S0++
                HalEcu_ProgDeepRetryLlrLut(7, 0x0F);  //15,  S0+++
                HalEcu_ProgDeepRetryLlrLut(9, 0x0F);  //15,  S0++++
                HalEcu_ProgDeepRetryLlrLut(12, 0x0F); //15,  S0+++++
                break;
            }
            default :
            {
                #if (MEDIA_BYPASS_ASSERT==FALSE)
                ASSERT(0);
                #endif
                break;
            }
        }
    }
    else if (subPage == 1)
    {
        switch (llrTableCnt)
        {
            case 0:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1++
                HalEcu_ProgDeepRetryLlrLut(10, 0x16); //-9,  S1+
                HalEcu_ProgDeepRetryLlrLut(6, 0x19);  //-6,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1C);  //-3,  W1
                HalEcu_ProgDeepRetryLlrLut(3, 0x1E);  //-1,  W0
                HalEcu_ProgDeepRetryLlrLut(7, 0x03);  //3,   S0
                HalEcu_ProgDeepRetryLlrLut(11, 0x06); //6,   S0+
                HalEcu_ProgDeepRetryLlrLut(12, 0x0A); //10,  S0++
                HalEcu_ProgDeepRetryLlrLut(14, 0x0A); //10,  S0++
                HalEcu_ProgDeepRetryLlrLut(8, 0x06);  //6,   S0+
                HalEcu_ProgDeepRetryLlrLut(4, 0x04);  //4,   S0
                HalEcu_ProgDeepRetryLlrLut(1, 0x01);  //1,   W0
                HalEcu_ProgDeepRetryLlrLut(5, 0x1D);  //-2,  W1
                HalEcu_ProgDeepRetryLlrLut(9, 0x1A);  //-5,  S1
                HalEcu_ProgDeepRetryLlrLut(13, 0x17); //-8,  S1+
                HalEcu_ProgDeepRetryLlrLut(15, 0x13); //-12, S1++
                HalEcu_ProgDeepRetryLlrLut(31, 0x10); //-15, S1+++
                HalEcu_ProgDeepRetryLlrLut(16, 0x17); //-8,  S1++
                HalEcu_ProgDeepRetryLlrLut(26, 0x1A); //-5,  S1+
                HalEcu_ProgDeepRetryLlrLut(22, 0x1C); //-3,  S1
                HalEcu_ProgDeepRetryLlrLut(18, 0x1E); //-1,  W1
                HalEcu_ProgDeepRetryLlrLut(19, 0x02); //2,   W0
                HalEcu_ProgDeepRetryLlrLut(23, 0x05); //5,   S0
                HalEcu_ProgDeepRetryLlrLut(27, 0x07); //7,   S0+
                HalEcu_ProgDeepRetryLlrLut(28, 0x0C); //12,  S0++
                HalEcu_ProgDeepRetryLlrLut(30, 0x0F); //15,  S0+++
                break;
            }
            case 1:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1++
                HalEcu_ProgDeepRetryLlrLut(10, 0x15); //-10,  S1+
                HalEcu_ProgDeepRetryLlrLut(6, 0x18);  //-7,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1B);  //-4,  W1
                HalEcu_ProgDeepRetryLlrLut(3, 0x1E);  //-1,   W0
                HalEcu_ProgDeepRetryLlrLut(7, 0x02);  //2,   S0
                HalEcu_ProgDeepRetryLlrLut(11, 0x05); //5,   S0+
                HalEcu_ProgDeepRetryLlrLut(12, 0x09); //9,  S0++
                HalEcu_ProgDeepRetryLlrLut(14, 0x0B); //11,  S0++
                HalEcu_ProgDeepRetryLlrLut(8, 0x09);  //9,   S0+
                HalEcu_ProgDeepRetryLlrLut(4, 0x06);  //6,   S0
                HalEcu_ProgDeepRetryLlrLut(1, 0x03);  //3,   W0
                HalEcu_ProgDeepRetryLlrLut(5, 0x1E);  //-1,  W1
                HalEcu_ProgDeepRetryLlrLut(9, 0x1A);  //-5,  S1
                HalEcu_ProgDeepRetryLlrLut(13, 0x17); //-8,  S1+
                HalEcu_ProgDeepRetryLlrLut(15, 0x14); //-11, S1++
                HalEcu_ProgDeepRetryLlrLut(31, 0x11); //-14, S1+++
                HalEcu_ProgDeepRetryLlrLut(16, 0x14); //-11, S1++
                HalEcu_ProgDeepRetryLlrLut(26, 0x19); //-6,  S1+
                HalEcu_ProgDeepRetryLlrLut(22, 0x1C); //-3,  S1
                HalEcu_ProgDeepRetryLlrLut(18, 0x1E); //-1,  W1
                HalEcu_ProgDeepRetryLlrLut(19, 0x03); //3,   W0
                HalEcu_ProgDeepRetryLlrLut(23, 0x06); //6,   S0
                HalEcu_ProgDeepRetryLlrLut(27, 0x09); //9,   S0+
                HalEcu_ProgDeepRetryLlrLut(28, 0x0D); //13,  S0++
                HalEcu_ProgDeepRetryLlrLut(30, 0x0F); //15,  S0+++
                break;
            }
            case 2:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1++
                HalEcu_ProgDeepRetryLlrLut(10, 0x16); //-9,  S1+
                HalEcu_ProgDeepRetryLlrLut(6, 0x18);  //-7,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1B);  //-4,  W1
                HalEcu_ProgDeepRetryLlrLut(3, 0x1E);  //-1,  W0
                HalEcu_ProgDeepRetryLlrLut(7, 0x02);  //2,   S0
                HalEcu_ProgDeepRetryLlrLut(11, 0x05); //5,   S0+
                HalEcu_ProgDeepRetryLlrLut(12, 0x08); //8,   S0++
                HalEcu_ProgDeepRetryLlrLut(14, 0x0C); //12,  S0++
                HalEcu_ProgDeepRetryLlrLut(8, 0x09);  //9,   S0+
                HalEcu_ProgDeepRetryLlrLut(4, 0x06);  //6,   S0
                HalEcu_ProgDeepRetryLlrLut(1, 0x02);  //2,   W0
                HalEcu_ProgDeepRetryLlrLut(5, 0x1E);  //-1,  W1
                HalEcu_ProgDeepRetryLlrLut(9, 0x1A);  //-5,  S1
                HalEcu_ProgDeepRetryLlrLut(13, 0x17); //-8,  S1+
                HalEcu_ProgDeepRetryLlrLut(15, 0x13); //-12, S1++
                HalEcu_ProgDeepRetryLlrLut(31, 0x11); //-14, S1+++
                HalEcu_ProgDeepRetryLlrLut(16, 0x15); //-10, S1++
                HalEcu_ProgDeepRetryLlrLut(26, 0x19); //-6,  S1+
                HalEcu_ProgDeepRetryLlrLut(22, 0x1C); //-3,  S1
                HalEcu_ProgDeepRetryLlrLut(18, 0x1E); //-1,  W1
                HalEcu_ProgDeepRetryLlrLut(19, 0x03); //3,   W0
                HalEcu_ProgDeepRetryLlrLut(23, 0x06); //6,   S0
                HalEcu_ProgDeepRetryLlrLut(27, 0x09); //9,   S0+
                HalEcu_ProgDeepRetryLlrLut(28, 0x0F); //15,  S0++
                HalEcu_ProgDeepRetryLlrLut(30, 0x0F); //15,  S0+++
                break;
            }
            case 3:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x11);  //-14, S1++
                HalEcu_ProgDeepRetryLlrLut(10, 0x16); //-9,  S1+
                HalEcu_ProgDeepRetryLlrLut(6, 0x19);  //-6,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1C);  //-3,  W1
                HalEcu_ProgDeepRetryLlrLut(3, 0x1E);  //-1,   W0
                HalEcu_ProgDeepRetryLlrLut(7, 0x03);  //3,   S0
                HalEcu_ProgDeepRetryLlrLut(11, 0x05); //5,   S0+
                HalEcu_ProgDeepRetryLlrLut(12, 0x09); //9,  S0++
                HalEcu_ProgDeepRetryLlrLut(14, 0x0A); //10,  S0++
                HalEcu_ProgDeepRetryLlrLut(8, 0x06);  //6,   S0+
                HalEcu_ProgDeepRetryLlrLut(4, 0x04);  //4,   S0
                HalEcu_ProgDeepRetryLlrLut(1, 0x01);  //1,   W0
                HalEcu_ProgDeepRetryLlrLut(5, 0x1D);  //-2,  W1
                HalEcu_ProgDeepRetryLlrLut(9, 0x1A);  //-5,  S1
                HalEcu_ProgDeepRetryLlrLut(13, 0x17); //-8,  S1+
                HalEcu_ProgDeepRetryLlrLut(15, 0x14); //-11, S1++
                HalEcu_ProgDeepRetryLlrLut(31, 0x11); //-14, S1+++
                HalEcu_ProgDeepRetryLlrLut(16, 0x17); //-8, S1++
                HalEcu_ProgDeepRetryLlrLut(26, 0x1A); //-5,  S1+
                HalEcu_ProgDeepRetryLlrLut(22, 0x1C); //-3,  S1
                HalEcu_ProgDeepRetryLlrLut(18, 0x1E); //-1,  W1
                HalEcu_ProgDeepRetryLlrLut(19, 0x02); //2,   W0
                HalEcu_ProgDeepRetryLlrLut(23, 0x05); //5,   S0
                HalEcu_ProgDeepRetryLlrLut(27, 0x07); //7,   S0+
                HalEcu_ProgDeepRetryLlrLut(28, 0x0B); //11,  S0++
                HalEcu_ProgDeepRetryLlrLut(30, 0x0D); //13,  S0+++
                break;
            }
            case 4:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1++
                HalEcu_ProgDeepRetryLlrLut(10, 0x15); //-10,  S1+
                HalEcu_ProgDeepRetryLlrLut(6, 0x18);  //-7,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1B);  //-4,  W1
                HalEcu_ProgDeepRetryLlrLut(3, 0x1E);  //-1,   W0
                HalEcu_ProgDeepRetryLlrLut(7, 0x03);  //3,   S0
                HalEcu_ProgDeepRetryLlrLut(11, 0x06); //6,   S0+
                HalEcu_ProgDeepRetryLlrLut(12, 0x0A); //10,  S0++
                HalEcu_ProgDeepRetryLlrLut(14, 0x0C); //12,  S0++
                HalEcu_ProgDeepRetryLlrLut(8, 0x09);  //9,   S0+
                HalEcu_ProgDeepRetryLlrLut(4, 0x06);  //6,   S0
                HalEcu_ProgDeepRetryLlrLut(1, 0x02);  //2,   W0
                HalEcu_ProgDeepRetryLlrLut(5, 0x1E);  //-1,  W1
                HalEcu_ProgDeepRetryLlrLut(9, 0x1A);  //-5,  S1
                HalEcu_ProgDeepRetryLlrLut(13, 0x17); //-8,  S1+
                HalEcu_ProgDeepRetryLlrLut(15, 0x13); //-12, S1++
                HalEcu_ProgDeepRetryLlrLut(31, 0x11); //-14, S1+++
                HalEcu_ProgDeepRetryLlrLut(16, 0x15); //-10, S1++
                HalEcu_ProgDeepRetryLlrLut(26, 0x19); //-6,  S1+
                HalEcu_ProgDeepRetryLlrLut(22, 0x1B); //-4,  S1
                HalEcu_ProgDeepRetryLlrLut(18, 0x1E); //-1,  W1
                HalEcu_ProgDeepRetryLlrLut(19, 0x03); //3,   W0
                HalEcu_ProgDeepRetryLlrLut(23, 0x06); //6,   S0
                HalEcu_ProgDeepRetryLlrLut(27, 0x09); //9,   S0+
                HalEcu_ProgDeepRetryLlrLut(28, 0x0E); //14,  S0++
                HalEcu_ProgDeepRetryLlrLut(30, 0x0F); //15,  S0+++
                break;
            }
            case 5:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1++
                HalEcu_ProgDeepRetryLlrLut(10, 0x16); //-9,  S1+
                HalEcu_ProgDeepRetryLlrLut(6, 0x19);  //-6,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1B);  //-4,  W1
                HalEcu_ProgDeepRetryLlrLut(3, 0x1E);  //-1,   W0
                HalEcu_ProgDeepRetryLlrLut(7, 0x02);  //2,   S0
                HalEcu_ProgDeepRetryLlrLut(11, 0x04); //4,   S0+
                HalEcu_ProgDeepRetryLlrLut(12, 0x08); //8,  S0++
                HalEcu_ProgDeepRetryLlrLut(14, 0x0C); //12,  S0++
                HalEcu_ProgDeepRetryLlrLut(8, 0x08);  //8,   S0+
                HalEcu_ProgDeepRetryLlrLut(4, 0x06);  //6,   S0
                HalEcu_ProgDeepRetryLlrLut(1, 0x02);  //2,   W0
                HalEcu_ProgDeepRetryLlrLut(5, 0x1E);  //-1,  W1
                HalEcu_ProgDeepRetryLlrLut(9, 0x1B);  //-4,  S1
                HalEcu_ProgDeepRetryLlrLut(13, 0x17); //-8,  S1+
                HalEcu_ProgDeepRetryLlrLut(15, 0x14); //-11, S1++
                HalEcu_ProgDeepRetryLlrLut(31, 0x10); //-15, S1+++
                HalEcu_ProgDeepRetryLlrLut(16, 0x15); //-10, S1++
                HalEcu_ProgDeepRetryLlrLut(26, 0x19); //-6,  S1+
                HalEcu_ProgDeepRetryLlrLut(22, 0x1C); //-3,  S1
                HalEcu_ProgDeepRetryLlrLut(18, 0x1E); //-1,  W1
                HalEcu_ProgDeepRetryLlrLut(19, 0x03); //3,   W0
                HalEcu_ProgDeepRetryLlrLut(23, 0x06); //6,   S0
                HalEcu_ProgDeepRetryLlrLut(27, 0x09); //9,   S0+
                HalEcu_ProgDeepRetryLlrLut(28, 0x0C); //12,  S0++
                HalEcu_ProgDeepRetryLlrLut(30, 0x0F); //15,  S0+++
                break;
            }
            default :
            {
                #if (MEDIA_BYPASS_ASSERT==FALSE)
                ASSERT(0);
                #endif
                break;
            }
        }
    }
    else if (subPage == 2)
    {
        switch (llrTableCnt)
        {
            case 0:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1+++
                HalEcu_ProgDeepRetryLlrLut(14, 0x13); //-12, S1++
                HalEcu_ProgDeepRetryLlrLut(10, 0x16); //-9,  S1+
                HalEcu_ProgDeepRetryLlrLut(6, 0x19);  //-6,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1D);  //-2,  W1
                HalEcu_ProgDeepRetryLlrLut(3, 0x01);  //1,   W0
                HalEcu_ProgDeepRetryLlrLut(7, 0x05);  //5,   S0
                HalEcu_ProgDeepRetryLlrLut(11, 0x08); //8,   S0+
                HalEcu_ProgDeepRetryLlrLut(15, 0x0C); //12,  S0++
                HalEcu_ProgDeepRetryLlrLut(12, 0x0F); //15,  S0+++
                HalEcu_ProgDeepRetryLlrLut(28, 0x09); //9,  S0++
                HalEcu_ProgDeepRetryLlrLut(24, 0x06); //6,   S0+
                HalEcu_ProgDeepRetryLlrLut(20, 0x03); //3,   S0
                HalEcu_ProgDeepRetryLlrLut(17, 0x01); //1,   W0
                HalEcu_ProgDeepRetryLlrLut(21, 0x1D); //-2,  W1
                HalEcu_ProgDeepRetryLlrLut(25, 0x1A); //-5,  S1
                HalEcu_ProgDeepRetryLlrLut(29, 0x18); //-7,  S1+
                HalEcu_ProgDeepRetryLlrLut(16, 0x14); //-11, S1++
                HalEcu_ProgDeepRetryLlrLut(30, 0x18); //-7, S1++
                HalEcu_ProgDeepRetryLlrLut(26, 0x1B); //-4,  S1+
                HalEcu_ProgDeepRetryLlrLut(22, 0x1D); //-2,  S1
                HalEcu_ProgDeepRetryLlrLut(18, 0x01); //1,  W0
                HalEcu_ProgDeepRetryLlrLut(19, 0x03); //3,   W0
                HalEcu_ProgDeepRetryLlrLut(23, 0x05); //5,   S0
                HalEcu_ProgDeepRetryLlrLut(27, 0x08); //8,   S0+
                HalEcu_ProgDeepRetryLlrLut(31, 0x0D); //13,  S0++
                break;
            }
            case 1:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1+++
                HalEcu_ProgDeepRetryLlrLut(14, 0x11); //-14, S1++
                HalEcu_ProgDeepRetryLlrLut(10, 0x13); //-12, S1+
                HalEcu_ProgDeepRetryLlrLut(6, 0x18);  //-7,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1C);  //-3,  W1
                HalEcu_ProgDeepRetryLlrLut(3, 0x01);  //1,   W0
                HalEcu_ProgDeepRetryLlrLut(7, 0x05);  //5,   S0
                HalEcu_ProgDeepRetryLlrLut(11, 0x08); //8,   S0+
                HalEcu_ProgDeepRetryLlrLut(15, 0x0B); //11,  S0++
                HalEcu_ProgDeepRetryLlrLut(12, 0x0C); //12,  S0+++
                HalEcu_ProgDeepRetryLlrLut(28, 0x0B); //11,  S0++
                HalEcu_ProgDeepRetryLlrLut(24, 0x07); //7,   S0+
                HalEcu_ProgDeepRetryLlrLut(20, 0x05); //5,   S0
                HalEcu_ProgDeepRetryLlrLut(17, 0x01); //1,   W0
                HalEcu_ProgDeepRetryLlrLut(21, 0x1D); //-2,  W1
                HalEcu_ProgDeepRetryLlrLut(25, 0x1A); //-5,  S1
                HalEcu_ProgDeepRetryLlrLut(29, 0x16); //-9,  S1+
                HalEcu_ProgDeepRetryLlrLut(16, 0x12); //-13, S1++
                HalEcu_ProgDeepRetryLlrLut(30, 0x14); //-11, S1++
                HalEcu_ProgDeepRetryLlrLut(26, 0x19); //-6,  S1+
                HalEcu_ProgDeepRetryLlrLut(22, 0x1C); //-3,  S1
                HalEcu_ProgDeepRetryLlrLut(18, 0x1E); //-1,  W0
                HalEcu_ProgDeepRetryLlrLut(19, 0x03); //3,   W0
                HalEcu_ProgDeepRetryLlrLut(23, 0x06); //6,   S0
                HalEcu_ProgDeepRetryLlrLut(27, 0x0B); //11,  S0+
                HalEcu_ProgDeepRetryLlrLut(31, 0x0F); //15,  S0++
                break;
            }
            case 2:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1+++
                HalEcu_ProgDeepRetryLlrLut(14, 0x10); //-15, S1++
                HalEcu_ProgDeepRetryLlrLut(10, 0x15); //-10, S1+
                HalEcu_ProgDeepRetryLlrLut(6, 0x18);  //-7,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1C);  //-3,  W1
                HalEcu_ProgDeepRetryLlrLut(3, 0x01);  //1,   W0
                HalEcu_ProgDeepRetryLlrLut(7, 0x04);  //4,   S0
                HalEcu_ProgDeepRetryLlrLut(11, 0x08); //8,   S0+
                HalEcu_ProgDeepRetryLlrLut(15, 0x0C); //12,  S0++
                HalEcu_ProgDeepRetryLlrLut(12, 0x0D); //13,  S0+++
                HalEcu_ProgDeepRetryLlrLut(28, 0x0B); //11,  S0++
                HalEcu_ProgDeepRetryLlrLut(24, 0x07); //7,   S0+
                HalEcu_ProgDeepRetryLlrLut(20, 0x04); //4,   S0
                HalEcu_ProgDeepRetryLlrLut(17, 0x01); //1,   W0
                HalEcu_ProgDeepRetryLlrLut(21, 0x1D); //-2,  W1
                HalEcu_ProgDeepRetryLlrLut(25, 0x1A); //-5,  S1
                HalEcu_ProgDeepRetryLlrLut(29, 0x17); //-8,  S1+
                HalEcu_ProgDeepRetryLlrLut(16, 0x13); //-12, S1++
                HalEcu_ProgDeepRetryLlrLut(30, 0x14); //-11, S1++
                HalEcu_ProgDeepRetryLlrLut(26, 0x19); //-6,  S1+
                HalEcu_ProgDeepRetryLlrLut(22, 0x1C); //-3,  S1
                HalEcu_ProgDeepRetryLlrLut(18, 0x1E); //-1,  W0
                HalEcu_ProgDeepRetryLlrLut(19, 0x03); //3,   W0
                HalEcu_ProgDeepRetryLlrLut(23, 0x06); //6,   S0
                HalEcu_ProgDeepRetryLlrLut(27, 0x0B); //11,  S0+
                HalEcu_ProgDeepRetryLlrLut(31, 0x0F); //15,  S0++
                break;
            }
            case 3:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1+++
                HalEcu_ProgDeepRetryLlrLut(14, 0x13); //-12, S1++
                HalEcu_ProgDeepRetryLlrLut(10, 0x17); //-8,  S1+
                HalEcu_ProgDeepRetryLlrLut(6, 0x1A);  //-5,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1D);  //-2,  W1
                HalEcu_ProgDeepRetryLlrLut(3, 0x01);  //1,   W0
                HalEcu_ProgDeepRetryLlrLut(7, 0x05);  //5,   S0
                HalEcu_ProgDeepRetryLlrLut(11, 0x08); //8,   S0+
                HalEcu_ProgDeepRetryLlrLut(15, 0x0C); //12,  S0++
                HalEcu_ProgDeepRetryLlrLut(12, 0x0E); //14,  S0+++
                HalEcu_ProgDeepRetryLlrLut(28, 0x09); //9,   S0++
                HalEcu_ProgDeepRetryLlrLut(24, 0x05); //5,   S0+
                HalEcu_ProgDeepRetryLlrLut(20, 0x03); //3,   S0
                HalEcu_ProgDeepRetryLlrLut(17, 0x01); //1,   W0
                HalEcu_ProgDeepRetryLlrLut(21, 0x1D); //-2,  W1
                HalEcu_ProgDeepRetryLlrLut(25, 0x1B); //-4,  S1
                HalEcu_ProgDeepRetryLlrLut(29, 0x18); //-7,  S1+
                HalEcu_ProgDeepRetryLlrLut(16, 0x14); //-11, S1++
                HalEcu_ProgDeepRetryLlrLut(30, 0x18); //-7, S1++
                HalEcu_ProgDeepRetryLlrLut(26, 0x1B); //-4,  S1+
                HalEcu_ProgDeepRetryLlrLut(22, 0x1D); //-2,  S1
                HalEcu_ProgDeepRetryLlrLut(18, 0x01); //1,   W0
                HalEcu_ProgDeepRetryLlrLut(19, 0x03); //3,   W0
                HalEcu_ProgDeepRetryLlrLut(23, 0x05); //5,   S0
                HalEcu_ProgDeepRetryLlrLut(27, 0x08); //8,   S0+
                HalEcu_ProgDeepRetryLlrLut(31, 0x0C); //12,  S0++
                break;
            }
            case 4:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1+++
                HalEcu_ProgDeepRetryLlrLut(14, 0x10); //-15, S1++
                HalEcu_ProgDeepRetryLlrLut(10, 0x15); //-10, S1+
                HalEcu_ProgDeepRetryLlrLut(6, 0x18);  //-7,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1C);  //-3,  W1
                HalEcu_ProgDeepRetryLlrLut(3, 0x01);  //1,   W0
                HalEcu_ProgDeepRetryLlrLut(7, 0x04);  //4,   S0
                HalEcu_ProgDeepRetryLlrLut(11, 0x08); //8,   S0+
                HalEcu_ProgDeepRetryLlrLut(15, 0x0C); //12,  S0++
                HalEcu_ProgDeepRetryLlrLut(12, 0x0C); //12,  S0+++
                HalEcu_ProgDeepRetryLlrLut(28, 0x0B); //11,  S0++
                HalEcu_ProgDeepRetryLlrLut(24, 0x07); //7,   S0+
                HalEcu_ProgDeepRetryLlrLut(20, 0x04); //4,   S0
                HalEcu_ProgDeepRetryLlrLut(17, 0x01); //1,   W0
                HalEcu_ProgDeepRetryLlrLut(21, 0x1D); //-2,  W1
                HalEcu_ProgDeepRetryLlrLut(25, 0x1A); //-5,  S1
                HalEcu_ProgDeepRetryLlrLut(29, 0x16); //-9,  S1+
                HalEcu_ProgDeepRetryLlrLut(16, 0x13); //-12, S1++
                HalEcu_ProgDeepRetryLlrLut(30, 0x15); //-10, S1++
                HalEcu_ProgDeepRetryLlrLut(26, 0x19); //-6,  S1+
                HalEcu_ProgDeepRetryLlrLut(22, 0x1C); //-3,  S1
                HalEcu_ProgDeepRetryLlrLut(18, 0x1E); //-1,  W0
                HalEcu_ProgDeepRetryLlrLut(19, 0x03); //3,   W0
                HalEcu_ProgDeepRetryLlrLut(23, 0x06); //6,   S0
                HalEcu_ProgDeepRetryLlrLut(27, 0x09); //9,   S0+
                HalEcu_ProgDeepRetryLlrLut(31, 0x0F); //15,  S0++
                break;
            }
            case 5:
            {
                HalEcu_ProgDeepRetryLlrLut(0, 0x10);  //-15, S1+++
                HalEcu_ProgDeepRetryLlrLut(14, 0x10); //-15, S1++
                HalEcu_ProgDeepRetryLlrLut(10, 0x15); //-10, S1+
                HalEcu_ProgDeepRetryLlrLut(6, 0x18);  //-7,  S1
                HalEcu_ProgDeepRetryLlrLut(2, 0x1C);  //-3,  W1
                HalEcu_ProgDeepRetryLlrLut(3, 0x01);  //1,   W0
                HalEcu_ProgDeepRetryLlrLut(7, 0x04);  //4,   S0
                HalEcu_ProgDeepRetryLlrLut(11, 0x08); //8,   S0+
                HalEcu_ProgDeepRetryLlrLut(15, 0x0B); //11,  S0++
                HalEcu_ProgDeepRetryLlrLut(12, 0x0E); //14,  S0+++
                HalEcu_ProgDeepRetryLlrLut(28, 0x0A); //10,  S0++
                HalEcu_ProgDeepRetryLlrLut(24, 0x07); //7,   S0+
                HalEcu_ProgDeepRetryLlrLut(20, 0x04); //4,   S0
                HalEcu_ProgDeepRetryLlrLut(17, 0x01); //1,   W0
                HalEcu_ProgDeepRetryLlrLut(21, 0x1D); //-2,  W1
                HalEcu_ProgDeepRetryLlrLut(25, 0x1A); //-5,  S1
                HalEcu_ProgDeepRetryLlrLut(29, 0x17); //-8,  S1+
                HalEcu_ProgDeepRetryLlrLut(16, 0x12); //-13, S1++
                HalEcu_ProgDeepRetryLlrLut(30, 0x15); //-10, S1++
                HalEcu_ProgDeepRetryLlrLut(26, 0x1A); //-5,  S1+
                HalEcu_ProgDeepRetryLlrLut(22, 0x1C); //-3,  S1
                HalEcu_ProgDeepRetryLlrLut(18, 0x1E); //-1,  W0
                HalEcu_ProgDeepRetryLlrLut(19, 0x03); //3,   W0
                HalEcu_ProgDeepRetryLlrLut(23, 0x06); //6,   S0
                HalEcu_ProgDeepRetryLlrLut(27, 0x09); //9,   S0+
                HalEcu_ProgDeepRetryLlrLut(31, 0x0F); //15,  S0++
                break;
            }
            default :
            {
                #if (MEDIA_BYPASS_ASSERT==FALSE)
                ASSERT(0);
                #endif
                break;
            }
        }
    }
}
#endif

static RRStatus_t SB_FSB_Wait(FioJob_t* pRRJob)
{
    if (pRRInfo->rrState[pRRJob->fid] == SB_STATE_FSB_BIN_IDX_GEN_WAIT)
    {
        EcuDecDeepRetryStatusEntry_t pDoneStt;
        HalEcu_GetDeepRetryDoneStatus(&pDoneStt, ECU_DRT_EXT_MEM_ENTRY);

        if (pDoneStt.field.BIDX_DONE)
        {
            uint8_t readCnt = (RR_SLC_JOB(pRRJob)) ? MAX_DEEPRETRY_SLC_READ_NUM : MAX_DEEPRETRY_READ_NUM;

            if (++gDeepRetryNum >= readCnt)
            {
                pRRInfo->rrState[pRRJob->fid] = SB_STATE_FSB_DECODE;
            }
            else
            {
                pRRInfo->rrState[pRRJob->fid] = SB_STATE_FSB;
            }

            return RR_RET_CONTINUE;
        }
    }
    else if (pRRInfo->rrState[pRRJob->fid] == SB_STATE_FSB_DECODE_WAIT)
    {
        if (gDecodeDone)
        {
            EcuDeepRetryStatus_t pDrtStatus;
            FclCmd_t* pFclCmd = (FclCmd_t*)&gFcl.fclCmd[pRRJob->fclIdx];

            HalEcu_GetDeepRetryDecodingStatus(ECU_DRT_EXT_MEM_ENTRY, &pDrtStatus);

            if (gDecodeFail == TRUE)
            {
                FIO_SET_ERR_BMP(pRRJob->pRRData, pRRInfo->scanPaaSIdx[pRRJob->fid]);

                pRRJob->reqHdr.status |= FIO_S_UNC_ERR;
                // pRRJob->error = FIO_GET_ERR_BMP(pRRJob->pRRData, 0);  ///  Fill Wrong AU

                //#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
                // TODO : RAID retry operation fail, clear RBCT
                //if (pRRInfo->rrFlag[pRRJob->fid] & RR_F_XOR_RETRY)
                //{
                //    // D_PRINTF("FSB error RAID_OP|%d RAID_ID|%d\n", pDrtStatus.field.generalInfo.others.RAID_OP, pDrtStatus.field.generalInfo.others.RAID_ID);
                //    CleanRaidBuffCtrlTableInfo(pDrtStatus.field.generalInfo.others.RAID_ID);
                //    pRRInfo->rrFlag[pRRJob->fid] |= (RR_F_XOR_WAIT | RR_F_XOR_RELEASE); //pRRInfo->rrState[pRRJob->fid] = RAID_STATE_RELEASE_REQ;
                //}
                //#endif
            }
            else
            {
                if ((pRRJob->sq.flag & FIO_F_AUX) && (!(pRRInfo->rrFlag[pRRJob->fid] & RR_F_XOR_RETRY)))
                {
                    // Debug_Log(cLogMedia, cLogInfo, ("[WIAT] COPY DATA FID|%d\n", pRRJob->fid));

                    uint32_t* pAuxBuf = (uint32_t*)pRRJob->sq.auxAddr;
                    uint32_t  bufferSour = ((uint32_t)pRRJob->sq.bufAddr) << 2;
                    uint32_t  auxSour    = ((uint32_t)pRRJob->sq.bufAddr) << 2;
                    uint32_t  bufferDest = ((uint32_t)pRRInfo->backup[pRRJob->fid].bufAddr) << 2;
                    uint32_t  auSize     = gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize;
                    uint8_t   offset     = pRRInfo->scanPaaSIdx[pRRJob->fid] - ((pRRJob->sq.flag & FIO_F_SLC) ? 0 : M_PAA_TO_FRAG(pRRJob->sq.paaAddr));

                    pAuxBuf    += (offset * 2);
                    auxSour    += ((auSize + 8) * offset);
                    MEM_COPY(pAuxBuf, (uint32_t*) auxSour, 8);

                    bufferSour += (((auSize + 8) * offset) + 8);
                    bufferDest += (auSize * offset);

                    // Debug_Log(cLogMedia, cLogInfo, ("[FSB_COPY] FID|%d.AUINFO|%d.%d.%d.AUXBUFF|%x.%x.%x.VALUE|%x.%x\n", pRRJob->fid, pRRInfo->scanPaaSIdx[pRRJob->fid], M_PAA_TO_FRAG(pRRJob->sq.paaAddr), auSize,
                    //                                 pRRJob->sq.auxAddr, pAuxBuf, auxSour, pAuxBuf[0], pAuxBuf[1]));

                    MEM_COPY((uint32_t *)bufferDest, (uint32_t *)bufferSour, auSize);

                    pRRJob->sq.bufAddr = pRRInfo->backup[pRRJob->fid].bufAddr;
                }

                pRRJob->reqHdr.status = 0;
                pRRJob->error         = 0;
            }
            //D_PRINTF("FSBDec%d[%d] OP%d DecodeFail:%d AU%d RC%d\n",HalCpu_GetCoreId(),pRRJob->fid,pRRJob->reqHdr.op,gDecodeFail,pRRInfo->scanPaaSIdx[pRRJob->fid],pRRInfo->rrCount[pRRJob->fid]);

            // AIM Deallocate Request // HW_DCMD_ID = [AU EID : Track ID : DES ID]
            HalDsm_SetAimDeallcData(pDrtStatus.field.statusIdentify.others.HW_DCMD_ID, (_CORE_ * USER_CQ_PACKS_CNT), DISABLE);

            Fcl_ReleaseFclCmd(pFclCmd);

            #if ((LOADER == DISABLE) && (MEDIA_DRR_ENABLE == TRUE))
            uint32_t die = pRRJob->reqHdr.die / (SCHED_BE_CPU_NUM);
            uint32_t lowerDmnIdx = gLowerDomainIdx[die];
            uint32_t opCode = pRRJob->reqHdr.op;

            extern uint8_t* gProgErasePushed;
            extern uint8_t* gInternalReadPushed;

            if (opCode > cReqMediaCmdTypeReadEnd)
            {
                gProgErasePushed[die]--;
            }
            else if (opCode >= cReqMediaReadLowPriority)
            {
                gInternalReadPushed[die]--;
            }

            if (gFioJobInfo->jobCnt[FIO_JOB_POOL_URGENT] && (pRRJob->reqHdr.die == gFioJobInfo->head[FIO_JOB_POOL_URGENT]->reqHdr.die))
            {
                FioJob_t* pJob = Fio_PopJob(FIO_JOB_POOL_URGENT);
                if ((gFclCmdUsedCnt >= MAX_NUM_OF_FCL_CMD) || (Media_IssueJob(pJob)))
                {
                    FIO_PushJobToHead(FIO_JOB_POOL_URGENT, pJob);
                }
            }
            else if (lowerDmnIdx != DRR_DOMAIN_COUNT)
            {
                //if (gProgErasePushed[die] && lowerDmnIdx == DRR_DOMAIN_0)
                if ((gProgErasePushed[die] || gInternalReadPushed[die]) && lowerDmnIdx == DRR_DOMAIN_0)
                {
                    /* One Program/Erase in FCT, pick Read job from domain0/1/2/3 */
                    //if ((gpDrrDieDomainInfo[die].head[lowerDmnIdx])->reqHdr.op <= cReqMediaCmdTypeReadEnd)
                    if((gpDrrDieDomainInfo[die].head[lowerDmnIdx])->reqHdr.op < cReqMediaReadLowPriority)
                    {
                        Drr_IssueDomainJob(die);
                    }
                    else if (((gpDrrDieDomainInfo[die].head[lowerDmnIdx])->reqHdr.op <= cReqMediaCmdTypeReadEnd) && (gInternalReadPushed[die] < MAX_FCT_INTERNAL_READ_CNT))
                    {
                        Drr_IssueDomainJob(die);
                    }
                    else if (((gpDrrDieDomainInfo[die].head[lowerDmnIdx])->reqHdr.op > cReqMediaCmdTypeReadEnd) && (gProgErasePushed[die] < MAX_FCT_PROGRAM_ERASE_CNT))
                    {
                        Drr_IssueDomainJob(die);
                    }
                    else
                    {
                        uint32_t lowestVT = DWORD_MASK;
                        lowerDmnIdx = DRR_DOMAIN_COUNT;

                        for (uint32_t dmnIdx = DRR_DOMAIN_1; dmnIdx <= DRR_DOMAIN_3; dmnIdx++)
                        {
                            if (gpDrrDieDomainInfo[die].jobCnt[dmnIdx])
                            {
                                if (gpDrrDieDomainInfo[die].vt[dmnIdx] < lowestVT)
                                {
                                    lowestVT = gpDrrDieDomainInfo[die].vt[dmnIdx];
                                    lowerDmnIdx = dmnIdx;
                                }
                            }
                        }

                        if (lowerDmnIdx != DRR_DOMAIN_COUNT)
                        {
                            gLowerDomainIdx[die] = lowerDmnIdx;
                            Drr_IssueDomainJob(die);
                        }
                    }
                }
                else
                {
                    if (gpDrrDieDomainInfo[die].jobCnt[lowerDmnIdx])
                    {
                        Drr_IssueDomainJob(die);
                    }
                }
            }
            #endif //#if ((LOADER == DISABLE) && (MEDIA_DRR_ENABLE == TRUE))

            /// Reset Information
            gDeepRetryNum  = 0;
            gDeepRetryUsed = FALSE;
            gDeepRetryFid  = U16_MAX;
            gDecodeDone    = FALSE;
            gDecodeFail    = FALSE;

            /// Due to align opCode and rrCnt, Reset the opCode to the Vth tracking Opcode,
            //#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
            //if(RR_RAID_JOB(pRRJob))
            //{
            //    pRRJob->reqHdr.op = cReqMediaRaidRetry;
            //}
            //else
            //#endif
            {
                pRRJob->reqHdr.op = cReqMediaReadRetry;
            }

            pRRInfo->rrState[pRRJob->fid] = RR_STATE_RELEASE;
            return RR_RET_CONTINUE;
        }
    }

    return RR_RET_HALT;
}
#endif

#if ((NPD_FEATURE_ENABLE) && (NPD_FEATURE_PATROL_READ_ENABLE))
//-----------------------------------------------------------------------------
/**
    Patrol Read Set Pass Index in Pass/Fail Table

    @param[in]  gPrIdxTable[pRRJob->fid], pRRJob->fid
**/
//-----------------------------------------------------------------------------
static void PatrolRead_SetPassIdx(FioJob_t* pRRJob)
{
    uint32_t rrIdx;

    rrIdx = pRRJob->pRRData->vth[pRRInfo->scanPaaSIdx[pRRJob->fid]].rr.voltage;
    if (rrIdx >= MAX_1BRETRY_DRCYCLE_COUNT)
    {
        D_PRINTF("PatrolRead_SetPassIdx ASSERT FID[%d]rrCount[%d]SetPassIdx[%d] HisIdx|%d.HisV|%d.ST|%d\n", pRRJob->fid, pRRInfo->rrCount[pRRJob->fid], gPrIdxTable[pRRJob->fid], RR_GET_HISTORY_IDX(pRRJob), smHistoryIdx[RR_GET_HISTORY_IDX(pRRJob)], pRRJob->reqHdr.status);
        #if (MEDIA_TRACELOG == TRUE)
        Media_TraceLogRecordReadUnexpectedError(pRRJob, NULL, 0x89);
        #endif
        #if (MEDIA_BYPASS_ASSERT==TRUE)
        pRRJob->reqHdr.status |= FIO_S_ASSERT_ERR;
        #else
        ASSERT(0);
        #endif
    }
    PR_Record_Pass_IDX(gPrIdxTable[pRRJob->fid], rrIdx); // Record Index passed
}

//-----------------------------------------------------------------------------
/**
    Patrol Read Check Pass Index in Pass/Fail Table

    @param[in]  gPrIdxTable[pRRJob->fid], pRRJob->fid
**/
//-----------------------------------------------------------------------------
static void PatrolRead_CheckPassIdx(uint8_t prIdxInfo, FioJob_t* pRRJob)
{
    if (prIdxInfo)
    {
        pRRInfo->rrCount[pRRJob->fid] = FFS(prIdxInfo) + 1;
    }
    #if (NPD_FEATURE_REFRESH_CRITERIA_ENABLE)
    else
    {
        // Set Refresh Flag
        pRRJob->sq.flag |= FIO_F_RF_CRITERIA;
        pRRJob->reqHdr.refreshType = cNpdRfType_PatrolRead; // patrol read set 0
    }
    #endif
}
#endif
