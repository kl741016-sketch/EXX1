/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

//=============================================================================
//
//! @file
//! @brief debug dump record code
//!
//=============================================================================
/***********************************************************************************
*                                                                                  *
* Include files                                                        *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "Debug.h"
#include "MemIo.h"
#include "FirmwareConfig.h"
#include "SharedVarsSoc.h"
#include "MrvlGen.h"
#include "MemoryMapShared.h"
#include "DebugDumpRecord.h"
#include "RegPcie.h"
#include "RegI2cPort0Interface.h"
#include "RegI2cPort1Interface.h"
#include "HalSflash.h"
#include "SerialFlash.h"
#include "Telemetry.h"
#include "HalPae.h"
#include "HalClock.h"
#include "RegDfi.h"
#include "RegUmctl2.h"
#include "HalClock.h"
#include "TraceLogWindow.h"

#if (_CLUSTER_ != CLUSTER_ID2)
#include "HalIrqGic.h"
#include "MemoryMapR8.h"
#else
#include "MemoryMapM7.h"
#endif

#if (LOADER == DISABLE)
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    #include "LutMain.h"
    #include "LutProcessorIpc.h"
    #include "LutMsg.h"
    #include "LutDbg.h"
    #include "LutMsgProc.h"
    #include "Fio.h"
    #include "HalNvmeController.h"
    #include "FtlSpor.h"
    #include "SsLog.h"
    #include "Gc.h"
#elif ((_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN))
    #include "DataProcessorIpc.h"
    #include "DataMsg.h"
    #include "DataMsgProc.h"
    #include "Fio.h"
#elif (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
    #include "ProtocolProcessorIpc.h"
    #include "HostProtocol.h"
    #include "Host.h"
    #include "HalDram.h"
    #include "SysInfo.h"
#elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    #include "BufferProcessorIpc.h"
    #include "BufferMsg.h"
    #include "Fio.h"
    #include "BufferMain.h"
    #include "PlacementCtrl.h"
    #include "reclainUnitManager.h"
    #include "P2L.h"
    #include "Gc.h"
#elif (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
    #include "AdminProcessorIpc.h"
    #include "NvmeCmds.h"
#elif (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
    #include "ExtraProcessorIpc.h"
    #include "PcieVdm.h"
    #include "MctpPktList.h"
    #include "NvmeMi.h"
    #include "SysInfo.h"
#else
    #include "MediaIpc.h"
    #include "FclFio.h"
    #include "ReadRetry.h"
#endif
#endif

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
DRAM_DATA char FailureFactorTbl[MAIN_ERROR_CNT][MINIDUMP_REASON_LENGTH] =
{
    "MAIN_STOP_HW_ERROR",              "MAIN_STOP_PANIC",                   "MAIN_STOP_EXCEPTION",
    "MAIN_STOP_MEMORYERROR",           "MAIN_STOP_DOUBLE_MEMORY_ERROR",     "MAIN_STOP_ROOTINFO_READ_ERROR",
    "MAIN_STOP_ROOTINFO_WRITE_ERROR",  "MAIN_STOP_PLP_BACKUP_FAILED",       "MAIN_STOP_TOC_READ_ERROR",
    "MAIN_STOP_NSID_LBA_READ_ERROR",   "MAIN_STOP_PLP_USERDATA",            "MAIN_STOP_SYSDATA_READ_ERROR",
    "MAIN_ERROR_FREE_BLOCK_EXHAUSTED", "MAIN_STOP_OVERPROVISION_EXHAUSTED", "MAIN_STOP_ENTER_ADMIN_MOD",
    "MAIN_STOP_LASTLOG_REBUILD_ERROR", "MAIN_STOP_PLP_CAP_FAILED",          "MAIN_STOP_SPOR_INIT_FAILED",
    "MAIN_STOP_SPOR_FTL_REBUILD_FAILED", "MAIN_STOP_POR_REBUILD_ERROR"
};

#if (_CLUSTER_ == _BE_CLUSTER_) && (_CORE_ != 2)
extern Fcl_t                    gFcl;
extern RRInfo_t*             pRRInfo;
extern FioJob_t*           pRRJobBuf;
extern FioRRData_t*       pRRDataBuf;
#if (RR_VTH_TRACK==TRUE)
extern VTInfo_t*             gVTInfo;
#endif
#if (NPD_FEATURE_ENABLE)
extern NpdScInfo_t        gNpdScInfo;
extern NpdRbInfo_t        gNpdRbInfo;
extern uint32_t       smNpdRcTblInfo;
extern uint32_t      smNpdWeakBlkBmp;
extern uint32_t smNpdRbPendingBlkBmp;
#endif
#endif
/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
#if (LOADER  == DISABLE)
void DebugDumpRecord_FillPoolInfo       (void);
void DebugDumpRecord_FillIpcSqCqMgr     (void);
#endif
#if (_CLUSTER_ != CLUSTER_ID2)
void DebugDumpRecord_FillHWReg          (uint8_t type);
void DebugDumpRecord_FillR8RegC0        (uint8_t *pBufferAddress);
void DebugDumpRecord_FillR8RegC1        (uint8_t *pBufferAddress);
void DebugDumpRecord_FillR8RegC5        (uint8_t *pBufferAddress);
void DebugDumpRecord_FillR8RegC6        (uint8_t *pBufferAddress);
void DebugDumpRecord_FillR8RegC9        (uint8_t *pBufferAddress);
void DebugDumpRecord_FillR8RegC13       (uint8_t *pBufferAddress);
void DebugDumpRecord_FillR8RegC15       (uint8_t *pBufferAddress);
#else
void DebugDumpRecord_FillM7ARMReg       (uint8_t *pBufferAddress);
void DebugDumpRecord_FillM7ComReg       (uint8_t *pBufferAddress);
#endif
void DebugDumpRecord_FillNvmeHwReg      (FullDump_t* pFullDump);
void DebugDumpRecord_FillR13ToR15       (uint32_t exceptionAddress, uint32_t stackPointer, uint8_t *pBufferAddress);

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Debug dump record one time Init.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
#if (_CLUSTER_ != CLUSTER_ID2)
void DebugDumpRecord_OneTimeInit (void)
{
    HalIrqGic_SetTargetsAndPriority(cIrqSgiId0, cIrqTargetAll, cIrqPriorityLevel1  );
    HalIrqGic_RegisterHandler      (cIrqSgiId0, DebugDumpRecord_CaptureData, ENABLE);
}
#endif

//-----------------------------------------------------------------------------
/**
    @brief Debug dump capture data.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpRecord_CaptureData (uint32_t irqId)
{

    if ((smDebugFeature.finishRecord & BIT(_CPU_FUNC_)) == false)
    {
        if (MINIDUMPBITMAP & BIT(MINIDUMP->header.symbol))
        {
            DebugDumpRecord_FillMiniDumpBody(0, 0, NULL);
        }
        #if (FULLDUMP_ENABLE)
        if ((FULLDUMPBITMAP & BIT(MINIDUMP->header.symbol)) && (smDebugDumpInfo.fullDumpExist == false))
        {
            #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN) && (LOADER == DISABLE)
                DebugDumpRecord_FillFullDump();
            #endif
        }
        #endif

        BEGIN_MULTI_CS(cSpinLockDebugDump);
        smDebugFeature.finishRecord |= BIT(_CPU_FUNC_);
        END_MULTI_CS(cSpinLockDebugDump);
    }

}

//-----------------------------------------------------------------------------
/**
    @brief Debug dump fill Mini dump header.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpRecord_FillMiniDumpHeader (FailBitmapSymbolName_t symbol, Cstr_t file, uint32_t line)
{
    MEM_CLR((uint8_t*)MINIDUMP, HW_DDR_MINIDUMP_SIZE);

    MINIDUMP->header.signature    = MINIDUMP_SIGNATURE;
    MINIDUMP->header.majorVersion = MINIDUMP_MAJOR_VERSION;
    MINIDUMP->header.minorVersion = MINIDUMP_MINOR_VERSION;
    MINIDUMP->header.offset       = sizeof(MiniDumpHeader_t);
    MINIDUMP->header.symbol       = symbol;
    MINIDUMP->header.cpuId        = (_CPU_FUNC_);
    MINIDUMP->header.line         = line;

    #if (LOADER != DISABLE)
    MINIDUMP->header.pos = FAIL_DURING_BOOT_TIME;
    #else
    MINIDUMP->header.pos = HalTimer_GetElapsedTimeSec(smTimeStampMs);
    #endif

    DD_COPY_BUFFER(MINIDUMP->header.reason, FailureFactorTbl[symbol], 28);
    DD_COPY_BUFFER(MINIDUMP->header.fwRevision, _SRC_REV_, 16);
    DD_COPY_BUFFER(MINIDUMP->header.file, file, 100);

    //Record DRAM setting
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    MINIDUMP->TrainingData.clock = HalClock_GetDdrClock();
    MINIDUMP->TrainingData.vendor = HalDram_GetVendor();
    MINIDUMP->TrainingData.size = pFwCfg->ddrInfo.size;
    MINIDUMP->TrainingData.timingmode = HalDram_GetTimingMode()+1;
    MINIDUMP->TrainingData.DPHY_QS0_DELAY = rDfi.dphyQs0DlyCtrl[0].all;
    MINIDUMP->TrainingData.DPHY_QS1_DELAY = rDfi.dphyQs0DlyCtrl[1].all;
    MINIDUMP->TrainingData.DPHY_QS2_DELAY = rDfi.dphyQs0DlyCtrl[2].all;
    MINIDUMP->TrainingData.DPHY_QS3_DELAY = rDfi.dphyQs0DlyCtrl[3].all;
    MINIDUMP->TrainingData.DPHY_QS4_DELAY = rDfi.dphyQs0DlyCtrl[4].all;
    MINIDUMP->TrainingData.DPHY_VERF_CTRL0 = rDfi.dphyVrefCtrl0.all;
    MINIDUMP->TrainingData.DPHY_VERF_CTRL3 = rDfi.dphyVrefCtrl3.all;
    MINIDUMP->TrainingData.DPHY_APB = rDfi.dphyApbCtrl0.all;
    MINIDUMP->TrainingData.DPHY_DLL0 = rDfi.dphyDll0Ctrl[0].all;
    MINIDUMP->TrainingData.DPHY_DLL1 = rDfi.dphyDll0Ctrl[1].all;
    MINIDUMP->TrainingData.DPHY_DLL2 = rDfi.dphyDll0Ctrl[2].all;
    MINIDUMP->TrainingData.DPHY_DLL3 = rDfi.dphyDll0Ctrl[3].all;
    MINIDUMP->TrainingData.DPHY_DLL4 = rDfi.dphyDll0Ctrl[4].all;
    for (uint32_t byte = 0; byte < MAX_BYTES + 1; byte++)
    {
        rDfi.dphyDqnByteSel.b.DQN_BYTE_SEL = byte;
        MINIDUMP->TrainingData.Byte_DQN_WDQ0[byte] = rDfi.dphyDqnWdq0Dly[0].all;
    }
    MINIDUMP->TrainingData.MSTR  = rUmctl2.mstr.all;
    MINIDUMP->TrainingData.INIT3 = rUmctl2.init3[0].all;
    MINIDUMP->TrainingData.INIT4 = rUmctl2.init3[1].all;
    MINIDUMP->TrainingData.INIT6 = rUmctl2.init6[0].all;
    MINIDUMP->TrainingData.DPHY_DQS_PAD_CTRL2 = rDfi.dphyDqPadCtrl2.all;
    MINIDUMP->TrainingData.DPHY_CK_PAD_CTRL2 = rDfi.dphyCkPadCtrl2.all;
    MINIDUMP->TrainingData.DPHY_ADCM_PAD_CTRL2 = rDfi.dphyAdcmPadCtrl2.all;
    MINIDUMP->TrainingData.DPHY_CK0_DELAY_CTRL = rDfi.dphyCk0DlyCtrl[0].all;

    DebugDumpRecord_FillTracelog();
}

//-----------------------------------------------------------------------------
/**
    @brief Debug dump fill Mini dump header.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpRecord_FillTracelog (void)
{
    TraceLogWindow_t* pWin = NULL;

    //Record All cpu slot0 tracelog
    for (uint8_t cpuId = 0; cpuId < 10; cpuId++)
    {
        pWin  = (TraceLogWindow_t *)TRACELOG_CPU_WIN_SET_ADDR(cpuId, 0);
        pWin += TRACELOG_CPU_WIN_HEAD(cpuId, 0);
        DD_COPY_BUFFER(&MINIDUMP->TraceLogData[cpuId * TRACELOG_WIN_SIZE], pWin, TRACELOG_WIN_SIZE);
    }

    //Record Fail CPU slot1 tracelog
    pWin  = (TraceLogWindow_t *)TRACELOG_WIN_SET_ADDR(1);
    pWin += TRACELOG_WIN_HEAD(1);
    DD_COPY_BUFFER(&MINIDUMP->TraceLogData[10 * TRACELOG_WIN_SIZE], pWin, TRACELOG_WIN_SIZE);
}
//-----------------------------------------------------------------------------
/**
    @brief Debug dump fill Mini dump body

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpRecord_FillMiniDumpBody(uint32_t exceptionAddress, uint32_t stackPointer, uint8_t *pBufferAddress)
{
    DebugDumpRecord_FillR13ToR15(exceptionAddress, stackPointer, pBufferAddress);

    #if (_CLUSTER_ != CLUSTER_ID2)
        DebugDumpRecord_FillR8RegC0 (pBufferAddress);
        DebugDumpRecord_FillR8RegC1 (pBufferAddress);
        DebugDumpRecord_FillR8RegC5 (pBufferAddress);
        DebugDumpRecord_FillR8RegC6 (pBufferAddress);
        DebugDumpRecord_FillR8RegC9 (pBufferAddress);
        DebugDumpRecord_FillR8RegC13(pBufferAddress);
        DebugDumpRecord_FillR8RegC15(pBufferAddress);
        #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
            DebugDumpRecord_FillHWReg(DebugNormal);
        #endif
    #else
        DebugDumpRecord_FillM7ARMReg(pBufferAddress);
        #if (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
            DebugDumpRecord_FillM7ComReg(pBufferAddress);
            MINIDUMP->StaticInfo.oneBitErrAddrH = smDebugFeature.oneBitErrAddrH;
            MINIDUMP->StaticInfo.oneBitErrAddrL = smDebugFeature.oneBitErrAddrL;
            MINIDUMP->StaticInfo.twoBitErrAddrH = smDebugFeature.twoBitErrAddrH;
            MINIDUMP->StaticInfo.twoBitErrAddrL = smDebugFeature.twoBitErrAddrL;
        #endif
    #endif

    #if (LOADER == DISABLE)
    if (smDebugFeature.bootFinishBitMap & BIT(_CPU_FUNC_))
    {
        DebugDumpRecord_FillIpcSqCqMgr();
        DebugDumpRecord_FillPoolInfo();
    }
    #endif

    Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Fill Mini dump\n"));
}
#if (FULLDUMP_ENABLE)
//-----------------------------------------------------------------------------
/**
    @brief Debug dump fill Full dump body

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN) && (LOADER == DISABLE)
void DebugDumpRecord_FillFullDump (void)
{
    #if (FULLDUMP_ENABLE)
    PaePageCore_t paeCore  = cPaeCore0;
    PaePageId_t   pageId   = cPaePage13;
    Error_t error;

    uint32_t startAddr     = (HW_DDR_R8WORKLOADLOG_ADDR + FW_PAE_BUFSHIFT) & (FD_PAE_32BIT_MASK);
    uint32_t endAddr       = (startAddr + FD_PAE_REMAP_SIZE) & (FD_PAE_32BIT_MASK);
    uint64_t remapAddr     = smDramC0FtlFragTblAddr & (FD_PAE_64BIT_MASK);

    //Set Dram PAE remap address
    error = HalPae_SetupPage(paeCore, pageId, startAddr, endAddr, remapAddr);
    D_PRINTF("Start %x|End %x\n", startAddr, endAddr);
    D_PRINTF("Remap H:%x|L:%x Err:%d\n", (uint32_t)(remapAddr >> 32), (uint32_t)(remapAddr), error);

    //Enable PAE
    HalPae_PageEnable(paeCore, pageId, TRUE);

    // Clear Buffer
    MEM_CLR((uint8_t *)startAddr, HW_DDR_FULLDUMP_SIZE);

    //Fill Full Dump Header
    FullDump_t* pFullDump          = (FullDump_t *)startAddr;
    pFullDump->header.signature    = FULLDUMP_SIGNATURE;
    pFullDump->header.majorVersion = FULLDUMP_MAJOR_VERSION;
    pFullDump->header.minorVersion = FULLDUMP_MINOR_VERSION;
    pFullDump->header.pos          = MINIDUMP->header.pos;
    pFullDump->header.line         = MINIDUMP->header.line;
    DD_COPY_BUFFER(pFullDump->header.reason, MINIDUMP->header.reason, FULLDUMP_REASON_LENGTH);
    DD_COPY_BUFFER(pFullDump->header.file,   MINIDUMP->header.file,   FULLDUMP_FILE_LENGTH  );

    // Clear IDS User Data
    MEM_CLR((void *)smDebugFeature.hwllRdBufAddr, smDebugFeature.hwllRdBufSize);

    // Copy DTCM and IDS
    DD_COPY_BUFFER(pFullDump->C0C0_DTCM,  DTCM_C0C0_ADDR, C0C0_SIZE   );
    DD_COPY_BUFFER(pFullDump->idsAllData, HW_IDS_M7_ADDR, DD_IDS_SIZE );

#if 0
    // Cluster0
    DD_COPY_BUFFER(pFullDump->C0C1_DTCM, DTCM_C0C1_ADDR, C0C1_SIZE);
    DD_COPY_BUFFER(pFullDump->C0C2_DTCM, DTCM_C0C2_ADDR, C0C2_SIZE);
    DD_COPY_BUFFER(pFullDump->C0C3_DTCM, DTCM_C0C3_ADDR, C0C3_SIZE);

    // Cluster1
    DD_COPY_BUFFER(pFullDump->C1C0_DTCM, DTCM_C1C0_ADDR, C1C0_SIZE);
    DD_COPY_BUFFER(pFullDump->C1C1_DTCM, DTCM_C1C1_ADDR, C1C1_SIZE);
    DD_COPY_BUFFER(pFullDump->C1C2_DTCM, DTCM_C1C2_ADDR, C1C2_SIZE);
    DD_COPY_BUFFER(pFullDump->C1C3_DTCM, DTCM_C1C3_ADDR, C1C3_SIZE);

    // Cluster2
    DD_COPY_BUFFER(pFullDump->C2C0_DTCM, DTCM_M7C0_ADDR, C2C0_SIZE);
    DD_COPY_BUFFER(pFullDump->C2C1_DTCM, DTCM_M7C1_ADDR, C2C1_SIZE);
#endif

    // Copy NVMe HW Registers
    DebugDumpRecord_FillNvmeHwReg(pFullDump);

    // Copy HW Registers
    Dsm_t* pDsmFpp = (Dsm_t *)(0xF7100000);
    DD_COPY_BUFFER(&pFullDump->mcodHwReg,    &rMcod,    sizeof(Mcod_t)     );
    DD_COPY_BUFFER(&pFullDump->taaHwReg,     &rTaa,     sizeof(Taa_t)      );

    //****Copying HW register will cause CPU hang****
#if 0
    DD_COPY_BUFFER(&pFullDump->xorHwReg,     &rXor64,   sizeof(Xor64_t)    );
    DD_COPY_BUFFER(&pFullDump->dsmHwReg,     &rDsm,     sizeof(Dsm_t)      );
    DD_COPY_BUFFER(&pFullDump->dsmFppHwReg,  pDsmFpp,   sizeof(Dsm_t)      );
    DD_COPY_BUFFER(&pFullDump->ecuHwReg,     &rEcu,     sizeof(Ecu_t)      );
    DD_COPY_BUFFER(&pFullDump->flcHwReg,     &rFlc,     sizeof(Flc_t)      );
    DD_COPY_BUFFER(&pFullDump->nfidHwReg[0], &rNfid[0], sizeof(Nfid_t) * 16);
    DD_COPY_BUFFER(&pFullDump->bdsHwReg,     &rBds,     sizeof(Bds_t)      );
    DD_COPY_BUFFER(&pFullDump->fctHwReg,     &rFct,     sizeof(Fct_t)      );
#endif
    //Disable PAE
    HalPae_PageEnable(paeCore, pageId, FALSE);

    Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Fill Full dump\n"));
    #endif
}
#endif
#endif
/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
//  ########################### Mini Dump #############################
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Debug dump fill ARM CPU reg13-15

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpRecord_FillR13ToR15 (uint32_t exceptionAddress, uint32_t stackPointer, uint8_t *pBufferAddress)
{
    MiniDump_t* pMiniDump      = NULL;
    uint32_t    programCounter = 0;

    // R13 - R15
    if (exceptionAddress == 0 && stackPointer == 0)
    {
        __asm volatile(
            "MOV %[stackPointer],     sp    \n"
            "MOV %[exceptionAddress], lr    \n"
            :[stackPointer]     "=&r" (stackPointer),
             [exceptionAddress] "=&r" (exceptionAddress)
        );
    }

    __asm volatile(
        "MOV %[programCounter], pc      \n"
        :[programCounter] "=&r" (programCounter)
    );

    #if (_CLUSTER_ != CLUSTER_ID2)
        uint32_t cpuId  = (_CPU_FUNC_);
        pMiniDump = (MiniDump_t*) HW_DDR_R8MINIDUMP_ADDR;
        R8CPURegister_t* pCPUReg = (pBufferAddress != NULL) ? (R8CPURegister_t *) pBufferAddress : &pMiniDump->CPU0Reg;
    #else
        uint32_t cpuId = (_CORE_);
        pMiniDump = (MiniDump_t*) HW_DDR_M7MINIDUMP_ADDR;
        M7CPURegister_t* pCPUReg = (pBufferAddress != NULL) ? (M7CPURegister_t *) pBufferAddress : &pMiniDump->CPU8Reg;
    #endif

    pCPUReg[cpuId].sp = stackPointer;
    pCPUReg[cpuId].lr = exceptionAddress;
    pCPUReg[cpuId].pc = programCounter;

}

//-----------------------------------------------------------------------------
/**
    @brief Debug dump fill ARM R8 CPU register

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
#if (_CLUSTER_ != CLUSTER_ID2)
void DebugDumpRecord_FillR8RegC0 (uint8_t *pBufferAddress)
{
    uint32_t         cpuId     = (_CPU_FUNC_);
    R8CPURegister_t* pCPUReg   = (pBufferAddress != NULL) ? (R8CPURegister_t *) pBufferAddress : &(MINIDUMP->CPU0Reg);


    uint32_t CPSR    = 0;
    uint32_t result0 = 0, result1 = 0, result2 = 0, result3 = 0;
    uint32_t result4 = 0, result5 = 0, result6 = 0, result7 = 0;

    //OP1: 0 CRm: c0
    __asm volatile(
        "MRS    %[CPSR], CPSR                           \n"
        "MRC    p15, 0, %[MIDR],   c0, c0, 0            \n"
        "MRC    p15, 0, %[CTR],    c0, c0, 1            \n"
        "MRC    p15, 0, %[TCMTR],  c0, c0, 2            \n"
        "MRC    p15, 0, %[MPUIR],  c0, c0, 4            \n"
        "MRC    p15, 0, %[MPIDR],  c0, c0, 5            \n"
        "MRC    p15, 0, %[REVIDR], c0, c0, 6            \n"

        :[CPSR]    "=&r" (CPSR),
         [MIDR]    "=&r" (result0),
         [CTR]     "=&r" (result1),
         [TCMTR]   "=&r" (result2),
         [MPUIR]   "=&r" (result3),
         [MPIDR]   "=&r" (result4),
         [REVIDR]  "=&r" (result5)
    );

    pCPUReg[cpuId].CPSR   = CPSR;
    pCPUReg[cpuId].MIDR   = result0;
    pCPUReg[cpuId].CTR    = result1;
    pCPUReg[cpuId].TCMTR  = result2;
    pCPUReg[cpuId].MPUIR  = result3;
    pCPUReg[cpuId].MPIDR  = result4;
    pCPUReg[cpuId].REVIDR = result5;

    //OP1: 0 CRm: c1
    __asm volatile(
        "MRC    p15, 0, %[ID_PFR0],  c0, c1, 0          \n"
        "MRC    p15, 0, %[ID_PFR1],  c0, c1, 1          \n"
        "MRC    p15, 0, %[ID_DFR0],  c0, c1, 2          \n"
        "MRC    p15, 0, %[ID_AFR0],  c0, c1, 3          \n"
        "MRC    p15, 0, %[ID_MMFR0], c0, c1, 4          \n"
        "MRC    p15, 0, %[ID_MMFR1], c0, c1, 5          \n"
        "MRC    p15, 0, %[ID_MMFR2], c0, c1, 6          \n"
        "MRC    p15, 0, %[ID_MMFR3], c0, c1, 7          \n"

        :[ID_PFR0]    "=&r" (result0),
         [ID_PFR1]    "=&r" (result1),
         [ID_DFR0]    "=&r" (result2),
         [ID_AFR0]    "=&r" (result3),
         [ID_MMFR0]   "=&r" (result4),
         [ID_MMFR1]   "=&r" (result5),
         [ID_MMFR2]   "=&r" (result6),
         [ID_MMFR3]   "=&r" (result7)
    );

    pCPUReg[cpuId].ID_PFR0  = result0;
    pCPUReg[cpuId].ID_PFR1  = result1;
    pCPUReg[cpuId].ID_DFR0  = result2;
    pCPUReg[cpuId].ID_AFR0  = result3;
    pCPUReg[cpuId].ID_MMFR0 = result4;
    pCPUReg[cpuId].ID_MMFR1 = result5;
    pCPUReg[cpuId].ID_MMFR2 = result6;
    pCPUReg[cpuId].ID_MMFR3 = result7;

     //OP1: 0 CRm: c2
    __asm volatile(
        "MRC    p15, 0, %[ID_ISAR0], c0, c2, 0         \n"
        "MRC    p15, 0, %[ID_ISAR1], c0, c2, 1         \n"
        "MRC    p15, 0, %[ID_ISAR2], c0, c2, 2         \n"
        "MRC    p15, 0, %[ID_ISAR3], c0, c2, 3         \n"
        "MRC    p15, 0, %[ID_ISAR4], c0, c2, 4         \n"

        :[ID_ISAR0]   "=&r" (result0),
         [ID_ISAR1]   "=&r" (result1),
         [ID_ISAR2]   "=&r" (result2),
         [ID_ISAR3]   "=&r" (result3),
         [ID_ISAR4]   "=&r" (result4)
    );

    pCPUReg[cpuId].ID_ISAR0 = result0;
    pCPUReg[cpuId].ID_ISAR1 = result1;
    pCPUReg[cpuId].ID_ISAR2 = result2;
    pCPUReg[cpuId].ID_ISAR3 = result3;
    pCPUReg[cpuId].ID_ISAR4 = result4;

    //OP1: 1 CRm: c0
    __asm volatile(
        "MRC    p15, 1, %[CCSIDR], c0, c0, 0         \n"
        "MRC    p15, 1, %[CLIDR],  c0, c0, 1         \n"
        "MRC    p15, 1, %[AIDR],   c0, c0, 7         \n"

        :[CCSIDR]  "=&r" (result0),
         [CLIDR]   "=&r" (result1),
         [AIDR]    "=&r" (result2)
    );

    pCPUReg[cpuId].CCSIDR = result0;
    pCPUReg[cpuId].CLIDR  = result1;
    pCPUReg[cpuId].AIDR   = result2;

    //OP1: 2 CRm: c0
    __asm volatile(
        "MRC    p15, 2, %[CSSELR], c0, c0, 0         \n"

        :[CSSELR]  "=&r" (result0)
    );

    pCPUReg[cpuId].CSSELR = result0;
}

void DebugDumpRecord_FillR8RegC1 (uint8_t *pBufferAddress)
{
    uint32_t         cpuId     = (_CPU_FUNC_);
    R8CPURegister_t* pCPUReg   = (pBufferAddress != NULL) ? (R8CPURegister_t *) pBufferAddress : &(MINIDUMP->CPU0Reg);

    uint32_t result0 = 0, result1 = 0, result2 = 0;

    //OP1: 0 CRm: c0
    __asm volatile(
        "MRC    p15, 0, %[SCTLR], c1, c0, 0         \n"
        "MRC    p15, 0, %[ACTLR], c1, c0, 1         \n"
        "MRC    p15, 0, %[CPACR], c1, c0, 2         \n"

        :[SCTLR]  "=&r" (result0),
         [ACTLR]  "=&r" (result1),
         [CPACR]  "=&r" (result2)
    );

    pCPUReg[cpuId].SCTLR = result0;
    pCPUReg[cpuId].ACTLR = result1;
    pCPUReg[cpuId].CPACR = result2;
}

void DebugDumpRecord_FillR8RegC5 (uint8_t *pBufferAddress)
{
    uint32_t         cpuId     = (_CPU_FUNC_);
    R8CPURegister_t* pCPUReg   = (pBufferAddress != NULL) ? (R8CPURegister_t *) pBufferAddress : &(MINIDUMP->CPU0Reg);

    uint32_t result0 = 0, result1 = 0;

    //OP1: 0 CRm: c0
    __asm volatile(
        "MRC    p15, 0, %[DFSR], c5, c0, 0         \n"
        "MRC    p15, 0, %[IFSR], c5, c0, 1         \n"

        :[DFSR]  "=&r" (result0),
         [IFSR]  "=&r" (result1)
    );

    pCPUReg[cpuId].DFSR = result0;
    pCPUReg[cpuId].IFSR = result1;
}

void DebugDumpRecord_FillR8RegC6 (uint8_t *pBufferAddress)
{
    uint32_t         cpuId     = (_CPU_FUNC_);
    R8CPURegister_t* pCPUReg   = (pBufferAddress != NULL) ? (R8CPURegister_t *) pBufferAddress : &(MINIDUMP->CPU0Reg);

    uint32_t result0 = 0, result1 = 0, result2 = 0;

    //OP1: 0 CRm: c0
    __asm volatile(
        "MRC    p15, 0, %[DFAR], c6, c0, 0         \n"
        "MRC    p15, 0, %[IFAR], c6, c0, 2         \n"

        :[DFAR]  "=&r" (result0),
         [IFAR]  "=&r" (result1)
    );

    pCPUReg[cpuId].DFAR = result0;
    pCPUReg[cpuId].IFAR = result1;

    //OP1: 0 CRm: c1
    __asm volatile(
        "MRC    p15, 0, %[DRBAR], c6, c1, 0        \n"
        "MRC    p15, 0, %[DRSR],  c6, c1, 2        \n"
        "MRC    p15, 0, %[DRACR], c6, c1, 4        \n"

        :[DRBAR]  "=&r" (result0),
         [DRSR]   "=&r" (result1),
         [DRACR]  "=&r" (result2)
    );

    pCPUReg[cpuId].DRBAR = result0;
    pCPUReg[cpuId].DRSR  = result1;
    pCPUReg[cpuId].DRACR = result2;

    //OP1: 0 CRm: c2
    __asm volatile(
        "MRC    p15, 0, %[RGNR], c6, c2, 0        \n"

        :[RGNR]  "=&r" (result0)
    );

    pCPUReg[cpuId].RGNR = result0;
}

void DebugDumpRecord_FillR8RegC9 (uint8_t *pBufferAddress)
{
    uint32_t         cpuId     = (_CPU_FUNC_);
    R8CPURegister_t* pCPUReg   = (pBufferAddress != NULL) ? (R8CPURegister_t *) pBufferAddress : &(MINIDUMP->CPU0Reg);

    uint32_t result0 = 0, result1 = 0, result2 = 0;
    uint32_t result3 = 0, result4 = 0, result5 = 0;

    //OP1: 0 CRm: c1
    __asm volatile(
        "MRC    p15, 0, %[DTCMRR], c9, c1, 0          \n"
        "MRC    p15, 0, %[ITCMRR], c9, c1, 1          \n"

        :[DTCMRR]  "=&r" (result0),
         [ITCMRR]  "=&r" (result1)
    );

    pCPUReg[cpuId].DTCMRR = result0;
    pCPUReg[cpuId].ITCMRR = result1;

    //OP1: 0 CRm: c12
    __asm volatile(
        "MRC    p15, 0, %[PMCR],       c9, c12, 0    \n"
        "MRC    p15, 0, %[PMCNTENSET], c9, c12, 1    \n"
        "MRC    p15, 0, %[PMOVSR],     c9, c12, 3    \n"

        :[PMCR]         "=&r" (result0),
         [PMCNTENSET]   "=&r" (result1),
         [PMOVSR]       "=&r" (result2)
    );

    pCPUReg[cpuId].PMCR        = result0;
    pCPUReg[cpuId].PMCNTENSET  = result1;
    pCPUReg[cpuId].PMOVSR      = result2;

    //OP1: 0 CRm: c13
    __asm volatile(
        "MRC    p15, 0, %[PMCCNTR],    c9, c13, 0   \n"
        "MRC    p15, 0, %[PMXEVTYPER], c9, c13, 1   \n"
        "MRC    p15, 0, %[PMXEVCNTR],  c9, c13, 2   \n"

        :[PMCCNTR]    "=&r" (result0),
         [PMXEVTYPER] "=&r" (result1),
         [PMXEVCNTR]  "=&r" (result2)
    );

    pCPUReg[cpuId].PMCCNTR    = result0;
    pCPUReg[cpuId].PMXEVTYPER = result1;
    pCPUReg[cpuId].PMXEVCNTR  = result2;

    //OP1: 0 CRm: c14
    __asm volatile(
        "MRC    p15, 0, %[PMUSERENR],  c9, c14, 0   \n"
        "MRC    p15, 0, %[PMINTENSET], c9, c14, 1   \n"
        "MRC    p15, 0, %[PMINTENCLR], c9, c14, 2   \n"

        :[PMUSERENR]   "=&r" (result0),
         [PMINTENSET]  "=&r" (result1),
         [PMINTENCLR]  "=&r" (result2)
    );

    pCPUReg[cpuId].PMUSERENR  = result0;
    pCPUReg[cpuId].PMINTENSET = result1;
    pCPUReg[cpuId].PMINTENCLR = result2;

}

void DebugDumpRecord_FillR8RegC13 (uint8_t *pBufferAddress)
{
    uint32_t         cpuId     = (_CPU_FUNC_);
    R8CPURegister_t* pCPUReg   = (pBufferAddress != NULL) ? (R8CPURegister_t *) pBufferAddress : &(MINIDUMP->CPU0Reg);

    uint32_t result0 = 0, result1 = 0, result2 = 0, result3 = 0;

    //OP1: 0 CRm: c0
    __asm volatile(
        "MRC    p15, 0, %[CONTEXTIDR], c13, c0, 1         \n"
        "MRC    p15, 0, %[TPIDRURW],   c13, c0, 2         \n"
        "MRC    p15, 0, %[TPIDRURO],   c13, c0, 3         \n"
        "MRC    p15, 0, %[TPIDRPRW],   c13, c0, 4         \n"

        :[CONTEXTIDR] "=&r" (result0),
         [TPIDRURW]   "=&r" (result1),
         [TPIDRURO]   "=&r" (result2),
         [TPIDRPRW]   "=&r" (result3)
    );

    pCPUReg[cpuId].CONTEXTIDR = result0;
    pCPUReg[cpuId].TPIDRURW   = result1;
    pCPUReg[cpuId].TPIDRURO   = result2;
    pCPUReg[cpuId].TPIDRPRW   = result3;
}

void DebugDumpRecord_FillR8RegC15 (uint8_t *pBufferAddress)
{
    uint32_t         cpuId     = (_CPU_FUNC_);
    R8CPURegister_t* pCPUReg   = (pBufferAddress != NULL) ? (R8CPURegister_t *) pBufferAddress : &(MINIDUMP->CPU0Reg);

    uint32_t result0 = 0, result1 = 0, result2 = 0, result3 = 0;

    //OP1: 0 CRm: c0
    __asm volatile(
        "MRC    p15, 0, %[PCR], c15, c0, 0                \n"

        :[PCR] "=&r" (result0)
    );

    pCPUReg[cpuId].PCR = result0;

    //OP1: 0 CRm: c1
    __asm volatile(
        "MRC    p15, 0, %[CTDOR],  c15, c1, 0             \n"
        "MRC    p15, 0, %[RADRLO], c15, c1, 1             \n"
        "MRC    p15, 0, %[RADRHI], c15, c1, 2             \n"
        "MRC    p15, 0, %[RAECCR], c15, c1, 3             \n"

        :[CTDOR]  "=&r" (result0),
         [RADRLO] "=&r" (result1),
         [RADRHI] "=&r" (result2),
         [RAECCR] "=&r" (result3)
    );

    pCPUReg[cpuId].CTDOR  = result0;
    pCPUReg[cpuId].RADRLO = result1;
    pCPUReg[cpuId].RADRHI = result2;
    pCPUReg[cpuId].RAECCR = result3;

    //OP1: 0 CRm: c2
    __asm volatile(
        "MRC    p15, 0, %[D_ECC_ENTRY_0], c15, c2, 0      \n"
        "MRC    p15, 0, %[D_ECC_ENTRY_1], c15, c2, 1      \n"
        "MRC    p15, 0, %[D_ECC_ENTRY_2], c15, c2, 2      \n"

        :[D_ECC_ENTRY_0] "=&r" (result0),
         [D_ECC_ENTRY_1] "=&r" (result1),
         [D_ECC_ENTRY_2] "=&r" (result2)
    );

    pCPUReg[cpuId].D_ECC_ENTRY_0 = result0;
    pCPUReg[cpuId].D_ECC_ENTRY_1 = result1;
    pCPUReg[cpuId].D_ECC_ENTRY_2 = result2;

    //OP1: 0 CRm: c3
    __asm volatile(
        "MRC    p15, 0, %[I_ECC_ENTRY_0], c15, c3, 0      \n"
        "MRC    p15, 0, %[I_ECC_ENTRY_1], c15, c3, 1      \n"
        "MRC    p15, 0, %[I_ECC_ENTRY_2], c15, c3, 2      \n"

        :[I_ECC_ENTRY_0] "=&r" (result0),
         [I_ECC_ENTRY_1] "=&r" (result1),
         [I_ECC_ENTRY_2] "=&r" (result2)
    );

    pCPUReg[cpuId].I_ECC_ENTRY_0 = result0;
    pCPUReg[cpuId].I_ECC_ENTRY_1 = result1;
    pCPUReg[cpuId].I_ECC_ENTRY_2 = result2;

    //OP1: 0 CRm: c4
    __asm volatile(
        "MRC    p15, 0, %[DTCM_ECC_ENTRY], c15, c4, 0     \n"

        :[DTCM_ECC_ENTRY] "=&r" (result0)
    );

    pCPUReg[cpuId].DTCM_ECC_ENTRY = result0;

    //OP1: 0 CRm: c5
    __asm volatile(
        "MRC    p15, 0, %[ITCM_ECC_ENTRY], c15, c5, 0     \n"

        :[ITCM_ECC_ENTRY] "=&r" (result0)
    );

    pCPUReg[cpuId].ITCM_ECC_ENTRY = result0;

    //OP1: 4 CRm: c0
    __asm volatile(
        "MRC    p15, 4, %[CBAR], c15, c0, 0              \n"

        :[CBAR] "=&r" (result0)
    );

    pCPUReg[cpuId].CBAR = result0;
}

//-----------------------------------------------------------------------------
/**
    @brief Debug dump fill HW register

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpRecord_FillHWReg (uint8_t type)
{
    uint32_t idx = 0;
    HWRegister_t* pHwReg;
    pHwReg = (type == DebugPlpEx) ? &(PLPEXDUMP->d.HWReg): &(MINIDUMP->HWReg);

    pHwReg->pciePfX4StatusCmd        = rPciePfX4.pciePfX4StatusCommand.all;
    pHwReg->pciePfX4DevCtrlDevStatus = rPciePfX4.pciePfX4DeviceControlDeviceStatus.all;

    pHwReg->CregErrFifoCnt = rNvmeCreg.cregErrFifoCnt.b.COUNTER;
    for (idx = 0; idx < pHwReg->CregErrFifoCnt; idx++)
    {
        pHwReg->CregErrFifoDw0[idx] = rNvmeCreg.cregErrFifoDw[0];
        pHwReg->CregErrFifoDw1[idx] = rNvmeCreg.cregErrFifoDw[1];
    }

    pHwReg->CmdfCfg        = rNvmeCmdf.cmdfCfg.all;
    pHwReg->CmdfEngStatus  = rNvmeCmdf.cmdfEngStatus.all;
    pHwReg->CmdfErrFifoCnt = rNvmeCmdf.cmdfErrFifoCnt.b.COUNTER;
    for (idx = 0; idx < pHwReg->CmdfErrFifoCnt; idx++)
    {
        pHwReg->CmdfErrFifoDw0[idx] = rNvmeCmdf.cmdfErrFifoDw[0];
        pHwReg->CmdfErrFifoDw1[idx] = rNvmeCmdf.cmdfErrFifoDw[1];
    }

    pHwReg->DATMErrInfoCnt = rNvmeDatm.dataManagerErrorInformation.b.ERROR_CNT;
    for (idx = 0; idx < pHwReg->DATMErrInfoCnt; idx++)
    {
        pHwReg->DATMErrMesg1ndDw[idx] = rNvmeDatm.dataManagerErrorMessage1stDw;
        pHwReg->DATMErrMesg2ndDw[idx] = rNvmeDatm.dataManagerErrorMessage2ndDw;
    }

    pHwReg->PktmErrFifoCnt = rNvmePktm.pktmErrFifoCnt.b.COUNTER;
    for(idx = 0; idx < pHwReg->PktmErrFifoCnt; idx++)
    {
        pHwReg->PktmErrFifoDw0[idx] = rNvmePktm.pktmErrFifoDw[0];
        pHwReg->PktmErrFifoDw1[idx] = rNvmePktm.pktmErrFifoDw[1];
    }

    pHwReg->QarbErrFifoCnt = rNvmeQarb.qarbErrFifoCnt.b.COUNTER;
    for (idx = 0; idx < pHwReg->QarbErrFifoCnt; idx++)
    {
        pHwReg->qarbErrFifoDw0[idx] = rNvmeQarb.qarbErrFifoDw[0];
        pHwReg->qarbErrFifoDw1[idx] = rNvmeQarb.qarbErrFifoDw[1];
    }

    pHwReg->FWIAErrFifoCnt = rNvmeFwscqe.errFifoCnt.b.COUNTER;
    for (idx = 0; idx < pHwReg->FWIAErrFifoCnt; idx++)
    {
        pHwReg->FWIAErrFifoDw0[idx] = rNvmeFwscqe.errFifoDw[0];
        pHwReg->FWIAErrFifoDw1[idx] = rNvmeFwscqe.errFifoDw[1];
    }

    pHwReg->BsrmCiabmCnt  = rNvmeBsrm.bsrmCiabmCnt.all;
    pHwReg->BsrmCabmGbm   = rNvmeBsrm.bsrmCabmGbm.all;
    pHwReg->BsrmPrbmGbm   = rNvmeBsrm.bsrmPrbmGbm.all;
    pHwReg->BsrmRdrbmGbm  = rNvmeBsrm.bsrmRdrbmGbm.all;
    pHwReg->BsrmDtdbmGbm  = rNvmeBsrm.bsrmDtdbmGbm.all;
    pHwReg->BsrmBadbmGbm  = rNvmeBsrm.bsrmBadbmGbm.all;
    pHwReg->BsrmCcbmGbm   = rNvmeBsrm.bsrmCcbmGbm.all;
    pHwReg->BsrmCirbmGbm  = rNvmeBsrm.bsrmCirbmGbm.all;
    pHwReg->BsrmAbbmGbm   = rNvmeBsrm.bsrmAbbmGbm.all;

    pHwReg->i2cIrq0       = rI2cPort0Interface.i2cIntrStatusPort0.all;
    pHwReg->i2cIrq1       = rI2cPort1Interface.i2cIntrStatusPort1.all;
    pHwReg->i2cStatus0    = rI2cPort0Interface.i2cStatusPort0.all;
    pHwReg->i2cStatus1    = rI2cPort1Interface.i2cStatusPort1.all;

    pHwReg->memRepair     = rApb.memoryRepair.all;
    pHwReg->lcsRegValid   = rApb.apbShadowStatus.all;

    pHwReg->norProStatus  = HalSflash_IsWriteInProgress(cSfDeviceIndex0, SerailFlash_GetDeviceTable());

}

#else
void DebugDumpRecord_FillM7ARMReg (uint8_t *pBufferAddress)
{
    uint32_t         cpuId     = HalCpu_GetCoreId();
    M7CPURegister_t* pCPUReg   = (pBufferAddress != NULL) ? (M7CPURegister_t *) pBufferAddress : &(MINIDUMP->CPU8Reg);

    uint32_t result0 = 0, result1 = 0, result2 = 0, result3 = 0;
    uint32_t result4 = 0, result5 = 0, result6 = 0, result7 = 0;


    __asm volatile(

        "MRS     %[APSR],      APSR         \n"
        "MRS     %[EPSR],      EPSR         \n"
        "MRS     %[IPSR],      IPSR         \n"
        "MRS     %[PRIMASK],   PRIMASK      \n"
        "MRS     %[FAULTMASK], FAULTMASK    \n"
        "MRS     %[BASEPRI],   BASEPRI      \n"
        "MRS     %[CONTROL],   CONTROL      \n"

        :[APSR]       "=&r" (result0),
         [EPSR]       "=&r" (result1),
         [IPSR]       "=&r" (result2),
         [PRIMASK]    "=&r" (result3),
         [FAULTMASK]  "=&r" (result4),
         [BASEPRI]    "=&r" (result5),
         [CONTROL]    "=&r" (result6)
    );

    pCPUReg[cpuId].APSR      = result0;
    pCPUReg[cpuId].EPSR      = result1;
    pCPUReg[cpuId].IPSR      = result2;
    pCPUReg[cpuId].PRIMASK   = result3;
    pCPUReg[cpuId].FAULTMASK = result4;
    pCPUReg[cpuId].BASEPRI   = result5;
    pCPUReg[cpuId].CONTROL   = result6;

}

void DebugDumpRecord_FillM7ComReg (uint8_t *pBufferAddress)
{
    M7RegisterMaps_t *pM7ComReg = (pBufferAddress != NULL) ? (M7RegisterMaps_t *) pBufferAddress : &(MINIDUMP->comM7Reg);
    // ITM
    DD_COPY_BUFFER(pM7ComReg->ITM_STIM , M7_ITM_STIM_ADDR,  31 * sizeof(uint32_t)  );
    DD_COPY_BUFFER(&pM7ComReg->ITM_TER,  M7_ITM_TER_ADDR,   sizeof(uint32_t)       );
    DD_COPY_BUFFER(&pM7ComReg->ITM_TPR,  M7_ITM_TPR_ADDR,   sizeof(uint32_t)       );
    DD_COPY_BUFFER(&pM7ComReg->ITM_TCR,  M7_ITM_TCR_ADDR,   sizeof(uint32_t)       );
    DD_COPY_BUFFER(pM7ComReg->ITM_PID,   M7_ITM_PID_ADDR,   8 * sizeof(uint32_t)   );
    DD_COPY_BUFFER(pM7ComReg->ITM_CID,   M7_ITM_CID_ADDR,   4 * sizeof(uint32_t)   );

    // DWT
    DD_COPY_BUFFER(pM7ComReg->DWT_CTRL,  M7_DWT_CTRL_ADDR,  8 * sizeof(uint32_t)   );
    DD_COPY_BUFFER(pM7ComReg->DWT_COMP0, M7_DWT_COMP0_ADDR, 3 * sizeof(uint32_t)   );
    DD_COPY_BUFFER(pM7ComReg->DWT_COMP1, M7_DWT_COMP1_ADDR, 3 * sizeof(uint32_t)   );
    DD_COPY_BUFFER(pM7ComReg->DWT_COMP2, M7_DWT_COMP2_ADDR, 3 * sizeof(uint32_t)   );
    DD_COPY_BUFFER(pM7ComReg->DWT_COMP3, M7_DWT_COMP3_ADDR, 3 * sizeof(uint32_t)   );
    DD_COPY_BUFFER(pM7ComReg->DWT_PID,   M7_DWT_PID_ADDR,   8 * sizeof(uint32_t)   );
    DD_COPY_BUFFER(pM7ComReg->DWT_CID,   M7_DWT_CID_ADDR,   4 * sizeof(uint32_t)   );

    // FP
    DD_COPY_BUFFER(&pM7ComReg->FP_CTRL,  M7_FP_CTRL_ADDR,   sizeof(uint32_t)       );
    DD_COPY_BUFFER(pM7ComReg->FP_COMP,   M7_FP_COMP_ADDR,   8 * sizeof(uint32_t)   );
    DD_COPY_BUFFER(pM7ComReg->FP_PID,    M7_FP_PID_ADDR,    8 * sizeof(uint32_t)   );
    DD_COPY_BUFFER(pM7ComReg->FP_CID,    M7_FP_CID_ADDR,    4 * sizeof(uint32_t)   );

    // SCS
    DD_COPY_BUFFER(pM7ComReg->SCS,       M7_SCS_ADDR,       1022 * sizeof(uint32_t));

    // ETM
    DD_COPY_BUFFER(pM7ComReg->ETM,       M7_ETM_ADDR,       1022 * sizeof(uint32_t));

    // CTI
    DD_COPY_BUFFER(pM7ComReg->CTI,       M7_CTI_ADDR,       1023 * sizeof(uint32_t));

    // Pro
    DD_COPY_BUFFER(pM7ComReg->Pro_ENTRY, M7_Pro_ENTRY_ADDR, 7 * sizeof(uint32_t)   );
    DD_COPY_BUFFER(&pM7ComReg->MEM_TYPE, M7_MEM_TYPE_ADDR,  sizeof(uint32_t)       );
    DD_COPY_BUFFER(pM7ComReg->Pro_PID,   M7_Pro_PID_ADDR,   8 * sizeof(uint32_t)   );
    DD_COPY_BUFFER(pM7ComReg->Pro_CID,   M7_Pro_CID_ADDR,   4 * sizeof(uint32_t)   );

    // Pro
    DD_COPY_BUFFER(pM7ComReg->PPB_ENTRY, M7_PPB_ENTRY_ADDR, 7 * sizeof(uint32_t)   );
    DD_COPY_BUFFER(&pM7ComReg->PPB_TYPE, M7_PPB_TYPE_ADDR,  sizeof(uint32_t)       );
    DD_COPY_BUFFER(pM7ComReg->PPB_PID,   M7_PPB_PID_ADDR,   8 * sizeof(uint32_t)   );
    DD_COPY_BUFFER(pM7ComReg->PPB_CID,   M7_PPB_CID_ADDR,   4 * sizeof(uint32_t)   );

    Debug_Log(cLogDebugDump, cLogInfo, ("Fill M7 common register\n"));
}
#endif

//-----------------------------------------------------------------------------
/**
    @brief Debug dump fill IPCC manager

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
#if (LOADER  == DISABLE)
void DebugDumpRecord_FillIpcSqCqMgr (void)
{
    uint8_t idx = 0;
    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
        for (idx = 0; idx < HOST_SQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&MINIDUMP->IpcSqMgr0[idx], gPpIpccSqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
        for (idx = 0; idx < HOST_CQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&MINIDUMP->IpcCqMgr0[idx], gPpIpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        for (idx = 0; idx < DATA0_SQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&MINIDUMP->IpcSqMgr1[idx], gDa0IpccSqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
        for (idx = 0; idx < DATA0_CQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&MINIDUMP->IpcCqMgr1[idx], gDa0IpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
    #elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        for (idx = 0; idx < BUFFER_SQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&MINIDUMP->IpcSqMgr2[idx], gBufferIpccSqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
        for (idx = 0; idx < BUFFER_CQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&MINIDUMP->IpcCqMgr2[idx], gBufferIpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
        for (idx = 0; idx < DATA1_SQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&MINIDUMP->IpcSqMgr3[idx], gDa1IpccSqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
        for (idx = 0; idx < DATA1_CQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&MINIDUMP->IpcCqMgr3[idx], gDa1IpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        for (idx = 0; idx < LUT_SQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&MINIDUMP->IpcSqMgr6[idx], gLutIpccSqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
        for (idx = 0; idx < LUT_CQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&MINIDUMP->IpcCqMgr6[idx], gLutIpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
    #elif (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
        for (idx = 0; idx < ADMIN_SQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&MINIDUMP->IpcSqMgr8[idx], gAdminIpccSqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
        for (idx = 0; idx < ADMIN_CQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&MINIDUMP->IpcCqMgr8[idx], gAdminIpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
    #elif (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
        for (idx = 0; idx < EXTRA_SQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&MINIDUMP->IpcSqMgr9[idx], gExIpccSqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
        for (idx = 0; idx < EXTRA_CQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&MINIDUMP->IpcCqMgr9[idx], gExIpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
    #else
        uint32_t cpuId  = HalCpu_GetCoreId();
        void* pIpcSqMgr = NULL;
        void* pIpcCqMgr = NULL;

        if      (cpuId == 0) {pIpcSqMgr = (void*)MINIDUMP->IpcSqMgr4; pIpcCqMgr = (void*)MINIDUMP->IpcCqMgr4;}
        else if (cpuId == 1) {pIpcSqMgr = (void*)MINIDUMP->IpcSqMgr5; pIpcCqMgr = (void*)MINIDUMP->IpcCqMgr5;}
        else if (cpuId == 3) {pIpcSqMgr = (void*)MINIDUMP->IpcSqMgr7; pIpcCqMgr = (void*)MINIDUMP->IpcCqMgr7;}

        for (idx = 0; idx < BE0_SQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&pIpcSqMgr[idx], gBeIpccSqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
        for (idx = 0; idx < BE0_CQ_NUM; idx++)
        {
            DD_COPY_BUFFER(&pIpcCqMgr[idx], gBeIpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        }
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Debug dump fill pool information

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpRecord_FillPoolInfo (void)
{
    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
        MINIDUMP->PoolInfo.HostReqD0Cnt  = gHostProMgr.hostProcReqCnt[cData0Command];
        MINIDUMP->PoolInfo.HostReqD1Cnt  = gHostProMgr.hostProcReqCnt[cData1Command];
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        uint32_t   idx = 0, dataCnt = 0, reqCnt = 0;
        MsgData_t* pMsg;
        FioReq_t*  pReq;
        uint16_t   pool;

        DD_COPY_BUFFER(&MINIDUMP->PoolInfo.Data0HostReqCnt, &gDataInfo.hostReqCnt, sizeof(DataInfo_t));
        for (pool = DMSG_POOL_FREE; pool < DMSG_POOL_COUNT; pool++)
        {
            MINIDUMP->PoolInfo.Data0MsgPoolCnt[pool] = gDataMsgInfo.msgCnt[pool];
            pMsg = gDataMsgInfo.head[pool];
            for (idx = 0; idx < gDataMsgInfo.msgCnt[pool]; idx++)
            {
                DD_COPY_BUFFER(&MINIDUMP->PoolInfo.Data0MsgData[dataCnt], pMsg, sizeof(MsgData_t));
                pMsg = pMsg->next;
                dataCnt++;
            }
        }

        for (pool = FIO_REQ_POOL_FREE; pool < FIO_REQ_POOL_COUNT; pool++)
        {
            MINIDUMP->PoolInfo.Data0FioReqCnt[pool] = gFioReqInfo->reqCnt[pool];
            pReq  = gFioReqInfo->head[pool];
            for (idx = 0; idx < gFioReqInfo->reqCnt[pool]; idx++)
            {
                DD_COPY_BUFFER(&MINIDUMP->PoolInfo.Data0FioData[reqCnt], pReq, sizeof(FioReq_t));
                pReq = pReq->next;
                reqCnt ++;
            }
        }
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
        uint32_t   idx = 0, dataCnt = 0, reqCnt = 0;
        MsgData_t* pMsg;
        FioReq_t*  pReq;
        uint16_t   pool;

        DD_COPY_BUFFER(&MINIDUMP->PoolInfo.Data1HostReqCnt, &gDataInfo.hostReqCnt, sizeof(DataInfo_t));
        for (pool = DMSG_POOL_FREE; pool < DMSG_POOL_COUNT; pool++)
        {
            MINIDUMP->PoolInfo.Data1MsgPoolCnt[pool] = gDataMsgInfo.msgCnt[pool];
            pMsg = gDataMsgInfo.head[pool];
            for (idx = 0; idx < gDataMsgInfo.msgCnt[pool]; idx++)
            {
                DD_COPY_BUFFER(&MINIDUMP->PoolInfo.Data1MsgData[dataCnt], pMsg, sizeof(MsgData_t));
                pMsg = pMsg->next;
                dataCnt++;
            }
        }

        for (pool = FIO_REQ_POOL_FREE; pool < FIO_REQ_POOL_COUNT; pool++)
        {
            MINIDUMP->PoolInfo.Data1FioReqCnt[pool] = gFioReqInfo->reqCnt[pool];
            pReq  = gFioReqInfo->head[pool];
            for (idx = 0; idx < gFioReqInfo->reqCnt[pool]; idx++)
            {
                DD_COPY_BUFFER(&MINIDUMP->PoolInfo.Data1FioData[reqCnt], pReq, sizeof(FioReq_t));
                pReq = pReq->next;
                reqCnt ++;
            }
        }
    #elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        BufferMsg_t*  pMsg;
        FioReq_t*     pReq;
        uint32_t      idx, MsgCnt = 0, reqCnt = 0;
        uint16_t      pool;

        for (pool = BMSG_POOL_FREE; pool < BMSG_POOL_COUNT; pool++)
        {
            MINIDUMP->PoolInfo.BufMsgPoolCnt[pool] = gBufferMsgInfo.msgCnt[pool];
            pMsg = gBufferMsgInfo.head[pool];
            for (idx = 0; idx < gBufferMsgInfo.msgCnt[pool]; idx++)
            {
                DD_COPY_BUFFER(&MINIDUMP->PoolInfo.BufMsgData[MsgCnt], pMsg, sizeof(MsgRW_t));
                pMsg = pMsg->next;
                MsgCnt++;
            }
        }

        for (pool = FIO_REQ_POOL_FREE; pool < FIO_REQ_POOL_COUNT; pool++)
        {
            MINIDUMP->PoolInfo.BufFioReqCnt[pool] = gFioReqInfo->reqCnt[pool];
            pReq  = gFioReqInfo->head[pool];
            for (idx = 0; idx < gFioReqInfo->reqCnt[pool]; idx++)
            {
                DD_COPY_BUFFER(&MINIDUMP->PoolInfo.BufFioData[reqCnt], pReq, sizeof(FioReq_t));
                pReq = pReq->next;
                reqCnt++;
            }
        }
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        MsgRW_t*  pMsg;
        FioReq_t* pReq;
        uint32_t  idx, MsgCnt = 0, reqCnt = 0;
        uint16_t  pool;

        for (pool = FMSG_POOL_FREE; pool < FMSG_POOL_COUNT; pool++)
        {
            MINIDUMP->PoolInfo.LutMsgPoolCnt[pool] = gLutMsgInfo.msgCnt[pool];
            pMsg = (MsgRW_t*)gLutMsgInfo.head[pool];
            for (idx = 0; idx < gLutMsgInfo.msgCnt[pool]; idx++)
            {
                DD_COPY_BUFFER(&MINIDUMP->PoolInfo.LutMsgData[MsgCnt], pMsg, sizeof(MsgRW_t));
                pMsg = pMsg->next;
                MsgCnt++;
            }
        }

        for (pool = FIO_REQ_POOL_FREE; pool < FIO_REQ_POOL_COUNT; pool++)
        {
            MINIDUMP->PoolInfo.LutFioReqCnt[pool] = gFioReqInfo->reqCnt[pool];
            pReq  = gFioReqInfo->head[pool];
            for (idx = 0; idx < gFioReqInfo->reqCnt[pool]; idx++)
            {
                DD_COPY_BUFFER(&MINIDUMP->PoolInfo.LutFioData[reqCnt], pReq, sizeof(FioReq_t));
                pReq = pReq->next;
                reqCnt++;
            }
        }
    #else
        #if (_CLUSTER_ != CLUSTER_ID2)
        uint32_t  cpuId  = (_CORE_);
        uint32_t  idx, dataCnt = 0;
        uint16_t  pool;
        uint32_t* pFioJobPoolCnt;
        FioJob_t* pFioJobData;
        FioJob_t* pJob;

        if      (cpuId == 0) {pFioJobPoolCnt = MINIDUMP->PoolInfo.Be0FioJobPoolCnt; pFioJobData = MINIDUMP->PoolInfo.Be0FioJobData;}
        else if (cpuId == 1) {pFioJobPoolCnt = MINIDUMP->PoolInfo.Be1FioJobPoolCnt; pFioJobData = MINIDUMP->PoolInfo.Be1FioJobData;}
        else if (cpuId == 3) {pFioJobPoolCnt = MINIDUMP->PoolInfo.Be3FioJobPoolCnt; pFioJobData = MINIDUMP->PoolInfo.Be3FioJobData;}

        for (pool = FIO_JOB_POOL_FREE; pool < FIO_JOB_POOL_COUNT; pool++)
        {
            pFioJobPoolCnt[pool] = gFioJobInfo->jobCnt[pool];
            pJob  = gFioJobInfo->head[pool];
            for (idx = 0; idx < gFioJobInfo->jobCnt[pool]; idx++)
            {
                DD_COPY_BUFFER(&pFioJobData[dataCnt], pJob, sizeof(FioJob_t));
                pJob = pJob->next;
                dataCnt++;
            }
        }
        #endif
    #endif
}
#endif

//-----------------------------------------------------------------------------
//  ########################### Full Dump #############################
//-----------------------------------------------------------------------------
#if (FULLDUMP_ENABLE)
//-----------------------------------------------------------------------------
/**
    @brief Debug dump fill HW register

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpRecord_FillNvmeHwReg (FullDump_t* pFullDump)
{
    DD_COPY_BUFFER(pFullDump->nvmeHwReg.nvmeCreg,   &rNvmeCreg,         NVME_CREG_SIZE);
    DD_COPY_BUFFER(pFullDump->nvmeHwReg.nvmeCmdf,   &rNvmeCmdf,         NVME_CMDF_SIZE);
    DD_COPY_BUFFER(pFullDump->nvmeHwReg.nvmeBsrm,   &rNvmeBsrm,         NVME_BSRM_SIZE);
    DD_COPY_BUFFER(pFullDump->nvmeHwReg.nvmeCsrm,   &rNvmeCsrm,         NVME_CSRM_SIZE);
    DD_COPY_BUFFER(pFullDump->nvmeHwReg.nvmeDatm,   &rNvmeDatm,         NVME_DATM_SIZE);
    DD_COPY_BUFFER(pFullDump->nvmeHwReg.nvmeQarb,   &rNvmeQarb,         NVME_QARB_SIZE);
    DD_COPY_BUFFER(pFullDump->nvmeHwReg.nvmePktm,   &rNvmePktm,         NVME_PKTM_SIZE);
    DD_COPY_BUFFER(pFullDump->nvmeHwReg.nvmeStsm,   &rNvmeStsm,         NVME_STSM_SIZE);
    DD_COPY_BUFFER(pFullDump->nvmeHwReg.nvmeCent,   &rNvmeCent,         NVME_CENT_SIZE);
    DD_COPY_BUFFER(pFullDump->nvmeHwReg.nvmeFwscqe, &rNvmeFwscqe,       NVME_FWSCQE_SIZE);
    DD_COPY_BUFFER(pFullDump->nvmeHwReg.nvmeMi,     &rNvmeMi,           NVME_MI_SIZE);
    DD_COPY_BUFFER(pFullDump->nvmeHwReg.nvmeCtrler, &rNvmeController,   NVME_CONTROLLER_SIZE);
    DD_COPY_BUFFER(pFullDump->nvmeHwReg.nvmeBitmap, &rNvmeBitmap,       NVME_BITMAP_SIZE);

    DD_COPY_BUFFER(&pFullDump->nvmeHwReg.nvmeHwll[0],    &rNvmeHwll,        0x6c);
    DD_COPY_BUFFER(&pFullDump->nvmeHwReg.nvmeHwll[0x70], &rNvmeHwll+0x70,   0x08);
    DD_COPY_BUFFER(&pFullDump->nvmeHwReg.nvmeHwll[0x80], &rNvmeHwll+0x80,   0x0c);
    DD_COPY_BUFFER(&pFullDump->nvmeHwReg.nvmeHwll[0x90], &rNvmeHwll+0x90,   0x14);
}
#endif

//-----------------------------------------------------------------------------
//  ########################### Plp exception dump #############################
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
DRAM_CODE static void DebugDumpRecord_FillPlpExDumpHeader(void)
{
    PlpExDumpHeader_t* pPlpExDumpHeader = &(PLPEXDUMP->d.PlpExDumpHeader);
    #if (LOADER != DISABLE)
    uint64_t           pos    = 0;
    #else
    uint64_t           pos    = HalTimer_GetElapsedTimeSec(smTimeStampMs); //Need check
    #endif
    char*              reason = "PLP WDT TIMEOUT";
    pPlpExDumpHeader->powerOnSeconds[0] = U64_TO_U32_L(pos);
    pPlpExDumpHeader->powerOnSeconds[1] = U64_TO_U32_H(pos);
    pPlpExDumpHeader->signature = PLPEXDUMP_SIGNATURE;
    pPlpExDumpHeader->version   = PLPEXDUMP_VERSION;
    pPlpExDumpHeader->cpuID     = _CPU_FUNC_;
    #if (LOADER  == DISABLE)
    pPlpExDumpHeader->status    = smSrsVucInfo.operationMode;
    #else
    pPlpExDumpHeader->status    = BYTE_MASK;
    #endif
    MEM_COPY((void*)&pPlpExDumpHeader->fwRevision[0], _SRC_REV_, 16);
    MEM_COPY((void*)&pPlpExDumpHeader->reason[0], reason, 15);
}
#endif

DRAM_CODE static void DebugDumpRecord_FillPlpExDumpStackData(uint8_t type)
{
    PlpExDumpStackData_t* pStackData = &(PLPEXDUMP->d.stackData[0]);
    uint8_t               cpuId      = ((HalCpu_GetClusterId() << 2) + HalCpu_GetCoreId());

    pStackData[cpuId].Line          = gLine;
    pStackData[cpuId].ReturnAddress = gReturnAddress;
    pStackData[cpuId].StackPointer  = gStackPointer;

    MEM_COPY((void*)&(pStackData[cpuId].FileName[0]),  (void*)&(gFileName[0]), 32);
    if (gStackPointer != DWORD_MASK)
    {
        MEM_COPY((void*)&(pStackData[cpuId].StackData[0]), (void*)gStackPointer, 128);
    }
}
#if (LOADER  == DISABLE)
DRAM_CODE static void DebugDumpRecord_FillPlpExDumpIpcSqCqMgr(void)
{
    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
    // cq
    uint8_t cqIdx = 0;
    for (uint8_t idx = cDa0Hp_CqIoCmd; idx <= cBufHp_CqIoCmd; idx++)
    {
        DD_COPY_BUFFER(&(PLPEXDUMP->d.IpcCqMgr.IpcCqMgrHost[cqIdx++]), gPpIpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
    }
    for (uint8_t idx = cBufferHp_CqPlpMrk; idx <= cExHp_CqPlpMrk; idx++)
    {
        DD_COPY_BUFFER(&(PLPEXDUMP->d.IpcCqMgr.IpcCqMgrHost[cqIdx++]), gPpIpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
    }
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
    uint8_t sqIdx = 0, cqIdx = 0;
    // sq
    for (uint8_t idx = cDa0Hp_SqIoCmd; idx <= cDa0B2_SqReqCmd; idx++)
    {
        DD_COPY_BUFFER(&(PLPEXDUMP->d.IpcSqMgr.IpcSqMgrData0[sqIdx++]), gDa0IpccSqMgr[idx], sizeof(HalFwQueueMgr64B_t));
    }
    DD_COPY_BUFFER(&PLPEXDUMP->d.IpcSqMgr.IpcSqMgrData0[sqIdx++], gDa0IpccSqMgr[cDa0Hp_SqPlpMrk], sizeof(HalFwQueueMgr64B_t));

    // cq
    for (uint8_t idx = cLutDa0_CqIoCmd; idx <= cB2Da0_CqReqCmd; idx++)
    {
        DD_COPY_BUFFER(&(PLPEXDUMP->d.IpcCqMgr.IpcCqMgrData0[cqIdx++]), gDa0IpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
    }
    #elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    uint8_t sqIdx = 0, cqIdx = 0;

    // sq
    for (uint8_t idx = cBufferLut_SqIoCmd; idx <= cBufferB2_SqIoCmd; idx++)
    {
        if (idx == cBufferHp_SqIoCmd) continue;
        DD_COPY_BUFFER(&(PLPEXDUMP->d.IpcSqMgr.IpcSqMgrBuffer[sqIdx++]), gBufferIpccSqMgr[idx], sizeof(HalFwQueueMgr64B_t));
    }
    DD_COPY_BUFFER(&(PLPEXDUMP->d.IpcSqMgr.IpcSqMgrBuffer[sqIdx++]), gBufferIpccSqMgr[cBufferHp_SqPlpMrk], sizeof(HalFwQueueMgr64B_t));

    // cq
    for (uint8_t idx = cLutBuffer_CqIoCmd; idx <= cB2Buffer_CqReqDone; idx++)
    {
        if (idx == cHpBuffer_CqGcReq) continue;
        DD_COPY_BUFFER(&(PLPEXDUMP->d.IpcCqMgr.IpcCqMgrBuffer[cqIdx++]), gBufferIpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
    }
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
    uint8_t sqIdx = 0, cqIdx = 0;
    // sq
    for (uint8_t idx = cDa1Hp_SqIoCmd; idx <= cDa1B2_SqReqCmd; idx++)
    {
        DD_COPY_BUFFER(&(PLPEXDUMP->d.IpcSqMgr.IpcSqMgrData1[sqIdx++]), gDa1IpccSqMgr[idx], sizeof(HalFwQueueMgr64B_t));
    }
    DD_COPY_BUFFER(&PLPEXDUMP->d.IpcSqMgr.IpcSqMgrData1[sqIdx++], gDa1IpccSqMgr[cDa1Hp_SqPlpMrk], sizeof(HalFwQueueMgr64B_t));

    // cq
    for (uint8_t idx = cLutDa1_CqIoCmd; idx <= cB2Da1_CqReqCmd; idx++)
    {
        DD_COPY_BUFFER(&(PLPEXDUMP->d.IpcCqMgr.IpcCqMgrData1[cqIdx++]), gDa1IpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
    }
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    uint8_t sqIdx = 0, cqIdx = 0;
    // sq
    for (uint8_t idx = cLutHp_SqIoCmd; idx <= cLutHp_SqPlpMrk; idx++)
    {
        DD_COPY_BUFFER(&(PLPEXDUMP->d.IpcSqMgr.IpcSqMgrLut[sqIdx++]), gLutIpccSqMgr[idx], sizeof(HalFwQueueMgr64B_t));
    }
    // cq
    for (uint8_t idx = cBuffer2Lut_CqIoCmd; idx <= cB22Lut_CqReqDone; idx++)
    {
        DD_COPY_BUFFER(&(PLPEXDUMP->d.IpcCqMgr.IpcCqMgrLut[cqIdx++]), gLutIpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
    }
    #elif (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
    DD_COPY_BUFFER(&(PLPEXDUMP->d.IpcSqMgr.IpcSqMgrAdmin), gAdminIpccSqMgr[cAdHp_SqPlpMrk], sizeof(HalFwQueueMgr64B_t));
    #elif (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
    DD_COPY_BUFFER(&(PLPEXDUMP->d.IpcSqMgr.IpcSqMgrExtra), gExIpccSqMgr[cExHp_SqPlpMrk], sizeof(HalFwQueueMgr64B_t));
    #else
    uint32_t cpuId  = HalCpu_GetCoreId();
    uint8_t  sqIdx = 0, cqIdx = 0;
    HalFwQueueMgr64B_t* pIpcSqMgr = NULL;
    HalFwQueueMgr64B_t* pIpcCqMgr = NULL;

    pIpcSqMgr = &(PLPEXDUMP->d.IpcSqMgr.IpcSqMgrMedia[0]);
    pIpcCqMgr = &(PLPEXDUMP->d.IpcCqMgr.IpcCqMgrMedia[0]);
    if      (cpuId == 0) {sqIdx = 0; cqIdx = 0;}
    else if (cpuId == 1) {sqIdx = 1; cqIdx = 1;}
    else if (cpuId == 3) {sqIdx = 2; cqIdx = 2;}
    // sq
    for (uint8_t idx = cBeDa1_SqReqCmd; idx <= cBeBuffer_SqReqCmd; idx++)
    {
        DD_COPY_BUFFER(&pIpcSqMgr[sqIdx], gBeIpccSqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        sqIdx += 3;
    }
    DD_COPY_BUFFER(&pIpcSqMgr[sqIdx], gBeIpccSqMgr[cBeHp_SqPlpMrk], sizeof(HalFwQueueMgr64B_t));

    // cq
    for (uint8_t idx = cDa0Be_CqReqCmd; idx <= cBufferBe_CqReqCmd; idx++)
    {
        DD_COPY_BUFFER(&pIpcCqMgr[cqIdx], gBeIpccCqMgr[idx], sizeof(HalFwQueueMgr64B_t));
        cqIdx += 3;
    }
    #endif
}

DRAM_CODE static void DebugDumpRecord_FillPlpExDumpPoolInfo(void)
{
    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
        PLPEXDUMP->d.PoolInfo.HostReqD0Cnt  = gHostProMgr.hostProcReqCnt[cData0Command];
        PLPEXDUMP->d.PoolInfo.HostReqD1Cnt  = gHostProMgr.hostProcReqCnt[cData1Command];
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        uint32_t   idx = 0;
        MsgData_t* pMsg;
        FioReq_t*  pReq;
        uint16_t   pool;

        PLPEXDUMP->d.PoolInfo.Data0HostReqCnt  = gDataInfo.hostReqCnt;
        PLPEXDUMP->d.PoolInfo.Data0HostReleCnt = gDataInfo.hostReleCnt;
        PLPEXDUMP->d.PoolInfo.Data0DataXferCnt = gDataInfo.dataXferCnt;
        PLPEXDUMP->d.PoolInfo.Data0McodReqCnt  = gDataInfo.mcodReqCnt;
        PLPEXDUMP->d.PoolInfo.Data0TaaReqCnt   = gDataInfo.taaReqCnt;
        PLPEXDUMP->d.PoolInfo.Data0MediaReqCnt = gDataInfo.mediaReqCnt;
        PLPEXDUMP->d.PoolInfo.Data0ReqBeCnt[0] = gDataInfo.reqBeCnt[0];
        PLPEXDUMP->d.PoolInfo.Data0ReqBeCnt[1] = gDataInfo.reqBeCnt[1];
        PLPEXDUMP->d.PoolInfo.Data0ReqBeCnt[2] = gDataInfo.reqBeCnt[2];

        for (pool = DMSG_POOL_FREE; pool < DMSG_POOL_COUNT; pool++)
        {
            PLPEXDUMP->d.PoolInfo.Data0MsgPoolCnt[pool] = gDataMsgInfo.msgCnt[pool];
            pMsg = gDataMsgInfo.head[pool];
            if (gDataMsgInfo.msgCnt[pool])
            {
                // Recored the first msg in pool
                DD_COPY_BUFFER(&PLPEXDUMP->d.PoolInfo.Data0MsgData[pool], pMsg, sizeof(MsgData_t));
            }
        }

        for (pool = FIO_REQ_POOL_FREE; pool < FIO_REQ_POOL_COUNT; pool++)
        {
            PLPEXDUMP->d.PoolInfo.Data0FioReqCnt[pool] = gFioReqInfo->reqCnt[pool];
            pReq  = gFioReqInfo->head[pool];
            if (gFioReqInfo->reqCnt[pool])
            {
                // Recored the first FIO in pool
                DD_COPY_BUFFER(&MINIDUMP->PoolInfo.Data0FioData[pool * (sizeof(FioReq_t) / sizeof(uint32_t))], pReq, sizeof(FioReq_t));
            }
        }
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
        uint32_t   idx = 0;
        MsgData_t* pMsg;
        FioReq_t*  pReq;
        uint16_t   pool;

        PLPEXDUMP->d.PoolInfo.Data1HostReqCnt  = gDataInfo.hostReqCnt;
        PLPEXDUMP->d.PoolInfo.Data1HostReleCnt = gDataInfo.hostReleCnt;
        PLPEXDUMP->d.PoolInfo.Data1DataXferCnt = gDataInfo.dataXferCnt;
        PLPEXDUMP->d.PoolInfo.Data1McodReqCnt  = gDataInfo.mcodReqCnt;
        PLPEXDUMP->d.PoolInfo.Data1TaaReqCnt   = gDataInfo.taaReqCnt;
        PLPEXDUMP->d.PoolInfo.Data1MediaReqCnt = gDataInfo.mediaReqCnt;
        PLPEXDUMP->d.PoolInfo.Data1ReqBeCnt[0] = gDataInfo.reqBeCnt[0];
        PLPEXDUMP->d.PoolInfo.Data1ReqBeCnt[1] = gDataInfo.reqBeCnt[1];
        PLPEXDUMP->d.PoolInfo.Data1ReqBeCnt[2] = gDataInfo.reqBeCnt[2];

        for (pool = DMSG_POOL_FREE; pool < DMSG_POOL_COUNT; pool++)
        {
            PLPEXDUMP->d.PoolInfo.Data1MsgPoolCnt[pool] = gDataMsgInfo.msgCnt[pool];
            pMsg = gDataMsgInfo.head[pool];
            if (gDataMsgInfo.msgCnt[pool])
            {
                // Recored the first msg in pool
                DD_COPY_BUFFER(&PLPEXDUMP->d.PoolInfo.Data1MsgData[pool], pMsg, sizeof(MsgData_t));
            }
        }

        for (pool = FIO_REQ_POOL_FREE; pool < FIO_REQ_POOL_COUNT; pool++)
        {
            PLPEXDUMP->d.PoolInfo.Data1FioReqCnt[pool] = gFioReqInfo->reqCnt[pool];
            pReq  = gFioReqInfo->head[pool];
            if (gFioReqInfo->reqCnt[pool])
            {
                // Recored the first FIO in pool
                DD_COPY_BUFFER(&MINIDUMP->PoolInfo.Data1FioData[pool * (sizeof(FioReq_t) / sizeof(uint32_t))], pReq, sizeof(FioReq_t));
            }
        }
    #elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        BufferMsg_t*  pMsg;
        FioReq_t*     pReq;
        uint32_t      idx, MsgCnt = 0, reqCnt = 0;
        uint16_t      pool;

        for (pool = BMSG_POOL_FREE; pool < BMSG_POOL_COUNT; pool++)
        {
            PLPEXDUMP->d.PoolInfo.BufMsgPoolCnt[pool] = gBufferMsgInfo.msgCnt[pool];
            pMsg = gBufferMsgInfo.head[pool];
            if (gBufferMsgInfo.msgCnt[pool])
            {
                DD_COPY_BUFFER(&PLPEXDUMP->d.PoolInfo.BufMsgData[MsgCnt], pMsg, sizeof(BufferMsg_t));
            }
        }

        for (pool = FIO_REQ_POOL_FREE; pool < FIO_REQ_POOL_COUNT; pool++)
        {
            PLPEXDUMP->d.PoolInfo.BufFioReqCnt[pool] = gFioReqInfo->reqCnt[pool];
            pReq  = gFioReqInfo->head[pool];
            if (gFioReqInfo->reqCnt[pool])
            {
                DD_COPY_BUFFER(&PLPEXDUMP->d.PoolInfo.BufFioData[pool * (sizeof(FioReq_t) / sizeof(uint32_t))], pReq, sizeof(FioReq_t));
            }
        }
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        MsgRW_t*  pMsg;
        FioReq_t* pReq;
        uint32_t  idx, MsgCnt = 0, reqCnt = 0;
        uint16_t  pool;

        for (pool = FMSG_POOL_FREE; pool < FMSG_POOL_COUNT; pool++)
        {
            PLPEXDUMP->d.PoolInfo.LutMsgPoolCnt[pool] = gLutMsgInfo.msgCnt[pool];
            pMsg = (MsgRW_t*)gLutMsgInfo.head[pool];
            if (gLutMsgInfo.msgCnt[pool])
            {
                DD_COPY_BUFFER(&PLPEXDUMP->d.PoolInfo.LutMsgData[MsgCnt], pMsg, sizeof(MsgRW_t));
            }
        }

        for (pool = FIO_REQ_POOL_FREE; pool < FIO_REQ_POOL_COUNT; pool++)
        {
            PLPEXDUMP->d.PoolInfo.LutFioReqCnt[pool] = gFioReqInfo->reqCnt[pool];
            pReq  = gFioReqInfo->head[pool];
            if (gFioReqInfo->reqCnt[pool])
            {
                DD_COPY_BUFFER(&PLPEXDUMP->d.PoolInfo.LutFioData[pool * (sizeof(FioReq_t) / sizeof(uint32_t))], pReq, sizeof(FioReq_t));
            }
        }
    #else
        #if (_CLUSTER_ != CLUSTER_ID2)
        uint32_t  cpuId  = HalCpu_GetCoreId();
        uint32_t  idx, dataCnt = 0;
        uint16_t  pool;
        uint32_t* pFioJobPoolCnt;
        uint32_t* pFioJobData;
        FioJob_t* pJob;

        if      (cpuId == 0) {pFioJobPoolCnt = PLPEXDUMP->d.PoolInfo.Be0FioJobPoolCnt; pFioJobData = PLPEXDUMP->d.PoolInfo.Be0FioJobData;}
        else if (cpuId == 1) {pFioJobPoolCnt = PLPEXDUMP->d.PoolInfo.Be1FioJobPoolCnt; pFioJobData = PLPEXDUMP->d.PoolInfo.Be1FioJobData;}
        else if (cpuId == 3) {pFioJobPoolCnt = PLPEXDUMP->d.PoolInfo.Be3FioJobPoolCnt; pFioJobData = PLPEXDUMP->d.PoolInfo.Be3FioJobData;}

        for (pool = FIO_JOB_POOL_FREE; pool < FIO_JOB_POOL_COUNT; pool++)
        {
            pFioJobPoolCnt[pool] = gFioJobInfo->jobCnt[pool];
            pJob = gFioJobInfo->head[pool];
            if (gFioJobInfo->jobCnt[pool])
            {
                DD_COPY_BUFFER(&pFioJobData[pool * (sizeof(FioJob_t) / sizeof(uint32_t))], pJob, sizeof(FioJob_t));
            }
        }
        #endif
    #endif
}
#endif
DRAM_CODE static void DebugDumpRecord_FillPlpExDumpPlpVar(void)
{
    #if   (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    PLPEXDUMP->d.PlpVariables.PlpVariableBuffer.PlpRaidReadBMP       = gPlpRaidReadBMP;
    PLPEXDUMP->d.PlpVariables.PlpVariableBuffer.PlpBufferMediaReqCnt = gPlpBufferMediaReqCnt;
    PLPEXDUMP->d.PlpVariables.PlpVariableBuffer.PlpHostDataCnt       = gPlpHostDataCnt;
    PLPEXDUMP->d.PlpVariables.PlpVariableBuffer.PlpMediaReqCnt[0]    = gPlpMediaReqCnt[0];
    PLPEXDUMP->d.PlpVariables.PlpVariableBuffer.PlpMediaReqCnt[1]    = gPlpMediaReqCnt[1];
    PLPEXDUMP->d.PlpVariables.PlpVariableBuffer.PlpMediaReqCnt[2]    = gPlpMediaReqCnt[2];

    DD_COPY_BUFFER(&PLPEXDUMP->d.PlpVariables.PlpVariableBuffer.PlpP2LDCnt[0],   &gPlpP2LDCnt[0], MAX_STREAM_NUM);
    DD_COPY_BUFFER(&PLPEXDUMP->d.PlpVariables.PlpVariableBuffer.PlpP2LICnt[0],   &gPlpP2LICnt[0], MAX_STREAM_NUM);
    DD_COPY_BUFFER(&PLPEXDUMP->d.PlpVariables.PlpVariableBuffer.PlpSPORInfo[0],  &gPlpSPORInfo  , sizeof(PlpSPORInfo_t));
    DD_COPY_BUFFER(&PLPEXDUMP->d.PlpVariables.PlpVariableBuffer.PlpStateInfo[0], &gPlpStateInfo , sizeof(PlpStateInfo_t));
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    // PLPEXDUMP->d.PlpVariables.PlpVariableLut.PlpLutMediaReqCnt = gPlpLutMediaReqCnt;
    PLPEXDUMP->d.PlpVariables.PlpVariableLut.PlpMediaReqCnt[0] = gPlpMediaReqCnt[0];
    PLPEXDUMP->d.PlpVariables.PlpVariableLut.PlpMediaReqCnt[1] = gPlpMediaReqCnt[1];
    PLPEXDUMP->d.PlpVariables.PlpVariableLut.PlpMediaReqCnt[2] = gPlpMediaReqCnt[2];

    DD_COPY_BUFFER(&PLPEXDUMP->d.PlpVariables.PlpVariableLut.LogQueueMgr[0], &gLogQueueMgr, sizeof(FtlLogQueueMgr_t));
    DD_COPY_BUFFER(&PLPEXDUMP->d.PlpVariables.PlpVariableLut.PlpSPORInfo[0], &gPlpSPORInfo, sizeof(PlpSPORInfo_t));

    // Shared Memory
    PLPEXDUMP->d.PlpVariables.PlpVariableShared.GcLastBufIdx = smGcLastBufIdx;
    PLPEXDUMP->d.PlpVariables.PlpVariableShared.PlpSporStage = smPlpSporStage;

    DD_COPY_BUFFER(&PLPEXDUMP->d.PlpVariables.PlpVariableShared.PlpTickPloss[0], &smPlpTickPloss, sizeof(TimerTick_t));
    DD_COPY_BUFFER(&PLPEXDUMP->d.PlpVariables.PlpVariableShared.FtlRaidGroup[0], &smFtlRaidGroup[0], 6);
    DD_COPY_BUFFER(&PLPEXDUMP->d.PlpVariables.PlpVariableShared.PlpCoreStat[0],  &smPlpCoreStat[0], 10);
    DD_COPY_BUFFER(&PLPEXDUMP->d.PlpVariables.PlpVariableShared.PlpBeCheck[0],   &smPlpBeCheck[0], 3);
    #endif
}

DRAM_CODE static void DebugDumpRecord_FillPlpExDumpGcVar(void)
{
    #if   (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    PLPEXDUMP->d.GcVariables.GcVariablesBuffer.P2LPendJobCount = gP2LPendJobCount[cP2lWaitAcrJob];

    DD_COPY_BUFFER(&PLPEXDUMP->d.GcVariables.GcVariablesBuffer.GcActInfo[0],        &gGcActInfo,                      sizeof(GcActInfo_t));
    DD_COPY_BUFFER(&PLPEXDUMP->d.GcVariables.GcVariablesBuffer.GcBufMgr_freeBmp[0],  gGcBufMgr.freeBmp,               sizeof(uint32_t) * GC_IDX_GROUP_NUM);
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    DD_COPY_BUFFER(&PLPEXDUMP->d.GcVariables.GcVariablesLut.GcActInfo,              &gGcActInfo,              sizeof(GcActInfo_t));
    DD_COPY_BUFFER(&PLPEXDUMP->d.GcVariables.GcVariablesLut.AcrTaaBufMgr[0],        &gAcrTaaBufMgr,           sizeof(AcrTaaBuf_t));
    DD_COPY_BUFFER(&PLPEXDUMP->d.GcVariables.GcVariablesLut.GcL2pMsgInfo_msgCnt[0], &gGcL2pMsgInfo.msgCnt[0], sizeof(uint32_t) * GC_MSG_POOL_COUNT);
    #endif
}

DRAM_CODE void DebugDumpRecord_FillPlpExDump(void)
{
    // Header
    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
    DebugDumpRecord_FillPlpExDumpHeader();
    #endif

    // ARM registers

    #if (_CLUSTER_ != CLUSTER_ID2)
        DebugDumpRecord_FillR13ToR15(NULL, NULL, (uint8_t*)(&PLPEXDUMP->d.CpuR8_regDump[0]));
        DebugDumpRecord_FillR8RegC0 ((uint8_t*)(&PLPEXDUMP->d.CpuR8_regDump[0]));
        DebugDumpRecord_FillR8RegC1 ((uint8_t*)(&PLPEXDUMP->d.CpuR8_regDump[0]));
        DebugDumpRecord_FillR8RegC5 ((uint8_t*)(&PLPEXDUMP->d.CpuR8_regDump[0]));
        DebugDumpRecord_FillR8RegC6 ((uint8_t*)(&PLPEXDUMP->d.CpuR8_regDump[0]));
        DebugDumpRecord_FillR8RegC9 ((uint8_t*)(&PLPEXDUMP->d.CpuR8_regDump[0]));
        DebugDumpRecord_FillR8RegC13((uint8_t*)(&PLPEXDUMP->d.CpuR8_regDump[0]));
        DebugDumpRecord_FillR8RegC15((uint8_t*)(&PLPEXDUMP->d.CpuR8_regDump[0]));
        #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
            DebugDumpRecord_FillHWReg(DebugPlpEx);
        #endif
    #else
        DebugDumpRecord_FillR13ToR15(NULL, NULL, (uint8_t*)(&PLPEXDUMP->d.CpuM7_regDump[0]));
        DebugDumpRecord_FillM7ARMReg((uint8_t*)(&PLPEXDUMP->d.CpuM7_regDump[0]));
    #endif

    // Stack data
    DebugDumpRecord_FillPlpExDumpStackData(DebugPlpEx);

    #if (LOADER  == DISABLE)
    // IpcSqCqMgr
    DebugDumpRecord_FillPlpExDumpIpcSqCqMgr();

    // Pool information
    DebugDumpRecord_FillPlpExDumpPoolInfo();
    #endif

    // PLP variables
    DebugDumpRecord_FillPlpExDumpPlpVar();

    // GC variables
    DebugDumpRecord_FillPlpExDumpGcVar();
}
