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
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif
/***********************************************************************************
*
* @file FclMgr.h
*
* <Header files of FCL manager>
*
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "Media.h"

/**********************************************************************************
* *                                                                               *
* Constant Definitions *                                                          *
* *                                                                               *
***********************************************************************************/
#define FCL_CMD_TIMEOUT_IN_US                              5000000 ///< 5 sec
#define FCL_SEND_ABORT_REQUEST                             (cDsmAbortSttEnd + 1)

/**********************************************************************************
* *                                                                               *
* Macros Definitions *                                                            *
* *                                                                               *
***********************************************************************************/

/*******************************************************************************
* *                                                                            *
* Data type definitions: typedef, struct or class *                            *
* *                                                                            *
*******************************************************************************/
/// @brief Fcl Dump Type
typedef enum
{
    cFclCmdMgr          = BIT(0),           ///< Bds Dump Reg
    cFclCmdInfo         = BIT(1)            ///< Bds Dump Bus Monitor
} FclDumpType_t;
//fcl manager static global variabe must put in the structure.
typedef struct
{
    uint32_t fclCmdInUsedGroup;                               // 0 - valid, 1 - group full
    uint32_t fclCmdInUsedBitmap[MAX_NUM_OF_FCL_CMD / 32];     // 0 - valid, 1 - in used
} FclCmdMgr_t;

/*******************************************************************************
* *                                                                            *
* Exported variable reference *                                                *
* *                                                                            *
*******************************************************************************/

/*******************************************************************************
* *                                                                            *
* Exported function reference *                                                *
* *                                                                            *
*******************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief fill the pending buffer list
    @param[in] buffer    buffer address
    @param[in] auCount   transfer au count
    @param[in] pFclCmd   Pointer to the availabe FCL command

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Fcl_FillBufferPendingList(uint64_t buffer, uint32_t auCount, FclCmd_t const *pFclCmd);

//-----------------------------------------------------------------------------
/**
    @brief Get FCL command

    @param[in]  void

    @return     pointer to the availabe FCL command
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE FclCmd_t* Fcl_GetFclCmd(void);

//-----------------------------------------------------------------------------
/**
    @brief Release FCL command

    @param[in]  void

    @return     pFclCmd                  Pointer to the availabe FCL command
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t Fcl_ReleaseFclCmd(FclCmd_t* pFclCmd);

//-----------------------------------------------------------------------------
/**
    @brief Initialize FCL command and Media contex

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Fcl_Init(void);

//-----------------------------------------------------------------------------
/**
    @brief Check completion for Application

    @param[in]  void

    @return     pointer to the availabe FCL command
**/
//-----------------------------------------------------------------------------
FclCmd_t* Fcl_CheckCompletion(void);

//-----------------------------------------------------------------------------
/**
    @brief When the track descriptor have submit to DSM submission queue and have
    triggle the write pointer, then FCT HW may be execting, while, at this point,
    host may want to abort those descriptor, this API is using to abort those
    host command.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Fcl_HandleIoCmdAbort(void);

//-----------------------------------------------------------------------------
/**
    @brief FCL - Wait until any completion happens for Application.\n

    @param[in] none

    @return pointer to the availabe FCL command
**/
//-----------------------------------------------------------------------------
FclCmd_t* Fcl_WaitCompletion(void);

//-----------------------------------------------------------------------------
/**
    @brief FCL will check if there is new entry in the Track Completion Queue which
    is posted by HW, if yes, then call the registered callback function to handle it,
    otherwise, return NULL.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint8_t Fcl_HandleIoCmdCompletion(void);

//-----------------------------------------------------------------------------
/**
 * @brief Detect all notification information that return from FCT. This is mainly used at
 * erase page detection. The SOC bug requires that we need to check all aus reported
 * erased page status.
 *
 * @param[in] void
 *
 * @return void
 */
//-----------------------------------------------------------------------------
void Fcl_FetchAllNotification(void);

//-----------------------------------------------------------------------------
/**
    @brief Detect the Notification information that returned from FCT, co-work
    with the Interrupt of the Notification Queue.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Fcl_NotiQueueIntrHandler(void);

//-----------------------------------------------------------------------------
/**
    @brief Init Fcl Intr

    @param[in]  none
    @return     none
**/
//-----------------------------------------------------------------------------
void FclFctIntrInit(void);

//-----------------------------------------------------------------------------
/**
    @brief Clear RAID buffer control table information

    @param[in]  raidId  RAID id
    @return     none
**/
//-----------------------------------------------------------------------------
void CleanRaidBuffCtrlTableInfo(uint32_t raidId);

#ifdef __cplusplus
}
#endif
