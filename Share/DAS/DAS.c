/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "ExtraMain.h"
#include "AutoInit.h"
#include "HalCpuSysTickM7.h"
#include "HalApb.h"
#include "DAS.h"
#include "HalTimer.h"
#include "Debug.h"
#include "MemIo.h"
#include "SysInfo.h"
#include "Ipc.h"
#include "SharedVarsApi.h"
/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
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

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
DRAM_DATA uint32_t isBootSts;
/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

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
    @brief Return LED signal is fliped or not

    @param[in] pOldValue old LED signal

    @return   bool LED signal is fliped or not
**/
//-----------------------------------------------------------------------------
DRAM_CODE bool LED_IsFlip(uint32_t* pOldValue)
{
    uint32_t newValue = HalApb_GetGpioInputValue(cPin11);
    bool result = (*pOldValue != newValue);

    *pOldValue = newValue;
    return result;
};

//-----------------------------------------------------------------------------
/**
    @brief LED Blinking one time Init.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void LED_OneTimeInit()
{
    // SharedVarApi_SetLedPattern(c500ms);
    HalApb_ConfigGpio(cPin11, cOutput, TRUE);
    extern void LED_Blinking(void);
    HalSysTick_RegisterTimer(cLedBlinking, 50, LED_Blinking, cSysTickModeContinuous);
}

//-----------------------------------------------------------------------------
/**
    @brief DAS one time Init for booton monitoring.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void DAS_OneTimeInit()
{   
    IpcAdminCmdEntry_t* pCmd = {0};
    MEM_COPY(&pCmd->internal.DASblink, &SYSINFO->d.MiscData.d.DASInfo, sizeof(pCmd->internal.DASblink));
    if(SYSINFO->d.MiscData.d.DASInfo.Value != 0)
    {
        isBootSts = TRUE;
        DAS_Blinking((IpcAdminCmdEntry_t*)pCmd);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief DAS Blinking monitor entrance
 
    @param[in] pCmd include function code and value

    @return   none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void DAS_Blinking(IpcAdminCmdEntry_t* pCmd)
{    
    uint32_t fc = pCmd->internal.DASblink.FC;
    uint32_t numberOrTimes = pCmd->internal.DASblink.value;
    smDASInfo.stopMon = FALSE;
    smDASInfo.isMoning = TRUE;
    smDASInfo.count = 0;
    smDASInfo.time = 0;
    Debug_Log(cLogLed, cLogInfo, ("[DAS ] Monitoring FC=%d Value=%d\n", fc, numberOrTimes));
    if(fc == 0)
    {
        DAS_CountMode(numberOrTimes);
    }
    else if(fc == 1)
    {
        DAS_TimeMode(numberOrTimes);
    }
    else
    {
        Debug_Log(cLogLed, cLogInfo, ("[DAS ] Error Function Code|\n"));
    }
    
    SYSINFO->d.MiscData.d.DASInfo.Value = 0;
    smDASInfo.isMoning = FALSE;

}

//-----------------------------------------------------------------------------
/**
    @brief DAS Blinking monitor count mode
 
    @param[in] targetCount monitor until reach targetCount

    @return   none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void DAS_CountMode(uint32_t targetCount)
{
    uint32_t oldValue, count = 0, currTimeMs = 0, firstTimeMs = 0;
    bool firstFlip = FALSE;
    TimerTick_t tick = HalTimer_ReadGlobalTimerTick();  

    oldValue = HalApb_GetGpioInputValue(cPin11);
    
    while(count < targetCount)
    {
        if((currTimeMs >= 2000 && count == 0) || (smDASInfo.CSTSRDY == TRUE && isBootSts == TRUE))
        {
            break;
        }
        currTimeMs = HalTimer_GetElapsedTimeMsec(tick);
        if(LED_IsFlip(&oldValue) == TRUE)
        {
            if(firstFlip == FALSE)
            {
                firstFlip = TRUE;
                firstTimeMs = HalTimer_GetElapsedTimeMsec(tick);
            }
            count++;
        }
        if(smDASInfo.stopMon == TRUE)
        {
            currTimeMs = HalTimer_GetElapsedTimeMsec(tick);
            break;
        }
        smDASInfo.count = count;
        smDASInfo.time = currTimeMs - firstTimeMs;
    }

    if(count == 0)
    {
        smDASInfo.time = HalTimer_GetElapsedTimeMsec(tick);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief DAS Blinking monitor time mode
 
    @param[in] MonTimeMs monitor until reach MonTime in minisecond

    @return   none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void DAS_TimeMode(uint32_t monTimeMs)
{   
    uint32_t oldValue, count = 0, currTimeMs = 0;
    TimerTick_t tick = HalTimer_ReadGlobalTimerTick();              
    oldValue = HalApb_GetGpioInputValue(cPin11);

    while(currTimeMs < monTimeMs)
    {   
        if((smDASInfo.CSTSRDY == TRUE && isBootSts == TRUE))
        {
            break;
        }
        currTimeMs = HalTimer_GetElapsedTimeMsec(tick);

        if(LED_IsFlip(&oldValue) == TRUE) 
        {
            count++;
            smDASInfo.time = currTimeMs;
            smDASInfo.count = count;
            // store to sysinfo
        } 
        if(smDASInfo.stopMon == TRUE)
        {
            currTimeMs = HalTimer_GetElapsedTimeMsec(tick);

            smDASInfo.time = currTimeMs;
            smDASInfo.count = count;
            break;
        }
        smDASInfo.time = currTimeMs;
    }
};