/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SmbusI2c.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "Debug.h"
#include "HalNvmeMi.h"
#include "MemorySection.h"
#include "HalApb.h"
#include "HalCpu.h"
#include "HalI2c.h"
#include "SharedVarsSoc.h"
#include "Telemetry.h"
#include "DeviceProperty.h"
#include "RegPcieX4Assist.h"
#include "RegPcieX2Assist.h"
#include "SysTypes.h"
#include "NvmePmCommands.h"
// #include "Mathematics.h"
#if (_CLUSTER_ == _EX_CLUSTER_)
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "FirmwareRevision.h"
#include "FirmwareImage.h"
#include "TraceLogRecord.h"
#endif

#if (LOADER  == ENABLE)
#include "HalCpuIfR8.h"
#endif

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
/*
Because the I2C1_RX_F_LR is 4 bits (0-15 packets), we set SMBUS_RX_FIFO_THRESHOLD to
15 bytes for receiving packets normally.
*/
#define SMBUS_RX_FIFO_THRESHOLD     (15)
#define ONE_BYTE                    (1)
#define SMBUS_TX_RETRY_CNT          (8)

#define BM_POWER_STATE_FID               (2)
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
DRAM_CODE static void BM_OneTimeInit();
DRAM_CODE static void BM_UpdateContent(uint8_t startOffset);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
static SmbusIrqHandler_t gSmbusIrqHandler[cNumberOfI2cIrq] = { NULL };
static ArpIrqHandler_t gArpIrqHandler[cNumberOfSmbusIrq] = { NULL };
SmbusI2cInfo_t gSmbusI2cInfo = {0};
DRAM_DATA static uint32_t gI2cRxBufStart = 0;
DRAM_DATA static uint32_t gI2cRxBufOffset = 0;
DRAM_DATA static uint32_t gisCmdCodeRd = 0;

uint8_t* gSmbusI2cRxBuf;
DRAM_DATA uint8_t gImplicitPauseFlag = FALSE;
DRAM_DATA Stat_Smbus_t gSmbusStats = { NULL };
DRAM_DATA BasicManagement_t gBmData = {0};
DRAM_DATA uint8_t gBmCrc[BM_CRC_CMD_LENGTH] = {0};
static SmbusAddrIndex_t gAddrTag = 0;
DRAM_DATA SmbBmVpdTraceLog_t gTraceLogBuf = {0};
static uint8_t  gTxRetryCnt   = SMBUS_TX_RETRY_CNT;

#if (SMBUS_MCTP_TEST != TRUE)
static SmbusI2cBuf_t* gFlySmbusCmd = NULL;
static uint16_t gSlaveTxIndex = 0;
#endif

#if (_CLUSTER_ == _FE_CLUSTER_)
static SmbusI2cBuf_t gLoaderSmbusI2cBuf[sizeof(SmbusI2cBuf_t) * SMBUS_I2C_BUF_SIZE] = {0};
static uint8_t gLoaderSmbusI2cRxBuf[SMBUS_BUF_LOADER_MAX_SIZE] = {0};
static uint32_t gRrevIrqStatus = 0;
#endif

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/
extern uint8_t gSecurityFailFlag;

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
    @brief Smbus i2c one time init.

    @param[in]  none

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_OneTimeInit (void)
{
    Error_t error = cEcNoError;

    /// Init smbus i2c buffer
    SmbusI2c_BufOneTimeInit();
    gSmbusI2cInfo.status = SMBUS_STATUS_IDLE;

    /// Init SMBus mode.
    HalI2c_PortInit(cI2cPort1, cI2cSlave, cI2cAddr7Bits, SMBUS_MI_ADDRESS, 0);

    /// Init Rx FIFO Threshold
    HalI2c_SetRxFifoThreshold(cI2cPort1, SMBUS_RX_FIFO_THRESHOLD);

    /// Set SCL low timeout
    HalI2c_SetSmbusClkResetMinTime(cI2cPort1, 25);

    // Init Basic Management
    BM_OneTimeInit();

    #if (SMBUS_MCTP_TEST)
    HalI2c_SmbusArpEnable(cI2cPort1, FALSE);
    #else

        #if (SMBus_ARP_ENABLE)
        /// Enable ARP
        HalI2c_SmbusArpEnable(cI2cPort1, TRUE);
        HalI2c_SmbusPsaEnable(TRUE);
        #endif

    #endif

    if (SOC_REV_B0 == HalApb_GetRevision())
    {
        /// Set SMBus optional slave address.
        HalI2c_SmbusSetOptionalSlaveAddress(cI2cPort1, SMBUS_VPD_ADDRESS, 2);
        HalI2c_SmbusSetOptionalSlaveAddress(cI2cPort1, SMBUS_BM_ADDRESS , 3);
    }

    // Enable SMBus Irq
    SmbusI2c_EnableIrq();

    // #if (_CLUSTER_ == _EX_CLUSTER_)
    MEM_CLR(&gSmbusStats, sizeof(Stat_Smbus_t));
    // #endif

    // Diable I2C for waiting SpinLock function Init done
    #if (I2C_SPINLOCK_WORKAROUND)
    HalI2c_Enable(cI2cPort1, DISABLE);
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Enable smbus irq and register irq handler.

    @param[in]  none

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_EnableIrq (void)
{
    /// Init SMBus receive interrupt.
    HalI2c_DisableIntr(cI2cPort1, cNumberOfI2cIrq);
    HalI2c_SmbusMaskIntr(cNumberOfSmbusIrq);

    /// Enable SMBus Irq
    HalI2c_EnableIntr(cI2cPort1, cI2cIrqRxFull);
    HalI2c_EnableIntr(cI2cPort1, cI2cIrqStopDet);
    HalI2c_EnableIntr(cI2cPort1, cI2cIrqTxAbrt);
    HalI2c_EnableIntr(cI2cPort1, cI2cIrqRdReq);
    HalI2c_EnableIntr(cI2cPort1, cI2cIrqSlvAddr2Tag);
    HalI2c_EnableIntr(cI2cPort1, cI2cIrqSlvAddr3Tag);

    /// Register i2c Irq handler
    SmbusI2c_RegisterIrqHandler(cI2cIrqRxFull, SmbusI2c_RxFullHandler);
    SmbusI2c_RegisterIrqHandler(cI2cIrqStopDet, SmbusI2c_StopHandler);
    SmbusI2c_RegisterIrqHandler(cI2cIrqTxAbrt, SmbusI2c_TxAbrtHandler);
    SmbusI2c_RegisterIrqHandler(cI2cIrqRdReq, SmbusI2c_RdReqHandler);
    #if (_CLUSTER_ == _EX_CLUSTER_)
    HalI2c_EnableIntr(cI2cPort1, cI2cIrqSclStuckAtLow);
    SmbusI2c_RegisterIrqHandler(cI2cIrqSclStuckAtLow, SmbusI2c_SclLowHandler);

    #if (!SMBUS_MCTP_TEST)
    // Enable ARP irq and register ARP irq handler
    HalI2c_SmbusUnmaskIntr(cI2cSmbusIrqArpAssignCmd);
    HalI2c_SmbusUnmaskIntr(cI2cSmbusIrqTargetRxPECNack);
    HalI2c_SmbusUnmaskIntr(cI2cSmbusIrqSuspend);
    HalI2c_SmbusUnmaskIntr(cI2cSmbusIrqAlert);
    SmbusArp_RegisterIrqHandler(cI2cSmbusIrqArpAssignCmd, SmbusArp_AssignAddrHandler);
    SmbusArp_RegisterIrqHandler(cI2cSmbusIrqTargetRxPECNack, SmbusArp_PECNackHandler);
    SmbusArp_RegisterIrqHandler(cI2cSmbusIrqSuspend, SmbusArp_SuspendHandler);
    SmbusArp_RegisterIrqHandler(cI2cSmbusIrqAlert, SmbusArp_AlertHandler);
    #endif
    #endif
        HalI2c_EnableIntr(cI2cPort1, cI2cIrqStartDet);
        SmbusI2c_RegisterIrqHandler(cI2cIrqStartDet, SmbusI2c_StartHandler);
    #if (SMBUS_MCTP_TEST)
    #else
        SmbusI2c_RegisterIrqHandler(cI2cIrqSlvAddr2Tag, SmbusI2c_Slv2VPDHandler);
        SmbusI2c_RegisterIrqHandler(cI2cIrqSlvAddr3Tag, SmbusI2c_Slv3BMHandler);
    #endif

    /// Enable i2c port1 interrupt
    #if (_CLUSTER_ == _EX_CLUSTER_)
    HalIrqNvic_Enable(cIrqI2c1);
    #else
    // D_PRINTF("Enable SMBus IrqGic, coreid= %x, %x\n", _CORE_, BIT(_CORE_));

    // /// Set up the interrupt priority and targets for SMBus.
    // HalIrqGic_SetTargetsAndPriority(cIrqI2c1, BIT(_CORE_), cIrqPriorityLevel5);
    // HalIrqGic_SetTriggerMode(cIrqI2c1, cIrqTriggerLevel);
    // /// Register SMBus Irq handler
    // HalIrqGic_RegisterHandler(cIrqI2c1, (IrqHandler_t)SmbusI2c_IrqHandler, ENABLE);
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Smbus i2c Rx/Tx buffer init.

    @param[in]  none

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_BufOneTimeInit (void)
{
    SmbusI2cBuf_t* pBuf = NULL;
    #if (_CLUSTER_ == _EX_CLUSTER_)
    pBuf = (SmbusI2cBuf_t*) DDR_AllocBuffer("SmbusI2cBuf", sizeof(SmbusI2cBuf_t) * SMBUS_I2C_BUF_SIZE, 8);
    MEM_CLR(pBuf, ALIGN_CEIL(sizeof(SmbusI2cBuf_t) * SMBUS_I2C_BUF_SIZE, 8));
    #else
    pBuf = (SmbusI2cBuf_t *)gLoaderSmbusI2cBuf;
    MEM_CLR(pBuf, ALIGN_CEIL(sizeof(SmbusI2cBuf_t) * SMBUS_I2C_BUF_SIZE, 8));
    #endif

    for (SmbusI2cPool_t pool = SMBUS_I2C_POOL_FREE; pool < SMBUS_I2C_POOL_COUNT; pool++)
    {
        gSmbusI2cInfo.bufHead[pool] = gSmbusI2cInfo.bufTail[pool] = NULL;
        gSmbusI2cInfo.bufCnt[pool] = 0;
    }

    for (uint32_t idx = 0; idx < SMBUS_I2C_BUF_SIZE; idx++)
    {
        SmbusI2c_PushTail(SMBUS_I2C_POOL_FREE, &pBuf[idx]);
    }

    gSmbusI2cRxBuf = NULL;
    #if (_CLUSTER_ == _EX_CLUSTER_)
    gSmbusI2cRxBuf = (uint8_t*) DDR_AllocBuffer("SmbusI2cRxBuf", SMBUS_BUF_MAX_SIZE, 8);
    MEM_CLR(gSmbusI2cRxBuf, ALIGN_CEIL(SMBUS_BUF_MAX_SIZE, 8));
    #else
    gSmbusI2cRxBuf = gLoaderSmbusI2cRxBuf;
    MEM_CLR(gSmbusI2cRxBuf, ALIGN_CEIL(SMBUS_BUF_LOADER_MAX_SIZE, 8));
    #endif
}

#if (_CLUSTER_ == _EX_CLUSTER_)
DRAM_CODE uint8_t MiCheckSumCalculator(uint16_t offset, uint16_t end)
{
    uint8_t checkSum = 0;
    uint8_t sum = 0;

    for (uint16_t i=offset; i<end; i++)
    {
        sum += (SYSINFO->d.MiscData.d.vpdInfo.vpdData[i]);
    }

    checkSum = 0x100 - (sum & 0xFF);    // CheckSum8 2s Complement
    return checkSum;
}

DRAM_CODE void VPD_OneTimeInit()
{
    uint16_t offset = 0;
    NvmeMiVPD_t* pVPD = NULL;
    DeviceProperty_t* pDeviceproperty = (DeviceProperty_t*) (HW_DDR_M7DP_ADDR);

    //Debug_Log(cLogNvmeMI, cLogInfo, ("VPD data writeTime: %d\n", SYSINFO->d.MiscData.d.vpdInfo.vpdWriteTime));

    pVPD = (NvmeMiVPD_t*)SYSINFO->d.MiscData.d.vpdInfo.vpdData;
    // Common Header
    offset = offsetof(NvmeMiVPD_t, CommonHeader);
    pVPD->CommonHeader.IPMIVER         = 0x01;
    pVPD->CommonHeader.IUAOFF          = 0x00;
    pVPD->CommonHeader.CIAOFF          = 0x00;
    pVPD->CommonHeader.BIAOFF          = 0x00;
    pVPD->CommonHeader.PIAOFF          = 0x01;
    pVPD->CommonHeader.MRIOFF          = 0x0F;
    pVPD->CommonHeader.CHCHK           = MiCheckSumCalculator(offset, offset+sizeof(pVPD->CommonHeader)-1); // 0xEF, -1 means not including checksum byte

    // Product Info Area
    offset = offsetof(NvmeMiVPD_t, ProductInfo);
    pVPD->ProductInfo.IPMIVER1         = 0x01;
    pVPD->ProductInfo.PALEN1           = 0x0E;
    pVPD->ProductInfo.LCODE            = 0x19;
    pVPD->ProductInfo.MNTL             = 0xC8;

    // Manufacture Name (MNAME): SSSTC
    MEM_COPY((void*)pVPD->ProductInfo.MNAME, (void*)pDeviceproperty->productInfo.manufacturerName.manufacturerName, 8);
    pVPD->ProductInfo.PNTL             = 0xD8;

    /*
        Product Name (PNAME) and Product Part/Model Number (PPMN) use same value
        4T : EJ5-2W3840P
        8T : EJ5-2W7680P
        16T: EJ5-2W15360P
    */
    MEM_COPY((void*)pVPD->ProductInfo.PNAME, (void*)pDeviceproperty->productInfo.productName.productName, 24);
    pVPD->ProductInfo.PPMNNTL          = 0xE8;

    MEM_COPY((void*)pVPD->ProductInfo.PPMN, (void*)pDeviceproperty->productInfo.productName.productName, 24);
    MEM_SET((void*)pVPD->ProductInfo.PPMN+24, 0x20, 16);

    pVPD->ProductInfo.PVTL             = 0xC2;
    MEM_COPY((void*)pVPD->ProductInfo.PVER, (void*)pDeviceproperty->productInfo.productVersion.productVersion, 2);
    pVPD->ProductInfo.PSNTL            = 0xD4;

    MEM_CLR((void*)pVPD->ProductInfo.PSN, 20);
    MEM_COPY((void*)pVPD->ProductInfo.PSN, (void*)pDeviceproperty->productInfo.serialNumber.serialNumber, 20);
    for (uint8_t SNIndex=0; SNIndex < 20; SNIndex++)
    {
        if (pVPD->ProductInfo.PSN[SNIndex] == 0)  pVPD->ProductInfo.PSN[SNIndex] = ' ';
    }

    pVPD->ProductInfo.ATTL             = 0x00;
    pVPD->ProductInfo.FFITL            = 0x00;
    pVPD->ProductInfo.EOR              = 0xC1;
    pVPD->ProductInfo.PICHK            = MiCheckSumCalculator(offset, offset+sizeof(pVPD->ProductInfo)-1);

    // NVMe MultiRecord Area
    offset = offsetof(NvmeMiVPD_t, MultiRecord);
    pVPD->MultiRecord.TypeID           = 0x0B;
    pVPD->MultiRecord.Format           = 0x02;
    pVPD->MultiRecord.RLEN             = 0x3B;
    pVPD->MultiRecord.Version          = 0x00;
    #if(_MODEL_TYPE_ == TYPE_E3S)
    pVPD->MultiRecord.MEFF             = 0x55; // E3.S 7.5mm : 85 (55h)
    #else
    pVPD->MultiRecord.MEFF             = 0x11; // "2.5inch U.2 15mmH" = 17 (11h)
    #endif
    pVPD->MultiRecord.Init_1_8V        = 0x00; // Not used
    pVPD->MultiRecord.Max_1_8V         = 0x00; // Not used
    pVPD->MultiRecord.Init_3_3V        = 0x00; // Not used
    pVPD->MultiRecord.Max_3_3V         = 0x00; // Not used
    pVPD->MultiRecord.Max_3_3Vaux      = 0x00; // Not used
    pVPD->MultiRecord.Init_5V          = 0x00; // Not used
    pVPD->MultiRecord.Max_5V           = 0x00; // Not used
    pVPD->MultiRecord.Init_12V         = 0x19; // 25W
    pVPD->MultiRecord.Max_12V          = 0x19; // 25W
    pVPD->MultiRecord.MaxThermalLoad   = 0x19; // 25W
    MEM_COPY((void*)&pVPD->MultiRecord.capacity, (void*)&pDeviceproperty->capacityInfo.totalNVMCapacity, sizeof(pDeviceproperty->capacityInfo.totalNVMCapacity));
    pVPD->MultiRecord.RecordChecksum   = MiCheckSumCalculator(offset+5, offset+sizeof(pVPD->MultiRecord)-1);
    pVPD->MultiRecord.HeaderChecksum   = MiCheckSumCalculator(offset, offset+4);

    // NVMe PCIe Port MultiRecord Area
    offset = offsetof(NvmeMiVPD_t, PCIePortMulti);
    pVPD->PCIePortMulti.TypeID         = 0x0C;
    pVPD->PCIePortMulti.Format         = 0x02;
    pVPD->PCIePortMulti.RLEN           = 0x0B;
    pVPD->PCIePortMulti.Version        = 0x01;
    pVPD->PCIePortMulti.PortNumber     = 0x00;
    pVPD->PCIePortMulti.PortInfo       = 0x01;
    pVPD->PCIePortMulti.PCIeLinkSpeed  = 0x1F; // 05h (Gen5) -> 1Fh  (NVMe-MI - TP 6022 for Gen5)
    pVPD->PCIePortMulti.PCIeLinkWidth  = 0x04;
    pVPD->PCIePortMulti.MCTPSupport    = 0x01;
    pVPD->PCIePortMulti.RefClkCapabili = 0x0F;
    pVPD->PCIePortMulti.PortIdentifier = 0x00;
    pVPD->PCIePortMulti.RecordChecksum = MiCheckSumCalculator(offset+5, offset+sizeof(pVPD->PCIePortMulti)-1);
    pVPD->PCIePortMulti.HeaderChecksum = MiCheckSumCalculator(offset, offset+4);

    // Topology MultiRecord
    offset = offsetof(NvmeMiVPD_t, TopologyMulti);
    pVPD->TopologyMulti.TypeID         = 0x0D;
    pVPD->TopologyMulti.Format         = 0x82;
    pVPD->TopologyMulti.RLEN           = 0x24;
    pVPD->TopologyMulti.Version        = 0x00;
    pVPD->TopologyMulti.ElementCount   = 0x02;

    // Element Descriptor 0: Upstream Connector Element Descriptor
    pVPD->TopologyMulti.Type_UpstreamElement       = 0x02;
    pVPD->TopologyMulti.Revision_UpstreamElement   = 0x00;
    pVPD->TopologyMulti.LEN_UpstreamElement        = 0x15;
    #if(_MODEL_TYPE_ == TYPE_E3S)
    pVPD->TopologyMulti.FF                         = 0x55; // E3.S 7.5mm : 85 (55h)
    #else
    pVPD->TopologyMulti.FF                         = 0x11; // U.2 15mm   : 17 (11h)
    #endif
    pVPD->TopologyMulti.LabelPtr                   = 0x00;
    pVPD->TopologyMulti.Max_Aux                    = 0x02; // 20mW
    pVPD->TopologyMulti.Max_Power[0]               = 0x19; // 25W
    pVPD->TopologyMulti.Max_Power[1]               = 0x00;

    pVPD->TopologyMulti.UpstreamPortCount          = 0x02;
    pVPD->TopologyMulti.Type_UpstreamPort          = 0x01;
    pVPD->TopologyMulti.LEN_PCIeUpstreamPort       = 0x06;
    pVPD->TopologyMulti.StartLane                  = 0x00;
    pVPD->TopologyMulti.EndLane                    = 0x03;
    pVPD->TopologyMulti.PCIePtr                    = 0x01;
    pVPD->TopologyMulti.DestPort                   = 0x00;

    pVPD->TopologyMulti.Type_SmbPort               = 0x00;
    pVPD->TopologyMulti.LEN_SmbPort                = 0x04;
    pVPD->TopologyMulti.Count                      = 0x01;
    pVPD->TopologyMulti.SmbPtr                     = 0x01;

    // Element Descriptor 1: NVM Subsystem Element Descriptor
    pVPD->TopologyMulti.Type_SubsysElement         = 0x07;
    pVPD->TopologyMulti.Revision_SubsysElement     = 0x00;
    pVPD->TopologyMulti.LEN_SubsysElement          = 0x0C;
    pVPD->TopologyMulti.AddrInfo                   = 0x3A | SMBus_ARP_ENABLE;
                                                           // bit[7:1] : SMBus/I2C Address (0x3A)
                                                           // bit[0]   : ARP Capable support
    pVPD->TopologyMulti.Capabilities               = 0x82; // bit[7]   : SMBus Form Factor Reset support
                                                           // bit[1:0] : SMBus Maximum Speed, 1=>400khz, 2=>1Mhz
    pVPD->TopologyMulti.SubsysPortDescriptorCount  = 0x01;
    pVPD->TopologyMulti.Type_SubsysPort            = 0x00;
    pVPD->TopologyMulti.LEN_SubsysPort             = 0x06;
    pVPD->TopologyMulti.PCIeLinkSpeed              = 0x1F; // Gen5
    pVPD->TopologyMulti.PCIeLinkWidth              = 0x04;
    pVPD->TopologyMulti.RefClkCapabili             = 0x0F; // Support SRIS, SRNS support auto detection
    pVPD->TopologyMulti.PortIdentifier             = 0x00;
    pVPD->TopologyMulti.RecordChecksum = MiCheckSumCalculator(offset+5, offset+sizeof(pVPD->TopologyMulti)-1);
    pVPD->TopologyMulti.HeaderChecksum = MiCheckSumCalculator(offset, offset+4);

    // D_PRINTF("VPD data0:\n");
    // for (uint32_t i=0;i<7;i++)
    // {
    //     D_PRINTF("0X%02x ", SYSINFO->d.MiscData.d.vpdInfo.vpdData[i]);
    // }
    // D_PRINTF("\n");
#if (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
    SmbusI2c_SetVPDBuf(SYSINFO->d.MiscData.d.vpdInfo.vpdData);
#endif
}
#endif

DRAM_CODE static void BM_OneTimeInit()
{
    Debug_Log(cLogNvmeMI, cLogDebug, ("BM init Start !\n"));
    MEM_CLR((void*)&gBmData, NVME_MI_BM_SIZE);
    uint8_t GUID[] = {0x73, 0x89, 0x20, 0xe5, 0x6b, 0xee, 0x42, 0x58, 0x9a, 0x7a, 0xce, 0xbd, 0xb3, 0x5f, 0x00, 0x85};

    // Init BM data structure
    // Cmd0
    gBmData.Cmd0.Length             = BM_LENGTH_BASIC_CMD0;
    gBmData.Cmd0.SFLGS.Bit0_1       = 0x03;

    // Cmd8
    gBmData.Cmd8.Length             = BM_LENGTH_BASIC_CMD8;

    // Cmd32
    #if (NVME_MI_SUPPORT_OCP)
    gBmData.Cmd32.Length            = BM_LENGTH_BASIC_CMD32;
    MEM_COPY(&gBmData.Cmd32.GUID[0], &GUID[0], sizeof(GUID));

    gBmData.Cmd50.Length            = BM_LENGTH_BASIC_CMD50;
    gBmData.Cmd90.Length            = BM_LENGTH_BASIC_CMD90;
    gBmData.Cmd96.Length            = BM_LENGTH_BASIC_CMD96;
    gBmData.Cmd154.Length           = BM_LENGTH_BASIC_CMD154;
    gBmData.Cmd167.Length           = BM_LENGTH_BASIC_CMD167;

    // Cmd242
    gBmData.Cmd242.Length           = BM_LENGTH_BASIC_CMD242;
    #if((LOADER == DISABLE) && (_FWSIGN_ == FWSIGN_NONE))
    gBmData.Cmd242.SecureBoot.Supported  = FALSE;
    #else
    gBmData.Cmd242.SecureBoot.Supported  = TRUE;
    #endif
    gBmData.Cmd242.SecureBoot.FailStatus = gSecurityFailFlag ? (TRUE) : (FALSE);

    // Cmd248
    gBmData.Cmd248.Length           = BM_LENGTH_BASIC_CMD248;
    gBmData.Cmd248.FormatVer[0]     = 0x00;
    gBmData.Cmd248.FormatVer[1]     = 0x04;
    #endif

    Debug_Log(cLogNvmeMI, cLogDebug, ("BM init ok !\n"));
}

DRAM_CODE static uint8_t BM_GetValidPEC(uint8_t first3ByteCrc ,uint8_t startOffset, uint8_t cmdLSB)
{
    if(startOffset > cmdLSB)
    {
        return 0;
    }
    else
    {
        return ContinueCalculateCrc(first3ByteCrc, (uint8_t *)&gBmData.all[startOffset], cmdLSB - startOffset);
    }
}

DRAM_CODE static void BM_CalculateCrc(uint8_t startOffset)
{
    uint8_t first3ByteCrc = 0;
    gBmCrc[0] = (SMBUS_BM_ADDRESS << 1 | SMBUS_BM_CMD_WRITE);
    gBmCrc[1] = startOffset;
    gBmCrc[2] = (SMBUS_BM_ADDRESS << 1 | SMBUS_BM_CMD_READ);
    first3ByteCrc   = CalculateCrc((uint8_t *)&gBmCrc[0], BM_CRC_CMD_LENGTH);

    gBmData.Cmd0.PEC  = BM_GetValidPEC(first3ByteCrc, startOffset, BM_LSB_CMD0);
    gBmData.Cmd8.PEC  = BM_GetValidPEC(first3ByteCrc, startOffset, BM_LSB_CMD8);
    gBmData.Cmd32.PEC = BM_GetValidPEC(first3ByteCrc, startOffset, BM_LSB_CMD32);
    gBmData.Cmd50.PEC = BM_GetValidPEC(first3ByteCrc, startOffset, BM_LSB_CMD50);
    gBmData.Cmd90.PEC = BM_GetValidPEC(first3ByteCrc, startOffset, BM_LSB_CMD90);
    gBmData.Cmd96.PEC = BM_GetValidPEC(first3ByteCrc, startOffset, BM_LSB_CMD96);
    gBmData.Cmd154.PEC= BM_GetValidPEC(first3ByteCrc, startOffset, BM_LSB_CMD154);
    gBmData.Cmd167.PEC= BM_GetValidPEC(first3ByteCrc, startOffset, BM_LSB_CMD167);
    gBmData.Cmd242.PEC= BM_GetValidPEC(first3ByteCrc, startOffset, BM_LSB_CMD242);
    gBmData.Cmd248.PEC= BM_GetValidPEC(first3ByteCrc, startOffset, BM_LSB_CMD248);

    SmbusI2c_SetBMBuf((uint8_t *)&gBmData);
    Debug_Log(cLogNvmeMI, cLogDebug, ("BM CRC calculate ok !\n"));
}

DRAM_CODE static void BM_UpdateContent(uint8_t startOffset)
{
    #if (_CLUSTER_ == _EX_CLUSTER_)
    DeviceProperty_t* pDeviceproperty = (DeviceProperty_t*) (HW_DDR_M7DP_ADDR);

    // Cmd0
    gBmData.Cmd0.SFLGS.PCIe0LinkActive = (rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.SMLH_LINK_UP & rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.RDLH_LINK_UP);
    gBmData.Cmd0.SFLGS.PCIe1LinkActive = 0x0;
    gBmData.Cmd0.SFLGS.ResetNotRequired= 0x0;
    gBmData.Cmd0.SFLGS.DriveFunctional = 0x0;
    gBmData.Cmd0.SFLGS.DeviceNotReady  = ~(rNvmeController.controller[0].CSTS.b.RDY);
    gBmData.Cmd0.SmartWarnings.all     = ~(SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn);
    if (smTempRawData.compTempRaw < CEL2KELVIN_CONVERTION)
    {
        gBmData.Cmd0.CTemp   = 0x81;
    }
    else if ((smTempRawData.compTempRaw - CEL2KELVIN_CONVERTION) > 126)
    {
        gBmData.Cmd0.CTemp   = 0x7F;
    }
    else
    {
        gBmData.Cmd0.CTemp   = smTempRawData.compTempRaw - CEL2KELVIN_CONVERTION;
    }
    gBmData.Cmd0.PDLU               = SYSINFO->d.LogInfo.d.LogSmart.percentageUsed;
    gBmData.Cmd0.PEC                = CalculateCrc((uint8_t *)&gBmData.all[0], 8);

    // Cmd8
    gBmData.Cmd8.PCIeVId = PCI_VENDOR_ID_BIGEND;
    MEM_CLR((void *)gBmData.Cmd8.NVMeSN, 20);
    MEM_COPY(gBmData.Cmd8.NVMeSN, pDeviceproperty->productInfo.serialNumber.serialNumber, sizeof(gBmData.Cmd8.NVMeSN));
    for (uint8_t SNIndex=0; SNIndex < 20; SNIndex++)
    {
        if (gBmData.Cmd8.NVMeSN[SNIndex] == 0)  gBmData.Cmd8.NVMeSN[SNIndex] = ' ';
    }

    // Cmd50
    gBmData.Cmd50.TempFlag          = smTTDisable ? (0x7F) : (0xFF);  // Bits 6:0 shall be set to 1111111b.
    gBmData.Cmd50.MaxPwr            = 0x19; // 25w
    uint32_t currPwrStateIdx = smPowerState;
    MEM_COPY(gBmData.Cmd50.PwrStateDescriptor, &PSD[currPwrStateIdx], sizeof(gBmData.Cmd50.PwrStateDescriptor));
    
    {
        uint64_t tNVMCap = pDeviceproperty->capacityInfo.totalNVMCapacity;
        tNVMCap = BYTE2GBYTE(tNVMCap);
        gBmData.Cmd50.Capacity[0]      = (tNVMCap >>  0) & 0xFF;
        gBmData.Cmd50.Capacity[1]      = (tNVMCap >>  8) & 0xFF;
        gBmData.Cmd50.Capacity[2]      = (tNVMCap >> 16) & 0xFF;
        gBmData.Cmd50.Capacity[3]      = (tNVMCap >> 24) & 0xFF;
    }

    // Cmd90
    // TODO: Update Scurity Version
    MEM_COPY((void*)gBmData.Cmd96.FWVer, (void*)FW_REVISION, 8);
    gBmData.Cmd96.FWVer[7] = 0x20;  // BM_LENGTH_BASIC_CMD96 also change to (0x37), Avoid show FW '-' version
    
    /*
        Model Number:  This shall be a copy of the data in the Model Number field of Identify Controller Data Structure (CNS 01h, byte offset 63:24).
        4T : EJ5-2W3840P
        8T : EJ5-2W7680P
        16T: EJ5-2W15360P
    */
    MEM_COPY((void*)gBmData.Cmd96.ModelNumber, (void*)pDeviceproperty->productInfo.productName.productName, 24);
    MEM_SET((void*)gBmData.Cmd96.ModelNumber+24, 0x20, 16);

    #else // Loader BM
    // Cmd0
    gBmData.Cmd0.SFLGS.PCIe0LinkActive = 0x0;
    gBmData.Cmd0.SFLGS.PCIe1LinkActive = 0x0;
    gBmData.Cmd0.SFLGS.ResetNotRequired= 0x0;
    gBmData.Cmd0.SFLGS.DriveFunctional = 0x0;
    gBmData.Cmd0.SFLGS.DeviceNotReady  = 0x1;
    gBmData.Cmd0.SmartWarnings.all     = 0xFF;
    gBmData.Cmd0.CTemp                 = 0x80; // No temperature data
    gBmData.Cmd0.PDLU                  = 0x00;

    // Cmd50
    gBmData.Cmd50.TempFlag             = 0x7F;
    gBmData.Cmd50.MaxPwr               = 0x19; // 25w

    // Cmd90
    gBmData.Cmd90.FWFlag               = 0xFF;

    // Cmd96
    // TODO: Update ScurityVer
    // gBmData.Cmd96.ScurityVer        = 0x00;

    // Cmd154

    // Cmd167

    // Cmd242
    gBmData.Cmd242.SecureBoot.FailStatus = gSecurityFailFlag ? (TRUE) : (FALSE);

    #endif

    BM_CalculateCrc(startOffset);
    Debug_Log(cLogNvmeMI, cLogDebug, ("BM update ok !\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief  Push smbus i2c cmd into specific pool tail

    @param[in]  pool        specific pool

    @param[in]  pBuf        buffer point

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_PushTail (SmbusI2cPool_t pool, SmbusI2cBuf_t* pBuf)
{
    if (gSmbusI2cInfo.bufTail[pool] == NULL)
    {
        gSmbusI2cInfo.bufHead[pool] = gSmbusI2cInfo.bufTail[pool] = pBuf;
    }
    else
    {
        gSmbusI2cInfo.bufTail[pool]->next = pBuf;
        gSmbusI2cInfo.bufTail[pool] = pBuf;
    }

    gSmbusI2cInfo.bufCnt[pool]++;
}

//-----------------------------------------------------------------------------
/**
    @brief  Push i2c cmd into specific pool head

    @param[in]  pool        specific pool

    @param[in]  pBuf        buffer point

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_PushHead (SmbusI2cPool_t pool, SmbusI2cBuf_t* pBuf)
{
    if (gSmbusI2cInfo.bufTail[pool] == NULL)
    {
        gSmbusI2cInfo.bufHead[pool] = gSmbusI2cInfo.bufTail[pool] = pBuf;
    }
    else
    {
        pBuf->next = gSmbusI2cInfo.bufHead[pool];
        gSmbusI2cInfo.bufHead[pool] = pBuf;
    }

    gSmbusI2cInfo.bufCnt[pool]++;
}

//-----------------------------------------------------------------------------
/**
    @brief  Pop smbus i2c cmd from specific pool

    @param[in]  pool      specific pool

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE SmbusI2cBuf_t* SmbusI2c_PopHead (SmbusI2cPool_t pool)
{
    SmbusI2cBuf_t* pBuf = NULL;

    if (gSmbusI2cInfo.bufCnt[pool] == 0x0)
    {
        D_PRINTF("[smbus] pop empty, pool|%d\n", pool);

        D_PRINTF("bufCnt, %d %d %d %d %d\n",
            gSmbusI2cInfo.bufCnt[0],
            gSmbusI2cInfo.bufCnt[1],
            gSmbusI2cInfo.bufCnt[2],
            gSmbusI2cInfo.bufCnt[3],
            gSmbusI2cInfo.bufCnt[4]);

        ASSERT(0);
    }

    if (gSmbusI2cInfo.bufCnt[pool])
    {
        pBuf = gSmbusI2cInfo.bufHead[pool];

        if (pBuf == gSmbusI2cInfo.bufTail[pool])
        {
            gSmbusI2cInfo.bufHead[pool] = gSmbusI2cInfo.bufTail[pool] = NULL;
        }
        else
        {
            gSmbusI2cInfo.bufHead[pool] = pBuf->next;
        }

        pBuf->next = NULL;
        gSmbusI2cInfo.bufCnt[pool]--;
    }

    return pBuf;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the size of packet that the host sended.

    @param[in]  none

    @return     Rx packet size
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_GetI2cRxDataSize (SmbusI2cBuf_t* pRxInfo)
{

    if (gSmbusI2cInfo.bufCnt[SMBUS_I2C_POOL_RECV] > 0)
    {
        // D_PRINTF("GetDataSize0 %01x\n", gSmbusI2cInfo.status);
        SmbusI2cBuf_t* pBuf = NULL;
        pBuf   = SmbusI2c_PopHead(SMBUS_I2C_POOL_RECV);
        pRxInfo->length = pBuf->length;
        pRxInfo->start = pBuf->start;
        MEM_CLR(pBuf, sizeof(SmbusI2cBuf_t));
        SmbusI2c_PushTail(SMBUS_I2C_POOL_FREE, pBuf);

        // D_PRINTF("GetDataSize1 %01x\n", gSmbusI2cInfo.status);
    }

}

//-----------------------------------------------------------------------------
/**
    @brief Set smbus i2c Tx buffer and enable read request irq.

    @param[in]  pData       the pointer of Tx buffer
    @param[in]  length      the size of Tx packet

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_SetI2cTxBuf (uint8_t* pData, uint32_t length, uint16_t slaveAddr)
{
    SmbusI2cBuf_t* pBuf = NULL;
    pBuf = SmbusI2c_PopHead(SMBUS_I2C_POOL_FREE);

    pBuf->length      = length;
    pBuf->pData       = pData;
    pBuf->slaveAddr   = slaveAddr;
    #if (SMBUS_RETRY_TEST)
    pBuf->slaveAddr   = 0x6c;
    pBuf->tempSlvAddr = slaveAddr;
    #endif

    SmbusI2c_PushTail(SMBUS_I2C_POOL_SEND, pBuf);

    #if (SMBUS_MCTP_TEST)
    HalI2c_EnableIntr(cI2cPort1, cI2cIrqRdReq);
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Set smbus i2c VPD buffer and enable read request irq.

    @param[in]  pData       the pointer of VPD buffer

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_SetVPDBuf (void* pData)
{
    SmbusI2cBuf_t* pBuf = NULL;

    while (gSmbusI2cInfo.bufCnt[SMBUS_I2C_POOL_VPD])
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("Drop old VPD data\n"));
        pBuf = SmbusI2c_PopHead(SMBUS_I2C_POOL_VPD);
        MEM_CLR(pBuf, sizeof(SmbusI2cBuf_t));
        SmbusI2c_PushTail(SMBUS_I2C_POOL_FREE, pBuf);
    }

    pBuf = SmbusI2c_PopHead(SMBUS_I2C_POOL_FREE);
    pBuf->length    = 256;
    pBuf->pData     = (uint8_t*)pData;
    pBuf->slaveAddr = 0x0;

    SmbusI2c_PushTail(SMBUS_I2C_POOL_VPD, pBuf);

    Debug_Log(cLogNvmeMI, cLogDebug, ("Push VPD in SMBus Buf\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief Set smbus i2c BM buffer and enable read request irq.

    @param[in]  pData       the pointer of VPD buffer

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_SetBMBuf(uint8_t* pData)
{
    SmbusI2cBuf_t* pBuf = NULL;

    while (gSmbusI2cInfo.bufCnt[SMBUS_I2C_POOL_BM])
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("Drop old BM data\n"));
        pBuf = SmbusI2c_PopHead(SMBUS_I2C_POOL_BM);
        MEM_CLR(pBuf, sizeof(SmbusI2cBuf_t));
        SmbusI2c_PushTail(SMBUS_I2C_POOL_FREE, pBuf);
    }

    pBuf = SmbusI2c_PopHead(SMBUS_I2C_POOL_FREE);
    pBuf->length    = 256;
    pBuf->pData     = pData;
    pBuf->slaveAddr = 0x0;

    SmbusI2c_PushTail(SMBUS_I2C_POOL_BM, pBuf);

    Debug_Log(cLogNvmeMI, cLogDebug, ("Push BM in SMBus Buf\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief Register Smbus internal irq handler.

    @param[in]  irqId       I2C sub-interrupt ID
    @param[in]  irqHandler  I2C sub-interrupt ISR

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t SmbusI2c_RegisterIrqHandler (I2cIrq_t irqId, SmbusIrqHandler_t pHandler)
{
    if (irqId >= cNumberOfI2cIrq)
    {
        return cEcOutOfRange;
    }

    gSmbusIrqHandler[irqId] = pHandler;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Smbus internal irq handler.

    @param[in]  none

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_IrqHandler (void)
{
    uint32_t irqStatus = 0, arpStatus = 0;
    I2cIrq_t irqId = 0;
    SmbusIrqStatus_t arpIrqId = 0;

    irqStatus = HalI2c_GetIrqStatus(cI2cPort1);
    arpStatus = HalI2c_SmbusIntrStatus();
    #if (_CLUSTER_ == _EX_CLUSTER_)
    // D_PRINTF("\nirqStatus= %x arp= %x\n", irqStatus, arpStatus);
    #else
    if (irqStatus == 0x00)
        return;
    // else if (irqStatus != gRrevIrqStatus)
    //     D_PRINTF("\nirqStatus= %x\n", irqStatus);
    // gRrevIrqStatus = irqStatus;
    #endif

    if (irqStatus)
    {
        for (irqId = cI2cIrqSlvAddr1Tag; irqId < cNumberOfI2cIrq; irqId++)
        {
            if (irqStatus & BIT(irqId))
            {
                if (gSmbusIrqHandler[irqId] != NULL)
                    gSmbusIrqHandler[irqId]();
            }
        }
        for (irqId = cI2cIrqRxUnder; irqId < cI2cIrqSlvAddr1Tag; irqId++)
        {
            if (irqStatus & BIT(irqId))
            {
                if (gSmbusIrqHandler[irqId] != NULL)
                    gSmbusIrqHandler[irqId]();
            }
        }
    }

    if (arpStatus)
    {
        for (arpIrqId = cI2cSmbusIrqTargetClkExtendTimeout; arpIrqId < cNumberOfSmbusIrq; arpIrqId++)
        {
            if (arpStatus & BIT(arpIrqId))
            {
                if (gArpIrqHandler[arpIrqId] != NULL)
                    gArpIrqHandler[arpIrqId]();
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Register Smbus ARP irq handler.

    @param[in]  irqId       ARP sub-interrupt ID
    @param[in]  irqHandler  ARP sub-interrupt ISR

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t SmbusArp_RegisterIrqHandler (SmbusIrqStatus_t irqId, ArpIrqHandler_t pHandler)
{
    if (irqId >= cNumberOfSmbusIrq)
    {
        return cEcOutOfRange;
    }

    gArpIrqHandler[irqId] = pHandler;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Rx Full irq handler.

    @param[in] none

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_RxFullHandler (void)
{
    HalI2c_ClrIrqStatus(cI2cPort1, cI2cIrqRxFull);
    HalI2c_DisableIntr(cI2cPort1, cI2cIrqRxFull);
    //D_PRINTF("[SMBus] RxFull\n");

    gSmbusI2cInfo.status = SMBUS_STATUS_WAIT;

    uint32_t bufIdx = 0;
    for (uint32_t idx = 0; idx < SMBUS_RX_FIFO_THRESHOLD; idx++)
    {
        bufIdx = gI2cRxBufStart + gI2cRxBufOffset + idx;
        bufIdx = bufIdx % SMBUS_BUF_MAX_SIZE;
        gSmbusI2cRxBuf[bufIdx] = HalI2c_ReadData(cI2cPort1);

        #if NVME_MI_PRINT_INTR_RAWDATA
        D_PRINTF("%02X ", gSmbusI2cRxBuf[bufIdx]);
        #endif
    }
    gI2cRxBufOffset = gI2cRxBufOffset + SMBUS_RX_FIFO_THRESHOLD;

    #if NVME_MI_PRINT_INTR_RAWDATA
    D_PRINTF("\n");
    #endif

    HalI2c_EnableIntr(cI2cPort1, cI2cIrqRxFull);
}

//-----------------------------------------------------------------------------
/**
    @brief Tx abort irq handler.

    @param[in] none

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_TxAbrtHandler (void)
{
    uint32_t abortSource = GetSmbTxAbrtSource() & 0x0002FFFF;
    Error_t error = cEcNoError;
    SmbErrTraceLog errTraceLogMsgBuf = {NULL};
    HalI2c_ClrIrqStatus(cI2cPort1, cI2cIrqTxAbrt);

    Debug_Log(cLogNvmeMI, cLogError, ("[TxAbort] %d, 0x%X|retry %d\n", gSmbusI2cInfo.status, abortSource, gTxRetryCnt));
    #if (SMBUS_MCTP_TEST != TRUE)
    if (abortSource & BIT(ABRT_7B_ADDR_NOACK) || abortSource & BIT(ABRT_TXDATA_NOACK))
    {
        SmbusI2cBuf_t* pBuf = gFlySmbusCmd;
        if (pBuf != NULL)
        {
            if (gTxRetryCnt > 0)
            {
                #if (SMBUS_RETRY_TEST)
                if (gTxRetryCnt <= (SMBUS_TX_RETRY_CNT - 7))
                {
                    pBuf->slaveAddr = pBuf->tempSlvAddr;
                    Debug_Log(cLogNvmeMI, cLogError, ("[Tx Retry]\n"));
                }
                #endif
                SmbusI2c_PushHead(SMBUS_I2C_POOL_SEND, pBuf);
                gTxRetryCnt--;
            }
            else
            {
                MEM_CLR(pBuf, sizeof(SmbusI2cBuf_t));
                SmbusI2c_PushTail(SMBUS_I2C_POOL_FREE, pBuf);
                gTxRetryCnt = SMBUS_TX_RETRY_CNT;
            }
        }

        /// Set SMBus work mode as Slave
        error = HalI2c_SetWorkMode(cI2cPort1, cI2cSlave, 0);
        if (cEcNoError != error)
        {
            Debug_Log(cLogNvmeMI, cLogError, ("[TxAbrt] err|0x%X\n", error));
        }

        gFlySmbusCmd = NULL;
        gSmbusI2cInfo.status = SMBUS_STATUS_IDLE;
    }
    #endif

    #if 0
    // By MI spec 2.2  The Management Endpoint treats a STOP condition due to
    // excessive SMBus NACKs as an implicit Pause Control Primitive
    if (abortSource & BIT(ABRT_TXDATA_NOACK))
    {
        gImplicitPauseFlag = TRUE;
    }
    #endif

    HalI2c_ClrIrqStatus(cI2cPort1, cI2cIrqTxAbrt);

    #if (_CLUSTER_ == _EX_CLUSTER_)
    // Update Statistic Info
    switch (abortSource)
    {
        case BIT(ABRT_SDA_STUCK_AT_LOW):
            gSmbusStats.AbortTimeoutCnt++;
        case BIT(ABRT_SLVRD_INTX):
            gSmbusStats.AbortSlvRdCnt++;
        case BIT(ABRT_SLV_ARBLOST):
            gSmbusStats.AbortSlvARBLostCnt++;
            gSmbusStats.ARPCmdArbiLostCnt++;
        case BIT(ABRT_SLVFLUSH_TXFIFO):
            gSmbusStats.AbortSlaveFlushTx++;
        case BIT(ARB_LOST):
            gSmbusStats.AbortARBLostCnt++;
        case BIT(ABRT_MASTER_DIS):
            gSmbusStats.AbortMasterDisCnt++;
        default:
            break;
    }

    {
        #include "RegI2cPort1Interface.h"
        // Record Error TraceLog
        I2cPort1Interface_t* pI2cPort = (I2cPort1Interface_t*) (HalI2c_GetI2cPortAddress(cI2cPort1));

        errTraceLogMsgBuf.smbControl    = pI2cPort->i2cControlPort1.all;
        //D_PRINTF("[TxAbort] 7-1\n");
        errTraceLogMsgBuf.smbStatus[0]  = pI2cPort->i2cEnablePort1.all;
        //D_PRINTF("[TxAbort] 7-2\n");
        errTraceLogMsgBuf.smbStatus[1]  = pI2cPort->i2cStatusPort1.all;
        //D_PRINTF("[TxAbort] 7-3\n");
        errTraceLogMsgBuf.smbStatus[2]  = pI2cPort->i2cTransmitFifoLevelPort1.all;
        //D_PRINTF("[TxAbort] 7-4\n");
        errTraceLogMsgBuf.abortSource   = abortSource;
        //D_PRINTF("[TxAbort] 7-5\n");

        if (CHK_INIT_BMP((CPU_FUNC_EXTRA_MAIN), cInitBmpExtraTraceLog))
            TRACELOG_RECORD_ERROR(cTrSmbusTxAbort, &errTraceLogMsgBuf, 20);
    }

    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Stop irq handler.

    @param[in] none

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_StopHandler (void)
{
    DeviceProperty_t* pDeviceproperty = (DeviceProperty_t*) (HW_DDR_M7DP_ADDR);

    SmbusI2cBuf_t* pBuf = NULL;
    HalI2c_ClrIrqStatus(cI2cPort1, cI2cIrqStopDet);
    //D_PRINTF("[Stop0] st|%d, %d, RX_F_LR|%d\n", gSmbusI2cInfo.status, HalI2c_IsRecvFifoNotEmpty(cI2cPort1), HalI2c_GetNumberOfValidDataEntries(cI2cPort1));

    if (gSmbusI2cInfo.status == SMBUS_STATUS_WAIT)
    {
        // Rx full
        //D_PRINTF("[Stop1] SlvNACK, %d\n", gSmbusI2cInfo.status);
        HalI2c_GenSlvDataNACK(cI2cPort1, TRUE);
    }
    else
    {
        #if (SMBUS_MCTP_TEST != TRUE)
            if (gSmbusI2cInfo.status == SMBUS_STATUS_HOLD) // after send smbus and stop signal
            {
                Error_t error;
                SmbusI2cBuf_t* pBuf = gFlySmbusCmd;

                //D_PRINTF("[Stop2] %01x|%d\n", gSmbusI2cInfo.status, gTxRetryCnt);
                MEM_CLR(pBuf, sizeof(SmbusI2cBuf_t));
                SmbusI2c_PushTail(SMBUS_I2C_POOL_FREE, pBuf);

                gFlySmbusCmd = NULL;
                gTxRetryCnt  = SMBUS_TX_RETRY_CNT;

                /// Set SMBus work mode as Slave
                error = HalI2c_SetWorkMode(cI2cPort1, cI2cSlave, 0);
                if (cEcNoError != error)
                {
                    Debug_Log(cLogNvmeMI, cLogError, ("[Stop3] err|0x%X\n", error));
                }
            }

            if (gSmbusI2cInfo.status == SMBUS_STATUS_BUSY)  // after read request and stop signal
            {
                //Debug_Log(cLogNvmeMI, cLogInfo, ("VPD/BM Data Transfered %d, 0x%01x\n", gSlaveTxIndex, gAddrTag));

                if (gAddrTag == SMBUS_ADDR_BM && gSlaveTxIndex >= 32)
                {
                    gBmData.Cmd0.SFLGS.Arbitration = SMBUS_ARBIT_SET;
                }

                #if (_CLUSTER_ == _EX_CLUSTER_)
                uint16_t txDataLen = gSlaveTxIndex - gTraceLogBuf.d.cmdCode;
                gTraceLogBuf.d.txDataLen = txDataLen;

                if (gAddrTag == SMBUS_ADDR_VPD)
                {
                    NvmeMiVPD_t* pVPD = (NvmeMiVPD_t*)SYSINFO->d.MiscData.d.vpdInfo.vpdData;
                    gTraceLogBuf.d.slaveAddr = HalI2c_SmbusGetOptSlaveAddr(0x2);
                    MEM_COPY((void *)&gTraceLogBuf.d.dpSN[0],   pDeviceproperty->productInfo.serialNumber.serialNumber, 20);
                    MEM_COPY((void *)&gTraceLogBuf.d.sendSN[0], (void*)pVPD->ProductInfo.PSN, 20);
                    gTraceLogBuf.d.mode = 0x01;
                    if (CHK_INIT_BMP((CPU_FUNC_EXTRA_MAIN), cInitBmpExtraTraceLog))
                        TRACELOG_RECORD_INFO(cTrOobSmbusVpdCmd, &gTraceLogBuf, 48);
                }
                else if (gAddrTag == SMBUS_ADDR_BM)
                {
                    gTraceLogBuf.d.slaveAddr = HalI2c_SmbusGetOptSlaveAddr(0x3);
                    MEM_COPY((void *)&gTraceLogBuf.d.dpSN[0],   pDeviceproperty->productInfo.serialNumber.serialNumber, 20);
                    MEM_COPY((void *)&gTraceLogBuf.d.sendSN[0], gBmData.Cmd8.NVMeSN, 20);
                    gTraceLogBuf.d.mode = 0x11;
                    if (CHK_INIT_BMP((CPU_FUNC_EXTRA_MAIN), cInitBmpExtraTraceLog))
                        TRACELOG_RECORD_INFO(cTrOobSmbusBasicManageCmd, &gTraceLogBuf, 48);
                }
                #endif
            }
        #endif

        gSmbusI2cInfo.status = SMBUS_STATUS_IDLE;
        //D_PRINTF("[Stop4] %01x, %d\n", gAddrTag, HalI2c_IsRecvFifoNotEmpty(cI2cPort1));
    }

    //D_PRINTF("[-#] 4-1 t|%d\n", gAddrTag);

    /// Host send packets to device
    if (HalI2c_IsRecvFifoNotEmpty(cI2cPort1))
    {
        //D_PRINTF("[-#] 4-2 t|%d\n", gAddrTag);
        if (gAddrTag == SMBUS_ADDR_BM || gAddrTag == SMBUS_ADDR_VPD)
        {
            uint32_t cmdCode = HalI2c_ReadData(cI2cPort1);
            if (gAddrTag == SMBUS_ADDR_BM && cmdCode == BM_CMDCODE_RST_ARBIT)
            {
                Debug_Log(cLogNvmeMI, cLogInfo, ("[BM] Clear ARBIT\n"));
                gBmData.Cmd0.SFLGS.Arbitration = SMBUS_ARBIT_CLR;
                HalI2c_EnableIntr(cI2cPort1, cI2cIrqRxFull);
                // need to consider
                gAddrTag = 0x0;
            }
            else
            {
                // rdReq handle offset
                uint32_t hostRdOffst = 0;
                hostRdOffst = cmdCode;
                gSlaveTxIndex = hostRdOffst;
                gTraceLogBuf.d.cmdCode = hostRdOffst;
                //D_PRINTF("[Smbus] RdReq-1, %d, %d\n", gSlaveTxIndex, gAddrTag);
                if (gAddrTag == SMBUS_ADDR_BM)
                {
                    // Update BM data structure
                    BM_UpdateContent(gSlaveTxIndex);
                    gSmbusStats.BMCmdCnt++;
                }
                else if (gAddrTag == SMBUS_ADDR_VPD)
                {
                    #if (_CLUSTER_ == _EX_CLUSTER_)
                        VPD_OneTimeInit();
                        gisCmdCodeRd = TRUE;
                    #endif
                }
                gisCmdCodeRd = TRUE;
            }
        }
        else
        {
            uint32_t pktLength = HalI2c_GetNumberOfValidDataEntries(cI2cPort1);
            //D_PRINTF("[Stop5] RemainData|%d, %d\n", HalI2c_GetNumberOfValidDataEntries(cI2cPort1), pktLength);
            uint32_t bufIdx = 0;

            for (uint32_t idx = 0; idx < pktLength; idx++)
            {
                bufIdx = gI2cRxBufStart + gI2cRxBufOffset + idx;
                bufIdx = bufIdx % SMBUS_BUF_MAX_SIZE;
                gSmbusI2cRxBuf[bufIdx] = HalI2c_ReadData(cI2cPort1);
                #if NVME_MI_PRINT_INTR_RAWDATA
                D_PRINTF("%02X ", gSmbusI2cRxBuf[bufIdx]);
                #endif
            }
            gI2cRxBufOffset += pktLength;

            #if NVME_MI_PRINT_INTR_RAWDATA
            D_PRINTF("\n");
            #endif

            gSmbusI2cInfo.status = SMBUS_STATUS_IDLE;
            HalI2c_GenSlvDataNACK(cI2cPort1, FALSE);

            pBuf = SmbusI2c_PopHead (SMBUS_I2C_POOL_FREE);
            pBuf->length = gI2cRxBufOffset;
            pBuf->start = gI2cRxBufStart;

            SmbusI2c_PushTail(SMBUS_I2C_POOL_RECV, pBuf);
            gI2cRxBufStart = gI2cRxBufStart + gI2cRxBufOffset;
            gI2cRxBufStart %= SMBUS_BUF_MAX_SIZE;
            gI2cRxBufOffset = 0;
        }
    }

    gAddrTag = 0x0;
}
//-----------------------------------------------------------------------------
/**
    @brief SCL low timeout irq handler.

    @param[in] none

    @return
**/
//-----------------------------------------------------------------------------
#if (_CLUSTER_ == _EX_CLUSTER_)
DRAM_CODE void SmbusI2c_SclLowHandler(void)
{
    uint32_t irqStatus = 0;

    HalI2c_ClrIrqStatus(cI2cPort1, cI2cIrqSclStuckAtLow);
    HalIrqNvic_Disable(cIrqI2c1);
    HalI2c_Enable(cI2cPort1, FALSE);

    HalI2c_Enable(cI2cPort1, TRUE);
    HalIrqNvic_Enable(cIrqI2c1);

    irqStatus = HalI2c_GetIrqStatus(cI2cPort1);
    if (CHK_INIT_BMP((CPU_FUNC_EXTRA_MAIN), cInitBmpExtraTraceLog))
        TRACELOG_RECORD_ERROR(cTrSmbusClkLow, &irqStatus, sizeof(uint32_t));

    Debug_Log(cLogNvmeMI, cLogError, ("SMBus SCL stuck low reset\n"));
}
#endif
//-----------------------------------------------------------------------------
/**
    @brief Start irq handler.

    @param[in] none

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_StartHandler (void)
{
    HalI2c_ClrIrqStatus(cI2cPort1, cI2cIrqStartDet);
    //D_PRINTF("[SMBus] S_Start, %01x\n", gSmbusI2cInfo.status);

    gisCmdCodeRd = FALSE;
    // D_PRINTF("[Start1] %01x\n", gSmbusI2cInfo.status);
}
#if (SMBUS_MCTP_TEST)

//-----------------------------------------------------------------------------
/**
    @brief Read Request irq handler.

    @param[in] none

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SmbusI2c_RdReqHandler (void)
{
    // D_PRINTF("RdReq***\n");
    HalI2c_ClrIrqStatus(cI2cPort1, cI2cIrqRdReq);
    gSmbusI2cInfo.status = SMBUS_STATUS_HOLD;

    if (gSmbusI2cInfo.bufCnt[SMBUS_I2C_POOL_SEND] > 0)
    {
        SmbusI2cBuf_t* pBuf = SmbusI2c_PopHead(SMBUS_I2C_POOL_SEND);

        HalI2c_SlaveTx(cI2cPort1, pBuf->pData);
        // D_PRINTF("RdReq***: 0x%02x, %d\n", *((uint8_t*)pBuf->pData), pBuf->length);
        pBuf->pData ++;
        pBuf->length --;

        if (pBuf->length <= SMBUS_NO_PACKET)
        {
            // D_PRINTF("RdReq***:%d\n", gSmbusI2cInfo.bufCnt[SMBUS_I2C_POOL_SEND]);
            MEM_CLR(pBuf, sizeof(SmbusI2cBuf_t));
            SmbusI2c_PushTail(SMBUS_I2C_POOL_FREE, pBuf);
        }
        else
        {
            SmbusI2c_PushHead(SMBUS_I2C_POOL_SEND, pBuf);
        }
    }
    else
    {
        // D_PRINTF("RdReq222\n");
        uint8_t dummy = 0x00;
        HalI2c_SlaveTx(cI2cPort1, &dummy); // NACK response
    }
}

#else
//-----------------------------------------------------------------------------
/**
    @brief Check SMBus I2c Tx buffer.

    @param[in] none

    @return
**/
//-----------------------------------------------------------------------------
void SmbusI2c_CheckI2cTxBuf (void)
{
    if (gSmbusI2cInfo.bufCnt[SMBUS_I2C_POOL_SEND] > 0)
    {
        if (gSmbusI2cInfo.status == SMBUS_STATUS_IDLE)
        {
            Error_t error = cEcNoError;
            SmbusI2cBuf_t* pBuf = NULL;

            pBuf = SmbusI2c_PopHead(SMBUS_I2C_POOL_SEND);

            error = HalI2c_SetWorkMode(cI2cPort1, cI2cMaster, 0);
            if (cEcNoError != error)
            {
                Debug_Log(cLogNvmeMI, cLogError, ("error = 0x%4x\n", error));
            }

            gSmbusI2cInfo.status = SMBUS_STATUS_HOLD;
            /// Send message
            error = HalI2c_MasterWrite(cI2cPort1, pBuf->slaveAddr, pBuf->pData, pBuf->length, FALSE);
            if (cEcNoError != error)
            {
                Debug_Log(cLogNvmeMI, cLogError, ("MstrWr error: 0x%x, DestAddr: 0x%x\n", error, pBuf->slaveAddr));
            }
            else
            {
                // Debug_Log(cLogNvmeMI, cLogDebug, ("SMBus: Success to send message !\n"));
            }
            Debug_Log(cLogNvmeMI, cLogDebug, ("MstrWr, DestAddr: 0x%x\n", pBuf->slaveAddr));

            gFlySmbusCmd = pBuf;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Read Request irq handler (For VPD).

    @param[in] none

    @return
**/
//-----------------------------------------------------------------------------
IDS_CODE void SmbusI2c_RdReqHandler (void)
{
    uint16_t hostRdOffst = 0;
    //D_PRINTF("[Smbus] RdReq-0, %d\n", HalI2c_GetNumberOfValidDataEntries(cI2cPort1));
    HalI2c_ClrIrqStatus(cI2cPort1, cI2cIrqRdReq);

    gSmbusI2cInfo.status = SMBUS_STATUS_BUSY;
    // if no pass by stop -> FIFO has something
    if ((gisCmdCodeRd == FALSE) && (gAddrTag > SMBUS_ADDR_MI))
    {
        hostRdOffst   = HalI2c_ReadData(cI2cPort1);
        gSlaveTxIndex = hostRdOffst;
        gTraceLogBuf.d.cmdCode = hostRdOffst;
        //D_PRINTF("[Smbus] RdReq-1, %d, %d\n", gSlaveTxIndex, gAddrTag);
        if (gAddrTag == SMBUS_ADDR_BM)
        {
            // Update BM data structure
            BM_UpdateContent(gSlaveTxIndex);
            gSmbusStats.BMCmdCnt++;
        }
        #if (_CLUSTER_ == _EX_CLUSTER_)
        else if (gAddrTag == SMBUS_ADDR_VPD)
            VPD_OneTimeInit();
        #endif
        gisCmdCodeRd = TRUE;
    }

    if (gSmbusI2cInfo.bufCnt[SMBUS_I2C_POOL_SEND+gAddrTag] > 0)
    {
        //D_PRINTF("[Smbus] RdReq-2, %d\n", gAddrTag);
        SmbusI2cBuf_t* pBuf = gSmbusI2cInfo.bufHead[SMBUS_I2C_POOL_SEND+gAddrTag];
        if (gSlaveTxIndex >= pBuf->length)
        {
            gSlaveTxIndex = 0;
        }

        //D_PRINTF("RdReq##, %d, data: %x\n", gSlaveTxIndex, pBuf->pData[gSlaveTxIndex]);
        HalI2c_SlaveTx(cI2cPort1, &pBuf->pData[gSlaveTxIndex]);
        gSlaveTxIndex ++;
    }
    else
    {
        //D_PRINTF("[Smbus] RdReq-3, %d\n", gAddrTag);
        Debug_Log(cLogNvmeMI, cLogError, ("VPD no data!\n"));

        uint8_t dummy = 0x0;
        HalI2c_SlaveTx(cI2cPort1, &dummy);
    }
}

DRAM_CODE void SmbusI2c_Slv2VPDHandler (void)
{
    //D_PRINTF("Slv2_Vpd\n");
    HalI2c_ClrIrqStatus(cI2cPort1, cI2cIrqSlvAddr2Tag);
    gAddrTag = SMBUS_ADDR_VPD;
}

DRAM_CODE void SmbusI2c_Slv3BMHandler (void)
{
    //D_PRINTF("Slv3_Bm\n");
    HalI2c_ClrIrqStatus(cI2cPort1, cI2cIrqSlvAddr3Tag);
    gAddrTag = SMBUS_ADDR_BM;
}
DRAM_CODE void SmbusArp_AssignAddrHandler (void)
{
    HalI2c_SmbusClearInterrupt(cI2cSmbusIrqArpAssignCmd);
    gSmbusStats.ARPCmdCnt++;
}
DRAM_CODE void SmbusArp_PECNackHandler (void)
{
    HalI2c_SmbusClearInterrupt(cI2cSmbusIrqTargetRxPECNack);
    gSmbusStats.ARPCmdOthersCnt++;
}
DRAM_CODE void SmbusArp_SuspendHandler (void)
{
    HalI2c_SmbusClearInterrupt(cI2cSmbusIrqSuspend);
    gSmbusStats.ARPCmdOthersCnt++;
}
DRAM_CODE void SmbusArp_AlertHandler (void)
{
    HalI2c_SmbusClearInterrupt(cI2cSmbusIrqAlert);
    gSmbusStats.ARPCmdOthersCnt++;
}

#endif
