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
//! @file   HalPmu.c
//! @brief  The AlwaysOn module APIs source file.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "HalCpu.h"
#include "HalPmu.h"
#include "RegPmu.h"
#include "MrvlGen.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------
#define GPIO_INT_MAX_BITS     (13)
//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------
PmuPowerDomainPowerMode_t HalPmu_GetPowerDomainStatus(PmuPowerDomainModule_t domain)
{
    PmuPowerDomainPowerMode_t state = 0;

    switch (domain)
    {
        case cPowerDomainSOC:
            state = (rPmu.powerState.b.SOC_PWR_ON << 2) | (rPmu.powerState.b.SOC_LOW_PWR << 1) | (rPmu.powerState.b.SOC_PWR_OFF);
            break;
        case cPowerDomainPciePort0:
            state = (rPmu.powerState.b.PCIE_P0_PWR_ON << 2) | (rPmu.powerState.b.PCIE_P0_LOW_PWR << 1) | (rPmu.powerState.b.PCIE_P0_PWR_OFF);
            break;
        case cPowerDomainPciePort1:
            state = (rPmu.powerState.b.PCIE_P1_PWR_ON << 2) | (rPmu.powerState.b.PCIE_P1_LOW_PWR << 1) | (rPmu.powerState.b.PCIE_P1_PWR_OFF);
            break;
        case cPowerDomainR8Cluster0:
            state = (rPmu.powerState.b.CLUSTER0_PWR_ON << 2) | (rPmu.powerState.b.CLUSTER0_LOW_PWR << 1) | (rPmu.powerState.b.CLUSTER0_PWR_OFF);
            break;
        case cPowerDomainR8Cluster1:
            state = (rPmu.powerState.b.CLUSTER1_PWR_ON << 2) | (rPmu.powerState.b.CLUSTER1_LOW_PWR << 1) | (rPmu.powerState.b.CLUSTER1_PWR_OFF);
            break;
        default:
            break;
    }
    return state;
}

uint32_t HalPmu_GetPowerDownControlStatus(PmuPowerDownControlStatusMode_t mode)
{
    uint32_t status = 0;

    switch (mode)
    {
        case cStableCounterZeroStatus:
            status = rPmu.powerDownControl.b.STB_CNT_ZERO;
            break;
        case cOscillatorStableCounterStatus:
            status = rPmu.powerDownControl.b.OSC_STABLE_CNTR_STAT;
            break;
        case cPowerdoneCounterStatus:
            status = rPmu.powerDownControl.b.PWR_DWN_CNTR_STAT;
            break;
        default:
            break;
    }
    return status;
}

uint32_t HalPmu_GetPowerOffReturningAddress(PmuPowerOffReturningAddressMode_t mode)
{
    uint32_t address = 0;

    if (mode == cSocWatchdog)
    {
        address = (rPmu.cluster0Core0SocWatchDogTimerReturnAddressSocVddoffInfo0);
    }
    else
    {
        address = (* (volatile uint32_t*) (rPmu.cluster0Core0VddOffReturningAddressCluster0C0RetAddr + (mode * 4)));
    }
    return address;
}

uint32_t HalPmu_GetPowerOffInfomation(PmuPowerOffInformationMode_t mode)
{
    return rPmu.socVddoffInfo[mode];
}

uint32_t HalPmu_GetPowerSwitchModuleStatus(PmuPowerSwitchModule_t type)
{
    return ((rPmu.powerControlStatus2.all >> (type * 2)) & 0x3);
}

void HalPmu_PermitsClusterTurnOffSocVdd(PmuPowerDomainModule_t domain, bool enable)
{
    switch (domain)
    {
        case cPowerDomainR8Cluster0:
            rPmu.cpuCluster0PowerControl[0].b.CLUSTER0_SOC_PD = ((enable == true) ? 1 : 0);
            break;
        case cPowerDomainR8Cluster1:
            rPmu.cpuCluster0PowerControl[1].b.CLUSTER0_SOC_PD = ((enable == true) ? 1 : 0);
            break;
        default:
            break;
    }
}

void HalPmu_ConfigPowerDomainPowerMode(PmuPowerDomainModule_t domain, PmuPowerDomainPowerMode_t powerType)
{
    switch (domain)
    {
        case cPowerDomainSOC:
            if (powerType == cPowerDomainPowerOn)
            {
                rPmu.powerDownOptions.b.SOC_VDDV_OFF_EN = 0;
            }
            else if (powerType == cPowerDomainPowerOff)
            {
                rPmu.powerDownOptions.b.SOC_VDDV_OFF_EN = 1;
            }
            break;
        case cPowerDomainPciePort0:
            if (powerType == cPowerDomainPowerOn)
            {
                rPmu.pciePort01PowerControl.b.PCIE_PORT0_PD = 0;
                rPmu.pciePort01PowerControl.b.PCIE_PORT0_VDD_OFF_EN = 0;
            }
            else if (powerType == cPowerDomainLowPower)
            {
                rPmu.pciePort01PowerControl.b.PCIE_PORT0_PD = 1;
                rPmu.pciePort01PowerControl.b.PCIE_PORT0_VDD_OFF_EN = 0;
            }
            else if (powerType == cPowerDomainPowerOff)
            {
                rPmu.pciePort01PowerControl.b.PCIE_PORT0_PD = 0;
                rPmu.pciePort01PowerControl.b.PCIE_PORT0_VDD_OFF_EN = 1;
            }
            break;
        case cPowerDomainPciePort1:
            if (powerType == cPowerDomainPowerOn)
            {
                rPmu.pciePort01PowerControl.b.PCIE_PORT1_PD = 0;
                rPmu.pciePort01PowerControl.b.PCIE_PORT1_VDD_OFF_EN = 0;
            }
            else if (powerType == cPowerDomainLowPower)
            {
                rPmu.pciePort01PowerControl.b.PCIE_PORT1_PD = 1;
                rPmu.pciePort01PowerControl.b.PCIE_PORT1_VDD_OFF_EN = 0;
            }
            else if (powerType == cPowerDomainPowerOff)
            {
                rPmu.pciePort01PowerControl.b.PCIE_PORT1_PD = 0;
                rPmu.pciePort01PowerControl.b.PCIE_PORT1_VDD_OFF_EN = 1;
            }
            break;
        case cPowerDomainR8Cluster0:
            if (powerType == cPowerDomainPowerOn)
            {
                rPmu.cpuCluster0PowerControl[0].b.CLUSTER0_PD = 0;
                rPmu.cpuCluster0PowerControl[0].b.CLUSTER0_VDD_OFF_EN = 0;
            }
            else if (powerType == cPowerDomainLowPower)
            {
                rPmu.cpuCluster0PowerControl[0].b.CLUSTER0_PD = 1;
            }
            else if (powerType == cPowerDomainPowerOff)
            {
                rPmu.cpuCluster0PowerControl[0].b.CLUSTER0_VDD_OFF_EN = 1;
            }
            break;
        case cPowerDomainR8Cluster1:
            if (powerType == cPowerDomainPowerOn)
            {
                rPmu.cpuCluster0PowerControl[1].b.CLUSTER0_PD = 0;
                rPmu.cpuCluster0PowerControl[1].b.CLUSTER0_VDD_OFF_EN = 0;
            }
            else if (powerType == cPowerDomainLowPower)
            {
                rPmu.cpuCluster0PowerControl[1].b.CLUSTER0_PD = 1;
            }
            else if (powerType == cPowerDomainPowerOff)
            {
                rPmu.cpuCluster0PowerControl[1].b.CLUSTER0_VDD_OFF_EN = 1;
            }
            break;
        default:
            break;
    }
}

void HalPmu_ConfigClusterPowerDownModule(PmuPowerDomainModule_t domain, PmuPowerDownModule_t module, bool enable)
{
    switch (domain)
    {
        case cPowerDomainR8Cluster0:
            if (module == cPowerDownSocModule)
            {
                rPmu.powerDownOptions1.b.C0_STDBY_SOC_PD_EN = ((enable == true) ? 1 : 0);
            }
            else if (module == cPowerDownClusterModule)
            {
                rPmu.powerDownOptions1.b.C0_STDBY_C0_PD_EN = ((enable == true) ? 1 : 0);
            }
            break;
        case cPowerDomainR8Cluster1:
            if (module == cPowerDownSocModule)
            {
                rPmu.powerDownOptions1.b.C1_STDBY_SOC_PD_EN = ((enable == true) ? 1 : 0);
            }
            else if (module == cPowerDownClusterModule)
            {
                rPmu.powerDownOptions1.b.C1_STDBY_C1_PD_EN = ((enable == true) ? 1 : 0);
            }
            break;
        default:
            break;
    }
}

void HalPmu_IgnorePcieVmain(PmuPowerDomainModule_t domain, bool enable)
{
    if (domain == cPowerDomainPciePort0)
    {
        rPmu.powerDownOptions1.b.IGNORE_PCIE_PORT0_L1_2_VMAIN_EN = ((enable == true) ? 1 : 0);
    }
    else if (domain == cPowerDomainPciePort1)
    {
        rPmu.powerDownOptions1.b.IGNORE_PCIE_PORT1_L1_2_VMAIN_EN = ((enable == true) ? 1 : 0);
    }
}

void HalPmu_ConfigPciePowerMode(PmuPowerDomainModule_t domain, PmuPciePowerMode_t mode)
{
    switch (domain)
    {
        case cPowerDomainPciePort0:
            if (mode == cPcieCorePowerNormal)
            {
                rPmu.pcieSmbusPowerControlStatus.b.PCIE_PORT0_PWR_RESUME_REQ = 0;
                rPmu.pcieSmbusPowerControlStatus.b.PCIE_PORT0_PWR_OFF_REQ = 0;
            }
            else if (mode == cRequestPowerResumePcieCore)
            {
                rPmu.pcieSmbusPowerControlStatus.b.PCIE_PORT0_PWR_RESUME_REQ = 1;
            }
            else if (mode == cRequestPowerdownPcieCore)
            {
                rPmu.pcieSmbusPowerControlStatus.b.PCIE_PORT0_PWR_OFF_REQ = 1;
            }
            break;
        case cPowerDomainPciePort1:

            if (mode == cPcieCorePowerNormal)
            {
                rPmu.pcieSmbusPowerControlStatus.b.PCIE_PORT1_PWR_RESUME_REQ = 0;
                rPmu.pcieSmbusPowerControlStatus.b.PCIE_PORT1_PWR_OFF_REQ = 0;
            }
            else if (mode == cRequestPowerResumePcieCore)
            {
                rPmu.pcieSmbusPowerControlStatus.b.PCIE_PORT1_PWR_RESUME_REQ = 1;
            }
            else if (mode == cRequestPowerdownPcieCore)
            {
                rPmu.pcieSmbusPowerControlStatus.b.PCIE_PORT1_PWR_OFF_REQ = 1;
            }
            break;
        default:
            break;
    }
}

void HalPmu_ClearPowerDomainDetectStatus(PmuPowerDomainModule_t domain, PmuPowerDomainDetectType_t type)
{
    switch (domain)
    {
        case cPowerDomainSOC:
            if (type == cPowerDomainPowerDownDetect)
            {
                rPmu.powerDownControl.b.SOC_PWRDWN_DET = 1;
            }
            else if (type == cPowerDomainPowerOffDetect)
            {
                rPmu.powerDownControl.b.SOC_VDDV_OFF_DET = 0;
            }
            break;
        case cPowerDomainPciePort0:
            if (type == cPowerDomainPowerDownDetect)
            {
                rPmu.pciePort01PowerControl.b.PCIE_PORT0_PWRDWN_DET = 1;
            }
            else if (type == cPowerDomainPowerOffDetect)
            {
                rPmu.pciePort01PowerControl.b.PCIE_PORT0_PWROFF_DET = 0;
            }
            else if (type == cPowerDomainRetentionDetect)
            {
                rPmu.pciePort01PowerControl.b.PCIE_PORT0_RET_DET = 0;
            }
            break;
        case cPowerDomainPciePort1:
            if (type == cPowerDomainPowerDownDetect)
            {
                rPmu.pciePort01PowerControl.b.PCIE_PORT1_PWRDWN_DET = 1;
            }
            else if (type == cPowerDomainPowerOffDetect)
            {
                rPmu.pciePort01PowerControl.b.PCIE_PORT1_PWROFF_DET = 0;
            }
            else if (type == cPowerDomainRetentionDetect)
            {
                rPmu.pciePort01PowerControl.b.PCIE_PORT1_RET_DET = 0;
            }
            break;
        case cPowerDomainR8Cluster0:
            if (type == cPowerDomainPowerDownDetect)
            {
                rPmu.cpuCluster0PowerControl[0].b.CLUSTER0_PWRDWN_DET = 1;
            }
            else if (type == cPowerDomainPowerOffDetect)
            {
                rPmu.cpuCluster0PowerControl[0].b.CLUSTER0_PWROFF_DET = 0;
            }
            else if (type == cPowerDomainRetentionDetect)
            {
                rPmu.cpuCluster0PowerControl[0].b.CLUSTER0_RET_DET = 0;
            }
            else if (type == cPowerDomainAbortDetect)
            {
                rPmu.cpuCluster0PowerControl[0].b.CLUSTER0_ABORT_DET = 1;
            }
            break;
        case cPowerDomainR8Cluster1:
            if (type == cPowerDomainPowerDownDetect)
            {
                rPmu.cpuCluster0PowerControl[1].b.CLUSTER0_PWRDWN_DET = 1;
            }
            else if (type == cPowerDomainPowerOffDetect)
            {
                rPmu.cpuCluster0PowerControl[1].b.CLUSTER0_PWROFF_DET = 0;
            }
            else if (type == cPowerDomainRetentionDetect)
            {
                rPmu.cpuCluster0PowerControl[1].b.CLUSTER0_RET_DET = 0;
            }
            else if (type == cPowerDomainAbortDetect)
            {
                rPmu.cpuCluster0PowerControl[1].b.CLUSTER0_ABORT_DET = 1;
            }
            break;
        default:
            break;
    }
}

void HalPmu_ConfigCounterValue(PmuCounterType_t type, uint16_t value)
{
    switch (type)
    {
        case cSocVirtualVddRecovery1:
            rPmu.powerDownCounters0.b.VDDV_RCV1_CNT = value;
            break;
        case cSocVirtualVddRecovery2:
            rPmu.powerDownCounters0.b.VDDV_RCV2_CNT = value;
            break;
        case cSocVirtualVddPowerOff:
            rPmu.powerDownCounters1.b.VDDV_OFF_CNT = value;
            break;
        case cAlwaysOnOscillatorStable:
            rPmu.powerDownCounters0.b.OSC_STABLE_CNT = value;
            break;
        case cAlwaysOnOscillatorPowerDown:
            rPmu.powerDownCounters0.b.PWR_DWN_CNT = value;
            break;
        case cAlwaysOnOscillatorExtendClock:
            rPmu.powerDownCounters1.b.PWR_REF_CNT = value;
            break;
        case cSocDdrPhyPowerDown:
            rPmu.powerDownCounters1.b.DDRPHY_PD_CNT = value;
            break;
        case cSocSramLrmState:
            rPmu.powerDownCounters1.b.SRAM_LRM_CNT = value;
            break;
        case cSocSramPowerUp:
            rPmu.powerDownCounters1.b.SRAM_PWRUP_CNT = value;
            break;
        case cSocMemoryRepairTimout:
            rPmu.powerDownCouters2.b.MEMREPAIR_TIMEOUT_VAL = value;
            break;
        default:
            break;
    }
}

PmuMemoryRepairStatus_t HalPmu_GetMemoryRepairState(PmuMemoryRepairModule_t module)
{
    PmuMemoryRepairStatus_t state = 0;

    switch (module)
    {
        case cMemoryRepairCluster0:
            state = (rPmu.powerControlStatus1.b.CLUSTER0_MEM_REPAIR_STS << 2) |
                    (rPmu.powerControlStatus1.b.CLUSTER0_MEM_REPAIR_TIMEOUT << 1) |
                    (rPmu.powerControlStatus1.b.C0_MEMREPAIR_DONE);
            break;
        case cMemoryRepairCluster1:
            state = (rPmu.powerControlStatus1.b.CLUSTER1_MEM_REPAIR_STS << 2) |
                    (rPmu.powerControlStatus1.b.CLUSTER1_MEM_REPAIR_TIMEOUT << 1) |
                    (rPmu.powerControlStatus1.b.C1_MEMREPAIR_DONE);
            break;
        case cMemoryRepairSOC:
            state = (rPmu.powerControlStatus1.b.SOC_MEM_REPAIR_STS << 2) |
                    (rPmu.powerControlStatus1.b.SOC_MEM_REPAIR_TIMEOUT << 1) |
                    (rPmu.powerControlStatus1.b.IDS_MEMREPAIR_DONE);
            break;
        default:
            break;
    }
    return state;
}

void HalPmu_ConfigMemoryLeakageMode(PmuPowerDomainModule_t domain, bool enable)
{
    switch (domain)
    {
        case cPowerDomainSOC:
            rPmu.powerDownOptions.b.SOC_SRAM_LKG_EN = ((enable == true) ? 1 : 0);
            break;
        case cPowerDomainPciePort0:
            rPmu.pciePort01PowerControl.b.PCIE_PORT0_SRAM_LKG_EN = ((enable == true) ? 1 : 0);
            break;
        case cPowerDomainPciePort1:
            rPmu.pciePort01PowerControl.b.PCIE_PORT1_SRAM_LKG_EN = ((enable == true) ? 1 : 0);
            break;
        case cPowerDomainR8Cluster0:
            rPmu.cpuCluster0PowerControl[0].b.CLUSTER0_SRAM_LKG_EN = ((enable == true) ? 1 : 0);
            break;
        case cPowerDomainR8Cluster1:
            rPmu.cpuCluster0PowerControl[1].b.CLUSTER0_SRAM_LKG_EN = ((enable == true) ? 1 : 0);
            break;
        default:
            break;
    }
}

void HalPmu_ConfigMemoryPowerRegister(PmuMemoryType_t type, bool enable)
{
    if ((type != cUNISram) && (type != cBcmCm3Sram) && (type != cBcmCm3Rom))
    {
        if (enable == true)
        {
            BIT_SET(rPmu.memoryPowerRegisterControlEnable.all, BIT(type));
        }
        else
        {
            BIT_CLR(rPmu.memoryPowerRegisterControlEnable.all, BIT(type));
        }
    }
}

void HalPmu_ConfigMemoryPowerMode(PmuMemoryType_t type, PmuMemoryPowerMode_t powerMode)
{
    switch (powerMode)
    {
        case cMemoryPowerOn:
            BIT_CLR(rPmu.memoryPowerControl0SleepMode.all, BIT(type));
            BIT_CLR(rPmu.memoryPowerControl1DeepSleepMode.all, BIT(type));
            BIT_CLR(rPmu.memoryPowerControl2ShutDownMode.all, BIT(type));
            break;
        case cMemoryPowerControlSleep:
            if ((type != cCpuRom) && (type != cFctRom) && (type != cBcmCm3Rom))
            {
                BIT_SET(rPmu.memoryPowerControl0SleepMode.all, BIT(type));
            }
            break;
        case cMemoryPowerControlDeepSleep:
            if ((type != cCpuRom) && (type != cFctRom) && (type != cBcmCm3Rom))
            {
                BIT_SET(rPmu.memoryPowerControl1DeepSleepMode.all, BIT(type));
            }
            break;
        case cMemoryPowerControlShutDown:
            BIT_SET(rPmu.memoryPowerControl2ShutDownMode.all, BIT(type));
            break;
        default:
            break;
    }
}

uint8_t HalPmu_GetConfigRomSafeMode(void)
{
    if ((rPmu.socRomSafemodeSetting[0] == 0xA0B0C0D0) && (rPmu.socRomSafemodeSetting[1] == 0x1))
    {
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

void HalPmu_ConfigRomSafeMode(bool enable)
{
    if (enable == true)
    {
        rPmu.socRomSafemodeSetting[0] = 0xA0B0C0D0;
        rPmu.socRomSafemodeSetting[1] = 0x1;
    }
    else
    {
        rPmu.socRomSafemodeSetting[0] = 0x0;
        rPmu.socRomSafemodeSetting[1] = 0x0;
    }
}

void HalPmu_ConfigOscillatorOperationMode(PmuOscillatorMode_t mode, bool enable)
{
    switch (mode)
    {
        case cOscillatorOff:
            rPmu.powerDownOptions.b.OSC_OFF_EN = ((enable == true) ? 1 : 0);
            break;
        case cFreeRunOscillatorEnable:
            rPmu.powerDownControl.b.FR_RUN_OSC_EN = ((enable == true) ? 1 : 0);
            break;
        case cFreeRunOscillatorSelect:
            rPmu.powerDownControl.b.FR_RUN_SEL_FW = ((enable == true) ? 1 : 0);
            break;
        case cOscillatorStableCounterValueSelect:
            rPmu.powerDownControl.b.OSC_CNT_SEL = ((enable == true) ? 1 : 0);
            break;
        case cPcieFreeRunOscillatorSelect:
            rPmu.powerDownControl.b.PCIE_FROSC_FW_SEL = ((enable == true) ? 1 : 0);
            break;
        default:
            break;
    }
}

void HalPmu_ForceLogicClockOn(bool enable)
{
    rPmu.powerDownOptions1.b.FORCE_LOGIC_CLK_ON = ((enable == true) ? 1 : 0);
}

void HalPmu_ConfigTimeBaseGeneratorOff(PmuTimeBaseGeneratorType_t type, bool enable)
{
    switch (type)
    {
        case cTimeBaseGeneratorA:
            rPmu.powerDownOptions.b.TBGA_OFF_EN = ((enable == true) ? 1 : 0);
            break;
        case cTimeBaseGeneratorB:
            rPmu.powerDownOptions.b.TBGB_OFF_EN = ((enable == true) ? 1 : 0);
            break;
        case cTimeBaseGeneratorC:
            rPmu.powerDownOptions.b.TBGC_OFF_EN = ((enable == true) ? 1 : 0);
            break;
        case cTimeBaseGeneratorD:
            rPmu.powerDownOptions.b.TBGD_OFF_EN = ((enable == true) ? 1 : 0);
            break;
        default:
            break;
    }
}

void HalPmu_ConfigAdaptiveVoltageScalingMode(PmuAdaptiveVoltageScalingMode_t mode, bool enable)
{
    switch (mode)
    {
        case cAdaptiveVoltageScalingDisable:
            rPmu.powerDownOptions.b.AVS_DISABLE_MODE = ((enable == true) ? 1 : 0);
            break;
        case cAdaptiveVoltageScalingLowVDD:
            rPmu.powerDownOptions.b.AVS_VDD2_MODE = ((enable == true) ? 1 : 0);
            break;
        case cAdaptiveVoltageScalingHold:
            rPmu.powerDownOptions.b.AVS_HOLD_MODE = ((enable == true) ? 1 : 0);
            break;
        default:
            break;
    }
}

void HalPmu_HwEnableNandPhyPower(bool enable)
{
    if (enable)
    {
        rPmu.powerDownOptions.b.NANDPHY_PWRDWN_HW_EN = 1;
    }
    else
    {
        rPmu.powerDownOptions.b.NANDPHY_PWRDWN_HW_EN = 0;
    }
}

void HalPmu_FwEnableNandPhyPower(bool enable)
{
    if (enable)
    {
        rPmu.powerDownOptions.b.FW_NANDPHY_PBD_CORE = 1;
    }
    else
    {
        rPmu.powerDownOptions.b.FW_NANDPHY_PBD_CORE = 0;
    }
}

void HalPmu_ConfigDdr32BitMode(bool enable)
{
    rPmu.powerDownOptions.b.DDR_32BIT_MOD_EN = ((enable == true) ? 1 : 0);
}

void HalPmu_ConfigDdrPhyPowerDownByHwardware(bool enable)
{
    rPmu.powerDownOptions.b.DDRPHY_PD_HW_EN = ((enable == true) ? 1 : 0);
}

void HalPmu_ConfigDdrPhyPowerMode(PmuDdrPhyPowerMode_t mode)
{
    switch (mode)
    {
        case cDdrPhyPowerUp:
            rPmu.powerDownOptions.b.FW_DDRPHY_PU = 1;
            rPmu.powerDownOptions.b.FW_DDRPHY_BYPASS = 0;
            HalCpu_DelayMsec(1);
            rPmu.powerDownOptions.b.DDRPHY_PDB_CORE = 1;
            break;
        case cDdrPhyLowPower:
            rPmu.powerDownOptions.b.DDRPHY_PDB_CORE = 0;
            break;
        case cDdyPhyPowerOff:
            rPmu.powerDownOptions.b.FW_DDRPHY_BYPASS = 1;
            rPmu.powerDownOptions.b.FW_DDRPHY_PU = 0;
            break;
        default:
            break;
    }
}

uint32_t HalPmu_GetDdrPhyPdbCoreSectionStatus(PmuDdrPhySection_t section)
{
    uint32_t status = 0;

    if (section == cDdrPhySection0)
    {
        status = rPmu.powerDownControl.b.DDRPHY_PDB_CORE_SEC0_STS;
    }
    else if (section == cDdrPhySection1)
    {
        status = rPmu.powerDownControl.b.DDRPHY_PDB_CORE_SEC1_STS;
    }

    return status;
}

uint32_t HalPmu_GetBcmModulePowerStatus(PmuPowerDetectBcmModule_t type)
{
    uint32_t status = 0;

    if (type == cPowerDetectCortexM3)
    {
        status = ((rPmu.powerControlStatus1.b.CM3_SLEEPDEEP << 1) | (rPmu.powerControlStatus1.b.CM3_SLEEPING));
    }
    else if (type == cPowerDetectBcm)
    {
        status = ((rPmu.powerControlStatus1.b.SOC_PWRDWN_DET_BCM << 1) | (rPmu.powerControlStatus1.b.SOC_VDDOFF_DET_BCM));
    }
    return status;
}

void HalPmu_DisableSocWakeupReset(bool enable)
{
    rPmu.powerDownOptions.b.SOC_RST_DIS = ((enable == true) ? 1 : 0);
}

Error_t HalPmu_CtrlGpioIntr(bool enable, uint32_t gpioId)
{
    if (gpioId > GPIO_INT_MAX_BITS)
    {
        return cEcOutOfRange;
    }

    if (enable)
    {
        BIT_SET(rPmu.gpioIntrEnable.all, BIT(gpioId));
    }
    else
    {
        BIT_CLR(rPmu.gpioIntrEnable.all, BIT(gpioId));
    }

    return cEcNoError;
}

void HalPmu_SetGpioIntrPolarity(GpioPinSel_t pin, uint32_t edge)
{
    if(edge)
    {
        rPmu.gpioInteruptPolarityControl.b.GPIO_INT_POR |= BIT(pin);
    }
    else
    {
        rPmu.gpioInteruptPolarityControl.b.GPIO_INT_POR &= ~ BIT(pin);
    }
}

uint32_t HalPmu_GetGpioIntrStatus(void)
{
    return rPmu.gpioInteruptStatus.b.GPIO_INT_STS;
}

void HalPmu_ClearGpioIntrStatus(GpioPinSel_t pin)
{
    if(pin < cNumberOfPin)
    {
        rPmu.gpioInteruptStatus.b.GPIO_INT_STS = BIT(pin);
    }
    else
    {
        rPmu.gpioInteruptStatus.b.GPIO_INT_STS = 0x3FFF;
    }
}

void HalPmu_SetDbgDdrPhy(bool enable)
{
    rPmu.debugPurposeRegister.b.DBG_DDRPHY_EN = enable;
}

Error_t HalPmu_SetDbgDdrPhyBypass(uint8_t bypassIdx, bool enable)
{
    Error_t error = cEcNoError;

    if (enable == true)
    {
        HalPmu_SetDbgDdrPhy(true);
    }

    switch (bypassIdx)
    {
        case 0:
            rPmu.debugPurposeRegister.b.DBG_DDRPHY_BYPASS_0 = enable;
            break;
        case 1:
            rPmu.debugPurposeRegister.b.DBG_DDRPHY_BYPASS_1 = enable;
            break;
        case 2:
            rPmu.debugPurposeRegister.b.DBG_DDRPHY_BYPASS_2 = enable;
            break;
        default:
            error = cEcInvalidParameter;
            break;
    }

    return error;
}

Error_t HalPmu_SetDbgDdrPhyPu(uint8_t puIdx, bool enable)
{
    Error_t error = cEcNoError;

    if (enable == true)
    {
        HalPmu_SetDbgDdrPhy(true);
    }

    switch (puIdx)
    {
        case 0:
            rPmu.debugPurposeRegister.b.DBG_DDRPHY_PU_0 = enable;
            break;
        case 1:
            rPmu.debugPurposeRegister.b.DBG_DDRPHY_PU_1 = enable;
            break;
        case 2:
            rPmu.debugPurposeRegister.b.DBG_DDRPHY_PU_2 = enable;
            break;
        default:
            error = cEcInvalidParameter;
            break;
    }

    return error;
}

bool HalPmu_SmBusIsReset(void)
{
    return (rPmu.pcieSmbusPowerControlStatus.b.SMBALERT_RST_STS == 1) ? true : false;
}

void HalPmu_SmBusClearResetInterrupt(void)
{
    rPmu.pcieSmbusPowerControlStatus.b.SMBALERT_RST_STS = 1;
}

bool HalPmu_SmBusGetAlertResetPolarity(void)
{
    return (rPmu.gpioInteruptPolarityControl.b.SMBALERT_RST_POR == 1) ? true: false;
}

Error_t HalPmu_SmBusEnableResetInterrupt(SmBusInterruptPolarityMode_t triggerEdge, bool enable)
{
    if (enable)
    {
        rPmu.pcieClkreqAndSmbusIntrEnable.b.SMBALERT_INT_ENABLE = 1;

        if (cSmBusFallingEdge == triggerEdge)
        {
            rPmu.gpioInteruptPolarityControl.b.SMBALERT_RST_POR = 0;
        }
        else
        {
            rPmu.gpioInteruptPolarityControl.b.SMBALERT_RST_POR = 1;
        }
    }
    else
    {
        rPmu.pcieClkreqAndSmbusIntrEnable.b.SMBALERT_INT_ENABLE = 0;
    }

    return cEcNoError;
}
/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
