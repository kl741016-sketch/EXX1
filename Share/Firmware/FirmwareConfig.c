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

/***********************************************************************************
*
* @file FirmwareConfig.c
*
* Firmware configuration.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "BuildPkg.h"
#if _CLUSTER_ == 2 || (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    MODULE_SECTION_DRAM
#endif
#include "HalCpu.h"
#include "MemoryMapShared.h"
#include "Debug.h"
#include "MemIo.h"
#include "FirmwareConfig.h"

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

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/


//----------------------------------------------------------------------------------
/**
    @brief  Firmware configration table one time initialization.

    @param[in]  void

    @return     void
**/
//----------------------------------------------------------------------------------
void FirmwareConfig_OneTimeInit(void)
{
    //TODO: Need to get gNfinfo capacity to decide vendor id
    FirmwareConfig_t* pFwCfg;

    /// 1. Setup the firmware configuration pointer.
    // pFwCfg = (FirmwareConfig_t*)(HW_IDS_R8_ADDR + HW_IDS_SHARED_SIZE - sizeof(FirmwareConfig_t));
    pFwCfg = FirmwareConfig_GetConfigPtr();
    /// 2. Clear configration table.
    MEM_CLR(pFwCfg, sizeof(FirmwareConfig_t));

    /// 3. Set the firmware configuration table signature to "FWCF"
    pFwCfg->signature = 0x46574346;

    /// 4. Init dafault content for the configration table.
    pFwCfg->ddrInfo.status = DRAM_INIT_INDICATOR_BAD;
    pFwCfg->bootMode       = cInitBootCold;
#if SUPPORT_SRIOV                                           // sriov
    pFwCfg->pcieFeatureSelect = cSriov;
#else
    pFwCfg->pcieFeatureSelect = cSinglePf;
#endif

    /// 5. The consistent completion latency feature is disabled by default here and actual value will be loaded from configuration table later.
    pFwCfg->consistentCmplEnable = false;

    /// 7. Update CRC.
    // pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
    FirmwareConfig_UpdateCRC();
}

void FirmwareConfig_UpdateCRC(void)
{
    FirmwareConfig_t* pFwCfg;

    /// 1. Setup the firmware configuration pointer.
    // if (HalCpu_GetClusterId() == cCluster2)
    // {
    //     pFwCfg = (FirmwareConfig_t*)(HW_IDS_M7_ADDR + HW_IDS_SHARED_SIZE - sizeof(FirmwareConfig_t));
    // }
    // else
    // {
    //     pFwCfg = (FirmwareConfig_t*)(HW_IDS_R8_ADDR + HW_IDS_SHARED_SIZE - sizeof(FirmwareConfig_t));
    // }
    pFwCfg = FirmwareConfig_GetConfigPtr();
    pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
}

//----------------------------------------------------------------------------------
/**
    @brief  Gets the pointer of firmware configration table.

    @param[in]  enChecksum true:enable;false:disable

    @return     FirmwareConfig_t*   Return the pointer of firmware configration table
**/
//----------------------------------------------------------------------------------
FirmwareConfig_t* FirmwareConfig_GetFirmwareConfigPtr(bool enChecksum)
{
    FirmwareConfig_t* pFwCfg;
    uint8_t checksum;

    // if (HalCpu_GetClusterId() == cCluster2)
    // {
    //     pFwCfg = (FirmwareConfig_t*)(HW_IDS_M7_ADDR + HW_IDS_SHARED_SIZE - sizeof(FirmwareConfig_t));
    // }
    // else
    // {
    //     pFwCfg = (FirmwareConfig_t*)(HW_IDS_R8_ADDR + HW_IDS_SHARED_SIZE - sizeof(FirmwareConfig_t));
    // }
    // For UT
    pFwCfg = FirmwareConfig_GetConfigPtr();

    if (enChecksum)
    {
        checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
        if (checksum == pFwCfg->checksum)
        {
            return pFwCfg;
        }
        else
        {
            Debug_Log(cLogCommon, cLogError, ("[%s] Error Caller|%x\n", __FUNCTION__, (uint32_t)__builtin_return_address(0)));
            ASSERT(0);
            return NULL;
        }
    }
    else
    {
        return pFwCfg;
    }
}

//----------------------------------------------------------------------------------
/**
    @brief  Gets the pointer of firmware configration table.

    @param[in]  void

    @return     FirmwareConfig_t*   Return the pointer of firmware configration table
**/
//----------------------------------------------------------------------------------

/*
NfInfo_t* FirmwareConfig_GetNfinfoPtr(void)
{
    FirmwareConfig_t* pFwCfg;
    uint8_t checksum;

    // if (HalCpu_GetClusterId() == cCluster2)
    // {
    //     pFwCfg = (FirmwareConfig_t*)(HW_IDS_M7_ADDR + HW_IDS_SHARED_SIZE - sizeof(FirmwareConfig_t));
    // }
    // else
    // {
    //     pFwCfg = (FirmwareConfig_t*)(HW_IDS_R8_ADDR + HW_IDS_SHARED_SIZE - sizeof(FirmwareConfig_t));
    // }
    pFwCfg = FirmwareConfig_GetConfigPtr();
    checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
    if (checksum == pFwCfg->checksum)
    {
        return &pFwCfg->gNfInfo;
    }
    else
    {
        Debug_Log(cLogCommon, cLogError, ("[%s] Error Caller|%x\n", __FUNCTION__, (uint32_t)__builtin_return_address(0)));
        ASSERT(FALSE);
        return NULL;
    }
}*/

//----------------------------------------------------------------------------------
/**
    @brief  Gets the pointer of firmware configration table.

    @param[in]  void

    @return     FirmwareConfig_t*   Return the pointer of firmware configration table
**/
//----------------------------------------------------------------------------------

/*
tSI_BOOT_INFO* FirmwareConfig_GetSyInBootInfoPtr(void)
{
    FirmwareConfig_t* pFwCfg;
    uint8_t checksum;

    // if (HalCpu_GetClusterId() == cCluster2)
    // {
    //     pFwCfg = (FirmwareConfig_t*)(HW_IDS_M7_ADDR + HW_IDS_SHARED_SIZE - sizeof(FirmwareConfig_t));
    // }
    // else
    // {
    //     pFwCfg = (FirmwareConfig_t*)(HW_IDS_R8_ADDR + HW_IDS_SHARED_SIZE - sizeof(FirmwareConfig_t));
    // }
    pFwCfg = FirmwareConfig_GetConfigPtr();
    checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
    if (checksum == pFwCfg->checksum)
    {
        return &pFwCfg->gSiBootInfo;
    }
    else
    {
        Debug_Log(cLogCommon, cLogError, ("[%s] Error Caller|%x\n", __FUNCTION__, (uint32_t)__builtin_return_address(0)));
        ASSERT(FALSE);
        return NULL;
    }
}
*/

//----------------------------------------------------------------------------------
/**
    @brief Get Ddr size from the hardware information

    @param[in]  void

    @return     uint64_t      Return the DDR size.
**/
//----------------------------------------------------------------------------------
uint64_t Dram_GetSize(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);

    ASSERT(pFwCfg != NULL);

    return (uint64_t)pFwCfg->ddrInfo.size * MBYTE;
}
