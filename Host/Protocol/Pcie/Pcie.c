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
//
//! @file Pcie.c
//! @brief Pcie modules source file
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "AutoInit.h"
#include "Pcie.h"
#include "PcieIrq.h"
#include "Mathematics.h"
#include "Debug.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "Host.h"
#include "MemoryMapM7.h"
#include "PciePhy.h"
#include "HalClock.h"
#include "Clock.h"
#include "HalApb.h"
#include "SharedVarsSoc.h"
// #include "HalNvmeCent.h"
#include "FirmwareConfig.h"
#include "HalAxiMonitor.h"
#include "HalNvmeDump.h"
// #include "HalNvmeCreg.h"
// #include "HalNvmeController.h"
#include "HalIrqNvic.h"
#include "NvmeCmds.h"
#include "HalNvmeBsrm.h"
#include "NvmeAdminCommands.h"
#include "NvmeReset.h"
#include "NvmeFirmware.h"
#include "HalTimer.h"
#include "NvmeSramData.h"
#include "AdminProcessorIpc.h"
#include "DeviceProperty.h"
#include "Telemetry.h"
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
#include "RegPcie.h"
#include "RegPciePfX2.h"
#include "RegPcieVfX4.h"
#include "PersistentEventLog.h"
#endif
#include "RegUmctl2Mp.h"
#include "RegClockPll.h"
#include "RegPcie.h"
#include "RegPcieX4Assist.h"
#include "RegPhyWrapper.h"
#include "RegPciePhyTop.h"
#include "RegAxiMon.h"
#include "TraceLogRecord.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define PCIE_GEN (cPcieGen1)

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief Axi monitor Outbound Pcie Read/Write counter
typedef union
{
    uint16_t all;
    struct
    {
        uint16_t  OutboundPcieAxiRdCnt     :8;    ///<BIT [7:0] Outbound Pcie Axi Read counter
        uint16_t  OutboundPcieAxiWrCnt     :8;    ///<BIT [15:8] Outbound Pcie Axi Write counter
    } b;
}AxiMonObPcieRwCounter_t;

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
//static void RegisterPcieIsr(void);
//static void Perst0LevelHighIsr(uint32_t param);
static void PerstRisingEdgeIsr(uint32_t param);
//static void Perst0FallingEdgeIsr(uint32_t param);
//static void Perst1RisingEdgeIsr(uint32_t param);
//static void Perst1FallingEdgeIsr(uint32_t param);
static void CmbInit(PciePort_t portId);
//static void FlrPfIsr(uint32_t portId);
//static void LinkReqRstNotIsr(uint32_t portId);
//static void PmeTurnOffMessageIsr(uint32_t portId);
//static void VpdIsr(uint32_t portId);
//static void FlrVfIsr(uint32_t portId);
//static void LtssmExitL1Isr(uint32_t portId);
//static void LtssmEnterL1Isr(uint32_t portId);
static void NvmeWrapperFallingEdgeHandling(PciePort_t portId);
static void HandlePcieLevelHigh(uint32_t portId);
static void HandlePcieFallingEdge(uint32_t portId);
static void HandlePcieRisingEdge(uint32_t portId);
static void HandlePciePFlr(uint32_t portId);
static void HandlePcieLinkReqRstNot(uint32_t portId);
static void HandleHotResetLinkDisable(uint32_t portId);
static void HandlePcieVFlr(uint32_t portId);
static void HandlePcieVPD(uint32_t portId);
static void HandlePcieError(uint32_t portId);
static void HandleCiiAddrMatch(uint32_t intrId);
static void PcieErrCountError(uint32_t portIndex, uint32_t pcieErrorStatus);
static void Pcie_CiiSetup(void);
static Error_t Pcie_CiiInterceptVfPcieMsixCapReg(void);
static Error_t Pcie_CiiInterceptBar0CheckBusChange(void);
static void Pcie_CiiOverrideVfPcieMsixTblSize(uint32_t ciiAddrMatchId);
static void Pcie_CiiCheckBar0BusChange(uint32_t ciiAddrMatchId);

static uint16_t GetAxiMonObPcieRwCounter(PciePort_t portId);
ATTR_ALWAYS_INLINE static void SetupCapability(PciePort_t portId);
//ATTR_ALWAYS_INLINE static void SetupPxCap(PciePort_t portId);

static void PmrInit(PciePort_t portId);
void useAltClock(void);
void doUnpause(void);
uint32_t GetAxiObPendingTransCntP0(void);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
uint8_t refclkLoss = FALSE;

uint64_t gCmbBufferBase[cPciePortNum] = {0};
DRAM_DATA uint64_t gPmrBufferBase[cPciePortNum] = {0};

DRAM_DATA uint32_t pcieError[NUMBER_OF_HW_PCIE_PORT][TotalErr];

DRAM_DATA CiiAddrMatchHandler_t gCiiAddrMatchHandler[PCIE_CII_ADDR_MATCH_NUM];
DRAM_DATA uint8_t gCurrBusNum=0xFF;

uint32_t gCmbBuffAlloc = 0;
uint32_t gPmrBuffAlloc = 0;
//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------
extern bool Pcie_IsSriovEnable(void);
extern bool Pcie_IsVfEnable(void);
extern void PcieFeaturePerstFailingHandler(void);
extern NvmeDoorBellStrideSize_t Nvme_GetMaxDstrd(void);
extern uint32_t Nvme_GetNumberOfSupportFunc(void);
#if CO_SUPPORT_VIRTUALIZATION
extern uint32_t Nvme_GetNumberOfQueuePerFunc(uint32_t funId, bool IsVIResource);
#else
extern uint32_t Nvme_GetNumberOfQueuePerFunc(void);
#endif

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
 * @Brief PCIe intr initialization
 *
 * @param[in ]  N/A

 * @return      N/A
 */
//-----------------------------------------------------------------------------
DTCM_CODE void Pcie_IntrInit(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
    bool isHotPlugEnable = !Pcie_IrqIsColdBootPerstHandled();
    PciePerstInterrupt_t pciePerstIntr;
    pciePerstIntr.all = U32_ALL_BIT_SET;
    HalPcie_IrqClrPciePerstIntrStatus(pciePerstIntr);

    //register interrput handler for port0
    Pcie_IrqRegisterIsr(cPerst0LevelHigh, cPciePerstIntr, HandlePcieLevelHigh, isHotPlugEnable);
    Pcie_IrqRegisterIsr(cPerst0FallingEdge, cPciePerstIntr, HandlePcieFallingEdge, true);
    Pcie_IrqRegisterIsr(cPerst0RisingEdge, cPciePerstIntr, HandlePcieRisingEdge, true);
    Pcie_IrqRegisterIsr(cFlrPf, cPciePort0Intr, HandlePciePFlr, true);
    Pcie_IrqRegisterIsr(cFlrVf, cPciePort0Intr, HandlePcieVFlr, true);
    //Pcie_IrqRegisterIsr(cVpd, cPciePort0Intr, HandlePcieVPD, true);
    if (HW_TYPE == HW_TYPE_SOC)
    {
        Pcie_IrqRegisterIsr(cPcieErrorMerged, cPciePort0Intr, HandlePcieError, true);
    }

    if(HalApb_GetRevision() >= SOC_REV_B0)
    {
        Pcie_IrqRegisterIsr(cHotResetOrLinkDisable, cPciePort0Intr, HandleHotResetLinkDisable, true);
        for(PcieIntrId_t intrId = cPcieCiiIntMatch0; intrId <= cPcieCiiIntMatch7; intrId++)
        {
            Pcie_IrqRegisterIsr(intrId, cPciePort0Intr, HandleCiiAddrMatch, true);
        }
    }
    else
    {
        Pcie_IrqRegisterIsr(cLinkReqRstNot, cPciePort0Intr, HandlePcieLinkReqRstNot, true);
    }

    HalIrqNvic_Enable(cIrqPerstFalling0);
    HalIrqNvic_Enable(cIrqPerstRising);
    HalIrqNvic_Enable(cIrqPciePort0);

    //register interrput handler for port1
    if (pFwCfg->pcieFeatureSelect == cDualPort)
    {
        Pcie_IrqRegisterIsr(cPerst1FallingEdge, cPciePerstIntr, HandlePcieFallingEdge, true);
        Pcie_IrqRegisterIsr(cPerst1RisingEdge, cPciePerstIntr, HandlePcieRisingEdge, true);
        Pcie_IrqRegisterIsr(cFlrPf, cPciePort1Intr, HandlePciePFlr, true);
        Pcie_IrqRegisterIsr(cLinkReqRstNot, cPciePort1Intr, HandlePcieLinkReqRstNot, true);
        HalIrqNvic_Enable(cIrqPciePort1);
        HalIrqNvic_Enable(cIrqPerstFalling1);
    }
	Pcie_CiiSetup();
}

DTCM_CODE void Pcie_Reboot(void)
{
    Pcie_SetIrqIsColdBootPerstHandled();
    CmbInit(0);
}

//-----------------------------------------------------------------------------
/**
    @brief Pcie Link Init

    @param[in]  portId          Pcie port index

    @return     Error_t         cEcNoError   Pcie link successfully reset
**/
//-----------------------------------------------------------------------------
IDS_CODE Error_t Pcie_LinkInit(PciePort_t portId)
{
    //1.Check if Pcie pclk output is enabled
    const uint32_t timeOutUsec = 100 * 1000;//100ms
    bool timeOut;
    Error_t checkDstrd = cEcNoError;
    uint32_t phyicalFunctionCount = PCIE_PF_MIN_NUMBER;
    PciePortType_t pciePortType   = HalApb_GetGpioLatchInputValue(cPin7);

    Debug_Log(cLogHost, cLogInfo, ("Pcie_LinkInit\n"));

    Mrvl_WaitUntil(HalPcie_PhyIsPclkEnabled(portId), timeOutUsec, &timeOut);
    if (timeOut)
    {
        Error_t error = Clock_CheckPcieRefClkReady(portId);
        if (cEcNoError != error)
        {
            Debug_Log(cLogHost, cLogError, ("Pcie #%d phy reinitial fail by ref clock not exist\n", portId));
            return cEcError;
        }

        error = Pcie_ReInitialPhy(portId, pciePortType);
        if (cEcNoError != error)
        {
            Debug_Log(cLogHost, cLogError, ("Pcie #%d phy reinitial fail \n", portId));
            return cEcError;
        }
        else
        {
            Debug_Log(cLogHost, cLogInfo, ("Pcie #%d phy reinitial successful \n", portId));
        }

        Mrvl_WaitUntil(HalPcie_PhyIsPclkEnabled(portId), timeOutUsec, &timeOut);
        if (timeOut)
        {
            Debug_Log(cLogHost, cLogError, ("Pcie #%d PCLK Not Ready \n", portId));
            return cEcTimeOut;
        }
    }

    //2.Control the L2/L3 Ready status for sending a PM_Enter_L23 DLLP
    //HalPcie_LinkReadyToSendPmEnterL23(true, portId);

    //3.Initialize Pcie link
    Pcie_LinkConfig(portId);

    //4.Check whether MSIx tables and PBA tables and iATU address mismatch the doorbell stride of NVMe CAP
    checkDstrd = HalPcie_CheckDbStrideConsistent(portId);
    if (checkDstrd != cEcNoError)
    {
        Debug_Log(cLogHost, cLogError, ("MSIx tables ,PBA tables, iATU address mismatch the doorbell stride of NVMe CAP!\n"));
        return cEcInvalidParameter;
    }

    //4.1 set up VID and DID
    HalPcie_SetVendorIdAndDeviceIdAll(portId, phyicalFunctionCount, PCI_VENDOR_ID, PCI_DEVICE_ID);

    //5. Start training Pcie link
    Debug_Log(cLogHost, cLogInfo, ("Pcie Link init ltssm.\n"));
    HalPcie_LinkStartLinkTraining(portId);

    //6.KVCO calibration control
    //HalPcie_PhyKvcoCalibrationControl(true);

    return cEcNoError;
}

/**
 *   @brief PCIe re-initial phy
 *
 *   @param[in]  portId          Pcie port index
 *
 *   @param[in]  pciePortType    Pcie port type single port or dual port
 *
 *   @return     Error_t         cEcNoError   Pcie phy successfully initial
 */
IDS_CODE Error_t Pcie_ReInitialPhy(PciePort_t portId, PciePortType_t pciePortType)
{
    if (HW_TYPE == HW_TYPE_SOC)
    {
        PciePhyImageAttr_t PciePhyImageAttr;
        Error_t error                                          = cEcError;
        PciePhyImageAttr.pcieImageContext[cPciePhyMcuFw]       = (void* )gPciePhyMcuFw;
        PciePhyImageAttr.pcieImageContext[cPciePhyCommonXData] = (void* )gPciePhyCommonXData;
        PciePhyImageAttr.pcieImageContext[cPciePhyLaneXData]   = (void* )gPciePhyLaneXData;
        PciePhyImageAttr.imageSizeInDwd[cPciePhyMcuFw]         = PCIE_PHY_MCU_FW_SIZE;
        PciePhyImageAttr.imageSizeInDwd[cPciePhyCommonXData]   = PCIE_PHY_COMMON_XDATA_SIZE;
        PciePhyImageAttr.imageSizeInDwd[cPciePhyLaneXData]     = PCIE_PHY_LANE_XDATA_SIZE;
        PciePhyImageAttr.pciePortType                          = pciePortType;
        PciePhyImageAttr.downloadFailRetryNum                  = 2;

        HalPcie_PhySetupRefClk(portId);
        HalPcie_PhyEnablePerstFwReset(TRUE, portId);
        if (cPcieSinglePort == pciePortType)
        {
            HalPcie_PhySetupRefClk(cPciePort1);
            HalPcie_PhyEnablePerstFwReset(TRUE, cPciePort1);
        }
        HalClock_PcieColdReset(portId);
        //2.reInitialize Pcie Phy
        if (cPcieDualPort == pciePortType)
        {
            error = HalPcie_Phyx2OnetimeInit(portId, &PciePhyImageAttr);
        }
        else
        {
            error = HalPcie_PhyOneTimeInit(&PciePhyImageAttr);
        }

        if (cEcNoError != error)
        {
            Debug_Log(cLogHost, cLogError, ("Pcie port %x init fail.\n", portId));
        }
        else
        {
            Debug_Log(cLogHost, cLogInfo, ("Pcie port %x init Done.\n", portId));
        }
        return error;
    }
    else
    {
        return cEcNoError;
    }
}


//-----------------------------------------------------------------------------
/**
    @brief Pcie link Config

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
DTCM_CODE void Pcie_LinkConfig(PciePort_t portId)
{
    Error_t res;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    uint32_t numberOfFunction = PCIE_PF_MIN_NUMBER;
    NvmeDoorBellStrideSize_t nvmeDstrd = Nvme_GetMaxDstrd();

    if (pFwCfg->pcieFeatureSelect == cMultiPf)
    {
        numberOfFunction = NUMBER_OF_HW_PCIE_PF;
    }

    //1.Init misc setting
    res = HalPcie_LinkMiscInit(portId, numberOfFunction, nvmeDstrd);
    ASSERT(res == cEcNoError);

    //2.Enable to receive VDM(Vendor-Defined Message)
    HalPcie_EnableFilterOutVdm(portId, DISABLE);

    //3.Setup Capability
    SetupCapability(portId);

    //4.Map a internal address to BAR(Nvme controller registers space)
    res = HalPcie_LinkMapNvmeSpace(portId, numberOfFunction, nvmeDstrd);
    ASSERT(res == cEcNoError);

    //5.Init Cmb
    CmbInit(portId);

    //6.Init Pmr
    PmrInit(portId);

    //7.Setup expansion rom, if expansion rom enabled, need to consider how to get expansion rom address
    //HalPcie_LinkSetupExpansionRom(false, 0, portId);

    if (SOC_WORKAROUND_FPGA_HOTRST_OB_AXI_ISSUE_VAILSDK5034)
    {
        HalPcie_LinkDisableAutoFlushWdt();
    }
}

//-----------------------------------------------------------------------------
/**
    @Brief Dump PCIe error counter.

    @param[in]  portId          Pcie port index

    @return     None
**/
//-----------------------------------------------------------------------------
DTCM_CODE void HalPcieErr_DumpErrorCounter(uint32_t portId)
{
    #if (PLP_LOG_MUTE == FALSE)
    Debug_Log(cLogCommon, cLogInfo, ("[Dump Start] PCIe Error Counter for Pord_%d \n", portId));
    Debug_Log(cLogCommon, cLogInfo, ("FC Protocol:%d, DLLP Layer Protocol:%d, Completion Timeout:%d \n",
        pcieError[portId][FcProt], pcieError[portId][DllpProt], pcieError[portId][CplTimeout]));
    Debug_Log(cLogCommon, cLogInfo, ("Receiver Q Overflow:%d, Unexpected Cpl:%d, Cpl TLP Unsupported Request:%d \n",
        pcieError[portId][Qoverflow], pcieError[portId][UnexpCpl], pcieError[portId][CplUr]));
    Debug_Log(cLogCommon, cLogInfo, ("Cpl TLP Completion Abort:%d, Completion Abort:%d, Unsupported Request:0x%x \n",
        pcieError[portId][CplCa], pcieError[portId][RcvdReqCa], pcieError[portId][RcvdReqUr]));
    Debug_Log(cLogCommon, cLogInfo, ("ECRC:%d, Malformed TLP:%d, Received Completion TLP Poisoned:%d \n",
        pcieError[portId][Ecrc], pcieError[portId][MalformedTlp], pcieError[portId][CplPoisoned]));
    Debug_Log(cLogCommon, cLogInfo, ("Received Write Request Poisoned:%d, Outbound Data Protection:%d, Inbound Data Protection:%d \n",
        pcieError[portId][WreqPoisoned], pcieError[portId][SlvDpErr], pcieError[portId][MstrDpErr]));
    Debug_Log(cLogCommon, cLogInfo, ("[Dump End] PCIe Error Counter\n"));
    #endif

    TRACELOG_RECORD_INFO(cTrDumpError, &pcieError[0][FcProt], 56);
}

//-----------------------------------------------------------------------------
/**
 * @Brief NVMe PCIe Register Reset
 */
//-----------------------------------------------------------------------------
void NVMe_PCIe_Reg_Reset()
{
    rNvmeController.controller[0].AQA.all = 0;
    rNvmeController.controller[0].ASQB = 0;
    rNvmeController.controller[0].ACQB = 0;
    rPciePfX4.pciePfX4DeviceControlDeviceStatus.b.PCIE_CAP_MAX_PAYLOAD_SIZE_CS = 0;
}

//-----------------------------------------------------------------------------
/**
 * @Brief Handle NSSR
 *
 * @param[in]  portId          Pcie port index
 * @return      N/A
 */
//-----------------------------------------------------------------------------
DTCM_CODE void Pcie_SubsystemResetHandling(PciePort_t portId)
{
    if (HalPcie_PhyIsPclkEnabled(0))
    {
        HalClock_PcieButtonReset(portId);
    }
    Debug_Log(cLogCommon, cLogInfo, ("subsystem reset\n"));
    Pcie_LinkInit(portId);
    HalAxiMonitor_WarmRestSignalReset(portId);
    HalAxiMonitor_RemapRestSignalReset(portId);
    Pcie_IntrInit();
}

//-----------------------------------------------------------------------------
/**
 * @Brief Pcie CII intercept Pcie register
 *
 * @param[in]    ciiAddrMatchId             CII Address Match Id
 * @param[in]    ciiRegAddrMatchCtrlInfo    CII Register address match control information
 * @param[in]    pcieCiiMatchHandler        CII Address match hanlder
 *
 * @return       Error_t                    cEcInvalidParameter: CII address match Id is invalid or
                                                                 CII address match handler is invalid
                                            cEcUnsupported:      CII is unsupported
                                            cEcNoError           CII intercept register success
 */
//-----------------------------------------------------------------------------
DTCM_CODE Error_t Pcie_CfgInterceptReg(uint32_t ciiAddrMatchId, PcieCiiAddrMatchCtrlInfo_t ciiRegAddrMatchCtrlInfo, CiiAddrMatchHandler_t ciiAddrMatchHandler)
{
    Error_t result = cEcNoError;
    if (ciiAddrMatchId >= PCIE_CII_ADDR_MATCH_NUM)
    {
        Debug_Log(cLogHost, cLogError, ("Pcie CII addr match resource is not enough\n"));
        return cEcInvalidParameter;
    }

    if (ciiAddrMatchHandler == NULL)
    {
        return cEcInvalidParameter;
    }

    gCiiAddrMatchHandler[ciiAddrMatchId] = ciiAddrMatchHandler;
    result = HalPcie_LinkCfgInterceptReg(ciiAddrMatchId, ciiRegAddrMatchCtrlInfo);

    if(ciiRegAddrMatchCtrlInfo.b.addrMatchEn)
    {
        Debug_Log(cLogHost, cLogDebug, ("Enable Pcie CII addr match, match ID is %x, intercepting (%s) function Pcie Reg = (0x%x)\n",
            ciiAddrMatchId, (ciiRegAddrMatchCtrlInfo.b.scope == 1)? "Only VF": "PF & VF" ,ciiRegAddrMatchCtrlInfo.b.matchAddr));
    }
    else
    {
        Debug_Log(cLogHost, cLogDebug, ("Disable Pcie CII addr match, match ID is %x\n", ciiAddrMatchId));
    }

    return result;
}

//-----------------------------------------------------------------------------
//  Private Function Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Cmb init

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
DTCM_CODE static void CmbInit(PciePort_t portId)
{
    if (gHostCmbEnable)
    {
        if (gCmbBufferBase[portId] == 0)
        {
            if (!gCmbBuffAlloc)
            {
                gCmbBuffAlloc = (uint32_t)DDR_AllocBuffer("gCmbBuffAlloc", CMB_BUF_SIZE, CMB_BUF_SIZE);
                MEM_CLR((void *)gCmbBuffAlloc, ALIGN_CEIL(CMB_BUF_SIZE, CMB_BUF_SIZE));
            }
            ASSERT(gCmbBuffAlloc != NULL);
            gCmbBufferBase[portId] = CONVERT_DRAM_ADDR_M7_TO_PHYSICAL_ADDR(gCmbBuffAlloc);
        }
        HalPcie_LinkSetupCmb(portId, true, HIGH32(gCmbBufferBase[portId]), LOW32(gCmbBufferBase[portId]), CMB_BUF_SIZE);
        Debug_Log(cLogHost, cLogDebug, ("CmbInit gCmbBufferBase = 0x%x_%x\n", HIGH32(gCmbBufferBase[portId]), LOW32(gCmbBufferBase[portId])));
    }
    else
    {
        if (gCmbBufferBase[portId] != 0)
        {
            //MEM_FreeBuffer((void *)CONVERT_PHYSICAL_ADDR_TO_DRAM_ADDR_M7(gCmbBufferBase[portId]));
            HalPcie_LinkSetupCmb(portId, false, 0, 0, 0);
            gCmbBufferBase[portId] = 0;
            Debug_Log(cLogHost, cLogDebug, ("CmbInit gCmbBufferBase = 0x%x_%x\n", HIGH32(gCmbBufferBase[portId]), LOW32(gCmbBufferBase[portId])));
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief PMR init

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
DTCM_CODE static void PmrInit(PciePort_t portId)
{
    if (gPmrFeatureEnable)
    {
        //1. allocate ddr memory
        if (gPmrBufferBase[portId] == 0)
        {

            if (!gPmrBuffAlloc)
            {
                gPmrBuffAlloc = (uint32_t)DDR_AllocBuffer("gPmrBuffAlloc", PMR_REG_SIZE, PMR_REG_SIZE);
                MEM_CLR((void *)gPmrBuffAlloc, ALIGN_CEIL(PMR_REG_SIZE, PMR_REG_SIZE));
            }
            ASSERT(gPmrBuffAlloc != NULL);
            gPmrBufferBase[portId] = CONVERT_DRAM_ADDR_M7_TO_PHYSICAL_ADDR(gPmrBuffAlloc);

            Debug_Log(cLogHost, cLogInfo, ("PMRInit bar %d, pmrBufferBase = 0x%x_%x\n", gPmrBarIdx, HIGH32(gPmrBufferBase[portId]), LOW32(gPmrBufferBase[portId])));
        }

        //2. config iATU
        HalPcie_LinkSetupPmr(portId,
                             true,
                             HIGH32(gPmrBufferBase[portId]),
                             LOW32(gPmrBufferBase[portId]),
                             gPmrRegionSize,
                             gPmrBarIdx);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief hot plug handling for dual-ports

    @param[in]  portNumber

    @return     none
**/
//-----------------------------------------------------------------------------
DTCM_CODE static void HandlePcieLevelHigh(uint32_t portId)
{
    if (HalApb_GetRevision() < SOC_REV_B0)
    {
        Clock_CheckPcieRefClkReady(portId);
    }
    PerstRisingEdgeIsr(portId);
    HalAxiMonitor_WarmRestSignalReset(portId);
    HalAxiMonitor_RemapRestSignalReset(portId);

    Debug_Log(cLogHost, cLogInfo, ("Pcie level High\n"));
    Pcie_IntrInit();
    Debug_Log(cLogHost, cLogInfo, ("Port %d Level High Handled.\n", portId));
}

DTCM_CODE static void PortResetHandler(uint32_t portId, HostResetMode_t resetType)
{
    NVMe_PCIe_Reg_Reset();

    gNvmeIfMgr.portReset |= BIT(portId);

    if (cPciePort0 == portId)
    {
        FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
        uint32_t numberOfPf = PCIE_PF_MIN_NUMBER;
        uint32_t numberOfVf = 0;

        if (pFwCfg->pcieFeatureSelect == cMultiPf)
        {
            numberOfPf = NUMBER_OF_HW_PCIE_PF;
        }
        else if ((pFwCfg->pcieFeatureSelect == cSriov) || (Pcie_IsSriovEnable()))
        {
            if (Pcie_IsVfEnable())
            {
                numberOfVf = NUMBER_OF_HW_PCIE_VF;
            }
        }

        for(uint32_t i = 0; i < NUMBER_OF_HW_PCIE_PF; i++)
        {
            if ((cPciePort0 == portId) && (i < numberOfPf))
            {
                Debug_Log(cLogCommon, cLogInfo,("PRH fid:%d\n", i));
                NvmeReset_CommonHandling(i, resetType);
            }

            HalAxiMonitor_SetPFunctionUnpause(i);
        }

        for(uint32_t i = 0; i < NUMBER_OF_HW_PCIE_VF; i++)
        {
            if (i < numberOfVf)
            {
                Debug_Log(cLogCommon, cLogInfo,("PRH fid:%d\n", i + numberOfPf));
                NvmeReset_CommonHandling(i + numberOfPf, resetType);
            }

            HalAxiMonitor_SetVFunctionUnpause(i);
        }
    }
    else if (cPciePort1 == portId)
    {
        NvmeReset_CommonHandling(PCIE_PORT1_PF_FID, resetType);
        HalAxiMonitor_SetVFunctionUnpause(PCIE_PORT1_PF_FID);
    }

    if (gSocRevision >= SOC_REV_B0)
    {
        HalAxiMonitor_PauseOutboundEnable(portId, FALSE);
        HalAxiMonitor_OutBoundReadResponseCtrl(cHotResetReadResponsesHold, FALSE);
        HalAxiMonitor_OutBoundReadResponseCtrl(cFlrReadResponseHold, FALSE);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief PERST Falling Edge handling for dual-ports

    @param[in]  portNumber

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void HandlePcieFallingEdge(uint32_t portId)
{
    Debug_Log(cLogHost, cLogInfo, ("Enter Falling Edge 0x%x \n", portId));
    TRACELOG_RECORD_INFO(cTrPCIeFalling, &portId, 4);

    #if SUPPORT_POWER_DOWN
    if (!smIdlePwrDnDisable)
    {
        smIdlePwrDnDisable = true;
        D_PRINTF("PD disabled\n");
    }
    #endif

    TimerTick_t tick = HalTimer_ReadGlobalTimerTick();
    bool timeout = false;
    uint32_t AxiObPendingTransCntP0;
    uint16_t plpReady;
    uint8_t ResetPHY =false;
    uint64_t timems = 0;
#if 1

    do
    {
        if (!HalClock_IsPcieRefCkRdy(cPciePort0) && !ResetPHY)
        {
            Debug_Log(cLogHost, cLogInfo, ("Switch Pcie use AltClk:%d\n", HalClock_IsPcieRefCkRdy(cPciePort0)));
            useAltClock();
            ResetPHY =true;
        }
        if (PLP_GET_STATUS(_CPU_FUNC_) == PLP_DISCHARGE)
        {
            Debug_Log(cLogHost, cLogInfo, ("GET PLOSS timems:%d\n",U64_TO_U32_L(timems)));
#if 0
            while(1)
            {
                plpReady=0;
                for(int i=0;i<10;i++){
                    if(smPlpCoreStat[i]) plpReady|=(1<<i);
                }
                if(plpReady!=plpReadyOld){
                    D_PRINTF("-%4X\n",plpReady);
                    plpReadyOld=plpReady;
                }else if(plpReady==0x2FF){
                    break;
                }

                HalCpu_DelayUsec(100);      // change to slow polling (per 100us)
            }
#endif

            CleanAllHwll();
            return;
        }
        AxiObPendingTransCntP0 = GetAxiObPendingTransCntP0();
        if ((AxiObPendingTransCntP0 & 0xFFFF) == 0) // && (HalTimer_GetElapsedTimeMsec(tick) > PCIe_CNT_WAITPLP_MS))
        {
            break;
        }
        HalCpu_DelayUsec(100);
    } while ((timems = HalTimer_GetElapsedTimeMsec(tick)) < PCIe_CNT_TIMEOUT_MS);

    timems = HalTimer_GetElapsedTimeMsec(tick);
    Debug_Log(cLogHost, cLogInfo, ("PCIe timems:%d\n", U64_TO_U32_L(timems)));
    if(AxiObPendingTransCntP0!=0 && timems >= PCIe_CNT_TIMEOUT_MS)
    {
        Debug_Log(cLogHost, cLogInfo, ("PCIe cnt timeout error\n"));
        HalNvme_DebugDump(Debug_Printf, cDumpAxiMonitor);
        ASSERT(0);
    }
#endif

    if (cPciePort0 == portId)
    {
        PcieFeaturePerstFailingHandler();
    }

    PortResetHandler(portId, cPcieResetFallingEdge);
    if (HalPcie_PhyIsPerstFwReset(portId))
    {
        rClockAndPll.analogControl1.b.SEL_CLKDIG_DIV2 = 3; // R10112000 0:div by 1 (40MHz)  3:div by 8 (5MHz)
        HalCpu_DelayUsec(15);
        HalClock_PcieButtonReset(portId);
    }
    D_PRINTF("PCIE.%x\n", rUmctl2Mp.pstat.all);
    Debug_Log(cLogHost, cLogInfo, ("Port %d Falling Edge Handled.\n", portId));
}

//-----------------------------------------------------------------------------
/**
    @brief PERST Rising Edge handling for dual-ports

    @param[in]  portNumber

    @return     none
**/
//-----------------------------------------------------------------------------
DTCM_CODE static void HandlePcieRisingEdge(uint32_t portId)
{
    Debug_Log(cLogHost, cLogInfo, ("[Bert] Pcie Rising Edge.\n"));
    Update_Telemetry_Rst_Info(cPcieWarmReset, FALSE);
    if (HalApb_GetRevision() < SOC_REV_B0)
    {
        Clock_CheckPcieRefClkReady(portId);
    }
    PerstRisingEdgeIsr(portId);

    uint32_t cnt  = HalNvme_BsrmGetCiabmCount();
    if (NUMBER_OF_HW_IO_CMD != cnt)
    {
        Debug_Log(cLogHost, cLogInfo, ("Port %d Rising Edge command not complete(%d)total active(%d).\n", portId, (NUMBER_OF_HW_IO_CMD-cnt), gNvmeIfMgr.activeCmdCnt));
    }

    TimerTick_t tick = HalTimer_ReadGlobalTimerTick();
    uint32_t timeOutUsec = 10;
    bool timeout = FALSE;
    while (!(HalPcie_LinkIsDataLinkLayerUp(portId)))
    {
        if (HalTimer_GetElapsedTimeUsec(tick) > (timeOutUsec))
        {
            timeout = TRUE;
            break;
        }
    }
    if (timeout)
    {
        Debug_Log(cLogHost, cLogInfo, ("Port %d Rising Edge link timeout within %dus .\n", portId, timeOutUsec));
    }

    //HalAxiMonitor_WarmRestSignalReset(portId);
    Pcie_IntrInit();
    Debug_Log(cLogHost, cLogInfo, ("Port %d Rising Edge Handled.\n", portId));
    TRACELOG_RECORD_INFO(cTrPCIeRising, &portId, 4);

    if (Send_FW_Boot_Req())
    {
        Debug_Log(cLogCommon, cLogInfo, ("RisingEdg, Handled for FW Boot.\n"));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief PCIe LINK_REQ_RST_NOT Signal handling for dual-ports

    @param[in]  portNumber

    @return     none
**/
//-----------------------------------------------------------------------------
DTCM_CODE static void HandlePcieLinkReqRstNot(uint32_t portId)
{
    PcieInterrupt_t pcieInterrupt;
    #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    NvmeSdb_t sdb = {.PID = portId};
    #endif
    pcieInterrupt.all = 0;
    pcieInterrupt.b.LinkReqRstNot = 1;
    pcieInterrupt.b.SmlhReqRstNot = 1;
    HalPcie_IrqClrPcieIntrStatus(pcieInterrupt, portId);

    if (gNvmeIfMgr.resetInProgress)
    {
        Debug_Log(cLogHost, cLogInfo, ("Port %d LINK_REQ_RST_NOT Signal in progress.\n", portId));
        return;
    }

    Debug_Log(cLogHost, cLogInfo, ("Port %d LINK_REQ_RST_NOT Signal handling.\n", portId));

    gNvmeIfMgr.resetInProgress = true;
    // workaround for HW miss report 8c error ssdd-21606
    gNvmeIfMgr.startTick = HalTimer_ReadGlobalTimerTick();

    PortResetHandler(portId, cPcieLinkDownInterrupt);
    #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    UpdatePersistentHardwareEvent(cPCIE_LINK_STS, &sdb);
    PersistenEvent_LinkUp_OneTime = FALSE;
    #endif

}

//-----------------------------------------------------------------------------
/**
    @brief PCIe Hot reset/Link Disable handling

    @param[in]  portNumber

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void HandleHotResetLinkDisable(uint32_t portId)
{
    bool timeout = false;
    AxiMonObPcieRwCounter_t outboundPcieRwCnt = {0};
    PcieInterrupt_t pcieInterrupt;
    #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    NvmeSdb_t sdb = {.PID = portId};
    #endif

    #if SUPPORT_POWER_DOWN
    if (!smIdlePwrDnDisable)
    {
        smIdlePwrDnDisable = true;
        D_PRINTF("PD disabled\n");
    }
    #endif

    pcieInterrupt.all = 0;
    pcieInterrupt.b.LtssmHrDbDet  = 1;
    pcieInterrupt.b.LinkReqRstNot = 1;
    pcieInterrupt.b.SmlhReqRstNot = 1;
    HalPcie_IrqClrPcieIntrStatus(pcieInterrupt, portId);

#if 1
    if (PLP_GET_STATUS(_CPU_FUNC_) == PLP_DISCHARGE)
    {
        Debug_Log(cLogHost, cLogInfo, ("skipHrld\n"));
        return;
    }
#endif

    if (gNvmeIfMgr.resetInProgress)
    {
        return;
    }

    gNvmeIfMgr.resetInProgress = true;
    gNvmeIfMgr.startTick = HalTimer_ReadGlobalTimerTick();

    PortResetHandler(portId, cPcieLinkDownInterrupt);
    #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    UpdatePersistentHardwareEvent(cPCIE_LINK_STS, &sdb);
    PersistenEvent_LinkUp_OneTime = FALSE;
    #endif

    Mrvl_WaitUntil(((outboundPcieRwCnt.all = GetAxiMonObPcieRwCounter(portId)) == 0), 1000000, &timeout);
    if (timeout)
    {
        Debug_Log(cLogHost, cLogError, ("OB Pcie R/W cnt is not zero r = 0x%x, w =0x%x \n", outboundPcieRwCnt.b.OutboundPcieAxiRdCnt, outboundPcieRwCnt.b.OutboundPcieAxiWrCnt));
    }

    Debug_Log(cLogHost, cLogInfo, ("Port %d Hot Reset or Link Disable.\n", portId));

}

//-----------------------------------------------------------------------------
/**
    @brief PCIe physical function FLR for dual-ports

    @param[in]  portNumber

    @return     none
**/
//-----------------------------------------------------------------------------
DTCM_CODE static void HandlePciePFlr(uint32_t portId)
{
    uint64_t pfFlrIntrStatus = HalPcie_IrqGetFlrPfIntrStatus();
    if(pfFlrIntrStatus)
    {
        #if SUPPORT_PCIE_SIG  //PCIe Sig Gen5 Workaround
        //Debug_Log(cLogHost, cLogInfo, ("[DBG] FLR Start 0 : %X\n", rPciePfX4.pciePfX4DeviceControlDeviceStatus.b.PCIE_CAP_INITIATE_FLR));
        rPciePfX4.pciePfX4DeviceControlDeviceStatus.b.PCIE_CAP_INITIATE_FLR = 0;
        #endif
        HalPcie_IrqClrFlrPfIntrStatus(pfFlrIntrStatus);
        if (pfFlrIntrStatus != 0)
        {
            uint32_t pfStatus[FUNCEN_FLAG_ARRAY_SIZE] = {0};
            pfStatus[0] = GET_B31_00(pfFlrIntrStatus);
            pfStatus[1] = GET_B63_32(pfFlrIntrStatus);
            for(uint32_t i = 0; i < sizeof(pfStatus) / sizeof(uint32_t); i++)
            {
                uint32_t tmpPfStatus = pfStatus[i];
                while(tmpPfStatus != 0)
                {
                    uint32_t funId = 31 - __clz(tmpPfStatus);
                    tmpPfStatus &= ~BIT(funId);
                    funId += i * 32;
                    Debug_Log(cLogHost, cLogInfo, ("HandlePciePFlr funId: %x \n",funId));
                    NvmeReset_CommonHandling(funId, cFunctionLevelReset);
                    HalAxiMonitor_SetPFunctionUnpause(funId);
                    if (Pcie_IsSriovEnable() && (funId == 0))
                    {
                        if (Pcie_IsVfEnable())
                        {
                            gNvmeIfMgr.vfCompleteCnt = 0;
                            for(uint32_t vfunId = 1; vfunId <= NUMBER_OF_HW_PCIE_VF; vfunId++)
                            {
                                Debug_Log(cLogHost, cLogDebug, ("HandlePcieVFlr funId: %x \n",vfunId));
                                NvmeReset_CommonHandling(vfunId, cFunctionLevelReset);
                                HalAxiMonitor_SetVFunctionUnpause(vfunId-1);
                            }
                        }
                        else
                        {
                            gNvmeIfMgr.vfCompleteCnt = BITS_U32(NUMBER_OF_HW_PCIE_VF-1,0);
                        }
                    }
                }
            }
        }
        //gNvmeIfMgr.resetType = cFunctionLevelReset;

    }
}
//-----------------------------------------------------------------------------
/**
    @brief PCIe virtual function FLR for dual-ports

    @param[in]  portNumber

    @return     none
**/
//-----------------------------------------------------------------------------
DTCM_CODE static void HandlePcieVFlr(uint32_t portId)
{
    uint32_t vfFlrIntrStatus = HalPcie_IrqGetFlrVfIntrStatus();
    if(vfFlrIntrStatus)
    {
        if (!(HalApb_GetRevision() >= SOC_REV_B0))
        {
            HalPcie_IrqClrFlrVfIntrStatus(vfFlrIntrStatus);
        }
        while (vfFlrIntrStatus != 0)
        {
            uint32_t funId = 31 - __clz(vfFlrIntrStatus);
            Debug_Log(cLogHost, cLogInfo, ("virtual FLR handling for vfunId: %d \n",funId));
            vfFlrIntrStatus &= ~BIT(funId);
            if (HalApb_GetRevision() >= SOC_REV_B0)
            {
                HalPcie_IrqEnFlrVfIntr(0, funId);
            }

            if (NVMe_GetResetType(funId+1, cCurrentReset) == cVfFunctionLevelReset)
            {
                continue;
            }
            //NvmeReset_CommonHandling(funId + 1, cFunctionLevelReset); //virtual function Id is 0's based
            NvmeReset_CommonHandling(funId + 1, cVfFunctionLevelReset); //virtual function Id is 0's based
            HalAxiMonitor_SetVFunctionUnpause(funId);
            if (HalApb_GetRevision() >= SOC_REV_B0)
            {
                HalTimer_DelayUsec(1);
                HalPcie_SetVfFlrDone(funId + 1);
            }
        }
    }
    Debug_Log(cLogHost, cLogInfo, ("Port %d, Intr: %8x, virtual FLR handled.\n", portId, vfFlrIntrStatus));
}

//-----------------------------------------------------------------------------
/**
    @brief PCIe Vital Product Data for dual-ports

    @param[in]  portNumber

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void HandlePcieVPD(uint32_t portId)
{
    uint64_t pfVpdIntrStatus = HalPcie_IrqGetVpdPfIntrStatus();

    if(pfVpdIntrStatus)
    {
        HalPcie_InitVpdData();
        HalPcie_IrqClrVpdPfIntrStatus(pfVpdIntrStatus);
        HalPcie_IrqSetVpdFlag((PciePort_t)portId);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Pcie Error Interrupt

    @param[in]  portNumber

    @return     none
**/
//-----------------------------------------------------------------------------
DTCM_CODE static void HandlePcieError(uint32_t portId)
{
    uint32_t errorStatus = HalPcie_IrqGetPcieErrorInterrupt(portId);
    #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    uint32_t pcieCorrErrStatus = ((portId == cPciePort0) ? (rPciePfX4.pciePfX4CorrErrStatusOff.all) : (rPciePfX2.pciePfX2CorrErrStatusOff.all));
    uint32_t pcieCorrErrMask = ((portId == cPciePort0) ? (rPciePfX4.pciePfX4CorrErrMaskOff.all) : (rPciePfX2.pciePfX2CorrErrMaskOff.all));
    uint32_t pcieUncorrErrStatus = ((portId == cPciePort0) ? (rPciePfX4.pciePfX4UncorrErrStatusOff.all) : (rPciePfX2.pciePfX2UncorrErrStatusOff.all));
    uint32_t pcieUncorrErrMask = ((portId == cPciePort0) ? (rPciePfX4.pciePfX4UncorrErrMaskOff.all) : (rPciePfX2.pciePfX2UncorrErrMaskOff.all));
    uint32_t pcieUncorrErrSev = ((portId == cPciePort0) ? (rPciePfX4.pciePfX4UncorrErrSevOff.all) : (rPciePfX2.pciePfX2UncorrErrSevOff.all));
    NvmeSdb_t sdb = {.PID = portId};
    #endif

    if(errorStatus)
    {
        HalPcie_IrqClrPcieErrorInterrupt(errorStatus, portId);
        PcieErrCountError(portId, errorStatus);
        Debug_Log(cLogCommon, cLogInfo, ("[PErr] %x \n", errorStatus));
        #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
        if (pcieCorrErrStatus)
        {
            UpdatePersistentHardwareEvent(cPCIE_CORR, &sdb);
            Update_PCIe_CorErr_Sts(pcieCorrErrStatus);
            if (portId == cPciePort0)
            {
                rPciePfX4.pciePfX4CorrErrStatusOff.all = ((pcieCorrErrStatus) & (pcieCorrErrMask));
            }
            else
            {
                rPciePfX2.pciePfX2CorrErrStatusOff.all = ((pcieCorrErrStatus) & (pcieCorrErrMask));
            }
        }

        if ((pcieUncorrErrStatus) & (~pcieUncorrErrSev))
        {
            UpdatePersistentHardwareEvent(cPCIE_UNC_NON_FATAL, &sdb);
            if (portId == cPciePort0)
            {
                rPciePfX4.pciePfX4UncorrErrStatusOff.all = ((pcieUncorrErrStatus) & (~pcieUncorrErrSev) & (pcieUncorrErrMask));
            }
            else
            {
                rPciePfX2.pciePfX2UncorrErrStatusOff.all = ((pcieUncorrErrStatus) & (~pcieUncorrErrSev) & (pcieUncorrErrMask));
            }
        }

        if ((pcieUncorrErrStatus) & (pcieUncorrErrSev))
        {
            UpdatePersistentHardwareEvent(cPCIE_UNC_FATAL, &sdb);
            if (portId == cPciePort0)
            {
                rPciePfX4.pciePfX4UncorrErrStatusOff.all = ((pcieUncorrErrStatus) & (pcieUncorrErrSev) & (pcieUncorrErrMask));
            }
            else
            {
                rPciePfX2.pciePfX2UncorrErrStatusOff.all = ((pcieUncorrErrStatus) & (pcieUncorrErrSev) & (pcieUncorrErrMask));
            }
        }
        #endif
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Cii Addr Match Handle.

    @param[in]  intrId    Pcie interrupt Id from PcieIntrId_t

    @return     None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void HandleCiiAddrMatch(uint32_t intrId)
{
    PcieInterrupt_t pcieInterrupt;
    pcieInterrupt.all = 0;
    uint32_t ciiAddrMatchId;

    if ((intrId < cPcieCiiIntMatch0) || (intrId > cPcieCiiIntMatch7))
    {
        return;
    }

    ciiAddrMatchId = intrId - cPcieCiiIntMatch0;

    pcieInterrupt.all |= BIT(PCIE_CII_INT_MATCH_0_REG_OFFSET + (intrId - cPcieCiiIntMatch0));    //CII Int match 0 enable bit is bit 16
    HalPcie_IrqClrPcieIntrStatus(pcieInterrupt, cPciePort0);

    if(gCiiAddrMatchHandler[ciiAddrMatchId] != NULL)
    {
        gCiiAddrMatchHandler[ciiAddrMatchId](ciiAddrMatchId);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Count PCIe error.

    @param[in]  portIndex        PCIe port index
    @param[in]  pcieErrorStatus  PCIe error status

    @return                      None
**/
//-----------------------------------------------------------------------------
DTCM_CODE static void PcieErrCountError(uint32_t portIndex, uint32_t pcieErrorStatus)
{
    uint32_t errStatus = (pcieErrorStatus & 0x7FFFFF);
    uint8_t errBit = 0;

    while (errStatus != 0)
    {
        errBit = 31-__clz(errStatus);
        pcieError[portIndex][errBit]++;
        errStatus &= (~BIT(errBit));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie Supported capability

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
DTCM_CODE ATTR_ALWAYS_INLINE static void SetupCapability(PciePort_t portId)
{
    #if 1  // Device property
    DeviceProperty_t* pDeviceproperty;
    #endif

    // 1, Setup PCI capability
    //HalPcie_LinkSetupPciePmCap(portId);                           // Setup PCI power management capability
    //SetupPxCap(portId);                                           // Setup PCIe capability
    //HalPcie_LinkSetupMsixCap(NUMBER_OF_SUPPORTED_MSIX_TS, portId);// Setup MSI-X capability
    PxCapAttr_t pxCapAttr = {0};
    PciePortType_t pciePortType = HalApb_GetGpioLatchInputValue(cPin7);
    #if CO_SUPPORT_VIRTUALIZATION
    uint32_t numberOfQueue = Nvme_GetNumberOfQueuePerFunc(0, true);
    #else
    uint32_t numberOfQueue = Nvme_GetNumberOfQueuePerFunc();
    #endif
    NvmeDoorBellStrideSize_t nvmeDstrd = Nvme_GetMaxDstrd();

    switch (pciePortType)
    {
        case cPcieSinglePort:
            if (HW_TYPE == HW_TYPE_FPGA)
            {
                pxCapAttr.speed = cPcieGen1;
                pxCapAttr.width = cPcieLaneX2;
            }
            else
            {
                #if 1  // Device property
                if (HalCpu_GetClusterId() == cCluster2)
                {
                    pDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR;
                }
                else
                {
                    pDeviceproperty = (DeviceProperty_t*) HW_DDR_R8DP_ADDR;
                }
                pxCapAttr.speed = pDeviceproperty->functionalityOption.hostIFSpeed;
                pxCapAttr.width = pDeviceproperty->functionalityOption.pcieLanesNum;
                #else
                pxCapAttr.speed = cPcieGen5;
                pxCapAttr.width = cPcieLaneX4;
                #endif
            }
            break;

        case cPcieDualPort:
            pxCapAttr.speed = cPcieGen3;
            pxCapAttr.width = cPcieLaneX2;
            break;

        default:
            pxCapAttr.speed = cPcieGen1;
            pxCapAttr.width = cPcieLaneX1;
            break;
    }

    HalPcie_LinkSetupPciePmCap(portId);
    HalPcie_LinkSetupMsiCap(TRUE, portId);
    HalPcie_LinkSetupPxCap(pxCapAttr,portId);
    if (HW_TYPE == HW_TYPE_FPGA)
    {
        HalPcie_SetLinkWidthForFpga();
    }
    HalPcie_LinkSetupMsixCap(numberOfQueue,portId, nvmeDstrd);
    //HalPcie_LinkSetupVpdCap(portId);

    //2, Setup PCIe Enhanced capability
    #if 0  //Vail
    HalPcie_LinkSetupAerCap(portId);//setup Advanced Error Reporting(AER) capability
    HalPcie_LinkSetupDevSn(portId);
    HalPcie_LinkSetupPwrBudget(portId);
    HalPcie_LinkSetupAri();
    HalPcie_LinkSetup2ndPcie(portId);
    HalPcie_LinkSetupPhyLayer16Gts(portId);
    HalPcie_LinkSetupPcieConfigForMargining(portId);
    HalPcie_LinkSetupPcieExtCapHdr();

    if(Pcie_IsSriovEnable())
    {
        HalPcie_LinkSetupSriovCap(NUMBER_OF_HW_PCIE_VF, NUMBER_OF_HW_PCIE_VF, NUMBER_OF_SUPPORTED_MSIX_TS, portId, nvmeDstrd);//Setup Sriov
    }

    HalPcie_LinkSetupPcieExtCap(portId);
    HalPcie_LinkSetupLtrCap(portId);
    HalPcie_LinkSetupL1SubStateCap(cPciPmL11Support, c2usLtc, portId);
//    HalPcie_LinkSetupDpa(portId);
//    HalPcie_LinkSetupLnr(portId);
    HalPcie_LinkSetupRas(portId);
    HalPcie_LinkSetupRasdp(portId);
    HalPcie_LinkSetupDlink(portId);
    #else  //XD8g
    HalPcie_LinkSetupAerCap(portId);//offset 0x100  //setup Advanced Error Reporting(AER) capability
    HalPcie_LinkSetupDevSn(portId);//offset 0x148
    HalPcie_LinkSetup2ndPcie(portId);//offset 0x178
    HalPcie_LinkSetupLtrCap(portId);//offset 0x2C4
    HalPcie_LinkSetupDlink(portId);//offset 0x44C
    HalPcie_LinkSetupPhyLayer16Gts(portId);//offset 0x198
    HalPcie_LinkSetupPcieExtCapHdr();//offset 0x1D4
    HalPcie_LinkSetupPcieConfigForMargining(portId);//offset 0x1BC
    HalPcie_LinkSetupPcieExtCap(portId);//offset 0x238

    if (Pcie_IsSriovEnable())
    {
        HalPcie_LinkSetupAri();                     // sriov
        HalPcie_LinkSetupSriovCap(NUMBER_OF_HW_PCIE_VF, NUMBER_OF_HW_PCIE_VF, NUMBER_OF_SUPPORTED_MSIX_TS, portId, nvmeDstrd);//Setup Sriov
    }
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Pcie Cii setup

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void Pcie_CiiSetup(void)
{
    if(Pcie_IsSriovEnable())
    {
        Pcie_CiiInterceptVfPcieMsixCapReg();
    }
    // Currently Mark for CA1 pass
    Pcie_CiiInterceptBar0CheckBusChange();
}

//-----------------------------------------------------------------------------
/**
    @brief Pcie Cii intercept virtual function Msix Capability Register

    @param[in]  none

    @return     Error_t    cEcOutOfResources: Cii addr match resource run out
                           cEcNoError: CII intercept Vf Pcie Msi Cap register success
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t Pcie_CiiInterceptVfPcieMsixCapReg(void)
{
    Error_t result;

    PcieCiiAddrMatchCtrlInfo_t ciiRegAddrMatchCtrlInfo = {0};

    ciiRegAddrMatchCtrlInfo.b.matchAddr = 0xB0;
    ciiRegAddrMatchCtrlInfo.b.scope = cPcieCiiVfsOnly;
    ciiRegAddrMatchCtrlInfo.b.addrMatchEn = ENABLE;
    result = Pcie_CfgInterceptReg(0, ciiRegAddrMatchCtrlInfo, Pcie_CiiOverrideVfPcieMsixTblSize);

    return result;
}

DRAM_CODE static Error_t Pcie_CiiInterceptBar0CheckBusChange(void)
{
    Error_t result;

    PcieCiiAddrMatchCtrlInfo_t ciiRegAddrMatchCtrlInfo = {0};

    ciiRegAddrMatchCtrlInfo.b.matchAddr = 0x10;
    ciiRegAddrMatchCtrlInfo.b.scope = cPcieCiiVfsAndPfs;
    ciiRegAddrMatchCtrlInfo.b.addrMatchEn = ENABLE;
    result = Pcie_CfgInterceptReg(1, ciiRegAddrMatchCtrlInfo, Pcie_CiiCheckBar0BusChange);      // also use entry#0

    return result;
}
//-----------------------------------------------------------------------------
/**
    @brief Override Pcie Virtual Function Msix table size field after Cii module intercepted Msix Capability Register

    @param[in]  ciiAddrMatchId    Cii Address match id

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void Pcie_CiiOverrideVfPcieMsixTblSize(uint32_t ciiAddrMatchId)
{
    PcieCiiHdr0_t ciiHeader0;
    PcieCiiHdr2_t ciiHeader2;
    uint32_t overrideData;
    uint32_t regValue;
    uint32_t pciMsiCapOffset = 0xB0;

    ciiHeader0.all = HalPcie_LinkCiiGetTlpHeaderInfo(cPcieCiiHdr0);
    ciiHeader2.all = HalPcie_LinkCiiGetTlpHeaderInfo(cPcieCiiHdr2);

    if (ciiHeader0.b.hdrVfActive)
    {
        if (ciiHeader0.b.dv)  //CfgWr
        {
            //Current Fw does not do any modification to CfgWr
            overrideData = HalPcie_LinkCiiGetTlpPayload();
            HalPcie_LinkCiiOverride(overrideData, cPciePktCmplSc);
        }
        else  //CfgRd
        {
            regValue = HalPcie_LinkGetVfsReg(ciiHeader0.b.hdrVfNum, pciMsiCapOffset);
            #if CO_SUPPORT_VIRTUALIZATION
            uint32_t numberOfQueue = Nvme_GetNumberOfQueuePerFunc((ciiHeader0.b.hdrVfNum + 1), true);
            if (numberOfQueue)
            {
                overrideData = BIT_FIELD_WR(regValue, numberOfQueue - 1, BITS_U32(26, 16), 16);
            }
            else
            {
                overrideData = BIT_FIELD_WR(regValue, 0, BITS_U32(26, 16), 16);
            }
            #else
            overrideData = BIT_FIELD_WR(regValue, Nvme_GetNumberOfQueuePerFunc() - 1, BITS_U32(26, 16), 16);
            #endif
            HalPcie_LinkCiiOverride(overrideData, cPciePktCmplSc);
        }

        Debug_Log(cLogHost, cLogInfo, ("Vf (%d), Pcie Reg (0x%x, value = 0x%x) is override with value (0x%x) \n",
        ciiHeader0.b.hdrVfNum, ciiHeader2.b.hdrAddr,regValue, overrideData));
    }
    else
    {
        Debug_Log(cLogHost, cLogError, ("The intercept Pcie Reg is not Vf Pcie Reg\n"));
    }
}

DRAM_CODE static void Pcie_CiiCheckBar0BusChange(uint32_t ciiAddrMatchId)
{
    PcieCiiHdr0_t ciiHeader0;
    PcieCiiHdr1_t ciiHeader1;
    //PcieCiiHdr2_t ciiHeader2;
    uint32_t overrideData;
    MsgMi_t  pMsg = {0};

    ciiHeader0.all = HalPcie_LinkCiiGetTlpHeaderInfo(cPcieCiiHdr0);
    ciiHeader1.all = HalPcie_LinkCiiGetTlpHeaderInfo(cPcieCiiHdr1);
    //ciiHeader2.all = HalPcie_LinkCiiGetTlpHeaderInfo(cPcieCiiHdr2);

    //if (ciiHeader0.b.hdrVfActive)
    {
        if (ciiHeader0.b.dv)    //CfgWr
        {
            overrideData = HalPcie_LinkCiiGetTlpPayload();
            if (!ciiHeader0.b.hdrVfActive){             // only for pf
                if(gCurrBusNum!=ciiHeader1.b.busNum){
                    gCurrBusNum=ciiHeader1.b.busNum;
                    // D_PRINTF("new bus#%2Xh\n",gCurrBusNum);
                    // to send MCTP Discovery Notify message ...
                    pMsg.hdr.b.opCode   = cExtraOpMiAdmin;
                    pMsg.msgType        = 0x05; // MCTP Discovery Notify
                    //AdminExtra_SendBackMiMessage(&pMsg);
                }
            }
        }
        else                    //CfgRd
        {
            if (ciiHeader0.b.hdrVfActive){              // vf bar0 should be 0
                overrideData = 0;
            }else{
                overrideData = rPciePfX4.pciePfX4Bar0[0].all;
            }
        }
        HalPcie_LinkCiiOverride(overrideData, cPciePktCmplSc);
    }
    if (ciiHeader0.b.dv)
    {
        D_PRINTF("cii%d %c bar=%8X %3X\n",ciiAddrMatchId,ciiHeader0.b.dv?'w':'r',overrideData,ciiHeader1.b.busNum);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Setup Pci Express extended capability

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
//ATTR_ALWAYS_INLINE static void SetupPxCap(PciePort_t portId)
//{
//    PxCapAttr_t pxCapAttr;
//
//    if(portId == cPciePort0)
//    {
//        // Setup Pcie lane width
//        // When dual-port is used, the pcie lane should be a half
//        pxCapAttr.width = cPcieLaneX4;
//
//        // Setup Pcie speed
//        pxCapAttr.speed = PCIE_GEN;
//
//        // Select aspm support
//        pxCapAttr.aspmSupport = cNoAspmSupported;
//
//        // enable or disable clock power management
//        pxCapAttr.clkPowerManagement = false;
//
//        // select support or not support ltr
//        pxCapAttr.ltrSupport = false;
//    }
//    else //(portId == cPciePort1)
//    {
//        // Setup Pcie lane width
//        pxCapAttr.width = cPcieLaneX2;
//
//        // Setup Pcie speed
//        pxCapAttr.speed = cPcieGen4;
//
//        // Select aspm support
//        pxCapAttr.aspmSupport = cNoAspmSupported;
//
//        // enable or disable clock power management
//        pxCapAttr.clkPowerManagement = false;
//
//        // select support or not support ltr
//        pxCapAttr.ltrSupport = false;
//
//    }
//
//    HalPcie_LinkSetupPxCap(pxCapAttr, portId);
//}

//-----------------------------------------------------------------------------
/**
    @brief Register Pcie interrupt service routine function

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
//static void RegisterPcieIsr(void)
//{
//    Pcie_IrqRegisterIsr(cPerst0LevelHigh, cPciePerstIntr, Perst0LevelHighIsr, false);
//    Pcie_IrqRegisterIsr(cPerst0RisingEdge, cPciePerstIntr, Perst0RisingEdgeIsr, true);
//    Pcie_IrqRegisterIsr(cPerst0FallingEdge, cPciePerstIntr, Perst0FallingEdgeIsr, true);
//    Pcie_IrqRegisterIsr(cPerst1RisingEdge, cPciePerstIntr, Perst1RisingEdgeIsr, false);
//    Pcie_IrqRegisterIsr(cPerst1FallingEdge, cPciePerstIntr, Perst1FallingEdgeIsr, false);
//
//    //HalIrq_RegisterHandler(irqId, (IrqHandler_t)Pcie_IrqPerstIrqHandler, ENABLE);
//
//    // Port 0 interrupt init
//    Pcie_IrqRegisterIsr(cFlrPf, cPciePort0Intr, FlrPfIsr, false);
//    Pcie_IrqRegisterIsr(cLinkReqRstNot, cPciePort0Intr, LinkReqRstNotIsr, false);
//    Pcie_IrqRegisterIsr(cPmeTurnOffMessage, cPciePort0Intr, PmeTurnOffMessageIsr, false);
//    Pcie_IrqRegisterIsr(cVpd, cPciePort0Intr, VpdIsr, false);
//    Pcie_IrqRegisterIsr(cFlrVf, cPciePort0Intr, FlrVfIsr, false);
//    Pcie_IrqRegisterIsr(cLtssmExitFromL1, cPciePort0Intr, LtssmExitL1Isr, false);
//    Pcie_IrqRegisterIsr(cLtssmTransitionToL1, cPciePort0Intr, LtssmEnterL1Isr, false);
//
//    HalIrq_RegisterHandler(cIrqPciePort0, (IrqHandler_t)Pcie_IrqPort0PcieIrqHandler, ENABLE);
//
//
//    // Port 1 interrupt init
//}

//-----------------------------------------------------------------------------
/**
    @brief PERST# Level High ISR

    @param[in]  param    param is not used temporarily

    @return     none
**/
//-----------------------------------------------------------------------------
//static void Perst0LevelHighIsr(uint32_t param)
//{
//    // Button reset Pcie controller
//    HalClock_PcieButtonReset(cPciePort0);
//
//    // Reset Pcie link
//
//    Pcie_LinkInit(cPciePort0);
//}

//-----------------------------------------------------------------------------
/**
    @brief Pcie PERST# rising edge ISR

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
DTCM_CODE static void PerstRisingEdgeIsr(PciePort_t portId)
{
    HalClock_PcieButtonReset(portId);
    //Pcie_PhyOneTimeInit();   // move to ORDER_PCIE

    //PCIeX4MacInit();
    Pcie_LinkInit(portId);
}

//-----------------------------------------------------------------------------
/**
    @brief Pcie Port 0 PERST# falling edge ISR

    @param[in]  param    param is not used temporarily

    @return     none
**/
//-----------------------------------------------------------------------------
//static void Perst0FallingEdgeIsr(uint32_t param)
//{
//    HalClock_PcieButtonReset(cPciePort0);
//}

//-----------------------------------------------------------------------------
/**
    @brief Pcie Port 1 PERST# rising edge ISR

    @param[in]  param    param is not used temporarily

    @return     none
**/
//-----------------------------------------------------------------------------
//static void Perst1RisingEdgeIsr(uint32_t param)
//{
//    //#ifndef FPGA
//    HalClock_PcieButtonReset(cPciePort1);
//
//    //PCIeX2MacInit();
//    Pcie_LinkInit(cPciePort1);
//}

//-----------------------------------------------------------------------------
/**
    @brief Pcie Port 1 PERST# falling edge ISR

    @param[in]  param    param is not used temporarily

    @return     none
**/
//-----------------------------------------------------------------------------
//static void Perst1FallingEdgeIsr(uint32_t param)
//{
//    //#ifndef FPGA
//    HalClock_PcieButtonReset(cPciePort1);
//}

//-----------------------------------------------------------------------------
/**
    @brief Pcie function level reset physical function ISR

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
//static void FlrPfIsr(uint32_t portId)
//{
//    PcieInterrupt_t clrInterruptStatus;
//    uint32_t funId;
//    Error_t result;
//
//    clrInterruptStatus.b.FlrPf = 1;
//    HalPcie_IrqClrPcieIntrStatus(clrInterruptStatus, (PciePort_t)portId);
//
//    if((PciePort_t)portId == cPciePort0)
//    {
//        uint16_t pfFlrIntrSts = HalPcie_IrqGetFlrPfIntrStatus();
//
//        HalPcie_IrqClrFlrPfIntrStatus(pfFlrIntrSts);
//
//        while(pfFlrIntrSts)
//        {
//            funId = 31-__clz(pfFlrIntrSts);
//            pfFlrIntrSts &= ~BIT(funId);
//
//            result = HalPcie_SetPfFlrDone(funId, (PciePort_t)portId);
//            if(result != cEcNoError)
//            {
//                Debug_Log(cLogHost, cLogError, ("Flr Failed, Port 0 funId = %x\n", funId));
//            }
//        }
//    }
//    else // (PciePort_t)portId == cPciePort1
//    {
//        result = HalPcie_SetPfFlrDone(0, (PciePort_t)portId);
//        if(result != cEcNoError)
//        {
//            Debug_Log(cLogHost, cLogError, ("Flr Failed, Port 1 funId = 0\n"));
//        }
//    }
//
//    //write handler here
//
//}

//-----------------------------------------------------------------------------
/**
    @brief Pcie LINK_REQ_RST_NOT Signal ISR

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
//static void LinkReqRstNotIsr(uint32_t portId)
//{
//    PcieInterrupt_t clrInterruptStatus;
//
//    clrInterruptStatus.b.LinkReqRstNot = 1;
//    HalPcie_IrqClrPcieIntrStatus(clrInterruptStatus, (PciePort_t)portId);
//
//    Pcie_LinkConfig((PciePort_t)portId);
//
//    //write handler here
//
//}

//-----------------------------------------------------------------------------
/**
    @brief Pcie PME_TURNOFF MSG Received ISR

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
//static void PmeTurnOffMessageIsr(uint32_t portId)
//{
//    PcieInterrupt_t clrInterruptStatus;
//
//    clrInterruptStatus.b.PmeTurnOffMessage = 1;
//    HalPcie_IrqClrPcieIntrStatus(clrInterruptStatus, (PciePort_t)portId);
//
//    HalPcie_LinkReadyToSendPmEnterL23(true, (PciePort_t)portId);
//}

//-----------------------------------------------------------------------------
/**
    @brief Pcie Vital Product Data ISR

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
//static void VpdIsr(uint32_t portId)
//{
//    PcieInterrupt_t clrInterruptStatus;
//
//    clrInterruptStatus.b.Vpd = 1;
//    HalPcie_IrqClrPcieIntrStatus(clrInterruptStatus, (PciePort_t)portId);
//
//    HalPcie_IrqSetVpdFlag((PciePort_t)portId);
//}

//-----------------------------------------------------------------------------
/**
    @brief Pcie function level reset virutal function ISR

    @param[in]  portId    Pcie Port Id

    @return     none
**/
//-----------------------------------------------------------------------------
//static void FlrVfIsr(uint32_t portId)
//{
//    PcieInterrupt_t clrInterruptStatus;
//
//    uint32_t vFFlrIntrSts;
//
//    clrInterruptStatus.b.FlrVf = 1;
//    HalPcie_IrqClrPcieIntrStatus(clrInterruptStatus, (PciePort_t)portId);
//
//    //Get FLR virtual function index
//    vFFlrIntrSts = HalPcie_IrqGetFlrVfIntrStatus();
//
//    //clear FLR virtual function index
//    HalPcie_IrqClrFlrVfIntrStatus(vFFlrIntrSts);
//
//    //add handler here
//}

//-----------------------------------------------------------------------------
/**
    @brief Ltssm exit L1 ISR

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
//static void LtssmExitL1Isr(uint32_t portId)
//{
//    PcieInterrupt_t clrInterruptStatus;
//
//    clrInterruptStatus.b.LtssmExitFromL1 = 1;
//    HalPcie_IrqClrPcieIntrStatus(clrInterruptStatus, (PciePort_t)portId);
//}

//-----------------------------------------------------------------------------
/**
    @brief Ltssm enter L1 ISR

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
//static void LtssmEnterL1Isr(uint32_t portId)
//{
//    PcieInterrupt_t clrInterruptStatus;
//
//    clrInterruptStatus.b.LtssmTransitionToL1 = 1;
//    HalPcie_IrqClrPcieIntrStatus(clrInterruptStatus, (PciePort_t)portId);
//}

//-----------------------------------------------------------------------------
/**
    @brief Get Axi Monitor Outbound Pcie Read/Write counter

    @param[in]  portId          Pcie port index

    @return     Axi Monitor Outbound Pcie Read/Write counter value
**/
//-----------------------------------------------------------------------------
DRAM_CODE static uint16_t  GetAxiMonObPcieRwCounter(PciePort_t portId)
{
    AxiMonObPcieRwCounter_t axiMonObPcieRwCounter = {0};

    axiMonObPcieRwCounter.b.OutboundPcieAxiRdCnt = HalAxiMonitor_GetOutBoundCounter(portId,cAxiMonitorPcieReadCnt);
    axiMonObPcieRwCounter.b.OutboundPcieAxiWrCnt = HalAxiMonitor_GetOutBoundCounter(portId,cAxiMonitorPcieWriteCnt);

    return axiMonObPcieRwCounter.all;
}

DRAM_CODE void useAltClock(void)
{
    rPciePfX4.pciePfX4DeviceControl2DeviceStatus2.b.PCIE_CAP_CPL_TIMEOUT_VALUE = 1;
    rClockAndPll.analogControl1.b.SEL_CLKDIG_DIV2 = 0; // R10112000 0:div by 1 (40MHz)  3:div by 8 (5MHz)
    // single port port 0 case
    rPhyWrapper.ctrl1P0.all |= (BIT(1) | BIT(2)); // R10100004 reset core0 p0, reset core1 p0
    rPhyWrapper.ctrl1P1.all |= (BIT(1) | BIT(2));
    rPciePhyTop[0].resetAndClockControl.b.PIPE_SFT_RESET_LANE = 1; // R100C4200 pipe soft reset
    rPciePhyTop[1].resetAndClockControl.b.PIPE_SFT_RESET_LANE = 1;
    HalCpu_DelayUsec(10);
    rPciePhyTop[0].resetAndClockControl.b.PIPE_SFT_RESET_LANE = 0;
    rPciePhyTop[1].resetAndClockControl.b.PIPE_SFT_RESET_LANE = 0;
    rPhyWrapper.ctrl1P0.all &= ~(BIT(1) | BIT(2));
    rPhyWrapper.ctrl1P1.all &= ~(BIT(1) | BIT(2));
}

ATTR_ALWAYS_INLINE uint32_t GetAxiObPendingTransCntP0(void)
{
    return rAxiMon.axiOutboundPendingTransactionCounterMonitorPort0.all;
}

DRAM_CODE void doUnpause(void)
{
    rAxiMon.flrVirtualFunctionUnpauseFlrVfUnpause = 0xFFFFFFFF;
    rAxiMon.flrPhysicalFunctionUnpause.b.FLR_PF_UNPAUSE = 0xFFFFFFFF;
    rAxiMon.flrPhysicalFunctionUnpauseControl1FlrPfUnpauseCntrl1 = 0xFFFFFFFF;
    rAxiMon.nvmeWrapperMiscControl.b.PAUSE_OB_P0 = 0;
}
