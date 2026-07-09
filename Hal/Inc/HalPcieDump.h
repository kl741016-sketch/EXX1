//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

//=============================================================================
//
//! @file HalPcieDump.h
//! @brief PCIe module middle layer APIs
//!
//=============================================================================
#include "SysTypes.h"
#include "NvmeGetLogPage.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define PCIE_DUMP_INVALID_BIT               (0xFF)

#define PCIE_EOM_VOLTAGE_MAP_STEP           (0x4)
#define PCIE_EOM_PHASE_MAP_STEP             (0x1)
#define PCIE_PHY_MAX_LANE_NUM               (4)
#define PCIE_MAX_LANES                      (PCIE_PHY_MAX_LANE_NUM)
#define PCIE_MAX_PRINTABLE_EYE_SIZE         (PCIE_EOM_LANE_DESC_MAX_Y_AXIS_SIZE * PCIE_EOM_LANE_DESC_MAX_X_AXIS_SIZE)
#define PCIE_EOM_LANE_DEXC_MIN_PHASE        (0)
#define PCIE_EOM_LANE_DEXC_MAX_PHASE        (0x3FF)
#define PCIE_EOM_LANE_DEXC_MIN_VOLTAGE      (0)
#define PCIE_EOM_LANE_DEXC_MAX_VOLTAGE      (0x3F)
#define PCIE_EOM_LANE_DESC_MAX_X_AXIS_SIZE  (((0x1FF / PCIE_EOM_PHASE_MAP_STEP) + 1) * 2)  ///< phase range (0x1FF,0x199,..0,-1,-2,..-0x200). >=0x200 is negative value in 10-bit 2's complement.
#define PCIE_EOM_LANE_DESC_MAX_Y_AXIS_SIZE  (((PCIE_EOM_LANE_DEXC_MAX_VOLTAGE / PCIE_EOM_VOLTAGE_MAP_STEP) * 2) + 1) ///< voltage edge (0,0x3f), height = bottow + top = 2 * (0x3F/step) + 1
#define PCIE_EOM_LANE_DESC_VENDOR_SIZE      (0)  ///< Not define Vendor Specific data
#define PCIE_EOM_LANE_DESC_PADDING_SIZE     (sizeof(uint32_t) - ((PCIE_EOM_LANE_DESC_MAX_X_AXIS_SIZE * PCIE_EOM_LANE_DESC_MAX_Y_AXIS_SIZE) % sizeof(uint32_t)))

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
typedef void (*PciePrintf_t)(Cstr_t fmtStr, ...);

/// @brief fct Module type
typedef enum
{
    cDumpPciePf       = BIT(0),             ///< Dump PCIe PF info
    cDumpPcieCore     = BIT(1),             ///< Dump PCIe Core info
    cDumpPciePhy      = BIT(2),             ///< Dump PCIe PHY info
    cDumpPcieIatu     = BIT(3),             ///< Dump PCIe IATU info
    cDumpPcieMask     = BIT(4),             ///< Dump PCIe Mask info
    cDumpPcieVf       = BIT(5),             ///< Dump PCIe Vf info
    cDumpPcieEom      = BIT(6)              ///< Dump Pcie Eom for all 4 lanes
} PcieDumpFlagType_t;


typedef enum
{
    Good_quality   = 0,
    Better_quality = 1,
    Best_quality   = 2,
    No_quality     = 3,
}PCieQuality_t;


/// @brief Action Field in Log Specific Parameter
typedef enum RxPhyEomAction_t
{
    cRxPhyEomActionRead                  = 0, ///< Read Log Data
    cRxPhyEomActionStartMeasureAndRead   = 1, ///< Start Measurement and Read Log Data
    cRxPhyEomActionAbortMeasureAndClear  = 2, ///< Abort Measurement and Clear Log
    cRxPhyEomActionResvd
} RxPhyEomAction_t;

/// @brief EOM In Progress (EOMIP)
typedef enum PcieRxPhyEomProgress_t
{
    cPcieRxPhyEomIPNoMeasure             = 0, ///< No measurement has been started since this log page was initialized.
    cPcieRxPhyEomIPMeasureInProgress     = 1, ///< A measurement is in progress.
    cPcieRxPhyEomIPMeasureCompleted      = 2, ///< A measurement has completed since this log page was initialized.
    cRxPhyEomIPResvd
} PcieRxPhyEomProgress_t;

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief EOM Lane Descriptor Header Structure
typedef struct PcieRxPhyEomLaneDescriptorHeader_t
{
    uint32_t RSVD0              : 8;  ///< DW0 bit[07:00] Reserved0
    uint32_t MS                 : 8;  ///< DW0 bit[15:08] Measurement Status
    uint32_t Lane               : 8;  ///< DW0 bit[23:16] The lane number associated with this measurement for this port.
    uint32_t Eye                : 8;  ///< DW0 bit[31:24] The eye number associated with this measurement for this lane.

    uint32_t Top                :16;  ///< DW1 bit[15:00] The absolute value of the number of rows from the center of the eye to the top edge of the eye.
    uint32_t Bottom             :16;  ///< DW1 bit[31:16] The absolute value of the number of rows from the center of the eye to the bottom edge of the eye.

    uint32_t Left               :16;  ///< DW2 bit[15:00] The absolute value of the number of columns from the center of the eye to the left edge of the eye.
    uint32_t Right              :16;  ///< DW2 bit[31:16] The absolute value of the number of columns from the center of the eye to the right edge of the eye.

    uint32_t NROWS              :16;  ///< DW3 bit[15:00] Number of Rows
    uint32_t NCLOS              :16;  ///< DW3 bit[31:16] Number of Columns

    uint32_t VSLEN              :16;  ///< DW4 bit[15:00] Vendor Specific Length
    uint32_t RSVD1              :16;  ///< DW4 bit[31:16]

    uint32_t RSVD2[3];                ///< DW5-DW7 reserved
 }PcieRxPhyEomLaneDescriptorHeader_t;
COMPILE_ASSERT(sizeof(PcieRxPhyEomLaneDescriptorHeader_t) == 32, "PcieEomLaneDescriptorHeader_t size shall be DW alignment");

/// @brief Pcie Rx Phy EOM Lane Descriptor Structure
typedef struct PcieRxPhyEomLaneDescriptor_t
{
    PcieRxPhyEomLaneDescriptorHeader_t pcieEomDescHeader;

    ///<1, Printable Eye
    uint8_t printableEye[PCIE_MAX_PRINTABLE_EYE_SIZE];
    ///<2, Vendor Specific: This optional field may contain vendor specific data related to this measurement. If VSLEN is cleared to 0h, then this field is not present.
    ///<3, Padding: The controller shall pad with all bytes cleared to 0h to a Dword boundary, where DS is the data structure size described. If the data structure is already Dword aligned
    uint8_t padding[PCIE_EOM_LANE_DESC_PADDING_SIZE];
} PcieRxPhyEomLaneDescriptor_t;
COMPILE_ASSERT((sizeof(PcieRxPhyEomLaneDescriptor_t) % 4) == 0, "PcieEomLaneDescriptor_t size shall be DW alignment");

/**
 * @brief Get Log Page - Physical Interface Receiver Eye Opening Measurement
 */
typedef struct LogPcieRxPhyEyeOpenMeasurement_t
{
    /// @brief Pcie Rx Phy Eye Open Measurement Header Structure
    struct
    {
        uint32_t LID            : 8;  ///< DW0 bit[07:00] LOG Page Identifier
        uint32_t EOMIP          : 8;  ///< DW0 bit[15:08] EOM In Progress
        uint32_t HLEN           :16;  ///< DW0 bit[31:16] The number of bytes in the EOM Header data structire

        uint32_t ResultSize     :32;  ///< DW1 bit[31:00] Result Size

        uint32_t EDGN           : 8;  ///< DW2 bit[07:00] EOM Data Generation Number
        uint32_t LogRev         : 8;  ///< DW2 bit[15:08] Log Revision. This field shall be set to 01h.
        uint32_t ODP            : 8;  ///< DW2 bit[23:16] Optional Data Present
        uint32_t Lanes          : 8;  ///< DW2 bit[31:24] Lanes

        uint32_t EPL            : 8;  ///< DW3 bit[07:00] Eyes Per Lane, under GEn 5 always return 1
        uint32_t LSPFC          : 8;  ///< DW3 bit[15:08] Log Specific Parameter Field Copy from Log page DW10[11:08]
        uint32_t LinkInfo       : 8;  ///< DW3 bit[23:16] The PCIe link information.
        uint32_t Reserved1      : 8;  ///< DW3 bit[31:24] Reserved

        uint32_t Reserved2      :16;  ///< DW4 bit[15:00] Reserved
        uint32_t LSIC           :16;  ///< DW4 bit[31:16] Reserved Log Specific Identifier Copy from Log page DW11[31:16]

        uint32_t DescriptorSize :32;  ///< DW5 bit[31:00] Descriptor Size

        uint32_t NumDescriptor  :16;  ///< DW6 bit[15:00] Number of Descriptors
        uint32_t MAXTB          :16;  ///< DW6 bit[31:16] Maximum Top Bottom

        uint32_t MAXLR          :16;  ///< DW7 bit[15:00] Maximum Left and Right
        uint32_t ETGOOD         :16;  ///< DW7 bit[31:16] Estimated Time for Good Quality

        uint32_t ETBETTER       :16;  ///< DW8 bit[15:00] Estimated Time for Better Quality
        uint32_t ETBEST         :16;  ///< DW8 bit[31:16] Estimated Time for Best Quality

        uint32_t Reserved3[7];        ///< DW9-DW15
    }EomHeader_t;

    PcieRxPhyEomLaneDescriptor_t eomLaneDesc[PCIE_MAX_LANES];
}LogPcieRxPhyEyeOpenMeasurement_t;

//-----------------------------------------------------------------------------
/**
    @brief Dumps PCIe debug information.

    @param[in]  printf         stand for that the 'printf' function will be input as an input parameter
    @param[in]  pcieDumpFlag   Each Bit of this value stands for:
                               BIT(0): Dump PCIe PF info
                               BIT(1): Dump PCIe Core info
                               BIT(2): Dump PCIe PHY info
                               BIT(3): Dump PCIe IATU info
                               BIT(4): Dump PCIe Mask info
                               BIT(5): Dump PCIe Vf info
                               BIT(6): Dump Pcie Eom for all 4 lanes

    @return     None
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpInfo(PciePrintf_t printf, PcieDumpFlagType_t module);

//-----------------------------------------------------------------------------
/**
    @brief Dump PCIe Pf Register Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpPfInfo(PciePrintf_t printf);

//-----------------------------------------------------------------------------
/**
    @brief Dump PCIe Core Register Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpCoreInfo(PciePrintf_t printf);

//-----------------------------------------------------------------------------
/**
    @brief Dump PCIe Iatu X2 and X4 Register Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpIatuInfo(PciePrintf_t printf);

//-----------------------------------------------------------------------------
/**
    @brief Dump PCIe Mask X2 and X4 Register Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpMaskInfo(PciePrintf_t printf);

//-----------------------------------------------------------------------------
/**
    @brief Dump PCIe Vf X2 and X4 Register Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpVfInfo(PciePrintf_t printf);

//-----------------------------------------------------------------------------
/**
    @brief Dump PCIe Phy and PCIe Phy TOP Register Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpPhyInfo(PciePrintf_t printf);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the Register inforamtion.

    @param[in] printf                     stand for that the 'printf' function will be input as an input parameter
    @param[in] address                    start data address to dump
    @param[in] dumpByteSize               byte size to dump

    @return None.
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpMemU32(PciePrintf_t printf, uint32_t address, uint32_t dumpByteSize);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping Pcie Rx Phy Open Eye Measurement main routine

    @param[in]  printf             stand for that the 'printf' function will be input as an input parameter

    @param[in]  pPcieEomLaneData   Pcie Rx Phy Eom Lane buffer pointer
    @param[in]  laneNum            Set the Lane/Port number for target RX EOM function
    @param[in]  noplotloop         0= eye plotting enabled, any number = loop count of eyeheight/eyewidth printing without plotting the eye
    @param[in]  phaseMapStep       Set the step value on the phase when plotting the eye diagram
    @param[in]  voltageMapStep     Set the step value on the voltage when plotting the eye diagram

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpEom(PciePrintf_t printf, PcieRxPhyEomLaneDescriptor_t* pPcieEomLaneData,  uint32_t laneNum, uint32_t noplotloop, uint32_t phaseMapStep, uint32_t voltageMapStep, uint32_t Quality, Lane_Descriptor_t* Lane_Descriptor, uint8_t* BuffAddr);

#ifdef __cplusplus
}
#endif
