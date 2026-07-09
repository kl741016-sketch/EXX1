// =================================================================================
//
//  Copyright (C) 2021 Marvell International Ltd.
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

//=============================================================================
//!
//! @file   MonCmds.c
//! @brief  Source of Serial monitor command.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "AutoInit.h"
#include "SysTypes.h"
#include "MemoryMapR8.h"
#include "HalCpu.h"
#include "Debug.h"
#include "MemIo.h"
#include "Monitor.h"
#include "ProtocolProcessorIpc.h"
#include "MessageTypes.h"
#include "MemoryEccTestM7.h"
#include "HalDram.h"
#include "RegDfi.h"
#include "MonCmdExtra.h"

//-----------------------------------------------------------------------------
//  Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------
/// Generic commands help and usage descriptions.


//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------
/// System commands list.

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Definitions
//-----------------------------------------------------------------------------
void MonCmdExtra_DumpIpcc(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcExtraDumpIPCC, 0, 0);
    msg.param[0] = argv[0];


    //Send Mon Msg to Core 8 (Admin)
    HostProtocol_SendIpcMonMsg(9, (void*)&msg, sizeof(msg));
}

IDS_CODE void MonCmdExtra_InjectDdrEcc(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t errorData,address,pattern;
    address = argv[0];
    pattern = argv[1];
    errorData = argv[2];

    Debug_Log(cLogMonitor, cLogInfo, ("Injec ECC command\n"));
    Debug_Log(cLogMonitor, cLogInfo, ("Test Address:0x%x , TestPattern:0x%x , Error Pattern:0x%x\n",address,pattern,errorData));
    MemWriteU32(address,pattern);
    MemEcc_DdrTest(errorData);
}

//-----------------------------------------------------------------------------
/**
    @brief  I2C master read the temperature.\n

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        select device

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdExtra_CmdI2c(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    Error_t error;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcExtraI2cMeasureTemp, 0, 0);
    msg.param[0] = argv[0];

    HostProtocol_SendIpcMonMsg(9, (void*)&msg, sizeof(msg));
}

void MonCmdExtra_CmdSmbus(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    Error_t error;
    uint32_t caseIndex;
    caseIndex = argv[0];

    MEM_CLR((void*)&msg, sizeof(msg));
    switch (caseIndex)
    {
        case 0:
        {
            MSG_SET_HEADER(msg, 0, cIpcOpcExtraSmbusRead, 0, 0);
            break;
        }
        case 1:
        {
            MSG_SET_HEADER(msg, 0, cIpcOpcExtraSmbusWrite, 0, 0);
            break;
        }
        case 2:
        {
            MSG_SET_HEADER(msg, 0, cIpcOpcExtraSmbusReadAll, 0, 0);
            break;
        }
        case 3:
        {
            MSG_SET_HEADER(msg, 0, cIpcOpcExtraSmbusDebug, 0, 0);
            break;
        }
        case 4:
        {
            MSG_SET_HEADER(msg, 0, cIpcOpcExtraSmbusSetFreq, 0, 0);
            break;
        }
        case 5:
        {
            MSG_SET_HEADER(msg, 0, cIpcOpcExtraWakeupThreshold, 0, 0);
            break;
        }
        #if(_MODEL_TYPE_ == TYPE_E3S)
        case 6:
        {
            MSG_SET_HEADER(msg, 0, cIpcOpcExtraSmbusPowerMonitor, 0, 0);
            break;
        }
        #endif
        default:
        {
            D_PRINTF("[EXTRA]Invalid case |%d\n", caseIndex);
            break;
        }
    }
    msg.param[0] = argv[0]; // Case index
    msg.param[1] = argv[1]; // In case 1, use to Call MasterWrite() or SetI2cTxBuf(). In case 4, use for frequency parameter.
    msg.param[2] = argv[2]; // Hosr Addr
    msg.param[3] = argv[3]; // Data
    msg.param[4] = argv[4]; // Data cnt
    msg.param[5] = argv[5]; // Port

    HostProtocol_SendIpcMonMsg(9, (void*)&msg, sizeof(msg));
}

IDS_CODE void MonCmdExtra_Dram_RefreshRate(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    DramRefreshRate_t mode = argv[0];
    uint32_t rate=argv[1];
    Debug_Log(cLogMonitor, cLogInfo, ("Dram_RefreshRate command\n"));

    if(argv[0] == 1) mode = cDramRefreshFixed_1x;
    if(argv[0] == 2) mode = cDramRefreshFixed_2x;

    if((mode == cDramRefreshFixed_1x) || (mode == cDramRefreshFixed_2x))
    {
        HalDram_SetRefreshRate(mode);
    }
}

IDS_CODE void MonCmdExtra_Dram_SI(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t mode = argv[0];
    uint32_t value = argv[1];

    switch (mode)
    {
        case cSelfREF:
        {
            Debug_Log(cLogMonitor, cLogInfo, ("Enter SelfRefresh, time = %d\n", value));
            HalCpu_DisableIrq();
            HalDram_SelfRefresh(cSelfRefreshEnter);

            HalTimer_DelayMsec(value);

            HalDram_SelfRefresh(cSelfRefreshExit);
            HalCpu_EnableIrq();
            Debug_Log(cLogMonitor, cLogInfo, ("Exit SelfRefresh\n"));

            break;
        }

        //R10128014h DPHY_DQ_PAD_CTRL2
        case cDQ_NDRV:
        {
            rDfi.dphyDqPadCtrl2.b.DQ_ZNDRV = value;
            break;
        }

        case cDQ_PDRV:
        {
            rDfi.dphyDqPadCtrl2.b.DQ_ZPDRV = value;
            break;
        }

        case cDQ_PTRM:
        {
            rDfi.dphyDqPadCtrl2.b.DQ_ZPTRM = value;
            break;
        }

        //R10128024h DPHY_CK_PAD_CTRL2
        case cCK_NDRV:
        {
            rDfi.dphyCkPadCtrl2.b.CK_ZNDRV = value;
            break;
        }

        case cCK_PDRV:
        {
            rDfi.dphyCkPadCtrl2.b.CK_ZPDRV = value;
            break;
        }

        //R10128034h DPHY_ADCM_PAD_CTRL2
        case cADR_NDRV:
        {
            rDfi.dphyAdcmPadCtrl2.b.ADCM_ZNDRV = value;
            break;
        }

        case cADR_PDRV:
        {
            rDfi.dphyAdcmPadCtrl2.b.ADCM_ZPDRV = value;
            break;
        }

        default:
            break;
    }
}

IDS_CODE void MonCmdExtra_DramDlyTimingCTRL(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t delayId;
    uint32_t delayByte;
    uint32_t delayValue;

    uint32_t Vrefrange;

    delayId = argv[0];
    delayByte = argv[1];
    delayValue = argv[2];

    Vrefrange = argv[1];

    Debug_Log(cLogMonitor, cLogInfo, ("Id = %x, Byte = %d, Value = 0x%x\n", delayId, delayByte, delayValue));
    switch (delayId)
    {
        case cDramQsDly:
        {
            HalDram_SetQsDly(delayByte, delayValue);
            break;
        }

        case cDramQscDly:
        {
            HalDram_SetQscDly(delayByte, delayValue);
            break;
        }

        case cDramDllDly:
        {
            HalDram_SetDll(delayByte, delayValue, delayValue);
            break;
        }

        case cDramDllVref:
        {
           rDfi.dphyVrefCtrl0.b.VDAC_VREF_RNGE = Vrefrange;
           rDfi.dphyVrefCtrl0.b.VDAC_VREF_CTRL = delayValue;
           rDfi.dphyApbCtrl0.b.VDAC_VREF_CTRL1 = delayValue;
           break;
        }

        case cDramModeVref:
        {
            uint32_t mrAddress = 0x06;
            HalDram_WriteModeReg(mrAddress, (0x1000 | 0x0080 | (Vrefrange << 6) | delayValue), cDramDdr4);
            break;
        }

        case cDramDQDly:
        {
            HalDram_SetDq(delayByte, delayValue);
            HalDram_SetDqc(delayByte, delayValue);
            break;
        }

        default:
            break;
    }

}

void MonCmdExtra_CmdThmlThrottling(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    Error_t error;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcExtraThmlThrottling, 0, 0);
    msg.param[0] = argv[0];

    HostProtocol_SendIpcMonMsg(9, (void*)&msg, sizeof(msg));
}

void MonCmdExtra_Led(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    Error_t error;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcExtraLed, 0, 0);
    msg.param[0] = argv[0];
    msg.param[1] = argv[1];
    msg.param[2] = argv[2];
    msg.param[3] = argv[3];

    HostProtocol_SendIpcMonMsg(9, (void*)&msg, sizeof(msg));
}

void MonCmdExtra_Fde(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    Error_t error;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcExtraFde, 0, 0);

    msg.param[0] = argv[0];
    msg.param[1] = argv[1];
    msg.param[2] = argv[2];
    msg.param[3] = argv[3];
    msg.param[4] = argv[4];

    HostProtocol_SendIpcMonMsg(CPU_FUNC_EXTRA_MAIN, (void*)&msg, sizeof(msg));
}

void MonCmdExtra_DumpTcg(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcExtraDumpTcg, 0, 0);

    msg.param[0] = argv[0];
    msg.param[1] = argv[1];
    msg.param[2] = argv[2];
    msg.param[3] = argv[3];
    msg.param[4] = argv[4];
    msg.param[5] = argv[5];

    //Send Mon Msg to Extra core
    HostProtocol_SendIpcMonMsg(CPU_FUNC_EXTRA_MAIN, (void*)&msg, sizeof(msg));
}

void MonCmdExtra_EditThmlParam(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcExtraThmlSetParam, 0, 0);
    msg.param[0] = (argc > 0) ? argv[0] : 0;
    for(uint32_t i = 0; i < 4; i++)
    {
        msg.param[i] = argv[i];
    }
    HostProtocol_SendIpcMonMsg(9, (void*)&msg, sizeof(msg));
}

void MonCmdExtra_MI(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcExtraMi, 0, 0);

    msg.param[0] = argv[0];
    msg.param[1] = argv[1];
    msg.param[2] = argv[2];
    msg.param[3] = argv[3];
    msg.param[4] = argv[4];

    HostProtocol_SendIpcMonMsg(CPU_FUNC_EXTRA_MAIN, (void*)&msg, sizeof(msg));
}
