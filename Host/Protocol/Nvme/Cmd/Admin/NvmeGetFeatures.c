// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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
/*******************************************************************************//**
*
* @file NvmeGetFeatures.c
*
* NVMe Get feature Source file
*
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#include "MemorySection.h"
//MODULE_SECTION_CODE_IDS
MODULE_SECTION_CODE_DRAM

#include "HostProtocol.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "NvmeCmds.h"
#include "NvmeAdminCommands.h"
#include "NvmeFeatures.h"
#include "NvmeStatusCodes.h"
#include "HalCpu.h"
#include "Cache.h"

#include "MemoryMapM7.h"
#include "HostAdminVar.h"
#include "CacheInc.h"
#include "MemIo.h"
#include "HalNvmeStsm.h"
#include "HalNvmeCreg.h"
#include "NvmeSRSVendorCmd.h"
#include "SysInfo.h"
#include "SysInfoTypes.h"
#include "SysInfoCommon.h"
#include "MemIo.h"
#include "DeviceTypes.h"
#include "HalTimer.h"
#include "SharedVarsSoc.h"
#include "AdminProcessorIpc.h"
#include "NvmeMrq.h"
#include "NvmeDirective.h"
/***********************************************************************************
* *                                                                                *
* Constant Definitions *                                                           *
* *                                                                                *
***********************************************************************************/
static const uint32_t cNvmeGetFeaturesMaxDataSize = 4 * KBYTE;  ///< Maximum data transfer size

/***********************************************************************************
* *                                                                                *
* Macros Definitions *                                                             *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Private Data Type Definitions *                                                  *
* *                                                                                *
***********************************************************************************/
/// @brief Get Features - Select
typedef enum
{
    cCurrent = 0,
    cDefault,
    cSaved,
    cSupprotedCapabilities
} GetFeaturesSelect_t;

/// @brief NVMe Admin Command structure - Get Features
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    uint32_t FID:8;           ///< Feature Identifier (DW10 bits[7:0])
    uint32_t SEL:3;           ///< Select (DW10 bits[10:8])
    uint32_t reserved10:21;   ///< Reserved (DW10 bits[31:11])

    uint32_t DW11;            ///< DW11 Feature-specific

    uint32_t reserved12[4];   ///< DW15..12
} NvmeAdminGetFeaturesCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminGetFeaturesCommand_t)==64, "NVMe command size shall be 64");

/// @brief NVMe Admin Get Features - Select (SEL) - Supported capabilities CQ Dword0
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t saveable:1;            ///< indicates Feature Identifier is saveable bits[00]
        uint32_t namespaceSpecific:1;  ///< indicates Feature Identifier is namespace specific bits[01]
        uint32_t changeable:1;         ///< indicates Feature Identifier is changeable bits[02]
        uint32_t reserved3:29;         ///< Reserved bits[31:03]
    } b;
} GetFeaturesCapabilitiesCqDw0_t;

COMPILE_ASSERT(sizeof(GetFeaturesCapabilitiesCqDword0_t) == 4, "GetFeatures DW0 size shall be 4");

/***********************************************************************************
* *                                                                                *
* Private Function Proto-type Definitions *                                        *
* *                                                                                *
***********************************************************************************/
static Error_t GetCurrentValue(uint16_t funId, uint32_t nsid, uint32_t fid, uint32_t dw11, NvmeSdb_t* pNvmeAdminCmdStatus, void* pDataBuf, uint32_t* pTransferSize);
static Error_t GetDefaultValue(uint16_t funId, uint32_t nsid, uint32_t fid, uint32_t dw11, NvmeSdb_t* pNvmeAdminCmdStatus, void* pDataBuf, uint32_t* pTransferSize);
static Error_t GetSavedValue(uint16_t funId, uint32_t nsid, uint32_t fid, uint32_t dw11, NvmeSdb_t* pNvmeAdminCmdStatus, void* pDataBuf, uint32_t* pTransferSize);
static Error_t GetSupportedCapabilities(uint32_t fid, NvmeSdb_t* pNvmeAdminCmdStatus);
static uint32_t GetTemperatureThresholdValue(uint32_t dw11, const Dw11TemperatureThreshold_t *temperatureThreshold);
static void GetTimeStamp(uint32_t sel, void* pDataBuf, uint32_t* pTransferSize );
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
extern uint64_t GetCurTimeStamp(uint8_t time);

/***********************************************************************************
* *                                                                                *
* Public Function Definitions *                                                    *
* *                                                                                *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Get Features - Admin 10h

    @param[in]  pHostCmd   Host command queue pointer

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_GetFeatures(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminGetFeaturesCommand_t* pNvmeAdminCmd;
    NvmeSdb_t*                     pNvmeAdminCmdStatus   = &pHostCmd->sdb;
    uint32_t                       fid;
    uint32_t                       transferSize = 0;
    uint16_t                       funId        = NVME_GET_FUNCTION_INDEX(pHostCmd->ctx.cmdId);
    uint32_t                       nsId;
    MsgMi_t                        pMsg;
    NvmeSdb_t*                     miSdb;

    if (pHostCmd->miFlag)
    {
        uint8_t bufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pNvmeAdminCmd = (NvmeAdminGetFeaturesCommand_t *)&smMiAdmin64Byte[bufIndex];
    }
    else
        pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminGetFeaturesCommand_t *, NvmeCmd_GetAdminCmdPointer());

    fid = pNvmeAdminCmd->FID;
    nsId = pNvmeAdminCmd->DW9_0.NSID;

    Debug_Log(cLogHostNonRw, cLogInfo,("[CMD ] %s funId=0x%X FID=0x%2X SEL=0x%1X DW11=0x%X nsid:%x\n", "GetFeature", funId, pNvmeAdminCmd->FID, pNvmeAdminCmd->SEL, pNvmeAdminCmd->DW11, nsId));

    if (smSrsVucInfo.operationMode == ADMIN_MODE)
    {
        if ((pNvmeAdminCmd->FID != cArbitration)         && (pNvmeAdminCmd->FID != cNumberOfQueues) &&
            (pNvmeAdminCmd->FID != cInterruptCoalescing) && (pNvmeAdminCmd->FID != cInterruptVectorConfiguration) && (pNvmeAdminCmd->FID != cErrorInjection))
        {
            pHostCmd->ctx.error = Nvme_MakeMediaErrorCode(cVendorSpecificC2, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }

    // check invalid FID
    if ((pNvmeAdminCmd->FID >= cNumberOfSupportedFeatureIds) ||
        (!supportedFeatureCapability[pNvmeAdminCmd->FID].support) ||
        (pNvmeAdminCmd->FID == cDoorbellStride))  // Not provide Get feature for reading out the value of DSTRD because Host can read CAP.DSTRD register
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (pNvmeAdminCmd->SEL > cSupprotedCapabilities)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (!supportedFeatureCapability[pNvmeAdminCmd->FID].NSspecific)
    {
        if ((nsId != 0) && (nsId != 0xFFFFFFFF))
        {
            if (nsId > SUP_NUM_OF_NAMESPACES)
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
        }

    }
    else if (supportedFeatureCapability[pNvmeAdminCmd->FID].NSspecific)
    {

            if (pNvmeAdminCmd->SEL!= cSupprotedCapabilities)
            {
                if (nsId != 0xFFFFFFFF)
                {
                    if ((nsId == 0) || (nsId > SUP_NUM_OF_NAMESPACES))
                    {
                        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                        return;
                    }
                    else if (!gNvmeIfMgr.NsMgr.ns[nsId - 1].Attach)
                    {
                        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                        return;
                    }
                }
                else
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
            }
            else
            {
                //if ((nsId != 0) && (nsId > SUP_NUM_OF_NAMESPACES))
                if ((nsId == 0) || (nsId > SUP_NUM_OF_NAMESPACES))  //NVMe-PTC 6.0
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
            }

    }


    if (pNvmeAdminCmd->FID == cTemperatureThreshold)
    {
        uint32_t thSelect  = (REINTERPRET_CAST(Dw11TemperatureThreshold_t*, &pNvmeAdminCmd->DW11))->THSEL;
        uint32_t tmpSelect = (REINTERPRET_CAST(Dw11TemperatureThreshold_t*, &pNvmeAdminCmd->DW11))->TMPSEL;

        if ((pNvmeAdminCmd->SEL!= cSupprotedCapabilities) && ((thSelect > (uint32_t)cUnderTemperatureThreshold) || (tmpSelect > (uint32_t)cTemperatureThresholdSensor2)))
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }

    if (pNvmeAdminCmd->FID == cSchedulingDomainAssignment)
    {
        uint32_t QID  = (REINTERPRET_CAST(Dw11SchedulingDomainAssignment_t*, &pNvmeAdminCmd->DW11))->QID;

        if ((pNvmeAdminCmd->SEL!= cSupprotedCapabilities) && ((QID == 0) || (QID > NUMBER_OF_FW_IO_QUEUE)))
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }

    #if (NVME_MAJOR_VER_NUM > 1) // NVMe spec revision 2.0 or later
    if (((pNvmeAdminCmd->FID == cEnhancedControllerMetadata) || (pNvmeAdminCmd->FID == cControllerMetadata) || (pNvmeAdminCmd->FID == cNamespaceMetadata)) &&
        ((REINTERPRET_CAST(GetFeaturesHostMetadataDw11_t*, &pNvmeAdminCmd->DW11))->GDHM))  // Generate Default Host Metadata (GDHM)
    {
        pHostCmd->ctx.error = GenerateDefaultHostMetadata(nsId, pNvmeAdminCmd->FID);
    }
    #else
    if (((pNvmeAdminCmd->FID == cControllerMetadata) || (pNvmeAdminCmd->FID == cNamespaceMetadata)) &&
        (pNvmeAdminCmd->SEL != cSupprotedCapabilities) && (pNvmeAdminCmd->DW11 != 0))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    #endif

#if CO_SUPPORT_ERROR_INJECTION
    if (pNvmeAdminCmd->FID == cErrorInjection)
    {
        pNvmeAdminCmdStatus->DW0 = smSrsVucInfo.operationMode;

        void* pDataBuffer  = (void*)gAdminCmdResMgr.pAdminXferBuff;
        MEM_CLR(pDataBuffer, gAdminCmdResMgr.cAdminXferBuffSize);
        if (transferSize > 0)
        {
            ASSERT(transferSize <= cNvmeGetFeaturesMaxDataSize);

            // Handle data-in protocol here for some of the feature with data
            pHostCmd->ctx.attr.b.xferDir = cXferD2h;

            NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, pDataBuffer, transferSize, cNoAutoFreeBuffer, NULL);
        }
        return;
    }
#endif

    void* pDataBuffer  = (void*)gAdminCmdResMgr.pAdminXferBuff;
    MEM_CLR(pDataBuffer, gAdminCmdResMgr.cAdminXferBuffSize);
    if (pHostCmd->ctx.error == cEcNoError)
    {
        switch (pNvmeAdminCmd->SEL)
        {
            case cCurrent:
                pHostCmd->ctx.error = GetCurrentValue(funId, nsId, pNvmeAdminCmd->FID, pNvmeAdminCmd->DW11, pNvmeAdminCmdStatus, pDataBuffer, &transferSize);
                break;

            case cDefault:
                pHostCmd->ctx.error = GetDefaultValue(funId, nsId, pNvmeAdminCmd->FID, pNvmeAdminCmd->DW11, pNvmeAdminCmdStatus, pDataBuffer, &transferSize);
                break;

            case cSaved:
                pHostCmd->ctx.error = GetSavedValue(funId, nsId, pNvmeAdminCmd->FID, pNvmeAdminCmd->DW11, pNvmeAdminCmdStatus, pDataBuffer, &transferSize);
                break;

            case cSupprotedCapabilities:
                pHostCmd->ctx.error = GetSupportedCapabilities(pNvmeAdminCmd->FID, pNvmeAdminCmdStatus);
                break;

            default:
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                break;
        }
    }

    if (pHostCmd->ctx.error == cEcNoError)
    {
        if (transferSize > 0)
        {
            ASSERT(transferSize <= cNvmeGetFeaturesMaxDataSize);

            // Handle data-in protocol here for some of the feature with data
            pHostCmd->ctx.attr.b.xferDir = cXferD2h;

            NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, pDataBuffer, transferSize, cNoAutoFreeBuffer, NULL);
        }
        else if (pHostCmd->miFlag)
        // Return a success MI response despite the transferSize is 0
        {
            // MI admin command flow
            TransferMiResp(pHostCmd, NULL, 0);
        }
    }
    Debug_Log(cLogHost, cLogInfo, ("[ADMI]   dw0:0x%8X\n", pNvmeAdminCmdStatus->DW0));

}

//-----------------------------------------------------------------------------
/**
    @brief Nvme Cmd Get Features value

    @param[in]  featureId      The feature ID
    @param[in]  featureValue   The feature value record buffer

    @return corresponding feature value
**/
//-----------------------------------------------------------------------------
uint32_t NvmeCmd_GetFeaturesValue(uint16_t functionId, uint32_t featureId, uint32_t dw11, const NvmeFeatures_t *featureValue, uint32_t nsid)
{
    uint32_t dw0 = 0;

    switch (featureId)
    {
        case cArbitration:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->arbitration));
            break;

        case cPowerManagement:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->powerManagement));
            break;

        case cLbaRangeType:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->lbaRangeType));
            break;

        case cTemperatureThreshold:
            dw0 = GetTemperatureThresholdValue(dw11, featureValue->temperatureThreshold);
            break;

        case cErrorRecovery:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->errorRecovery[nsid-1]));
            break;

        case cVolatileWriteCache:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->volatileWriteCache));
            break;

        case cNumberOfQueues:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->numberOfQueues[functionId]));
            break;

        case cInterruptCoalescing:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->interruptCoalescing));
            break;

        case cInterruptVectorConfiguration:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->interruptVectorConfiguration));
            break;

        case cWriteAtomicity:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->writeAtomicityNormal));
            break;

        case cAsynchronousEventConfiguration:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->asynchronousEventConfiguration));
            break;

        case cAutonomousPowerStateTransition:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->autonomousPowerStateTransition));
            break;

        case cHostControlledThermalManagement:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->hostControlledThermalManagement));
            break;

        case cLbaStatusInformationAttributes:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->lbaStatusInfoAttr));
            break;

        case cNamespaceWriteProtectionConfig:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->NamespaceWriteProtectionConfig));
            break;
        case cSchedulingDomainConfiguration:
            // Return parameters of Scheduling Domain
            Debug_Log(cLogHost, cLogInfo, ("fid(0x%X), dw11(0x%X)\n", featureId, dw11));
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->schedulingDomainConfiguration[((uint8_t)dw11)&0x03])); // Indexed by Scheduling Domain (dw11[01:00])
            break;
        case cSchedulingDomainAssignment:
            // Return Scheduling domain of I/O Submission Queue
            Debug_Log(cLogHost, cLogInfo, ("fid(0x%X), dw11(0x%X)\n", featureId, dw11));
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->schedulingDomainAssignment[((uint16_t)((dw11>>16) - 1))&0xffff])); //  Indexed by QID (dw11[31:16]) QID starts with 01h
            break;

#if CO_SUPPORT_STREAM_DIRECTIVE
        case cDefaultStreamAssignment:
            dw0 = *(REINTERPRET_CAST(uint32_t*, &featureValue->defaultStreamAssignment[0]));  //nsid-1
            break;
#endif
        default:
            break;
    }

    return dw0;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Current Features Temperature Threshold Value

    @param[in]  temperatureSelect         Threshold Temperature Select
    @param[out] temperatureThreshold      The Select Temperature Threshold

    @return Temperature Threshold
**/
//-----------------------------------------------------------------------------
uint16_t NvmeGetFeatures_GetTemperatureThreshold(const uint32_t thresholdTypeSelect,const uint32_t thresholdTemperatureSelect)
{
    uint16_t tempreatureThreshold = 0;
    Dw11TemperatureThreshold_t *temperatureThreshold = currentFeatureValue.temperatureThreshold;

    for (int item = 0; item < cNumberOfTempreatureThreshold; item++)
    {
        if ((temperatureThreshold[item].THSEL == thresholdTypeSelect) && (temperatureThreshold[item].TMPSEL == thresholdTemperatureSelect))
        {
            tempreatureThreshold = temperatureThreshold[item].TMPTH;
            break;
        }
    }

    return tempreatureThreshold;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Features IntVector Value

    @return
**/
//-----------------------------------------------------------------------------
Error_t NvmeGetFeatures_GetIntVector(uint16_t funId, uint32_t dw11, NvmeSdb_t* pNvmeAdminCmdStatus, uint8_t SEL)
{
    uint32_t disable = 0;  //
    uint32_t vector  = (REINTERPRET_CAST(Dw11InterruptConfiguration_t*, &dw11))->IV;
    uint32_t ivIndex = HalNvme_CtrlRegCamSearchExist(cVectorCam, funId, vector);



    if ((vector <= NUMBER_OF_FW_IO_QUEUE) && (ivIndex !=INVALID_CAM_INDEX))
    {
        if (SEL == cCurrent)
        {
            disable = rNvmeStsm.ivCoalescingDisable[ivIndex / 32] >> (ivIndex % 32);
            disable &= 0x00000001;
        }
        pNvmeAdminCmdStatus->DW0 = vector | (disable<<16);
        return cEcNoError;
    }
    else
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get Features Namespace write protect

    @return
**/
//-----------------------------------------------------------------------------

Error_t NvmeGetFeatures_GetNsWp(uint16_t funId, uint32_t nsid, uint32_t dw11, NvmeSdb_t* pNvmeAdminCmdStatus, uint8_t SEL)
{
    pNvmeAdminCmdStatus->DW0 = gNvmeIfMgr.NsMgr.ns[nsid-1].NsAttr.state;
    return cEcNoError;
}


/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Get Features - Current Value

    @param[in]  fid     feature Id
    @param[out] pNvmeAdminCmdStatus    pointer to NVMe Admin command status data block

    @return error type
**/
//-----------------------------------------------------------------------------
static Error_t GetCurrentValue(uint16_t funId, uint32_t nsid, uint32_t fid, uint32_t dw11, NvmeSdb_t* pNvmeAdminCmdStatus, void* pDataBuf, uint32_t* pTransferSize)
{
    Error_t error = cEcNoError;
    pNvmeAdminCmdStatus->DW0 = NvmeCmd_GetFeaturesValue(funId, fid, dw11, &currentFeatureValue, nsid);

    // Add Feature ID here which are needed the special handling.
    switch (fid)
    {
        case cVolatileWriteCache:
            // pNvmeAdminCmdStatus->DW0 = (uint32_t)Cache_IsFeatureEnabled(cCacheFeatureVolatileWriteCache);
            break;
        case cInterruptVectorConfiguration:
            return NvmeGetFeatures_GetIntVector(funId, dw11, pNvmeAdminCmdStatus, cCurrent);

        case cAutonomousPowerStateTransition:
            // return NvmePm_GetFeatureHandler(fid, pDataBuf, pTransferSize);
            break;

        case cHostMemoryBuffer:
            // return NvmeHmb_GetFeaturesHandler(pDataBuf);
            break;

        case cTimestamp:
            GetTimeStamp(cCurrent, pDataBuf, pTransferSize);
            break;

        case cNamespaceWriteProtectionConfig:
	        NvmeGetFeatures_GetNsWp(funId, nsid, dw11, pNvmeAdminCmdStatus, cCurrent);
            break;
        case cEnhancedControllerMetadata:
        case cControllerMetadata:
        case cNamespaceMetadata:
            Debug_Log(cLogHost, cLogInfo, ("fid(0x%X), dw11(0x%X)\n", fid, dw11));
            *pTransferSize = sizeof(HostMetadataDataStructure_t);
            MEM_COPY(pDataBuf, ((fid == cNamespaceMetadata) ? (&gCurrentNamespaceMetadata[nsid-1]) : (&gCurrentControllerMetadata)), *pTransferSize);
            break;
        default:
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Features - Default Value

    @param[in]  fid                    feature Id
    @param[out] pNvmeAdminCmdStatus    pointer to NVMe Admin command status data block

    @return Error code
**/
//-----------------------------------------------------------------------------
static Error_t GetDefaultValue(uint16_t funId, uint32_t nsid, uint32_t fid, uint32_t dw11, NvmeSdb_t* pNvmeAdminCmdStatus, void* pDataBuf, uint32_t* pTransferSize)
{
    Error_t error = cEcNoError;
    pNvmeAdminCmdStatus->DW0 = NvmeCmd_GetFeaturesValue(funId, fid, dw11, &defaultFeatureValue, nsid);

    // Add Feature ID here which are needed the special handling.
    switch (fid)
    {
        case cVolatileWriteCache:
            // pSdb->DW0 = (uint32_t)Cache_IsFeatureSupported(cCacheFeatureVolatileWriteCache);
            break;

        case cInterruptVectorConfiguration:
            return NvmeGetFeatures_GetIntVector(funId, dw11, pNvmeAdminCmdStatus, cDefault);

        case cAutonomousPowerStateTransition:
            // return NvmePm_GetFeatureHandler(fid, pDataBuf, pTransferSize);
            break;

        case cTimestamp:
            GetTimeStamp(cDefault, pDataBuf, pTransferSize);
            break;
        case cEnhancedControllerMetadata:
        case cControllerMetadata:
        case cNamespaceMetadata:
            Debug_Log(cLogHost, cLogInfo, ("fid(0x%X), dw11(0x%X)\n", fid, dw11));
            *pTransferSize = sizeof(HostMetadataDataStructure_t);
            MEM_COPY(pDataBuf, ((fid == cNamespaceMetadata) ? (&gDefaultNamespaceMetadata[nsid-1]) : (&gDefaultControllerMetadata)), *pTransferSize);
            break;

        default:
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Features - Saved Value

    @param[in]  fid                    feature Id
    @param[out] pNvmeAdminCmdStatus    pointer to NVMe Admin command status data block

    @return  Error code
**/
//-----------------------------------------------------------------------------
static Error_t GetSavedValue(uint16_t funId, uint32_t nsid, uint32_t fid, uint32_t dw11, NvmeSdb_t* pNvmeAdminCmdStatus, void* pDataBuf, uint32_t* pTransferSize)
{
    Error_t result = cEcNoError;

    if (supportedFeatureCapability[fid].saveable)
    {
        pNvmeAdminCmdStatus->DW0 = NvmeCmd_GetFeaturesValue(funId, fid, dw11, &savedFeatureValue, nsid);
        switch (fid)
        {
            case cTimestamp:
                GetTimeStamp(cSaved, pDataBuf, pTransferSize);
            break;
        }

    }
    else
    {
        result = GetDefaultValue(funId, nsid, fid, dw11, pNvmeAdminCmdStatus, pDataBuf, pTransferSize);
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Features - Supported Capabilities

    @param[in]  fid                    feature Id
    @param[out] pNvmeAdminCmdStatus    pointer to NVMe Admin command status data block

    @return Error code
**/
//-----------------------------------------------------------------------------
static Error_t GetSupportedCapabilities(uint32_t fid, NvmeSdb_t* pNvmeAdminCmdStatus)
{
    GetFeaturesCapabilitiesCqDw0_t dw0;

    dw0.all                 = 0;
    dw0.b.saveable          = (supportedFeatureCapability[fid].saveable ? 1 : 0);
    dw0.b.namespaceSpecific = (supportedFeatureCapability[fid].NSspecific ? 1 : 0);
    dw0.b.changeable        = (supportedFeatureCapability[fid].changeable ? 1 : 0);

    // Add Feature ID's here that require special handling.
    switch (fid)
    {
        case cVolatileWriteCache:
            // dw0.b.changeable = (uint32_t)Cache_IsFeatureSupported(cCacheFeatureVolatileWriteCache);
            break;
        default:
            break;
    }

    pNvmeAdminCmdStatus->DW0 = dw0.all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Tempreature Threshold Value

    @param[in]  dw11                   The feature command Dword 11
    @param[in]  temperatureThreshold   The temperatureThreshold value record buffer

    @return Temperature Threshold Value
**/
//-----------------------------------------------------------------------------
static uint32_t GetTemperatureThresholdValue(uint32_t dw11, const Dw11TemperatureThreshold_t *temperatureThreshold)
{
    uint32_t dw0 = 0;
    uint32_t thSelect  = (REINTERPRET_CAST(Dw11TemperatureThreshold_t*, &dw11))->THSEL;
    uint32_t tmpSelect = (REINTERPRET_CAST(Dw11TemperatureThreshold_t*, &dw11))->TMPSEL;

    for (int item = 0; item < cNumberOfTempreatureThreshold; item++)
    {
        if ((temperatureThreshold[item].THSEL == thSelect) && (temperatureThreshold[item].TMPSEL == tmpSelect))
        {
            dw0 = *(REINTERPRET_CAST(uint32_t*, &temperatureThreshold[item]));
        }
    }

    return dw0;
}

//-----------------------------------------------------------------------------
/**
    Get TimeStamp Value

    @param[in]  sel
    @param[in]  pDataBuf
    @param[in]  pTransferSize

    @return     none
**/
//-----------------------------------------------------------------------------
static void GetTimeStamp(uint32_t sel, void* pDataBuf, uint32_t* pTransferSize)
{
    NvmeTimeStamp_t* pFeaBuffer = (NvmeTimeStamp_t*)pDataBuf;
    *pTransferSize = sizeof(NvmeTimeStamp_t);

    if(sel == cCurrent)
    {
        pFeaBuffer->all = smNvmeTimeStamp.all;
    }
    else if(sel == cSaved)
    {
        pFeaBuffer->all = smNvmeTimeStamp.all;
        MEM_COPY(&pFeaBuffer->all, &SYSINFO->d.NVMeData.d.Feature.timeStampFeat_L, 6);
    }
    else if(sel == cDefault)
    {
        pFeaBuffer->all = 0; //smNvmeTimeStamp.all;  //JIRA 417
        //pFeaBuffer->field.time = 0;
    }
    Debug_Log(cLogNvme, cLogAllLevels, ("Get Time:%x_%x\n", U64_TO_U32_H(pFeaBuffer->all), U64_TO_U32_L(pFeaBuffer->all)));
}
