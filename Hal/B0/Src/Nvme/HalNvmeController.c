//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/*******************************************************************************//**
*
* @file HalNvmeController.c
*
* <NVMe Controller Register code>
*
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_IDS

#include "HalNvmeController.h"
#include "HalNvmeStsm.h"
#include "NvmeSramData.h"
#include "RegNvmeCent.h"
#include "HalNvmeCreg.h"
//#include "HalPcieLink.h"
#include "FwConfig.h"
#include "TraceLogRecord.h"
#include "Debug.h"
/***********************************************************************************
* *                                                                                *
* Constant Definitions *                                                           *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Macros Definitions *                                                             *
* *                                                                                *
***********************************************************************************/
#define MAX_QUEUE_OF_SINGLE_FUNC                (NUMBER_OF_HW_IO_QUEUE + 1)   // The maximum number of queues that a single function can have

/***********************************************************************************
* *                                                                                *
* Private Data Type Definitions *                                                  *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Private Function Proto-type Definitions *                                        *
* *                                                                                *
***********************************************************************************/
static bool IsCrimsSupport(uint32_t funId);
static bool IsCrwmsSupport(uint32_t funId);
static bool IsCrimeEnable(uint32_t funId);

/***********************************************************************************
* *                                                                                *
* Data declaration: Private or Public *                                            *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Imported Data Proto-type Without Header Include *                                *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Imported Function Proto-type Without Header Include *                            *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Public Function Definitions *                                                    *
* *                                                                                *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Initialize NVMe Admin Queue.

    @param[in]  funId              Function ID

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
#if (_CLUSTER_ != 2)
DRAM_CODE
#endif
Error_t HalNvme_ControllerInitAdminQueue(uint32_t funId)
{
    NvmeQueueStatusEntrySq_t sramSq;
    NvmeQueueStatusEntryCq_t sramCq;
    NvmeQueueStatusRegSqEntry_t regSq;
    NvmeQueueStatusRegCqEntry_t regCq;
    uint32_t qCamIndex, ivCamIndex;

    CHECK_FID_RANGE(funId, cEcOutOfRange);

    // Map admin Queue ID and MSI-X ID to CAM index.
    qCamIndex = HalNvme_CtrlRegCamSearchExist(cQueueCam, funId, 0);
    if (qCamIndex == INVALID_CAM_INDEX)
    {
        qCamIndex = HalNvme_CtrlRegCamSearchAlloc(cQueueCam);
        HalNvme_ControllerSetQueueCamEntry(qCamIndex, funId, 0, TRUE);
    }
    ivCamIndex = HalNvme_CtrlRegCamSearchExist(cVectorCam, funId, 0);

    // Set up Admin Queue status
    sramSq.all = 0;
    sramSq.b.size = rNvmeController.controller[funId].AQA.b.ASQS;   // Admin Submission Queue Size
    rNvmeController.queueStatus[qCamIndex].sq.all = sramSq.all;

    sramCq.all = 0;
    sramCq.b.size = rNvmeController.controller[funId].AQA.b.ACQS;   // Admin Completion Queue Size
    sramCq.b.vector = ivCamIndex;
    rNvmeController.queueStatus[qCamIndex].cq.all = sramCq.all;

    // Queue Status Table (Register portion)
    regSq.all = 0;
    regSq.b.QC = 1;     // Queue Created
    regSq.b.CT = 1;     // Contiguous, whether the SQ is physically contiguous
    regSq.b.Init = 1;   // Indicates whether the SQ is just created
    rNvmeController.queueReg[qCamIndex].sq.all = regSq.all;

    regCq.all = 0;
    regCq.b.QC = 1;     // Queue Created, cleared when the CQ is deleted
    regCq.b.CT = 1;     // Contiguous, whether the CQ is physically contiguous
    regCq.b.IE = 1;     // Interrupt Enable, the CQ's interrupt is enabled
    regCq.b.Init = 1;   // Indicates whether the CQ is just created or deleted
    regCq.b.PH = 1;     // Phase, Keeps the posting status of the CQ.
    rNvmeController.queueReg[qCamIndex].cq.all = regCq.all;

    // Queue PRP Table 1 (CMD PRP Table)
    rNvmeController.cmdPrp[qCamIndex].sqPrp = rNvmeController.controller[funId].ASQB;
    rNvmeController.cmdPrp[qCamIndex].cqPrp = rNvmeController.controller[funId].ACQB;

    // Queue PRP Table 2 (Current PRP Table)
    rNvmeController.currentPrp[qCamIndex].cqPrp = rNvmeController.controller[funId].ACQB;

    // Ready to process commands
    HalNvme_StsmSetInterruptVectorValid(ivCamIndex, true);

    HalNvme_StsmSetInterruptVectorCoalescing(ivCamIndex, DISABLE); 

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure NVMe Controller Capabilities.

    @param[in]  funId              function Id
                pNvmeCap           A pointer to transmit NVMe Controller Capabilities information.                                                        \n
                                   When you change the value of Doorbell Stride, please make sure the configuration of MSIx table,                        \n
                                   PBA table and PCIe BAR size match the change. Use 'HalPcie_LinkSetupMsixCap' to configure PF MSIx table and PBA table, \n
                                   'HalPcie_LinkMapNvmeSpace' to configure iATU address, 'HalPcie_LinkSetupSriovCap' to configure VF Capability.          \n
                                   You also can use 'HalPcie_CheckDbStrideConsistent' to check whether the configuration match with each other.

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
                                   cEcInvalidParameter: pNvmeCap is NULL, or The value of nvmeDstrd is not supported
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerConfigureCap(uint32_t funId, NvmeCap_t const *pNvmeCap)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);
    CHECK_POINTER_VALUE(pNvmeCap, cEcInvalidParameter);
    CHECK_DSTRD_RANGE(pNvmeCap->b.DSTRD);
    CHECK_TO_RANGE(pNvmeCap->b.TO, cEcOutOfRange);

    rNvmeController.controller[funId].CAP.all = pNvmeCap->all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Controller Memory Buffer Capabilities.

    @param[in]  funId              function Id
                size               the size of the Controller Memory Buffer available for use by the host.
                                   The size is in multiples of the Size Unit. The total CMB memory buffer size = size * sizeUnit in bytes.
                sizeUnit           Indicates the granularity of the Size
                offset             Indicates the offset of the Controller Memory Buffer in multiples of the Size Unit
                dataTypesSupport   CMB support Data types in Controller Memory Buffer

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range.
                                   cCmbSizeUnitInvalid: size or sizeUnit or dataTypesSupport is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerConfigureCmbCap(uint32_t funId, uint32_t size, NvmeCmbSizeUnitMode_t sizeUnit, uint32_t offset, NvmeCmbSupportDataTypes_t dataTypesSupport)
{
    NvmeCmbLoc_t cmbLoc = {0};
    NvmeCmbSz_t cmbSize = {0};

    CHECK_FID_RANGE(funId, cEcOutOfRange);
    if (size == 0)
    {
        return cEcInvalidParameter;
    }
    if (sizeUnit >= cCmbSizeUnitInvalid)
    {
        return cEcInvalidParameter;
    }
    if (dataTypesSupport >= cNvmeCmbDataTypesInvalid)
    {
        return cEcInvalidParameter;
    }

    cmbLoc.b.OFST   = offset;
    cmbLoc.b.BIR    = cPcieBar4;
    cmbSize.b.SZ    = size;
    cmbSize.b.SZU   = sizeUnit;

    switch(dataTypesSupport)
    {
        case cNvmeCmbSq:
            cmbSize.b.SQS = 1;
            break;

        case cNvmeCmbSqMixed:
            cmbSize.b.SQS = 1;
            cmbLoc.b.CQMMS = 1;
            break;

        case cNvmeCmbSqPrp:
            cmbSize.b.SQS = 1;
            cmbSize.b.LISTS = 1;
            break;

       case cNvmeCmbPrpRData:
            cmbSize.b.LISTS = 1;
            cmbSize.b.RDS = 1;
            break;

       case cNvmeCmbPrpWData:
            cmbSize.b.LISTS = 1;
            cmbSize.b.WDS = 1;
            break;

        case cNvmeCmbSqPrpRData:
            cmbSize.b.SQS = 1;
            cmbSize.b.LISTS = 1;
            cmbSize.b.RDS = 1;
            break;

        case cNvmeCmbSqPrpWData:
            cmbSize.b.SQS = 1;
            cmbSize.b.LISTS = 1;
            cmbSize.b.WDS = 1;
            break;

        case cNvmeCmbSqPrpRwData:
            cmbSize.b.SQS = 1;
            cmbSize.b.LISTS = 1;
            cmbSize.b.RDS = 1;
            cmbSize.b.WDS = 1;
            break;

        case cNvmeCmbSqCqPrpRData:
            cmbSize.b.SQS = 1;
            cmbSize.b.CQS = 1;
            cmbSize.b.LISTS = 1;
            cmbSize.b.RDS = 1;
            break;

        case cNvmeCmbSqCqPrpWData:
            cmbSize.b.SQS = 1;
            cmbSize.b.CQS = 1;
            cmbSize.b.LISTS = 1;
            cmbSize.b.WDS = 1;
            break;

        case cNvmeCmbSqCqPrpRwData:
            cmbSize.b.SQS = 1;
            cmbSize.b.CQS = 1;
            cmbSize.b.LISTS = 1;
            cmbSize.b.RDS = 1;
            cmbSize.b.WDS = 1;
            break;

        case cNvmeCmbSqCqPrp:  //srs
            cmbSize.b.SQS = 1;
            cmbSize.b.CQS = 1;
            cmbSize.b.LISTS = 1;
            cmbLoc.b.CDPCILS = 1;
            cmbLoc.b.CDPMLS = 1;
            break;

        default:
            break;
    }

    rNvmeController.controller[funId].CMBLOC.all = cmbLoc.all;
    rNvmeController.controller[funId].CMBSZ.all  = cmbSize.all;
    return cEcNoError;
}

Error_t HalNvme_ControllerConfigurePmrCap(uint32_t funId, PcieBarIndx_t barIdx, PmrCapConfig_t pmrCfg)
{
    NvmePmrCap_t pmrCap = {0};
    NvmePmrEbs_t pmrEbs = {0};

    CHECK_FID_RANGE(funId, cEcOutOfRange);
    if((barIdx <= cPcieBar1) || (barIdx >= cPcieBarNum))
    {
        return cEcOutOfRange;
    }

    //config PMRCAP
    pmrCap.all = 0;
    /// soc capbility
    pmrCap.b.CMSS = 0;
    pmrCap.b.PMRWBM = 0;
    pmrCap.b.RDS = 0;
    pmrCap.b.WDS = 0;
    /// application config
    pmrCap.b.BIR = barIdx;
    pmrCap.b.PMRTO = pmrCfg.timeWait;
    pmrCap.b.PMRTU = pmrCfg.timeUnit;

    rNvmeController.controller[funId].PMRCAP = pmrCap;

    return cEcNoError;
}

Error_t HalNvme_ControllerConfigurePmrElasticBuf(uint32_t funId, PmrElasticConfig_t pmrCfg)
{
    NvmePmrEbs_t  pmrEbs = {0};
    NvmePmrSwtp_t pmrThroughput = {0};

    CHECK_FID_RANGE(funId, cEcOutOfRange);

    //config PMREBS
    pmrEbs.all = 0;
    /// soc capbility
    pmrEbs.b.RDBYPASS = 0; //memory reads not conflicting with memory writes in the PMR Elasticity Buffer MAY bypass those memory writes.
    /// application config
    pmrEbs.b.PMRWBZ = pmrCfg.bufferSizeBase;
    pmrEbs.b.PMRSZU = pmrCfg.bufferSizeUnit;

    pmrThroughput.all = 0;
    pmrThroughput.b.PMRSWTV = pmrCfg.sustainedWrThroughput;
    pmrThroughput.b.PMRSWTU = pmrCfg.throughputUnit;

    rNvmeController.controller[funId].PMREBS = pmrEbs;
    rNvmeController.controller[funId].PMRSWTP = pmrThroughput;

    return cEcNoError;
}

void HalNvme_ControllerPmrSetHealthStatus(uint32_t funId, NvmePmrHealthStatus_t healthSts)
{
    rNvmeController.controller[funId].PMRSTS.b.HSTS = healthSts;
}

void HalNvme_ControllerPmrSetReadyStatus(uint32_t funId, NvmePmrReady_t readySts)
{
    rNvmeController.controller[funId].PMRSTS.b.NRDY = readySts;
}

void HalNvme_ControllerPmrSetError(uint32_t funId, uint8_t errorCode)
{
    rNvmeController.controller[funId].PMRSTS.b.ERR = errorCode;
}

bool HalNvme_ControllerPmrGetPmrEnable(uint32_t funId)
{
    return (bool)rNvmeController.controller[funId].PMRCTL.b.EN;
}

//-----------------------------------------------------------------------------
/**
    @brief Get NVMe Controller register Maximum Queue Entries Supported(MQES)

    @param[in]  funId              function Id

    @return     uint32_t           Maximum Queue Entries Supported(MQES)
                                   0xFFFFFFFF: funId is out of range, FW shall check the input funId.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetMaxSupportedQueueEntries(uint32_t funId)
{
    CHECK_FID_RANGE(funId, U32_MAX);
    return (uint32_t)(rNvmeController.controller[funId].CAP.b.MQES);
}

//-----------------------------------------------------------------------------
/**
    @brief Get NVMe Controller register Contiguous Queues Required(CQR)

    @param[in]  funId              function Id

    @return     uint32_t           Contiguous Queues Required(CQR) value
                                   0xFFFFFFFF: funId is out of range, FW shall check the input funId.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetContiguousQueuesRequired(uint32_t funId)
{
    CHECK_FID_RANGE(funId, U32_MAX);
    return (uint32_t)(rNvmeController.controller[funId].CAP.b.CQR);
}

//-----------------------------------------------------------------------------
/**
    @brief Get NVMe Controller register Arbitration Mechanism Supported(AMS) value

    @param[in]  funId              function Id

    @return     uint32_t           Arbitration Mechanism Supported(AMS) value
                                   0xFFFFFFFF: funId is out of range, FW shall check the input funId.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetArbitrationMechanismSupported(uint32_t funId)
{
    CHECK_FID_RANGE(funId, U32_MAX);
    return (uint32_t)(rNvmeController.controller[funId].CAP.b.AMS);
}

//-----------------------------------------------------------------------------
/**
    @brief Configure NVMe VS register, which indicates the major, minor, and tertiary version in NVMe Spec. \n
           Use this API during Initializing an NVMe controller registers.

    @param[in]  funId              function Id
                pNvmeVs            VS information

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
                                   cEcInvalidParameter: pNvmeVs is NULL
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerConfigureVersion(uint32_t funId, NvmeVersion_t const *pNvmeVs)
{
    NvmeVersion_t nvmeVS;
    CHECK_FID_RANGE(funId, cEcOutOfRange);
    CHECK_POINTER_VALUE(pNvmeVs, cEcInvalidParameter);

    nvmeVS.all = pNvmeVs->all;
    rNvmeController.controller[funId].VS.all = nvmeVS.all;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear NVMe Controller interrupt mask.

    @param[in]  funId              Function Id

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerInterruptMaskClear(uint32_t funId)
{
    // Clear interrupt CSTS CQES/SQES
    CHECK_FID_RANGE(funId, cEcOutOfRange);
    rNvmeController.controller[funId].INTMC.all = U32_ALL_BIT_SET; // clear all interrupt mask
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear NVMe controller status. Use this API while reseting an NVMe controller.

    @param[in]  funId              Function Id

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerClearAllCsts(uint32_t funId)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);
    rNvmeController.controller[funId].CSTS.all = rNvmeController.controller[funId].CSTS.all & 0x10;              // clear all status
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear the subsystems reset status of NVMe function.

    @param[in]  funId              Function Id

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_ControllerClearNssro(uint32_t funId)
{
    rNvmeController.controller[funId].CSTS.b.NSSRO = 1;      // W1C
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the arbitration mechanism to be used.

    @param[in]  funId              Function Id
    @param[in]  value              Arbitration Mechanism Selected, this value include:
                                   0: Round Robin
                                   1: Weighted Round Robin with Urgent Priority Class
                                   7: Vendor Specific

    @return     Error_t            cEcNoError: Success.
                                   cEcInvalidParameter: FW shall check the value
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalNvme_ControllerCfgArbMech(uint32_t funId, uint32_t value)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);
    if(value >= BIT(3))
    {
        return cEcInvalidParameter;
    }
    if (rNvmeController.controller[funId].CC.b.EN == 0) //This value shall only be changed when EN is cleared to ‘0’
    {
        rNvmeController.controller[funId].CC.b.AMS = value;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get shutdown processing before a shutdown is occurring.

    @param[in]  funId              Function Id

    @return     NvmeCcShn_t        The shutdown notification values are defined as:
                                   cNvmeCcShnNo:     No notification; no effect
                                   cNvmeCcShnNormal: Normal shutdown notification
                                   cNvmeCcShnAbrupt: Abrupt shutdown notification
                                   cNvmeCcShnInvalid: abnormal or funId is out of range.
**/
//-----------------------------------------------------------------------------
DRAM_CODE NvmeCcShn_t HalNvme_ControllerGetShn(uint32_t funId)
{
    CHECK_FID_RANGE(funId, cNvmeCcShnInvalid);
    return rNvmeController.controller[funId].CC.b.SHN;
}

//-----------------------------------------------------------------------------
/**
    @brief Clean shutdown notification.

    @param[in]  funId              Function Id

    @return     NvmeCcShn_t        The shutdown notification values are defined as:
                                   cNvmeCcShnNo:     No notification; no effect
                                   cNvmeCcShnNormal: Normal shutdown notification
                                   cNvmeCcShnAbrupt: Abrupt shutdown notification
                                   cNvmeCcShnInvalid: abnormal or funId is out of range.
**/
//-----------------------------------------------------------------------------
NvmeCcShn_t HalNvme_ControllerCleanShn(uint32_t funId)
{
    CHECK_FID_RANGE(funId, cNvmeCcShnInvalid);
    rNvmeController.controller[funId].CC.b.SHN = 0;
    return cNvmeCcShnNo;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Nvme Controller register Memory Page size(MPS)

    @param[in]  funId              Function Id

    @return     uint32_t           Nvme Controller register Memory Page size value
                                   0xFFFFFFFF: funId is out of range, FW shall check the input funId.
**/
//-----------------------------------------------------------------------------
ITCM_CODE
uint32_t HalNvme_ControllerGetMemoryPageSize(uint32_t funId)
{
    CHECK_FID_RANGE(funId, U32_MAX);
    return rNvmeController.controller[funId].CC.b.MPS;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear the Nvme Controller Configuration of the specified function

    @param[in]  funId              Function Id

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerClearCc(uint32_t funId)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);
    rNvmeController.controller[funId].CC.all = 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the shutdown status of shutdown processing.

    @param[in]  funId             Function Id
    @param[in]  shst              The shutdown status values are defined as:
                                  cNvmeCcShStNoRequest: Normal operation (no shutdown has been requested)
                                  cNvmeCcShStOccurring: Shutdown processing occurring
                                  cNvmeCcShStComplete: Shutdown processing complete
                                  cNvmeCcShnInvalid: Invalid

    @return     Error_t            cEcNoError: Success.
                                   cEcInvalidParameter: FW shall check the shst
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetShst(uint32_t funId, NvmeCcShSt_t shst)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);
    if(shst >= cNvmeCcShStInvalid)
    {
        return cEcInvalidParameter;
    }
    rNvmeController.controller[funId].CSTS.b.SHST = shst;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the shutdown status of shutdown processing.

    @param[in]  funId              Function Id

    @return     NvmeCcShSt_t       The shutdown status values are defined as:
                                   cNvmeCcShStNoRequest: Normal operation (no shutdown has been requested)
                                   cNvmeCcShStOccurring: Shutdown processing occurring
                                   cNvmeCcShStComplete: Shutdown processing complete
                                   cNvmeCcShnInvalid: Invalid
**/
//-----------------------------------------------------------------------------
NvmeCcShSt_t HalNvme_ControllerGetShst(uint32_t funId)
{
    CHECK_FID_RANGE(funId, cNvmeCcShStInvalid);
    return rNvmeController.controller[funId].CSTS.b.SHST;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Nvme shutdown type, only available for 1333 B0

    @param[in]  funId             Function Id
    @param[in]  shutdownType      The shutdown type values are defined as:
                                  cNvmeCstsShController: Nvme controller shutdown
                                  cNvmeCstsShSubsystem: Nvme subsystem shutdown
                                  cNvmeCstsShTypeInvalid: Invalid shutdown type value

    @return     Error_t           cEcNoError: Success.
                                  cEcInvalidParameter: FW shall check the shutdownType
                                  cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetShutdownType(uint32_t funId, NvmeCstsShType_t shutdownType)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);
    if(shutdownType >= cNvmeCstsShTypeInvalid)
    {
        return cEcInvalidParameter;
    }
    rNvmeController.controller[funId].CSTS.b.ST = shutdownType;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the Nvme shutdown type, only available for 1333 B0

    @param[in]  funId              Function Id

    @return     NvmeCstsShType_t   The shutdown type values are defined as:
                                   cNvmeCstsShController: Nvme controller shutdown
                                   cNvmeCstsShSubsystem: Nvme subsystem shutdown
                                   cNvmeCstsShTypeInvalid: function Id out of range
**/
//-----------------------------------------------------------------------------
NvmeCstsShType_t HalNvme_ControllerGetShutdownType(uint32_t funId)
{
    CHECK_FID_RANGE(funId, cNvmeCstsShTypeInvalid);
    return rNvmeController.controller[funId].CSTS.b.ST;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Nvme subsystem shutdown control value, only available for 1333 B0

    @param[in]  funId              Function Id

    @return     uint32_t           Nvme Subsystem Shutdown value
                                   0xFFFFFFFF: funId is out of range, FW shall check the input funId.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetNssc(uint32_t funId)
{
    CHECK_FID_RANGE(funId, U32_MAX);

    //return rNvmeController.controller[funId].NSSD.b.NSSC;
    return U32_MAX;
}

//-----------------------------------------------------------------------------
/**
    @brief Set controller status ready

    @param[in]  funId              Function Id

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetCstsRdy(uint32_t funId)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);

    if (rNvmeController.controller[funId].CC.b.EN)
    {
        rNvmeController.controller[funId].CSTS.b.RDY = 1;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set controller status ready

    @param[in]  funId              Function Id

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerClrCstsRdy(uint32_t funId)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);

    if (0 == rNvmeController.controller[funId].CC.b.EN)
    {
        rNvmeController.controller[funId].CSTS.b.RDY = 0;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set controller status fatal error

    @param[in]  funId              Function Id

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetCstsCfs(uint32_t funId)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);

#if CO_SUPPORT_VIRTUALIZATION
    if ((rNvmeController.controller[funId].CC.b.EN) || (funId))
#else
    if (rNvmeController.controller[funId].CC.b.EN)
#endif	
    {
        if (!funId)
        {
            TRACELOG_RECORD_INFO(cTrCstsCFS, &funId, 4);
            Debug_Log(cLogCommon, cLogInfo,("CSTS CFS fid:%x\n", funId));
        }
        rNvmeController.controller[funId].CSTS.b.CFS = 1;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set boot partition size. Use this API during Initializing an NVMe controller registers
           or specialised Boot Partition Initialization

    @param[in]  funId              Function ID
    @param[in]  size               Boot partition size, this size should be the multiples of 128KB

    @return     Error_t            cEcNoError: Success.
                                   cEcInvalidParameter: FW shall check the size.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalNvme_ControllerSetBpSize(uint32_t funId, uint32_t size)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);
    if(size >= BIT(15))
    {
        return cEcInvalidParameter;
    }
    rNvmeController.controller[funId].BPINFO.b.BPSZ = size;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the identifier of the active Boot Partition.

    @param[in]  funId              Function ID

    @return     uint32_t           The identifier of the active Boot Partition
                                   0xFFFFFFFF: funId is out of range, FW shall check the input funId.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetActiveBpId(uint32_t funId)
{
    CHECK_FID_RANGE(funId, U32_MAX);
    return rNvmeController.controller[funId].BPINFO.b.ABPID;
}

DRAM_CODE Error_t HalNvme_ControllerSetActiveBpId(uint32_t funId, NvmeBpId_t bpId)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);
    if (bpId > cNvmeBpId1)
    {
        return cEcInvalidParameter;
    }
    rNvmeController.controller[funId].BPINFO.b.ABPID = bpId;
    return cEcNoError;
}

DRAM_CODE Error_t HalNvme_ControllerSetBpReadStatus(uint32_t funId, NvmeBpiRs_t status)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);
    rNvmeController.controller[funId].BPINFO.b.BRS = status;
    return cEcNoError;
}

DRAM_CODE uint64_t HalNvme_ControllerGetBpMemoryBufferLocation(uint32_t funId)
{
    CHECK_FID_RANGE(funId, U32_MAX);
    return rNvmeController.controller[funId].BPMBL;
}

DRAM_CODE uint32_t HalNvme_ControllerGetBpReadSize(uint32_t funId)
{
    CHECK_FID_RANGE(funId, U32_MAX);
    return rNvmeController.controller[funId].BPRSEL.b.BPRSZ * BP_READ_UNIT;
}

DRAM_CODE uint32_t HalNvme_ControllerGetBpReadOffset(uint32_t funId)
{
    CHECK_FID_RANGE(funId, U32_MAX);
    return rNvmeController.controller[funId].BPRSEL.b.BPROF;
}

DRAM_CODE uint32_t HalNvme_ControllerGetBpReadId(uint32_t funId)
{
    CHECK_FID_RANGE(funId, U32_MAX);
    return rNvmeController.controller[funId].BPRSEL.b.BPID;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Namespace Preset if NSPresetMode is set.

    @param[in]  nsId               namespace id (zero based)
    @param[in]  nsPresetInfo       namespace preset information

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: nsId is out of range, FW shall check the nsId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetNsPreset(uint16_t nsId, NvmeNamespacePreset_t nsPresetInfo)
{
    CHECK_NS_RANGE(nsId, cEcOutOfRange);
    rNvmeController.namespaceInfo[nsId].NSPreset = nsPresetInfo.all;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the specified namespace base LBA

    @param[in]  nsId               Namespace id

    @return     uint64_t           Base lba that is used for namespace LBA mapping.
                                   U64_MAX: nsId is out of range, FW shall check the input nsId.
**/
//-----------------------------------------------------------------------------
uint64_t HalNvme_ControllerGetNamespaceBaseLba(uint16_t nsId)
{
    CHECK_NS_RANGE(nsId, U64_MAX);
    return rNvmeController.namespaceInfo[nsId].BLBA;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the specified namespace size

    @param[in]  nsId               Namespace id

    @return     uint64_t           Total size of the namespace
                                   0: nsId is out of range, FW shall check the input nsId.
**/
//-----------------------------------------------------------------------------
uint64_t HalNvme_ControllerGetNamespaceSize(uint16_t nsId)
{
    CHECK_NS_RANGE(nsId, 0);
    return rNvmeController.namespaceInfo[nsId].NSZE;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the specified namespace preset

    @param[in]  nsId               Namespace id

    @return     uint32_t           Namespace preset value
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetNamespacePreset(uint16_t nsId)
{
    CHECK_NS_RANGE(nsId, U32_MAX);
    return rNvmeController.namespaceInfo[nsId].NSPreset;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the specified namespace en status

    @param[in]  nsId               Namespace id

    @return     ture               The namespace is enable
                false              The namespace is not enable
**/
//-----------------------------------------------------------------------------
bool HalNvme_ControllerIsNsEnabled(uint16_t nsId)
{
    CHECK_NS_RANGE(nsId, 0);
    return rNvmeController.namespaceInfo[nsId].EN;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the specified namespace Write protection Enable status

    @param[in]  nsId               Namespace id

    @return     ture               The namespace is enable
                false              The namespace is not enable
**/
//-----------------------------------------------------------------------------
bool HalNvme_ControllerIsNsWpEnabled(uint16_t nsId)
{
    CHECK_NS_RANGE(nsId, 0);
    return rNvmeController.namespaceInfo[nsId].WP;
}

//-----------------------------------------------------------------------------
/**
    @brief Set namespace table information

    @param[in]  nsId                Namespace id
    @param[in]  baseLba             Base LBA that is used for namespace LBA mapping.
    @param[in]  sizeInLbu           Namespace size, this value indicates the total size of the namespace in logical blocks.
    @param[in]  mdtsInLbu           MDTS in logical block unit, maximum data transfer size
    @param[in]  enWp                enable write protection
    @param[in]  enable              enable this namespace

    @return     Error_t             cEcNoError: Success.
                                    cEcOutOfRange: nsId is out of range, FW shall check the nsId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetNsInfo(uint16_t nsId, uint64_t baseLba, uint64_t sizeInLbu, uint32_t mdtsInLbu, bool enWp, bool enable)
{
    CHECK_NS_RANGE(nsId, cEcOutOfRange);

    rNvmeController.namespaceInfo[nsId].BLBA = baseLba;
    rNvmeController.namespaceInfo[nsId].NSZE = sizeInLbu;
    rNvmeController.namespaceInfo[nsId].MDTS = mdtsInLbu - 1; // 0's
    rNvmeController.namespaceInfo[nsId].WP = enWp? 1 : 0;
    rNvmeController.namespaceInfo[nsId].EN = enable? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the specified namespace owner, each bit indicate one function, for example, bit 0 is for function 0

    @param[in]  nsId               Namespace id

    @return     the specified ns owner
**/
//-----------------------------------------------------------------------------
uint64_t HalNvme_ControllerGetNamespaceOwner(uint16_t nsId)
{
    CHECK_NS_RANGE(nsId, 0);
    return rNvmeController.namespaceInfo[nsId].Owner;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear the specified namespace owner

    @param[in]  nsId               Namespace id

    @return     Error_t             cEcNoError: Success.
                                    cEcOutOfRange: nsId is out of range, FW shall check the nsId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerClearNamespaceOwner(uint16_t nsId)
{
    CHECK_NS_RANGE(nsId, cEcOutOfRange);
    rNvmeController.namespaceInfo[nsId].Owner = 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the specified function to become the owner of the specified namespace

    @param[in]  nsId               Namespace id
    @param[in]  fid                function id
    @param[in]  enable             true:enable the owner, false:disable the owner

    @return     Error_t             cEcNoError: Success.
                                    cEcOutOfRange: nsId or fid out of range, FW shall check the nsId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetNamespaceOwner(uint16_t nsId, uint32_t fid, bool enable)
{
    CHECK_NS_RANGE(nsId, cEcOutOfRange);
    CHECK_FID_RANGE(fid, cEcOutOfRange);
    volatile uint32_t* pFuncBmp = (volatile uint32_t*)&rNvmeController.namespaceInfo[nsId].Owner;
    if (enable)
    {
        BA_SET_U32_L2M(pFuncBmp, fid);
    }
    else
    {
        BA_CLR_U32_L2M(pFuncBmp, fid);
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable the specified namespace

    @param[in]  nsId               Namespace id
    @param[in]  enable             true:enable ns; false:disable ns

    @return     Error_t             cEcNoError: Success.
                                    cEcOutOfRange: nsId out of range, FW shall check the nsId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerEnableNamespace(uint16_t nsId, bool enable)
{
    CHECK_NS_RANGE(nsId, cEcOutOfRange);
    rNvmeController.namespaceInfo[nsId].EN = enable ? 1 : 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the write protection of the specified namespace

    @param[in]  nsId               Namespace id
    @param[in]  enable             true:enable ns write protection
                                   false:disable ns write protection

    @return     Error_t             cEcNoError: Success.
                                    cEcOutOfRange: nsId out of range, FW shall check the nsId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetNsWriteProtection(uint16_t nsId, bool enable)
{
    CHECK_NS_RANGE(nsId, cEcOutOfRange);
    rNvmeController.namespaceInfo[nsId].WP = enable ? 1 : 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set function id table.

    @param[in]  funId              Function Id
    @param[in]  pFunIdTable        Function id table information

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
                                   cEcInvalidParameter: pFunIdTable is NULL
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalNvme_ControllerSetFunctionIdTable(uint32_t funId, NvmeFunctionIdReg_t const *pFunIdTable)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);
    CHECK_POINTER_VALUE(pFunIdTable, cEcInvalidParameter);

    rNvmeController.fidMapping[funId].VFN = pFunIdTable->VFN;
    rNvmeController.fidMapping[funId].PID = pFunIdTable->PID;
    rNvmeController.fidMapping[funId].EV  = pFunIdTable->EV;
    rNvmeController.fidMapping[funId].VFV = pFunIdTable->VFV;
    rNvmeController.fidMapping[funId].PFN = pFunIdTable->PFN;
    #if CO_SUPPORT_VIRTUALIZATION
    rNvmeController.fidMapping[funId].MSIXTS = pFunIdTable->MSIXTS;
    #endif
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief nable/disable throughput management for specific VF entry

    @param[in] entry : The entry Id of function ID mapping table, from 0 to V-1. (V is the maxmum supported function number, 34 in Vail)
              enable: false: Disable throughput management of function true: Enable throughput management of function

    @return Error_t  cEcNoError: Success.
                     cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
DRAM_CODE Error_t HalNvme_ControllerEnableThroughput(uint32_t funId, bool enable)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);

    rNvmeController.fidMapping[funId].THEN = enable;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Max_DU for specific entry table

    @param[in] entry : The entry Id of function ID mapping table, from 0 to V-1. (V is the maxmum supported function number, 34 in Vail)
              MaxDu: Max_Du of function ID table entry, the maximum value of Max_Du is 0x1FFFFF

    @return Error_t  cEcNoError: Success.
                     cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalNvme_ControllerSetMaxDu(uint32_t funId, uint32_t MaxDu)
{
    CHECK_DU_RANGE(MaxDu, cEcOutOfRange);

    rNvmeController.fidMapping[funId].MaxDU = MaxDu;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Min_DU for specific entry table

    @param[in] entry : The entry Id of function ID mapping table, from 0 to V-1. (V is the maxmum supported function number, 34 in Vail)
              MinDu: Min_Du in function ID table entry

    @return     cEcNoError: Success.
                cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalNvme_ControllerSetMinDu(uint32_t funId, uint32_t MinDu)
{
    CHECK_DU_RANGE(MinDu, cEcOutOfRange);

    rNvmeController.fidMapping[funId].MinDU = MinDu;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  When CMDF_CFG_TH_PUT_FW_DW_UP_EN = 1,
            command fetcher won't update Cur_Du and FW could update Cur_DU for specific entry table manually,
            the maximum value of Cur_Du is 0x1FFFF

    @param[in] entry The entry Id of function ID mapping table, from 0 to V-1. (V is the maxmum supported function number, 34 in Vail)
              Cur_Du  The value of Cur_Du of entry in function ID Table

    @return     cEcNoError: Success.
                cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalNvme_ControllerSetCurDu(uint32_t funId, uint32_t CurDu)
{
    CHECK_DU_RANGE(CurDu, cEcOutOfRange);

    rNvmeController.fidMapping[funId].CurDU = CurDu;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear the MSI-X PBA of the specified queue

    @param[in]  qIndex             Queue index in the queue CAM

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: qIndex is out of range, FW shall check the qIndex.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerClearMsixPba(uint16_t qIndex)
{
    CHECK_FQID_RANGE(qIndex, cEcOutOfRange);
    rNvmeController.msixPba[qIndex] = 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether the specified cq is full

    @param[in]  cqId               Completion queue Id

    @return     bool               True : full or If cqId is out of range.
                                   False: not full
**/
//-----------------------------------------------------------------------------
DRAM_CODE bool HalNvme_ControllerIsCqFull(uint32_t cqId)
{
    uint32_t headTailPtr, head, tail;
    CHECK_FQID_RANGE(cqId, TRUE);

    headTailPtr = rNvmeController.queueStatus[cqId].cq.headTailPtr;
    head = GET_B15_00(headTailPtr);
    tail = GET_B31_16(headTailPtr);
    return (head == (tail + 1) % (rNvmeController.queueStatus[cqId].cq.b.size + 1));
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether the specified cq is empty

    @param[in]  cqId               Completion queue Id

    @return     bool               True:empty or If cqId is out of range
                                   False:not empty
**/
//-----------------------------------------------------------------------------
DRAM_CODE bool HalNvme_ControllerIsCqEmpty(uint32_t cqId)
{
    uint32_t headTailPtr;
    CHECK_FQID_RANGE(cqId, TRUE);

    headTailPtr = rNvmeController.queueStatus[cqId].cq.headTailPtr;
    return (GET_B15_00(headTailPtr) == GET_B31_16(headTailPtr));
}

//-----------------------------------------------------------------------------
/**
    @brief Get the specified CQ phase tag which will be posted to Host

    @param[in]  cqId               CQ Id

    @return     uint32_t           CQ phase tag
                                   U32_MAX: cqId is out of range, FW shall check the input cqId.
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t HalNvme_ControllerGetCqPhase(uint32_t cqId)
{
    CHECK_FQID_RANGE(cqId, U32_MAX);
    return rNvmeController.queueReg[cqId].cq.b.PH;
}

//-----------------------------------------------------------------------------
/**
    @brief Get completion queue Interrupt Vector

    @param[in]  cqId               Completion queue id

    @return     uint32_t           Interrupt Vector
                                   U32_MAX: cqId is out of range, FW shall check the input cqId.
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t HalNvme_ControllerGetCqVector(uint32_t cqId)
{
    CHECK_FQID_RANGE(cqId, U32_MAX);
    return rNvmeController.queueStatus[cqId].cq.b.vector;
}

//-----------------------------------------------------------------------------
/**
    @brief Get submission queue associative completion queue id

    @param[in]  sqIndex         Submission queue index

    @return     uint32_t        Associative completion queue id
                                U32_MAX: sqId is out of range, FW shall check the input sqId.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetSqAssociativeCqId(uint32_t sqIndex)
{
    CHECK_FQID_RANGE(sqIndex, U32_MAX);
    return rNvmeController.queueStatus[sqIndex].sq.b.cqId;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if submission queue is created

    @param[in]  sqIndex            SQ CAM index

    @return     bool               True: Submission queue is created
                                   False: Submission queue is deleted or sqIndex is out of range.
**/
//-----------------------------------------------------------------------------
bool HalNvme_ControllerIsSqCreated(uint32_t sqIndex)
{
    CHECK_FQID_RANGE(sqIndex, FALSE);
    return (rNvmeController.queueReg[sqIndex].sq.b.QC == 1);
}

//-----------------------------------------------------------------------------
/**
    @brief Check if completion queue is created

    @param[in]  cqIndex            CQ CAM index

    @return     bool               True: Completion queue is created
                                   False: Completion queue is deleted or cqIndex is out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_ControllerIsCqCreated(uint32_t cqIndex)
{
    CHECK_FQID_RANGE(cqIndex, FALSE);
    return (rNvmeController.queueReg[cqIndex].cq.b.QC == 1);
}

//-----------------------------------------------------------------------------
/**
    @brief delete submission queue

    @param[in]  qCamEntry          Queue CAM entry

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: qCamEntry is out of range, FW shall check the qCamEntry.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerDeleteSq(uint16_t qCamEntry)
{
    //use in del sq admin cmd, dual port reset
    //before call this function make sure the qCamEntry is exist in cam
    CHECK_FQID_RANGE(qCamEntry, cEcOutOfRange);
    rNvmeController.queueReg[qCamEntry].sq.b.QC = 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief delete completion queue.

    @param[in]  qCamEntry           Queue CAM entry

    @return     Error_t             cEcNoError: Success.
                                    cEcOutOfRange: qCamEntry is out of range, FW shall check the qCamEntry.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerDeleteCq(uint16_t qCamEntry)
{
    // Use in del cq admin cmd, dual port reset
    NvmeQueueStatusRegCqEntry_t cq;

    CHECK_FQID_RANGE(qCamEntry, cEcOutOfRange);

    // Before call this function make sure the qCamEntry is exist in cam
    cq.all = rNvmeController.queueReg[qCamEntry].cq.all;
    cq.b.QC = 0;
    cq.b.Init = 1;

    rNvmeController.queueReg[qCamEntry].cq.all = cq.all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Delete the specified NVMe SQ and it's associated CQ.

    @param[in]  qIndex             queue index

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: qIndex is out of range, FW shall check the qIndex.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerDeleteSqCqPair(uint32_t qIndex)
{
    //subsystem/hard reset, perst,shutdow, nvme controller reset, onetime init
    NvmeQueueStatusRegCqEntry_t cq;

    CHECK_FQID_RANGE(qIndex, cEcOutOfRange);
    rNvmeController.queueReg[qIndex].sq.b.QC = 0;
    cq.all = rNvmeController.queueReg[qIndex].cq.all;
    cq.b.QC = 0;
    cq.b.Init = 1;
    rNvmeController.queueReg[qIndex].cq.all = cq.all;

    rNvmeController.msixPba[qIndex] = 0;

    rNvmeController.qCam[qIndex].V = 0;
    rNvmeController.qCam[qIndex].FID = 0;
    rNvmeController.qCam[qIndex].FQID = 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Create the submission queue.

    @param[in]  fid                Function index
    @param[in]  prp                PRP address
    @param[in]  sqId               SQ id
    @param[in]  qSize              SQ size
    @param[in]  contiguous         Contiguous, whether the SQ is physically contiguous 1:contiguous;0:not contiguous
    @param[in]  priority           Indicates the priority of the SQ
    @param[in]  cqId               Associative CQ id
    @param[in]  sqIndex            Sq CAM index

    @return     Error_t            cEcNoError: Success.
                                   cEcInvalidParameter: FW shall check the sqId, cqId and qSize.
                                   cEcOutOfRange: FW shall check the fid and sqIndex.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerCreateSubmissionQueue(uint16_t fid, uint64_t prp, uint32_t sqId, uint32_t qSize, uint32_t contiguous,
                                                                uint32_t priority, uint32_t cqId, uint32_t sqIndex)
{
    //use in create sq admin cmd
    NvmeQueueStatusEntrySq_t sramSq;
    NvmeQueueStatusRegSqEntry_t regSq;

    CHECK_FID_RANGE(fid, cEcOutOfRange);
    CHECK_FQID_RANGE(sqIndex, cEcOutOfRange);
    if(sqId >= MAX_QUEUE_OF_SINGLE_FUNC || cqId >= MAX_QUEUE_OF_SINGLE_FUNC || qSize >= BIT(16))
    {
        return cEcInvalidParameter;
    }

    // Queue Status Table (SRAM portion)
    sramSq.all = 0;             // headDbPtr = 0, tailPtr = 0
    sramSq.b.size = qSize;      // SQ Size
    sramSq.b.cqId = cqId;       // Associative CQ ID
    rNvmeController.queueStatus[sqIndex].sq.all = sramSq.all;

    // Queue PRP Table 1 (CMD PRP Table)
    rNvmeController.cmdPrp[sqIndex].sqPrp = prp;

    // Queue PRP Table 2 (Current PRP Table)
    rNvmeController.currentPrp[sqIndex].sqPrp = prp;

    // Queue Status Table (Register portion)
    regSq.all = 0;
    regSq.b.QC = 1;              // Queue Created
    regSq.b.CT = contiguous;     // Contiguous, whether the SQ is physically contiguous
    regSq.b.Priority = priority; // Priority, Indicates the priority of the SQ
    regSq.b.Init = 1;            // Indicates whether the SQ is just created
    rNvmeController.queueReg[sqIndex].sq.all = regSq.all;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Create the completion queue.

    @param[in]  fid                Function index
    @param[in]  prp                PRP address
    @param[in]  cqId               CQ id
    @param[in]  qSize              CQ size
    @param[in]  contiguous         Contiguous, whether the CQ is physically contiguous
    @param[in]  interruptEnable    Interrupts Enabled
    @param[in]  ivIndex            Interrupt vector index
    @param[in]  cqIndex            CQ CAM index

    @return     Error_t            cEcNoError: Success.
                                   cEcInvalidParameter: FW shall check the cqId and qSize.
                                   cEcOutOfRange: FW shall check the fid,cqIndex and ivIndex.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerCreateCompletionQueue(uint16_t fid, uint64_t prp, uint32_t cqId, uint32_t qSize, uint32_t contiguous,
                                                                uint32_t interruptEnable, uint32_t ivIndex, uint32_t cqIndex)
{
    //use in create cq admin cmd
    NvmeQueueStatusEntryCq_t sramCq;
    NvmeQueueStatusRegCqEntry_t regCq;

    CHECK_FID_RANGE(fid, cEcOutOfRange);
    CHECK_FQID_RANGE(cqIndex, cEcOutOfRange);
    CHECK_IV_RANGE(ivIndex, cEcOutOfRange);

    if(cqId >= MAX_QUEUE_OF_SINGLE_FUNC || qSize >=  BIT(16))
    {
        return cEcInvalidParameter;
    }

    // Queue Status Table (SRAM portion)
    sramCq.all = 0;                     // headDbPtr = 0, tailPtr = 0
    sramCq.b.size = qSize;
    sramCq.b.vector = ivIndex;
    rNvmeController.queueStatus[cqIndex].cq.all = sramCq.all;

    // Queue PRP Table 1 (CMD PRP Table)
    rNvmeController.cmdPrp[cqIndex].cqPrp = prp;

    // If physically contiguous, set Queue PRP Table 2 (Current PRP Table)
    if(contiguous)
    {
        rNvmeController.currentPrp[cqIndex].cqPrp = prp;
    }

    HalNvme_StsmSetInterruptVectorValid(ivIndex, true);

    // Queue Status Table (Register portion)
    regCq.all = 0;
    regCq.b.QC = 1;                 // Queue Created, cleared when the CQ is deleted
    regCq.b.CT = contiguous;        // Contiguous, whether the CQ is physically contiguous
    regCq.b.IE = interruptEnable;   // Interrupt Enable, the CQ's interrupt is enabled
    regCq.b.Init = 1;               // Indicates whether the CQ is just created or deleted
    regCq.b.PH = 1;                 // Phase, Keeps the posting status of the CQ.
    rNvmeController.queueReg[cqIndex].cq.all = regCq.all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Map the function ID and Queue ID to accociated Queue CAM entry.

    @param[in]  index       Queue CAM entry index
    @param[in]  funcId      Function ID
    @param[in]  qId         Queue ID
    @param[in]  valid       Enable or disable

    @return     Error_t         cEcNoError: Success.
                                cEcOutOfRange: FW shall check the qCamEntry.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetQueueCamEntry(uint32_t index, uint32_t fid, uint32_t qId, bool valid)
{
    CHECK_FQID_RANGE(index, cEcOutOfRange);
    CHECK_FID_RANGE(fid, cEcOutOfRange);
    CHECK_FQID_RANGE(qId, cEcOutOfRange);

    rNvmeController.qCam[index].FID = fid;
    rNvmeController.qCam[index].FQID = qId;
    rNvmeController.qCam[index].V = valid;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Map the function ID and MSIX ID to accociated IV CAM entry.

    @param[in]  index       IV CAM entry index
    @param[in]  funcId      Function ID
    @param[in]  ivId        Interrupt vector ID
    @param[in]  valid       Enable or disable

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: FW shall check the qCamEntry.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetIvCamEntry(uint32_t index, uint32_t fid, uint32_t ivId, bool valid)
{
    CHECK_IV_RANGE(index, cEcOutOfRange);
    CHECK_FID_RANGE(fid, cEcOutOfRange);
    CHECK_IV_RANGE(ivId, cEcOutOfRange);

    rNvmeController.ivCam[index].DFID = fid;
    rNvmeController.ivCam[index].HIVID = ivId;
    rNvmeController.ivCam[index].IVV = valid;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Pause/Resume the given SQ channel to be arbitrated.

    @param[in]  fid              Function id
    @param[in]  fQid             Queue id
    @param[in]  PauseEnable      True: Pause, False: Resume

    @return     Error_t   cEcNoError: Success.
                          cEcOutOfRange: Fiq/Qid does not exist or can not found the queue in given function
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerPauseSq(uint32_t fid, uint32_t fQid, bool pause)
{
    Error_t retErrCode  = cEcNoError;
    uint16_t sqCamEntry = INVALID_CAM_INDEX;

    CHECK_FID_RANGE(fid, cEcOutOfRange);
    CHECK_FQID_RANGE(fQid, cEcOutOfRange);

    //Search the given entry by the CAM
    sqCamEntry = HalNvme_CtrlRegCamSearchExist(cQueueCam, fid, fQid);
    if(sqCamEntry != INVALID_CAM_INDEX)
    {
        CHECK_FQID_RANGE(sqCamEntry, cEcOutOfRange);
        rNvmeController.queueReg[sqCamEntry].sq.b.QD = pause;
    }
    else
    {
        retErrCode = cEcOutOfRange;
    }

    return retErrCode;
}

//-----------------------------------------------------------------------------
/**
    @brief  Get the Doorbell stride of target function

    @param[in]  funId                      Function id

    @return     NvmeDoorBellStrideSize_t   Doorbell stride size
                                           -cNvmeDoorBellStride4Byte      Doorbell stride is 4 Bytes
                                           -cNvmeDoorBellStride8Byte,     Doorbell stride is 8 Bytes
                                          - cNvmeDoorBellStride16Byte,    Doorbell stride is 16 Bytes
                                           -cNvmeDoorBellStride32Byte,    Doorbell stride is 32 Bytes
                                           -cNvmeDoorBellStride64Byte,    Doorbell stride is 64 Bytes
                                           -cNvmeDoorBellStride128Byte,   Doorbell stride is 128 Bytes
                                           -cNvmeDoorBellStride256Byte,   Doorbell stride is 256 Bytes
                                           -cNvmeDoorBellStride512Byte,   Doorbell stride is 512 Bytes
                                           -cNvmeDoorBellStride1024Byte,  Doorbell stride is 1 KBytes
                                           -cNvmeDoorBellStride2048Byte,  Doorbell stride is 2 KBytes
                                           -cNvmeDoorBellStride4096Byte,  Doorbell stride is 4 KBytes
                                           -cNvmeDoorBellStrideInvalid,   Doorbell stride Invalid or input parameter is invalid
**/
//-----------------------------------------------------------------------------
NvmeDoorBellStrideSize_t HalNvme_ControllerGetDstrd(uint32_t funId)
{
    CHECK_FID_RANGE(funId, cNvmeDoorBellStrideInvalid);

    return rNvmeController.controller[funId].CAP.b.DSTRD;
}

//-----------------------------------------------------------------------------
/**
    @brief  Configure Controller Ready Independent of Media Timeout and Controller Ready Independent of Media Timeout.  \n
            If you want to enable Controller Ready With Media Support or Controller Ready Independent of Media Support, \n
            please call this function after call 'HalNvme_ControllerConfigureCap'. This API is only available for B0.

    @param[in]  fid              Function id
    @param[in]  crwmt            Controller Ready Independent of Media Timeout, the unit is 500ms
    @param[in]  crimt            Controller Ready Independent of Media Timeout, the unit is 500ms

    @return     Error_t          cEcNoError: Success
                                 cEcOutOfRange: funId or crimt out of range
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerReadyTimeoutCfg(uint32_t funId, uint32_t crwmt, uint32_t crimt)
{
    CHECK_FID_RANGE(funId, cEcOutOfRange);
    CHECK_TO_RANGE(crimt, cEcOutOfRange);

    rNvmeController.controller[funId].CRTO.b.CRWMT = crwmt;
    rNvmeController.controller[funId].CRTO.b.CRIMT = crimt;

    if (IsCrimsSupport(funId) && IsCrwmsSupport(funId) && IsCrimeEnable(funId))
    {
        rNvmeController.controller[funId].CAP.b.TO = rNvmeController.controller[funId].CRTO.b.CRIMT;
    }

    if (IsCrimsSupport(funId) && IsCrwmsSupport(funId) && (IsCrimeEnable(funId) == FALSE))
    {
        rNvmeController.controller[funId].CAP.b.TO = (rNvmeController.controller[funId].CRTO.b.CRWMT > MAX_NVME_TO)? MAX_NVME_TO : rNvmeController.controller[funId].CRTO.b.CRWMT;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Check whether Controller Ready Independent of Media Support

    @param[in]  fid              Function id

    @return     bool             TRUE: Controller Ready Independent of Media is support
                                 FALSE: Controller Ready Independent of Media is unsupport, or funId oout of range
**/
//-----------------------------------------------------------------------------
static bool IsCrimsSupport(uint32_t funId)
{
    CHECK_FID_RANGE(funId, FALSE);
    return (bool)rNvmeController.controller[funId].CAP.b.CRIMS;
}

//-----------------------------------------------------------------------------
/**
    @brief  Check whether Controller Ready With Media Support

    @param[in]  fid              Function id

    @return     bool             TRUE: Controller Ready With Media is support
                                 FALSE: Controller Ready With Media is unsupport,  or funId oout of range
**/
//-----------------------------------------------------------------------------
static bool IsCrwmsSupport(uint32_t funId)
{
    CHECK_FID_RANGE(funId, FALSE);
    return (bool)rNvmeController.controller[funId].CAP.b.CRWMS;
}

//-----------------------------------------------------------------------------
/**
    @brief  Check whether Controller Ready Independent of Media is Enable

    @param[in]  fid              Function id

    @return     bool             TRUE: Controller Ready With Media is Enable
                                 FALSE: Controller Ready With Media is Disable,  or funId oout of range
**/
//-----------------------------------------------------------------------------
static bool IsCrimeEnable(uint32_t funId)
{
    CHECK_FID_RANGE(funId, FALSE);
    return (rNvmeController.controller[funId].CC.b.CRIME == 1);
}
