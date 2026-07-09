//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief Engine Core Monitor Service
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "KernelUser.h"
#include "MemIo.h"
#include "HalIpcc.h"
#include "HalTimer.h"
#include "SharedVarsSoc.h"
#include "SharedVarsApi.h"
#include "Kernel.h"
#include "ExtraProcessorIpc.h"
#include "HalTMP112.h"
#include "HalCpuSysTickM7.h"
#include "RegPmu.h"
#include "HalIrqNvic.h"
#include "HalPmu.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#include "HalI2c.h"
#include "NvmeMi.h"
#include "SharedVarsApi.h"
#include "WorkLoadLogMain.h"
#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDump.h"
#endif
#include "Tcg.h"
#include "HalUart.h"
#include "Fde.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
extern SmbusI2cInfo_t gSmbusI2cInfo;
extern SmbusMsgQueue_t gSmbusRecvBuffer;
//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------
extern void Extra_DisableIrq(void);

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
IDS_CODE
void Extra_DumpIpccInfo(void)
{
    uint32_t idx;
    uint32_t ptrIfEnPtr;

    Debug_Log(cLogCommon, cLogAllLevels,("[Pp] Dump ipcc info\n"));

    Debug_Log(cLogCommon, cLogAllLevels,("SQ:\n"));
    for (idx = 0; idx < cExNumberOfSqId; idx++)
    {
        if (gExIpccSqMgr[idx] != NULL)
        {
            ptrIfEnPtr = gExIpccSqMgr[idx]->queueMgr.sq.enPtrPost == 1? gExIpccSqMgr[idx]->queueMgr.sq.ptrPost1.rdPtr : *(gExIpccSqMgr[idx]->queueMgr.sq.noPtrPost.pHwRdPtr);
            Debug_Log(cLogCommon, cLogAllLevels,("%03u : Base|%X QSize|%X rptr|%X wptr|%X unused|%X\n", idx, gExIpccSqMgr[idx], gExIpccSqMgr[idx]->queueMgr.sq.queueSize, ptrIfEnPtr,gExIpccSqMgr[idx]->queueMgr.sq.fwWrPtr, HalIpcc_GetProducerQueueAvailableSize(gExIpccSqMgr[idx])));
        }
    }

    Debug_Log(cLogCommon, cLogAllLevels,("CQ:\n"));
    for (idx = 0; idx < cExNumberOfCqId; idx++)
    {
        if (gExIpccCqMgr[idx] != NULL)
        {
            ptrIfEnPtr = gExIpccCqMgr[idx]->queueMgr.cq.enPtrPost == 1? gExIpccCqMgr[idx]->queueMgr.cq.ptrPost1.wrPtr : *(gExIpccCqMgr[idx]->queueMgr.cq.noPtrPost.pHwWrPtr);
            Debug_Log(cLogCommon, cLogAllLevels,("%03u : Base|%X QSize|%X rptr|%X wptr|%X used|%X\n", idx, gExIpccCqMgr[idx], gExIpccCqMgr[idx]->queueMgr.cq.queueSize, gExIpccCqMgr[idx]->queueMgr.cq.fwRdPtr, ptrIfEnPtr, HalIpcc_GetConsumerQueueAvailableSize(gExIpccCqMgr[idx])));
        }
    }

}

//-----------------------------------------------------------------------------
/**
      Extra Mon Cmd Handler
**/
//-----------------------------------------------------------------------------
IDS_CODE
void Extra_MonHandler(MsgMon_t* pMsg)
{
    Error_t error = cEcNoError;
    uint8_t hostAddr;
    uint8_t notifyCmd[1];
    uint8_t totalCnt;
    uint8_t recvCmd[8];
    uint8_t port;
    uint8_t freq;
    uint8_t recvMsg[4] = {0};
    uint8_t buff[3] = {0};

    notifyCmd[0] = pMsg->param[3];
    hostAddr = pMsg->param[2];
    totalCnt = pMsg->param[4];
    port = pMsg->param[5];

    // Todo: Use Func Pointer
    switch (((MsgMon_t*)pMsg)->hdr.b.opCode)
    {
        case cIpcOpcExtraDumpIPCC:
        {
            Extra_DumpIpccInfo();
            break;
        }
        case cIpcOpcExtraI2cMeasureTemp:
        {
            Temperature_DumpI2cDeviceValue();
            HalSysTick_RegisterTimer(cDumpLog, 1000*pMsg->param[0], Temperature_DumpI2cDeviceValue, cSysTickModeContinuous);
            break;
        }
        #if (THERMAL_THROTTLING_CONTROL == true)
        case cIpcOpcExtraThmlThrottling:
        {
            D_PRINTF("[THML] Throttling: %s\n", (pMsg->param[0] == 0) ? "Enable": "Disable");
            SharedVarApi_ThermalThrottlingDisable((bool)pMsg->param[0]);
            break;
        }
        #endif
        case cIpcOpcFwUpdtOTF:
        {
            Debug_Log(cLogFwImage, cLogInfo, ("cIpcOpcFwUpdtOTF...%x\n", rPmu.socRomSafemodeSetting[0]));
            // HalCpu_DisableIrq();
            // Debug_DumpMemU8(HW_IDS_M7_MINI_CODE_ADDR, 0x100);
            HalIpcc_UpdateConsumerQueueRdPtr(gExIpccCqMgr[cHpEx_CqMonCmd], sizeof(MsgMon_t));
            HalSysTick_Reset();
            Extra_DisableIrq();
            HalCpu_WaitForFwUpdated(_CPU_FUNC_, &rPmu.socRomSafemodeSetting[0]);
            break;
        }
        #if (_PLP_ != PLP_NONE)
        case cIpcOpcExtraPlp:
        {
            Plp_MonHandler(pMsg->param[0], pMsg->param[1], pMsg->param[2], pMsg->param[3], pMsg->param[4]);
            break;
        }
        #endif
        case cIpcOpcExtraSmbusRead:
        {
            // smbus 0 0 33 2 1 0 OK, Read PLP
            MEM_CLR(recvCmd, sizeof(recvCmd));
            /// Init SMBus receive interrupt.
            HalI2c_DisableIntr(cI2cPort1, cNumberOfI2cIrq);

            /// Set SMBus work mode as Master
            error = HalI2c_SetWorkMode(port, cI2cMaster, cI2cPortSpeed400k);
            if (cEcNoError != error)
            {
                D_PRINTF("2-1 %x\n", error);
            }

            error = HalI2c_MasterWrite(port, hostAddr, notifyCmd, 1, TRUE);
            if (cEcNoError != error)
            {
                D_PRINTF("2-2 %x\n", error);
            }

            error = HalI2c_MasterRead(port, hostAddr, recvCmd, 1, true);
            if (cEcNoError != error)
            {
                D_PRINTF("2-3 %x\n", error);
            }

            /// Set SMBus work mode as Slave
            error = HalI2c_SetWorkMode(port, cI2cSlave, 0);
            if (cEcNoError != error)
            {
                D_PRINTF("2-4 %x\n", error);
            }
            else
            {
                D_PRINTF("2-5 OK, err: %x | recv: %x\n", error, recvCmd[0]);
            }
            /// Enable SMBus Irq
            HalI2c_EnableIntr(cI2cPort1, cI2cIrqRxFull);
            HalI2c_EnableIntr(cI2cPort1, cI2cIrqStartDet);
            HalI2c_EnableIntr(cI2cPort1, cI2cIrqStopDet);
            HalI2c_EnableIntr(cI2cPort1, cI2cIrqTxAbrt);
            break;
        }
        case cIpcOpcExtraSmbusWrite:
        {
            if(pMsg->param[1])
            {
                #if 0
                error = HalI2c_MasterWrite(cI2cPort1, hostAddr, notifyCmd, 1, I2C_TIMEOUT_US);
                D_PRINTF("[EXTRA]3-1 %x\n", error);
                #else
                // I2cDebugSet();
                error = HalI2c_SetWorkMode(cI2cPort1, cI2cMaster, cI2cPortSpeed400k);
                if (cEcNoError != error)
                {
                    D_PRINTF("3-0 %x\n", error);
                }
                // D_PRINTF("debug: 0x%x\n", I2cDebugGet());
                // D_PRINTF("9000: 0x%x\n", I2cMst());
                // D_PRINTF("Speed: 0x%x\n", I2cDebugGetSpeed());

                // MICmd: read DS - read subsys info
                uint8_t MiCmd[] = {0X0F, 0X19, 0X45, 0X01, 0X00, 0X00, 0XCA,
                             0X84, 0X08, 0X00, 0X00, 0X00, 0X00, 0X00, 0X00,
                             0X00, 0X00, 0X00, 0X00, 0X00, 0X00, 0X00, 0X00,
                             0XE2, 0X00, 0X06, 0X07, 0X51};
                error = HalI2c_MasterWrite(cI2cPort1, hostAddr, MiCmd, 28, TRUE);
                D_PRINTF("[EXTRA]3-1 %x, 0x%x\n", error, hostAddr);

                // D_PRINTF("9004: 0x%x\n", *((volatile uint32_t* )10109004));
                // D_PRINTF("9070: 0x%x\n", *((volatile uint32_t* )10109070));


                error = HalI2c_SetWorkMode(cI2cPort1, cI2cSlave, 0);
                if (cEcNoError != error)
                {
                    D_PRINTF("3-2 %x\n", error);
                }
                // D_PRINTF("**9000: 0x%x\n", I2cMst());
                #endif
            }
            else
            {
                SmbusI2c_SetI2cTxBuf(notifyCmd, 1, hostAddr);
                D_PRINTF("[EXTRA]4-1 %x\n", error);
            }
            break;
        }
        case cIpcOpcExtraSmbusReadAll:
        {
            // smbus 2 OK, Read all
            MEM_CLR(recvCmd, sizeof(recvCmd));
            /// Set SMBus work mode as Master
            error = HalI2c_SetWorkMode(port, cI2cMaster, cI2cPortSpeed400k);
            if (cEcNoError != error)
            {
                D_PRINTF("5-1 %x\n", error);
            }

            for (uint32_t index=0; index<0x80; index++)
            {
                error = HalI2c_MasterWrite(port, index, notifyCmd, 1, TRUE);
                if (cEcNoError != error)
                {
                    // D_PRINTF("5-2 %x\n", error);
                    continue;
                }

                error = HalI2c_MasterRead(port, index, recvCmd, 1, true);
                if (cEcNoError != error)
                {
                    // D_PRINTF("5-3 %x\n", error);
                    continue;
                }
                D_PRINTF("5-2 OK, err: %x | addrIndex: 0x%x\n", error, index);
            }

            /// Set SMBus work mode as Slave
            error = HalI2c_SetWorkMode(port, cI2cSlave, 0);
            if (cEcNoError != error)
            {
                D_PRINTF("5-3 %x\n", error);
            }
            else
            {
                // D_PRINTF("2-5 OK, err: %x | index: %x\n", error, index);
            }
            break;
        }
        case cIpcOpcExtraSmbusDebug:
        {
            // smbus 3
            D_PRINTF("[EXTRA] Status|%02x, MiCounter|%d, SmbRdPtr|%d, SmbWrPtr|%d\n",
            gSmbusI2cInfo.status, gMiCounter, gSmbusRecvBuffer.rdPtr, gSmbusRecvBuffer.wrPtr);

            for (uint8_t index=0; index<4; index++)
            {
                D_PRINTF("[MI] State[%d]: %04x, Flag[%d]: %x\n",
                index, gNvmeMiInfo[index].state.all, index, gNvmeMiInfo[index].flag.all);
            }
            break;
        }
        #if(_MODEL_TYPE_ == TYPE_E3S)
        case cIpcOpcExtraSmbusPowerMonitor:
        {
            buff[0] = pMsg->param[3];
            buff[1] = (pMsg->param[4] >>  8) & 0xFF;
            buff[2] = (pMsg->param[4] >>  0) & 0xFF;
            D_PRINTF("Reg|%X Byte0|%X Byte1|%x\n", buff[0], buff[1], buff[2]);
            //        w  sa  reg  value  port
            //smbus 6 1  40  3    0506   1
            if(pMsg->param[1]) 
            {
                error = HalI2c_SetWorkMode(port, cI2cMaster, cI2cPortSpeed400k);
                if (cEcNoError != error)
                {
                    D_PRINTF("1-0 %x\n", error);
                }
                error |= HalI2c_MasterWrite(port, hostAddr, &buff[0], 3, true);
                if (cEcNoError != error)
                {
                    D_PRINTF("1-1 %x\n", error);
                }
                error = HalI2c_SetWorkMode(port, cI2cSlave, 0);

                if (cEcNoError != error)
                {
                    D_PRINTF("1-2 %x\n", error);
                }
                break;
            }
            //        r  sa  reg  value  port
            //smbus 6 0  40  3    0      1
            else
            {
                error = HalI2c_SetWorkMode(port, cI2cMaster, cI2cPortSpeed400k);
                if (cEcNoError != error)
                {
                    D_PRINTF("2-0 %x\n", error);
                }
                error |= HalI2c_MasterWrite(port, hostAddr, &buff[0], 1, true);
                if (cEcNoError != error)
                {
                    D_PRINTF("2-1 %x\n", error);
                }
                error |= HalI2c_MasterRead(port, hostAddr, &recvMsg[0], 2, true);
                if (cEcNoError != error)
                {
                    D_PRINTF("2-2 %x\n", error);
                }
                D_PRINTF("Register|%d Value|%2x%2x \n", buff[0], recvMsg[0], recvMsg[1]);

                error = HalI2c_SetWorkMode(port, cI2cSlave, 0);
                if (cEcNoError != error)
                {
                    D_PRINTF("2-3 %x\n", error);
                }
                break;
            }
        }
        #endif
        case cIpcOpcExtraSmbusSetFreq:
        {
            #if 1
            cSpeed1000kMinLowPeroidTime  = pMsg->param[1];
            cSpeed1000kMinHighPeroidTime = pMsg->param[2];
            D_PRINTF("[EXTRA] tune freq || LowPeroidTime: %d, HighPeroidTime: %d\n", cSpeed1000kMinLowPeroidTime, cSpeed1000kMinHighPeroidTime);
            HalI2c_PortInit(cI2cPort1, cI2cMaster, cI2cAddr7Bits, 0x1D, cI2cPortSpeed400k);
            #else
            switch (pMsg->param[1])
            {
                case 0:
                {
                    // I2cDebugSet();
                    error = HalI2c_SetWorkMode(cI2cPort1, cI2cMaster, cI2cPortSpeed100k);
                    if (cEcNoError != error)
                    {
                        D_PRINTF("6-0 %x\n", error);
                    }
                    // D_PRINTF("Mstr debug: 0x%x\n", I2cDebugGet());
                    // D_PRINTF("[SetMstr]9000: 0x%x\n", I2cMst());
                    // D_PRINTF("Mstr Speed: 0x%x\n", I2cDebugGetSpeed());
                    break;
                }
                case 1:
                {
                    // I2cDebugSet();
                    error = HalI2c_SetWorkMode(cI2cPort1, cI2cSlave, 0);
                    if (cEcNoError != error)
                    {
                        D_PRINTF("6-1 %x\n", error);
                    }
                    // D_PRINTF("slav debug: 0x%x\n", I2cDebugGet());
                    // D_PRINTF("[SetSlav]9000: 0x%x\n", I2cMst());
                    break;
                }
                case 2:
                {
                    HalI2c_PortInit(cI2cPort1, cI2cMaster, cI2cAddr7Bits, 0x22, cI2cPortSpeed100k);
                    // D_PRINTF("[PortInitMstr]9000: 0x%x\n", I2cMst());
                    break;
                }
                case 3:
                {
                    HalI2c_PortInit(cI2cPort1, cI2cSlave, cI2cAddr7Bits, 0x22, 0);
                    // D_PRINTF("[PortInitSlav]9000: 0x%x\n", I2cMst());
                    break;
                }
                default:
                break;
            }
            #endif
            break;
        }
        case cIpcOpcExtraLed:
        {
            HalApb_ConfigGpio(cPin11, cOutput, TRUE);

            //D_PRINTF("0x%X, 0x%X, 0x%X\n", pMsg->param[0], pMsg->param[1], pMsg->param[2]);

            switch(pMsg->param[0])
            {
                case 0:
                {
                    D_PRINTF("LED|%d\n", pMsg->param[1]);
                    HalApb_SetGpioOutputValue(cPin11, pMsg->param[1]);
                    break;
                }

                case 1:
                {
                    extern const uint64_t gBlinkPattern[];
                    extern void LED_Blinking(void);
                    SharedVarApi_SetLedPattern(pMsg->param[2]);

                    D_PRINTF("Timer OnOff|%d, gBlinkPatternIdx|%d\n", pMsg->param[1], smLedBlinkInfo.BlinkPatternIdx);

                    HalSysTick_RegisterTimer(cLedBlinking, 50*pMsg->param[1], LED_Blinking, cSysTickModeContinuous);
                    break;
                }
                default:
                    break;
            }
            break;
        }
        case cIpcOpExtraWorkLoadLog:
        {
            if (pMsg->param[1] == 0)
            {
                D_PRINTF("[WLL]-------------Info--------------\n");
                D_PRINTF("[WLL]entryCnt:%d|retry%d|offset:%d\n", gWLLMainInfo.entryCnt, gWLLMainInfo.retry, gWLLMainInfo.offset);
                D_PRINTF("[WLL]recordBitmap:%x|saveOffset:%d\n", smWllRecordInfo.wllRecordBitmap, smWllRecordInfo.wllSaveOffset);
            }
            else if(pMsg->param[1] == 1)
            {
                WorkLoadLogMain_SetIntervalTime(pMsg->param[2]);
            }
            else
            {
                #if (DEBUGDUMP_ENABLE == TRUE)
                D_PRINTF("%s\n", (smSrsVucInfo.operationMode == ADMIN_MODE) ? "Admin mode" : "Debug Dump trigger");
                DebugDump_Trigger(pMsg->param[2], 0, 0, __FILE__, __LINE__);
                #endif
            }
            break;
        }
        case cIpcOpcAllPlpExceptionDump:
        {
            if (PLP_CHECK_STATUS(PLP_CHARGE) && (smPlpCoreStat[CPU_FUNC_HOST_MAIN] == FALSE))
            {
                // D_PRINTF("[EXTR] Pull Dump\n");
                #if (PLP_FAIL_FACTOR)
                DebugDump_PlpExDump();
                #endif
                // D_PRINTF("[EXTRA] cIpcOpcAllPlpExceptionDump\n");
                BEGIN_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
                smPlpExceptionDumpBmp |= BIT(_CPU_FUNC_);
                END_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
            }
            break;
        }
        case cIpcOpcExtraUartSwitch:
        {
            Debug_BufferOutCtrl(pMsg->param[0]);
            uartEN = pMsg->param[0];
            break;
        }
        case cIpcOpcExtraFde:
        {
            Fde_MonCmd(pMsg);
            break;
        }
        case cIpcOpcExtraThmlSetParam:
        {
            Temperature_ThmlSetParam(pMsg->param[0], pMsg->param[1], pMsg->param[2], pMsg->param[3]);
            break;
        }
        case cIpcOpcExtraMi:
        {
            NvmeMi_Dump(pMsg->param[0], pMsg->param[1]);
            break;
        }
        case cIpcOpcExtraDumpTcg:
        {
            #if (TCG_ENABLE)
            Tcg_MonCmd(pMsg);
            #endif
            break;
        }
        default:
        {
            D_PRINTF("[EXTRA]OP|%d\n", pMsg->hdr.b.opCode);
            break;
        }
    }
}

//-----------------------------------------------------------------------------
/**

**/
//-----------------------------------------------------------------------------
void Extra_ProcMonMsg(void)
{
    MsgMon_t* pMsg;

    pMsg = (MsgMon_t*)HalIpcc_PopConsumerQueueEntry(gExIpccCqMgr[cHpEx_CqMonCmd], sizeof(MsgMon_t));

    if (pMsg != NULL)
    {
        Extra_MonHandler(pMsg);
        HalIpcc_UpdateConsumerQueueRdPtr(gExIpccCqMgr[cHpEx_CqMonCmd], sizeof(MsgMon_t));
    }
}
