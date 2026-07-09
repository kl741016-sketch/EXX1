/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/


//=============================================================================
//
//! @file
//! @brief NVME host I/F protocol service code
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "HostAdminVar.h"
#include "SharedVarsSoc.h"
#include "MemIo.h"
#include "NvmeFeatures.h"
#include "RegNvmeFwscqe.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_IDS
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
IDS_DATA const WarmBootStsTable_t cWarmBootStsTagAdmin[] =
{
    {WARM_BOOT_TAG_ADMIN, WARM_BOOT_STS_SIZE_ADMIN},
};
COMPILE_ASSERT(sizeof(cWarmBootStsTagAdmin) == (cAdminBackUp_NumberOfTypes * sizeof(WarmBootStsTable_t)), "Check the size of cWarmBootStsTagAdmin!");

IDS_DATA const WarmBootFuncTbl_t gAdminWarmBootStore[cAdminBackUp_NumberOfTypes] =
{
    {(WarmBootHandler_t)Admin_StoreToStatic,        (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF | WARM_BOOT_ATTR_RECOVERY)},
};
COMPILE_ASSERT(sizeof(gAdminWarmBootStore) == (cAdminBackUp_NumberOfTypes * sizeof(WarmBootFuncTbl_t)), "Check the size of gAdminWarmBootStore!");

IDS_DATA const WarmBootFuncTbl_t gAdminWarmBootLoad[cAdminBackUp_NumberOfTypes] =
{
    {(WarmBootHandler_t)Admin_LoadFromStatic,       (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF | WARM_BOOT_ATTR_RECOVERY)},
};
COMPILE_ASSERT(sizeof(gAdminWarmBootLoad) == (cAdminBackUp_NumberOfTypes * sizeof(WarmBootFuncTbl_t)), "Check the size of gAdminWarmBootLoad!");

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
AdminCmdResMgr_t   gAdminCmdResMgr = {0};
HcmdStatistics_t   gAdminIfMgr = {0};
AdminLutInform_t   gNvmeLutInform;
AdminCmdXferMgr_t  gAdminCmdXferMgr;
AdminEOM_Infrom_t  gNvmeEOM_Inform;
#if CO_SUPPORT_LOGPAGE_SMART
AdminSmartInform_t gSmartInform;
#endif
AdminSmartAddInform_t gSmartAddInform;
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
AdminLatMonInform_t gLatencyMonitorInform = {0};
#endif
//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
extern HostAdminCmdCtx_t gMiAdminCmd[cMaxPortType];
extern uint8_t gMiAdminXferType;
extern MiAdminTransferInfo_t gMiAdminInfo[2];
extern HalFwQueueMgr_t *gNvmeFwiaCq[cNvmeFwiaNumberOfAdCq];

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
DRAM_CODE void Admin_StoreToStatic(WarmBootBackUpAdmin_t* ptr)
{
    MEM_CLR(ptr, sizeof(WarmBootBackUpAdmin_t));

    MEM_COPY((void*)&ptr->gHostAdminCmd[0]      , &gHostAdminCmd[0]     , sizeof(HostAdminCmdCtx_t) * ADMIN_MAX_INT_CMD_CNT);
    MEM_COPY((void*)&ptr->gNvmeIfMgr            , &gNvmeIfMgr           , sizeof(NvmeIfMgr_t));
    MEM_COPY((void*)&ptr->gHostIfMgr            , &gHostIfMgr           , sizeof(HostIfMgr_t));
    MEM_COPY((void*)&ptr->currentFeatureValue   , &currentFeatureValue  , sizeof(NvmeFeatures_t));
    MEM_COPY((void*)&ptr->gHostInfo             , &gHostInfo            , sizeof(HostInfo_t));

    MEM_COPY((void*)&ptr->gMiAdminCmd[0]        , &gMiAdminCmd[0]       , (cMaxPortType) * sizeof(HostAdminCmdCtx_t));
    MEM_COPY((void*)&ptr->gMiAdminInfo[0]       , &gMiAdminInfo[0]      , (cMaxPortType) * sizeof(MiAdminTransferInfo_t));
    ptr->gAdminCmdBufValidTag = 0xAABBFFCC;
    MEM_COPY((void *)&ptr->gAdminCmdBuf[0], (void *)((uint32_t)gNvmeFwiaCq[cNvmeFwiaAdminCmdCq] + sizeof(HalFwQueueMgr_t)), sizeof(NvmeFwAdmCmd_t)*8);
    // Debug_Log(cLogHost, cLogInfo, ("[ADM] Mgr backup Done\n"));
}

DRAM_CODE void Admin_LoadFromStatic(WarmBootBackUpAdmin_t* ptr)
{
    MEM_COPY(&gNvmeIfMgr, (void *)&ptr->gNvmeIfMgr, sizeof(NvmeIfMgr_t));
    for (uint8_t intCmdId = 0; intCmdId < ADMIN_MAX_INT_CMD_CNT; intCmdId++)
    {
        if (BA_TESTB_U32_L2M(gNvmeIfMgr.intCmdId, intCmdId))
        {
            HostAdminCmdCtx_t *pHostAdminCtx = &gHostAdminCmd[intCmdId];
            HostAdminCmdCtx_t *pHostAdminCtxOld = &ptr->gHostAdminCmd[intCmdId];
            MEM_COPY(pHostAdminCtx, pHostAdminCtxOld, sizeof(HostAdminCmdCtx_t));
        }
    }

    Asynchronous_LoadfromStatic(&ptr->gHostIfMgr);

    MEM_COPY(&currentFeatureValue   , (void*)&ptr->currentFeatureValue  , sizeof(NvmeFeatures_t));
    MEM_COPY(&gHostInfo             , (void*)&ptr->gHostInfo            , sizeof(HostInfo_t));

    MEM_COPY(&gMiAdminCmd[0]        , (void*)&ptr->gMiAdminCmd[0]       , (cMaxPortType) * sizeof(HostAdminCmdCtx_t));
    MEM_COPY(&gMiAdminInfo[0]       , (void*)&ptr->gMiAdminInfo[0]      , (cMaxPortType) * sizeof(MiAdminTransferInfo_t));
    gMiAdminXferType = ptr->gMiAdminXferType;

    if (ptr->gAdminCmdBufValidTag == 0xAABBFFCC)
    {
        MEM_COPY((void *)((uint32_t)gNvmeFwiaCq[cNvmeFwiaAdminCmdCq] + sizeof(HalFwQueueMgr_t)), (void *)&ptr->gAdminCmdBuf[0], sizeof(NvmeFwAdmCmd_t) * 8);
    }

    Debug_Log(cLogCommon, cLogInfo, ("%s bootNewFwState|%d\n", __FUNCTION__, gNvmeIfMgr.bootNewFwState));

    Debug_Log(cLogHost, cLogInfo, ("[ADM] Mgr Restore Pass\n"));
}
