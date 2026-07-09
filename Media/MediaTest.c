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
//! @file MediaTest.c
//! @brief Source file for Media Test.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "MediaTest.h"
#include "Media.h"
#include "HalFctDump.h"
#include "FclLibDsm.h"
#include "FclLibEcu.h"
#include "FclLibFlc.h"
#include "MediaUtil.h"
#include "FclMgr.h"
#include "HalTimer.h"
#include "NandPkg.h"
#include "Debug.h"
#include "HalBds.h"
#include "HalEcu.h"
#include "HalClock.h"
#include "FclLibFctInit.h"
#include "FclLibNfid.h"
#include "Cpu.h"
#include "MrvlGen.h"
#include "PowerCreditCtrl.h"
#include "MediaSsdMgr.h"
#include "Taa.h"
#include "MediaCalibration.h"
#include "SharedVarsSoc.h"

#if (LOADER == DISABLE)
#include "ReadRetry.h"
#include "Cache.h"
#include "MediaIpc.h"
#include "Ipc.h"
#include "HalIpcc.h"
#endif
//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct ParameterCheck_t
{
    uint32_t value;
    uint32_t min;
    uint32_t max;
} ParameterCheck_t;
//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
static Error_t HandleFclSingleAccess(FclTestCmd_t* pFclTestCmd);

#if (LOADER == DISABLE)
#if (RR_SOFT_DECODE == TRUE) && (RR_VTH_TRACK == TRUE)
static Error_t MediaTest_HSB_3ReadRetry(FclTestCmd_t* pFclTestCmd);
#if (RR_TLC_FSB==TRUE)
static Error_t MediaTest_FSB_DeepRetry(FclTestCmd_t* pFclTestCmd);
static Error_t MediaTest_FSB_SbDump(FclTestCmd_t* pFclTestCmd);
#endif
static Error_t MediaTest_Vth_ReadRetry(FclTestCmd_t* pFclTestCmd);
static Error_t MediaTest_Vth_IssueJob(FioJob_t* pJob, uint8_t nandOp);
static Error_t MediaTest_Vth_SimpleAnalysis(FclTestCmd_t* pFclTestCmd);
#endif
#if (RR_VTH_TRACK == TRUE)
RRStatus_t Vth_Tracking(FioJob_t* pRRJob);
RRStatus_t Vth_Tracking_BitOperation(FioJob_t* pRRJob);
RRStatus_t Vth_Tracking_ValleySearching(FioJob_t* pRRJob);
void       Vth_Tracking_SelectPma(FioJob_t* pRRJob);
void       Vth_BitCountWithLevelMasks(FioJob_t* pRRJob, VTInfo_t* pVTInfo);
int32_t    Vth_CalculateShiftValue(uint32_t minPnt, int32_t *pDelta, uint8_t levelNum, uint8_t ExtDR);
RRStatus_t Vth_Tracking_Wait(FioJob_t* pRRJob);
#endif
static Error_t Media_DisRead(FclTestCmd_t *pFclTestCmd);
#endif

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
extern Fcl_t    gFcl;
extern NfInfo_t gNfInfo;
extern uint8_t  gVTLevelByParamType[4][3];

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------
#if (LOADER == DISABLE)
NandCmdResponse_t gNandCmdResponse;
#if(CO_SUPPORT_SRS_KIOXIA_VUC)
SbCompInfo_t compleInfo = {0};
#endif
uint32_t *mediaDiagnosisBuffAddr = NULL;
uint32_t *ReadLevelCntOne  = NULL;
uint32_t *ReadLevelDiff    = NULL;
uint8_t gPreCondAddr[3] = {0x03, 0x04, 0x05};

#if (XOR_SUPPORT_CQ == TRUE)
uint32_t *gMediaDecryptBuffAddr = NULL;
#endif
#endif

//-----------------------------------------------------------------------------
/**
    One time initialization for Flash I/O.\n

    @param[in]  initMode            initialization mode

    @return error code
**/
//-----------------------------------------------------------------------------
DRAM_CODE void AplNfif_DumpInfo(void)
{
    M_PRINTF("\n[NAND]\n");
    M_PRINTF("FragSize      %5u\n",    gNfInfo.sizeFrag);
    M_PRINTF("PageSize      %5u\n",    gNfInfo.sizePage);
    M_PRINTF("FullPageSize  %5u\n",    gNfInfo.sizeFullPage);
    M_PRINTF("bCell         %5u\n",    gNfInfo.bitsPerCell);

    M_PRINTF("\n             Num  Bit   Mask\n");
    M_PRINTF("Ch          %4d   %2d   %4x\n", gNfInfo.numCh,            gNfInfo.bitsCh,            gNfInfo.maskCh);
    M_PRINTF("Ce          %4d   %2d   %4x\n", gNfInfo.numCe,            gNfInfo.bitsCe,            gNfInfo.maskCe);
    M_PRINTF("Lun         %4d   %2d   %4x\n", gNfInfo.numLun,           gNfInfo.bitsLun,           gNfInfo.maskLun);
    M_PRINTF("Plane       %4d   %2d   %4x\n", gNfInfo.numPlane,         gNfInfo.bitsPlane,         gNfInfo.maskPlane);
    M_PRINTF("Bank        %4d   %2d   %4x\n", gNfInfo.numBank,          gNfInfo.bitsBank,          gNfInfo.maskBank);
    M_PRINTF("Die         %4d   %2d   %4x\n", gNfInfo.numDie,           gNfInfo.bitsDie,           gNfInfo.maskDie);
    M_PRINTF("Page        %4d   %2d\n",       gNfInfo.numPage,          gNfInfo.bitsPage);
    M_PRINTF("Frag        %4d   %2d   %4x\n", gNfInfo.numFrag,          gNfInfo.bitsFrag,          gNfInfo.maskFrag);
    M_PRINTF("PhyBlk      %4d   %2d\n",       gNfInfo.numBlockPhysical, gNfInfo.bitsBlocksPerLun);
    M_PRINTF("LogBlk      %4d\n",             gNfInfo.numBlockLogical);
    M_PRINTF("WL          %4d   %2d\n",       gNfInfo.numWl,            gNfInfo.bitsWlPerBlock);
    M_PRINTF("ProgUnit    %4d\n",             gNfInfo.numProgUnit);
    M_PRINTF("Layer       %4d\n",             gNfInfo.numLayer);
    M_PRINTF("WLPerLayer  %4d\n",             gNfInfo.wlPerLayer);

    DUMP_MEDIA_PERF_COUNTER();
}

//-----------------------------------------------------------------------------
/**
    @brief Media process the FCL test command

    @param[in]  pFtlTestCmd         the pointer point to the FC. test command which
                                    is still reside in the IPC queue

    @return     Error Code
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t MediaTest_ProcessFclTestCmd(FclTestCmd_t* pFclTestCmd)
{
    Error_t error = cEcNoError;
    uint32_t auFormatIdx = cMediaAuFmtE2e4KBAux;
    uint32_t mediaBufAddr = NULL;
    uint32_t op = GET_OP_FROM_CMD(pFclTestCmd->field.cmd);
    uint32_t idx;

    // Set buffer address
    if (op == cMediaFclTestRead)
    {
        if (smMediaReadBuffAddr == NULL)
        {
            smMediaReadBuffAddr = (uint32_t *)DDR_AllocBuffer("mediaReadBuffer", (gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize +
                                                                                gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) * 8, 8);

            MEM_CLR(smMediaReadBuffAddr ,ALIGN_CEIL((gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize +
                                                   gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) * 8 , 8));
            if (smMediaReadBuffAddr == NULL)
            {
                D_PRINTF("  MEM_Alloc FAIL!\n");
                error = cEcError;
                return error;
            }
            else
            {
                mediaBufAddr = (uint32_t)smMediaReadBuffAddr;
            }
        }
        else
        {
            mediaBufAddr = (uint32_t)smMediaReadBuffAddr;
        }

        #if (LOADER == DISABLE)
        if (GET_GP_FROM_CMD(pFclTestCmd->field.cmd) == cMediaFclTestCmdVthSimpleAnalysis)
        {
            if (ReadLevelCntOne == NULL)
            {   ///ReadLevelCntOne[168] ReadLevelDiff[168]///
                ReadLevelCntOne = (uint32_t *)DDR_AllocBuffer("ReadLevelCntOne", (sizeof(uint32_t)*ReadLevel_MaxCnt), 8);
                ReadLevelDiff   = (uint32_t *)DDR_AllocBuffer("ReadLevelDiff",   (sizeof(uint32_t)*ReadLevel_MaxCnt), 8);
                MEM_CLR(ReadLevelCntOne, ALIGN_CEIL((sizeof(uint32_t)*ReadLevel_MaxCnt), 8));
                MEM_CLR(ReadLevelDiff,   ALIGN_CEIL((sizeof(uint32_t)*ReadLevel_MaxCnt), 8));
           }
            else
            {
                MEM_CLR(ReadLevelCntOne ,ALIGN_CEIL((sizeof(uint32_t)*ReadLevel_MaxCnt), 8));
                MEM_CLR(ReadLevelDiff   ,ALIGN_CEIL((sizeof(uint32_t)*ReadLevel_MaxCnt), 8));
            }
        }

        if (GET_GP_FROM_CMD(pFclTestCmd->field.cmd) == cMediaFclTestCmdBlockDiagnosis || GET_GP_FROM_CMD(pFclTestCmd->field.cmd) == cMediaFclTestCmdColumnDiagnosis)
        {
            if (smNandAnalysis == NULL)
            {
                smNandAnalysis = DDR_AllocBuffer("NandAnalysisInfo", sizeof(MediaNandAnalysisInfo_t), 8);
                D_PRINTF("smNandAnalysis Size |%xh Addr|%x\n", sizeof(MediaNandAnalysisInfo_t), smNandAnalysis);
            }
        }

        if (GET_GP_FROM_CMD(pFclTestCmd->field.cmd) == cMediaFclTestCmdBlockDiagnosis)
        {
            if (mediaDiagnosisBuffAddr == NULL)
            {
                mediaDiagnosisBuffAddr = (uint32_t *)DDR_AllocBuffer("mediaDiagnosisBuffAddr", (gFcl.flcEcuAuFmtInfo[cNandCmdLong].ecuFmtHlbuSize * 4), 8);
                MEM_CLR(mediaDiagnosisBuffAddr ,ALIGN_CEIL(gFcl.flcEcuAuFmtInfo[cNandCmdLong].ecuFmtHlbuSize * 4, 8));

                if (mediaDiagnosisBuffAddr == NULL)
                {
                    D_PRINTF("  MEM_Alloc FAIL!\n");
                    error = cEcError;
                    return error;
                }
                else
                {
                    mediaBufAddr = (uint32_t)mediaDiagnosisBuffAddr;
                    D_PRINTF("DiagBuf Size |%xh Addr|%x\n", gFcl.flcEcuAuFmtInfo[cNandCmdLong].ecuFmtHlbuSize * 4,mediaBufAddr);
                }
            }
            else
            {
                mediaBufAddr = (uint32_t)mediaDiagnosisBuffAddr;
            }
        }
        #endif
    }
    else if (op == cMediaFclTestWrite)
    {
        if (pFclTestCmd->field.attribute.bits.srsEnable == SRSCmdEnable)
        {
            mediaBufAddr = pFclTestCmd->field.hostBuffer ;
        }
        else
        {
            if (smMediaWriteBuffAddr == NULL)
            {
                smMediaWriteBuffAddr = (uint32_t *)DDR_AllocBuffer("mediaWriteBuffer", (gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize +
                                                 gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) * (NAND_AUS_PER_PAGE * NAND_SUBPAGES_PER_WL * NAND_PLANES), 8);
                MEM_CLR(smMediaWriteBuffAddr ,ALIGN_CEIL((gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize +
                                            gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) * (NAND_AUS_PER_PAGE * NAND_SUBPAGES_PER_WL * NAND_PLANES) , 8));
                if (smMediaWriteBuffAddr == NULL)
                {
                    D_PRINTF("  MEM_Alloc FAIL!\n");
                    error = cEcError;
                    return error;
                }
                else
                {
                    mediaBufAddr = (uint32_t)smMediaWriteBuffAddr;
                }
            }
            else
            {
                mediaBufAddr = (uint32_t)smMediaWriteBuffAddr;
            }
        }
    }

    pFclTestCmd->field.bufferAddress = mediaBufAddr;

    switch (GET_GP_FROM_CMD(pFclTestCmd->field.cmd))
    {
        case cMediaFclTestSingleAccess:
        case cMediaFclTestCmdShiftRead:
            {
            // Parameters Check
            ParameterCheck_t ParameterCheck[]=
            {
                { GET_OP_FROM_CMD(pFclTestCmd->field.cmd)  , 0, cIoCmdRespond + 1},     // Command
                { pFclTestCmd->field.planes                , 1, NAND_PLANES + 1},       // plane operation
                { pFclTestCmd->field.channel               , 0, NAND_CHANNELS},         // channel
                { pFclTestCmd->field.ce                    , 0, NAND_CES},              // ce
                { pFclTestCmd->field.lun                   , 0, NAND_LUNS},             // lun
                { pFclTestCmd->field.plane                 , 0, NAND_PLANES},           // plane
                { pFclTestCmd->field.block                 , 0, NAND_BLOCKS_PER_PLANE}, // block
                { pFclTestCmd->field.wl                    , 0, NAND_WLS_PER_BLOCK},    // wl
                { pFclTestCmd->field.subPage               , 0, NAND_SUBPAGES_PER_WL},  // subPage
                { pFclTestCmd->field.startOffset           , 0, NAND_AUS_PER_PLANES},   // start offset
                { pFclTestCmd->field.attribute.bits.xlcMode, 0, cSlcMode + 1},          // Nand Operation mode
            };

            uint32_t parameterCheckNum = sizeof(ParameterCheck)/sizeof(ParameterCheck_t);

            //D_PRINTF("MDA_paraCheck:\n");
            for (idx = 0; idx < parameterCheckNum ; idx++)
            {
                //D_PRINTF("  argcNum=%d, value=%d, min=%d, max=%d\n", i, ParameterCheck[i].value, ParameterCheck[i].min, ParameterCheck[i].max);
                PARAMETER_CHECK((ParameterCheck[idx].value >= ParameterCheck[idx].min) && (ParameterCheck[idx].value <= ParameterCheck[idx].max), error)
                //D_PRINTF("    sts=%d\n", error);
                if (error != cEcNoError)
                {
                    D_PRINTF("  Invalid para_1!\n");
                    return error;
                }
            }

            if (pFclTestCmd->field.attribute.dw == cSlcMode)
            {
                PARAMETER_CHECK(pFclTestCmd->field.subPage == 0, error)
                if (error != cEcNoError)
                {
                    D_PRINTF("  Invalid para_2!\n");
                    return error;
                }
            }

            if ((GET_PLANE_FROM_CMD(pFclTestCmd->field.cmd) == NAND_PLANES) && (pFclTestCmd->field.startOffset != 0) && (GET_OP_FROM_CMD(pFclTestCmd->field.cmd) ==cIoRead))
            {
                D_PRINTF("  Invalid param_3!\n");
                error = cEcError;
                return error;
            }

            // if ((GET_PLANE_FROM_CMD(pFclTestCmd->field.cmd) == NAND_PLANES) && (pFclTestCmd->field.plane != 0))
            // {
            //     D_PRINTF("  Invalid param_4!\n");
            //     return error;
            // }
                D_PRINTF("op = %d , planes = %d , channel = %d , ce = %d , lun = %d , plane = %d ,blk = %d , wl = %d , subpage = %d , off = %d , xlcmode = %d\n",
                pFclTestCmd->field.cmd,pFclTestCmd->field.planes,pFclTestCmd->field.channel,pFclTestCmd->field.ce,pFclTestCmd->field.lun,
                pFclTestCmd->field.plane,pFclTestCmd->field.block,pFclTestCmd->field.wl,pFclTestCmd->field.subPage,pFclTestCmd->field.startOffset,pFclTestCmd->field.attribute.bits.xlcMode);
            // Handle command
            error = HandleFclSingleAccess(pFclTestCmd);
            break;
            }
        case cMediaFclTestMultipleAccessOneByOne:
            //error = HandleFclMultipleAccessOneByOne(pFclTestCmd);
            {
            D_PRINTF("[MEDA] Receive R/W BLK CMD\n");
            uint16_t page;
            uint8_t  done, pageOfst;

            done = FALSE;
            page = 0;

            if (op == cMediaFclTestRead)
            {
                pageOfst = (pFclTestCmd->field.attribute.bits.xlcMode == cSlcMode) ? cTlcPage : 1;
            }
            else if (op == cMediaFclTestWrite)
            {
                pageOfst = cTlcPage;
            }

            while (done == FALSE)
            {
                pFclTestCmd->field.wl      = page / cTlcPage;
                pFclTestCmd->field.subPage = page % cTlcPage;

                // Parameters Check
                ParameterCheck_t ParameterCheck[]=
                {
                    { GET_OP_FROM_CMD(pFclTestCmd->field.cmd)  , 0, cErase + 1},            // Command
                    { pFclTestCmd->field.planes                , 1, NAND_PLANES + 1},       // plane operation
                    { pFclTestCmd->field.channel               , 0, NAND_CHANNELS},         // channel
                    { pFclTestCmd->field.ce                    , 0, NAND_CES},              // ce
                    { pFclTestCmd->field.lun                   , 0, NAND_LUNS},             // lun
                    { pFclTestCmd->field.plane                 , 0, NAND_PLANES},           // plane
                    { pFclTestCmd->field.block                 , 0, NAND_BLOCKS_PER_PLANE}, // block
                    { pFclTestCmd->field.wl                    , 0, NAND_WLS_PER_BLOCK},    // wl
                    { pFclTestCmd->field.subPage               , 0, NAND_SUBPAGES_PER_WL},  // subPage
                    { pFclTestCmd->field.startOffset           , 0, NAND_AUS_PER_PLANES},   // start offset
                    { pFclTestCmd->field.attribute.bits.xlcMode, 0, cSlcMode + 1},          // Nand Operation mode
                };
                uint32_t parameterCheckNum = sizeof(ParameterCheck)/sizeof(ParameterCheck_t);

                //D_PRINTF("MDA_paraCheck:\n");
                for (idx = 0; idx < parameterCheckNum ; idx++)
                {
                    //D_PRINTF("  argcNum=%d, value=%d, min=%d, max=%d\n", i, ParameterCheck[i].value, ParameterCheck[i].min, ParameterCheck[i].max);
                    PARAMETER_CHECK((ParameterCheck[idx].value >= ParameterCheck[idx].min) && (ParameterCheck[idx].value < ParameterCheck[idx].max), error)
                    //D_PRINTF("    sts=%d\n", error);

                    if (error != cEcNoError)
                    {
                        D_PRINTF("  Invalid para_1!\n");

                        return error;
                    }
                }

                if (pFclTestCmd->field.attribute.dw == cSlcMode)
                {
                    PARAMETER_CHECK(pFclTestCmd->field.subPage == 0, error)
                    if (error != cEcNoError)
                    {
                        D_PRINTF("  Invalid para_2!\n");
                        return error;
                    }
                }

                if ((GET_PLANE_FROM_CMD(pFclTestCmd->field.cmd) == NAND_PLANES) && (pFclTestCmd->field.startOffset != 0) && (GET_OP_FROM_CMD(pFclTestCmd->field.cmd) ==cIoRead))
                {
                    D_PRINTF("  Invalid para_3!\n");
                    error = cEcError;
                    return error;
                }

                if ((GET_PLANE_FROM_CMD(pFclTestCmd->field.cmd) == NAND_PLANES) && (pFclTestCmd->field.plane != 0))
                {
                    D_PRINTF("  Invalid para_4!\n");
                    return error;
                }

                // Handle command
                error = HandleFclSingleAccess(pFclTestCmd);

                page  += pageOfst;

                if (page >= NAND_PAGES_PER_BLOCK)  //NAND_PAGES_PER_BLOCK
                {
                    done = TRUE;
                    D_PRINTF("[MEDA] ******R/W COMPLETE******\n");
                }
            }
            break;
            }

        #if (LOADER == DISABLE)
        #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
        #if (RR_SOFT_DECODE == TRUE)&&(RR_VTH_TRACK == TRUE)

        case cMediaFclTestCmdHsbRetryRead :
            {
                D_PRINTF("[MEDA] Do HSB\n");
                // FclTestCmd_t FclCmd;

                // FclCmd.field.attribute.bits.xlcMode = cNonSlcMode;
                // FclCmd.field.channel     = 0;
                // FclCmd.field.ce          = 0;
                // FclCmd.field.lun         = 0;
                // FclCmd.field.planes      = 1;
                // FclCmd.field.plane       = 0;
                // FclCmd.field.block       = 0x20;
                // FclCmd.field.wl          = 0;
                // FclCmd.field.subPage     = 0;
                // FclCmd.field.startOffset = 0;
                pFclTestCmd->field.bufferAddress = (uint32_t) smMediaReadBuffAddr;
                pFclTestCmd->field.planes = 1;

                MediaTest_HSB_3ReadRetry(pFclTestCmd);

                break;
            }
        case cMediaFclTestCmdFsbRetryRead :
            {
                #if (RR_TLC_FSB==TRUE)
                D_PRINTF("[MEDA] Do FSB\n");
                // FclTestCmd_t FclCmd;

                // FclCmd.field.attribute.bits.xlcMode = cNonSlcMode;
                // FclCmd.field.channel     = 0;
                // FclCmd.field.ce          = 0;
                // FclCmd.field.lun         = 0;
                // FclCmd.field.planes      = 1;
                // FclCmd.field.plane       = 0;
                // FclCmd.field.block       = 0x20;
                // FclCmd.field.wl          = 0;
                // FclCmd.field.subPage     = 0;
                // FclCmd.field.startOffset = 0;
                pFclTestCmd->field.bufferAddress = (uint32_t) smMediaReadBuffAddr;
                pFclTestCmd->field.planes = 1;

                if (pFclTestCmd->field.attribute.bits.Sb_Dump)
                {
                    D_PRINTF("Sb_Dump\n");
                    MediaTest_FSB_SbDump(pFclTestCmd);
                }
                else
                {
                    MediaTest_FSB_DeepRetry(pFclTestCmd);
                }
                #else
                D_PRINTF("[MEDA] No FSB\n");
                #endif
                break;
            }

        case cMediaFclTestCmdVthRetryRead :
            {
                D_PRINTF("[MEDA] Do vth\n");
                //pFclTestCmd->field.attribute.bits.xlcMode = cNonSlcMode;
                //pFclTestCmd->field.channel     = 0;
                //pFclTestCmd->field.ce          = 0;
                //pFclTestCmd->field.lun         = 0;
                //pFclTestCmd->field.planes      = 1;
                //pFclTestCmd->field.plane       = 0;
                //pFclTestCmd->field.block       = 0x20;
                //pFclTestCmd->field.wl          = 0;
                //pFclTestCmd->field.subPage     = 0;
                //pFclTestCmd->field.startOffset = 0;
                pFclTestCmd->field.bufferAddress = (uint32_t) smMediaReadBuffAddr;
                pFclTestCmd->field.planes = 1;
                pFclTestCmd->field.startOffset = 0;

                MediaTest_Vth_ReadRetry(pFclTestCmd);
                break;
            }

        case cMediaFclTestCmdVthSimpleAnalysis :
            {
                if(pFclTestCmd->field.attribute.bits.xlcMode==cNonSlcMode)//cNonSlcMode=0 cSlcMode=1
                {
                    D_PRINTF("[MEDA] Do VthSimpleAnalysis\n");
                }
                else
                {
                    D_PRINTF("[MEDA] No SLC VthSimpleAnalysis\n");
                    break;
                }
                //TimerTick_t Tick=HalTimer_ReadGlobalTimerTick();
                //pFclTestCmd->field.attribute.bits.xlcMode = cNonSlcMode;
                //pFclTestCmd->field.channel     = 0;
                //pFclTestCmd->field.ce          = 0;
                //pFclTestCmd->field.lun         = 0;
                //pFclTestCmd->field.planes      = 1;
                //pFclTestCmd->field.plane       = 0;
                //pFclTestCmd->field.block       = 0x20;
                //pFclTestCmd->field.wl          = 0;
                //pFclTestCmd->field.subPage     = 0;
                //pFclTestCmd->field.startOffset = 0;
                pFclTestCmd->field.bufferAddress = (uint32_t) smMediaReadBuffAddr;
                pFclTestCmd->field.planes = 1;
                pFclTestCmd->field.startOffset = 0;

                MediaTest_Vth_SimpleAnalysis(pFclTestCmd);
                //D_PRINTF("T:%d.%dus \n",U64_TO_U32_H(HalTimer_GetElapsedTimeUsec(Tick)),U64_TO_U32_L(HalTimer_GetElapsedTimeUsec(Tick)) );
                break;
            }
        #endif //#if (RR_SOFT_DECODE == TRUE)&&(RR_VTH_TRACK == TRUE)

        case cMediaFclTestCmdBlockDiagnosis:
        {
            gNandAnalysis = (MediaNandAnalysisInfo_t*) smNandAnalysis;
            MEM_CLR(gNandAnalysis, sizeof(MediaNandAnalysisInfo_t));

            if (pFclTestCmd->field.attribute.bits.DiagOPMode)
            {
                Debug_Log(cLogNpd, cLogInfo, ("BlkDiag DesMode\n"));
                Media_DisRead(pFclTestCmd);
            }
            else
            {
                Debug_Log(cLogNpd, cLogInfo, ("BlkDiag ManualMode\n"));
                MediaTest_DirectMode_DistributionRead(pFclTestCmd);
            }
            break;
        }

        case cMediaFclTestCmdColumnDiagnosis:
        {
            gNandAnalysis = (MediaNandAnalysisInfo_t*) smNandAnalysis;
            MEM_CLR(gNandAnalysis, sizeof(MediaNandAnalysisInfo_t));

            Debug_Log(cLogNpd, cLogInfo, ("ColumnDiagnosis ManualMode\n"));
            MediaTest_DirectMode_ColumnDiagnosis(pFclTestCmd);
            break;
        }

        #else //#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)

        case cMediaFclTestCmdHsbRetryRead:
        case cMediaFclTestCmdFsbRetryRead:
        case cMediaFclTestCmdVthRetryRead:
        case cMediaFclTestCmdVthSimpleAnalysis:
        case cMediaFclTestCmdBlockDiagnosis:
        case cMediaFclTestCmdColumnDiagnosis:
            Debug_Log(cLogMedia, cLogInfo, ("Msg:No API is handled by this core!\n"));
            break;

        #endif //#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
        #endif //#if (LOADER == DISABLE)

        default:
            error = cEcError;
            D_PRINTF("Invalid CMD|%d\n", GET_GP_FROM_CMD(pFclTestCmd->field.cmd));
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Media Ecc Scan Dump Info

    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Media_EccScanDump(FclTestCmd_t* pFclTestCmd)
{
    uint16_t page, errbit;
    uint8_t  idx, plane, plnaeNum = GET_PLANE_FROM_CMD(pFclTestCmd->field.cmd);

    if (plnaeNum != 1)
    {
        D_PRINTF("[ECC ] plnaeNum error!\n");
        ASSERT(0);
    }
    else
    {
        D_PRINTF("[ECC ] PAA[CH%2d|CE%1d|LN%1d|PN|%1d|BLK0x%4X] AUF[%1d]", pFclTestCmd->field.channel, pFclTestCmd->field.ce, pFclTestCmd->field.lun, pFclTestCmd->field.plane, pFclTestCmd->field.block, pFclTestCmd->field.auFormat);
        for (page = 0; page < NAND_PAGES_PER_BLOCK; page++)
        {
            if (!(page % 3)) D_PRINTF("\n");

            D_PRINTF("(%03X)", page);
            for (idx = 0; idx < NAND_AUS_PER_PAGE; idx++)
            {
                errbit = smDbgBuf.eccScanTbl[page * NAND_AUS_PER_PAGE + idx];
                if      (errbit == 0xE00) D_PRINTF("\033[7;31m%03X\033[m ", errbit);
                else if (errbit == 0xF00) D_PRINTF("\033[7;31m%03X\033[m ", errbit);
                else                     D_PRINTF("%03X ", errbit);
            }
        }
        D_PRINTF("\n");
    }

    MEM_CLR((void*)smDbgBuf.eccScanTbl, (NAND_PAGES_PER_BLOCK * NAND_AUS_PER_PAGE * sizeof(uint16_t)));
}

//-----------------------------------------------------------------------------
/**
    @brief Dump buffer.\n

    @param[in] pFtlTestCmd         the pointer point to the FTL test command which
                                    is still reside in the IPC queue
    @param[in] auSize              The AU size

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void MediaTest_DumpBuffer(FclTestCmd_t* pFclTestCmd, uint32_t auSize)
{
    uint32_t op = GET_OP_FROM_CMD(pFclTestCmd->field.cmd);
    uint32_t bfrAddr = pFclTestCmd->field.bufferAddress;
    uint32_t planeCount;
    uint32_t subPageCount = 0;
    uint32_t auCount = 0;

    ///< Read operation
    if (op == cMediaFclTestRead)
    {
        planeCount = pFclTestCmd->field.planes;
        do
        {
            auCount = pFclTestCmd->field.xferCnt;
            do
            {
                // Debug_DumpMemU32CrossAu((uint32_t)bfrAddr, auSize, 16);
                Debug_DumpMemU32((uint32_t)bfrAddr, auSize); //dump mda all data, 4k*4
                bfrAddr += auSize;
            }
            while (--auCount);
        }
        while (--planeCount);

        return;
    }

    ///< Write operation
    if (pFclTestCmd->field.attribute.bits.nandCmdMode == cNandCmdPageRegHost)
    {
        auCount = NAND_AUS_PER_PAGE;
        do
        {
            Debug_DumpMemU32CrossAu(bfrAddr,auSize, 16);
            bfrAddr += auSize;
        }
        while (--auCount);
        return;
    }

    planeCount = pFclTestCmd->field.planes;
    do
    {
        subPageCount = (pFclTestCmd->field.attribute.bits.xlcMode == cNonSlcMode) ? cTlcPage : 1;

        do
        {
            auCount = NAND_AUS_PER_PAGE;
            do
            {
                Debug_DumpMemU32CrossAu(bfrAddr, auSize, 16);
                bfrAddr += auSize;
            }
            while (--auCount);
        }
        while (--subPageCount);
    }
    while (--planeCount);
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Handle Fcl Single Access.\n

    @param[in] pFtlTestCmd         the pointer point to the FTL test command which
                                    is still reside in the IPC queue
    @return Error Code
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t HandleFclSingleAccess(FclTestCmd_t* pFclTestCmd)
{
    Error_t error;
    FclCmd_t* pFclCmd;
    TimerTick_t tick;
    TimerTick_t ioTransferTime;
    uint32_t sqPendingDwCnt;
    uint32_t auCnt;
    uint32_t op,gp;
    uint16_t plane, block, wl, subpage;
    #if  (LOADER==DISABLE)&&(MEDIA_READRETRY==TRUE)
    FioJob_t *pVTJob;
    #endif

    error   = cEcNoError;
    #if (CO_SUPPORT_SRS_KIOXIA_VUC)
    if(smSrsVucInfo.backEndState == cBE_Standby)
    {
        op = pFclTestCmd->field.cmd;
    }
    else
    #endif
    {
        op      = GET_OP_FROM_CMD(pFclTestCmd->field.cmd);
        gp      = GET_GP_FROM_CMD(pFclTestCmd->field.cmd);
    }
    pFclCmd = NULL;
    tick    = HalTimer_ReadGlobalTimerTick();

/*********************************************************************************
*                              Palladium bring up
*********************************************************************************/
    pFclTestCmd->field.channel = pFclTestCmd->field.channel % NAND_CHANNELS;
    pFclTestCmd->field.ce = pFclTestCmd->field.ce % NAND_CES;
    pFclTestCmd->field.lun = pFclTestCmd->field.lun % NAND_LUNS;
//**********************************************************************************
    pFclTestCmd->field.block = pFclTestCmd->field.block % NAND_BLOCKS_PER_PLANE;
    pFclTestCmd->field.plane = pFclTestCmd->field.plane % NAND_PLANES;
    pFclTestCmd->field.wl = (pFclTestCmd->field.attribute.bits.xlcMode == cNonSlcMode) ? (pFclTestCmd->field.wl % NAND_WLS_PER_BLOCK) : (pFclTestCmd->field.wl % NAND_WLS_PER_BLOCK_SLC);
    pFclTestCmd->field.subPage = (pFclTestCmd->field.attribute.bits.xlcMode == cNonSlcMode) ? pFclTestCmd->field.subPage : 0;
    if (pFclTestCmd->field.attribute.bits.nandCmdMode == cNandCmdLong)
    {
        ///< NOTE: For long mode, only single plane access is allowed.
        pFclTestCmd->field.planes = 1;

        pFclTestCmd->field.startOffset = pFclTestCmd->field.startOffset % NAND_AUS_PER_PAGE; // only read cmd
    }
    else if (pFclTestCmd->field.attribute.bits.nandCmdMode == cNandCmdPageRegHost)
    {
        ///< NOTE: For page buffer mode, only single plane access is allowed.
        pFclTestCmd->field.planes = 1;
    }
    else
    {
        pFclTestCmd->field.startOffset = pFclTestCmd->field.startOffset % NAND_AUS_PER_PAGE; // only read cmd
    }

    switch (op)
    {
        case cMediaFclTestRead:
        case cMediaFclTestRetryRead:
        {
            if (GET_GP_FROM_CMD(pFclTestCmd->field.cmd) != cMediaFclTestMultipleAccessOneByOne)
            {
                Debug_Log(cLogMedia, cLogInfo, ("%dP PLBMP:%Xh CH:%d CE:%d LUN:%d PLANE:%d BLOCK:%04Xh WL:%04Xh SUBPAGE:%d OFFSET:%d TRANSFER:%2d XLC:%d AUF:%d OP:%d\n",
                                                pFclTestCmd->field.planes, pFclTestCmd->field.attribute.bits.plBmp,
                                                pFclTestCmd->field.channel, pFclTestCmd->field.ce, pFclTestCmd->field.lun,
                                                pFclTestCmd->field.plane, pFclTestCmd->field.block, pFclTestCmd->field.wl, pFclTestCmd->field.subPage, pFclTestCmd->field.startOffset,
                                                pFclTestCmd->field.xferCnt, pFclTestCmd->field.attribute.bits.xlcMode, pFclTestCmd->field.auFormat, op));
            }

            pFclCmd                                = Fcl_GetFclCmd();
            pFclCmd->pCmpHandler                   = NULL;
            pFclCmd->attributes.bits.suspendEnable = pFclTestCmd->field.attribute.bits.suspendEnable;
            pFclCmd->attributes.bits.nandCmdMode   = pFclTestCmd->field.attribute.bits.nandCmdMode;
            pFclCmd->pMediaCtx->ioOpCode           = cIoRead;
            pFclCmd->pMediaCtx->status             = cIoStatePass;
            pFclCmd->pMediaCtx->flowCtrl           = cXferFwll;
            pFclCmd->pMediaCtx->ssdResourceLink    = 1;
            pFclCmd->pMediaCtx->notiQueueEnable    = pFclTestCmd->field.attribute.bits.notiQueueEnable;

            if (pFclTestCmd->field.attribute.bits.eccScanEnable)
            {
                pFclCmd->pMediaCtx->dbugMode = DBG_MODE_ECC_SCAN;
                pFclCmd->pMediaCtx->debugPrintDisable = 1;
            }

            if (pFclTestCmd->field.attribute.bits.nandCmdMode == cNandCmdLong)
            {
                ///< TODO cNandCmdLong
                pFclCmd->pMediaCtx->xlcMode              = pFclTestCmd->field.attribute.bits.xlcMode;
                pFclCmd->pMediaCtx->dataFormat           = cMediaAuFmtLong;
                pFclCmd->pMediaCtx->MMH                  = cMMHAuxDrop;
                pFclCmd->pMediaCtx->planeCount           = pFclTestCmd->field.planes;
                pFclCmd->pMediaCtx->auCount              = pFclTestCmd->field.xferCnt * pFclTestCmd->field.planes;
                pFclCmd->pMediaCtx->u.l2p.fields.channel = pFclTestCmd->field.channel;
                pFclCmd->pMediaCtx->u.l2p.fields.ce      = pFclTestCmd->field.ce;
                pFclCmd->pMediaCtx->u.l2p.fields.lun     = pFclTestCmd->field.lun;
                pFclCmd->pMediaCtx->u.l2p.fields.plane   = pFclTestCmd->field.plane;
                pFclCmd->pMediaCtx->u.l2p.fields.block   = pFclTestCmd->field.block;
                pFclCmd->pMediaCtx->u.l2p.fields.offset  = 0;
                if (pFclTestCmd->field.attribute.bits.xlcMode == cNonSlcMode)
                {
                    pFclCmd->pMediaCtx->u.l2p.fields.page = pFclTestCmd->field.wl * cTlcPage + pFclTestCmd->field.subPage;
                }
                else
                {
                    pFclCmd->pMediaCtx->u.l2p.fields.page = pFclTestCmd->field.wl;
                }

                ///< Fill buffer
                pFclCmd->pMediaCtx->pBuffer = (uint32_t *)pFclTestCmd->field.bufferAddress;
                if (pFclTestCmd->field.attribute.bits.disableFillBuffer == 0)
                {
                    Media_FillBufferPattern(pFclCmd, TRUE);
                }
                Fcl_FillBufferPendingList(pFclTestCmd->field.bufferAddress, pFclCmd->pMediaCtx->auCount, pFclCmd);
                pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

                ///< Nand Operation
                pFclCmd->nandOp = cSpFWLLTLCRead;
                sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
                HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
                pFclCmd = Fcl_WaitCompletion();
            }
            else
            {
                ///< TODO cNandCmdNormal
                pFclCmd->pMediaCtx->xlcMode              = pFclTestCmd->field.attribute.bits.xlcMode;
                pFclCmd->pMediaCtx->MMH                  = cMMHLinkList;
                pFclCmd->pMediaCtx->planeCount           = pFclTestCmd->field.planes;
                pFclCmd->pMediaCtx->auCount              = pFclTestCmd->field.xferCnt * pFclTestCmd->field.planes;
                pFclCmd->pMediaCtx->u.l2p.fields.channel = pFclTestCmd->field.channel;
                pFclCmd->pMediaCtx->u.l2p.fields.ce      = pFclTestCmd->field.ce;
                pFclCmd->pMediaCtx->u.l2p.fields.lun     = pFclTestCmd->field.lun;
                pFclCmd->pMediaCtx->u.l2p.fields.plane   = pFclTestCmd->field.plane;
                pFclCmd->pMediaCtx->u.l2p.fields.block   = pFclTestCmd->field.block;
                pFclCmd->pMediaCtx->u.l2p.fields.offset  = pFclTestCmd->field.startOffset;
                if (pFclTestCmd->field.attribute.bits.xlcMode == cNonSlcMode)
                {
                    pFclCmd->pMediaCtx->u.l2p.fields.page = pFclTestCmd->field.wl* cTlcPage + pFclTestCmd->field.subPage;
                }
                else
                {
                    pFclCmd->pMediaCtx->u.l2p.fields.page = pFclTestCmd->field.wl;
                }

                ///< auFormat
                if (pFclTestCmd->field.auFormat == 0)
                    pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtE2e4KBAux;
                #if METADATA_FUNC_SUPPORT
                else if (pFclTestCmd->field.auFormat == 1)
                    pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtE2e4KBAux8BHMeta;
                else if (pFclTestCmd->field.auFormat == 2)
                    pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtE2e4KBAux64BHMeta;
                #endif
                else
                    pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtE2e4KBAux;

                ///< Fill buffer
                pFclCmd->pMediaCtx->pBuffer = (uint32_t *)pFclTestCmd->field.bufferAddress;
                if (pFclTestCmd->field.attribute.bits.disableFillBuffer == 0)
                {
                    Media_FillBufferPattern(pFclCmd, TRUE);
                }
                Fcl_FillBufferPendingList(pFclTestCmd->field.bufferAddress, pFclCmd->pMediaCtx->auCount, pFclCmd);
                pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

                ///< Nand Operation
                if (pFclTestCmd->field.attribute.bits.nandCmdMode == cNandCmdPageRegHost)
                {
                    // Call Page Register Read Operation
                    pFclCmd->nandOp = cSpPageRegRead;
                }
                else
                {
                    if (pFclTestCmd->field.planes == 1)
                    {
                        // Call Single plane read operation
                        pFclCmd->nandOp = (pFclCmd->pMediaCtx->xlcMode == cSlcMode) ? cSpSLCRead : cSpFWLLTLCRead;
                    }
                    else
                    {
                        // Call Multi plane read operation
                        pFclCmd->nandOp = cMpRead;
                        D_PRINTF("Not support Multi-plane read operation\n");
                        ASSERT(0);
                    }

                    #if (LOADER==DISABLE)&&(MEDIA_READRETRY==TRUE)
                    if((gp==cMediaFclTestCmdShiftRead) || (op == cMediaFclTestRetryRead))
                    {
                        pVTJob = AplReadRetry_PopJob(RR_JOB_POOL_FREE);

                        pFclCmd->jobIdx                   = (uint32_t)pVTJob;
                        pFclCmd->nandOp                   = cReadRetryAu;
                        pVTJob->reqHdr.op                 = cReqMediaReadRetryCmdShiftRd;
                        pVTJob->pRRData->vth[3].rr.skip  |= RR_PMA_CTL_LAST;
                        pRRInfo->scanPaaSIdx[pVTJob->fid] = 0;
                        pRRInfo->scanPaaEIdx[pVTJob->fid] = 3;
                        gCmdShiftRd                       = pFclTestCmd->field.cmdshiftRd;
                        Debug_Log(cLogMedia, cLogInfo, ("CmdShiftRead:0x%8x Jop:%d Nop:%d D0:0x%2x D1:0x%2x D2:0x%2x D3:0x%2x\n",gCmdShiftRd,
                                  pVTJob->reqHdr.op,pFclCmd->nandOp,GET_BITS(gCmdShiftRd, 7, 0),GET_BITS(gCmdShiftRd,15, 8),GET_BITS(gCmdShiftRd,23,16),GET_BITS(gCmdShiftRd,31,24)));
                    }
                    #endif
                }

                sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
                HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

                tick    = HalTimer_ReadGlobalTimerTick();

                pFclCmd = Fcl_WaitCompletion();

                ioTransferTime = HalTimer_GetElapsedTimeUsec(tick);

                #if (LOADER==DISABLE)&&(MEDIA_READRETRY==TRUE)
                if((gp==cMediaFclTestCmdShiftRead) || (op == cMediaFclTestRetryRead))
                {
                    pFclCmd->nandOp                   = 0;
                    pVTJob->reqHdr.op                 = 0;
                    pVTJob->pRRData->vth[3].rr.skip   = 0;
                    pRRInfo->scanPaaSIdx[pVTJob->fid] = 0;
                    pRRInfo->scanPaaEIdx[pVTJob->fid] = 0;
                    gCmdShiftRd                       = 0;

                    AplReadRetry_PushJob(RR_JOB_POOL_FREE, pVTJob, RR_JOB_POS_TAIL);
                }
                #endif
            }

            #if(LOADER == DISABLE)
            if (op == cMediaFclTestRead)
            {
                gNandCmdResponse.cmdType = cNandRead;
            }
            else if (op == cMediaFclTestRetryRead)
            {
                gNandCmdResponse.cmdType = cNandRetryRead;
            }
            #endif

            if ((pFclCmd != NULL) && (pFclCmd->pMediaCtx->status == cIoStatePass) && (GET_GP_FROM_CMD(pFclTestCmd->field.cmd) != cMediaFclTestMultipleAccessOneByOne))
            {
                #if (!CHK_FW_TYPE(FW_MAF))
                ///< Dump buffer
                if (pFclCmd->attributes.bits.nandCmdMode == cNandCmdLong)
                {
                    MediaTest_DumpBuffer(pFclTestCmd, (NAND_PAGE_SIZE / NAND_AUS_PER_PAGE));
                }
                else
                {
                    MediaTest_DumpBuffer(pFclTestCmd, (gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize + sizeof(Aux_t)));
                }
                #endif

            }
            break;
        }
        case cMediaFclTestWrite:
        {
            if (GET_GP_FROM_CMD(pFclTestCmd->field.cmd) != cMediaFclTestMultipleAccessOneByOne)
            {
                Debug_Log(cLogMedia, cLogInfo, ("%dP PLBMP:%Xh CH:%d CE:%d LUN:%d PLANE:%d BLOCK:%04Xh WL:%04Xh SUBPAGE:%d OFFSET:%d TRANSFER:%2d XLC:%d AUF:%d OP:%d\n",
                                                pFclTestCmd->field.planes, pFclTestCmd->field.attribute.bits.plBmp,
                                                pFclTestCmd->field.channel, pFclTestCmd->field.ce, pFclTestCmd->field.lun,
                                                pFclTestCmd->field.plane, pFclTestCmd->field.block, pFclTestCmd->field.wl, pFclTestCmd->field.subPage, 0,
                                                (NAND_AUS_PER_WL * pFclTestCmd->field.planes), pFclTestCmd->field.attribute.bits.xlcMode, pFclTestCmd->field.auFormat, op));
            }

            pFclCmd                                  = Fcl_GetFclCmd();
            pFclCmd->pCmpHandler                     = NULL;
            pFclCmd->attributes.bits.suspendEnable   = pFclTestCmd->field.attribute.bits.suspendEnable;
            pFclCmd->attributes.bits.nandCmdMode     = pFclTestCmd->field.attribute.bits.nandCmdMode;
            pFclCmd->pMediaCtx->ioOpCode             = cIoWrite;
            pFclCmd->pMediaCtx->status               = cIoStatePass;
            pFclCmd->pMediaCtx->flowCtrl             = cXferFwll;
            pFclCmd->pMediaCtx->planeCount           = pFclTestCmd->field.planes;
            pFclCmd->pMediaCtx->u.l2p.fields.channel = pFclTestCmd->field.channel;
            pFclCmd->pMediaCtx->u.l2p.fields.ce      = pFclTestCmd->field.ce;
            pFclCmd->pMediaCtx->u.l2p.fields.lun     = pFclTestCmd->field.lun;
            pFclCmd->pMediaCtx->u.l2p.fields.plane   = pFclTestCmd->field.plane;
            pFclCmd->pMediaCtx->u.l2p.fields.block   = pFclTestCmd->field.block;
            pFclCmd->pMediaCtx->u.l2p.fields.offset  = 0;

            pFclCmd->pMediaCtx->xlcMode              = pFclTestCmd->field.attribute.bits.xlcMode;
            if (pFclTestCmd->field.attribute.bits.xlcMode == cNonSlcMode)
            {
                if (pFclTestCmd->field.attribute.bits.nandCmdMode == cNandCmdPageRegHost)
                {
                    pFclCmd->pMediaCtx->auCount = NAND_AUS_PER_PAGE;
                }
                else
                {
                    pFclCmd->pMediaCtx->auCount = NAND_AUS_PER_PAGE * NAND_SUBPAGES_PER_WL * pFclTestCmd->field.planes;
                }
                pFclCmd->pMediaCtx->u.l2p.fields.page = pFclTestCmd->field.wl * cTlcPage + pFclTestCmd->field.subPage;
            }
            else
            {
                pFclCmd->pMediaCtx->auCount = NAND_AUS_PER_PAGE * pFclTestCmd->field.planes;
                pFclCmd->pMediaCtx->u.l2p.fields.page = pFclTestCmd->field.wl;
            }

            ///< auFormat
            if (pFclTestCmd->field.auFormat == 0)
                pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtE2e4KBAux;
            #if METADATA_FUNC_SUPPORT
            else if (pFclTestCmd->field.auFormat == 1)
                pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtE2e4KBAux8BHMeta;
            else if (pFclTestCmd->field.auFormat == 2)
                pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtE2e4KBAux64BHMeta;
            #endif
            else
                pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtE2e4KBAux;

            if (pFclCmd->attributes.bits.nandCmdMode == cNandCmdLong)
                pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtLong;

            ///< RAID
            if (pFclTestCmd->field.attribute.bits.raidEnable)
            {
                pFclCmd->pMediaCtx->raidInfo.dw = pFclTestCmd->field.u.raidInfo.dw;
            }

            ///< MMH
            if (gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].mediaMetadataSize != 0)
            {
                pFclCmd->pMediaCtx->MMH = cMMHAuxQueue;
                if (pFclTestCmd->field.attribute.bits.raidEnable && pFclTestCmd->field.u.raidInfo.raidCmd == cDsmDescRaidParityOutWithRelease)
                {
                    pFclCmd->pMediaCtx->MMH = cMMHLinkList;
                }
            }
            else
            {
                pFclCmd->pMediaCtx->MMH = cMMHAuxDrop;
            }

            ///< Fill the AUX data
            if (pFclCmd->pMediaCtx->MMH == cMMHAuxQueue)
            {
                uint32_t auxCntPer8Byte = gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].mediaMetadataSize;
                uint32_t auxPattern[(pFclCmd->pMediaCtx->auCount) * 2];

                for (uint8_t AUNUM = 0; AUNUM < pFclCmd->pMediaCtx->auCount; AUNUM++)
                {
                    D_PRINTF("auxPattern[%2d]|", AUNUM);
                    // auxPattern = (pFclCmd->pMediaCtx->auCount * pFclCmd->pMediaCtx->u.l2p.fields.page) + auCnt;
                    for (uint8_t size = 0; size < 2; size++)
                    {
                        auxPattern[(AUNUM * 2) + size] = 0x1111110 + AUNUM;
                        D_PRINTF("%x ", auxPattern[(AUNUM * 2) + size]);
                    }
                    D_PRINTF("\n");
                    // HalDsm_PushDataToExtSqOrAbortQueue(gFclDsmQueueMgr.sqPacks[0].pSqAuxDataQueue, &auxPattern[(AUNUM * 2)], 2);
                }

                HalDsm_PushDataToExtSqOrAbortQueue(gFclDsmQueueMgr.sqPacks[0].pSqAuxDataQueue, &auxPattern[0], ((MEDIA_METADATA_SIZE/ sizeof(uint32_t)) * pFclCmd->pMediaCtx->auCount));
                Error_t error = HalDsm_UpdateExtSqWrPtr(gFclDsmQueueMgr.sqPacks[0].pSqAuxDataQueue, ((MEDIA_METADATA_SIZE/ sizeof(uint32_t)) * pFclCmd->pMediaCtx->auCount));

                if (error != cEcNoError) ASSERT(error);
            }

            ///< Fill buffer
            pFclCmd->pMediaCtx->pBuffer = (uint32_t *)pFclTestCmd->field.bufferAddress;
            if ((pFclTestCmd->field.attribute.bits.disableFillBuffer == 0) && (pFclTestCmd->field.attribute.bits.srsEnable != SRSCmdEnable))
            {
                Media_FillBufferPattern(pFclCmd, TRUE);
            }
            Fcl_FillBufferPendingList(pFclTestCmd->field.bufferAddress, pFclCmd->pMediaCtx->auCount, pFclCmd);
            pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

            ///< Nand Operation
            if (pFclTestCmd->field.attribute.bits.nandCmdMode == cNandCmdPageRegHost)
            {
                pFclCmd->nandOp = cSpPageRegWrite;
            }
            else
            {
                if (pFclTestCmd->field.planes == 1)
                {
                    // Call Single plane write operation
                    pFclCmd->nandOp = (pFclCmd->pMediaCtx->xlcMode == cSlcMode) ? cSpSlcWrite : cSpTlcWrite;
                }
                else
                {
                    // Call multi plane write operation
                    pFclCmd->nandOp = (pFclCmd->pMediaCtx->xlcMode == cSlcMode) ? cMpSlcWrite : cMpTlcWrite;
                    pFclCmd->pMediaCtx->u.l2p.fields.plBmp = pFclTestCmd->field.attribute.bits.plBmp;
                    pFclCmd->pMediaCtx->u.l2p.fields.blockP1 = pFclCmd->pMediaCtx->u.l2p.fields.block;
                    #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
                    pFclCmd->pMediaCtx->u.l2p.fields.blockP2 = pFclCmd->pMediaCtx->u.l2p.fields.block;
                    pFclCmd->pMediaCtx->u.l2p.fields.blockP3 = pFclCmd->pMediaCtx->u.l2p.fields.block;
                    #endif
                }
            }

            sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
            HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

            tick    = HalTimer_ReadGlobalTimerTick();

            pFclCmd = Fcl_WaitCompletion();

            ioTransferTime = HalTimer_GetElapsedTimeUsec(tick);

            #if (CO_SUPPORT_SRS_KIOXIA_VUC)
            if (smSrsVucInfo.backEndState == cBE_Standby)
            {
                gNandCmdResponse.cmdType = cNandWrite;
            }
            #endif

            #if (!CHK_FW_TYPE(FW_MAF))
            if ((pFclCmd != NULL) && (pFclCmd->pMediaCtx->status == cIoStatePass) && (GET_GP_FROM_CMD(pFclTestCmd->field.cmd) != cMediaFclTestMultipleAccessOneByOne))
            {
                ///< Dump buffer
                MediaTest_DumpBuffer(pFclTestCmd, gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize);
            }
            #endif
            break;
        }
        case cMediaFclTestErase:
        {
            if (GET_GP_FROM_CMD(pFclTestCmd->field.cmd) != cMediaFclTestMultipleAccessOneByOne)
            {
                Debug_Log(cLogMedia, cLogInfo, ("%dP PLBMP:%Xh CH:%d CE:%d LUN:%d PLANE:%d BLOCK:%04Xh WL:%04Xh SUBPAGE:%d OFFSET:%d TRANSFER:%2d XLC:%d AUF:%d OP:%d\n",
                                                pFclTestCmd->field.planes, pFclTestCmd->field.attribute.bits.plBmp,
                                                pFclTestCmd->field.channel, pFclTestCmd->field.ce, pFclTestCmd->field.lun,
                                                pFclTestCmd->field.plane, pFclTestCmd->field.block, 0, 0, 0,
                                                0, pFclTestCmd->field.attribute.bits.xlcMode, pFclTestCmd->field.auFormat, op));
            }

            pFclCmd                                  = Fcl_GetFclCmd();
            pFclCmd->pCmpHandler                     = NULL;
            pFclCmd->attributes.bits.nandCmdMode     = pFclTestCmd->field.attribute.bits.nandCmdMode;
            pFclCmd->pMediaCtx->ioOpCode             = cErase;
            pFclCmd->pMediaCtx->status               = cIoStatePass;
            pFclCmd->pMediaCtx->flowCtrl             = cXferFwll;
            pFclCmd->pMediaCtx->planeCount           = pFclTestCmd->field.planes;
            pFclCmd->pMediaCtx->auCount              = 0;
            pFclCmd->pMediaCtx->pBuffer              = 0;
            pFclCmd->pMediaCtx->u.l2p.fields.channel = pFclTestCmd->field.channel;
            pFclCmd->pMediaCtx->u.l2p.fields.ce      = pFclTestCmd->field.ce;
            pFclCmd->pMediaCtx->u.l2p.fields.lun     = pFclTestCmd->field.lun;
            pFclCmd->pMediaCtx->u.l2p.fields.plane   = pFclTestCmd->field.plane;
            pFclCmd->pMediaCtx->u.l2p.fields.block   = pFclTestCmd->field.block;
            pFclCmd->pMediaCtx->u.l2p.fields.offset  = 0;
            pFclCmd->pMediaCtx->xlcMode              = pFclTestCmd->field.attribute.bits.xlcMode;

            ///< auFormat
            if (pFclTestCmd->field.auFormat == 0)
                pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtE2e4KBAux;
            #if METADATA_FUNC_SUPPORT
            else if (pFclTestCmd->field.auFormat == 1)
                pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtE2e4KBAux8BHMeta;
            else if (pFclTestCmd->field.auFormat == 2)
                pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtE2e4KBAux64BHMeta;
            #endif
            else
                pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtE2e4KBAux;

            ///< Nand Operation
            if (pFclTestCmd->field.planes == 1)
            {
                //Call Single plane erase operation
                pFclCmd->nandOp = (pFclCmd->pMediaCtx->xlcMode == cSlcMode) ? cSpSlcErase : cSpTlcErase; //cSpErase;

            }
            else
            {
                //Call multi plane erase operation
                pFclCmd->nandOp = (pFclCmd->pMediaCtx->xlcMode == cSlcMode) ? cMpSlcErase : cMpTlcErase;
                pFclCmd->pMediaCtx->u.l2p.fields.plBmp = pFclTestCmd->field.attribute.bits.plBmp;
                pFclCmd->pMediaCtx->u.l2p.fields.blockP1 = pFclCmd->pMediaCtx->u.l2p.fields.block;
                #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
                pFclCmd->pMediaCtx->u.l2p.fields.blockP2 = pFclCmd->pMediaCtx->u.l2p.fields.block;
                pFclCmd->pMediaCtx->u.l2p.fields.blockP3 = pFclCmd->pMediaCtx->u.l2p.fields.block;
                #endif
            }

            sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
            HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

            tick    = HalTimer_ReadGlobalTimerTick();

            pFclCmd = Fcl_WaitCompletion();

            ioTransferTime = HalTimer_GetElapsedTimeUsec(tick);

            #if (CO_SUPPORT_SRS_KIOXIA_VUC)
            if (smSrsVucInfo.backEndState == cBE_Standby)
            {
                gNandCmdResponse.cmdType = cNandErase;
            }
            #endif

            break;
        }
        #if(CO_SUPPORT_SRS_KIOXIA_VUC)
        case cMediaFclTestNandResponse:
        {
            ///< VUC output data to host(Erase Write Command Response)
            if (smSrsVucInfo.backEndState == cBE_Standby)
            {
                uint32_t* pHostBuffer = NULL;
                pHostBuffer = (uint32_t *)pFclTestCmd->field.hostBuffer;
                MEM_COPY(pHostBuffer, &gNandCmdResponse, sizeof(uint32_t)*2);
            }
            break;
        }
        #endif

        default:
            break;
    }

    #if (CO_SUPPORT_SRS_KIOXIA_VUC)
    if ((smSrsVucInfo.backEndState == cBE_Standby) && (pFclTestCmd->field.cmd != cMediaFclTestNandResponse))
    {
        gNandCmdResponse.cmdSts     = pFclCmd->pMediaCtx->status;
        gNandCmdResponse.b.channel  = pFclCmd->pMediaCtx->u.l2p.fields.channel;
        gNandCmdResponse.b.ce       = pFclCmd->pMediaCtx->u.l2p.fields.ce;
        gNandCmdResponse.b.lun      = pFclCmd->pMediaCtx->u.l2p.fields.lun;
        plane                       = pFclCmd->pMediaCtx->u.l2p.fields.plane;
        block                       = pFclCmd->pMediaCtx->u.l2p.fields.block;
        wl                          = pFclCmd->pMediaCtx->u.l2p.fields.page / gNfInfo.numProgUnit;
        subpage                     = pFclCmd->pMediaCtx->u.l2p.fields.page % gNfInfo.numProgUnit;
        gNandCmdResponse.paaAddr    = (plane << M_PAA_PLANE_OFFSET) | (block << M_PAA_BLOCK_OFFSET) | (wl << M_PAA_WL_OFFSET) | (subpage << M_PAA_SUBPAGES_OFFSET);

        if ((op == cMediaFclTestRead) || (op == cMediaFclTestRetryRead))
        {
            ///< VUC output data to host && Copy Read Buffer Data
            uint32_t* pHostBuffer = NULL;
            uint32_t* bfrAddr = NULL;
            pHostBuffer = (uint32_t *)pFclTestCmd->field.hostBuffer;
            MEM_COPY(pHostBuffer ,&gNandCmdResponse, sizeof(NandCmdResponse_t));

            bfrAddr =(uint32_t*)pFclTestCmd->field.bufferAddress;
            pHostBuffer += BYTE_SHIFT / sizeof(uint32_t);
            MEM_COPY(pHostBuffer ,bfrAddr, sizeof(uint32_t) * gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize);
        }
    }
    #endif

    if ((GET_GP_FROM_CMD(pFclTestCmd->field.cmd) != cMediaFclTestMultipleAccessOneByOne) && (pFclTestCmd->field.cmd != cMediaFclTestNandResponse))
    {
        Debug_Log(cLogMedia, cLogInfo, ("ioTransferTime=%d%d(usec)\n", U64_TO_U32_H(ioTransferTime), U64_TO_U32_L(ioTransferTime)));
        Debug_Log(cLogMedia, cLogInfo, ("%d of 1 command Passed.\n", ((pFclCmd!=NULL) && (pFclCmd->pMediaCtx->status == cIoStatePass)) ? 1 : 0));
    }

    if ((pFclCmd == NULL) || (pFclCmd->pMediaCtx->status != cIoStatePass))
    {
        error = cEcError;
    }

    if (pFclCmd != NULL)
    {
        Fcl_ReleaseFclCmd(pFclCmd);
    }

    return error;
}

void Media_DumpBuffer(uint32_t bfrAddr, uint32_t planeCount, uint32_t subPageCount, uint32_t auSize)
{
    uint32_t auCount, subPageCnt, planeCnt;

    planeCnt = planeCount;
    do
    {
        subPageCnt = subPageCount;
        do
        {
                auCount = NAND_AUS_PER_PAGE;
                do
                {
                    // Debug_DumpMemU32CrossAu(bfrAddr, auSize, 16);
                    Debug_DumpMemU32((uint32_t)bfrAddr, auSize); // dump mda all data
                    bfrAddr += auSize;
                } while (--auCount);
        } while (--subPageCnt);
    } while (--planeCnt);
}

#if (LOADER == DISABLE)
#if (XOR_SUPPORT_CQ == TRUE)
void Media_MdaAesDecryptionTest(uint32_t nsid, uint32_t lba, uint32_t stream)
{
    uint32_t auFmt;
    uint32_t hlbuSize;
    uint32_t auIdx;
    uint32_t srcbaseAddr;
    uint32_t destbaseAddr;

    if (stream == 0)
        auFmt = cMediaAuFmtE2e4KBAux;
    #if METADATA_FUNC_SUPPORT
    else if (stream == 1)
        auFmt = cMediaAuFmtE2e4KBAux8BHMeta;
    else if (stream == 2)
        auFmt = cMediaAuFmtE2e4KBAux64BHMeta;
    #endif
    else
        auFmt = cMediaAuFmtE2e4KBAux;

    hlbuSize = gFcl.flcEcuAuFmtInfo[auFmt].ecuFmtHlbuSize;

    if (gMediaDecryptBuffAddr == NULL)
    {
        gMediaDecryptBuffAddr = (uint32_t*)DDR_AllocBuffer("gMediaDecryptBuffAddr", gNfInfo.sizeFullPage, 8);
        MEM_CLR(gMediaDecryptBuffAddr, ALIGN_CEIL(gNfInfo.sizeFullPage, 8));
    }

    D_PRINTF("MDA AESDECRYPT NSID|%x LBA|%x STM|%x HLBUSIZE|%x ADDR SRC.DEST|%x.%x\n", nsid, lba, stream, hlbuSize, smMediaReadBuffAddr, gMediaDecryptBuffAddr);
    for (auIdx = 0; auIdx < gNfInfo.numFrag; auIdx++)
    {
        srcbaseAddr = ((uint32_t)smMediaReadBuffAddr) + (auIdx * (hlbuSize + sizeof(Aux_t)));
        destbaseAddr = ((uint32_t)gMediaDecryptBuffAddr) + (auIdx * (hlbuSize + sizeof(Aux_t)));
        D_PRINTF("AUX  AU|%d SRC.DEST|%x.%x\n", auIdx, srcbaseAddr, destbaseAddr);

        MEM_COPY((uint32_t*)destbaseAddr, (uint32_t*)srcbaseAddr, sizeof(Aux_t));

        srcbaseAddr += sizeof(Aux_t);
        destbaseAddr += sizeof(Aux_t);
        D_PRINTF("USER AU|%d SRC.DEST|%x.%x\n", auIdx, srcbaseAddr, destbaseAddr);
        if (XOR_CQ_ACT)
        {
            xorTrkInfo.forceUpdCQ = TRUE;
            HalXor_UpdateJobStatus(pXorQueueMgr);
        }

        HalXor_ProcCopyCmd(pXorQueueMgr, HalCpu_GetAxiAddr((uint64_t)srcbaseAddr), HalCpu_GetAxiAddr((uint64_t)destbaseAddr), hlbuSize, 1, 0, 1, 0, lba, cXorLinearAddressMode, 0, NULL, 0, XOR_AES_DECRYPT, nsid);
    }

    if (XOR_CQ_ACT)
    {
        xorTrkInfo.forceUpdCQ = TRUE;
        HalXor_UpdateJobStatus(pXorQueueMgr);
    }

    Media_DumpBuffer((uint32_t)gMediaDecryptBuffAddr, 1, 1, hlbuSize + sizeof(Aux_t));
}
#endif

#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)

#if (RR_SOFT_DECODE == TRUE)&&(RR_VTH_TRACK == TRUE)

DRAM_CODE static Error_t MediaTest_HSB_3ReadRetry(FclTestCmd_t* pFclTestCmd)
{
    FclCmd_t* pFclCmd = NULL;

    pFclCmd = Fcl_GetFclCmd();

    pFclCmd->pCmpHandler = NULL;

    pFclCmd->attributes.bits.suspendEnable = 0;

    pFclCmd->pMediaCtx->xlcMode         = pFclTestCmd->field.attribute.bits.xlcMode;
    pFclCmd->pMediaCtx->planeCount      = pFclTestCmd->field.planes;
    pFclCmd->pMediaCtx->MMH             = cMMHAuxDrop;
    pFclCmd->pMediaCtx->ioOpCode             = cIoRead;
    pFclCmd->pMediaCtx->auCount              = 1;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)pFclTestCmd->field.channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = (uint8_t)pFclTestCmd->field.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = (uint8_t)pFclTestCmd->field.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane   = pFclTestCmd->field.plane;
    pFclCmd->pMediaCtx->u.l2p.fields.block   = pFclTestCmd->field.block;
    pFclCmd->pMediaCtx->ssdResourceLink    = 1;
    pFclCmd->pMediaCtx->notiQueueEnable = 1;
    pFclCmd->pMediaCtx->dbugMode = DBG_MODE_ECC_SCAN;

    if (pFclTestCmd->field.attribute.bits.xlcMode == cNonSlcMode)
    {
        pFclCmd->pMediaCtx->u.l2p.fields.page = pFclTestCmd->field.wl* cTlcPage + pFclTestCmd->field.subPage;
    }
    else
    {
        pFclCmd->pMediaCtx->u.l2p.fields.page = pFclTestCmd->field.wl;
    }

    pFclCmd->pMediaCtx->u.l2p.fields.offset = pFclTestCmd->field.startOffset;
    pFclCmd->pMediaCtx->pBuffer             = (uint32_t *)pFclTestCmd->field.bufferAddress;
    pFclCmd->pMediaCtx->planeCount     = pFclTestCmd->field.planes;
    pFclCmd->pMediaCtx->status              = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl            = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat          = cMediaAuFmtHsbRetry4KBAux; // cMediaAuFmtE2e4KBAUXCRC; // cMediaAuFmtE2e4KBAUXCRC8BHMETA // cMediaAuFmtE2e4KBAux

    ///< Fill buffer
    if (pFclTestCmd->field.attribute.bits.disableFillBuffer == 0)
    {
        Media_FillBufferPattern(pFclCmd, TRUE);
    }

    Fcl_FillBufferPendingList(pFclTestCmd->field.bufferAddress, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    pFclCmd->nandOp = cHSBRead;

    FioJob_t*  pRRJob;

    pRRJob = AplReadRetry_PopJob(RR_JOB_POOL_FREE);

    pFclCmd->jobIdx                   = (uint32_t)pRRJob;
    pRRJob->reqHdr.op                 = cReqMediaHSBReadRetry;
    pRRInfo->scanPaaSIdx[pRRJob->fid] = pFclCmd->pMediaCtx->u.l2p.fields.offset;
    pRRInfo->scanPaaEIdx[pRRJob->fid] = pFclCmd->pMediaCtx->u.l2p.fields.offset;
    gVTInfo[pRRJob->fid].shiftV[0]    = 0;
    gVTInfo[pRRJob->fid].shiftV[1]    = 0;
    gVTInfo[pRRJob->fid].shiftV[2]    = 0;
    gVTInfo[pRRJob->fid].shiftV[3]    = 0;

    if (pFclTestCmd->field.attribute.bits.xlcMode == cNonSlcMode)
    {
        pFclCmd->pMediaCtx->retryCnt  = MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT;
    }
    else
    {
        pFclCmd->pMediaCtx->retryCnt  = MAX_1BRETRY_COUNT_SLC + MAX_VTH_TRACKING_COUNT_SLC;
    }

    HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);

    pFclCmd = Fcl_WaitCompletion();

    pRRJob->reqHdr.op                 = 0;
    pRRInfo->scanPaaSIdx[pRRJob->fid] = 0;
    pRRInfo->scanPaaEIdx[pRRJob->fid] = 0;

    AplReadRetry_PushJob(RR_JOB_POOL_FREE, pRRJob, RR_JOB_POS_TAIL);

    ///< VUC output data to host
    if (pFclCmd != NULL)
    {
        #if(CO_SUPPORT_SRS_KIOXIA_VUC)
        if (smSrsVucInfo.backEndState == cBE_Standby)
        {
            uint32_t* pHostBuffer = NULL;
            uint32_t*  bfrAddr = NULL;
            MEM_CLR(&compleInfo, sizeof(SbCompInfo_t));

            bfrAddr =(uint32_t*)pFclTestCmd->field.bufferAddress;
            pHostBuffer = (uint32_t *)pFclTestCmd->field.hostBuffer;

            compleInfo.ch_F   = 0x48;
            compleInfo.ch_S   = 0x53;
            compleInfo.ch_B   = 0x42;
            compleInfo.pass = (pFclCmd->pMediaCtx->status == cIoStatePass) ? 0 : 1;
            compleInfo.fbc  = smDbgBuf.eccScanTbl[pFclCmd->pMediaCtx->u.l2p.fields.page * NAND_AUS_PER_PAGE + pFclCmd->pMediaCtx->u.l2p.fields.offset];

            MEM_COPY(&compleInfo.data, bfrAddr, sizeof(uint32_t) * gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize / 4);
            MEM_COPY(pHostBuffer, &compleInfo, sizeof(SbCompInfo_t));
        }
        else
        #endif
        {
            D_PRINTF("%c%c%c FBC = %d\n", 0x48, 0x53, 0x42, smDbgBuf.eccScanTbl[pFclCmd->pMediaCtx->u.l2p.fields.page * NAND_AUS_PER_PAGE + pFclCmd->pMediaCtx->u.l2p.fields.offset]);
            D_PRINTF("4KB Data After ECC\n");
            MediaTest_DumpBuffer(pFclTestCmd, gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize);
        }

        Fcl_ReleaseFclCmd(pFclCmd);
    }

    MEM_CLR((void*)smDbgBuf.eccScanTbl, (NAND_PAGES_PER_BLOCK * NAND_AUS_PER_PAGE * sizeof(uint16_t)));

    return cEcNoError;
}

#if (RR_TLC_FSB==TRUE)
DRAM_CODE static Error_t MediaTest_FSB_DeepRetry(FclTestCmd_t* pFclTestCmd)
{
    FclCmd_t* pFclCmd = NULL;
    uint8_t   readCnt;
    uint8_t   ecIdx, peIdx;
    uint32_t  fbcCnt = 0;
    // parallelUintMgr_t* pPuMgr = (parallelUintMgr_t*)smPuMgr;
    ruMgrSruNode_t* pSRuNodeBuff = (ruMgrSruNode_t*)smSRuNodeBuff;


    pFclCmd = Fcl_GetFclCmd();

    pFclCmd->pCmpHandler = NULL;

    pFclCmd->attributes.bits.suspendEnable = 0;

    pFclCmd->pMediaCtx->xlcMode         = pFclTestCmd->field.attribute.bits.xlcMode;
    pFclCmd->pMediaCtx->planeCount      = pFclTestCmd->field.planes;
    pFclCmd->pMediaCtx->MMH             = cMMHAuxDrop;
    pFclCmd->pMediaCtx->ioOpCode             = cIoRead;
    pFclCmd->pMediaCtx->auCount              = 1;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)pFclTestCmd->field.channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = (uint8_t)pFclTestCmd->field.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = (uint8_t)pFclTestCmd->field.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane   = pFclTestCmd->field.plane;
    pFclCmd->pMediaCtx->u.l2p.fields.block   = pFclTestCmd->field.block;
    pFclCmd->pMediaCtx->ssdResourceLink    = 1;

    if (pFclTestCmd->field.attribute.bits.xlcMode == cNonSlcMode)
    {
        pFclCmd->pMediaCtx->u.l2p.fields.page = pFclTestCmd->field.wl* cTlcPage + pFclTestCmd->field.subPage;
    }
    else
    {
        pFclCmd->pMediaCtx->u.l2p.fields.page = pFclTestCmd->field.wl;
    }

    pFclCmd->pMediaCtx->u.l2p.fields.offset = pFclTestCmd->field.startOffset;
    pFclCmd->pMediaCtx->pBuffer             = (uint32_t *)pFclTestCmd->field.bufferAddress;
    pFclCmd->pMediaCtx->planeCount     = pFclTestCmd->field.planes;
    pFclCmd->pMediaCtx->status              = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl            = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat          = cMediaAuFmtHsbRetry4KBAux; // cMediaAuFmtE2e4KBAUXCRC; // cMediaAuFmtE2e4KBAUXCRC8BHMETA // cMediaAuFmtE2e4KBAux

    ///< Fill buffer
    if (pFclTestCmd->field.attribute.bits.disableFillBuffer == 0)
    {
        Media_FillBufferPattern(pFclCmd, TRUE);
    }

    Fcl_FillBufferPendingList(pFclTestCmd->field.bufferAddress, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    pFclCmd->nandOp = cFSBRead;
    FioJob_t*  pRRJob;

    pRRJob = AplReadRetry_PopJob(RR_JOB_POOL_FREE);

    pFclCmd->jobIdx                   = (uint32_t)pRRJob;
    pRRJob->reqHdr.op                 = cReqMediaFSBReadRetry;
    pRRInfo->scanPaaSIdx[pRRJob->fid] = pFclCmd->pMediaCtx->u.l2p.fields.offset;
    pRRInfo->scanPaaEIdx[pRRJob->fid] = pFclCmd->pMediaCtx->u.l2p.fields.offset;
    gVTInfo[pRRJob->fid].shiftV[0]    = 0;
    gVTInfo[pRRJob->fid].shiftV[1]    = 0;
    gVTInfo[pRRJob->fid].shiftV[2]    = 0;
    gVTInfo[pRRJob->fid].shiftV[3]    = 0;

    if (pFclTestCmd->field.attribute.bits.xlcMode == cNonSlcMode)
    {   /// Only TLC will has this case
        pFclCmd->pMediaCtx->retryCnt  = (pFclTestCmd->field.attribute.bits.fsbDlaEnable) ? (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT + HSB_2BRETRY_SOFT_COUNT + FSB_WODLA_SOFT_COUNT) :
                                                                                           (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT + HSB_2BRETRY_SOFT_COUNT);
    }
    else
    {
        pFclCmd->pMediaCtx->retryCnt  = (MAX_1BRETRY_COUNT_SLC + MAX_VTH_TRACKING_COUNT_SLC + HSB_2BRETRY_SOFT_COUNT_SLC);
    }

    readCnt = (pFclTestCmd->field.attribute.bits.xlcMode == cNonSlcMode) ? MAX_DEEPRETRY_READ_NUM : MAX_DEEPRETRY_SLC_READ_NUM;

    for (gDeepRetryNum= 0; gDeepRetryNum < readCnt; gDeepRetryNum++)
    {
        HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);

        pFclCmd = Fcl_WaitCompletion();

        EcuDecDeepRetryStatusEntry_t pDoneStt;
        pDoneStt.dw = 0;
        HalEcu_TriggerDeepRetryStart(cEcuDrtExtMemEntry0, cEcuDrtStartBinIndexGen);

        while (TRUE)
        {
            HalEcu_GetDeepRetryDoneStatus(&pDoneStt, cEcuDrtExtMemEntry0);

            if (pDoneStt.field.BIDX_DONE)
            {
                Debug_Log(cLogMedia, cLogInfo, ("Deep Retry - BIDX Done Stauts : 0x%x\n", pDoneStt.dw)); //[0] DEC [1] BIDX [4] HIST
                break;
            }
        }
    }

    // ecIdx = pPuMgr[pRRJob->reqHdr.die].pRuNode[pFclCmd->pMediaCtx->u.l2p.fields.block].eraseCnt / 1000;
    ecIdx = pSRuNodeBuff[pFclCmd->pMediaCtx->u.l2p.fields.block].eraseCnt / 1000;

    if      (ecIdx < 3)   pRRJob->pRRData->PE3kIdx = 0;
    else if (ecIdx < 7)   pRRJob->pRRData->PE3kIdx = 1;
    else if (ecIdx < 10)  pRRJob->pRRData->PE3kIdx = MAX_PE_IDX - 1;
    else                  pRRJob->pRRData->PE3kIdx = MAX_PE_IDX - 1;

    peIdx = (pRRJob->pRRData->PE3kIdx == (MAX_PE_IDX - 1)) ? 1 : 0;

    ReadRetry_DeepRetryLLRLUT(pFclTestCmd->field.subPage, (peIdx * MAX_LLRTABLE_CNT + pFclTestCmd->field.attribute.bits.llrNum), 7);

    EcuDecDeepRetryStatusEntry_t pDoneStt;
    pDoneStt.dw = 0;
    HalEcu_TriggerDeepRetryStart(cEcuDrtExtMemEntry0, cEcuDrtStartDecoding);

    while (TRUE)
    {
        HalEcu_GetDeepRetryDoneStatus(&pDoneStt, cEcuDrtExtMemEntry0);

        if (pDoneStt.field.DEC_DONE)
        {
            Debug_Log(cLogMedia, cLogInfo, ("Deep Retry - DEC Done Stauts : 0x%x\n", pDoneStt.dw)); //[0] DEC [1] BIDX [4] HIST
            break;
        }
    }

    EcuDeepRetryStatus_t pDrtStatus;
    HalEcu_GetDeepRetryDecodingStatus(cEcuDrtExtMemEntry0, &pDrtStatus);

    if ((pDrtStatus.field.generalInfo.successOrFail.STATUS_CODE == FCT_ERC_DECODE_FAIL) && (pDrtStatus.field.statusMessage.successOrFail.RETRY_DEC_RESULT_CW0)) //Retry Deocde 0h: Correctable 1h: Uncorrectable
    {
        Debug_Log(cLogMedia, cLogInfo, ("[R] HW_DMCD_ID|%4X Uncorrect PAA|%2d.%d.%d.EP|%d\n",
          pDrtStatus.field.statusIdentify.others.HW_DCMD_ID, pDrtStatus.field.statusIdentify.others.CH_ID, pDrtStatus.field.statusIdentify.others.DEV_ID, pDrtStatus.field.statusIdentify.others.LUN_ID,
          pDrtStatus.field.statusMessage.successOrFail.EP)); //[0] DEC [1] BIDX [4] HIST
        fbcCnt = 0xF00;
    }

    if (pDrtStatus.field.generalInfo.successOrFail.STATUS_CODE == 0)
        fbcCnt = pDrtStatus.field.statusMessage.successOrFail.success.ASSERTED_ERR_CNT + pDrtStatus.field.statusMessage.successOrFail.success.DE_ASSERTED_ERR_CNT;

    // AIM Deallocate Request // HW_DCMD_ID = [AU EID : Track ID : DES ID]
    HalDsm_SetAimDeallcData(pDrtStatus.field.statusIdentify.others.HW_DCMD_ID, (_CORE_ * USER_CQ_PACKS_CNT), DISABLE);

    pRRJob->reqHdr.op                 = 0;
    pRRInfo->scanPaaSIdx[pRRJob->fid] = 0;
    pRRInfo->scanPaaEIdx[pRRJob->fid] = 0;

    AplReadRetry_PushJob(RR_JOB_POOL_FREE, pRRJob, RR_JOB_POS_TAIL);

    if (pFclCmd != NULL)
    {
        #if(CO_SUPPORT_SRS_KIOXIA_VUC)
        if (smSrsVucInfo.backEndState == cBE_Standby)
        {
            uint32_t* pHostBuffer = NULL;
            uint32_t*  bfrAddr = NULL;
            MEM_CLR(&compleInfo, sizeof(SbCompInfo_t));

            bfrAddr =(uint32_t*)pFclTestCmd->field.bufferAddress;
            pHostBuffer = (uint32_t *)pFclTestCmd->field.hostBuffer;

            compleInfo.ch_F   = 0x46;
            compleInfo.ch_S   = 0x53;
            compleInfo.ch_B   = 0x42;
            compleInfo.pass   = (pDrtStatus.field.generalInfo.successOrFail.STATUS_CODE == FCT_ERC_DECODE_FAIL) ? 1 : 0;
            compleInfo.fbc    = fbcCnt;
            compleInfo.llrNum = pFclTestCmd->field.attribute.bits.llrNum;

            MEM_COPY(&compleInfo.data, bfrAddr, sizeof(uint32_t) * gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize / 4);
            MEM_COPY(pHostBuffer, &compleInfo, sizeof(SbCompInfo_t));
        }
        else
        #endif
        {
            D_PRINTF("%c%c%c FBC = %d\n", 0x46, 0x53, 0x42, fbcCnt);
            D_PRINTF("4KB Data After ECC\n");
            MediaTest_DumpBuffer(pFclTestCmd, gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize);
        }

        Fcl_ReleaseFclCmd(pFclCmd);
        gDeepRetryNum = 0;
    }

    return cEcNoError;
}

DRAM_CODE static Error_t MediaTest_FSB_SbDump(FclTestCmd_t* pFclTestCmd)
{
    FclCmd_t* pFclCmd = NULL;
    uint8_t   readCnt;
    uint8_t   ecIdx, peIdx;
    uint32_t  fbcCnt = 0;
    uint32_t  sqPendingDwCnt,error;
    parallelUintMgr_t* pPuMgr = (parallelUintMgr_t*)smPuMgr;

    readCnt = (pFclTestCmd->field.attribute.bits.xlcMode == cNonSlcMode) ? (FSB_RAW_READ_CNT) : (FSB_RAW_READ_CNT_SLC);

    for (gDeepRetryNum = 0; gDeepRetryNum < readCnt; gDeepRetryNum++)
    {
        pFclCmd = Fcl_GetFclCmd();

        pFclCmd->pCmpHandler = NULL;

        pFclCmd->attributes.bits.suspendEnable = 0;

        pFclCmd->pMediaCtx->xlcMode         = pFclTestCmd->field.attribute.bits.xlcMode;
        pFclCmd->pMediaCtx->planeCount      = pFclTestCmd->field.planes;
        pFclCmd->pMediaCtx->MMH             = cMMHAuxDrop;
        pFclCmd->pMediaCtx->ioOpCode             = cIoRead;
        pFclCmd->pMediaCtx->auCount              = NAND_AUS_PER_PAGE;
        pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)pFclTestCmd->field.channel;
        pFclCmd->pMediaCtx->u.l2p.fields.ce      = (uint8_t)pFclTestCmd->field.ce;
        pFclCmd->pMediaCtx->u.l2p.fields.lun     = (uint8_t)pFclTestCmd->field.lun;
        pFclCmd->pMediaCtx->u.l2p.fields.plane   = pFclTestCmd->field.plane;
        pFclCmd->pMediaCtx->u.l2p.fields.block   = pFclTestCmd->field.block;
        pFclCmd->pMediaCtx->ssdResourceLink    = 1;

        if (pFclTestCmd->field.attribute.bits.xlcMode == cNonSlcMode)
        {
            pFclCmd->pMediaCtx->u.l2p.fields.page = pFclTestCmd->field.wl* cTlcPage + pFclTestCmd->field.subPage;
        }
        else
        {
            pFclCmd->pMediaCtx->u.l2p.fields.page = pFclTestCmd->field.wl;
        }

        pFclCmd->pMediaCtx->u.l2p.fields.offset = pFclTestCmd->field.startOffset;
        pFclCmd->pMediaCtx->pBuffer             = (uint32_t *)pFclTestCmd->field.bufferAddress;
        pFclCmd->pMediaCtx->planeCount     = pFclTestCmd->field.planes;
        pFclCmd->pMediaCtx->status              = cIoStatePass;
        pFclCmd->pMediaCtx->flowCtrl            = cXferFwll;
        pFclCmd->attributes.bits.nandCmdMode    = cNandCmdLong;
        pFclCmd->pMediaCtx->dataFormat          = cMediaAuFmtLong;
        pFclCmd->nandOp                         = cFSBDumpRawData;


        ///< Fill buffer
        if (pFclTestCmd->field.attribute.bits.disableFillBuffer == 0)
        {
            Media_FillBufferPattern(pFclCmd, TRUE);
        }

        Fcl_FillBufferPendingList(pFclTestCmd->field.bufferAddress, pFclCmd->pMediaCtx->auCount, pFclCmd);
        pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

        FioJob_t*  pRRJob;

        pRRJob = AplReadRetry_PopJob(RR_JOB_POOL_FREE);

        pFclCmd->jobIdx                   = (uint32_t)pRRJob;
        pRRJob->reqHdr.op                 = cReqMediaFSBReadRetry;
        pRRInfo->scanPaaSIdx[pRRJob->fid] = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        pRRInfo->scanPaaEIdx[pRRJob->fid] = pFclCmd->pMediaCtx->u.l2p.fields.offset;
        gVTInfo[pRRJob->fid].shiftV[0]    = 0;
        gVTInfo[pRRJob->fid].shiftV[1]    = 0;
        gVTInfo[pRRJob->fid].shiftV[2]    = 0;
        gVTInfo[pRRJob->fid].shiftV[3]    = 0;
        if (pFclTestCmd->field.attribute.bits.xlcMode == cNonSlcMode)
        {   /// Only TLC will has this case
            pFclCmd->pMediaCtx->retryCnt  = (pFclTestCmd->field.attribute.bits.fsbDlaEnable) ? (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT + HSB_2BRETRY_SOFT_COUNT + FSB_WODLA_SOFT_COUNT) :
                                                                                               (MAX_1BRETRY_COUNT + MAX_VTH_TRACKING_COUNT + HSB_2BRETRY_SOFT_COUNT);
        }
        else
        {
            pFclCmd->pMediaCtx->retryCnt  = (MAX_1BRETRY_COUNT_SLC + MAX_VTH_TRACKING_COUNT_SLC + HSB_2BRETRY_SOFT_COUNT_SLC);
        }


        sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
        HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

        pFclCmd = Fcl_WaitCompletion();

        if ((pFclCmd != NULL) && (pFclCmd->pMediaCtx->status == cIoStatePass) && (GET_GP_FROM_CMD(pFclTestCmd->field.cmd) != cMediaFclTestMultipleAccessOneByOne))
        {
            if (pFclCmd->attributes.bits.nandCmdMode == cNandCmdLong)
            {
                D_PRINTF("Sb DumpNum[%d] Start\n",gDeepRetryNum);
                MediaTest_DumpBuffer(pFclTestCmd, (NAND_PAGE_SIZE / NAND_AUS_PER_PAGE));
                D_PRINTF("Sb DumpNum[%d] Done!\n",gDeepRetryNum);

            //     ///<Copy Read Buffer Data
            //     #if(LOADER == DISABLE)
            //     if (smSrsVucInfo.backEndState == cBE_Standby)
            //     {
            //         uint32_t*  bfrAddr = NULL;
            //         bfrAddr =(uint32_t*)pFclTestCmd->field.bufferAddress;
            //         MEM_COPY(&gNandCmdResponse.dataBuf, bfrAddr, sizeof(uint32_t) * gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize);
            //     }
            //     #endif
            }
        }

        if ((pFclCmd == NULL) || (pFclCmd->pMediaCtx->status != cIoStatePass))
        {
            error = cEcError;
        }

        if (pFclCmd != NULL)
        {
            pRRJob->reqHdr.op                 = 0;
            pRRInfo->scanPaaSIdx[pRRJob->fid] = 0;
            pRRInfo->scanPaaEIdx[pRRJob->fid] = 0;

            AplReadRetry_PushJob(RR_JOB_POOL_FREE, pRRJob, RR_JOB_POS_TAIL);

            Fcl_ReleaseFclCmd(pFclCmd);
        }
    }

    return cEcNoError;
}
#endif

DRAM_CODE static Error_t MediaTest_Vth_ReadRetry(FclTestCmd_t* pFclTestCmd)
{
    FclCmd_t* pFclCmd = NULL;
    FioJob_t* pJob    = NULL;
    FioJob_t* pVthJob = NULL;
    uint32_t  sqPendingDwCnt;
    uint16_t  pool,lmut;
    RRStatus_t stat;

    pJob                            = Fio_PopJob(FIO_JOB_POOL_FREE);
    FIO_JobInit(pJob);

    if(pFclTestCmd->field.attribute.bits.xlcMode==cSlcMode)//cNonSlcMode=0 cSlcMode=1
        pJob->sq.flag              |= FIO_F_NO_MKERR | FIO_F_MUTE | FIO_F_NO_RR | FIO_F_SLC ;
    else
        pJob->sq.flag              |= FIO_F_NO_MKERR | FIO_F_MUTE | FIO_F_NO_RR;

    pJob->reqHdr.op                 = cReqMediaReadRetry;
    pJob->reqHdr.die                = LEH_TO_DIE((uint8_t)pFclTestCmd->field.lun,(uint8_t)pFclTestCmd->field.ce,(uint8_t)pFclTestCmd->field.channel);
    pJob->reqHdr.auFmt              = cMediaAuFmtE2e4KBAux;
    pJob->reqHdr.status             = FIO_S_OVER_LMT;
    pJob->reqHdr.readFlowCtrl       = cXferFwll;

    pJob->sq.paaCnt                 = NAND_AUS_PER_PAGE;
    pJob->sq.sAu                    = 0;
    pJob->sq.css                    = CACHE_AUTO;

    pJob->sq.paaAddr                = ((uint32_t)pFclTestCmd->field.startOffset                      |
                                       (uint32_t)pFclTestCmd->field.subPage << M_PAA_SUBPAGES_OFFSET |
                                       (uint32_t)pFclTestCmd->field.plane   << M_PAA_PLANE_OFFSET    |
                                       (uint32_t)pFclTestCmd->field.block   << M_PAA_BLOCK_OFFSET    |
                                       (uint32_t)pFclTestCmd->field.wl      << M_PAA_WL_OFFSET       );

    pJob->sq.bufAddr                = (uint64_t)pFclTestCmd->field.bufferAddress>>2; ///(pJob->sq.bufAddr<<2)

    pJob->pRRData->errMap[0]        = 0x0F;
    pJob->pRRData->planeCnt         = FIO_CMD_1PLANE;
    pJob->pRRData->VTInfofid        = pJob->fid;  ///pJob[0~255] use gVTInfo[0~255]]///

    MEM_CLR(&pRRInfo->backup[pJob->fid], sizeof(RRBackup_t));

    pRRInfo->scanPaaSIdx[pJob->fid] = 0;
    pRRInfo->scanPaaEIdx[pJob->fid] = NAND_AUS_PER_PAGE-1;
    pRRInfo->rrState[pJob->fid]     = RR_STATE_RELEASE;
    pRRInfo->rrCount[pJob->fid]     = MAX_1BRETRY_COUNT;
    pRRInfo->backup[pJob->fid].cmd  = pJob->reqHdr.op;
    pRRInfo->backup[pJob->fid].rrCnt= 0;
    pRRInfo->backup[pJob->fid].plane= 1;
    pRRInfo->backup[pJob->fid].auFmt= pJob->reqHdr.auFmt;

    pJob->pRRData->vth[pRRInfo->scanPaaSIdx[pJob->fid]].rr.voltage = pRRInfo->rrCount[pJob->fid];
    pJob->pRRData->vth[pRRInfo->scanPaaEIdx[pJob->fid]].rr.skip   |= RR_PMA_CTL_LAST;

    if(pFclTestCmd->field.subPage > VT_PAGE_UPPER)///VUC-pFclTestCmd:subPage=0,1,2/L.M,U-page;xlcMode=0,1/Tlc,Slc
    {
        Debug_Log(cLogMedia, cLogInfo, ("vthRR error subPage:%d !!!\n", pFclTestCmd->field.subPage));
        Fio_PushJob(FIO_JOB_POOL_FREE, pJob);
        return cEcError;
    }

    //AplReadRetry_PushJob(RR_JOB_POOL_BUSY, pJob, RR_JOB_POS_HEAD);
    //AplReadRetry_Entrance();//pJob = AplReadRetry_PopJob(RR_JOB_POOL_BUSY);

    //2  RR_STATE_RELEASE
    {
        MediaReadJobToCtx(pJob->reqHdr.die, pJob->sq.paaAddr, &gVTInfo[pJob->fid].errPaa);//Vth_Tracking_SelectPma(pJob);
        gVTInfo[pJob->fid].trackingType = VT_TYPE_BVD;
        pRRInfo->rrState[pJob->fid] =  VT_STATE_SSR_F;
    }
    //4  VT_STATE_SSR_F
    do{
        stat=Vth_Tracking(pJob);
    }while (stat==RR_RET_CONTINUE);

    //Media_IssueJob()
    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
    {
        pVthJob = Fio_PopJob(FIO_JOB_POOL_WAIT);
        MediaTest_Vth_IssueJob(pVthJob, cReadRetrySSR);
        AplReadRetry_PushJob(RR_JOB_POOL_FREE, pVthJob, RR_JOB_POS_TAIL);
    }

    //10 VT_STATE_WAIT_SSR_F
    Vth_Tracking_Wait(pJob);
    //7  VT_STATE_BIT_OPERATION_FS
    Vth_Tracking_BitOperation(pJob);
    //5  VT_STATE_SSR
    do{
        stat=Vth_Tracking(pJob);
    }while (stat==RR_RET_CONTINUE);

    //Media_IssueJob()
    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
    {
        pVthJob = Fio_PopJob(FIO_JOB_POOL_WAIT);
        MediaTest_Vth_IssueJob(pVthJob, cReadRetrySSR);
        AplReadRetry_PushJob(RR_JOB_POOL_FREE, pVthJob, RR_JOB_POS_TAIL);
    }

    //11 VT_STATE_WAIT_SSR
    Vth_Tracking_Wait(pJob);
    //6  VT_STATE_SHIFT_READ
    do{
        stat=Vth_Tracking(pJob);//SearchCnt:0
    }while (stat==RR_RET_CONTINUE);

    //Media_IssueJob()
    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
    {
        pVthJob = Fio_PopJob(FIO_JOB_POOL_WAIT);
        MediaTest_Vth_IssueJob(pVthJob, cReadRetryVthShift);
        AplReadRetry_PushJob(RR_JOB_POOL_FREE, pVthJob, RR_JOB_POS_TAIL);
    }

    //12 VT_STATE_WAIT_SHIFT_READ
    Vth_Tracking_Wait(pJob);
    //8  VT_STATE_BIT_OPERATION
    Vth_Tracking_BitOperation(pJob);
    //9  VT_STATE_VALLEY_SEARCHING
    Vth_Tracking_ValleySearching(pJob);
    //6  VT_STATE_SHIFT_READ
    do{
        stat=Vth_Tracking(pJob);//SearchCnt:1
    }while (stat==RR_RET_CONTINUE);

    //Media_IssueJob()
    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
    {
        pVthJob = Fio_PopJob(FIO_JOB_POOL_WAIT);
        MediaTest_Vth_IssueJob(pVthJob, cReadRetryVthShift);
        AplReadRetry_PushJob(RR_JOB_POOL_FREE, pVthJob, RR_JOB_POS_TAIL);
    }

    //12 VT_STATE_WAIT_SHIFT_READ
    Vth_Tracking_Wait(pJob);
    //8  VT_STATE_BIT_OPERATION
    Vth_Tracking_BitOperation(pJob);
    //9  VT_STATE_VALLEY_SEARCHING
    Vth_Tracking_ValleySearching(pJob);
    //1  RR_STATE_CREATE
    {
        pJob->reqHdr.op     = cReqMediaReadRetryVthTrack;
        pJob->reqHdr.status = 0;
        pJob->error         = 0;
        FIO_RST_ERR_BMP(pJob->pRRData);
        FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pJob); // media service loop issue RRJob
    }

    //Media_IssueJob()
    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
    {
        uint8_t   SearchIdx, CellIdx;
        VTInfo_t* pVTInfo = &gVTInfo[pJob->fid];

        pJob = Fio_PopJob(FIO_JOB_POOL_WAIT);
        MediaTest_Vth_IssueJob(pJob, cReadRetryAu);
        Fio_PushJob(FIO_JOB_POOL_FREE, pJob);

        lmut = (pJob->sq.flag&FIO_F_SLC)? (VT_PAGE_SLC):(pFclTestCmd->field.subPage);

        Debug_Log(cLogMedia, cLogInfo, ("Vth%d[%d] OP:%d [%d.%d.%d %d.%4X %d.%d] lmut:%d Flag:0x%4x ExtDR:%d\n",
                  HalCpu_GetCoreId(),pJob->fid,pJob->reqHdr.op,
                  pFclTestCmd->field.channel,
                  pFclTestCmd->field.ce,
                  pFclTestCmd->field.lun,
                  pFclTestCmd->field.plane,
                  pFclTestCmd->field.block,
                  pFclTestCmd->field.wl,
                  pFclTestCmd->field.subPage,
                  lmut,pJob->sq.flag,pVTInfo->ExtDR));

        if (lmut==VT_PAGE_LOWER)            //D0:ARead(M) D1:CRead(M) D2:DRead(L) D3:FRead(M) //
            Debug_Log(cLogMedia, cLogInfo, ("Low page DRead:0x%2x\n",
                                            pVTInfo->shiftV[gVTLevelByParamType[lmut][0]]));
        else if (lmut==VT_PAGE_MIDDLE)      //D0:ARead(M) D1:CRead(M) D2:DRead(L) D3:FRead(M) //
            Debug_Log(cLogMedia, cLogInfo, ("Mid page ARead:0x%2x CRead:0x%2x FRead:0x%2x\n",
                                            pVTInfo->shiftV[gVTLevelByParamType[lmut][0]],pVTInfo->shiftV[gVTLevelByParamType[lmut][1]],pVTInfo->shiftV[gVTLevelByParamType[lmut][2]]));
        else if (lmut==VT_PAGE_UPPER)       //D0:BRead(U) D1:ERead(U) D2:GRead(U) D3:--       //
            Debug_Log(cLogMedia, cLogInfo, ("Up  page BRead:0x%2x ERead:0x%2x GRead:0x%2x\n",
                                            pVTInfo->shiftV[gVTLevelByParamType[lmut][0]],pVTInfo->shiftV[gVTLevelByParamType[lmut][1]],pVTInfo->shiftV[gVTLevelByParamType[lmut][2]]));
        else if (lmut==VT_PAGE_SLC)
            Debug_Log(cLogMedia, cLogInfo, ("Slc page shiftV:0x%2x\n",
                                            pVTInfo->shiftV[gVTLevelByParamType[lmut][0]]));

        ///Inital pRRInfo///
        pRRInfo->scanPaaSIdx[pJob->fid] = 0;
        pRRInfo->scanPaaEIdx[pJob->fid] = 0;
        pRRInfo->rrState[pJob->fid]     = 0;
        pRRInfo->rrCount[pJob->fid]     = 0;
        MEM_CLR(&pRRInfo->backup[pJob->fid], sizeof(RRBackup_t));
        MEM_CLR(pJob->pRRData, sizeof(FioRRData_t));
        ///Inital VTInfo///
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
    }

    //D_PRINTF("vthRR id%d St%d fp[f]:%d fp[w]:%d rp[f]:%d rp[b]:%d\n",pJob->fid,pRRInfo->rrState[pJob->fid],
    //         gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE],gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT],pRRInfo->jobCnt[RR_JOB_POOL_FREE],pRRInfo->jobCnt[RR_JOB_POOL_BUSY]);
    //for (pool = FIO_JOB_POOL_FREE; pool < FIO_JOB_POOL_COUNT; pool++)
    //    D_PRINTF("FP[%d]:%d ",pool,gFioJobInfo->jobCnt[pool]);//Fio_DumpJobInfo(0)
    //for (pool = RR_JOB_POOL_FREE; pool < RR_JOB_POOL_COUNT; pool++)
    //    D_PRINTF("RP[%d]:%d ",pool,pRRInfo->jobCnt[pool]);    //AplReadRetry_DumpInfo(0)
    //D_PRINTF("\n");

    return cEcNoError;
}

DRAM_CODE static Error_t MediaTest_Vth_IssueJob(FioJob_t* pJob, uint8_t nandOp)
{
    FclCmd_t* pFclCmd = NULL;
    uint32_t  sqPendingDwCnt;

    {
        pFclCmd = Fcl_GetFclCmd();

        ///MediaBuildReadReq(pVthJob, pFclCmd);
        pFclCmd->jobIdx                        = (uint32_t)pJob;
        pFclCmd->pCmpHandler                   = NULL;
        pFclCmd->attributes.bits.suspendEnable = 0;
        pFclCmd->pMediaCtx->planeCount    = 1;
        pFclCmd->pMediaCtx->MMH           = cMMHAuxDrop;
        pFclCmd->pMediaCtx->ssdResourceLink  = 1;///cXferFwll///
        pFclCmd->pMediaCtx->ioOpCode           = cIoRead;
        pFclCmd->pMediaCtx->status             = cIoStatePass;
        pFclCmd->attributes.bits.descPriority       = 0;
        pFclCmd->pMediaCtx->zlCmd              = 0;
        pFclCmd->pMediaCtx->raidInfo.raidCmd   = cDsmDescRaidNormalXfer;
        pFclCmd->pMediaCtx->auCount            = pJob->sq.paaCnt;
        pFclCmd->pMediaCtx->dataFormat         = pJob->reqHdr.auFmt;
        pFclCmd->pMediaCtx->flowCtrl           = pJob->reqHdr.readFlowCtrl;///cXferFwll///
        pFclCmd->pMediaCtx->hostCmdIndex       = pJob->sq.cmdIdx;
        pFclCmd->pMediaCtx->auIdx              = pJob->sq.sAu;
        pFclCmd->pMediaCtx->xlcMode       = (pJob->sq.flag & FIO_F_SLC)? (cSlcMode):(cNonSlcMode);

        if ((nandOp==cReadRetrySSR)||(nandOp==cReadRetryVthShift))
        {
            pFclCmd->pMediaCtx->retryCnt       = pJob->pRRData->vth[0].rr.voltage;///gVTInfo[FIO_MAX_JOB_NUM].errPaa///reduce ddr:vth[gVTInfo[pJob->pRRData->VTInfofid].errPaa.fields.plane]
        }
        else if (nandOp==cReadRetryAu)
        {
            pFclCmd->pMediaCtx->retryCnt       = pJob->pRRData->vth[pRRInfo->scanPaaSIdx[pJob->fid]].rr.voltage;                      ///pRRInfo->scanPaaSIdx[FIO_MAX_JOB_NUM]///
        }
        else
        {
            Debug_Log(cLogMedia,cLogInfo,("VthIssueJob error nandOp:%d !!!\n",nandOp));
        }

        MediaReadJobToCtx(pJob->reqHdr.die, pJob->sq.paaAddr, &pFclCmd->pMediaCtx->u.l2p);///slc&tlc paa use the same pJob->sq.paaAddr///

        if (pJob->sq.flag & FIO_F_SLC)
        {   //TLC use page=wl+subpage, SLC use page=wl//
            pFclCmd->pMediaCtx->u.l2p.fields.page = M_PAA_TO_WL(pJob->sq.paaAddr);
        }

        ///MediaBuildBuffer(pJob, pFclCmd);
        Fcl_FillBufferPendingList((pJob->sq.bufAddr<<2), pFclCmd->pMediaCtx->auCount, pFclCmd);
        pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

        pFclCmd->nandOp = nandOp;
        /*
        D_PRINTF("Vth_IssueJob C|%d Fid|%d Tid|%4x OP[%d.%d] Paa[%x.%x][%2d.%d.%d.%d/%d.%4X.%3X.%d] AU[%d.%d.%d] CSS|%d FC|%d Flag|0x%4x Xlc|%d RC|%d\n",
                 HalCpu_GetCoreId(), pJob->fid, pFclCmd->attributes.bits.trackId,
                 pJob->reqHdr.op, pFclCmd->nandOp,
                 pJob->reqHdr.die, pJob->sq.paaAddr,
                 pFclCmd->pMediaCtx->u.l2p.fields.channel,
                 pFclCmd->pMediaCtx->u.l2p.fields.ce,
                 pFclCmd->pMediaCtx->u.l2p.fields.lun,
                 pFclCmd->pMediaCtx->u.l2p.fields.plane,gVTInfo[pJob->pRRData->VTInfofid].errPaa.fields.plane,
                 pFclCmd->pMediaCtx->u.l2p.fields.block,
                 pFclCmd->pMediaCtx->u.l2p.fields.page,
                 pFclCmd->pMediaCtx->u.l2p.fields.offset,
                 pFclCmd->pMediaCtx->auIdx, pFclCmd->pMediaCtx->auCount, pJob->sq.sAu,
                 pJob->sq.css, pJob->reqHdr.readFlowCtrl, pJob->sq.flag,
                 pFclCmd->pMediaCtx->xlcMode,pFclCmd->pMediaCtx->retryCnt);
        */
        sqPendingDwCnt  = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
        HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

        pFclCmd = Fcl_WaitCompletion();
        if (pFclCmd != NULL)
        {
            Fcl_ReleaseFclCmd(pFclCmd);
        }
        else
        {
            Debug_Log(cLogMedia,cLogInfo,("pFclCmd=NULL !!!\n"));
        }
    }

    return cEcNoError;
}

DRAM_CODE static Error_t MediaTest_Vth_SimpleAnalysis(FclTestCmd_t* pFclTestCmd)
{
    uint8_t  readlevel=0, idx=0;
    int16_t  DACshift=0,maxDACshift=0;
    FioJob_t* pVthJob = NULL;
    VTInfo_t* pVTInfo = NULL;
    XorCQJobInfo_t *pXorJob=NULL;

    pVthJob = AplReadRetry_PopJob(RR_JOB_POOL_FREE);
    FIO_JobInit(pVthJob);
    pVTInfo = &gVTInfo[pVthJob->fid]; ///pVTInfo->fid=pVthJob->fid use gVTInfo[256~267].fid=256~267///

    pVthJob->reqHdr.op              = cReqMediaReadRetrySSR_SVth;
    pVthJob->reqHdr.die             = LEH_TO_DIE((uint8_t)pFclTestCmd->field.lun,(uint8_t)pFclTestCmd->field.ce,(uint8_t)pFclTestCmd->field.channel);
    pVthJob->reqHdr.auFmt           = cMediaAuFmtLong;
    pVthJob->reqHdr.status          = FIO_S_NO_ERR;
    pVthJob->reqHdr.readFlowCtrl    = cXferFwll;

    pVthJob->sq.flag               |= FIO_F_NO_MKERR | FIO_F_MUTE | FIO_F_NO_RR;
    pVthJob->sq.paaCnt              = 4;
    pVthJob->sq.sAu                 = 0;
    pVthJob->sq.css                 = CACHE_AUTO;

    pVthJob->sq.bufAddr             = (uint64_t)&pVTInfo->ssrMask[0][0]>>2; ///ssrMask[0][0] as pointer not using idx because of paaCnt=4///

    pVthJob->pRRData->errMap[0]     = 0x01;
    pVthJob->pRRData->planeCnt      = FIO_CMD_1PLANE;
    pVthJob->pRRData->VTInfofid     = pVthJob->fid; ///pVTJob[256~267] use gVTInfo[256~267]]///

    pRRInfo->scanPaaSIdx[pVthJob->fid] = 0;
    pRRInfo->scanPaaEIdx[pVthJob->fid] = 1;
    pRRInfo->rrState[pVthJob->fid]     = VT_STATE_SSR;
    pRRInfo->rrCount[pVthJob->fid]     = 0;

    pVTInfo->SearchCnt = 0;
    pVTInfo->ExtDR     = 0;

    Debug_Log(cLogMedia, cLogInfo, ("Simple Vth%d[%d] OP:%d [%d.%d.%d %d.%4X %d.%d] Flag:0x%4x \n",
              HalCpu_GetCoreId(),pVthJob->fid,pVthJob->reqHdr.op,
              pFclTestCmd->field.channel,
              pFclTestCmd->field.ce,
              pFclTestCmd->field.lun,
              pFclTestCmd->field.plane,
              pFclTestCmd->field.block,
              pFclTestCmd->field.wl,
              pFclTestCmd->field.subPage,
              pVthJob->sq.flag));

    for(readlevel = 0; readlevel <= VT_LEVEL_G; readlevel++)
    {
        if(readlevel==VT_LEVEL_D) //bics5 lower
        {
            pFclTestCmd->field.subPage = 0;
        }
        else if((readlevel==VT_LEVEL_A)||(readlevel==VT_LEVEL_C)||(readlevel==VT_LEVEL_F)) //bics5 middle
        {
            pFclTestCmd->field.subPage = 1;
        }
        else if((readlevel==VT_LEVEL_B)||(readlevel==VT_LEVEL_E)||(readlevel==VT_LEVEL_G)) //bics5 upper
        {
            pFclTestCmd->field.subPage = 2;
        }

        pVthJob->sq.paaAddr             = ((uint32_t)pFclTestCmd->field.startOffset                      |
                                           (uint32_t)pFclTestCmd->field.subPage << M_PAA_SUBPAGES_OFFSET |
                                           (uint32_t)pFclTestCmd->field.plane   << M_PAA_PLANE_OFFSET    |
                                           (uint32_t)pFclTestCmd->field.block   << M_PAA_BLOCK_OFFSET    |
                                           (uint32_t)pFclTestCmd->field.wl      << M_PAA_WL_OFFSET       );
        MediaReadJobToCtx(pVthJob->reqHdr.die, pVthJob->sq.paaAddr, &gVTInfo[pVthJob->fid].errPaa);///MediaTest_Vth_IssueJob use gVTInfo[].errPaa///
        pVthJob->pRRData->vth[0].rr.voltage = readlevel;///reduce ddr:pFclTestCmd->field.plane

        ///max => A~F:-40((int8_t)0xD8/(int16_t)0xFFD8)~+40 ((int8_t)0x28/(int16_t)0x0028) Cnt=21*6=126            ///
        ///max => G  :-40((int8_t)0xD8/(int16_t)0xFFD8)~+124((int8_t)0x7C/(int16_t)0x007C) Cnt=42 Total=126+42=168 ///
        maxDACshift = (readlevel==VT_LEVEL_G) ? 0x007C : 0x0028;
        idx=0;
        for (DACshift = 0xFFD8; DACshift <= maxDACshift; DACshift += 4)
        {
            pVTInfo->shiftV[3]=DACshift;
            pVTInfo->shiftV[2]=DACshift;
            pVTInfo->shiftV[1]=DACshift;
            pVTInfo->shiftV[0]=DACshift;

            MediaTest_Vth_IssueJob(pVthJob, cReadRetrySSR);

            if (XOR_CQ_FREE_FASTPEEK()==0)
            {
                xorTrkInfo.forceUpdCQ = TRUE;
                HalXor_UpdateJobStatus(pXorQueueMgr);
                D_PRINTF("Wait XOR\n");
                return cEcNoError;
            }
            else
            {
                HalXor_ProcReq(cXorBitCountCmd, 0, 0, (uint64_t)&pVTInfo->ssrMask[0][0], HAU_LONGMODE_SIZE*pVthJob->sq.paaCnt, 1, 0, dmac_CntOne, 0, 0, 0, 0, Media_ProcXorCb);
                pXorJob = xorTrkInfo.tail[XOR_CQ_POOL_WAIT];///pXorJob pool assign after HalXor_ProcReq before HalXor_UpdateJobStatus///
                while (xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT])  HalXor_UpdateJobStatus(pXorQueueMgr);

                *(ReadLevelCntOne+readlevel*ReadLevel_COL+idx) = pXorJob->jobParam.callBackArg[0];
                if (idx > 0)
                {
                    *(ReadLevelDiff+readlevel*ReadLevel_COL+idx) = DELTA(*(ReadLevelCntOne+readlevel*ReadLevel_COL+idx-1),*(ReadLevelCntOne+readlevel*ReadLevel_COL+idx));
                }
            }
            D_PRINTF("readlevel:%1d DAC:0x%2x ReadLevelCntOne[%2d]:%6d ReadLevelDiff[%2d]:%6d\n",readlevel,pVTInfo->shiftV[0],
                     idx,*(ReadLevelCntOne+readlevel*ReadLevel_COL+idx),idx,*(ReadLevelDiff+readlevel*ReadLevel_COL+idx));

            idx++;
        }
        D_PRINTF(" \n");
    }

    ///Inital pRRInfo///
    pRRInfo->scanPaaSIdx[pVthJob->fid] = 0;
    pRRInfo->scanPaaEIdx[pVthJob->fid] = 0;
    pRRInfo->rrState[pVthJob->fid]     = 0;
    pRRInfo->rrCount[pVthJob->fid]     = 0;
    MEM_CLR(pVthJob->pRRData, sizeof(FioRRData_t));
    ///Inital VTInfo///
    pVTInfo->SearchCnt = 0;
    pVTInfo->ExtDR     = 0;

    AplReadRetry_PushJob(RR_JOB_POOL_FREE, pVthJob, RR_JOB_POS_TAIL);

    return cEcNoError;
}
#endif //#if (RR_SOFT_DECODE == TRUE)&&(RR_VTH_TRACK == TRUE)
#endif //#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)

#endif //#if (LOADER == DISABLE)

void Media_FctPowerCreditTest(FclTestCmd_t *pFclTestCmd)
{
    /*
       pFclTestCmd->dw[0] is used to as function ID of fct pcc test,
    */
    FctPowerCreditParam_t *pPccConfig = (FctPowerCreditParam_t *)pFclTestCmd;
    FctPcc_Configure(pPccConfig);
}

#if (LOADER == DISABLE) && (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
//-----------------------------------------------------------------------------
/**
    @brief Media process Nand Block Diagnosis command

    @param[in]  pFtlTestCmd         the pointer point to the FC. test command which
                                    is still reside in the IPC queue

    @return     Error Code
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t MediaTest_DirectMode_DistributionRead (FclTestCmd_t* pFclTestCmd)
{
    Error_t error = cEcNoError;
    uint32_t ch, ce, lun, plane, block, wl, attribute;

    ch      = pFclTestCmd->field.channel;
    ce      = pFclTestCmd->field.ce;
    lun     = pFclTestCmd->field.lun;
    plane   = pFclTestCmd->field.plane;
    block   = pFclTestCmd->field.block;
    wl      = pFclTestCmd->field.wl;
    attribute = pFclTestCmd->field.attribute.dw;

    Debug_Log(cLogMedia, cLogDebug, ("Block Diagnosis CH:%xh CE:%xh LUN:%xh PLANE:%xh BLOCK:%04Xh  WL:%04Xh attribute:%xh\n", ch, ce, lun, plane, block, wl, attribute));

    NandPkg_ManualDistributionRead(ch, ce, lun, plane, block, wl, attribute);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Media process Nand Column Diagnosis command

    @param[in]  pFtlTestCmd         the pointer point to the FC. test command which
                                    is still reside in the IPC queue

    @return     Error Code
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t MediaTest_DirectMode_ColumnDiagnosis (FclTestCmd_t* pFclTestCmd)
{
    Error_t error = cEcNoError;

    uint32_t ch, ce, lun, plane, block, wl, attribute, dacVal;

    ch      = pFclTestCmd->field.channel;
    ce      = pFclTestCmd->field.ce;
    lun     = pFclTestCmd->field.lun;
    plane   = pFclTestCmd->field.plane;
    block   = pFclTestCmd->field.block;
    wl      = pFclTestCmd->field.wl;
    attribute = pFclTestCmd->field.attribute.dw;
    dacVal  = pFclTestCmd->field.dacVal;

    Debug_Log(cLogMedia, cLogDebug, ("Column Diagnosis CH:%xh CE:%xh LUN:%xh PLANE:%xh BLOCK:%04Xh  WL:%04Xh attribute:%Xh\n", ch, ce, lun, plane, block, wl, attribute));

    NandPkg_ManualColumnDiagnosis(ch, ce, lun, plane, block, wl, attribute, dacVal);

    return error;
}

DRAM_CODE void Media_EnterDiagModeEntry(FclTestCmd_t *pFclTestCmd)
{
    FclCmd_t* pFclCmd = NULL;
    uint32_t sqPendingDwCnt = 0;
    uint32_t cmd;

    cmd = pFclTestCmd->field.cmd;

    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        ASSERT(FALSE);
    }

    pFclCmd->pMediaCtx->xlcMode         = pFclTestCmd->field.attribute.bits.xlcMode;
    pFclCmd->attributes.bits.nandCmdMode     = cNandCmdNormal;
    pFclCmd->pMediaCtx->planeCount      = 1;

    pFclCmd->pMediaCtx->ioOpCode             = cErase;
    pFclCmd->pMediaCtx->auCount              = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)pFclTestCmd->field.channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = (uint8_t)pFclTestCmd->field.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = (uint8_t)pFclTestCmd->field.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane   = pFclTestCmd->field.plane;
    pFclCmd->pMediaCtx->u.l2p.fields.block   = pFclTestCmd->field.block;
    pFclCmd->pMediaCtx->u.l2p.fields.offset  = 0;
    pFclCmd->pMediaCtx->pBuffer              = 0;
    pFclCmd->pMediaCtx->status               = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl             = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat           = cMediaAuFmtLong;

    pFclCmd->nandOp = cNandDiagModeEntry;

    sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();

    if (pFclCmd != NULL)
    {
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    else
    {
        D_PRINTF("Media_EnterDiagModeEntry Cmd Timeout\n");
    }
}

DRAM_CODE void Media_PreDis(FclTestCmd_t *pFclTestCmd)
{
    Error_t error = cEcNoError;
    uint8_t* pPreCondAddr;
    U8 idx;
    uint32_t sqPendingDwCnt,PreCondAddrSet,readCnt;
    FclCmd_t* pFclCmd = NULL;

    pPreCondAddr = gPreCondAddr;

    for(idx=0;idx<3;idx++)
    {
        pFclCmd = Fcl_GetFclCmd();
        if (pFclCmd == NULL)
        {
            ASSERT(FALSE);
        }
        PreCondAddrSet = pPreCondAddr[idx];
        switch (idx)
        {
            case 0:
                pFclCmd->genericData[1] = 0;
                break;
            case 1:
                pFclCmd->genericData[1] = 1;
                break;
            case 2:
                if (pFclTestCmd->field.attribute.bits.resetBit)
                {
                    pFclCmd->genericData[1] = 3;
                }
                else
                {
                    pFclCmd->genericData[1] = 2;
                }
                break;
        }

        readCnt = 0;
        pFclCmd->pMediaCtx->ioOpCode             = cErase;
        pFclCmd->genericData[0]                  = 0;
        pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)pFclTestCmd->field.channel;
        pFclCmd->pMediaCtx->u.l2p.fields.ce      = (uint8_t)pFclTestCmd->field.ce;
        pFclCmd->pMediaCtx->u.l2p.fields.lun     = (uint8_t)pFclTestCmd->field.lun;
        pFclCmd->pMediaCtx->u.l2p.fields.plane   = pFclTestCmd->field.plane;
        pFclCmd->pMediaCtx->u.l2p.fields.block   = pFclTestCmd->field.block;
        pFclCmd->pMediaCtx->u.l2p.fields.offset  = PreCondAddrSet;
        pFclCmd->pMediaCtx->auCount              = readCnt;
        pFclCmd->pMediaCtx->dataFormat           = cMediaAuFmtLong;
        pFclCmd->pMediaCtx->planeCount           = 1;

        pFclCmd->nandOp = cDisReadPreDis;
        sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
        HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

        pFclCmd = Fcl_WaitCompletion();

        if (pFclCmd != NULL)
        {
            Fcl_ReleaseFclCmd(pFclCmd);
        }
        else
        {
            D_PRINTF("Media_PreDis Cmd Timeout\n");
        }
    }
}

DRAM_CODE void DisToggleA(FclTestCmd_t* pFclTestCmd)
{
    FclCmd_t* pFclCmd = NULL;
    uint32_t sqPendingDwCnt = 0;
    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        ASSERT(FALSE);
    }

    pFclCmd->pMediaCtx->xlcMode         = pFclTestCmd->field.attribute.bits.xlcMode;
    pFclCmd->attributes.bits.nandCmdMode     = cNandCmdNormal;
    pFclCmd->pMediaCtx->planeCount      = 1;

    pFclCmd->pMediaCtx->ioOpCode             = cErase;
    pFclCmd->pMediaCtx->auCount              = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)pFclTestCmd->field.channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = (uint8_t)pFclTestCmd->field.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = (uint8_t)pFclTestCmd->field.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane   = pFclTestCmd->field.plane;
    pFclCmd->pMediaCtx->u.l2p.fields.block   = pFclTestCmd->field.block;
    pFclCmd->pMediaCtx->u.l2p.fields.offset  = 0;
    pFclCmd->pMediaCtx->pBuffer              = 0;
    pFclCmd->pMediaCtx->status               = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl             = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat           = cMediaAuFmtLong;
    pFclCmd->pMediaCtx->u.l2p.fields.page    = pFclTestCmd->field.wl;

    pFclCmd->nandOp = cDisReadDisToggleA;
    sqPendingDwCnt  = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();

    if (pFclCmd != NULL)
    {
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    else
    {
        D_PRINTF("DisToggleA Cmd Timeout\n");
    }

}

DRAM_CODE void DisToggleB(FclTestCmd_t* pFclTestCmd)
{
    uint32_t  sqPendingDwCnt = 0;
    FclCmd_t* pFclCmd = NULL;
    uint32_t auCnt;
    uint32_t cmd;

    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        ASSERT(FALSE);
    }

    pFclCmd->pMediaCtx->xlcMode         = pFclTestCmd->field.attribute.bits.xlcMode;
    pFclCmd->pMediaCtx->ioOpCode             = cIoRead;
    pFclCmd->pMediaCtx->pBuffer              = (uint32_t *)pFclTestCmd->field.bufferAddress;
    pFclCmd->pMediaCtx->status               = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl             = cXferFwll;
    pFclCmd->attributes.bits.nandCmdMode     = cNandCmdLong;
    pFclCmd->pMediaCtx->dataFormat           = cMediaAuFmtLong;
    pFclCmd->pMediaCtx->planeCount      = 1;
    pFclCmd->pMediaCtx->MMH             = cMMHAuxDrop;
    pFclCmd->pMediaCtx->ssdResourceLink    = 1;

    pFclCmd->pMediaCtx->auCount              = NAND_AUS_PER_PAGE;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)pFclTestCmd->field.channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = (uint8_t)pFclTestCmd->field.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = (uint8_t)pFclTestCmd->field.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane   = pFclTestCmd->field.plane;
    pFclCmd->pMediaCtx->u.l2p.fields.block   = pFclTestCmd->field.block;
    pFclCmd->pMediaCtx->u.l2p.fields.page    = pFclTestCmd->field.wl;
    pFclTestCmd->field.xferCnt               = NAND_AUS_PER_PAGE;

    Fcl_FillBufferPendingList(pFclTestCmd->field.bufferAddress, pFclCmd->pMediaCtx->auCount, pFclCmd);
    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;

    pFclCmd->nandOp = cDisReadDisToggleB;
    sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
    pFclCmd = Fcl_WaitCompletion();
    if (pFclCmd != NULL)
    {
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    else
    {
        D_PRINTF("DisToggleB Cmd Timeout\n");
    }
}

DRAM_CODE void Media_ResetPreCondition (FclTestCmd_t* pFclTestCmd)
{
    FclCmd_t* pFclCmd = NULL;
    uint32_t sqPendingDwCnt = 0;

    pFclCmd = Fcl_GetFclCmd();
    if (pFclCmd == NULL)
    {
        ASSERT(FALSE);
    }

    pFclCmd->pMediaCtx->xlcMode = pFclTestCmd->field.attribute.bits.xlcMode; /// cNonSlcMode;
    pFclCmd->attributes.bits.nandCmdMode = 0;
    pFclCmd->pMediaCtx->planeCount = 1;
    pFclCmd->pMediaCtx->ioOpCode = cErase;
    pFclCmd->pMediaCtx->auCount = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = pFclTestCmd->field.channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce = pFclTestCmd->field.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun = pFclTestCmd->field.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane = pFclTestCmd->field.plane;
    pFclCmd->pMediaCtx->u.l2p.fields.offset = 0;
    pFclCmd->pMediaCtx->pBuffer = 0;
    pFclCmd->pMediaCtx->status = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtLong;  /// cMediaAuFmtLong cMediaAuFmtNormal
    pFclCmd->pMediaCtx->u.l2p.fields.block = pFclTestCmd->field.block;

    pFclCmd->nandOp = cReset;
    sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);

    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
    pFclCmd = Fcl_WaitCompletion();

    if (pFclCmd != NULL)
    {
        Fcl_ReleaseFclCmd(pFclCmd);
    }
    else
    {
        D_PRINTF("Media_ResetPreCondition Cmd Timeout\n");
    }
}

DRAM_CODE static Error_t Media_DisRead(FclTestCmd_t *pFclTestCmd)
{
    TimerTick_t tick;
    TimerTick_t ioTransferTime;

    uint32_t idx, oneofnumber,MaxDAC,wl;
    uint8_t  StepUpValue;
    XorCQJobInfo_t *pXorJob=NULL;
    MaxDAC = 552;
    StepUpValue = 0x4; ///// Sync GDS initialization
    wl = pFclTestCmd->field.wl;

    tick    = HalTimer_ReadGlobalTimerTick();

    if (pFclTestCmd->field.attribute.bits.dumpAllInfo)
    {
        if (wl != 0)
        {
            D_PRINTF("wl must be start from 0! Current wl|%d \n", wl);
            return cEcNoError;
        }

        for (uint16_t wIdx = 0; wIdx < gNfInfo.numWl; wIdx++ )
        {
            ///< Pre- condition
            pFclTestCmd->field.attribute.bits.resetBit = 0;
            Media_EnterDiagModeEntry(pFclTestCmd);
            Media_PreDis(pFclTestCmd);
            DisToggleA(pFclTestCmd);
            ///< Command Sequence
            D_PRINTF("Mode|%02x wl|%d Start! countOne below:\n",pFclTestCmd->field.attribute.bits.xlcMode ,pFclTestCmd->field.wl);
            for(idx = 0; idx < (MaxDAC/StepUpValue); idx++)
            {
                oneofnumber = 0;
                DisToggleB(pFclTestCmd);

                HalXor_ProcReq(cXorBitCountCmd, 0, 0, (uint64_t)pFclTestCmd->field.bufferAddress, NAND_PAGE_SIZE, 1, 0, dmac_CntOne, 0, 0, 0, 0, Media_ProcXorCb);
                pXorJob = xorTrkInfo.tail[XOR_CQ_POOL_WAIT];///pXorJob pool assign after HalXor_ProcReq before HalXor_UpdateJobStatus///
                while (xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT])  HalXor_UpdateJobStatus(pXorQueueMgr);
                oneofnumber       = pXorJob->jobParam.callBackArg[0];

                #if (LOADER == DISABLE)
                gNandAnalysis->wl.dac[idx] = oneofnumber;
                D_PRINTF("%d\n",gNandAnalysis->wl.dac[idx]);
                #endif
            }

            ///< Pre- condition Reset
            pFclTestCmd->field.attribute.bits.resetBit = 1;
            Media_EnterDiagModeEntry(pFclTestCmd);
            Media_PreDis(pFclTestCmd);
            Media_ResetPreCondition(pFclTestCmd);

            D_PRINTF("Mode|%02x wl|%d Done! \n",pFclTestCmd->field.attribute.bits.xlcMode ,pFclTestCmd->field.wl);
            if( pFclTestCmd->field.wl < gNfInfo.numWl-1)
            {
                pFclTestCmd->field.wl++;
            }
        }
    }
    else
    {
        ///< Pre- condition
        pFclTestCmd->field.attribute.bits.resetBit = 0;
        Media_EnterDiagModeEntry(pFclTestCmd);
        Media_PreDis(pFclTestCmd);
        DisToggleA(pFclTestCmd);
        ///< Command Sequence
        D_PRINTF("Mode|%02x Specific wl|%d Start! countOne below:\n",pFclTestCmd->field.attribute.bits.xlcMode ,pFclTestCmd->field.wl);
        for(idx = 0; idx < (MaxDAC/StepUpValue); idx++)
        {
            oneofnumber = 0;
            DisToggleB(pFclTestCmd);

            HalXor_ProcReq(cXorBitCountCmd, 0, 0, (uint64_t)pFclTestCmd->field.bufferAddress, NAND_PAGE_SIZE, 1, 0, dmac_CntOne, 0, 0, 0, 0, Media_ProcXorCb);
            pXorJob = xorTrkInfo.tail[XOR_CQ_POOL_WAIT];///pXorJob pool assign after HalXor_ProcReq before HalXor_UpdateJobStatus///
            while (xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT])  HalXor_UpdateJobStatus(pXorQueueMgr);
            oneofnumber       = pXorJob->jobParam.callBackArg[0];

            #if (LOADER == DISABLE)
            gNandAnalysis->wl.dac[idx] = oneofnumber;
            D_PRINTF("%d\n",gNandAnalysis->wl.dac[idx]);
            #endif
        }

        ///< Pre- condition Reset
        pFclTestCmd->field.attribute.bits.resetBit = 1;
        Media_EnterDiagModeEntry(pFclTestCmd);
        Media_PreDis(pFclTestCmd);
        Media_ResetPreCondition(pFclTestCmd);

        D_PRINTF("Mode|%02x Specific wl|%d Done! \n",pFclTestCmd->field.attribute.bits.xlcMode ,pFclTestCmd->field.wl);
        if( pFclTestCmd->field.wl < gNfInfo.numWl-1)
        {
            pFclTestCmd->field.wl++;
        }
    }

    ioTransferTime = HalTimer_GetElapsedTimeUsec(tick);
    Debug_Log(cLogMedia, cLogInfo, ("DistributionRead ioTransferTime=%d%d(usec)\n", U64_TO_U32_H(ioTransferTime), U64_TO_U32_L(ioTransferTime)));

    return cEcNoError;
}

#endif
