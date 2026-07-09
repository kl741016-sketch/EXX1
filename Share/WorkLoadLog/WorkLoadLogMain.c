/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

//=============================================================================
//
//! @file
//! @brief work load log main code 
//!
//=============================================================================
/***********************************************************************************
*                                                                                  *
* Include files                                                        *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "WorkLoadLogMain.h"
#include "HalCpuSysTickM7.h"
#include "ExtraProcessorIpc.h"
#include "SharedVarsSoc.h"
#include "Debug.h"
#include "MemIo.h"
#include "SysTypes.h"
#include "SysInfo.h"
#include "HalSflash.h"
#include "SerialFlash.h"
#include "DeviceTypes.h"
/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define WLL_SAVE_MASK      (0x0F)
#define WLL_CHECK_RETRY    (0x04)
/***********************************************************************************
 *                                                                                  *
 * Public Data Type Definitions                                                     *
 *                                                                                  *
 ***********************************************************************************/
WLLMainInfo_t gWLLMainInfo;
/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Work load log one time Init.

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void WorkLoadLogMain_OneTimeInit (uint32_t initBootMode)
{
    #if (WORKLOADLOG_ENABLE == TRUE)
    uint32_t time = 0;

    MEM_CLR((void*)&gWLLMainInfo,             sizeof(WLLMainInfo_t)      );
    MEM_CLR((void*)HW_DDR_M7WORKLOADLOG_ADDR, HW_DDR_WORKLOADLOG_SIZE    );
    MEM_CLR((void*)HW_DDR_M7WLLPREV_ADDR,     HW_DDR_WORKLOADLOGPREV_SIZE);
    
    gWLLMainInfo.entryCnt = SYSINFO->d.MiscData.d.wllInfo.entryCnt;
    time                  = SYSINFO->d.MiscData.d.wllInfo.intervalTime;

    if (gWLLMainInfo.entryCnt != WLL_MAX_ENTRY_NUM)
    {
        if ((gWLLMainInfo.entryCnt != 0) && (initBootMode != cInitBootFwUpdated))
        {
            HalSflash_Read(cSfDeviceIndex0, (void*)HW_DDR_M7WORKLOADLOG_ADDR, SFH_ADDR(WORKLOADLOG),     HW_DDR_WORKLOADLOG_SIZE,     SerailFlash_GetDeviceTable());
            HalSflash_Read(cSfDeviceIndex0, (void*)HW_DDR_M7WLLPREV_ADDR,     SFH_ADDR(WORKLOADLOGPREV), HW_DDR_WORKLOADLOGPREV_SIZE, SerailFlash_GetDeviceTable());
            HalSflash_EraseSector(cSfDeviceIndex0, SFH_WORKLOADLOG_BYTE, SFH_WORKLOADLOG_COUNT, 3, SerailFlash_GetDeviceTable());
        }

        if (time == 0) time = WLL_SAVE_PERIOD / 1000;

        HalSysTick_RegisterTimer(cWorkLoadLog, time * 1000, WorkLoadLogMain_Trigger, cSysTickModeContinuous);
    }
    
    Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] Main Init time %d s\n", time));
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Work load log trigger.

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogMain_Trigger (void)
{
    #if (WORKLOADLOG_ENABLE == TRUE)
    if (gWLLMainInfo.entryCnt >= WLL_MAX_ENTRY_NUM)
    {
        HalSysTick_TimerEnable(cWorkLoadLog, false);
        gWLLMainInfo.retry                     = false;
        BEGIN_MULTI_CS(cSpinLockWorkLoadLog);
        SYSINFO->d.MiscData.d.wllInfo.entryCnt = gWLLMainInfo.entryCnt;
        END_MULTI_CS(cSpinLockWorkLoadLog);
        Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] End%d|%d\n", SYSINFO->d.MiscData.d.wllInfo.entryCnt, gWLLMainInfo.entryCnt));
        return;
    }
    gWLLMainInfo.retry = false;

    // Send Ipc to Amdin
    Error_t error             = cEcNoError;
    uint32_t saveOfst         = gWLLMainInfo.entryCnt & WLL_SAVE_MASK;
    IpcAdminStatusEntry_t msg = {0};
    
    msg.opcode    = cAdminOpcWorkLoadLog;
    msg.pCallBack = NULL;
    msg.param0    = saveOfst;
    smWllRecordInfo.wllSaveOffset = saveOfst;

    // Clear WLL
    MEM_CLR((void *)(HW_DDR_M7WORKLOADLOG_ADDR + (saveOfst * WLL_ENTRY_SIZE)), WLL_ENTRY_SIZE);

    error = Extra_SendSyncMsg(cExAd_SqAdCmd, &msg, sizeof(IpcAdminStatusEntry_t));
    
    if (error != cEcNoError) 
    {
        gWLLMainInfo.retry = true;
        return;
    }
    else
    {
        gWLLMainInfo.entryCnt++;
        BEGIN_MULTI_CS(cSpinLockWorkLoadLog);
        SYSINFO->d.MiscData.d.wllInfo.entryCnt = gWLLMainInfo.entryCnt;
        END_MULTI_CS(cSpinLockWorkLoadLog);
        WorkLoadLogRecord_IrqHandler(0);
    }

    HalSysTick_RegisterTimer(cWorkLoadLogCheck, WLL_CHECK_PERIOD, WorkLoadLogMain_CheckRecordBitmap, cSysTickModeContinuous);
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Work load log check bitmap.

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogMain_CheckRecordBitmap (void)
{
    if ((smWllRecordInfo.wllRecordBitmap == WLL_RECORD_FINISH) || (gWLLMainInfo.checkCnt >= WLL_CHECK_RETRY))
    {
        uint32_t bufAddr                      = (uint32_t)HW_DDR_M7WORKLOADLOG_ADDR;
        uint32_t prevBufAddr                  = (uint32_t)HW_DDR_M7WLLPREV_ADDR;
        uint32_t norAddr                      = (uint32_t)SFH_WORKLOADLOG_BYTE;
        uint32_t prevNorAddr                  = (uint32_t)SFH_WORKLOADLOGPREV_BYTE;
        // SfDeviceCmdAndAttrTable_t* pSfDevices = SerailFlash_GetDeviceTable();
        
        // Copy to Previous
        #if 0
        MEM_COPY((void*)prevBufAddr, (void*)(bufAddr + (smWllRecordInfo.wllSaveOffset * WLL_ENTRY_SIZE)), WLL_ENTRY_SIZE);
        HalSflash_EraseSector(cSfDeviceIndex0, prevNorAddr, SFH_WORKLOADLOGPREV_COUNT, 3, pSfDevices);
        HalSflash_Program(cSfDeviceIndex0, (void *)prevBufAddr, prevNorAddr, HW_DDR_WORKLOADLOGPREV_SIZE, pSfDevices);
        #endif

        Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] Save Finish %d\n", gWLLMainInfo.entryCnt));
    
        if ((gWLLMainInfo.entryCnt & WLL_FLUSH_MASK) == 0) 
        {
            uint32_t msg   = gWLLMainInfo.offset;
            Error_t  error = cEcNoError;

            error = Extra_SendSyncMsg(cExLut_SqWllCmd, &msg, sizeof(uint32_t));
            
            if (error != cEcNoError) return;
            else                     
            {
                gWLLMainInfo.offset++;
                Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] Send Ipc\n"));
            }
        }
        HalSysTick_TimerEnable(cWorkLoadLogCheck, false);
        smWllRecordInfo.wllRecordBitmap = 0;
        gWLLMainInfo.checkCnt           = 0;
    }
    else
    {
        gWLLMainInfo.checkCnt++;
        Debug_Log(cLogWorkLoadLog, cLogDebug, ("[WLL] %x|%d\n", smWllRecordInfo.wllRecordBitmap, gWLLMainInfo.checkCnt));
        return;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Work load log reset timer.

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogMain_SetIntervalTime (uint32_t time)
{
    HalSysTick_TimerEnable(cWorkLoadLog, false);
    HalSysTick_RegisterTimer(cWorkLoadLog, time * 1000, WorkLoadLogMain_Trigger, cSysTickModeContinuous);

    Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] Set Interval Time %d s\n", time));
}

//-----------------------------------------------------------------------------
/**
    @brief Work load log stop timer.

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogMain_StopTimer(void)
{
    HalSysTick_TimerEnable(cWorkLoadLog, false);
    gWLLMainInfo.retry = false;
    #if (WORKLOADLOG_ENABLE == TRUE)
    Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] Stop%d|%d\n", SYSINFO->d.MiscData.d.wllInfo.entryCnt, gWLLMainInfo.entryCnt));
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Work load log clear.

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogMain_PurgeMpPreformat(void)
{
    // Stop timer
    WorkLoadLogMain_StopTimer();

    // Clear Work Load Log Information
    MEM_CLR((void *)&gWLLMainInfo,                    sizeof(WLLMainInfo_t)      );
    MEM_CLR((void *)HW_DDR_M7WORKLOADLOG_ADDR,        HW_DDR_WORKLOADLOG_SIZE    );
    MEM_CLR((void *)HW_DDR_M7WLLPREV_ADDR,            HW_DDR_WORKLOADLOGPREV_SIZE);
    #if (WORKLOADLOG_ENABLE == TRUE)
    MEM_CLR((void *)(&SYSINFO->d.MiscData.d.wllInfo), sizeof(tSI_WLL_INFO)       );
    #endif
    // Erase NOR
    HalSflash_EraseSector(cSfDeviceIndex0, SFH_WORKLOADLOG_BYTE,     SFH_WORKLOADLOG_COUNT,     3, SerailFlash_GetDeviceTable());
    HalSflash_EraseSector(cSfDeviceIndex0, SFH_WORKLOADLOGPREV_BYTE, SFH_WORKLOADLOGPREV_COUNT, 3, SerailFlash_GetDeviceTable());

    // Set WLL Interval Time
    WorkLoadLogMain_SetIntervalTime(WLL_SAVE_PERIOD);

}