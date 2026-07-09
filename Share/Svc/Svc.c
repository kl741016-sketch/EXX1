//-----------------------------------------------------------------------------
//
// Copyright (c) 2023 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//!
//! @file   Svc.c
//! @brief  The Svc setting flow source code
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "HalCpu.h"
#include "HalEfuse.h"
#include "Svc.h"
#include "Debug.h"
#include "HalI2c.h"
#include "HalTimer.h"
#include "EVB_REF.h"
#include "FwConfig.h"
#include "TraceLogId.h"
#include "TraceLogRecord.h"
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
#define REF_VOL_REG         (0)
#define CONTROL_REG         (1)
#define ID1_REG             (5)

#define GO_BIT              (BIT(6))

#define SS_SETTING          (0x27)
#define TT_SETTING          (0x1E) // default
#define FF_SETTING          (0x15)

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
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
void Svc_SettingVdd(SvcReturnStatus_t* svcRtnSts)
{
    uint8_t svcFusesDefinition[] = { 0x0, 0x7, 0x38, 0x3F };
    Error_t error = cEcNoError;
    uint32_t efuseValue = 0;
    svcID_e idx = 0;
    uint8_t VSEL[SVC_ID_COUNT] = { TT_SETTING, SS_SETTING, TT_SETTING, FF_SETTING };

    svcRtnSts->rtnSts   = SVC_ST_START;
    svcRtnSts->efuseVal = 0x0;
    svcRtnSts->svcIdx   = SVC_ID_COUNT;

    error = HalEfuse_ReadOperation(cSvcLow, &efuseValue);

    if (cEcNoError != error)
        return ;    // Efuse read timeout!

    svcRtnSts->efuseVal = efuseValue;
    svcRtnSts->rtnSts |= SVC_ST_EFUSE_RD_DONE;

    for (idx = SVC_ID_UNSUPPORTED; idx < SVC_ID_COUNT; idx++)
    {
        if (GET_BITS(efuseValue, 11, 0) == GET_BITS(svcFusesDefinition[idx], 11, 0))
        {
            svcRtnSts->svcIdx = idx;    // Found supported SVC
            break;
        }
    }

    if ((idx == SVC_ID_UNSUPPORTED) || (idx == SVC_ID_COUNT))
        return ;    // SVC not support

    svcRtnSts->rtnSts |= SVC_ST_SUPPORTED;

#if (SVC_SUPPORT == TRUE)
    /*
        Reference: FX1-PS1 Core Voltage Dynamic Adjust-20230905.pptx

                      | MP8869S     | SY21164
        ----------------------------------------------------------
        Vendor ID     | D[7:4] 1000 | D[7:4] 1010
        Slave address | 0x67        | 0x67


        SOC | Vref      | P_SOCVDD_0V8  | MP8869S    | SY21164    |
        --------------------------------------------------------------------
        SS  | 0.756V    | 0.9V          | b'010 0111 | b'010 0111 | 0x27
        TT  | 0.72V     | 0.857V        | b'001 1110 | b'001 1110 | 0x1E (Default value)
        FF  | 0.684V    | 0.814V        | b'001 0101 | b'001 0101 | 0x15
    */

    {
        uint8_t ctrl1RegAddr = CONTROL_REG;
        uint8_t vSelRegAddr = REF_VOL_REG;
        uint8_t id1RegAddr = ID1_REG;
        uint8_t buff[2] = {0};
        Error_t error = cEcNoError;
        uint8_t vSelRegData = 0;
        uint8_t ctrl1RegData = 0;
        uint8_t regVolt = 0;
        uint8_t vendorDieID = 0;
        uint8_t idx = 0;


        error = HalTimer_SetupGlobalTimer(GLOBAL_TIMER_FREQ_HZ);
        if (cEcNoError != error)
            return;

        svcRtnSts->rtnSts |= SVC_ST_GLOBAL_TIMER_SET;

        HalI2c_PortInit(cI2cPort0, cI2cMaster, cI2cAddr7Bits, 0x00, cI2cPortSpeed100k);

        svcRtnSts->rtnSts |= SVC_ST_I2C_INIT_DONE;

        // Read Vendor ID
        error |= HalI2c_MasterWrite(cI2cPort0, 0x67, &id1RegAddr, 1, true);
        error |= HalI2c_MasterRead(cI2cPort0, 0x67, &vendorDieID, 1, true);
        svcRtnSts->vendorDieID = vendorDieID;
        if (cEcNoError != error)
        {
            svcRtnSts->rtnSts |= SVC_ST_I2C_FAIL;
            return; // I2c fail
        }

        // Retry 3 times for setting VDD
        uint32_t rtnStsBackUp = svcRtnSts->rtnSts;
        for (idx = 0; idx < SVC_RETRY_TIMES; idx++)
        {
            // 1. Set GO Bit
            error |= HalI2c_MasterWrite(cI2cPort0, 0x67, &ctrl1RegAddr, 1, true);
            error |= HalI2c_MasterRead(cI2cPort0, 0x67, &buff[1], 1, true);
            buff[0] = CONTROL_REG;
            buff[1] |= GO_BIT;
            error |= HalI2c_MasterWrite(cI2cPort0, 0x67, &buff[0], 2, true);

            if (cEcNoError != error)
            {
                svcRtnSts->rtnSts |= SVC_ST_I2C_FAIL;
                return; // I2c fail
            }

            svcRtnSts->rtnSts |= SVC_ST_I2C_WR_GO_BIT;

            // 2. Set reference voltage
            buff[0] = REF_VOL_REG;
            buff[1] = VSEL[svcRtnSts->svcIdx];
            error = HalI2c_MasterWrite(cI2cPort0, 0x67, &buff[0], 2, true);

            TimerTick_t startTick = HalTimer_ReadGlobalTimerTick();
            uint32_t goBitTimeout = 0;

            // 3. Wait 500ms for GO_Bit clear
            do
            {
                error |= HalI2c_MasterWrite(cI2cPort0, 0x67, &ctrl1RegAddr, 1, true);
                error |= HalI2c_MasterRead(cI2cPort0, 0x67, &ctrl1RegData, 1, true);
                if (cEcNoError != error)
                {
                    svcRtnSts->rtnSts |= SVC_ST_I2C_FAIL;
                    return; // I2c fail
                }

                if ((ctrl1RegData & GO_BIT) == 0)
                    break;
                
                if (HalTimer_GetElapsedTimeMsec(startTick) >= 500)
                {
                    goBitTimeout = 1;
                    break;
                }
            }while (TRUE);
            
            if (goBitTimeout)
                svcRtnSts->rtnSts |= SVC_ST_GO_BIT_TO;

            // 4. Check voltage 
            error |= HalI2c_MasterWrite(cI2cPort0, 0x67, &vSelRegAddr, 1, true);
            error |= HalI2c_MasterRead(cI2cPort0, 0x67, &vSelRegData, 1, true);
            regVolt = vSelRegData & 0x7F;
            if (cEcNoError != error)
            {
                svcRtnSts->rtnSts |= SVC_ST_I2C_FAIL;
                return; // I2c fail
            }

            if (regVolt == VSEL[svcRtnSts->svcIdx])
            {
                svcRtnSts->vRef = regVolt;
                svcRtnSts->rtnSts |= SVC_ST_I2C_WR_REF_VOL;
                break;
            }
            svcRtnSts->rtnSts = rtnStsBackUp; 
        }

        if (idx >= SVC_RETRY_TIMES)
        {
            svcRtnSts->rtnSts |= SVC_ST_SET_VDD_FAIL;
            return;
        }

        svcRtnSts->rtnSts |= SVC_ST_END;
    }
#endif
}

void Svc_TraceLogSvcMsg(SvcReturnStatus_t SvcRtnSts)
{
    SvcReturnStatus_t traceLogSvcMsg_t = {0};
    traceLogSvcMsg_t.rtnSts = SvcRtnSts.rtnSts;
    traceLogSvcMsg_t.efuseVal = SvcRtnSts.efuseVal;
    traceLogSvcMsg_t.svcIdx = SvcRtnSts.svcIdx;
    traceLogSvcMsg_t.vendorDieID = SvcRtnSts.vendorDieID;
    traceLogSvcMsg_t.vRef = SvcRtnSts.vRef;

    TRACELOG_RECORD_INFO(cTrSvcMsg, &traceLogSvcMsg_t, sizeof(SvcReturnStatus_t));
}