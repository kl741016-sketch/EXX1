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
//!
//! @file   HalCpuIfM7.h
//! @brief  The M7 CPU Interface module APIs header file.
//!
//=============================================================================
#pragma once

#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "HalCpu.h"
#include "ErrorCodes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
/// @brief M7 Control Core Enable bit
typedef enum
{
    cMcifClkEn = 0,                     ///< BIT [0] CLKEN, for main processor clock
    cMcifFclkEn,                        ///< BIT [1] FCLKEN, for a small part of the logic when processor running fastest waku-up low-power sleep mode
    cMcifHclkEn,                        ///< BIT [2] HCLKEN, for TCU, AHBS, TCM I/F, follow CLK
    cMcifEtmClkEn,                      ///< BIT [3] ETMCLKEN, for ETM
    cMcifSTclkEn,                       ///< BIT [4] STCLKEN, for SysTick timer ti use the extenak reference clok
    cMcifCpuWait,                       ///< BIT [5] CPUWAIT, forces the processor into a quiescent state
    cMcifInitItcmEn,                    ///< BIT [7:6] INITTCMEN   (ITCM), 0:disable, 1:enable
    cMcifInitDtcmEn,                    ///<                       (DTCM), 0:disable, 1:enable
    cMcifInitRetryItcmEn,               //< BIT [9:8] INITRETRYEN (ITCM), 0:retry disable, 1:retry enable
    cMcifInitRetryDtcmEn,               ///<                       (DTCM), 0:retry disable, 1:retry enable
    cMcifInitRmwItcmEn,                 ///< BIT [11:10] INITRMWEN (ITCM), 0:disable, 1:enable
    cMcifInitRmwDtcmEn,                 ///<                       (DTCM), 0:disable, 1:enable
    cMcifInitAHBPEn,                    ///< BIT [12] INITAHBPEN, 0:disable, 1:enable (AHB peripheral I/F)
    cMcifNsysReset,                     ///< BIT [13] nSYSRESET, soft reset. Non-debug logic only
    cMcifNdbgEtmReset,                  ///< BIT [14] nDBGETMRESET, soft reset for the ETM only
    cMcifSleepEn                        ///< BIT [15] SLEEP_EN
} McifControlCoreEn_t;

/// @brief M7 Memory types
typedef enum
{
    cM7Itcm = 0,                        ///< M7 ITCM
    cM7Dtcm,                            ///< M7 DTCM
    cM7AHBP                             ///< M7 AHB Periperhal
} McifM7MemoryType_t;

/// @brief M7 DCCM control input
typedef enum
{
    cM7DccmInp = 0,                     ///< M7 Dual-redundant core comparison control input
    cM7DccmInp2                         ///< M7 Dual-redundant core comparison control input 2
} McifM7DccmControlType_t;

/// @brief M7 control register
typedef enum
{
    cM7ItcmCR = 0,                      ///< M7 ITCM control register
    cM7DtcmCR,                          ///< M7 DTCM control register
    cM7AHBPCR,                          ///< M7 AHB Periperhal control register
    cM7Vtor                             ///< M7 Vector Table Offset Register
} McifM7CtrlRegisterType_t;

/// @brief M7 ECO revision
typedef enum
{
    cM7CPUIDRev = 0,                    ///< M7 CPUID reviosion
    cM7FPBRev,                          ///< M7 FPB revision
    cM7DWTRev,                          ///< M7 DWT revision
    cM7SCSRev,                          ///< M7 SCS revision
    cM7PPBRomTableRev,                  ///< M7 PPB ROM TABLE revision
    cM7ITMRev,                          ///< M7 ITM revision
    cM7ProcessorRomTableRev,            ///< M7 Processor ROM Table revision
    cM7CTIRev,                          ///< M7 CIT revision
    cM7ETMRev,                          ///< M7 ETM revision
    cM7ECORev                           ///< M7 ECO revision
} McifM7EcoVersionType_t;

/// @brief M7 Event Type
typedef enum
{
    cMcifLockup = 0,                    ///< BIT [0] LOCKUP
    cMcifSleeping,                      ///< BIT [1] SLEEPING
    cMcifSleepDeep,                     ///< BIT [2] SLEEPDEEP
    cMcifSleepHoldAckn,                 ///< BIT [3] SLEEPHOLDACKN
    cMcifGateHclk,                      ///< BIT [4] GATEHCLK
    cMcifEtmPwrsupReq,                  ///< BIT [5] ETMPWRUPREQ
    cMcifWicEnAck,                      ///< BIT [6] WICENACK
    cMcifWakeup,                        ///< BIT [7] WAKEUP
    cMcifTrcEna                         ///< BIT [8] TRCENA
} McifEventType_t;

/// @brief M7 External Event Select
typedef enum
{
    cMcifExtEvent0 = 0,                 ///< BIT [0] R8 cluster 0
    cMcifExtEvent1,                     ///< BIT [1] R8 cluster 1
    cMcifExtEvent2,                     ///< BIT [2] M7 core 0
    cMcifExtEvent3                      ///< BIT [3] M7 core 1
} McifExternalEventType_t;

/// @brief M7 Little-endian or Big-endian
typedef enum
{
    cMcifLittleEndian = 0,              ///< Set Little-endian
    cMcifBigEndian                      ///< Set Big-endian
} McifEndianType_t;

//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 IIM Chapter 4.16 Configuration
 *                         Chapter 4.18 Power control and sleep interface
 *                         Table   H-2  Clock and reset signals
 *
 *    @param[in]  enable               enable / disable M7 core configuration
 *    @param[in]  coreId               Core ( 0 / 1 )
 *    @param[in]  m7CoreFeatureEnable  reference McifControlCoreEn_t
**/
//-----------------------------------------------------------------------------
void HalCpuIf_ControlCoreFeatureEnable(bool enable, CoreId_t coreId, McifControlCoreEn_t m7CoreFeature);

//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 IIM
 *
 *    @param[in]  coreId               Core ( 0 / 1 )
 *    @param[in]  m7RamSetting
**/
//-----------------------------------------------------------------------------
void HalCpuIf_ControlCoreRamSetting(CoreId_t coreId, uint32_t m7RamSetting);

//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 IIM Chapter 4.16 Configuration
 *
 *    @param[in]  coreId               Core ( 0 / 1 )
 *    @param[in]  vectorTableOffset    Vector table offset register out of reset.
**/
//-----------------------------------------------------------------------------
void HalCpuIf_VectorOffsetCoreSetting(CoreId_t coreId, uint32_t vectorTableOffset);

//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 IIM Chapter 4.16 Configuration
 *
 *    @param[in]  m7coreId             Core ( 0 / 1 )
 *    @param[in]  m7MemoryType         ITCM, DTCM, AHBP
 *    @param[in]  m7MemorySize         Set memory size
**/
//-----------------------------------------------------------------------------
void HalCpuIf_MemoryCfgCoreSize(CoreId_t coreId, McifM7MemoryType_t m7MemoryType, uint32_t m7MemorySize);

//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 IIM Chapter 4.16 Configuration Big/Little endian
 *
 *    @param[in]  enable               enable(Big) / disable(Little) endian
 *    @param[in]  coreId               Core ( 0 / 1 )
**/
//-----------------------------------------------------------------------------
void HalCpuIf_MemoryCfgCoreEndian(bool enable, CoreId_t coreId);

//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 TRM Chapter 3.2  Registers summary - SYST_CAILB (RO) SysTick Calibration value register
 *                     IIM Chapter 4.19 SysTick signals
 *
 *    @param[in]  coreId               Core ( 0 / 1 )
 *    @param[in]  setSysTickTimer      Provides an integer value to compute delay if the reference clock is not implement.
 *                                     (not finish [25] for NOREF,[24] for SKEW)
**/
//-----------------------------------------------------------------------------
void HalCpuIf_SystemTimerCfg(CoreId_t coreId, uint32_t setSysTickTimer);

//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 IIM Table F-22 Dual-redundant core comparison interface timing constraints (DCCMINP/DCCMINP2)
 *                                    input delay clock value!?
 *
 *    @param[in]  coreId               Core ( 0 / 1 )
 *    @param[in]  dccmInpType          DCCM input1 / input2
 *    @param[in]  inputvalue           inputvalue
**/
//-----------------------------------------------------------------------------
void HalCpuIf_TempName1TimeConstraints(CoreId_t coreId, McifM7DccmControlType_t dccmInpType, uint32_t inputvalue);

//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 IIM Table H-19 Miscellaneous signals (CTLPPBLOCK)
 *
 *    @param[in]  enable               enable(disable PPB)
 *                                     disable(enable PPB)
 *    @param[in]  coreId               Core (0/1)
 *    @param[in]  ctrlRegType          Control register (ITCM/DTCM/AHBP/VTOR)
**/
//-----------------------------------------------------------------------------
void HalCpuIf_TempName1DisablePPB(bool enable, CoreId_t coreId, McifM7CtrlRegisterType_t ctrlRegType);

//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 IIM Table H-11 Timestamp singals (TSCLKCHANGE)
 *
 *    @param[in]  enable               enable(one clock cycle)
 *                                     disable(TSVALURB is not used)
 *    @param[in]  coreId               Core ( 0 / 1 )
**/
//-----------------------------------------------------------------------------
void HalCpuIf_TempName1TsClkChange(bool enable, CoreId_t coreId);

//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 IIM Table H-15 Power control and sleep signals (WICENREQ) (Wake-up Interrupt Control)
 *
 *    @param[in]  enable               enable(request for deep sleep to be WIC-base deep sleep)
 *                                     disable(low power or WIC not present)
 *    @param[in]  coreId               Core ( 0 / 1 )
**/
//-----------------------------------------------------------------------------
void HalCpuIf_TempName1WicEnReq(bool enable, CoreId_t coreId);

//-----------------------------------------------------------------------------
/**
 *     @brief Cortex M7 IIM Table H-15 Power control and sleep signals (SLEEPHOLDREQN)
 *                          Provide to help the system resilve the race condition
 *     @param[in]  enable               enable(extend the processor sleeping state)
 *                                      disable(de-asserted sleep)
 *     @param[in]  coreId               Core ( 0 / 1 )
**/
//-----------------------------------------------------------------------------
void HalCpuIf_TempName1SleepHold(bool enable, CoreId_t coreId);

//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 IIM Chapter 4.14 Miscellaneous signals [35:00] ECO revision number
 *
 *    @param[in]  coreId               Core ( 0 / 1 )
 *    @param[in]  mapping              ECO module
 *
 *    @return     revision             ECO revision
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIf_TempName1EcoRev(CoreId_t coreId, McifM7EcoVersionType_t mapping);

//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 IIM Chapter 4.17 Evevnts and errors - error bank
 *
 *    @param[in]  coreId               Core ( 0 / 1 )
 *    @param[in]  memoryType           ITCM (0) / DTCM (1)
 *
 *    @return     temp                 Instruction/Data cache error bank signaling
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIf_CacheStatusErrBank(CoreId_t coreId, McifM7MemoryType_t memoryType);

//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 IIM Chapter 4.17 Evevnts and errors - error detection
 *
 *    @param[in]  coreId               Core ( 0 / 1 )
 *    @param[in]  memoryType           ITCM (0) / DTCM (1)
 *
 *    @return     temp                 Instruction/Data cache error detection signaling
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIf_CacheStatusErrDection(CoreId_t coreId, McifM7MemoryType_t memoryType);

//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 IIM Chapter 4.14 Miscekkaneous signals
 *                         Chapter 4.17 Events and errors
 *                         Chapter 4.18 Power control and sleep interface
 *
 *    @param[in]  coreId               Core 0 / Core 1
 *    @param[in]  m7eventType          m7eventType
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIf_TempName2EventType(CoreId_t coreId, McifEventType_t m7eventType);

//-----------------------------------------------------------------------------
/**
 *    @brief Cortex M7 External event enable
 *
 *    @param[in]  enable               enable / disable (External event)
 *    @param[in]  coreId               select M7 Core 0 / Core 1
 *    @param[in]  select               Select R8 Cluster 0, Cluster 1 / M7 core 0, core 1
**/
//-----------------------------------------------------------------------------
void HalCpuIf_ExternalEventM7Enable(bool enable, CoreId_t coreId, McifExternalEventType_t selectCPU);

//-----------------------------------------------------------------------------
/**
    @brief Get M7 TCM ECC error information

    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cM7DataTcm0(DTCM0), cM7DataTcm1(DTCM1)

    @return     uint32_t    The TCM module(cInstructionTcm/cM7DataTcm0/cM7DataTcm1) ECC error data value
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIf_GetTcmEccErrorInfo(CoreId_t coreId, TcmType_t tcmtype);

//-----------------------------------------------------------------------------
/**
    @brief Get M7 TCM ECC error status

    @param[in]  coreId      Select M7 Core 0 / Core 1

    @return     uint32_t    The TCM ECC error status
                            Bit[0]:  ITCM 1 bit error happens
                            Bit[1]:  ITCM 2 bit error happens
                            Bit[8]:  DTCM0 1 bit error happens
                            Bit[9]:  DTCM0 2 bit error happens
                            Bit[16]: DTCM1 1 bit error happens
                            Bit[17]: DTCM1 2 bit error happens
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIf_GetTcmEccErrorStatus(CoreId_t coreId);

//-----------------------------------------------------------------------------
/**
    @brief Clear M7 TCM ECC error status

    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cM7DataTcm0(DTCM0), cM7DataTcm1(DTCM1)

    @return     Error_t     cEcNoError: Clear TCM ECC error successfully.
                            cEcInvalidParameter: Invalid input parameter
**/
//-----------------------------------------------------------------------------
Error_t HalCpuIf_ClrTcmEccErrorStatus(CoreId_t coreId, TcmType_t tcmtype);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable M7 TCM read modify write feature

    @param[in]  enable      Enable / Disable M7 TCM read modify write feature
    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cDataTcm(DTCM)

    @return     Error_t     cEcNoError: Clear TCM ECC error successfully.
                            cEcInvalidParameter: Invalid input parameter
**/
//-----------------------------------------------------------------------------
Error_t HalCpuIf_TcmReadModifyWriteEnable(bool enable, CoreId_t coreId, TcmType_t tcmtype);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable M7 TCM retry feature

    @param[in]  enable      Enable / Disable M7 TCM read modify write feature
    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cDataTcm(DTCM)

    @return     Error_t     cEcNoError: Clear TCM ECC error successfully.
                            cEcInvalidParameter: Invalid input parameter
**/
//-----------------------------------------------------------------------------
Error_t HalCpuIf_TcmRetryEnable(bool enable, CoreId_t coreId, TcmType_t tcmtype);

//-----------------------------------------------------------------------------
/**
    @brief Check M7 TCM ECC error injection status

    @param[in]  coreId      Select M7 Core 0 / Core 1

    @return     uint32_t    The TCM module(cInstructionTcm/cM7DataTcm0/cM7DataTcm1) ECC error injection status
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIf_CheckTcmEccErrorInjection(CoreId_t coreId);

//-----------------------------------------------------------------------------
/**
    @brief Inject M7 TCM ECC bit

    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cM7DataTcm0(DTCM0), cM7DataTcm1(DTCM1)
    @param[in]  flipEccBit  Error injection for ECC bit, 0: no effect 1: flip the corresponding ECC bit.
                            ITCM ECC bits count: 8,  D0TCM ECC bits count: 7,  D1TCM ECC bits count: 7

    @return     Error_t     cEcNoError: Clear TCM ECC error successfully.
                            cEcInvalidParameter: Invalid input parameter
**/
//-----------------------------------------------------------------------------
Error_t HalCpuIf_TcmEccErrorInjection(CoreId_t coreId, TcmType_t tcmtype, uint8_t flipEccBit);

#ifdef __cplusplus
}
#endif
