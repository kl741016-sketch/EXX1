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
* @file HalBds.c
*
* The Backend Data Storage module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "HalBds.h"
#include "RegBds.h"
#include "HalNfid.h"
/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/// @brief BDS slot num top info
typedef struct
{
    uint32_t totalBdsBufferSlotNum;                             //Total number of BDS Buffer Slot
    uint32_t dedicatedProgramSlotNum[MAX_HW_CHANNEL_NUM];       //Number of Dedicated Program Slot
    uint32_t dedicatedReadSlotNum[MAX_HW_CHANNEL_NUM];          //Number of Dedicated Read Slot
    uint32_t sharedProgramSlotNum;                              //Number of Shared Program Slot
    uint32_t sharedReadSlotNum;                                 //Number of Shared Read Slot
}BdsSlotNumInfo_t;

/// @brief BDS Manual access structure
typedef struct
{
    uint32_t bdsMbcData0Cpu0BdsMbcData00;                       // BDS MBC DATA 0
    uint32_t bdsMbcData1Cpu0;                                   // BDS MBC DATA 1
    BdsMbsSttCpu0_t bdsMbsSttCpu0;                              // BDS MBS STT
    uint32_t bdsMbsData0Cpu0;                                   // BDS MBS DATA
    uint32_t bdsMbsData1Cpu0;                                   // BDS MBS DATA 1
}BdsManualAccess_t;
/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/
static void BdsMonitorBusDump(FctPrintf_t printf);
static void BdsDumpRegInfo(FctPrintf_t printf);
/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/
BdsSlotNumInfo_t BdsSlotNum;

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Function Proto-type Without Header Include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Init the BDS buffer slot size and num

    @param[in]  slotSize        Configure BDS buffer slot size for Initialization.
    @param[in]  slotNum         Number of total buffer slot

    @return     error code      cEcNoError :No error
                                cEcHalFctBdsInvalidSlotNum :Invalid BDS buffer slot number.
                                cEcHalFctBdsExceedSupportedSize :Exceeds the maximum size supported by the hardware
**/
//-----------------------------------------------------------------------------
Error_t HalBds_InitBufferSlot(uint32_t slotSize, uint32_t slotNum)
{
    if ((slotNum > MAX_BDS_BUF_SLOT_NUM) || (slotNum % BDS_MEM_GROUP_NUM))
    {
        return cEcHalFctBdsInvalidSlotNum;
    }

    if ((slotSize * slotNum) > BDS_BUF_SIZE)
    {
        return cEcHalFctBdsExceedSupportedSize;
    }
    rBds.bdsCamGroupsSlotNumbers.b.BDS_BUF_SLOT_SIZE = GET_BITS(slotSize, 12, 0);
    rBds.bdsCamGroupsSlotNumbers.b.BDS_BUF_NUM_SLOT_GRP = GET_BITS(slotNum / BDS_MEM_GROUP_NUM, 5, 0);

    BdsSlotNum.totalBdsBufferSlotNum = slotNum;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set BDS dedicated program slot number for channel

    @param[in]  channel      channel number.
    @param[in]  slotNum      Number of dedicated program slot, the total number of shared and dedicated shall not exceed the total number set by HalBds_InitBufferSlot

    @return     error code   cEcNoError :No error
                             cEcHalFctBdsInvalidSlotNum :Invalid BDS buffer slot number.
                             cEcHalFctBdsInvalidChIdx :Exceeds the maximum channels supported by the hardware.
**/
//-----------------------------------------------------------------------------
Error_t HalBds_SetDedicatedProgramSlotNumPerCh(uint32_t channel, uint32_t slotNum)
{
    if (slotNum > BdsSlotNum.totalBdsBufferSlotNum)
    {
        return cEcHalFctBdsInvalidSlotNum;
    }
    if (channel < 4)
    {
        rBds.bdsSlotNumberForProgramChannelDedicatedSlots03[0].all &= ~(0xF << (channel * 8));
        rBds.bdsSlotNumberForProgramChannelDedicatedSlots03[0].all |= GET_BITS(slotNum, 3, 0) << (channel * 8);
    }
    else if (channel < 8)
    {
        rBds.bdsSlotNumberForProgramChannelDedicatedSlots03[1].all &= ~(0xF << ((channel - 4) * 8));
        rBds.bdsSlotNumberForProgramChannelDedicatedSlots03[1].all |= GET_BITS(slotNum, 3, 0) << ((channel - 4) * 8);
    }
    else if (channel < 12)
    {
        rBds.bdsSlotNumberForProgramChannelDedicatedSlots03[2].all &= ~(0xF << ((channel - 8) * 8));
        rBds.bdsSlotNumberForProgramChannelDedicatedSlots03[2].all |= GET_BITS(slotNum, 3, 0) << ((channel - 8) * 8);
    }
    else if (channel < 16)
    {
        rBds.bdsSlotNumberForProgramChannelDedicatedSlots03[3].all &= ~(0xF << ((channel - 12) * 8));
        rBds.bdsSlotNumberForProgramChannelDedicatedSlots03[3].all |= GET_BITS(slotNum, 3, 0) << ((channel - 12) * 8);
    }
    else
    {
        return cEcHalFctBdsInvalidChIdx;
    }

    BdsSlotNum.dedicatedProgramSlotNum[channel] = slotNum;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set BDS dedicated read slot number for channel

    @param[in]  channel      channel.
    @param[in]  slotNum      Number of dedicated read slot, the total number of shared and dedicated shall not exceed the total number set by HalBds_InitBufferSlot

    @return     error code   cEcNoError :No error
                             cEcHalFctBdsInvalidSlotNum :Invalid BDS buffer slot number.
                             cEcHalFctBdsInvalidChIdx :Exceeds the maximum channels supported by the hardware.
**/
//-----------------------------------------------------------------------------
Error_t HalBds_SetDedicatedReadSlotNumPerCh(uint32_t channel, uint32_t slotNum)
{
    if (slotNum > BdsSlotNum.totalBdsBufferSlotNum)
    {
        return cEcHalFctBdsInvalidSlotNum;
    }
    if (channel < 4)
    {
        rBds.bdsSlotNumberForReadChannelDedicatedSlots03[0].all &= ~(0xF << (channel * 8));
        rBds.bdsSlotNumberForReadChannelDedicatedSlots03[0].all |= GET_BITS(slotNum, 3, 0) << (channel * 8);
    }
    else if (channel < 8)
    {
        rBds.bdsSlotNumberForReadChannelDedicatedSlots03[1].all &= ~(0xF << ((channel - 4) * 8));
        rBds.bdsSlotNumberForReadChannelDedicatedSlots03[1].all |= GET_BITS(slotNum, 3, 0) << ((channel - 4) * 8);
    }
    else if (channel < 12)
    {
        rBds.bdsSlotNumberForReadChannelDedicatedSlots03[2].all &= ~(0xF << ((channel - 8) * 8));
        rBds.bdsSlotNumberForReadChannelDedicatedSlots03[2].all |= GET_BITS(slotNum, 3, 0) << ((channel - 8) * 8);
    }
    else if (channel < 16)
    {
        rBds.bdsSlotNumberForReadChannelDedicatedSlots03[3].all &= ~(0xF << ((channel - 12) * 8));
        rBds.bdsSlotNumberForReadChannelDedicatedSlots03[3].all |= GET_BITS(slotNum, 3, 0) << ((channel - 12) * 8);
    }
    else
    {
        return cEcHalFctBdsInvalidChIdx;
    }

    BdsSlotNum.dedicatedReadSlotNum[channel] = slotNum;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set BDS shared program slot number for all channel as the additional
            BDS Buffer Slots when the dedicated program BDS Buffer Slot of specific
            NAND Channel has been fully consumed

    @param[in]  slotNum      Number of shared program slot, the total number of shared
                             and dedicated shall not exceed the total number set by HalBds_InitBufferSlot

    @return     error code   cEcNoError :No error
                             cEcHalFctBdsInvalidSlotNum :Invalid BDS buffer slot number.
**/
//-----------------------------------------------------------------------------
Error_t HalBds_SetSharedProgramSlotNum(uint32_t slotNum)
{
    if (slotNum > BdsSlotNum.totalBdsBufferSlotNum)
    {
        return cEcHalFctBdsInvalidSlotNum;
    }
    rBds.bdsSlotNumberForSharedSlots.b.BDS_BUF_NUM_PROG_SLOT_SHR = GET_BITS(slotNum, 5, 0);
    BdsSlotNum.sharedProgramSlotNum = slotNum;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set BDS shared read slot number for all channel as the additional BDS Buffer
            Slots when the dedicated read BDS Buffer Slot of specific NAND Channel has
            been fully consumed

    @param[in]  slotNum      Number of shared read slot, the total number of shared and dedicated
                             shall not exceed the total number set by HalBds_InitBufferSlot

    @return     error code   cEcNoError :No error
                             cEcHalFctBdsInvalidSlotNum :Invalid BDS buffer slot number.
**/
//-----------------------------------------------------------------------------
Error_t HalBds_SetSharedReadSlotNum(uint32_t slotNum)
{
    if (slotNum > BdsSlotNum.totalBdsBufferSlotNum)
    {
        return cEcHalFctBdsInvalidSlotNum;
    }
    rBds.bdsSlotNumberForSharedSlots.b.BDS_BUF_NUM_READ_SLOT_SHR = GET_BITS(slotNum, 5, 0);
    BdsSlotNum.sharedReadSlotNum = slotNum;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief check the valid of the slot number setting,this check should be do after the Slot num set Initialization,
           The total of dedicated slot and shared slot should be equal to the buffer slot set in HalBds_InitBufferSlot()

    @param[in]  None

    @return     bool         TURE: Slot Number is valid. FALSE: Slot Number is invalid
**/
//-----------------------------------------------------------------------------
bool HalBds_IsValidOfTheSlotNumSetting(void)
{
    uint32_t ch = 0;
    uint32_t dedicatedProgSlotNum = 0;
    uint32_t dedicatedReadSlotNum = 0;

    for (ch = 0;ch < MAX_HW_CHANNEL_NUM; ch++)
    {
        dedicatedProgSlotNum += BdsSlotNum.dedicatedProgramSlotNum[ch];
        dedicatedReadSlotNum += BdsSlotNum.dedicatedReadSlotNum[ch];
    }
    if ((dedicatedProgSlotNum + dedicatedReadSlotNum + BdsSlotNum.sharedProgramSlotNum + BdsSlotNum.sharedReadSlotNum) == BdsSlotNum.totalBdsBufferSlotNum)
    {
        return TRUE;
    }
    return FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Firmware can access (read or write) the BDS SRAM when there ​
    is NO ongoing traffic.this API isused to EnDisable Mem Access

    @param[in]  enDisableMemAccess              Enable the memory access
                                                Ture: Enable the memory access
                                                False: Disable the memory access
    @return None
**/
//-----------------------------------------------------------------------------
void HalBds_EnDisableMemAccess(bool enDisableMemAccess)
{
    rBds.bdsCpuAccessControl.b.BDS_MEM_CPU_ACC_EN = enDisableMemAccess;
}

//-----------------------------------------------------------------------------
/**
    @brief Push manual command data to BDS manual command fifo that mapped to the BDS register space for manual operation.
    The BDS allows the firmware to manage the BDS Buffer Slot by issuing command to BDS manually.Since this feature is
    mainly designed to assist the firmware during the debugging and/or error handling.The firmware is only allowed to
    issue one command at a time and there are total 4 sets of Manual Access registers.In other words, the firmware can
    issue total 4 commands simultaneously.

    @param[in] cmdId              command id from 0-3.
    @param[in] cmdData            manual command data

    @return     error code   cEcNoError :No error
                             cEcOutOfRange :cmdId Parameter out of range
**/
//-----------------------------------------------------------------------------
Error_t HalBds_PushDataToManualCmdFifo(uint32_t cmdId, BdsManualCommand_t cmdData)
{
    if (cmdId >= BDS_MAX_MANUAL_ACCESS_CMD_NUM)
    {
        return cEcOutOfRange;
    }
    uint32_t baseAddr = (uint32_t)&rBds.bdsMbcData0Cpu0BdsMbcData00;
    BdsManualAccess_t* pManual = (BdsManualAccess_t*)(baseAddr + cmdId * sizeof(BdsManualAccess_t));
    pManual->bdsMbcData0Cpu0BdsMbcData00 = cmdData.DW[0];
    pManual->bdsMbcData1Cpu0 = cmdData.DW[1];

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to initiate the memory access
    @param[in]  dir                             CPU access write and read control for BDS memories.​
                                                0h: CPU read BDS memory.​
                                                1h: CPU write BDS memory.
    @param[in]  enDisableAddrAutoInc            Access address automatically increment for BDS memories.
                                                Ture: Address increment by 1 after each access.​
                                                False: Address stays the same after each access.​
    @param[in]  accessId                        CPU access ID for BDS memories.​
                                                0h: BDS memorie 0.​
                                                1h: BDS memorie 1.​
                                                2h: BDS memorie 2.​
                                                ......
                                                7h: BDS memorie 7.​

    @param[in]  dataSel                         CPU access data select for BDS memories data.​
                                                0h: BDS buffer[136:000].​
                                                1h: BDS buffer[273:137].​
                                                2h: BDS buffer[410:274].​
                                                3h: BDS buffer[547:411].

    @param[in]  startAddr                       cpu access address for BDS memories

    @return     None
**/
//-----------------------------------------------------------------------------
void HalBds_InitMemAccess(uint32_t dir, bool enDisableAddrAutoInc, uint32_t accessId, uint32_t dataSel, uint32_t startAddr)
{
    rBds.bdsCpuAccessControl.b.BDS_MEM_CPU_WR1_RD0 = GET_BIT(dir, 0);
    rBds.bdsCpuAccessControl.b.BDS_MEM_CPU_ACC_ADDR_AUTO_INC = enDisableAddrAutoInc;
    rBds.bdsCpuAccessControl.b.BDS_MEM_CPU_ACC_ID  = GET_BITS(accessId, 3 , 0);
    rBds.bdsCpuAccessControl.b.BDS_MEM_CPU_ACC_DATA_SEL = GET_BITS(dataSel, 1 , 0);
    rBds.bdsCpuAccessAddress.b.BDS_MEM_CPU_ACC_ADDR = GET_BITS(startAddr, 10 , 0);
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to get the memory access data
    @param[in]  pBuffer                       Buffer addr for BDS memories
    @return error code                        cEcNoError :No error
                                              cEcInvalidParameter :Invalid pBuffer.
**/
//-----------------------------------------------------------------------------
Error_t HalBds_GetMemAccessData(BdsCpuAccessIoData_t *pBuffer)
{
    if (pBuffer == NULL)
    return cEcInvalidParameter;
    pBuffer->DW[0]  = rBds.bdsCpuAccessInputOutputData310BdsMemCpuAccData310;
    pBuffer->DW[1]  = rBds.bdsCpuAccessInputOutputData6332BdsMemCpuAccData6332;
    pBuffer->DW[2]  = rBds.bdsCpuAccessInputOutputData9564BdsMemCpuAccData9564;
    pBuffer->DW[3]  = rBds.bdsCpuAccessInputOutputData12796BdsMemCpuAccData12796;
    pBuffer->DW[4]  = rBds.bdsCpuAccessInputOutputData136128.b.BDS_MEM_CPU_ACC_DATA_136_128;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check BDS manual command status that mapped to the BDS register space for manual operation.
    The firmware must polling the function to get the status done and then can get the status data.

    @param[in] cmdId              command id from 0-3.
    @param[in] pStatus            manual command status,
                                  1: means the manual command execute success

    @return     error code   cEcNoError :No error
                             cEcOutOfRange :cmdId Parameter out of range
**/
//-----------------------------------------------------------------------------
Error_t HalBds_CheckBdsManualCmdStatus(uint32_t cmdId, uint32_t* pStatus)
{
    if (cmdId >= BDS_MAX_MANUAL_ACCESS_CMD_NUM)
    {
        return cEcOutOfRange;
    }
    uint32_t baseAddr = (uint32_t)&rBds.bdsMbcData0Cpu0BdsMbcData00;
    BdsManualAccess_t* pManual = (BdsManualAccess_t*)(baseAddr + cmdId * sizeof(BdsManualAccess_t));
    *pStatus = pManual->bdsMbsSttCpu0.b.BDS_MBS_STT_CPU_0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief bds soft reset

    @param[in] enable                     TRUE: Do reset
                                          FALSE: Clear the reset bit

    @return None
**/
//-----------------------------------------------------------------------------
void HalBds_SoftReset(bool enable)
{
    rBds.bdsTopCtrl.all = ((enable==TRUE) ? 1 : 0);
}

//-----------------------------------------------------------------------------
/**
    @brief Stop and abort BDS AXI Master Ports’ activities

    @param[in] enable                     TRUE: Do reset
                                          FALSE: Clear the reset bit

    @return None
**/
//-----------------------------------------------------------------------------
void HalBds_AxiMastPortReset(bool enable)
{
    if (enable==TRUE)
    {
        rBds.bdsAxiAbortControl0[0].all = 1;
        rBds.bdsAxiAbortControl0[1].all = 1;
    }
    else
    {
        rBds.bdsAxiAbortControl0[0].all = 0;
        rBds.bdsAxiAbortControl0[1].all = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get BDS AXI Master Ports’ activities write status

    @param[in] none

    @return None
**/
//-----------------------------------------------------------------------------
uint32_t HalBds_GetAxiMastPortResetWriteStatus(void)
{
   return rBds.bdsAxiAbortStatus.b.BDS_AXI_WR_XFER_DONE;
}

//-----------------------------------------------------------------------------
/**
    @brief Get BDS AXI Master Ports’ activities read status

    @param[in] none

    @return None
**/
//-----------------------------------------------------------------------------
uint32_t HalBds_GetAxiMastPortResetReadStatus(void)
{
    return rBds.bdsAxiAbortControl.b.BDS_AXI_ABT_WR_REQ;
}

//-----------------------------------------------------------------------------
/**
    @brief Get BDS manual status data that mapped to the BDS register space for manual operation.
    when the manual status execute success, the firmware can read the status data out.

    @param[in] cmdId              command id from 0-3.
    @param[in] pSttData           BDS manual status data

    @return     error code   cEcNoError :No error
                             cEcOutOfRange :cmdId Parameter out of range
**/
//-----------------------------------------------------------------------------
Error_t HalBds_GetBdsManualStatusData(uint32_t cmdId, BdsManualStatusData_t* pSttData)
{
    if (cmdId >= BDS_MAX_MANUAL_ACCESS_CMD_NUM)
    {
        return cEcOutOfRange;
    }
    uint32_t baseAddr = (uint32_t)&rBds.bdsMbcData0Cpu0BdsMbcData00;
    BdsManualAccess_t* pManual = (BdsManualAccess_t*)(baseAddr + cmdId * sizeof(BdsManualAccess_t));
    pSttData->DW[0] = pManual->bdsMbsData0Cpu0;
    pSttData->DW[1] = pManual->bdsMbsData1Cpu0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the bds inforamtion.

    @param[in] printf                      stand for that the 'printf' function will be input as an input parameter
    @param[in] dumpFlag                    BIT(0) ,dump BDS reg
                                           BIT(1) ,dump BDS bus monitor
    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalBds_DumpInfo(FctPrintf_t printf, uint32_t dumpFlag)
{
    if (dumpFlag & cBdsDumpReg)
    {
        BdsDumpRegInfo(printf);
    }
    if (dumpFlag & cBdsDumpBusMonitor)
    {
        BdsMonitorBusDump(printf);
    }
}
//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the bds reg inforamtion.

    @param[in] printf                      stand for that the 'printf' function will be input as an input parameter

    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void BdsDumpRegInfo(FctPrintf_t printf)
{
    printf("##:: [BDS REG] ::##\n");
    printf("Address 0x%X - 0x%X\n", (uint32_t)&rBds, (uint32_t)&rBds + sizeof(rBds));
    HalFct_DumpRegU32(printf,((uint32_t)&rBds + 0x0),  (uint32_t)&rBds + 0x40);
    HalFct_DumpRegU32(printf,((uint32_t)&rBds + 0x4C), (uint32_t)&rBds + 0x50);
    HalFct_DumpRegU32(printf,((uint32_t)&rBds + 0x58), (uint32_t)&rBds + 0x5C);
    HalFct_DumpRegU32(printf,((uint32_t)&rBds + 0x68), (uint32_t)&rBds + 0x6C);
    HalFct_DumpRegU32(printf,((uint32_t)&rBds + 0x108),(uint32_t)&rBds + 0x110);
    HalFct_DumpRegU32(printf,((uint32_t)&rBds + 0x11C),(uint32_t)&rBds + 0x124);
    HalFct_DumpRegU32(printf,((uint32_t)&rBds + 0x130),(uint32_t)&rBds + 0x138);
    HalFct_DumpRegU32(printf,((uint32_t)&rBds + 0x144),(uint32_t)&rBds + 0x14C);
    HalFct_DumpRegU32(printf,((uint32_t)&rBds + 0x208),(uint32_t)&rBds + 0x208);
    HalFct_DumpRegU32(printf,((uint32_t)&rBds + 0xFFFC),(uint32_t)&rBds +0xFFFC);
}
//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the bds Monitor Bus inforamtion.BDS TEST BUS. For monitor signals,
    please set 0x17200360 as monitor signals to following value and read 0x17200350, 0x17200354, 0x17200358, 0x1720035C

    @param[in] printf                      stand for that the 'printf' function will be input as an input parameter

    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void BdsMonitorBusDump(FctPrintf_t printf)
{
    const uint32_t loopCnt = 5;
    uint32_t signal;
    uint32_t j, k;
    uint32_t bdsRegBaseAddr = (uint32_t)&rBds;
    printf("##:: [BDS MONITOR BUS DUMP] ::##\n");

    for (j = 0; j <= loopCnt; j++)
    {
        signal = 0;
        signal |= (j << 5) | (j << 9) | (j << 13) | (j << 17);
        MV_REG_WRITE_DWORD(bdsRegBaseAddr, 0x360 , signal);

        if (j == 4)
        {
            for (k = 0; k <= 3; k++)
            {
                MV_REG_WRITE_DWORD(bdsRegBaseAddr, 0x360 , signal | k);
                printf("Program 0x%X: 0x%08X\n",bdsRegBaseAddr + 0x360, MV_REG_READ_DWORD(bdsRegBaseAddr, 0x360));
                printf("Read 0x%X: 0x%08X 0x%08X 0x%08X 0x%08X\n",bdsRegBaseAddr + 0x350,
                                                MV_REG_READ_DWORD(bdsRegBaseAddr, 0x350),
                                                MV_REG_READ_DWORD(bdsRegBaseAddr, 0x354),
                                                MV_REG_READ_DWORD(bdsRegBaseAddr, 0x358),
                                                MV_REG_READ_DWORD(bdsRegBaseAddr, 0x35C));
            }
        }
        else if (j == 3)
        {
            for (k = 0; k <= 1; k++)
            {
                MV_REG_WRITE_DWORD(bdsRegBaseAddr, 0x360 , signal | k);
                printf("Program 0x%X: 0x%08X\n",bdsRegBaseAddr + 0x360, MV_REG_READ_DWORD(bdsRegBaseAddr, 0x360));
                printf("Read 0x%X: 0x%08X 0x%08X 0x%08X 0x%08X\n",bdsRegBaseAddr + 0x350,
                                                MV_REG_READ_DWORD(bdsRegBaseAddr, 0x350),
                                                MV_REG_READ_DWORD(bdsRegBaseAddr, 0x354),
                                                MV_REG_READ_DWORD(bdsRegBaseAddr, 0x358),
                                                MV_REG_READ_DWORD(bdsRegBaseAddr, 0x35C));
            }
        }
        else
        {
            MV_REG_WRITE_DWORD(bdsRegBaseAddr, 0x360 , signal);
            printf("Program 0x%X: 0x%08X\n",bdsRegBaseAddr + 0x360, MV_REG_READ_DWORD(bdsRegBaseAddr, 0x360));
            printf("Read 0x%X: 0x%08X 0x%08X 0x%08X 0x%08X\n",bdsRegBaseAddr + 0x350,
                                            MV_REG_READ_DWORD(bdsRegBaseAddr, 0x350),
                                            MV_REG_READ_DWORD(bdsRegBaseAddr, 0x354),
                                            MV_REG_READ_DWORD(bdsRegBaseAddr, 0x358),
                                            MV_REG_READ_DWORD(bdsRegBaseAddr, 0x35C));
        }
    }
}
