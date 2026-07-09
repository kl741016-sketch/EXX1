/***********************************************************************************
*
* @file HalCpuSysTickM7.h
*
* The SysTick module APIs header file, Only for M7
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef void (*SysTickTimerHandlerPtr_t)(void);

/**
 * System Timer Mode.
 */
typedef enum
{
    cSysTickModeContinuous,                    ///< The timer will execute every x ms.
    cSysTickModeSingleShot                     ///< The timer will only execute once.
} SysTickMode_t;

typedef enum
{
    cTempDetect  = 0,
    cDumpLog,
    cWorkLoadLog,
    cWorkLoadLogCheck,
    cThermostat,
    cLedBlinking,
    cPlpCapTestIssue,
    cPlpCapTestResult,
    cPlpCapTestEmergency,
    cNvmeSmart,
    cTcgWriteTest,
    cNumberOfTimer
} SysTickTimer_t;

///  @brief 0xE000E010 : SysTick Control and Status Registers
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SysTick_Enable       :  1;         ///<BIT [0] Indicates the enabled status of the SysTick counter.
        uint32_t SysTick_TickInt      :  1;         ///<BIT [1] Indicates whether counting to 0 causes the status of the SysTick exception to change to pending.
        uint32_t SysTick_ClockSource  :  1;         ///<BIT [2] ndicates the SysTick clock source.
        uint32_t RESERVED_15_3_RSVD   : 13;         ///<BIT [15:3] Reserved.
        uint32_t SysTick_CountFlag    :  1;         ///<BIT [16] Indicates whether the counter has counted to 0 since the last read of this register.
        uint32_t RESERVED_31_17_RSVD  : 15;         ///<BIT [31:17] Reserved.
    } b;
} SysTickControlStatus_t;

///  @brief 0xE000E014 : SysTick Reload Value Registers
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SysTick_Reload       : 24;         ///<BIT [23:0] The value to load into the SYST_CVR when the counter reaches 0.
        uint32_t RESERVED_31_24_RSVD  :  8;         ///<BIT [31:24] Reserved.
    } b;
} SysTickReloadValue_t;

///  @brief 0xE000E01C : SysTick Calibration Value Registers
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SysTick_TENMS        : 24;         ///<BIT [23:0] Optionally, holds a reload value to be used for 10ms timing, subject to system clock skew errors.
        uint32_t RESERVED_29_24_RSVD  :  6;         ///<BIT [29:24] Reserved.
        uint32_t SysTick_SKEW         :  1;         ///<BIT [30] Indicates whether the 10ms calibration value is exact.
        uint32_t SysTick_NOREF        :  1;         ///<BIT [31] Indicates whether the IMPLEMENTATION DEFINED reference clock is implemented.
    } b;
} SysTickCalibration_t;

typedef struct
{
    uint32_t                    sysTick;
    uint32_t                    interval;
    SysTickMode_t               mode;
    SysTickTimerHandlerPtr_t    pHandler;
    uint8_t                     enable;
}SysTickInfo_t;

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
void        HalSysTick_IrqHandler (void);
void        HalSysTick_TimerTickInit(void);
void        HalSysTick_CheckTimerBitMap (void);
void        HalSysTick_TimerEnable(SysTickTimer_t timer, bool enable);
void        HalSysTick_Reset (void);
void        HalSysTick_Init(void);
Error_t     HalSysTick_RegisterTimer(SysTickTimer_t timer, uint32_t interval, SysTickTimerHandlerPtr_t pHandler, SysTickMode_t mode);

