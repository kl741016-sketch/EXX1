/***********************************************************************************
*
* @file HalCpuSysTickM7.c
*
* The SysTick module APIs source file, Only for M7
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "HalCpuSysTickM7.h"
#include "HalCpu.h"
#include "HalCpuM7Peripherals.h"
#include "HalIrqNvic.h"
#include "Debug.h"
#include "SysTypes.h"
#include "SharedVarsSoc.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define M7_CPU_FREQ                 (600000000ul) // 600Mhz
#define SYSTICK_MS                  (10ul)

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
static SysTickInfo_t    SysTickInfo[cNumberOfTimer] = {0};
static uint32_t         gTimerBitMap = 0;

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
    @brief Init system timer

    @param[in] none

    @return    none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalSysTick_Init(void)
{
    volatile CortexM7PPB_t* regInit = &rCortexM7PPB;

    regInit->systemTimer.scsr.all = 0;

    regInit->systemTimer.scsr.b.CLKSOURCE = 1;  // processor clock
    regInit->systemTimer.srvr.b.RELOAD  = (uint32_t)(((M7_CPU_FREQ / 1000ul) * (SYSTICK_MS)) - 1ul);
    regInit->systemTimer.scsr.b.TICKINT = 1;

    HalSysTick_TimerTickInit();

    regInit->systemTimer.scsr.b.EN = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Init system timer tick

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void HalSysTick_TimerTickInit(void)
{
    for (SysTickTimer_t timer = cTempDetect; timer < cNumberOfTimer; timer++)
    {
        SysTickInfo[timer].sysTick  = 0;
        SysTickInfo[timer].pHandler = NULL;
    }
    gTimerBitMap = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Check Timer Bit Map

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void HalSysTick_CheckTimerBitMap (void)
{
    for (SysTickTimer_t timer = cTempDetect; timer < cNumberOfTimer; timer++)
    {
        if (gTimerBitMap & BIT(timer))
        {
            if (SysTickInfo[timer].pHandler != NULL)
            {
                #if 0
                if (smIdleIsSleep && timer != cWakeUpTimer)
                {
                    /* empty statement */
                }
                else
                #endif
                {
                    SysTickInfo[timer].pHandler();
                    gTimerBitMap &= (~BIT(timer));
                }
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Register the timer

    @param[in] timer
    @param[in] interval             unit: 1 ms
    @param[in] pHandler

    @return   Error_t
**/
//-----------------------------------------------------------------------------
Error_t HalSysTick_RegisterTimer(SysTickTimer_t timer, uint32_t intervalMs, SysTickTimerHandlerPtr_t pHandler, SysTickMode_t mode)
{
    intervalMs = intervalMs / SYSTICK_MS;

    if (timer < cNumberOfTimer)
    {
        if (intervalMs != false)
        {
            SysTickInfo[timer].interval  = intervalMs;
            SysTickInfo[timer].sysTick   = intervalMs;
            SysTickInfo[timer].pHandler  = pHandler;
            SysTickInfo[timer].mode      = mode;
            SysTickInfo[timer].enable    = true;
        }
        else
            SysTickInfo[timer].enable    = false;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable timer

    @param[in] timer
    @param[in] enable

    @return   none
**/
//-----------------------------------------------------------------------------
void HalSysTick_TimerEnable(SysTickTimer_t timer, bool enable)
{
    SysTickInfo[timer].enable = enable;
}

//-----------------------------------------------------------------------------
/**
    @brief System timer Irq handler

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void HalSysTick_IrqHandler (void)
{
    for (SysTickTimer_t timer = cTempDetect; timer < cNumberOfTimer; timer++)
    {
        SysTickInfo_t* pSysTickInfo = &SysTickInfo[timer];

        if (pSysTickInfo->enable)
        {
            pSysTickInfo->sysTick--;

            if (pSysTickInfo->sysTick == 0)
            {
                gTimerBitMap |= BIT(timer);
                
                //For idle power check
                if (timer == cLedBlinking)
                {
                    if (SysTickInfo[timer].pHandler != NULL)
                    { 
                        SysTickInfo[timer].pHandler();
                    }
                    gTimerBitMap &= (~BIT(timer));
                }
                
                if (pSysTickInfo->mode == cSysTickModeContinuous)
                {
                    pSysTickInfo->sysTick = pSysTickInfo->interval;
                }
                else
                {
                    pSysTickInfo->enable = 0;
                }
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief reset system timer

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void HalSysTick_Reset (void)
{
    volatile CortexM7PPB_t* regReset = &rCortexM7PPB;

    regReset->systemTimer.scsr.b.EN   = 0;
    regReset->systemTimer.scsr.all    = 0;
    regReset->systemTimer.scvr.all    = 0;
    regReset->systemTimer.scalibr.all = 0;
    regReset->systemTimer.srvr.all    = 0;

    HalSysTick_TimerTickInit();
}
/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
