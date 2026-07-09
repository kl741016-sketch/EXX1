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
//! @brief IPCC Registers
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
        uint32_t CQ_WPTR                     :10;     ///<BIT [9:0] CQ_WPTR
        uint32_t IPCC_Q0_CQ_WPTR_RSVD        :22;     ///<BIT [31:10] IPCC_Q0_CQ_WPTR_RSVD
    } b;
} IpccQ0CqWptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_SIZE                     :3;      ///<BIT [2:0] SQ_SIZE
        uint32_t IPCC_Q0_SQ_SIZE_RSVD        :29;     ///<BIT [31:3] IPCC_Q0_SQ_SIZE_RSVD
    } b;
} IpccQ0SqSize_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EMPTY                       :1;      ///<BIT [0] Empty
        uint32_t FULL                        :1;      ///<BIT [1] Full
        uint32_t IPCC_Q0_CQ_STT_RSVD         :30;     ///<BIT [31:2] IPCC_Q0_CQ_STT_RSVD
    } b;
} IpccQ0CqStt_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POINTER_POSTING_ENABLE      :1;      ///<BIT [0] Pointer_Posting_enable
        uint32_t IPCC_Q1FE_SQ_CFG_RSVD       :31;     ///<BIT [31:1] IPCC_Q1fe_SQ_CFG_RSVD
    } b;
} IpccQ1feSqCfg_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESET                       :1;      ///<BIT [0] Reset
        uint32_t IPCC_Q0_CQ_CTRL_RSVD        :31;     ///<BIT [31:1] IPCC_Q0_CQ_CTRL_RSVD
    } b;
} IpccQ0CqCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_WPTR                     :10;     ///<BIT [9:0] SQ_WPTR
        uint32_t IPCC_Q0_SQ_WPTR_RSVD        :22;     ///<BIT [31:10] IPCC_Q0_SQ_WPTR_RSVD
    } b;
} IpccQ0SqWptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_SIZE                     :3;      ///<BIT [2:0] CQ_SIZE
        uint32_t IPCC_Q0_CQ_SIZE_RSVD        :29;     ///<BIT [31:3] IPCC_Q0_CQ_SIZE_RSVD
    } b;
} IpccQ0CqSize_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_CMDCOMPLT_INT_EN         :1;      ///<BIT [0] SQ_CMDCOMPLT_INT_EN
        uint32_t IPCC_Q1FE_SQ_CMDCOMPLT_INT_EN_RSVD :31;     ///<BIT [31:1] IPCC_Q1fe_SQ_CMDCOMPLT_INT_EN_RSVD
    } b;
} IpccQ1feSqCmdcompltIntEn_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_RPTR                     :10;     ///<BIT [9:0] CQ_RPTR
        uint32_t IPCC_Q1FE_CQ_RPTR_RSVD      :22;     ///<BIT [31:10] IPCC_Q1fe_CQ_RPTR_RSVD
    } b;
} IpccQ1feCqRptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_CMDCOMPLT_INT_EN         :1;      ///<BIT [0] CQ_CMDCOMPLT_INT_EN
        uint32_t IPCC_Q1FF_CQ_CMDCOMPLT_INT_EN_RSVD :31;     ///<BIT [31:1] IPCC_Q1ff_CQ_CMDCOMPLT_INT_EN_RSVD
    } b;
} IpccQ1ffCqCmdcompltIntEn_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POINTER_POSTING_ENABLE      :1;      ///<BIT [0] Pointer_Posting_Enable
        uint32_t IPCC_Q1FE_CQ_CFG_RSVD       :31;     ///<BIT [31:1] IPCC_Q1fe_CQ_CFG_RSVD
    } b;
} IpccQ1feCqCfg_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EMPTY                       :1;      ///<BIT [0] Empty
        uint32_t FULL                        :1;      ///<BIT [1] Full
        uint32_t IPCC_Q0_SQ_STT_RSVD         :30;     ///<BIT [31:2] IPCC_Q0_SQ_STT_RSVD
    } b;
} IpccQ0SqStt_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESET                       :1;      ///<BIT [0] Reset
        uint32_t IPCC_Q0_SQ_CTRL_RSVD        :31;     ///<BIT [31:1] IPCC_Q0_SQ_CTRL_RSVD
    } b;
} IpccQ0SqCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POINTER_POSTING_ENABLE      :1;      ///<BIT [0] Pointer_Posting_Enable
        uint32_t IPCC_Q1FF_CQ_CFG_RSVD       :31;     ///<BIT [31:1] IPCC_Q1ff_CQ_CFG_RSVD
    } b;
} IpccQ1ffCqCfg_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EMPTY                       :1;      ///<BIT [0] Empty
        uint32_t FULL                        :1;      ///<BIT [1] Full
        uint32_t IPCC_Q1FE_SQ_STT_RSVD       :30;     ///<BIT [31:2] IPCC_Q1fe_SQ_STT_RSVD
    } b;
} IpccQ1feSqStt_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DDR_WINDOW0_RSVD            :13;     ///<BIT [12:0] DDR_WINDOW0_RSVD
        uint32_t DDR_WINDOW0                 :19;     ///<BIT [31:13] DDR_WINDOW0
    } b;
} DdrWindow0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESET                       :1;      ///<BIT [0] Reset
        uint32_t IPCC_Q1FE_SQ_CTRL_RSVD      :31;     ///<BIT [31:1] IPCC_Q1fe_SQ_CTRL_RSVD
    } b;
} IpccQ1feSqCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESET                       :1;      ///<BIT [0] Reset
        uint32_t IPCC_Q1FE_CQ_CTRL_RSVD      :31;     ///<BIT [31:1] IPCC_Q1fe_CQ_CTRL_RSVD
    } b;
} IpccQ1feCqCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MQ_BASE_ADDR                :18;     ///<BIT [17:0] MQ_BASE_ADDR
        uint32_t MQ_LOCATION                 :4;      ///<BIT [21:18] MQ_LOCATION
        uint32_t IPCC_Q0_MQ_BADDR_RSVD       :10;     ///<BIT [31:22] IPCC_Q0_MQ_BADDR_RSVD
    } b;
} IpccQ0MqBaddr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MQ_SIZE                     :3;      ///<BIT [2:0] MQ_SIZE
        uint32_t IPCC_Q0_MQ_SIZE_RSVD        :29;     ///<BIT [31:3] IPCC_Q0_MQ_SIZE_RSVD
    } b;
} IpccQ0MqSize_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EMPTY                       :1;      ///<BIT [0] Empty
        uint32_t FULL                        :1;      ///<BIT [1] Full
        uint32_t IPCC_Q1FE_CQ_STT_RSVD       :30;     ///<BIT [31:2] IPCC_Q1fe_CQ_STT_RSVD
    } b;
} IpccQ1feCqStt_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_RPTR                     :10;     ///<BIT [9:0] SQ_RPTR
        uint32_t IPCC_Q0_SQ_RPTR_RSVD        :22;     ///<BIT [31:10] IPCC_Q0_SQ_RPTR_RSVD
    } b;
} IpccQ0SqRptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_RPTR                     :10;     ///<BIT [9:0] CQ_RPTR
        uint32_t IPCC_Q0_CQ_RPTR_RSVD        :22;     ///<BIT [31:10] IPCC_Q0_CQ_RPTR_RSVD
    } b;
} IpccQ0CqRptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_CMDCOMPLT_INT_EN         :1;      ///<BIT [0] SQ_CMDCOMPLT_INT_EN
        uint32_t IPCC_Q0_SQ_CMDCOMPLT_INT_EN_RSVD :31;     ///<BIT [31:1] IPCC_Q0_SQ_CMDCOMPLT_INT_EN_RSVD
    } b;
} IpccQ0SqCmdcompltIntEn_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_WPTR                     :10;     ///<BIT [9:0] CQ_WPTR
        uint32_t IPCC_Q1FE_CQ_WPTR_RSVD      :22;     ///<BIT [31:10] IPCC_Q1fe_CQ_WPTR_RSVD
    } b;
} IpccQ1feCqWptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_SIZE                     :3;      ///<BIT [2:0] CQ_SIZE
        uint32_t IPCC_Q1FE_CQ_SIZE_RSVD      :29;     ///<BIT [31:3] IPCC_Q1fe_CQ_SIZE_RSVD
    } b;
} IpccQ1feCqSize_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESET                       :1;      ///<BIT [0] Reset
        uint32_t IPCC_Q1FF_CQ_CTRL_RSVD      :31;     ///<BIT [31:1] IPCC_Q1ff_CQ_CTRL_RSVD
    } b;
} IpccQ1ffCqCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_SIZE                     :3;      ///<BIT [2:0] SQ_SIZE
        uint32_t IPCC_Q1FF_SQ_SIZE_RSVD      :29;     ///<BIT [31:3] IPCC_Q1ff_SQ_SIZE_RSVD
    } b;
} IpccQ1ffSqSize_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EMPTY                       :1;      ///<BIT [0] Empty
        uint32_t FULL                        :1;      ///<BIT [1] Full
        uint32_t IPCC_Q1FF_CQ_STT_RSVD       :30;     ///<BIT [31:2] IPCC_Q1ff_CQ_STT_RSVD
    } b;
} IpccQ1ffCqStt_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_WPTR                     :10;     ///<BIT [9:0] SQ_WPTR
        uint32_t IPCC_Q1FE_SQ_WPTR_RSVD      :22;     ///<BIT [31:10] IPCC_Q1fe_SQ_WPTR_RSVD
    } b;
} IpccQ1feSqWptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_RPTR                     :10;     ///<BIT [9:0] SQ_RPTR
        uint32_t IPCC_Q1FF_SQ_RPTR_RSVD      :22;     ///<BIT [31:10] IPCC_Q1ff_SQ_RPTR_RSVD
    } b;
} IpccQ1ffSqRptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_BASE_ADDR                :18;     ///<BIT [17:0] CQ_BASE_ADDR
        uint32_t CQ_LOCATION                 :4;      ///<BIT [21:18] CQ_LOCATION
        uint32_t IPCC_Q1FF_CQ_BADDR_RSVD     :10;     ///<BIT [31:22] IPCC_Q1ff_CQ_BADDR_RSVD
    } b;
} IpccQ1ffCqBaddr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_WPTR                     :10;     ///<BIT [9:0] CQ_WPTR
        uint32_t IPCC_Q1FF_CQ_WPTR_RSVD      :22;     ///<BIT [31:10] IPCC_Q1ff_CQ_WPTR_RSVD
    } b;
} IpccQ1ffCqWptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POINTER_POSTING_ENABLE      :1;      ///<BIT [0] Pointer_Posting_Enable
        uint32_t IPCC_Q0_CQ_CFG_RSVD         :31;     ///<BIT [31:1] IPCC_Q0_CQ_CFG_RSVD
    } b;
} IpccQ0CqCfg_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_BASE_ADDR                :18;     ///<BIT [17:0] SQ_BASE_ADDR
        uint32_t SQ_LOCATION                 :4;      ///<BIT [21:18] SQ_LOCATION
        uint32_t IPCC_Q1FF_SQ_BADDR_RSVD     :10;     ///<BIT [31:22] IPCC_Q1ff_SQ_BADDR_RSVD
    } b;
} IpccQ1ffSqBaddr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESET                       :1;      ///<BIT [0] Reset
        uint32_t IPCC_Q1FF_SQ_CTRL_RSVD      :31;     ///<BIT [31:1] IPCC_Q1ff_SQ_CTRL_RSVD
    } b;
} IpccQ1ffSqCtrl_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EMPTY                       :1;      ///<BIT [0] Empty
        uint32_t FULL                        :1;      ///<BIT [1] Full
        uint32_t IPCC_Q1FF_SQ_STT_RSVD       :30;     ///<BIT [31:2] IPCC_Q1ff_SQ_STT_RSVD
    } b;
} IpccQ1ffSqStt_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_SIZE                     :3;      ///<BIT [2:0] SQ_SIZE
        uint32_t IPCC_Q1FE_SQ_SIZE_RSVD      :29;     ///<BIT [31:3] IPCC_Q1fe_SQ_SIZE_RSVD
    } b;
} IpccQ1feSqSize_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_BASE_ADDR                :18;     ///<BIT [17:0] CQ_BASE_ADDR
        uint32_t CQ_LOCATION                 :4;      ///<BIT [21:18] CQ_LOCATION
        uint32_t IPCC_Q1FE_CQ_BADDR_RSVD     :10;     ///<BIT [31:22] IPCC_Q1fe_CQ_BADDR_RSVD
    } b;
} IpccQ1feCqBaddr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_BASE_ADDR                :18;     ///<BIT [17:0] SQ_BASE_ADDR
        uint32_t SQ_LOCATION                 :4;      ///<BIT [21:18] SQ_LOCATION
        uint32_t IPCC_Q0_SQ_BADDR_RSVD       :10;     ///<BIT [31:22] IPCC_Q0_SQ_BADDR_RSVD
    } b;
} IpccQ0SqBaddr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MQ_RD_PTR                   :12;     ///<BIT [11:0] MQ_RD_PTR
        uint32_t IPCC_Q0_MQ_RPTR_RSVD        :20;     ///<BIT [31:12] IPCC_Q0_MQ_RPTR_RSVD
    } b;
} IpccQ0MqRptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_CMDCOMPLT_INT_EN         :1;      ///<BIT [0] SQ_CMDCOMPLT_INT_EN
        uint32_t IPCC_Q1FF_SQ_CMDCOMPLT_INT_EN_RSVD :31;     ///<BIT [31:1] IPCC_Q1ff_SQ_CMDCOMPLT_INT_EN_RSVD
    } b;
} IpccQ1ffSqCmdcompltIntEn_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_CMDCOMPLT_INT_EN         :1;      ///<BIT [0] CQ_CMDCOMPLT_INT_EN
        uint32_t IPCC_Q1FE_CQ_CMDCOMPLT_INT_EN_RSVD :31;     ///<BIT [31:1] IPCC_Q1fe_CQ_CMDCOMPLT_INT_EN_RSVD
    } b;
} IpccQ1feCqCmdcompltIntEn_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_RPTR                     :10;     ///<BIT [9:0] SQ_RPTR
        uint32_t IPCC_Q1FE_SQ_RPTR_RSVD      :22;     ///<BIT [31:10] IPCC_Q1fe_SQ_RPTR_RSVD
    } b;
} IpccQ1feSqRptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_WPTR                     :10;     ///<BIT [9:0] SQ_WPTR
        uint32_t IPCC_Q1FF_SQ_WPTR_RSVD      :22;     ///<BIT [31:10] IPCC_Q1ff_SQ_WPTR_RSVD
    } b;
} IpccQ1ffSqWptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POINTER_POSTING_ENABLE      :1;      ///<BIT [0] Pointer_Posting_enable
        uint32_t IPCC_Q1FF_SQ_CFG_RSVD       :31;     ///<BIT [31:1] IPCC_Q1ff_SQ_CFG_RSVD
    } b;
} IpccQ1ffSqCfg_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SQ_BASE_ADDR                :18;     ///<BIT [17:0] SQ_BASE_ADDR
        uint32_t SQ_LOCATION                 :4;      ///<BIT [21:18] SQ_LOCATION
        uint32_t IPCC_Q1FE_SQ_BADDR_RSVD     :10;     ///<BIT [31:22] IPCC_Q1fe_SQ_BADDR_RSVD
    } b;
} IpccQ1feSqBaddr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_CMDCOMPLT_INT_EN         :1;      ///<BIT [0] CQ_CMDCOMPLT_INT_EN
        uint32_t IPCC_Q0_CQ_CMDCOMPLT_INT_EN_RSVD :31;     ///<BIT [31:1] IPCC_Q0_CQ_CMDCOMPLT_INT_EN_RSVD
    } b;
} IpccQ0CqCmdcompltIntEn_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_BASE_ADDR                :18;     ///<BIT [17:0] CQ_BASE_ADDR
        uint32_t CQ_LOCATION                 :4;      ///<BIT [21:18] CQ_LOCATION
        uint32_t IPCC_Q0_CQ_BADDR_RSVD       :10;     ///<BIT [31:22] IPCC_Q0_CQ_BADDR_RSVD
    } b;
} IpccQ0CqBaddr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_RPTR                     :10;     ///<BIT [9:0] CQ_RPTR
        uint32_t IPCC_Q1FF_CQ_RPTR_RSVD      :22;     ///<BIT [31:10] IPCC_Q1ff_CQ_RPTR_RSVD
    } b;
} IpccQ1ffCqRptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IPCC_DEF0_ENG_ASIL          :28;     ///<BIT [27:0] IPCC_DEF0_ENG_ASIL
        uint32_t IPCC_DEF0_ENG_ASIL_RSVD     :4;      ///<BIT [31:28] IPCC_DEF0_ENG_ASIL_RSVD
    } b;
} IpccDef0EngAsil_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IDS_WINDOW0_RSVD            :13;     ///<BIT [12:0] IDS_WINDOW0_RSVD
        uint32_t IDS_WINDOW0                 :19;     ///<BIT [31:13] IDS_WINDOW0
    } b;
} IdsWindow0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MQ_WR_PTR                   :12;     ///<BIT [11:0] MQ_WR_PTR
        uint32_t IPCC_Q0_MQ_WPTR_RSVD        :20;     ///<BIT [31:12] IPCC_Q0_MQ_WPTR_RSVD
    } b;
} IpccQ0MqWptr_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t POINTER_POSTING_ENABLE      :1;      ///<BIT [0] Pointer_Posting_enable
        uint32_t IPCC_Q0_SQ_CFG_RSVD         :31;     ///<BIT [31:1] IPCC_Q0_SQ_CFG_RSVD
    } b;
} IpccQ0SqCfg_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CQ_SIZE                     :3;      ///<BIT [2:0] CQ_SIZE
        uint32_t IPCC_Q1FF_CQ_SIZE_RSVD      :29;     ///<BIT [31:3] IPCC_Q1ff_CQ_SIZE_RSVD
    } b;
} IpccQ1ffCqSize_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IPCC_ENABLE                 :1;      ///<BIT [0] IPCC_ENABLE
        uint32_t IPCC_STOP                   :1;      ///<BIT [1] IPCC_STOP
        uint32_t SRAM_INIT_DONE              :1;      ///<BIT [2] SRAM_INIT_DONE
        uint32_t IPCC_CTRL_RSVD              :29;     ///<BIT [31:3] IPCC_CTRL_RSVD
    } b;
} IpccCtrl_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IPCC_LPDEF_ENG_ASIL         :28;     ///<BIT [27:0] IPCC_LPDEF_ENG_ASIL
        uint32_t IPCC_LPDEF_ENG_ASIL_RSVD    :4;      ///<BIT [31:28] IPCC_LPDEF_ENG_ASIL_RSVD
    } b;
} IpccLpdefEngAsil_t;

/// @brief 0x140
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IPCC_MEMINF_RSVD2           :11;     ///<BIT [10:0] IPCC_MEMINF_RSVD2
        uint32_t DEBUG_QUALIFIER             :4;      ///<BIT [14:11] DEBUG_QUALIFIER
        uint32_t RSVD_15_18                  :4;      ///<BIT [18:15] PARITY_FLIP_EN
        uint32_t MC_IPCC_RESET               :1;      ///<BIT [19] MC_IPCC_RESET
        uint32_t RTSEL_256                   :2;      ///<BIT [21:20] RTSEL_256
        uint32_t WTSEL_256                   :2;      ///<BIT [23:22] WTSEL_256
        uint32_t DYNC_CEB                    :1;      ///<BIT [24] DYNC_CEB
        uint32_t IPCC_MEMINF_RSVD1           :1;      ///<BIT [25] IPCC_MEMINF_RSVD1
        uint32_t PUDELAY                     :2;      ///<BIT [27:26] PUDELAY
        uint32_t RTSEL_512                   :2;      ///<BIT [29:28] RTSEL_512
        uint32_t WTSEL_512                   :2;      ///<BIT [31:30] WTSEL_512
    } b;
} IpccMeminf_t;

/// @brief 0x154
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MCOD_Q0_SEL                 :2;      ///<BIT [1:0] mcod_q0_sel
        uint32_t MCOD_Q1_SEL                 :2;      ///<BIT [3:2] mcod_q1_sel
        uint32_t MCOD_Q2_SEL                 :2;      ///<BIT [5:4] mcod_q2_sel
        uint32_t MCOD_Q3_SEL                 :2;      ///<BIT [7:6] mcod_q3_sel
        uint32_t MCOD_BUS_ERROR_INJECT       :1;      ///<BIT [8] mcod_bus_error_inject
        uint32_t IPCC_BUS_ERROR_INJECT       :1;      ///<BIT [9] ipcc_bus_error_inject
        uint32_t MCOD_Q_SEL_RSVD             :22;     ///<BIT [31:10] MCOD_Q_SEL_RSVD
    } b;
} McodQSel_t;

/// @brief 0x158
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SEL_MONITOR_BUS             :4;      ///<BIT [3:0] sel_monitor_bus
        uint32_t SEL_MONITOR_BLK             :4;      ///<BIT [7:4] sel_monitor_blk
        uint32_t SEL_IPCC_ENG                :8;      ///<BIT [15:8] sel_ipcc_eng
        uint32_t IPCC_DEBUG_CTRL_RSVD        :16;     ///<BIT [31:16] IPCC_DEBUG_CTRL_RSVD
    } b;
} IpccDebugCtrl_t;

/// @brief 0x160
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IPCC_BUS_MASK               :24;     ///<BIT [23:0] IPCC_BUS_MASK
        uint32_t IPCC_BUS_MASK_RSVD          :8;      ///<BIT [31:24] IPCC_BUS_MASK_RSVD
    } b;
} IpccBusMask_t;

/// @brief 0x164
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IPCC_CMDCOMPLT_MASK         :12;     ///<BIT [11:0] IPCC_CMDCOMPLT_MASK
        uint32_t IPCC_CMDCOMPLT_MASK_RSVD    :20;     ///<BIT [31:12] IPCC_CMDCOMPLT_MASK_RSVD
    } b;
} IpccCmdcompltMask_t;

/// @brief 0x168
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IPCC_INTR_CLR               :30;     ///<BIT [29:0] IPCC_INTR_CLR
        uint32_t IPCC_INTR_CLR_RSVD          :2;      ///<BIT [31:30] IPCC_INTR_CLR_RSVD
    } b;
} IpccIntrClr_t;

/// @brief 0x16C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IPCC_INTR                   :30;     ///<BIT [29:0] IPCC_INTR
        uint32_t IPCC_INTR_STATUS_RSVD       :2;      ///<BIT [31:30] IPCC_INTR_STATUS_RSVD
    } b;
} IpccIntrStatus_t;

/// @brief 0x180
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IPCC_DBE_INTR_MASK          :12;     ///<BIT [11:0] ipcc_dbe_intr_mask
        uint32_t IPCC_DBE_INTR_MASK_RSVD     :19;     ///<BIT [30:12] IPCC_DBE_INTR_MASK_RSVD
        uint32_t IPCC_DISABLE_ECC            :1;      ///<BIT [31] ipcc_disable_ecc
    } b;
} IpccDbeIntrMask_t;

/// @brief 0x184
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IPCC_DBE_LHITM2             :2;      ///<BIT [1:0] ipcc_dbe_lhitm2
        uint32_t IPCC_DBE_LHITM5             :2;      ///<BIT [3:2] ipcc_dbe_lhitm5
        uint32_t IPCC_DBE_HITM2              :2;      ///<BIT [5:4] ipcc_dbe_hitm2
        uint32_t IPCC_DBE_HITM5              :2;      ///<BIT [7:6] ipcc_dbe_hitm5
        uint32_t IPCC_DBE_CLR_LHIT           :1;      ///<BIT [8] ipcc_dbe_clr_lhit
        uint32_t IPCC_DBE_CLR_HIT            :1;      ///<BIT [9] ipcc_dbe_clr_hit
        uint32_t IPCC_DBE_CTRL_INFO_RSVD     :4;      ///<BIT [13:10] IPCC_DBE_CTRL_INFO_RSVD
        uint32_t IPCC_DBE_FLIP_EN            :2;      ///<BIT [15:14] ipcc_dbe_flip_en
        uint32_t IPCC_DBE_CNTR               :16;     ///<BIT [31:16] ipcc_dbe_cntr
    } b;
} IpccDbeCtrlInfo_t;

/// @brief 0x188
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IPCC_SBE_INTR_MASK          :12;     ///<BIT [11:0] ipcc_sbe_intr_mask
        uint32_t IPCC_SBE_INTR_MASK_RSVD     :4;      ///<BIT [15:12] IPCC_SBE_INTR_MASK_RSVD
        uint32_t IPCC_SBE_CNTR_INTR          :16;     ///<BIT [31:16] ipcc_sbe_cntr_intr
    } b;
} IpccSbeIntrMask_t;

/// @brief 0x18C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IPCC_SBE_LHITM2             :2;      ///<BIT [1:0] ipcc_sbe_lhitm2
        uint32_t IPCC_SBE_LHITM5             :2;      ///<BIT [3:2] ipcc_sbe_lhitm5
        uint32_t IPCC_SBE_HITM2              :2;      ///<BIT [5:4] ipcc_sbe_hitm2
        uint32_t IPCC_SBE_HITM5              :2;      ///<BIT [7:6] ipcc_sbe_hitm5
        uint32_t IPCC_SBE_CLR_LHIT           :1;      ///<BIT [8] ipcc_sbe_clr_lhit
        uint32_t IPCC_SBE_CLR_HIT            :1;      ///<BIT [9] ipcc_sbe_clr_hit
        uint32_t IPCC_SBE_CTRL_INFO_RSVD     :4;      ///<BIT [13:10] IPCC_SBE_CTRL_INFO_RSVD
        uint32_t IPCC_SBE_FLIP_EN            :2;      ///<BIT [15:14] ipcc_sbe_flip_en
        uint32_t IPCC_SBE_CNTR               :16;     ///<BIT [31:16] ipcc_sbe_cntr
    } b;
} IpccSbeCtrlInfo_t;

/// @brief 0x1B0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IPCC_ECC_DATA               :16;     ///<BIT [15:0] ipcc_ecc_data
        uint32_t IPCC_ECC_QID                :10;     ///<BIT [25:16] ipcc_ecc_qid
        uint32_t IPCC_ECC_QID_RSVD           :6;      ///<BIT [31:26] IPCC_ECC_QID_RSVD
    } b;
} IpccEccQid_t;

/// @brief 0x1FF48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MQ_BASE_ADDR                :18;     ///<BIT [17:0] MQ_BASE_ADDR
        uint32_t MQ_LOCATION                 :4;      ///<BIT [21:18] MQ_LOCATION
        uint32_t IPCC_Q1FE_MQ_BADDR_RSVD     :10;     ///<BIT [31:22] IPCC_Q1fe_MQ_BADDR_RSVD
    } b;
} IpccQ1feMqBaddr_t;

/// @brief 0x1FF4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MQ_SIZE                     :3;      ///<BIT [2:0] MQ_SIZE
        uint32_t IPCC_Q1FE_MQ_SIZE_RSVD      :29;     ///<BIT [31:3] IPCC_Q1fe_MQ_SIZE_RSVD
    } b;
} IpccQ1feMqSize_t;

/// @brief 0x1FF50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MQ_WR_PTR                   :12;     ///<BIT [11:0] MQ_WR_PTR
        uint32_t IPCC_Q1FE_MQ_WPTR_RSVD      :20;     ///<BIT [31:12] IPCC_Q1fe_MQ_WPTR_RSVD
    } b;
} IpccQ1feMqWptr_t;

/// @brief 0x1FF54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MQ_RD_PTR                   :12;     ///<BIT [11:0] MQ_RD_PTR
        uint32_t IPCC_Q1FE_MQ_RPTR_RSVD      :20;     ///<BIT [31:12] IPCC_Q1fe_MQ_RPTR_RSVD
    } b;
} IpccQ1feMqRptr_t;

/// @brief 0x1FFC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MQ_BASE_ADDR                :18;     ///<BIT [17:0] MQ_BASE_ADDR
        uint32_t MQ_LOCATION                 :4;      ///<BIT [21:18] MQ_LOCATION
        uint32_t IPCC_Q1FF_MQ_BADDR_RSVD     :10;     ///<BIT [31:22] IPCC_Q1ff_MQ_BADDR_RSVD
    } b;
} IpccQ1ffMqBaddr_t;

/// @brief 0x1FFCC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MQ_SIZE                     :3;      ///<BIT [2:0] MQ_SIZE
        uint32_t IPCC_Q1FF_MQ_SIZE_RSVD      :29;     ///<BIT [31:3] IPCC_Q1ff_MQ_SIZE_RSVD
    } b;
} IpccQ1ffMqSize_t;

/// @brief 0x1FFD0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MQ_WR_PTR                   :12;     ///<BIT [11:0] MQ_WR_PTR
        uint32_t IPCC_Q1FF_MQ_WPTR_RSVD      :20;     ///<BIT [31:12] IPCC_Q1ff_MQ_WPTR_RSVD
    } b;
} IpccQ1ffMqWptr_t;

/// @brief 0x1FFD4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MQ_RD_PTR                   :12;     ///<BIT [11:0] MQ_RD_PTR
        uint32_t IPCC_Q1FF_MQ_RPTR_RSVD      :20;     ///<BIT [31:12] IPCC_Q1ff_MQ_RPTR_RSVD
    } b;
} IpccQ1ffMqRptr_t;

typedef struct
{
    IpccCtrl_t ipccCtrl;                                                    // 0x0 : IPCC_CTRL / IPCC_CTRL
    IdsWindow0_t idsWindow0[4];                                             // 0x4 : IDS_WINDOW0 / IDS_WINDOW0
    DdrWindow0_t ddrWindow0[4];                                             // 0x14 : DDR_WINDOW0 / DDR_WINDOW0
    IpccDef0EngAsil_t ipccDef0EngAsil;                                      // 0x24 : IPCC_DEF0_ENG_ASIL / IPCC_DEF0_ENG_ASIL
    uint8_t rsvd28[4];                                                      // 0x28 : rsvd_28 / rsvd_28
    IpccDef0EngAsil_t ipccDef1EngAsil;                                      // 0x2C : IPCC_DEF1_ENG_ASIL / IPCC_DEF1_ENG_ASIL
    uint8_t rsvd30[4];                                                      // 0x30 : rsvd_30 / rsvd_30
    IpccDef0EngAsil_t ipccDef2EngAsil;                                      // 0x34 : IPCC_DEF2_ENG_ASIL / IPCC_DEF2_ENG_ASIL
    uint8_t rsvd38[4];                                                      // 0x38 : rsvd_38 / rsvd_38
    IpccDef0EngAsil_t ipccDef3EngAsil;                                      // 0x3C : IPCC_DEF3_ENG_ASIL / IPCC_DEF3_ENG_ASIL
    uint8_t rsvd40[4];                                                      // 0x40 : rsvd_40 / rsvd_40
    IpccDef0EngAsil_t ipccDef4EngAsil;                                      // 0x44 : IPCC_DEF4_ENG_ASIL / IPCC_DEF4_ENG_ASIL
    uint8_t rsvd48[4];                                                      // 0x48 : rsvd_48 / rsvd_48
    IpccDef0EngAsil_t ipccDef5EngAsil;                                      // 0x4C : IPCC_DEF5_ENG_ASIL / IPCC_DEF5_ENG_ASIL
    uint8_t rsvd50[4];                                                      // 0x50 : rsvd_50 / rsvd_50
    IpccDef0EngAsil_t ipccDef6EngAsil;                                      // 0x54 : IPCC_DEF6_ENG_ASIL / IPCC_DEF6_ENG_ASIL
    uint8_t rsvd58[4];                                                      // 0x58 : rsvd_58 / rsvd_58
    IpccDef0EngAsil_t ipccDef7EngAsil;                                      // 0x5C : IPCC_DEF7_ENG_ASIL / IPCC_DEF7_ENG_ASIL
    uint8_t rsvd60[4];                                                      // 0x60 : rsvd_60 / rsvd_60
    IpccDef0EngAsil_t ipccDef8EngAsil;                                      // 0x64 : IPCC_DEF8_ENG_ASIL / IPCC_DEF8_ENG_ASIL
    uint8_t rsvd68[4];                                                      // 0x68 : rsvd_68 / rsvd_68
    IpccDef0EngAsil_t ipccDef9EngAsil;                                      // 0x6C : IPCC_DEF9_ENG_ASIL / IPCC_DEF9_ENG_ASIL
    uint8_t rsvd70[20];                                                     // 0x70 : rsvd_70 / rsvd_70
    IpccLpdefEngAsil_t ipccLpdefEngAsil;                                    // 0x84 : IPCC_LPDEF_ENG_ASIL / IPCC_LPDEF_ENG_ASIL
    uint8_t rsvd88[56];                                                     // 0x88 : rsvd_88 / rsvd_88
    uint32_t ipccQLpri31to0QLpri31to0;                                      // 0xC0 : IPCC_Q_LPRI_31to0 / IPCC_Q_LPRI_31to0
    uint32_t ipccQLpri63to32QLpri63to32;                                    // 0xC4 : IPCC_Q_LPRI_63to32 / IPCC_Q_LPRI_63to32
    uint32_t ipccQLpri95to64QLpri95to64;                                    // 0xC8 : IPCC_Q_LPRI_95to64 / IPCC_Q_LPRI_95to64
    uint32_t ipccQLpri127to96QLpri127to96;                                  // 0xCC : IPCC_Q_LPRI_127to96 / IPCC_Q_LPRI_127to96
    uint32_t ipccQLpri159to128QLpri159to128;                                // 0xD0 : IPCC_Q_LPRI_159to128 / IPCC_Q_LPRI_159to128
    uint32_t ipccQLpri191to160QLpri191to160;                                // 0xD4 : IPCC_Q_LPRI_191to160 / IPCC_Q_LPRI_191to160
    uint32_t ipccQLpri223to192QLpri223to192;                                // 0xD8 : IPCC_Q_LPRI_223to192 / IPCC_Q_LPRI_223to192
    uint32_t ipccQLpri255to224QLpri255to224;                                // 0xDC : IPCC_Q_LPRI_255to224 / IPCC_Q_LPRI_255to224
    uint32_t ipccQLpri287to256QLpri287to256;                                // 0xE0 : IPCC_Q_LPRI_287to256 / IPCC_Q_LPRI_287to256
    uint32_t ipccQLpri319to288QLpri319to288;                                // 0xE4 : IPCC_Q_LPRI_319to288 / IPCC_Q_LPRI_319to288
    uint32_t ipccQLpri351to320QLpri351to320;                                // 0xE8 : IPCC_Q_LPRI_351to320 / IPCC_Q_LPRI_351to320
    uint32_t ipccQLpri383to352QLpri383to352;                                // 0xEC : IPCC_Q_LPRI_383to352 / IPCC_Q_LPRI_383to352
    uint32_t ipccQLpri415to384QLpri415to384;                                // 0xF0 : IPCC_Q_LPRI_415to384 / IPCC_Q_LPRI_415to384
    uint32_t ipccQLpri447to416QLpri447to416;                                // 0xF4 : IPCC_Q_LPRI_447to416 / IPCC_Q_LPRI_447to416
    uint32_t ipccQLpri479to448QLpri479to448;                                // 0xF8 : IPCC_Q_LPRI_479to448 / IPCC_Q_LPRI_479to448
    uint32_t ipccQLpri511to480QLpri511to480;                                // 0xFC : IPCC_Q_LPRI_511to480 / IPCC_Q_LPRI_511to480
    uint32_t ipccQLpri543to512QLpri543to512;                                // 0x100 : IPCC_Q_LPRI_543to512 / IPCC_Q_LPRI_543to512
    uint32_t ipccQLpri575to544QLpri575to544;                                // 0x104 : IPCC_Q_LPRI_575to544 / IPCC_Q_LPRI_575to544
    uint32_t ipccQLpri607to576QLpri607to576;                                // 0x108 : IPCC_Q_LPRI_607to576 / IPCC_Q_LPRI_607to576
    uint32_t ipccQLpri639to608QLpri639to608;                                // 0x10C : IPCC_Q_LPRI_639to608 / IPCC_Q_LPRI_639to608
    uint32_t ipccQLpri671to640QLpri671to640;                                // 0x110 : IPCC_Q_LPRI_671to640 / IPCC_Q_LPRI_671to640
    uint32_t ipccQLpri703to672QLpri703to672;                                // 0x114 : IPCC_Q_LPRI_703to672 / IPCC_Q_LPRI_703to672
    uint32_t ipccQLpri735to704QLpri735to704;                                // 0x118 : IPCC_Q_LPRI_735to704 / IPCC_Q_LPRI_735to704
    uint32_t ipccQLpri767to736QLpri767to736;                                // 0x11C : IPCC_Q_LPRI_767to736 / IPCC_Q_LPRI_767to736
    uint8_t rsvd120[32];                                                    // 0x120 : rsvd_120 / rsvd_120
    IpccMeminf_t ipccMeminf;                                                // 0x140 : IPCC_MEMINF / IPCC_MEMINF
    uint8_t rsvd144[16];                                                    // 0x144 : rsvd_144 / rsvd_144
    McodQSel_t mcodQSel;                                                    // 0x154 : MCOD_Q_SEL / MCOD_Q_SEL
    IpccDebugCtrl_t ipccDebugCtrl;                                          // 0x158 : IPCC_DEBUG_CTRL / IPCC_DEBUG_CTRL
    uint8_t rsvd15c[4];                                                     // 0x15C : rsvd_15c / rsvd_15c
    IpccBusMask_t ipccBusMask;                                              // 0x160 : IPCC_BUS_MASK / IPCC_BUS_MASK
    IpccCmdcompltMask_t ipccCmdcompltMask;                                  // 0x164 : IPCC_CMDCOMPLT_MASK / IPCC_CMDCOMPLT_MASK
    IpccIntrClr_t ipccIntrClr;                                              // 0x168 : IPCC_INTR_CLR / IPCC_INTR_CLR
    IpccIntrStatus_t ipccIntrStatus;                                        // 0x16C : IPCC_INTR_STATUS / IPCC_INTR_STATUS
    uint8_t rsvd170[16];                                                    // 0x170 : rsvd_170 / rsvd_170
    IpccDbeIntrMask_t ipccDbeIntrMask;                                      // 0x180 : IPCC_DBE_INTR_MASK / IPCC_DBE_INTR_MASK
    IpccDbeCtrlInfo_t ipccDbeCtrlInfo;                                      // 0x184 : IPCC_DBE_CTRL_INFO / IPCC_DBE_CTRL_INFO
    IpccSbeIntrMask_t ipccSbeIntrMask;                                      // 0x188 : IPCC_SBE_INTR_MASK / IPCC_SBE_INTR_MASK
    IpccSbeCtrlInfo_t ipccSbeCtrlInfo;                                      // 0x18C : IPCC_SBE_CTRL_INFO / IPCC_SBE_CTRL_INFO
    uint32_t ipccEccCdata[4];                                               // 0x190 : IPCC_ECC_CDATA0 / IPCC_ECC_CDATA0
    uint8_t rsvd1a0[16];                                                    // 0x1A0 : rsvd_1a0 / rsvd_1a0
    IpccEccQid_t ipccEccQid;                                                // 0x1B0 : IPCC_ECC_QID / IPCC_ECC_QID
    uint8_t rsvd1b4[65100];                                                 // 0x1B4 : rsvd_1b4 / rsvd_1b4
    IpccQ0SqCfg_t ipccQ0SqCfg;                                              // 0x10000 : IPCC_Q0_SQ_CFG / IPCC_Q0_SQ_CFG
    IpccQ0SqCtrl_t ipccQ0SqCtrl;                                            // 0x10004 : IPCC_Q0_SQ_CTRL / IPCC_Q0_SQ_CTRL
    IpccQ0SqStt_t ipccQ0SqStt;                                              // 0x10008 : IPCC_Q0_SQ_STT / IPCC_Q0_SQ_STT
    IpccQ0SqBaddr_t ipccQ0SqBaddr;                                          // 0x1000C : IPCC_Q0_SQ_BADDR / IPCC_Q0_SQ_BADDR
    IpccQ0SqSize_t ipccQ0SqSize;                                            // 0x10010 : IPCC_Q0_SQ_SIZE / IPCC_Q0_SQ_SIZE
    IpccQ0SqWptr_t ipccQ0SqWptr;                                            // 0x10014 : IPCC_Q0_SQ_WPTR / IPCC_Q0_SQ_WPTR
    IpccQ0SqRptr_t ipccQ0SqRptr;                                            // 0x10018 : IPCC_Q0_SQ_RPTR / IPCC_Q0_SQ_RPTR
    IpccQ0SqCmdcompltIntEn_t ipccQ0SqCmdcompltIntEn;                        // 0x1001C : IPCC_Q0_SQ_CMDCOMPLT_INT_EN / IPCC_Q0_SQ_CMDCOMPLT_INT_EN
    uint8_t rsvd10020[4];                                                   // 0x10020 : rsvd_10020 / rsvd_10020
    IpccQ0CqCfg_t ipccQ0CqCfg;                                              // 0x10024 : IPCC_Q0_CQ_CFG / IPCC_Q0_CQ_CFG
    IpccQ0CqCtrl_t ipccQ0CqCtrl;                                            // 0x10028 : IPCC_Q0_CQ_CTRL / IPCC_Q0_CQ_CTRL
    IpccQ0CqStt_t ipccQ0CqStt;                                              // 0x1002C : IPCC_Q0_CQ_STT / IPCC_Q0_CQ_STT
    IpccQ0CqBaddr_t ipccQ0CqBaddr;                                          // 0x10030 : IPCC_Q0_CQ_BADDR / IPCC_Q0_CQ_BADDR
    IpccQ0CqSize_t ipccQ0CqSize;                                            // 0x10034 : IPCC_Q0_CQ_SIZE / IPCC_Q0_CQ_SIZE
    IpccQ0CqWptr_t ipccQ0CqWptr;                                            // 0x10038 : IPCC_Q0_CQ_WPTR / IPCC_Q0_CQ_WPTR
    IpccQ0CqRptr_t ipccQ0CqRptr;                                            // 0x1003C : IPCC_Q0_CQ_RPTR / IPCC_Q0_CQ_RPTR
    IpccQ0CqCmdcompltIntEn_t ipccQ0CqCmdcompltIntEn;                        // 0x10040 : IPCC_Q0_CQ_CMDCOMPLT_INT_EN / IPCC_Q0_CQ_CMDCOMPLT_INT_EN
    uint8_t rsvd10044[4];                                                   // 0x10044 : rsvd_10044 / rsvd_10044
    IpccQ0MqBaddr_t ipccQ0MqBaddr;                                          // 0x10048 : IPCC_Q0_MQ_BADDR / IPCC_Q0_MQ_BADDR
    IpccQ0MqSize_t ipccQ0MqSize;                                            // 0x1004C : IPCC_Q0_MQ_SIZE / IPCC_Q0_MQ_SIZE
    IpccQ0MqWptr_t ipccQ0MqWptr;                                            // 0x10050 : IPCC_Q0_MQ_WPTR / IPCC_Q0_MQ_WPTR
    IpccQ0MqRptr_t ipccQ0MqRptr;                                            // 0x10054 : IPCC_Q0_MQ_RPTR / IPCC_Q0_MQ_RPTR
    uint8_t rsvd10058[40];                                                  // 0x10058 : rsvd_10058 / rsvd_10058
    IpccQ0SqCfg_t ipccQ1SqCfg;                                              // 0x10080 : IPCC_Q1_SQ_CFG / IPCC_Q1_SQ_CFG
    IpccQ0SqCtrl_t ipccQ1SqCtrl;                                            // 0x10084 : IPCC_Q1_SQ_CTRL / IPCC_Q1_SQ_CTRL
    IpccQ0SqStt_t ipccQ1SqStt;                                              // 0x10088 : IPCC_Q1_SQ_STT / IPCC_Q1_SQ_STT
    IpccQ0SqBaddr_t ipccQ1SqBaddr;                                          // 0x1008C : IPCC_Q1_SQ_BADDR / IPCC_Q1_SQ_BADDR
    IpccQ0SqSize_t ipccQ1SqSize;                                            // 0x10090 : IPCC_Q1_SQ_SIZE / IPCC_Q1_SQ_SIZE
    IpccQ0SqWptr_t ipccQ1SqWptr;                                            // 0x10094 : IPCC_Q1_SQ_WPTR / IPCC_Q1_SQ_WPTR
    IpccQ0SqRptr_t ipccQ1SqRptr;                                            // 0x10098 : IPCC_Q1_SQ_RPTR / IPCC_Q1_SQ_RPTR
    IpccQ0SqCmdcompltIntEn_t ipccQ1SqCmdcompltIntEn;                        // 0x1009C : IPCC_Q1_SQ_CMDCOMPLT_INT_EN / IPCC_Q1_SQ_CMDCOMPLT_INT_EN
    uint8_t rsvd100a0[4];                                                   // 0x100A0 : rsvd_100a0 / rsvd_100a0
    IpccQ0CqCfg_t ipccQ1CqCfg;                                              // 0x100A4 : IPCC_Q1_CQ_CFG / IPCC_Q1_CQ_CFG
    IpccQ0CqCtrl_t ipccQ1CqCtrl;                                            // 0x100A8 : IPCC_Q1_CQ_CTRL / IPCC_Q1_CQ_CTRL
    IpccQ0CqStt_t ipccQ1CqStt;                                              // 0x100AC : IPCC_Q1_CQ_STT / IPCC_Q1_CQ_STT
    IpccQ0CqBaddr_t ipccQ1CqBaddr;                                          // 0x100B0 : IPCC_Q1_CQ_BADDR / IPCC_Q1_CQ_BADDR
    IpccQ0CqSize_t ipccQ1CqSize;                                            // 0x100B4 : IPCC_Q1_CQ_SIZE / IPCC_Q1_CQ_SIZE
    IpccQ0CqWptr_t ipccQ1CqWptr;                                            // 0x100B8 : IPCC_Q1_CQ_WPTR / IPCC_Q1_CQ_WPTR
    IpccQ0CqRptr_t ipccQ1CqRptr;                                            // 0x100BC : IPCC_Q1_CQ_RPTR / IPCC_Q1_CQ_RPTR
    IpccQ0CqCmdcompltIntEn_t ipccQ1CqCmdcompltIntEn;                        // 0x100C0 : IPCC_Q1_CQ_CMDCOMPLT_INT_EN / IPCC_Q1_CQ_CMDCOMPLT_INT_EN
    uint8_t rsvd100c4[4];                                                   // 0x100C4 : rsvd_100c4 / rsvd_100c4
    IpccQ0MqBaddr_t ipccQ1MqBaddr;                                          // 0x100C8 : IPCC_Q1_MQ_BADDR / IPCC_Q1_MQ_BADDR
    IpccQ0MqSize_t ipccQ1MqSize;                                            // 0x100CC : IPCC_Q1_MQ_SIZE / IPCC_Q1_MQ_SIZE
    IpccQ0MqWptr_t ipccQ1MqWptr;                                            // 0x100D0 : IPCC_Q1_MQ_WPTR / IPCC_Q1_MQ_WPTR
    IpccQ0MqRptr_t ipccQ1MqRptr;                                            // 0x100D4 : IPCC_Q1_MQ_RPTR / IPCC_Q1_MQ_RPTR
    uint8_t rsvd100d8[65064];                                               // 0x100D8 : rsvd_100d8 / rsvd_100d8
    IpccQ1feSqCfg_t ipccQ1feSqCfg;                                          // 0x1FF00 : IPCC_Q1fe_SQ_CFG / IPCC_Q1fe_SQ_CFG
    IpccQ1feSqCtrl_t ipccQ1feSqCtrl;                                        // 0x1FF04 : IPCC_Q1fe_SQ_CTRL / IPCC_Q1fe_SQ_CTRL
    IpccQ1feSqStt_t ipccQ1feSqStt;                                          // 0x1FF08 : IPCC_Q1fe_SQ_STT / IPCC_Q1fe_SQ_STT
    IpccQ1feSqBaddr_t ipccQ1feSqBaddr;                                      // 0x1FF0C : IPCC_Q1fe_SQ_BADDR / IPCC_Q1fe_SQ_BADDR
    IpccQ1feSqSize_t ipccQ1feSqSize;                                        // 0x1FF10 : IPCC_Q1fe_SQ_SIZE / IPCC_Q1fe_SQ_SIZE
    IpccQ1feSqWptr_t ipccQ1feSqWptr;                                        // 0x1FF14 : IPCC_Q1fe_SQ_WPTR / IPCC_Q1fe_SQ_WPTR
    IpccQ1feSqRptr_t ipccQ1feSqRptr;                                        // 0x1FF18 : IPCC_Q1fe_SQ_RPTR / IPCC_Q1fe_SQ_RPTR
    IpccQ1feSqCmdcompltIntEn_t ipccQ1feSqCmdcompltIntEn;                    // 0x1FF1C : IPCC_Q1fe_SQ_CMDCOMPLT_INT_EN / IPCC_Q1fe_SQ_CMDCOMPLT_INT_EN
    uint8_t rsvd1ff20[4];                                                   // 0x1FF20 : rsvd_1ff20 / rsvd_1ff20
    IpccQ1feCqCfg_t ipccQ1feCqCfg;                                          // 0x1FF24 : IPCC_Q1fe_CQ_CFG / IPCC_Q1fe_CQ_CFG
    IpccQ1feCqCtrl_t ipccQ1feCqCtrl;                                        // 0x1FF28 : IPCC_Q1fe_CQ_CTRL / IPCC_Q1fe_CQ_CTRL
    IpccQ1feCqStt_t ipccQ1feCqStt;                                          // 0x1FF2C : IPCC_Q1fe_CQ_STT / IPCC_Q1fe_CQ_STT
    IpccQ1feCqBaddr_t ipccQ1feCqBaddr;                                      // 0x1FF30 : IPCC_Q1fe_CQ_BADDR / IPCC_Q1fe_CQ_BADDR
    IpccQ1feCqSize_t ipccQ1feCqSize;                                        // 0x1FF34 : IPCC_Q1fe_CQ_SIZE / IPCC_Q1fe_CQ_SIZE
    IpccQ1feCqWptr_t ipccQ1feCqWptr;                                        // 0x1FF38 : IPCC_Q1fe_CQ_WPTR / IPCC_Q1fe_CQ_WPTR
    IpccQ1feCqRptr_t ipccQ1feCqRptr;                                        // 0x1FF3C : IPCC_Q1fe_CQ_RPTR / IPCC_Q1fe_CQ_RPTR
    IpccQ1feCqCmdcompltIntEn_t ipccQ1feCqCmdcompltIntEn;                    // 0x1FF40 : IPCC_Q1fe_CQ_CMDCOMPLT_INT_EN / IPCC_Q1fe_CQ_CMDCOMPLT_INT_EN
    uint8_t rsvd1ff44[4];                                                   // 0x1FF44 : rsvd_1ff44 / rsvd_1ff44
    IpccQ1feMqBaddr_t ipccQ1feMqBaddr;                                      // 0x1FF48 : IPCC_Q1fe_MQ_BADDR / IPCC_Q1fe_MQ_BADDR
    IpccQ1feMqSize_t ipccQ1feMqSize;                                        // 0x1FF4C : IPCC_Q1fe_MQ_SIZE / IPCC_Q1fe_MQ_SIZE
    IpccQ1feMqWptr_t ipccQ1feMqWptr;                                        // 0x1FF50 : IPCC_Q1fe_MQ_WPTR / IPCC_Q1fe_MQ_WPTR
    IpccQ1feMqRptr_t ipccQ1feMqRptr;                                        // 0x1FF54 : IPCC_Q1fe_MQ_RPTR / IPCC_Q1fe_MQ_RPTR
    uint8_t rsvd1ff58[40];                                                  // 0x1FF58 : rsvd_1ff58 / rsvd_1ff58
    IpccQ1ffSqCfg_t ipccQ1ffSqCfg;                                          // 0x1FF80 : IPCC_Q1ff_SQ_CFG / IPCC_Q1ff_SQ_CFG
    IpccQ1ffSqCtrl_t ipccQ1ffSqCtrl;                                        // 0x1FF84 : IPCC_Q1ff_SQ_CTRL / IPCC_Q1ff_SQ_CTRL
    IpccQ1ffSqStt_t ipccQ1ffSqStt;                                          // 0x1FF88 : IPCC_Q1ff_SQ_STT / IPCC_Q1ff_SQ_STT
    IpccQ1ffSqBaddr_t ipccQ1ffSqBaddr;                                      // 0x1FF8C : IPCC_Q1ff_SQ_BADDR / IPCC_Q1ff_SQ_BADDR
    IpccQ1ffSqSize_t ipccQ1ffSqSize;                                        // 0x1FF90 : IPCC_Q1ff_SQ_SIZE / IPCC_Q1ff_SQ_SIZE
    IpccQ1ffSqWptr_t ipccQ1ffSqWptr;                                        // 0x1FF94 : IPCC_Q1ff_SQ_WPTR / IPCC_Q1ff_SQ_WPTR
    IpccQ1ffSqRptr_t ipccQ1ffSqRptr;                                        // 0x1FF98 : IPCC_Q1ff_SQ_RPTR / IPCC_Q1ff_SQ_RPTR
    IpccQ1ffSqCmdcompltIntEn_t ipccQ1ffSqCmdcompltIntEn;                    // 0x1FF9C : IPCC_Q1ff_SQ_CMDCOMPLT_INT_EN / IPCC_Q1ff_SQ_CMDCOMPLT_INT_EN
    uint8_t rsvd1ffa0[4];                                                   // 0x1FFA0 : rsvd_1ffa0 / rsvd_1ffa0
    IpccQ1ffCqCfg_t ipccQ1ffCqCfg;                                          // 0x1FFA4 : IPCC_Q1ff_CQ_CFG / IPCC_Q1ff_CQ_CFG
    IpccQ1ffCqCtrl_t ipccQ1ffCqCtrl;                                        // 0x1FFA8 : IPCC_Q1ff_CQ_CTRL / IPCC_Q1ff_CQ_CTRL
    IpccQ1ffCqStt_t ipccQ1ffCqStt;                                          // 0x1FFAC : IPCC_Q1ff_CQ_STT / IPCC_Q1ff_CQ_STT
    IpccQ1ffCqBaddr_t ipccQ1ffCqBaddr;                                      // 0x1FFB0 : IPCC_Q1ff_CQ_BADDR / IPCC_Q1ff_CQ_BADDR
    IpccQ1ffCqSize_t ipccQ1ffCqSize;                                        // 0x1FFB4 : IPCC_Q1ff_CQ_SIZE / IPCC_Q1ff_CQ_SIZE
    IpccQ1ffCqWptr_t ipccQ1ffCqWptr;                                        // 0x1FFB8 : IPCC_Q1ff_CQ_WPTR / IPCC_Q1ff_CQ_WPTR
    IpccQ1ffCqRptr_t ipccQ1ffCqRptr;                                        // 0x1FFBC : IPCC_Q1ff_CQ_RPTR / IPCC_Q1ff_CQ_RPTR
    IpccQ1ffCqCmdcompltIntEn_t ipccQ1ffCqCmdcompltIntEn;                    // 0x1FFC0 : IPCC_Q1ff_CQ_CMDCOMPLT_INT_EN / IPCC_Q1ff_CQ_CMDCOMPLT_INT_EN
    uint8_t rsvd1ffc4[4];                                                   // 0x1FFC4 : rsvd_1ffc4 / rsvd_1ffc4
    IpccQ1ffMqBaddr_t ipccQ1ffMqBaddr;                                      // 0x1FFC8 : IPCC_Q1ff_MQ_BADDR / IPCC_Q1ff_MQ_BADDR
    IpccQ1ffMqSize_t ipccQ1ffMqSize;                                        // 0x1FFCC : IPCC_Q1ff_MQ_SIZE / IPCC_Q1ff_MQ_SIZE
    IpccQ1ffMqWptr_t ipccQ1ffMqWptr;                                        // 0x1FFD0 : IPCC_Q1ff_MQ_WPTR / IPCC_Q1ff_MQ_WPTR
    IpccQ1ffMqRptr_t ipccQ1ffMqRptr;                                        // 0x1FFD4 : IPCC_Q1ff_MQ_RPTR / IPCC_Q1ff_MQ_RPTR
    uint8_t rsvd1ffd8[40];                                                  // 0x1FFD8 : rsvd_1ffd8 / rsvd_1ffd8
    IpccQ0SqCfg_t ipccQ200SqCfg;                                            // 0x20000 : IPCC_Q200_SQ_CFG / IPCC_Q200_SQ_CFG
    IpccQ0SqCtrl_t ipccQ200SqCtrl;                                          // 0x20004 : IPCC_Q200_SQ_CTRL / IPCC_Q200_SQ_CTRL
    IpccQ0SqStt_t ipccQ200SqStt;                                            // 0x20008 : IPCC_Q200_SQ_STT / IPCC_Q200_SQ_STT
    IpccQ0SqBaddr_t ipccQ200SqBaddr;                                        // 0x2000C : IPCC_Q200_SQ_BADDR / IPCC_Q200_SQ_BADDR
    IpccQ0SqSize_t ipccQ200SqSize;                                          // 0x20010 : IPCC_Q200_SQ_SIZE / IPCC_Q200_SQ_SIZE
    IpccQ0SqWptr_t ipccQ200SqWptr;                                          // 0x20014 : IPCC_Q200_SQ_WPTR / IPCC_Q200_SQ_WPTR
    IpccQ0SqRptr_t ipccQ200SqRptr;                                          // 0x20018 : IPCC_Q200_SQ_RPTR / IPCC_Q200_SQ_RPTR
    IpccQ0SqCmdcompltIntEn_t ipccQ200SqCmdcompltIntEn;                      // 0x2001C : IPCC_Q200_SQ_CMDCOMPLT_INT_EN / IPCC_Q200_SQ_CMDCOMPLT_INT_EN
    uint8_t rsvd20020[4];                                                   // 0x20020 : rsvd_20020 / rsvd_20020
    IpccQ0CqCfg_t ipccQ200CqCfg;                                            // 0x20024 : IPCC_Q200_CQ_CFG / IPCC_Q200_CQ_CFG
    IpccQ0CqCtrl_t ipccQ200CqCtrl;                                          // 0x20028 : IPCC_Q200_CQ_CTRL / IPCC_Q200_CQ_CTRL
    IpccQ0CqStt_t ipccQ200CqStt;                                            // 0x2002C : IPCC_Q200_CQ_STT / IPCC_Q200_CQ_STT
    IpccQ0CqBaddr_t ipccQ200CqBaddr;                                        // 0x20030 : IPCC_Q200_CQ_BADDR / IPCC_Q200_CQ_BADDR
    IpccQ0CqSize_t ipccQ200CqSize;                                          // 0x20034 : IPCC_Q200_CQ_SIZE / IPCC_Q200_CQ_SIZE
    IpccQ0CqWptr_t ipccQ200CqWptr;                                          // 0x20038 : IPCC_Q200_CQ_WPTR / IPCC_Q200_CQ_WPTR
    IpccQ0CqRptr_t ipccQ200CqRptr;                                          // 0x2003C : IPCC_Q200_CQ_RPTR / IPCC_Q200_CQ_RPTR
    IpccQ0CqCmdcompltIntEn_t ipccQ200CqCmdcompltIntEn;                      // 0x20040 : IPCC_Q200_CQ_CMDCOMPLT_INT_EN / IPCC_Q200_CQ_CMDCOMPLT_INT_EN
    uint8_t rsvd20044[60];                                                  // 0x20044 : rsvd_20044 / rsvd_20044
    IpccQ0SqCfg_t ipccQ201SqCfg;                                            // 0x20080 : IPCC_Q201_SQ_CFG / IPCC_Q201_SQ_CFG
    IpccQ0SqCtrl_t ipccQ201SqCtrl;                                          // 0x20084 : IPCC_Q201_SQ_CTRL / IPCC_Q201_SQ_CTRL
    IpccQ0SqStt_t ipccQ201SqStt;                                            // 0x20088 : IPCC_Q201_SQ_STT / IPCC_Q201_SQ_STT
    IpccQ0SqBaddr_t ipccQ201SqBaddr;                                        // 0x2008C : IPCC_Q201_SQ_BADDR / IPCC_Q201_SQ_BADDR
    IpccQ0SqSize_t ipccQ201SqSize;                                          // 0x20090 : IPCC_Q201_SQ_SIZE / IPCC_Q201_SQ_SIZE
    IpccQ0SqWptr_t ipccQ201SqWptr;                                          // 0x20094 : IPCC_Q201_SQ_WPTR / IPCC_Q201_SQ_WPTR
    IpccQ0SqRptr_t ipccQ201SqRptr;                                          // 0x20098 : IPCC_Q201_SQ_RPTR / IPCC_Q201_SQ_RPTR
    IpccQ0SqCmdcompltIntEn_t ipccQ201SqCmdcompltIntEn;                      // 0x2009C : IPCC_Q201_SQ_CMDCOMPLT_INT_EN / IPCC_Q201_SQ_CMDCOMPLT_INT_EN
    uint8_t rsvd200a0[4];                                                   // 0x200A0 : rsvd_200a0 / rsvd_200a0
    IpccQ0CqCfg_t ipccQ201CqCfg;                                            // 0x200A4 : IPCC_Q201_CQ_CFG / IPCC_Q201_CQ_CFG
    IpccQ0CqCtrl_t ipccQ201CqCtrl;                                          // 0x200A8 : IPCC_Q201_CQ_CTRL / IPCC_Q201_CQ_CTRL
    IpccQ0CqStt_t ipccQ201CqStt;                                            // 0x200AC : IPCC_Q201_CQ_STT / IPCC_Q201_CQ_STT
    IpccQ0CqBaddr_t ipccQ201CqBaddr;                                        // 0x200B0 : IPCC_Q201_CQ_BADDR / IPCC_Q201_CQ_BADDR
    IpccQ0CqSize_t ipccQ201CqSize;                                          // 0x200B4 : IPCC_Q201_CQ_SIZE / IPCC_Q201_CQ_SIZE
    IpccQ0CqWptr_t ipccQ201CqWptr;                                          // 0x200B8 : IPCC_Q201_CQ_WPTR / IPCC_Q201_CQ_WPTR
    IpccQ0CqRptr_t ipccQ201CqRptr;                                          // 0x200BC : IPCC_Q201_CQ_RPTR / IPCC_Q201_CQ_RPTR
    IpccQ0CqCmdcompltIntEn_t ipccQ201CqCmdcompltIntEn;                      // 0x200C0 : IPCC_Q201_CQ_CMDCOMPLT_INT_EN / IPCC_Q201_CQ_CMDCOMPLT_INT_EN
    uint8_t rsvd200c4[32316];                                               // 0x200C4 : rsvd_200c4 / rsvd_200c4
    IpccQ1feSqCfg_t ipccQ2feSqCfg;                                          // 0x27F00 : IPCC_Q2fe_SQ_CFG / IPCC_Q2fe_SQ_CFG
    IpccQ1feSqCtrl_t ipccQ2feSqCtrl;                                        // 0x27F04 : IPCC_Q2fe_SQ_CTRL / IPCC_Q2fe_SQ_CTRL
    IpccQ1feSqStt_t ipccQ2feSqStt;                                          // 0x27F08 : IPCC_Q2fe_SQ_STT / IPCC_Q2fe_SQ_STT
    IpccQ1feSqBaddr_t ipccQ2feSqBaddr;                                      // 0x27F0C : IPCC_Q2fe_SQ_BADDR / IPCC_Q2fe_SQ_BADDR
    IpccQ1feSqSize_t ipccQ2feSqSize;                                        // 0x27F10 : IPCC_Q2fe_SQ_SIZE / IPCC_Q2fe_SQ_SIZE
    IpccQ1feSqWptr_t ipccQ2feSqWptr;                                        // 0x27F14 : IPCC_Q2fe_SQ_WPTR / IPCC_Q2fe_SQ_WPTR
    IpccQ1feSqRptr_t ipccQ2feSqRptr;                                        // 0x27F18 : IPCC_Q2fe_SQ_RPTR / IPCC_Q2fe_SQ_RPTR
    IpccQ1feSqCmdcompltIntEn_t ipccQ2feSqCmdcompltIntEn;                    // 0x27F1C : IPCC_Q2fe_SQ_CMDCOMPLT_INT_EN / IPCC_Q2fe_SQ_CMDCOMPLT_INT_EN
    uint8_t rsvd27f20[4];                                                   // 0x27F20 : rsvd_27f20 / rsvd_27f20
    IpccQ1feCqCfg_t ipccQ2feCqCfg;                                          // 0x27F24 : IPCC_Q2fe_CQ_CFG / IPCC_Q2fe_CQ_CFG
    IpccQ1feCqCtrl_t ipccQ2feCqCtrl;                                        // 0x27F28 : IPCC_Q2fe_CQ_CTRL / IPCC_Q2fe_CQ_CTRL
    IpccQ1feCqStt_t ipccQ2feCqStt;                                          // 0x27F2C : IPCC_Q2fe_CQ_STT / IPCC_Q2fe_CQ_STT
    IpccQ1feCqBaddr_t ipccQ2feCqBaddr;                                      // 0x27F30 : IPCC_Q2fe_CQ_BADDR / IPCC_Q2fe_CQ_BADDR
    IpccQ1feCqSize_t ipccQ2feCqSize;                                        // 0x27F34 : IPCC_Q2fe_CQ_SIZE / IPCC_Q2fe_CQ_SIZE
    IpccQ1feCqWptr_t ipccQ2feCqWptr;                                        // 0x27F38 : IPCC_Q2fe_CQ_WPTR / IPCC_Q2fe_CQ_WPTR
    IpccQ1feCqRptr_t ipccQ2feCqRptr;                                        // 0x27F3C : IPCC_Q2fe_CQ_RPTR / IPCC_Q2fe_CQ_RPTR
    IpccQ1feCqCmdcompltIntEn_t ipccQ2feCqCmdcompltIntEn;                    // 0x27F40 : IPCC_Q2fe_CQ_CMDCOMPLT_INT_EN / IPCC_Q2fe_CQ_CMDCOMPLT_INT_EN
    uint8_t rsvd27f44[60];                                                  // 0x27F44 : rsvd_27f44 / rsvd_27f44
    IpccQ1ffSqCfg_t ipccQ2ffSqCfg;                                          // 0x27F80 : IPCC_Q2ff_SQ_CFG / IPCC_Q2ff_SQ_CFG
    IpccQ1ffSqCtrl_t ipccQ2ffSqCtrl;                                        // 0x27F84 : IPCC_Q2ff_SQ_CTRL / IPCC_Q2ff_SQ_CTRL
    IpccQ1ffSqStt_t ipccQ2ffSqStt;                                          // 0x27F88 : IPCC_Q2ff_SQ_STT / IPCC_Q2ff_SQ_STT
    IpccQ1ffSqBaddr_t ipccQ2ffSqBaddr;                                      // 0x27F8C : IPCC_Q2ff_SQ_BADDR / IPCC_Q2ff_SQ_BADDR
    IpccQ1ffSqSize_t ipccQ2ffSqSize;                                        // 0x27F90 : IPCC_Q2ff_SQ_SIZE / IPCC_Q2ff_SQ_SIZE
    IpccQ1ffSqWptr_t ipccQ2ffSqWptr;                                        // 0x27F94 : IPCC_Q2ff_SQ_WPTR / IPCC_Q2ff_SQ_WPTR
    IpccQ1ffSqRptr_t ipccQ2ffSqRptr;                                        // 0x27F98 : IPCC_Q2ff_SQ_RPTR / IPCC_Q2ff_SQ_RPTR
    IpccQ1ffSqCmdcompltIntEn_t ipccQ2ffSqCmdcompltIntEn;                    // 0x27F9C : IPCC_Q2ff_SQ_CMDCOMPLT_INT_EN / IPCC_Q2ff_SQ_CMDCOMPLT_INT_EN
    uint8_t rsvd27fa0[4];                                                   // 0x27FA0 : rsvd_27fa0 / rsvd_27fa0
    IpccQ1ffCqCfg_t ipccQ2ffCqCfg;                                          // 0x27FA4 : IPCC_Q2ff_CQ_CFG / IPCC_Q2ff_CQ_CFG
    IpccQ1ffCqCtrl_t ipccQ2ffCqCtrl;                                        // 0x27FA8 : IPCC_Q2ff_CQ_CTRL / IPCC_Q2ff_CQ_CTRL
    IpccQ1ffCqStt_t ipccQ2ffCqStt;                                          // 0x27FAC : IPCC_Q2ff_CQ_STT / IPCC_Q2ff_CQ_STT
    IpccQ1ffCqBaddr_t ipccQ2ffCqBaddr;                                      // 0x27FB0 : IPCC_Q2ff_CQ_BADDR / IPCC_Q2ff_CQ_BADDR
    IpccQ1ffCqSize_t ipccQ2ffCqSize;                                        // 0x27FB4 : IPCC_Q2ff_CQ_SIZE / IPCC_Q2ff_CQ_SIZE
    IpccQ1ffCqWptr_t ipccQ2ffCqWptr;                                        // 0x27FB8 : IPCC_Q2ff_CQ_WPTR / IPCC_Q2ff_CQ_WPTR
    IpccQ1ffCqRptr_t ipccQ2ffCqRptr;                                        // 0x27FBC : IPCC_Q2ff_CQ_RPTR / IPCC_Q2ff_CQ_RPTR
    IpccQ1ffCqCmdcompltIntEn_t ipccQ2ffCqCmdcompltIntEn;                    // 0x27FC0 : IPCC_Q2ff_CQ_CMDCOMPLT_INT_EN / IPCC_Q2ff_CQ_CMDCOMPLT_INT_EN
} Ipcc_t;

COMPILE_ASSERT(offsetof(Ipcc_t,ipccCtrl)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccLpdefEngAsil)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri31to0QLpri31to0)==0xC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri63to32QLpri63to32)==0xC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri95to64QLpri95to64)==0xC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri127to96QLpri127to96)==0xCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri159to128QLpri159to128)==0xD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri191to160QLpri191to160)==0xD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri223to192QLpri223to192)==0xD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri255to224QLpri255to224)==0xDC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri287to256QLpri287to256)==0xE0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri319to288QLpri319to288)==0xE4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri351to320QLpri351to320)==0xE8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri383to352QLpri383to352)==0xEC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri415to384QLpri415to384)==0xF0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri447to416QLpri447to416)==0xF4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri479to448QLpri479to448)==0xF8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri511to480QLpri511to480)==0xFC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri543to512QLpri543to512)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri575to544QLpri575to544)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri607to576QLpri607to576)==0x108,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri639to608QLpri639to608)==0x10C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri671to640QLpri671to640)==0x110,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri703to672QLpri703to672)==0x114,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri735to704QLpri735to704)==0x118,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQLpri767to736QLpri767to736)==0x11C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccMeminf)==0x140,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,mcodQSel)==0x154,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccDebugCtrl)==0x158,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccBusMask)==0x160,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccCmdcompltMask)==0x164,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccIntrClr)==0x168,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccIntrStatus)==0x16C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccDbeIntrMask)==0x180,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccDbeCtrlInfo)==0x184,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccSbeIntrMask)==0x188,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccSbeCtrlInfo)==0x18C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccEccCdata)==0x190,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccEccQid)==0x1B0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQ1feMqBaddr)==0x1FF48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQ1feMqSize)==0x1FF4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQ1feMqWptr)==0x1FF50,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQ1feMqRptr)==0x1FF54,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQ1ffMqBaddr)==0x1FFC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQ1ffMqSize)==0x1FFCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQ1ffMqWptr)==0x1FFD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ipcc_t,ipccQ1ffMqRptr)==0x1FFD4,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Ipcc_t rIpcc; ///< 0xF3500000
