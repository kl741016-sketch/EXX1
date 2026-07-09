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
//! @brief  Source of Host Monitor Command.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_IDS

#include "AutoInit.h"
#include "SysTypes.h"
#include "Debug.h"
#include "KernelUser.h"
#include "CharIo.h"
#include "FirmwareImage.h"
#include "MemoryMapR8.h"
#include "MemoryMapShared.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "RegUmctl2.h"

#include "RegPmu.h"
#include "HalCpu.h"
#include "HalIrqGic.h"
#include "HalNvmeDump.h"
#include "SharedVarsSoc.h"
#include "Monitor.h"
#include "SerialFlash.h"
#include "Xor.h"
#include "Wdt.h"
#include "Tsensor.h"
#include "Timer.h"
#include "Ela.h"
#include "TestXor.h"
#include "TestEla.h"
#include "TestPae.h"
#include "Xmodem.h"
#include "ProtocolProcessorIpc.h"
#include "HostCmd.h"
#include "Mcod.h"
#include "HostProtocol.h"
#include "RegPcie.h"
#include "RegPciePfX2.h"
#include "RegPcieX4Assist.h"
#include "RegPcieX2Assist.h"
#include "RegPciePhyTop.h"
#include "HalPmu.h"
#include "Dram.h"
#include "HalPcieDump.h"
#include "Debug.h"
#include "TimBlock.h"
#include "tar.h"
#include "Mathematics.h"
#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "Tsensor.h"
#include "HalNvmeController.h"
#include "NvmeCmds.h"
#include "FirmwareConfig.h"
#include "Clock.h"
#include "HalEhsmIromWrapper.h"
#include "HalEhsmIrom.h"
#include "IdlePowerDown.h"
#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDump.h"
#endif
#include "Media.h"
#include "Secure.h"
#include "OtpKey.h"
#include "HostMain.h"
// #include "HalEfuse.h"

#include "HalUart.h"
#include "FirmwareVersion.h"
#include "RegWtmBiu.h"
//-----------------------------------------------------------------------------
//  Private Constant Definitions
//-----------------------------------------------------------------------------
#define SPI_SECTORE_SIZE (4096)
#define SUPPORT_UART_SET_SN (TRUE)
//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------
typedef struct
{
    CSTR name;
    uint32_t addr;
    uint32_t size;
} FixedDramAddr;

static const FixedDramAddr gFixedDDRMap[29] =
{
        {"Spin Lock", SPIN_LOCK_R8_ADDR, SPIN_LOCK_MEM_SIZE},
        {"C0C0 Code", HW_DDR_C0C0_CODE_ADDR, HW_DDR_C0C0_CODE_SIZE},
        {"C0C1 Code", HW_DDR_C0C1_CODE_ADDR, HW_DDR_C0C1_CODE_SIZE},
        {"C0C2 Code", HW_DDR_C0C2_CODE_ADDR, HW_DDR_C0C2_CODE_SIZE},
        {"C0C3 Code", HW_DDR_C0C3_CODE_ADDR, HW_DDR_C0C3_CODE_SIZE},
        {"C1C0 Code", HW_DDR_C1C0_CODE_ADDR, HW_DDR_C1C0_CODE_SIZE},
        {"C1C1 Code", HW_DDR_C1C1_CODE_ADDR, HW_DDR_C1C1_CODE_SIZE},
        {"C1C2 Code", HW_DDR_C1C2_CODE_ADDR, HW_DDR_C1C2_CODE_SIZE},
        {"C1C3 Code", HW_DDR_C1C3_CODE_ADDR, HW_DDR_C1C2_CODE_SIZE},
        {"M7C0 Code", DDR_AXI_M72R8(HW_DDR_M7C0_CODE_ADDR), HW_DDR_M7C0_CODE_SIZE},
        {"M7C1 Code", DDR_AXI_M72R8(HW_DDR_M7C1_CODE_ADDR), HW_DDR_M7C1_CODE_SIZE},
        {"CPU Shared", HW_DDR_R8SHDARA_ADDR, HW_DDR_SHARE_DATA_SIZE},
        {"SLC Remap", HW_DDR_R8SLCRMP_ADDR, HW_DDR_SLC_RMP_SIZE},
        {"Sysinfo", HW_DDR_R8SYSINFO_ADDR, HW_DDR_SYSINFO_SIZE},
        {"DDR Map", HW_DDR_R8DRAMMAP_ADDR, HW_DDR_DRAMMAP_SIZE},
        {"Device Property", HW_DDR_R8DP_ADDR, HW_DDR_DP_SIZE},
        {"Main Device Property", HW_DDR_R8MDP_ADDR, HW_DDR_DP_SIZE},
        {"Backup Device Property", HW_DDR_R8BDP_ADDR, HW_DDR_DP_SIZE},
        {"OnTheFly Data", HW_DDR_R8OTFDATA_ADDR, HW_DDR_OTFDATA_SIZE},
        {"DownFw Buffer", HW_DDR_R8DWFW_ADDR, HW_DDR_DWFW_SIZE},
        {"Mini Dump", HW_DDR_R8MINIDUMP_ADDR, HW_DDR_MINIDUMP_SIZE},
        {"Work Load Log", HW_DDR_R8WORKLOADLOG_ADDR, HW_DDR_WORKLOADLOG_SIZE},
        {"Previous Work Load Log", HW_DDR_R8WLLPREV_ADDR, HW_DDR_WORKLOADLOGPREV_SIZE},
        {"Trace Log Info", HW_DDR_R8TRACELOG_INFO_ADDR, HW_DDR_TRACELOG_INFO_SIZE},
        {"Trace Log", HW_DDR_R8TRACELOG_ADDR, HW_DDR_TRACELOG_SIZE},
        {"Trace Log SS", HW_DDR_R8TRACELOG_SS_ADDR, HW_DDR_TRACELOG_SS_SIZE},
        {"PLP Exception Dumps", HW_DDR_R8PLPEXDUMP_ADDR, HW_DDR_PLPEXDUMP_SIZE},
        {"MI Inbound Dumps", HW_DDR_R8IBQBASE_ADDR, HW_DDR_MIQUESIZE_SIZE},
        {"MI Outbound Dumps", HW_DDR_R8OBQBASE_ADDR, HW_DDR_MIQUESIZE_SIZE},
};

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------
static uint8_t xorInitCount = 0;

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------
extern void NvmdCmd_BootFromNewFW(uint8_t byMonCmd);

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Definitions
//-----------------------------------------------------------------------------
/**
 *  Monitor command handler -Display all registered monitor commands.
 *         HELP
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        not used
 *  @param[in]  argv        not used
 */
void MonCmdHost_Help(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Monitor_PrintCmdList();
}

/**
 *  Monitor command handler - Display system information.
 *         INFO
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        not used
 *  @param[in]  argv        not used
 */
void MonCmdHost_DispInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    HostCmd_t *pHcmdQ;
    uint32_t Debug_level = 1;

    if(argc == 0)
    {
        ;
    }

    if (argv[1])
    {
        Debug_level = argv[1];
        D_PRINTF("case:%d, Level:%d\n", argv[0], Debug_level);
    }

    switch (argv[0])
    {
    case cHostDumpBasicInfo:
        HostCmd_DumpInfo(cHostDumpBasicInfo);
        break;
    case cHostDumpTotalInfo:
        HostCmd_DumpInfo(cHostDumpTotalInfo);
        break;
    case cHostDumpKernal:
        Kernel_DumpInfo();
        break;
    case cHostDumpHalNvme:
        HalNvme_DebugDump(Debug_Printf_WO_Tag, Debug_level);
        break;
    case cHostDumpCoreTcm:
    {
        Debug_Log(cLogMonitor, cLogInfo, ("\n[ITCM] [DTCM] [STCM] [IDS] [DRAM] [DRAM-Cache]\n"));
        DumpAllocatorAo(&itcmAllocatorAo);
        DumpAllocatorAo(&dtcmAllocatorAo);

        DumpAllocatorAo(&IDS_ALLOCATOR);

        DumpAllocatorAo(&DDR_ALLOCATOR);
    }
    break;
    case cHostDumpHalNvmeQst:
        HalNvme_DebugDump(Debug_Printf, cDumpQstatus);
        break;
    case cHostDumpInitBitMap:
        SharedVarsSoc_Dump();
        break;

    case cHostDumpPCIeDbgInfo:
        Debug_Log(cLogHost, cLogInfo, ("\n[PCIe]\n"));
        HalPcie_DumpInfo(Debug_Printf, argv[1]);
        break;

    default:
        D_PRINTF("[WARNING]Not clear case:%d\n", argv[0]);
        HostCmd_DumpInfo(cHostDumpBasicInfo);
        break;
    }
}

/**
 *  Monitor command handler - PCIe Status.
 *         INFO
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        not used
 *  @param[in]  argv        not used
 */
void MonCmdHost_PCIeStatus(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (rPciePhyTop[0].laneStatus0.b.PM_TXDCLK_PCLK_EN_LANE == false)
    {
        M_PRINTF("Pcie Pclk0  disable\n");
        return; 
    }

    if (rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.RDLH_LINK_UP)
    {
        M_PRINTF("Gen:%u X:%u\n", rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_LINK_SPEED,
                 rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_NEGO_LINK_WIDTH);
        M_PRINTF("Bar0 = %x\n", rPciePfX4.pciePfX4Bar0[0]);
    }
    else
    {
        M_PRINTF("No Link\n");
    }
    M_PRINTF("CAP mps:%1x, CS mps:%1x\n", rPciePfX4.pciePfX4DeviceCapabilities.b.PCIE_CAP_MAX_PAYLOAD_SIZE,
      rPciePfX4.pciePfX4DeviceControlDeviceStatus.b.PCIE_CAP_MAX_PAYLOAD_SIZE_CS);
}

/**
 *  Monitor command handler - PCIe information.
 *         INFO
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        not used
 *  @param[in]  argv        not used
 */
MODULE_SECTION_DRAM void MonCmdHost_PCIeInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    // D_PRINTF("PCIeInfo argv:%x\n", argv[0]);
    HalPcie_DumpInfo(Debug_Printf_WO_Tag, argv[0]);
}

/**
 *  Monitor command handler - Allocation memory
 *         ALLOC operation [length]
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : operation
 *                          argv[1] : memory length (DWORD : 4bytes align)
 */
void MonCmdHost_AllocMem(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    // static uint32_t *pPrevAllocAddr = NULL;
    // uint32_t  *pAddr;
    //
    // if (argc > 0)
    // {
    //     switch (argv[0])
    //     {
    //     case 0:
    //         pAddr = (argc > 1) ? (uint32_t *)argv[1] : pPrevAllocAddr;
    //         if (pAddr != NULL)
    //         {
    //             //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
    //             pPrevAllocAddr = (pPrevAllocAddr == pAddr) ? NULL : pPrevAllocAddr;
    //         }
    //         break;
    //
    //     case 1:
    //         if (argc > 1)
    //         {
    //             pPrevAllocAddr = MEM_AllocBuffer(argv[1], sizeof(uint32_t));
    //             Debug_Log(cLogMonitor, cLogInfo, ("%08X\n", (uint32_t)pPrevAllocAddr));
    //         }
    //         break;
    //
    //     default:
    //         break;
    //     }
    // }
}

/**
 *  Monitor command handler - Read and dump CPU0's memory data as specified data type.
 *
 *          RMEM address [byteSize=4] [dataUnit=4]
 *               dataUnit : 1=BYTE, 2=WORD, 4=DWORD
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : address
 *                          argv[1] : byteSize
 *                          argv[2] : dataUnit
 */
void MonCmdHost_ReadMem(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t address;
    uint32_t byteSize;
    uint32_t (*ReadCallBack)(uint32_t);
    uint32_t dataUnit;

    address = argv[0];
    byteSize = (argc > 1) ? argv[1] : 4;
    dataUnit = (argc > 2) ? argv[2] : 4;

    switch (dataUnit)
    {
    case 1:
        ReadCallBack = MemReadU8;
        break;

    case 2:
        ReadCallBack = MemReadU16;
        break;

    default:
        ReadCallBack = MemReadU32;
        dataUnit = 4;
        break;
    }

    PutData(pCmdStr[1], address, (byteSize / dataUnit), dataUnit, ReadCallBack);
}

/**
 *  Monitor command handler -  Write a data to CPU0's memory.
 *
 *          WMEM address data [dataSize=2]
 *          dataSize : 1=BYTE, 2=WORD, 4=DWORD
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : address
 *                          argv[1] : data
 *                          argv[2] : dataSize
 */
void MonCmdHost_WriteMem(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t address;
    uint32_t data;
    uint32_t dataSize;

    address = argv[0];
    data = argv[1];
    dataSize = (argc > 2) ? argv[2] : 2;

    switch (dataSize)
    {
    case 4:
        MemWriteU32(address, data);
        break;

    case 2:
        MemWriteU16(address, data);
        break;

    default:
        MemWriteU8(address, data);
        break;
    }
}

/**
 *  Monitor command handler -  Write bits data to CPU0's memory.
 *
 *          WBMEM address end_bit_position start_bit_position data [dataSize=2]
 *          dataSize : 1=BYTE, 2=WORD, 4=DWORD
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : address
 *                          argv[1] : end of bit poisition
 *                          argv[2] : start of bit poistion
 *                          argv[3] : data
 *                          argv[4] : size of data
 */
void MonCmdHost_WriteBitsMem(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t address;
    uint32_t data;
    uint32_t bp0;
    uint32_t bp1;
    uint32_t dataSize;

    address = argv[0];
    bp1 = argv[1];
    bp0 = argv[2];
    data = argv[3];
    dataSize = (argc > 4) ? argv[4] : 2;

    switch (dataSize)
    {
    case 4:
        REG_U32_BW(address, bp1, bp0, data);
        break;

    case 2:
        REG_U16_BW(address, bp1, bp0, data);
        break;

    default:
        REG_U8_BW(address, bp1, bp0, data);
        break;
    }
}

/**
 *  Monitor command handler - Find 32bit pattern in memory region
 *
 *          MEMFIND pattern [startAddress=buffer_begin] [endAddress=buffer_end+1] [step=4]
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : 32bit pattern to find
 *                          argv[1] : incremental step
 *                          argv[2] : start address
 *                          argv[3] : end address + 1
 */
void MonCmdHost_FindMem(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t pattern;
    uint32_t address;
    uint32_t endAddress;
    uint32_t step;
    uint32_t findCount = 0;

    pattern = argv[0];
    step = (argc > 1) ? argv[1] : 4;
    address = (argc > 2) ? argv[2] : (uint32_t)DIRECT_DRAM_ADDR;
    endAddress = (argc > 3) ? argv[3] : (uint32_t)DIRECT_DRAM_ADDR + 2 * GBYTE;

    Debug_Log(cLogMonitor, cLogInfo, ("\nFind pattern %X in [%X..%X) %X\n", pattern, address, endAddress, step));

    while (address < endAddress && findCount < 64)
    {
        if (MEM_U32(address) == pattern)
        {
            Debug_Log(cLogMonitor, cLogInfo, ("ADDRESS:%X\n", address));
            findCount++;
        }
        address += step;
    }
}

/**
 *  Monitor command handler - set memories to a specified byte data.
 *
 *          MEMSET address data count
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : address
 *                          argv[1] : data
 *                          argv[2] : count
 */
void MonCmdHost_MemSet(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MEM_SET((void *)argv[0], (int)argv[1], argv[2]);
}

/**
 *  Monitor command handler - copies bytes between memories
 *
 *          MEMCPY dest_address src_address count
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : dest_address
 *                          argv[1] : src_address
 *                          argv[2] : count
 */
void MonCmdHost_MemCopy(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MEM_COPY((void *)argv[0], (void *)argv[1], argv[2]);
}

/**
 *  Monitor command handler - compare bytes between memories
 *
 *          MEMCPY address1 address2 count
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : address1
 *                          argv[1] : address2
 *                          argv[2] : count
 */
void MonCmdHost_MemCmp(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    int32_t result;

    result = MEM_CMP((void *)argv[0], (void *)argv[1], argv[2]);
    if (result != 0)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("Memory compare failed.\n"));
    }
}

/**
 *  Monitor command handler - compare bytes between memories and result output to buffer.
 *
 *          MEMCMPOUT address1 address2 address3 length
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : address1
 *                          argv[1] : address2
 *                          argv[2] : address3
 *                          argv[3] : length
 */
void MonCmdHost_MemCmpOut(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t count;
    uint8_t *pDataA;
    uint8_t *pDataB;
    uint8_t *pOut;

    if (argc == 4)
    {
        if (((uint32_t *)argv[0] != NULL) && ((uint32_t *)argv[1] != NULL) && ((uint32_t *)argv[2] != NULL) && (argv[3] != 0))
        {
            pDataA = (uint8_t *)argv[0];
            pDataB = (uint8_t *)argv[1];
            pOut = (uint8_t *)argv[2];

            for (count = 0; count < argv[3]; count++)
            {
                if (pDataA[count] == pDataB[count])
                {
                    pOut[count] = 0x00;
                }
                else
                {
                    pOut[count] = pDataA[count] ^ pDataB[count];
                }
            }
        }
    }
}

/**
 *  Monitor command handler - Fill memory with pattern defined
 *                            for specified length in Bytes.
 *
 *          MEMFIL address pattern length
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : address
 *                          argv[1] : pattern
 *                                      0 : 0x00
 *                                      1 : 0xFF
 *                                      2 : 0xA5
 *                                      3 : Counting Up, Base Pattern = 0x12345678
 *                                      4 : Counting Down, Base Pattern = 0x87654321
 *                                      5 : Alternating 0xAAAA5555 / 0x5555AAAA
 *                                      6 : Random, New Seed Returned
 *                                      7 : Seed
 *                          argv[2] : length
 */
void MonCmdHost_MemFill(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t count;
    uint8_t *pDest;
    uint8_t dataPos;
    union
    {
        uint32_t all;
        uint8_t byte[4];
    } sFillPattern;

    if (argc == 3)
    {
        pDest = (uint8_t *)argv[0];
        dataPos = 3;

        switch (argv[1])
        {
        case 0:
            MEM_SET((void *)pDest, 0x00, argv[2]);
            break;

        case 1:
            MEM_SET((void *)pDest, 0xFF, argv[2]);
            break;

        case 2:
            MEM_SET((void *)pDest, 0xA5, argv[2]);
            break;

        case 3:
            sFillPattern.all = 0x12345678;

            for (count = 0; count < argv[2]; count++)
            {
                pDest[count] = sFillPattern.byte[dataPos];
                if (dataPos == 0)
                {
                    sFillPattern.all++;
                    dataPos = 3;
                }
                else
                {
                    dataPos--;
                }
            }
            break;

        case 4:
            sFillPattern.all = 0x87654321;

            for (count = 0; count < argv[2]; count++)
            {
                pDest[count] = sFillPattern.byte[dataPos];
                if (dataPos == 0)
                {
                    sFillPattern.all--;
                    dataPos = 3;
                }
                else
                {
                    dataPos--;
                }
            }
            break;

        case 5:
            sFillPattern.all = 0xAAAA5555;

            for (count = 0; count < argv[2]; count++)
            {
                pDest[count] = sFillPattern.byte[dataPos];
                if (dataPos == 0)
                {
                    sFillPattern.all ^= 0xFFFFFFFF;
                    dataPos = 3;
                }
                else
                {
                    dataPos--;
                }
            }
            break;

        case 6:
            sFillPattern.all = (uint32_t)RAND();

            for (count = 0; count < argv[2]; count++)
            {
                pDest[count] = sFillPattern.byte[dataPos];
                if (dataPos == 0)
                {
                    sFillPattern.all = (uint32_t)RAND();
                    dataPos = 3;
                }
                else
                {
                    dataPos--;
                }
            }
            Debug_Log(cLogMonitor, cLogInfo, ("%08X\n", RANDOM(100)));
            break;

        case 7:
        default:
            SRAND(argv[2]);
            break;
        }
    }
}

/**
 *  Monitor command handler - allocate buffer
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : the size of buffer allocation, aligned 4 bytes
 */
void MonCmdHost_MemAllocate(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    void *addr = NULL;
    uint32_t size = argv[1];

    if (size % 4)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Allocate buffer size not aligned 4 bytes\n"));
        return;
    }

    switch (argv[0])
    {
    case 0:
        addr = DDR_AllocBuffer("MonAllocDDR Test", size, 8);
        MEM_CLR(addr , ALIGN_CEIL(size , 8));
        break;
    case 1:
        addr = MEM_AllocDtcm(size, 4);
        break;
    case 2:
        addr = MEM_AllocSids(size, 4);
        break;

    default:
        break;
    }

    if (addr == NULL)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Allocate buffer fail.\n"));
    }
    else
    {
        Debug_Log(cLogCommon, cLogInfo, ("Allocate buffer address: 0x%X size: %d.\n", (uint32_t)addr, size));
    }
}

/**
 *  Monitor command handler - free buffer
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : memory type
 *                          argv[1] : the buffer base address
 */
void MonCmdHost_MemFree(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t addr = argv[0];

    if (addr >= 0x20000000 && addr < 0xE0000000)
    {
        // MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
        Debug_Log(cLogCommon, cLogInfo, ("Free buffer success.\n"));
    }
    else
    {
        Debug_Log(cLogCommon, cLogInfo, ("Input address is not DDR address, so free fail.\n"));
    }
}
#if 0
/**
 *  Monitor command handler - copies bytes between memories in queue mode
 *
 *          MEMCPY dest_address src_address count
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : src_address
 *                          argv[1] : dest_address
 *                          argv[2] : data size
 *                          argv[3] : CRC enable
 *                          argv[4] : hlba enable
 *                          argv[5] : MPECC enable
 *                          argv[6] : hlba
 */
void MonCmdHost_XorCopy(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (xorInitCount == 0)
    {
        Xor_OneTimeInit();
        xorInitCount++;
    }

    uint64_t srcAddr = HalCpu_GetAxiAddr((uint64_t)argv[0]);
    uint64_t destAddr = HalCpu_GetAxiAddr((uint64_t)argv[1]);

    Test_XorCopyCmd(srcAddr, destAddr, argv[2], argv[3], argv[4], argv[5], argv[6]);
}

/**
 *  Monitor command handler - search pattern in memory in queue mode
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : base address
 *                          argv[1] : pattern
 *                          argv[2] : search data size
 *                          argv[3] : mask bits of search pattern
 *                          argv[4] : search pattern width
 *                          argv[5] : 1: mismatch mode, 0: match mode
 *                          argv[6] : 0: default search max number is 16, 1 ~ 16: specified a search max value
 */
void MonCmdHost_XorSearch(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (xorInitCount == 0)
    {
        Xor_OneTimeInit();
        xorInitCount++;
    }

    uint64_t addr = HalCpu_GetAxiAddr((uint64_t)argv[0]);

    Test_XorSearchCmd(addr, argv[1], argv[2], argv[3], argv[4], argv[5], argv[6]);
}

/**
 *  @brief Monitor command handler - zero or one bit count in memory in queue mode
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : source address
 *                          argv[1] : data size
 *                          argv[2] : bit value, 0: count 0, 1: count 1
 */
void MonCmdHost_XorBitCount(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (xorInitCount == 0)
    {
        Xor_OneTimeInit();
        xorInitCount++;
    }

    uint64_t addr = HalCpu_GetAxiAddr((uint64_t)argv[0]);

    if ((uint32_t)argv[2] > 1)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Please input a valid value: 0 - zero bit, 1 - one bit.\n"));
        return;
    }

    Test_XorBitCountCmd(addr, argv[1], argv[2]);
}

/**
 *  @brief Monitor command handler - compare data between buffers in queue mode
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : source address1
 *                          argv[1] : source address2
 *                          argv[2] : enable CRC check behind buffer1 and buffer2
 *                          argv[3] : enable mpecc check behind buffer1 and buffer2
 *                          argv[4] : byte count (must be multiple of 4)
 */
void MonCmdHost_XorCompare(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (xorInitCount == 0)
    {
        Xor_OneTimeInit();
        xorInitCount++;
    }

    uint64_t addr1 = HalCpu_GetAxiAddr((uint64_t)argv[0]);
    uint64_t addr2 = HalCpu_GetAxiAddr((uint64_t)argv[1]);

    Debug_Log(cLogCommon, cLogInfo, ("Xor compare test: buffer1 = 0x%X%X, buffer2 = 0x%X%X, length = 0x%X.\n",  \
                                    (uint32_t)(addr1 >> 32), (uint32_t)addr1,   \
                                    (uint32_t)(addr2 >> 32), (uint32_t)addr2,   \
                                    argv[2]));

    Test_XorCompareCmd(addr1, addr2, argv[2]);
}

/**
 *  @brief Monitor command handler - fill data in memory in queue mode
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : source address1
 *                          argv[1] : 32-bit fill pattern
 *                          argv[2] : byte count (must be multiple of 4)
 *                          argv[3] : enable bcrc
 *                          argv[4] : enable hlba
 *                          argv[5] : enable mpecc
 *                          argv[6] : hlba value
 */
void MonCmdHost_XorPatternFill(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (xorInitCount == 0)
    {
        Xor_OneTimeInit();
        xorInitCount++;
    }

    uint64_t addr = HalCpu_GetAxiAddr((uint64_t)argv[0]);

    if ((uint32_t)argv[3] > 1)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Please input a valid value for BCRC enable: 0 - disable, 1 - enable.\n"));
        return;
    }
    if ((uint32_t)argv[4] > 1)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Please input a valid value for HLBA enable: 0 - disable, 1 - enable.\n"));
        return;
    }
    if ((uint32_t)argv[5] > 1)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Please input a valid value for MPECC enable: 0 - disable, 1 - enable.\n"));
        return;
    }

    Debug_Log(cLogCommon, cLogInfo, ("Xor pattern fill test:\n"                      \
                                            "buffer       = 0x%X%X\n"                \
                                            "pattern      = 0x%X\n"                  \
                                            "block size   = 0x%X\n"                  \
                                            "bcrc enable  = %d\n"                    \
                                            "hlba enable  = %d\n"                    \
                                            "mpecc enable = %d\n"                    \
                                            "start hlba   = 0x%X\n",                 \
                                            (uint32_t)(addr >> 32), (uint32_t)addr,  \
                                            argv[1], argv[2], argv[3],               \
                                            argv[4], argv[5], argv[6]));

    Test_XorPatternFillCmd(addr, argv[1], argv[2], argv[3], argv[4], argv[5], argv[6]);
}

/**
 *  @brief Monitor command handler - Perform OR, AND, XOR operation between two buffers in queue mode
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : source address1
 *                          argv[1] : source address2
 *                          argv[2] : destination address
 *                          argv[3] : 0: start a XOR between two buffers, 1: start a OR between two buffers, 2: start a AND between two buffers
 *                          argv[4] : byte count (must be multiple of 4)
 *                          argv[5] : enable CRC
 *                          argv[6] : enable mpecc
 */
void MonCmdHost_XorGeneral(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (xorInitCount == 0)
    {
        Xor_OneTimeInit();
        xorInitCount++;
    }

    uint64_t addr1 = HalCpu_GetAxiAddr((uint64_t)argv[0]);
    uint64_t addr2 = HalCpu_GetAxiAddr((uint64_t)argv[1]);
    uint64_t addr3 = HalCpu_GetAxiAddr((uint64_t)argv[2]);

    Test_XorGeneralCmd(addr1, addr2, addr3, argv[3], argv[4], argv[5], argv[6]);
}

/**
 *  @brief Monitor command handler - test memory self-check in queue mode
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : source address
 *                          argv[1] : 32-bit pattern used for compare with source data
 *                          argv[2] : byte count (must be multiple of 4)
 */
void MonCmdHost_XorMemSelfChk(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (xorInitCount == 0)
    {
        Xor_OneTimeInit();
        xorInitCount++;
    }

    uint64_t addr = HalCpu_GetAxiAddr((uint64_t)argv[0]);

    Test_XorMemSelfChkCmd(addr, argv[1], argv[2]);
}
#endif
/**
 *  Monitor command handler - PAE module page mapping setup.
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : PAE page index
 *                          argv[1] : the base address of a core address range to be remapped a new range space, aligned with 16MB
 *                          argv[2] : the PAE page window size, aligned with 16MB
 *                          argv[3] : the 13-bit address is mapped physical address[37:24], bit 0 to bit 23 are reserved, aligned with 16MB
 */
void MonCmdHost_PaeMapping(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (argv[0] >= 16)
    {
        Debug_Log(cLogCommon, cLogError, ("Error: Input page index is invalid.\n"));

        return;
    }

    if (argv[1] < 0x20000000 || argv[1] > 0xDF000000)
    {
        Debug_Log(cLogCommon, cLogError, ("Error: Input page base address is invalid.\n"));

        return;
    }

    if (argv[3] < 0x1000 || argv[3] > 0x11FF)
    {
        Debug_Log(cLogCommon, cLogError, ("Error: Input mapped address is invalid.\n"));

        return;
    }

    if ((argv[1] + argv[2]) > 0xE0000000)
    {
        Debug_Log(cLogCommon, cLogError, ("Error: page space is bigger than 0xE0000000.\n"));

        return;
    }

    if (((((uint64_t)argv[3]) << 24) + argv[2]) > 0x1200000000)
    {
        Debug_Log(cLogCommon, cLogError, ("Error: mapped space is bigger than 0x1200000000.\n"));

        return;
    }

    uint64_t remapAddr = (((uint64_t)argv[3]) << 24);

    if (((remapAddr - 0xFE0000000) >= argv[1]) && ((remapAddr - 0xFE0000000) < (argv[1] + argv[2])))
    {
        Debug_Log(cLogCommon, cLogError, ("Error: page space and mapped space overlap.\n"));

        return;
    }

    if (((remapAddr + argv[2] - 0xFE0000000) > argv[1]) && ((remapAddr + argv[2] - 0xFE0000000) <= (argv[1] + argv[2])))
    {
        Debug_Log(cLogCommon, cLogError, ("Error: page space and mapped space overlap.\n"));

        return;
    }

    Test_PaePageSetup(argv[0], argv[1], argv[2], remapAddr);
}

/**
 *  Monitor command handler - PAE module page enable/disable.
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : PAE page index
 *                          argv[1] : TRUE: enable specified page, FALSE: disable specified page
 */
void MonCmdHost_PaeEnable(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Error_t error = cEcNoError;
    if (argv[0] >= 16)
    {
        Debug_Log(cLogCommon, cLogError, ("Error: Input page index is invalid.\n"));

        return;
    }

    PaePageCore_t paeCore;

    if (HalCpu_GetClusterId() == cCluster2)
    {
        paeCore = cPaeCore0;
    }
    else
    {
        paeCore = (PaePageCore_t)HalCpu_GetCoreId();
    }

    error = HalPae_PageEnable(paeCore, argv[0], argv[1]);
    if (error != cEcNoError)
    {
        D_PRINTF("[PAE ] CPU %x , PAE Page %x, enable fail , error = %x\n", paeCore, argv[0], error);
    }

    Debug_Log(cLogCommon, cLogInfo, ("PAE page enable/disable completely.\n"));
}

/**
 *   Monitor command handler - read and dump serial flash memory data.
 *
 *          RSFLASH address [count=2]
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : address
 *                          argv[1] : count
 */
void MonCmdHost_ReadSflash(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    // uint32_t count;
    //
    // count = (argc>1) ? argv[1] : 2;

    // PutData('F', argv[0], count, 1, (uint32_t (*)(uint32_t))HalSflash_ReadU8);

    uint32_t address = argv[0];
    uint32_t numberOfReadByte = argv[1];
    uint32_t i;
    Error_t error;
    uint8_t buffer[128];

    Debug_Log(cLogMonitor, cLogInfo, ("CmdReadSerialflash: address=0x%X size=0x%X\n", address, numberOfReadByte));

    numberOfReadByte = (numberOfReadByte > 128) ? 128 : numberOfReadByte;
    error = HalSflash_Read(cSfDeviceIndex0, buffer, address, numberOfReadByte, SerailFlash_GetDeviceTable());

    if (error == cEcNoError)
    {
        for (i = 0; i < numberOfReadByte; i += 1)
        {
            Debug_Log(cLogMonitor, cLogInfo, ("CmdReadSflash data(%X)=%X\n", i, buffer[i]));
        }
    }
    else
    {
        Debug_Log(cLogSerialFlash, cLogWarning, ("HalSflash_Read Failed(%d)!\n", error));
    }
}

/**
 *  Monitor command handler - erase sector serial flash memory data.
 *
 *          ESFLASH address count
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : address
 *                          argv[1] : count
 */
void MonCmdHost_EraseSflash(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    //    HalSflash_Erase64KBlock(argv[0], argv[1], 1, cWaitForCompletion);
    uint32_t retryCount = 3;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Error_t error = cEcNoError;

    error = HalSflash_EraseSector(deviceId, argv[0], argv[1], retryCount, pSfDevices);
    D_PRINTF("rv: %x\n", error);
}

/**
 *  Monitor command handler - erase all serial flash memory data.
 *
 *          EASFLASH
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        not used
 *  @param[in]  argv        not used
 */
void MonCmdHost_EraseAllSflash(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    //    HalSflash_EraseChip(3);
}

/**
 *  Monitor command handler - prgoram serial flash memory data.
 *
 *          PSFLASH bufferAddress flashAddress count
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : bufferAddress
 *                          argv[1] : flashAddress
 *                          argv[2] : count
 */
void MonCmdHost_ProgramSflash(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    //    HalSflash_Program((void*)argv[0], argv[1], argv[2]);
}

/**
 *  Monitor command handler - erase all serial flash memory data.
 *
 *          EASFLASH
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        not used
 *  @param[in]  argv        not used
 */
void MonCmdHost_EraseMainCode(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t retryCount = 3, ii;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t address; // program form SPI address 40000
    uint32_t numberOfSectors;
    Error_t error = cEcNoError;

    Debug_Log(cLogMonitor, cLogInfo, ("Erase Main\n"));

    address = SFH_ADDR(FW);
    numberOfSectors = SFH_SECTOR_CNT(FW);

    if (pSfDevices == NULL)
    {
        Debug_Log(cLogMonitor, cLogAllLevels, ("Erase SF Dev NULL!!!\n"));
    }

    if ((address % pSfDevices->sectorSize) != 0)
    {
        Debug_Log(cLogMonitor, cLogAllLevels, ("Erase addr not aligned!!! Add|%X Size|%X\n", address, pSfDevices->sectorSize));
    }

    // Erase Header
    error = HalSflash_EraseSector(deviceId, address, 1, retryCount, pSfDevices);
    Debug_Log(cLogMonitor, cLogInfo, ("CmdEraseMain: HalSflash_EraseSector sectors=%d error=%X CPU=%u\n", numberOfSectors, error, ((_CLUSTER_ * 4) + _CORE_)));

    return;
}

void MonCmdHost_PLL(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Clock_DumpClockFreq();
}

/**
 *  Monitor command handler - Xmodem upload data to host.
 *
 *          XMODEM address
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : address
 */
void MonCmdHost_XmodemSend(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Error_t error = cEcNoError;

    Monitor_PrintPrompt();

    /// let's try sending out 1 block
    //    error = XmodemSend((uint8_t *)argv[0], 256);
    Debug_Log(cLogMonitor, cLogInfo, ("\nXSEND %X\n", error));
}

/**
 *  Monitor command handler - Xmodem receive data.
 *
 *          XMODEM address
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : address
 */
void MonCmdHost_XmodemReceive(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t receivedSize = 0;
    Error_t error = cEcNoError;

    Monitor_PrintPrompt();

    //    error = XmodemReceive((uint8_t *)argv[0], 0x20000, &receivedSize);
    if (error == cEcNoError)
    {
        /// If we don't wait after receiving a file, we might miss Debug_Log's
        HalCpu_DelayUsec(1000000);
        Debug_Log(cLogMonitor, cLogInfo, ("\nReceived %d bytes\n", receivedSize));
    }
}

/**
 *  Monitor command handler - download firmware code.
 *
 *          DOWNFW [address=SPM_ADDR]
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 */
void MonCmdHost_DownFirmware(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Error_t       error;
    DfwActFlag_t  fwActFlag = {0};
    U8*           pBuffer = NULL;
    U32           imageSize, tick;
    U8            fwSlot = (SYSINFO->d.MiscData.d.FwSlot.activeFwSlot == DFW_NVME_SLOT1) ? DFW_NVME_SLOT2 : DFW_NVME_SLOT1;

    /// Allocate the buffer to store the firmware image.
    pBuffer = (uint8_t *)HW_DDR_R8DWFW_ADDR;
    MEM_CLR(pBuffer, HW_DDR_DWFW_SIZE);
    // change slot if specificed
    if (argc)
    {
        if (argv[0] == 0xA)
        {
            Debug_Log(cLogFwImage, cLogDebug, ("[HMOD] AllSolt\n"));
            fwActFlag.b.allUpdate = ENABLE;
            fwSlot = 1;
        }
        else if ((argv[0] <= NVME_NUM_OF_FW_SLOTS) && (argv[0] > 0))
        {
            fwSlot = argv[0];
        }
    }

    fwActFlag.b.forceUpdate = (argv[1] == 0xFC) ? ENABLE : DISABLE;
#if (CHK_FW_TYPE(FW_DNLD) == TRUE)
    fwActFlag.b.nandProgram = DISABLE;
#else
#if (NAND_BOOT_ENABLE == TRUE)
    fwActFlag.b.nandProgram = (argv[2] == 1) ? DISABLE : ENABLE;
#else
    fwActFlag.b.nandProgram = DISABLE;
#endif
#endif

    if (fwActFlag.b.nandProgram == DISABLE)
        fwSlot = DFW_NVME_SLOT1;

    Debug_Log(cLogFwImage, cLogInfo, ("[HMOD] Slot|%d Mode|%s Area|%s AllUpdt|%s\n", fwSlot, (fwActFlag.b.forceUpdate) ? "Force" : "Normal", (fwActFlag.b.nandProgram) ? "NAND" : "NOR", (fwActFlag.b.allUpdate) ? "Enable" : "Disable"));

    /// Receiving firmware by Uart.
    error = Xmodem_Receive(pBuffer, 0, &imageSize);
    tick = HalTimer_ReadGlobalTimerTick();
    if (error != cEcNoError)
        goto Downfw_Exit;

    fwActFlag.b.download = ENABLE;
    fwActFlag.b.bootNewFw = ENABLE;
    fwActFlag.b.fwSignCheck = DISABLE;
    fwActFlag.b.slot = fwSlot;

    SYSINFO->d.MiscData.d.FwSlot.activeFwSlot = fwSlot;
    SYSINFO->d.MiscData.d.FwSlot.bootArea = (fwActFlag.b.nandProgram == ENABLE) ? DFW_TAG_NAND_BOOT : DFW_TAG_NOR_BOOT;


    if (error == cEcNoError)
    {
        #if ((_FWSIGN_ == FWSIGN_AES))
        error = FwVerifyAllBinSign(pBuffer, imageSize);
        #endif
        if(error == cEcNoError)
        {
            error = FirmwareImage_Download(pBuffer, imageSize, &fwActFlag, NULL);
        }
    }
    Debug_Log(cLogFwImage, cLogInfo, ("ActFw[%d] %s Boot\n", SYSINFO->d.MiscData.d.FwSlot.activeFwSlot, ((fwActFlag.b.nandProgram == ENABLE) ? "NAND" : "NOR")));
    // Update Sysinfo Load Fw Manger

Downfw_Exit:
    if (error != cEcNoError)
    {
        Debug_Log(cLogFwImage, cLogError, ("[HMOD] Fail|%X o_O\n", error));
        return;
    }
    else
    {
#if (NAND_BOOT_ENABLE == TRUE)
        MsgMon_t msg;
        uint32_t result;
        MEM_CLR((void *)&msg, sizeof(msg));
        MSG_SET_HEADER(msg, 0, cIpcOpcLutSysInfo, 0, 0);

        if (fwActFlag.b.nandProgram == ENABLE)
            msg.param[0] = SI_AREA_FIRMWARE;
        else
            msg.param[0] = SI_AREA_MISC;

        msg.param[1] = SYSINFO_WRITE;   // SYSINFO_WRITE
        msg.param[2] = SI_SYNC_BY_UART; // SI_SYNC_BY_UART
        msg.param[4] = TRUE;            // noCplEn == TRUE
        result = HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void *)&msg, sizeof(msg));
        Debug_Log(cLogFwImage, cLogDebug, ("[HMOD] Synchronize SI message|0x%x\n", result));
        return;
#endif
    }

    #if ((_FWSIGN_ == FWSIGN_AES) || (_FWSIGN_ == FWSIGN_RSA3))
    FWSignLib_ClearExit();
    #endif

    Debug_Log(cLogFwImage, cLogDebug, ("[Mon] time|%d us\n", HalTimer_GetElapsedTimeUsec(tick)));
    Debug_Log(cLogFwImage, cLogInfo, ("Pass ^_^\n"));
}

void MonCmdHost_DwFirmware1Bin(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Error_t       error;
    DfwActFlag_t  fwActFlag = {0};
    U8*           pBuffer = NULL;
    U32           imageSize, tick;
    U8            fwSlot = (SYSINFO->d.MiscData.d.FwSlot.activeFwSlot == DFW_NVME_SLOT1) ? DFW_NVME_SLOT2 : DFW_NVME_SLOT1;

    /// Allocate the buffer to store the firmware image.
    pBuffer = (uint8_t *)HW_DDR_R8OTFDATA_ADDR;
    MEM_CLR(pBuffer, HW_DDR_OTFDATA_SIZE);
    // change slot if specificed
    if (argc)
    {
        if (argv[0] == 0xA)
        {
            Debug_Log(cLogFwImage, cLogInfo, ("[HMOD] AllSolt\n"));
            fwActFlag.b.allUpdate = ENABLE;
            fwSlot = 1;
        }
        else if ((argv[0] <= NVME_NUM_OF_FW_SLOTS) && (argv[0] > 0))
        {
            fwSlot = argv[0];
        }
    }

    fwActFlag.b.forceUpdate = (argv[1] == 0xFC) ? ENABLE : DISABLE;
#if (CHK_FW_TYPE(FW_DNLD) == TRUE)
    fwActFlag.b.nandProgram = DISABLE;
#else
#if (NAND_BOOT_ENABLE == TRUE)
    fwActFlag.b.nandProgram = (argv[2] == 1) ? DISABLE : ENABLE;
#else
    fwActFlag.b.nandProgram = DISABLE;
#endif
#endif

    if (fwActFlag.b.nandProgram == DISABLE)
        fwSlot = DFW_NVME_SLOT1;

    Debug_Log(cLogFwImage, cLogInfo, ("[HMOD] Slot|%d Mode|%s Area|%s AllUpdt|%s\n", fwSlot, (fwActFlag.b.forceUpdate) ? "Force" : "Normal", (fwActFlag.b.nandProgram) ? "NAND" : "NOR", (fwActFlag.b.allUpdate) ? "Enable" : "Disable"));

    /// Receiving firmware by Uart.
    error = Xmodem_Receive(pBuffer, 0, &imageSize);
    tick = HalTimer_ReadGlobalTimerTick();
    if (error != cEcNoError)
        goto Downfw_Exit;

    fwActFlag.b.download = ENABLE;
    fwActFlag.b.bootNewFw = ENABLE;
    fwActFlag.b.fwSignCheck = DISABLE;
    fwActFlag.b.slot = fwSlot;

    SYSINFO->d.MiscData.d.FwSlot.activeFwSlot = fwSlot;
    SYSINFO->d.MiscData.d.FwSlot.bootArea = (fwActFlag.b.nandProgram == ENABLE) ? DFW_TAG_NAND_BOOT : DFW_TAG_NOR_BOOT;


    if (error == cEcNoError)
    {
        #if ((_FWSIGN_ == FWSIGN_AES))
        error = FwVerifyAllBinSign(pBuffer, imageSize);
        #endif
        if(error == cEcNoError)
        {
            error = FirmwareImage_Download_1Bin(pBuffer, imageSize, &fwActFlag, NULL);
        }
    }
    Debug_Log(cLogFwImage, cLogInfo, ("ActFw[%d] %s Boot\n", SYSINFO->d.MiscData.d.FwSlot.activeFwSlot, ((fwActFlag.b.nandProgram == ENABLE) ? "NAND" : "NOR")));
    // Update Sysinfo Load Fw Manger

Downfw_Exit:
    if (error != cEcNoError)
    {
        Debug_Log(cLogFwImage, cLogError, ("[HMOD] Fail|%X o_O\n", error));
        return;
    }
    else
    {
#if (NAND_BOOT_ENABLE == TRUE)
        MsgMon_t msg;
        uint32_t result;
        MEM_CLR((void *)&msg, sizeof(msg));
        MSG_SET_HEADER(msg, 0, cIpcOpcLutSysInfo, 0, 0);

        if (fwActFlag.b.nandProgram == ENABLE)
            msg.param[0] = SI_AREA_FIRMWARE;
        else
            msg.param[0] = SI_AREA_MISC;

        msg.param[1] = SYSINFO_WRITE;   // SYSINFO_WRITE
        msg.param[2] = SI_SYNC_BY_UART; // SI_SYNC_BY_UART
        msg.param[4] = TRUE;            // noCplEn == TRUE
        result = HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void *)&msg, sizeof(msg));
        Debug_Log(cLogFwImage, cLogDebug, ("[HMOD] Synchronize SI message|0x%x\n", result));
        return;
#endif
    }

    #if ((_FWSIGN_ == FWSIGN_AES) || (_FWSIGN_ == FWSIGN_RSA3))
    FWSignLib_ClearExit();
    #endif

    Debug_Log(cLogFwImage, cLogInfo, ("[Mon] time|%d us\n", HalTimer_GetElapsedTimeUsec(tick)));
    Debug_Log(cLogFwImage, cLogInfo, ("Pass ^_^\n"));
}

void MonCmdHost_DumpDDRMap(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    AllocRecHdr_t *pRecHdr = (AllocRecHdr_t *)HW_DDR_R8DRAMMAP_ADDR;
    AllocRecInfo_t rInfo;
    uint32_t pStart, idx, sortBy, mode;
    uint64_t address, size, tempaddr=0, tempSize=0;

    sortBy = argv[0];
    mode = argv[1];
    // argv[0] : sort, argv[1]: mode
    Debug_Log(cLogMonitor, cLogInfo, ("\nDump Dram Map\n", sortBy));

    Debug_Log(cLogMonitor, cLogInfo, ("=================================== Fixed ==================================\n"));
    Debug_Log(cLogMonitor, cLogInfo, ("[DDR] Fixed 0x%02x%08x...0x%02x%08x Mode%d(%s) Sort%d(%s)\n", U64_TO_U32_H(DDR_R8AXI2DRAM_ADDR(HW_DDR_R8_ADDR)), U64_TO_U32_L(DDR_R8AXI2DRAM_ADDR(HW_DDR_R8_ADDR)), U64_TO_U32_H(DDR_M7AXI2DRAM_ADDR(HW_DDR_M7SHALLOC_ADDR)), U64_TO_U32_L(DDR_M7AXI2DRAM_ADDR(HW_DDR_M7SHALLOC_ADDR)), mode, (mode == 0) ? "Global Address" : "R8 AXI Address", sortBy, (sortBy == 0xA) ? "Address" : "allocate order"));

    for (idx = 0; idx < (sizeof(gFixedDDRMap) / sizeof(FixedDramAddr)); idx++)
    {
        address = (mode == 0) ? DDR_R8AXI2DRAM_ADDR(gFixedDDRMap[idx].addr) : gFixedDDRMap[idx].addr;
        size = gFixedDDRMap[idx].size;
        Debug_Log(cLogMonitor, cLogInfo, ("[%3d] %32s : 0x%02x_%08x...0x%02x_%08x size = 0x%08x\n", idx, gFixedDDRMap[idx].name, U64_TO_U32_H(address), U64_TO_U32_L(address), U64_TO_U32_H(address + size), U64_TO_U32_L(address + size), gFixedDDRMap[idx].size));
    }

    Debug_Log(cLogMonitor, cLogInfo, ("================================= Allocated ================================\n"));
    Debug_Log(cLogMonitor, cLogInfo, ("[DDR] Allocate Tag|0x%08x curr|0x%08x Max.Cnt|%d.%d\n", pRecHdr->rCurr, ((pRecHdr->rStart - pRecHdr->rEnd) / sizeof(AllocRecInfo_t) - 1), pRecHdr->allocCnt));
    Debug_Log(cLogMonitor, cLogInfo, (" [R8] Allocate 0x%08x...0x%08x pFree|0x%08x FreeSize|0x%08x count|%d\n", smR8DdrAllocatorAo.pFreeBufBase, smR8DdrAllocatorAo.pFreeBufEnd1, smR8DdrAllocatorAo.pFreeBuf, smR8DdrAllocatorAo.pFreeBufEnd1 - smR8DdrAllocatorAo.pFreeBuf, smR8DdrAllocatorAo.count));
    Debug_Log(cLogMonitor, cLogInfo, (" [M7] Allocate 0x%08x...0x%08x pFree|0x%08x FreeSize|0x%08x count|%d\n", smM7DdrAllocatorAo.pFreeBufBase, smM7DdrAllocatorAo.pFreeBufEnd1, smM7DdrAllocatorAo.pFreeBuf, smM7DdrAllocatorAo.pFreeBufEnd1 - smM7DdrAllocatorAo.pFreeBuf, smM7DdrAllocatorAo.count));

    // sort by address
    if (sortBy == 0xA)
    {
        uint8_t loop = 2, sizeAlign, addrAlign;
        // First M7, then R8
        idx = 0;
        pStart = pRecHdr->rStart;
        while (loop)
        {
            MEM_COPY((void *)&rInfo, (void *)pStart, sizeof(AllocRecInfo_t));
            pStart += sizeof(AllocRecInfo_t);
            if (pStart == pRecHdr->rCurr)
            {
                pStart = pRecHdr->rStart;
                loop--;
                if (loop != 0)
                    continue;
            }

            if ((loop == 2) && (rInfo.cluster != 2))
            {
                continue;
            }
            else if ((loop < 2) && (rInfo.cluster == 2))
            {
                continue;
            }

            if (rInfo.cluster != 2)
            {
                address = (mode == 0) ? DDR_R8AXI2DRAM_ADDR(rInfo.sAddr) : rInfo.sAddr;
            }
            else
            {
                address = (mode == 0) ? DDR_M7AXI2DRAM_ADDR(rInfo.sAddr) : rInfo.sAddr;
            }
            // if(tempaddr != 0)
            // {
                // if(tempaddr+tempSize != address)  Debug_Log(cLogMonitor, cLogInfo,("=================not Align====================\n"));
            // }
            size = rInfo.size;
            addrAlign = (U64_TO_U32_L(address) % 8 == 0)? TRUE : FALSE;
            sizeAlign = (U64_TO_U32_L(size)    % 8 == 0)? TRUE : FALSE;
            Debug_Log(cLogMonitor, cLogInfo, ("[%3d] %32s : Addr|%1d: 0x%02x_%08x...0x%02x_%08x size|%1d = 0x%08x caller = (C%dC%d)0x%08x\n",
                idx, (char *)rInfo.name, addrAlign,
                U64_TO_U32_H(address), U64_TO_U32_L(address),
                U64_TO_U32_H(address + size), U64_TO_U32_L(address + size),
                sizeAlign, U64_TO_U32_L(size), rInfo.cluster, rInfo.core, (uint32_t)rInfo.caller));

            tempaddr = address;
            tempSize = size;
            idx++;
        }
    }
    // sort by allocate order
    else
    {
        idx = 0;
        pStart = pRecHdr->rStart;
        while (pStart < pRecHdr->rCurr)
        {
            MEM_COPY((void *)&rInfo, (void *)pStart, sizeof(AllocRecInfo_t));
            if (rInfo.cluster != 2)
            {
                address = (mode == 0) ? DDR_R8AXI2DRAM_ADDR(rInfo.sAddr) : rInfo.sAddr;
            }
            else
            {
                address = (mode == 0) ? DDR_M7AXI2DRAM_ADDR(rInfo.sAddr) : rInfo.sAddr;
            }
            size = rInfo.size;
            Debug_Log(cLogMonitor, cLogInfo, ("[%3d] %32s : 0x%02x_%08x...0x%02x_%08x size = 0x%08x caller = (C%dC%d)0x%08x\n", idx, (char *)rInfo.name, U64_TO_U32_H(address), U64_TO_U32_L(address), U64_TO_U32_H(address + size), U64_TO_U32_L(address + size), U64_TO_U32_L(size), rInfo.cluster, rInfo.core, (uint32_t)rInfo.caller));
            pStart += sizeof(AllocRecInfo_t);
            idx++;
        }
    }
}

/**
 *  Monitor command handler - reboot device.
 *
 *          REBOOT
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        not used
 *  @param[in]  argv        not used
 */
void MonCmdHost_Reboot(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Debug_Log(cLogMonitor, cLogInfo, ("\nReboot now %x\n", argv[0]));

    if (argv[0] == 0xF) // OTF
    {
        D_PRINTF("[HMOD] BootFromNewFW\n");
        // HostBootFromNewFW(cInitBootFwUpdated, TRUE);
    }
    else
    {
        rPmu.cpuWakeupCfg2.b.CLUSTER0_NCOREHALT = 1;
        rPmu.cpuWakeupCfg2.b.CLUSTER1_NCOREHALT = 0;
        rPmu.cpuWakeupCfg2.b.CM7_COREWAIT = 3;

        // Step 2. Wait for all TX FIFO empty.
        HalCpu_DelayUsec(100000);

        // Step 3. Warm Reset CPU with 0x1D1E
        HalCpu_Reboot();
    }
}

void MonCmdHost_SetSn(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
#if (SUPPORT_UART_SET_SN == TRUE)
#define UART_SN_BYTE_COUNT 12
#define UART_SN_BUFF_COUNT 20
#define UART_SN_ARGC_COUNT 4

    U8 bBuffer[UART_SN_BUFF_COUNT];
    U8 i, size;

    // mode
    if (argv[0] >= 2)
    {
        D_PRINTF("SetSN 0|PCBA 1|Drive Error\n");
        return;
    }

    MEM_SET(bBuffer, 0x20, UART_SN_BUFF_COUNT);
    size = 0;

    D_PRINTF("arg|%1X %04X %04X %04X\n", argv[0], argv[1], argv[2], argv[3]);

    // Handle the "P"CBA
    if (argv[0] == 0)
    {
        bBuffer[0] = 0x50;
        size++;
    }

    for (i = 1; i < UART_SN_ARGC_COUNT; i++)
    {
        size += sprintf((char *)&bBuffer[size], "%04X", argv[i]);
        D_PRINTF("Buf|%s size|%d\n", bBuffer, size);
    }

    bBuffer[UART_SN_BYTE_COUNT] = 0;
    D_PRINTF("SSN|%s\n", bBuffer);
    bBuffer[UART_SN_BYTE_COUNT] = 0x20;

    MEM_COPY(SYSINFO->d.MPInfo.d.SerialNumberDrive, bBuffer, UART_SN_BUFF_COUNT);
    if (argv[0] == 0)
    {
        MEM_COPY(SYSINFO->d.MPInfo.d.SerialNumberPCBA, bBuffer, UART_SN_BUFF_COUNT);
    }

    SyIn_Synchronize(SI_AREA_MPINFO, SYSINFO_WRITE, SI_SYNC_BY_UART, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
#endif
}

void MonCmdHost_Reboot2SafeMode(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Debug_Log(cLogMonitor, cLogInfo, ("\nReboot safe mode now\n"));

    // Step 1. Halt All CPU Except C0C0

    rPmu.cpuWakeupCfg2.b.CLUSTER0_NCOREHALT = 1;
    rPmu.cpuWakeupCfg2.b.CLUSTER1_NCOREHALT = 0;
    rPmu.cpuWakeupCfg2.b.CM7_COREWAIT = 3;

    // Step 2. Wait for all TX FIFO empty
    HalCpu_DelayUsec(100000);

    // Step 3. Set Safe Mode
    HalPmu_ConfigRomSafeMode(ENABLE);

    // Step 4. Warm Reset CPU with 0x1D1E
    HalCpu_Reboot();
}

/**
 *  Monitor command handler - FW Info.
 *
 *          DOWNFW [address=SPM_ADDR]
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 */
void MonCmdHost_FwInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    U8 i;
    S8 BootArea[5], FwRev[9], internalFwRevision[9];
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    MEM_COPY(BootArea, &SYSINFO->d.MiscData.d.FwSlot.bootArea, 4);
    BootArea[4] = 0;

    D_PRINTF("  activeFwSlot     : %1x\n", SYSINFO->d.MiscData.d.FwSlot.activeFwSlot);
    D_PRINTF("  bootFwSlot       : %1x\n", SYSINFO->d.MiscData.d.FwSlot.bootFwSlot);
    D_PRINTF("  bootArea         : %s\n", BootArea);
    D_PRINTF("  DWPD             : %d\n", _DWPD_);       // DWPD : 1 / 3 
    D_PRINTF("  ModelType        : %d\n", _MODEL_TYPE_); // ModelType : 0(U.2) / 1(E3.S)
    D_PRINTF("  TCG Type         : %d\n", _TCG_);        // 0 : NONE / 1 : OPAL / 2 : EDRV / 3 : PRIT

    for (i = 0; i < 2; i++)
    {
        MEM_COPY(FwRev, &SYSINFO->d.MiscData.d.FwSlot.slotCfg[i].fwRevision[0], 8);
        MEM_COPY(internalFwRevision, &SYSINFO->d.MiscData.d.FwSlot.slotCfg[i].internalFWRev[0], 8);
        FwRev[8] = 0;
        internalFwRevision[8] = 0;
        D_PRINTF("  slotCfg[%1x].FwRev : %s, size : %x, crc : %x\n", i, FwRev, SYSINFO->d.MiscData.d.FwSlot.slotCfg[i].fwSize, SYSINFO->d.MiscData.d.FwSlot.slotCfg[i].fwCrc);
        D_PRINTF("  Internal FwRev     : %s\n", internalFwRevision);
        // D_PRINTF("  FW_ID:%x_%x_%x_%x\n", *(uint32_t*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[i].FW_ID_H[0],
        //                                   *(uint32_t*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[i].FW_ID_H[4],
        //                                   *(uint32_t*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[i].FW_ID_L[0],
        //                                   *(uint32_t*)&SYSINFO->d.MiscData.d.FwSlot.slotCfg[i].FW_ID_L[4]);
        D_PRINTF("  Slot FW Ctrl Ver : %X_%X_%X\n", SYSINFO->d.MiscData.d.FwSlot.slotCfg[i].fwCtrlVer.verMajor, 
                                                      SYSINFO->d.MiscData.d.FwSlot.slotCfg[i].fwCtrlVer.verMinor, 
                                                      SYSINFO->d.MiscData.d.FwSlot.slotCfg[i].fwCtrlVer.verSub);
    }
    D_PRINTF("  Current Ctrl Ver : %X_%X_%X\n", FW_CTRL_VER_MAJOR, FW_CTRL_VER_MINOR, FW_CTRL_VER_SUB);
}

/**
 *  Watchdog init
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : initial value in milliseconds
 *                          argv[1] : autoFeed:
 *                                  0 - disable, never feed WDT. set '0' to parameter 1
 *                                  1 - auto feed, feed frequency from parameter 1
 *                          argv[2] : compare value in milliseconds
 *                          argv[3] : parameter 1
 *                          argv[4] : reboot option (WdtRebootMode_t)
 */
void MonCmdHost_WdtInit(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    WdtInit(argv[0], argv[2], argv[3], argv[1], argv[4]);
}

/**
 *  Test command to read temperature sensor
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        not used
 *  @param[in]  argv        not used
 */
#if 0
void MonCmdHost_TestTempSensor(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (argv[0] != false)
    {
        // Dump SoC temperature
        Tsensor_DumpTemperature();

        // Dump Soc temperature every 10*argv[0] seconds
        SystemTimer_TimerEnable(cSystemTimerDumpTemperature, Tsensor_DumpTemperature, 10 * argv[0], cSystemTimerModeContinuous);
    }
    else
        SystemTimer_TimerDisable(cSystemTimerDumpTemperature);
}
#endif

void MonCmdHost_ElapsedTime(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t msgIdx;
    HostCmd_t *pHcmdQ;
    HostCmd_t *pHcmdQNext;
    HostCmd_t *pHcmdQPrev;

    HalCpu_InsertDataSynchronizationBarrier();
    extern HalFwQueueMgr_t *gNvmeFwiaCq[];
    typedef enum
    {
        cNvmeFwiaIoCmdCq, ///< map to cIoCmdCq, CQ to pop IO Command to TCM
        cNvmeFwiaNumberOfPpCq
    } NvmeFwiaCqId_t;
    for (uint32_t pool = HCMD_POOL_FREE; pool < HCMD_POOL_COUNT; pool++)
    {
        D_PRINTF("1.P[%d] Cnt|%d\n", pool, gHostCmdInfo.cmdCnt[pool]);
    }

    for (uint32_t idx = 0; idx < HOST_MAX_ACTIVATED_CMD_NUM; idx++)
    {
        pHcmdQ = &gHostProMgr.gHostIoCmd[idx];
        D_PRINTF("[%d] status|%d\n", pHcmdQ->cmdId, pHcmdQ->busy);
    }

    // D_PRINTF("FW IA Resource|%d\n", HalNvme_FwiaGetSqAvailableSize(smNvmeFwiaDpSqMgr[cNvmeFwiaFwllSq]));
    D_PRINTF("cNvmeFwiaIoCmdCq|%d\n", HalNvme_FwiaGetCqAvailableSize(gNvmeFwiaCq[cNvmeFwiaIoCmdCq]));
    // D_PRINTF("smNvmeFwiaDpCqMgr[cNvmeFwiaFwllDoneCq]|%d\n", HalNvme_FwiaGetCqAvailableSize(smNvmeFwiaDpCqMgr[cNvmeFwiaFwllDoneCq]));

    // D_PRINTF("NullFlag|%d IssueCnt|%d DoneCnt|%d FwIaCq|%d\n", smHostIpccNullFlag, smHostIssueCnt, smEngineDoneCnt, smFwiaCqCnt);
    D_PRINTF("NullFlag|%d FwIaCq|%d\n", smHostIpccNullFlag, smFwiaCqCnt);
}

//-----------------------------------------------------------------------------
/**
    @brief  ELA test.\n

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdHost_Ela(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    // Clear / Dump DRAM Space
    if (argv[0] == 0)
    {
        Ela_ProcessDramOp(argv[1], argv[2], argv[3]);
    }
    // Enable/Disable ELA
    else if (argv[0] == 1)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("%d ELA: %s\n", argv[1], argv[1] ? "enable" : "disable"));
        Ela_Enable((bool)argv[1]);
    }
    // Configure ELA trigger state
    else if (argv[0] == 2)
    {
        ElaOperation_t elaOp;

        elaOp.InputParam.para0 = argv[2];
        elaOp.InputParam.para1 = argv[3];
        elaOp.InputParam.para2 = argv[4];
        elaOp.InputParam.para3 = argv[5];
        elaOp.InputParam.para4 = argv[6];
        elaOp.InputParam.para5 = argv[7];
        elaOp.InputParam.para6 = argv[8];
        elaOp.InputParam.para7 = argv[9];
        elaOp.InputParam.para8 = argv[10];
        elaOp.InputParam.para9 = argv[11];
        Ela_Configuration(argv[1], elaOp);
    }
    // MC_Aux test
    else if (argv[0] == 3)
    {
        Ela_McAuxTest();
    }
}

void MonCmdHost_DumpIpcc(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    HostProtocol_DumpIpccInfo();
    HostProtocol_DumpIpccLocalInfo();
}

#if 0
void MonCmdHost_TestIpcc(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    // Remove it Later
    Error_t result = cEcNoError;
    HalFwQueueMgr64B_t *qid;
    uint32_t size = sizeof(MsgSync_t);

    qid = gPpIpccSqMgr[cHpEx_SqSyncCmd];

    void *pEntry = (void *)HalIpcc_RequestProducerQueueEntry((HalFwQueueMgr64B_t *)qid, size);

    MsgSync_t msg;

    msg.dataIdx = argv[1];

    if (argv[0] == 1)
    {
        msg.hdr.b.opCode = cSfnSyncDataUpdate;
        msg.dataSize = 12;
        msg.dataAddr = 0xA5A55A5A;
    }
    else
    {
        msg.hdr.b.opCode = cSfnSyncDataReceive;
    }

    if (pEntry == NULL)
        result = cEcError;
    else
        Mrvl_MemCopyU32(pEntry, (uint32_t *)&msg, size / 4);

    HalIpcc_UpdateProducerQueueWrPtr(qid, size);

    // Error_t result;
    // uint32_t testQID = argv[0];
    //
    // if (testQID == 0xFFF)
    // {
    //     HostProtocol_DumpIpccInfo();
    //     return;
    // }
    //
    // if (testQID >= cIpccQueueEnd)
    // {
    //     Debug_Log(cLogMonitor, cLogAllLevels, ("\nIPCC QID over limit\n"));
    //     return;
    // }
    //
    // Debug_Log(cLogMonitor, cLogAllLevels, ("\nIPCC Test Start QID|%u\n", testQID));
    //
    // result = HostProtocol_SendIpcMonMsg(testQID);
    //
    // Debug_Log(cLogMonitor, cLogAllLevels, ("IPCC Test end Result|%s\n", (result == cEcError) ? "Fail" : "Success"));
}
#endif

//-----------------------------------------------------------------------------
/**
    @brief  Dump FW Version\n

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdHost_DumpVersion(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Debug_DumpFirmwareVersion();

    D_PRINTF(" MD|%s-%s\n", _CUSTOMER_STR_, _TARGET_STR_);
    D_PRINTF(" FW|%s\n", "NAMING RULE");
    D_PRINTF(" SN|%s\n", "EVB_SAMPLE");
}

//-----------------------------------------------------------------------------
/**
    @brief  Dump Performance Related log

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdHost_DumpPerfInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t Debug_level = 1;
    MsgMon_t msg;
    uint8_t  dataCore = CPU_FUNC_DATA0_MAIN;

    MEM_CLR((void *)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcDataDumpPerfInfo, 0, 0);

    if (argv[0] == 1)  //check core number
    {
        dataCore = CPU_FUNC_DATA1_MAIN;
    }
    if (argv[1] != 0)
    {
        Debug_level = argv[1];
    }
    if (argv[2] != 0)
    {
        msg.param[2] = argv[2];
    }
    else
    {
        msg.param[2] = 0;
    }

    msg.param[1] = Debug_level;


    D_PRINTF("core:%d|lv|%d \n", dataCore, Debug_level);

    // Send Mon Msg to Data Core
    HostProtocol_SendIpcMonMsg(dataCore, (void *)&msg, sizeof(msg));
}

void MonCmdHost_DumpDataReq(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  dataCore = CPU_FUNC_DATA0_MAIN;
    HostCmd_t *pHcmdQ;

    MEM_CLR((void *)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcDataDumpReqInfo, 0, 0);

    if (argv[0] == 1)  //check core number
    {
        dataCore = CPU_FUNC_DATA1_MAIN;
    }
    if (argv[1] != 0)
    {
        msg.param[0] = argv[1];
    }

    // Send Mon Msg to Core 1 (Xfer)
    HostProtocol_SendIpcMonMsg(dataCore, (void *)&msg, sizeof(msg));
}

//-----------------------------------------------------------------------------
/**
    Engine Monitor command handler - Kill SysInfo

    KSI

    @param[in]  pCmdStr     command line string

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdHost_KillSyInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    D_PRINTF("[HMOD] Kill SysInfo\n");
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Error_t error = cEcNoError;
    bool killRemap = FALSE, killIBB = FALSE;

    if(argc)
    {
        if(argv[0] == 1) killRemap = TRUE;
        if(argv[0] == 2) killIBB   = TRUE;
    }

    if(killRemap)
    {
        D_PRINTF("KillRemap\n");
        error = HalSflash_EraseSector(deviceId, SFH_ADDR(REMAP), SFH_SECTOR_CNT(REMAP), 3, pSfDevices);
    }
    if (killIBB)
    {
        D_PRINTF("killIBB\n");
        error = HalSflash_EraseSector(deviceId, SFH_ADDR(PLIST1), SFH_SECTOR_CNT(PLIST1), 3, pSfDevices);
        error = HalSflash_EraseSector(deviceId, SFH_ADDR(PLIST2), SFH_SECTOR_CNT(PLIST2), 3, pSfDevices);
    }
    error = HalSflash_EraseSector(deviceId, SFH_ADDR(QUICK_IDX), SFH_SECTOR_CNT(QUICK_IDX), 3, pSfDevices);
    if (error) D_PRINTF("rv: %x\n", error);
    #if (DEBUGDUMP_ENABLE == TRUE)
    DebugDump_Recovery(true);
    #endif
}

//-----------------------------------------------------------------------------
/**
    Engine Monitor command handler - Kill SysInfo

    KSI

    @param[in]  pCmdStr     command line string

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdHost_SyInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    D_PRINTF("[HMOD] SysInfo test\n");

    MEM_CLR((void *)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcLutSysInfo, 0, 0);
    msg.param[0] = argv[0]; // SI_AREA_MISC
    msg.param[1] = argv[1]; // SYSINFO_WRITE
    msg.param[2] = argv[2]; // SI_SYNC_BY_UART
    msg.param[3] = argv[3]; // identifier
    msg.param[4] = argv[4]; // noComplete
    D_PRINTF("[HMOD] Para|%x.%x.%x.%x.%x\n", msg.param[0], msg.param[1], msg.param[2], msg.param[3], msg.param[4]);

    HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void *)&msg, sizeof(msg));
}

//-----------------------------------------------------------------------------
/**
    Engine Monitor command handler - Kill SysInfo

    KSI

    @param[in]  pCmdStr     command line string

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdHost_DumpSyInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    D_PRINTF("[HMOD] SysInfo Dump\n");

    MEM_CLR((void *)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcLutDumpSysInfo, 0, 0);
    msg.param[0] = argv[0]; // cSiDumpMain
    msg.param[1] = argv[1]; // level
    msg.param[2] = argv[2]; // argv[0]
    msg.param[3] = argv[3]; // argv[1]

    HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void *)&msg, sizeof(msg));
}

//-----------------------------------------------------------------------------
/**
    @brief  Debug Lock CPU

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdHost_CpuLock(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void *)&msg, sizeof(msg));

    if (argv[0] == 0)
    {
        D_PRINTF("DO NOT Lock Host Cpu\n");
        return;
    }
    else if (argv[0] == 1)
    {
        D_PRINTF("Lock Engine\n");
        // MSG_SET_HEADER(msg, 0, cIpcOpcEngLockCPU, 0, 0);

        HostProtocol_SendIpcMonMsg(CPU_FUNC_DATA1_MAIN, (void *)&msg, sizeof(msg));
    }
    else if (argv[0] == 2)
    {
        D_PRINTF("Lock Media\n");
        MSG_SET_HEADER(msg, 0, cIpcOpcMediaLockCPU, 0, 0);

        HostProtocol_SendIpcMonMsg(CPU_FUNC_MEDIA_MAIN, (void *)&msg, sizeof(msg));
    }

    smHoldCpuX = TRUE;
}

//-----------------------------------------------------------------------------
/**
    @brief  Unlock CPU

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdHost_CpuUnlock(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    smHoldCpuX = FALSE;
    D_PRINTF("Unlock CPU|%d\n", (volatile uint32_t)smHoldCpuX);
}

//-----------------------------------------------------------------------------
/**
    @brief  GenSoftIrq

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdHost_GenSoftIrq(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t irqId = argv[0];
    uint32_t cpuTarget = argv[1];
    uint32_t filter = argv[2];

    if (cpuTarget < 8)
    {
        HalIrqGic_SoftGenerateIrq(irqId, (1 << cpuTarget), filter);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief MCOD Enable

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        Enable (0:Off, 1:On)

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdHost_McodEnable(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    D_PRINTF("%s %d MCOD: %s\n", __FUNCTION__, argv[0], argv[0] ? "On" : "Off");
    Debug_Log(cLogHost, cLogInfo, ("%s %d MCOD: %s\n", __FUNCTION__, argv[0], argv[0] ? "On" : "Off"));
    McodFwEnable(argv[0]);
}

void MonCmdHost_DumpDdrData(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Dram_DumpAllTrainData();
}

void MonCmdHost_DumpEccErrorCnt(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    // D_PRINTF("[DRAM] 1-bit Error Cnt:0x%x\n", rUmctl2.eccerrcnt.b.ECC_CORR_ERR_CNT);
    // D_PRINTF("[DRAM] 2-bit Error Cnt:0x%x\n", rUmctl2.eccerrcnt.b.ECC_UNCORR_ERR_CNT);
    D_PRINTF("[DRAM] ECC en|0x%02x, ErrCnt 1-bit|0x%X, 2-bit|0x%X\n", rUmctl2.ecccfg0.b.ECC_MODE, smDram1bitErrorCnt, smDram2bitErrorCnt);
    D_PRINTF("[SRAM] ErrCnt 1-bit|0x%X, 2-bit|0x%X\n", smSram1bitErrorCnt, smSram2bitErrorCnt);
}

void MonCmdHost_CmdDramTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t *addr, x = 0, y = 0;
    uint32_t startAddr, endAddr, mode = argv[0], pattern;

    uint32_t MemTestPattn[] =
        {
            0xc0ffeeaa, 0xFFFFFFFF, 0x55555555, 0xAAAAAAAA,
            0x55aa55aa, 0xaa55aa55, 0x5555aaaa, 0xaaaa5555,
            0x11223344, 0x44332211, 0xff00ff00, 0x00ff00ff,
            0xf0c7f0c7};

    addr = (uint32_t *)DDR_AllocBuffer("MonCmd DramTestBuffer", 1 * GBYTE, 8);
    MEM_CLR(addr , ALIGN_CEIL(1 * GBYTE , 8));

    D_PRINTF("[DRAM] pattern count = %x\n", sizeof(MemTestPattn) / 4);
    D_PRINTF("[DRAM] always write , sizeof(addr):%x\n", sizeof(addr));

    if (mode == 1)
    {
        while (1)
        {
            for (x = 0; x < (1 * GBYTE) / 4; x++)
            {
                MemWriteU32((uint32_t)&addr[x], MemTestPattn[y]);
                y++;
                if (y == (sizeof(MemTestPattn) / 4))
                    y = 0;
            }
        }
    }
    else if (mode == 2)
    {
        while (1)
        {
            for (x = 0; x < (1 * GBYTE) / 4; x++)
            {
                MemReadU32((uint32_t)&addr[x]);
            }
        }
    }
    else if (mode == 3)
    {
        while (1)
        {
            for (x = 0; x < (1 * GBYTE) / 4; x++)
            {
                MemWriteU32((uint32_t)&addr[x], MemTestPattn[y]);
                pattern = MemReadU32((uint32_t)&addr[x]);
                y++;
                if (y == (sizeof(MemTestPattn) / 4))
                    y = 0;
            }
        }
    }
}

#if (_PLP_ != PLP_NONE)
//-----------------------------------------------------------------------------
/**
    @brief  PLP Mon Cmd\n

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdHost_PLP(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    TimerTick_t tick;
    Error_t error = cEcNoError;
    uint32_t retryCount = 3;

    MsgMon_t msg;

    if (argv[0] == 0xD) // excemtion dump
    {
        tick = HalTimer_ReadGlobalTimerTick();
        Host_HandlePlpExceptionDump();
        D_PRINTF("Duration|%d.%d\n", HalTimer_GetElapsedTimeUsec(tick));
        error = HalSflash_EraseSector(deviceId, SFH_PLPEXD_BYTE, SFH_PLPEXD_COUNT, retryCount, pSfDevices);
        D_PRINTF("Erase SPI: %x\n", error);
        return;
    }
    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcExtraPlp, 0, 0);

    msg.param[0]  = argv[0];
    msg.param[1]  = argv[1];
    msg.param[2]  = argv[2];
    msg.param[3]  = argv[3];
    msg.param[4]  = argv[4];

    HostProtocol_SendIpcMonMsg(CPU_FUNC_EXTRA_MAIN, (void*)&msg, sizeof(msg));
}
#endif

#if SUPPORT_POWER_DOWN
void MonCmdHost_PowerDown(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
#if AUTO_IDLE_POWER_DOWN
    if (!smIdlePwrDnDisable)
        PowerDown_FunctionDisable();
    else
        PowerDown_FunctionEnable();
#else
	smIdlePwrDnRdy[CPU_FUNC_EXTRA_MAIN] = true;
#endif
}
#endif

void MonCmdHost_ehsm(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint8_t  InputBin;
    Error_t  error;
    InputBin = argv[0];

    if (InputBin == 0)
    {
        D_PRINTF("[Run] Dump revocation status|%X\n", rBiu.keyRevokeStatus.all);
        D_PRINTF("Secure boot state check|%1X\n", rBiu.deviceLcsAndDebugPortAccessStatus.all & 0xF);
        // D_PRINTF("[Run] Debug_DumpMemU8 RSA_KEY_Zero\n");
        // Debug_DumpMemU8((uint32_t)&RSA_KEY_Zero, sizeof(RSA_KEY_Zero));

        // D_PRINTF("[Run] Debug_DumpMemU8 RSA_KEY_One\n");
        // Debug_DumpMemU8((uint32_t)&RSA_KEY_One, sizeof(RSA_KEY_One));

        // D_PRINTF("[Run] Debug_DumpMemU8 RSA_KEY_Two\n");
        // Debug_DumpMemU8((uint32_t)&RSA_KEY_Two, sizeof(RSA_KEY_Two));

        // D_PRINTF("[Run] Debug_DumpMemU8 RSA_KEY_Three\n");
        // Debug_DumpMemU8((uint32_t)&RSA_KEY_Three, sizeof(RSA_KEY_Three));
    }
    else if (InputBin == 1)
    {
        // set life cycle status to provisioned
        D_PRINTF("[Run] HalEhsm_LcsAdvance\n");
        error =  Ehsm_LcsAdvance(cLifeCycleStateProvisioned);
        D_PRINTF("[debug]error:%d\n",error);
    }
    else if (InputBin == 2)
    {
        //  HalEhsm_SecureBootProvision
        D_PRINTF("[Run] HalEhsm_SecureBootProvision\n");
        error = Ehsm_SecureBootProvision(cSecureBoot, cPkcsPssSha256_3K, 64, &RSA_KEY_Zero, &RSA_KEY_One, &RSA_KEY_Two, &RSA_KEY_Three);
        D_PRINTF("[debug]error:%d\n",error);
    }
    // else if (InputBin == 3)
    // {
        // D_PRINTF("[VUC] Burning not supporting field: encrypted_boot_lock, easured_boot_lock, and rkek_lock...\n");
        // error =  Ehsm_EncryptedBootProvision(cNonEncryptedBoot, cAesGcm256, 0, NULL, NULL, NULL, NULL);
        // D_PRINTF("[debug]Encrypted error:%d\n",error);
        // error =  Ehsm_MeasuredBootProvision(cNonMeasuredBoot, cSp80090Drbg, NULL);
        // D_PRINTF("[debug]Measured error:%d\n",error);
        // error =  Ehsm_RkekProvision(cSp80090Drbg, NULL);
        // D_PRINTF("[debug]Rkek error:%d\n",error);
        // D_PRINTF("[VUC] Life cycle advanced: DEPLOY\n");
        // error =  Ehsm_LcsAdvance(cLifeCycleStateDeployed);
        // D_PRINTF("[debug]error:%d\n",error);

    //     D_PRINTF("[Run] Debug_DumpMemU8 AES_KEY_Zero\n");
    //     Debug_DumpMemU8((uint32_t)&AES_KEY_Zero, sizeof(AES_KEY_Zero));

    //     D_PRINTF("[Run] Debug_DumpMemU8 AES_KEY_One\n");
    //     Debug_DumpMemU8((uint32_t)&AES_KEY_One, sizeof(AES_KEY_One));

    //     D_PRINTF("[Run] Debug_DumpMemU8 AES_KEY_Two\n");
    //     Debug_DumpMemU8((uint32_t)&AES_KEY_Two, sizeof(AES_KEY_Two));

    //     D_PRINTF("[Run] Debug_DumpMemU8 AES_KEY_Three\n");
    //     Debug_DumpMemU8((uint32_t)&AES_KEY_Three, sizeof(AES_KEY_Three));
    // }
    // else if (InputBin == 4)
    // {
    //     //  HalEhsm_EncryptedBootProvision
    //     D_PRINTF("[Run] HalEhsm_EncryptedBootProvision\n");
    //     error = HalEhsm_EncryptedBootProvision(cEncryptedBoot, cAesGcm256, 256, &AES_KEY_Zero, &AES_KEY_One, &AES_KEY_Two, &AES_KEY_Three);
    //     D_PRINTF("[debug]error:%d\n",error);
    // }
}

//-----------------------------------------------------------------------------
/**
    Engine Monitor command handler - Kill Device Property

    KDP

    @param[in]  pCmdStr     command line string

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdHost_KillDeviceProperty(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    D_PRINTF("[HMOD] Kill Device Property\n");
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Error_t error = cEcNoError;
    error = HalSflash_EraseSector(deviceId, SFH_ADDR(DEVICEPROPERTY), SFH_SECTOR_CNT(DEVICEPROPERTY) + SFH_SECTOR_CNT(DEVICEPROPERTYBACKUP), 3, pSfDevices);

    D_PRINTF("rv: %x\n", error);
}

void MonCmdHost_UartSwitch(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    Error_t error;
    uint8_t cpuID;
    uint32_t opCodeArray[10] = 
    {
        cIpcOpcHostUartSwitch,
        cIpcOpcDataUartSwitch,
        cIpcOpcBufferUartSwitch,
        cIpcOpcDataUartSwitch,
        cIpcOpcMediaUartSwitch,
        cIpcOpcMediaUartSwitch,
        cIpcOpCLutUartSwitch,
        cIpcOpcMediaUartSwitch,
        cIpcOpcAdminUartSwitch,
        cIpcOpcExtraUartSwitch
    };
    MEM_CLR((void*)&msg, sizeof(msg));

    if ((argv[0] != UART_SWITCH_PASSWORD) || (argv[1] > ENABLE) || (argv[2] > CPU_FUNC_EXTRA_MAIN) || (argc < 2))
    {
        D_PRINTF("Wrong Password or Illegal Input.");
        return;
    }

    if (argc < 3)
    {
        D_PRINTF("Uart Open/Close command | %d\n", argv[1]);
        // HOST
        Debug_BufferOutCtrl(argv[1]);
        uartEN = argv[1];
        // Other Cores
        msg.param[0] = argv[1];
        for (cpuID = 1; cpuID < 10; cpuID++)
        {
            MSG_SET_HEADER(msg, 0, opCodeArray[cpuID], 0, 0);
            HostProtocol_SendIpcMonMsg(cpuID, (void*)&msg, sizeof(msg));
        }
    }
    else
    {
        D_PRINTF("Uart Open/Close command | %d | CPU : %d\n", argv[1], argv[2]);
        if (argv[2] == CPU_FUNC_HOST_MAIN)
        {
            Debug_BufferOutCtrl(argv[1]);
            uartEN = argv[1];
        }
        else
        {
            MSG_SET_HEADER(msg, 0, opCodeArray[argv[2]], 0, 0);
            msg.param[0] = argv[1];
            HostProtocol_SendIpcMonMsg(argv[2], (void*)&msg, sizeof(msg));
        }
    }
    return;
}

#if (UNC_TABLE_ENABLE)
void MonCmdHost_DumpUncInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    switch(argv[0])
    {
        case  UNCT_NDTP_WUNC:
        case  UNCT_NDTP_HOST:
        case  UNCT_NDTP_RMW:
        case  UNCT_NDTP_GC:
            UNCT_Dump(UNCT_NDTP_WUNC);
        break;

        default:
            D_PRINTF("Unsupport WUNC Type:%d\n", argv[0]);
        break;
    }
}
#endif

#if (SUPPORT_NVMEQRWT_WORKAROUND)
void MonCmdHost_DumpIenBmpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint8_t group = 0;
    uint8_t sqId  = 0;

    D_PRINTF("SQ TO CQ MAP\n\n");

    for(sqId = 0; sqId < NUMBER_OF_FW_IO_QUEUE; sqId++)
    {
        if(gSq2CqMap[sqId] != INVALID_CQ_ID)
        {
            D_PRINTF("Sq %d map to Cq:%x\n", sqId, gSq2CqMap[sqId]);
        }
    }

    D_PRINTF("\n\nIEN BMP\n\n");

    for (group = 0; group < CQ_BMP_GROUP_CNT; group++)
    {
        D_PRINTF("Group %d Bmp:%x\n",group, gCqIenBmp[group]);
    }
}
#endif