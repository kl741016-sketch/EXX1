/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

//=============================================================================
//
//! @file
//! @brief debug dump code 
//!
//=============================================================================
/***********************************************************************************
*                                                                                  *
* Include files                                                        *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "MessageTypes.h"
#include "Debug.h"
#include "MemIo.h"
#include "FirmwareConfig.h"
#include "FwConfig.h"
#include "DebugDumpMain.h"
#include "AdminProcessorIpc.h"
#include "NvmeCmds.h"
#include "HalSflash.h"
#include "TraceLogSnapshot.h"
/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
void DebugDumpMain_NotifyOtherCpu (void);
void DebugDumpMain_NotifyLut      (void);

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Debug dump main one time Init.

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpMain_OneTimeInit (void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
    extern TracelogSnapshot_t* pTracelogSnapshot;

    if (pFwCfg->bootMode == cInitBootColdFAMode) 
    {
        smSrsVucInfo.operationMode = ADMIN_MODE;
        smDebugFeature.FAMode      = true;
        TRACELOG_RECORD_ERROR(cTrInitAdminMode, &smDebugDumpInfo.symbol, 4);
    }
    else
    {
        DebugDump_MiniDumpNorRead((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 0);

        if (!smDebugDumpInfo.noFailOccurred)
        {
            smSrsVucInfo.operationMode   = (smDebugDumpInfo.adminMode) ? ADMIN_MODE : RW_MODE;
            smDebugFeature.FAMode        = (smDebugDumpInfo.adminMode) ? true       : false;
            smDebugFeature.symbol        = smDebugDumpInfo.symbol;

            if (smDebugFeature.FAMode) 
            {
                Debug_Log(cLogDebugDump, cLogWarning,("[DD] Admin mode!! Fail factor|%x\n", smDebugDumpInfo.symbol));
                TRACELOG_RECORD_ERROR(cTrInitAdminMode, &smDebugDumpInfo.symbol, 4);
            }
        }
        else
        {
            smSrsVucInfo.operationMode      = RW_MODE;
            smDebugFeature.FAMode           = false;
            smDebugFeature.symbol           = DD_NO_ERROR;
            MEM_CLR(&smDebugDumpInfo, sizeof(DebugDumpInfo_t));
            smDebugDumpInfo.noFailOccurred  = true;

            Debug_Log(cLogDebugDump, cLogInfo,("[DD] No Fail\n"));
        }

        smDebugFeature.occurred      = false;
        smDebugFeature.notifyLut     = false;
        smDebugDumpInfo.killSysInfo  = false;
        smDebugDumpInfo.initCnt      = pTracelogSnapshot->initCnt;
        DebugDump_MiniDumpNorWrite((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 1, 0);
        
        MEM_CLR((uint8_t*)MINIDUMP, HW_DDR_MINIDUMP_SIZE);
    }
    
    Debug_Log(cLogDebugDump, cLogInfo,("[DD] Main Init\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief Debug dump check if fail occurred.

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpMain_CheckFailOccurred (void)
{
    if (!smDebugFeature.FAMode)
    {
        if (smDebugFeature.occurred)
        {
            if (smDebugFeature.bootFinishBitMap == ALL_CPU_BOOT_FINISH)
            {
                smDebugFeature.FAMode = true;

                //Notify other cores
                DebugDumpMain_NotifyOtherCpu();

                //Capture Dump data
                DebugDumpRecord_CaptureData(0);

                if (MINIDUMP->header.cpuId != CPU_FUNC_LUT_MAIN)
                {
                    bool bTimeout = false;
                    Mrvl_WaitUntil((smDebugFeature.finishRecord == ALL_CPU_RECORD_FINISH), DD_WAIT_TIME, &bTimeout);
                    
                    DebugDumpMain_NotifyLut();
                }
            }
        }

    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Notify other cpu

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpMain_NotifyOtherCpu (void)
{
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
    
    #if (DEBUGDUMP_ENABLE == TRUE)
        ipcAdminCmdEntry.internalOnly = true;
        if (MINIDUMP->header.cpuId != CPU_FUNC_EXTRA_MAIN)
        {
            ipcAdminCmdEntry.opCode = cIpcOpcExtraDebugDump;
            HostAdmin_SendIpcMessage(cAdEx_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        }

        if (MINIDUMP->header.cpuId != CPU_FUNC_HOST_MAIN)
        {
            ipcAdminCmdEntry.internal.opc = cIpcOpcHostDebugDump;
            HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        }
        
        if (MINIDUMP->header.cpuId != CPU_FUNC_MEDIA_MAIN)
        {
            ipcAdminCmdEntry.internal.opc = cIpcOpMediaDebugDump;
            HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        }
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Notify Lut to save dump

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpMain_NotifyLut (void)
{
    LutMsg_t msg = {0};

    smDebugFeature.notifyLut = true;
    #if ((DEBUGDUMP_ENABLE == TRUE) || (WORKLOADLOG_ENABLE == TRUE))
    msg.hdr.b.opCode         = cLutOpDebugFeature;
    #endif
    msg.ipcParam[0]          = cOpDebugDumpWrite;

    HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t *)&msg);

}