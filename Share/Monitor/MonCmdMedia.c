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
//! @file   MonCmdHost.c
//! @brief  Source of Media Monitor Command.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_IDS

#include "AutoInit.h"
#include "SysTypes.h"
#include "MemoryMapR8.h"
#include "HalCpu.h"
#include "Debug.h"
#include "MemIo.h"

#include "ProtocolProcessorIpc.h"
#include "BuildPkg.h"

#include "MediaTest.h"
//-----------------------------------------------------------------------------
//  Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------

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
void MonCmdMedia_DumpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  cpuId;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcMediaDumpInfo, 0, 0);
    cpuId        = (argv[0] < 4)? (4 + argv[0]) : 4;
    msg.param[0] = argv[1];
    msg.param[1] = argv[2];
    msg.param[2] = argv[3];
    msg.param[3] = argv[4];
    msg.param[4] = argv[5];
    msg.param[5] = argv[6];
    msg.param[6] = argv[7];
    msg.param[7] = argv[8];
    msg.param[8] = argv[9];
    msg.param[9] = argv[10];

    D_PRINTF("para[0]: CPU\n");
    D_PRINTF("para[1]: 0:media info 1:Scan Nand Margin 2:RR Info\n");

    HostProtocol_SendIpcMonMsg(cpuId, (void*)&msg, sizeof(msg));
}


//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void MonCmdMedia_DirectAccess(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    FclTestCmd_t *pCmd = (FclTestCmd_t *)&msg.param[0];
    uint32_t auFormatIdx = 0;
    uint32_t mediaBufAddr = NULL;
    uint8_t cpuId;
    Error_t error = cEcNoError;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcMediaDirectAccess, 0, 0);

    cpuId                               = (argv[0] < 4)? (4 + argv[0]) : 4;
    pCmd->field.cmd                     = argc > 1  ? argv[1]  : 0;       // Command
    pCmd->field.channel                 = argc > 2  ? argv[2]  : 0;       // channel
    pCmd->field.ce                      = argc > 3  ? argv[3]  : 0;       // ce
    pCmd->field.lun                     = argc > 4  ? argv[4]  : 0;       // lun
    pCmd->field.plane                   = argc > 5  ? argv[5]  : 0;       // plane
    pCmd->field.block                   = argc > 6  ? argv[6]  : 0;       // block1
    pCmd->field.wl                      = argc > 7  ? argv[7]  : 0;       // WL
    pCmd->field.subPage                 = argc > 8  ? argv[8]  : 0;       // subPage
    pCmd->field.startOffset             = argc > 9  ? argv[9]  : 0;       // start offset
    pCmd->field.attribute.dw            = argc > 10 ? argv[10] : 0;       // bit[0]: xlcMode, other for block diagnosis wL operation set (1 => all WL operation)
    pCmd->field.auFormat                = argc > 11 ? argv[11] : 0;       // auFormat
    pCmd->field.attribute.bits.plBmp    = argc > 12 ? argv[12] : 0;       // plane bit map
    pCmd->field.cmdshiftRd              = argc > 13 ? argv[13] : 0;       // cmd shift Read value
    pCmd->field.dacVal                  = argc > 14 ? argv[14] : 0;       // cmd Nand analysis specific dac value

    #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
    pCmd->field.planes = (GET_PLANE_FROM_CMD(pCmd->field.cmd) == 2) ? 4 : 1;
    #else
    pCmd->field.planes = GET_PLANE_FROM_CMD(pCmd->field.cmd);
    #endif

    if (pCmd->field.planes > 1)
    {
        if (pCmd->field.attribute.bits.plBmp == 0)
        {
            pCmd->field.attribute.bits.plBmp = 0xF;
        }
        else
        {
            pCmd->field.planes = BIT_COUNT(pCmd->field.attribute.bits.plBmp);
        }
    }

    pCmd->field.xferCnt       = NAND_AUS_PER_PAGE - pCmd->field.startOffset;  // read transfer unit
    pCmd->field.bufferAddress = NULL;  // buffer address

    // R/W BLK force parameter to 0
    if ( GET_GP_FROM_CMD(pCmd->field.cmd)&&(GET_GP_FROM_CMD(pCmd->field.cmd)<0x08) )
    {
        pCmd->field.wl          = 0;
        pCmd->field.subPage     = 0;
        pCmd->field.startOffset = 0;
    }

    //HostProtocol_SendIpcMonMsg(cpuId, (void*)&msg, sizeof(msg));
        HostProtocol_SendIpcMonMsg(cpuId, (void*)&msg, sizeof(msg));
    //D_PRINTF("MDA_S: cmd[%2Xh] pls[%d] ch[%d] ce[%d] lun[%d] pl[%d] block[%4Xh] wl[%d] subPage[%d] offset[%d] slc[%d]\n",
    //        pCmd->field.cmd, pCmd->field.planes, pCmd->field.channel, pCmd->field.ce, pCmd->field.lun, pCmd->field.plane,
    //        pCmd->field.block, pCmd->field.wl, pCmd->field.subPage, pCmd->field.startOffset, pCmd->field.attribute.dw);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void MonCmdMedia_DumpFctInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  cpuId;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcMediaDumpFctInfo, 0, 0);

    cpuId        = (argv[0] < 4)? (4 + argv[0]) : 4;
    msg.param[0] = argv[1];
    msg.param[1] = argv[2];

    HostProtocol_SendIpcMonMsg(cpuId, (void*)&msg, sizeof(msg));
    D_PRINTF("CPU|%d FCTInfo_S %X %X\n", argv[0], argv[1], argv[2]);
}

//-----------------------------------------------------------------------------
/**
    Media Monitor command handler - Display Fio Job information.

    DC [level][HarshLvel][ResetCache]

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : level
                            argv[1] : HarshLvel
                            argv[2] : ResetCache

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdMedia_DumpFioJob(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  cpuId;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcMediaDumpJobInfo, 0, 0);

    cpuId        = (argv[0] < 4)? (4 + argv[0]) : 4;
    msg.param[0] = argv[1];
    msg.param[1] = argv[2];

    HostProtocol_SendIpcMonMsg(cpuId, (void*)&msg, sizeof(msg));
}
//-----------------------------------------------------------------------------
/**
    Media Monitor command handler - Display Fio Fcl information.

    DC [level][HarshLvel][ResetCache]

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : level
                            argv[1] : HarshLvel
                            argv[2] : ResetCache

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdMedia_DumpFioFcl(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  cpuId;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcMediaDumpFclInfo, 0, 0);

    cpuId        = (argv[0] < 4)? (4 + argv[0]) : 4;
    msg.param[0] = argv[1];
    msg.param[1] = argv[2];

    HostProtocol_SendIpcMonMsg(cpuId, (void*)&msg, sizeof(msg));
}

//-----------------------------------------------------------------------------
/**
    ECC SCAN OPERATION.

    DC [level][HarshLvel][ResetCache]

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : cmd
                            argv[1] : channel
                            argv[2] : ce
                            argv[3] : lun
                            argv[4] : plane
                            argv[5] : block

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdMedia_EccScan(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    FclTestCmd_t *pCmd = (FclTestCmd_t *)&msg.param[0];
    uint32_t auFormatIdx = 0;
    uint32_t mediaBufAddr = NULL;
    Error_t error = cEcNoError;
    uint8_t cpuId = 0;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcMediaEccScan, 0, 0);

    cpuId                    = (argv[0] < 4)? (4 + argv[0]) : 4;
    pCmd->field.cmd          =  argc > 1  ? argv[1]  : 0;       // Command
    pCmd->field.channel      =  argc > 2  ? argv[2]  : 0;       // channel
    pCmd->field.ce           =  argc > 3  ? argv[3]  : 0;       // ce
    pCmd->field.lun          =  argc > 4  ? argv[4]  : 0;       // lun
    pCmd->field.plane        =  argc > 5  ? argv[5]  : 0;       // plane
    pCmd->field.block        =  argc > 6  ? argv[6]  : 0;       // block1
    pCmd->field.wl           =  0;                              // WL
    pCmd->field.subPage      =  0;                              // subPage
    pCmd->field.startOffset  =  0;                              // start offset
    pCmd->field.attribute.dw =  argc > 10 ? argv[10] : 0;       // option: cNonSlcMode
    pCmd->field.auFormat     =  argc > 11 ? argv[11] : 0;       // auFormat
    pCmd->field.cmdshiftRd   =  0;                              // cmd shift Read value
    pCmd->field.dacVal       =  0;                              // cmd Nand analysis specific dac value

    pCmd->field.planes        = GET_PLANE_FROM_CMD(pCmd->field.cmd);
    pCmd->field.xferCnt       = NAND_AUS_PER_PAGE - pCmd->field.startOffset;    // read transfer unit
    pCmd->field.bufferAddress = NULL;                                           // buffer address

    pCmd->field.attribute.bits.eccScanEnable   = 1;           // Set Ecc Scan Enable
    pCmd->field.attribute.bits.notiQueueEnable = 1;           // Set Notification Queue Enable

    if ((pCmd->field.cmd == 0x10) || (pCmd->field.cmd == 0x14)) // Check Read OP CODE: 0x10 (1P)/ 0x14 (2P)
    {
        HostProtocol_SendIpcMonMsg(CPU_FUNC_MEDIA_MAIN, (void*)&msg, sizeof(msg));
    }
    else
    {
        D_PRINTF("CMD is Error\n");
    }
}
#if (XOR_SUPPORT_CQ == TRUE)
//-----------------------------------------------------------------------------
/**
    ECC SCAN OPERATION.

    DC [level][HarshLvel][ResetCache]

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdMedia_XorTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  cpuId;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcMediaTestXor, 0, 0);
    cpuId           = (argv[0] < 4)? (4 + argv[0]) : 4; //cpu id

    msg.param[0]    = argv[1];  // operation
    msg.param[1]    = argv[2];  // src  addr 1
    msg.param[2]    = argv[3];  // src  addr 2
    msg.param[3]    = argv[4];  // dest addr
    msg.param[4]    = argv[5];  // block size / byte count
    msg.param[5]    = argv[6];  // block count
    msg.param[6]    = argv[7];  // pattern
    msg.param[7]    = argv[8];  // bit value/width
    msg.param[8]    = argv[9];  // operate(or/and/xor)
    msg.param[9]    = argv[10]; // mask (search)
    msg.param[10]   = argv[11]; // mode (search/copy)

    HostProtocol_SendIpcMonMsg(cpuId, (void*)&msg, sizeof(msg));
}

//-----------------------------------------------------------------------------
/**
    Dump Media DMACQ Status

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdMedia_XorDump(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  cpuId;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcMediaDumpXor, 0, 0);
    cpuId           = (argv[0] < 4)? (4 + argv[0]) : 4; //cpu id

    msg.param[0]    = argv[1];  // dump all

    HostProtocol_SendIpcMonMsg(cpuId, (void*)&msg, sizeof(msg));
}

void MonCmdMedia_XorCopy(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  cpuId;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcMediaXorCopy, 0, 0);
    cpuId           = (argv[0] < 4)? (4 + argv[0]) : 4; //cpu id

    msg.param[0] = argv[1];
    msg.param[1] = argv[2];
    msg.param[2] = argv[3];

    HostProtocol_SendIpcMonMsg(cpuId, (void*)&msg, sizeof(msg));
}

void MonCmdMedia_MdaDecryptXorCopy(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  cpuId;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcMediaMdaDeXorCopy, 0, 0);
    cpuId           = (argv[0] < 4)? (4 + argv[0]) : 4; //cpu id

    msg.param[0] = argv[1]; // nsid
    msg.param[1] = argv[2]; // lba
    msg.param[2] = argv[3]; // stream

    HostProtocol_SendIpcMonMsg(cpuId, (void*)&msg, sizeof(msg));
}

#endif

#if (LOADER == DISABLE && MEDIA_DRR_ENABLE)
void MonCmdMedia_DrrDumpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  cpuId;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcMediaDrrDumpInfo, 0, 0);
    //cpuId        = (argv[0] < 4)? (4 + argv[0]) : 4;

    msg.param[0] = argv[1];
    msg.param[1] = argv[2];
    msg.param[2] = argv[3];
    msg.param[3] = argv[4];

    if (argv[0]&1u)
        HostProtocol_SendIpcMonMsg(4, (void*)&msg, sizeof(msg));

    if (argv[0]&2u)
        HostProtocol_SendIpcMonMsg(5, (void*)&msg, sizeof(msg));

    if (argv[0]&4u)
        HostProtocol_SendIpcMonMsg(7, (void*)&msg, sizeof(msg));
}
#endif

void MonCmdMedia_FctPowerCredit(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg = {0};
    Debug_Log(cLogMedia, cLogInfo, ("Power credit test begin!!!\n"));
    MSG_SET_SERVICE_HEADER(msg, cIpcOpcMediaFctPowerCredit);
    msg.param[0] = (argc > 0) ? argv[0] : 0;
    for (uint8_t i = 1; i < 6; i++)
    {
        msg.param[i] = (i < argc) ? argv[i] : 0;
    }
    // Media_Ipc_SendWaitMsg(cSyncUart2MediaSq, (Msg_t *)&msg, cTestMediaNoTimeout);
    HostProtocol_SendIpcMonMsg(CPU_FUNC_MEDIA_MAIN, (void *)&msg, sizeof(msg));
}

#ifdef MEDIA_IPC_SOFT_TEST
void MonCmdMedia_SoftIpcTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpMediaIPCSoftTest, 0, 0);
    msg.param[0] = argv[0];

    HostProtocol_SendIpcMonMsg(CPU_FUNC_MEDIA_MAIN, (void*)&msg, sizeof(msg));
}
#endif

#if (NPD_FEATURE_ENABLE)
void MonCmdMedia_NpdInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void *)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcNpdInfo, 0, 0);

    msg.param[0] = argv[0]; // CPU
    msg.param[1] = argv[1]; // dump NPD OP code
    msg.param[2] = argv[2]; // value
    msg.param[3] = argv[3]; // value(Rebuild Weak Blk Bit Map /0:No rebuild 1:rebuild)
    msg.param[4] = argv[4]; // value(die)
    msg.param[5] = argv[5]; // value(plane)
    msg.param[6] = argv[6]; // value(block)


    D_PRINTF("NPD Media INFO\n");

    HostProtocol_SendIpcMonMsg(CPU_FUNC_MEDIA_MAIN + argv[0], (void *)&msg, sizeof(msg));
}
#endif

void MonCmdMedia_SchDumpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
        MsgMon_t msg;

        MEM_CLR((void *)&msg, sizeof(msg));
        MSG_SET_HEADER(msg, 0, cIpcOpcSchInfo, 0, 0);

        msg.param[0] = argv[0]; // CPU
        msg.param[1] = argv[1]; // dump NPD OP code
        msg.param[2] = argv[2]; // value
        msg.param[3] = argv[3]; // value(die)
        msg.param[4] = argv[4]; // value(plane)
        msg.param[5] = argv[5]; // value(block)

        HostProtocol_SendIpcMonMsg(CPU_FUNC_MEDIA_MAIN + argv[0], (void *)&msg, sizeof(msg));
}
