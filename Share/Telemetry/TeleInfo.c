// ====================================================================================
//
// == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
/*
    This computer program contains confidential and proprietary information, and may
    NOT be reproduced or transmitted, in whole or in part, in any form, or by any means
    electronic, mechanical, photo-optical, or otherwise, and may NOT be translated
    into another language without the express written permission from Solid State
    Storage Technology Corporation, SSSTC.
*/
// == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
//
//=====================================================================================
/***********************************************************************************
*                                                                                  *
* Include files                                                        *
*                                                                                  *
***********************************************************************************/
#include "TeleInfo.h"
#include "SysInfo.h"
#include "SharedVarsSoc.h"
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
#include "HostProtocol.h"
#endif
/***********************************************************************************
 *                                                                                  *
 * Public Data Type Definitions                                                     *
 *                                                                                  *
 ***********************************************************************************/
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
extern NvmeHostTeleIOLog_t gNvmeTeleIOlog;
#else
extern NvmeIfMgr_t gNvmeIfMgr;
#endif
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
void TeleInfo_OneTimeInit (void)
{
    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
        gNvmeTeleIOlog.hostTrimCommands         = SYSINFO->d.Telemetry.tele.num_TrimCmd;
        gNvmeTeleIOlog.nlbTrim                  = SYSINFO->d.Telemetry.tele.nlbTrim;
        gNvmeTeleIOlog.nlbWrite                 = SYSINFO->d.Telemetry.tele.nlbWrite;
        gNvmeTeleIOlog.num_E3D_fail             = SYSINFO->d.Telemetry.tele.num_E3D_fail;
    #else
        gNvmeIfMgr.tele.num_Ctrl_Rst_DuringCmd  = SYSINFO->d.Telemetry.tele.num_Ctrl_Rst_DuringCmd;
        gNvmeIfMgr.tele.num_nssr_DuringCmd      = SYSINFO->d.Telemetry.tele.num_nssr_DuringCmd;
        ctrlBusyTimems                          = SYSINFO->d.Telemetry.tele.ctrlBusyTimems;
    #endif
}

void TeleInfo_Backup (void)
{
    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
        SYSINFO->d.Telemetry.tele.num_E3D_fail            = gNvmeTeleIOlog.num_E3D_fail;
        SYSINFO->d.Telemetry.tele.num_TrimCmd             = gNvmeTeleIOlog.hostTrimCommands;
        SYSINFO->d.Telemetry.tele.nlbTrim                 = gNvmeTeleIOlog.nlbTrim;
        SYSINFO->d.Telemetry.tele.nlbWrite                = gNvmeTeleIOlog.nlbWrite;
    #else
        SYSINFO->d.LogInfo.d.AfterFirtBoot                = TRUE;
        SYSINFO->d.Telemetry.tele.num_Ctrl_Rst_DuringCmd  = gNvmeIfMgr.tele.num_Ctrl_Rst_DuringCmd;
        SYSINFO->d.Telemetry.tele.num_nssr_DuringCmd      = gNvmeIfMgr.tele.num_nssr_DuringCmd;
        SYSINFO->d.Telemetry.tele.ctrlBusyTimems          = ctrlBusyTimems;
    #endif
}
