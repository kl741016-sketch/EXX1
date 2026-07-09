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
* @file HalPcieLink.c
*
* The Pcie link module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_CODE_IDS

#include "SysTypes.h"
#include "RegClockPll.h"
#include "RegPcie.h"
#include "RegPciePfX2.h"
#include "RegPcieX4Assist.h"
#include "RegPcieX2Assist.h"
#include "RegPcieIatuX4.h"
#include "RegPcieIatuX2.h"
#include "RegPciePfMaskX4.h"
#include "RegPciePfMaskX2.h"
#include "RegPcieVfX4.h"
#include "HalPcieLink.h"
#include "HalPciePhy.h"
#include "HalApb.h"
#include "HalNvmeController.h"
#include "MrvlGen.h"
#include "NvmeSramData.h"
#include "HalClock.h"
#include "FwConfig.h"
#include "FirmwareConfig.h"
#include "DeviceProperty.h"
#include "MemoryMapShared.h"
/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define FPGA_R8_CLUSTER0_FREQ_MHZ               (3)            ///< FPGA R8 cluster0 clock definition

#define NVME_CTRL_AHB_ADDRESS                   (0x16000000)

#define PCIE_SRIOV_PF_PORT1_FID                 (33)

/// PCI SubSys, Vendor and Device Ids
//#define PCI_SUBSYS_ID                           (0x0100)
//#define PCI_SUBSYS_VENDOR_ID                    (0x1B4B)
//#define PCI_VENDOR_ID                           (0x1B4B)
//#define PCI_DEVICE_ID                           (0x1333)

/// PCIe bus width
#define PCIE_LANE_WIDTHX1                       (1)            ///< Pcie 1 Lane
#define PCIE_LANE_WIDTHX2                       (2)            ///< Pcie 2 Lane
#define PCIE_LANE_WIDTHX4                       (4)            ///< Pcie 4 Lane

#define PCIE_IAUT_NUM                           (65)           ///< 65 iATU to support 64 PF + VF.

/// PCIe VDM configuration
#define PCIE_VDM_DEF_TRANSMIT_ADDR              (0x15800000)

/// @brief calculate the Offset (in bytes) of a member within a given struct
#define MEMBER_OFFSET(struct_type, member)      ((int)(void *)&((struct_type *)0)->member)

#define REG32_READ(x)           (* (volatile uint32_t*) (x))
#define REG32_WRITE(x, v)       (* (volatile uint32_t*) (x) = (uint32_t) (v))

/// @brief The REINTERPRET_CAST macro changes one data type into another.
#define REINTERPRET_CAST(Type, Exp)             (Type)(void*)(Exp)

/// Check whether the specified PF Number of portId is valid.
#define CHECK_PCIE_PF_NUMBER(portId, pfNum, error)    \
if (portId == cPciePort0)                             \
{                                                     \
    CHECK_PCIE_PORT0_PF_NUMBER(pfNum, error);         \
}                                                     \
else                                                  \
{                                                     \
    CHECK_PCIE_PORT1_PF_NUMBER(pfNum, error);         \
}

/// PCIe capability offset
#define PCIE_EXTENDED_CAPABILITY_START_OFFSET (0x100)
#define PCIE_EXTENDED_CAPABILITY_END_OFFSET     (0x0)

/// SRIOV capability ID
#define PCIE_EXTENDED_CAP_ID_SRIOV             (0X10)

union PciCapHdr_t;
/**
 * The PCI_BUILD_CAP_LINKED_LIST macro build the PCI capbility linked list.
 *
 *  @param[in]  portId       Pcie port
 *  @param[in]  capPointer   the capability header offset
 */
#define PCI_BUILD_CAP_LINKED_LIST(portId, capPointer)                                                 do\
{                                                                                                       \
    PciCapHdr_t** pPciCapEndPointer = NULL;                                                             \
    PciePfX4_t* pPciePf = NULL;                                                                         \
    pPciePf = ((portId) == cPciePort0) ? (PciePfX4_t*)&rPciePfX4 : (PciePfX4_t*)&rPciePfX2;               \
    pPciCapEndPointer = ((portId) == cPciePort0) ? &pPciCapEndPointerOfPort0 : &pPciCapEndPointerOfPort1; \
                                                                                                        \
    if (*pPciCapEndPointer != NULL)                                                                      \
    {                                                                                                   \
        (*pPciCapEndPointer)->b.capNextPtr = (capPointer);                                                \
    }                                                                                                   \
    else                                                                                                \
    {                                                                                                   \
        pPciePf->pciePfX4PciCapPtr.b.CAP_POINTER = (capPointer);                                          \
    }                                                                                                   \
    *pPciCapEndPointer = REINTERPRET_CAST(PciCapHdr_t*, (uint8_t*)pPciePf + (capPointer));                \
    (*pPciCapEndPointer)->b.capNextPtr = 0;                                                             \
} while(0)

union PcieEnhancedCapHdr_t;
/**
 * The PCIE_BUILD_CAP_LINKED_LIST macro build the PCIe Enhanced capbility linked list.
 *
 *  @param[in]  portId       Pcie port
 *  @param[in]  capPointer   the capability header offset
 */
#define PCIE_BUILD_CAP_LINKED_LIST(portId, capPointer)                                                    do\
{                                                                                                           \
    PcieEnhancedCapHdr_t** pPcieCapEndPointer = NULL;                                                       \
    uint8_t* pPciePf = ((portId) == cPciePort0) ? (uint8_t*)&rPciePfX4 : (uint8_t*)&rPciePfX2;                \
    pPcieCapEndPointer = ((portId) == cPciePort0) ? &pPcieCapEndPointerOfPort0 : &pPcieCapEndPointerOfPort1;  \
    PcieEnhancedCapHdr_t* pPcieCapPointer = NULL;                                                           \
    bool isLinkedCap = FALSE;                                                                               \
    if(*pPcieCapEndPointer != NULL)                                                                         \
    {                                                                                                       \
        uint32_t pcieCapPointer = PCIE_EXTENDED_CAPABILITY_START_OFFSET;                                    \
        while(pcieCapPointer != PCIE_EXTENDED_CAPABILITY_END_OFFSET)                                        \
        {                                                                                                   \
            if(pcieCapPointer == (capPointer))                                                                \
            {                                                                                               \
                isLinkedCap = TRUE;                                                                         \
                break;                                                                                      \
            }                                                                                               \
            pPcieCapPointer = REINTERPRET_CAST(PcieEnhancedCapHdr_t*, pPciePf + pcieCapPointer);            \
            pcieCapPointer = pPcieCapPointer->b.capNextPtr;                                                   \
        }                                                                                                   \
    }                                                                                                       \
    if(!isLinkedCap)                                                                                        \
    {                                                                                                       \
        if(*pPcieCapEndPointer != NULL)                                                                     \
        {                                                                                                   \
            (*pPcieCapEndPointer)->b.capNextPtr = (capPointer);                                               \
        }                                                                                                   \
        *pPcieCapEndPointer = REINTERPRET_CAST(PcieEnhancedCapHdr_t*, pPciePf + (capPointer));                \
        (*pPcieCapEndPointer)->b.capNextPtr = 0;                                                            \
    }                                                                                                       \
} while(0)

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/// @brief PCI Capabilities Shared header definitions
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t capId                 :8;      ///<BIT [7:0] CAP_ID
        uint32_t capNextPtr            :8;      ///<BIT [15:8] CAP_NEXT_PTR
        uint32_t rsvd31                :16;     ///<BIT [31:16] rsvd31
    } b;
} PciCapHdr_t;

/// @brief PCIe Enhanced Capabilities Shared header definitions
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t capId                      :16;     ///<BIT [15:0] CAP_ID
        uint32_t rsvd19                     :4;      ///<BIT [19:16] rsvd19
        uint32_t capNextPtr                 :12;     ///<BIT [31:20] NEXT_OFFSET
    } b;
} PcieEnhancedCapHdr_t;

/// @brief PCIe msix table, PBA table and Pcie BAR0 szie with flexible Doorbell Stride
typedef struct PcieMsixTableOffset_t
{
    uint32_t msixTableOffset;     ///< MSIX Table offset
    uint32_t pbaOffset;           ///< PBA offset
    uint32_t pcieBarSize;         ///< PCIe BAR0 size
} PcieMsixTableOffset_t;

typedef enum PcieMsixTableOffsetIndex_t
{
    cMsixTableOffsetFor64KRegion            = 0,         ///< MSIx table, PBA table match with 64K PCIe Bar size
    cMsixTableOffsetFor16MRegion            = 1,         ///< MSIx table, PBA table match with 16M PCIe Bar size
    cMsixTableOffsetInvalid                 = 2
} PcieMsixTableOffsetIndex_t;

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
IDS_DATA
const PcieMsixTableOffset_t cPcieMsixTableOffsetLsit[cMsixTableOffsetInvalid] =
{
    // cMsixTableOffsetFor64KRegion
    {
        .msixTableOffset = 0x4000,
        .pbaOffset       = 0xA000,
        .pcieBarSize     = 0x10000,
    },
    // cMsixTableOffsetFor16MRegion
    {
        .msixTableOffset = 0xC01000,
        .pbaOffset       = 0xC07000,
        .pcieBarSize     = 0x1000000,
    },
};

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static void PcieP0MiscInit(uint32_t phyicalFunctionCount, NvmeDoorBellStrideSize_t nvmeDstrd);
static void PcieP1MiscInit(NvmeDoorBellStrideSize_t nvmeDstrd);
static void SetupPcieP0StatusCommandReg(uint32_t phyicalFunctionCount);
static void SetupPcieP0Bar(uint32_t phyicalFunctionCount, NvmeDoorBellStrideSize_t nvmeDstrd);
static void SetupPcieP1Bar(NvmeDoorBellStrideSize_t nvmeDstrd);

static void SetupPxdCap(uint32_t portId);
static void SetupPxlCap(PxCapAttr_t pxCapAttr, uint32_t portId);
static void SetupPxdCap2(bool ltrSupport, uint32_t portId);
static void SetupPxdC2(uint32_t portId);
static void SetupPcieSpeed(PcieSpeed_t speed, uint32_t portId);
static void SetupPcieWidth(PcieLaneWidth_t width, uint32_t portId);
static void SetupPcieExitLatency(void);
static void SetupPcieThq(void);

static void SetupPcieP0SriovCap(uint32_t functionNumber, uint32_t totalVfs, uint32_t functionQueueNumber, NvmeDoorBellStrideSize_t nvmeDstrd);

static uint8_t GetPcieLinkLtssmState(uint32_t portId);
static void PmrInit(PciePort_t portId);

static bool checkIfSriovLinkInPcieList(void);
static uint32_t GetNumOfPciePf(void);
static uint32_t GetNumOfPcieVf(void);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief the end pointer of PCI capbilities linked list of Port0.
static PciCapHdr_t* pPciCapEndPointerOfPort0 = NULL;

/// @brief the end pointer of PCIe enhanced capbilities linked list of Port0.
static PcieEnhancedCapHdr_t* pPcieCapEndPointerOfPort0 = NULL;

/// @brief the end pointer of PCI capbilities linked list of Port1.
static PciCapHdr_t* pPciCapEndPointerOfPort1 = NULL;

/// @brief the end pointer of PCIe enhanced capbilities linked list of Port1.
static PcieEnhancedCapHdr_t* pPcieCapEndPointerOfPort1 = NULL;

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
DRAM_CODE Error_t HalPcie_LinkMiscInit(PciePort_t portId, uint32_t phyicalFunctionCount, NvmeDoorBellStrideSize_t nvmeDstrd)
{
    CHECK_DSTRD_RANGE(nvmeDstrd);
    CHECK_PCIE_PF_NUMBER(portId, phyicalFunctionCount, cEcInvalidParameter);

    if (portId == cPciePort0)
    {
        pPciCapEndPointerOfPort0 = NULL;
        pPcieCapEndPointerOfPort0 = NULL;
        PcieP0MiscInit(phyicalFunctionCount, nvmeDstrd);
    }
    else //(portId == cPciePort1)
    {
        pPciCapEndPointerOfPort1 = NULL;
        pPcieCapEndPointerOfPort1 = NULL;
        PcieP1MiscInit(nvmeDstrd);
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
    uint32_t pciCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4CapIdNxtPtr) : MEMBER_OFFSET(PciePfX2_t, pciePfX2CapIdNxtPtr);
    PCI_BUILD_CAP_LINKED_LIST(portId, pciCapOffset);

    if (portId == cPciePort0)   // reset_0503
    {
        rPciePfX4.pciePfX4CapIdNxtPtr.all = 0;
        rPciePfX4.pciePfX4CapIdNxtPtr.b.PM_SPEC_VER = 3;
        rPciePfX4.pciePfX4ConStatus.b.DATA_SCALE = 1;  //No effect for this setting
        Debug_Log(cLogHost, cLogInfo,("%s rPciePfX4.pciePfX4ConStatus=%x\n", __FUNCTION__, rPciePfX4.pciePfX4ConStatus.all));
    }
    else //(portId == cPciePort1)
    {
        rPciePfX2.pciePfX2CapIdNxtPtr.all = 0;
        rPciePfX2.pciePfX2CapIdNxtPtr.b.PM_SPEC_VER = 3;
        rPciePfX2.pciePfX2ConStatus.b.DATA_SCALE = 1;  //No effect for this setting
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
DRAM_CODE void HalPcie_LinkSetupMsiCap(bool pciMsi64bitAddrCap, PciePort_t portId)
{
    uint32_t pciCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4PciMsiCapIdNextCtrl) : MEMBER_OFFSET(PciePfX2_t, pciePfX2PciMsiCapIdNextCtrl);
    PCI_BUILD_CAP_LINKED_LIST(portId, pciCapOffset);

    if (portId == cPciePort0)
    {
        //rPciePfX4.pciePfX4PciMsiCapIdNextCtrl.b.PCI_MSI_64_BIT_ADDR_CAP = pciMsi64bitAddrCap;
    }
    else //(portId == cPciePort1)
    {
        //rPciePfX2.pciePfX2PciMsiCapIdNextCtrl.b.PCI_MSI_64_BIT_ADDR_CAP = pciMsi64bitAddrCap;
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
DRAM_CODE Error_t HalPcie_LinkSetupMsixCap(uint32_t pciMsiTableSize, PciePort_t portId, NvmeDoorBellStrideSize_t nvmeDstrd)
{
    CHECK_DSTRD_RANGE(nvmeDstrd);

    uint32_t pciCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4PciMsixCapIdNextCtrl) : MEMBER_OFFSET(PciePfX2_t, pciePfX2PciMsixCapIdNextCtrl);
    PCI_BUILD_CAP_LINKED_LIST(portId, pciCapOffset);
    PcieMsixTableOffsetIndex_t msixTableOffsetType = (nvmeDstrd > cNvmeDoorBellStride4Byte) ? cMsixTableOffsetFor16MRegion : cMsixTableOffsetFor64KRegion;
    if (portId == cPciePort0)
    {
        #if 1  //Vail //sriov
        rPciePfX4.pciePfX4PciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = pciMsiTableSize - 1;
        rPciePfX4.pciePfX4MsixTableOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].msixTableOffset;
        rPciePfX4.pciePfX4MsixTableOffset.b.PCI_MSIX_BIR = 0;
        rPciePfX4.pciePfX4MsixPbaOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].pbaOffset;
        rPciePfX4.pciePfX4MsixPbaOffset.b.PCI_MSIX_PBA_BIR = 0;
        rPciePfMaskX4.pciePfMaskX4ShadowPciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = pciMsiTableSize - 1;
        rPciePfMaskX4.pciePfMaskX4ShadowMsixTableOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].msixTableOffset;
        rPciePfMaskX4.pciePfMaskX4ShadowMsixTableOffset.b.PCI_MSIX_BIR = 0;
        rPciePfMaskX4.pciePfMaskX4ShadowMsixPbaOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].pbaOffset;
        rPciePfMaskX4.pciePfMaskX4ShadowMsixPbaOffset.b.PCI_MSIX_PBA_BIR = 0;
        #else  //XD8g
        rPciePfX4.pciePfX4PciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = 128;
        rPciePfMaskX4.pciePfMaskX4ShadowPciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = 128;
        #endif
    }
    else //(portId == cPciePort1)
    {
        rPciePfX2.pciePfX2PciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = pciMsiTableSize - 1;
        rPciePfX2.pciePfX2MsixTableOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].msixTableOffset;
        rPciePfX2.pciePfX2MsixTableOffset.b.PCI_MSIX_BIR = 0;
        rPciePfX2.pciePfX2MsixPbaOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].pbaOffset;
        rPciePfX2.pciePfX2MsixPbaOffset.b.PCI_MSIX_PBA_BIR = 0;
        rPciePfMaskX2.pciePfMaskX2ShadowPciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = pciMsiTableSize - 1;
        rPciePfMaskX2.pciePfMaskX2ShadowMsixTableOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].msixTableOffset;
        rPciePfMaskX2.pciePfMaskX2ShadowMsixTableOffset.b.PCI_MSIX_BIR = 0;
        rPciePfMaskX2.pciePfMaskX2ShadowMsixPbaOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].pbaOffset;
        rPciePfMaskX2.pciePfMaskX2ShadowMsixPbaOffset.b.PCI_MSIX_PBA_BIR = 0;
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
DRAM_CODE void HalPcie_LinkSetupPxCap(PxCapAttr_t pxCapAttr, PciePort_t portId)
{
    uint32_t pciCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4PcieCapIdPcieNextCapPtrPcieCap) : MEMBER_OFFSET(PciePfX2_t, pciePfX2PcieCapIdPcieNextCapPtrPcieCap);
    PCI_BUILD_CAP_LINKED_LIST(portId, pciCapOffset);

    #if 0 //Vail
        SetupPxdCap(portId);
        SetupPxlCap(pxCapAttr, portId);
        SetupPxdCap2(pxCapAttr.ltrSupport, portId);
        SetupPxdC2(portId);
    #else //XD8g
        SetupPxlCap(pxCapAttr, portId);
        rPciePfX4.pciePfX4DeviceCapabilities.b.PCIE_CAP_CAP_SLOT_PWR_LMT_VALUE = 0;
        //rPciePfX4.pciePfX4DeviceControlDeviceStatus.b.PCIE_CAP_EXT_TAG_EN = 0;
        rPciePfX4.pciePfX4DeviceControlDeviceStatus.b.PCIE_CAP_MAX_PAYLOAD_SIZE_CS = 0;
        //rPciePfX4.pciePfX4DeviceControlDeviceStatus.b.PCIE_CAP_AUX_POWER_DETECTED = 1;
        rPciePfX4.pciePfX4LinkCapabilities.b.PCIE_CAP_ACTIVE_STATE_LINK_PM_SUPPORT = 0;
        rPciePfX4.pciePfX4LinkCapabilities.b.PCIE_CAP_L0S_EXIT_LATENCY = 6;
        rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_COMMON_CLK_CONFIG = 0;
        rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_NEGO_LINK_WIDTH = 1;
        rPciePfX4.pciePfX4DeviceControl2DeviceStatus2.b.PCIE_CAP_LTR_EN = 0;
        rPciePfX4.pciePfX4DeviceCapabilities2.b.PCIE_CAP_LTR_SUPP = 0;
        // R10000094h
        //D_PRINTF("LTR Reg R10000094h %08X\n", rPciePfX4.pciePfX4DeviceCapabilities2.all);
        // R10000098h
        //D_PRINTF("LTR Reg R10000098h %08X\n", rPciePfX4.pciePfX4DeviceControl2DeviceStatus2.all);
        rPciePfX4.pciePfX4LinkControl2LinkStatus2.b.PCIE_CAP_CURR_DEEMPHASIS = 1;
        rPciePfX4.pciePfX4LinkControl2LinkStatus2.b.PCIE_CAP_EQ_CPL = 0;
        rPciePfX4.pciePfX4LinkControl2LinkStatus2.b.PCIE_CAP_EQ_CPL_P1 = 0;
        rPciePfX4.pciePfX4LinkControl2LinkStatus2.b.PCIE_CAP_EQ_CPL_P2 = 0;
        rPciePfX4.pciePfX4LinkControl2LinkStatus2.b.PCIE_CAP_EQ_CPL_P3 = 0;
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie width configuration
           This function only used for Vail B0 Fpga bring up.

    @param[in]  none
    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalPcie_SetLinkWidthForFpga(void)
{
    rPciePfX4.pciePfX4LinkCapabilities.b.PCIE_CAP_MAX_LINK_WIDTH = PCIE_LANE_WIDTHX2; //limit Pcie Lane width to 2
    rPciePfX4.pciePfX4PortLinkCtrlOff.b.LINK_CAPABLE = 3;                             //Sets the number of lanes to 2
    rPciePfX4.pciePfX4Gen2CtrlOff.b.NUM_OF_LANES = 2;
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Vital Product Data (VPD) capability

    @param[in]  portId  Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalPcie_LinkSetupVpdCap(PciePort_t portId)
{
    uint32_t pciCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4VpdBase) : MEMBER_OFFSET(PciePfX2_t, pciePfX2VpdBase);
    PCI_BUILD_CAP_LINKED_LIST(portId, pciCapOffset);

    if (portId == cPciePort0)
    {
        //rPciePfX4.pciePfX4DataVpdData.all = 0;
    }
    else //(portId == cPciePort1)
    {
        //rPciePfX2.pciePfX2DataVpdData.all = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Setup pcie Advanced Error Reporting (AER) capability
           If firmware want to use Advanced Error Reporting, call this function to setup
           Advanced Error Reporting capability.

    @param[in]  portId               Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
IDS_CODE void HalPcie_LinkSetupAerCap(PciePort_t portId)
{
    uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4AerExtCapHdrOff) : MEMBER_OFFSET(PciePfX2_t, pciePfX2AerExtCapHdrOff);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
}

//-----------------------------------------------------------------------------
/**
    @brief Get AER Uncorrectable Error Status

    @param[in]  portId                Pcie Port index

    @return     uint32_t              AER Uncorrectable Status(Refer to PcieAerCapUnCorrErr_t)
**/
//-----------------------------------------------------------------------------
IDS_CODE uint32_t HalPcie_LinkGetAerUnCorrErrStatus(PciePort_t portId)
{
    if (portId == cPciePort0)
    {
        return rPciePfX4.pciePfX4UncorrErrStatusOff.all;
    }
    else //(portId == cPciePort1)
    {
        return rPciePfX2.pciePfX2UncorrErrStatusOff.all;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get AER Correctable Error Status

    @param[in]  portId               Pcie Port index

    @return     uint32_t             AER Correctable Error Status(Refer to PcieAerCapCorrErr_t)
**/
//-----------------------------------------------------------------------------
IDS_CODE uint32_t HalPcie_LinkGetAerCorrErrStatus(PciePort_t portId)
{
    if (portId == cPciePort0)
    {
        return rPciePfX4.pciePfX4CorrErrStatusOff.all;
    }
    else //(portId == cPciePort1)
    {
        return rPciePfX2.pciePfX2CorrErrStatusOff.all;
    }
}

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe Device Serial Number Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
IDS_CODE void HalPcie_LinkSetupDevSn(PciePort_t portId)
{
    uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4SnBase) : MEMBER_OFFSET(PciePfX2_t, pciePfX2SnBase);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);

    DeviceProperty_t* pDeviceproperty;
    if (HalCpu_GetClusterId() == cCluster2)
    {
        pDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR;
    }
    else
    {
        pDeviceproperty = (DeviceProperty_t*) HW_DDR_R8DP_ADDR;
    }

    if (portId == cPciePort0)
    {
        if (pDeviceproperty->productInfo.eui64.eui_64[0])
        {
            rPciePfX4.pciePfX4SerNumDw1SnSerNumReg1Dw = U64_TO_U32_L(pDeviceproperty->productInfo.eui64.eui64);
            rPciePfX4.pciePfX4SerNumDw2SnSerNumReg2Dw = U64_TO_U32_H(pDeviceproperty->productInfo.eui64.eui64);
        }
    }
    else //(portId == cPciePort1)
    {
        //rPciePfX2.pciePfX2SerNumDw1SnSerNumReg1Dw = 0;
        //rPciePfX2.pciePfX2SerNumDw2SnSerNumReg2Dw = 0;
    }
}

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe Power Budget Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
IDS_CODE void HalPcie_LinkSetupPwrBudget(PciePort_t portId)
{
    uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4PbBase) : MEMBER_OFFSET(PciePfX2_t, pciePfX2PbBase);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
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
    uint32_t pcieCapOffset = MEMBER_OFFSET(PciePfX4_t, ariBase);
    PCIE_BUILD_CAP_LINKED_LIST(cPciePort0, pcieCapOffset);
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
    uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4SpcieCapHeader) : MEMBER_OFFSET(PciePfX2_t, pciePfX2SpcieCapHeader);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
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
    uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4Pl16gExtCapHdr) : MEMBER_OFFSET(PciePfX2_t, pciePfX2Pl16gExtCapHdr);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);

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
    uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4MarginExtCapHdr) : MEMBER_OFFSET(PciePfX2_t, pciePfX2MarginExtCapHdr);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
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
    uint32_t pcieCapOffset = MEMBER_OFFSET(PciePfX4_t, pciePfX4Pl32gExtCapHdr);
    PCIE_BUILD_CAP_LINKED_LIST(cPciePort0, pcieCapOffset);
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
    uint32_t pcieCapOffset = MEMBER_OFFSET(PciePfX4_t, sriovBase);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);

    if (portId == cPciePort0)
    {
        SetupPcieP0SriovCap(functionNumber, totalVfs, functionQueueNumber, nvmeDstrd);
    }
    else //(portId == cPciePort1)
    {
        // Port 1 not support SR-IOV (0x1200_0200)
        //SetupPcieP1SriovCap(functionNumber, totalVfs, functionQueueNumber);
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
    uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4TphExtCapHdr) : MEMBER_OFFSET(PciePfX2_t, pciePfX2TphExtCapHdr);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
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
    uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4LtrCapHdr) : MEMBER_OFFSET(PciePfX2_t, pciePfX2LtrCapHdr);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);

    if (portId == cPciePort0)
    {
        rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.LTR_EN = 1;                // 0x10080000[31] LTR Mechanism enable

        // Enable Autonomous LTR Message for LTR Enable.
        rPcieAssistX4.pcieX4AssistPcieCoreLtrMessageControl.b.LTR_EN_EN = 1;   // 0x100800DC[31]
        rPcieAssistX4.pcieX4AssistPcieCoreLtrMessageControl.b.LTR_L1_2_EN = 0; // 0x100800DC[30]
    }
    else
    {
        rPcieAssistX2.pcieX2AssistPcieCoreGlobal0.b.LTR_EN = 1;                // 0x12080000[31] LTR Mechanism enable

        // Enable Autonomous LTR Message for LTR Enable.
        rPcieAssistX2.pcieX2AssistPcieCoreLtrMessageControl.b.LTR_EN_EN = 1;   // 0x120800DC[31]
        rPcieAssistX2.pcieX2AssistPcieCoreLtrMessageControl.b.LTR_L1_2_EN = 0; // 0x120800DC[30]
    }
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
    uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4L1subCapHeader) : MEMBER_OFFSET(PciePfX2_t, pciePfX2L1subCapHeader);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);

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
    uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4DpaExtCapHdr) : MEMBER_OFFSET(PciePfX2_t, pciePfX2DpaExtCapHdr);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);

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
    uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4LnrExtCapHdrOff) : MEMBER_OFFSET(PciePfX2_t, pciePfX2LnrExtCapHdrOff);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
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
    uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4RasDesCapHeader) : MEMBER_OFFSET(PciePfX2_t, pciePfX2RasDesCapHeader);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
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
    uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4RasdpExtCapHdrOff) : MEMBER_OFFSET(PciePfX2_t, pciePfX2RasdpExtCapHdrOff);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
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
    uint32_t pcieCapOffset = (portId == cPciePort0) ? MEMBER_OFFSET(PciePfX4_t, pciePfX4DataLinkFeatureExtHdrOff) : MEMBER_OFFSET(PciePfX2_t, pciePfX2DataLinkFeatureExtHdrOff);
    PCIE_BUILD_CAP_LINKED_LIST(portId, pcieCapOffset);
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
    if (portId > cPciePort1 || barIndx > cPcieBar5)
    {
        return cEcOutOfRange;
    }

    PciePfMaskX2Bar0Mask_t pciePfMaskBarMask;
    pciePfMaskBarMask.all = 0;
    pciePfMaskBarMask.b.PCI_TYPE0_BAR0_ENABLED = enable ? 1 : 0;
    pciePfMaskBarMask.b.PCI_TYPE0_BAR0_MASK = (bufferSize - 1) >> 1;

    if (portId == cPciePort0)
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
    if (portId > cPciePort1)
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
DRAM_CODE Error_t HalPcie_LinkSetupCmb(PciePort_t portId, bool enable, uint32_t addrHigh, uint32_t addrLow, uint32_t bufferSize)
{
    if (portId > cPciePort1)
    {
        return cEcOutOfRange;
    }

    if (portId == cPciePort0)
    {
        if (enable)
        {
            //CMB BAR4
            HalPcie_LinkConfigureBar(cPciePort0, cPcieBar4, bufferSize, enable);

            rPcieAssistX4.iatuRegionSelection.b.IATU_REGION_SEL = 2U;

            //Change iATU settings
            rPcieIatuX4.pcieIatuX4IatuRegionCtrl1OffInbound0.b.TYPE = 0;
            rPcieIatuX4.pcieIatuX4IatuRegionCtrl1OffInbound0.b.CTRL_1_FUNC_NUM = 0;       // Function Number 0

            rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.BAR_NUM = cPcieBar4;
            rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.MATCH_MODE = 1;            // BAR Match Mode.
            rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.REGION_EN = 1;             // Region Enable.

            rPcieIatuX4.pcieIatuX4IatuLwrTargetAddrOffInbound0.all = addrLow;             // The Lower Target part of the new address of the translated region.
            rPcieIatuX4.pcieIatuX4IatuUpperTargetAddrOffInbound0UpperTargetRw = addrHigh; // The Upper Target part of the new address of the translated region
        }
        else
        {
            rPciePfMaskX4.pciePfMaskX4Bar0Mask[4].all= 0;
        }
    }
    else //cPciePort1
    {
        if (enable)
        {
            //CMB BAR4
            HalPcie_LinkConfigureBar(cPciePort1, cPcieBar4, bufferSize, enable);

            //Change iATU settings
            rUPcieIatuX22.pcieIatuX2IatuRegionCtrl1OffInbound0.b.TYPE = 0;
            rUPcieIatuX22.pcieIatuX2IatuRegionCtrl1OffInbound0.b.CTRL_1_FUNC_NUM = 0;       // Function Number 0

            rUPcieIatuX22.pcieIatuX2IatuRegionCtrl2OffInbound0.b.BAR_NUM = cPcieBar4;
            rUPcieIatuX22.pcieIatuX2IatuRegionCtrl2OffInbound0.b.MATCH_MODE = 1;            // BAR Match Mode.
            rUPcieIatuX22.pcieIatuX2IatuRegionCtrl2OffInbound0.b.REGION_EN = 1;             // Region Enable.

            rUPcieIatuX22.pcieIatuX2IatuLwrTargetAddrOffInbound0.all = addrLow;             // The Lower Target part of the new address of the translated region.
            rUPcieIatuX22.pcieIatuX2IatuUpperTargetAddrOffInbound0UpperTargetRw = addrHigh; // The Upper Target part of the new address of the translated region
        }
        else
        {
            rPciePfMaskX2.pciePfMaskX2Bar0Mask[4].all= 0;
        }
    }

    return cEcNoError;
}

Error_t HalPcie_LinkSetupPmr(PciePort_t portId,
                            bool enable,
                            uint32_t addrHigh,
                            uint32_t addrLow,
                            uint32_t bufferSize,
                            PcieBarIndx_t pmrBarIdx)
{
    if ((portId > cPciePort1) || (pmrBarIdx <= cPcieBar1) || (pmrBarIdx >= cPcieBarNum))
    {
        return cEcOutOfRange;
    }

    if (portId == cPciePort0)
    {
        if (enable)
        {
            //PMR BAR5
            HalPcie_LinkConfigureBar(cPciePort0, pmrBarIdx, bufferSize, enable);

            //Change iATU settings
            rUPcieIatuX43.pcieIatuX4IatuRegionCtrl1OffInbound0.b.TYPE = 0;
            rUPcieIatuX43.pcieIatuX4IatuRegionCtrl1OffInbound0.b.CTRL_1_FUNC_NUM = 0;       // Function Number 0

            rUPcieIatuX43.pcieIatuX4IatuRegionCtrl2OffInbound0.b.BAR_NUM = pmrBarIdx;
            rUPcieIatuX43.pcieIatuX4IatuRegionCtrl2OffInbound0.b.MATCH_MODE = 1;            // BAR Match Mode.
            rUPcieIatuX43.pcieIatuX4IatuRegionCtrl2OffInbound0.b.REGION_EN = 1;             // Region Enable.

            rUPcieIatuX43.pcieIatuX4IatuLwrTargetAddrOffInbound0.all = addrLow;             // The Lower Target part of the new address of the translated region.
            rUPcieIatuX43.pcieIatuX4IatuUpperTargetAddrOffInbound0UpperTargetRw = addrHigh; // The Upper Target part of the new address of the translated region

        }
        else
        {
            rPciePfMaskX4.pciePfMaskX4Bar0Mask[pmrBarIdx].all= 0;
        }
    }
    else //cPciePort1
    {
        if (enable)
        {
            HalPcie_LinkConfigureBar(cPciePort1, pmrBarIdx, bufferSize, enable);

            //Change iATU settings
            rUPcieIatuX23.pcieIatuX2IatuRegionCtrl1OffInbound0.b.TYPE = 0;
            rUPcieIatuX23.pcieIatuX2IatuRegionCtrl1OffInbound0.b.CTRL_1_FUNC_NUM = 0;       // Function Number 0

            rUPcieIatuX23.pcieIatuX2IatuRegionCtrl2OffInbound0.b.BAR_NUM = pmrBarIdx;
            rUPcieIatuX23.pcieIatuX2IatuRegionCtrl2OffInbound0.b.MATCH_MODE = 1;            // BAR Match Mode.
            rUPcieIatuX23.pcieIatuX2IatuRegionCtrl2OffInbound0.b.REGION_EN = 1;             // Region Enable.

            rUPcieIatuX23.pcieIatuX2IatuLwrTargetAddrOffInbound0.all = addrLow;             // The Lower Target part of the new address of the translated region.
            rUPcieIatuX23.pcieIatuX2IatuUpperTargetAddrOffInbound0UpperTargetRw = addrHigh; // The Upper Target part of the new address of the translated region
        }
        else
        {
            rPciePfMaskX2.pciePfMaskX2Bar0Mask[pmrBarIdx].all= 0;
        }
    }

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
    uint32_t i;
    CHECK_DSTRD_RANGE(nvmeDstrd);
    CHECK_PCIE_PF_NUMBER(portId, phyicalFunctionCount, cEcInvalidParameter);

    PcieMsixTableOffsetIndex_t msixTableOffsetType = (nvmeDstrd > cNvmeDoorBellStride4Byte) ?  cMsixTableOffsetFor16MRegion : cMsixTableOffsetFor64KRegion;
    if (portId == cPciePort0)
    {
        for (i = 0; i < phyicalFunctionCount ; i++) // 16 PF, R2.9
        {
            if (phyicalFunctionCount == 1U)
            {
                rPcieAssistX4.iatuRegionSelection.b.IATU_REGION_SEL = 1U;
            }
            else
            {
                rPcieAssistX4.iatuRegionSelection.b.IATU_REGION_SEL = i;
            }
            rPcieIatuX4.pcieIatuX4IatuRegionCtrl1OffInbound0.b.TYPE = 0;
            rPcieIatuX4.pcieIatuX4IatuRegionCtrl1OffInbound0.b.CTRL_1_FUNC_NUM = i;

            rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.BAR_NUM = 0;
            rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.VF_MATCH_EN = 0;
            rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.VFBAR_MATCH_MODE_EN = 0;
            rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.MATCH_MODE = 1;
            rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.REGION_EN = 1;
            if (phyicalFunctionCount > 1)
            {
                rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.FUNC_NUM_MATCH_EN = 1;
            }
            rPcieIatuX4.pcieIatuX4IatuLwrTargetAddrOffInbound0.all = NVME_CTRL_AHB_ADDRESS + i * cPcieMsixTableOffsetLsit[msixTableOffsetType].pcieBarSize;
            rPcieIatuX4.pcieIatuX4IatuUpperTargetAddrOffInbound0UpperTargetRw = 0;
        }
    }
    else //(portId == cPciePort1)
    {
        rUPcieIatuX21.pcieIatuX2IatuRegionCtrl1OffInbound0.b.TYPE = 0;
        rUPcieIatuX21.pcieIatuX2IatuRegionCtrl1OffInbound0.b.CTRL_1_FUNC_NUM = 0;

        rUPcieIatuX21.pcieIatuX2IatuRegionCtrl2OffInbound0.b.BAR_NUM = 0;
        rUPcieIatuX21.pcieIatuX2IatuRegionCtrl2OffInbound0.b.MATCH_MODE = 1;
        rUPcieIatuX21.pcieIatuX2IatuRegionCtrl2OffInbound0.b.REGION_EN = 1;
        rUPcieIatuX21.pcieIatuX2IatuRegionCtrl2OffInbound0.b.FUNC_NUM_MATCH_EN = 1;
        rUPcieIatuX21.pcieIatuX2IatuLwrTargetAddrOffInbound0.all = NVME_CTRL_AHB_ADDRESS + PCIE_PORT1_PF_FID * cPcieMsixTableOffsetLsit[msixTableOffsetType].pcieBarSize; // Port 1 use Last function
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the PMR start address in host.

    @param[in]  portId      PCIe Port index.

    @return     uint32_t    the PMR start address in host.
                            U32_MAX: portId is out of range.
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t HalPcie_LinkGetBar0ControllerAddr(PciePort_t portId)
{
    if (portId > cPciePort1)
    {
        return U32_MAX;
    }

    return (portId == cPciePort0) ? (rPciePfX4.pciePfX4Bar0[cPcieBar0].b.BAR0_START << 4) : (rPciePfX2.pciePfX2Bar0[cPcieBar0].b.BAR0_START << 4);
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
    if (portId == cPciePort0)
    {
        if (enable)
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
            rPciePfMaskX4.pciePfMaskX4ExpRomBarMask.all = 0;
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
        rPciePfX4.pciePfX4Gen2CtrlOff.b.DIRECT_SPEED_CHANGE = 0;          //1000_080C[17] = 0
        rPciePfX4.pciePfX4ClockGatingCtrlOff.b.RADM_CLK_GATING_EN = 0;    //1000_088C[0] = 0
    }
    else //(portId == cPciePort1)
    {
        //Port1 link_req_rst_not have not verified
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Disbale Auto Flush watch dog timer.
    When Auto Flush is enabled, and disbale Flush watch dog timer, and the Flush Fsm
    will wait for all the pending requests complete. By default, Auto Flush is enabled

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkDisableAutoFlushWdt(void)
{
    rPciePfX4.pciePfX4LinkFlushControlOff.b.AUTO_FLUSH_TIMEOUT = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief get poison status of PF by fid

    @param[in]  fid   physical function id

    @return     true :PF get poisoned signal
                false:PF didn't get poisoned signal
**/
//-----------------------------------------------------------------------------
bool HalPcie_IsPfPoisoned(uint32_t fid)
{
    bool result = false;

    rPcieAssistX4.functionSelection.b.FUNC_NUM = fid;

    if (rPciePfX4.pciePfX4StatusCommand.b.MASTER_DPE != 0)
    {
        result = true;
        rPciePfX4.pciePfX4StatusCommand.b.MASTER_DPE = 0;
    }
    rPcieAssistX4.functionSelection.all = 0;///change back to PF0

    return result;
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
    if (portId == cPciePort0)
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
DRAM_CODE void HalPcie_LinkReadyToSendPmEnterL23(bool ready, PciePort_t portId)
{
    if (portId == cPciePort0)
    {
        rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.APP_READY_ENTR_L23 = (ready == true)? 1:0;
    }
    else //(portId == cPciePort1)
    {
        //rPcieAssistX2.pcieX2AssistPcieCoreGlobal0.b.APP_READY_ENTR_L23 = (ready == true)? 1:0;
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
    @brief Enable Pcie Port Configuration Request Retry Status(CRS)

    @param[in]  enable     enable/disable pcie port CRS
                           true: Enable Configuration Request Retry Status
                           false: Disable Configuration Request Retry Status

    @param[in]  portId     Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkEnablePciePortCrs(bool enable, PciePort_t portId)
{
    if (portId == cPciePort0)
    {
        rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.APP_REQ_RETRY_EN = enable? 1:0;
    }
    else //(portId == cPciePort1)
    {
        rPcieAssistX2.pcieX2AssistPcieCoreGlobal0.b.APP_REQ_RETRY_EN = enable? 1:0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable Multiple physical function Configuration Request Retry Status(CRS)

    @param[in]  pfBitmap  Enable/Disable Multipf Configuration Request Retry Status bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkEnableMultiPfCrs(uint64_t pfBitmap)
{
    rPcieAssistX4.requestRetryEnableForPf031 = GET_B31_00(pfBitmap);
    rPcieAssistX4.requestRetryEnableForPf6332 = GET_B63_32(pfBitmap);
}

//-----------------------------------------------------------------------------
/**
    @brief Enable virtual function Configuration Request Retry Status(CRS)

    @param[in]  vfBitmap  Enable/Disable virtual function Configuration Request Retry Status bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkEnableVfCrs(uint32_t vfBitmap)
{
    rPcieAssistX4.requestRetryEnableForVf = vfBitmap;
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
    if (ltrVectorId >= cLtrVectorEnd)
    {
        return cEcOutOfRange;
    }

    ///< return here if LTR is NOT enabled.
    if (!(rPciePfX4.pciePfX4DeviceCapabilities2.b.PCIE_CAP_LTR_SUPP && rPcieAssistX4.pcieX4AssistPcieCoreCfg.b.CFG_LTR_M_EN))
    {
        return cEcError;
    }

    rPcieAssistX4.pcieX4AssistPcieCoreGlobal1.b.APP_XFER_PENDING_EN = 1;    //1008_0004[12] = 1

    ///< Waiting L0 state for 2000uS - to prevent dead lock condition
    if (Mrvl_WaitValueU32((uint32_t)&rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.all, 0xD1, 0xFF, 2000)!= cEcNoError) //check R10080000 [7] & [6] also, mainly for speed change test.
    {
        return cEcTimeOut;
    }
    //what happens if the above function times out, do you still send LTR message? Don'see any harm though.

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

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable Function Level Reset Virtual Function Active sel

    @param[in]  enable      true:enable; false:disable

    @return     null
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkEnableFlrVfActiveSel(bool enable)
{
    if (enable)
    {
        rPcieAssistX4.pcieX4AssistPcieCoreGlobal3.b.FLR_VF_ACTIVE_SEL = 1U;
    }
    else
    {
        rPcieAssistX4.pcieX4AssistPcieCoreGlobal3.b.FLR_VF_ACTIVE_SEL = 0;
    }
}
//-----------------------------------------------------------------------------
/**
    @brief 3.3 PCIe PF0 (x4) Register Description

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

    @return     PCIE type0 device ID.
**/
//-----------------------------------------------------------------------------
uint16_t HalPcie_GetPcieType0DeviceId(void)
{
    return rPciePfX4.pciePfX4DeviceIdVendorId.b.PCI_TYPE0_DEVICE_ID;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether MSIx tables and PBA tables and iATU address mismatch the doorbell stride of NVMe CAP

    @param[in]  portId      Pcie Port index

    @return     Error_t     cEcNoError : MSIx tables and PBA tables and iATU address match the doorbell stride of NVMe CAP
                            cEcInvalidParameter : MSIx tables and PBA tables and iATU address mismatch the doorbell stride of NVMe CAP
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalPcie_CheckDbStrideConsistent(PciePort_t portId)
{
    PcieMsixTableOffsetIndex_t msixTableOffsetType = cMsixTableOffsetFor64KRegion;

    uint32_t pcieMultiPfNum = GetNumOfPciePf();
    uint32_t pcieVfNum = GetNumOfPcieVf();
    uint32_t funId = 0;

    bool checkMsixTableOff = FALSE;
    bool checkPbaTableOff = FALSE;

    if(portId == cPciePort0)
    {
        for(funId = 0; funId < pcieMultiPfNum; funId++)
        {
            if(HalNvme_ControllerGetDstrd(funId) != cNvmeDoorBellStride4Byte)
            {
                msixTableOffsetType = cMsixTableOffsetFor16MRegion;
                break;
            }
        }

        for(funId = 0; funId < pcieMultiPfNum; funId++)
        {
            rPcieAssistX4.functionSelection.b.FUNC_NUM = funId;
            checkMsixTableOff = (rPciePfX4.pciePfX4MsixTableOffset.all == cPcieMsixTableOffsetLsit[msixTableOffsetType].msixTableOffset);
            checkPbaTableOff = (rPciePfX4.pciePfX4MsixPbaOffset.all == cPcieMsixTableOffsetLsit[msixTableOffsetType].pbaOffset);
            if((checkMsixTableOff && checkPbaTableOff) != TRUE)
            {
                return cEcInvalidParameter;
            }
        }

        for(funId = 0; funId < pcieVfNum; funId++)
        {
            if(HalNvme_ControllerGetDstrd(funId) != cNvmeDoorBellStride4Byte)
            {
                msixTableOffsetType = cMsixTableOffsetFor16MRegion;
                break;
            }
        }

        if(pcieVfNum != 0)
        {
            rPcieAssistX4.functionSelection.b.FUNC_NUM = 0;
            checkMsixTableOff = (rPcieVfX4.vfMsixTableOffset.all == cPcieMsixTableOffsetLsit[msixTableOffsetType].msixTableOffset);
            checkPbaTableOff = (rPcieVfX4.vfMsixPbaOffset.all == cPcieMsixTableOffsetLsit[msixTableOffsetType].pbaOffset);
            if((checkMsixTableOff && checkPbaTableOff) != TRUE)
            {
                return cEcInvalidParameter;
            }
        }

        return cEcNoError;
    }
    else //cPciePort1
    {
        if(HalNvme_ControllerGetDstrd(0) != cNvmeDoorBellStride4Byte)
        {
            msixTableOffsetType = cMsixTableOffsetFor16MRegion;
        }

        rPcieAssistX4.functionSelection.b.FUNC_NUM = 0;
        checkMsixTableOff = (rPciePfX4.pciePfX4MsixTableOffset.all == cPcieMsixTableOffsetLsit[msixTableOffsetType].msixTableOffset);
        checkPbaTableOff = (rPciePfX4.pciePfX4MsixPbaOffset.all == cPcieMsixTableOffsetLsit[msixTableOffsetType].pbaOffset);

        if((checkMsixTableOff && checkPbaTableOff) != TRUE)
        {
            return cEcInvalidParameter;
        }

        if(rNvmeController.controller[PCIE_PORT1_PF_FID].CAP.b.DSTRD != cNvmeDoorBellStride4Byte)
        {
            msixTableOffsetType = cMsixTableOffsetFor16MRegion;
        }

        checkMsixTableOff = (rPciePfX2.pciePfX2MsixTableOffset.all == cPcieMsixTableOffsetLsit[msixTableOffsetType].msixTableOffset);
        checkPbaTableOff = (rPciePfX2.pciePfX2MsixPbaOffset.all == cPcieMsixTableOffsetLsit[msixTableOffsetType].pbaOffset);

        if((checkMsixTableOff && checkPbaTableOff) != TRUE)
        {
            return cEcInvalidParameter;
        }

        return cEcNoError;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Configure CII module to intercept a Pcie register that accessed by host, only available for 1333 B0

    @param[in]  ciiAddrMatchId             CII address match ID(0~7 valid, others are invalid)
    @param[in]  ciiRegAddrMatchCtrlInfo    CII match Pcie register address

    @return     Error_t                    cEcNoError : Pcie Register intercept sucess
                                           cEcInvalidParameter : ciiAddrMatchId value is invalid
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalPcie_LinkCfgInterceptReg(uint32_t ciiAddrMatchId, PcieCiiAddrMatchCtrlInfo_t ciiRegAddrMatchCtrlInfo)
{
    if (ciiAddrMatchId >= PCIE_CII_ADDR_MATCH_NUM)
    {
        return cEcInvalidParameter;
    }

    rPcieAssistX4.pcieX4AssistCiiRegisterAddress0[ciiAddrMatchId].all = ciiRegAddrMatchCtrlInfo.all;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie Tlp header info when CII module intercepted a register, only available for 1333 B0

    @param[in]  ciiHdrId     CII header ID
                             cPcieCiiHdr0: when ciiHdrId equal this param, this API shall return PcieCiiHdr0_t info
                             cPcieCiiHdr1: when ciiHdrId equal this param, this API shall return PcieCiiHdr1_t info
                             cPcieCiiHdr2: when ciiHdrId equal this param, this API shall return PcieCiiHdr2_t info
                             others: this API shall return 0xFFFFFFFF

    @return     uint32_t     CII Pcie header info
                             0xFFFFFFFF : ciiHdrId is invalid
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t HalPcie_LinkCiiGetTlpHeaderInfo(PcieCiiHeaderId_t ciiHdrId)
{
    uint32_t headerInfo = 0;

    if (ciiHdrId == cPcieCiiHdr0)
    {
        headerInfo = rPcieAssistX4.pcieX4AssistCiiHeader0.all;
    }
    else if (ciiHdrId == cPcieCiiHdr1)
    {
        headerInfo = rPcieAssistX4.pcieX4AssistCiiHeader1.all;
    }
    else if (ciiHdrId == cPcieCiiHdr2)
    {
        headerInfo = rPcieAssistX4.pcieX4AssistCiiHeader2.all;
    }
    else
    {
        headerInfo = U32_MAX;
    }

    return headerInfo;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie Tlp payload info when CII module intercepted a register, only available for 1333 B0

    @param[in]  none

    @return     uint32_t     CII Pcie Tlp payload info
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t HalPcie_LinkCiiGetTlpPayload(void)
{
    return rPcieAssistX4.cfgAccessData;
}

//-----------------------------------------------------------------------------
/**
    @brief Override TLP data or cmpletion status when CII module intercepted a register, only available for 1333 B0

    @param[in]  ciiAddrMatchId     CII address match ID(0~7 valid, others are invalid)
    @param[in]  overrideData       Data to override
    @param[in]  cmplStatus         CPL status to override.

    @return     Error_t            cEcNoError: CII override success
                                   cInvalidParameter:ciiAddrMatchId or cmplStatus value is invalid
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalPcie_LinkCiiOverride(uint32_t overrideData, PcieCmplStatus_t cmplStatus)
{
    if(cmplStatus >= cPciePktCmplRsvd)
    {
        return cEcInvalidParameter;
    }

    rPcieAssistX4.ciiOverrideData = overrideData;
    rPcieAssistX4.ciiOverrideCplStatus.b.CII_LBC_CPL_STATUS = cmplStatus;

    //make the override happen
    rPcieAssistX4.pcieX4AssistCiiRegisterControl.b.CII_REG_CONTROL |= BIT(0);   // ben: always bit0

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Virtual function Pcie register value

    @param[in]  fid            virtual function id
    @param[in]  regOffset      vf register offset

    @return     uint32_t       register value
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t HalPcie_LinkGetVfsReg(uint32_t fid, uint32_t regOffset)
{
    uint32_t regValue;
    uint32_t pcieVfRegBaseAddr;

    if(fid > NUMBER_OF_HW_PCIE_VF)
    {
        return 0;
    }

    if (!TEST_ALIGNED(regOffset, 4))
    {
        return 0;
    }

    if (regOffset > (sizeof(rPcieVfX4)- 4))
    {
        return 0;
    }

    rPcieAssistX4.functionSelection.b.VFUNC_NUM = fid;

    pcieVfRegBaseAddr = (uint32_t)&rPcieVfX4;
    regValue = * ((volatile uint32_t*)(pcieVfRegBaseAddr + regOffset));

    rPcieAssistX4.functionSelection.b.VFUNC_NUM = 0;

    return regValue;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie link speed

    @param[in]  portId  Pcie Port index

    @return     PcieSpeed_t
**/
//-----------------------------------------------------------------------------
PcieSpeed_t HalPcie_GetLinkSpeed(PciePort_t portId)
{
    PcieSpeed_t speed = cPcieGen1;
    if (portId == cPciePort0)
    {
        speed = rPciePfX4.pciePfX4LinkCapabilities.b.PCIE_CAP_MAX_LINK_SPEED;
    }
    else
    {
        speed = rPciePfX2.pciePfX2LinkCapabilities.b.PCIE_CAP_MAX_LINK_SPEED;
    }
    return speed;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable filter out Vendor-Defined Message

    @param[in]  portId    Pcie port index
    @param[in]  enable    Enable/Disable filter out VDM:
                          ENABLE:Filter out Vendor-Defined Message
                          DISABLE:Receive Vendor-Defined Message

    @return    void
**/
//-----------------------------------------------------------------------------
void HalPcie_EnableFilterOutVdm(PciePort_t portId, bool enable)
{
    rPciePfX4.pciePfX4AxiMstrMsgAddrLowOff.all = PCIE_VDM_DEF_TRANSMIT_ADDR;

    if (enable)
    {
        if (portId == cPciePort0)
        {
            rPciePfX4.pciePfX4FilterMask2OffMaskRadm2 &= ~BIT(1);
        }
    }
    else
    {
        if (portId == cPciePort0)
        {
            rPciePfX4.pciePfX4FilterMask2OffMaskRadm2 |= BIT(1);
        }
    }
}

PcieSpeed_t HalPcie_GetGen(uint32_t port)
{
    PcieSpeed_t gen;

    if (HalApb_GetGpioLatchInputValue(cPin7) == cPcieSinglePort)
    {
        gen = (PcieSpeed_t)(rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_LINK_SPEED);
    }
    else
    {
        if (port == cPciePort0)
        {
            gen = (PcieSpeed_t)(rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_LINK_SPEED);
        }
        else
        {
            gen = (PcieSpeed_t)(rPciePfX2.pciePfX2LinkControlLinkStatus.b.PCIE_CAP_LINK_SPEED);
        }
    }

    return gen;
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

    @param[in]  phyicalFunctionCount  Pcie phyical function count
    @param[in]  nvmeDstrd             Doorbell Stride size. This API will change the configuration of MSIx tables and PBA tables based on nvmeDstrd, \n
                                      please make sure the configuration of doorbell stride of NVMe CAP and iATU address match the change.           \n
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

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void PcieP0MiscInit(uint32_t phyicalFunctionCount, NvmeDoorBellStrideSize_t nvmeDstrd)
{
    PciePortType_t pciePortType = HalApb_GetGpioLatchInputValue(cPin7);
    uint32_t x4RegBaseAddr = (uint32_t)(&rPciePfX4);
    //rPciePfX4.pciePfX4ClassCodeRevisionId.all = 1;

    /*Disable RAS_ERROR_MODE_EN bit*/
    rPciePfX4.pciePfX4RasdpErrorModeEnOff.all = 0x00000000;                     //1000_043C = 0
    /*Disable RADMx clock gate*/
    rPciePfX4.pciePfX4ClockGatingCtrlOff.b.RADM_CLK_GATING_EN = 0;              //1000_088c[0] = 0
    /*Disable ECC for AXI data path*/
    rPciePfX4.pciePfX4RasdpErrorProtCtrlOff.all = 0x00060006;                   //1000_041C = 0x60006
    /*ACLK_FREQ*/
    rPciePfX4.pciePfX4AckFAspmCtrlOff.b.ACK_FREQ = 1;                           //1000_070C[0] = 1
    /*Disable direct speed change*/
    rPciePfX4.pciePfX4Gen2CtrlOff.b.DIRECT_SPEED_CHANGE = 0;                    //1000_080C[17] = 0

    /*Pre-detrmined Gen 2 number of lanes*/
    rPciePfX4.pciePfX4Gen2CtrlOff.b.NUM_OF_LANES = 1;                           //1000_080C[12:8] = 1
    /*Avoid auto-wake up*/
    rPciePfX4.pciePfX4Gen3RelatedOff.b.GEN3_ZRXDC_NONCOMPL = 0;                 //1000_0890[0] = 0

    if (HalClock_GetR8Cluster0Clock() == FPGA_R8_CLUSTER0_FREQ_MHZ)
    {
        // WA for Vail_B0_0422 Bitfile
        rPciePfX4.pciePfX4Gen2CtrlOff.all = rPciePfX4.pciePfX4Gen2CtrlOff.all | BIT(13);
    }

    //link width (Note: Code below is a temporarily setting, will update it in the future)
    if (pciePortType == cPcieDualPort)
    {
        rPciePfX4.pciePfX4LinkCapabilities.b.PCIE_CAP_MAX_LINK_WIDTH = PCIE_LANE_WIDTHX2; //limit Pcie Lane width to 2
        rPciePfX4.pciePfX4PortLinkCtrlOff.b.LINK_CAPABLE = 3;                             //Sets the number of lanes to 2
        rPciePfX4.pciePfX4Gen2CtrlOff.b.NUM_OF_LANES = 1;
    }

    //link speed (Note: Code below is a temporarily setting, will update it in the future)
    //rPciePfX4.pciePfX4LinkControl2LinkStatus2.b.PCIE_CAP_TARGET_LINK_SPEED = PCIE_GEN; // limit Pcie Speed to Gen1
    //rPciePfX4.pciePfX4LinkCapabilities.b.PCIE_CAP_MAX_LINK_SPEED = 1;

    rPciePfX4.pciePfX4Gen3RelatedOff.all = 0x2400;
    rPciePfX4.pciePfX4Gen3EqControlOff.all = 0x10020;

    //Program Gen4 setting for DIR mode
    rPciePfX4.pciePfX4Gen3RelatedOff.all = 0x01002400; //send Tx preset
    rPciePfX4.pciePfX4Gen3EqControlOff.all = 0x2020;
    rPciePfX4.pciePfX4Pl16gCapOff20h.all = 0x50505050; //P5 for initial preset

    //Program Gen5 setting for DIR mode //TODO::
    rPciePfX4.pciePfX4Gen3RelatedOff.all = 0x02002400;
    rPciePfX4.pciePfX4Gen3EqControlOff.all = 0x22020; //P5 & P9
    //Note: change from 5.0
    rPciePfX4.pciePfX4Pl32gCapOff20h.all = 0x90909090; //P9 for initial preset

    rPciePfX4.pciePfX4Gen3RelatedOff.all = 0x2400; //Note: change from 5.0

    /* EQ_BYPASS_HIGHEST_RATE_SUPPORT is disabled
     * */
    rPciePfX4.pciePfX4Pl32gControl.b.NO_EQ_NEEDED_DISABLE = 1U;
    rPciePfX4.pciePfX4Pl32gControl.b.EQ_BYPASS_HIGHEST_RATE_DISABLE = 1;

    /*Turn off Application transfer pending enable for ASPM
     * SSDD-7360
     * app_xfer_pending = EP_ASSIST+0x4[12] & (EP_ASSIST+0x4[11] | NVMe_xfer_pending)
     */
    rPcieAssistX4.pcieX4AssistPcieCoreGlobal1.b.APP_XFER_PENDING_EN = 0;        //1008_0004[12] = 0

    //Lane margining

    rPciePfX4.pciePfX4Gen4LaneMargining1Off.all = 0x205f3220; //Gen4
    REG32_WRITE(x4RegBaseAddr + 0xB88, 0x0d3f3220); //Gen5

    //lane margining software ready
    rPcieAssistX4.pcieX4AssistMiscellaneousStatus2.b.APP_MARGINING_SOFTWARE_READY = 1U;

    //Disable L0s - ASPM capability register
    //rPciePfX4.pciePfX4LinkCapabilities.b.PCIE_CAP_ACTIVE_STATE_LINK_PM_SUPPORT = 0; //disable L0S
    //rPciePfX4.lnkCapabili.b.PCIE_CAP_ACTIVE_STATE_LINK_PM_SUPPORT = 1; //disable L1

    rPcieAssistX4.pcieX4AssistPcieCoreReferenceClockRx.b.REFCLK_RX_EN           =1U;

    //rPcieAssistX4.pcieX4AssistPcieCoreReferenceClockRx.b.REFCLK_RX_PU_SEL     =1; //RX_PU_SEL //TODO: Check
    rPcieAssistX4.pcieX4AssistPcieCoreReferenceClockRx.b.REFCLK_RX_PU           =1U; //RX_PU

    rClockAndPll.pcieResetControl.b.PHY_OFFSET_EN_ENABLE                        =1U; //PHY OFFSET_EN

    //Set AMBA_ERROR_RESPONSE_GLOBAL to 1 to avoid PCIe sending all FF data to Nvme
    rPciePfX4.pciePfX4AmbaErrorResponseDefaultOff.b.AMBA_ERROR_RESPONSE_GLOBAL = 1U;
    rPcieAssistX4.pcieX4AssistPcieCoreGlobal3.b.AXI_REMAP_TRG_SEL = 1U;  // Enable Pcie hot reset early detection

    //disable L1.0 CLKPM
    rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.APP_CLK_PM_EN = 0;

    /* Enable application ready to enter L23 */
    rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.APP_READY_ENTR_L23 = 1U;

    //Note: change in 7.0
    //skip VPD capability
    //rPciePfX4.pciePfX4PciMsixCapIdNextCtrl.b.PCI_MSIX_CAP_NEXT_OFFSET = 0x0;

    //Skip DPA and LNR capabilities
    //rPciePfX4.pciePfX4LtrCapHdr.b.NEXT_OFFSET = 0x314;

    //Change MOD_TS support
    rPciePfX4.pciePfX4Pl32gCapability.b.MOD_TS_PCIE_SUPPORT = 1U;

    SetupPcieP0StatusCommandReg(phyicalFunctionCount);

    SetupPcieP0Bar(phyicalFunctionCount, nvmeDstrd);
}

//-----------------------------------------------------------------------------
/**
    @brief Initialize Pcie Port 1 Link miscellaneous setting
           This function is called in HalPcie_LinkMiscInit

    @param[in]  nvmeDstrd             Doorbell Stride size. This API will change the configuration of MSIx tables and PBA tables based on nvmeDstrd, \n
                                      please make sure the configuration of doorbell stride of NVMe CAP and iATU address match the change.           \n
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

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void PcieP1MiscInit(NvmeDoorBellStrideSize_t nvmeDstrd)
{
    uint32_t x2RegBaseAddr = (uint32_t)(&rPciePfX2);

    /*Disable RAS_ERROR_MODE_EN bit*/ // Serviceability data path protection (RAS)
    rPciePfX2.pciePfX2RasdpErrorModeEnOff.all = 0x00000000;                     //1200_043C = 0
    /*Disable RADMx clock gate*/      // Receive Application-Dependend Module (RADM)
    rPciePfX2.pciePfX2ClockGatingCtrlOff.b.RADM_CLK_GATING_EN = 0;              //1200_088C[0] = 0
    /*Disable ECC for AXI data path*/ // Outboound & Inbound
    rPciePfX2.pciePfX2RasdpErrorProtCtrlOff.all = 0x00060006;                   //1200_03B4 = 0x00060006
    /*ACLK_FREQ*/
    rPciePfX2.pciePfX2AckFAspmCtrlOff.b.ACK_FREQ = 1;                           //1200_070C[0] = 1
    /*Disable direct speed change*/   //clear
    rPciePfX2.pciePfX2Gen2CtrlOff.b.DIRECT_SPEED_CHANGE = 0;                    //1200_080C[17] = 0

    /*Pre-detrmined Gen 2 number of lanes*/ // 1-lane
    rPciePfX2.pciePfX2Gen2CtrlOff.b.NUM_OF_LANES = 1;                           //1200_080C[12:8] = 1
    /*Avoid auto-wake up*/
    rPciePfX2.pciePfX2Gen3RelatedOff.b.GEN3_ZRXDC_NONCOMPL = 0;                 //1200_0890[0] = 0

    // Default link width (Note: Code below is a temporarily setting, will update it in the future)
    rPciePfX2.pciePfX2LinkCapabilities.b.PCIE_CAP_MAX_LINK_WIDTH = PCIE_LANE_WIDTHX2; //limit Pcie Lane width to 2
    rPciePfX2.pciePfX2PortLinkCtrlOff.b.LINK_CAPABLE = 3;                             //Sets the number of lanes to 2

    //link speed (Note: Code below is a temporarily setting, will update it in the future)
    rPciePfX2.pciePfX2LinkControl2LinkStatus2.b.PCIE_CAP_TARGET_LINK_SPEED = 1; // limit Pcie Speed to Gen1
    //rPciePfX2.pciePfX2LinkCapabilities.b.PCIE_CAP_MAX_LINK_SPEED = 1;

    //Program Gen3 setting for DIR mode
    rPciePfX2.pciePfX2Gen3RelatedOff.all = 0x2400;
    rPciePfX2.pciePfX2Gen3EqControlOff.all = 0x10020;

    //Program Gen4 setting for DIR mode
    rPciePfX2.pciePfX2Gen3RelatedOff.all = 0x01002400; //send Tx preset
    rPciePfX2.pciePfX2Gen3EqControlOff.all = 0x2020;
    rPciePfX2.pciePfX2Pl16gCapOff20h.all = 0x50505050; //P5 for initial prese

    //Program Gen5 setting for DIR mode //TODO::
    rPciePfX2.pciePfX2Gen3RelatedOff.all = 0x02002400; //Note: change from 5.0
    rPciePfX2.pciePfX2Gen3EqControlOff.all = 0x22020; //P5 & P9
    //Note: change from 5.0
    rPciePfX2.pciePfX2Pl32gCapOff20h.all = 0x90909090; //P9 for initial preset

    rPciePfX2.pciePfX2Gen3RelatedOff.all = 0x002400; //Note: change from 5.0

    /* EQ_BYPASS_HIGHEST_RATE_SUPPORT is disabled
     *
     */
    rPciePfX2.pciePfX2Pl32gControl.b.NO_EQ_NEEDED_DISABLE = 1U;
    rPciePfX2.pciePfX2Pl32gControl.b.EQ_BYPASS_HIGHEST_RATE_DISABLE = 1U;

    /*
     * Turn off Application transfer pending enable for ASPM
     * SSDD-7360
     * app_xfer_pending = EP_ASSIST+0x4[12] & (EP_ASSIST+0x4[11] | NVMe_xfer_pending)
     */
    rPcieAssistX2.pcieX2AssistPcieCoreGlobal1.b.APP_XFER_PENDING_EN = 0;            //1208_0004[12] = 0

    //Lane margining
    rPciePfX2.pciePfX2Gen4LaneMargining1Off.all = 0x205f3220; //Gen4
    REG32_WRITE(x2RegBaseAddr + 0xB88, 0x0d3f3220); //Gen5
    //lane margining software ready
    rPcieAssistX2.pcieX2AssistMiscellaneousStatus2.b.APP_MARGINING_SOFTWARE_READY = 1U;

    //Disable L0s - Active State Power Management (ASPM) capability register
    //rPciePfX2.pciePfX2LinkCapabilities.b.PCIE_CAP_ACTIVE_STATE_LINK_PM_SUPPORT = 0; //disable L0S
    //rPciePfX2.lnkCapabili.b.PCIE_CAP_ACTIVE_STATE_LINK_PM_SUPPORT = 1; //disable L1

    rPcieAssistX2.pcieX2AssistPcieCoreReferenceClockRx.b.REFCLK_RX_EN           =1U;

    //rPcieAssistX2.pcieX2AssistPcieCoreReferenceClockRx.b.REFCLK_RX_PU_SEL       =1; //RX_PU_SEL //TODO: Check
    rPcieAssistX2.pcieX2AssistPcieCoreReferenceClockRx.b.REFCLK_RX_PU           =1U; //RX_PU

    rClockAndPll.pcieResetControl.b.PHY_OFFSET_EN_ENABLE                =1U; //PHY OFFSET_EN

    //disable L1.0 CLKPM
    rPcieAssistX2.pcieX2AssistPcieCoreGlobal0.b.APP_CLK_PM_EN = 0;

    /* Enable application ready to enter L23 */
    rPcieAssistX2.pcieX2AssistPcieCoreGlobal0.b.APP_READY_ENTR_L23 = 1U;

    //Note: change in 7.0
    //skip VPD capability
    //rPciePfX2.pciePfX2PciMsixCapIdNextCtrl.b.PCI_MSIX_CAP_NEXT_OFFSET = 0x0;

    //Skip DPA and LNR capabilities
    //rPciePfX2.pciePfX2LtrCapHdr.b.NEXT_OFFSET = 0x314;

    //Change MOD_TS support
    rPciePfX2.pciePfX2Pl32gCapability.b.MOD_TS_PCIE_SUPPORT = 1U;

    //Set AMBA_ERROR_RESPONSE_GLOBAL to 1 to avoid PCIe sending all FF data to Nvme
    rPciePfX2.pciePfX2AmbaErrorResponseDefaultOff.b.AMBA_ERROR_RESPONSE_GLOBAL = 1;

    SetupPcieP1Bar(nvmeDstrd);
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie Vendor ID and Devide ID for a given PF id
           If firmware want to setup Vendor ID and Device ID, call this function
           to setup Vendor ID and Device ID
    @param[in]  portId                Pcie Port index
    @param[in]  funcId                PF ID
    @param[in]  vendorId              vendorId
    @param[in]  deviceId              deviceId

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_SetVendorIdAndDeviceId(PciePort_t portId, uint32_t funcId, uint16_t vendorID, uint16_t deviceID)
{
    // Device property
    DeviceProperty_t* pDeviceproperty;
    uint16_t pci_SSID = 0xFFFF, pci_SSVID = 0xFFFF;

    if (HalCpu_GetClusterId() == cCluster2)
    {
        pDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR;
    }
    else
    {
        pDeviceproperty = (DeviceProperty_t*) HW_DDR_R8DP_ADDR;
    }
    if (vendorID != 0xFFFF)
    {
        //deviceID  = pDeviceproperty->productInfo.massStoragePcieDeviceID.pcieDeviceID;
        //vendorID  = pDeviceproperty->productInfo.massStoragePcieVendorID.pcieVendorID;
        //pci_SSID  = pDeviceproperty->productInfo.massStoragePcieSubsystemID.pcieSubsystemID;
        //pci_SSVID = pDeviceproperty->productInfo.massStoragePcieSubsystemVendorID.pcieSubsystemVendorID;

        deviceID  = PCI_DEVICE_ID;
        vendorID  = PCI_VENDOR_ID;
        pci_SSID  = PCI_DEVICE_ID; // ?
        pci_SSVID = PCI_SUBSYS_VENDOR_ID;
    }

    if (portId == cPciePort0)
    {
        rPcieAssistX4.functionSelection.b.FUNC_NUM = funcId;
        rPciePfX4.pciePfX4MiscControl1Off.b.DBI_RO_WR_EN = 1U;
        rPciePfX4.pciePfX4DeviceIdVendorId.b.PCI_TYPE0_VENDOR_ID = vendorID;
        rPciePfX4.pciePfX4DeviceIdVendorId.b.PCI_TYPE0_DEVICE_ID = deviceID;
        rPciePfX4.pciePfX4SubsystemIdSubsystemVendorId.b.SUBSYS_VENDOR_ID = pci_SSVID;
        rPciePfX4.pciePfX4SubsystemIdSubsystemVendorId.b.SUBSYS_DEV_ID    = pci_SSID;
        rPciePfX4.pciePfX4MiscControl1Off.b.DBI_RO_WR_EN = 0;
        rPcieAssistX4.functionSelection.b.FUNC_NUM = 0; /// set back to 0
    }
    else
    {
        rPciePfX2.pciePfX2MiscControl1Off.b.DBI_RO_WR_EN = 1U;
        rPciePfX2.pciePfX2DeviceIdVendorId.b.PCI_TYPE0_VENDOR_ID = vendorID;
        rPciePfX2.pciePfX2DeviceIdVendorId.b.PCI_TYPE0_DEVICE_ID = deviceID;
        rPciePfX2.pciePfX2SubsystemIdSubsystemVendorId.b.SUBSYS_VENDOR_ID = pci_SSVID;
        rPciePfX2.pciePfX2SubsystemIdSubsystemVendorId.b.SUBSYS_DEV_ID    = pci_SSID;
        rPciePfX2.pciePfX2MiscControl1Off.b.DBI_RO_WR_EN = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie all PF Vendor ID and Devide ID
           If firmware want to setup all PF Vendor ID and Device ID, call this function
           to setup Vendor ID and Device ID
    @param[in]  portId                Pcie Port index
    @param[in]  phyicalFunctionCount  physical function count
    @param[in]  vendorId              vendorId
    @param[in]  deviceId              deviceId

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_SetVendorIdAndDeviceIdAll(PciePort_t portId, uint32_t phyicalFunctionCount, uint16_t vendorId, uint16_t deviceId)
{
    int funcId = 0;

    if (portId == cPciePort0)
    {
        for (funcId = 0; funcId < phyicalFunctionCount; funcId++)
        {
            HalPcie_SetVendorIdAndDeviceId(portId, funcId, vendorId, deviceId);
        }
        for (funcId = phyicalFunctionCount; funcId < NUMBER_OF_HW_PCIE_PF; funcId++)
        {
            HalPcie_SetVendorIdAndDeviceId(portId, funcId, 0xFFFF, 0xFFFF);
        }

    }
    else
    {
        HalPcie_SetVendorIdAndDeviceId(portId, funcId, vendorId, deviceId);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Count the number of valid PF

    @param[in]  none

    @return     The number of valid PF
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_GetNumOfPciePf(void)
{
    return GetNumOfPciePf();
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie Port 0 Status Command Register PCI_TYPE0_PARITY_ERR_EN bit for a specific PF

    @param[in]  funcId      physical function id
    @param[id]  enable      1: enable, 0: disable

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_SetStatusCommandRegParityErrEn(uint32_t funcId, uint32_t enable)
{
    rPcieAssistX4.functionSelection.b.FUNC_NUM = funcId;
    rPciePfX4.pciePfX4StatusCommand.b.PCI_TYPE0_PARITY_ERR_EN = enable;
    rPcieAssistX4.functionSelection.all = 0;///change back to PF0
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie Port 0 Status Command Register PCI_TYPE0_PARITY_ERR_EN bit for all PF

    @param[in]  phyicalFunctionCount  physical function count

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void SetupPcieP0StatusCommandReg(uint32_t phyicalFunctionCount)
{
    int funcId;
    for (funcId = 0; funcId < phyicalFunctionCount; funcId++)
    {
        HalPcie_SetStatusCommandRegParityErrEn(funcId, DISABLE);  // reset_0503
    }

    for (funcId = phyicalFunctionCount; funcId < NUMBER_OF_HW_PCIE_PF; funcId++)
    {
        HalPcie_SetStatusCommandRegParityErrEn(funcId, DISABLE);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie Port 0 Bar from Bar 0 to Bar5
           This function is called in PcieP0OneTimeInit

    @param[in]  phyicalFunctionCount  Pcie phyical function count
    @param[in]  nvmeDstrd             Doorbell Stride size. This API will change the configuration of MSIx tables and PBA tables based on nvmeDstrd, \n
                                      please make sure the configuration of doorbell stride of NVMe CAP and iATU address match the change.           \n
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

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void SetupPcieP0Bar(uint32_t phyicalFunctionCount, NvmeDoorBellStrideSize_t nvmeDstrd)
{
     PciePortType_t pciePortType = HalApb_GetGpioLatchInputValue(cPin7);
     uint32_t i, funcId;
     PcieMsixTableOffsetIndex_t msixTableOffsetType = (nvmeDstrd > cNvmeDoorBellStride4Byte) ? cMsixTableOffsetFor16MRegion : cMsixTableOffsetFor64KRegion;


     for (i = 0; i < phyicalFunctionCount ; i++)
     {
        rPcieAssistX4.functionSelection.b.FUNC_NUM = i;
        rPciePfMaskX4.pciePfMaskX4Bar0Mask[0].all = cPcieMsixTableOffsetLsit[msixTableOffsetType].pcieBarSize - 1;
        rPciePfMaskX4.pciePfMaskX4Bar0Mask[1].all = 0;
        rPciePfMaskX4.pciePfMaskX4Bar0Mask[2].all = 0;
        rPciePfMaskX4.pciePfMaskX4Bar0Mask[3].all = 0;
        rPciePfMaskX4.pciePfMaskX4Bar0Mask[4].all = 0;
        rPciePfMaskX4.pciePfMaskX4Bar0Mask[5].all = 0;
        rPciePfMaskX4.pciePfMaskX4ExpRomBarMask.all = 0;

        // PCI Configuration Space
        // PCI-Compatible Configuration

        rPciePfX4.pciePfX4ClassCodeRevisionId.b.REVISION_ID = 0x01;  // reset_0503

        if (pciePortType == cPcieSinglePort)
        {
            rPciePfX4.pciePfX4PciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = (NUMBER_OF_HW_IV / phyicalFunctionCount) - 1;
        }
        else
        {
            rPciePfX4.pciePfX4PciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = (NUMBER_OF_HW_IV / NUMBER_OF_HW_PCIE_PORT) - 1;
        }

        rPciePfX4.pciePfX4MsixTableOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].msixTableOffset;
        rPciePfX4.pciePfX4MsixTableOffset.b.PCI_MSIX_BIR = 0;
        rPciePfX4.pciePfX4MsixPbaOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].pbaOffset;
        rPciePfX4.pciePfX4MsixPbaOffset.b.PCI_MSIX_PBA_BIR = 0;

        rPciePfX4.pciePfX4BistHeaderTypeLatencyCacheLineSize.b.MULTI_FUNC = ((phyicalFunctionCount > 1)? 1 : 0);
        if (pciePortType == cPcieSinglePort)
        {
            rPciePfMaskX4.pciePfMaskX4ShadowPciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = (NUMBER_OF_HW_IV / phyicalFunctionCount) - 1;
        }
        else
        {
            rPciePfMaskX4.pciePfMaskX4ShadowPciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = (NUMBER_OF_HW_IV / NUMBER_OF_HW_PCIE_PORT) - 1;
        }
        rPciePfMaskX4.pciePfMaskX4ShadowMsixTableOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].msixTableOffset;
        rPciePfMaskX4.pciePfMaskX4ShadowMsixTableOffset.b.PCI_MSIX_BIR = 0;
        rPciePfMaskX4.pciePfMaskX4ShadowMsixPbaOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].pbaOffset;
        rPciePfMaskX4.pciePfMaskX4ShadowMsixPbaOffset.b.PCI_MSIX_PBA_BIR = 0;

        rPciePfX4.pciePfX4MiscControl1Off.b.DEFAULT_TARGET = 0;
     }

     for (funcId = phyicalFunctionCount; funcId < NUMBER_OF_HW_PCIE_PF; funcId++) //disable classID for PF1-PF2
     {
         rPcieAssistX4.functionSelection.b.FUNC_NUM = funcId;
         rPciePfX4.pciePfX4DeviceIdVendorId.all = 0xFFFFFFFF;
         rPciePfX4.pciePfX4ClassCodeRevisionId.all = 0xFFFFFFFF;
		 
         #if SUPPORT_PCIE_SIG  //PCIe Sig Gen5 Workaround
         rPciePfX4.pciePfX4LinkCapabilities2.all  = 0;
         rPciePfX4.pciePfX4LinkCapabilities.all   = 0;
         rPciePfX4.pciePfX4CapIdNxtPtr.all        = 0;
         #endif
		 
         rPciePfX4.pciePfX4PciCapPtr.all = 0;
         rPciePfMaskX4.pciePfMaskX4Bar0Mask[0].all = 0;
         rPciePfMaskX4.pciePfMaskX4Bar0Mask[1].all = 0;
         rPciePfMaskX4.pciePfMaskX4Bar0Mask[2].all = 0;
         rPciePfMaskX4.pciePfMaskX4Bar0Mask[3].all = 0;
         rPciePfMaskX4.pciePfMaskX4Bar0Mask[4].all = 0;
         rPciePfMaskX4.pciePfMaskX4Bar0Mask[5].all = 0;
         rPciePfMaskX4.pciePfMaskX4ExpRomBarMask.all = 0;
     }

     rPcieAssistX4.functionSelection.all = 0;//change back to PF0
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie Port 1 Bar from Bar 0 to Bar5
           This function is called in PcieP1OneTimeInit

    @param[in]  nvmeDstrd             Doorbell Stride size. This API will change the configuration of MSIx tables and PBA tables based on nvmeDstrd, \n
                                      please make sure the configuration of doorbell stride of NVMe CAP and iATU address match the change.           \n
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

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void SetupPcieP1Bar(NvmeDoorBellStrideSize_t nvmeDstrd)
{
    PcieMsixTableOffsetIndex_t msixTableOffsetType = (nvmeDstrd > 0)? cMsixTableOffsetFor64KRegion : cMsixTableOffsetFor16MRegion;

    rPciePfMaskX2.pciePfMaskX2Bar0Mask[0].all = 0xffff;
    rPciePfMaskX2.pciePfMaskX2Bar0Mask[1].all = 0;
    rPciePfMaskX2.pciePfMaskX2Bar0Mask[2].all = 0;
    rPciePfMaskX2.pciePfMaskX2Bar0Mask[3].all = 0;
    rPciePfMaskX2.pciePfMaskX2Bar0Mask[4].all = 0;
    rPciePfMaskX2.pciePfMaskX2Bar0Mask[5].all = 0;
    rPciePfMaskX2.pciePfMaskX2ExpRomBarMask.all = 0;

    rPciePfX2.pciePfX2PciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = (NUMBER_OF_HW_IV / NUMBER_OF_HW_PCIE_PORT) - 1;
    rPciePfX2.pciePfX2MsixTableOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].msixTableOffset;
    rPciePfX2.pciePfX2MsixPbaOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].pbaOffset;
    //rPciePfX2.pciePfX2BistHeaderTypeLatencyCacheLineSize.b.MULTI_FUNC = 0;
    rPciePfX2.pciePfX2BistHeaderTypeLatencyCacheLineSize.all = 0;

    rPciePfMaskX2.pciePfMaskX2ShadowPciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = (NUMBER_OF_HW_IV / NUMBER_OF_HW_PCIE_PORT) - 1;

    rPciePfMaskX2.pciePfMaskX2ShadowMsixTableOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].msixTableOffset;
    rPciePfMaskX2.pciePfMaskX2ShadowMsixPbaOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].pbaOffset;

    rPciePfX2.pciePfX2MiscControl1Off.b.DEFAULT_TARGET = 0; // Drops all incoming I/O or MEM requests

    // Disable classID
    //rPciePfX2.pciePfX2DeviceIdVendorId.all = 0xFFFFFFFF;
    //rPciePfX2.pciePfX2ClassCodeRevisionId.all = 0xFFFFFFFF;
}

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
    if (portId == cPciePort0)
    {
        // Device Capabilities
        // Broadcast to host Acceptable Latency for Transition from L1 to L0.
        //rPciePfX4.pciePfX4DeviceCapabilities.b.PCIE_CAP_EP_L1_ACCPT_LATENCY = 7;

        // // set up payload size
        //rPciePfX4.pciePfX4DeviceCapabilities.b.PCIE_CAP_MAX_PAYLOAD_SIZE = 2;   // 512B
    }
    else //(portId == cPciePort1)
    {
        // set up payload size
        //rPciePfX2.pciePfX2DeviceCapabilities.b.PCIE_CAP_MAX_PAYLOAD_SIZE = 2;   // 512B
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
    if (portId == cPciePort0)
    {
        // // Broadcast to host Clock Power Management capability
        // rPciePf.lnkCapabili.b.PCIE_CAP_CLOCK_POWER_MAN = pxCapAttr.clkPowerManagement;     //Clock Power Management support
        // // Broadcast to host L1 capability
        // rPciePf.lnkCapabili.b.PCIE_CAP_ACTIVE_STATE_LINK_PM_SUPPORT = pxCapAttr.aspmSupport;   // ASPM L1 support
        // // Broadcast to host Latency from L0S to L0.
        // rPciePf.lnkCapabili.b.PCIE_CAP_L0S_EXIT_LATENCY = 7;     ///< More than 4us
        // // Broadcast to host Exit Latency From L1.
        // rPciePf.lnkCapabili.b.PCIE_CAP_L1_EXIT_LATENCY = 6;      ///< 32us - 64us

        SetupPcieSpeed(pxCapAttr.speed, cPciePort0);
        SetupPcieWidth(pxCapAttr.width, cPciePort0);
        SetupPcieExitLatency();
        SetupPcieThq();
    }
    else //(portId == cPciePort1)
    {
        SetupPcieSpeed(pxCapAttr.speed, cPciePort1);
        SetupPcieWidth(pxCapAttr.width, cPciePort1);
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
    if (portId == cPciePort0)
    {
        // Device Capabilities 2
        // Set Latency Tolerance Reporting Mechanism Supported.
        // rPciePf.deviceCapabili2.b.PCIE_CAP_LTR_SUPP = (ltrSupport == true) ? 1 : 0;
    }
    else //(portId == cPciePort1)
    {
        //rPciePfX2.pciePfX24DeviceCapabilities2.b.PCIE_CAP_LTR_SUPP = (ltrSupport == true) ? 1 : 0;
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
    // Device Control 2 And Status 2
    // Disable Latency Tolerance Reporting. It shall be set by RC.

    if (portId == cPciePort0)
    {
        //rPciePfX4.pciePfX4DeviceControl2DeviceStatus2.b.PCIE_CAP_LTR_EN = 0;
    }
    else //(portId == cPciePort1)
    {
        //rPciePfX2.pciePfX2DeviceControl2DeviceStatus2.b.PCIE_CAP_LTR_EN = 0;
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
    if (portId == cPciePort0)
    {
        rPciePfX4.pciePfX4LinkCapabilities.b.PCIE_CAP_MAX_LINK_SPEED = speed;
        rPciePfX4.pciePfX4LinkControl2LinkStatus2.b.PCIE_CAP_TARGET_LINK_SPEED = speed;
    }
    else //(portId == cPciePort1)
    {
        rPciePfX2.pciePfX2LinkCapabilities.b.PCIE_CAP_MAX_LINK_SPEED = speed;
        rPciePfX2.pciePfX2LinkControl2LinkStatus2.b.PCIE_CAP_TARGET_LINK_SPEED = speed;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie Thq
           This function is call in SetupPxlCap

    @param[in]  portId    Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
static void SetupPcieThq(void)
{
   uint32_t i;

   for (i = 0; i < NUMBER_OF_HW_PCIE_PF ; i++)
   {
       rPcieAssistX4.functionSelection.b.FUNC_NUM = i;

       if (i > 0)
       {
          rPciePfX4.pciePfX4TphExtCapHdr.b.TPH_REQ_NEXT_PTR = 0x314;
       }

    }
    rPcieAssistX4.functionSelection.all = 0;//change back to PF0
}
//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie L0 and L1 exit latency
           This function is call in SetupPxlCap

    @param[in]  portId    Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
static void SetupPcieExitLatency(void)
{
   uint32_t i;

   for (i = 0; i < NUMBER_OF_HW_PCIE_PF ; i++)
   {
       rPcieAssistX4.functionSelection.b.FUNC_NUM = i;
       //Note: change in 7.0
       //make L0s and L1 exit latency same for all PFs
       rPciePfMaskX4.pciePfMaskX4ShadowLinkCapabilities.b.SHADOW_PCIE_CAP_L0S_EXIT_LATENCY = 6U;
       rPciePfMaskX4.pciePfMaskX4ShadowLinkCapabilities.b.SHADOW_PCIE_CAP_L1_EXIT_LATENCY = 6U;

    }
    rPcieAssistX4.functionSelection.all = 0;//change back to PF0
}
//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie width configuration
           This function is call in SetupPxlCap, the amount lane of port 0 and port 1 should not more than 4.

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
    switch (width)
    {
        case cPcieLaneX1:
            if (portId == cPciePort0)
            {
                //rPciePfX4.pciePfX4LinkCapabilities.b.PCIE_CAP_MAX_LINK_WIDTH = PCIE_LANE_WIDTHX1; //limit Pcie Lane width to 1
                //rPciePfX4.pciePfX4PortLinkCtrlOff.b.LINK_CAPABLE = 1;                             //Sets the number of lanes to 1
                //rPciePfX4.pciePfX4Gen2CtrlOff.b.NUM_OF_LANES = 1;
            }
            else //(portId == cPciePort1)
            {
                //rPciePfX2.pciePfX2LinkCapabilities.b.PCIE_CAP_MAX_LINK_WIDTH = PCIE_LANE_WIDTHX1; //limit Pcie Lane width to 1
                //rPciePfX2.pciePfX2PortLinkCtrlOff.b.LINK_CAPABLE = 1;                             //Sets the number of lanes to 1
                //rPciePfX2.pciePfX2Gen2CtrlOff.b.NUM_OF_LANES = 1;
            }
            break;

        case cPcieLaneX2:
            if (portId == cPciePort0)
            {
                //rPciePfX4.pciePfX4LinkCapabilities.b.PCIE_CAP_MAX_LINK_WIDTH = PCIE_LANE_WIDTHX2; //limit Pcie Lane width to 2
                //rPciePfX4.pciePfX4PortLinkCtrlOff.b.LINK_CAPABLE = 3;                             //Sets the number of lanes to 2
                //rPciePfX4.pciePfX4Gen2CtrlOff.b.NUM_OF_LANES = 2;
            }
            else //(portId == cPciePort1)
            {
                //rPciePfX2.pciePfX2LinkCapabilities.b.PCIE_CAP_MAX_LINK_WIDTH = PCIE_LANE_WIDTHX2; //limit Pcie Lane width to 2
                //rPciePfX2.pciePfX2PortLinkCtrlOff.b.LINK_CAPABLE = 3;                             //Sets the number of lanes to 2
                //rPciePfX2.pciePfX2Gen2CtrlOff.b.NUM_OF_LANES = 2;
            }
            break;

        case cPcieLaneX4:
            if (portId == cPciePort0)
            {
                //rPciePfX4.pciePfX4Gen2CtrlOff.b.AUTO_LANE_FLIP_CTRL_EN = 0; //add as this can save a specific pc though maybe not all
                //rPciePfX4.pciePfX4LinkCapabilities.b.PCIE_CAP_MAX_LINK_WIDTH = PCIE_LANE_WIDTHX4; //limit Pcie Lane width to 4
                //rPciePfX4.pciePfX4PortLinkCtrlOff.b.LINK_CAPABLE = 7;                             //Sets the number of lanes to 4
                //rPciePfX4.pciePfX4Gen2CtrlOff.b.NUM_OF_LANES = 4;
            }
            else //(portId == cPciePort1)
            {
                //rPciePfX2.pciePfX2LinkCapabilities.b.PCIE_CAP_MAX_LINK_WIDTH = PCIE_LANE_WIDTHX4; //limit Pcie Lane width to 4
                //rPciePfX2.pciePfX2PortLinkCtrlOff.b.LINK_CAPABLE = 7;                            //Sets the number of lanes to 4
                //rPciePfX2.pciePfX2Gen2CtrlOff.b.NUM_OF_LANES = 4;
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

    @param[in]  functionNumber        initial vfs
    @param[in]  totalVfs              total number of vfs
    @param[in]  functionQueueNumber   The number of function queue decide the MSIX table Size
    @param[in]  nvmeDstrd             Doorbell Stride size. This API will change the configuration of MSIx tables, PBA tables and iATU address based on nvmeDstrd, \n
                                      please make sure the configuration of doorbell stride of NVMe CAP match the change.                                          \n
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

    @return     none
**/
//-----------------------------------------------------------------------------
static void SetupPcieP0SriovCap(uint32_t functionNumber, uint32_t totalVfs, uint32_t functionQueueNumber, NvmeDoorBellStrideSize_t nvmeDstrd)
{
    PciePortType_t pciePortType = HalApb_GetGpioLatchInputValue(cPin7);
    PcieMsixTableOffsetIndex_t msixTableOffsetType = (nvmeDstrd > cNvmeDoorBellStride4Byte) ? cMsixTableOffsetFor16MRegion : cMsixTableOffsetFor64KRegion;
    //Change iATU settings
    rPcieAssistX4.functionSelection.all = 0;
    rPcieAssistX4.iatuRegionSelection.all = 0;  //Select iATU region 0 for VF
    rPcieIatuX4.pcieIatuX4IatuRegionCtrl1OffInbound0.b.CTRL_1_FUNC_NUM = 0;
    rPcieIatuX4.pcieIatuX4IatuRegionCtrl1OffInbound0.b.TYPE = 0;

    // On B0, function index 0 assigned for PF0, function index 1 assigned for PF1(port1), function index 2 assigned for VF.
    if (pciePortType == cPcieSinglePort)
    {
        rPcieIatuX4.pcieIatuX4IatuLwrTargetAddrOffInbound0.all = NVME_CTRL_AHB_ADDRESS + cPcieMsixTableOffsetLsit[msixTableOffsetType].pcieBarSize;
    }
    else
    {
        rPcieIatuX4.pcieIatuX4IatuLwrTargetAddrOffInbound0.all = NVME_CTRL_AHB_ADDRESS + ((PCIE_PORT1_PF_FID + 1) * cPcieMsixTableOffsetLsit[msixTableOffsetType].pcieBarSize);
    }
    rPcieIatuX4.pcieIatuX4IatuUpperTargetAddrOffInbound0UpperTargetRw = 0;
    rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.BAR_NUM = 0;
    rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.VFBAR_MATCH_MODE_EN = 1;
    rPcieIatuX4.pcieIatuX4IatuRegionCtrl2OffInbound0.b.REGION_EN = 1;

    #if SSDD22260_MARVELL_WA
    for (uint32_t i = 0; i < functionNumber; i++)
    {
        rPcieAssistX4.functionSelection.b.FUNC_NUM = i;

        rPciePfX4.statusControl.b.SRIOV_VF_ENABLE = 0;
        rPciePfX4.statusControl.b.SRIOV_ARI_CAPABLE_HIER = 1;

        rPciePfMaskX4.shadowSriovVfOffsetPosition.b.SHADOW_SRIOV_VF_OFFSET = 0x40;
        rPciePfMaskX4.shadowSriovVfOffsetPosition.b.SHADOW_SRIOV_VF_STRIDE = 0x1;

        //rPciePfX4.statusControl.b.SRIOV_ARI_CAPABLE_HIER = 0;  //mark CV TD_1_56 issue

        rPciePfX4.sriovVfOffsetPosition.b.SRIOV_VF_OFFSET = 0x40;
        rPciePfX4.sriovVfOffsetPosition.b.SRIOV_VF_STRIDE = 0x1;
    }
    rPcieAssistX4.functionSelection.b.FUNC_NUM = 0;
    #else
    rPciePfX4.statusControl.b.SRIOV_VF_ENABLE = 0;

    // When host support ARI CAPABLE HIER
    rPciePfX4.statusControl.b.SRIOV_ARI_CAPABLE_HIER = 1;                                       // sriov, lack in sdk8.1
    rPciePfMaskX4.shadowSriovVfOffsetPosition.b.SHADOW_SRIOV_VF_OFFSET = NUMBER_OF_HW_PCIE_PF;  // sriov, 0x40 ok, <0x40 conflicts
    rPciePfMaskX4.shadowSriovVfOffsetPosition.b.SHADOW_SRIOV_VF_STRIDE = 0x1;

    // When host not support ARI CAPABLE HIER
    rPciePfX4.statusControl.b.SRIOV_ARI_CAPABLE_HIER = 0;                                       // sriov, lack in sdk8.1
    rPciePfX4.sriovVfOffsetPosition.b.SRIOV_VF_OFFSET = 0x100;
    rPciePfX4.sriovVfOffsetPosition.b.SRIOV_VF_STRIDE = 0x100;
    #endif

    rPciePfX4.totalVfsInitialVfs.b.SRIOV_TOTAL_VFS = totalVfs;
    rPciePfX4.totalVfsInitialVfs.b.SRIOV_INITIAL_VFS = functionNumber;
    rPciePfX4.sriovBar0[0].all = 0x4;
    rPciePfX4.sriovBar0[1].all = 0x0;
    rPciePfX4.sriovBar0[2].all = 0x0;
    rPciePfX4.sriovBar0[3].all = 0x0;
    rPciePfX4.sriovBar0[4].all = 0x0;
    rPciePfX4.sriovBar0[5].all = 0x0;

    rPciePfX4.vfDeviceId.b.SRIOV_VF_DEVICE_ID = PCI_DEVICE_ID;

    //Configure MSIX Table
    rPcieVfX4.vfPciMsixCapIdNextCtrl.b.PCI_MSIX_TABLE_SIZE = functionQueueNumber - 1;
    rPcieVfX4.vfMsixTableOffset.b.PCI_MSIX_BIR = 0;
    rPcieVfX4.vfMsixTableOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].msixTableOffset;
    rPcieVfX4.vfMsixPbaOffset.b.PCI_MSIX_PBA_BIR = 0;
    rPcieVfX4.vfMsixPbaOffset.all = cPcieMsixTableOffsetLsit[msixTableOffsetType].pbaOffset;

    rPciePfMaskX4.sriovBar0Mask[0].all = cPcieMsixTableOffsetLsit[msixTableOffsetType].pcieBarSize - 1;
    rPciePfMaskX4.sriovBar0Mask[1].all = 0;
    rPciePfMaskX4.sriovBar0Mask[2].all = 0;
    rPciePfMaskX4.sriovBar0Mask[3].all = 0;
    rPciePfMaskX4.sriovBar0Mask[4].all = 0;
    rPciePfMaskX4.sriovBar0Mask[5].all = 0;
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
        ltssmState = (uint8_t)rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.SMLH_LTSSM_STATE;
    }
    else //(portId == cPciePort1)
    {
        // return rPcieCore1.pcieCoreGlobal0.b.SMLH_LTSSM_STATE;
    }

    return ltssmState;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether SRIOV Cap link in the PCIe List

    @param[in]  none

    @return     bool      TRUE : SRIOV Cap link in the PCIe List
                          FALSE : SRIOV Cap does not link in the PCIe List
**/
//-----------------------------------------------------------------------------
static bool checkIfSriovLinkInPcieList(void)
{
    uint8_t* pPciePf = (uint8_t*)&rPciePfX4;
    PcieEnhancedCapHdr_t* pPcieCapPointer = REINTERPRET_CAST(PcieEnhancedCapHdr_t*, pPciePf);

    uint32_t pcieCapPointer = PCIE_EXTENDED_CAPABILITY_START_OFFSET;
    while(pcieCapPointer != PCIE_EXTENDED_CAPABILITY_END_OFFSET)
    {
        if(pPcieCapPointer->b.capId == PCIE_EXTENDED_CAP_ID_SRIOV)
        {
            return TRUE;
        }
        pPcieCapPointer = REINTERPRET_CAST(PcieEnhancedCapHdr_t*, pPciePf + pcieCapPointer);
        pcieCapPointer = pPcieCapPointer->b.capNextPtr;
    }

    return FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Count the number of valid PF

    @param[in]  none

    @return     The number of valid PF
**/
//-----------------------------------------------------------------------------
static uint32_t GetNumOfPciePf(void)
{
    uint32_t pcieMultiPfNum = 0;

    for (uint32_t funcId = 0; funcId < NUMBER_OF_HW_PCIE_PF; funcId++)
    {
        rPcieAssistX4.functionSelection.b.FUNC_NUM = funcId;
        if (rPciePfX4.pciePfX4DeviceIdVendorId.all != 0xFFFFFFFF)
        {
            pcieMultiPfNum++;
        }
    }

    return pcieMultiPfNum;
}

//-----------------------------------------------------------------------------
/**
    @brief Count the number of valid VF

    @param[in]  none

    @return     The number of valid VF
**/
//-----------------------------------------------------------------------------
static uint32_t GetNumOfPcieVf(void)
{
    bool isLinkup = checkIfSriovLinkInPcieList();
    if (TRUE == isLinkup)
    {
        return rPciePfX4.totalVfsInitialVfs.b.SRIOV_INITIAL_VFS;
    }
    else
    {
        return 0;
    }
}
