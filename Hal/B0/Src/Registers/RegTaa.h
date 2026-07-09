//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//!
//! @brief TAA_reg Registers
//!
//=============================================================================

// Generated with Dullahan v1.4.4.62b2c23

#pragma once

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------

#include <stddef.h>
#include <stdint.h>
#include "SharedStruct.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BUF_ARBURST                 :2;      ///<BIT [1:0] BUF_ARBURST
        uint32_t BUF_ARLOCK                  :2;      ///<BIT [3:2] BUF_ARLOCK
        uint32_t BUF_ARPROT                  :3;      ///<BIT [6:4] BUF_ARPROT
        uint32_t RESERVED_0                  :1;      ///<BIT [7] Reserved_0
        uint32_t BUF_ARCACHE                 :4;      ///<BIT [11:8] BUF_ARCACHE
        uint32_t BUF_ARQOS                   :4;      ///<BIT [15:12] BUF_ARQOS
        uint32_t BUF_AWBURST                 :2;      ///<BIT [17:16] BUF_AWBURST
        uint32_t BUF_AWLOCK                  :2;      ///<BIT [19:18] BUF_AWLOCK
        uint32_t BUF_AWPROT                  :3;      ///<BIT [22:20] BUF_AWPROT
        uint32_t RESERVED                    :1;      ///<BIT [23] Reserved
        uint32_t BUF_AWCACHE                 :4;      ///<BIT [27:24] BUF_AWCACHE
        uint32_t BUF_AWQOS                   :4;      ///<BIT [31:28] BUF_AWQOS
    } b;
} AxiCfg1_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RAND_0_BSY                  :1;      ///<BIT [0] RAND_0_BSY
        uint32_t RAND_1_BSY                  :1;      ///<BIT [1] RAND_1_BSY
        uint32_t RAND_2_BSY                  :1;      ///<BIT [2] RAND_2_BSY
        uint32_t LIST_0_BSY                  :1;      ///<BIT [3] LIST_0_BSY
        uint32_t LIST_1_BSY                  :1;      ///<BIT [4] LIST_1_BSY
        uint32_t LIST_2_BSY                  :1;      ///<BIT [5] LIST_2_BSY
        uint32_t LIST_3_BSY                  :1;      ///<BIT [6] LIST_3_BSY
        uint32_t LIST_4_BSY                  :1;      ///<BIT [7] LIST_4_BSY
        uint32_t RESERVED_15_8               :8;      ///<BIT [15:8] Reserved_15_8
        uint32_t RAND_0_RST                  :1;      ///<BIT [16] RAND_0_RST
        uint32_t RAND_1_RST                  :1;      ///<BIT [17] RAND_1_RST
        uint32_t RAND_2_RST                  :1;      ///<BIT [18] RAND_2_RST
        uint32_t LIST_0_RST                  :1;      ///<BIT [19] LIST_0_RST
        uint32_t LIST_1_RST                  :1;      ///<BIT [20] LIST_1_RST
        uint32_t LIST_2_RST                  :1;      ///<BIT [21] LIST_2_RST
        uint32_t LIST_3_RST                  :1;      ///<BIT [22] LIST_3_RST
        uint32_t LIST_4_RST                  :1;      ///<BIT [23] LIST_4_RST
        uint32_t RESERVED                    :8;      ///<BIT [31:24] Reserved
    } b;
} FunctionControl_t;

/// @brief 0x2C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RAND_FUNC                   :8;      ///<BIT [7:0] RAND_FUNC
        uint32_t RAND_WR_DATA                :1;      ///<BIT [8] RAND_WR_DATA
        uint32_t RESERVED                    :23;     ///<BIT [31:9] Reserved
    } b;
} Random0Function_t;

/// @brief 0x30
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RAND_OP_DONE                :1;      ///<BIT [0] RAND_OP_DONE
        uint32_t RSVD                        :7;      ///<BIT [7:1] RSVD
        uint32_t RAND_ERR                    :1;      ///<BIT [8] RAND_ERR
        uint32_t RESERVED                    :23;     ///<BIT [31:9] Reserved
    } b;
} Random0Status_t;

/// @brief 0x4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LIST_ADDR_0_HI              :8;      ///<BIT [7:0] LIST_ADDR_0_HI
        uint32_t LIST_ADDR_1_HI              :8;      ///<BIT [15:8] LIST_ADDR_1_HI
        uint32_t LIST_ADDR_2_HI              :8;      ///<BIT [23:16] LIST_ADDR_2_HI
        uint32_t RESERVED                    :8;      ///<BIT [31:24] Reserved
    } b;
} ListAddressExtendedField_t;

/// @brief 0x50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LIST_FUNC                   :8;      ///<BIT [7:0] LIST_FUNC
        uint32_t LIST_LEN                    :8;      ///<BIT [15:8] LIST_LEN
        uint32_t RESERVED                    :16;     ///<BIT [31:16] Reserved
    } b;
} List0Function_t;

/// @brief 0x58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LIST_CNT                    :6;      ///<BIT [5:0] LIST_CNT
        uint32_t RESERVED                    :26;     ///<BIT [31:6] Reserved
    } b;
} List0Count_t;

/// @brief 0x70
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_SIZE                     :12;     ///<BIT [11:0] SQ_SIZE
        uint32_t DIS_PTR_POST_SQ_CQ          :1;      ///<BIT [12] DIS_PTR_POST_SQ_CQ
        uint32_t RESERVED_0                  :3;      ///<BIT [15:13] Reserved_0
        uint32_t CQ_SIZE                     :12;     ///<BIT [27:16] CQ_SIZE
        uint32_t RESERVED                    :4;      ///<BIT [31:28] Reserved
    } b;
} QueueAttr_t;

/// @brief 0x74
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_TAIL_PTR                 :16;     ///<BIT [15:0] SQ_TAIL_PTR
        uint32_t RESERVED                    :16;     ///<BIT [31:16] Reserved
    } b;
} SubmissionQueueTailPointer_t;

/// @brief 0x78
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_HEAD_PTR                 :16;     ///<BIT [15:0] SQ_HEAD_PTR
        uint32_t RESERVED                    :16;     ///<BIT [31:16] Reserved
    } b;
} SubmissionQueueHeadPointer_t;

/// @brief 0x7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_COUNT                    :16;     ///<BIT [15:0] SQ_COUNT
        uint32_t SQ_FULL                     :1;      ///<BIT [16] SQ_FULL
        uint32_t SQ_EMPTY                    :1;      ///<BIT [17] SQ_EMPTY
        uint32_t RESERVED                    :14;     ///<BIT [31:18] Reserved
    } b;
} SubmissionQueueStatus_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_TAIL_PTR                 :16;     ///<BIT [15:0] CQ_TAIL_PTR
        uint32_t RESERVED                    :16;     ///<BIT [31:16] Reserved
    } b;
} CompletionQueueTailPointer_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_HEAD_PTR                 :16;     ///<BIT [15:0] CQ_HEAD_PTR
        uint32_t RESERVED                    :16;     ///<BIT [31:16] Reserved
    } b;
} CompletionQueueHeadPointer_t;

/// @brief 0x88
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_HEAD_UPDATE              :1;      ///<BIT [0] SQ_HEAD_UPDATE
        uint32_t CQ_TAIL_UPDATE              :1;      ///<BIT [1] CQ_TAIL_UPDATE
        uint32_t CQ_FULL                     :1;      ///<BIT [2] CQ_FULL
        uint32_t CQ_EMPTY                    :1;      ///<BIT [3] CQ_EMPTY
        uint32_t ALERT_FIFO_FULL             :1;      ///<BIT [4] ALERT_FIFO_FULL
        uint32_t ALERT_FIFO_EMPTY            :1;      ///<BIT [5] ALERT_FIFO_EMPTY
        uint32_t ALERT_FIFO_UPDATE           :1;      ///<BIT [6] ALERT_FIFO_UPDATE
        uint32_t ALERT_FIFO_UPDATE_THRESHOLD :1;      ///<BIT [7] ALERT_FIFO_UPDATE_THRESHOLD
        uint32_t CNT_SQ_HEAD_UPDATE          :1;      ///<BIT [8] CNT_SQ_HEAD_UPDATE
        uint32_t CNT_CQ_TAIL_UPDATE          :1;      ///<BIT [9] CNT_CQ_TAIL_UPDATE
        uint32_t CNT_CQ_FULL                 :1;      ///<BIT [10] CNT_CQ_FULL
        uint32_t CNT_CQ_EMPTY                :1;      ///<BIT [11] CNT_CQ_EMPTY
        uint32_t ALERT_FIFO_FULL_FC          :1;      ///<BIT [12] ALERT_FIFO_FULL_FC
        uint32_t ALERT_FIFO_EMPTY_FC         :1;      ///<BIT [13] ALERT_FIFO_EMPTY_FC
        uint32_t ALERT_FIFO_UPDATE_FC        :1;      ///<BIT [14] ALERT_FIFO_UPDATE_FC
        uint32_t ALERT_FIFO_UPDATE_THRESHOLD_FC :1;      ///<BIT [15] ALERT_FIFO_UPDATE_THRESHOLD_FC
        uint32_t TAA_AXI_ERROR               :1;      ///<BIT [16] TAA_AXI_ERROR
        uint32_t L2P_AXI_ERROR               :1;      ///<BIT [17] L2P_AXI_ERROR
        uint32_t FC_AXI_ERROR                :1;      ///<BIT [18] FC_AXI_ERROR
        uint32_t RESERVED                    :13;     ///<BIT [31:19] Reserved
    } b;
} QueueManagerIntrStatus_t;

/// @brief 0x8C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_HEAD_UPDATE_MSK          :1;      ///<BIT [0] SQ_HEAD_UPDATE_MSK
        uint32_t CQ_TAIL_UPDATE_MSK          :1;      ///<BIT [1] CQ_TAIL_UPDATE_MSK
        uint32_t CQ_FULL_MSK                 :1;      ///<BIT [2] CQ_FULL_MSK
        uint32_t CQ_EMPTY_MSK                :1;      ///<BIT [3] CQ_EMPTY_MSK
        uint32_t ALERT_FIFO_FULL_MSK         :1;      ///<BIT [4] ALERT_FIFO_FULL_MSK
        uint32_t ALERT_FIFO_EMPTY_MSK        :1;      ///<BIT [5] ALERT_FIFO_EMPTY_MSK
        uint32_t ALERT_FIFO_UPDATE_MSK       :1;      ///<BIT [6] ALERT_FIFO_UPDATE_MSK
        uint32_t ALERT_FIFO_UPDATE_THRESHOLD_MSK :1;      ///<BIT [7] ALERT_FIFO_UPDATE_THRESHOLD_MSK
        uint32_t CNT_SQ_HEAD_UPDATE_MSK      :1;      ///<BIT [8] CNT_SQ_HEAD_UPDATE_MSK
        uint32_t CNT_CQ_TAIL_UPDATE_MSK      :1;      ///<BIT [9] CNT_CQ_TAIL_UPDATE_MSK
        uint32_t CNT_CQ_FULL_MSK             :1;      ///<BIT [10] CNT_CQ_FULL_MSK
        uint32_t CNT_CQ_EMPTY_MSK            :1;      ///<BIT [11] CNT_CQ_EMPTY_MSK
        uint32_t ALERT_FIFO_FULL_FC_MSK      :1;      ///<BIT [12] ALERT_FIFO_FULL_FC_MSK
        uint32_t ALERT_FIFO_EMPTY_FC_MSK     :1;      ///<BIT [13] ALERT_FIFO_EMPTY_FC_MSK
        uint32_t ALERT_FIFO_UPDATE_FC_MSK    :1;      ///<BIT [14] ALERT_FIFO_UPDATE_FC_MSK
        uint32_t ALERT_FIFO_UPDATE_THRESHOLD_FC_MSK :1;      ///<BIT [15] ALERT_FIFO_UPDATE_THRESHOLD_FC_MSK
        uint32_t TAA_AXI_ERROR_MSK           :1;      ///<BIT [16] TAA_AXI_ERROR_MSK
        uint32_t L2P_AXI_ERROR_MSK           :1;      ///<BIT [17] L2P_AXI_ERROR_MSK
        uint32_t FC_AXI_ERROR_MSK            :1;      ///<BIT [18] FC_AXI_ERROR_MSK
        uint32_t RESERVED                    :13;     ///<BIT [31:19] Reserved
    } b;
} QueueManagerIntrStatusMask_t;

/// @brief 0x98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FIFO_SIZE                   :16;     ///<BIT [15:0] FIFO_SIZE
        uint32_t INT_THRESHOLD               :8;      ///<BIT [23:16] INT_THRESHOLD 
        uint32_t DIS_PTR_POST_ALERT_FIFO     :1;      ///<BIT [24] DIS_PTR_POST_ALERT_FIFO
        uint32_t RESERVED                    :7;      ///<BIT [31:25] Reserved
    } b;
} AlertMessageFifoAttr_t;

/// @brief 0x9C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ALERT_FIFO_FULL             :1;      ///<BIT [0] ALERT_FIFO_FULL
        uint32_t ALERT_FIFO_EMPTY            :1;      ///<BIT [1] ALERT_FIFO_EMPTY
        uint32_t RESERVED                    :30;     ///<BIT [31:2] Reserved
    } b;
} AlertFifoStatus_t;

/// @brief 0xB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TREATMENT_CNTER_NUM         :16;     ///<BIT [15:0] TREATMENT_CNTER_NUM
        uint32_t TICK_ENABLE                 :1;      ///<BIT [16] TICK_ENABLE
        uint32_t RESERVED                    :15;     ///<BIT [31:17] Reserved
    } b;
} TrtmntCounterAttr_t;

/// @brief 0xC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TREATMENT_CNTER_RESET       :1;      ///<BIT [0] TREATMENT_CNTER_RESET
        uint32_t TREATMENT_CNTER_PAUSE       :1;      ///<BIT [1] TREATMENT_CNTER_PAUSE
        uint32_t ALERT_FIFO_RESET            :1;      ///<BIT [2] ALERT_FIFO_RESET
        uint32_t ALERT_FIFO_PAUSE            :1;      ///<BIT [3] ALERT_FIFO_PAUSE
        uint32_t COM_COUNT_RESET             :1;      ///<BIT [4] COM_COUNT_RESET
        uint32_t COM_COUNT_PAUSE             :1;      ///<BIT [5] COM_COUNT_PAUSE
        uint32_t TAA_RESET                   :1;      ///<BIT [6] TAA_RESET
        uint32_t TAA_PAUSE                   :1;      ///<BIT [7] TAA_PAUSE
        uint32_t TAA_AXI_RESET               :1;      ///<BIT [8] TAA_AXI_RESET
        uint32_t TAA_ARB_RESET               :1;      ///<BIT [9] TAA_ARB_RESET
        uint32_t ADDRESS_LOAD                :1;      ///<BIT [10] ADDRESS_LOAD
        uint32_t RESERVED                    :21;     ///<BIT [31:11] Reserved
    } b;
} MiscellaneousControl_t;

/// @brief 0xE0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNT_SQ_SIZE                 :12;     ///<BIT [11:0] CNT_SQ_SIZE
        uint32_t CNT_DIS_PTR_POST_SQ_CQ      :1;      ///<BIT [12] CNT_DIS_PTR_POST_SQ_CQ
        uint32_t RESERVED_0                  :3;      ///<BIT [15:13] Reserved_0
        uint32_t CNT_CQ_SIZE                 :12;     ///<BIT [27:16] CNT_CQ_SIZE
        uint32_t RESERVED                    :4;      ///<BIT [31:28] Reserved
    } b;
} CounterUpdateQueueAttr_t;

/// @brief 0xE4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNT_SQ_TAIL_PTR             :16;     ///<BIT [15:0] CNT_SQ_TAIL_PTR
        uint32_t RESERVED                    :16;     ///<BIT [31:16] Reserved
    } b;
} CounterUpdateSubmissionQueueTailPointer_t;

/// @brief 0xE8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNT_SQ_HEAD_PTR             :16;     ///<BIT [15:0] CNT_SQ_HEAD_PTR
        uint32_t RESERVED                    :16;     ///<BIT [31:16] Reserved
    } b;
} CounterUpdateSubmissionQueueHeadPointer_t;

/// @brief 0xEC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNT_SQ_COUNT                :16;     ///<BIT [15:0] CNT_SQ_COUNT
        uint32_t CNT_SQ_FULL                 :1;      ///<BIT [16] CNT_SQ_FULL
        uint32_t CNT_SQ_EMPTY                :1;      ///<BIT [17] CNT_SQ_EMPTY
        uint32_t RESERVED                    :14;     ///<BIT [31:18] Reserved
    } b;
} CounterUpdateSubmissionQueueStatus_t;

/// @brief 0xF0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNT_CQ_TAIL_PTR             :16;     ///<BIT [15:0] CNT_CQ_TAIL_PTR
        uint32_t RESERVED                    :16;     ///<BIT [31:16] Reserved
    } b;
} CounterUpdateCompletionQueueTailPointer_t;

/// @brief 0xF4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNT_CQ_HEAD_PTR             :16;     ///<BIT [15:0] CNT_CQ_HEAD_PTR
        uint32_t RESERVED                    :16;     ///<BIT [31:16] Reserved
    } b;
} CounterUpdateCompletionQueueHeadPointer_t;

/// @brief 0x108
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FIFO_SIZE                   :16;     ///<BIT [15:0] FIFO_SIZE
        uint32_t INT_THRESHOLD               :8;      ///<BIT [23:16] INT_THRESHOLD 
        uint32_t DIS_PTR_POST_ALERT_FIFO     :1;      ///<BIT [24] DIS_PTR_POST_ALERT_FIFO
        uint32_t RESERVED                    :7;      ///<BIT [31:25] Reserved
    } b;
} FcAlertMessageFifoAttr_t;

/// @brief 0x10C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FC_ALERT_FIFO_FULL          :1;      ///<BIT [0] FC_ALERT_FIFO_FULL
        uint32_t FC_ALERT_FIFO_EMPTY         :1;      ///<BIT [1] FC_ALERT_FIFO_EMPTY
        uint32_t RESERVED                    :30;     ///<BIT [31:2] Reserved
    } b;
} FcAlertFifoStatus_t;

/// @brief 0x118
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t QUEUE_MANAGER_CHANNEL_SELECT :3;      ///<BIT [2:0] Queue_Manager_Channel_Select
        uint32_t TAA_SELECT                  :3;      ///<BIT [5:3] TAA_Select
        uint32_t QUEUE_MANAGER_SELECT        :1;      ///<BIT [6] Queue_Manager_Select
        uint32_t RESERVED                    :25;     ///<BIT [31:7] Reserved
    } b;
} TaaElaMuxSelect_t;

typedef struct
{
    uint32_t functionStatus0Reserved;                                       // 0x0 : Function_Status_0 / Function_Status_0
    uint32_t functionStatus1Reserved;                                       // 0x4 : Function_Status_1 / Function_Status_1
    uint32_t functionStatus2Reserved;                                       // 0x8 : Function_Status_2 / Function_Status_2
    uint32_t functionStatus3Reserved;                                       // 0xC : Function_Status_3 / Function_Status_3
    uint32_t functionStatus4Reserved;                                       // 0x10 : Function_Status_4 / Function_Status_4
    FunctionControl_t functionControl;                                      // 0x14 : Function_Control / Function_Control
    AxiCfg1_t axiCfg1[2];                                                   // 0x18 : AXI_Configuration_1 / AXI_Configuration_1
    uint32_t random0Address0RandAddr0;                                      // 0x20 : Random_0_Address_0 / Random_0_Address_0
    uint32_t random0Address1RandAddr1;                                      // 0x24 : Random_0_Address_1 / Random_0_Address_1
    uint32_t random0WriteDataRandWrData;                                    // 0x28 : Random_0_Write_Data / Random_0_Write_Data
    Random0Function_t random0Function;                                      // 0x2C : Random_0_Function / Random_0_Function
    Random0Status_t random0Status;                                          // 0x30 : Random_0_Status / Random_0_Status
    uint32_t random0ReadDataRandRdData;                                     // 0x34 : Random_0_Read_Data / Random_0_Read_Data
    uint32_t random0ExpectedDataRandExpData;                                // 0x38 : Random_0_Expected_Data / Random_0_Expected_Data
    uint8_t rsvd3c[4];                                                      // 0x3C : rsvd_3c / rsvd_3c
    uint32_t listAddress0LowListAddr0Low;                                   // 0x40 : List_Address_0_Low / List_Address_0_Low
    uint32_t listAddress1LowListAddr1Low;                                   // 0x44 : List_Address_1_Low / List_Address_1_Low
    uint32_t listAddress2LowListAddr2Low;                                   // 0x48 : List_Address_2_Low / List_Address_2_Low
    ListAddressExtendedField_t listAddressExtendedField;                    // 0x4C : List_Address_Extended_Field / List_Address_Extended_Field
    List0Function_t list0Function;                                          // 0x50 : List_0_Function / List_0_Function
    uint8_t rsvd54[4];                                                      // 0x54 : rsvd_54 / rsvd_54
    List0Count_t list0Count;                                                // 0x58 : List_0_Count / List_0_Count
    uint32_t list0StatusListStat;                                           // 0x5C : List_0_Status / List_0_Status
    uint32_t submissionQueueBaseAddressLowSqAddrLow;                        // 0x60 : Submission_Queue_Base_Address_Low / Submission_Queue_Base_Address_Low
    uint32_t submissionQueueBaseAddressHighSqAddrHigh;                      // 0x64 : Submission_Queue_Base_Address_High / Submission_Queue_Base_Address_High
    uint32_t completionQueueBaseAddressLowCqAddrLow;                        // 0x68 : Completion_Queue_Base_Address_Low / Completion_Queue_Base_Address_Low
    uint32_t completionQueueBaseAddressHighCqAddrHigh;                      // 0x6C : Completion_Queue_Base_Address_High / Completion_Queue_Base_Address_High
    QueueAttr_t queueAttr;                                                  // 0x70 : Queue_Attribute / Queue_Attribute
    SubmissionQueueTailPointer_t submissionQueueTailPointer;                // 0x74 : Submission_Queue_Tail_Pointer / Submission_Queue_Tail_Pointer
    SubmissionQueueHeadPointer_t submissionQueueHeadPointer;                // 0x78 : Submission_Queue_Head_Pointer / Submission_Queue_Head_Pointer
    SubmissionQueueStatus_t submissionQueueStatus;                          // 0x7C : Submission_Queue_Status / Submission_Queue_Status
    CompletionQueueTailPointer_t completionQueueTailPointer;                // 0x80 : Completion_Queue_Tail_Pointer / Completion_Queue_Tail_Pointer
    CompletionQueueHeadPointer_t completionQueueHeadPointer;                // 0x84 : Completion_Queue_Head_Pointer / Completion_Queue_Head_Pointer
    QueueManagerIntrStatus_t queueManagerIntrStatus;                        // 0x88 : Queue_Manager_Interrupt_Status / Queue_Manager_Interrupt_Status
    QueueManagerIntrStatusMask_t queueManagerIntrStatusMask;                // 0x8C : Queue_Manager_Interrupt_Status_Mask / Queue_Manager_Interrupt_Status_Mask
    uint32_t alertMessageFifoBaseAddressLowAlertFifoAddrLow;                // 0x90 : Alert_Message_FIFO_Base_Address_Low / Alert_Message_FIFO_Base_Address_Low
    uint32_t alertMessageFifoBaseAddressHighAlertFifoAddrHigh;              // 0x94 : Alert_Message_FIFO_Base_Address_High / Alert_Message_FIFO_Base_Address_High
    AlertMessageFifoAttr_t alertMessageFifoAttr;                            // 0x98 : Alert_Message_FIFO_Attribute / Alert_Message_FIFO_Attribute
    AlertFifoStatus_t alertFifoStatus;                                      // 0x9C : ALERT_FIFO_Status / ALERT_FIFO_Status
    uint32_t alertMessageFifoHeadPointerAlertFifoHeadPtr;                   // 0xA0 : Alert_Message_FIFO_Head_Pointer / Alert_Message_FIFO_Head_Pointer
    uint32_t alertMessageFifoTailPointerAlertFifoTailPtr;                   // 0xA4 : Alert_Message_FIFO_Tail_Pointer / Alert_Message_FIFO_Tail_Pointer
    uint8_t rsvdA8[8];                                                      // 0xA8 : rsvd_a8 / rsvd_a8
    TrtmntCounterAttr_t trtmntCounterAttr;                                  // 0xB0 : Treatment_Counter_Attribute / Treatment_Counter_Attribute
    uint32_t trtmntCounterBaseAddressLowTrCounterAddrLow;                   // 0xB4 : Treatment_Counter_Base_Address_Low / Treatment_Counter_Base_Address_Low
    uint32_t trtmntCounterBaseAddressHighTrCounterAddrHigh;                 // 0xB8 : Treatment_Counter_Base_Address_High / Treatment_Counter_Base_Address_High
    uint8_t rsvdBc[4];                                                      // 0xBC : rsvd_bc / rsvd_bc
    uint32_t tickValueHigh;                                                 // 0xC0 : TICK_Value_High / TICK_Value_High
    uint32_t tickValueLow;                                                  // 0xC4 : TICK_Value_Low / TICK_Value_Low
    MiscellaneousControl_t miscellaneousControl;                            // 0xC8 : Miscellaneous_Control / Miscellaneous_Control
    uint8_t rsvdCc[4];                                                      // 0xCC : rsvd_cc / rsvd_cc
    uint32_t counterUpdateSubmissionQueueBaseAddressLowCntSqAddrLow;        // 0xD0 : Counter_Update_Submission_Queue_Base_Address_Low / Counter Update Submission_Queue_Base_Address_Low
    uint32_t counterUpdateSubmissionQueueBaseAddressHighCntSqAddrHigh;      // 0xD4 : Counter_Update_Submission_Queue_Base_Address_High / Counter_Update_Submission_Queue_Base_Address_High
    uint32_t counterUpdateCompletionQueueBaseAddressLowCntCqAddrLow;        // 0xD8 : Counter_Update_Completion_Queue_Base_Address_Low / Counter_Update_Completion_Queue_Base_Address_Low
    uint32_t counterUpdateCompletionQueueBaseAddressHighCntCqAddrHigh;      // 0xDC : Counter_Update_Completion_Queue_Base_Address_High / Counter_Update_Completion_Queue_Base_Address_High
    CounterUpdateQueueAttr_t counterUpdateQueueAttr;                        // 0xE0 : Counter_Update_Queue_Attribute / Counter_Update_Queue_Attribute
    CounterUpdateSubmissionQueueTailPointer_t counterUpdateSubmissionQueueTailPointer;// 0xE4 : Counter_Update_Submission_Queue_Tail_Pointer / Counter_Update_Submission_Queue_Tail_Pointer
    CounterUpdateSubmissionQueueHeadPointer_t counterUpdateSubmissionQueueHeadPointer;// 0xE8 : Counter_Update_Submission_Queue_Head_Pointer / Counter_Update_Submission_Queue_Head_Pointer
    CounterUpdateSubmissionQueueStatus_t counterUpdateSubmissionQueueStatus;// 0xEC : Counter_Update_Submission_Queue_Status / Counter_Update_Submission_Queue_Status
    CounterUpdateCompletionQueueTailPointer_t counterUpdateCompletionQueueTailPointer;// 0xF0 : Counter_Update_Completion_Queue_Tail_Pointer / Counter_Update_Completion_Queue_Tail_Pointer
    CounterUpdateCompletionQueueHeadPointer_t counterUpdateCompletionQueueHeadPointer;// 0xF4 : Counter_Update_Completion_Queue_Head_Pointer / Counter_Update_Completion_Queue_Head_Pointer
    uint8_t rsvdF8[8];                                                      // 0xF8 : rsvd_f8 / rsvd_f8
    uint32_t fcAlertMessageFifoBaseAddressLowFcAlertFifoAddrLow;            // 0x100 : FC_Alert_Message_FIFO_Base_Address_Low / FC_Alert_Message_FIFO_Base_Address_Low
    uint32_t fcAlertMessageFifoBaseAddressHighFcAlertFifoAddrHigh;          // 0x104 : FC_Alert_Message_FIFO_Base_Address_High / FC_Alert_Message_FIFO_Base_Address_High
    FcAlertMessageFifoAttr_t fcAlertMessageFifoAttr;                        // 0x108 : FC_Alert_Message_FIFO_Attribute / FC_Alert_Message_FIFO_Attribute
    FcAlertFifoStatus_t fcAlertFifoStatus;                                  // 0x10C : FC_ALERT_FIFO_Status / FC_ALERT_FIFO_Status
    uint32_t fcAlertMessageFifoHeadPointerFcAlertFifoHeadPtr;               // 0x110 : FC_Alert_Message_FIFO_Head_Pointer / FC_Alert_Message_FIFO_Head_Pointer
    uint32_t fcAlertMessageFifoTailPointerFcAlertFifoTailPtr;               // 0x114 : FC_Alert_Message_FIFO_Tail_Pointer / FC_Alert_Message_FIFO_Tail_Pointer
    TaaElaMuxSelect_t taaElaMuxSelect;                                      // 0x118 : TAA_ELA_Mux_Select / TAA_ELA_Mux_Select
} Taa_t;

COMPILE_ASSERT(offsetof(Taa_t,functionStatus0Reserved)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,functionStatus1Reserved)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,functionStatus2Reserved)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,functionStatus3Reserved)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,functionStatus4Reserved)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,functionControl)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,random0Address0RandAddr0)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,random0Address1RandAddr1)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,random0WriteDataRandWrData)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,random0Function)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,random0Status)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,random0ReadDataRandRdData)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,random0ExpectedDataRandExpData)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,listAddress0LowListAddr0Low)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,listAddress1LowListAddr1Low)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,listAddress2LowListAddr2Low)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,listAddressExtendedField)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,list0Function)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,list0Count)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,list0StatusListStat)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,submissionQueueBaseAddressLowSqAddrLow)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,submissionQueueBaseAddressHighSqAddrHigh)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,completionQueueBaseAddressLowCqAddrLow)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,completionQueueBaseAddressHighCqAddrHigh)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,queueAttr)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,submissionQueueTailPointer)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,submissionQueueHeadPointer)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,submissionQueueStatus)==0x7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,completionQueueTailPointer)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,completionQueueHeadPointer)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,queueManagerIntrStatus)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,queueManagerIntrStatusMask)==0x8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,alertMessageFifoBaseAddressLowAlertFifoAddrLow)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,alertMessageFifoBaseAddressHighAlertFifoAddrHigh)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,alertMessageFifoAttr)==0x98,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,alertFifoStatus)==0x9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,alertMessageFifoHeadPointerAlertFifoHeadPtr)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,alertMessageFifoTailPointerAlertFifoTailPtr)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,trtmntCounterAttr)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,trtmntCounterBaseAddressLowTrCounterAddrLow)==0xB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,trtmntCounterBaseAddressHighTrCounterAddrHigh)==0xB8,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,tickValueHigh)==0xC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,tickValueLow)==0xC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,miscellaneousControl)==0xC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,counterUpdateSubmissionQueueBaseAddressLowCntSqAddrLow)==0xD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,counterUpdateSubmissionQueueBaseAddressHighCntSqAddrHigh)==0xD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,counterUpdateCompletionQueueBaseAddressLowCntCqAddrLow)==0xD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,counterUpdateCompletionQueueBaseAddressHighCntCqAddrHigh)==0xDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,counterUpdateQueueAttr)==0xE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,counterUpdateSubmissionQueueTailPointer)==0xE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,counterUpdateSubmissionQueueHeadPointer)==0xE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,counterUpdateSubmissionQueueStatus)==0xEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,counterUpdateCompletionQueueTailPointer)==0xF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,counterUpdateCompletionQueueHeadPointer)==0xF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,fcAlertMessageFifoBaseAddressLowFcAlertFifoAddrLow)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,fcAlertMessageFifoBaseAddressHighFcAlertFifoAddrHigh)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,fcAlertMessageFifoAttr)==0x108,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,fcAlertFifoStatus)==0x10C,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,fcAlertMessageFifoHeadPointerFcAlertFifoHeadPtr)==0x110,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,fcAlertMessageFifoTailPointerFcAlertFifoTailPtr)==0x114,"check register structure offset");
COMPILE_ASSERT(offsetof(Taa_t,taaElaMuxSelect)==0x118,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Taa_t rTaa; ///< 0xF3530000
