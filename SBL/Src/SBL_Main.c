/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

/***********************************************************************************
 *
 *  @file LoaderMain.c
 *
 *  Main module of the in circuit emulator loader
 *
 ***********************************************************************************/

/***********************************************************************************
 *                                                                                 *
 *  Dependencies                                                                   *
 *                                                                                 *
 ***********************************************************************************/
#include "AutoInit.h"
#include "TargetRef.h"
#include "MemoryMapR8.h"
#include "FirmwareConfig.h"
#include "LoaderMonitor.h"
#include "Cpu.h"
#include "HalCpu.h"
#include "Clock.h"
#include "Mpu.h"
#include "Debug.h"
#include "Timer.h"
#include "Uart.h"
#include "HalSflash.h"
#include "Dram.h"
#include "HalDdr.h"
#include "MemAlloc.h"
#include "SharedVarsSoc.h"
#include "RegApb.h"
#include "LoaderFirmwareImage.h"
#include "HalApb.h"
#include "DeviceTypes.h"
#include "DeviceProperty.h"

#include "SysTypes.h"
#include "ErrorCodes.h"
#include "FirmwareImageDataTypes.h"
#include "TimBlock.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#if (CHK_FW_TYPE(FW_MAF))
#include "MstTool.h"
#endif
#include "SysInfoInit.h"
#include "FclMgr.h"
#include "FclLibFctInit.h"
#include "HalIrq.h"
#include "SharedVarsApi.h"
#include "Cache.h"
#include "Media.h"
#include "MediaSsdMgr.h"
#include "DeviceProperty.h"
#include "ScreeningParameter.h"

#include "HalPmu.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif

#include "FirmwareImage.h"
#include "LoaderFirmwareImage.h"
#include "Secure.h"
#include "PciePhy.h"
#include "NvmeMi.h"
#include "TraceLogRecord.h"
#include "TraceLogPub.h"
#include "DebugDump.h"
#include "Svc.h"
/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
const init_ep_t ATTR_USED ATTR_SECTION(.sysinit) _init_start = 0;
const init_ep_t ATTR_USED ATTR_SECTION(.sysinit.z) _init_end = 0;

DTCM_DATA FclCmdMgr_t     gFclCmdMgr;
DTCM_DATA FclLibEcuLdpcSchManager_t gLdpcSchManager;
/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static void MemAllocator_OneTimeInit(void);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief  One time initialization for core modules.\n

        - Serial Flash module\n
        - IRQ(Interrupt Request) modue\n
        - IPC(Inter Process Comuniation) module\n
        - Kernel and Kernel Synchronization objects\n
        - Create tasks\n

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void OneTimeInit(void)
{
    unsigned int *p = ((unsigned int *) &_init_start) + 1;

    /*
     * Please search DEFINE_INIT_ENTRY in all source files for all
     * initialization code being called below.
     */
    while (p != (unsigned int *) &_init_end)
    {
        Debug_Log(cLogCommon, cLogInfo,("R8 Cluster-%d Core-%d One-time initializing @ 0x%X\n", HalCpu_GetClusterId(),HalCpu_GetCoreId(), p));
        ((init_ep_t)(*p))();
        p++;
    }

    #if (_MEDIA_==MEDIA_NAND)
    gFclCmdUsedCnt = 0;
    #endif
}
/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/
extern uint8_t gSecurityFailFlag;
extern uint8_t gFclSecureBootFail;
extern uint8_t gSblSecureBootFail;

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
  @brief  Main function of the loader

  @param[in]  void

  @return     int
**/
//-----------------------------------------------------------------------------
#include "Fio.h"
int main (void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    InitBootMode_t initBootMode = pFwCfg->bootMode;
    /// 0. Init the firmware configration data.
    // FirmwareConfig_OneTimeInit();

    /// 1. Spin lock one time initialization.
    HalCpu_OneTimeInit(SPIN_LOCK_R8_ADDR); // @SDK5.2 Need to Sync Later

    /// 1. CPU one time initialization.
    Cpu_OneTimeInit(GLOBAL_MONITOR_BAR);

    /// 2. Uart and debug log initialization.

    Uart_OneTimeInit(UART_BAUDRATE_SBL);

    Debug_OneTimeInit(NULL, 0);
    GetBootMode();

#if ((CHK_FW_TYPE(FW_MAF)) || (UART_LOG_ENABLE == DISABLE))
    Debug_BufferOutCtrl(DISABLE);
#endif
    /// 3. Set up PLL and clock, only for the SOC platform.
    // Clock_OneTimeInit();

    /// 4. Setup the timer for delay counter.
    HalTimer_OneTimeInit(GLOBAL_TIMER_FREQ_HZ);

    /// 5. SPI flash initializaion
    ///TODO:
    // HalSflash_OnetimeInit();

    /// 6. DDR one time initialization.
    // Dram_OneTimeInit((DramParamTable_t*)&DDR_Config[0]);
    
    /* Tracelog */
    TraceLogRecord_OneTimeInit();
    TraceLogRecord_WindowAddrInitialSet(initBootMode);
    TraceLogPub_OneTimeInit();
    DebugDump_AddInitCnt();

    Debug_Log(cLogMonitor, cLogInfo, ("SBL initMode:%x\n", initBootMode));

    if (initBootMode == cInitBootCold || initBootMode == cInitBootColdFAMode)
    {
        /// 7. Setup dynamic memory allocator.
        MemAllocator_OneTimeInit();

        /// 8. Read flash para

        FIO_OneTimeInit();

        /// 9. Init nand flash
        // OneTimeInit();

        //   |  |
        //   |  |
        //  \|  |/
        //   \  /
        //    \/

        ///  9. Firmware one time initialization.
        SharedVarsApi_OneTimeInit();
        Cache_OneTimeInit();
        MediaSsdMgr_OneTimeInit();
        Fcl_Init();
        FclLibFctInit();
        Media_ManualOneTimeInit();
        SyIn_OneTimeInit(0);
        devProp_OnetimeInit();
        #if (CHK_FW_TYPE(FW_NORMAL))
        if(!pFwCfg->reserve0[0])
        {
            Pcie_Enhance_PhyOneTimeInit();
        }
        #endif
    }

#if (SYSINFO_TRACELOG_ENABLE == ENABLE)
    TraceLogSIBootInfo_t traceLogSIBootInfo = {0};
    traceLogSIBootInfo.bootMode = BIT(pFwCfg->bootMode);
    traceLogSIBootInfo.initTimesCnt = SYSINFO->d.MiscData.d.totalInitCnt;
    TRACELOG_RECORD_INFO(cTrSIBootStatus, &traceLogSIBootInfo, sizeof(TraceLogSIBootInfo_t));
#endif
    pFwCfg->reserve0[0] = false;
    pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
    Svc_TraceLogSvcMsg(pFwCfg->svcRtnSts);
#if (CHK_FW_TYPE(FW_MAF))
    MFG_OneTimeInit();
    Plp_OneTimeInit(0);
    ScreeningProp_OnetimeInit();
#endif

#if (CHK_FW_TYPE(FW_MAF))
    Debug_Log(cLogMonitor, cLogInfo, ("Enter MF UART\n"));
    MEM_CLR((void*)HW_DDR_R8DWFW_ADDR, HW_DDR_DWFW_SIZE);
    MST_ServiceLoop();
#else
    if (!gFclSecureBootFail)
        FirmwareImage_BootFw(initBootMode);
    // FirmwareImage_BootFromNor();
#endif

    gSecurityFailFlag = TRUE;
    NvmeMi_LoaderOneTimeInit();
    #if(_FWSIGN_ == FWSIGN_AES)
    if (gFclSecureBootFail || gSblSecureBootFail)
    {
        Debug_Log(cLogNvmeMI, cLogError, ("[SBL]Security failed! Send new FW by SMBus\n"));
    }
    #endif

    /// 10. Display the monitor menu.
    Mon_LoaderMonitor();

    return 0;
}

//-----------------------------------------------------------------------------
/**
    @brief  One time initialization for free memory buffer for dynamic allocator.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void MemAllocator_OneTimeInit(void)
{
    extern unsigned int Image$$SBL_USED_LAST$$ZI$$Limit;
    extern unsigned int Image$$SBL_LAST$$Base;
    /// R8 DTCM
    extern unsigned int Image$$DTCM_USED_LAST$$ZI$$Limit;
    extern unsigned int Image$$DTCM_LAST$$Base;
    // IDS
    extern unsigned int Image$$IDS_USED_LAST$$ZI$$Limit;
    extern unsigned int Image$$IDS_LAST$$Base;

    uint32_t size;

    void* base = NULL;
    void* end = NULL;

    Debug_Log(cLogMonitor, cLogDebug, ("MemAllocator_OneTimeInit: init Start\n"));

    base = (void*)((uint32_t)(HW_DDR_R8SHALLOC_ADDR - HW_DDR_M7SH_ALLOC_SIZE));
    end = (void*)((uint32_t)(base + HW_DDR_M7SH_ALLOC_SIZE));

    // DDR Allocater Initial
    Mem_AllocInit();
    InitAllocatorAo(&DDR_ALLOCATOR, base, end);

    /// R8 DTCM memory dynamic alloctor setup.
    base = (void*)((uint32_t)(&Image$$DTCM_USED_LAST$$ZI$$Limit) + sizeof(AllocatorAo_t));
    end = (void*)&Image$$DTCM_LAST$$Base;
    InitAllocatorAo(&dtcmAllocatorAo, (void*)base, (void*)end);

    base = (void*)((uint32_t)(&Image$$IDS_USED_LAST$$ZI$$Limit) + sizeof(AllocatorAo_t));
    end = (void*)&Image$$IDS_LAST$$Base;
    /// Setup IDS memory for dynamic memory allocation
    InitAllocatorAo(&IDS_ALLOCATOR, (void*)base, (void*)end);

    Debug_Log(cLogMonitor, cLogInfo, ("DDR|0x%x DTCM|0x%x IDS|0x%x\n", ((AllocatorAo_t*)&DDR_ALLOCATOR)->pFreeBufBase, ((AllocatorAo_t*)&dtcmAllocatorAo)->pFreeBufBase, ((AllocatorAo_t*)&IDS_ALLOCATOR)->pFreeBufBase));

    Debug_Log(cLogMonitor, cLogDebug, ("MemAllocator_OneTimeInit: init Done\n"));


}
