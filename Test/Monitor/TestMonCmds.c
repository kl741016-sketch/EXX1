//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2018 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file TestMonComds.c
//! @brief Source of Test monitor command
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_IDS

#if (SAFE_MODE_ON_ASSERTION == FEATURE_SUPPORTED)
#include "AssertionInfo.h"
#endif

#include "SharePkg.h"

#include "HalCpu.h"
#include "HalClock.h"
#include "HalTimer.h"
#include "HalDram.h"

#include "HldDmac.h"
#include "MemTest.h"
#include "Monitor.h"
#include "MemoryStaticAlloc.h"
#include "TestHelperUsageStrings.h"

#if (USE_MPU == ENABLE)
#include "HalCpuCache.h"
#include "TestMpu.h"
#include "Mpu.h"
#endif

#if (PAE_FEATURE == FEATURE_SUPPORTED)
#include "HalPae.h"
#include "MessageTypes.h"
#endif

#include "HalIpcc.h"
#include "DmacQueue.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
static void CmdSpinLockTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
static void CompleteSpinlockTest(uint32_t cpu);

static void CmdPingTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);

static void CmdDmaMemSet(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
static void CmdDmaMemCopy(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
static void CmdDmaMemCmp(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);

static void CmdMemBench(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
static void CmdMemTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);

#if (USE_MPU == ENABLE)
static void CmdMemCacheTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
static void CmdMpuSettingTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
#endif
static void CmdMemCoherencyTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
static void CmdMemDfcTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);

#if (PAE_FEATURE == FEATURE_SUPPORTED)
static void CmdPaeIndexModeTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
static void CmdPaePageModeTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
static void CmdPaeEnablePageMode(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
static void CmdPaePageModeRead(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
static void CmdPaePageModeWrite(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
#endif

static void CmdIpcTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
static void CmdDmacSearchTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
DATA_SECTION_SHARED_FAST_UI volatile uint32_t                smSpinLockTest;     ///< variable to test spin lock

const MonCmdTbl_t monTestCmdList[] =
{
//======================================================================================================================
//   cmd string,  help string,                  usage string,                    min-argc, auto-dec, exe_time, handeler
//======================================================================================================================
    // RTOS related tests and functions
    { "SPIN",     strHelperCmdSpinLockTest,     strUsageCmdSpinLockTest,         1,        ON,       ON,       CmdSpinLockTest     },
    { "PING",     strHelperCmdPingTest,         strUsageCmdPingTest,             1,        ON,       ON,       CmdPingTest         },

    // DMAC test monitor commands
    { "DMASET",   strHelperCmdDmaMemSet,        strUsageCmdDmaMemSet,            3,        ON,       ON,       CmdDmaMemSet        },
    { "DMACPY",   strHelperCmdDmaMemCopy,       strUsageCmdDmaMemCopy,           3,        ON,       ON,       CmdDmaMemCopy       },
    { "DMACMP",   strHelperCmdDmaMemCmp,        strUsageCmdDmaMemCmp,            3,        ON,       ON,       CmdDmaMemCmp        },

    // DDR Memory test
    { "MEMBENCH", strHelperCmdMemBench,         strUsageCmdMemBench,             0,        ON,       ON,       CmdMemBench         },
    { "MEMTEST",  strHelperCmdMemTest,          strUsageCmdMemTest,              2,        ON,       ON,       CmdMemTest          },

#if (USE_MPU == ENABLE)
    { "MEMCACHETEST", strHelperCmdMemCacheTest, strUsageCmdMemCacheTest,         1,        ON,       ON,       CmdMemCacheTest     },
    { "MPUSETTEST",   strHelperCmdMpuSetTest,   strUsageCmdMpuSetTest,           0,        ON,       ON,       CmdMpuSettingTest   },
#endif
    { "MEMCT",        strHelperCmdMemCoherencyTest, strUsageCmdMemCoherencyTest, 1,        ON,       ON,       CmdMemCoherencyTest },

#if (DDR_DFC_FEATURE == FEATURE_SUPPORTED)
    { "MEMDFC",       strHelperCmdMemDfcTest,    strUsageCmdMemDfcTest,          1,        ON,       ON,       CmdMemDfcTest },
#endif

    // PAE feature test
#if (PAE_FEATURE == FEATURE_SUPPORTED)
    { "PAEINDEXTEST",   strHelperCmdPaeIndexTest, strUsageCmdPaeIndexTest,       4,        ON,       OFF,    CmdPaeIndexModeTest   },
    { "PAEPAGETEST",    strHelperCmdPaePageTest,  strUsageCmdPaePageTest,        3,        ON,       OFF,    CmdPaePageModeTest    },
    { "PAEPAGEMODE",    strHelperCmdPaePageMode,  strUsageCmdPaePageMode,        3,        ON,       OFF,    CmdPaeEnablePageMode  },
    { "PAEPAGEREAD",    strHelperCmdPaePageRead,  strUsageCmdPaePageRead,        4,        ON,       OFF,    CmdPaePageModeRead    },
    { "PAEPAGEWRITE",   strHelperCmdPaePageWrite, strUsageCmdPaePageWrite,       4,        ON,       OFF,    CmdPaePageModeWrite   },
#endif

    // IPC test monitr command
    { "IPCTEST",       strHelperCmdIpcTest,        strUsageCmdIpcTest,           2,        ON,       OFF,      CmdIpcTest          },

    { "DMACSEARCH",    strHelperCmdDmacSearchTest, strUsageCmdDmacSearchTest,    7,        ON,       OFF,      CmdDmacSearchTest   },

    // The last line (DON'T CHANGE BELOW).
    { "",          "",                          "",                              0,        OFF,      OFF,       NULL               }    // EOT
};

#if (_HOST_ != HOST_NONE)
extern const MonCmdTbl_t monHostCmdList[];
#endif
#if (_MEDIA_ == MEDIA_NAND)
extern const MonCmdTbl_t monTestMediaCmdList[];
#if (_FTL_ != FTL_NONE)
extern const MonCmdTbl_t monTestFtlCmdList[];
#endif
#if (NAND_CHAR == FEATURE_SUPPORTED)
extern const MonCmdTbl_t monTestNandCharCmdList[];
#endif
#if (MEDIA_READ_RETRY == FEATURE_SUPPORTED)
extern const MonCmdTbl_t monTestReadRetryCmdList[];
#endif
#endif
#if (PM_IDLE_STATE_POWER_DOWN == FEATURE_SUPPORTED)
extern const MonCmdTbl_t monTestPmCmdList[];
#endif

static struct spinlock
{
    bool      cpuTestFinished[SOC_NUM_OF_CPU];
    uint32_t* pSmVar;
    uint32_t  expectedValue;
} spinlock;

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    One time Initialization of Test monitor commands.\n
     - Register test monitor commands.
     - Alloc temporary buffer for NAND access.

    @return error code
**/
//-----------------------------------------------------------------------------
Error_t TestMon_OneTimeInit(void)
{
    Monitor_RegisterCmdList(monTestCmdList);     // bind test commands for common

#if (_HOST_ != HOST_NONE)
    Monitor_RegisterCmdList(monHostCmdList);
#endif
#if (_MEDIA_ == MEDIA_NAND)
    Monitor_RegisterCmdList(monTestMediaCmdList);
#if (_FTL_ != FTL_NONE)
    Monitor_RegisterCmdList(monTestFtlCmdList);
#endif
#if (NAND_CHAR == FEATURE_SUPPORTED)
    Monitor_RegisterCmdList(monTestNandCharCmdList);
#endif
#if (MEDIA_READ_RETRY == FEATURE_SUPPORTED)
    Monitor_RegisterCmdList(monTestReadRetryCmdList);
#endif
#endif
#if (PM_IDLE_STATE_POWER_DOWN == FEATURE_SUPPORTED)
    Monitor_RegisterCmdList(monTestPmCmdList);
#endif

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Test Monitor command handler - Two CPUs mutual exclusion Spin lock test.
        1. clear shared variable.
        2. Increase shared variable N time by two CPU concurrently.
        3. The shared variable shall be 2N if spinlock works, else less than.

    SPIN lock_id [count=1000000] [shared_mem_address=smSpinLockTest]\n

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        argument count
    @param[in]  argv        argument values list pointer
                            argv[0] : lock_id
                            argv[1] : count
                            argv[2] : shared_mem_address

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdSpinLockTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    uint32_t spinLockId = (uint32_t)argv[0];
    uint32_t loopCount = (argc > 1) ? argv[1] : (1000 * 1000);
    spinlock.pSmVar = (argc > 2) ? (uint32_t*)argv[2] : (uint32_t*)&smSpinLockTest;

    *spinlock.pSmVar = 0;
    spinlock.expectedValue = loopCount * SOC_NUM_OF_CPU;

    Debug_Log(cLogMonitor, cLogInfo, ("Spinlock test - ID%1X %X %d\n", spinLockId, spinlock.pSmVar, loopCount));

    MEM_SET(&spinlock.cpuTestFinished[0], false, SOC_NUM_OF_CPU);

    while (loopCount--)
    {
        HalCpu_SpinLock((uint32_t)(int)spinLockId);
        *spinlock.pSmVar = *spinlock.pSmVar + 1;
        HalCpu_SpinUnlock((uint32_t)(int)spinLockId);
    }

    Debug_Log(cLogMonitor, cLogInfo, ("Cluster%1X=%d\n", HalCpu_GetClusterId(), *spinlock.pSmVar));

    CompleteSpinlockTest(_CLUSTER_);
}

/**
 * Complete the spinlock test
 *
 * @param[in]   cpu   CPU that finished
 */
void CompleteSpinlockTest(uint32_t cpu)
{
    spinlock.cpuTestFinished[cpu] = true;

    uint32_t complete = TRUE;
    uint32_t idx;

    for (idx = 0; idx < GetNumberOfArrayElements(spinlock.cpuTestFinished); idx++)
    {
        complete = (complete && spinlock.cpuTestFinished[idx]);
    }

    if (complete == TRUE)
    {
        if (*spinlock.pSmVar != spinlock.expectedValue)
        {
            Debug_Log(cLogMonitor, cLogInfo, ("SPINLOCKTEST FAILED - Shall be %d\n", spinlock.expectedValue));
        }
        else
        {
            Debug_Log(cLogMonitor, cLogInfo, ("SPINLOCKTEST PASSED\n"));
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Sping Monitor command handler - Measure message turn around time.

    PING [count=1000000]

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        argument count
    @param[in]  argv        argument values list pointer
                            argv[0] : test count

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdPingTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    //TODO:
}

//-----------------------------------------------------------------------------
/**
    Test Monitor command handler - Set memories to a specified byte data by DMA

    DMASET address data count\n

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : address
                            argv[1] : data
                            argv[2] : byte count to fill

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdDmaMemSet(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    HalDmac_FillPattern(argv[0], argv[1], argv[2]);
}

//-----------------------------------------------------------------------------
/**
    Test Monitor command handler - Copies bytes between memories by DMA\n

    DMACPY destAddr srcAddr count\n

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : destination address
                            argv[1] : source address
                            argv[2] : byte count to copy

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdDmaMemCopy(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    HalDmac_Copy(argv[0], argv[1], argv[2]);
}

//-----------------------------------------------------------------------------
/**
    Test Monitor command handler - Compare bytes between memories by DMA\n

    DMACMP address1 address2 count\n

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : destination address
                            argv[1] : source address
                            argv[2] : byte count to compare

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdDmaMemCmp(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    HalDmac_Compare(argv[0], argv[1], argv[2]);
}

//-----------------------------------------------------------------------------
/**
    Test Monitor command handler - Copies bytes between memories by DMA\n

    DMACNT destAddr count value\n

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : source address
                            argv[1] : byte count to copy
                            argv[2] : value 0 or 1

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdDmaCount01(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    uint32_t count;
    Error_t error = HalDmac_CountZerosOrOnes(argv[0], argv[1], (uint8_t)argv[2], &count);
    if (error == cEcNoError)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("Count %d: result:%d(decimal)\n", argv[2], count));
    }
}

//-----------------------------------------------------------------------------
/**
    Test Monitor command handler - Copies bytes between memories by DMA\n

    DMACPYFNC destAddr srcAddr1 srcAddr2 count func_sel\n

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : destination address
                            argv[1] : source address 1
                            argv[2] : source address 2
                            argv[3] : byte count to copy
                            argv[4] : function select. 0=XOR, 1=OR, 2=AND, 3=Compare, 4=DMA, others=reserved

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdDmaMemCopyFnc(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    HalDmac_ExecuteFunction((DmacFunction_t)argv[4], argv[0], argv[1], argv[2], argv[3]);
}

//-----------------------------------------------------------------------------
/**
    Test Monitor command handler - Memory access benchmark test\n

    MEMBENCH\n

    @param[in]  pCmdStr     command line string
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdMemBench(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    extern void TestMemoryAccessSpeed(void);

    TestMemoryAccessSpeed();
}

//-----------------------------------------------------------------------------
/**
    Test Monitor command handler - Memory test by CPU0\n
     - This will destory data in tested memory region.\n

    MEMTEST start_address size [loop_count=1] [start_pattern=0x55AAAA55] [method=0]\n

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : start_address
                            argv[1] : test size of memory in byte count
                            argv[2] : loop count
                            argv[3] : 32bit test pattern
                            argv[4] : method 0=Random pattern, 1=MarchX, 2=fixed pattern

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdMemTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    uint32_t index;
    uint32_t pattern;
    uint32_t loopCount;
    uint32_t (*memTestFptr)(uint32_t* pMem, uint32_t testSize, uint32_t seed, MemTestResult_t errLog[], uint32_t maxLog);

    loopCount = (argc > 2) ? argv[2] : 1;
    pattern   = (argc > 3) ? argv[3] : 0x55AAAA55;

    switch (argv[4]) // Select test function
    {
        case 1:
            memTestFptr = MemTestMarchU32;
            break;
        case 2:
            memTestFptr = MemTestWrRdU32;
            break;
        case 3:
            memTestFptr = MemTestAddrU32;
            break;
        default:
            memTestFptr = MemTestRandU32;
            break;
    }

    for (index = 0; index < loopCount; index++)
    {
        memTestFptr((uint32_t *)argv[0], argv[1], pattern, NULL, 128);
        pattern = ((uint32_t)RANDOM((int)U16_MAX) << 16) | (uint32_t)RANDOM((int)U16_MAX);
    }
}

#if (USE_MPU == ENABLE)
//-----------------------------------------------------------------------------
/**
    Test Monitor command handler - Memory cache test by CPU0\n
    This will destory data in tested memory region.\n

    MEMTEST start_address size [loop_count=1] [start_pattern=0x55AAAA55] [method=0]\n

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : start_address

    @return   error code
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_FAST void CmdMemCacheTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    const uint32_t cLoopCount = 100000;
    volatile uint32_t* const pStartAddress = (uint32_t*)argv[0];

    Debug_Log(cLogCore, cLogInfo, ("\n\n"));
    Debug_Log(cLogCore, cLogInfo, ("One Word Test Mode:"));
    Mpu_TestReadCache(pStartAddress, cLoopCount, cOneWord);

    Debug_Log(cLogCore, cLogInfo, ("\n\n"));
    Mpu_TestWriteCache(pStartAddress, cLoopCount, cOneWord);

    Debug_Log(cLogCore, cLogInfo, ("\n\n"));
    Mpu_TestWriteAllocateCache(pStartAddress, cLoopCount, cOneWord);

    Debug_Log(cLogCore, cLogInfo, ("\n\n"));
    Debug_Log(cLogCore, cLogInfo, ("One cOneWordPerCacheline Test Mode:"));
    Mpu_TestReadCache(pStartAddress, cLoopCount, cOneWordPerCacheline);

    Debug_Log(cLogCore, cLogInfo, ("\n\n"));
    Mpu_TestWriteCache(pStartAddress, cLoopCount, cOneWordPerCacheline);

    Debug_Log(cLogCore, cLogInfo, ("\n\n"));
    Mpu_TestWriteAllocateCache(pStartAddress, cLoopCount, cOneWordPerCacheline);

    Debug_Log(cLogCore, cLogInfo, ("\n\n"));
    Debug_Log(cLogCore, cLogInfo, ("One cSequentialMultipleCachelines Test Mode:"));
    Mpu_TestReadCache(pStartAddress, cLoopCount, cSequentialMultipleCachelines);

    Debug_Log(cLogCore, cLogInfo, ("\n\n"));
    Mpu_TestWriteCache(pStartAddress, cLoopCount, cSequentialMultipleCachelines);

    Debug_Log(cLogCore, cLogInfo, ("\n\n"));
    Mpu_TestWriteAllocateCache(pStartAddress, cLoopCount, cSequentialMultipleCachelines);

    Mpu_TestTcmExecutionSpeed(cLoopCount);
    Mpu_TestDramExecutionSpeed(cLoopCount);

    HalMpu_PrintSettings();
}

void CmdMpuSettingTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    MpuSetting_t* regionSettings;
    uint32_t baseAddress;
    MpuMemoryRegionSizeAndEnable_t ddrSizeAndEnable;
    MpuRegionAccessControl_t ddrAccessControl =
    {
        .shared = 1,
        .accessPermission = cMpuAccessReadOnly,
        .executeNever = 0,
        .typeExtension = 1,
        .c = 0,
        .b = 0
    };

    regionSettings = (MpuSetting_t*)Mpu_GetRegionSettings(5);
    baseAddress = regionSettings->baseAddress;
    ddrSizeAndEnable = regionSettings->regionSizeAndEnable;

    Debug_Log(cLogCore, cLogInfo, ("DDR access property is full accsee!\n"));
    Debug_Log(cLogCore, cLogInfo, ("One Word Test Mode:\n"));
    Mpu_TestWriteCache((uint32_t*)0x80000000, 1000, cOneWord);

    Debug_Log(cLogCore, cLogInfo, ("The test caused the system to crash, indicating that changes to mpu settings was successful!!!\n"));
    Debug_Log(cLogCore, cLogInfo, ("DDR access property is read only accsee\n"));
    Debug_Log(cLogCore, cLogInfo, ("One Word Test Mode:\n"));
    HalTimer_DelayMsec(5000);

    HalMpu_EnableMpu(false);
    HalMpu_SetupRegion(5, baseAddress, ddrSizeAndEnable, ddrAccessControl);
    HalMpu_EnableMpu(true);
    Mpu_TestWriteCache((uint32_t*)0x80000000, 1000, cOneWord);

}
#endif

//-----------------------------------------------------------------------------
/**
    Test Monitor command handler - Multi-core memory coherency test

    MEMTEST [address=DIRECT_DRAM_ADDR+0x12000] [write_value=0x55AA21092] [loop_count=10000]

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : memory address to test
                            argv[1] : written value
                            argv[2] : loop count

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdMemCoherencyTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    uint32_t oldValue;
    uint32_t newValue;

    uint32_t address    = (argc > 0) ? argv[0] : SLOW_MEM_START_ADDR + 0x12000;
    uint32_t writeValue = (argc > 1) ? argv[1] : 0x5AA52102;
    uint32_t loopCount  = (argc > 2) ? argv[2] : 10000;

    REG_U32(address) = writeValue;

    Debug_Log(cLogMedia, cLogInfo, ("MemoryCoherencyTest started on 2 cpus\n"));

    oldValue = REG_U32(address);

    while (loopCount--)
    {
        newValue = REG_U32(address);
        if (newValue != oldValue || newValue != writeValue)
        {
            Debug_Log(cLogMonitor, cLogInfo, ("CLUSTER%1X ADDR:%X WRITE=%X OLD=%X NEW=%X\n", HalCpu_GetClusterId(), address, writeValue, oldValue, newValue));
        }

        oldValue = newValue;
    }

    Debug_Log(cLogMedia, cLogInfo, ("MemoryCoherencyTest finished on Cluster%1X\n", HalCpu_GetClusterId()));
}

#if (DDR_DFC_FEATURE == FEATURE_SUPPORTED)
//-----------------------------------------------------------------------------
/**
    Test Monitor command handler - DDR DFC test

    MEMDFC [FREQ = 855]

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : The target clock of DDR

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdMemDfcTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    uint32_t oldFreq;
    uint32_t newFreq;

    oldFreq = HalClock_GetFrequency(cClockTbgA);
    newFreq = argv[0];

    Debug_Log(cLogMedia, cLogInfo, ("DDR dynamical frequency change test [%d] --> [%d].\n", oldFreq, newFreq));

    HalDram_DfcHandle((DramTbgAFreq_t) newFreq);

    HalDram_PrintInfo();
}
#endif

#if (PAE_FEATURE == FEATURE_SUPPORTED)
//-----------------------------------------------------------------------------
/**
    PAE Page mode test

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        argument count
    @param[in]  argv        argument values list pointer
                            argv[0] : Test CPU
                            argv[1] : Page Number
                            argv[2] : Test length

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdPaePageModeTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    /// ready to run all other CPUs
#if (_MEDIA_ != MEDIA_NONE)
    if ((ClusterId_t)argv[0] != cCluster0)
    {
        Msg_t msg;

        MEM_CLR(&msg, sizeof(msg));
        MSG_SET_TEST_HEADER(msg, cSfnPaePageTest);
        msg.param[0] = argv[1];
        msg.param[1] = argv[2];

        if ((ClusterId_t)argv[0] == cCluster1)
        {
            Ipc_SendWaitMsg(cSyncH2mSQ, (Msg_t *)&msg, cIpcNoTimeout);
        }
        else
        {
            Ipc_SendWaitMsg(cSyncH2fSQ, (Msg_t *)&msg, cIpcNoTimeout);
        }
        return;
    }
#endif

    HalPae_PageModeTest((PaePageId_t)argv[1], argv[2]);
}

//-----------------------------------------------------------------------------
/**
    PAE Index mode test

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        argument count
    @param[in]  argv        argument values list pointer
                            argv[0] : Test CPU
                            argv[1] : Test start ddr address
                            argv[2] : Test length
                            argv[3] : Word mode (=1) or Byte mode (=0)

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdPaeIndexModeTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    /// For validation address is 64KB boundary
    uint64_t addr = (uint64_t)argv[1] << 16;

#if (_MEDIA_ != MEDIA_NONE) // ready to run all other CPUs
    if ((ClusterId_t)argv[0] != cCluster0)
    {
        Msg_t msg;

        MEM_CLR(&msg, sizeof(msg));
        MSG_SET_TEST_HEADER(msg, cSfnPaeIndexTest);
        msg.param[0] = argv[1];
        msg.param[1] = argv[2];
        msg.param[2] = argv[3];

        if ((ClusterId_t)argv[0] == cCluster1)
        {
            Ipc_SendWaitMsg(cSyncH2mSQ, (Msg_t *)&msg, cIpcNoTimeout);
        }
        else
        {
            Ipc_SendWaitMsg(cSyncH2fSQ, (Msg_t *)&msg, cIpcNoTimeout);
        }
        return;
    }
#endif

    HalPae_IndexModeTest(addr, argv[2], (uint16_t)argv[3]);
}

//-----------------------------------------------------------------------------
/**
    Enable PAE Page mode

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        argument count
    @param[in]  argv        argument values list pointer
                            argv[0] : CPU number
                            argv[1] : Window Number
                            argv[2] : Page Number

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdPaeEnablePageMode(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    PaeWindowId_t pageWindow = (PaeWindowId_t)argv[1];
    PaePageId_t pagePage = (PaePageId_t)argv[2];

    if ((pageWindow >= cPaeWindowEnd) || (pagePage >= cPaePageEnd))
    {
        Debug_Log(cLogMonitor, cLogError, ("Invalid Pallameter. Page:%d, Window:%d\n", pagePage, pageWindow));
        return;
    }

    Debug_Log(cLogMonitor, cLogInfo, ("PAE Page Mode Enable for CPU%d\n", argv[0]));
    Debug_Log(cLogMonitor, cLogInfo, ("Allocate Page %d to Window 0x%X\n", pagePage, HalPae_GetWindowAxiAddress((ClusterId_t)argv[0], pageWindow)));
    HalPae_EnablePageMode((ClusterId_t)argv[0], pageWindow, pagePage);
}

//-----------------------------------------------------------------------------
/**
    PAE Page mode memory read

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        argument count
    @param[in]  argv        argument values list pointer
                            argv[0] : CPU number
                            argv[1] : Page Number
                            argv[2] : offset
                            argv[3] : count

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdPaePageModeRead(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    /// ready to run all other CPUs
#if (_MEDIA_ != MEDIA_NONE)
    if ((ClusterId_t)argv[0] != cCluster0)
    {
        Msg_t msg;

        MEM_CLR(&msg, sizeof(msg));
        MSG_SET_TEST_HEADER(msg, cSfnPaePageReadTest);
        msg.param[0] = argv[1];
        msg.param[1] = argv[2];
        msg.param[2] = argv[3];

        if ((ClusterId_t)argv[0] == cCluster1)
        {
            Ipc_SendWaitMsg(cSyncH2mSQ, (Msg_t *)&msg, cIpcNoTimeout);
        }
        else
        {
            Ipc_SendWaitMsg(cSyncH2fSQ, (Msg_t *)&msg, cIpcNoTimeout);
        }
        return;
    }
#endif
    HalPae_PageMemRead((PaePageId_t)argv[1], argv[2], argv[3]);
}

//-----------------------------------------------------------------------------
/**
    PAE Page mode memory write

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        argument count
    @param[in]  argv        argument values list pointer
                            argv[0] : CPU number
                            argv[1] : Page Number
                            argv[2] : offset
                            argv[3] : data pattern

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdPaePageModeWrite(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    /// ready to run all other CPUs
#if (_MEDIA_ != MEDIA_NONE)
    if ((ClusterId_t)argv[0] != cCluster0)
    {
        Msg_t msg;

        MEM_CLR(&msg, sizeof(msg));
        MSG_SET_TEST_HEADER(msg, cSfnPaePageWriteTest);
        msg.param[0] = argv[1];
        msg.param[1] = argv[2];
        msg.param[2] = argv[3];

        if ((ClusterId_t)argv[0] == cCluster1)
        {
            Ipc_SendWaitMsg(cSyncH2mSQ, (Msg_t *)&msg, cIpcNoTimeout);
        }
        else
        {
            Ipc_SendWaitMsg(cSyncH2fSQ, (Msg_t *)&msg, cIpcNoTimeout);
        }
        return;
    }
#endif

    HalPae_PageMemWrite((PaePageId_t)argv[1], argv[2], argv[3]);
}
#endif

//-----------------------------------------------------------------------------
/**
    Ipc command test.

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        argument count
    @param[in]  argv        argument values list pointer
                            argv[0] : source CPU id
                            argv[1] : target CPU id

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdIpcTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    if (((argv[1] != 0) && (argv[1] != 1) && (argv[1] != 2)) || (argv[0] == argv[1]))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Please enter it in the correct format!\n"));
        return;
    }

/// ready to run all other CPUs
#if (_MEDIA_ != MEDIA_NONE)
    if ((ClusterId_t)argv[0] != cCluster0)
    {
        Msg_t msg;

        MEM_CLR(&msg, sizeof(msg));
        MSG_SET_TEST_HEADER(msg, cSfnIpcTest);
        msg.param[0] = argv[1];

        if ((ClusterId_t)argv[0] == cCluster1)
        {
            Ipc_SendWaitMsg(cSyncH2mSQ, (Msg_t *)&msg, cIpcNoTimeout);
        }
        else if ((ClusterId_t)argv[0] == cCluster2)
        {
            Ipc_SendWaitMsg(cSyncH2fSQ, (Msg_t *)&msg, cIpcNoTimeout);
        }
        else
        {
            Debug_Log(cLogCommon, cLogInfo, ("Please enter it in the correct format!\n"));
        }
        return;
    }
#endif

    HalIpcc_WriteCmdTo((ClusterId_t)argv[1], (uint16_t)cIpcCmdTest, 0, 0);
}

//-----------------------------------------------------------------------------
/**
    Ipc command test.

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        argument count
    @param[in]  argv        argument values list pointer
                            argv[0] : source CPU id
                            argv[1] : the start address of the search command
                            argv[2] : the search data
                            argv[3] : search pattern mask
                            argv[4] : the range of search command--byte
                            argv[5] : pattern search width, when set, the pattern width is 32bits, not is 8bits
                            argv[6] : pattern search mode, 0h:input matches with search pattern, 1h:input mismatches with search pattern

    @return   error code
**/
//-----------------------------------------------------------------------------
void CmdDmacSearchTest(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    /// ready to run all other CPUs
#if (_MEDIA_ != MEDIA_NONE)
    if ((ClusterId_t)argv[0] != cCluster0)
    {
        Msg_t msg;

        MEM_CLR(&msg, sizeof(msg));
        MSG_SET_TEST_HEADER(msg, cSfnDmacSearchTest);
        msg.param[0] = argv[1];
        msg.param[1] = argv[2];
        msg.param[2] = argv[3];
        msg.param[3] = argv[4];
        msg.param[4] = argv[5];
        msg.param[5] = argv[6];

        if ((ClusterId_t)argv[0] == cCluster1)
        {
            Ipc_SendWaitMsg(cSyncH2mSQ, (Msg_t *)&msg, cIpcNoTimeout);
        }
        else
        {
            Ipc_SendWaitMsg(cSyncH2fSQ, (Msg_t *)&msg, cIpcNoTimeout);
        }
        return;
    }
#endif

    Dmac_SearchTest(argv[1], argv[2], argv[3], argv[4], argv[5], argv[6]);
}

//-----------------------------------------------------------------------------
//  Private function definitions
//-----------------------------------------------------------------------------
