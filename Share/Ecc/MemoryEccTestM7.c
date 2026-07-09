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
* @file MemoryEccTestM7.c
*
* The M7 Memory Ecc test commands source file.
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
#include "Debug.h"
#include "HalCpuIfM7.h"
#include "MemoryEccTestM7.h"
#include "MemAlloc.h"
#include "HalDram.h"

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
    @brief  M7 ITCM ECC test.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void MemEcc_M7ItcmTest(uint32_t isTwoBitError)
{
    CoreId_t coreId = HalCpu_GetCoreId();

    HalCpu_EccErrorCheckingEnable(false, cInstructionTcm);
    HalCpuIf_TcmReadModifyWriteEnable(false, coreId, cInstructionTcm);
    HalCpuIf_TcmRetryEnable(false, coreId, cInstructionTcm);

    static uint64_t* addr = NULL;
    if (addr == NULL)
    {
        addr = (uint64_t*)MEM_AllocItcm(8u,8u);
    }
    ASSERT(addr);
    Debug_Log(cLogMonitor, cLogInfo, ("M7 ITCM error injection addr 0x%08X\n", addr));
    uint64_t backupData = *addr;

    __asm volatile (
        "STMFD    sp!, {r0,r1,r2,r10,r11} \n"
        "MOV     r0, %[addr]\n"
        "MOV r10, r0  \n"             // Address of victim TCM location to insert error
        "ADD r11, r0, #8  \n"         // Address of scratch memory location
        "LDR r0,=0xDEAFBEEF  \n"
        "LDR r1,=0xCAFEBABE   \n"
        "STR r0,[r10] \n"
        "STR r1,[r10, #0x4] \n"

        "DMB \n"                      // Memory barrier to ensure all previous accesses have completed

        "LDRD r0,[r10] \n"            // Read data to corrupt
        "STRD r0,[r11] \n"            // Store data to corrupt in scratch location
        "LSR r2, r0, #16 \n"          // Only interested in 3rd byte
        "EOR r2, #0x2 \n"             // Toggle one bit, modify this command to inject more bit error
        "STRB r2,[r11,#2] \n"         // Store byte to corrupt data and ECC
        "LDRD r0,[r11] \n"            // Load corrupted data back to set up

        "BFI r0, r1, #0, #8 \n"       // Merge byte 0 from upper word into lower word
        "ROR r0, r0, #24 \n"          // Shift byte 3 into byte 0 position,

        "STRH r0, [r10,#3] \n"        // Store byte - data unchanged, but ECC changed
        "LDMFD    sp!, {r0,r1,r2,r10,r11} \n"

        "DSB \n"
        : [addr] "=r" (addr)
    );

    HalCpu_EccErrorCheckingEnable(true, cInstructionTcm);
    HalCpuIf_TcmReadModifyWriteEnable(true, coreId, cInstructionTcm);
    HalCpuIf_TcmRetryEnable(true, coreId, cInstructionTcm);

    HalCpuIf_ClrTcmEccErrorStatus(coreId, cInstructionTcm);
    Debug_Log(cLogMonitor, cLogInfo, ("M7 ITCM corrected data 0x%08X\n", *((uint32_t*)addr)));
    Debug_Log(cLogMonitor, cLogInfo, ("M7 ITCM error info 0x%x\n", HalCpuIf_GetTcmEccErrorInfo(coreId, cInstructionTcm)));

    *addr = backupData;
    return;
}

//-----------------------------------------------------------------------------
/**
    @brief  M7 DTCM ECC test.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void MemEcc_M7DtcmTest(uint32_t isTwoBitError)
{
    CoreId_t coreId = HalCpu_GetCoreId();

    if (isTwoBitError)
        HalCpuIf_TcmEccErrorInjection(coreId, cM7DataTcm0, 0x3);
    else
        HalCpuIf_TcmEccErrorInjection(coreId, cM7DataTcm0, 0x1);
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


