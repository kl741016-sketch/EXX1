// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//!
//! @file   HalPmu.h
//! @brief  The Pmu module APIs header file.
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
#include "SysTypes.h"
#include "HalApb.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
// Power Management Unit (PMU) Power domain module
typedef enum PmuPowerDomainModule_t
{
    cPowerDomainSOC = 0,                   // SOC Power Domain
    cPowerDomainPciePort0,                 // Pcie Port 0 Power Domain
    cPowerDomainPciePort1,                 // Pcie Port 1 Power Domain
    cPowerDomainR8Cluster0,                // Cortex R8 Cluster 0 Power Domain
    cPowerDomainR8Cluster1                 // Cortex R8 Cluster 1 Power Domain
} PmuPowerDomainModule_t;

// Power Management Unit (PMU) Power domain power mode
typedef enum PmuPowerDomainPowerMode_t
{
    cPowerDomainUnknown  = 0,              // Power unknown state
    cPowerDomainPowerOff = 0x01,           // Power off
    cPowerDomainLowPower = 0x02,           // Low power
    cPowerDomainPowerOn  = 0x04            // Power on (PMU FSM is back to idle)
} PmuPowerDomainPowerMode_t;

// Power Management Unit (PMU) Power-down control status mode
typedef enum PmuPowerDownControlStatusMode_t
{
    cStableCounterZeroStatus = 0,          // Power-down stable counter zero status
    cOscillatorStableCounterStatus,        // Oscillator stable counter status
    cPowerdoneCounterStatus                // Power-down counter status
} PmuPowerDownControlStatusMode_t;

// Power Management Unit (PMU) Power-off returning address mode
typedef enum PmuPowerOffReturningAddressMode_t
{
    cCluster0Core0 = 0,
    cCluster0Core1,
    cCluster0Core2,
    cCluster0Core3,
    cCluster1Core0,
    cCluster1Core1,
    cCluster1Core2,
    cCluster1Core3,
    cSocWatchdog
} PmuPowerOffReturningAddressMode_t;

// Power Management Unit (PMU) Power-off information mode
typedef enum PmuPowerOffInformationMode_t
{
    cPowerOffInformationType01 = 0,
    cPowerOffInformationType02,
    cPowerOffInformationType03,
    cPowerOffInformationType04,
    cPowerOffInformationType05,
    cPowerOffInformationType06,
    cPowerOffInformationType07,
    cPowerOffInformationType08,
    cPowerOffInformationType09,
    cPowerOffInformationType10,
    cPowerOffInformationType11,
    cPowerOffInformationType12,
    cPowerOffInformationType13
} PmuPowerOffInformationMode_t;

// Power Management Unit (PMU) Power switch control module
typedef enum PmuPowerSwitchModule_t
{
    cPowerSwitchCluter0 = 0,               // Corext R8 Cluter 0 module
    cPowerSwitchCluter1,                   // Corext R8 Cluter 1 module
    cPowerSwitchPcie0,                     // Pcie port 0 module
    cPowerSwitchPcie1,                     // Pcie port 1 module
    cPowerSwitchFct1,                      // Fct 1 module
    cPowerSwitchFct2,                      // Fct 2 module
    cPowerSwitchFct3,                      // Fct 3 module
    cPowerSwitchFct4,                      // Fct 4 module
    cPowerSwitchNvme,                      // Nvme module
    cPowerSwitchMaes,                      // Media Advanced Encryption Standard (MAES) module
    cPowerSwitchUniTop1,                   // Unidirectional Top 1 module
    cPowerSwitchUniDDRTop2,                // Unidirectional DDR Top 2 module
    cPowerSwitchUniTop2                    // Unidirectional Top 2 module
} PmuPowerSwitchModule_t;

// Power Management Unit (PMU) Power down module
typedef enum PmuPowerDownModule_t
{
    cPowerDownSocModule = 0,               // Power-down SOC Module
    cPowerDownClusterModule                // Power-down Cluster Module
} PmuPowerDownModule_t;

// Power Management Unit (PMU) Pcie power operation mode
typedef enum PmuPciePowerMode_t
{
    cPcieCorePowerNormal = 0,              // Pcie core power normal
    cRequestPowerResumePcieCore,           // Request power resume pcie core
    cRequestPowerdownPcieCore              // Request power down pcie core
} PmuPciePowerMode_t;

// Power Management Unit (PMU) counter type
typedef enum PmuCounterType_t
{
    cSocVirtualVddRecovery1 = 0,           // Virtual Vdd Recovery 1 state counter
    cSocVirtualVddRecovery2,               // Virtual Vdd Recovery 1 state counter
    cSocVirtualVddPowerOff,                // Virtual Vdd power-off state counter
    cAlwaysOnOscillatorStable,             // Oscillator stable state counter
    cAlwaysOnOscillatorPowerDown,          // Oscillator power-down state counter
    cAlwaysOnOscillatorExtendClock,        // Oscillator extend clock counter
    cSocDdrPhyPowerDown,                   // DDR Phy power down counter
    cSocSramLrmState,                      // SRAM Local Repair Most (LRM) state counter
    cSocSramPowerUp,                       // SRAM power-up state counter
    cSocMemoryRepairTimout                 // SRAM repair timeout counter
} PmuCounterType_t;

// Power Management Unit (PMU) Memory repair module
typedef enum PmuMemoryRepairModule_t
{
    cMemoryRepairCluster0 = 0,             // Cortex R8 Cluster 0 memory repair
    cMemoryRepairCluster1,                 // Cortex R8 Cluster 1 memory repair
    cMemoryRepairSOC                       // SOC memory repair
} PmuMemoryRepairModule_t;

// Power Management Unit (PMU) Memory repair status
typedef enum PmuMemoryRepairStatus_t
{
    cMemoryRepairUnknown        = 0x0,
    cMemoryRepairDoneAndFail    = 0x1,
    cMemoryRepairTimeout        = 0x2,
    cMemoryRepairDoneAndTimeout = 0x3,
    cMemoryRepairPass           = 0x4,
    cMemoryRepairrDoneAndPass   = 0x5
} PmuMemoryRepairStatus_t;

// Power Management Unit (PMU) Memory type
typedef enum PmuMemoryType_t
{
    cCpuRom = 0,                           // CPU ROM Register                      (SD: Both)
    cCluster0ItcmDtcm,                     // Cortex R8 Cluster0 ITCM_DTCM Register (SLP: both, DSLP:Both, SD: Both)
    cCluster0Sram,                         // Cortex R8 Cluster0 SRAM Register      (SLP: both, DSLP:Both, SD: Both)
    cCluster1ItcmDtcm,                     // Cortex R8 Cluster1 ITCM_DTCM Register (SLP: both, DSLP:Both, SD: Both)
    cCluster1Sram,                         // Cortex R8 Cluster1 SRAM Register      (SLP: both, DSLP:Both, SD: Both)
    cUNISram,                              // Unidirectional SRAM                   (SLP: SOC PD, DSLP:SOC PD, SD: SOC PD)
    cFctSram,                              // FCT SRAM Register                     (SLP: both, DSLP:Both, SD: Both)
    cPciePort0Sram,                        // PCIe Port0 SRAM Register              (SLP: both, DSLP:Both, SD: Both)
    cPciePort1Sram,                        // PCIe Port1 SRAM Register              (SLP: both, DSLP:Both, SD: Both)
    cBcmCm3Sram,                           // Base Cryptographic Module (BCM) ARM 3 (BCM3) SRAM Register (SLP: SOC PD, DSLP:SOC PD, SD: SOC PD)
    cFctRom,                               // FCT ROM Register                      (SD: both)
    cMediaAESNvmeRetentionSram,            // Media Advanced Encryption Standard (MAES) NVME Retention SRAM  (SLP: both, DSLP:Both, SD: both)
    cInternalDataSramGroup1,               // Internal Data Sram (IDS) Group 1 Register                      (SLP: both, DSLP:Both, SD: both)
    cInternalDataSramGroup2,               // Internal Data Sram (IDS) Group 2 Register                      (SLP: both, DSLP:Both, SD: both)
    cBcmCm3Rom                             // Base Cryptographic Module (BCM) ARM 3 (BCM3) ROM Register      (SD: SOC PD)
} PmuMemoryType_t;

// Power Management Unit (PMU) Memory power mode
typedef enum PmuMemoryPowerMode_t
{
    cMemoryPowerOn = 0,                    // Memory power control power on (clear sleep, deep sleep, shut down mode)
    cMemoryPowerControlSleep,              // Memory power control sleep mode
    cMemoryPowerControlDeepSleep,          // Memory power control deep sleep mode
    cMemoryPowerControlShutDown            // Memory power control shut down mode
} PmuMemoryPowerMode_t;

// Power Management Unit (PMU) Oscillator operation mode
typedef enum PmuOscillatorMode_t
{
    cOscillatorOff = 0,                     // enable: Oscillator off
    cFreeRunOscillatorEnable,              // enable: Free run oscillator before entering SOC power off
    cFreeRunOscillatorSelect,              // enable: Free run select by Firmware
    cOscillatorStableCounterValueSelect,   // enable: Power-done count
    cPcieFreeRunOscillatorSelect           // enable: PCIe free run select by Firmware
} PmuOscillatorMode_t;

// Power Management Unit (PMU) Power domain detect type
typedef enum PmuPowerDomainDetectType_t
{
    cPowerDomainPowerDownDetect = 0,       // Detect power down
    cPowerDomainPowerOffDetect,            // Detect power off
    cPowerDomainRetentionDetect,           // Detect retention
    cPowerDomainAbortDetect                // Detect abort
} PmuPowerDomainDetectType_t;

// Power Management Unit (PMU) Time Base Generator (TBG) type
typedef enum PmuTimeBaseGeneratorType_t
{
    cTimeBaseGeneratorA = 0,               // Time Base Generator A: 4.266 GHz
    cTimeBaseGeneratorB,                   // Time Base Generator B: 1.0 GHz
    cTimeBaseGeneratorC,                   // Time Base Generator C: 1.2 GHz
    cTimeBaseGeneratorD                    // Time Base Generator B: 3.2 GHz
} PmuTimeBaseGeneratorType_t;

// Power Management Unit (PMU) Adaptive Voltage Scaling(AVS) operation mode
typedef enum PmuAdaptiveVoltageScalingMode_t
{
    cAdaptiveVoltageScalingDisable = 0,     // Adaptive Voltage Scaling (AVS) disable mode
    cAdaptiveVoltageScalingLowVDD,          // Adaptive Voltage Scaling (AVS) low VDD mode
    cAdaptiveVoltageScalingHold             // Adaptive Voltage Scaling (AVS) hold mode
} PmuAdaptiveVoltageScalingMode_t;

// Power Management Unit (PMU) Nand PHY config mode
typedef enum PmuNandPhyConfigMode_t
{
    cNandPhyPowerdownControl = 0,          // Nand PHY power-done control by Hardware/Firmware
    cNandPhyIoPowerMode                    // Nand PHY powered up/down
} PmuNandPhyConfigMode_t;

// Power Management Unit (PMU) DDR PHY power control
typedef enum PmuDdrPhyPowerMode_t
{
    cDdrPhyPowerUp = 0,                    // DDR PHY power on mode
    cDdrPhyLowPower,                       // DDR PHY low power control
    cDdyPhyPowerOff                        // DDR PHY power off mode
} PmuDdrPhyPowerMode_t;

// Power Management Unit (PMU) DDR PHY Section
typedef enum PmuDdrPhySection_t
{
    cDdrPhySection0 = 0,                   // DDR PHY section 0
    cDdrPhySection1                        // DDR PHY section 1
} PmuDdrPhySection_t;

// Power Management Unit (PMU) Power detect BCM module
typedef enum PmuPowerDetectBcmModule_t
{
    cPowerDetectCortexM3 = 0,              // Select Cortex M3 Module
    cPowerDetectBcm                        // Select BCM Module
} PmuPowerDetectBcmModule_t;

// Power Management Unit (PMU) GPIO Interrupt Polarity Control
typedef enum PmuGpioPolarControl_t
{
    cGpioItrDetectRiseEdge = 0,            // Detect Rising  Edge
    cGpioItrDetectFallEdge                 // Detect Falling Edge
} PmuGpioPolarControl_t;

// SmBus interrupt trigger type
typedef enum SmBusInterruptPolarityMode_t
{
    cSmBusFallingEdge= 0,
    cSmBusRisingEdge= 1
} SmBusInterruptPolarityMode_t;
//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------
/**
 *  @brief Get power manager unit (PMU) power domain status
 *
 *  @param[in]  domain         Power domain mode
 *
 *  @param[out] state          [2]: Power on mode
 *                                - 0x1: PMU FSM is back to idle
 *                                - 0x0: PMU FSM is not idle
 *                             [1]: Low power mode
 *                                - 0x1: in low power mode
 *                                - 0x0: not in low power mode
 *                             [0]: Power off mode
 *                                - 0x1: Vdd is off
 *                                - 0x0: Vdd still on
 */
uint32_t HalPmu_GetPowerDomainStatus(PmuPowerDomainModule_t domain);

/**
 *  @brief Get power manager unit (PMU) power-down control status
 *
 *  @param[in]  mode           Power down control status mode
 *
 *  @param[out] state          cPowerDownStableCounerZeroStatus
 *                                - 0x1: zero
 *                                - 0x0: non-zero
 *  @param[out] state          cOscillatorStableCounterStatus
 *                                - [03:00]: Oscillator stable counter bit[15:12]
 *  @param[out] state          cPowerdoneCounterStatus
 *                                - [07:04]: Power-Down counter [7:4]
 *                                - [03:03]: Power-Down counter [3:3] / SOC Power-Down abort
 *                                - [02:00]: Power-Down counter [2:0]
 */
uint32_t HalPmu_GetPowerDownControlStatus(PmuPowerDownControlStatusMode_t mode);

/**
 *  @brief Get power manager unit (PMU) power off returning address
 *
 *  @param[in]  mode           Power off returning address module type
 *
 *  @param[out]                Returning address
 */
uint32_t HalPmu_GetPowerOffReturningAddress(PmuPowerOffReturningAddressMode_t mode);

/**
 *  @brief Get power manager unit (PMU) power off information
 *
 *  @param[in]  mode           Power off information type
 *
 *  @param[out]                Power off information
 */
uint32_t HalPmu_GetPowerOffInfomation(PmuPowerOffInformationMode_t mode);

/**
 *  @brief Get power manager unit (PMU) power switch module status
 *
 *  @param[in]  type           Power switch module type
 *
 *  @param[out]                [1]: pwr_slp2b
 *                             [0]: pwr_slp1b
 */
uint32_t HalPmu_GetPowerSwitchModuleStatus(PmuPowerSwitchModule_t type);

/**
 *  @brief Configures power manager unit (PMU) Cluster turn-off Soc Vdd
 *
 *  @param[in]  module         Power domain
 *  @param[in]  enable          True: cluster permits to turn off SOC VDDV
 *                             FALSE: cluster not permits to turn off SOC VDDV
 */
void HalPmu_PermitsClusterTurnOffSocVdd(PmuPowerDomainModule_t domain, bool enable);

/**
 *  @brief Configures power manager unit (PMU) power domain power mode
 *
 *  @param[in]  module         Power domain
 *  @param[in]  powerType      Config power type
 */
void HalPmu_ConfigPowerDomainPowerMode(PmuPowerDomainModule_t domain, PmuPowerDomainPowerMode_t powerType);

/**
 *  @brief Configures Power Manager Unit (PMU) target module enters power-down if cluster in standby mode
 *
 *  @param[in]  domain         Power domain (Cluster)
 *  @param[in]  module         Power-down modeule
 *  @param[in]  enable         Enable go to power-down
 */
void HalPmu_ConfigClusterPowerDownModule(PmuPowerDomainModule_t domain, PmuPowerDownModule_t module, bool enable);

/**
 *  @brief Configures power manager unit (PMU) ignore Pcie VMAIN
 *
 *  @param[in]  domain         Power domain (Pcie)
 *  @param[in]  enable          True: PCIe power-down FSM enters L1.2 without request from PCIe
 *                             False: PCIe power-down FSM enters L1.2 with    request from PCIe
 */
void HalPmu_IgnorePcieVmain(PmuPowerDomainModule_t domain, bool enable);

/**
 *  @brief Configures power manager unit (PMU) PCIe power mode
 *
 *  @param[in]  domain         Power domain (Pcie)
 *  @param[in]  mode           Power mode
 */
void HalPmu_ConfigPciePowerMode(PmuPowerDomainModule_t domain, PmuPciePowerMode_t mode);

/**
 *  @brief Clear Power Manager Unit (PMU) power domain detect status
 *
 *  @param[in]  domain         Power domain type
 *  @param[in]  detectType     Detect type
 */
void HalPmu_ClearPowerDomainDetectStatus(PmuPowerDomainModule_t domain, PmuPowerDomainDetectType_t detectType);

/**
 *  @brief Configures power manager unit (PMU) counter value
 *
 *  @param[in]  type           Counter Type
 *  @param[in]  value          Numbers of OSC cycles
 */
void HalPmu_ConfigCounterValue(PmuCounterType_t type, uint16_t value);

/**
 *  @brief Get power manager unit (PMU) memory repair state
 *
 *  @param[in]  module         Memory repair module
 *
 *  @param[out] state          [2]: Repair Status
 *                                - 0x1: Memory repair pass
 *                                - 0x0: Memory repair fail
 *                             [1]: Repair timeout
 *                                - 0x1: timeout detect
 *                                - 0x0: none
 *                             [0]: Repair done
 *                                - 0x1: repair is done
 *                                - 0x0: none
 */
PmuMemoryRepairStatus_t HalPmu_GetMemoryRepairState(PmuMemoryRepairModule_t module);

/**
 *  @brief Configures power manager unit (PMU) memory leakage mode
 *
 *  @param[in]  domain         Power domain
 *  @param[in]  enable         Enable leakage mode
 */
void HalPmu_ConfigMemoryLeakageMode(PmuPowerDomainModule_t domain, bool enable);

/**
 *  @brief Enable power manager unit (PMU) memory power control
 *
 *  @param[in]  type           Memory Type
 *  @param[in]  enable         True : enable memory power control
 *                             False: disable memory power control
 */
void HalPmu_ConfigMemoryPowerRegister(PmuMemoryType_t type, bool enable);

/**
 *  @brief Configures power manager unit (PMU) memory power mode
 *
 *  @param[in]  type           Memory Type
 *  @param[in]  powerMode      Power Mode Type (On /Sleep/Deep Sleep/Shut Down)
 */
void HalPmu_ConfigMemoryPowerMode(PmuMemoryType_t type, PmuMemoryPowerMode_t powerMode);

/**
 *  @brief Get Configures power manager unit (PMU) ROM safe mode
 *
 *  @param[in]   void
 *  @param[out]  safe mode enable
 */
uint8_t HalPmu_GetConfigRomSafeMode(void);

/**
 *  @brief Configures power manager unit (PMU) ROM safe mode
 *
 *  @param[in]  enable         Reboot the system to use UART download
 */
void HalPmu_ConfigRomSafeMode(bool enable);


/**
 *  @brief Configures Power Manager Unit (PMU) oscillator operation mode
 *
 *  @param[in]  mode           Oscillator operation mode
 *  @param[in]  enable         Enable feature
 */
void HalPmu_ConfigOscillatorOperationMode(PmuOscillatorMode_t mode, bool enable);

/**
 *  @brief Configures to force power manager unit (PMU) logic clock on
 *
 *  @param[in]  enable         Enable force logic clock on
 */
void HalPmu_ForceLogicClockOn(bool enable);

/**
 *  @brief Configures power manager unit (PMU) Time Base Generators (TBG)
 *
 *  @param[in]  type           Time Base Generators (TBG) type
 *  @param[in]  enable         Enable for TBG off
 */
void HalPmu_ConfigTimeBaseGeneratorOff(PmuTimeBaseGeneratorType_t type, bool enable);

/**
 *  @brief Configures power manager Unit (PMU) Adaptive Votage Scaling (AVS) operation mode
 *
 *  @param[in]  mode           Adaptive Votage Scaling (AVS) mode
 *  @param[in]  enable         Enable AVS mode
 */
void HalPmu_ConfigAdaptiveVoltageScalingMode(PmuAdaptiveVoltageScalingMode_t mode, bool enable);

/**
 *  @brief Set HW enable NAND PHY Power Up/down.
 *
 *  @param[in]  enable           TRUE: Select PMU FSM to control NANDPHY power down/up
 *                               FALSE: FW_NANDPHY_PWRDWN_CORE is selected to control NANDPHY power up/down
 *
 *  @return     None
**/
void HalPmu_HwEnableNandPhyPower(bool enable);

/**
 *  @brief Set FW enable NAND PHY Power Up/down.
 *       FW writes this bit to control NANDPHY power up/down
 *
 *   @param[in]  enable           TRUE: power up
 *                                FALSE: power down
 *   @return     None
**/
void HalPmu_FwEnableNandPhyPower(bool enable);

/**
 *  @brief Configures power manager unit (PMU) DDR 32 bit mode
 *
 *  @param[in]  enable         True : DDR 32 Bit Mode mode
 *                             False: DDR 32 Bit Mode mode (default)
 */
void HalPmu_ConfigDdr32BitMode(bool enable);

/**
 *  @brief Configures power manager unit (PMU) DDR PHY power down by hardware
 *
 *  @param[in]  enable         True : Select HW to control DDRPHY power down in SOC power off mode
 *                             False: Select FW to control DDRPHY power down
 */
void HalPmu_ConfigDdrPhyPowerDownByHwardware(bool enable);

/**
 *  @brief Configures power manager unit (PMU) DDR PHY power mode
 *
 *  @param[in]  mode           DDR PHY power mode
 */
void HalPmu_ConfigDdrPhyPowerMode(PmuDdrPhyPowerMode_t mode);

/**
 *  @brief Get power manager unit (PMU) DDR PHY PDB core section status
 *
 *  @param[in]  type           DDR PHY section
 *
 *  @param[out] status         Section seatus
 */
uint32_t HalPmu_GetDdrPhyPdbCoreSectionStatus(PmuDdrPhySection_t section);

/**
 *  @brief Get power manager unit (PMU) Cortex M3 or BCM detect status
 *
 *  @param[in]  type           Cortex M3 module power mode
 *  @param[out] status         [1]: Deep sleep mode
 *                                - 0x1: Cortex M3 in deep sleep mode
 *                                - 0x0: none
 *                             [0]: Sleep mode
 *                                - 0x1: Cortex M3 in sleep mode
 *                                - 0x0: none
 *
 *  @param[in]  type           BCM module power mode
 *  @param[out] status         [1]: SOC power down detect for BCM
 *                                - 0x1: SOC wakes up from in power down/off mode
 *                                - 0x0: none
 *                             [0]: SOC VDD off detect for BCM
 *                                - 0x1: SOC wakes up from in power off(VDD off) mode
 *                                - 0x0: none
 */
uint32_t HalPmu_GetBcmModulePowerStatus(PmuPowerDetectBcmModule_t type);

/**
 *  @brief Disable power manager unit (PMU) SOC wake-up reset
 *
 *  @param[in]  enable          Disable soc wake-up reset
 */
void HalPmu_DisableSocWakeupReset(bool enable);

/**
 *  @brief  Enable or disable GPIO interrupt.
 *
 *  @param[in]  enable          TRUE  - enable GPIO interrupt
 *                              FALSE - disable GPIO interrupt
 */
 Error_t HalPmu_CtrlGpioIntr(bool enable, uint32_t gpioId);

/**
 *  @brief  Configure GPIO interrupt trigger polarity.
 *
 *  @param[in]  pin             GPIO pin number
 *  @param[in]  edge            0 - rising edge
 *                              1 - falling edge
 *
 *  @return     void
 */
void HalPmu_SetGpioIntrPolarity(GpioPinSel_t pin, uint32_t edge);

/**
 *  @brief  Get GPIO interrupt status.
 *
 *  @param[in]  void
 *
 *  @return     uint32_t        Each bit represents for a interrupt status of one GPIO pin
 */
uint32_t HalPmu_GetGpioIntrStatus(void);

/**
 *  @brief  Clear GPIO interrupt status.
 *
 *  @param[in]  pin             GPIO pin number
 *
 *  @return     void
 */
void HalPmu_ClearGpioIntrStatus(GpioPinSel_t pin);

/**
 * @brief Enable/Disable SmBus reset interrupt.
 *
 * @param[in]  triggerEdge         Interrupt trigger type.
 * @param[in]  enable              Enable/Disable.
 *
 * @retval     cEcNoError          SmBus enable reset interrupt successfully.
 */
Error_t HalPmu_SmBusEnableResetInterrupt(SmBusInterruptPolarityMode_t triggerEdge, bool enable);
void HalPmu_SmBusClearResetInterrupt(void);
bool HalPmu_SmBusGetAlertResetPolarity(void);
bool HalPmu_SmBusIsReset(void);
//-----------------------------------------------------------------------------
//  Public Inline Function Definitions
//-----------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif
