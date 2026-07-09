//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2023 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file Svc.h
*
* The Svc APIs header file.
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
//#include "ErrorCodes.h"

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
#define SVC_ST_START                        (BIT(0))
#define SVC_ST_EFUSE_RD_DONE                (BIT(1))
#define SVC_ST_SUPPORTED                    (BIT(2))
#define SVC_ST_GLOBAL_TIMER_SET             (BIT(3))
#define SVC_ST_I2C_INIT_DONE                (BIT(4))
#define SVC_ST_I2C_WR_GO_BIT                (BIT(5))
#define SVC_ST_I2C_WR_REF_VOL               (BIT(6))
#define SVC_ST_END                          (BIT(7))
#define SVC_ST_GO_BIT_TO                    (BIT(8))
#define SVC_ST_SET_VDD_FAIL                 (BIT(9))
#define SVC_ST_I2C_FAIL                     (BIT(10))

#define SVC_RETRY_TIMES                     (3)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef enum
{
    SVC_ID_UNSUPPORTED,
    SVC_ID_SS,
    SVC_ID_TT,
    SVC_ID_FF,
    SVC_ID_COUNT
} svcID_e;

typedef struct
{
    uint32_t rtnSts;        ///< SVC settting return status
    uint32_t efuseVal;      ///< SVC efuse read value
    svcID_e svcIdx;         ///< Vddc setting in millivolts
    uint32_t vendorDieID;    ///< Reg05 ID5 value
    uint32_t vRef;          ///< Vref value
} SvcReturnStatus_t;

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
/**
 * @brief Set Vdd process.
 *
 * @param[in]   vddSettingMilliVolts    Value read from Efuse row6
 *
 * @return      cEcNoError              Set Vdd successfully.
 *              cEcError                Pmic not exist.
 *              cEcTimeOut              Get efuse value failed or poll GO_BIT timeout.
 */
void Svc_SettingVdd(SvcReturnStatus_t* svcRtnSts);

/**
 * @brief Record Svc Tracelog.
 *
 * @param[in]   svcRtnSts    Svc return status
 *
 * @return      none
 */
void Svc_TraceLogSvcMsg(SvcReturnStatus_t svcRtnSts);
