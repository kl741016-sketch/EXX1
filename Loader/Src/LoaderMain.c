//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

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
#include "HalPcieIrq.h"
#include "SharedVarsSoc.h"
#include "HalApb.h"
#include "RegApb.h"
#include "DeviceTypes.h"
#include "FirmwareImage.h"
#include "LoaderFirmwareImage.h"
#include "MemIo.h"
#if (CHK_FW_TYPE(FW_MAF))
#include "MstTool.h"
#endif
#include "MemoryEccR8.h"
#include "HalI2c.h"
#include "HalNvmeMi.h"
#include "NvmeMi.h"
#include "Svc.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
#define LOADER_DMAC_CLEAR_BLOCK_SIZE     (1048576)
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

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/
extern uint8_t gSecurityFailFlag;
extern uint8_t gLoaderSecureBootFail;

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
#include "RegApb.h"
#include "SerialFlash.h"
#include "Secure.h"
int main (void)
{
    InitBootMode_t initBootMode = cInitBootCold; // (cInitBootCold , cInitBootUartDownload, cInitBootDeepPowerDown)
    SvcReturnStatus_t svcRtnSts = {0};

    /// 0. Static Voltage Scaling (SVC)
    Svc_SettingVdd(&svcRtnSts);

    /// 1. Init the firmware configuration data.
    FirmwareConfig_OneTimeInit();

    /// 2. Spin lock one time initialization.
    HalCpu_OneTimeInit(SPIN_LOCK_R8_ADDR); // @SDK5.2 Need to Sync Later

    /// 3. CPU one time initialization.
    Cpu_OneTimeInit(GLOBAL_MONITOR_BAR);

    /// 4. Uart and debug log initialization.

    Uart_OneTimeInit(UART_BAUDRATE_LOADER);        // Change Uart baudrate to 921600

    Debug_OneTimeInit(NULL, 0);

#if ((CHK_FW_TYPE(FW_MAF)) || (UART_LOG_ENABLE == DISABLE))
    Debug_BufferOutCtrl(DISABLE);
#endif

    /// 5. Set up PLL and clock, only for the SOC platform.
    Clock_OneTimeInit();

    /// 6. Setup the timer for delay counter.
    HalTimer_OneTimeInit(GLOBAL_TIMER_FREQ_HZ);

    Debug_Log(cLogMonitor, cLogInfo, ("[SVC] sts|0x%X, efuseVal|0x%X, idx|%d, VID|%x, vRef|%x\n", svcRtnSts.rtnSts, svcRtnSts.efuseVal, svcRtnSts.svcIdx, svcRtnSts.vendorDieID, svcRtnSts.vRef));
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    pFwCfg->reserve0[0] = false;
    
    PciePerstInterrupt_t perstIntrStatus;
    uint32_t perstHighLevel;

    perstIntrStatus.all = HalPcie_IrqGetPciePerstIntrStatus();
    perstHighLevel = perstIntrStatus.b.Perst0LevelHigh;
    if(perstHighLevel)
    {
        pFwCfg->reserve0[0] = true;
    }
    pFwCfg->svcRtnSts = svcRtnSts;
    pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
    
    /// 7. SPI flash initializaion
    HalSflash_OnetimeInit();

    smPorPerf = HalTimer_ReadGlobalTimerTick();

    /// 8. DDR one time initialization.
    TimerTick_t tick = HalTimer_ReadGlobalTimerTick();
    Dram_OneTimeInit((DramParamTable_t *)&DDR_Config[0], Debug_BufferOutCtrl);
    Dram_PatternFill(SPIN_LOCK_R8_ADDR, HW_DDR_R8SHALLOC_ADDR, 0, LOADER_DMAC_CLEAR_BLOCK_SIZE);
    // Debug_Log(cLogCommon, cLogInfo, ("R8PreFill|%d ADDR|%x_%x..%x_%x\n",
    //     (uint32_t)HalTimer_GetElapsedTimeMsec(tick), (uint32_t)(SPIN_LOCK_R8_ADDR), (uint32_t)HW_DDR_R8SHALLOC_ADDR));

    //clear code allocated on dram to 0

    #if (_FWSIGN_ == FWSIGN_NONE || (_FWSIGN_ == FWSIGN_RSA3))
    // Get IceLoader version
    TimHeader_t OlderTimHdr = {0};
    Error_t error = HalSflash_Read(0, &OlderTimHdr, SFH_ADDR(LOADER), sizeof(TimHeader_t), SerailFlash_GetDeviceTable());
    if ((OlderTimHdr.uniqueID == TIM_UNIQUEID_ICE) && (GetBootMode() == cBootRomMode_SpiNor) && (error == cEcNoError))

    #elif(_FWSIGN_ == FWSIGN_AES)
    // check nor have main code inside
    TimEncrypted_t OlderTimHdr = {0};
    Error_t error = HalSflash_Read(0, &OlderTimHdr, SFH_ADDR(FCL), sizeof(TimEncrypted_t), SerailFlash_GetDeviceTable());
    if (((OlderTimHdr.timHeader.signatureId == TIM_SIGNATURE_AES_HEADER)) && (GetBootMode() == cBootRomMode_SpiNor) && (error == cEcNoError))
    #endif
    {
        // Debug_Log(cLogFwImage, cLogInfo, ("ICE|%x!\n", OlderTimHdr.softwareProtVersion));
        // #if (!CHK_FW_TYPE(FW_MAF))
        #if (DRAM_CA_TRAINING == TRUE)
            if(Dram_GetCaTrainingStatus() == cDDRTrainingCaDoing) HalCpu_Reboot();
        #endif
        // if((Dram_GetSizeStatus() != DRAM_INIT_SIZE_GOOD) && (Dram_GetTotalSize() != DRAM_8GB_TO_MB_SIZE)) HalCpu_Reboot();
        if(Dram_GetSizeStatus() != DRAM_INIT_SIZE_GOOD) HalCpu_Reboot();
        // #endif
    }

    /// 9. Setup dynamic memory allocator.
    MemAllocator_OneTimeInit();

    /// 10. TCM Memory ecc region prefill initialization
    MemEcc_TcmRegionPrefill();

    if(GetBootMode() == cBootRomMode_SpiNor)
        FirmwareImage_SecondBootFromNor(initBootMode);

#if (CHK_FW_TYPE(FW_MAF))
    Debug_Log(cLogMonitor, cLogInfo, ("Enter MF UART\n"));
    MEM_CLR((void *)HW_DDR_R8DWFW_ADDR, HW_DDR_DWFW_SIZE);
    MST_ServiceLoop();
#else
    gSecurityFailFlag = TRUE;
    NvmeMi_LoaderOneTimeInit();
    #if(_FWSIGN_ == FWSIGN_AES)
    if (gLoaderSecureBootFail)
    {
        Debug_Log(cLogNvmeMI, cLogError, ("[LOADER]Security failed! Send new FW by SMBus\n"));
    }
    #endif
    /// 11. Display the monitor menu.
    Mon_LoaderMonitor();
#endif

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
    extern unsigned int Image$$LOADER_USED_LAST$$ZI$$Limit;
    extern unsigned int Image$$LOADER_LAST$$Base;

    void* base = NULL;
    void* end = NULL;

    Debug_Log(cLogMonitor, cLogDebug, ("MemAllocator_OneTimeInit: init Start\n"));

    /// Setup the allocator for memory dynamic allocation.
    // gMemAllocatorVsPtr = (AllocatorVs_t*)(&Image$$LOADER_USED_LAST$$ZI$$Limit);

    // base = (void*)((uint32_t)(&Image$$LOADER_USED_LAST$$ZI$$Limit) + sizeof(AllocatorVs_t));
    // end = (void*)&Image$$LOADER_LAST$$Base;
    base = (void*)((uint32_t)(HW_DDR_R8SHALLOC_ADDR));
    end  = (void*)((uint32_t)(HW_DDR_R8_ADDR + HW_DDR_R8_SIZE));

    /// Setup IDS memory for dynamic memory allocation
    InitAllocatorAo(&DDR_ALLOCATOR, base, end);

    Debug_Log(cLogMonitor, cLogDebug, ("MemAllocator_OneTimeInit: init Done\n"));


}
