//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file HalNvmeDump.c
//! @brief NVME module middle layer APIs
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "HalNvmeDump.h"
#include "RegNvmeCreg.h"
#include "RegNvmeCmdf.h"
#include "RegNvmeDatm.h"
#include "RegNvmePktm.h"
#include "RegNvmeQarb.h"
#include "RegNvmeStsm.h"
#include "RegNvmeBsrm.h"
#include "RegNvmeCsrm.h"
#include "RegNvmeCent.h"
#include "RegNvmeMi.h"
#include "RegNvmeFwscqe.h"
#include "SysTypes.h"
#include "NvmeSramData.h"
#include "HalNvmeDatm.h"
#include "HalFwQueueMgr.h"
#include "HalNvmeFwia.h"
#include "RegNvmeHwll.h"

#include "Host.h"
#include "SharedVarsSoc.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define DUMP_MEM_U32(STR, ADDR, SIZE)                   \
    {                                                   \
        printf("%s", (STR));                          \
        DebugDumpMemU32PerLine(printf, (ADDR), (SIZE), 4);               \
    }

#define PRP_CAM_SELECT_ADDR     ((uint32_t)&rNvmeDatm + 0x1D0)
#define PRP_CAM_INFO_ADDR       ((uint32_t)&rNvmeDatm + 0x1D4)
#define LCE_SRAM_ADDR           ((uint32_t)&rNvmeFwIoCmd + 0x10000)  //0x15410000

#define POINTER_POSTING_OFFSET  0x4
#define STSM_DBG_PKT_CTRL_CUR_MAIN_ST_REG_OFFSET    0xF90
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

// @brief PRP CAM select
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t camAddr               : 10;     ///<BIT [9:0] CAM address
        uint32_t reserved29_10         : 20;     ///<BIT [29:10] reserved
        uint32_t camSelect             : 2;      ///<BIT [31:30] CAM select
    } b;
} PrpCamSelect_t;

// @brief PRP CAM information
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t auId                  : 10;      ///<BIT [9:0] AU Index
        uint32_t reserved15_10         : 6;       ///<BIT [15:10] reserved
        uint32_t cmdId                 : 9;       ///<BIT [24:16] Command Index
        uint32_t reserved30_25         : 6;       ///<BIT [30:25] reserved
        uint32_t valid                 : 1;       ///<BIT [31] Valid
    } b;
} PrpCamInfo_t;

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static void DebugDumpMemU32PerLine(NvmePrintf_t printf, uint32_t address, uint32_t dumpByteSize, uint32_t dwPerLine);
//static void DumpNvmeGlobalInfo(NvmePrintf_t printf);
static void DumpNvmeRegisters(NvmePrintf_t printf);
static void DumpNvmeErrorCodes(NvmePrintf_t printf);
static void DumpNvmeSram(NvmePrintf_t printf);
static void DumpNvmeController(NvmePrintf_t printf);
static void DumpMonitorSignalInfo(NvmePrintf_t printf);
static void DumpNvmeFwiaInfo(NvmePrintf_t printf);
static void DumpNvmeFwiaSqCqInfo(NvmePrintf_t printf);
static void DumpFwiaStandaloneQueueInfo(NvmePrintf_t printf);
static void DumpHwIoCmd(NvmePrintf_t printf);
static void DumpHwIoSupp(NvmePrintf_t printf);
static void DumpHwllInfo(NvmePrintf_t printf);
//static void DumpPrpInfo(NvmePrintf_t printf);
static void DumpLceSram(NvmePrintf_t printf);
static void DumpPrpCam(NvmePrintf_t printf);
static void DumpCmdList(NvmePrintf_t printf);
static void DumpQueueStatusTable(NvmePrintf_t printf);
static void DumpSsdTableInfo(NvmePrintf_t printf);
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    @brief Dumps NVMe debug information.

    @param[in]  printf         stand for that the 'printf' function will be input as an input parameter
    @param[in]  nvmeDumpFlag   Each Bit of this value stands for:

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_DebugDump(NvmePrintf_t printf, uint32_t nvmeDumpFlag)
{
    uint32_t idx;
    //DumpNvmeGlobalInfo(printf);

    if (nvmeDumpFlag & cDumpErrFifo)
    {
        DumpNvmeErrorCodes(printf);
    }

    if (nvmeDumpFlag & cDumpReg)
    {
        DumpNvmeRegisters(printf);
    }

    if (nvmeDumpFlag & cDumpSram)
    {
        DumpNvmeSram(printf);
    }

    if (nvmeDumpFlag & cDumpMons)
    {
        DumpMonitorSignalInfo(printf);
    }

    if (nvmeDumpFlag & cDumpQsts)
    {
        DumpQueueStatusTable(printf);

        // printf("\n[NVMe HW IO CMD SRAM]\n");
        // DumpHwIoCmd(printf);
        // for (idx = 0 ; idx < NUMBER_OF_HW_IO_CMD; idx++)
        // {
        //     printf("IDX|%08X DW0|%08X DW1|%08X DW11|%08X\n", idx, rNvmeHwIoCmd[idx].dw0.all, rNvmeHwIoCmd[idx].dw1.all, rNvmeHwIoCmd[idx].dw11.all);
        // }

        // printf("\n[CIABM]\n");
        // for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        // {
        //     printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.CIABM[idx]);
        // }

        // printf("\n[CABM0]\n");
        // for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        // {
        //     printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.CABM0[idx]);
        // }

        // printf("\n[CABM1]\n");
        // for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        // {
        //     printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.CABM1[idx]);
        // }

        // printf("\n[DTDBM]\n");
        // for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        // {
        //     printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.DTDBM[idx]);
        // }

        // printf("\n[CCBM]\n");
        // for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        // {
        //     printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.CCBM[idx]);
        // }

        // printf("\n[ABBM]\n");
        // for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        // {
        //     printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.ABBM[idx]);
        // }

        // printf("\n[RDBM0]\n");
        // for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        // {
        //     printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.RDRBM0[idx]);
        // }

        // printf("\n[CIRBM0]\n");
        // for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        // {
        //     printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.CIRBM[idx]);
        // }
    }

    if (nvmeDumpFlag & cDumpCtrl)
    {
        DumpNvmeController(printf);
    }

    if (nvmeDumpFlag & cDumpSsd)
    {
        DumpSsdTableInfo(printf);
    }

    if (nvmeDumpFlag & cDumpHwll)
    {
        DumpHwllInfo(printf);
    }

    if (nvmeDumpFlag & cDumpLces)
    {
        DumpLceSram(printf);
    }

    if (nvmeDumpFlag & cDumpPrpCam)
    {
        DumpPrpCam(printf);
    }

    if (nvmeDumpFlag & cDumpCmdList)
    {
        DumpCmdList(printf);
    }

    if (nvmeDumpFlag & cDumpQstatus)
    {
        printf("\n[CIABM]\n");
        for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        {
            printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.CIABM[idx]);
        }

        printf("\n[CIRBM0]\n");
        for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        {
            printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.CIRBM[idx]);
        }

        printf("\n[CABM0]\n");
        for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        {
            printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.CABM0[idx]);
        }

        printf("\n[CABM1]\n");
        for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        {
            printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.CABM1[idx]);
        }

        printf("\n[DTDBM]\n");
        for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        {
            printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.DTDBM[idx]);
        }

        printf("\n[CCBM]\n");
        for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        {
            printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.CCBM[idx]);
        }

        printf("\n[ABBM]\n");
        for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        {
            printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.ABBM[idx]);
        }

        printf("\n[RDBM0]\n");
        for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        {
            printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.RDRBM0[idx]);
        }

    }

    if (nvmeDumpFlag & cDumpFwia)
    {
        Debug_Log(cLogMonitor, cLogAllLevels, ("\nFWIA:\n"));
        DumpNvmeFwiaInfo(printf);
    }


    for (idx = 0; idx < NUMBER_OF_LBA_FORMAT; idx ++)
    {
        D_PRINTF("DATM_LBAF M_S[%02d] D_S[%01d] AU_R[%01d] M_E[%01d] H_EN[%01d] H_S[%01d] H_F[%01d] B_EN[%01d] A[%01d] M[%01d] DPP[%01d]\n",
            rNvmeDatm.lbaFormat[idx].b.MS,
            rNvmeDatm.lbaFormat[idx].b.LBADS,
            rNvmeDatm.lbaFormat[idx].b.ALRATIO,
            rNvmeDatm.lbaFormat[idx].b.MPECC_EN,
            rNvmeDatm.lbaFormat[idx].b.HLBA_EN,
            rNvmeDatm.lbaFormat[idx].b.HLBA_SIZE,
            rNvmeDatm.lbaFormat[idx].b.HLBA_FIRST,
            rNvmeDatm.lbaFormat[idx].b.BCRC_EN,
            rNvmeDatm.lbaFormat[idx].b.AES_EN,
            rNvmeDatm.lbaFormat[idx].b.BCRC_LBA_EMB_MODE,
            rNvmeDatm.lbaFormat[idx].b.DPP_SEP);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump GLOBAL INFO Debug Info.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
//static void DumpNvmeGlobalInfo(NvmePrintf_t printf)
//{
//    printf("\n[GLOBAL INFO]\n");
//    printf("CAP_1_0 = %08X:%08X\n", *((uint32_t*)(&rNvmeController.controller[0].CAP)), *((uint32_t*)((uint32_t)&rNvmeController.controller[0].CAP+4)));
//    printf("CC      = %08X\n", rNvmeController.controller[0].CC.all);
//    printf("CSTS    = %08X\n", rNvmeController.controller[0].CSTS.all);
//}

//-----------------------------------------------------------------------------
/**
    @brief Dump All NVMe Registers

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void DumpNvmeRegisters(NvmePrintf_t printf)
{
    printf("\n##:: [CREG Regs] ::##\n");
    DebugDumpMemU32PerLine(printf,(uint32_t)&rNvmeCreg,sizeof(rNvmeCreg), 4);
    printf("\n##:: [CMDF Regs] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeCmdf, sizeof(rNvmeCmdf), 4);
    printf("\n##:: [BSRM Regs] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t) &rNvmeBsrm, sizeof(rNvmeBsrm), 4);
    printf("\n##:: [CSRM Regs] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeCsrm, sizeof(rNvmeCsrm), 4);
    printf("\n##:: [DATM Regs] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t) &rNvmeDatm, sizeof(rNvmeDatm), 4);
    printf("\n##:: [QARB Regs] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeQarb, sizeof(rNvmeQarb), 4);
    printf("\n##:: [PKTM Regs] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmePktm, sizeof(rNvmePktm), 4);
    printf("\n##:: [STSM Regs] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeStsm, sizeof(rNvmeStsm), 4);
    printf("\n##:: [CentCtrl Regs] ::##\n");
    DebugDumpMemU32PerLine(printf,(uint32_t)&rNvmeCent,sizeof(rNvmeCent), 4);
    printf("\n##:: [HWLL Regs] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwll, 0x6C, 4);
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwll + 0x70, 0x8, 4);
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwll + 0x80, 0xC, 4);
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwll + 0x90, 0x18, 4);
    printf("\n##:: [FWIA Regs] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeFwscqe, sizeof(rNvmeFwscqe), 4);
    printf("\n##:: [MI Regs] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeMi, sizeof(rNvmeMi), 4);
}

//-----------------------------------------------------------------------------
/**
    @brief Dump Command Fetcher Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void DumpNvmeErrorCodes(NvmePrintf_t printf)
{
    uint32_t numberOfErrors;
    uint32_t idx;

    numberOfErrors = rNvmeCreg.cregErrFifoCnt.b.COUNTER;
    printf("CREG error fifo count %08X\n", numberOfErrors);
    for (idx = 0; idx < numberOfErrors; idx++)
    {
        printf("CREG Error message %d: DW1 0x%08X DW0 0x%08X\n", idx, rNvmeCreg.cregErrFifoDw[1], rNvmeCreg.cregErrFifoDw[0]);
    }

    printf("CMDF_CFG 0x%08X CMDF_ENG_STATUS 0x%08X\n",
           rNvmeCmdf.cmdfCfg.all, rNvmeCmdf.cmdfEngStatus.all);

    numberOfErrors = rNvmeCmdf.cmdfErrFifoCnt.b.COUNTER;
    printf("CMDF error fifo count %08X\n", numberOfErrors);
    for (idx = 0; idx < numberOfErrors; idx++)
    {
        printf("CMDF Error message %d: DW1 0x%08X DW0 0x%08X\n",
             idx, rNvmeCmdf.cmdfErrFifoDw[1], rNvmeCmdf.cmdfErrFifoDw[0]);
    }

    numberOfErrors = rNvmeDatm.dataManagerErrorInformation.b.ERROR_CNT;
    printf("DATM error fifo count %08X\n", numberOfErrors);
    for (idx = 0; idx < numberOfErrors; idx++)
    {
        printf("DATM Error message %d: MSG2 0x%08X MSG1 0x%08X\n",
            idx, rNvmeDatm.dataManagerErrorMessage2ndDw, rNvmeDatm.dataManagerErrorMessage1stDw);
    }

    numberOfErrors = rNvmePktm.pktmErrFifoCnt.b.COUNTER;
    printf("PKTM error fifo count %08X\n", numberOfErrors);
    for (idx = 0; idx < numberOfErrors; idx++)
    {
        printf("PKTM Error message %d: DW1 0x%08X DW0 0x%08X\n", idx, rNvmePktm.pktmErrFifoDw[1], rNvmePktm.pktmErrFifoDw[0]);
    }

    numberOfErrors = rNvmeQarb.qarbErrFifoCnt.b.COUNTER;
    printf("QARB error fifo count %08X\n", numberOfErrors);
    for (idx = 0; idx < numberOfErrors; idx++)
    {
        printf("QARB Error message %d: DW1 0x%08X DW0 0x%08X\n", idx, rNvmeQarb.qarbErrFifoDw[1], rNvmeQarb.qarbErrFifoDw[0]);
    }

    numberOfErrors = rNvmeFwscqe.errFifoCnt.b.COUNTER;
    printf("FWIA error fifo count %08X\n", numberOfErrors);
    for (idx = 0; idx < numberOfErrors; idx++)
    {
        printf("FWIA Error message %d: DW1 0x%08X DW0 0x%08X\n", idx, rNvmeFwscqe.errFifoDw[1], rNvmeFwscqe.errFifoDw[0]);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump SRAM Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void DumpNvmeSram(NvmePrintf_t printf)
{
    DumpHwIoCmd(printf);
    DumpHwIoSupp(printf);

    printf("##:: [NVMe HW Admin CMD SRAM] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwAdmCmd, sizeof(NvmeHwAdmCmd_t) * NUMBER_OF_HW_ADMIN_CMD, sizeof(NvmeHwAdmCmd_t) / 4);
    printf("##:: [NVMe HW HMBC CMD SRAM] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwHmbmCmd, sizeof(NvmeHwHmbCmd_t) * 4, sizeof(NvmeHwHmbCmd_t) / 4);

    printf("\n[CIABM CNT]: %08X\n", rNvmeBsrm.bsrmCiabmCnt.all);
    printf("##:: [CIABM] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.CIABM, sizeof(rNvmeBitmap.CIABM), NVME_BITMAP_ENTRY_COUNT);

    printf("\n[CABM GRP]: %08X\n", rNvmeBsrm.bsrmCabmGbm.all);
    printf("##:: [CABM0] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.CABM0, sizeof(rNvmeBitmap.CABM0), NVME_BITMAP_ENTRY_COUNT);
    printf("##:: [CABM1] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.CABM1, sizeof(rNvmeBitmap.CABM1), NVME_BITMAP_ENTRY_COUNT);
    printf("##:: [CABM1MSK] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.CABM1MSK, sizeof(rNvmeBitmap.CABM1MSK), NVME_BITMAP_ENTRY_COUNT);

    printf("\n[PRBM GRP]: %08X\n", rNvmeBsrm.bsrmPrbmGbm.all);
    printf("##:: [PRBMW0] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.PRBMW0, sizeof(rNvmeBitmap.PRBMW0), NVME_BITMAP_ENTRY_COUNT);
    printf("##:: [PRBMW1] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.PRBMW1, sizeof(rNvmeBitmap.PRBMW1), NVME_BITMAP_ENTRY_COUNT);
    printf("##:: [PRBMR0] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.PRBMR0, sizeof(rNvmeBitmap.PRBMR0), NVME_BITMAP_ENTRY_COUNT);
    printf("##:: [PRBMR1] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.PRBMR1, sizeof(rNvmeBitmap.PRBMR1), NVME_BITMAP_ENTRY_COUNT);

    printf("\n[RDBM GRP]: %08X\n", rNvmeBsrm.bsrmRdrbmGbm.all);
    printf("##:: [RDRBM0] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.RDRBM0, sizeof(rNvmeBitmap.RDRBM0), NVME_BITMAP_ENTRY_COUNT);
    printf("##:: [RDRBM1] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.RDRBM1, sizeof(rNvmeBitmap.RDRBM1), NVME_BITMAP_ENTRY_COUNT);
    printf("##:: [RDRBMMSK] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.RDRBMMSK, sizeof(rNvmeBitmap.RDRBMMSK), NVME_BITMAP_ENTRY_COUNT);

    printf("\n[DTDBM GRP]: %08X\n", rNvmeBsrm.bsrmDtdbmGbm.all);
    printf("##:: [DTDBM] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.DTDBM, sizeof(rNvmeBitmap.DTDBM), NVME_BITMAP_ENTRY_COUNT);

    printf("\n[BADBM GRP]: %08X\n", rNvmeBsrm.bsrmBadbmGbm.all);
    printf("##:: [BADBM] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.BADBM, sizeof(rNvmeBitmap.BADBM), NVME_BITMAP_ENTRY_COUNT);

    printf("\n[CCBM GRP]: %08X\n", rNvmeBsrm.bsrmCcbmGbm.all);
    printf("##:: [CCBM] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.CCBM, sizeof(rNvmeBitmap.CCBM), NVME_BITMAP_ENTRY_COUNT);

    printf("\n[CIRBM GRP]: %08X\n", rNvmeBsrm.bsrmCirbmGbm.all);
    printf("##:: [CIRBM] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.CIRBM, sizeof(rNvmeBitmap.CIRBM), NVME_BITMAP_ENTRY_COUNT);

    printf("\n[ABBM GRP]: %08X\n", rNvmeBsrm.bsrmAbbmGbm.all);
    printf("##:: [ABBM] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.ABBM, sizeof(rNvmeBitmap.ABBM), NVME_BITMAP_ENTRY_COUNT);

    printf("##:: [PIBM] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.PIBM, sizeof(rNvmeBitmap.PIBM), NVME_BITMAP_ENTRY_COUNT);
}

//-----------------------------------------------------------------------------
/**
    @brief Dump NVMe Controller Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void DumpNvmeController(NvmePrintf_t printf)
{
    printf("\n[NVMe Controller Memory]\n");
    printf("\n##:: [NVMe Controller Reg] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.controller, sizeof(rNvmeController.controller), 4);
    printf("\n##:: [NVMe queueStatus] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.queueStatus, sizeof(rNvmeController.queueStatus), 4);
    printf("\n##:: [NVMe msix] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.msix, sizeof(rNvmeController.msix), 4);
    printf("\n##:: [NVMe cmdPrp] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.cmdPrp, sizeof(rNvmeController.cmdPrp), 4);
    printf("\n##:: [NVMe currentPrp] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.currentPrp, sizeof(rNvmeController.currentPrp), 4);
    printf("\n##:: [NVMe nextPrp] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.nextPrp, sizeof(rNvmeController.nextPrp), 4);
    printf("\n##:: [NVMe fidMapping] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.fidMapping, sizeof(rNvmeController.fidMapping), 4);
    printf("\n##:: [NVMe hmbCntCnfg] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.hmbCntCnfg, sizeof(rNvmeController.hmbCntCnfg), 4);
    printf("\n##:: [NVMe namespaceInfo] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.namespaceInfo, sizeof(rNvmeController.namespaceInfo), 4);
    printf("\n##:: [NVMe ldtTable] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.ldtTable, sizeof(rNvmeController.ldtTable), 4);
    printf("\n##:: [NVMe msixPba] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.msixPba, sizeof(rNvmeController.msixPba), 4);
    printf("\n##:: [NVMe queueReg] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.queueReg, sizeof(rNvmeController.queueReg), 4);
    printf("\n##:: [NVMe qCam] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.qCam, sizeof(rNvmeController.qCam), 4);
    printf("\n##:: [NVMe ivCam] :##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.ivCam, sizeof(rNvmeController.ivCam), 4);
}

//-----------------------------------------------------------------------------
/**
    @brief Dump Monitor Signals to debug each block in detail.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void DumpMonitorSignalInfo(NvmePrintf_t printf)
{
    int i;
    int loopCnt;
    printf("\n##:: [Monitor Singals] ::##\n");
    for (loopCnt = 0; loopCnt < 3; loopCnt++)
    {
        printf("\n- Loop Dump %d\n", loopCnt);
        printf("\n- CREG Module\n");
        for (i = 0; i <= 7; i ++)
        {
            rNvmeCreg.cregMonSel.all = i;
            rNvmeCent.nvmeCentReserved4.all = 0x0;
            printf("CREG_MON_SEL %08X CENT_MON_SEL %08X CENT_MON_DATA %08X %08X %08X %08X\n",
                   rNvmeCreg.cregMonSel.all, rNvmeCent.nvmeCentReserved4.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        printf("\n- STSM Module\n");
        for (i = 0; i <= 12; i++)  //STSM monitor set 0-12
        {
            rNvmeStsm.monitorSignaSelect.all = i;
            rNvmeCent.nvmeCentReserved4.all = 0x55555555;
            printf("STSM_MON_SEL %08X CENT_MON_SEL %08X CENT_MON_DATA %08X %08X %08X %08X\n",
                   *(volatile uint32_t*)0x1501508C, rNvmeCent.nvmeCentReserved4.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        printf("\n- CSRM Module\n");
        for (i = 0; i <= 3; i++)  //CSRM monitor set 0-3
        {
            rNvmeCsrm.csrmMonSel.all = i;
            rNvmeCent.nvmeCentReserved4.all = 0x11111111;
            printf("CSRM_MON_SEL %08X CENT_MON_SEL %08X CENT_MON_DATA %08X %08X %08X %08X\n",
                   rNvmeCsrm.csrmMonSel.all, rNvmeCent.nvmeCentReserved4.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        printf("\n- BSRM module\n");
        for (i = 0; i <= 1; i++)  // BSRM monitor set 0-1
        {
            rNvmeBsrm.bsrmMonSel.all = i;
            rNvmeCent.nvmeCentReserved4.all = 0x22222222;
            printf("BSRM_MON_SEL %08X CENT_MON_SEL %08X CENT_MON_DATA %08X %08X %08X %08X\n",
                   rNvmeBsrm.bsrmMonSel.all, rNvmeCent.nvmeCentReserved4.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        printf("\n- QARB Module\n");
        for (i = 0; i <= 107; i++)  // QARB monitor set 0-107 */
        {
            rNvmeQarb.qarbMonSel.all = i;
            rNvmeCent.nvmeCentReserved4.all = 0x33333333;
            printf("QARB_MON_SEL %08X CENT_MON_SEL %08X CENT_MON_DATA %08X %08X %08X %08X\n",
                   rNvmeQarb.qarbMonSel.all, rNvmeCent.nvmeCentReserved4.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        printf("\n- CMDF Module\n");
        for (i = 0; i <= 6; i++) // CMDF monitor set 0-6
        {
            rNvmeCmdf.cmdfMonSel.all = i;
            rNvmeCent.nvmeCentReserved4.all = 0x44444444;
            printf("CMDF_MON_SEL %08X CENT_MON_SEL %08X CENT_MON_DATA %08X %08X %08X %08X\n",
                   rNvmeCmdf.cmdfMonSel.all, rNvmeCent.nvmeCentReserved4.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        /// Status Manager Signals not available yet
        /// PCIe Packet Manager Module not available yet
        /// DATMSTATEMONSEL=7, Print out "PRP slot available count
        printf("\n- DATM Module\n");
        for (i = 0; i <= 0x1FF; i++)
        {
            rNvmeDatm.datmMonSel0.all = i;
            rNvmeCent.nvmeCentReserved4.all = 0x66666666;
            printf("DATM_MON_SEL %08X CENT_MON_SEL %08X CENT_MON_DATA %08X %08X %08X %08X\n",
                   rNvmeDatm.datmMonSel0.all, rNvmeCent.nvmeCentReserved4.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        //HW Linked List Signals not available yet
        printf("\n- HWLL Module\n");
        for (i = 0; i <= 2; i++) // CMDF monitor set 0-6
        {
            rNvmeHwll.hwllMonSel.all = i;
            rNvmeCent.nvmeCentReserved4.all = 0x77777777;
            printf("HWLL_MON_SEL %08X CENT_MON_SEL %08X CENT_MON_DATA %08X %08X %08X %08X\n",
                   rNvmeHwll.hwllMonSel.all, rNvmeCent.nvmeCentReserved4.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        //rNvmePktm.pktmAxiMonitorControl.all   [5:0] 0~56; [11:6] 0~56; [17:12] 0~56; [23:18] 0~56
        printf("\n- PKTM Module\n");
        for (i = 0; i <= 56; i++) // PKTM monitor
        {
            rNvmePktm.pktmAxiMonitorControl.all = (i | (i << 6) | (i << 12) | (i << 18));
            rNvmeCent.nvmeCentReserved4.all = 0x88888888;
            printf("PKTM_AXI_MON_CTL %08X CENT_MON_SEL %08X CENT_MON_DATA %08X %08X %08X %08X\n",
                   rNvmePktm.pktmAxiMonitorControl.all, rNvmeCent.nvmeCentReserved4.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump FWIA Register and FWIA Queue Info.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void DumpNvmeFwiaInfo(NvmePrintf_t printf)
{
    printf("\n##:: [FWIA Regs] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeFwscqe, sizeof(rNvmeFwscqe), 4);

    printf("\n##:: [FWIA Queue Info] ::##\n");
    DumpNvmeFwiaSqCqInfo(printf);
    DumpFwiaStandaloneQueueInfo(printf);
}

//-----------------------------------------------------------------------------
/**
    @brief Dump FWIA SQ/CQ pair Info.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void DumpNvmeFwiaSqCqInfo(NvmePrintf_t printf)
{
    uint32_t ppSqEnable = rNvmeFwscqe.sqCfg.b.ENABLEPOINTERPOSTING;
    uint32_t ppCqEnable = rNvmeFwscqe.cqCfg.b.ENABLEPOINTERPOSTING;
    uint32_t queueId;

    for (queueId = 0; queueId < NVME_MAX_NUM_OF_SQ_CQ_PAIR; queueId++)
    {
        if ((rNvmeFwscqe.sqControl[queueId].b.EN) && (rNvmeFwscqe.cqControl[queueId].b.EN))
        {
            volatile HalFwQueueMgr_t* fwiaCq = (ppCqEnable) ? (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.cqLsbBaseAddress[queueId] - sizeof(HalFwQueueMgr_t) + POINTER_POSTING_OFFSET)
                                                            : (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.cqLsbBaseAddress[queueId] - sizeof(HalFwQueueMgr_t));
            volatile HalFwQueueMgr_t* fwiaSq = (ppSqEnable) ? (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.sqLsbBaseAddress[queueId] - sizeof(HalFwQueueMgr_t) + POINTER_POSTING_OFFSET)
                                                            : (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.sqLsbBaseAddress[queueId] - sizeof(HalFwQueueMgr_t));

            printf("\n----:: [SQ/CQ Pair %d] ::----\n", queueId);
            printf("[Dump FWIA FwSQ] addr 0x%X size 0x%X\n", (uint32_t)fwiaSq, fwiaSq->sq.queueSize);
            printf("Queue Header:\n");
            DebugDumpMemU32PerLine(printf, (uint32_t)fwiaSq, sizeof(HalFwQueueMgr_t), sizeof(HalFwQueueMgr_t) / sizeof(uint32_t));
            printf("Queue Info:\n");
            DebugDumpMemU32PerLine(printf, ((uint32_t)fwiaSq + sizeof(HalFwQueueMgr_t)), (fwiaSq->sq.queueSize * 4), sizeof(NvmeFwiaSqCsrmEntry_t) / sizeof(uint32_t));

            printf("[Dump FWIA FwCQ] addr 0x%X size 0x%X\n", (uint32_t)fwiaCq, fwiaCq->cq.queueSize);
            printf("Queue Header:\n");
            DebugDumpMemU32PerLine(printf, (uint32_t)fwiaCq, sizeof(HalFwQueueMgr_t), sizeof(HalFwQueueMgr_t) / sizeof(uint32_t));
            printf("Queue Info:\n");
            DebugDumpMemU32PerLine(printf, ((uint32_t)fwiaCq + sizeof(HalFwQueueMgr_t)), (fwiaCq->cq.queueSize * 4), 3);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump FWIA Standalone Queue Info.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void DumpFwiaStandaloneQueueInfo(NvmePrintf_t printf)
{
    uint32_t ppEnableAdmin = rNvmeFwscqe.fwAcmdBufCfg.b.ENABLEPOINTERPOSTING;
    uint32_t ppEnableIo = rNvmeFwscqe.fwIocmdBufCfg.b.ENABLEPOINTERPOSTING;

    volatile HalFwQueueMgr_t* fwiaStandaloneAcmdCq = (ppEnableAdmin) ? (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.fwAcmdBufLsbBaseAddress - sizeof(HalFwQueueMgr_t) + POINTER_POSTING_OFFSET)
                                                                     : (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.fwAcmdBufLsbBaseAddress - sizeof(HalFwQueueMgr_t));
    volatile HalFwQueueMgr_t* fwiaStandaloneIoCmdCq = (ppEnableIo) ? (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.fwIocmdBufLsbBaseAddress - sizeof(HalFwQueueMgr_t) + POINTER_POSTING_OFFSET)
                                                                   : (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.fwIocmdBufLsbBaseAddress - sizeof(HalFwQueueMgr_t));

    printf("\n----:: [StandAlone Queue] ::----\n");
    printf("[Dump FWIA StandAlone Admin Queue] addr 0x%X size 0x%X\n", (uint32_t)fwiaStandaloneAcmdCq, fwiaStandaloneAcmdCq->cq.queueSize);
    printf("Queue Header:\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)fwiaStandaloneAcmdCq, sizeof(HalFwQueueMgr_t), sizeof(HalFwQueueMgr_t) / sizeof(uint32_t));
    printf("Queue Info:\n");
    DebugDumpMemU32PerLine(printf, ((uint32_t)fwiaStandaloneAcmdCq + sizeof(HalFwQueueMgr_t)), (fwiaStandaloneAcmdCq->cq.queueSize * 4), sizeof(NvmeFwAdmCmd_t) / sizeof(uint32_t));

    printf("[Dump FWIA StandAlone IO Queue] addr 0x%X size 0x%X\n", (uint32_t)fwiaStandaloneIoCmdCq, fwiaStandaloneIoCmdCq->cq.queueSize);
    printf("Queue Header:\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)fwiaStandaloneIoCmdCq, sizeof(HalFwQueueMgr_t), sizeof(HalFwQueueMgr_t) / sizeof(uint32_t));
    printf("Queue Info:\n");
    DebugDumpMemU32PerLine(printf, ((uint32_t)fwiaStandaloneIoCmdCq + sizeof(HalFwQueueMgr_t)), (fwiaStandaloneIoCmdCq->cq.queueSize * 4), 6);
}

//-----------------------------------------------------------------------------
/**
    @brief Dump HW IOCMD SRAM.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void DumpHwIoCmd(NvmePrintf_t printf)
{
    int i;

    printf("\n##:: [HW IO CMD SRAM] ::##\n");
    for (i = 0; i < NUMBER_OF_HW_IO_CMD; i++)
    {
        printf("%d: ", i);
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwIoCmd[i], sizeof(NvmeHwIoCmd_t) / 2, sizeof(NvmeHwIoCmd_t) / (2 * sizeof(uint32_t)));
        printf("    ");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwIoCmd[i] + sizeof(NvmeHwIoCmd_t) / 2, sizeof(NvmeHwIoCmd_t) / 2, sizeof(NvmeHwIoCmd_t) / (2 * sizeof(uint32_t)));
    }
    printf("\n");
}

//-----------------------------------------------------------------------------
/**
    @brief Dump HW IOSUPP SRAM.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void DumpHwIoSupp(NvmePrintf_t printf)
{
    int i;

    printf("\n##:: [HW IO SUPP SRAM] ::##\n");
    for (i = 0; i < NUMBER_OF_HW_IO_CMD; i++)
    {
        printf("%d: ", i);
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwIoSupp[i], sizeof(NvmeHwIoSupp_t), sizeof(NvmeHwIoSupp_t) / sizeof(uint32_t));
    }
    printf("\n");
}

//-----------------------------------------------------------------------------
/**
    @brief Dump HWLL Info.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void DumpHwllInfo(NvmePrintf_t printf)
{
    uint32_t i = 0;

    printf("\n##:: [HWLL] ::##\n");

    printf("\n- HWLL HT Table -\n");
    for (i = 0; i < HWLL_HT_TABLE_COUNT; i++)
    {
        printf("[Command index] : %X, [HT] : %X\n", i, rNvmeHwllSram.hwllHtTable[i]);
    }

    printf("\n- HWLL Link Array\n");
    for (i = 0; i < HWLL_LINK_ARRAY_COUNT; i++)
    {
        printf("--%X-- [Command index] : %08X, [Au Index] : %08X, [Next Pointer] : %08X, [ZL] : %08X, [Valid] : %08X\n",
              i, rNvmeHwllSram.hwllLinkArray[i].b.CMD_INDEX, rNvmeHwllSram.hwllLinkArray[i].b.AU_INDEX,
              rNvmeHwllSram.hwllLinkArray[i].b.NEXT_PTR, rNvmeHwllSram.hwllLinkArray[i].b.ZL, rNvmeHwllSram.hwllLinkArray[i].b.VALID);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump PRP SRAM Information

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void DumpPrpInfo(NvmePrintf_t printf)
{
    uint32_t index;
    uint32_t value;

    printf("\n[PRP SRAM]\n");

    printf("\n- PRP SRAM Address\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)0x15416420, 0x6000, 4);

    printf("\n- PRP CAM\n");
    for (index = 0; index < 256; index++)
    {
        if (index % 4 == 0)
        {
            printf("%4X: ", index);
        }
        REG_U32(0x150111D0) = index;    // 0x150111D0: Data Manager CAM Indirect Access
        value = REG_U32(0x150111D4);    // 0x150111D4: Data Manager CAM Indirect Access Data
        printf("%8X ", value);
        if (index % 4 == 3)
        {
            printf("\n");
        }
    }

}

//-----------------------------------------------------------------------------
/**
    @brief Dump LCE SRAM.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void DumpLceSram(NvmePrintf_t printf)
{
    printf("\n##:: [LCE SRAM] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)0x15410000 , 0x1000, 4);
}

//-----------------------------------------------------------------------------
/**
    @brief Dump Cmd Link List.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void DumpCmdList(NvmePrintf_t printf)
{
   //Todo:  Add debug msg for issue analysis....

    /*int idx;
    HostCmd_t* pHcmd;

    printf("\n[Cmd list]\n");
    for (int idx = 0; idx < HOST_MAX_ACTIVATED_CMD_NUM; idx++)
    {
        pHcmd = &smHostIoCmd[idx];
        printf("%3u cmdID[%X] state[%X] attr[%X] Err[%X]\n", idx, pHcmd->cmdId , pHcmd->state, pHcmd->attr, pHcmd->error);
    }*/
}


//-----------------------------------------------------------------------------
/**
    @brief Dump Prp Cam.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void DumpPrpCam(NvmePrintf_t printf)
{
    uint32_t i = 0;
    volatile PrpCamSelect_t* prpCamSelect = (volatile PrpCamSelect_t*)(PRP_CAM_SELECT_ADDR);  //PRP CAM select address is 0x150111D0
    volatile PrpCamInfo_t* prpCamInfo = (volatile PrpCamInfo_t*)(PRP_CAM_INFO_ADDR);        //PRP CAM info address is 0x150111D4

    printf("\n ##:: [normal and urgent PRP CAM] ::##\n");

    prpCamSelect->b.camSelect = 0;                 // 0: normal and urgent CAM
    for (i = 0; i < NORMAL_URGENT_CAM_NUM; i++)
    {
        prpCamSelect->b.camAddr = i;
        printf("[Command index] : %08X, [AU index] : %08X, [Valid]: %08X\n",
              prpCamInfo->b.cmdId, prpCamInfo->b.auId, prpCamInfo->b.valid);
    }

    printf("\n ##:: [large and single CAM] ::##\n");
    prpCamSelect->b.camSelect = 1;                // 1: large and single CAM
    for (i = 0; i < LARGE_URGENT_CAM_NUM; i++)
    {
        prpCamSelect->b.camAddr = i;
        printf("[Command index] : %08X, [AU index] : %08X, [Valid]: %08X\n",
              prpCamInfo->b.cmdId, prpCamInfo->b.auId, prpCamInfo->b.valid);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump Queue Status Table by fid and qid

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void DumpQueueStatusTableByFidAndQid(NvmePrintf_t printf, uint32_t fid, uint32_t qid)
{
    uint32_t entryIndex;

    entryIndex = qid;

    if (rNvmeController.queueReg[entryIndex].sq.b.QC==1 || rNvmeController.queueReg[entryIndex].cq.b.QC==1)
    {
        printf("\n- QUEUE STATUS (FID:%d, QID:%d)\n", fid, qid);
        DUMP_MEM_U32("SRAM:    ", (uint32_t)(&rNvmeController.queueStatus[entryIndex]), sizeof(NvmeQueueStatusSram_t));
        DUMP_MEM_U32("REG:     ", (uint32_t)(&rNvmeController.queueReg[entryIndex]),    sizeof(NvmeQueueStatusReg_t));
        DUMP_MEM_U32("MSIX TBL:", (uint32_t)(&rNvmeController.msix[entryIndex]) ,       sizeof(NvmeMsixEntry_t));
        DUMP_MEM_U32("CMD  PRP:", (uint32_t)(&rNvmeController.cmdPrp[entryIndex]),      sizeof(NvmeCmpPrp_t));
        DUMP_MEM_U32("CURR PRP:", (uint32_t)(&rNvmeController.currentPrp[entryIndex]),  sizeof(NvmeCurrentPrp_t));
        DUMP_MEM_U32("NEXT PRP:", (uint32_t)(&rNvmeController.nextPrp[entryIndex]),     sizeof(uint64_t));
        DUMP_MEM_U32("MSIX PBA:", (uint32_t)(&rNvmeController.msixPba[entryIndex]),     sizeof(uint64_t));
        DUMP_MEM_U32("SQ CAM  :", (uint32_t)(&rNvmeController.qCam[entryIndex]),        sizeof(CamInfoReg_t));
        DUMP_MEM_U32("CQ CAM  :", (uint32_t)(&rNvmeController.ivCam[entryIndex]),       sizeof(IvCamInfoReg_t));
    }

}

//-----------------------------------------------------------------------------
/**
    @brief Dump Queue Status Table

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void DumpQueueStatusTable(NvmePrintf_t printf)
{
    uint32_t funcIndex;
    uint32_t queueIndex;

    printf("\n##:: [QUEUE STATUS TABLE] ::##\n");

    printf("\n- FUNC ALLOCATION STATUS\n");

    for (funcIndex = 0; funcIndex < 1; funcIndex++)
    {
        for (queueIndex = 0; queueIndex < NUMBER_OF_HW_QUEUE; queueIndex++)
        {
            DumpQueueStatusTableByFidAndQid(printf, funcIndex, queueIndex);
        }
    }

}

//-----------------------------------------------------------------------------
static void DumpSsdTableInfo(NvmePrintf_t printf)
{
    uint32_t readSsdBase = rNvmeDatm.readCmdSsdBaseAddress;
    uint32_t readSsdCnt = rNvmeDatm.ssdListMaximumEntryCount.b.RD_SSD_MAX_CNT;
    uint32_t writeSsdBase = rNvmeDatm.writeCmdSsdBaseAddress;
    uint32_t writeSsdCnt = rNvmeDatm.ssdListMaximumEntryCount.b.WR_SSD_MAX_CNT;
    uint32_t leftShift = 0;
    uint32_t idx;

    if (rNvmeDatm.dataManagerConfigRegister3.b.BUF_ADDR_MODE == cSsdAddrDwordMode)
    {
        readSsdBase <<= 2;
        writeSsdBase <<= 2;
        leftShift = 2;
    }

    printf("\n##:: [SSD] ::##\n");

    printf("\n- Read Command SSD Table\n");
    DebugDumpMemU32PerLine(printf, readSsdBase, readSsdCnt * sizeof(NvmeSsd_t), sizeof(NvmeSsd_t) / 4);
    printf("\n- Read Command Data Buffer per SSD\n");

    for (idx = 0; idx < readSsdCnt; idx++)
    {
        NvmeSsd_t* pSsd = (NvmeSsd_t*)readSsdBase + idx;
        printf("SSD[%d]\n", idx);
        DebugDumpMemU32PerLine(printf, (pSsd->startAddress << 2), 64, 4);
        printf("...\n");
        DebugDumpMemU32PerLine(printf, (pSsd->endAddress << 2) - 32, 32, 4);
    }

    printf("\n- Write Command SSD Table\n");
    DebugDumpMemU32PerLine(printf, writeSsdBase, writeSsdCnt * sizeof(NvmeSsd_t), sizeof(NvmeSsd_t) / 4);
    printf("\n- Read Command Data Buffer per SSD\n");

    for (idx = 0; idx < writeSsdCnt; idx++)
    {
        NvmeSsd_t* pSsd = (NvmeSsd_t*)writeSsdBase + idx;
        printf("SSD[%d]\n", idx);
        DebugDumpMemU32PerLine(printf, (pSsd->startAddress << 2), 64, 4);
        printf("...\n");
        DebugDumpMemU32PerLine(printf, (pSsd->endAddress << 2) - 32, 32, 4);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the Register inforamtion.

    @param[in] printf                     stand for that the 'printf' function will be input as an input parameter
    @param[in] address                    start data address to dump
    @param[in] dumpByteSize               byte size to dump

    @return None.
**/
//-----------------------------------------------------------------------------
void DebugDumpMemU32PerLine(NvmePrintf_t printf, uint32_t address, uint32_t dumpByteSize, uint32_t itemPerLine)
{
    uint32_t count = 0;         //number of data to print(Dword)
    uint32_t* pData = (uint32_t *)address;
    uint32_t i;

    count = dumpByteSize/sizeof(uint32_t);

    while (count > 0)
    {
        for (i = 0; count > 0 && i < itemPerLine; count--, i++)
        {
            if (i == 0)
            {
                printf("0x%X:",address);
                address += itemPerLine * 4;
            }
            printf(" %08X", *pData);

            if ((i == itemPerLine - 1) || (count == 1))
            {
                printf("\n");
            }

            pData++;
        }
    }
}
