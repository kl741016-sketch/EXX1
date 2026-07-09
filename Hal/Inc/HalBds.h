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
* @file HalBds.h
*
* Pure HAL API definition for Bds(Backend Data Storage) HW control.
*
***********************************************************************************/

#pragma once

#ifdef __cplusplus
extern "C"
{
#endif
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalFctDump.h"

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
#define MAX_BDS_BUF_SLOT_NUM            160             //The buffer slot num shall not exceed the number of Slot LUT Entry (which is 160 in the current implementation).
#define BDS_BUF_SIZE                    (552*KBYTE)     //In the current implementation,the product of BDS Buffer Slot size and the total number of BDS Buffer Slot must not exceed the physical size limitation of BDS internal SRAM which is 552KB
#define BDS_MEM_GROUP_NUM               8               //The memory group num in BDS
#define BDS_MAX_MANUAL_ACCESS_CMD_NUM   4               //The max cmd can be send to BDS for manual access
/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
///@brief BDS manual commnd Entry Structure.
typedef union
{
    uint32_t DW[2];
    struct
    {
        uint64_t DATA_ID               : 28; ///< [27: 0] The definition of this field depends on the Opcode field of this command.
                                             ///< BIT[12:0]: HW DCMD ID when opCode = 5;
                                             ///< BIT[12:0]: HW DCMD ID, BIT[23:16]: AU ID, BIT[26:24] :AU EID, BIT[27]: Codeword ID when opCode = 2, 3.
        uint64_t OP_SPECIFIC            : 12; ///< [39:28] Opcode Specific 0
                                             ///< BIT[3:0]:Channel ID, BIT[7:4]:Number of Slot, BIT[11]:Partial Allocate when opcode = 0;
                                             ///< BIT[3:0]:Channel ID, BIT[11:4]:Slot ID when opcode = 1;
                                             ///< BIT[2]:Notification Enable, BIT[3]:Error,BIT[11:4]:Slot ID when opcode = 2;
                                             ///< BIT[3:0]:Channel ID,BIT[10]:Notification Enable,BIT[11]:Strength when opcdoe= 5;
        uint64_t REQ_ID                :  8; ///< [47:40] Request ID
        uint64_t TAIL                  :  1; ///< [48] Indicates whether this command is targeting at the Tail partition
        uint64_t HEAD                  :  1; ///< [49] Indicates whether this command is targeting at the Head partition.
        uint64_t PR                    :  1; ///< [50] Private Resource
        uint64_t BT                    :  1; ///< [51] Buffer Slot Type
        uint64_t OP                    :  4; ///< [55:52] Operation Code
        uint64_t RESERVED              :  8; ///< [63:56] Reserved
    } field;
} BdsManualCommand_t;
COMPILE_ASSERT((2 * 4) == sizeof(BdsManualCommand_t), "sizeof(BdsManualCommand_t) shall be (2 * 4) bytes!");

///@brief BDS Cpu Access Input/Output Data Structure.
typedef struct
{
    uint32_t DW[5];  //BDS Cpu Access Input/Output Data
} BdsCpuAccessIoData_t;
COMPILE_ASSERT((5 * 4) == sizeof(BdsCpuAccessIoData_t), "sizeof(BdsCpuAccessIoData_t) shall be (5 * 4) bytes!");

///@brief BDS manual status data Entry Structure.
typedef union
{
    uint32_t DW[2];
    struct
    {
        uint64_t SC_SPECIFIC            : 40; ///< [39: 0] Status Code Specific
                                             ///< BIT[31:0]: Slot ID, BIT[35:32]:Number of Allocation, BIT[39:36]:Number of Slot when BIT[55:52] = 0;
                                             ///< BIT[7:0]: Slot ID, when BIT[55:52] = 3;
                                             ///< BIT[7:0]: Number of Release Slot, when BIT[55:52] = 3;
        uint64_t REQ_ID                :  8; ///< [47:40] Request ID
        uint64_t SC                    :  8; ///< [55:48] Status Code
                                             ///< BIT[51:48] = 0, means Succeed, = 1, means Slot Not Allocated, =2, means Partial Allocated when BIT[55:52] = 0;
                                             ///< BIT[51:48] = 0, means Succeed, = 1, Slot Not Found when BIT[55:52] = 1 or 5;
                                             ///< BIT[51:48] = 0, means Succeed, = 1, Slot Not Found when BIT[55:52] = 2;
                                             ///< BIT[51:48] = 0, means Succeed, = 1, Slot Not Found, =2,means Data Not Ready, =F, means Data Error when BIT[55:52] = 5;
        uint64_t RESERVED              :  8; ///< [63:56] Reserved
    } field;
} BdsManualStatusData_t;
COMPILE_ASSERT((2 * 4) == sizeof(BdsManualStatusData_t), "sizeof(BdsManualStatusData_t) shall be (2 * 4) bytes!");

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief Bds Dump Type
typedef enum
{
    cBdsDumpReg            = BIT(0),           ///< Bds Dump Reg
    cBdsDumpBusMonitor     = BIT(1)            ///< Bds Dump Bus Monitor
} BdsDumpType_t;

/// @brief BDS operation code
typedef enum
{
    cBdsAllocate = 0,                   ///< allocates one or more buffer slot(s)
    cBdsRelease,                        ///< releases (deallocates) a buffer slot
    cBdsDeposit,                        ///< iassociates the given Data ID to the data within the targeted buffer slot
    cBdsInquiry,                        ///< searches the Slot ID of the buffer slot that contains the data associated to the given Data ID
    cBdsDescLevelRelease = 5,           ///< releases (deallocates) buffer slot(s) related to the Hardware Descriptor Command ID
} BdsCmdOpCode_t;

/// @brief Bds Buffer Slot
typedef enum
{
    cBdsBuffSlotForRead = 0,           ///< This buffer slot is used for NAND Read path
    cBdsBuffSlotForProg                ///< This buffer slot is used for NAND Program  path
} BdsBuffSlotType_t;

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
Error_t HalBds_InitBufferSlot(uint32_t slotSize, uint32_t slotNum);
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
Error_t HalBds_SetDedicatedProgramSlotNumPerCh(uint32_t channel, uint32_t slotNum);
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
Error_t HalBds_SetDedicatedReadSlotNumPerCh(uint32_t channel, uint32_t slotNum);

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
Error_t HalBds_SetSharedProgramSlotNum(uint32_t slotNum);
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
Error_t HalBds_SetSharedReadSlotNum(uint32_t slotNum);

//-----------------------------------------------------------------------------
/**
    @brief check the valid of the slot number setting,this check should be do after the Slot num set Initialization

    @param[in]  None

    @return     bool         TURE: Slot Number is valid. FALSE: Slot Number is invalid
**/
//-----------------------------------------------------------------------------
bool HalBds_IsValidOfTheSlotNumSetting(void);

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
void HalBds_EnDisableMemAccess(bool enDisableMemAccess);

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
void HalBds_InitMemAccess(uint32_t dir, bool enDisableAddrAutoInc, uint32_t accessId, uint32_t dataSel, uint32_t startAddr);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to get the memory access data
    @param[in]  pBuffer                       Buffer addr for BDS memories
    @return error code                        cEcNoError :No error
                                              cEcInvalidParameter :Invalid BDS buffer slot number.
**/
//-----------------------------------------------------------------------------
Error_t HalBds_GetMemAccessData(BdsCpuAccessIoData_t *pBuffer);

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
Error_t HalBds_PushDataToManualCmdFifo(uint32_t cmdId, BdsManualCommand_t cmdData);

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
Error_t HalBds_CheckBdsManualCmdStatus(uint32_t cmdId, uint32_t* pStatus);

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
Error_t HalBds_GetBdsManualStatusData(uint32_t cmdId, BdsManualStatusData_t* pSttData);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the bds inforamtion.

    @param[in] printf                      stand for that the 'printf' function will be input as an input parameter
    @param[in] dumpFlag                    value = (0) ,dump BDS reg
                                           value = (1) ,dump BDS bus monitor
                                           value = (2) ,dump BDS reg and bus monitor

    @return None.
**/
//-----------------------------------------------------------------------------
void HalBds_DumpInfo(FctPrintf_t printf, uint32_t dumpFlag);

//-----------------------------------------------------------------------------
/**
    @brief bds soft reset

    @param[in] enable                     TRUE: Do reset
                                          FALSE: Clear the reset bit

    @return None
**/
//-----------------------------------------------------------------------------
void HalBds_SoftReset(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Stop and abort BDS AXI Master Ports’ activities

    @param[in] enable                     TRUE: Do reset
                                          FALSE: Clear the reset bit

    @return None
**/
//-----------------------------------------------------------------------------
void HalBds_AxiMastPortReset(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Get BDS AXI Master Ports’ activities write status

    @param[in] none

    @return None
**/
//-----------------------------------------------------------------------------
uint32_t HalBds_GetAxiMastPortResetWriteStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Get BDS AXI Master Ports’ activities read status

    @param[in] none

    @return None
**/
//-----------------------------------------------------------------------------
uint32_t HalBds_GetAxiMastPortResetReadStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Set 2 Bit Convert Lut

    @param[in] none

    @return None
**/
//-----------------------------------------------------------------------------
void HalBds_Set2BitConvertLut(uint32_t decInput);

#ifdef __cplusplus
}
#endif
