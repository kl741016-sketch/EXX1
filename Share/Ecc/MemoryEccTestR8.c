//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

/***********************************************************************************
*
* @file MemoryEccTestR8.c
*
* The R8 Memory Ecc test commands source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "SysTypes.h"
#include "HalCpu.h"
#include "HalDram.h"
#include "MemoryMapR8.h"
#include "Debug.h"
#include "MemIo.h"
#include "MemoryEccR8.h"
#include "HalIrq.h"
#include "Dram.h"
#include "HalCpuIfR8.h"
#include "HalIds.h"
#include "MemoryEccTestR8.h"
#include "MemAlloc.h"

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
* Private Function Definitions                                                    *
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
#if 0
//-----------------------------------------------------------------------------
/**
    @brief  R8 ITCM ECC test.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void MemEcc_R8ItcmTest(uint32_t isTwoBitErrTest)
{
    HalCpu_CacheRamEnable(false, cInstructionCacheRam);
    HalCpu_CacheRamEnable(false, cDataCacheRam);
    HalCpu_InvalidateCache();

    static uint64_t* addr = NULL;
    if (addr == NULL)
    {
        addr = (uint64_t*)MEM_AllocItcm(8u,8u);
    }
    ASSERT(addr);
    Debug_Log(cLogMonitor, cLogInfo, ("R8 ITCM error injection addr 0x%08X\n", addr));
    uint64_t backupData = *addr;
    *addr = 0xCAFEBABEDEADBEEF;

    if (isTwoBitErrTest)
    {
        __asm volatile (
            "STMFD    sp!, {r0,r1,r3,r10} \n"
            "MOV     r0, %[addr]\n"
            "MOV     r10, r0 \n"
            "MOV     r1, r10 \n"             //Select TCM address
            "ORR     r1, r1, #1<<22 \n"      //use TCM
            "ORR     r1, r1, #1<<20 \n"      //select instruction side
            "BIC     r1, r1, #1<<0 \n"       //Select read operation
            "MCR p15, 0, r1, c15, c1, 0 \n"  //Write CTDOR with operation selected above

            "MRC p15, 0, r3, c15, c1, 1 \n"  //Read the CP15 debug TCM access data register
            "ORR     r3, r3, #1<<17 \n"      //We want to corrupt bit 17 in read word

            // Enable to test 2-bit error
            "ORR     r3, r3, #1<<20 \n"      //We want to corrupt bit 20 in read word

            "MCR p15, 0, r3, c15, c1, 1 \n"  //Copy corrupted data to CP15 register

            "ORR     r1, r1, #1<<0 \n"       //Write operation
            "MCR p15, 0, r1, c15, c1, 0 \n"  //Actual write of corrupted data and chunk to TCM
            "LDMFD    sp!, {r0,r1,r3,r10} \n"

            "DSB \n"
            : [addr] "=r" (addr)
        );
    }
    else
    {
        __asm volatile (
            "STMFD    sp!, {r0,r1,r3,r10} \n"
            "MOV     r0, %[addr]\n"
            "MOV     r10, r0 \n"
            "MOV     r1, r10 \n"             //Select TCM address
            "ORR     r1, r1, #1<<22 \n"      //use TCM
            "ORR     r1, r1, #1<<20 \n"      //select instruction side
            "BIC     r1, r1, #1<<0 \n"       //Select read operation
            "MCR p15, 0, r1, c15, c1, 0 \n"  //Write CTDOR with operation selected above

            "MRC p15, 0, r3, c15, c1, 1 \n"  //Read the CP15 debug TCM access data register
            "ORR     r3, r3, #1<<17 \n"      //We want to corrupt bit 17 in read word

            // Enable to test 2-bit error
            //"ORR     r3, r3, #1<<20 \n"      //We want to corrupt bit 20 in read word

            "MCR p15, 0, r3, c15, c1, 1 \n"  //Copy corrupted data to CP15 register

            "ORR     r1, r1, #1<<0 \n"       //Write operation
            "MCR p15, 0, r1, c15, c1, 0 \n"  //Actual write of corrupted data and chunk to TCM
            "LDMFD    sp!, {r0,r1,r3,r10} \n"

            "DSB \n"
            : [addr] "=r" (addr)
        );
    }

    HalCpuIntf_ClrEccErrorInfo(cInstructionTcm);
    Debug_Log(cLogMonitor, cLogInfo, ("R8 ITCM corrected data 0x%08X\n", *((uint32_t*)addr)));

    *addr = backupData;
    return;

}

//-----------------------------------------------------------------------------
/**
    @brief  R8 DTCM ECC test.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void MemEcc_R8DtcmTest(uint32_t isTwoBitErrTest)
{
    HalCpu_CacheRamEnable(false, cInstructionCacheRam);
    HalCpu_CacheRamEnable(false, cDataCacheRam);
    HalCpu_InvalidateCache();

    static uint32_t* daddr = NULL;
    if (daddr == NULL)
    {
        daddr = (uint32_t*)MEM_AllocDtcm(4u,4u);
    }
    ASSERT(daddr);
    Debug_Log(cLogMonitor, cLogInfo, ("R8 DTCM error injection addr 0x%x\n", daddr));
    uint32_t backupData = *daddr;
    *daddr = 0xDEADBEEF;

    if (isTwoBitErrTest)
    {
        __asm volatile(
             "STMFD   sp!, {r0,r1,r3,r10} \n"
             "MOV     r0, %[daddr] \n"
             "MOV     r10, r0 \n"
             "MOV     r1, r10 \n"             //Select TCM address
             "ORR     r1, r1, #1<<22 \n"      //use TCM
             "BIC     r1, r1, #1<<20 \n"      //select data side
             "BIC     r1, r1, #1<<0  \n"      //Select read operation
             "MCR p15, 0, r1, c15, c1, 0 \n"  //Write CTDOR with operation selected above

             "MRC p15, 0, r3, c15, c1, 1 \n"  //Read the CP15 debug TCM access data register
             "ORR     r3, r3, #1<<17 \n"      //We want to corrupt bit 17 in read word

             // Enable to test 2-bit error
             "ORR     r3, r3, #1<<20 \n"      //We want to corrupt bit 20 in read word

             "MCR p15, 0, r3, c15, c1, 1 \n"  //Copy corrupted data to CP15 register

             "ORR      r1, r1, #1<<0 \n"      //Write operation
             "MCR p15, 0, r1, c15, c1, 0 \n"  //Actual write of corrupted data and chunk to TCM
             "LDMFD    sp!, {r0,r1,r3,r10} \n"

             "DSB \n"
             : [daddr] "=r" (daddr)
        );
    }
    else
    {
        __asm volatile(
             "STMFD   sp!, {r0,r1,r3,r10} \n"
             "MOV     r0, %[daddr] \n"
             "MOV     r10, r0 \n"
             "MOV     r1, r10 \n"             //Select TCM address
             "ORR     r1, r1, #1<<22 \n"      //use TCM
             "BIC     r1, r1, #1<<20 \n"      //select data side
             "BIC     r1, r1, #1<<0  \n"      //Select read operation
             "MCR p15, 0, r1, c15, c1, 0 \n"  //Write CTDOR with operation selected above

             "MRC p15, 0, r3, c15, c1, 1 \n"  //Read the CP15 debug TCM access data register
             "ORR     r3, r3, #1<<17 \n"      //We want to corrupt bit 17 in read word

             // Enable to test 2-bit error
             //"ORR     r3, r3, #1<<20 \n"      //We want to corrupt bit 20 in read word

             "MCR p15, 0, r3, c15, c1, 1 \n"  //Copy corrupted data to CP15 register

             "ORR      r1, r1, #1<<0 \n"      //Write operation
             "MCR p15, 0, r1, c15, c1, 0 \n"  //Actual write of corrupted data and chunk to TCM
             "LDMFD    sp!, {r0,r1,r3,r10} \n"

             "DSB \n"
             : [daddr] "=r" (daddr)
        );
    }

    HalCpuIntf_ClrEccErrorInfo(cDataTcm);
    Debug_Log(cLogMonitor, cLogInfo, ("R8 DTCM corrected data 0x%x\n", *daddr));

    *daddr = backupData;
    return;

}

void MemEcc_InjectSramEccTest(uint32_t para1)
{
    Debug_Log(cLogMonitor, cLogInfo, ("SRAM inject %d\n", para1));

    HalDram_InjectSramEccError(para1);
}

//-----------------------------------------------------------------------------
/**
    @brief  IDS ECC test.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void MemEcc_IdsTest(void)
{
#if 1
    {
        HalIds_EnableBlockMemoryEcc(0x3FFFF, false);

        HalIds_ZeroizeBlockMemories(2u, 15u);
        while (HalIds_IsZeroizeDone() == false);

        HalIds_EnableBlockMemoryEcc(0x3FFFF, true);
    }

#else
    HalIds_EnableBlockMemoryEcc(0x3FFFFu, false);

    HalIds_ZeroizeBlockMemories(14u, 1u);
    while (HalIds_IsZeroizeDone() == false);
    HalIds_EnableBlockMemoryEcc(0x4000u, true);
#endif

    HalCpu_CacheRamEnable(FALSE, cDataCacheRam);
    Debug_Log(cLogMonitor, cLogInfo, ("Enable IDS ECC done, 0x%x, status: 0x%x\n", HalIds_GetEccEnableBitmap(), HalIds_GetIntrStatus()));

    uint32_t temp;
    uint32_t i;
    uint32_t status;
    for (i=0; i<HW_IDS_SIZE; i+=4)
    {
        if (i%0x40000 == 0)
        {
            Debug_Log(cLogMonitor, cLogInfo, ("Check read IDS ECC Pass, status: 0x%x, i = 0x%x\n", HalIds_GetIntrStatus(), i));
        }
        status = HalIds_GetIntrStatus();
        if ((status & 0x3) == 3)
        {
            Debug_Log(cLogMonitor, cLogInfo, ("break, %d\n", i));
            break;
        }
        temp = (* (volatile uint32_t*) (i | HW_IDS_ADDR));
    }
    Debug_Log(cLogMonitor, cLogInfo, ("Check read IDS ECC END, status: 0x%x, i = 0x%x\n", HalIds_GetIntrStatus(), i));
    return;

}
#endif
//-----------------------------------------------------------------------------
/**
    @brief  Dram ECC test.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------

void MemEcc_DdrTest(uint32_t errorData)
{
    DramEccInfo_t eccInfo;
    HalDram_EnableEcc(cDramEccDisable, true, true);
    uint32_t data = *(volatile uint32_t *)(DRAM_TEST_ADDR);
    uint32_t backupData = data;
    Debug_Log(cLogMonitor, cLogInfo, ("Original data 0x%x\n", data));

    // if (data & 0x00000001)
    // {
    //     data &= 0xFFFFFFFE;
    // }
    // else
    // {
    //     data |= 0x1;
    // }

    Debug_Log(cLogMonitor, cLogInfo, ("Modified data 0x%x\n", errorData));

    *((volatile uint32_t *)(DRAM_TEST_ADDR)) = errorData;

    HalDram_EnableEcc(cDramEccEnableSecDec, true, true);

    // DramEccInfo_t* pEccInfo = (DramEccInfo_t*)MEM_AllocBuffer(sizeof(DramEccInfo_t), 4u);
    HalDram_GetEccErrorInfo(true, &eccInfo, FALSE);//ECCERRCNT             0x11000080
    Debug_Log(cLogMonitor, cLogInfo, ("DDR ECC error count 0x%x\n", eccInfo.correct.errCnt));

    data = *(volatile uint32_t *)(DRAM_TEST_ADDR);
    Debug_Log(cLogMonitor, cLogInfo, ("Corrected data 0x%x\n", data));

    HalDram_GetEccErrorInfo(true, &eccInfo, FALSE);//ECCERRCNT             0x11000080
    Debug_Log(cLogMonitor, cLogInfo, ("DDR ECC error count 0x%x\n", eccInfo.correct.errCnt));
    // MEM_FreeBuffer((void*)pEccInfo);

    *(uint32_t *)(DRAM_TEST_ADDR) = backupData;

    return;
}

#if 0
void MemEcc_DdrTestSDK(void)
{
    HalDram_EnableEcc(cDramEccDisable, true, true);
    uint32_t data = *(volatile uint32_t *)(DRAM_TEST_ADDR);
    uint32_t backupData = data;
    Error_t error = cEcNoError;
    Debug_Log(cLogMonitor, cLogInfo, ("Original data 0x%x\n", data));

    if (data & 0x00000001)
    {
        data &= 0xFFFFFFFE;
    }
    else
    {
        data |= 0x1;
    }

    Debug_Log(cLogMonitor, cLogInfo, ("Modified data 0x%x\n", data));

    *((volatile uint32_t *)(DRAM_TEST_ADDR)) = data;

    HalDram_EnableEcc(cDramEccEnableSecDec, true, true);

#if 1
    //DramEccInfo_t* pEccInfo = (DramEccInfo_t*)MEM_AllocBuffer(sizeof(DramEccInfo_t), 4u);
    DramEccInfo_t* pEccInfo = (DramEccInfo_t*)DDR_AllocBuffer("cDramEccEnableSecDec", sizeof(DramEccInfo_t), 8u);
    error = HalDram_GetEccErrorInfo(true, pEccInfo, true);//ECCERRCNT             0x11000080
    if (error != cEcNoError)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("%s Failed\n"));
        return;
    }
    Debug_Log(cLogMonitor, cLogInfo, ("DDR ECC error count 0x%x\n", pEccInfo->correct.errCnt));

    data = *(volatile uint32_t *)(DRAM_TEST_ADDR);
    Debug_Log(cLogMonitor, cLogInfo, ("Corrected data 0x%x\n", data));

    error = HalDram_GetEccErrorInfo(true, pEccInfo, true);//ECCERRCNT             0x11000080
    if (error != cEcNoError)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("%s Failed\n"));
        return;
    }
    Debug_Log(cLogMonitor, cLogInfo, ("DDR ECC error count 0x%x\n", pEccInfo->correct.errCnt));
    //MEM_FreeBuffer((void*)pEccInfo);
#endif

    *(uint32_t *)(DRAM_TEST_ADDR) = backupData;

    return;
}
#endif

