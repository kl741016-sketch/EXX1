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
* @file HalCp15.h
*
* Pure HAL definition for CP15 HW control.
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

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief The MPUIR indicates the number of MPU regions, 12, 16, 20, or 24, and the type of MPU regions,unified or separate.
typedef struct MpuTypeRegister_t
{
    uint32_t regionType         :  1;           ///< Specifies the type of MPU regions, unified or separate, in the processor
    uint32_t rsvd0              :  7;           ///< Reserved
    uint32_t numOfRegion        :  8;           ///< Indicates the number of regions
    uint32_t rsvd1              : 16;           ///< Reserved
} MpuTypeRegister_t;

/// @brief MPU Refion base address register
typedef struct MpuRegionBaseType_t
{
    uint32_t rsvd0              :  5;           ///< Reserved
    uint32_t baseAddr           : 27;           ///< Defines the base address of a region
} MpuRegionBaseType_t;

/// @brief MPU Region Size and Enable Registers
typedef struct MpuRegionSizeEnable_t
{
    uint32_t enable             :  1;           ///< Enables or disables a memory region
    uint32_t size               :  5;           ///< Define region size
    uint32_t rsvd0              :  2;           ///< Reserved
    uint32_t subregionDisable   :  8;           ///< Each bit position represents a sub-region
    uint32_t rsvd1              : 16;           ///< Reserved
} MpuRegionSizeEnable_t;

/// @brief MPU Region Access Control Registers
typedef struct MpuRegionAccessCtrl_t
{
    uint32_t B                  :  1;           ///< B bit
    uint32_t C                  :  1;           ///< C bit
    uint32_t S                  :  1;           ///< Determines if the memory region is Shareable or Non-Shareable
    uint32_t TEX                :  3;           ///< Defines the type extension attribute
    uint32_t RSVD0              :  2;           ///< Reserved
    uint32_t AP                 :  3;           ///< Defines the data access permissions
    uint32_t RSVD1              :  1;           ///< Reserved
    uint32_t XN                 :  1;           ///< Determines if a region of memory is executable
    uint32_t RSVD2              : 19;           ///< Reserved
} MpuRegionAccessCtrl_t;

/// @brief MPU group of registers to be accessed
typedef struct MpuRegionNum_t
{
    uint32_t region             :  5;           ///< Defines the group of registers to be accessed
    uint32_t rsvd0              : 27;           ///< Reserved
} MpuRegionNum_t;

/// @brief System Control Register
typedef struct SystemControl_t
{
    uint32_t mpuEnable                   : 1;    ///< MPU enable/disable
    uint32_t strictDataAlignmentEnable   : 1;    ///< strict alignment fault checking
    uint32_t l1DataCacheEnable           : 1;    ///< data caching enable/disable
    uint32_t reserved                    : 4;
    uint32_t reserved2                   : 3;
    uint32_t swapOrswapByte              : 1;    ///< swap/swap byte enbale bit
    uint32_t branchPredictEnable         : 1;    ///< program flow prediction enable/disable
    uint32_t l1InstructionCacheEnable    : 1;    ///< Instruction caching enable/disable
    uint32_t exceptionVectorHigh         : 1;    ///< the base address of the exception vectors
    uint32_t reserved3                   : 1;
    uint32_t reserved4                   : 1;
    uint32_t reserved5                   : 1;
    uint32_t mpuBackgrounRegionEnable    : 1;    ///< background Region bit
    uint32_t reserved6                   : 1;
    uint32_t divideByZeroExceptionEnable : 1;    ///< divide by Zero fault enable bit
    uint32_t reserved7                   : 1;
    uint32_t fastInterruptEnable         : 1;    ///< fast Interrupts configuration enable bit
    uint32_t reserved8                   : 2;
    uint32_t reserved9                   : 1;
    uint32_t endiannessOnException       : 1;    ///< exception Endianness
    uint32_t reserved10                  : 1;
    uint32_t fastInterruptNonMaskable    : 1;    ///< nonmaskable FIQ support
    uint32_t reserved11                  : 2;
    uint32_t thumbOnException            : 1;    ///< thumb exception Enable
    uint32_t reserved12                  : 1;
} SystemControl_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif

