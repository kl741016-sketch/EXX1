// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file HalPcieLink_Fpga.c
*
* The Pcie link module APIs source file for Exerciser on FPGA.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "RegClockPll.h"
#include "RegPcie.h"
#include "RegPciePfX2.h"
#include "RegPcieX4Assist.h"
#include "RegPcieX2Assist.h"
#include "RegPcieIatuX4.h"
#include "RegPciePfMaskX4.h"
#include "RegPciePfMaskX2.h"
#include "RegPcieVfX4.h"
#include "HalPcieLink.h"
#include "MrvlGen.h"
#include "SysTypes.h"
#include "FwConfig.h"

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
#define NVME_CTRL_AHB_ADDRESS  0x16000000

#define FPGA_SRIOV_PF_ADDR_OFFSET          0x178
#define FPGA_SRIOV_BAR_MASK_ADDR_OFFSET    0x419C

#define PCIE_SRIOV_PF_PORT1_FID 33

//Check whether the specified PF Number of portId is valid.
#define CHECK_PCIE_PF_NUMBER(portId, pfNum, error)    \
if (portId == cPciePort0)                             \
{                                                     \
    CHECK_PCIE_PORT0_PF_NUMBER(pfNum, error);         \
}                                                     \
else                                                  \
{                                                     \
    CHECK_PCIE_PORT1_PF_NUMBER(pfNum, error);         \
}

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
typedef struct
{
    SriovBase_t sriovBase;                                                  // 0x178 : SRIOV_BASE_REG / SRIOV_BASE_REG
    Capabilities_t capabilities;                                            // 0x17C : CAPABILITIES_REG / CAPABILITIES_REG
    StatusControl_t statusControl;                                          // 0x180 : STATUS_CONTROL_REG / STATUS_CONTROL_REG
    TotalVfsInitialVfs_t totalVfsInitialVfs;                                // 0x184 : TOTAL_VFS_INITIAL_VFS_REG / TOTAL_VFS_INITIAL_VFS_REG
    SriovNumVfs_t sriovNumVfs;                                              // 0x188 : SRIOV_NUM_VFS / SRIOV_NUM_VFS
    SriovVfOffsetPosition_t sriovVfOffsetPosition;                          // 0x18C : SRIOV_VF_OFFSET_POSITION / SRIOV_VF_OFFSET_POSITION
    VfDeviceId_t vfDeviceId;                                                // 0x190 : VF_DEVICE_ID_REG / VF_DEVICE_ID_REG
    uint32_t supPageSizesSriovSupPageSize;                                  // 0x194 : SUP_PAGE_SIZES_REG / SUP_PAGE_SIZES_REG
    uint32_t systemPageSize;                                                // 0x198 : SYSTEM_PAGE_SIZE_REG / SYSTEM_PAGE_SIZE_REG
    SriovBar0_t sriovBar0[6];                                               // 0x19C : SRIOV_BAR0_REG / SRIOV_BAR0_REG
    VfMigrationStateArray_t vfMigrationStateArray;                          // 0x1B4 : VF_MIGRATION_STATE_ARRAY_REG / VF_MIGRATION_STATE_ARRAY_REG
} PciePfX4Sriov_t;

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static void PcieP0MiscInit(void);
static void PcieP1MiscInit(void);
static void SetupPcieP0Bar(void);
//static void setupPcieP1Bar(void);

static void SetupPxdCap(uint32_t portId);
static void SetupPxlCap(PxCapAttr_t pxCapAttr, uint32_t portId);
static void SetupPxdCap2(bool ltrSupport, uint32_t portId);
static void SetupPxdC2(uint32_t portId);
static void SetupPcieSpeed(PcieSpeed_t speed, uint32_t portId);
static void SetupPcieWidth(PcieLaneWidth_t width, uint32_t portId);

static void SetupPcieP0SriovCap(uint32_t functionNumber, uint32_t totalVfs, uint32_t functionQueueNumber);

static uint8_t GetPcieLinkLtssmState(uint32_t portId);
static volatile PciePfX4Sriov_t* GetSriovPfAddrOnFpga(void);
static volatile SriovBar0Mask_t* GetSriovBarMaskAddrOnFpga(void);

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

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/
extern uint8_t  GetPciePhyPmState(PciePort_t portId);
extern uint32_t GetPciePhyLaneStatus0(PciePort_t portId);
extern uint32_t GetPciePhyLaneStatus1(PciePort_t portId);
extern uint32_t GetPciePhyLaneStatus3(PciePort_t portId);
extern PcieLinkState_t GetPcieLinkL1SubState(PciePort_t portId);

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Initialize Pcie Link miscellaneous setting
           When Pcie Pclk output is enabled, call this function to initialize pcie link
           miscellaneous setting

    @param[in]  portId                Pcie Port index
    @param[in]  phyicalFunctionCount  Pcie phyical function count
    @param[in]  nvmeDstrd             Doorbell Stride size. When you change the value of MSIx table and PBA table, please make sure the configuration of         \n
                                      doorbell stride of NVMe CAP and iATU address match the change. Use 'HalNvme_ControllerConfigureCap' to configure NVMe CAP, \n
                                      'HalPcie_LinkMapNvmeSpace' to configure iATU address, 'HalPcie_LinkSetupSriovCap' to configure VF Capability.              \n
                                      You also can use 'HalPcie_CheckDbStrideConsistent' to check whether the configuration match with each other.               \n
                                       -cNvmeDoorBellStride4Byte      Doorbell stride is 4 Bytes
                                       -cNvmeDoorBellStride8Byte,     Doorbell stride is 8 Bytes
                                       -cNvmeDoorBellStride16Byte,    Doorbell stride is 16 Bytes
                                       -cNvmeDoorBellStride32Byte,    Doorbell stride is 32 Bytes
                                       -cNvmeDoorBellStride64Byte,    Doorbell stride is 64 Bytes
                                       -cNvmeDoorBellStride128Byte,   Doorbell stride is 128 Bytes
                                       -cNvmeDoorBellStride256Byte,   Doorbell stride is 256 Bytes
                                       -cNvmeDoorBellStride512Byte,   Doorbell stride is 512 Bytes
                                       -cNvmeDoorBellStride1024Byte,  Doorbell stride is 1 KBytes
                                       -cNvmeDoorBellStride2048Byte,  Doorbell stride is 2 KBytes
                                       -cNvmeDoorBellStride4096Byte,  Doorbell stride is 4 KBytes

    @return     Error_t               cEcInvalidParameter: phyicalFunctionCount range in 0x1 - 0x16, or the value of nvmeDstrd is not supported
                                      cEcNoError: Configure successful
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_LinkMiscInit(PciePort_t portId, uint32_t phyicalFunctionCount, NvmeDoorBellStrideSize_t nvmeDstrd)
{
    CHECK_DSTRD_RANGE(nvmeDstrd);
    CHECK_PCIE_PF_NUMBER(portId, phyicalFunctionCount, cEcInvalidParameter);

    if(portId == cPciePort0)
    {
        PcieP0MiscInit();
    }
    else //(portId == cPciePort1)
    {
        PcieP1MiscInit();
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie power management capability
           If firmware want to use power management capability, call this function to setup
           power management capability.

    @param[in]  portId  Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkSetupPciePmCap(PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        // rPciePf.powerMngCapabili.b.PME_SUPPORT = 0x19;
        // rPciePf.powerMngCapabili.b.D2_SUPPORT = 0;
        // rPciePf.powerMngCapabili.b.D1_SUPPORT = 0;
        // rPciePf.powerMngCapabili.b.AUX_CURR = 0;
        // rPciePf.powerMngCapabili.b.DSI = 0;

        // rPciePf.powerMngCtrlAndStat.b.NO_SOFT_RST= 1;
    }
    else //(portId == cPciePort1)
    {
        // rPciePf1.powerMngCapabili.b.PME_SUPPORT = 0;
        // rPciePf1.powerMngCapabili.b.D2_SUPPORT = 0;
        // rPciePf1.powerMngCapabili.b.D1_SUPPORT = 0;
        // rPciePf1.powerMngCapabili.b.AUX_CURR = 0;
        // rPciePf1.powerMngCapabili.b.DSI = 0;

        // rPciePf1.powerMngCtrlAndStatPort1.b.NO_SOFT_RST_P1= 1; // No Soft Reset
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Setup pcie msi capability
           This function is called when setup pci capability

    @param[in]  pciMsi64bitAddrCap   MSI 64-bit Address Capable
                                     True: MSI 64-bit Address is enabled
                                     False: MSI 64-bit Address is disabled

    @param[in]  portId               Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkSetupMsiCap(bool pciMsi64bitAddrCap, PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        // rPciePf.msiCapabiliIdNxtPtrCapabiliCtrl.b.PCI_MSI_64_BIT_ADDR_CAP = (pciMsi64bitAddrCap == true)?1:0;
    }
    else //(portId == cPciePort0)
    {
        // rPciePf1.msiCapabiliIdNxtPtrCapabiliCtrlPort.b.PCI_MSI_64_BIT_ADDR_CAP_P1 = (pciMsi64bitAddrCap == true)?1:0;;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Setup pcie msix capability
           This function is called when setup pci capability

    @param[in]  pciMsiTableSize      MSI-X Table Size
                                     When Msix and SRIOV is supported, this value
                                     should be set to port 0 max func queue number -1

                                     When Msix is support but SRIOV is not supported,
                                     this value should be set to hardware max interrupt
                                     vector -1

                                     If Msix is not suppoted, this value would not be set

    @param[in]  portId               Pcie Port index

    @param[in]  nvmeDstrd            Doorbell Stride size. This API will change the configuration of PF MSIx tables and PBA tables based on nvmeDstrd,   \n
                                     please make sure the configuration of doorbell stride of NVMe CAP and iATU address match the change.                \n
                                     Use 'HalNvme_ControllerConfigureCap' to configure NVMe CAP, 'HalPcie_LinkMapNvmeSpace' to configure iATU address    \n
                                     'HalPcie_LinkSetupSriovCap' to configure VF Capability.                                                             \n
                                     You also can use 'HalPcie_CheckDbStrideConsistent' to check whether the configuration match with each other.        \n
                                     * A0/A1/FPGA only support cNvmeDoorBellStride4Byte.
                                      -cNvmeDoorBellStride4Byte      Doorbell stride is 4 Bytes
                                      -cNvmeDoorBellStride8Byte,     Doorbell stride is 8 Bytes
                                      -cNvmeDoorBellStride16Byte,    Doorbell stride is 16 Bytes
                                      -cNvmeDoorBellStride32Byte,    Doorbell stride is 32 Bytes
                                      -cNvmeDoorBellStride64Byte,    Doorbell stride is 64 Bytes
                                      -cNvmeDoorBellStride128Byte,   Doorbell stride is 128 Bytes
                                      -cNvmeDoorBellStride256Byte,   Doorbell stride is 256 Bytes
                                      -cNvmeDoorBellStride512Byte,   Doorbell stride is 512 Bytes
                                      -cNvmeDoorBellStride1024Byte,  Doorbell stride is 1 KBytes
                                      -cNvmeDoorBellStride2048Byte,  Doorbell stride is 2 KBytes
                                      -cNvmeDoorBellStride4096Byte,  Doorbell stride is 4 KBytes

    @return     Error_t              cEcNoError: Configure successful
                                     cEcInvalidParameter: The value of nvmeDstrd is not supported
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_LinkSetupMsixCap(uint32_t pciMsiTableSize, PciePort_t portId, NvmeDoorBellStrideSize_t nvmeDstrd)
{
    CHECK_DSTRD_RANGE(nvmeDstrd);

    if (portId == cPciePort0)
    {
        rPciePfX4.pciePfX4PciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = pciMsiTableSize;
        rPciePfX4.pciePfX4MsixTableOffset.all = 0x4000;
        rPciePfX4.pciePfX4MsixPbaOffset.all = 0xa000;

        rPciePfMaskX4.pciePfMaskX4ShadowPciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = pciMsiTableSize;
        rPciePfMaskX4.pciePfMaskX4ShadowMsixTableOffset.all = 0x4000;
        rPciePfMaskX4.pciePfMaskX4ShadowMsixPbaOffset.all = 0xa000;
    }
    else //(portId == cPciePort1)
    {
        // rPciePf1.msiXCapabiliIdNxtPtrCtrlPort.b.PCI_MSIX_TABLE_SIZE_P1 = pciMsiTableSize;

        // rPciePf1.msiXTblOsAndBirPort1.all = 0x00002000;
        // rPciePf1.msiXPbaOsAndBirPort1.all = 0x00003000;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pci Express capability
           If firmware want to use Pci Express capability, call this function to setup
           Pci Express capability capability.

    @param[in]  pxCapAttr    Pci Express capability setup attribute, for details,
                             see PxCapAttr_t

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkSetupPxCap(PxCapAttr_t pxCapAttr, PciePort_t portId)
{
    SetupPxdCap(portId);
    SetupPxlCap(pxCapAttr, portId);

    SetupPxdCap2(pxCapAttr.ltrSupport, portId);

    SetupPxdC2(portId);
}

//-----------------------------------------------------------------------------
/**
    @brief Setup VPD capability

    @param[in]  portId  Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkSetupVpdCap(PciePort_t portId)
{
//    uint32_t pciCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4VpdBase) : MEMBER_OFFSET(PciePfX2_t, pciePfX2VpdBase);
//    PCI_BUILD_CAP_LINKED_LIST(portId, pciCapOffset);
}

//-----------------------------------------------------------------------------
/**
    @brief Setup pcie Advanced Error Reporting capability
           If firmware want to use Advanced Error Reporting, call this function to setup
           Advanced Error Reporting capability.

    @param[in]  portId               Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkSetupAerCap(PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        // Advanced Error capability and control
        // rPciePf.aerCapabiliAndCtrl.b.ECRC_GEN_CAP = 1;
        // rPciePf.aerCapabiliAndCtrl.b.ECRC_GEN_EN = 1;
        // rPciePf.aerCapabiliAndCtrl.b.ECRC_CHECK_CAP = 1;
        // rPciePf.aerCapabiliAndCtrl.b.ECRC_CHECK_EN = 1;
    }
    else //(portId == cPciePort1)
    {
        // // Advanced Error capability and control
        // rPciePf1.advancedErrCapabiliAndCtrlPort1.b.ECRC_GEN_CAP = 1;
        // rPciePf1.advancedErrCapabiliAndCtrlPort1.b.ECRC_GEN_EN = 1;
        // rPciePf1.advancedErrCapabiliAndCtrlPort1.b.ECRC_CHECK_CAP = 1;
        // rPciePf1.advancedErrCapabiliAndCtrlPort1.b.ECRC_CHECK_EN = 1;
    }
}

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe Device Serial Number Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupDevSn(PciePort_t portId)
{
    //uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4SnBase) : MEMBER_OFFSET(PciePfX2_t, pciePfX2SnBase);
    //PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
}
//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe Power Budget Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupPwrBudget(PciePort_t portId)
{
    //uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4PbBase) : MEMBER_OFFSET(PciePfX2_t, pciePfX2PbBase);
    //PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
}
//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe Alternative Routing ID Interpretation Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupAri(void)
{
    //uint32_t pcieCapOffset = MEMBER_OFFSET(PciePfX4_t, ariBase);
    //PCIE_BUILD_CAP_LINKED_LIST(cPciePort0, pcieCapOffset);
}

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe Secondary Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetup2ndPcie(PciePort_t portId)
{
    //uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4SpcieCapHeader) : MEMBER_OFFSET(PciePfX2_t, pciePfX2SpcieCapHeader);
    //PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
}

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize Physical Layer 16.0 GT/s Extended Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupPhyLayer16Gts(PciePort_t portId)
{
    //uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4Pl16gExtCapHdr) : MEMBER_OFFSET(PciePfX2_t, pciePfX2Pl16gExtCapHdr);
    //PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);

}

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize Margining Extended Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupPcieConfigForMargining(PciePort_t portId)
{
    //uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4MarginExtCapHdr) : MEMBER_OFFSET(PciePfX2_t, pciePfX2MarginExtCapHdr);
    //PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
}

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize Capability ID, version, next offset

    @param[in]  none

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupPcieExtCapHdr(void)
{
    //uint32_t pcieCapOffset = MEMBER_OFFSET(PciePfX4_t, pciePfX4Pl32gExtCapHdr);
    //PCIE_BUILD_CAP_LINKED_LIST(cPciePort0, pcieCapOffset);
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie configuration for Sriov
           HalPcie_LinkMapNvmeSpace and HalPcie_LinkSetupSriovCap
           is mutually exclusion. Usually, if SRIOV is support, this function should be called.
           This function should be called after Pcie capability is set.

    @param[in]  functionNumber          function number

    @param[in]  totalVfs                total number of vfs

    @param[in]  functionQueueNumber     function queue number of this port

    @param[in]  portId                  Pcie Port index

    @param[in]  nvmeDstrd               Doorbell Stride size. This API will change the configuration of MSIx tables, PBA tables and iATU address based on nvmeDstrd, \n
                                        please make sure the configuration of doorbell stride of NVMe CAP match the change.                                          \n
                                        Use 'HalNvme_ControllerConfigureCap' to configure NVMe CAP, 'HalPcie_LinkMapNvmeSpace' to configure iATU address             \n
                                        'HalPcie_LinkSetupMsixCap' to configure PF Msix table and PBA table. You also can use 'HalPcie_CheckDbStrideConsistent' to   \n
                                        check whether the configuration match with each other.                                                                       \n
                                        * A0/A1/FPGA only support cNvmeDoorBellStride4Byte.
                                         -cNvmeDoorBellStride4Byte      Doorbell stride is 4 Bytes
                                         -cNvmeDoorBellStride8Byte,     Doorbell stride is 8 Bytes
                                         -cNvmeDoorBellStride16Byte,    Doorbell stride is 16 Bytes
                                         -cNvmeDoorBellStride32Byte,    Doorbell stride is 32 Bytes
                                         -cNvmeDoorBellStride64Byte,    Doorbell stride is 64 Bytes
                                         -cNvmeDoorBellStride128Byte,   Doorbell stride is 128 Bytes
                                         -cNvmeDoorBellStride256Byte,   Doorbell stride is 256 Bytes
                                         -cNvmeDoorBellStride512Byte,   Doorbell stride is 512 Bytes
                                         -cNvmeDoorBellStride1024Byte,  Doorbell stride is 1 KBytes
                                         -cNvmeDoorBellStride2048Byte,  Doorbell stride is 2 KBytes
                                         -cNvmeDoorBellStride4096Byte,  Doorbell stride is 4 KBytes

    @return     Error_t                 cEcNoError: Configure successful
                                        cEcInvalidParameter: The value of nvmeDstrd is not supported
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_LinkSetupSriovCap(uint32_t functionNumber, uint32_t totalVfs, uint32_t functionQueueNumber, PciePort_t portId, NvmeDoorBellStrideSize_t nvmeDstrd)
{
    CHECK_DSTRD_RANGE(nvmeDstrd);
    if(portId == cPciePort0)
    {
        SetupPcieP0SriovCap(functionNumber, totalVfs, functionQueueNumber);
    }
    else //(portId == cPciePort1)
    {
        return cEcInvalidParameter;
    }

    return cEcNoError;
}

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize structure Extended Capability

    @param[in]  none

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupPcieExtCap(PciePort_t portId)
{
    //uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4TphExtCapHdr) : MEMBER_OFFSET(PciePfX2_t, pciePfX2TphExtCapHdr);
    //PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
}

//-----------------------------------------------------------------------------
/**
    @brief Setup pcie Latency tolerance reporting(Ltr) capability
           If firmware want to use Ltr capability, call this function to setup
           Ltr capability.

    @param[in]  portId                  Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkSetupLtrCap(PciePort_t portId)
{
    //uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4LtrCapHdr) : MEMBER_OFFSET(PciePfX2_t, pciePfX2LtrCapHdr);
    //PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);

    rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.LTR_EN = 1;                // 0x10080000[31] LTR Mechanism enable

    // Enable Autonomous LTR Message for LTR Enable.
    rPcieAssistX4.pcieX4AssistPcieCoreLtrMessageControl.b.LTR_EN_EN = 1;      // 0x100800DC[31]
    rPcieAssistX4.pcieX4AssistPcieCoreLtrMessageControl.b.LTR_L1_2_EN = 0;    // 0x100800DC[30]
}

//-----------------------------------------------------------------------------
/**
    @brief Setup pcie L1 subustate capability
           If firmware want to use L1 subustate capability, call this function to setup
           L1 subustate capability capability.

    @param[in]  l1SubStateCapSup        Pci supported L1 substate capability
                                        cPciPmL12Support      = BIT(0),      ///<BIT [0] PCI-PM L12 Supported.
                                        cPciPmL11Support      = BIT(1),      ///<BIT [1] PCI-PM L11 Supported.
                                        cAspmL12Supported     = BIT(2),      ///<BIT [2] ASPM L12 Supported.
                                        cAspmL11Supported     = BIT(3),      ///<BIT [3] ASPM L11 Supported.
                                        cL1PmSubSupported     = BIT(4)       ///<BIT [4] L1 PM Substates Supported.

    @param[in]  l1EntranceLtc           L1 Entrance Latency.
                                        c1usLtc = 0,      ///< 0h: Ltr Entrance latency is 1 us
                                        c2usLtc,          ///< 1h: Ltr Entrance latency is 2 us
                                        c4usLtc,          ///< 2h: Ltr Entrance latency is 4 us
                                        c8usLtc,          ///< 3h: Ltr Entrance latency is 8 us
                                        c16usLtc,         ///< 4h: Ltr Entrance latency is 16 us(default)
                                        c32usLtc,         ///< 5h: Ltr Entrance latency is 32 us
                                        c64usLtc          ///< 6h: Ltr Entrance latency is 64 us

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkSetupL1SubStateCap(uint32_t l1SubStateCapSup, L1EntranceLtc_t l1EntranceLtc, PciePort_t portId)
{
    //uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4L1subCapHeader) : MEMBER_OFFSET(PciePfX2_t, pciePfX2L1subCapHeader);
    //PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);

    // rPciePf.ackFrqAndL0L1AspmCtrl.b.L1_ENTRANCE_LATENCY  = l1EntranceLtc;
    /*Turn off Application transfer pending enable for ASPM
     * SSDD-7360
     * app_xfer_pending = EP_ASSIST+0x4[12] & (EP_ASSIST+0x4[11] | NVMe_xfer_pending)
     * */
    //rPcieAssistX4.pcieX4AssistPcieCoreGlobal1.b.APP_XFER_PENDING_EN = 0;   //1008_0004[12] = 0

    //REFCLK_RX control from PHY
    //rPcieAssistX4.pcieX4AssistPcieCoreReferenceClockRx.b.REFCLK_RX_EN_FWCTRL =1;   //RX_EN cntrl
    //rPcieAssistX4.pcieX4AssistPcieCoreReferenceClockRx.b.REFCLK_RX_EN =1;

    // rPciExpressX4Assist.pciExpressCoreRefClkRx.b.REFCLK_RX_PU_SEL = 1;   //RX_PU_SEL
    //rPcieAssistX4.pcieX4AssistPcieCoreReferenceClockRx.b.REFCLK_RX_PU = 1;   //RX_PU

    //rClockAndPll.pcieResetControl.b.PHY_OFFSET_EN_ENABLE = 1;   //PHY OFFSET_EN

    // Broadcast to host L1 Sub State capability
    // rPciePf.l1SubstateCapabili.b.L1_1_PCIPM_SUPPORT = l1SubStateCapSup & cPciPmL11Support;    //PCI-PM L1.1 support
    // rPciePf.l1SubstateCapabili.b.L1_2_PCIPM_SUPPORT = l1SubStateCapSup & cPciPmL12Support;    //PCI-PM L1.2 support
    // rPciePf.l1SubstateCapabili.b.L1_1_ASPM_SUPPORT = l1SubStateCapSup & cAspmL11Supported;    //ASPM L1.1 support
    // rPciePf.l1SubstateCapabili.b.L1_2_ASPM_SUPPORT = l1SubStateCapSup & cAspmL12Supported;    //ASPM L1.2 support

    //rPcieAssistX4.pcieX4AssistPcieCoreGlobal1.b.AUTO_L1_EXIT_EN = 1;       // B[31]  wake up link when AXI transactions are issued.
    //rPcieAssistX4.pcieX4AssistPcieCoreGlobal1.b.AUTO_L1_EXIT_MSI_EN = 1;   // B[30]  for MSI interrupt (msi_req signal)

    //rPcieAssistX4.pcieX4AssistPcieCoreGlobal1.b.APP_XFER_PENDING_EN = 0;   // Clear R10080004[12] (APP_XFER_PENDING_EN)

    //rPcieAssistX4.pcieX4AssistPcieCoreGlobal1.b.APP_XFER_PENDING_FW = 0;   // Clear R10080004[11] (APP_XFER_PENDING_FW)

    //rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.APP_READY_ENTR_L23 = 1;    // 0x10080000[21] Application Ready to Enter L23
}

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe Dynamic Power Alloc (DPA) Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupDpa(PciePort_t portId)
{
    //uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4DpaExtCapHdr) : MEMBER_OFFSET(PciePfX2_t, pciePfX2DpaExtCapHdr);
    //PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);

}

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe LN Requester Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupLnr(PciePort_t portId)
{
    //uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4LnrExtCapHdrOff) : MEMBER_OFFSET(PciePfX2_t, pciePfX2LnrExtCapHdrOff);
    //PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
}

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe RAS Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupRas(PciePort_t portId)
{
    //uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4RasDesCapHeader) : MEMBER_OFFSET(PciePfX2_t, pciePfX2RasDesCapHeader);
    //PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
}

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe RAS DP Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupRasdp(PciePort_t portId)
{
    //uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4RasdpExtCapHdrOff) : MEMBER_OFFSET(PciePfX2_t, pciePfX2RasdpExtCapHdrOff);
    //PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
}

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe Dlink Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupDlink(PciePort_t portId)
{
    //uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4DataLinkFeatureExtHdrOff) : MEMBER_OFFSET(PciePfX2_t, pciePfX2DataLinkFeatureExtHdrOff);
    //PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the PCIe BAR.

    @param[in]  portId      PCIe Port index
    @param[in]  barIndx     PCIe BAR index
    @param[in]  bufferSize  the buffer size of the BAR region, in unit of Bytes.
    @param[in]  enable      enable or disable bar

    @return     Error_t   cEcOutOfRange : portId or barIndx is invalid
                          cEcNoError : configure success
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_LinkConfigureBar(PciePort_t portId, PcieBarIndx_t barIndx, uint32_t bufferSize, bool enable)
{
    if(portId > cPciePort1 || barIndx > cPcieBar5)
    {
        return cEcOutOfRange;
    }
    PciePfMaskX2Bar0Mask_t pciePfMaskBarMask;
    pciePfMaskBarMask.all = 0;
    pciePfMaskBarMask.b.PCI_TYPE0_BAR0_ENABLED = enable ? 1 : 0;
    pciePfMaskBarMask.b.PCI_TYPE0_BAR0_MASK = (bufferSize - 1) >> 1;

    if(portId == cPciePort0)
    {
        rPciePfMaskX4.pciePfMaskX4Bar0Mask[barIndx].all = pciePfMaskBarMask.all;
    }
    else
    {
        rPciePfMaskX2.pciePfMaskX2Bar0Mask[barIndx].all = pciePfMaskBarMask.all;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the CMB start address in host.

    @param[in]  portId      PCIe Port index.

    @return     uint32_t    the CMB start address in host.
                            U32_MAX: portId is out of range.
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_LinkGetCmbHostAddr(PciePort_t portId)
{
    if(portId > cPciePort1)
    {
        return U32_MAX;
    }

    return (portId == cPciePort0) ? (rPciePfX4.pciePfX4Bar0[4].b.BAR0_START << 4) : (rPciePfX2.pciePfX2Bar0[4].b.BAR0_START << 4);
}

//-----------------------------------------------------------------------------
/**
    @brief Setup the PCIe configurations accroding to Controller Memory Buffer, including BAR setting and iATU setting.

    @param[in]  portId      PCIe Port index.
    @param[in]  enable      enable or disable the CMB function.
    @param[in]  addrHigh    MSB 32 bits [63:32] of the CMB physical memory address.
    @param[in]  addrLow     LSB 32 bits [31:0] of the CMB physical memory address.
    @param[in]  bufferSize  the buffer size of the CMB region, in unit of Bytes.

    @return     Error_t     cEcNoError: Success.
                            cEcOutOfRange: portId is out of range.
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_LinkSetupCmb(PciePort_t portId, bool enable, uint32_t addrHigh, uint32_t addrLow, uint32_t bufferSize)
{
    if(portId > cPciePort1)
    {
        return cEcOutOfRange;
    }
    if(cPciePort0 == portId)
    {
        if(enable)
        {
            //CMB BAR4
            HalPcie_LinkConfigureBar(cPciePort0, cPcieBar4, bufferSize, enable);
            //Change iATU settings
            uint32_t value = *(volatile uint32_t*)(0xD000C500);
            BIT_CLR(value, BIT(20) | BIT(0));
            *(volatile uint32_t*)0xD000C500 = value;

            value = *(volatile uint32_t*)(0xD000C504);
            BIT_CLR(value, BIT(8) | BIT(9) | BIT(10));
            BIT_SET(value, BIT(30) | BIT(31) | BIT(10));
            *(volatile uint32_t*)0xD000C504 = value;

            *(volatile uint32_t*)0xD000C514 = addrLow;
            *(volatile uint32_t*)0xD000C518 = addrHigh;
        }
        else
        {
            rPciePfMaskX4.pciePfMaskX4Bar0Mask[4].all= 0;
        }
    }
    else//cPciePort1
    {
    }

    return cEcNoError;
}

uint32_t HalPcie_LinkGetPmrHostStartAddress(PciePort_t portId, PcieBarIndx_t pmrBarIdx)
{
    if (portId > cPciePort1)
    {
        return U32_MAX;
    }

    return (portId == cPciePort0) ? (rPciePfX4.pciePfX4Bar0[pmrBarIdx].b.BAR0_START << 4) : (rPciePfX2.pciePfX2Bar0[pmrBarIdx].b.BAR0_START << 4);
}

//-----------------------------------------------------------------------------
/**
    @brief Setup the PCIe configurations accroding to Persistent Memory Region, including BAR setting and iATU setting.

    Note: this function is an empty function,
          it is only used to make the 'rmk  1333 Standard Fpga_Ramdrive0' to build successfully

**/
//-----------------------------------------------------------------------------
Error_t HalPcie_LinkSetupPmr(PciePort_t portId,
                            bool enable,
                            uint32_t addrHigh,
                            uint32_t addrLow,
                            uint32_t bufferSize,
                            PcieBarIndx_t pmrBarIdx)
{
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Map Pci Bar 0 to NVMe memory space.
           HalPcie_LinkMapNvmeSpace and HalPcie_LinkSetupSriovCap
           is mutually exclusion. Usually, if SRIOV is not support, this function should be called
           to help initialize Pcie logic. This function should be called after Pcie capability is
           set.

    @param[in]  portId                Pcie Port index
    @param[in]  phyicalFunctionCount  Pcie phyical function count
    @param[in]  nvmeDstrd             Doorbell Stride size.This API will change the configuration of iATU address based on nvmeDstrd,                            \n
                                      please make sure the configuration of doorbell stride of NVMe CAP and MSIx tables and PBA tables match the change.         \n
                                      Use 'HalNvme_ControllerConfigureCap' to configure NVMe CAP, 'HalPcie_LinkSetupSriovCap' to configure VF Capability.        \n
                                      'HalPcie_LinkSetupMsixCap' to configure PF Msix table and PBA table. You also can use 'HalPcie_CheckDbStrideConsistent' to \n
                                      check whether the configuration match with each other.                                                                     \n
                                      * A0/A1/FPGA only support cNvmeDoorBellStride4Byte.
                                       -cNvmeDoorBellStride4Byte      Doorbell stride is 4 Bytes
                                       -cNvmeDoorBellStride8Byte,     Doorbell stride is 8 Bytes
                                       -cNvmeDoorBellStride16Byte,    Doorbell stride is 16 Bytes
                                       -cNvmeDoorBellStride32Byte,    Doorbell stride is 32 Bytes
                                       -cNvmeDoorBellStride64Byte,    Doorbell stride is 64 Bytes
                                       -cNvmeDoorBellStride128Byte,   Doorbell stride is 128 Bytes
                                       -cNvmeDoorBellStride256Byte,   Doorbell stride is 256 Bytes
                                       -cNvmeDoorBellStride512Byte,   Doorbell stride is 512 Bytes
                                       -cNvmeDoorBellStride1024Byte,  Doorbell stride is 1 KBytes
                                       -cNvmeDoorBellStride2048Byte,  Doorbell stride is 2 KBytes
                                       -cNvmeDoorBellStride4096Byte,  Doorbell stride is 4 KBytes

    @return     Error_t                 cEcNoError: Configure successful
                                        cEcInvalidParameter: phyicalFunctionCount range in 0x1 - 0x16, or The value of nvmeDstrd is not supported
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_LinkMapNvmeSpace(PciePort_t portId, uint32_t phyicalFunctionCount, NvmeDoorBellStrideSize_t nvmeDstrd)
{
    CHECK_DSTRD_RANGE(nvmeDstrd);
    CHECK_PCIE_PF_NUMBER(portId, phyicalFunctionCount, cEcInvalidParameter);

    if(portId == cPciePort0)
    {
        volatile uint32_t value = rPcieIatuX4.pcieIatuX4IatuRegionCtrl1OffInbound0.all;
        value &= ~BIT(20);
        value &= ~BIT(0);
        *(volatile uint32_t*)0xD000C300 = value;

        value = rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.all;
        BIT_CLR(value, BIT(8) | BIT(9) | BIT(10) | BIT(20) | BIT(26));
        BIT_SET(value, BIT(19) | BIT(30) | BIT(31));
        *(volatile uint32_t*)0xD000C304 = value;
        *(volatile uint32_t*)0xD000C314 = NVME_CTRL_AHB_ADDRESS;
        *(volatile uint32_t*)0xD000C318 = 0;

        rPcieIatuX4.pcieIatuX4IatuRegionCtrl1OffInbound0.all = value;
        rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.BAR_NUM = 0;
        rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.FUNC_NUM_MATCH_EN = 1;
        rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.MATCH_MODE = 1;
        rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.REGION_EN = 1;
        rPcieIatuX4.pcieIatuX4IatuLwrTargetAddrOffInbound0.all = NVME_CTRL_AHB_ADDRESS; //Nvme
        *(volatile uint32_t*)0xD000C118 = 0;        //rPcieRegistersIatuX4.UPPER_TARGET_RW_1000C118 = 0;
    }
    else //(portId == cPciePort1)
    {
//        *(volatile uint32_t*)0x10000900 = 0x80000000;
//        *(volatile uint32_t*)0x10000918 = NVME_CTRL_AHB_ADDRESS;
//        *(volatile uint32_t*)0x1000091C = 0x00000000;
//        *(volatile uint32_t*)0x10000904 = 0x00000000;
//        *(volatile uint32_t*)0x10000908 = 0xC0000000;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie expansion rom
           This function should be called when firmware want to enable or disable expansion rom
           If expansion rom is not needed, must call this function to disable it.

    @param[in]  enable              Enable or disable expansion rom
                                    True:Enable expansion rom.
                                    False: Disable expansion rom

    @param[in]  expansionRomAddr    expansion rom address

    @param[in]  portId              Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkSetupExpansionRom(bool enable, uint32_t expansionRomAddr, PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        if(enable)
        {
            // rPciePf.expansioRomBarMsk.all = 0xFFFF;
            // rPciePf.expansioRomBar.all = 0x01; // Enable Expansion ROM, size 64KB

            // rPciePf.iatuIndex.all = 0x80000001;
            // rPciePf.LWR_TARGET_RW_OUTBOUND = expansionRomAddr;
            // rPciePf.UPPER_TARGET_RW = 0x00000000;
            // rPciePf.iatuRegisterionCtrl1Outbound0.all = 0x00000000;
            // rPciePf.iatuRegisterionCtrl2Outbound0.all = 0xC0000600;
        }
        else
        {
            // rPciePf.expansioRomBar.all = 0;
            // rPciePf.expansioRomBarMsk.all = 0;        ///< disable expansion ROM
            rPciePfMaskX4.pciePfMaskX4ExpRomBarMask.all =0;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Handle Link Req rst not interrupt
    This function should be called when firmware receive link req rst not interrupt

    @param[in]  portId      Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkHandleLinkReqRstNot(PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        //rPciePfX4.pciePfX4Gen2CtrlOff.b.DIRECT_SPEED_CHANGE = 0;          //1000_080C[17] = 0
        //rPciePfX4.pciePfX4ClockGatingCtrlOff.b.RADM_CLK_GATING_EN = 0;    //1000_088C[0] = 0
    }
    else //(portId == cPciePort1)
    {
        //Port1 link_req_rst_not have not verified
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Ltssm enable to start link training
           When all the link setting is done, call this function to start link training to
           establish connection between host and device

    @param[in]  portId      Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkStartLinkTraining(PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.APP_LTSSM_ENABLE = 0;
        rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.APP_LTSSM_ENABLE = 1;
    }
    else //(portId == cPciePort1)
    {
        rPcieAssistX2.pcieX2AssistPcieCoreGlobal0.b.APP_LTSSM_ENABLE = 0;
        rPcieAssistX2.pcieX2AssistPcieCoreGlobal0.b.APP_LTSSM_ENABLE = 1;
    }

}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable Ltssm, Disable Ltssm to get the ltssm to detect

    @param[in]  portId      Pcie Port index
    @param[in]  isEnable    Enable/Disable Ltssm

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_EnableLtssm(PciePort_t portId, bool isEnable)
{
    if (portId == cPciePort0)
    {
        rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.APP_LTSSM_ENABLE = (isEnable == FALSE) ? 0 : 1;
    }
    else
    {
        rPcieAssistX2.pcieX2AssistPcieCoreGlobal0.b.APP_LTSSM_ENABLE = (isEnable == FALSE) ? 0 : 1;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Control the L2/L3 Ready status for sending a PM_Enter_L23 DLLP
           This function is called before HalPcie_LinkMiscInit when pcie is single port

    @param[in]  ready     control if Application ready to enter L23
                          True: Application ready to enter L23
                          False: Application not ready to enter L23

    @param[in]  portId

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkReadyToSendPmEnterL23(bool ready, PciePort_t portId)
{
    if (portId == cPciePort0)
    {
        rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.APP_READY_ENTR_L23 = (ready == true)? 1:0;
    }
    else //(portId == cPciePort1)
    {
        // rPcieCore1.pcieCoreGlobal0.b.APP_READY_ENTR_L23 = (ready == true)? 1:0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie link states
           When dump link states or check if link is L1.2 states before device enter power
           saving mode, this function could be called

    @param[in]  portId           Pcie Port index

    @return     PcieLinkState_t  Pcie link state
                                 cPcieLinkOther = 0,       ///< Ohter
                                 cPcieLinkL0,              ///< L0
                                 cPcieLinkL0s,             ///< L0s
                                 cPcieLinkL10,             ///< L1.0
                                 cPcieLinkL1WCLKREQ,       ///< L1 w/CLKREQ
                                 cPcieLinkL11,             ///< L1.1
                                 cPcieLinkL12,             ///< L1.2
                                 cPcieLinkL2               ///< L2
                                 cPcieLinkInvalidState
**/
//-----------------------------------------------------------------------------
PcieLinkState_t HalPcie_LinkGetLinkSts(PciePort_t portId)
{
    uint32_t ltssmState;
    PcieLinkState_t pcieLinkState = cPcieLinkInvalidState;

    ltssmState = GetPcieLinkLtssmState(portId);

    switch (ltssmState)
    {
    case 0x11:
        pcieLinkState = cPcieLinkL0;
        break;

    case 0x12:
        pcieLinkState = cPcieLinkL0s;
        break;

    case 0x14:
        pcieLinkState = GetPcieLinkL1SubState(portId);
        break;

    case 0x15:
        pcieLinkState = cPcieLinkL2;
        break;

    default:
        pcieLinkState = cPcieLinkOther;
        break;
    }

    return pcieLinkState;
}

//-----------------------------------------------------------------------------
/**
    @brief PCIe return UR
    PCIe return UR when host access other function or issue Configure_Type_1.
    In the FPGA R2.0 bootup sequence, pcie register will be cleared by PERST.
    So firmware need to keep writing it.This is a W/A for R2.0

    @param[in]  portId      Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkReturnUr(void)
{
    rPciePfX4.pciePfX4MiscControl1Off.all = 0x1;
}

//-----------------------------------------------------------------------------
/**
    @brief Request to exit L1 mode

    @param[in]  exit       Request to exit L1
                           true: Request to exit L1
                           false: Not request to exit L1

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkReqToExitL1(bool exit)
{
    rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.APP_REQ_EXIT_L1 = exit? 1:0;
}

//-----------------------------------------------------------------------------
/**
    @brief LTR FW message request

    @param[in]  ltrVectorId     Firmware Vector Selection
                                cLtrVector0 =0,         ///< Ltr Firmware 0 Value Vector(Offset:E8h, Val:88468846h)
                                cLtrVector1,            ///< Ltr Firmware 1 Value Vector(Offset:ECh, Val:90039003h)
                                cLtrVector2,            ///< Ltr Firmware 2 Value Vector(Offset:F0h, Val:0h)
                                cLtrVector3,            ///< Ltr Firmware 3 Value Vector(Offset:F4h, Val:89F489F4h)
                                cLtrVectorEnd           ///< Invalid

    @return     Error_t         cEcOutOfRange    Firmware Vector Selection value is invalid
                                cEcError         LTR Capability is not supported or not enabled
                                cEcTimeOut       LTSSM is not switched to L0 before send LTR
                                cEcNoError       Request to send LTR success
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_LinkReqToSendLtrMsg(LtrVectorSel_t ltrVectorId)
{
    if(ltrVectorId >= cLtrVectorEnd)
    {
        return cEcOutOfRange;
    }

    ///< return here if LTR is NOT enabled.
    if(!(rPciePfX4.pciePfX4DeviceCapabilities2.b.PCIE_CAP_LTR_SUPP && rPcieAssistX4.pcieX4AssistPcieCoreCfg.b.CFG_LTR_M_EN))
    {
        return cEcError;
    }

    rPcieAssistX4.pcieX4AssistPcieCoreGlobal1.b.APP_XFER_PENDING_EN = 1;    //1008_0004[12] = 1

    ///< Waiting L0 state for 2000uS - to prevent dead lock condition
    if(Mrvl_WaitValueU32((uint32_t)&rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.all, 0xD1, 0xFF, 2000)!= cEcNoError) //check R10080000 [7] & [6] also, mainly for speed change test.
    {
        return cEcTimeOut;
    }
    //what happens if the above function times out, do you still send LTR message? Don’t see any harm though.

    rPcieAssistX4.pcieX4AssistPcieCoreLtrMessageControl.b.LTR_FW_VECTOR_SEL = ltrVectorId;    // 0x100800DC[2:1]
    rPcieAssistX4.pcieX4AssistPcieCoreLtrMessageControl.b.LTR_FW_REQ = 1;                     // 0x100800DC[0]

    rPcieAssistX4.pcieX4AssistPcieCoreGlobal1.b.APP_XFER_PENDING_EN = 0;   //1008_0004[12] = 0

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if Pcie Port Data link Layer is up

    @param[in]  portId      Pcie Port index

    @return     bool        true: Pcie Port Data link is up false: Pcie Port Data link is Down
**/
//-----------------------------------------------------------------------------
bool HalPcie_LinkIsDataLinkLayerUp(PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        return (rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.RDLH_LINK_UP == 1) ? true : false;
    }
    else //cPciePort1
    {
        return (rPcieAssistX2.pcieX2AssistPcieCoreGlobal0.b.RDLH_LINK_UP == 1) ? true : false;
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Initialize Pcie Port 0 Link miscellaneous setting
           This function is called in HalPcie_LinkMiscInit

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void PcieP0MiscInit(void)
{
    // // sel_dir0_fom1=1
    // rPciExpressX4Assist.pciExpressCoreFom.b.SEL_DIR0_FOM1 = 0;

    // rPciePf.lnkWidthAndSpeedChangeCtrl.b.NUM_OF_LANES = 1;
    // rPciePf.lnkWidthAndSpeedChangeCtrl.b.DIRECT_SPEED_CHANGE = 0; // disable direct speed change from device for better compability

    // rPciePf.gen3Ctrl.b.GEN3_ZRXDC_NONCOMPL = 0;          // Disable timer for non-compliance
    // rPciePf.gen3Ctrl.b.EQ_EIEOS_CNT = 1;           // disable EIEOS count reset

    // rPciePf.rasdpErrModeEn.b.ERROR_MODE_EN = 0; //disable RAS_ERROR_MODE_EN bit

    // rPciePf.dbiRdOnlyWrEn.b.DEFAULT_TARGET = 0;

    // // AXI protection disable
    // // rPciePf.eccErrCorrectiCtrl0_0.all              = 0x00060006;
    // rPciePf.errCorrectiCtrl.b.ERROR_PROT_DISABLE_AXI_BRIDGE_MASTER= 1;
    // rPciePf.errCorrectiCtrl.b.ERROR_PROT_DISABLE_AXI_BRIDGE_OUTBOUND           = 1;
    // rPciePf.errCorrectiCtrl.b.ERROR_PROT_DISABLE_AXI_BRIDGE_INBOUND_COMPLETION = 1;
    // rPciePf.errCorrectiCtrl.b.ERROR_PROT_DISABLE_AXI_BRIDGE_INBOUND_REQUEST    = 1;

    // rPciePf.ackFrqAndL0L1AspmCtrl.b.ACK_FREQ = 1;

    // //Program Gen3 setting for DIR mode
    // rPciePf.gen3Ctrl.all = 0x2400;
    // rPciePf.gen3EqCtrl.all = 0x10020;

    // //Program Gen4 setting for DIR mode
    // rPciePf.gen3Ctrl.all = 0x01402400;
    // rPciePf.gen3EqCtrl.all = 0x4020;

    // rPciePf.gen3Ctrl.all = 0x402400;

    // // PCI Header 0 : set device ID and vendor ID
    // rPciePf.deviceIdAndVendorId.all  = MAKE_U32(PCI_DEVICE_ID, PCI_VENDOR_ID);

    // rPciePf.subsysteIdAndSubsysteVendorId.all = MAKE_U32(PCI_SUBSYS_ID, PCI_SUBSYS_VENDOR_ID);

    // rPciePf.axiBdgSlaveErrResponse.all = 0x9C1D;

    // rPciePf.classCmemAndRevisionId.all = NVME_CLASS_CODE;

    //rPciePfX4.pciePfX4BistHeaderTypeLatencyCacheLineSize.all = 0; // Prevent host probe function other than fun0

    //SetupPcieP0Bar();

    //for (uint32_t funcIndex = 1 ; funcIndex < 16; funcIndex++)
    //{
    //    rPcieAssistX4.functionSelection.all = (funcIndex << 5);// BAR0 mask (== 32K)
    //    rPciePfX4.pciePfX4DeviceIdVendorId.all = 0;// vid did 0
    //}

    //rPcieAssistX4.functionSelection.all = 0;

}

//-----------------------------------------------------------------------------
/**
    @brief Initialize Pcie Port 1 Link miscellaneous setting
           This function is called in HalPcie_LinkMiscInit

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void PcieP1MiscInit(void)
{
    // rPciePf1.gen3EqCtrlPort1.b.GEN3_EQ_PHASE23_EXIT_MODE_P1 = 0;
    // rPciePf1.gen3EqCtrlPort1.b.GEN3_EQ_EVAL_2MS_DISABLE_P1 = 1;
    // rPciePf1.gen3EqCtrlPort1.b.GEN3_EQ_FB_MODE_P1 = 0;
    // rPciePf1.gen3EqCtrlPort1.b.GEN3_LOWER_RATE_EQ_REDO_ENABLE_P1 = 0;

    // // sel_dir0_fom1=1
    // rPcieCore1.pciExpressCoreFom.b.SEL_DIR0_FOM1 = 0;

    // rPciePf1.lnkWidthAndSpeedChangeCtrlPort1.b.NUM_OF_LANES_P1 = 1;
    // rPciePf1.lnkWidthAndSpeedChangeCtrlPort1.b.DIRECT_SPEED_CHANGE_P1 = 0; // disable direct speed change from device for better compability

    // rPciePf1.gen3CtrlPort1.b.GEN3_ZRXDC_NONCOMPL_P1 = 0;          // Disable timer for non-compliance
    // rPciePf1.gen3CtrlPort1.b.EQ_EIEOS_CNT_P1 = 1;           // disable EIEOS count reset

    // rPciePf1.rasdpErrModeEnPort1.b.ERROR_MODE_EN_P1 = 0;    // disable RAS_ERROR_MODE_EN bit

    // rPciePf1.dbiRdOnlyWrEnPort1.b.DEFAULT_TARGET_P1 = 0;

    // //AXI protection disable
    // // rPciePf1.eccErrCorrectiCtrl0_0.all              = 0x00060006;
    // rPciePf1.errCorrectiCtrlPort1.b.ERROR_PROT_DISABLE_AXI_BRIDGE_MASTER_P1             = 1;
    // rPciePf1.errCorrectiCtrlPort1.b.ERROR_PROT_DISABLE_AXI_BRIDGE_OUTBOUND_P1           = 1;
    // rPciePf1.errCorrectiCtrlPort1.b.ERROR_PROT_DISABLE_AXI_BRIDGE_INBOUND_COMPLETION_P1 = 1;
    // rPciePf1.errCorrectiCtrlPort1.b.ERROR_PROT_DISABLE_AXI_BRIDGE_INBOUND_REQUEST_P1    = 1;

    // // PCI Header 0 : set device ID and vendor ID
    // rPciePf1.deviceIdAndVendorIdPort1.all  = MAKE_U32(PCI_DEVICE_ID, PCI_VENDOR_ID);

    // rPciePf1.subsysteIdAndSubsysteVendorIdPort1.all = MAKE_U32(PCI_SUBSYS_ID, PCI_SUBSYS_VENDOR_ID);

    // *(uint32_t *)0x120008F0 = 0x16010000;

    // uint32_t filterMsk;
    // filterMsk = rPciePf1.MASK_RADM_2_P1;
    // filterMsk |= 0x00000002;
    // rPciePf1.MASK_RADM_2_P1 = filterMsk;

    // rPciePf1.classCmemAndRevisionIdPort1.all = NVME_CLASS_CODE;

    // setupPcieP1Bar();
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie Bar from Bar 0 to Bar5
           This function is called in PcieP0OneTimeInit

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void SetupPcieP0Bar(void)
{
    // rPciePf.bar1Msk.all = 0;              // BAR1 disabled

    // rPciePf.bar0.b.BAR0_TYPE = 2;         // setting 64 bit BAR 0 should be after BAR1 dsiabled

    // rPciePf.bar0Msk.all = 0x3FFF;         // BAR 0 mask setup. Bar region size is 16KB
    // rPciePf.bar2Msk.all = 0;              // BAR 2,3,4,5 disabled
    // rPciePf.bar3Msk.all = 0;
    // rPciePf.bar4Msk.all = 0;
    // rPciePf.bar5Msk.all = 0;

    rPciePfMaskX4.pciePfMaskX4Bar0Mask[0].all = 0xffff; // BAR0 mask (== 32K)
    rPciePfMaskX4.pciePfMaskX4Bar0Mask[1].all = 0;  // BAR1 mask
    rPciePfMaskX4.pciePfMaskX4Bar0Mask[2].all = 0;  // Disable BAR 0x4014-0x4030
    rPciePfMaskX4.pciePfMaskX4Bar0Mask[3].all = 0;
    rPciePfMaskX4.pciePfMaskX4Bar0Mask[4].all = 0;
    rPciePfMaskX4.pciePfMaskX4Bar0Mask[5].all = 0;

}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie Bar from Bar 0 to Bar5 and Expansion Rom bar
           This function is called in PcieP1OneTimeInit

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
//static void setupPcieP1Bar(void)
//{
//    // rPciePf1.bar1MskPort1.all = 0;                     ///< BAR1 disabled
//
//    // rPciePf1.bar0Port1.b.BAR0_TYPE_P1 = 2;             ///< setting 64 bit BAR 0 should be after BAR1 disabled
//
//    // rPciePf1.shadowBar0MskPort1.all = 0x3FFF;          ///< BAR 0 mask setup
//    // *(uint32_t *)(&rPciePf1.rsvd_R12004018[0])  = 0;   ///< BAR 2,3,4,5 disabled
//    // *(uint32_t *)(&rPciePf1.rsvd_R12004018[4])  = 0;
//    // *(uint32_t *)(&rPciePf1.rsvd_R12004018[8])  = 0;
//    // *(uint32_t *)(&rPciePf1.rsvd_R12004018[12]) = 0;
//
//    // rPciePf1.expansioRomBarMskPort1.all = 0;
//}

//-----------------------------------------------------------------------------
/**
    @brief Setup PCI Express Device Capability (PXCAP+4h)
           This function is called in HalPcie_LinkSetupPxCap

    @param[in]  portId      Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
static void SetupPxdCap(PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        // Device Capabilities
        // Broadcast to host Acceptable Latency for Transition from L1 to L0.
        // rPciePf.deviceCapabili.b.PCIE_CAP_EP_L1_ACCPT_LATENCY = 7;    ///< No limit，111b – More than 64 μs

        // // set up payload size
        // rPciePf.deviceCapabili.b.PCIE_CAP_MAX_PAYLOAD_SIZE = 2;       // 512B
    }

    if(portId == cPciePort1)
    {
        // set up payload size
        // rPciePf1.deviceCapabiliPort1.b.PCIE_CAP_MAX_PAYLOAD_SIZE_P1 = 2;         // 512B
    }

}

//-----------------------------------------------------------------------------
/**
    @brief Setup PCI Express Link Capabilities (PXCAP+Ch)
           This function is called in HalPcie_LinkSetupPxCap

    @param[in]  portId      Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
static void SetupPxlCap(PxCapAttr_t pxCapAttr, PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        // // Broadcast to host Clock Power Management capability
        // rPciePf.lnkCapabili.b.PCIE_CAP_CLOCK_POWER_MAN = pxCapAttr.clkPowerManagement;     //Clock Power Management support
        // // Broadcast to host L1 capability
        // rPciePf.lnkCapabili.b.PCIE_CAP_ACTIVE_STATE_LINK_PM_SUPPORT = pxCapAttr.aspmSupport;   // ASPM L1 support
        // // Broadcast to host Latency from L0S to L0.
        // rPciePf.lnkCapabili.b.PCIE_CAP_L0S_EXIT_LATENCY = 7;     ///< More than 4us
        // // Broadcast to host Exit Latency From L1.
        // rPciePf.lnkCapabili.b.PCIE_CAP_L1_EXIT_LATENCY = 6;      ///< 32us - 64us

        SetupPcieSpeed(pxCapAttr.speed, 0);
        SetupPcieWidth(pxCapAttr.width, 0);
    }
    else //(portId == cPciePort1)
    {
        SetupPcieSpeed(pxCapAttr.speed, 1);
        SetupPcieWidth(pxCapAttr.width, 1);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Setup PCI Express Device Capabilities 2 (PXCAP+24h)
           This function is called in HalPcie_LinkSetupPxCap

    @param[in]  portId      Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
static void SetupPxdCap2(bool ltrSupport, PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        // Device Capabilities 2
        // Set Latency Tolerance Reporting Mechanism Supported.
        // rPciePf.deviceCapabili2.b.PCIE_CAP_LTR_SUPP = (ltrSupport == true) ? 1 : 0;
    }

}

//-----------------------------------------------------------------------------
/**
    @brief Setup PCI Express Device Control 2 (PXCAP+28h)
           This function is called in HalPcie_LinkSetupPxCap

    @param[in]  portId      Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
static void SetupPxdC2(PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        // Device Control 2 And Status 2
        // Disable Latency Tolerance Reporting. It shall be set by RC.
        // rPciePf.deviceCtrl2AndStat2.b.PCIE_CAP_LTR_EN = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie speed configuration
           This function is call in SetupPxlCap

    @param[in]  speed     pcie speed
                          cPcieGen1 = 1,      ///< Pcie Gen1
                          cPcieGen2 = 2,      ///< Pcie Gen2
                          cPcieGen3 = 3,      ///< Pcie Gen3
                          cPcieGen4 = 4       ///< Pcie Gen4

    @param[in]  portId    Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
static void SetupPcieSpeed(PcieSpeed_t speed, PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        rPciePfX4.pciePfX4LinkCapabilities.b.PCIE_CAP_MAX_LINK_SPEED = speed;
        rPciePfX4.pciePfX4LinkControl2LinkStatus2.b.PCIE_CAP_TARGET_LINK_SPEED = speed;
    }
    else //(portId == cPciePort1)
    {
        // rPciePf1.lnkCapabiliPort1.b.PCIE_CAP_MAX_LINK_SPEED_P1 = speed;
        // rPciePf1.lnkCtrl2AndStat2Port1.b.PCIE_CAP_TARGET_LINK_SPEED_P1 = speed;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie width configuration
           This function is call in SetupPxlCap

    @param[in]      width   Pcie lane width
                            cPcieLaneX1 = 1,      ///< Pcie width is limited to 1
                            cPcieLaneX2 = 2,      ///< Pcie width is limited to 2
                            cPcieLaneX4 = 4       ///< Pcie width is limited to 4

    @param[in]      portId  Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
static void SetupPcieWidth(PcieLaneWidth_t width, PciePort_t portId)
{
    switch(width)
    {
        case cPcieLaneX1:
            if(portId == cPciePort0)
            {
                // rPciePf.portLnkCtrl.b.LINK_CAPABLE = 1;           // X1 port config
                // rPciePf.lnkCapabili.b.PCIE_CAP_MAX_LINK_WIDTH = 1;
                // rPciePf.lnkWidthAndSpeedChangeCtrl.b.NUM_OF_LANES = 1;
            }
            else //(portId == cPciePort1)
            {
                // rPciePf1.portLnkCtrlPort1.b.LINK_CAPABLE_P1 = 1;           // X1 port config
                // rPciePf1.lnkCapabiliPort1.b.PCIE_CAP_MAX_LINK_WIDTH_P1 = 1;
                // //rPciePf.lnkWidthAndSpeedChangeCtrl.b.N_LANES = 1;
            }
            break;

        case cPcieLaneX2:
            if(portId == cPciePort0)
            {
                // rPciePf.portLnkCtrl.b.LINK_CAPABLE = 3;           // X2 port config
                // rPciePf.lnkCapabili.b.PCIE_CAP_MAX_LINK_WIDTH = 2;
                // rPciePf.lnkWidthAndSpeedChangeCtrl.b.NUM_OF_LANES = 2;
            }
            else //(portId == cPciePort1)
            {
                // rPciePf1.portLnkCtrlPort1.b.LINK_CAPABLE_P1 = 3;           // X2 port config
                // rPciePf1.lnkCapabiliPort1.b.PCIE_CAP_MAX_LINK_WIDTH_P1 = 2;
                // rPciePf1.lnkWidthAndSpeedChangeCtrlPort1.b.NUM_OF_LANES_P1 = 2;
            }
            break;

        case cPcieLaneX4:
            if(portId ==0)
            {
                // rPciePf.lnkWidthAndSpeedChangeCtrl.b.AUTO_LANE_FLIP_CTRL_EN = 0; //add as this can save a specific pc though maybe not all
            }
            break;

        default:
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie Port 0 configuration for Sriov
           This function is called in HalPcie_LinkSetupSriovCap

    @param[in]  initialVfs  initial vfs

    @param[in]  totalVfs    total number of vfs

    @return     none
**/
//-----------------------------------------------------------------------------
static void SetupPcieP0SriovCap(uint32_t functionNumber, uint32_t totalVfs, uint32_t functionQueueNumber)
{
    //These configuration about SRIOV only for FPGA debug.
    //Change iATU settings
    volatile PciePfX4Sriov_t * pPciePfSriovX4 = GetSriovPfAddrOnFpga();
    volatile SriovBar0Mask_t * pSriovBarMask = GetSriovBarMaskAddrOnFpga();

    BIT_CLR(rPcieIatuX4.pcieIatuX4IatuRegionCtrl1OffInbound0.all, BIT(20) | BIT(0));

    rPcieIatuX4.pcieIatuX4IatuLwrTargetAddrOffInbound0.all = 0x16010000;
    rPcieIatuX4.pcieIatuX4IatuUpperTargetAddrOffInbound0UpperTargetRw = 0;
    rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.BAR_NUM = 0;
    rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.VFBAR_MATCH_MODE_EN = 1;
    rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.REGION_EN = 1;

    pPciePfSriovX4->statusControl.b.SRIOV_VF_ENABLE = 1;
    pPciePfSriovX4->statusControl.b.SRIOV_ARI_CAPABLE_HIER = 1;

    pPciePfSriovX4->totalVfsInitialVfs.b.SRIOV_TOTAL_VFS = totalVfs;
    pPciePfSriovX4->totalVfsInitialVfs.b.SRIOV_INITIAL_VFS = functionNumber;
    pPciePfSriovX4->sriovBar0[0].all = 0x4;
    pPciePfSriovX4->sriovBar0[1].all = 0x0;
    pPciePfSriovX4->sriovBar0[2].all = 0x0;
    pPciePfSriovX4->sriovBar0[3].all = 0x0;
    pPciePfSriovX4->sriovBar0[4].all = 0x0;
    pPciePfSriovX4->sriovBar0[5].all = 0x0;

    //Configure MSIX Table
    rPcieVfX4.vfPciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = functionQueueNumber - 1;
    rPcieVfX4.vfMsixTableOffset.all = 0x4000;
    rPcieVfX4.vfMsixPbaOffset.all = 0xA000;

    pSriovBarMask[0].all = 0xffff;
    pSriovBarMask[1].all = 0;
    pSriovBarMask[2].all = 0;
    pSriovBarMask[3].all = 0;
    pSriovBarMask[4].all = 0;
    pSriovBarMask[5].all = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie link ltssm state
           This function is used to help check the Pcie link state

    @param[in]  portId  Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
static uint8_t GetPcieLinkLtssmState(PciePort_t portId)
{
    uint8_t ltssmState = 0;

    if(portId == cPciePort0)
    {
        ltssmState = rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.SMLH_LTSSM_STATE;
    }
    else //(portId == cPciePort1)
    {
        // return rPcieCore1.pcieCoreGlobal0.b.SMLH_LTSSM_STATE;
    }

    return ltssmState;
}

//-----------------------------------------------------------------------------
/**
    @brief Define the Sriov base address for Exerciser working on FPGA

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static volatile PciePfX4Sriov_t* GetSriovPfAddrOnFpga(void)
{
    volatile PciePfX4Sriov_t* pPciePfSriovX4 = NULL;

    pPciePfSriovX4 = (volatile PciePfX4Sriov_t*)(uint32_t)(&rPciePfX4 + FPGA_SRIOV_PF_ADDR_OFFSET);

    return pPciePfSriovX4;
}

//-----------------------------------------------------------------------------
/**
    @brief Define the Sriov Mask Bar base address for Exerciser working on FPGA

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static volatile SriovBar0Mask_t* GetSriovBarMaskAddrOnFpga(void)
{
    volatile SriovBar0Mask_t* pSriovBarMask = NULL;

    pSriovBarMask = (volatile SriovBar0Mask_t*)(uint32_t)(&rPciePfX4 + FPGA_SRIOV_BAR_MASK_ADDR_OFFSET);

    return pSriovBarMask;
}

//-----------------------------------------------------------------------------
/**
    @brief 3.3 PCIe PF0 (x4) Register Description
           The Vendor ID register identifies the manufacturer of the Function.

    @return     PCIE type0 vendor ID.
**/
//-----------------------------------------------------------------------------
uint16_t HalPcie_GetPcieType0VendorId(void)
{
    return rPciePfX4.pciePfX4DeviceIdVendorId.b.PCI_TYPE0_VENDOR_ID;
}

//-----------------------------------------------------------------------------
/**
    @brief 3.3 PCIe PF0 (x4) Register Description
           The Device ID register identifies the particular Function.

    @return     PCIE type0 device ID.
**/
//-----------------------------------------------------------------------------
uint16_t HalPcie_GetPcieType0DeviceId(void)
{
    return rPciePfX4.pciePfX4DeviceIdVendorId.b.PCI_TYPE0_DEVICE_ID;
}
