/*

* **********************************************************
*
* (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
*
* Confidential.
*
* **********************************************************

*/
//
//-----------------------------------------------------------------------------
//  This is Aging.c
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "AgInfoTypes.h"
#include "Aging.h"

//#include "BlkMgr.h"
#include "BuildPkg.h"
#include "Cache.h"
#include "RegEcu.h"
#include "RegApb.h"
#include "HalApb.h"

#include "Fio.h"
#include "SysInfo.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "Timer.h"
#include "Dram.h"
#include "DramTest.h"
#include "LutDbg.h"
#include "LutMain.h"
#include "LutProcessorIpc.h"
#include "SharedVarsSoc.h"
#include "Plp.h"
#include "HalSflash.h"
#include "SerialFlash.h"
#include "MemoryMapR8.h"

#include "ScreeningParameter.h"
#include "Ftl.h"

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
const uint32_t gAgingZebraPattern[32] =
{
    0xffffffff, 0x01000000, 0x55555555,0,0,0,0,0,
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0
};

const uint32_t gAgingMarchPattern[32] =
{
    0xffffffff, 0x0f0f0f0f, 0x10081008, 0x55555555, 0x01000100, 0, 0, 0,
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0
};

const uint64_t gAgingBurstPattern[32] =
{
    0x7fffffff7fffffff,//0
    0xffdfffffffdfffff,//1
    0x0123456789abcdef,//2
    0x0123456701234567,//3
    0x55aa55aa55aa55aa,//4
    0x0001000200040008,//5
    0xfffefffdfffbfff7,//6
    0x0102030405060708,//7
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0
};

const uint32_t gAgingSelfRefreshTestPattern[] =
{
    0xffffffff, 0x0f0f0f0f, 0x10081008 ,0x55555555
};
//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static void Aging_ManagerInit(void);
static void Aging_StepUpd(void);
static void Aging_StageUpd(void);
static void Aging_Err_Led_Manage(void);
static void Aging_Led_Manage(void);
static void Aging_Led_Display(void);
static void Aging_Wait_Complete(uint16_t mediaCqReq, uint8_t forceWait);
static void Aging_Erase(uint8_t OperatorMode, uint16_t die, uint16_t block,uint8_t validBmp,uint8_t validCnt);
static void Aging_Write(uint8_t OperatorMode,uint32_t die,uint32_t block, uint8_t plane, uint32_t page, uint8_t validBmp,uint8_t validCnt);
static void Aging_Read(uint8_t OperatorMode,uint32_t die, uint8_t plane, uint32_t block, uint32_t page);
static void Aging_EraseAll(uint8_t OperatorMode);
static void Aging_WriteAll(uint8_t OperatorMode);
static void Aging_ReadAll(uint8_t OperatorMode);
static void Aging_ErrorLog_Fill(FioReq_t *pCq ,Paa_t *paa);
static void Aging_EraseBlock(uint8_t OperatorMode, uint32_t block);
static void Aging_WriteBlock(uint8_t OperatorMode, uint32_t block);
static void Aging_ReadBlock(uint8_t OperatorMode, uint32_t block);
static void Aging_MPInfoRecord(uint8_t error, uint8_t type);
#if AGING_KIC_STYLE
static void Aging_PLP_Test(void);
static void Aging_SRAM_Test(void);
static void Aging_DRAM_Test(void);
static void Aging_SNF_Test(void);
static void Aging_NAND_Test(void);
static void Aging_Operator_INIT(uint8_t OperatorMode,uint8_t init_runtime);
static void Aging_Operator_Normal(uint8_t OperatorMode,uint8_t normal_runtime);
static void Aging_NandLogFormat_Fill(uint8_t mode,uint32_t runtime);
static void Aging_Screening_Done(uint8_t type,uint8_t step,uint32_t temp,uint8_t error,uint32_t time,uint32_t cycle);
static void Aging_CreatBuffer(void);
static void Aging_GetRandomSeq(uint16_t *array,uint16_t size);
static void Aging_RecordIBB(void);
#endif

//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
#if CHK_FW_TYPE(FW_AGING)

static void (*gAgingRoutineTbl[AGING_TEST_ITEM_NUM])(void) =
{
#if AGING_KIC_STYLE
    Aging_PLP_Test,             //0 AGING_STEP_PLP_Test
    Aging_SRAM_Test,            //1 AGING_STEP_SRAM_Test
    Aging_DRAM_Test,            //2 AGING_STEP_DRAM_Test
    Aging_SNF_Test,             //3 AGING_STEP_SNF_Test
    Aging_NAND_Test,            //4 AGING_STEP_NAND_Test
    Aging_Err_Led_Manage,       //5 AGING_STEP_Err_Led_Manage
#endif
};

// NAND Test Variable
uint8_t*   gEraseFailTimeBuf;
uint16_t*  gRandBlkBufSLC = NULL;
uint16_t*  gRandBlkBufTLC = NULL;
uint16_t*  gRandPageBufSLC = NULL;
uint16_t*  gRandPageBufTLC = NULL;
uint32_t*  gAgReadTestBuff = NULL;

uint8_t    gReEraseIndex,gOperatorMode,gTlcRunTime,gSlcRunTime;
uint16_t   gTempErrBlk[SI_NAND_MAX_CHANNEL][SI_NAND_MAX_CE][SI_NAND_MAX_LUN];
uint32_t   gAgNandIBBCnt;
uint32_t   gAgNandTlcErrCnt;
uint32_t   gAgNandSlcErrCnt;

AgReErase_t gReEraseTable[SI_NAND_MAX_DIE];
TimerTick_t gNandScreenTLCTick;
TimerTick_t gNandScreenSLCTick;
Paa_t       gAgFastPaaBuffer[SI_NAND_MAX_PLANE];

// SRAM Test Variable
uint8_t*   gAgSramTestBuffer;
uint32_t   gAgSramTestSize;

// DRAM Test Variable
uint8_t*   gAgDramTestBuffer;
uint32_t   gAgDramTestSize;

// LED Variable
uint8_t    gKIC_SelftestLEDRUN      = TRUE;
uint8_t    gKIC_SelftestpassLEDFlag = TRUE;
uint32_t   gledcount=0;

// Public Variable
uint32_t     gCurrAgingPeriodicTick;

AgNorData_t gAgNorData = {0};
AgLedMgr_t  gAgingLedMgr;
AgingMgr_t  gAgingMgr;
uint8_t     gAgFailFlag = FALSE;
uint8_t     gAgDoneTag = FALSE;
tSI_PAYLOAD_MPINFO* gAgMPInfoBuf;
//-----------------------------------------------------------------------------
/**
    Initial and allocate aging variables

    @param[in]  initMode
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Aging_ReadNorData(void)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    Debug_Log(cLogAging, cLogInfo, ("smCoreInitBMP[CPU_FUNC_LUT_MAIN] = %x \n",smCoreInitBMP[CPU_FUNC_LUT_MAIN]));

    HalSflash_Aging_Read(deviceId, (void*)&gAgNorData, SFH_EOLLOOP_BYTE, sizeof(AgNorData_t), pSfDevices); 


    if ( gAgNorData.oneTimeInitStepTime1 == DWORD_MASK)
    {
        gAgNorData.oneTimeInitStepTime1 = smCoreInitBMP[CPU_FUNC_LUT_MAIN];
    }
    else if ( gAgNorData.oneTimeInitStepTime2 == DWORD_MASK)
    {
        gAgNorData.oneTimeInitStepTime2 = smCoreInitBMP[CPU_FUNC_LUT_MAIN];
    }
    gAgNorData.eolDoneCnt = 0xAABBCCDD;

    if(HalSflash_Aging_EraseSector(deviceId, SFH_EOLLOOP_BYTE, SFH_EOLLOOP_COUNT, 3, pSfDevices) == cEcNoError)
    {
        if(HalSflash_Aging_Program(deviceId, (void*)&gAgNorData, SFH_EOLLOOP_BYTE, sizeof(AgNorData_t), pSfDevices) == cEcNoError)
        {
            if(HalSflash_Aging_Compare(deviceId, (void*)&gAgNorData, SFH_EOLLOOP_BYTE, sizeof(AgNorData_t), pSfDevices) == cEcNoError)
            {
                Debug_Log(cLogSerialFlash, cLogInfo, ("AG Data To NOR\n"));
            }
        }
    }

    HalSflash_Aging_Read(deviceId, (void*)&gAgNorData, SFH_EOLLOOP_BYTE, sizeof(AgNorData_t), pSfDevices); 

}   
//-----------------------------------------------------------------------------
/**
    Initial and allocate aging variables

    @param[in]  initMode
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Aging_OneTimeInit(InitBootMode_t initMode)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    gReEraseIndex     = 0;
    gOperatorMode     = AGING_TLC_MODE;
    gAgNandTlcErrCnt  = 0;
    gAgNandSlcErrCnt  = 0;
    gTlcRunTime       = 0;
    gSlcRunTime       = 0;

    gAgMPInfoBuf = (tSI_PAYLOAD_MPINFO*)DDR_AllocBuffer("MPInfo Buffer", SI_PAYLOAD_SIZE_MPINFO,  8);
    MEM_CLR((void*)gAgMPInfoBuf, ALIGN_CEIL(MBYTE, 8));
    HalSflash_Read(deviceId, (void*)gAgMPInfoBuf, SFH_MPINFO_BYTE, SI_PAYLOAD_SIZE_MPINFO, pSfDevices);

    gAgMPInfoBuf->d.StationCode[0].StationSignature = STATION_SIGNATURE_TEST1;
    gAgMPInfoBuf->d.StationCode[1].StationSignature = STATION_SIGNATURE_TEST2;
    gAgMPInfoBuf->d.StationSignature                = STATION_SIGNATURE_AVER;
    gAgMPInfoBuf->d.AgingSignature                  = STATION_SIGNATURE_AGIN;

    Aging_ManagerInit();
    Aging_Led_Manage();
    Aging_CreatBuffer();

    #if (AGING_FAST_TEST == TRUE)
    gAgNorData.agResult = 0xFFFF;
    #endif
}

//-----------------------------------------------------------------------------
/**
    Initial aging manager
**/
//-----------------------------------------------------------------------------
static void Aging_ManagerInit(void)
{
    MEM_CLR(&gAgingMgr, sizeof(AgingMgr_t));

    gAgingLedMgr.Mode       = AGING_LED_MODE_INIT;
    gAgingMgr.Stage         = AGING_STAGE_PRETEST;
    gAgingMgr.Step          = AGING_STEP_PLP_Test;
    gKIC_SelftestLEDRUN     = TRUE;
    SYSINFO->d.MPInfo.d.AgingLED = AGING_LED_FLAG;
}

//-----------------------------------------------------------------------------
/**
    Aging Entrance
**/
//-----------------------------------------------------------------------------
void Aging_Entrance(uint32_t waitTime, uint32_t doneResult)
{
    if ((doneResult != AGING_DONE_PASS_VALIDTAG) && ((doneResult != AGING_DONE_FAIL_VALIDTAG)))
    {
        if (smAgUartSwitch == AGING_UARTSWITCH_RECEIVE_UART_CMD) return;

        #if (AGING_FAST_TEST == TRUE)
        gScreeningParameter->Wait_time = 20;
        #endif

        if (gAgingMgr.Stage == AGING_STAGE_PRETEST)
        {
            if (waitTime <= gScreeningParameter->Wait_time)
            {
                if (gAgingLedMgr.Mode == AGING_LED_MODE_INIT)
                {
                    Debug_Log(cLogAging, cLogInfo, ("Aging_Led_Display\n"));
                    //Aging_Led_Manage();
                }

                if (gAgingMgr.Stage == AGING_STAGE_PRETEST)
                    gAgingLedMgr.Mode = AGING_LED_MODE_PRETEST;
                else
                    gAgingLedMgr.Mode = AGING_LED_MODE_END;
                return;
            }
            else
            {
                smAgUartSwitch = AGING_UARTSWITCH_ENTRANCE_AGING;
                #if (_MODEL_TYPE_ == TYPE_U2)
                Debug_BufferOutCtrl(ENABLE);
                #endif
                gAgingLedMgr.Mode = AGING_LED_MODE_INIT;
                gAgingMgr.Stage = AGING_STAGE_RUNTIME;
            }
        }
        else if (gAgingMgr.Stage == AGING_STAGE_RUNTIME)
        {
            gAgingRoutineTbl[gAgingMgr.Step]();
            Aging_StepUpd();
        }
        //else //for debug
        //{
        //    if (gAgingMgr.Tick++ < 3)
        //        Debug_Log(cLogAging, cLogInfo, ("Aging Error Stage:%d\n",gAgingMgr.Stage));
        //}
    }
    else
    {
        uint8_t retry = 3;
        SfDeviceIndex_t deviceId = cSfDeviceIndex0;
        SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
        
        if (doneResult == AGING_DONE_PASS_VALIDTAG)
        {
            gAgingLedMgr.Mode = AGING_LED_SELFTESTPASS;
            //if (gAgingMgr.Tick++ < 3) //for debug
            //    Debug_Log(cLogAging, cLogInfo, ("Aging ever Done -> pass\n"));
        }
        else if (doneResult == AGING_DONE_FAIL_VALIDTAG)
        {
            gAgingLedMgr.Mode = AGING_LED_SELFTESTFAIL;
            //if (gAgingMgr.Tick++ < 3) //for debug
            //    Debug_Log(cLogAging, cLogInfo, ("Aging ever Done -> fail\n"));
        }

    }
}

//-----------------------------------------------------------------------------
/**
    update aging step
**/
//-----------------------------------------------------------------------------
static void Aging_StepUpd(void)
{
    if(gAgingMgr.Step < AGING_STEP_Err_Led_Manage)
    {
        gAgingMgr.Step++;
    }

    Debug_Log(cLogAging, cLogInfo, ("[AG  ] agResult|0x%4x Stage|%d Step|%d  \n", gAgNorData.agResult, gAgingMgr.Stage, gAgingMgr.Step));
}

//-----------------------------------------------------------------------------
/**
    Manage KIC style selftest led error Code
**/
//-----------------------------------------------------------------------------
static void Aging_Err_Led_Manage(void)
{
#if (AGING_KIC_STYLE == TRUE)

    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint8_t retrycnt = 3;

    for(uint8_t i = 0; i < AGING_TEST_ITEM_NUM; i++)
    {
        if((gLog_Format->Screening_Completion_HIST.Screening_Completion_Log[i][0].b.error) != cAgScreening_NoError)
        {
            Debug_Log(cLogAging, cLogInfo, ("[LEDManage] with error\n"));
            gKIC_SelftestpassLEDFlag = FALSE; // self test fail
        }
    }

    if(gKIC_SelftestpassLEDFlag == TRUE)
    {
        Debug_Log(cLogAging, cLogInfo, ("[LED Manage] SELFTESTPASS\n"));
        gAgingLedMgr.Mode = AGING_LED_SELFTESTPASS;
        #if (AGING_LED_CHAMBER == FALSE)
        gKIC_SelftestLEDRUN = FALSE;
        #endif
        gAgNorData.agResult = AGING_DONE_PASS_VALIDTAG;
    }
    else
    {
        Debug_Log(cLogAging, cLogInfo, ("[LED Manage] SELFTESTFAIL\n"));
        gAgingLedMgr.Mode = AGING_LED_SELFTESTFAIL;
        #if (AGING_LED_CHAMBER == TRUE)
        gKIC_SelftestLEDRUN = FALSE;
        #endif
        gAgNorData.agResult = AGING_DONE_FAIL_VALIDTAG;
    }

    if(HalSflash_Aging_EraseSector(deviceId, SFH_EOLLOOP_BYTE, SFH_EOLLOOP_COUNT, retrycnt, pSfDevices) == cEcNoError)
    {
        if(HalSflash_Aging_Program(deviceId, (void*)&gAgNorData, SFH_EOLLOOP_BYTE, sizeof(AgNorData_t), pSfDevices) == cEcNoError)
        {
            if(HalSflash_Aging_Compare(deviceId, (void*)&gAgNorData, SFH_EOLLOOP_BYTE, sizeof(AgNorData_t), pSfDevices) == cEcNoError)
            {
                Debug_Log(cLogSerialFlash, cLogInfo, ("AG Data To NOR\n"));
            }
        }
    }

    Log_Write();

    gAgDoneTag = TRUE;

    Debug_Log(cLogSerialFlash, cLogInfo, ("Aging DONE\n"));
#endif
}

//-----------------------------------------------------------------------------
/**
    Aginging periodic timer handler
**/
//-----------------------------------------------------------------------------
void Aging_TimerHandlerPeriodic(void)
{
    gCurrAgingPeriodicTick++;
    #if (_MODEL_TYPE_ == TYPE_E3S)
    if ((!((gAgNorData.agResult == AGING_DONE_PASS_VALIDTAG)||(gAgNorData.agResult == AGING_DONE_FAIL_VALIDTAG)))||(gAgDoneTag == TRUE))
    #endif
    {
        Aging_Led_Timer(&gCurrAgingPeriodicTick);
    }
}

//-----------------------------------------------------------------------------
/**
    Aginging periodic 1s
**/
//-----------------------------------------------------------------------------
void Aging_Timer1sIrqHandler(void)
{
    if ((rApb.testpinOutputEnable.b.PIN_GPIO_OE & (1 << cPin11)) && (rApb.testpinPullupAndPulldownEnable.all & (1 << cPin11)))
    {
        static uint32_t ledSet;
        ledSet = HalApb_GetGpioInputValue(cPin11);
        ledSet ^= ENABLE;
        HalApb_SetGpioOutputValue(cPin11, ledSet);
    }
}

//-----------------------------------------------------------------------------
/**
    Manage LED
**/
//-----------------------------------------------------------------------------
static void Aging_Led_Manage(void)
{
    HalApb_ConfigGpio(cPin11, cOutput, 1);
    HalApb_SetGpioOutputValue(cPin11, 1);
    #if (_MODEL_TYPE_ == TYPE_E3S)
    if (!((gAgNorData.agResult == AGING_DONE_PASS_VALIDTAG)||(gAgNorData.agResult == AGING_DONE_FAIL_VALIDTAG)))
    {
        HalApb_Uart1TxEnable(ENABLE);
    }
    else
    {
        HalApb_Uart1TxEnable(DISABLE);
    }
    #endif
}

//-----------------------------------------------------------------------------
/**
    Display LED
**/
//-----------------------------------------------------------------------------
static void Aging_Led_Display(void)
{
    if (gAgingLedMgr.Mode == AGING_LED_MODE_INIT)
    {
        Debug_Log(cLogAging, cLogInfo, ("Aging_Led_Display\n"));

        Aging_Led_Manage();
    }

    if (gAgingMgr.Stage == AGING_STAGE_PRETEST) gAgingLedMgr.Mode = AGING_LED_MODE_PRETEST;
    else                                        gAgingLedMgr.Mode = AGING_LED_MODE_END;

}


//-----------------------------------------------------------------------------
/**
    Control LED Timer
**/
//-----------------------------------------------------------------------------
void Aging_Led_Timer(uint32_t* tick)
{
#if (AGING_KIC_STYLE == TRUE)
// ---------------------------- KIC Style LED----------------------------------------
#if (AGING_LED_CHAMBER == TRUE)
//------------------------------  for Chamber ------------------------------------------------
    uint32_t ledTime = 0;
    if(gKIC_SelftestLEDRUN == TRUE)
    {
        switch (gAgingLedMgr.Mode)
        {
            case AGING_LED_MODE_PRETEST:
                if ((gAgingLedMgr.Flag == AGING_LED_ON) || (gAgingLedMgr.Flag == AGING_LED_OFF))
                {
                    ledTime = 100;
                }
                break;

            case AGING_LED_SELFTESTPASS:
                if ((gAgingLedMgr.Flag == AGING_LED_ON) || (gAgingLedMgr.Flag == AGING_LED_OFF))
                {
                    ledTime = 50;
                }
                break;

            case AGING_LED_CHAMBERRUN:
                if ((gAgingLedMgr.Flag == AGING_LED_ON) || (gAgingLedMgr.Flag == AGING_LED_OFF))
                {
                    ledTime = 1000;
                }
                break;

            default:
                break;
        }

        if (*tick >= ledTime)
        {
            *tick  = 0;
            if (gAgingLedMgr.Flag == AGING_LED_OFF)
            {
                HalApb_SetGpioOutputValue(cPin11, 0); // ON
                gAgingLedMgr.Flag = AGING_LED_ON;
                #if (_MODEL_TYPE_ == TYPE_E3S)
                rApb.uartPinControl.b.UART1_TX_OUT = 1;
                #endif
            }
            else
            {
                HalApb_SetGpioOutputValue(cPin11, 1); // OFF
                gAgingLedMgr.Flag = AGING_LED_OFF;
                #if (_MODEL_TYPE_ == TYPE_E3S)
                rApb.uartPinControl.b.UART1_TX_OUT = 0;
                #endif
            }
        }
    }
    else
    {
        if((gAgingLedMgr.Mode == AGING_LED_SELFTESTFAIL) || (gAgingLedMgr.Mode == AGING_LED_UPDSCREENLOGFAIL))
        {
            //D_PRINTF("LED Fail set value \n"); //kevin
            HalApb_SetGpioOutputValue(cPin11, 1);// OFF
        }
    }

#else //------------------------------  for KIC ------------------------------------------------
    uint32_t ledTime = 0;
    if(gKIC_SelftestLEDRUN == TRUE)
    {
        switch (gAgingLedMgr.Mode)
        {
            case AGING_LED_MODE_PRETEST:
                if (gAgingLedMgr.Flag == AGING_LED_ON)
                {
                    ledTime = 2000; //on 2 sec
                }
                else
                {
                    ledTime = 3000; //off 3sec
                }
                break;

          case AGING_LED_SRAMSELFTEST:
              if(gledcount < AGING_LED_KIC_SRAM)
              {
                  ledTime = 500; //0.5sec
              }
              else
              {
                  ledTime = 2000;
              }
              break;

         case AGING_LED_DRAMSELFTEST:
             if(gledcount < AGING_LED_KIC_DRAM)
             {
                 ledTime = 500; //0.5sec
                 //D_PRINTF("Flag|%x gledcount|%d ledTime|%d\n",gAgingLedMgr.Flag,gledcount,ledTime );
                 if (gAgingLedMgr.Flag == AGING_LED_ON)
                 {
                     //D_PRINTF("[LED ON]Flag|%x gledcount|%d ledTime|%d\n",gAgingLedMgr.Flag,gledcount,ledTime );
                 }
             }
             else
             {
                 ledTime = 2000;
             }
             break;

        case AGING_LED_SNFTEST:
            if(gledcount < AGING_LED_KIC_NOR)
            {
                ledTime = 500; //0.5sec
            }
            else
            {
                ledTime = 2000;
            }
            break;

        case AGING_LED_NANDTEST:
            if(gledcount < AGING_LED_KIC_NAND)
            {
                ledTime = 500; //0.5sec
            }
            else
            {
                ledTime = 2000;
            }
            break;

        case AGING_LED_UPDSCREENLOGFAIL:
            if (gAgingLedMgr.Flag == AGING_LED_ON)
            {
                ledTime = 3000;
            }
            else
            {
                ledTime = 3000;
            }
            break;

        case AGING_LED_SELFTESTFAIL:
            if ((gAgingLedMgr.Flag == AGING_LED_ON) || (gAgingLedMgr.Flag == AGING_LED_OFF))
            {
                ledTime = 100;
            }
            break;

        default:
            break;
        }

        if (*tick >= ledTime)
        {
            *tick  = 0;
            if (gAgingLedMgr.Flag == AGING_LED_OFF)
            {
                if(gAgingLedMgr.Mode != AGING_LED_MODE_PRETEST)
                {
                    //D_PRINTF("ONONONON\n");
                    HalApb_SetGpioOutputValue(cPin11, 0); // ON
                    if(gAgingLedMgr.Mode == AGING_LED_SRAMSELFTEST)
                    {
                        if(gledcount >= AGING_LED_KIC_SRAM) gledcount = 0;
                    }
                    else if(gAgingLedMgr.Mode == AGING_LED_DRAMSELFTEST)
                    {
                        if(gledcount >= AGING_LED_KIC_DRAM) gledcount = 0;
                    }
                    else if(gAgingLedMgr.Mode == AGING_LED_SNFTEST)
                    {
                        if(gledcount >= AGING_LED_KIC_NOR)  gledcount = 0;
                    }
                    else if(gAgingLedMgr.Mode == AGING_LED_NANDTEST)
                    {
                        if(gledcount >= AGING_LED_KIC_NAND) gledcount = 0;
                    }
                }
                gAgingLedMgr.Flag = 0x4E4F444C;
            }
            else
            {
                if(gAgingLedMgr.Mode != AGING_LED_MODE_PRETEST)
                {
                    //D_PRINTF("OFFOFFOFF\n");
                    HalApb_SetGpioOutputValue(cPin11, 1); // OFF
                    gledcount++;
                }
                gAgingLedMgr.Flag = AGING_LED_OFF;
            }
        }
    }
    else // selftest end and pass
    {
        if(gAgingLedMgr.Mode == AGING_LED_SELFTESTPASS)
        {
            //D_PRINTF("LED pass set value \n"); //kevin
            HalApb_SetGpioOutputValue(cPin11, 0);  // ON
        }
    }
#endif
// -------------------------------KIC  end ---------------------------------
#else
    //ori code
/*
    uint32_t ledTime = 0;

    //D_PRINTF("tick|%d ledTime|%d\n", *tick, ledTime);// kevin

    switch (gAgingLedMgr.Mode)
    {
        case AGING_LED_MODE_PRETEST:
        ledTime = 100; // 5 blink per sec
        break;

        case AGING_LED_MODE_END:
            if (gAgingLedMgr.ErrLoop > (gAgingMgr.Info.ErrorCode & gAgingLedMgr.ErrHiLo))
                ledTime = (gAgingLedMgr.ErrHiLo == 0xF0) ? 1000 : 3000; // intv_Hi2Lo : intv_Lo2Hi
            else
                ledTime = (gAgingMgr.Info.ErrorCode & 0xFF)  ? 200 : 50; // FAIL : PASS // if pass 10 blink per sec
            break;

        default:
            gAgingLedMgr.ErrHiLo = 0xF0;
            gAgingLedMgr.ErrLoop = 0;
            break;
    }

    if (*tick >= ledTime)
    {
        *tick = 0;
        if (gAgingLedMgr.Flag == 0xFFFFFFFF)
        {
            gAgingLedMgr.Flag = 0x4E4F444C;
        }
        else
        {
            gAgingLedMgr.Flag = 0xFFFFFFFF;

            if (gAgingMgr.Info.ErrorCode)
            {
                if ((ledTime == 1000) || (ledTime == 3000))
                {
                    gAgingLedMgr.ErrLoop = 0;
                    gAgingLedMgr.ErrHiLo  = (gAgingLedMgr.ErrHiLo == 0xF0) ? 0xF: 0xF0;
                }
                gAgingLedMgr.ErrLoop += (gAgingLedMgr.ErrHiLo == 0xF0) ? 0x10 : 0x1;
                gAgingLedMgr.Flag = (gAgingLedMgr.ErrLoop > (gAgingMgr.Info.ErrorCode & gAgingLedMgr.ErrHiLo)) ? 0x4E4F444C : gAgingLedMgr.Flag;
            }
        }
    }
*/
#endif
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_ErrorLog_Fill(FioReq_t *pCq ,Paa_t *paa)
{
    if((pCq->reqHdr.op  == cReqMediaErase)||(pCq->reqHdr.op  == cReqMediaWrite))
    {
        if(gAgNandTlcErrCnt < NAND_SCREEN_TLC_ERRORLOGNUM)
        {
            if(pCq->reqHdr.op  == cReqMediaErase)
            {
                gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_error_description      = TLC_ERASE_ERROR_RETRYFAIL;
                gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].Loop_Count                  = gTlcRunTime;
                gLog_Format->NAND_Screening_Result_Summary_for_the_current_screening_parameters.Erase_Status_Fail_Count++;
            }
            else if(pCq->reqHdr.op  == cReqMediaWrite)
            {
                gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_error_description      = TLC_PROGRAM_ERROR;
                gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].Loop_Count                  = gTlcRunTime;
                gLog_Format->NAND_Screening_Result_Summary_for_the_current_screening_parameters.Write_Status_Fail_Count++;
            }

            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].Error_Time                  = (gScreeningParameter->NAND_Life_End_Test_Count ? 0 : HalTimer_GetElapsedTimesec(gNandScreenTLCTick));
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.plane    = paa->b.plane;
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.block    = paa->b.block;
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.lun      = paa->b.lun;
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.ce       = paa->b.ce;
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.channel  = paa->b.ch;
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_Page_Address           = paa->b.page;
            gLog_Format->PBB_Number_current_screening[GET_BAD_BLOCK_PANNE_TABLE_IDX(paa->b.ch,paa->b.ce,paa->b.lun,paa->b.plane)]++;
            gAgNandTlcErrCnt++;
        }
        else
        {
            gLog_Format->PBB_Number_current_screening[GET_BAD_BLOCK_PANNE_TABLE_IDX(paa->b.ch,paa->b.ce,paa->b.lun,paa->b.plane)]++;
        }
    }
    else if ((pCq->reqHdr.op  == cReqMediaEraseSlc)||(pCq->reqHdr.op  == cReqMediaWriteSlc))
    {
        if(gAgNandSlcErrCnt < NAND_SCREEN_SLC_ERRORLOGNUM)
        {
            if(pCq->reqHdr.op  == cReqMediaEraseSlc)
            {
                gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_error_description      = SLC_ERASE_ERROR_RETRYFAIL;
                gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].Loop_Count                  = gSlcRunTime;
                gLog_Format->NAND_Screening_Result_Summary_for_the_current_screening_parameters.Erase_Status_Fail_Count++;
            }
            else if(pCq->reqHdr.op  == cReqMediaWriteSlc)
            {
                gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_error_description      = SLC_PROGRAM_ERROR;
                gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].Loop_Count                  = gSlcRunTime;
                gLog_Format->NAND_Screening_Result_Summary_for_the_current_screening_parameters.Write_Status_Fail_Count++;
            }
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].Error_Time                  = (gScreeningParameter->NAND_Life_End_Test_Count ? 0 : HalTimer_GetElapsedTimesec(gNandScreenSLCTick));
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_BLK_Address.b.plane    = paa->b.plane;
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_BLK_Address.b.block    = paa->b.block;
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_BLK_Address.b.lun      = paa->b.lun;
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_BLK_Address.b.ce       = paa->b.ce;
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_BLK_Address.b.channel  = paa->b.ch;
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_Page_Address           = paa->b.page;
            gLog_Format->PBB_Number_current_screening[GET_BAD_BLOCK_PANNE_TABLE_IDX(paa->b.ch,paa->b.ce,paa->b.lun,paa->b.plane)]++;
            gAgNandSlcErrCnt++;

        }
        else
        {
            gLog_Format->PBB_Number_current_screening[GET_BAD_BLOCK_PANNE_TABLE_IDX(paa->b.ch,paa->b.ce,paa->b.lun,paa->b.plane)]++;
        }
    }
    else if (pCq->reqHdr.op  == cReqMediaRead)
    {
        if(gAgNandTlcErrCnt < NAND_SCREEN_TLC_ERRORLOGNUM)
        {
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_error_description      = TLC_READ_ERROR_RETRYFAIL;
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].Loop_Count                  = gTlcRunTime;
            gLog_Format->NAND_Screening_Result_Summary_for_the_current_screening_parameters.Retry_Read_Error_Count++;
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].Corrected_Bit_Count         = 0xFFFF;
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].Error_Time                  = HalTimer_GetElapsedTimesec(gNandScreenTLCTick);
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.plane    = paa->b.plane;
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.block    = paa->b.block;
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.lun      = paa->b.lun;
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.ce       = paa->b.ce;
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.channel  = paa->b.ch;
            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_Page_Address           = paa->b.page;
            gLog_Format->PBB_Number_current_screening[GET_BAD_BLOCK_PANNE_TABLE_IDX(paa->b.ch,paa->b.ce,paa->b.lun,paa->b.plane)]++;
            gAgNandTlcErrCnt++;
        }
        else
        {
            gLog_Format->PBB_Number_current_screening[GET_BAD_BLOCK_PANNE_TABLE_IDX(paa->b.ch,paa->b.ce,paa->b.lun,paa->b.plane)]++;
        }
    }
    else if (pCq->reqHdr.op  == cReqMediaReadSlc)
    {
        if(gAgNandSlcErrCnt < NAND_SCREEN_SLC_ERRORLOGNUM)
        {
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_error_description      = SLC_READ_ERROR_RETRYFAIL;
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].Loop_Count                  = gSlcRunTime;
            gLog_Format->NAND_Screening_Result_Summary_for_the_current_screening_parameters.Retry_Read_Error_Count++;
            gLog_Format->NAND_SLC_Error_Log[gAgNandTlcErrCnt].Corrected_Bit_Count         = 0xFFFF;
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].Error_Time                  = HalTimer_GetElapsedTimesec(gNandScreenSLCTick);
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_BLK_Address.b.plane    = paa->b.plane;
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_BLK_Address.b.block    = paa->b.block;
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_BLK_Address.b.lun      = paa->b.lun;
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_BLK_Address.b.ce       = paa->b.ce;
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_BLK_Address.b.channel  = paa->b.ch;
            gLog_Format->NAND_SLC_Error_Log[gAgNandSlcErrCnt].NAND_Page_Address           = paa->b.page;
            gLog_Format->PBB_Number_current_screening[GET_BAD_BLOCK_PANNE_TABLE_IDX(paa->b.ch,paa->b.ce,paa->b.lun,paa->b.plane)]++;
            gAgNandSlcErrCnt++;
        }
        else
        {
            gLog_Format->PBB_Number_current_screening[GET_BAD_BLOCK_PANNE_TABLE_IDX(paa->b.ch,paa->b.ce,paa->b.lun,paa->b.plane)]++;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Wait for specific ipcc queue erase complete

    Input       : U16 specific queue, U8 force Wait complete
    return      : N/A
**/
//-----------------------------------------------------------------------------
static void Aging_Wait_Complete(uint16_t mediaCqReq, uint8_t forceWait)
{
    Paa_t    paa, errpaa;
    uint16_t plstCnt,errType,test;
    uint8_t  idx,tempPln = 0xFF;
    bool     cmplt = FALSE;

    do
    {
        MsgReqCq_t* pMsg;
        FioReq_t    *pCq;

        pMsg = HalIpcc_PopConsumerQueueEntry(gLutIpccCqMgr[mediaCqReq], sizeof(MsgReqCq_t));
        if (pMsg != NULL)
        {
            pCq = &gFioReqBuf[pMsg->reqHdr.rid];

            FIO_PopReq(FIO_REQ_POOL_WAIT_DONE, pCq);

            if (pMsg->error)
            {
                if((pCq->reqHdr.op  == cReqMediaErase)||(pCq->reqHdr.op  == cReqMediaWrite))
                {
                    paa.b.ch = DIE_TO_CH(pCq->reqHdr.die);
                    paa.b.ce = DIE_TO_CE(pCq->reqHdr.die);
                    paa.b.lun = DIE_TO_LN(pCq->reqHdr.die);
                    paa.b.block = pCq->sq.paaL.ru;

                    for (uint8_t pln = 0; pln < gNfInfo.numPlane; pln++)
                    {
                        if ((pCq->sq.plCnt == 1) ? (pCq->sq.plBmp & BIT(pln)) : ((pMsg->error & BIT(pln)) && (pCq->sq.plBmp & BIT(pln))))
                        {
                            paa.b.plane = pln;

                            if((ERASEFAILTIME_TABLE(LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch),paa.b.plane)) && (pCq->reqHdr.op  == cReqMediaErase))
                            {
                                ERASEFAILTIME_TABLE(LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch),paa.b.plane) = 0;

                                gReEraseIndex++;
                                gReEraseTable[gReEraseIndex].block = paa.b.block;
                                gReEraseTable[gReEraseIndex].plane = paa.b.plane;
                                gReEraseTable[gReEraseIndex].die   = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
                            }
                            else
                            {
                                AG_CLR_PU_RU_PL_BMP(LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch), paa.b.block, paa.b.plane);

                                errpaa.b.block = AGING_GET_PBLK(paa.b.block, paa.b.plane);
                                errpaa.b.ch    = paa.b.ch;
                                errpaa.b.ce    = paa.b.ce;
                                errpaa.b.lun   = paa.b.lun;

                                if((gTempErrBlk [errpaa.b.ch][errpaa.b.ce][errpaa.b.lun] != errpaa.b.block) && (paa.b.plane!=tempPln))
                                {
                                    tempPln = paa.b.plane;
                                    gTempErrBlk [errpaa.b.ch][errpaa.b.ce][errpaa.b.lun] = errpaa.b.block;
                                    SYSINFO->d.PlistCnt.d.PListCntTotal.wCount[errpaa.b.ch][errpaa.b.ce][errpaa.b.lun]++;
                                    Aging_ErrorLog_Fill(pCq, &paa);
                                }
                            }
                        }
                    } //for
                }
                else if ((pCq->reqHdr.op  == cReqMediaEraseSlc)||(pCq->reqHdr.op  == cReqMediaWriteSlc))
                {
                    MEM_COPY(&paa, &gFioPaaBuf[FIO_GET_BUF_IDX(pCq->reqHdr.rid)], sizeof(Paa_t));

                    for (uint8_t pln = 0; pln < gNfInfo.numPlane; pln++)
                    {
                        if (pMsg->error & BIT(pln))
                        {
                            paa.b.plane = pln;
                            // D_PRINTF("EEEE  CH = %d ,CE = %d , LUN = %d ,PLN = %d ,BLK = %d \n",paa.b.ch,paa.b.ce,paa.b.lun,paa.b.plane,paa.b.block);

                            if((ERASEFAILTIME_TABLE(LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch),paa.b.plane)) && (pCq->reqHdr.op  == cReqMediaErase))
                            {
                                ERASEFAILTIME_TABLE(LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch),paa.b.plane) = 0;

                                gReEraseIndex++;
                                gReEraseTable[gReEraseIndex].block = paa.b.block;
                                gReEraseTable[gReEraseIndex].plane = paa.b.plane;
                                gReEraseTable[gReEraseIndex].die   = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
                            }
                            else
                            {
                                AG_CLR_PU_RU_PL_BMP(LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch), paa.b.block, paa.b.plane);
                                errpaa.b.block = AGING_GET_PBLK(paa.b.block, paa.b.plane);
                                errpaa.b.ch    = paa.b.ch;
                                errpaa.b.ce    = paa.b.ce;
                                errpaa.b.lun   = paa.b.lun;

                                if((gTempErrBlk [errpaa.b.ch][errpaa.b.ce][errpaa.b.lun] != errpaa.b.block) && (paa.b.plane!=tempPln))
                                {
                                    tempPln = paa.b.plane;
                                    gTempErrBlk [errpaa.b.ch][errpaa.b.ce][errpaa.b.lun] = errpaa.b.block;
                                    SYSINFO->d.PlistCnt.d.PListCntTotal.wCount[errpaa.b.ch][errpaa.b.ce][errpaa.b.lun]++;
                                    Aging_ErrorLog_Fill(pCq, &paa);
                                }
                            }
                        }
                    } //for
                }
                else if (pCq->reqHdr.op  == cReqMediaRead)
                {
                    paa.b.ch       = DIE_TO_CH(pCq->reqHdr.die);
                    paa.b.ce       = DIE_TO_CE(pCq->reqHdr.die);
                    paa.b.lun      = DIE_TO_LN(pCq->reqHdr.die);
                    paa.b.plane    = M_PAA_TO_PLANE(pCq->sq.paaAddr);
                    paa.b.block    = M_PAA_TO_BLOCK(pCq->sq.paaAddr);
                    paa.b.page     = M_PAA_TO_WL(pCq->sq.paaAddr) * gNfInfo.numProgUnit + M_PAA_TO_SUBPAGES(pCq->sq.paaAddr);
                    errpaa.b.block = AGING_GET_PBLK(paa.b.block, paa.b.plane);
                    errpaa.b.ch    = paa.b.ch;
                    errpaa.b.ce    = paa.b.ce;
                    errpaa.b.lun   = paa.b.lun;

                    // D_PRINTF("BBBB H = %d ,CE = %d , LUN = %d ,PLN = %d ,BLK = %d ,page = %d\n",paa.b.ch,paa.b.ce,paa.b.lun,paa.b.plane,paa.b.block,paa.b.page);
                    AG_CLR_PU_RU_PL_BMP(LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch), paa.b.block, paa.b.plane);

                    if(gTempErrBlk [errpaa.b.ch][errpaa.b.ce][errpaa.b.lun] != errpaa.b.block)
                    {
                        gTempErrBlk [errpaa.b.ch][errpaa.b.ce][errpaa.b.lun] = errpaa.b.block;
                        Aging_ErrorLog_Fill(pCq, &paa);
                    }
                }
                else if (pCq->reqHdr.op  == cReqMediaReadSlc)
                {
                    paa.all = pCq->sq.paaAddr;
                    errpaa.b.block = AGING_GET_PBLK(paa.b.block, paa.b.plane);
                    errpaa.b.ch    = paa.b.ch;
                    errpaa.b.ce    = paa.b.ce;
                    errpaa.b.lun   = paa.b.lun;
                    AG_CLR_PU_RU_PL_BMP(LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch), paa.b.block, paa.b.plane);

                    if(gTempErrBlk [errpaa.b.ch][errpaa.b.ce][errpaa.b.lun] != errpaa.b.block)
                    {
                        gTempErrBlk [errpaa.b.ch][errpaa.b.ce][errpaa.b.lun] = errpaa.b.block;
                        Aging_ErrorLog_Fill(pCq, &paa);
                    }
                }
                else
                {
                    ASSERT(0);
                }

            } //if (pMsg->error)

            pCq->sq.flag = 0;
            FIO_PushReq(FIO_REQ_POOL_FREE, pCq);
            HalIpcc_UpdateConsumerQueueRdPtr(gLutIpccCqMgr[mediaCqReq], sizeof(MsgReqCq_t));
            cmplt   = TRUE;
        }//if (pMsg != NULL)
    }while (cmplt == FALSE && forceWait == TRUE);
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_Erase(uint8_t OperatorMode, uint16_t die, uint16_t block,uint8_t validBmp,uint8_t validCnt)
{
    Error_t    error;
    FioReq_t   *pReq;
    MsgReqSq_t msgSq;
    uint32_t   paaIdx;
    uint8_t    mediaCqReq,mediaSqReq;
    Paa_t      paa;

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == 0)
    {
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Aging_Wait_Complete(mediaCqReq, FALSE);
        }
    }

    pReq                     = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pReq->reqHdr.cpuId       = (_CLUSTER_ * 4 + _CORE_);
    pReq->reqHdr.die         = die;
    pReq->sq.css             = CACHE_NORMERASE;

    if(OperatorMode == AGING_TLC_MODE)
    {
        pReq->reqHdr.op      = cReqMediaErase;
        pReq->sq.plCnt       = validCnt;
        pReq->sq.plBmp       = validBmp;
        pReq->sq.flag        = 0;
        pReq->sq.paaL.ru     = block;
        pReq->sq.paaL.page   = 0;
    }
    else
    {
        pReq->reqHdr.op      = cReqMediaEraseSlc;
        pReq->sq.paaCnt      = validCnt;
        paa.all              = 0;
        paa.b.ch             = DIE_TO_CH(pReq->reqHdr.die);
        paa.b.ce             = DIE_TO_CE(pReq->reqHdr.die);
        paa.b.lun            = DIE_TO_LN(pReq->reqHdr.die);
        paa.b.block          = block;
        paa.b.page           = 0;
        for (uint8_t idx = 0; idx < validCnt; idx++)
        {
            paa.b.plane = FFS(validBmp);
            BIT_CLR(validBmp, BIT(paa.b.plane));
            gAgFastPaaBuffer[idx].all = paa.all;
        }
        pReq->sq.paaAddr     = (uint32_t)(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)]);
        MEM_COPY(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)], &gAgFastPaaBuffer[0], sizeof(Paa_t)*validCnt);
    }

    MEM_COPY((uint8_t*)(&(msgSq.reqHdr)) , (uint8_t*)(&(pReq->reqHdr)) , sizeof(FioReqHeader_t));
    MEM_COPY((uint8_t*)(&(msgSq.sq))     , (uint8_t*)(&(pReq->sq))  , sizeof(FioReqSq_t));

    mediaSqReq  = cLutB0_SqIoCmd + BE_CORE_ID(pReq->reqHdr.die);
    error = LutCore_SendReqMsg(mediaSqReq, (void*)&msgSq, sizeof(MsgReqSq_t));
    while (error != cEcNoError)
    {
        mediaCqReq = cB02Lut_CqReqDone + BE_CORE_ID(pReq->reqHdr.die);
        Aging_Wait_Complete(mediaCqReq, FALSE);
        error = LutCore_SendReqMsg(mediaSqReq, (void*)&msgSq, sizeof(MsgReqSq_t));
    }
    FIO_PushReq(FIO_REQ_POOL_WAIT_DONE, pReq); // todo: Pop from List
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_Write(uint8_t OperatorMode,uint32_t die,uint32_t block, uint8_t plane, uint32_t page, uint8_t validBmp,uint8_t validCnt)
{
    Error_t   error;
    FioReq_t  *pReq;
    MsgReqSq_t msgSq;
    MsgReqCq_t* pMsg;
    FioReq_t    *pCq;
    uint32_t  paaIdx ,mediaCqReq, mediaSqReq;

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == 0)
    {
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Aging_Wait_Complete(mediaCqReq, FALSE);
        }
    }

    pReq                    = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    paaIdx                  = FIO_GET_BUF_IDX(pReq->reqHdr.rid);
    pReq->reqHdr.cpuId      = (_CLUSTER_ * 4 + _CORE_);
    pReq->reqHdr.die        = die;
    pReq->reqHdr.auFmt      = cMediaAuFmtE2e4KB;
    pReq->sq.bufAddr        = ((uint32_t)smDbgBuf.wBuffer) >> SSD_ADDR_SHIFT;
    pReq->sq.css            = CACHE_AUTO;
    if(OperatorMode == AGING_TLC_MODE)
    {
        pReq->reqHdr.op     = cReqMediaWrite;
        pReq->sq.plCnt      = validCnt;
        pReq->sq.plBmp      = validBmp;
        pReq->sq.flag       = 0;
        pReq->sq.paaL.ru    = block;
        pReq->sq.paaL.page  = page;
    }
    else
    {
        pReq->reqHdr.op     = cReqMediaWriteSlc;
        pReq->sq.paaCnt     = (gNfInfo.sizePage / CAU_SIZE);
        pReq->sq.paaAddr    = (uint32_t)(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)]);

        gFioPaaBuf[paaIdx].b.plane = plane;
        gFioPaaBuf[paaIdx].b.block = block;
        gFioPaaBuf[paaIdx].b.page  = page;
        gFioPaaBuf[paaIdx].b.ch    = DIE_TO_CH(die);
        gFioPaaBuf[paaIdx].b.ce    = DIE_TO_CE(die);
        gFioPaaBuf[paaIdx].b.lun   = DIE_TO_LN(die);
    }

    MEM_COPY((void*)&msgSq, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));

    mediaSqReq = cLutB0_SqIoCmd + BE_CORE_ID(pReq->reqHdr.die);
    error = LutCore_SendReqMsg(mediaSqReq, (void*)&msgSq, sizeof(MsgReqSq_t));

    while (error != cEcNoError)
    {
        mediaCqReq = cB02Lut_CqReqDone + BE_CORE_ID(pReq->reqHdr.die);
        Aging_Wait_Complete(mediaCqReq, FALSE);
        error = LutCore_SendReqMsg(mediaSqReq, (void*)&msgSq, sizeof(MsgReqSq_t));
    }
    FIO_PushReq(FIO_REQ_POOL_WAIT_DONE, pReq);

}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_Read(uint8_t OperatorMode,uint32_t die, uint8_t plane, uint32_t block, uint32_t page)
{
    Error_t   error;
    MsgReqSq_t msgSq;
    MsgReqCq_t* pMsg;
    FioReq_t  *pReq;
    FioReq_t  *pCq;

    // uint32_t  paaIdx ;
    uint32_t mediaCqReq, mediaSqReq;
    uint16_t plstCnt;

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == 0)
    {
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Aging_Wait_Complete(mediaCqReq, FALSE);
        }
    }


    pReq   = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    // paaIdx = FIO_GET_BUF_IDX(pReq->reqHdr.rid);



    pReq->sq.flag      = 0;
    if(OperatorMode == AGING_TLC_MODE)
    {
        FtlFragPba4B_t paa;
        pReq->reqHdr.op    = cReqMediaRead;
        paa.b.wl           = page / gNfInfo.bitsPerCell;
        paa.b.plane        = plane;
        paa.b.block        = block;
        paa.b.ch           = DIE_TO_CH(die);
        paa.b.clst         = 0;
        paa.b.pageType     = page % gNfInfo.bitsPerCell;
        paa.b.ce           = DIE_TO_CE(die);
        paa.b.lun          = DIE_TO_LN(die);
        pReq->sq.paaAddr   = paa.all32;
    }
    else
    {
        Paa_t paaSlc;
        pReq->reqHdr.op    = cReqMediaReadSlc;
        pReq->sq.flag     |= FIO_F_NANDDBG;
        paaSlc.b.plane     = plane;
        paaSlc.b.block     = block;
        paaSlc.b.page      = page;
        paaSlc.b.ch        = DIE_TO_CH(die);
        paaSlc.b.ce        = DIE_TO_CE(die);
        paaSlc.b.lun       = DIE_TO_LN(die);
        pReq->sq.paaAddr   = paaSlc.all;
    }

    pReq->reqHdr.cpuId    = (_CLUSTER_ * 4 + _CORE_);
    pReq->reqHdr.die       = die;
    pReq->sq.css       = CACHE_AUTO;
    pReq->sq.paaCnt    = (gNfInfo.sizePage / CAU_SIZE);
    pReq->reqHdr.auFmt     = cMediaAuFmtE2e4KB;
    pReq->reqHdr.readFlowCtrl        = cXferFwll;
    pReq->sq.bufAddr   = ((uint32_t)gAgReadTestBuff) >> SSD_ADDR_SHIFT;// (((uint32_t)smDbgBuf.rBuffer) + (die * gNfInfo.sizeFullPage))>> SSD_ADDR_SHIFT;


    MEM_COPY((void*)&msgSq, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));

    mediaSqReq = cLutB0_SqIoCmd + BE_CORE_ID(pReq->reqHdr.die);
    error = LutCore_SendReqMsg(mediaSqReq, (void*)&msgSq, sizeof(MsgReqSq_t));

    while (error != cEcNoError)
    {
        mediaCqReq = cLutB0_SqIoCmd + BE_CORE_ID(pReq->reqHdr.die);
        Aging_Wait_Complete(mediaCqReq, FALSE);
        error = LutCore_SendReqMsg(mediaSqReq, (void*)&msgSq, sizeof(MsgReqSq_t));
    }
    FIO_PushReq(FIO_REQ_POOL_WAIT_DONE, pReq); // todo: Pop from List
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_EraseAll(uint8_t OperatorMode)
{
    uint8_t  validPlnBmp,validPlnCnt;
    uint16_t block, die, plane, rListIdx;
    uint32_t mediaCqReq;
    TimerTick_t lastTick,interval;

    lastTick = HalTimer_ReadGlobalTimerTick();

    #if (AGING_FAST_TEST == FALSE)
    for (block = ((OperatorMode == AGING_TLC_MODE) ? SI_SLC_RU_PER_PU : 0); block < ((OperatorMode == AGING_TLC_MODE) ? gNfInfo.numBlockLogical : SI_SLC_RU_PER_PU); block++)
    #else
    for (block = ((OperatorMode == AGING_TLC_MODE) ? SI_SLC_RU_PER_PU : 0); block < ((OperatorMode == AGING_TLC_MODE) ? AGING_SMALL_BLK_NUM : SI_SLC_RU_PER_PU); block++)
    #endif
    {
        for (die = 0; die < gNfInfo.numDie; die++)
        {
            if (OperatorMode == AGING_TLC_MODE)
            {
                validPlnBmp = 0;
                validPlnCnt = 0;
                for (plane = 0; plane < gNfInfo.numPlane; plane++)
                {
                    if (SI_CHK_PU_RU_PL_VALID(die, block, plane))
                    {
                        validPlnBmp |= BIT(plane);
                        validPlnCnt++;
                    }
                }
                // D_PRINTF("validPlnBmp = %x , validPlnCnt = %d\n",validPlnBmp,validPlnCnt);
                if (validPlnCnt)
                {
                    if (die == 0) Debug_Log(cLogAging, cLogInfo, ("E blk|%d\n", block));
                    Aging_Erase(OperatorMode, die, block,validPlnBmp,validPlnCnt);
                }
            }
            else
            {
                for (plane = 0; plane < gNfInfo.numPlane; plane++)
                {
                    validPlnBmp = 0;
                    rListIdx = SI_RU_2_BLOCK_IDX(die, block, plane);
                    validPlnBmp |= BIT(plane);

                    if (die == 0) Debug_Log(cLogAging, cLogInfo, ("E blk| %d pln | %d\n", gRu2BlkTable->d.rList[rListIdx], plane));
                    Aging_Erase(OperatorMode, die, gRu2BlkTable->d.rList[rListIdx], validPlnBmp, 1);
                }
            }
        }

        while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
        {
            for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
            {
                mediaCqReq = cB02Lut_CqReqDone + idx;
                Aging_Wait_Complete(mediaCqReq, FALSE);
            }
        }

        while(gReEraseIndex)
        {
            validPlnBmp = 0;
            validPlnBmp|=BIT(gReEraseTable[gReEraseIndex].plane);
            // D_PRINTF("[reErase] CH | %d , CE | %d , LUN | %d , BLK | %d , Pln | %d,  validPlnBmp | %d\n,",DIE_TO_CH(gReEraseTable[gReEraseIndex].die),DIE_TO_CE(gReEraseTable[gReEraseIndex].die),DIE_TO_LN(gReEraseTable[gReEraseIndex].die),gReEraseTable[gReEraseIndex].block,gReEraseTable[gReEraseIndex].plane,validPlnBmp);
            Aging_Erase(OperatorMode,gReEraseTable[gReEraseIndex].die,gReEraseTable[gReEraseIndex].block,validPlnBmp,1);//reErase only single plane operation
            gReEraseIndex--;
        }

        while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
        {
            for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
            {
                mediaCqReq = cB02Lut_CqReqDone + idx;
                Aging_Wait_Complete(mediaCqReq, FALSE);
            }
        }

        for(die = 0; die < gNfInfo.numDie; die++)
        {
            for(plane = 0;plane < gNfInfo.numPlane;plane++)
            {
                ERASEFAILTIME_TABLE(die,plane) = 1;//  remaining Erase Retry Time
            }
        }
    }

    while(gReEraseIndex)
    {
        validPlnBmp = 0;
        validPlnBmp|=BIT(gReEraseTable[gReEraseIndex].plane);
        Aging_Erase(OperatorMode,gReEraseTable[gReEraseIndex].die,gReEraseTable[gReEraseIndex].block,validPlnBmp,1);//reErase only single plane operation
        gReEraseIndex--;
    }

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
    {
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Aging_Wait_Complete(mediaCqReq, FALSE);
        }
    }

    // uint16_t temp = 0;
    // uint16_t channel,ce,lun;
    // for (channel = 0; channel < gNfInfo.numCh; channel++)
    // {
    //     for (ce = 0; ce < gNfInfo.numCe; ce++)
    //     {
    //         for (lun = 0; lun < gNfInfo.numLun; lun++)
    //         {
    //             for (plane = 0; plane < gNfInfo.numPlane; plane++)
    //             {
    //                 for (block = 0; block < gNfInfo.numBlockLogical; block++)
    //                 {
    //                     if(block < SI_SLC_RU_PER_PU)
    //                     {
    //                         rListIdx = SI_RU_2_BLOCK_IDX(LEH_TO_DIE(lun, ce, channel), block, plane);
    //                         if(gRu2BlkTable->d.rList[rListIdx] != block)
    //                         {
    //                             temp++;
    //                         }
    //                     }
    //                     else
    //                     {
    //                         if (!(SI_CHK_PU_RU_PL_VALID(LEH_TO_DIE(lun, ce, channel), block, plane)))
    //                         {
    //                             //  D_PRINTF("ch|%d , ce|%d , lun|%d , plane|%d  Block = %d\n",channel,ce,lun,plane,block);
    //                             temp++;
    //                         }
    //                     }

    //                 }
    //                 D_PRINTF("ch|%d , ce|%d , lun|%d , plane|%d  333BB = %d\n",channel,ce,lun,plane,temp);
    //                 temp = 0;

    //             }
    //         }
    //     }
    // }
    interval = HalTimer_GetElapsedTimeMsec(lastTick);
    Debug_Log(cLogAging, cLogInfo, ("[AG] ERASE ALL COMPLETE Time = %d%d\n", U64_TO_U32_H(interval), U64_TO_U32_L(interval)));
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_WriteAll(uint8_t OperatorMode)
{
    uint32_t mediaCqReq;
    uint16_t block, page, die, plane, rListIdx;
    uint8_t  validPlnBmp,validPlnCnt;

    #if (AGING_FAST_TEST == FALSE)
    for (block = ((OperatorMode == AGING_TLC_MODE) ? SI_SLC_RU_PER_PU : 0); block < ((OperatorMode == AGING_TLC_MODE) ? gNfInfo.numBlockLogical : SI_SLC_RU_PER_PU); block++)
    #else
    for (block = ((OperatorMode == AGING_TLC_MODE) ? SI_SLC_RU_PER_PU : 0); block < ((OperatorMode == AGING_TLC_MODE) ? AGING_SMALL_BLK_NUM : SI_SLC_RU_PER_PU); block++)
    #endif
    {
        for (page = 0; page < ( (OperatorMode == AGING_SLC_MODE)? (gNfInfo.numWl) : (gNfInfo.numPage) ); (page = ((OperatorMode == AGING_SLC_MODE)?(page + 1):(page + gNfInfo.bitsPerCell))))
        {
            for (die = 0; die < gNfInfo.numDie; die++)
            {
                if (OperatorMode == AGING_TLC_MODE)
                {
                    validPlnBmp = 0;
                    validPlnCnt = 0;
                    for (plane = 0; plane < gNfInfo.numPlane; plane++)
                    {
                        if (SI_CHK_PU_RU_PL_VALID(die, block, plane))
                        {
                            validPlnBmp|=BIT(plane);
                            validPlnCnt++;
                        }
                    }
                    if(validPlnCnt)
                    {
                        Aging_Write(OperatorMode, die, block, 0, page, validPlnBmp, validPlnCnt);
                        if (die == 0 && page == 0) Debug_Log(cLogAging, cLogInfo, ("W Bk|%d pg|%d \n", block, page));
                    }
                }
                else
                {
                    for (plane = 0; plane < gNfInfo.numPlane; plane++)
                    {
                        rListIdx = SI_RU_2_BLOCK_IDX(die, block, plane);
                        Aging_Write(OperatorMode, die, gRu2BlkTable->d.rList[rListIdx], plane, page, 0, 0);
                        if (die == 0 && page == 0) Debug_Log(cLogAging, cLogInfo, ("W Bk|%d pg|%d pln|%d \n", gRu2BlkTable->d.rList[rListIdx], page, plane));
                    }
                }
            }//for die
            for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
            {
                mediaCqReq = cB02Lut_CqReqDone + idx;
                Aging_Wait_Complete(mediaCqReq, FALSE);
            }
        }//for page
    } //for block

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
    {
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Aging_Wait_Complete(mediaCqReq, FALSE);
        }
    }
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_ReadAll(uint8_t OperatorMode)
{
    uint32_t mediaCqReq;
    uint16_t block, page, die, plane;

    if (!gScreeningParameter->NAND_Life_End_Test_Count)
    {
        #if (AGING_FAST_TEST == FALSE)
        for (block = ((OperatorMode == AGING_TLC_MODE) ? SI_SLC_RU_PER_PU : 0); block < ((OperatorMode == AGING_TLC_MODE) ? gNfInfo.numBlockLogical : SI_SLC_RU_PER_PU); block++)
        #else
        for (block = ((OperatorMode == AGING_TLC_MODE) ? SI_SLC_RU_PER_PU : 0); block < ((OperatorMode == AGING_TLC_MODE) ? AGING_SMALL_BLK_NUM : SI_SLC_RU_PER_PU); block++)
        #endif
        {
            for (page = 0; page < ((OperatorMode == AGING_SLC_MODE) ? gNfInfo.numWl : gNfInfo.numPage) ; page++)
            {
                for (plane = 0; plane < gNfInfo.numPlane; plane++)
                {
                    for (die = 0; die < gNfInfo.numDie; die++)
                    {
                        if (SI_CHK_PU_RU_PL_VALID(die, block, plane))
                        {
                            if (die == 0 && page == 0) Debug_Log(cLogAging, cLogInfo, ("RBk|%d pn|%d pg|%3x\n", block, plane, page));
                            Aging_Read(OperatorMode, die, plane, block, page);
                        }
                    }
                }
                for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
                {
                    mediaCqReq = cB02Lut_CqReqDone + idx;
                    Aging_Wait_Complete(mediaCqReq, FALSE);
                }
            } //for page
        } //for block
    } //if (!gScreeningParameter->NAND_Life_End_Test_Count)

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
    {
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Aging_Wait_Complete(mediaCqReq, FALSE);
        }
    }
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_ReadBlock(uint8_t OperatorMode, uint32_t block)
{
    uint32_t idx ,mediaCqReq;
    uint32_t plane, page, die;

    if (OperatorMode == AGING_SLC_MODE)
    {
        for (idx = 0; idx < gNfInfo.numWl; idx++)
        {
            for (plane = 0; plane < gNfInfo.numPlane; plane++)
            {
                page = *(gRandPageBufSLC + idx);
                for (die = 0; die < gNfInfo.numDie; die++)
                {
                    if (block < SI_SLC_RU_PER_PU)
                    {
                        if (SI_CHK_PU_RU_PL_VALID(die, block, plane))
                        {
                            if (die == 0 && page == 0) D_PRINTF("RBk|%d pn|%d pg|%3x \n", block, plane, page);
                            Aging_Read(OperatorMode,die, plane, block, page);
                        }
                    }
                }
            }
        }
    }
    else
    {
        for (idx = 0; idx < gNfInfo.numPage; idx++)
        {
            for (plane = 0; plane < gNfInfo.numPlane; plane++)
            {
                page = *(gRandPageBufTLC + idx);
                for (die = 0; die < gNfInfo.numDie; die++)
                {
                    if (SI_CHK_PU_RU_PL_VALID(die, block, plane))
                    {
                        if (die == 0 && page == 0) D_PRINTF("RBk|%d pn|%d pg|%3x \n", block, plane, page);
                        Aging_Read(OperatorMode,die, plane, block, page);
                    }
                }
            }
        }
    }

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
    {
        for (idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Aging_Wait_Complete(mediaCqReq, FALSE);
        }
    }
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_EraseBlock(uint8_t OperatorMode, uint32_t block)
{
    uint32_t  idx, mediaCqReq;
    uint32_t  die, plane, rListIdx;
    uint8_t   validPlnBmp,validPlnCnt;

    for(die = 0; die < gNfInfo.numDie; die++)
    {
        if (OperatorMode == AGING_TLC_MODE)
        {
            validPlnBmp = 0;
            validPlnCnt = 0;
            for (plane = 0; plane < gNfInfo.numPlane; plane++)
            {
                if (SI_CHK_PU_RU_PL_VALID(die, block, plane))
                {
                    validPlnBmp|=BIT(plane);
                    validPlnCnt++;
                }
            }
            // Debug_Log(cLogAging, cLogInfo, ("validPlnBmp = %x , validPlnCnt = %d\n",validPlnBmp,validPlnCnt));
            if (validPlnCnt)
            {
                Aging_Erase(OperatorMode, die, block,validPlnBmp,validPlnCnt);
                if (die == 0 ) Debug_Log(cLogAging, cLogInfo, ("E blk| %d \n", block));
            }
        }
        else
        {
            for (plane = 0; plane < gNfInfo.numPlane; plane++)
            {
                validPlnBmp = 0;
                validPlnBmp |= BIT(plane);
                rListIdx = SI_RU_2_BLOCK_IDX(die, block, plane);

                if (die == 0) Debug_Log(cLogAging, cLogInfo, ("E blk| %d pln| %d \n", gRu2BlkTable->d.rList[rListIdx], plane));
                Aging_Erase(OperatorMode, die, gRu2BlkTable->d.rList[rListIdx], validPlnBmp, 1);

            }
        }
    }

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
    {
        for (idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Aging_Wait_Complete(mediaCqReq, FALSE);
        }
    }

    while(gReEraseIndex)
    {
        validPlnBmp = 0;
        validPlnBmp|=BIT(gReEraseTable[gReEraseIndex].plane);
        // Debug_Log(cLogAging, cLogInfo, ("[reErase] CH | %d , CE | %d , LUN | %d , BLK | %d , Pln | %d,  validPlnBmp | %d\n,",DIE_TO_CH(gReEraseTable[gReEraseIndex].die),DIE_TO_CE(gReEraseTable[gReEraseIndex].die),DIE_TO_LN(gReEraseTable[gReEraseIndex].die),gReEraseTable[gReEraseIndex].block,gReEraseTable[gReEraseIndex].plane,validPlnBmp));
        Aging_Erase(OperatorMode,gReEraseTable[gReEraseIndex].die,gReEraseTable[gReEraseIndex].block,validPlnBmp,1);//reErase only single plane operation
        gReEraseIndex--;
    }

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
    {
        for (idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Aging_Wait_Complete(mediaCqReq, FALSE);
        }
    }
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_WriteBlock(uint8_t OperatorMode, uint32_t block)
{
    uint32_t  idx, mediaCqReq;
    uint32_t  die, plane, page, rListIdx;
    uint8_t   validPlnBmp,validPlnCnt;

    for (page = 0; page < ( (OperatorMode == AGING_SLC_MODE)? (gNfInfo.numWl) : (gNfInfo.numPage) ); (page = (OperatorMode == AGING_SLC_MODE)?(page + 1):(page + gNfInfo.bitsPerCell)))
    {
        for (die = 0; die < gNfInfo.numDie; die++)
        {
            if (OperatorMode == AGING_TLC_MODE)
            {
                validPlnBmp = 0;
                validPlnCnt = 0;
                for (plane = 0; plane < gNfInfo.numPlane; plane++)
                {
                    if (SI_CHK_PU_RU_PL_VALID(die, block, plane))
                    {
                        validPlnBmp |= BIT(plane);
                        validPlnCnt++;
                    }
                }
                if(validPlnCnt)
                {
                    Aging_Write(OperatorMode, die, block, 0, page, validPlnBmp, validPlnCnt);
                    if (die == 0 && page == 0) Debug_Log(cLogAging, cLogInfo, ("WBk|%d pg|%d \n", block, page));
                }
            }
            else
            {
                for (plane = 0; plane < gNfInfo.numPlane; plane++)
                {
                    validPlnBmp = 0;
                    validPlnBmp |= BIT(plane);
                    rListIdx = SI_RU_2_BLOCK_IDX(die, block, plane);

                    Aging_Write(OperatorMode, die, gRu2BlkTable->d.rList[rListIdx], plane, page, 0, 0);
                    if (die == 0 && page == 0) Debug_Log(cLogAging, cLogInfo, ("WBk|%d pg|%d pln| %d \n", gRu2BlkTable->d.rList[rListIdx], page, plane));

                }
            }

        }
    }

    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
    {
        for (idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Aging_Wait_Complete(mediaCqReq, FALSE);
        }
    }
}

#endif

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
#if AGING_KIC_STYLE
static void Aging_PLP_Test(void)
{
    Debug_Log(cLogAging, cLogInfo, ("PLP Screening \n"));
    #if (AGING_FAST_TEST == TRUE)
        return;
    #endif

    AgScrCmp_t error      = cAgScreening_NoError;
    AgScrCmp_t screentype = cAgScreening_PLP;
    uint32_t   cycle      = 0;
    uint32_t   time       = 0;
    TimerTick_t lastTick;

    // Get Tick
    lastTick = HalTimer_ReadGlobalTimerTick();
    if(gScreeningParameter->PLP_Setting == ENABLE)
    {
        plpAging    plpAging  = {0};
        tAG_CMD_PLP pCmd      = {0};
        tAG_RES_PLP pRes      = {0};
        plpAging.pCmd         = &pCmd;
        plpAging.pRes         = &pRes;

        MEM_CLR(plpAging.pCmd, sizeof(tAG_CMD_PLP));
        MEM_CLR(plpAging.pRes, sizeof(tAG_RES_PLP));

        // get para from "Screening Para"
        plpAging.pCmd->allPlpCharaMeasure   =   gScreeningParameter->PLP_CHAR_MEAS;
        plpAging.pCmd->allPlpCharaParam     =   gScreeningParameter->PLP_CHAR_PARM;

        Plp_Aging(&plpAging);

        // handle error code
        switch(plpAging.pRes->status)
        {
            case cMFCmd_PlpFailCircuit:
                error = cAgScreening_PlpFailCircuit;
                break;
            case cMFCmd_PlpFailCompleteCorrectly:
                error = cAgScreening_PlpFailCompleteCorrectly;
                break;
            case cMFCmd_PlpFailLeakTest:
                error = cAgScreening_PlpFailLeakTest;
                break;
            case cMFCmd_PlpFailTimeOut:
                error = cAgScreening_PlpFailTimeOut;
                break;
            default:
                break;
        }

        Debug_Log(cLogAging, cLogDebug,("Status|%x Static Cap|%x testVol1|%x chargeTime|%x Error code|%x\n",
        plpAging.pRes->status, plpAging.pRes->staticCap, plpAging.pRes->testVol1, plpAging.pRes->chargeTime,
        error));

        // record log to "Screening log"
        gLog_Format->PLP_Diagnosis_Result_Summary.Static_capacitance = plpAging.pRes->staticCap;
        gLog_Format->PLP_Diagnosis_Result_Summary.Voltage            = plpAging.pRes->testVol1;
        gLog_Format->PLP_Diagnosis_Result_Summary.Charging_time      = plpAging.pRes->chargeTime;
        cycle = 1;
        if ((plpAging.pRes->staticCap < PLP_AG_LOW_BOUND) || (plpAging.pRes->staticCap > PLP_AG_HIGH_BOUND)) error = cAgScreening_PlpCapOverRange;
        time  = HalTimer_GetElapsedTimeMsec(lastTick); // ms
    }
    else if(gScreeningParameter->PLP_Setting == DISABLE)
    {
        Debug_Log(cLogAging, cLogDebug,("PLP Diagnosis skipped\n"));
        cycle = 0;
        time  = 0;
    }
    else
    {
        Debug_Log(cLogAging, cLogDebug,("PLP Diagnosis get undefined setting\n"));
        cycle = 0;
        time  = 0;
        error = cAgScreening_InvalidSCP;
    }
    Aging_Screening_Done(screentype, PLP_Test, smTempRawData.nandTempRaw, error, time, cycle);
    Log_Write();

}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static Error_t Aging_SRAM_PAtternFillTest(uint32_t sAddr, uint32_t size, uint32_t pattern)
{
    Error_t error = cEcNoError;
    uint32_t eAddr, tmpAddr;
    eAddr   = sAddr + size;

    Debug_Log(cLogAging, cLogDebug,("Sram Test 0x%08x...0x%08x Pattern: 0x%08x!\n", sAddr, eAddr, pattern));

    // Fill Pattern
    tmpAddr = sAddr;
    while(tmpAddr < eAddr)
    {
        Mrvl_MemCopyU32((void*)tmpAddr, (void*)&pattern, sizeof(uint32_t));
        tmpAddr += sizeof(uint32_t);
    }
    // Check Pattern
    tmpAddr = sAddr;
    while(tmpAddr < eAddr)
    {
        if(MEM_CMP((void*)tmpAddr, (void*)&pattern, sizeof(uint32_t)))
        {
            Debug_Log(cLogAging, cLogDebug,("Sram Test 0x%08x Pattern: 0x%08x != 0x%08x!\n", tmpAddr, *((uint32_t*)tmpAddr), pattern));
            gLog_Format->SRAM_Error_Log.Error_Address = tmpAddr;
            MEM_COPY((void*)&gLog_Format->SRAM_Error_Log.Read_Data[0], (void*)tmpAddr, sizeof(uint32_t) * 4);
            error = cEcError;
            break;
        }
        tmpAddr += sizeof(uint32_t);
    }
    return error;
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_SRAM_Test(void)
{
    Error_t error = cEcNoError;
    uint32_t cycleCnt, Count;
    TimerTick_t lastTick;
    AgScrCmp_t Screeningerror = cAgScreening_NoError;
    AgScrCmp_t screentype = cAgScreening_SRAM;

    Debug_Log(cLogAging, cLogDebug, ("SRAM Screening \n"));
    #if (AGING_FAST_TEST == TRUE)
        return;
    #endif

    #if (AGING_LED_CHAMBER == TRUE)
    gAgingLedMgr.Mode = AGING_LED_CHAMBERRUN;
    #else
    gAgingLedMgr.Mode = AGING_LED_SRAMSELFTEST;
    #endif
    gAgingLedMgr.Flag = AGING_LED_ON;
    gledcount = 0;

    MEM_CLR((void*)&gLog_Format->SRAM_Error_Log.Read_Data[0], sizeof(uint32_t) * 4);

    Count    = 0;
    cycleCnt = (gScreeningParameter->SRAM_timeout) ? 0 : gScreeningParameter->SRAM_cyc_num;
    lastTick = HalTimer_ReadGlobalTimerTick();
    while(((gScreeningParameter->SRAM_timeout > (HalTimer_GetElapsedTimeMsec(lastTick) / 1000))) || cycleCnt)
    {
        if((error = Aging_SRAM_PAtternFillTest((uint32_t)gAgSramTestBuffer, gAgSramTestSize, 0x00000000)) != cEcNoError)
            break;
        if((error = Aging_SRAM_PAtternFillTest((uint32_t)gAgSramTestBuffer, gAgSramTestSize, 0xFFFFFFFF)) != cEcNoError)
            break;
        if((error = Aging_SRAM_PAtternFillTest((uint32_t)gAgSramTestBuffer, gAgSramTestSize, 0xAAAAAAAA)) != cEcNoError)
            break;
        if((error = Aging_SRAM_PAtternFillTest((uint32_t)gAgSramTestBuffer, gAgSramTestSize, 0x55555555)) != cEcNoError)
            break;
        if((error = Aging_SRAM_PAtternFillTest((uint32_t)gAgSramTestBuffer, gAgSramTestSize, 0x55555555)) != cEcNoError)
            break;
        if((error = Aging_SRAM_PAtternFillTest((uint32_t)gAgSramTestBuffer, gAgSramTestSize, 0xAAAAAAAA)) != cEcNoError)
            break;
        if((error = Aging_SRAM_PAtternFillTest((uint32_t)gAgSramTestBuffer, gAgSramTestSize, 0x00000000)) != cEcNoError)
            break;
        if((error = Aging_SRAM_PAtternFillTest((uint32_t)gAgSramTestBuffer, gAgSramTestSize, 0xFFFFFFFF)) != cEcNoError)
            break;
        if(cycleCnt) cycleCnt--;
        Count++;
    }

    Debug_Log(cLogAging, cLogInfo, ("timer|%d\n", HalTimer_GetElapsedTimeMsec(lastTick)));

    // record log to "Screening log"
    gLog_Format->Screening_Execution_Parameter_Information_Cyclic.Number_of_SRAM_Screening_repeat_time = Count;
    gLog_Format->Screening_Execution_Parameter_Information_Cyclic.SRAM_Screening_timeout   = gScreeningParameter->SRAM_timeout;
    gLog_Format->Screening_Execution_Log_Table_Information.SRAM_Screening_Error_Log_Offset = (error) ? 0x5000 : 0;
    gLog_Format->Screening_Execution_Log_Table_Information.SRAM_Screening_Error_Log_Size   = (error) ? sizeof(SRAM_Error_Log_t): 0;
    gLog_Format->SRAM_Error_Log.Sram_No    = 0;
    gLog_Format->SRAM_Error_Log.Pattern_No = 0; // 0: 4Byte, 1: 32Byte
    gLog_Format->SRAM_Error_Log.Temp_Inf   = 0;
    gLog_Format->SRAM_Error_Log.Loop_Count = (error) ? Count : 0;
    gLog_Format->SRAM_Error_Log.Error_Time = (error) ? (HalTimer_GetElapsedTimeMsec(lastTick) / 1000) : 0;
    Aging_Screening_Done(screentype,SRAM_Test,smTempRawData.nandTempRaw,((error)?cAgScreening_SramDataCompareErr:cAgScreening_NoError),HalTimer_GetElapsedTimeMsec(lastTick),gScreeningParameter->SRAM_cyc_num);
    Log_Write();

}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
Error_t Dram_AgingNewTest(uint32_t ddrSize, AgingDramTestStep_t step, uint32_t patternSet, uint8_t *pBurstPattern,tScreening_Parameter_DramErrorLog_Hdr *agingDramScreeningErrorInfo,AgingDramActionStepAction_t selfRefreshAction,int32_t temperature)
{
    Error_t error=cEcNoError,cmdError=cEcNoError;
    AgingDramActionStepAction_t action;
    uint8_t pattnU8;
    uint32_t pattern,index,debugSize,offsetSize,byteCount,randPattern[128];
    uint64_t endAddr,errCount=0,revert=0,addr;
    uint16_t cmdId,selfIndex=0;
    bool bTimeout = false;

    XorCommand_t command;
    XorMemSelfCheckCommand_t memSelfCheck;
    XorCompareCommand_t compareCmd;
    XorBlockFormat_t blkFormat = {0};
    MEM_CLR(&memSelfCheck, sizeof(XorMemSelfCheckCommand_t));
    MEM_CLR(&command, sizeof(XorCommand_t));

    byteCount = 65536;
    //endAddr = (ddrSize == 32768) ? AGING_DRAM_32GB_END_ADDRESS : ((ddrSize == 16384) ? AGING_DRAM_16GB_END_ADDRESS: AGING_DRAM_8GB_END_ADDRESS);
    if (ddrSize == DRAM_32GB_TO_MB_SIZE)
        endAddr = AGING_DRAM_32GB_END_ADDRESS;
    else if (ddrSize == DRAM_16GB_TO_MB_SIZE)
        endAddr = AGING_DRAM_16GB_END_ADDRESS;
    else if (ddrSize == DRAM_8GB_TO_MB_SIZE)
        endAddr = AGING_DRAM_8GB_END_ADDRESS;
    else
        endAddr = AGING_DRAM_4GB_END_ADDRESS;

    offsetSize = (step == cBurstPatternTest) ? 512 : byteCount;
    debugSize = 256 * MBYTE;

    memSelfCheck.addrMode = 1;
    memSelfCheck.isDescramble = 0;
    memSelfCheck.byteCount = byteCount;
    memSelfCheck.scrambleSeed = 0;
    memSelfCheck.blockCount = 1;
    memSelfCheck.rdBlkFormat = blkFormat;

    if(step == cBurstPatternTest)
    {
        MEM_CLR(&compareCmd, sizeof(XorCompareCommand_t));
        SRAND(0xFFFFFFFF);
        for(uint16_t x=0;x<(sizeof(randPattern)/4);x++)
        {
            randPattern[x] = RAND();
            Debug_Log(cLogMonitor, cLogInfo,("rand pattern[%d] = %x\n",x,randPattern[x]));
        }
        compareCmd.addrMode = 1;
        compareCmd.isRd1Descramble = 0;
        compareCmd.isRd2Descramble = 1;
        compareCmd.isDecrypt = 0;
        compareCmd.srcNsId = 0;
        compareCmd.blockCount = 1;
        compareCmd.byteCount = offsetSize;
        compareCmd.scrambleSeed = 0;
    }

    for(index=0;index<patternSet;index++)
    {
        for(action=cDramActionWrite;action<cDramActionCount;action++)
        {
            MEM_CLR(&command, sizeof(XorCommand_t));
            if (action == cDramActionWrite) Debug_Log(cLogMonitor, cLogInfo,("Index %d , WRITE Start\n",index));
            else if(action == cDramActionRead) Debug_Log(cLogMonitor, cLogInfo,("Index %d , READ Start\n",index));

            if((patternSet >> index) & 1)
            {
                switch (step)
                {
                    case cZebraPatternTest:
                    {
                        cmdError = cEcNoError;
                        revert = 0;
                        for(addr=AGING_DRAM_PHYSICAL_START_ADDRESS;addr<endAddr;addr += (uint64_t)offsetSize)
                        {
                            pattern = (revert == 0) ? gAgingZebraPattern[index] : ~gAgingZebraPattern[index];
                            revert ^= 1;
                            if(action == cDramActionWrite)
                            {
                                HalXor_ProcReq(cXorPatternFillCmd, 0, 0, addr, offsetSize, 1, pattern, 0, 0, 0, cXorLinearAddressMode, 0, Lut_ProcXorCb);
                                HalXor_UpdateJobStatus(pXorQueueMgr);
                                while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
                            }
                            else if(action == cDramActionRead)
                            {
                                memSelfCheck.address.src = addr;
                                memSelfCheck.pattern = pattern;

                                command.memSelfCheck = memSelfCheck;
                                bTimeout = 0;

                                cmdError = HalXor_PushMemSelfCheckCmd(pXorQueueMgr, &command, &cmdId);
                                Mrvl_WaitUntil(((cmdError = HalXor_GetCmdStatus(pXorQueueMgr, cmdId)) != cEcInProgress), 1000, &bTimeout);
                                if (bTimeout || (cmdError == cEcError))
                                {
                                    error = cEcError;
                                    agingDramScreeningErrorInfo->dramScreeningErrorLogOffset += sizeof(tScreening_Parameter_DramErrorLog_Entry);
                                    agingDramScreeningErrorInfo->dramScreeningErrorLogSize += sizeof(tScreening_Parameter_DramErrorLog_Entry);
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Access_Pattern_No = (index+1);
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Error_Address = addr;
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Expected_Data = pattern;
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Read_Data = 0xff;
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Temp_Inf = temperature;
                                    Debug_Log(cLogMonitor, cLogInfo,("Aging Dram Zebra read fail , address:%x_%x ,expected pattern:%x\n",U64_TO_U32_H(addr),U64_TO_U32_L(addr) ,pattern));
                                }
                            }
                            //  if((addr < (socAddress + 128)) && (pageId == cPaePage0)) Debug_Log(cLogMonitor, cLogInfo,("Dram Zebra Page Id:%d , addr:%x , pattern %x complete\n",pageId,addr,pattern));
                            if((addr % debugSize) == 0) Debug_Log(cLogMonitor, cLogInfo,("Dram Zebra addr:%x_%x complete\n",U64_TO_U32_H(addr),U64_TO_U32_L(addr)));
                        }

                        break;
                    }
                    case cMarchPatternTest:
                    {
                        for(addr=AGING_DRAM_PHYSICAL_START_ADDRESS;addr<endAddr;addr += offsetSize)
                        {
                            cmdError = cEcNoError;
                            if(action == cDramActionWrite)
                            {
                                pattern = gAgingMarchPattern[index];
                                HalXor_ProcReq(cXorPatternFillCmd, 0, 0, addr, offsetSize, 1, pattern, 0, 0, 0, cXorLinearAddressMode, 0, Lut_ProcXorCb);
                                HalXor_UpdateJobStatus(pXorQueueMgr);
                                while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
                            }
                            else if(action == cDramActionRead)
                            {
                                pattern = gAgingMarchPattern[index];
                                memSelfCheck.address.src = addr;
                                memSelfCheck.pattern = pattern;

                                command.memSelfCheck = memSelfCheck;
                                bTimeout = 0;

                                error = HalXor_PushMemSelfCheckCmd(pXorQueueMgr, &command, &cmdId);
                                Mrvl_WaitUntil(((error = HalXor_GetCmdStatus(pXorQueueMgr, cmdId)) != cEcInProgress), 1000, &bTimeout);
                                if (bTimeout || (error == cEcError))
                                {
                                    error = cEcError;
                                    Debug_Log(cLogMonitor, cLogInfo,("Aging Dram March read fail address:%x_%x ,expected pattern:%x\n",U64_TO_U32_H(addr),U64_TO_U32_L(addr),pattern));
                                }

                                pattern = ~gAgingMarchPattern[index];
                                HalXor_ProcReq(cXorPatternFillCmd, 0, 0, addr, offsetSize, 1, pattern, 0, 0, 0, cXorLinearAddressMode, 0, Lut_ProcXorCb);
                                HalXor_UpdateJobStatus(pXorQueueMgr);
                                while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);

                                memSelfCheck.address.src = addr;
                                memSelfCheck.pattern = pattern;

                                command.memSelfCheck = memSelfCheck;
                                bTimeout = 0;

                                cmdError = HalXor_PushMemSelfCheckCmd(pXorQueueMgr, &command, &cmdId);
                                Mrvl_WaitUntil(((cmdError = HalXor_GetCmdStatus(pXorQueueMgr, cmdId)) != cEcInProgress), 1000, &bTimeout);
                                if (bTimeout || (cmdError == cEcError))
                                {
                                    error = cEcError;
                                    agingDramScreeningErrorInfo->dramScreeningErrorLogOffset += sizeof(tScreening_Parameter_DramErrorLog_Entry);
                                    agingDramScreeningErrorInfo->dramScreeningErrorLogSize += sizeof(tScreening_Parameter_DramErrorLog_Entry);
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Access_Pattern_No = (index+1);
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Error_Address = addr;
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Expected_Data = pattern;
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Read_Data = 0xff;
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Temp_Inf = temperature;
                                    Debug_Log(cLogMonitor, cLogInfo,("Aging Dram March read fail address:%x_%x ,expected pattern:%x\n",U64_TO_U32_H(addr),U64_TO_U32_L(addr),pattern));
                                }
                            }
                            // if((addr < (socAddress + 128)) && (pageId == cPaePage0)) Debug_Log(cLogMonitor, cLogInfo,("Dram March Page Id:%d , addr:%x , pattern %x complete\n",pageId,addr,pattern));
                            if((addr % debugSize) == 0) Debug_Log(cLogMonitor, cLogInfo,("Dram March addr:%x_%x complete\n",U64_TO_U32_H(addr),U64_TO_U32_L(addr)));
                        }
                        break;
                    }
                    case cBurstPatternTest:
                    {
                        for(addr=AGING_DRAM_PHYSICAL_START_ADDRESS;addr<endAddr;addr += offsetSize)
                        {
                            if(action == cDramActionWrite)
                            {
                                if(index == 0) HalXor_ProcReq(cXorCopyCmd, (uint64_t)randPattern, 0, addr, offsetSize, 1, 0, 0, 0, 0, cXorLinearAddressMode, 0, Lut_ProcXorCb);
                                else HalXor_ProcReq(cXorCopyCmd, (uint64_t)(pBurstPattern + (index*offsetSize)), 0, addr, offsetSize, 1, 0, 0, 0, 0, cXorLinearAddressMode, 0, Lut_ProcXorCb);

                                HalXor_UpdateJobStatus(pXorQueueMgr);
                                while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
                                // if(index == 0) MEM_COPY((void*)addr,(void*)randPattern,offsetSize);
                                // else MEM_COPY((void*)addr,(pBurstPattern + (index*offsetSize)),offsetSize);
                            }
                            else if(action == cDramActionRead)
                            {
                                cmdError = cEcNoError;
                                if(index == 0)
                                {
                                    // compareCmd.address.linear.src1 = (uint64_t)&randPattern;
                                    compareCmd.address.linear.src1 = AGING_DRAM_PHYSICAL_START_ADDRESS;
                                    compareCmd.address.linear.src2 = addr;
                                    command.compare = compareCmd;

                                    cmdError = HalXor_PushCompareCmd(pXorQueueMgr, &command, &cmdId);

                                    Mrvl_WaitUntil(((cmdError = HalXor_GetCmdStatus(pXorQueueMgr, cmdId)) != cEcInProgress), 5000 * 1000, &bTimeout);
                                    if (bTimeout || (cmdError == cEcError))
                                    {
                                        error = cEcError;
                                        agingDramScreeningErrorInfo->dramScreeningErrorLogOffset += sizeof(tScreening_Parameter_DramErrorLog_Entry);
                                        agingDramScreeningErrorInfo->dramScreeningErrorLogSize += sizeof(tScreening_Parameter_DramErrorLog_Entry);
                                        agingDramScreeningErrorInfo->dramScreeningErrorLog.Access_Pattern_No = (index+1);
                                        agingDramScreeningErrorInfo->dramScreeningErrorLog.Error_Address = addr;
                                        agingDramScreeningErrorInfo->dramScreeningErrorLog.Temp_Inf = temperature;
                                        MEM_COPY((void*)agingDramScreeningErrorInfo->dramScreeningErrorLog.Access_Pattern_No ,(void*)randPattern,offsetSize);
                                        MEM_COPY((void*)agingDramScreeningErrorInfo->dramScreeningErrorLog.Read_Data_Burst ,(void*)addr,offsetSize);
                                        Debug_Log(cLogMonitor, cLogInfo,("Aging Dram Burst read fail address:%x_%x , cmd error:%x\n",U64_TO_U32_H(addr),U64_TO_U32_L(addr),cmdError));
                                    }
                                }
                                else
                                {
                                    compareCmd.address.linear.src1 = AGING_DRAM_PHYSICAL_START_ADDRESS;
                                    compareCmd.address.linear.src2 = addr;
                                    command.compare = compareCmd;

                                    cmdError = HalXor_PushCompareCmd(pXorQueueMgr, &command, &cmdId);

                                    Mrvl_WaitUntil(((cmdError = HalXor_GetCmdStatus(pXorQueueMgr, cmdId)) != cEcInProgress), 5000 * 1000, &bTimeout);
                                    if (bTimeout || (cmdError == cEcError))
                                    {
                                        error = cEcError;
                                        agingDramScreeningErrorInfo->dramScreeningErrorLogOffset += sizeof(tScreening_Parameter_DramErrorLog_Entry);
                                        agingDramScreeningErrorInfo->dramScreeningErrorLogSize += sizeof(tScreening_Parameter_DramErrorLog_Entry);
                                        agingDramScreeningErrorInfo->dramScreeningErrorLog.Access_Pattern_No = (index+1);
                                        agingDramScreeningErrorInfo->dramScreeningErrorLog.Error_Address = addr;
                                        agingDramScreeningErrorInfo->dramScreeningErrorLog.Temp_Inf = temperature;

                                        MEM_COPY((void*)agingDramScreeningErrorInfo->dramScreeningErrorLog.Expected_Data_Burst ,(pBurstPattern + (index*offsetSize)),offsetSize);
                                        MEM_COPY((void*)agingDramScreeningErrorInfo->dramScreeningErrorLog.Read_Data_Burst ,(void*)addr,offsetSize);

                                        Debug_Log(cLogMonitor, cLogInfo,("Aging Dram Burst read fail address:%x_%x\n",U64_TO_U32_H(addr),U64_TO_U32_L(addr)));
                                    }
                                }
                            }
                            // if((addr < (socAddress + 128)) && (pageId == cPaePage0)) Debug_Log(cLogMonitor, cLogInfo,("Dram Burst Page Id:%d , addr:%x complete\n",pageId,addr));
                            if((addr % debugSize) == 0) Debug_Log(cLogMonitor, cLogInfo,("Dram Burst addr:%x_%x complete\n",U64_TO_U32_H(addr),U64_TO_U32_L(addr)));
                        }
                        break;
                    }
                    case cSelfRefreshTest:
                    {
                        for(addr=AGING_DRAM_PHYSICAL_START_ADDRESS,selfIndex=0;addr<endAddr;addr += offsetSize,selfIndex++)
                        {
                            cmdError = cEcNoError;
                            if(selfIndex == 4) selfIndex = 0;
                            pattern = (selfIndex == 0) ? ~gAgingSelfRefreshTestPattern[index] : gAgingSelfRefreshTestPattern[index];
                            if(selfRefreshAction == cDramActionWrite)
                            {
                                HalXor_ProcReq(cXorPatternFillCmd, 0, 0, addr, offsetSize, 1, pattern, 0, 0, 0, cXorLinearAddressMode, 0, Lut_ProcXorCb);
                                HalXor_UpdateJobStatus(pXorQueueMgr);
                                // while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
                                // if((addr % debugSize) == 0) Debug_Log(cLogMonitor, cLogInfo,("Dram self Refresh Write Page Id:%d , addr:%x ,pattern %x ,complete\n",pageId,addr,pattern));

                            }
                            else if(selfRefreshAction == cDramActionRead)
                            {
                                // if((addr % debugSize) == 0) Debug_Log(cLogMonitor, cLogInfo,("Dram self Refresh Read Page Id:%d , addr:%x ,pattern %x ,complete\n",pageId,addr,pattern));
                                memSelfCheck.address.src = addr;
                                memSelfCheck.pattern = pattern;

                                command.memSelfCheck = memSelfCheck;
                                bTimeout = 0;

                                cmdError = HalXor_PushMemSelfCheckCmd(pXorQueueMgr, &command, &cmdId);
                                Mrvl_WaitUntil(((cmdError = HalXor_GetCmdStatus(pXorQueueMgr, cmdId)) != cEcInProgress), 5000 * 1000, &bTimeout);
                                if (bTimeout || (cmdError == cEcError))
                                {
                                    error = cEcError;
                                    agingDramScreeningErrorInfo->dramScreeningErrorLogOffset += sizeof(tScreening_Parameter_DramErrorLog_Entry);
                                    agingDramScreeningErrorInfo->dramScreeningErrorLogSize += sizeof(tScreening_Parameter_DramErrorLog_Entry);
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Access_Pattern_No = (index+1);
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Error_Address = addr;
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Expected_Data = pattern;
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Read_Data = 0xff;
                                    agingDramScreeningErrorInfo->dramScreeningErrorLog.Temp_Inf = temperature;
                                    Debug_Log(cLogMonitor, cLogInfo,("Aging Dram self-refresh test read fail , address:%x_%x ,expected pattern:%x\n",U64_TO_U32_H(addr),U64_TO_U32_L(addr),pattern));
                                }
                                // MemWriteU32(addr,gAgingSelfRefreshTestPattern[index]);
                            }
                            if((addr % debugSize) == 0) Debug_Log(cLogMonitor, cLogInfo,("Dram self-refresh test addr:%x_%x complete\n",U64_TO_U32_H(addr),U64_TO_U32_L(addr)));
                            while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
                        }
                        break;
                    }
                    default:
                        break;
                }
            }

            // if (action == cDramActionWrite) Debug_Log(cLogMonitor, cLogInfo,("Index %d , WRITE end\n",index));
            // else if(action == cDramActionRead) Debug_Log(cLogMonitor, cLogInfo,("Index %d , READ end\n",index));
            if(selfRefreshAction != cDramActionCount) break;
        }


    }
    return error;
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
AgScrCmp_t Aging_Dram_Start_Test()
{
    AgScrCmp_t AgScrError = cAgScreening_NoError;
    Error_t error = cEcNoError;
    AgingDramTestStep_t step=cZebraPatternTest;
    tScreening_Parameter_DramErrorLog_Hdr *agingDramScreeningErrorInfo;
    agingDramScreeningErrorInfo = (tScreening_Parameter_DramErrorLog_Hdr*) DDR_AllocBuffer("agingDramScreeningErrorInfo", sizeof(tScreening_Parameter_DramErrorLog_Hdr), 4);
    //MEM_CLR((void*)&agingDramScreeningErrorInfo,sizeof(tScreening_Parameter_DramErrorLog_Hdr));

    for(step=cZebraPatternTest;step<cAgingDramTestCount;step++)
    {
        switch (step)
        {
            case cZebraPatternTest:
            {
                error |= Dram_AgingNewTest(gAgDramTestSize,step,gScreeningParameter->DataSet_Zebra_DRAM,NULL,agingDramScreeningErrorInfo,cDramActionCount,smTempRawData.dramTempRaw);
                if(error != cEcNoError) AgScrError = cAgScreening_DramDataCompareErr;
                break;
            }
            case cMarchPatternTest:
            {
                error |= Dram_AgingNewTest(gAgDramTestSize,step,gScreeningParameter->DataSet_March_DRAM,NULL,agingDramScreeningErrorInfo,cDramActionCount,smTempRawData.dramTempRaw);
                if(error != cEcNoError) AgScrError = cAgScreening_DramDataCompareErr;
                break;
            }
            case cBurstPatternTest:
            {
                error |= Dram_AgingNewTest(gAgDramTestSize,step,gScreeningParameter->Exe_BurstAccess,(void*)gScreeningParameter->BurstAccess_test_data1,agingDramScreeningErrorInfo,cDramActionCount,smTempRawData.dramTempRaw);
                if(error != cEcNoError) AgScrError = cAgScreening_DramDataCompareErr;
                break;
            }
            case cSelfRefreshTest:
            {
                for(uint32_t index=0;index<32;index++)
                {
                    if(((gScreeningParameter->Exe_SelfRefresh>>index)&(1 << index)) == 1)
                    {
                        error |= Dram_AgingNewTest(gAgDramTestSize, step, (gScreeningParameter->Exe_SelfRefresh>>index)&(1 << index), NULL, agingDramScreeningErrorInfo,cDramActionWrite,smTempRawData.dramTempRaw);
                        // HalDram_SelfRefresh(cSelfRefreshEnter);
                        // HalTimer_DelayMsec(200);
                        // HalDram_SelfRefresh(cSelfRefreshExit);
                        error |= Dram_AgingNewTest(gAgDramTestSize, step, (gScreeningParameter->Exe_SelfRefresh>>index)&(1 << index), NULL, agingDramScreeningErrorInfo,cDramActionRead,smTempRawData.dramTempRaw);
                        if(error != cEcNoError) AgScrError = cAgScreening_DramSelfRefreshFail;
                    }
                }
                break;
            }
            default:
                break;
        }
        if(error != cEcNoError)
        {
            gLog_Format->CURR_Screening_Exe_STAT = 0x2;
            gLog_Format->Screening_Execution_Log_Table_Information.DRAM_Screening_Error_Log_Offset = agingDramScreeningErrorInfo->dramScreeningErrorLogOffset;
            gLog_Format->Screening_Execution_Log_Table_Information.DRAM_Screening_Error_Log_Size = agingDramScreeningErrorInfo->dramScreeningErrorLogSize;

            MEM_COPY((void *)&gLog_Format->DRAM_Error_Log,(void *)&agingDramScreeningErrorInfo->dramScreeningErrorLog,sizeof(DRAM_Error_Log_t));
        }
    }

    if(error != cEcNoError)
    {
        gLog_Format->CURR_Screening_Exe_STAT = 0x2;
        gAgingMgr.Info.ErrorCode = ERR_DRAM_HT_FAIL;
    }

    return AgScrError;
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_DRAM_Test(void)
{
    Error_t error=cEcNoError;
    tScreening_Parameter_Dram_Hdr tScreenParamDram;
    uint32_t cycle=0,cycle_num=1,agDramTestTimeout=0,burstBitSet=1,patternSet=0;
    TimerTick_t lastTick;
    AgScrCmp_t AgScrError = cAgScreening_NoError;
    AgScrCmp_t screentype = cAgScreening_DRAM;

    Debug_Log(cLogAging, cLogInfo, ("DRAM Screening \n"));
    #if (AGING_FAST_TEST == TRUE)
        return;
    #endif

    gAgDramTestSize = Dram_GetTotalSize();
    #if (AGING_LED_CHAMBER == TRUE)
    gAgingLedMgr.Mode = AGING_LED_CHAMBERRUN;
    #else
    gAgingLedMgr.Mode = AGING_LED_DRAMSELFTEST;
    #endif
    gAgingLedMgr.Flag = AGING_LED_ON;
    gledcount = 0;

    #if AGING_KIC_STYLE
        if(gScreeningParameter != NULL)
        {
            tScreenParamDram.dram_cyc_num = gScreeningParameter->DRAM_cyc_num;
            tScreenParamDram.dram_timeout = gScreeningParameter->DRAM_timeout;
            tScreenParamDram.dataSet_march_dram = gScreeningParameter->DataSet_March_DRAM;
            tScreenParamDram.dataSet_zebra_dram = gScreeningParameter->DataSet_Zebra_DRAM;
            tScreenParamDram.dataSet_burst_dram = gScreeningParameter->Exe_BurstAccess;
            tScreenParamDram.dataSet_selfRefresh_dram = gScreeningParameter->Exe_SelfRefresh;
            tScreenParamDram.dram_TWMTest_max = gScreeningParameter->TWMTest_DRAM_MAX;
            tScreenParamDram.dram_TWMTest_min = gScreeningParameter->TWMTest_DRAM_MIN;
            tScreenParamDram.led_blinking_pattern_dram = gScreeningParameter->LED_blinking_pattern_DRAM;
            tScreenParamDram.dram_VWM_max = gScreeningParameter->VWM_DRAM_MAX;
            tScreenParamDram.dram_VWM_min = gScreeningParameter->VWM_DRAM_MIN;

            gLog_Format->Screening_Execution_Parameter_Information_Cyclic.Number_of_DRAM_Screening_repeat_time = gScreeningParameter->DRAM_cyc_num;
            gLog_Format->Screening_Execution_Parameter_Information_Cyclic.DRAM_Screening_timeout = tScreenParamDram.dram_timeout = gScreeningParameter->DRAM_timeout;
            gLog_Format->Screening_Execution_Parameter_Information_Individual.DRAM_Screening_March_pattern_data_set = gScreeningParameter->DataSet_March_DRAM;
            gLog_Format->Screening_Execution_Parameter_Information_Individual.DRAM_Screening_Zebra_pattern_data_set = gScreeningParameter->DataSet_Zebra_DRAM;
            gLog_Format->Screening_Execution_Parameter_Information_Individual.DRAM_Screening_Burst_data_set = gScreeningParameter->Exe_BurstAccess;
            gLog_Format->Screening_Execution_Parameter_Information_Individual.DRAM_Screening_SelfRefresh_data_set = gScreeningParameter->Exe_SelfRefresh;
            gLog_Format->Capacity_Information.DRAM_Capacity = gAgDramTestSize;

            gLog_Format->CURR_Screening_Exe_STAT = (0x3 << 8);
            memcpy(gLog_Format->Screening_Execution_Parameter_Information_DRAM.BurstAccess_test_data1 ,gScreeningParameter->BurstAccess_test_data1, 512);
            memcpy(gLog_Format->Screening_Execution_Parameter_Information_DRAM.BurstAccess_test_data2 ,gScreeningParameter->BurstAccess_test_data2, 512);
            memcpy(gLog_Format->Screening_Execution_Parameter_Information_DRAM.BurstAccess_test_data3 ,gScreeningParameter->BurstAccess_test_data3, 512);
            memcpy(gLog_Format->Screening_Execution_Parameter_Information_DRAM.BurstAccess_test_data4 ,gScreeningParameter->BurstAccess_test_data4, 512);
            memcpy(gLog_Format->Screening_Execution_Parameter_Information_DRAM.BurstAccess_test_data5 ,gScreeningParameter->BurstAccess_test_data5, 512);
            memcpy(gLog_Format->Screening_Execution_Parameter_Information_DRAM.BurstAccess_test_data6 ,gScreeningParameter->BurstAccess_test_data6, 512);
            memcpy(gLog_Format->Screening_Execution_Parameter_Information_DRAM.BurstAccess_test_data7 ,gScreeningParameter->BurstAccess_test_data7, 512);
            memcpy(gLog_Format->Screening_Execution_Parameter_Information_DRAM.BurstAccess_test_data8 ,gScreeningParameter->BurstAccess_test_data8, 512);

            cycle_num = gScreeningParameter->DRAM_cyc_num;
            agDramTestTimeout = gScreeningParameter->DRAM_timeout;
            lastTick = (agDramTestTimeout!=0) ? HalTimer_ReadGlobalTimerTick() : 0;

            // agingDramScreeningErrorInfo->dramScreeningErrorLog = (tScreening_Parameter_DramErrorLog_Entry) gLog_Format->DRAM_Error_Log;
        }
    #endif

    Debug_Log(cLogDram, cLogInfo, ("screen pointer:%x\n", gScreeningParameter));

    Debug_Log(cLogDram, cLogInfo, ("Aging Dram Test Size:%x\n",gAgDramTestSize));
    Debug_Log(cLogDram, cLogInfo, ("cycle:%x , timeout:%x\n",gScreeningParameter->DRAM_cyc_num,gScreeningParameter->DRAM_timeout));

    // HalDram_EnableEcc(cDramEccDisable, FALSE, FALSE);
    lastTick = HalTimer_ReadGlobalTimerTick();
    if(agDramTestTimeout!=0)
        while((HalTimer_GetElapsedTimeMsec(lastTick) / 1000) < agDramTestTimeout)
        {
            AgScrError = Aging_Dram_Start_Test();
        }
    else if((agDramTestTimeout==0) && (cycle < cycle_num))
        while(cycle < cycle_num)
        {
            // Debug_Log(cLogDram, cLogInfo, ("loop %d of %d start ,pass time : %d:%d\n",cycle,cycle_num,HalTimer_GetElapsedTick(tick)/60,HalTimer_GetElapsedTick(tick)%60));
            AgScrError = Aging_Dram_Start_Test();
            cycle++;
        }
    //============================================================
    if(error == cEcNoError)
    {
        gLog_Format->CURR_Screening_Exe_STAT = (0x4 << 8);
    }
    Aging_Screening_Done(screentype,DRAM_Test,smTempRawData.nandTempRaw,AgScrError,HalTimer_GetElapsedTimeMsec(lastTick),cycle);
    Log_Write();
    // HalDram_EnableEcc(cDramEccEnableSecDec, TRUE, TRUE);
    // gLog_Format->Screening_Completion_HIST.Screening_Completion_Log3 = 0x4;

}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static AgScrCmp_t Aging_SNF_FILLPATTERN(SfDeviceIndex_t deviceId, uint32_t dramaddr, uint32_t Noraddr, uint32_t testbpaddr, uint32_t size, uint32_t oldCRC, SfDeviceCmdAndAttrTable_t *pSfDevices)
{
    uint16_t FX1SNFTestPattn[] =
    {
        0x0000, 0xAAAA, 0xA55A, 0xFF00
    };

    uint16_t  wpattern, rpattern;
    uint32_t  addr, i;
    uint32_t  endaddr = dramaddr + size;
    uint32_t  patternsize = (sizeof(FX1SNFTestPattn) / sizeof(uint16_t));
    uint32_t  retrycnt;
    uint32_t  newCRC, count;
    AgScrCmp_t  error = cAgScreening_SflashCmpFail;
    TimerTick_t tick;

    for(i = 0; i < patternsize; i++)
    {
        wpattern = FX1SNFTestPattn[i];
        addr = dramaddr;
        while(addr < endaddr)
        {
            MemWriteU16(addr, wpattern);
            rpattern = MemReadU16(addr);
            if(rpattern == wpattern)
            {
                addr += sizeof(uint16_t);
            }
            else
            {
                Debug_Log(cLogAging, cLogError, ("Fill Pattern error\n"));
                return cAgScreening_SflashCmpFail;
            }
        }
        if(addr == endaddr)
        {
            tick = HalTimer_ReadGlobalTimerTick();
            retrycnt = 3;
            addr = dramaddr;
            while(retrycnt--)
            {
                if(((Noraddr % BLOCK_SIZE_64K) == 0) && ((size % BLOCK_SIZE_64K) == 0) && (size >= BLOCK_SIZE_64K))
                {
                    count = size / BLOCK_SIZE_64K;
                    error = HalSflash_Aging_Erase64KBlock(deviceId, Noraddr, count, retrycnt, cWaitForCompletion, pSfDevices);
                }
                else
                {
                    Debug_Log(cLogAging, cLogInfo, ("4KERASE\n"));
                    error = HalSflash_Aging_EraseSector(deviceId, Noraddr, (size / SFLASH_SIZE_SECTOR), retrycnt, pSfDevices);
                }
                if(error == cEcNoError)
                {
                    if(HalSflash_Aging_Program(deviceId, (void*)addr, Noraddr, size, pSfDevices) == cEcNoError)
                    {
                        if(HalSflash_Aging_Compare(deviceId, (void*)addr, Noraddr, size, pSfDevices) == cEcNoError)
                        {
                            HalSflash_Aging_Read(deviceId, (void*)addr, Noraddr, size, pSfDevices);
                            while(addr < endaddr)
                            {
                                if(MemReadU16(addr) != wpattern)
                                {
                                    gLog_Format->SNF_Error_Log.SPI_Error_Description = 0x4011;
                                    gLog_Format->SNF_Error_Log.Temp_Info     = smTempRawData.socTempRaw.internalTemp;
                                    gLog_Format->SNF_Error_Log.Loop_Count    = gScreeningParameter->SPI_cyc_num;
                                    gLog_Format->SNF_Error_Log.Error_Time    = HalTimer_GetElapsedTimesec(tick);
                                    gLog_Format->SNF_Error_Log.Error_Address = addr;
                                    gLog_Format->SNF_Error_Log.Read_Data     = MemReadU16(addr);
                                    gLog_Format->SNF_Error_Log.Expected_Data = wpattern;
                                    gLog_Format->SNF_End_Log.SPI_Error_Description = 0x40F0;
                                    gLog_Format->SNF_End_Log.Temp_Inf              = smTempRawData.socTempRaw.internalTemp;
                                    gLog_Format->SNF_End_Log.Loop_Count            = gScreeningParameter->SPI_cyc_num;
                                    gLog_Format->SNF_End_Log.Emergency_Power_Off   = 0;
                                    gLog_Format->SNF_End_Log.Test_Time             = HalTimer_GetElapsedTimesec(tick);
                                    return cAgScreening_SflashRdFail;
                                }
                                else
                                {
                                    addr += sizeof(uint16_t);
                                }
                            }
                            if(addr == endaddr) break;
                        }
                        else
                        {
                            Debug_Log(cLogAging, cLogError, ("compare fail\n"));
                            return cAgScreening_SflashCmpFail;
                        }
                    }
                    else return cAgScreening_SflashWrFail;
                }
            }
            if(retrycnt == 0)
            {
                return cAgScreening_SflashErFail;
            }
        }
    }
    addr = dramaddr;
    MEM_CLR((void*)addr, size);
    if(HalSflash_Aging_Read(deviceId, (void*)addr, testbpaddr, size, pSfDevices) == cEcNoError)
    {
        newCRC = CalcCrc32((PVOID)addr, size);
        retrycnt = 3;
        if(newCRC == oldCRC)
        {
            retrycnt = 3;
            while(retrycnt--)
            {
                if(((Noraddr % BLOCK_SIZE_64K) == 0) && ((size % BLOCK_SIZE_64K) == 0) && (size >= BLOCK_SIZE_64K))
                {
                    count = size / BLOCK_SIZE_64K;
                    error = HalSflash_Aging_Erase64KBlock(deviceId, Noraddr, count, retrycnt, cWaitForCompletion, pSfDevices);
                }
                else
                {
                    error = HalSflash_Aging_EraseSector(deviceId, Noraddr, (size / SFLASH_SIZE_SECTOR), retrycnt, pSfDevices);
                }
                if(error == cEcNoError)
                {
                    if(HalSflash_Aging_Program(deviceId, (void*)addr, Noraddr, size, pSfDevices) == cEcNoError)
                    {
                        if(HalSflash_Aging_Compare(deviceId, (void*)addr, Noraddr, size, pSfDevices) == cEcNoError)
                        {
                            error = cAgScreening_NoError;
                            break;
                        }
                        else return cAgScreening_SflashCmpFail;
                    }
                    else return cAgScreening_SflashWrFail;
                }
            }
            if(retrycnt == 0)
            {
                return cAgScreening_SflashErFail;
            }
        }
        else
        {
            Debug_Log(cLogAging, cLogError, ("old CRC32 != new CRC32\n"));
            return cAgScreening_SflashCmpFail;
        }
    }
    else return cAgScreening_SflashRdFail;
    return error;
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static AgScrCmp_t Aging_SNF_BAKCUP(SfDeviceIndex_t deviceId, uint32_t dramaddr, uint32_t Noraddr, uint32_t testbpaddr, uint32_t size, SfDeviceCmdAndAttrTable_t *pSfDevices)
{
    uint32_t oldCRC, count, newCRC;
    uint8_t  retrycnt = 3;
    AgScrCmp_t  error = cAgScreening_SflashCmpFail;

    if(HalSflash_Aging_Read(deviceId, (void*)dramaddr, Noraddr, size, pSfDevices) == cEcNoError)
    {
        while(retrycnt--)
        {
            oldCRC = CalcCrc32((PVOID)dramaddr, size);
            if(HalSflash_Aging_EraseSector(deviceId, testbpaddr, SFH_TESTBACKUPBUFFER_COUNT, retrycnt, pSfDevices) == cEcNoError)
            {
                if(HalSflash_Aging_Program(deviceId, (void*)dramaddr, testbpaddr, size, pSfDevices) == cEcNoError)
                {
                    if(HalSflash_Aging_Compare(deviceId, (void*)dramaddr, testbpaddr, size, pSfDevices) == cEcNoError)
                    {
                        // Debug_Log(cLogAging, cLogInfo, ("Compare success Nor address|%x These sector(size:%x) backup to backup buffer success\n", Noraddr, size));
                        error = Aging_SNF_FILLPATTERN(deviceId, dramaddr, Noraddr, testbpaddr, size, oldCRC, pSfDevices);
                        break;
                    }
                    else return cAgScreening_SflashCmpFail;
                }
                else return cAgScreening_SflashWrFail;
            }
        }
        if(retrycnt == 0)
        {
            return cAgScreening_SflashErFail;
        }
    }
    else return cAgScreening_SflashRdFail;
    return error;
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_SNF_Test(void)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    uint32_t i, cycle;
    uint32_t srvdsectorcnt   = SFH_TOTALSECTOR_USED_COUNT;
    uint32_t size            = SFH_TESTBACKUPBUFFER_COUNT * SFLASH_SIZE_SECTOR;
    uint32_t testbpaddr      = SFH_TESTBACKUPBUFFER_START_BYTE;
    uint32_t* dramaddr;
    TimerTick_t tick;

    AgScrCmp_t error = cAgScreening_SflashCmpFail;
    AgScrCmp_t screentype = cAgScreening_SNF;

    gLog_Format->Screening_Execution_Parameter_Information_Cyclic.SPI_Flash_Screening_time_out_setting = gScreeningParameter->SPI_timeout;
    gLog_Format->Screening_Execution_Parameter_Information_Cyclic.SPI_Flash_Screening_cyc_number = gScreeningParameter->SPI_cyc_num;
    cycle = gScreeningParameter->SPI_cyc_num;

    Debug_Log(cLogAging, cLogInfo, ("SNF Screening %d\n", cycle));

    #if (AGING_FAST_TEST == TRUE)
        return;
    #endif

    dramaddr = (uint32_t*) DDR_AllocBuffer("dramaddr", size, 4);

    #if (AGING_LED_CHAMBER == TRUE)
    gAgingLedMgr.Mode = AGING_LED_CHAMBERRUN;
    #else
    gAgingLedMgr.Mode = AGING_LED_SNFTEST;
    #endif
    gAgingLedMgr.Flag = AGING_LED_ON;
    gledcount = 0;

    if (gScreeningParameter->SPI_cyc_num != NULL)
    {
        for(uint8_t ii = 0; ii < cycle; ii++)
        {
            uint32_t Noraddr         = SFH_LOADER_BYTE;
            Debug_Log(cLogAging, cLogInfo, ("%d Cycle Test\n", ii+1));
            tick = HalTimer_ReadGlobalTimerTick();

            MEM_CLR(dramaddr, size);

            for(i = 1; i <= SFH_TOTALSECTOR_USED_COUNT; i++)
            {
                if ((i % SFH_TESTBACKUPBUFFER_COUNT) == 0)
                {
                    error = Aging_SNF_BAKCUP(deviceId, (uint32_t)dramaddr, Noraddr, testbpaddr, size, pSfDevices);
                    if(error == cAgScreening_NoError)
                    {
                        Noraddr += size;
                        Debug_Log(cLogAging, cLogInfo, ("Sector|%4d to Sector|%4d test success\n", (i - AGING_USEDSECTOR_CNT), i));
                        if(srvdsectorcnt > SFH_TESTBACKUPBUFFER_COUNT) srvdsectorcnt -= SFH_TESTBACKUPBUFFER_COUNT;
                    }
                    else break;
                }
                else if(i == SFH_TOTALSECTOR_USED_COUNT)
                {
                    size = srvdsectorcnt * SFLASH_SIZE_SECTOR;
                    error = Aging_SNF_BAKCUP(deviceId, (uint32_t)dramaddr, Noraddr, testbpaddr, size, pSfDevices);
                    Debug_Log(cLogAging, cLogInfo, ("Last Sectorcnt|%d test success\n", srvdsectorcnt));
                }
            }
            D_PRINTF("error|%x\n", error);
            gLog_Format->Screening_Execution_Log_Table_Information.SPI_Screening_Error_Log_Size   = (error != cAgScreening_NoError) ? 0x18 : 0;
            gLog_Format->Screening_Execution_Log_Table_Information.SPI_Screening_Error_Log_Offset = (error != cAgScreening_NoError) ? 0x5000 : 0;

            Debug_Log(cLogAging, cLogInfo, ("Run Time|%d s\n", HalTimer_GetElapsedTimesec(tick)));
        }
    }
    else error = cAgScreening_InvalidSCP;

    Aging_Screening_Done(screentype, SNF_Test, smTempRawData.nandTempRaw, error, HalTimer_GetElapsedTimeMsec(tick), cycle);
    Log_Write();
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_NAND_Test(void)
{
    uint8_t runTime , retrycnt = 3;

    Debug_Log(cLogAging, cLogInfo, ("NAND Screening \n"));

    #if (AGING_FAST_TEST == TRUE)
    gScreeningParameter->TLC_cyc_num = 2;
    gScreeningParameter->SLC_cyc_num = 2;
    gScreeningParameter->THR_PBB_count =100;//temporary threshold ,just for Dat3
    gScreeningParameter->NAND_Life_End_Test_Count = 0;
    #endif

    #if 0
    gScreeningParameter->Switch_BB_Retry_Read_Pass = 0;
    if (gScreeningParameter->NAND_Life_End_Test_Count) // EOL mode
    {
        SfDeviceIndex_t deviceId = cSfDeviceIndex0;
        SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

        if(HalSflash_Aging_Read(deviceId, (void*)&gAgNorData, SFH_EOLLOOP_BYTE, sizeof(AgNorData_t), pSfDevices) != cEcNoError)
        {
            Debug_Log(cLogAging, cLogInfo, ("Read EOL Count Fail !\n"));
            gAgNorData.eolDoneCnt = 0;
        }
        else if (gAgNorData.validtag != AGING_EOL_VALIDTAG)
        {
            Debug_Log(cLogAging, cLogInfo, ("EOL First Time execute !\n"));
            gAgNorData.validtag = AGING_EOL_VALIDTAG;
            gAgNorData.eolDoneCnt = 0;
        }
        Aging_RecordIBB();


        gTlcRunTime = gAgNorData.eolDoneCnt;
        gSlcRunTime = gAgNorData.eolDoneCnt;
        for(runTime = gAgNorData.eolDoneCnt;(gScreeningParameter->NAND_Life_End_Test_Count - runTime) > 0; runTime++)
        {
            Aging_Operator_INIT(AGING_TLC_MODE,runTime);
            Aging_NandLogFormat_Fill(AGING_TLC_MODE,runTime);
            Aging_Operator_INIT(AGING_SLC_MODE,runTime);
            Aging_NandLogFormat_Fill(AGING_SLC_MODE,runTime);

            gAgNorData.eolDoneCnt++;
            if(HalSflash_Aging_EraseSector(deviceId, SFH_EOLLOOP_BYTE, SFH_EOLLOOP_COUNT, retrycnt, pSfDevices) == cEcNoError)
            {
                if(HalSflash_Aging_Program(deviceId, (void*)&gAgNorData, SFH_EOLLOOP_BYTE, sizeof(AgNorData_t), pSfDevices) == cEcNoError)
                {
                    if(HalSflash_Aging_Compare(deviceId, (void*)&gAgNorData, SFH_EOLLOOP_BYTE, sizeof(AgNorData_t), pSfDevices) == cEcNoError)
                    {
                        Debug_Log(cLogSerialFlash, cLogInfo, ("EOL Data To NOR\n"));
                    }
                }
            }
            Log_Write();
        }
    }
    else
    #endif
    {   // Aging mode
        if ((gScreeningParameter->TLC_cyc_num != NULL) && (gScreeningParameter->SLC_cyc_num != NULL))
        {
            gNandScreenTLCTick   = HalTimer_ReadGlobalTimerTick();
            Aging_RecordIBB();
            gTlcRunTime++;
            Aging_Operator_INIT(AGING_TLC_MODE,1);

            for(runTime = 0 ; runTime < gScreeningParameter->TLC_cyc_num ; runTime++)
            {
                Aging_Operator_Normal(AGING_TLC_MODE,runTime);
                Aging_NandLogFormat_Fill(AGING_TLC_MODE,runTime);
                gTlcRunTime++;
                Log_Write();
            }

            gNandScreenSLCTick   = HalTimer_ReadGlobalTimerTick();
            gSlcRunTime++;
            Aging_Operator_INIT(AGING_SLC_MODE,1);
            for(runTime = 0 ; runTime < gScreeningParameter->SLC_cyc_num ; runTime++)
            {
                Aging_Operator_Normal(AGING_SLC_MODE,runTime);
                Aging_NandLogFormat_Fill(AGING_SLC_MODE,runTime);
                gSlcRunTime++;
                Log_Write();
            }
        }
        else
        {
            Aging_Screening_Done(cAgScreening_NANDTLC,NAND_TLC_Test, 0,cAgScreening_InvalidSCP,0,0);
            Aging_Screening_Done(cAgScreening_NANDSLC,NAND_SLC_Test, 0,cAgScreening_InvalidSCP,0,0);
        }
    }

}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_Operator_INIT(uint8_t OperatorMode,uint8_t init_runtime)
{
    uint32_t mediaCqReq;

    #if (AGING_LED_CHAMBER == TRUE)
    gAgingLedMgr.Mode = AGING_LED_CHAMBERRUN;
    #else
    gAgingLedMgr.Mode = AGING_LED_NANDTEST;
    #endif
    gAgingLedMgr.Flag = AGING_LED_ON;
    gledcount = 0;

    if (OperatorMode == AGING_TLC_MODE)
    {
        Debug_Log(cLogAging, cLogInfo, ("[INIT] NAND TLC Screening \n"));
    }
    else
    {
        Debug_Log(cLogAging, cLogInfo, ("[INIT] NAND SLC Screening \n"));
    }


    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM)
    {
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            mediaCqReq = cB02Lut_CqReqDone + idx;
            Aging_Wait_Complete(mediaCqReq, FALSE);
        }
    }

    Debug_Log(cLogAging, cLogInfo, ("EraseAll total phy block|%d total die num|%d runtime|%d \n", gNfInfo.numBlockLogical, gNfInfo.numDie, init_runtime));
    Aging_EraseAll(OperatorMode);

    Dbg_GenPattern(DATADBG_CMD_WRITEBLK, DATA_DBG_MODE_MULTI_PLANE);
    Debug_Log(cLogAging, cLogInfo, ("WriteAll runtime|%d \n",init_runtime));
    Aging_WriteAll(OperatorMode);

    Debug_Log(cLogAging, cLogInfo, ("ReadAll runtime|%d \n",init_runtime));
    Aging_ReadAll(OperatorMode);
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
static void Aging_Operator_Normal(uint8_t OperatorMode,uint8_t normal_runtime)
{
    uint32_t die, plane, block;

    #if (AGING_LED_CHAMBER == TRUE)
    gAgingLedMgr.Mode = AGING_LED_CHAMBERRUN;
    #else
    gAgingLedMgr.Mode = AGING_LED_NANDTEST;
    #endif
    gAgingLedMgr.Flag = AGING_LED_ON;
    gledcount = 0;

    if (OperatorMode == AGING_TLC_MODE)
    {
        Debug_Log(cLogAging, cLogInfo, ("[NORM] NAND TLC Screening runtime|%d \n",normal_runtime));
    }
    else
    {
        Debug_Log(cLogAging, cLogInfo, ("[NORM] NAND SLC Screening runtime|%d \n",normal_runtime));
    }

    Debug_Log(cLogAging, cLogInfo, ("/////////////////Normal Cycle Start/////////////////////////\n"));

    Dbg_GenPattern(DATADBG_CMD_WRITEBLK, DATA_DBG_MODE_MULTI_PLANE);

    Debug_Log(cLogAging, cLogInfo, ("patternfill finish\n"));

    #if (AGING_FAST_TEST == FALSE)
    for (uint16_t i = 0; i < ((OperatorMode == AGING_TLC_MODE) ? (gNfInfo.numBlockLogical - SI_SLC_RU_PER_PU): SI_SLC_RU_PER_PU); i++)
    #else
    for (uint16_t i = 0; i < ((OperatorMode == AGING_TLC_MODE) ? AGING_SMALL_BLK_NUM : SI_SLC_RU_PER_PU); i++)
    #endif
    {
        if (OperatorMode == AGING_TLC_MODE)
        {
            block = *(gRandBlkBufTLC+i);
        }
        else
        {
            block = *(gRandBlkBufSLC+i);
        }
        // D_PRINTF("block = %d\n",block);
        if ((block < SI_SLC_RU_PER_PU) && (OperatorMode == AGING_TLC_MODE))
            continue;

        #if (AGING_FAST_TEST == FALSE)
        Aging_ReadBlock(OperatorMode, block);
        #endif

        Aging_EraseBlock(OperatorMode, block);

        Aging_WriteBlock(OperatorMode, block);

        for(die = 0; die < gNfInfo.numDie; die++)
        {
            for(plane = 0;plane < gNfInfo.numPlane;plane++)
            {
                ERASEFAILTIME_TABLE(die,plane) = 1;//  remaining Erase Retry Time
            }
        }

        #if (AGING_FAST_TEST == TRUE)
        Aging_ReadBlock(OperatorMode, block);
        #endif
    }

}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
DRAM_CODE static void Aging_CreatBuffer(void)
{
    uint8_t ch, ce, lun;
    uint16_t die, plane;


    // Sram Test Buffer
    gAgSramTestSize   = 4096;
    gAgSramTestBuffer = (uint8_t*)MEM_AllocSids(gAgSramTestSize, 4);

    // Retry Erase Time Buffer 
    gEraseFailTimeBuf = (uint8_t*)DDR_AllocBuffer( "EraseFailTimeBuf", SI_NAND_MAX_CHANNEL * SI_NAND_MAX_CE * SI_NAND_MAX_LUN * SI_NAND_MAX_PLANE * sizeof(uint8_t), 8);
    MEM_CLR(gEraseFailTimeBuf, ALIGN_CEIL(SI_NAND_MAX_CHANNEL * SI_NAND_MAX_CE * SI_NAND_MAX_LUN * SI_NAND_MAX_PLANE * sizeof(uint8_t), 8));

    for(die = 0; die < gNfInfo.numDie; die++)
    {
        for(plane = 0;plane < gNfInfo.numPlane;plane++)
        {
            ERASEFAILTIME_TABLE(die,plane) = 1;//  remaining Erase Retry Time
        }
    }

    // Temp Error Blk to avoid repeat record
    for (ch = 0; ch < gNfInfo.numCh; ch++)
    {
        for (ce = 0; ce < gNfInfo.numCe; ce++)
        {
            for (lun = 0; lun < gNfInfo.numLun; lun++)
                gTempErrBlk[ch][ce][lun] = 0xFFFF;
        }
    }

    // Change Read Buffer to Ids
    if (gAgReadTestBuff == NULL)
    {
        // gAgReadTestBuff = DDR_AllocBuffer("gAgReadTestBuff",18336, 8);
        // MEM_CLR(gAgReadTestBuff,ALIGN_CEIL(18336,8));
        gAgReadTestBuff = MEM_AllocSids(18336, 4);
        MEM_CLR(gAgReadTestBuff, 18336);
    }

    // NAND Normal Mode Buffer     
    gRandBlkBufSLC = (uint16_t*)DDR_AllocBuffer("RandBlkBufSLC", SI_SLC_RU_PER_PU * sizeof(uint16_t), 8);
    gRandBlkBufTLC = (uint16_t*)DDR_AllocBuffer("RandBlkBufTLC", (gNfInfo.numBlockLogical - SI_SLC_RU_PER_PU) * sizeof(uint16_t), 8);
    gRandPageBufSLC = (uint16_t*)DDR_AllocBuffer("RandPageBufSLC", gNfInfo.numWl * sizeof(uint16_t), 8);
    gRandPageBufTLC = (uint16_t*)DDR_AllocBuffer("RandPageBufTLC", gNfInfo.numPage * sizeof(uint16_t), 8);
    
    MEM_CLR(gRandBlkBufSLC,ALIGN_CEIL(SI_SLC_RU_PER_PU * sizeof(uint16_t),8));
    MEM_CLR(gRandBlkBufTLC,ALIGN_CEIL((gNfInfo.numBlockLogical - SI_SLC_RU_PER_PU) * sizeof(uint16_t),8));
    MEM_CLR(gRandPageBufSLC,ALIGN_CEIL(gNfInfo.numWl * sizeof(uint16_t),8));
    MEM_CLR(gRandPageBufTLC,ALIGN_CEIL(gNfInfo.numPage * sizeof(uint16_t),8));
    
    for(uint16_t i = 0;i < SI_SLC_RU_PER_PU ;i++)
    {
        *(gRandBlkBufSLC + i) = i;
    }

    for(uint16_t i = 0;i < (gNfInfo.numBlockLogical - SI_SLC_RU_PER_PU) ;i++)
    {
        *(gRandBlkBufTLC + i) = i + SI_SLC_RU_PER_PU;
    }

    for(uint16_t i = 0;i < gNfInfo.numWl ;i++)
    {
        *(gRandPageBufSLC + i) = i;
    }

    for(uint16_t i = 0;i < gNfInfo.numPage ;i++)
    {
        *(gRandPageBufTLC + i) = i;
    }

    Aging_GetRandomSeq(gRandBlkBufSLC, SI_SLC_RU_PER_PU);
    Aging_GetRandomSeq(gRandBlkBufTLC, (gNfInfo.numBlockLogical - SI_SLC_RU_PER_PU));
    Aging_GetRandomSeq(gRandPageBufSLC, gNfInfo.numWl);
    Aging_GetRandomSeq(gRandPageBufTLC, gNfInfo.numPage);

}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
DRAM_CODE static void Aging_GetRandomSeq(uint16_t *array,uint16_t size)
{
    uint16_t index1,index2,temp;

    for(uint16_t i = 0; i < NORMAL_MODE_BUF_CHAOS; i++)
    {
        index1 = rand() % size;
        if(index1 == 0)
        {
            index2 = rand() % (index1 + 1);
        }
        else
        {
            index2 = rand() % index1;
        }
        temp = *(array + index1);
        *(array + index1) = *(array + index2);
        *(array + index2) = temp;
    }

    return;
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
DRAM_CODE static void Aging_RecordIBB(void)
{
    uint8_t   ce,lun,badtag;
    uint16_t  channel,block, die, plane,idx,rListIdx;

    for (channel = 0; channel < gNfInfo.numCh ; channel++)
    {
        for (ce = 0; ce < gNfInfo.numCe ; ce++)
        {
            for (lun = 0; lun < gNfInfo.numLun ; lun++)
            {
                for (plane = 0; plane < gNfInfo.numPlane ; plane++)
                {
                    for (block = 0; block < gNfInfo.numBlockLogical ; block++)
                    {
                        badtag = FALSE;

                        if (!(SI_CHK_PU_RU_PL_VALID(LEH_TO_DIE(lun, ce, channel), block, plane)))
                        {
                            idx = GET_BAD_BLOCK_PANNE_TABLE_IDX(channel,ce,lun,plane);
                            badtag = TRUE;
                        }

                        if((gAgNandTlcErrCnt < NAND_SCREEN_TLC_ERRORLOGNUM) && badtag)
                        {
                            gLog_Format->IBB_Number_Pre_Increased_PBB_Num[idx]++;
                            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_error_description      = INITIAL_BAD_BLOCK;
                            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].Loop_Count                  = 0;
                            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].Error_Time                  = 0;
                            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.plane    = plane;
                            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.block    = block;
                            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.lun      = lun;
                            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.ce       = ce;
                            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_BLK_Address.b.channel  = channel;
                            gLog_Format->NAND_TLC_Error_Log[gAgNandTlcErrCnt].NAND_Page_Address           = 0;
                            gAgNandTlcErrCnt++;
                        }
                        else if(badtag)
                        {
                            gLog_Format->IBB_Number_Pre_Increased_PBB_Num[idx]++;
                        }
                    }
                }
            }
        }
    }

    for (channel = 0; channel < gNfInfo.numCh ; channel++)
    {
       for (ce = 0; ce < gNfInfo.numCe ; ce++)
       {
           for (lun = 0; lun < gNfInfo.numLun ; lun++)
           {
               for (plane = 0; plane < gNfInfo.numPlane ; plane++)
               {
                   Debug_Log(cLogAging, cLogInfo, ("ch|%d , ce|%d , lun|%d , plane|%d  IBB = %d\n",channel,ce,lun,plane,gLog_Format->IBB_Number_Pre_Increased_PBB_Num[GET_BAD_BLOCK_PANNE_TABLE_IDX(channel,ce,lun,plane)]));
                   gAgNandIBBCnt+=gLog_Format->IBB_Number_Pre_Increased_PBB_Num[GET_BAD_BLOCK_PANNE_TABLE_IDX(channel,ce,lun,plane)];
                   HalCpu_DelayMsec(10);
               }
           }
       }
    }

    // uint16_t temp = 0;
    // for (channel = 0; channel < gNfInfo.numCh; channel++)
    // {
    //     for (ce = 0; ce < gNfInfo.numCe; ce++)
    //     {
    //         for (lun = 0; lun < gNfInfo.numLun; lun++)
    //         {
    //             for (plane = 0; plane < gNfInfo.numPlane; plane++)
    //             {
    //                 for (block = 0; block < gNfInfo.numBlockLogical; block++)
    //                 {
    //                     if(block < SI_SLC_RU_PER_PU)
    //                     {
    //                         rListIdx = SI_RU_2_BLOCK_IDX(LEH_TO_DIE(lun, ce, channel), block, plane);
    //                         if(gRu2BlkTable->d.rList[rListIdx] != block)
    //                         {
    //                             temp++;
    //                         }
    //                     }
    //                     else
    //                     {
    //                         if (!(SI_CHK_PU_RU_PL_VALID(LEH_TO_DIE(lun, ce, channel), block, plane)))
    //                         {
    //                             //  D_PRINTF("ch|%d , ce|%d , lun|%d , plane|%d  Block = %d\n",channel,ce,lun,plane,block);
    //                             temp++;
    //                         }
    //                     }

    //                 }
    //                 D_PRINTF("ch|%d , ce|%d , lun|%d , plane|%d  EBB = %d\n",channel,ce,lun,plane,temp);
    //                 temp = 0;

    //             }
    //         }
    //     }
    // }
}

//-----------------------------------------------------------------------------
/*
*/
//-----------------------------------------------------------------------------
DRAM_CODE static void Aging_Screening_Done(uint8_t type,uint8_t step,uint32_t temp,uint8_t error,uint32_t time,uint32_t cycle)
{
    gLog_Format->Screening_Completion_HIST.Screening_Completion_Log[step][Byte0to3].b.type = type;
    gLog_Format->Screening_Completion_HIST.Screening_Completion_Log[step][Byte0to3].b.temp = temp;
    gLog_Format->Screening_Completion_HIST.Screening_Completion_Log[step][Byte0to3].b.error = error;
    gLog_Format->Screening_Completion_HIST.Screening_Completion_Log[step][Byte4to7].time = time;
    gLog_Format->Screening_Completion_HIST.Screening_Completion_Log[step][Byte8to11].cycle = cycle;
}

DRAM_CODE static void Aging_NandLogFormat_Fill(uint8_t mode,uint32_t runtime)
{
    AgScrCmp_t error = cAgScreening_NoError;
    AgScrCmp_t screentype;
    uint16_t idx;
    uint8_t channel,ce,lun,plane;

    if(mode == AGING_TLC_MODE)
    {
        screentype = cAgScreening_NANDTLC;
        gLog_Format->NAND_TLC_End_Log.NAND_mode_description = 0xF0;
        gLog_Format->NAND_TLC_End_Log.Loop_Count            = runtime;
        gLog_Format->NAND_TLC_End_Log.Test_Time             = HalTimer_GetElapsedTimesec(gNandScreenTLCTick);
        Aging_Screening_Done(screentype,NAND_TLC_Test, (uint8_t)smTempRawData.nandTempRaw,error,HalTimer_GetElapsedTimeMsec(gNandScreenTLCTick),runtime);
        Debug_Log(cLogAging, cLogInfo, ("gAgNandTlcErrCnt = %d \n",gAgNandTlcErrCnt));
        for(uint32_t i = 0;i < gAgNandTlcErrCnt;i++)
        {
            Debug_Log(cLogAging, cLogInfo, ("gAgNandTlcErrCnt = %d , type = %x , Ch = %d ,Ce = %d , Lun = %d , plane = %d, Block = %d, page = %d\n",i,gLog_Format->NAND_TLC_Error_Log[i].NAND_error_description,gLog_Format->NAND_TLC_Error_Log[i].NAND_BLK_Address.b.channel,gLog_Format->NAND_TLC_Error_Log[i].NAND_BLK_Address.b.ce,
            gLog_Format->NAND_TLC_Error_Log[i].NAND_BLK_Address.b.lun,gLog_Format->NAND_TLC_Error_Log[i].NAND_BLK_Address.b.plane,gLog_Format->NAND_TLC_Error_Log[i].NAND_BLK_Address.b.block,gLog_Format->NAND_TLC_Error_Log[i].NAND_Page_Address));
        }

        Debug_Log(cLogAging, cLogInfo, ("\n\n"));
        Debug_Log(cLogAging, cLogInfo, ("NANDTLC_mode_description = %x\n",gLog_Format->NAND_TLC_End_Log.NAND_mode_description));
        Debug_Log(cLogAging, cLogInfo, ("Loop_Count = %d\n",gLog_Format->NAND_TLC_End_Log.Loop_Count));
        Debug_Log(cLogAging, cLogInfo, ("Test_Time = %d\n",gLog_Format->NAND_TLC_End_Log.Test_Time));
    }
    else
    {
        screentype = cAgScreening_NANDSLC;

        for (channel = 0; channel < gNfInfo.numCh ; channel++)
        {
            for (ce = 0; ce < gNfInfo.numCe ; ce++)
            {
                for (lun = 0; lun < gNfInfo.numLun ; lun++)
                {
                    for (plane = 0; plane < gNfInfo.numPlane ; plane++)
                    {
                        idx = GET_BAD_BLOCK_PANNE_TABLE_IDX(channel,ce,lun,plane);

                        gLog_Format->Total_Bad_Block_Number_Summation[idx] = gLog_Format->IBB_Number_Pre_Increased_PBB_Num[idx] + gLog_Format->PBB_Number_current_screening[idx];

                        if(gLog_Format->Total_Bad_Block_Number_Summation[idx] > gScreeningParameter->THR_PBB_count)
                        {
                            error = cAgScreening_NandPBBOverThreshold;
                        }
                    }
                }

            }

        }
        Aging_Screening_Done(screentype,NAND_SLC_Test, smTempRawData.nandTempRaw,error,HalTimer_GetElapsedTimeMsec(gNandScreenSLCTick),gScreeningParameter->SLC_cyc_num);
        for (channel = 0; channel < gNfInfo.numCh ; channel++)
        {
            for (ce = 0; ce < gNfInfo.numCe ; ce++)
            {
                for (lun = 0; lun < gNfInfo.numLun ; lun++)
                {
                    for (plane = 0; plane < gNfInfo.numPlane ; plane++)
                    {
                        Debug_Log(cLogAging, cLogInfo, ("ch|%d , ce|%d , lun|%d , plane|%d  SBB4 = %d\n"
                        ,channel,ce,lun,plane
                        ,gLog_Format->Total_Bad_Block_Number_Summation[GET_BAD_BLOCK_PANNE_TABLE_IDX(channel,ce,lun,plane)]));
                        HalCpu_DelayMsec(10);
                    }
                }
            }
        }

        gLog_Format->NAND_SLC_End_Log.NAND_mode_description = 0x80F0;
        gLog_Format->NAND_SLC_End_Log.Loop_Count            = runtime;
        gLog_Format->NAND_SLC_End_Log.Test_Time             = HalTimer_GetElapsedTimesec(gNandScreenSLCTick);

        gLog_Format->NAND_Property_Information.Number_of_Channel                                                      = gNfInfo.numCh;
        gLog_Format->NAND_Property_Information.Number_of_Ce                                                           = gNfInfo.numCe;
        gLog_Format->NAND_Property_Information.Number_of_Lun                                                          = gNfInfo.numLun;
        gLog_Format->NAND_Property_Information.Number_of_Plane                                                        = gNfInfo.numPlane;
        gLog_Format->NAND_Property_Information.Number_of_Block                                                       = gNfInfo.numBlockLogical;
        gLog_Format->NAND_Property_Information.Number_of_Page                                                        = gNfInfo.numPage;
        gLog_Format->NAND_Property_Information.Page_Size                                                              = gNfInfo.sizePage;
        gLog_Format->NAND_Property_Information.Number_of_Chip_Per_Ce                                                  = gNfInfo.numCh*gNfInfo.numLun;
        gLog_Format->NANDID.NAND_ID_Data1                                                                             = gNfInfo.id[0];
        gLog_Format->NANDID.NAND_ID_Data2                                                                             = gNfInfo.id[1];
        gLog_Format->NANDID.NAND_ID_Data3                                                                             = gNfInfo.id[2];
        gLog_Format->NANDID.NAND_ID_Data4                                                                             = gNfInfo.id[3];
        gLog_Format->NANDID.NAND_ID_Data5                                                                             = gNfInfo.id[4];
        gLog_Format->NANDID.NAND_ID_Data6                                                                             = gNfInfo.id[5];
        gLog_Format->Screening_Execution_Parameter_Information_Cyclic.Number_of_TLC_NAND_Screening_repeat_time        = gScreeningParameter->TLC_cyc_num;
        gLog_Format->Screening_Execution_Parameter_Information_Cyclic.Number_of_SLC_NAND_Screening_repeat_time        = gScreeningParameter->SLC_cyc_num;
        gLog_Format->Screening_Execution_Parameter_Information_Cyclic.TLC_NAND_Screening_timeout                      = gScreeningParameter->TLC_timeout;
        gLog_Format->Screening_Execution_Parameter_Information_Cyclic.SLC_NAND_Screening_timeout                      = gScreeningParameter->SLC_timeout;
        gLog_Format->Screening_Execution_Parameter_Information_Individual.Maximum_Chip_Number_simultaneously_driven   = gScreeningParameter->Simultaneous_OP_CHIP_NUM;
        gLog_Format->Screening_Execution_Parameter_Information_Individual.NAND_Screening_error_log_cut                = gScreeningParameter->NAND_Screening_Error_log_cut;
        gLog_Format->Screening_Execution_Parameter_Information_Individual.NAND_Screening_Read_Retry                   = gScreeningParameter->En_ReadRetry_OP;
        gLog_Format->Screening_Execution_Log_Table_Information.NAND_Screening_Error_Log_Offset                        = 0x5000;
        gLog_Format->Screening_Execution_Log_Table_Information.NAND_Screening_Error_Log_Size                          = gAgNandTlcErrCnt + gAgNandSlcErrCnt;
        gLog_Format->NAND_Screening_Result_Summary_for_the_current_screening_parameters.Total_Increased_PBB_Count     = gAgNandTlcErrCnt + gAgNandSlcErrCnt-gAgNandIBBCnt;
        gLog_Format->NAND_Screening_Result_Summary_for_the_current_screening_parameters.Num_total_Bad_Blocks          = gAgNandTlcErrCnt + gAgNandSlcErrCnt;
        gLog_Format->Screening_Execution_Parameter_Information_Individual.Maximum_Chip_Number_simultaneously_driven   = 0x432;
        gLog_Format->Screening_Execution_Log_Table_Information.Life_End_Test_TLC_Error_Num                            = gAgNandTlcErrCnt;
        gLog_Format->Screening_Execution_Log_Table_Information.Life_End_Test_SLC_Error_Num                            = gAgNandSlcErrCnt;


        Debug_Log(cLogAging, cLogInfo, ("\n\n*********************Dump log format******************************\n"));
        Debug_Log(cLogAging, cLogInfo, ("gAgNandSlcErrCnt = %d \n",gAgNandSlcErrCnt));
        for(uint32_t i = 0;i < gAgNandSlcErrCnt;i++)
        {
            Debug_Log(cLogAging, cLogInfo, ("gAgNandSlcErrCnt = %d , type = %x , Ch = %d ,Ce = %d , Lun = %d , plane = %d, Block = %d, page = %d\n",i,gLog_Format->NAND_SLC_Error_Log[i].NAND_error_description,gLog_Format->NAND_SLC_Error_Log[i].NAND_BLK_Address.b.channel,gLog_Format->NAND_SLC_Error_Log[i].NAND_BLK_Address.b.ce,
            gLog_Format->NAND_SLC_Error_Log[i].NAND_BLK_Address.b.lun,gLog_Format->NAND_SLC_Error_Log[i].NAND_BLK_Address.b.plane,gLog_Format->NAND_SLC_Error_Log[i].NAND_BLK_Address.b.block,gLog_Format->NAND_SLC_Error_Log[i].NAND_Page_Address));
        }

        Debug_Log(cLogAging, cLogInfo, ("\n\nNANDSLC_mode_description = %x\n",gLog_Format->NAND_SLC_End_Log.NAND_mode_description));
        Debug_Log(cLogAging, cLogInfo, ("Loop_Count = %d\n",gLog_Format->NAND_SLC_End_Log.Loop_Count));
        Debug_Log(cLogAging, cLogInfo, ("Test_Time = %d\n",gLog_Format->NAND_SLC_End_Log.Test_Time));
        Debug_Log(cLogAging, cLogInfo, ("Number_of_Channel = %d\n",gLog_Format->NAND_Property_Information.Number_of_Channel));
        Debug_Log(cLogAging, cLogInfo, ("Number_of_Ce = %d\n",gLog_Format->NAND_Property_Information.Number_of_Ce));
        Debug_Log(cLogAging, cLogInfo, ("Number_of_lun = %d\n",gLog_Format->NAND_Property_Information.Number_of_Lun));
        Debug_Log(cLogAging, cLogInfo, ("Number_of_Plane = %d\n",gLog_Format->NAND_Property_Information.Number_of_Plane));
        Debug_Log(cLogAging, cLogInfo, ("Number_of_Blocks = %d\n", gLog_Format->NAND_Property_Information.Number_of_Block));
        Debug_Log(cLogAging, cLogInfo, ("Number_of_Pages = %d\n",gLog_Format->NAND_Property_Information.Number_of_Page));
        Debug_Log(cLogAging, cLogInfo, ("Page_Size = %d\n",gLog_Format->NAND_Property_Information.Page_Size));
        Debug_Log(cLogAging, cLogInfo, ("Number_of_Chip_Per_Ce = %d\n",gLog_Format->NAND_Property_Information.Number_of_Chip_Per_Ce));
        Debug_Log(cLogAging, cLogInfo, ("NAND_ID_Data1 = %x\n",gLog_Format->NANDID.NAND_ID_Data1));
        Debug_Log(cLogAging, cLogInfo, ("NAND_ID_Data2 = %x\n",gLog_Format->NANDID.NAND_ID_Data2));
        Debug_Log(cLogAging, cLogInfo, ("NAND_ID_Data3 = %x\n",gLog_Format->NANDID.NAND_ID_Data3));
        Debug_Log(cLogAging, cLogInfo, ("NAND_ID_Data4 = %x\n",gLog_Format->NANDID.NAND_ID_Data4));
        Debug_Log(cLogAging, cLogInfo, ("NAND_ID_Data5 = %x\n",gLog_Format->NANDID.NAND_ID_Data5));
        Debug_Log(cLogAging, cLogInfo, ("NAND_ID_Data6 = %x\n",gLog_Format->NANDID.NAND_ID_Data6));
        Debug_Log(cLogAging, cLogInfo, ("Number_of_TLC_NAND_Screening_repeat_time = %d\n",gLog_Format->Screening_Execution_Parameter_Information_Cyclic.Number_of_TLC_NAND_Screening_repeat_time));
        Debug_Log(cLogAging, cLogInfo, ("Number_of_SLC_NAND_Screening_repeat_time = %d\n",gLog_Format->Screening_Execution_Parameter_Information_Cyclic.Number_of_SLC_NAND_Screening_repeat_time));
        Debug_Log(cLogAging, cLogInfo, ("TLC_NAND_Screening_timeout = %d\n",gLog_Format->Screening_Execution_Parameter_Information_Cyclic.TLC_NAND_Screening_timeout));
        Debug_Log(cLogAging, cLogInfo, ("SLC_NAND_Screening_timeout = %d\n",gLog_Format->Screening_Execution_Parameter_Information_Cyclic.SLC_NAND_Screening_timeout));
        Debug_Log(cLogAging, cLogInfo, ("Maximum_Chip_Number_simultaneously_driven = %d\n",gLog_Format->Screening_Execution_Parameter_Information_Individual.Maximum_Chip_Number_simultaneously_driven));
        Debug_Log(cLogAging, cLogInfo, ("NAND_Screening_error_log_cut = %d\n",gLog_Format->Screening_Execution_Parameter_Information_Individual.NAND_Screening_error_log_cut));
        Debug_Log(cLogAging, cLogInfo, ("NAND_Screening_Read_Retry = %d\n",gLog_Format->Screening_Execution_Parameter_Information_Individual.NAND_Screening_Read_Retry));
        Debug_Log(cLogAging, cLogInfo, ("NAND_Screening_Error_Log_Offset = %x\n",gLog_Format->Screening_Execution_Log_Table_Information.NAND_Screening_Error_Log_Offset));
        Debug_Log(cLogAging, cLogInfo, ("NAND_Screening_Error_Log_Size = %d\n",gLog_Format->Screening_Execution_Log_Table_Information.NAND_Screening_Error_Log_Size));
        Debug_Log(cLogAging, cLogInfo, ("Total_Increased_PBB_Count = %d\n",gLog_Format->NAND_Screening_Result_Summary_for_the_current_screening_parameters.Total_Increased_PBB_Count));
        Debug_Log(cLogAging, cLogInfo, ("Num_total_Bad_Blocks = %d\n",gLog_Format->NAND_Screening_Result_Summary_for_the_current_screening_parameters.Num_total_Bad_Blocks));
        Debug_Log(cLogAging, cLogInfo, ("Erase_Status_Fail_Count = %d\n",gLog_Format->NAND_Screening_Result_Summary_for_the_current_screening_parameters.Erase_Status_Fail_Count));
        Debug_Log(cLogAging, cLogInfo, ("Write_Status_Fail_Count = %d\n",gLog_Format->NAND_Screening_Result_Summary_for_the_current_screening_parameters.Write_Status_Fail_Count));
        Debug_Log(cLogAging, cLogInfo, ("Retry_Read_Error_Count = %d\n",gLog_Format->NAND_Screening_Result_Summary_for_the_current_screening_parameters.Retry_Read_Error_Count));
        Debug_Log(cLogAging, cLogInfo, ("TLC_Test_Time = %d\n",gLog_Format->NAND_TLC_End_Log.Test_Time));
        Debug_Log(cLogAging, cLogInfo, ("SLC_Test_Time = %d\n",gLog_Format->NAND_SLC_End_Log.Test_Time));
        Debug_Log(cLogAging, cLogInfo, ("Maximum_Chip_Number_simultaneously_driven = %x\n",gLog_Format->Screening_Execution_Parameter_Information_Individual.Maximum_Chip_Number_simultaneously_driven));
        Debug_Log(cLogAging, cLogInfo, ("gLog_Format->Screening_Execution_Log_Table_Information.Life_End_Test_TLC_Error_Num = %d\n",gLog_Format->Screening_Execution_Log_Table_Information.Life_End_Test_TLC_Error_Num));
        Debug_Log(cLogAging, cLogInfo, ("gLog_Format->Screening_Execution_Log_Table_Information.Life_End_Test_SLC_Error_Num = %d\n",gLog_Format->Screening_Execution_Log_Table_Information.Life_End_Test_SLC_Error_Num));

        gAgMPInfoBuf->d.StationCode[0].FunctionAging = cAgScreening_NoError;
        for(uint8_t ii= 0;ii<7;ii++)
        {
            for(uint8_t jj= 0;jj<3;jj++)
            {
                Debug_Log(cLogAging, cLogInfo, ("gLog_Format->Screening_Completion_HIST.Screening_Completion_Log[%d][%d] = %x\n",ii,jj,gLog_Format->Screening_Completion_HIST.Screening_Completion_Log[ii][jj]));
                if (gLog_Format->Screening_Completion_HIST.Screening_Completion_Log[ii][0].b.error != cAgScreening_NoError && gAgFailFlag == FALSE)
                {
                    gAgMPInfoBuf->d.StationCode[0].FunctionAging = gLog_Format->Screening_Completion_HIST.Screening_Completion_Log[ii][0].b.error;
                    gAgFailFlag = TRUE;
                }
            }
        }
        // MEM_COPY(&SYSINFO->d.PList2.all[0], &SYSINFO->d.PuRuPlBmp.all[0], sizeof(tSI_PAYLOAD_PURUPLBMP));
        SYSINFO->d.Header.d.SubHeader[cSiAreaPList2].d.dwValidTag   = SI_TAG_PLIST2;
        MEM_COPY((void*)SYSINFO->d.MPInfo.all, (void*)gAgMPInfoBuf->all, sizeof(tSI_PAYLOAD_MPINFO));
        SyIn_NorWrite();
    }

}
#endif
