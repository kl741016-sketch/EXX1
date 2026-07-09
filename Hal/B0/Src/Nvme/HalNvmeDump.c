//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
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
#include "MemorySection.h"
#include "SysTypes.h"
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
#include "RegNvmeHwll.h"
#include "NvmeSramData.h"
#include "HalNvmeDatm.h"
#include "HalFwQueueMgr.h"
#include "HalNvmeFwia.h"
#include "HalNvmeHwll.h"
#include "HalNvmeDump.h"
#include "RegAxiMon.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define DUMP_MEM_U32(STR, ADDR, SIZE)                        \
    {                                                        \
        printf("%s", (STR));                                 \
        DebugDumpMemU32PerLine(printf, (ADDR), (SIZE), 4);   \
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
static void DumpQueueStatusTable(NvmePrintf_t printf);
static void DumpSsdTableInfo(NvmePrintf_t printf);
static void DumpAxiMonitor(NvmePrintf_t printf);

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
DRAM_CODE void HalNvme_DebugDump(NvmePrintf_t printf, uint32_t nvmeDumpFlag)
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
        if (HalNvme_HwllIsHTinitDone())
        {
            DumpHwllInfo(printf);
        }
        else
        {
            printf("\n##:: [HWLL] ::##\n");
            printf("HWLL is not initialized\n");
        }
    }

    if (nvmeDumpFlag & cDumpLces)
    {
        DumpLceSram(printf);
    }

    if (nvmeDumpFlag & cDumpPrpCam)
    {
        DumpPrpCam(printf);
    }

    if (nvmeDumpFlag & cDumpAxiMonitor)
    {
        DumpAxiMonitor(printf);
    }

    if (nvmeDumpFlag & cDumpQstatus)
    {
        printf("\n[CIABM]\n");
        for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        {
            printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.CIABM[idx]);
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
        
        printf("\n[CIRBM0]\n");
        for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
        {
            printf("IDX|%08X BITMAP|%08X\n", idx, rNvmeBitmap.CIRBM[idx]);
        }

    }

    if (nvmeDumpFlag & cDumpFwia)
    {
        Debug_Log(cLogMonitor, cLogAllLevels, ("\nFWIA:\n"));
        DumpNvmeFwiaInfo(printf);
    }

}

//-----------------------------------------------------------------------------
/**
    @brief Dumps NVMe HW IO CMD and IOSUPP information for target Command index.

    @param[in]  printf         stand for that the 'printf' function will be input as an input parameter
    @param[in]  cmdIndex       Command index

    @return     None
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalNvme_DebugDumpHwIoInfo(NvmePrintf_t printf, uint32_t cmdIndex)
{
    printf("[HW IO CMD]\n");
    printf("%3x: ", cmdIndex);
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwIoCmd[cmdIndex], sizeof(NvmeHwIoCmd_t)/2, sizeof(NvmeHwIoCmd_t)/ (2 * sizeof(uint32_t)));
    printf("     ");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwIoCmd[cmdIndex] + sizeof(NvmeHwIoCmd_t)/2, sizeof(NvmeHwIoCmd_t)/2, sizeof(NvmeHwIoCmd_t) / (2 * sizeof(uint32_t)));
    printf("[HW IO SUPP SRAM]\n");
    printf("%3x: CID: %x, NSID: %x MIN_TIME_TO_CQE: %x\n", cmdIndex, (uint32_t)rNvmeHwIoSupp[cmdIndex].b.CID, (uint32_t)rNvmeHwIoSupp[cmdIndex].b.NSID,rNvmeHwIoSupp[cmdIndex].b.MIN_TIME_TO_CQE);
}

DRAM_CODE void HalNvme_DebugDumpBsrm(NvmePrintf_t printf, uint32_t bsrmDumpFlag)
{
    if (bsrmDumpFlag & cDumpCiabm)
    {
        printf("\n[CIABM CNT]: %08X\n", rNvmeBsrm.bsrmCiabmCnt.all);
        printf("##:: [CIABM] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.CIABM, sizeof(rNvmeBitmap.CIABM), NVME_BITMAP_ENTRY_COUNT);
    }

    if (bsrmDumpFlag & cDumpCabm)
    {
        printf("\n[CABM GRP]: %08X\n", rNvmeBsrm.bsrmCabmGbm.all);
        printf("##:: [CABM0] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.CABM0, sizeof(rNvmeBitmap.CABM0), NVME_BITMAP_ENTRY_COUNT);
        printf("##:: [CABM1] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.CABM1, sizeof(rNvmeBitmap.CABM1), NVME_BITMAP_ENTRY_COUNT);
        printf("##:: [CABM1MSK] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.CABM1MSK, sizeof(rNvmeBitmap.CABM1MSK), NVME_BITMAP_ENTRY_COUNT);
    }

    if (bsrmDumpFlag & cDumpPrbm)
    {
        printf("\n[PRBM GRP]: %08X\n", rNvmeBsrm.bsrmPrbmGbm.all);
        printf("##:: [PRBMW0] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.PRBMW0, sizeof(rNvmeBitmap.PRBMW0), NVME_BITMAP_ENTRY_COUNT);
        printf("##:: [PRBMW1] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.PRBMW1, sizeof(rNvmeBitmap.PRBMW1), NVME_BITMAP_ENTRY_COUNT);
        printf("##:: [PRBMR0] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.PRBMR0, sizeof(rNvmeBitmap.PRBMR0), NVME_BITMAP_ENTRY_COUNT);
        printf("##:: [PRBMR1] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.PRBMR1, sizeof(rNvmeBitmap.PRBMR1), NVME_BITMAP_ENTRY_COUNT);
    }

    if (bsrmDumpFlag & cDumpRdrbm)
    {
        printf("\n[RDRBM GRP]: %08X\n", rNvmeBsrm.bsrmRdrbmGbm.all);
        printf("##:: [RDRBM0] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.RDRBM0, sizeof(rNvmeBitmap.RDRBM0), NVME_BITMAP_ENTRY_COUNT);
        printf("##:: [RDRBM1] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.RDRBM1, sizeof(rNvmeBitmap.RDRBM1), NVME_BITMAP_ENTRY_COUNT);
        printf("##:: [RDRBMMSK] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.RDRBMMSK, sizeof(rNvmeBitmap.RDRBMMSK), NVME_BITMAP_ENTRY_COUNT);
    }

    if (bsrmDumpFlag & cDumpDtdbm)
    {
        printf("\n[DTDBM GRP]: %08X\n", rNvmeBsrm.bsrmDtdbmGbm.all);
        printf("##:: [DTDBM] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.DTDBM, sizeof(rNvmeBitmap.DTDBM), NVME_BITMAP_ENTRY_COUNT);
    }

    if (bsrmDumpFlag & cDumpBadbm)
    {
        printf("\n[BADBM GRP]: %08X\n", rNvmeBsrm.bsrmBadbmGbm.all);
        printf("##:: [BADBM] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.BADBM, sizeof(rNvmeBitmap.BADBM), NVME_BITMAP_ENTRY_COUNT);
    }

    if (bsrmDumpFlag & cDumpCcbm)
    {
        printf("\n[CCBM GRP]: %08X\n", rNvmeBsrm.bsrmCcbmGbm.all);
        printf("##:: [CCBM] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.CCBM, sizeof(rNvmeBitmap.CCBM), NVME_BITMAP_ENTRY_COUNT);
    }

    if (bsrmDumpFlag & cDumpCirbm)
    {
        printf("\n[CIRBM GRP]: %08X\n", rNvmeBsrm.bsrmCirbmGbm.all);
        printf("##:: [CIRBM] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.CIRBM, sizeof(rNvmeBitmap.CIRBM), NVME_BITMAP_ENTRY_COUNT);
    }

    if (bsrmDumpFlag & cDumpAbbm)
    {
        printf("\n[ABBM GRP]: %08X\n", rNvmeBsrm.bsrmAbbmGbm.all);
        printf("##:: [ABBM] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.ABBM, sizeof(rNvmeBitmap.ABBM), NVME_BITMAP_ENTRY_COUNT);
    }

    if (bsrmDumpFlag & cDumpPibm)
    {
        printf("##:: [PIBM] ::##\n");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeBitmap.PIBM, sizeof(rNvmeBitmap.PIBM), NVME_BITMAP_ENTRY_COUNT);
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
DRAM_CODE void DumpNvmeRegisters(NvmePrintf_t printf)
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
    printf("\n##:: [STSM Reg DbgPktCtrlCurMainSt] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeStsm + STSM_DBG_PKT_CTRL_CUR_MAIN_ST_REG_OFFSET, sizeof(uint32_t), 4);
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
DRAM_CODE void DumpNvmeErrorCodes(NvmePrintf_t printf)
{
    uint32_t numberOfErrors;

    numberOfErrors = rNvmeCreg.cregErrFifoCnt.b.COUNTER;
    printf("CREG error fifo count %08x\n", numberOfErrors);
    for (uint32_t i = 0; i < numberOfErrors; i ++)
    {
        printf("CREG Error message %d: DW1 0x%08X DW0 0x%08X\n", i, rNvmeCreg.cregErrFifoDw[1], rNvmeCreg.cregErrFifoDw[0]);
    }

    printf("CMDF_CFG 0x%08X CMDF_ENG_STATUS 0x%08X\n",
           rNvmeCmdf.cmdfCfg.all, rNvmeCmdf.cmdfEngStatus.all);
    numberOfErrors = rNvmeCmdf.cmdfErrFifoCnt.b.COUNTER;
    printf("CMDF error fifo count %08X\n", numberOfErrors);
    for (uint32_t i = 0; i < numberOfErrors; i ++)
    {
        printf("CMDF Error message %d: DW1 0x%08x DW0 0x%08x\n",
             i, rNvmeCmdf.cmdfErrFifoDw[1], rNvmeCmdf.cmdfErrFifoDw[0]);
    }

    numberOfErrors = rNvmeDatm.dataManagerErrorInformation.b.ERROR_CNT;
    printf("DATM error fifo count %08x\n", numberOfErrors);
    for (uint32_t i = 0; i < numberOfErrors; i ++)
    {
        printf("DATM Error message %d: MSG2 0x%08x MSG1 0x%08x\n",
            i, rNvmeDatm.dataManagerErrorMessage2ndDw, rNvmeDatm.dataManagerErrorMessage1stDw);
    }

    numberOfErrors = rNvmePktm.pktmErrFifoCnt.b.COUNTER;
    printf("PKTM error fifo count %08x\n", numberOfErrors);
    for (uint32_t i = 0; i < numberOfErrors; i ++)
    {
        printf("PKTM Error message %d: DW1 0x%08X DW0 0x%08X\n", i, rNvmePktm.pktmErrFifoDw[1], rNvmePktm.pktmErrFifoDw[0]);
    }

    numberOfErrors = rNvmeQarb.qarbErrFifoCnt.b.COUNTER;
    printf("QARB error fifo count %08x\n", numberOfErrors);
    for (uint32_t i = 0; i < numberOfErrors; i ++)
    {
        printf("QARB Error message %d: DW1 0x%08X DW0 0x%08X\n", i, rNvmeQarb.qarbErrFifoDw[1], rNvmeQarb.qarbErrFifoDw[0]);
    }

    numberOfErrors = rNvmeFwscqe.errFifoCnt.b.COUNTER;
    printf("FWIA error fifo count %08x\n", numberOfErrors);
    for (uint32_t i = 0; i < numberOfErrors; i ++)
    {
        printf("FWIA Error message %d: DW1 0x%08X DW0 0x%08X\n", i, rNvmeFwscqe.errFifoDw[1], rNvmeFwscqe.errFifoDw[0]);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump SRAM Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void DumpNvmeSram(NvmePrintf_t printf)
{
    DumpHwIoCmd(printf);
    DumpHwIoSupp(printf);

    printf("##:: [NVMe HW Admin CMD SRAM] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwAdmCmd, sizeof(NvmeHwAdmCmd_t) * NUMBER_OF_HW_ADMIN_CMD, sizeof(NvmeHwAdmCmd_t)/4);
    printf("##:: [NVMe HW HMBC CMD SRAM] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwHmbmCmd, sizeof(NvmeHwHmbCmd_t) * 4, sizeof(NvmeHwHmbCmd_t)/4);

    HalNvme_DebugDumpBsrm(printf, 0xFFFF);
}

//-----------------------------------------------------------------------------
/**
    @brief Dump NVMe Controller Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void DumpNvmeController(NvmePrintf_t printf)
{
    uint32_t i = 0;
    uint32_t controllerAddr = 0;
    printf("\n[NVMe Controller Memory]\n");
    printf("\n##:: [NVMe Controller Reg] ::##\n");
    for (i = 0; i < NUMBER_OF_HW_FUNC; i++)
    {
        controllerAddr = (uint32_t)&rNvmeController.controller[i];
        printf("FID %2x: ", i);
        DebugDumpMemU32PerLine(printf, controllerAddr, sizeof(NvmeController_t) / 4, sizeof(NvmeController_t) / (4 * sizeof(uint32_t)));
        printf("        ");
        DebugDumpMemU32PerLine(printf, controllerAddr + sizeof(NvmeController_t) / 4, sizeof(NvmeController_t) / 4, sizeof(NvmeController_t) / (4 * sizeof(uint32_t)));
        printf("        ");
        DebugDumpMemU32PerLine(printf, controllerAddr + sizeof(NvmeController_t) / 2, sizeof(NvmeController_t) / 4, sizeof(NvmeController_t) / (4 * sizeof(uint32_t)));
        printf("        ");
        DebugDumpMemU32PerLine(printf, controllerAddr + sizeof(NvmeController_t) *3 / 4, sizeof(NvmeController_t) / 4, sizeof(NvmeController_t) / (4 * sizeof(uint32_t)));
    }

    printf("\n##:: [NVMe queueStatus] ::##\n");
    printf("QID  SQ_TailPtr  SQ_HeadPtr  cqId  Size\n");
    for (i = 0; i < NUMBER_OF_HW_QUEUE; i++)
    {
        printf("%3x  %4x        %4x        %4x  %4x\n", i, rNvmeController.queueStatus[i].sq.b.tailDbPtr, rNvmeController.queueStatus[i].sq.b.headPtr,
               rNvmeController.queueStatus[i].sq.b.cqId, rNvmeController.queueStatus[i].sq.b.size);
    }
    printf("QID  CQ_TailPtr  CQ_HeadPtr  cqId  Size\n");
    for (i = 0; i < NUMBER_OF_HW_QUEUE; i++)
    {
        printf("%3x  %4x        %4x        %4x  %4x\n", i, rNvmeController.queueStatus[i].cq.b.tailPtr, rNvmeController.queueStatus[i].cq.b.headDbPtr,
               rNvmeController.queueStatus[i].cq.b.vector, rNvmeController.queueStatus[i].cq.b.size);
    }

    printf("\n##:: [NVMe msix] ::##\n");
    printf("IV   MsgAddr              MsgData     MaskBit\n");
    for (i = 0; i < NUMBER_OF_HW_QUEUE; i++)
    {
        printf("%3x  %x %x    %x    %1x\n", i, (uint32_t)(rNvmeController.msix[i].messageAddr >> 32), (uint32_t)rNvmeController.msix[i].messageAddr,
               (uint32_t)rNvmeController.msix[i].messageData, (uint32_t)rNvmeController.msix[i].maskBit);
    }

    printf("\n##:: [NVMe cmdPrp] ::##\n");
    printf("QID  SqPrp                CqPrpt\n");
    for (i = 0; i < NUMBER_OF_HW_QUEUE; i++)
    {
        printf("%3x  %x %x    %x %x\n", i, (uint32_t)(rNvmeController.cmdPrp[i].sqPrp >> 32), (uint32_t)(rNvmeController.cmdPrp[i].sqPrp),
               (uint32_t)(rNvmeController.cmdPrp[i].cqPrp >> 32), (uint32_t)rNvmeController.cmdPrp[i].cqPrp);
    }

    printf("\n##:: [NVMe currentPrp] ::##\n");
    printf("QID  SqPrp                CqPrpt\n");
    for (i = 0; i < NUMBER_OF_HW_QUEUE; i++)
    {
        printf("%3x  %x %x    %x %x\n", i, (uint32_t)(rNvmeController.currentPrp[i].sqPrp >> 32), (uint32_t)rNvmeController.currentPrp[i].sqPrp,
               (uint32_t)(rNvmeController.currentPrp[i].cqPrp >> 32), (uint32_t)rNvmeController.currentPrp[i].cqPrp);
    }

    printf("\n##:: [NVMe nextPrp] ::##\n");
    for (i = 0; i < NUMBER_OF_HW_QUEUE; i++)
    {
        printf("QID %3x: ", i);
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.nextPrp[i], sizeof(uint64_t), sizeof(uint64_t) / sizeof(uint32_t));
    }

    printf("\n##:: [NVMe fidMapping] ::##\n");
    printf("FID  VFN   PFN   PID  EV  VFV  MinDU  MaxDU  CurDU  THEN\n");
    for (i = 0; i < NUMBER_OF_HW_FUNC; i++)
    {
        printf("%3x  %4x   %4x   %1x  %1x  %1x  %4x  %4x  %4x  %1x\n", i, (uint32_t)rNvmeController.fidMapping[i].VFN, (uint32_t)rNvmeController.fidMapping[i].PFN, (uint32_t)rNvmeController.fidMapping[i].PID,
               (uint32_t)rNvmeController.fidMapping[i].EV, (uint32_t)rNvmeController.fidMapping[i].VFV, (uint32_t)rNvmeController.fidMapping[i].MinDU, (uint32_t)rNvmeController.fidMapping[i].MaxDU,
               (uint32_t)rNvmeController.fidMapping[i].CurDU, (uint32_t)rNvmeController.fidMapping[i].THEN);
    }

    printf("\n##:: [NVMe hmbCntCnfg] ::##\n");
    printf("FID  HSIZE        HMBBA        HMDLEC       HMDLBA\n");
    for (i = 0; i < NUMBER_OF_HW_FUNC; i++)
    {
        printf("%3x  %x     %x     %x     %x\n", i, (uint32_t)rNvmeController.hmbCntCnfg[i].HSIZE, (uint32_t)rNvmeController.hmbCntCnfg[i].HMBBA,
               (uint32_t)rNvmeController.hmbCntCnfg[i].HMDLEC, (uint32_t)rNvmeController.hmbCntCnfg[i].HMDLBA);
    }

    printf("\n##:: [NVMe namespaceInfo] ::##\n");
    printf("NSID  BLBA              NSZE               NSPreset    MDTS   WP  EN  Owner\n");
    for (i = 0; i < NUMBER_OF_HW_NS; i++)
    {
        printf("%3x   %x %x  %x %x  %x    %4x   %1x   %1x   %x %x\n", (i + 1), (uint32_t)(rNvmeController.namespaceInfo[i].BLBA >> 32), (uint32_t)rNvmeController.namespaceInfo[i].BLBA,
               (uint32_t)(rNvmeController.namespaceInfo[i].NSZE >> 32), (uint32_t)rNvmeController.namespaceInfo[i].NSZE, (uint32_t)rNvmeController.namespaceInfo[i].NSPreset, (uint32_t)rNvmeController.namespaceInfo[i].MDTS,
               (uint32_t)rNvmeController.namespaceInfo[i].WP, (uint32_t)rNvmeController.namespaceInfo[i].EN, (uint32_t)(rNvmeController.namespaceInfo[i].Owner >> 32), (uint32_t)rNvmeController.namespaceInfo[i].Owner);
    }

    printf("\n##:: [NVMe ldtTable] ::##\n");
    for (i = 0; i < NUMBER_OF_HW_QUEUE; i++)
    {
        printf("QID %3x: ", i);
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.ldtTable[i], sizeof(uint64_t), sizeof(uint64_t) / sizeof(uint32_t));
    }

    printf("\n##:: [NVMe msixPba] ::##\n");
    for (i = 0; i < NUMBER_OF_HW_QUEUE; i++)
    {
        printf("QID %3x: ", i);
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeController.msixPba[i], sizeof(uint64_t), sizeof(uint64_t) / sizeof(uint32_t));
    }

    printf("\n##:: [NVMe queueReg] ::##\n");
    printf("QID  SQ_QC  CT  Priority  Init  PV  Error\n");
    for (i = 0; i < NUMBER_OF_HW_QUEUE; i++)
    {
        printf("%3x  %1x      %1x   %1x         %1x     %1x   %1x\n", i, rNvmeController.queueReg[i].sq.b.QC, rNvmeController.queueReg[i].sq.b.CT, rNvmeController.queueReg[i].sq.b.Priority,
               rNvmeController.queueReg[i].sq.b.Init, rNvmeController.queueReg[i].sq.b.PV, rNvmeController.queueReg[i].sq.b.Error);
    }
    printf("QID  CQ_QC  CT  IE  NPV  Init  PV  PH  Error\n");
    for (i = 0; i < NUMBER_OF_HW_QUEUE; i++)
    {
        printf("%3x  %1x      %1x   %1x   %1x    %1x     %1x   %1x   %1x\n", i, rNvmeController.queueReg[i].cq.b.QC, rNvmeController.queueReg[i].cq.b.CT, rNvmeController.queueReg[i].cq.b.IE,
               rNvmeController.queueReg[i].cq.b.NPV, rNvmeController.queueReg[i].cq.b.Init, rNvmeController.queueReg[i].cq.b.PV, rNvmeController.queueReg[i].cq.b.PH, rNvmeController.queueReg[i].cq.b.Error);
    }

    printf("\n##:: [NVMe qCam] ::##\n");
    printf("QID  FQID  FID  V\n");
    for (i = 0; i < NUMBER_OF_HW_QUEUE; i++)
    {
        printf("%3x  %2x    %2x   %1x\n", i, (uint32_t)rNvmeController.qCam[i].FQID, (uint32_t)rNvmeController.qCam[i].FID, (uint32_t)rNvmeController.qCam[i].V);
    }

    printf("\n##:: [NVMe ivCam] :##\n");
    printf("IV CAM  HIVID  DFID  IVV\n");
    for (i = 0; i < NUMBER_OF_HW_QUEUE; i++)
    {
        printf("%3x     %3x    %2x    %1x\n", i, (uint32_t)rNvmeController.ivCam[i].HIVID, (uint32_t)rNvmeController.ivCam[i].DFID, (uint32_t)rNvmeController.ivCam[i].IVV);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump Monitor Signals to debug each block in detail.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DumpMonitorSignalInfo(NvmePrintf_t printf)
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
            rNvmeCent.centMonSel.all = 0x0;
            printf("CREG_MON_SEL %08x CENT_MON_SEL %08x CENT_MON_DATA %08x %08x %08x %08x\n",
                   rNvmeCreg.cregMonSel.all, rNvmeCent.centMonSel.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        printf("\n- STSM Module\n");
        for (i = 0; i <= 12; i++)  //STSM monitor set 0-12
        {
            rNvmeStsm.monitorSignaSelect.all = i;
            rNvmeCent.centMonSel.all = 0x55555555;
            printf("STSM_MON_SEL %08x CENT_MON_SEL %08x CENT_MON_DATA %08x %08x %08x %08x\n",
                   rNvmeStsm.monitorSignaSelect.all, rNvmeCent.centMonSel.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        printf("\n- CSRM Module\n");
        for (i = 0; i <= 3; i++)  //CSRM monitor set 0-3
        {
            rNvmeCsrm.csrmMonSel.all = i;
            rNvmeCent.centMonSel.all = 0x11111111;
            printf("CSRM_MON_SEL %08x CENT_MON_SEL %08x CENT_MON_DATA %08x %08x %08x %08x\n",
                   rNvmeCsrm.csrmMonSel.all, rNvmeCent.centMonSel.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        printf("\n- BSRM module\n");
        for (i = 0; i <= 1; i++)  // BSRM monitor set 0-1
        {
            rNvmeBsrm.bsrmMonSel.all = i;
            rNvmeCent.centMonSel.all = 0x22222222;
            printf("BSRM_MON_SEL %08x CENT_MON_SEL %08x CENT_MON_DATA %08x %08x %08x %08x\n",
                   rNvmeBsrm.bsrmMonSel.all, rNvmeCent.centMonSel.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        printf("\n- QARB Module\n");
        for (i = 0; i <= 107; i++)  // QARB monitor set 0-107 */
        {
            rNvmeQarb.qarbMonSel.all = i;
            rNvmeCent.centMonSel.all = 0x33333333;
            printf("QARB_MON_SEL %08x CENT_MON_SEL %08x CENT_MON_DATA %08x %08x %08x %08x\n",
                   rNvmeQarb.qarbMonSel.all, rNvmeCent.centMonSel.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        printf("\n- CMDF Module\n");
        for (i = 0; i <= 6; i++) // CMDF monitor set 0-6
        {
            rNvmeCmdf.cmdfMonSel.all = i;
            rNvmeCent.centMonSel.all = 0x44444444;
            printf("CMDF_MON_SEL %08x CENT_MON_SEL %08x CENT_MON_DATA %08x %08x %08x %08x\n",
                   rNvmeCmdf.cmdfMonSel.all, rNvmeCent.centMonSel.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        /// Status Manager Signals not available yet
        /// PCIe Packet Manager Module not available yet
        /// DATMSTATEMONSEL=7, Print out "PRP slot available count
        printf("\n- DATM Module\n");
        for (i = 0; i <= 0x1FF; i++)
        {
            rNvmeDatm.datmMonSel0.all = i;
            rNvmeCent.centMonSel.all = 0x66666666;
            printf("DATM_MON_SEL %08x CENT_MON_SEL %08x CENT_MON_DATA %08x %08x %08x %08x\n",
                   rNvmeDatm.datmMonSel0.all, rNvmeCent.centMonSel.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        //HW Linked List Signals not available yet
        printf("\n- HWLL Module\n");
        for (i = 0; i <= 2; i++) // CMDF monitor set 0-6
        {
            rNvmeHwll.hwllMonSel.all = i;
            rNvmeCent.centMonSel.all = 0x77777777;
            printf("HWLL_MON_SEL %08x CENT_MON_SEL %08x CENT_MON_DATA %08x %08x %08x %08x\n",
                   rNvmeHwll.hwllMonSel.all, rNvmeCent.centMonSel.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
        }
        //rNvmePktm.pktmAxiMonitorControl.all   [5:0] 0~56; [11:6] 0~56; [17:12] 0~56; [23:18] 0~56
        printf("\n- PKTM Module\n");
        for (i = 0; i <= 101; i++) // PKTM monitor
        {
            rNvmePktm.pktmAxiMonitorControlSel = (i | ((i + 1) << 6) | ((i + 2) << 12) | ((i + 3) << 18));
            rNvmeCent.centMonSel.all = 0x88888888;
            printf("PKTM_AXI_MON_CTL %08x MON_CTL %03x CENT_MON_SEL %08x CENT_MON_DATA %08x %08x %08x %08x\n",
                   rNvmePktm.pktmAxiMonitorControlSel, i, rNvmeCent.centMonSel.all, rNvmeCent.centMonData[0], rNvmeCent.centMonData[1], rNvmeCent.centMonData[2], rNvmeCent.centMonData[3]);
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
DRAM_CODE static void DumpNvmeFwiaInfo(NvmePrintf_t printf)
{
    printf("\n##:: [FWIA Regs] ::##\n");
    // DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeFwscqe, sizeof(rNvmeFwscqe), 4);

    printf("\n##:: [FWIA Queue Info] ::##\n");
    DumpNvmeFwiaSqCqInfo(printf);
    // DumpFwiaStandaloneQueueInfo(printf);
}

//-----------------------------------------------------------------------------
/**
    @brief Dump FWIA SQ/CQ pair Info.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DumpNvmeFwiaSqCqInfo(NvmePrintf_t printf)
{
    uint32_t ppSqEnable = rNvmeFwscqe.sqCfg.b.ENABLEPOINTERPOSTING;
    uint32_t ppCqEnable = rNvmeFwscqe.cqCfg.b.ENABLEPOINTERPOSTING;

    for (uint32_t queueId = 0; queueId < NVME_MAX_NUM_OF_SQ_CQ_PAIR; queueId++)
    {
        if ((queueId < 6) || ((rNvmeFwscqe.sqControl[queueId].b.EN) && (rNvmeFwscqe.cqControl[queueId].b.EN)))
        {
            volatile HalFwQueueMgr_t* fwiaCq = (ppCqEnable) ? (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.cqLsbBaseAddress[queueId] - sizeof(HalFwQueueMgr_t) + POINTER_POSTING_OFFSET)
                                                            : (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.cqLsbBaseAddress[queueId] - sizeof(HalFwQueueMgr_t));
            volatile HalFwQueueMgr_t* fwiaSq = (ppSqEnable) ? (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.sqLsbBaseAddress[queueId] - sizeof(HalFwQueueMgr_t) + POINTER_POSTING_OFFSET)
                                                            : (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.sqLsbBaseAddress[queueId] - sizeof(HalFwQueueMgr_t));

            printf("\n----:: [SQ/CQ Pair %d] ::----\n", queueId);
            printf("[Dump FWIA FwSQ] addr 0x%x size 0x%x\n", (uint32_t)fwiaSq, fwiaSq->sq.queueSize);
            printf("[PTR] SQ hwWrPtr.pHwWr|%x.%x fwWrPtr|%x\n", fwiaSq->sq.hwWrPtr, *fwiaSq->sq.pHwWrPtr, fwiaSq->sq.fwWrPtr);
            // printf("Queue Header:\n");
            // DebugDumpMemU32PerLine(printf, (uint32_t)fwiaSq, sizeof(HalFwQueueMgr_t), sizeof(HalFwQueueMgr_t) / sizeof(uint32_t));
            // printf("Queue Info:\n");
            // DebugDumpMemU32PerLine(printf, ((uint32_t)fwiaSq + sizeof(HalFwQueueMgr_t)), (fwiaSq->sq.queueSize * 4), sizeof(NvmeFwiaSqCsrmEntry_t) / sizeof(uint32_t));

            printf("[Dump FWIA FwCQ] addr 0x%x size 0x%x\n", (uint32_t)fwiaCq, fwiaCq->cq.queueSize);
            printf("[PTR] CQ hwRdPtr.pHwRd|%x.%x fwRdPtr|%x\n", fwiaCq->cq.hwRdPtr, *fwiaCq->cq.pHwRdPtr, fwiaCq->cq.fwRdPtr);

            // printf("Queue Header:\n");
            // DebugDumpMemU32PerLine(printf, (uint32_t)fwiaCq, sizeof(HalFwQueueMgr_t), sizeof(HalFwQueueMgr_t) / sizeof(uint32_t));
            // printf("Queue Info:\n");
            // DebugDumpMemU32PerLine(printf, ((uint32_t)fwiaCq + sizeof(HalFwQueueMgr_t)), (fwiaCq->cq.queueSize * 4), 3);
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
DRAM_CODE static void DumpFwiaStandaloneQueueInfo(NvmePrintf_t printf)
{
    uint32_t ppEnableAdmin = rNvmeFwscqe.fwAcmdBufCfg.b.ENABLEPOINTERPOSTING;
    uint32_t ppEnableIo = rNvmeFwscqe.fwIocmdBufCfg.b.ENABLEPOINTERPOSTING;

    volatile HalFwQueueMgr_t* fwiaStandaloneAcmdCq = (ppEnableAdmin) ? (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.fwAcmdBufLsbBaseAddress - sizeof(HalFwQueueMgr_t) + POINTER_POSTING_OFFSET)
                                                                     : (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.fwAcmdBufLsbBaseAddress - sizeof(HalFwQueueMgr_t));
    volatile HalFwQueueMgr_t* fwiaStandaloneIoCmdCq = (ppEnableIo) ? (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.fwIocmdBufLsbBaseAddress - sizeof(HalFwQueueMgr_t) + POINTER_POSTING_OFFSET)
                                                                   : (volatile HalFwQueueMgr_t*)(rNvmeFwscqe.fwIocmdBufLsbBaseAddress - sizeof(HalFwQueueMgr_t));

    printf("\n----:: [StandAlone Queue] ::----\n");
    printf("[Dump FWIA StandAlone Admin Queue] addr 0x%x size 0x%x\n", (uint32_t)fwiaStandaloneAcmdCq, fwiaStandaloneAcmdCq->cq.queueSize);
    printf("Queue Header:\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)fwiaStandaloneAcmdCq, sizeof(HalFwQueueMgr_t), sizeof(HalFwQueueMgr_t) / sizeof(uint32_t));
    printf("Queue Info:\n");
    DebugDumpMemU32PerLine(printf, ((uint32_t)fwiaStandaloneAcmdCq + sizeof(HalFwQueueMgr_t)), (fwiaStandaloneAcmdCq->cq.queueSize * 4), sizeof(NvmeFwAdmCmd_t) / sizeof(uint32_t));

    printf("[Dump FWIA StandAlone IO Queue] addr 0x%x size 0x%x\n", (uint32_t)fwiaStandaloneIoCmdCq, fwiaStandaloneIoCmdCq->cq.queueSize);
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
DRAM_CODE static void DumpHwIoCmd(NvmePrintf_t printf)
{
    int i;

    printf("\n##:: [HW IO CMD SRAM] ::##\n");
    for (i = 0; i < NUMBER_OF_HW_IO_CMD; i++)
    {
        printf("%3x: ", i);
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwIoCmd[i], sizeof(NvmeHwIoCmd_t)/2, sizeof(NvmeHwIoCmd_t)/ (2 * sizeof(uint32_t)));
        printf("     ");
        DebugDumpMemU32PerLine(printf, (uint32_t)&rNvmeHwIoCmd[i] + sizeof(NvmeHwIoCmd_t)/2, sizeof(NvmeHwIoCmd_t)/2, sizeof(NvmeHwIoCmd_t) / (2 * sizeof(uint32_t)));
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
DRAM_CODE static void DumpHwIoSupp(NvmePrintf_t printf)
{
    int i = 0;

    printf("\n##:: [HW IO SUPP SRAM] ::##\n");
    for (i = 0; i < NUMBER_OF_HW_IO_CMD; i++)
    {
        printf("%3x: CID: %x, NSID: %x MIN_TIME_TO_CQE: %x\n", i, (uint32_t)rNvmeHwIoSupp[i].b.CID, (uint32_t)rNvmeHwIoSupp[i].b.NSID,rNvmeHwIoSupp[i].b.MIN_TIME_TO_CQE);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump HWLL Info.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DumpHwllInfo(NvmePrintf_t printf)
{
    uint32_t i = 0;
    uint32_t numberOfErrors = 0;

    printf("\n##:: [HWLL] ::##\n");

    printf("\n- HWLL HT Table -\n");
    for (i = 0; i < HWLL_HT_TABLE_COUNT; i++)
    {
        printf("[Command index] : %x, [HT] : %x\n", i, rNvmeHwllSram.hwllHtTable[i]);
    }

    printf("\n- HWLL Link Array\n");
    printf("    Cmd_index  Au_Index  Next_Pointer  ZL  Valid\n");
    for (i = 0; i < HWLL_LINK_ARRAY_COUNT; i++)
    {
        printf("%2x  %4x       %4x      %3x           %1x   %1x\n",
              i, rNvmeHwllSram.hwllLinkArray[i].b.CMD_INDEX, rNvmeHwllSram.hwllLinkArray[i].b.AU_INDEX,
              rNvmeHwllSram.hwllLinkArray[i].b.NEXT_PTR, rNvmeHwllSram.hwllLinkArray[i].b.ZL, rNvmeHwllSram.hwllLinkArray[i].b.VALID);
    }

    printf("\n- HWLL Error Info\n");
    numberOfErrors = rNvmeHwll.hwllErrFifoCtrl.b.ERR_FIFO_CNT;
    printf("HWLL error fifo count %08x\n", numberOfErrors);
    for (uint32_t i = 0; i < numberOfErrors; i ++)
    {
        printf("HWLL Error message %d: DW1 0x%08X DW0 0x%08X\n", i, rNvmeHwll.hwllErrFifoDw[1], rNvmeHwll.hwllErrFifoDw[0]);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump LCE SRAM.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DumpLceSram(NvmePrintf_t printf)
{
    printf("\n##:: [LCE SRAM] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)LCE_SRAM_ADDR, 0x1000, 4);
}

//-----------------------------------------------------------------------------
/**
    @brief Dump Prp Cam.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DumpPrpCam(NvmePrintf_t printf)
{
    uint32_t i = 0;
    volatile PrpCamSelect_t* prpCamSelect = (volatile PrpCamSelect_t*)(PRP_CAM_SELECT_ADDR);  //PRP CAM select address is 0x150111D0
    volatile PrpCamInfo_t* prpCamInfo = (volatile PrpCamInfo_t*)(PRP_CAM_INFO_ADDR);        //PRP CAM info address is 0x150111D4

    printf("\n ##:: [normal and urgent PRP CAM] ::##\n");

    prpCamSelect->b.camSelect = 0;                 // 0: normal and urgent CAM
    printf("Cmd_index  Au_Index  Valid\n");
    for(i = 0; i < NORMAL_URGENT_CAM_NUM; i++)
    {
        prpCamSelect->b.camAddr = i;
        printf("%3x        %3x       %1x\n", prpCamInfo->b.cmdId, prpCamInfo->b.auId, prpCamInfo->b.valid);
    }

    printf("\n ##:: [large and single CAM] ::##\n");
    printf("Cmd_index  Au_Index  Valid\n");
    prpCamSelect->b.camSelect = 1;                // 1: large and single CAM
    for(i = 0; i < LARGE_URGENT_CAM_NUM; i++)
    {
        prpCamSelect->b.camAddr = i;
        printf("%3x        %3x       %1x\n", prpCamInfo->b.cmdId, prpCamInfo->b.auId, prpCamInfo->b.valid);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump Axi Monitor Info.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DumpAxiMonitor(NvmePrintf_t printf)
{
    printf("\n##:: [Axi Monitor register] ::##\n");
    DebugDumpMemU32PerLine(printf, (uint32_t)&rAxiMon, sizeof(rAxiMon), 4);

    printf("\n##:: [Axi Monitor Extend Dump] ::##\n");
    for (uint32_t i = 0; i < 0x10; i = i + 1)
    {
        rAxiMon.rsvd80[0] = i;
        DebugDumpMemU32PerLine(printf, (uint32_t)(rAxiMon.rsvd80), 4, 4);
        DebugDumpMemU32PerLine(printf, (uint32_t)(rAxiMon.rsvd88), 4, 4);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump Queue Status Table by fid and qid

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DumpQueueStatusTableByFidAndQid(NvmePrintf_t printf, uint32_t fid, uint32_t qid)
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
DRAM_CODE static void DumpQueueStatusTable(NvmePrintf_t printf)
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
DRAM_CODE static void DumpSsdTableInfo(NvmePrintf_t printf)
{
    uint32_t readSsdBase = rNvmeDatm.readCmdSsdBaseAddress;
    uint32_t readSsdCnt = rNvmeDatm.ssdListMaximumEntryCount.b.RD_SSD_MAX_CNT;
    uint32_t writeSsdBase = rNvmeDatm.writeCmdSsdBaseAddress;
    uint32_t writeSsdCnt = rNvmeDatm.ssdListMaximumEntryCount.b.WR_SSD_MAX_CNT;
    uint32_t leftShift = 0;

    if (rNvmeDatm.dataManagerConfigRegister3.b.BUF_ADDR_MODE == cNvmeAddrDwordMode)
    {
        readSsdBase <<= 2;
        writeSsdBase <<= 2;
        leftShift = 2;
    }
    printf("\n##:: [SSD] ::##\n");

    printf("\n- Read Command SSD Table\n");
    DebugDumpMemU32PerLine(printf, readSsdBase, readSsdCnt * sizeof(NvmeSsd_t), sizeof(NvmeSsd_t)/4);
    // printf("\n- Read Command Data Buffer per SSD\n");
    // for (uint32_t i = 0; i < readSsdCnt; i++)
    // {
    //     NvmeSsd_t* pSsd = (NvmeSsd_t*)readSsdBase + i;
    //     printf("SSD[%d]\n", i);
    //     DebugDumpMemU32PerLine(printf, (pSsd->SUBSEG_STARTADDR0 << 2), 64, 4);
    //     printf("...\n");
    //     DebugDumpMemU32PerLine(printf, (pSsd->SUBSEG_ENDADDR0 << 2) - 32, 32, 4);
    // }

    printf("\n- Write Command SSD Table\n");
    DebugDumpMemU32PerLine(printf, writeSsdBase, writeSsdCnt * sizeof(NvmeSsd_t), sizeof(NvmeSsd_t)/4);
    // printf("\n- Read Command Data Buffer per SSD\n");
    // for (uint32_t i = 0; i < writeSsdCnt; i++)
    // {
    //     NvmeSsd_t* pSsd = (NvmeSsd_t*)writeSsdBase + i;
    //     printf("SSD[%d]\n", i);
    //     DebugDumpMemU32PerLine(printf, (pSsd->SUBSEG_STARTADDR0 << 2), 64, 4);
    //     printf("...\n");
    //     DebugDumpMemU32PerLine(printf, (pSsd->SUBSEG_ENDADDR0 << 2) - 32, 32, 4);
    // }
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
DRAM_CODE void DebugDumpMemU32PerLine(NvmePrintf_t printf, uint32_t address, uint32_t dumpByteSize, uint32_t itemPerLine)
{
    uint32_t count = 0;         //number of data to print(Dword)
    uint32_t* pData = (uint32_t *)address;
    uint32_t i;

    count = dumpByteSize/sizeof(uint32_t);

    while(count > 0)
    {
        for (i = 0; count > 0 && i < itemPerLine; count--, i++)
        {
            if(i == 0)
            {
                printf("0x%x:",address);
                address += itemPerLine * 4;
            }
            printf(" %08x", *pData);

            if ((i == itemPerLine - 1) || (count == 1))
            {
                printf("\n");
            }

            pData++;
        }
    }
}
