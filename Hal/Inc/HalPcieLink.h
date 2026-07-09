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
* @file HalPcieLink.h
*
* The Pcie link module APIs header file.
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
#include "HalPciePhy.h"
#include "ErrorCodes.h"
#include "MemorySection.h"
#include "NvmeSramData.h"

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
#define PCIE_CII_ADDR_MATCH_NUM    (8)    /// Pcie CII address match number, only available for 1333 B0

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief Pcie lane width
typedef enum
{
    cPcieLaneX1 = 1,     ///< Pcie width is 1
    cPcieLaneX2 = 2,     ///< Pcie width is 2
    cPcieLaneX4 = 4      ///< Pcie width is 4
}PcieLaneWidth_t;

/// @brief Pcie Lane
typedef enum
{
    cPcieLane0,             ///< PCIe Lane 0
    cPcieLane1,             ///< PCIe Lane 1
    cPcieLane2,             ///< PCIe Lane 2
    cPcieLane3,             ///< PCIe Lane 3
    cPcieLaneNum
} PcieLane_t;

/// @brief Pcie speed
typedef enum
{
    cPcieGen1 = 1,       ///< Pcie Gen1
    cPcieGen2 = 2,       ///< Pcie Gen2
    cPcieGen3 = 3,       ///< Pcie Gen3
    cPcieGen4 = 4,       ///< Pcie Gen4
    cPcieGen5 = 5        ///< Pcie Gen5
}PcieSpeed_t;

/// @brief Active State Power Management (ASPM) Support
typedef enum
{
    cNoAspmSupported   = 0,      ///< No ASPM Support
    cL0sSupported      = 1,      ///< L0s Supported
    cL1Supported       = 2,      ///< L1 Supported
    cL0sAndL1Supported = 3       ///< L0s and L1 Supported
}PcieAspmSupport_t;

/// @brief LTR Vector Selection
typedef enum
{
    cLtrVector0 = 0,        ///< Ltr Firmware 0 Value Vector(Offset:E8h, Val:88468846h)
    cLtrVector1,            ///< Ltr Firmware 1 Value Vector(Offset:ECh, Val:90039003h)
    cLtrVector2,            ///< Ltr Firmware 2 Value Vector(Offset:F0h, Val:0h)
    cLtrVector3,            ///< Ltr Firmware 3 Value Vector(Offset:F4h, Val:89F489F4h)
    cLtrVectorEnd           ///< Invalid
} LtrVectorSel_t;


typedef enum
{
    cRxErrSts = 0,
    cBadTlpErrSts = 6,
    cBadDllpErrSts,
    cReplayNoRoleOverSts,
    cReplayTimeoutSts = 12,
    cAdvisoryNonFatalErrSts,
    cCorrectedIntErrSts,
    cHeaderLogOverflowSts,
    cPCIeCorErrCnt,
}CorErr_sts_off_t;


typedef enum
{
    cDataLinkProtocolErrSts = 4,
    cSurpriseDownErrSts,
    cPoisonedTlpSts = 12,
    cFlowCtrlProtocolErrSts,
    cCplTimeoutErrSts,
    cCplAbortSts,
    cUnexpctedCplSts,
    cRxOverflowSts,
    cMalformedTlpSts,
    cEcrcErrSts,
    cUnsupReqErrSts,
    cUncInternalErrSts = 22,
    cPCIeUncErrCnt,
}Uncerr_sts_off_t;

/// @brief Pci Express capability setup attribute
typedef struct
{
    PcieLaneWidth_t width;            ///<Pcie lane width
    PcieSpeed_t speed;                ///<Pcie speed
    PcieAspmSupport_t aspmSupport;    ///<Active State Power Management (ASPM) Support value
                                      ///cNoAspmSupported   = 0,      ///< No ASPM Support
                                      ///cL0sSupported      = 1,      ///< L0s Supported
                                      ///cL1Supported       = 2,      ///< L1 Supported
                                      ///cL0sAndL1Supported = 3       ///< L0s and L1 Supported

    bool clkPowerManagement;          ///<clock power management
                                      ///If this bit is set to ‘1’, the component tolerates the removal
                                      ///of any reference clock(s) via the “clock request” (CLKREQ#) mechanism
                                      ///when the Link is in the L1 and L2/L3 Ready Link states. If this bit
                                      ///is cleared to ‘0’, the component does not have this capability and that
                                      ///reference clock(s) shall not be removed in these Link states.

    bool ltrSupport;                  ///<Latency tolerance reporting(Ltr) support or not
                                      ///True: Ltr is supported  False: Ltr is not supported
}PxCapAttr_t;

/// @brief Pcie Cii Header 0 info, only available for 1333 B0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t hdrVfActive    :1;         ///<BIT [00]    CII VF active
        uint32_t hdrVfNum       :5;         ///<BIT [05:01] CII VF number
        uint32_t rsvd0          :2;         ///<BIT [07:06] Reserved
        uint32_t hdrPfNum       :6;         ///<BIT [13:08] CII PV number
        uint32_t rsvd1          :7;         ///<BIT [20:14] Reserved
        uint32_t dv             :1;         ///<BIT [21]    CII data valid
        uint32_t hv             :1;         ///<BIT [22]    CII header valid
        uint32_t halt           :1;         ///<BIT [23]    CII interface is halted
        uint32_t addrMatch      :8;         ///<BIT [31:24] Match comparator value
    } b;
} PcieCiiHdr0_t;

/// @brief Pcie Cii Header 1 info, only available for 1333 B0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t hdrReqId          :16;     ///<BIT [15:00] Request ID from TLP header on CII
        uint32_t devNum            : 5;     ///<BIT [20:16] Device number from TLP header on CII
        uint32_t busNum            : 8;     ///<BIT [28:21] Bus number from TLP header on CII
        uint32_t reserved          : 3;     ///<BIT [31:29] Reserved(Returns 0’s when read)
    } b;
} PcieCiiHdr1_t;

/// @brief Pcie Cii Header 2 info, only available for 1333 B0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t hdrPoisoned        :1;      ///<BIT [0]     Poisoned status from TLP header on CII
        uint32_t hdrType            :5;      ///<BIT [5:1]   Type from TLP header on CII
        uint32_t hdrFbe             :4;      ///<BIT [9:6]   First be from TLP header on CII
        uint32_t hdrTag             :10;     ///<BIT [19:10] Tag from TLP header on CII
        uint32_t hdrAddr            :12;     ///<BIT [31:20] Address from TLP header on CII
    } b;
} PcieCiiHdr2_t;

/// @brief L1 PM Substates Capabilities
typedef enum
{
    cPciPmL12Support      = BIT(0),      ///<BIT [0] PCI-PM L12 Supported.
    cPciPmL11Support      = BIT(1),      ///<BIT [1] PCI-PM L11 Supported.
    cAspmL12Supported     = BIT(2),      ///<BIT [2] ASPM L12 Supported.
    cAspmL11Supported     = BIT(3),      ///<BIT [3] ASPM L11 Supported.
    cL1PmSubSupported     = BIT(4)       ///<BIT [4] L1 PM Substates Supported.
}PcieL1PmSubstateCapSupport_t;

/// @brief L1 entrance latency
typedef enum
{
    c1usLtc = 0,      ///< 0h: L1 Entrance latency is 1 us
    c2usLtc,          ///< 1h: L1 Entrance latency is 2 us
    c4usLtc,          ///< 2h: L1 Entrance latency is 4 us
    c8usLtc,          ///< 3h: L1 Entrance latency is 8 us
    c16usLtc,         ///< 4h: L1 Entrance latency is 16 us(default)
    c32usLtc,         ///< 5h: L1 Entrance latency is 32 us
    c64usLtc          ///< 6h: L1 Entrance latency is 64 us
}L1EntranceLtc_t;

/// @brief PCIe link state
typedef enum
{
    cPcieLinkOther = 0,     ///< Other state. Below is other ltssm other state.(The hex value is ltssm register value)
                            ///< 00h: DETECT_QUIET, 01h: DETECT_ACT, 02h: POLL_ACTIVE, 03h: POLL_COMPLIANCE, 04h: POLL_CONFIG, 05h: PRE_DETECT_QUIET
                            ///< 06h: DETECT_WAIT, 07h: CFG_LINKWD_START, 08h: CFG_LINKWD_ACEPT, 09h: CFG_LANENUM_WAIT,  0Ah: CFG_LANENUM_ACEPT, 0Bh: CFG_COMPLETE
                            ///< 0Ch: CFG_IDLE, 0Dh: RCVRY_LOCK, 0Eh: RCVRY_SPEED, 0Fh: RCVRY_RCVRCFG, 10h: RCVRY_RCVRCFG, 13h: L123_SEND_EIDLE, 16h: L2_WAKE
                            ///< 17h: DISABLED_ENTRY, 18h: DISABLED_IDLE, 19h: DISABLED, 1Ah: LPBK_ENTRY, 1Bh: LPBK_ACTIVE, 1Ch: LPBK_EXIT, 1Dh: LPBK_EXIT_TIMEOUT
                            ///< 1Eh: HOT_RESET_ENTRY, 1Fh: HOT_RESET, 20h: RCVRY_EQ0, 21h: RCVRY_EQ1, 22h: RCVRY_EQ2, 23h: RCVRY_EQ3

    cPcieLinkL0,           ///< 11h: L0
    cPcieLinkL0s,          ///< 12h: L0s
    cPcieLinkL10,          ///< 14h: L1.0
    cPcieLinkL1WCLKREQ,    ///< L1 w/CLKREQ
    cPcieLinkL11,          ///< L1.1
    cPcieLinkL12,          ///< L1.2
    cPcieLinkL2,           ///< 15h: L2_IDLE
    cPcieLinkInvalidState
} PcieLinkState_t;

/// @brief PCIe BAR index
typedef enum
{
    cPcieBar0 = 0,      ///< 0h: BAR0
    cPcieBar1,          ///< 1h: BAR1
    cPcieBar2,          ///< 2h: BAR2
    cPcieBar3,          ///< 3h: BAR3
    cPcieBar4,          ///< 4h: BAR4
    cPcieBar5,          ///< 5h: BAR5
    cPcieBarNum
}PcieBarIndx_t;

/// @brief Pcie cii header index, only available for 1333 B0
typedef enum
{
    cPcieCiiHdr0  = 0,      ///< 0h: Cii header 0
    cPcieCiiHdr1,           ///< 1h: Cii header 1
    cPcieCiiHdr2,           ///< 2h: Cii header 2
    cPcieCiiHdrInvalid
} PcieCiiHeaderId_t;

/// @brief Pcie cii scope
typedef enum
{
    cPcieCiiVfsAndPfs = 0,  ///< 0h: Cii intercept both all virtual functions and physical function
    cPcieCiiVfsOnly,        ///< 1h: Cii intercept all virtual functions only
    cPcieCiiInvalidScope
} PcieCiiScope_t;

/// @brief Pcie completion status, only available for 1333 B0
typedef enum
{
    cPciePktCmplSc  = 0,   ///< 0h: Successful Completion (SC)
    cPciePktCmplUr  = 1,   ///< 1h: Unsupported Request (UR)
    cPciePktCmplCrs = 2,   ///< 2h: Configuration Request Retry Status (CRS)
    cPciePktCmplCa  = 4,   ///< 4h: Completer Abort (CA)
    cPciePktCmplRsvd
} PcieCmplStatus_t;

/// @brief Pcie Aer Capability Uncorrectable Error
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t Rsvd03_00                  :4;    ///< BIT [3:0] reserved
        uint32_t DataLinkProtocolError      :1;    ///< BIT[4] Data Link Protocol Error Status
        uint32_t SurpriseDownError          :1;    ///< BIT[5] Surprise Down Error Status (Optional)
        uint32_t Rsvd11_06                  :6;    ///< BIT[11:6] reserved
        uint32_t PoisonedTlpReceived        :1;    ///< BIT[12] Poisoned TLP Received Status
        uint32_t FlowControlProtocolError   :1;    ///< BIT[13] Flow Control Protocol Error Status (Optional)
        uint32_t CompletionTimeout          :1;    ///< BIT[14] Completion Timeout Status
        uint32_t CompleterAbort             :1;    ///< BIT[15] Completer Abort Status (Optional)
        uint32_t UnexpectedCompletion       :1;    ///< BIT[16] Unexpected Completion Status
        uint32_t ReceiverOverflow           :1;    ///< BIT[17] Receiver Overflow Status (Optional)
        uint32_t MalformedTlp               :1;    ///< BIT[18] Malformed TLP Status
        uint32_t EcrcError                  :1;    ///< BIT[19] ECRC Error Status (Optional)
        uint32_t UnsupportedRequestError    :1;    ///< BIT[20] Unsupported Request Error Status
        uint32_t Rsvd21                     :1;    ///< BIT[21] reserved
        uint32_t UncorrectableInternalError :1;    ///< BIT[22] Uncorrectable Internal Error Status (Optional)
        uint32_t Reserved31_23              :9;    ///< BIT[31:23] reserved
    } b;
} PcieAerCapUnCorrErr_t;

/// @brief Pcie Aer Capability Correctable Error
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ReceiverError               :1;      ///<BIT[0] Receiver Error Status
        uint32_t Rsvd05_01                   :5;      ///<BIT [5:1] reserved
        uint32_t BadTlp                      :1;      ///<BIT[6] Bad TLP Status
        uint32_t BadDllp                     :1;      ///<BIT[7] Bad DLLP Status
        uint32_t ReplayNumRollover           :1;      ///<BIT[8] REPLAY_NUM Rollover Status
        uint32_t Rsvd11_9                    :3;      ///<BIT[11:9] reserved
        uint32_t ReplayTimerTimeout          :1;      ///<BIT[12] Replay Timer Timeout Status
        uint32_t AdvisoryNonFatalError       :1;      ///<BIT[13] Advisory Non-Fatal Error Status
        uint32_t CorrectedInternalError      :1;      ///<BIT[14] Corrected Internal Error Status (Optional)
        uint32_t HeaderLogOverflow           :1;      ///<BIT[15] Corrected Internal Error Status (Optional)
        uint32_t Rsvd31_16                   :16;     ///<BIT[31:16] RSVDP_16
    } b;
} PcieAerCapCorrErr_t;

///@brief Pcie Cii address match control information, only available for 1333 B0
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t matchAddr      :12;    ///<BIT[11:00] PCIe config register address for CII
        uint32_t reserved0      : 2;    ///<BIT[13:12] Reserved
        PcieCiiScope_t scope    : 1;    ///<BIT[14]    1: apply to VF only, do not apply to PF. 0:apply to both PF’s and VF’s.
        uint32_t addrMatchEn    : 1;    ///<BIT[15]    enable address match
        uint32_t reserved1      :16;    ///<BIT[31:16] Reserved
    }b;
} PcieCiiAddrMatchCtrlInfo_t;
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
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
Error_t HalPcie_LinkMiscInit(PciePort_t portId, uint32_t phyicalFunctionCount, NvmeDoorBellStrideSize_t nvmeDstrd);

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie power management capability
           If firmware want to use power management capability, call this function to setup
           power management capability.

    @param[in]  portId  Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkSetupPciePmCap(PciePort_t portId);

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
void HalPcie_LinkSetupMsiCap(bool pciMsi64bitAddrCap, PciePort_t portId);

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
Error_t HalPcie_LinkSetupMsixCap(uint32_t pciMsiTableSize, PciePort_t portId, NvmeDoorBellStrideSize_t nvmeDstrd);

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
void HalPcie_LinkSetupPxCap(PxCapAttr_t pxCapAttr, PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie width configuration
           This function only used for Vail B0 Fpga bring up.

    @param[in]  none
    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_SetLinkWidthForFpga(void);

//-----------------------------------------------------------------------------
/**
    @brief Setup VPD capability

    @param[in]  portId  Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkSetupVpdCap(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Setup pcie Advanced Error Reporting capability
           If firmware want to use Advanced Error Reporting, call this function to setup
           Advanced Error Reporting capability.

    @param[in]  portId               Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkSetupAerCap(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Get AER Uncorrectable Error Status

    @param[in]  portId                Pcie Port index

    @return     uint32_t              AER Uncorrectable Status(Refer to PcieAerCapUnCorrErr_t)
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_LinkGetAerUnCorrErrStatus(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Get AER Correctable Error Status

    @param[in]  portId               Pcie Port index

    @return     uint32_t             AER Correctable Error Status(Refer to PcieAerCapCorrErr_t)
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_LinkGetAerCorrErrStatus(PciePort_t portId);

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe Device Serial Number Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupDevSn(PciePort_t portId);

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe Power Budget Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupPwrBudget(PciePort_t portId);

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe Alternative Routing ID Interpretation Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupAri(void);

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe Secondary Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetup2ndPcie(PciePort_t portId);

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize Physical Layer 16.0 GT/s Extended Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupPhyLayer16Gts(PciePort_t portId);

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize Margining Extended Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupPcieConfigForMargining(PciePort_t portId);

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize Capability ID, version, next offset

    @param[in]  none

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupPcieExtCapHdr(void);

//-----------------------------------------------------------------------------
/**
    @brief Setup pcie Latency tolerance reporting(Ltr) capability
           If firmware want to use Ltr capability, call this function to setup
           Ltr capability.

    @param[in]  portId                  Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkSetupLtrCap(PciePort_t portId);

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe Dynamic Power Alloc (DPA) Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupDpa(PciePort_t portId);

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe LN Requester Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupLnr(PciePort_t portId);

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe RAS Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupRas(PciePort_t portId);

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe RAS DP Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupRasdp(PciePort_t portId);

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize PCIe Dlink Capability

    @param[in]  portId               Pcie Port index

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupDlink(PciePort_t portId);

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
Error_t HalPcie_LinkSetupSriovCap(uint32_t functionNumber, uint32_t totalVfs, uint32_t functionQueueNumber, PciePort_t portId, NvmeDoorBellStrideSize_t nvmeDstrd);

//--------------------------------------------------------------------------------------------------
/**
    @brief: Sub-routine to initialize structure Extended Capability

    @param[in]  none

    @return     none
**/
//--------------------------------------------------------------------------------------------------
void HalPcie_LinkSetupPcieExtCap(PciePort_t portId);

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

    @param[in]  portId                  Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkSetupL1SubStateCap(uint32_t l1SubStateCapSup, L1EntranceLtc_t l1EntranceLtc, PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Configure the PCIe BAR.

    @param[in]  portId      PCIe Port index
    @param[in]  barIndx     PCIe BAR index
    @param[in]  bufferSize  the buffer size of the BAR region, in unit of Bytes.
    @param[in]  enable      enable or disable BAR

    @return     Error_t   cEcOutOfRange : portId or barIndx is invalid
                          cEcNoError : configure success
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_LinkConfigureBar(PciePort_t portId, PcieBarIndx_t barIndx, uint32_t bufferSize, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Get the CMB start address in host.

    @param[in]  portId      PCIe Port index.

    @return     uint32_t    the CMB start address in host.
                            U32_MAX: portId is out of range.
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_LinkGetCmbHostAddr(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Setup the PCIe configurations accroding to Controller Memory Buffer, including BAR setting and iATU setting.

    @param[in]  portId      PCIe Port index.
    @param[in]  enable      enable or disable the CMB in PCIe Bar4.
    @param[in]  addrHigh    MSB 32 bits [63:32] of the CMB physical memory address.
    @param[in]  addrLow     LSB 32 bits [31:0] of the CMB physical memory address.
    @param[in]  bufferSize  the buffer size of the CMB region, in unit of Bytes.

    @return     Error_t     cEcNoError: Success.
                            cEcOutOfRange: portId is out of range.
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_LinkSetupCmb(PciePort_t portId, bool enable, uint32_t addrHigh, uint32_t addrLow, uint32_t bufferSize);

//-----------------------------------------------------------------------------
/**
    @brief Setup the PCIe configurations accroding to Persistent Memory Region, including BAR setting and iATU setting.

    @param[in]  portId      PCIe Port index.
    @param[in]  enable      enable or disable the PMR in PCIe Bar5.
    @param[in]  addrHigh    MSB 32 bits [63:32] of the PMR physical memory address.
    @param[in]  addrLow     LSB 32 bits [31:0] of the PMR physical memory address.
    @param[in]  bufferSize  the buffer size of the PMR region, in unit of Bytes.
    @param[in]  pmrBarIdx   PCIe BAR that pmr used

    @return     Error_t     cEcNoError: Success.
                            cEcOutOfRange: portId is out of range.
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_LinkSetupPmr(PciePort_t portId,
                            bool enable,
                            uint32_t addrHigh,
                            uint32_t addrLow,
                            uint32_t bufferSize,
                            PcieBarIndx_t pmrBarIdx);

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
Error_t HalPcie_LinkMapNvmeSpace(PciePort_t portId, uint32_t phyicalFunctionCount, NvmeDoorBellStrideSize_t nvmeDstrd);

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
void HalPcie_LinkSetupExpansionRom(bool enable, uint32_t expansionRomAddr, PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Handle Link Req rst not interrupt
    This function should be called when firmware receive link req rst not interrupt

    @param[in]  portId      Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkHandleLinkReqRstNot(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Disbale Auto Flush watch dog timer.
    When Auto Flush is enabled, and disbale Flush watch dog timer, and the Flush Fsm
    will wait for all the pending requests complete. By default, Auto Flush is enabled

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkDisableAutoFlushWdt(void);

//-----------------------------------------------------------------------------
/**
    @brief Ltssm enable to start link training
           When all the link setting is done, call this function to start link training to
           establish connection between host and device

    @param[in]  portId      Pcie Port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkStartLinkTraining(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable Ltssm, Disable Ltssm to get the ltssm to detect

    @param[in]  portId      Pcie Port index
    @param[in]  isEnable    Enable/Disable Ltssm

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_EnableLtssm(PciePort_t portId, bool isEnable);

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
void HalPcie_LinkReadyToSendPmEnterL23(bool ready, PciePort_t portId);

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
PcieLinkState_t HalPcie_LinkGetLinkSts(PciePort_t portId);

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
void HalPcie_LinkReturnUr(void);

//-----------------------------------------------------------------------------
/**
    @brief Request to exit L1 mode

    @param[in]  exit       Request to exit L1
                           true: Request to exit L1
                           false: Not request to exit L1

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkReqToExitL1(bool );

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
void HalPcie_LinkEnablePciePortCrs(bool enable, PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Enable Multiple physical function Configuration Request Retry Status(CRS)

    @param[in]  pfBitmap  Enable/Disable Multipf Configuration Request Retry Status bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkEnableMultiPfCrs(uint64_t pfBitmap);

//-----------------------------------------------------------------------------
/**
    @brief Enable virtual function Configuration Request Retry Status(CRS)

    @param[in]  vfBitmap  Enable/Disable virtual function Configuration Request Retry Status bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkEnableVfCrs(uint32_t vfBitmap);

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
Error_t HalPcie_LinkReqToSendLtrMsg(LtrVectorSel_t ltrVectorId);

//-----------------------------------------------------------------------------
/**
    @brief Check if Pcie Port Data link Layer is up

    @param[in]  portId      Pcie Port index

    @return     bool        true: Pcie Port Data link is up false: Pcie Port Data link is Down
**/
//-----------------------------------------------------------------------------
bool HalPcie_LinkIsDataLinkLayerUp(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable Function Level Reset Virtual Function Active sel

    @param[in]  enable      true:enable; false:disable

    @return     null
**/
//-----------------------------------------------------------------------------
void HalPcie_LinkEnableFlrVfActiveSel(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief 3.3 PCIe PF0 (x4) Register Description

    @return     PCIE type0 vendor ID.
**/
//-----------------------------------------------------------------------------
uint16_t HalPcie_GetPcieType0VendorId(void);

//-----------------------------------------------------------------------------
/**
    @brief 3.3 PCIe PF0 (x4) Register Description

    @return     PCIE type0 device ID.
**/
//-----------------------------------------------------------------------------
uint16_t HalPcie_GetPcieType0DeviceId(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the PMR start address in host.

    @param[in]  portId      PCIe Port index.
    @param[in]  pmrBarIdx   PCIe BAR index.

    @return     uint32_t    the PMR start address in host.
                            U32_MAX: portId is out of range.
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_LinkGetPmrHostStartAddress(PciePort_t portId, PcieBarIndx_t pmrBarIdx);

//-----------------------------------------------------------------------------
/**
    @brief Check whether MSIx tables and PBA tables and iATU address mismatch the doorbell stride of NVMe CAP

    @param[in]  portId      Pcie Port index

    @return     Error_t     cEcNoError : MSIx tables and PBA tables and iATU address match the doorbell stride of NVMe CAP
                            cEcInvalidParameter : MSIx tables and PBA tables and iATU address mismatch the doorbell stride of NVMe CAP
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_CheckDbStrideConsistent(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Configure CII module to intercept a Pcie register that accessed by host, only available for 1333 B0

    @param[in]  ciiAddrMatchId      CII address match ID(0~7 valid, others are invalid)
    @param[in]  ciiRegAddr          CII match Pcie register address

    @return     Error_t             cEcNoError : Pcie Register intercept sucess
                                    cEcInvalidParameter : ciiAddrMatchId value is invalid
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_LinkCfgInterceptReg(uint32_t ciiAddrMatchId, PcieCiiAddrMatchCtrlInfo_t ciiRegAddrMatchCtrlInfo);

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
uint32_t HalPcie_LinkCiiGetTlpHeaderInfo(PcieCiiHeaderId_t ciiHdrId);

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie Tlp payload info when CII module intercepted a register, only available for 1333 B0

    @param[in]  none

    @return     uint32_t     CII Pcie Tlp payload info
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_LinkCiiGetTlpPayload(void);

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
Error_t HalPcie_LinkCiiOverride(uint32_t overrideData, PcieCmplStatus_t cmplStatus);

//-----------------------------------------------------------------------------
/**
    @brief Get Virtual function Pcie register value, only available for 1333 B0

    @param[in]  fid            virtual function id
    @param[in]  regOffset      vf register offset

    @return     uint32_t       register value
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_LinkGetVfsReg(uint32_t fid, uint32_t regOffset);

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie link speed

    @param[in]  portId  Pcie Port index

    @return     PcieSpeed_t
**/
//-----------------------------------------------------------------------------
PcieSpeed_t HalPcie_GetLinkSpeed(PciePort_t portId);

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
void HalPcie_EnableFilterOutVdm(PciePort_t portId, bool enable);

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
void HalPcie_SetVendorIdAndDeviceId(PciePort_t portId, uint32_t funcId, uint16_t vendorID, uint16_t deviceID);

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
void HalPcie_SetVendorIdAndDeviceIdAll(PciePort_t portId, uint32_t phyicalFunctionCount, uint16_t vendorId, uint16_t deviceId);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
