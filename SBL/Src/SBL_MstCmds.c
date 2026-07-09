/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file Commands.c
*
* The Serial monitor commands handler.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/

#include "ErrorCodes.h"
#include "MemoryMapR8.h"
#include "MemoryMapShared.h"

#include "HalApb.h"
#include "HalCpu.h"
#include "HalTimer.h"
#include "HalSflash.h"
#include "HalDramCaTraining.h"
#include "HalDramWriteLeveling.h"
#include "HalDramDqcSweep.h"
#include "HalDramVrefDllSweep.h"
#include "HalDramVrefDqcSweep.h"
#include "TargetRef.h"
#include "Debug.h"
#include "Xmodem.h"
#include "FirmwareConfig.h"
#include "LoaderFirmwareImage.h"
#include "MstTool.h"
#include "MemAlloc.h"
#include "TimBlock.h"
#include "SerialFlash.h"
#include "MemIo.h"
#include "Dram.h"
#include "DramTest.h"
#include "HalPae.h"
#include "HalApb.h"
#include "TargetRef.h"
#include "TimBlock.h"
#include "HalDdr.h"
#include "tar.h"
#include "Mathematics.h"
#include "FirmwareImage.h"
#include "DeviceProperty.h"
#include "SysInfoTypes.h"

#if (XOR_CQ_ENABLE_CPU == TRUE)
#include "Xor.h"
#include "HalXor.h"
#endif
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#include "ScreeningParameter.h"
#include "HalDsm.h"
#include "MediaTest.h"
#include "FclMgr.h"
#include "FclLibDsm.h"
#include "SharedVarsSoc.h"
#include "Fio.h"
#include "Cache.h"
#include "FirmwareInformation.h"
#include "FclLibNfid.h"
#include "SysInfoInit.h"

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
static uint8_t * MfCmdReboot(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdDownloadDeviceProperty(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdDiagnoseDram(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdDiagnoseDramSelfRefreshMode(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdDramDllResult(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdDiagnoseNand(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdDiagnosePlp(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdControlAccessLed(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdCreatPartitionBlock(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdDiagnoseSRAM(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdWriteProductInformation(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdReadProductInformation(uint8_t *buffer, uint32_t length);
#if 0
static uint8_t * MfCmdReadNandChipID(uint8_t *buffer, uint32_t length);
#endif
static uint8_t * MfCmdDownloadFW(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdClearPartitionBlock(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdVersionInformation(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdWriteScreeningParameter(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdReadMNTData(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdEraseScreeningParameterLog(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdMst2FactoryRom(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdDiagnoseSNF(uint8_t *buffer, uint32_t length);

static void MFG_JobWait(uint32_t jobCnt,tMF_RES_Hdr *resp1,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3);
static void MFG_ProcJobComplete(tMF_RES_Hdr *resp1,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3);
static void MFG_ScanDefect(tMF_RES_Hdr *resp1,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3);
static void Bad_Block_Check(FclTestCmd_t* pFclTestCmd,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3);
static void BadBlock_Check_Pre(FclTestCmd_t* pFclTestCmd);
static void BadBlock_Check_loop(FclTestCmd_t* pFclTestCmd,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3);
static void Media_Reset(FclTestCmd_t* pFclTestCmd);
static DsmTrackCompletionEntry_t* ReadTrkComplQueueX(uint32_t delayTimeUsec);
/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// For release, only available command
/// inLength & outlength :
///    - 0x00 : variable
///    - 0xXX : fixed
const tMF_CMD_TBL MfCmdList[] =
{
    /// Please refer to DeviceProperty.xlsx for details
    { 0x01,       MfCmdDownloadDeviceProperty,          0x280,      0x10},       // 01

    // A diagnostic bitmap specifies the item to diagnose.
    { 0x02,       MfCmdDiagnoseDram,                    0x08,       0x1c},       // 02
    { 0x03,       MfCmdDiagnoseDramSelfRefreshMode,     0x0a,      0x424},       // 03
    { 0x04,       MfCmdDiagnoseNand,                    0x08,       0x00},       // 04
    { 0x05,       MfCmdDiagnosePlp,                     0x00,       0x00},       // 05
    { 0x06,       MfCmdControlAccessLed,                0x08,       0x08},       // 06

    { 0x08,       MfCmdCreatPartitionBlock,             0x10,       0x00},       // 08
    { 0x0A,       MfCmdDiagnoseSRAM,                    0x08,       0x00},       // 0A
#if 0
    { 0x0B,       MfCmdReadNandChipID,                  0x08,       0x00},       // 0B
#endif
    { 0x0C,       MfCmdDramDllResult,                   0x0A,       0x90},       // 0C
    { 0x0D,       MfCmdDiagnoseSNF,                     0x08,       0x16},       // 0D

    { 0x30,       MfCmdDownloadFW,                      0x00,       0x00},       // 30

    { 0x3A,       MfCmdClearPartitionBlock,             0x00,       0x00},       // 3A

    { 0xB0,       MfCmdWriteScreeningParameter,         0x2008,     0x00},       // B0
    { 0xB1,       MfCmdWriteProductInformation,         0x100,      0x00},       // B1
    { 0xB2,       MfCmdReadProductInformation,          0x08,       0x00},       // B2
    { 0xB3,       MfCmdReadMNTData,                     0x08,       0x10},       // B3
    { 0xB4,       MfCmdEraseScreeningParameterLog,      0x08,       0x08},       // B4
    { 0xB5,       MfCmdVersionInformation,              0x08,       0x00},       // B5

    { 0xB6,       MfCmdMst2FactoryRom,                  0x08,       0x08},       // B6
    { 0xB8,       MfCmdReboot,                          0x08,       0x08},
};

/// Manufacture command numbers.
const uint32_t cNumberOfMfCommands = (sizeof(MfCmdList) / sizeof(tMF_CMD_TBL));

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
extern uint8_t* SBL_DramBuffer;
extern uint8_t respBuffer[MST_RESP_BUFFER_SIZE];
extern NfInfo_t gNfInfo;

static uint32_t* gMFGWriteBuffAddr = NULL;
static uint32_t* gMFGReadBuffAddr  = NULL;
static uint8_t*  gScanBuffer = NULL;
static uint16_t  gWiringFailIdx;
static uint8_t   gEraseFailBmp[DEVICE_MAX_SUPPORT_CHANNEL][DEVICE_MAX_SUPPORT_CE][DEVICE_MAX_SUPPORT_LUN][DEVICE_MAX_SUPPORT_PLANE];
static uint8_t*  gBadBlkBmp = NULL;
static uint32_t  gIBBTableOffest;
static Paa_t     gFastPaaBuffer[DEVICE_MAX_SUPPORT_PLANE];

static uint8_t * MfCmdReboot(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;

    Debug_Log(cLogMonitor, cLogInfo,("\nReboot now\n"));
    HalTimer_DelayMsec(100);   /// Wait for log out.
    HalCpu_Reboot();

    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x08;
    return respBuffer;
}

static uint8_t* MfCmdDownloadDeviceProperty(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    tMF_CMD_Hdr *pCmd = (tMF_CMD_Hdr*)buffer;
    Error_t  error;
    uint32_t pDpbuffer;
    uint32_t size;

    if(pCmd->subCmd != 'u' || pCmd->subCmd != 'd')
    {
        status = cMFCmd_InvalidCommand;
    }
    else if(pCmd->length != 0x08)
    {
        status = cMFCmd_CommandParamSizeIllegal;
    }

    if(pCmd->subCmd == 'u') // update
    {
        gDeviceproperty = (DeviceProperty_t*) (HW_DDR_R8DP_ADDR);
        pDpbuffer = (uint32_t) gDeviceproperty;
        size = sizeof(DeviceProperty_t);
        // read the deviceproperty from the device in the .bin file format
        // error = devProp_Write(cSfDeviceIndex0, pDpbuffer, size, SerailFlash_GetDeviceTable());
    }
    else if(pCmd->subCmd == 'd') // download not support
    {
        status = cMFCmd_InvalidCommand;
    }

    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x1000;
    return respBuffer;
}

static uint8_t* MfCmdDiagnoseDram(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t   status = cMFCmd_Sucess;
    // tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    tMF_Dram_Diagnose_Hdr *dramDiagMfg = (tMF_Dram_Diagnose_Hdr*)respBuffer;;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    uint32_t ddrSize;

    // MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    MEM_CLR(dramDiagMfg, sizeof(tMF_Dram_Diagnose_Hdr));

    dramDiagMfg->pCmd.status = status;
    dramDiagMfg->pCmd.subStatus = 0;
    dramDiagMfg->pCmd.length = 0x1c;

    if(pFwCfg->ddrInfo.status != DRAM_INIT_INDICATOR_GOOD)
    {
        status = cMFCmd_DramInitialErr;
    }

    if(status == cMFCmd_Sucess)
    {
        ddrSize = pFwCfg->ddrInfo.size;
        if(FX1_Dram_Diagnose(dramDiagMfg,ddrSize) != cEcNoError)
        {
            status = cMFCmd_DramDiagnoseFail;
        }
    }
    dramDiagMfg->pCmd.status = status;

    return respBuffer;
}

static uint8_t* MfCmdDiagnoseDramSelfRefreshMode(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_DRAM_SELFREFRESH_CMD_Hdr *pCmd = (tMF_DRAM_SELFREFRESH_CMD_Hdr*)buffer;
    // tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    tMF_Dram_SelfRefresh_Hdr *dramRefrMfg = (tMF_Dram_SelfRefresh_Hdr*)respBuffer;
    // tMF_Dram_SelfRefresh_Hdr dramRefrMfg;

    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    uint32_t ddrSize;

    // MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    MEM_CLR(dramRefrMfg, sizeof(tMF_Dram_SelfRefresh_Hdr));

    // dramRefrMfg.pCmd = (tMF_RES_Dram_Hdr*) pResp;

    // pResp->status    = status;
    // pResp->subStatus = 0;
    // pResp->length    = 0x424;//sizeof(tMF_Dram_SelfRefresh_Hdr);
    dramRefrMfg->pCmd.status    = status;
    dramRefrMfg->pCmd.subStatus = 0;
    dramRefrMfg->pCmd.length    = 0x424;//sizeof(tMF_Dram_SelfRefresh_Hdr);

    if(pFwCfg->ddrInfo.status != DRAM_INIT_INDICATOR_GOOD)
    {
        status = cMFCmd_DramInitialErr;
    }

    if(pCmd->length != 0xa)
    {
        status = cMFCmd_InvalidCommand;
    }

    if(status == cMFCmd_Sucess)
    {
        if((pCmd->testPattern == 0) || (pCmd->testPattern == 1))
        {
            ddrSize = pFwCfg->ddrInfo.size;
            dramRefrMfg->testPattern = pCmd->testPattern;
            dramRefrMfg->waitTime = pCmd->waitTime;
            if(FX1_Dram_Refresh_Diagnose(dramRefrMfg,ddrSize) != cEcNoError)
            {
                status = cMFCmd_DramSelfRefreshFail;
            }
        }
        else
        {
            status = cMFCmd_InvalidCommand;
        }
    }
    dramRefrMfg->pCmd.status = status;

    return respBuffer;
}

static uint8_t* MfCmdDiagnoseNand(uint8_t *buffer, uint32_t length)
{
    tMF_RES_Hdr *pResp1 = (tMF_RES_Hdr *)respBuffer;
    tMF_RES_NAND_Diagnose *pResp2 = (tMF_RES_NAND_Diagnose *)&respBuffer[MST_RESP_OFFSET];
    tMF_RES_IBB_Table * pResp3 = (tMF_RES_IBB_Table*)(SBL_DramBuffer + sizeof(tMF_RES_Hdr) + sizeof(tMF_RES_NAND_Diagnose));
    DsmTrackCompletionEntry_t *pCompletion = NULL;
    DsmCqAdminDataEntry_t *pAdminData = NULL;
    FclCmd_t *pReadIdCmd;
    FioJob_t *pJob = NULL;
    Paa_t erasePaa,writePaa,readPaa;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint64_t interval;
    uint32_t sqPendingDwCnt, wl, pattern,dest;
    uint32_t wBuffer = NULL;
    uint32_t rBuffer = NULL;
    uint16_t die,channel, ce, lun, plane, ReadIDidx, auCount,Maxerrbit;
    uint16_t page,block,errbit,paaIdx;
    uint8_t NandIdTblOffest = 6; //NAND ID have 6byte

    MEM_CLR(pResp1, MST_RESP_BUFFER_SIZE);
    gIBBTableOffest = 0;

    if ((buffer[1] > 9) || (buffer[2] != 0x8) || (buffer[6] != 0)) //inspect DiagnosBmp and other input is valid
    {
        pResp1->status = cMFCmd_InvalidCommand;
    }
    else
    {
        gWiringFailIdx = 0;
        gBadBlkBmp = (uint8_t*)DDR_AllocBuffer("gBadBlkBmp", sizeof(tSI_PAYLOAD_PURUPLBMP), 8);
        D_PRINTF("gBadBlkBmp address = %x \n",gBadBlkBmp);
        MEM_CLR((void*)gBadBlkBmp,ALIGN_CEIL(sizeof(tSI_PAYLOAD_PURUPLBMP),8));
        MEM_SET(gBadBlkBmp, 0xFF, sizeof(tSI_PAYLOAD_PURUPLBMP));
        //////////////////////////////////read NAND ID//////////////////////////////////
        if (buffer[1] & BIT(NAND_DIAGNOSE_NANDID))
        {
            pResp1->status = cMFCmd_Sucess;
            pReadIdCmd = Fcl_GetFclCmd();

            if (pReadIdCmd == NULL)
            {
                pResp1->status = cMFCmd_CanNotExecuteCommand;
            }
            else
            {
                ReadIDidx = 0;
                for (channel = 0; channel < gNfInfo.numCh; channel++)
                {
                    for (ce = 0; ce < gNfInfo.numCe; ce++)
                    {
                        pReadIdCmd->pMediaCtx->u.l2p.fields.channel = channel;
                        pReadIdCmd->pMediaCtx->u.l2p.fields.ce = ce;
                        pReadIdCmd->pMediaCtx->auCount = MAX_NAND_ID_READ_CNT;
                        pReadIdCmd->genericData[0] = 0x00; //Read ID address

                        pReadIdCmd->nandOp = cReadId;
                        sqPendingDwCnt = HandleNandPkgOperation(pReadIdCmd->nandOp, pReadIdCmd);
                        HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
                        if (!sqPendingDwCnt)
                        {
                            Debug_Log(cLogMediaNandCh, cLogInfo, ("Submit Read ID Command Fail!\n"));
                            pResp1->status = cMFCmd_CanNotExecuteCommand;
                            pResp2->diagnosBmp |= BIT(NAND_DIAGNOSE_NANDID);
                        }

                        pCompletion = ReadTrkComplQueue(50000);
                        if (pCompletion != NULL)
                        {
                            if ((pCompletion->field.TRK_STATUS == cDsmTrackSuccess) && (pCompletion->field.TRACK_ID == pReadIdCmd->attributes.bits.trackId))
                            {
                                pAdminData = ReadAdminComplQueue(50000);
                                MEM_COPY((void *)&pResp2->NANDID[ReadIDidx], (void *)pAdminData->field.ADMIN_DATA, sizeof(pResp2->NANDID[0]));
                                if (((pAdminData->field.ADMIN_DATA[0] & BYTE_MASK) != gNfInfo.id[0]) || (((pAdminData->field.ADMIN_DATA[0] >> BITS_PER_BYTE) & BYTE_MASK) != gNfInfo.id[1]) || (((pAdminData->field.ADMIN_DATA[0] >> (2 * BITS_PER_BYTE)) & BYTE_MASK) != gNfInfo.id[2]) || (((pAdminData->field.ADMIN_DATA[0] >> (3 * BITS_PER_BYTE)) & BYTE_MASK) != gNfInfo.id[3]) || ((pAdminData->field.ADMIN_DATA[1] & BYTE_MASK) != gNfInfo.id[4]) || (((pAdminData->field.ADMIN_DATA[1] >> BITS_PER_BYTE) & BYTE_MASK) != gNfInfo.id[5]))
                                {
                                    pResp1->status = cMFCmd_NandWrongConfig;
                                    pResp2->diagnosBmp |= BIT(NAND_DIAGNOSE_NANDID);
                                }
                            }
                            else
                            {
                                pResp1->status = cMFCmd_CanNotExecuteCommand;
                                pResp2->diagnosBmp |= BIT(NAND_DIAGNOSE_NANDID);
                            }
                        }
                        ReadIDidx++/*NandIdTblOffest*/;
                    }
                }
                Fcl_ReleaseFclCmd(pReadIdCmd);
            }
        }

        /////////////////////////////////Wiring inspection////////////////////////////////////////////
        if (buffer[1] & BIT(NAND_DIAGNOSE_WIRINGINSPECT))
        {
            if (gMFGWriteBuffAddr == NULL)
            {
                gMFGWriteBuffAddr = (uint32_t *)DDR_AllocBuffer("gMFGWriteBuffAddr", 1 * MBYTE, 8);
                MEM_CLR(gMFGWriteBuffAddr ,ALIGN_CEIL(1 * MBYTE, 8));
                if (gMFGWriteBuffAddr == NULL)
                {
                    D_PRINTF("  [NAND diagnose] MEM_Alloc FAIL!\n");
                    pResp1->status = cMFCmd_NandAllocateBufferFail;
                    pResp2->diagnosBmp |= BIT(NAND_DIAGNOSE_WIRINGINSPECT);
                    return SBL_DramBuffer;
                }
                MEM_CLR(gMFGWriteBuffAddr ,ALIGN_CEIL(1 * MBYTE, 8));
                wBuffer = (uint32_t)gMFGWriteBuffAddr;
            }
            else
            {
                HalCpu_DelayMsec(10);
                wBuffer = (uint32_t)gMFGWriteBuffAddr;
            }

            if (gMFGReadBuffAddr == NULL)
            {
                gMFGReadBuffAddr = (uint32_t *)DDR_AllocBuffer("gMFGReadBuffAddr", 1 * MBYTE, 8);
                MEM_CLR(gMFGReadBuffAddr ,ALIGN_CEIL(1 * MBYTE, 8));
                if (gMFGReadBuffAddr == NULL)
                {
                    D_PRINTF("  [NAND diagnose] MEM_Alloc FAIL!\n");
                    pResp1->status = cMFCmd_NandAllocateBufferFail;
                    pResp2->diagnosBmp |= BIT(NAND_DIAGNOSE_WIRINGINSPECT);
                    return SBL_DramBuffer;
                }
                MEM_CLR(gMFGReadBuffAddr ,ALIGN_CEIL(1 * MBYTE, 8));
                rBuffer = (uint32_t)gMFGReadBuffAddr;
            }
            else
            {
                HalCpu_DelayMsec(10);
                rBuffer = (uint32_t)gMFGReadBuffAddr;
            }
            TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();

            MEM_CLR(gEraseFailBmp,sizeof(gEraseFailBmp));

         /////////////////////////////////////////Erase////////////////////////////////////////////////
            for (plane = 0; plane < gNfInfo.numPlane; plane++)
            {
                for (lun = 0; lun < gNfInfo.numLun; lun++)
                {
                    for (ce = 0; ce < gNfInfo.numCe; ce++)
                    {
                        for (channel = 0; channel < gNfInfo.numCh; channel++)
                        {
                            pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
                            FIO_JobInit(pJob);
                            pJob->reqHdr.op = cReqMediaEraseSlc;
                            pJob->reqHdr.cpuId = (_CLUSTER_ * 4 + _CORE_);
                            pJob->reqHdr.die = LEH_TO_DIE(lun, ce, channel);
                            pJob->sq.flag |= FIO_F_NANDDBG;
                            pJob->sq.paaCnt = 1;
                            erasePaa.all = 0;
                            erasePaa.b.ch = channel;
                            erasePaa.b.ce = ce;
                            erasePaa.b.lun = lun;
                            erasePaa.b.plane = plane;
                            erasePaa.b.block = 0;

                            pJob->reqHdr.rid = (erasePaa.b.ch * gNfInfo.numCe * gNfInfo.numLun) + (erasePaa.b.ce * gNfInfo.numLun) + erasePaa.b.lun;
                            pJob->sq.paaAddr = (uint32_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)];

                            gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)].all = erasePaa.all;
                            Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
                        }
                    }
                }
                MFG_JobWait(FIO_MAX_JOB_NUM,pResp1, pResp2,pResp3);
            }
            MFG_JobWait(FIO_MAX_JOB_NUM,pResp1,pResp2,pResp3);

            //////////////////////////////////////Write////////////////////////////////////////////

            for (lun = 0; lun < gNfInfo.numLun ; lun++)
            {
                for (wl = 0; wl < gNfInfo.numWl ; wl++)
                {
                    for (plane = 0; plane < gNfInfo.numPlane ; plane++)
                    {
                        for (ce = 0; ce < gNfInfo.numCe ; ce++)
                        {
                            for (channel = 0; channel < gNfInfo.numCh ; channel++)
                            {
                                if(!(gEraseFailBmp[channel][ce][lun][plane] == 1))
                                {
                                    pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
                                    FIO_JobInit(pJob);
                                    pJob->reqHdr.op = cReqMediaWriteSlc;
                                    pJob->reqHdr.cpuId = (_CLUSTER_ * 4 + _CORE_);
                                    pJob->sq.paaCnt = NAND_AUS_PER_PAGE;
                                    pJob->reqHdr.auFmt = cMediaAuFmtE2e4KB;
                                    pJob->reqHdr.die = LEH_TO_DIE(lun,ce,channel);
                                    pJob->sq.flag  |= FIO_F_NANDDBG;

                                    writePaa.all  = 0;
                                    writePaa.b.ch = channel;
                                    writePaa.b.ce = ce;
                                    writePaa.b.lun = lun;
                                    writePaa.b.plane = plane;
                                    writePaa.b.block = 0;
                                    writePaa.b.page = wl;
                                    pJob->reqHdr.rid = (writePaa.b.ch * gNfInfo.numCe * gNfInfo.numLun) + (writePaa.b.ce * gNfInfo.numLun) + writePaa.b.lun;
                                    pJob->sq.paaAddr = (uint32_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)];

                                    gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)].all = writePaa.all;
                                    dest = wBuffer;
                                    pJob->sq.bufAddr = (dest >> SSD_ADDR_SHIFT);
                                    Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
                                }
                            }
                        }
                        MFG_JobWait(FIO_MAX_JOB_NUM,pResp1,pResp2,pResp3);
                    }
                }
            }
            MFG_JobWait(FIO_MAX_JOB_NUM,pResp1,pResp2,pResp3);

           ////////////////////////////////////////ECC SCAN////////////////////////////////////////////

            MEM_CLR((void *)smMstBuf.eccScanTbl, (gNfInfo.numDie * gNfInfo.numPlane * gNfInfo.numPage * gNfInfo.numFrag * HW_MAX_SUPPORTED_CWS_PER_AU * sizeof(uint16_t)));

            for(page = 0; page < gNfInfo.numWl; page++)
            {
                for (plane = 0; plane < gNfInfo.numPlane; plane++)
                {
                    for (lun = 0; lun < gNfInfo.numLun; lun++)
                    {
                        for (ce = 0; ce < gNfInfo.numCe; ce++)
                        {
                           for (channel = 0; channel < gNfInfo.numCh; channel++)
                           {
                               if (!(gEraseFailBmp[channel][ce][lun][plane] == 1))
                               {
                                    pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
                                    FIO_JobInit(pJob);
                                    pJob->reqHdr.op = cReqMediaReadSlc;
                                    pJob->reqHdr.cpuId = (_CLUSTER_ * 4 + _CORE_);
                                    pJob->sq.paaCnt = NAND_AUS_PER_PAGE;
                                    pJob->sq.flag |= (FIO_F_ECCSCAN|FIO_F_NANDDBG);
                                    pJob->reqHdr.auFmt = cMediaAuFmtE2e4KB;
                                    pJob->reqHdr.readFlowCtrl = cXferFwll;
                                    pJob->reqHdr.die = LEH_TO_DIE(lun, ce, channel);

                                    readPaa.all = 0;
                                    readPaa.b.ch = channel;
                                    readPaa.b.ce = ce;
                                    readPaa.b.lun = lun;
                                    readPaa.b.plane = plane;
                                    readPaa.b.block = 0;
                                    readPaa.b.page = page;

                                    pJob->reqHdr.rid = (readPaa.b.ch * gNfInfo.numCe * gNfInfo.numLun) + (readPaa.b.ce * gNfInfo.numLun) + readPaa.b.lun;
                                    //pJob->sq.paaAddr = (uint32_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)];
                                    //D_PRINTF("reqHdr ID[%d]. rid[%d]\n", pJob->reqHdr.rid, FIO_GET_BUF_IDX(pJob->reqHdr.rid));

                                    //gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)].all = readPaa.all;
                                    pJob->sq.paaAddr = readPaa.all;
                                    dest = rBuffer;
                                    pJob->sq.bufAddr = (dest >> SSD_ADDR_SHIFT);
                                    Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);

                               }
                           }
                        }
                    }
                    MFG_JobWait(FIO_MAX_JOB_NUM,pResp1, pResp2,pResp3);
                }
            }
            MFG_JobWait(FIO_MAX_JOB_NUM,pResp1, pResp2,pResp3);

            for (channel = 0; channel < gNfInfo.numCh; channel++)
            {
                for (ce = 0; ce < gNfInfo.numCe; ce++)
                {
                    for (lun = 0; lun < gNfInfo.numLun; lun++)
                    {
                        Maxerrbit = 0;
                        for (plane = 0; plane < gNfInfo.numPlane; plane++)
                        {
                            if (!(gEraseFailBmp[channel][ce][lun][plane] == 1))
                            {
                                // D_PRINTF("///////////////////////////DUMP ECC ///////////////////////////////////\n");
                                // D_PRINTF("[ECC ] PAA[CH%1d|CE%1d|LN%1d|PN|%1d|BK0x%3X]", channel, ce, lun, plane, readPaa.b.block);

                                for (page = 0; page < NAND_PAGES_PER_BLOCK; page++)
                                {
                                    // if (!(page % 3))
                                    //     D_PRINTF("\n");

                                    // D_PRINTF("(%03X)", page);
                                    for (uint8_t idx = 0; idx < NAND_AUS_PER_PAGE; idx++)
                                    {
                                        errbit = smMstBuf.eccScanTbl[(LEH_TO_DIE(lun,ce,channel) * gNfInfo.numPlane * gNfInfo.numPage * gNfInfo.numFrag * HW_MAX_SUPPORTED_CWS_PER_AU) + page * NAND_PLANES * NAND_AUS_PER_PAGE * HW_MAX_SUPPORTED_CWS_PER_AU + idx];
                                        if (errbit >= Maxerrbit)
                                            Maxerrbit = errbit;
                                        // if (errbit == 0xE0)
                                        //     D_PRINTF("\033[7;31m%02X\033[m ", errbit);
                                        // else if (errbit == 0xF0)
                                        //     D_PRINTF("\033[7;31m%02X\033[m ", errbit);
                                        // else
                                        //     D_PRINTF("%02X ", errbit);

                                        if (page == 0)
                                        {
                                            pResp2->TotalBitErrorPerPage += errbit;
                                        }
                                    }
                                }
                                // D_PRINTF("\n");
                                // D_PRINTF(" Current die's Blk MaxErrorBit per 4Kbit = (%03X)\n", Maxerrbit);
                                // MEM_CLR((void *)smMstBuf.eccScanTbl, (NAND_PLANES * NAND_PAGES_PER_BLOCK * NAND_AUS_PER_PAGE * HW_MAX_SUPPORTED_CWS_PER_AU * sizeof(uint8_t)));
                                if (Maxerrbit >= pResp2->MaxBitErrorPer4KB[channel][ce][lun])
                                    pResp2->MaxBitErrorPer4KB[channel][ce][lun] = Maxerrbit;

                            }
                        }
                    }
                }
            }
        }
        #if (FT0_SUPPORT_SCAN_IBB == TRUE)
        if (buffer[1] & BIT(NAND_DIAGNOSE_IBBSCAN))
        {
            uint16_t temp = 0;
            FclTestCmd_t fcltestcmd;
            FclTestCmd_t *pScanIBBCmd;
            TimerTick_t lastTick_2 = HalTimer_ReadGlobalTimerTick();
            pScanIBBCmd = &fcltestcmd;
            Bad_Block_Check(pScanIBBCmd,pResp2,pResp3);
            interval = HalTimer_GetElapsedTimeMsec(lastTick_2);
            D_PRINTF("\nFAST IBB Test time = %d%d\n", U64_TO_U32_H(interval), U64_TO_U32_L(interval));

            for(die = 0;die < gNfInfo.numDie;die++)
            {
                for(plane = 0;plane < gNfInfo.numPlane;plane++)
                {
                    D_PRINTF("Die | %d Plane | %d,IBB = %d \n",die,plane,pResp2->IBBperPl[die][plane]);
                }
            }

            D_PRINTF("gBadBlkBmp = \n");
            for (uint16_t i = 0; i < 1024 ; i++)
            {
                if(i%16==0)D_PRINTF("\n");
                if(i%16==0)D_PRINTF("0x%xh : ",i);
                D_PRINTF("%2x  ",*(gBadBlkBmp+i));
            }
            D_PRINTF("\n");
        }
        #endif
    }



    pResp1->subStatus = 0;
    pResp1->length    = sizeof(tMF_RES_Hdr) + sizeof(tMF_RES_NAND_Diagnose) + (gIBBTableOffest*sizeof(IBBEntry_t));
    MEM_COPY((void*)SBL_DramBuffer,(void*)respBuffer,sizeof(tMF_RES_Hdr) + sizeof(tMF_RES_NAND_Diagnose));

    return SBL_DramBuffer;
}

static uint8_t* MfCmdDramDllResult(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_Dram_DllResp_Hdr *dramDllMfg = (tMF_Dram_DllResp_Hdr*)respBuffer;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);

    MEM_CLR(dramDllMfg, sizeof(tMF_Dram_DllResp_Hdr));

    dramDllMfg->pCmd.status    = status;
    dramDllMfg->pCmd.subStatus = 0;
    dramDllMfg->pCmd.length    = 0x90;

    if(pFwCfg->ddrInfo.status != DRAM_INIT_INDICATOR_GOOD)
    {
        status = cMFCmd_DramInitialErr;
    }

    if(status == cMFCmd_Sucess)
    {
        status = FX1_Dram_ReadDramMarginData(dramDllMfg);
    }
    dramDllMfg->pCmd.status = status;

    return respBuffer;
}

static uint8_t* MfCmdDiagnoseSNF(uint8_t *buffer, uint32_t length)
{
    uint32_t FX1SNFTestPattn[] =
    {
        0x0000, 0xFFFF
    };

    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint8_t   retrycnt   = 3;
    uint16_t  wpattern, rpattern, pattrn;
    uint32_t  testSize   = (sizeof(FX1SNFTestPattn) / sizeof(uint32_t));
    uint32_t  testtype   = TRUE;
    uint32_t  noraddr    = SFH_TESTBACKUPBUFFER_START_BYTE;
    uint32_t  size       = SFH_TESTBACKUPBUFFER_COUNT * SFLASH_SIZE_SECTOR;
    uint32_t  testcase   = 0;
    uint32_t *snftestarea;
    uint32_t  dramaddr, dramendaddr, addr;
    Error_t error;

    MfCmdSts_t status    = cMFCmd_Sucess;
    tMF_CMD_Hdr *pCmd    = (tMF_CMD_Hdr*)buffer;
    tMF_SNF_Diagnose_Hdr *pResp = (tMF_SNF_Diagnose_Hdr*)respBuffer;
    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);

    snftestarea = (uint32_t*)DDR_AllocBuffer("snftestarea", size, 8);
    MEM_CLR(snftestarea ,ALIGN_CEIL(size , 8));
    dramaddr = (uint32_t)snftestarea;
    dramendaddr = dramaddr + size;

    if (pCmd->subCmd != 0 || pCmd->length != 0x08)
    {
        status = cMFCmd_CanNotExecuteCommand;
        pResp->status    = status;
        pResp->subStatus = 0;
        pResp->length    = 0x16;
        return respBuffer;
    }

    for(pattrn = 0; pattrn < testSize; pattrn++)
    {

        wpattern = FX1SNFTestPattn[pattrn];
        addr = dramaddr;
        // Dram_PatternFill(dramaddr, dramendaddr, wpattern, 65536);
        while(addr < dramendaddr)
        {
            MemWriteU16(addr, wpattern);
            addr += sizeof(uint16_t);
        }
        while(retrycnt--)
        {
            addr = dramaddr;
            if((((noraddr) % BLOCK_SIZE_64K) == 0) && ((size % BLOCK_SIZE_64K) == 0) && (size >= BLOCK_SIZE_64K))
            {
                error = HalSflash_Erase64KBlock(deviceId, noraddr, (size / BLOCK_SIZE_64K), retrycnt, cWaitForCompletion, pSfDevices);
            }
            else
            {
                error = HalSflash_EraseSector(deviceId, noraddr, SFH_TESTBACKUPBUFFER_COUNT, retrycnt, pSfDevices);
            }
            if(error == cEcNoError)
            {
                if(HalSflash_Program(deviceId, (void*)addr, noraddr, size, pSfDevices) == cEcNoError)
                {
                    if(HalSflash_Compare(deviceId, (void*)addr, noraddr, size, pSfDevices) == cEcNoError)
                    {
                        retrycnt  = 3;
                        MEM_CLR((void*)addr, size);
                        if(HalSflash_Read(deviceId, (void*)addr, noraddr, size, pSfDevices) == cEcNoError)
                        {
                            while(addr < dramendaddr)
                            {
                                rpattern = MemReadU16(addr);
                                if(rpattern != wpattern)
                                {
                                    testtype            = FALSE;
                                    pResp->status       = cMFCmd_SflashCmpFail;
                                    pResp->subStatus    = 0;
                                    pResp->length       = 0x16;
                                    pResp->errordata    = rpattern;
                                    pResp->expecteddata = wpattern;
                                    pResp->erroraddr    = addr;
                                    pResp->offset       = addr - dramaddr;
                                    return respBuffer;
                                }
                                addr += sizeof(uint32_t);
                            }
                            testcase += 1;
                            if((testcase >= testSize) && (testtype == TRUE))
                            {
                                status        = cMFCmd_Sucess;
                                pResp->status    = status;
                                pResp->subStatus = 0;
                                pResp->length    = 0x08;
                                return respBuffer;
                            }
                            break;
                        }
                        else
                        {
                            pResp->status       = cMFCmd_SflashRdFail;
                            pResp->subStatus    = 0;
                            pResp->length       = 0x16;
                            return respBuffer;
                        }
                    }
                }
                else
                {
                    pResp->status       = cMFCmd_SflashWrFail;
                    pResp->subStatus    = 0;
                    pResp->length       = 0x16;
                    return respBuffer;
                }
            }
            else
            {
                pResp->status       = cMFCmd_SflashErFail;
                pResp->subStatus    = 0;
                pResp->length       = 0x16;
                return respBuffer;
            }
        }
    }
    pResp->status    = status;
    pResp->subStatus = 0;
    return respBuffer;
}

static uint8_t* MfCmdDiagnosePlp(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t   status = cMFCmd_Sucess;
    tMF_RES_Hdr* pResp  = (tMF_RES_Hdr*)respBuffer;
    tMF_CMD_Hdr* pCmd   = (tMF_CMD_Hdr*)buffer;
    plpMfgTest   plpMfg = {0};

    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);

    plpMfg.operate      = plpMfg.destStep = pCmd->subCmd;
    plpMfg.pCmd         = (tMF_CMD_PLP_Hdr*)buffer;
    plpMfg.pRes         = (tMF_RES_PLP_Hdr*)respBuffer;

    Plp_MfgTestDump(&plpMfg);
    Plp_MfgTest(&plpMfg);
    plpMfg.testDone = TRUE;
    Plp_MfgTestDump(&plpMfg);

    return respBuffer;
}


static uint8_t* MfCmdControlAccessLed(uint8_t *buffer, uint32_t length)
{
    // uint8_t exefail=0;
    uint32_t ii;
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;

    tMF_CMD_Hdr *pCmd = (tMF_CMD_Hdr*)buffer;

    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    //pResp->status  = status;
    pResp->subStatus = 0;
    pResp->length    = 0x08;

    HalApb_ConfigGpioPullUpAndPullDown(cPin11, TRUE);
    HalApb_ConfigGpio(cPin11, cOutput, 1);


    // input
    if(pCmd->subCmd == 0)
    {
        HalApb_SetGpioOutputValue(cPin11, 0); // OFF
        Debug_Log(cLogLed, cLogInfo, ("[LED ] off  subcmd|%x\n"  , pCmd->subCmd));
    }
    else if(pCmd->subCmd == 1)
    {
        HalApb_SetGpioOutputValue(cPin11, 1);  // ON
        Debug_Log(cLogLed, cLogInfo, ("[LED ] on   subcmd|%x\n"  , pCmd->subCmd));
    }
    else
    {
        status = cMFCmd_InvalidCommand;
    }


    // length format chk
    if(pCmd->length != 0x08)
    {
        status = cMFCmd_CommandParamSizeIllegal;
    }


    pResp->status = status;

    Debug_Log(cLogLed, cLogInfo, ("[LED ] subCmd   |%x\n"    , pCmd->subCmd));
    Debug_Log(cLogLed, cLogInfo, ("[LED ] status   |%x\n"    , pResp->status));
    Debug_Log(cLogLed, cLogInfo, ("[LED ] substatus|%x\n"    , pResp->subStatus));
    Debug_Log(cLogLed, cLogInfo, ("[LED ] length   |%x\n"    , pResp->length));
    Debug_Log(cLogLed, cLogInfo, ("[LED ] Test End\n"));

    return respBuffer;
}



static uint8_t* MfCmdCreatPartitionBlock(uint8_t *buffer, uint32_t length)
{
    uint32_t ii;
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;

    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x10;

    return respBuffer;
}

static uint8_t* MfCmdDiagnoseSRAM(uint8_t *buffer, uint32_t length)
{
    uint32_t ii;
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_RES_Hdr      *pResp = (tMF_RES_Hdr*)respBuffer;
    tMF_Err_SramDiag *pErr  = (tMF_Err_SramDiag*)&respBuffer[MST_RESP_OFFSET];
    uint32_t addr, endAddr, expectData;
    uint32_t PatternSize = 256;
    uint32_t Pattern[PatternSize/sizeof(uint32_t)];
    uint32_t invPattern[PatternSize/sizeof(uint32_t)];
    XorCopyCommand_t    copyCmd    = {0};
    XorCompareCommand_t compareCmd = {0};
    bool bTimeout = false;

    // Skip Loader and SBL address
    endAddr = 0x1B200000;
    // Set Pattern 0xAAAAAAAA => 10101010101010101010101010101010b
    MEM_SET(Pattern, 0xAA, PatternSize);
    // Set Pattern 0xAAAAAAAA => 10101010101010101010101010101010b
    MEM_SET(invPattern, 0x55, PatternSize);

    // 1. Fill Test Buffer
    copyCmd.addrMode = cXorLinearAddressMode;
    copyCmd.address.linear.src = HalCpu_GetAxiAddr((uint64_t)Pattern);
    copyCmd.byteCount = PatternSize;
    copyCmd.blockCount = 1;
    addr = HW_IDS_ADDR;
    while(addr < endAddr)
    {
        copyCmd.address.linear.dest = addr;
        HalXor_StartCopy(&copyCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout == true)
        {
            // Debug_Log(cLogDram, cLogInfo, ("\nXor copy failed @0x%8x with status 0x%8x.\n",
            //                                 (uint32_t)addr, HalXor_GetCommandStatus()));
            // Debug_DumpMemU8(addr, 32);
            status  = cMFCmd_SramDataCompareErr;
            goto CmdDiagnoseSram;
        }
        addr += PatternSize;
    }

    /// 2. Compare data & write inverted Data & compare Inverted Data
    copyCmd.addrMode      = cXorLinearAddressMode;
    copyCmd.byteCount     = PatternSize;
    copyCmd.blockCount    = 1;
    compareCmd.addrMode   = cXorLinearAddressMode;
    compareCmd.byteCount  = PatternSize;
    compareCmd.blockCount = 1;
    addr = HW_IDS_ADDR;
    while(addr < endAddr)
    {
        // Compare data
        compareCmd.address.linear.src1 = HalCpu_GetAxiAddr((uint64_t)Pattern);
        compareCmd.address.linear.src2 = addr;
        HalXor_StartCompare(&compareCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout == true)
        {
            // Debug_Log(cLogDram, cLogInfo, ("\nXor compare failed @0x%8x with status 0x%8x\n",    \
            //                                 (uint32_t)addr, HalXor_GetCommandStatus()));
            // Debug_DumpMemU8(addr, 32);
            expectData = 0xAAAAAAAA;
            status  = cMFCmd_SramDataCompareErr;
            goto CmdDiagnoseSram;
        }
        // Write Inverted Data
        copyCmd.address.linear.src  = HalCpu_GetAxiAddr((uint64_t)invPattern);
        copyCmd.address.linear.dest = addr;
        HalXor_StartCopy(&copyCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout == true)
        {
            // Debug_Log(cLogDram, cLogInfo, ("\nXor copy failed @0x%8x with status 0x%8x.\n",
            //                                 (uint32_t)addr, HalXor_GetCommandStatus()));
            expectData = 0x55555555;
            status  = cMFCmd_SramDataCompareErr;
            goto CmdDiagnoseSram;
        }
        // Compare Inverted data
        compareCmd.address.linear.src1 = HalCpu_GetAxiAddr((uint64_t)invPattern);
        compareCmd.address.linear.src2 = addr;
        HalXor_StartCompare(&compareCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout == true)
        {
            // Debug_Log(cLogDram, cLogInfo, ("\nXor compare failed @0x%8x with status 0x%8x\n",    \
            //                                 (uint32_t)addr, HalXor_GetCommandStatus()));
            // Debug_DumpMemU8(addr, 32);
            expectData = 0x55555555;
            status  = cMFCmd_SramDataCompareErr;
            goto CmdDiagnoseSram;
        }
        addr += PatternSize;
    }

    /// 3. Compare inverted data & write Data & compare Data
    copyCmd.addrMode      = cXorLinearAddressMode;
    copyCmd.byteCount     = PatternSize;
    copyCmd.blockCount    = 1;
    compareCmd.addrMode   = cXorLinearAddressMode;
    compareCmd.byteCount  = PatternSize;
    compareCmd.blockCount = 1;
    while(addr > HW_IDS_ADDR)
    {
        addr -= PatternSize;
        // Compare data
        compareCmd.address.linear.src1 = HalCpu_GetAxiAddr((uint64_t)invPattern);
        compareCmd.address.linear.src2 = addr;
        HalXor_StartCompare(&compareCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout == true)
        {
            // Debug_Log(cLogDram, cLogInfo, ("\nXor compare failed @0x%8x with status 0x%8x\n",    \
            //                                 (uint32_t)addr, HalXor_GetCommandStatus()));
            // Debug_DumpMemU8(addr, 32);
            expectData = 0x55555555;
            status  = cMFCmd_SramDataCompareErr;
            goto CmdDiagnoseSram;
        }
        // Write Inverted Data
        copyCmd.address.linear.src  = HalCpu_GetAxiAddr((uint64_t)Pattern);
        copyCmd.address.linear.dest = addr;
        HalXor_StartCopy(&copyCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout == true)
        {
            // Debug_Log(cLogDram, cLogInfo, ("\nXor copy failed @0x%8x with status 0x%8x.\n",
            //                                 (uint32_t)addr, HalXor_GetCommandStatus()));
            // Debug_DumpMemU8(addr, 32);
            expectData = 0xAAAAAAAA;
            status  = cMFCmd_SramDataCompareErr;
            goto CmdDiagnoseSram;
        }
        // Compare Inverted data
        compareCmd.address.linear.src1 = HalCpu_GetAxiAddr((uint64_t)Pattern);
        compareCmd.address.linear.src2 = addr;
        HalXor_StartCompare(&compareCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout == true)
        {
            // Debug_Log(cLogDram, cLogInfo, ("\nXor compare failed @0x%8x with status 0x%8x\n",    \
            //                                 (uint32_t)addr, HalXor_GetCommandStatus()));
            // Debug_DumpMemU8(addr, 32);
            expectData = 0xAAAAAAAA;
            status  = cMFCmd_SramDataCompareErr;
            goto CmdDiagnoseSram;
        }
    }

    CmdDiagnoseSram:
    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = (status == cMFCmd_Sucess) ? 0x08 : (sizeof(tMF_RES_Hdr) + sizeof(tMF_Err_SramDiag)); // Refer to : XD6 MF Spec
    if(status != cMFCmd_Sucess)
    {
        pErr->errorData   = *(uint32_t*)addr;
        pErr->expectData  = expectData;
        pErr->errorAddr   = addr;
        pErr->errorOffset = 0;
        Mrvl_MemCopy((void*)pErr->errorAreaData, (void*)addr, 1024);
    }
    return respBuffer;
}

static uint8_t* MfCmdWriteProductInformation(uint8_t *buffer, uint32_t length)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint16_t i;
    uint16_t did, vid, sdid, svid;
    uint32_t wetlccnt = 0;
    uint32_t maxdefectfirst = 0;
    uint32_t maxdefect = 0;
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    tMF_WPI_CMD_Hdr *pCmd = (tMF_WPI_CMD_Hdr*)buffer;

    gDeviceproperty       = (DeviceProperty_t*) (HW_DDR_R8DP_ADDR);
    uint32_t dpbuffer     = (uint32_t) gDeviceproperty;
    uint32_t size         = sizeof(DeviceProperty_t);


    if ((pCmd->subCmd != 0) || pCmd->length != 0x100 || pCmd->signature != 0xA5)
    {
        if(pCmd->length != 0x100)
        {
            status = cMFCmd_CommandParamSizeIllegal;
        }
        else
            status = cMFCmd_InvalidCommand;
        pResp->status    = status;
        pResp->subStatus = 0;
        pResp->length    = 0x08;
        return respBuffer;
    }

    uint8_t chksum = 0;
    uint8_t* pData = (uint8_t*) pCmd;
    for (i = 0; i < (sizeof(tMF_WPI_CMD_Hdr) - sizeof(uint8_t)); i++)
    {
        chksum = (chksum + *pData) & 0xFF;
        pData++;
    }
    chksum = ((~chksum & 0xFF) + 1);
    D_PRINTF("pCmd->modifyflag|%d\n", pCmd->modifyflag);
    if((chksum == pCmd->chksum) && (pCmd->signature == 0xA5))
    {
        if(pCmd->modifyflag)
        {
            if(pCmd->flag.firmwarename)
            {
                memcpy((uint8_t*)gDeviceproperty->productInfo.manufacturerName.manufacturerName, pCmd->firmwarename, sizeof(pCmd->firmwarename));
            }
            if(pCmd->flag.modelname)
            {
                memcpy((uint8_t*)gDeviceproperty->productInfo.controlModelNumber.controlModelNumber, pCmd->modelname, sizeof(pCmd->modelname));
            }
            if(pCmd->flag.serialnumber)
            {
                memcpy((uint8_t*)gDeviceproperty->productInfo.serialNumber.serialNumber, pCmd->serialnumber, sizeof(pCmd->serialnumber));
            }
            if(pCmd->flag.pcieDID)
            {
                did = 0;
                for(i = 0; i < sizeof(uint16_t); i++)
                {
                    did |= (uint16_t)(pCmd->pcieDID[i]<< i * 8);
                }
                gDeviceproperty->productInfo.massStoragePcieDeviceID.pcieDeviceID = did;
            }
            if(pCmd->flag.pcieVID)
            {
                vid = 0;
                for(i = 0; i < sizeof(uint16_t); i++)
                {
                    vid |= (uint16_t)(pCmd->pcieVID[i]<< i * 8);
                }
                gDeviceproperty->productInfo.massStoragePcieVendorID.pcieVendorID = vid;
            }
            if(pCmd->flag.pciesubsystemID)
            {
                sdid = 0;
                for(i = 0; i < sizeof(uint16_t); i++)
                {
                    sdid |= (uint16_t)(pCmd->pciesubsystemID[i]<< i * 8);
                }
                gDeviceproperty->productInfo.massStoragePcieSubsystemID.pcieSubsystemID = sdid;
            }
            if(pCmd->flag.pciesubsystemVID)
            {
                svid = 0;
                for(i = 0; i < sizeof(uint16_t); i++)
                {
                    svid |= (uint16_t)(pCmd->pciesubsystemVID[i]<< i * 8);
                }
                gDeviceproperty->productInfo.massStoragePcieSubsystemVendorID.pcieSubsystemVendorID = svid;
            }
            if(pCmd->flag.eui64)
            {
                for(i = 0;i < sizeof(uint64_t); i++)
                {
                    gDeviceproperty->productInfo.eui64.eui_64[i] = pCmd->eui64[i];
                }
            }
            if(pCmd->flag.totalNVMeCapacity)
            {
                for(i = 0;i < sizeof(uint64_t); i++)
                {
                    gDeviceproperty->capacityInfo.totalNVMCapacity |= (uint64_t)(pCmd->totalNVMeCapacity[i])<< (i * 8);
                }
            }
            if(pCmd->flag.thfbLBBlk)
            {
                for(i = 0; i < sizeof(uint16_t); i++)
                {
                    maxdefectfirst |= (uint16_t)(pCmd->thfbLBBlk[i]<< i * 8);
                }
                gDeviceproperty->nandReliabiltyInfo.maxDefectNumberAtFirst = maxdefectfirst;
            }
            if(pCmd->flag.thLBBlk)
            {
                for(i = 0; i < sizeof(uint16_t); i++)
                {
                    maxdefect |= (uint16_t)(pCmd->thLBBlk[i]<< i * 8);
                }
                gDeviceproperty->nandReliabiltyInfo.maxDefectNumber = maxdefect;

            }
            if(pCmd->flag.limitWEcnt)
            {
                for(i = 0; i < sizeof(uint32_t); i++)
                {
                    wetlccnt |= (uint32_t)(pCmd->limitWEcnt[i]<< i * 8);
                }
                gDeviceproperty->nandReliabiltyInfo.maxCount = wetlccnt;

            }
            if(pCmd->flag.hostIFspeed)
            {
                gDeviceproperty->functionalityOption.hostIFSpeed = pCmd->hostIFspeed;
            }
            if(pCmd->flag.numofPCIeLane)
            {
                gDeviceproperty->functionalityOption.pcieLanesNum = pCmd->numofPCIeLane;
            }
            if(pCmd->flag.boardVariation)
            {
                gDeviceproperty->productInfo.boardVariation = pCmd->boardVariation;
            }
            if(pCmd->flag.PCBSN)
            {
                memcpy((uint8_t*)gDeviceproperty->productInfo.pcbSN.pcbSerialNumber, pCmd->PCBSN, sizeof(pCmd->PCBSN));
            }
        }
        if(status == cMFCmd_Sucess)
        {
            devProp_Write(deviceId, dpbuffer, size, pSfDevices);
        }
    }
    else status = cMFCmd_InvalidCommand;


    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x08;

    return respBuffer;
}

static uint8_t* MfCmdReadProductInformation(uint8_t *buffer, uint32_t length)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t i;
    MfCmdSts_t status  = cMFCmd_Sucess;
    uint32_t bitnumber;
    uint32_t datalength;
    tMF_CMD_Hdr *pCmd  = (tMF_CMD_Hdr*)buffer;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    gDeviceproperty    = (DeviceProperty_t*) (HW_DDR_R8DP_ADDR);
    devProp_Read(deviceId, (uint32_t)gDeviceproperty, sizeof(DeviceProperty_t), pSfDevices);

    if ((pCmd->subCmd > 31) || (pCmd->length != 8))
    {
        if (pCmd->length != 8) status = cMFCmd_CommandParamSizeIllegal;
        else status = cMFCmd_InvalidCommand;

        pResp->status    = status;
        pResp->subStatus = 0;
        pResp->length    = 0x08;
        return respBuffer;
    }

    bitnumber = pCmd->subCmd;
    switch (bitnumber)
    {
        case cFirmwareName:
            MEM_COPY((void*)&respBuffer[MST_RESP_OFFSET], (void*)gDeviceproperty->productInfo.manufacturerName.manufacturerName, sizeof(ManufacturerName_t));
            pResp->length = 0x08 + sizeof(ManufacturerName_t);
            break;
        case cModelNumber:
            // MEM_COPY((void*)&respBuffer[MST_RESP_OFFSET], (void*)gDeviceproperty->productInfo.controlModelNumber.controlModelNumber, sizeof(ControlModelNumber_t));
            Mrvl_MemCopy((void*)&respBuffer[MST_RESP_OFFSET], (void*)gDeviceproperty->productInfo.controlModelNumber.controlModelNumber, sizeof(ControlModelNumber_t));
            pResp->length = 0x08 + sizeof(ControlModelNumber_t);
            break;
        case cSerialNumber:
            // MEM_COPY((void*)&respBuffer[MST_RESP_OFFSET], (void*)gDeviceproperty->productInfo.serialNumber.serialNumber, sizeof(gDeviceproperty->productInfo.serialNumber.serialNumber));
            Mrvl_MemCopy((void*)&respBuffer[MST_RESP_OFFSET], (void*)gDeviceproperty->productInfo.serialNumber.serialNumber, sizeof(gDeviceproperty->productInfo.serialNumber.serialNumber));
            pResp->length = 0x08 + sizeof(gDeviceproperty->productInfo.serialNumber.serialNumber);
            break;
        case cPCIeDeviceID:
            for(i = 0; i < sizeof(gDeviceproperty->productInfo.massStoragePcieDeviceID.pcieDeviceID); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = gDeviceproperty->productInfo.massStoragePcieDeviceID.pcieDeviceID >> (i * 8);
            }
            pResp->length = 0x08 + sizeof(uint16_t);
            break;
        case cPCIeVendorID:
            for(i = 0; i < sizeof(gDeviceproperty->productInfo.massStoragePcieVendorID.pcieVendorID); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = gDeviceproperty->productInfo.massStoragePcieVendorID.pcieVendorID >> (i * 8);
            }
            pResp->length = 0x08 + sizeof(uint16_t);
            break;
        case cPCIeSubsystemID:
            for(i = 0; i < sizeof(gDeviceproperty->productInfo.massStoragePcieSubsystemID.pcieSubsystemID); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = gDeviceproperty->productInfo.massStoragePcieSubsystemID.pcieSubsystemID >> (i * 8);
            }
            pResp->length = 0x08 + sizeof(uint16_t);
            break;
        case cPCIeSubsystemVecdorID:
            for(i = 0; i < sizeof(gDeviceproperty->productInfo.massStoragePcieSubsystemVendorID.pcieSubsystemVendorID); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = gDeviceproperty->productInfo.massStoragePcieSubsystemVendorID.pcieSubsystemVendorID >> (i * 8);
            }
            pResp->length = 0x08 + sizeof(uint16_t);
            break;
        case cEUI64:
            for(i = 0;i < sizeof(uint64_t); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = gDeviceproperty->productInfo.eui64.eui_64[i];
            }
            pResp->length = 0x08 + sizeof(uint64_t);
            break;
        case cTotalNVMeCapacity:
            for(i = 0;i < sizeof(uint64_t); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = (gDeviceproperty->capacityInfo.totalNVMCapacity >> (i * 8)) % 256;
            }
            break;
            pResp->length = 0x08 + sizeof(uint64_t);
            break;
        case cThfbLBBlk:
            for(i = 0; i < sizeof(uint16_t); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = (gDeviceproperty->nandReliabiltyInfo.maxDefectNumberAtFirst >> (i * 8)) % 256;
            }
            pResp->length = 0x08 + sizeof(uint16_t);
            break;
        case cThLBBlk:
            for(i = 0; i < sizeof(uint16_t); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = (gDeviceproperty->nandReliabiltyInfo.maxDefectNumber >> (i * 8)) % 256;
            }
            pResp->length = 0x08 + sizeof(uint16_t);
            break;
        case cLimitWETLCCnt:
            for(i = 0; i < sizeof(uint32_t); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = (gDeviceproperty->nandReliabiltyInfo.maxCount >> (i * 8) % 256); // 10000
            }
            pResp->length = 0x08 + sizeof(uint32_t);
            break;
        case cHostIFSpeed:
            respBuffer[MST_RESP_OFFSET] = gDeviceproperty->functionalityOption.hostIFSpeed; // 0x05
            pResp->length = 0x08 + sizeof(uint8_t);
            break;
        case cNumPCIeLane:
            respBuffer[MST_RESP_OFFSET] = gDeviceproperty->functionalityOption.pcieLanesNum; // 0x04
            pResp->length = 0x08 + sizeof(uint8_t);
            break;
        case cBoardVariation:
            respBuffer[MST_RESP_OFFSET] = gDeviceproperty->productInfo.boardVariation; // 0xff
            pResp->length = 0x08 + sizeof(uint8_t);
            break;
        case cPCBSN:
            // MEM_COPY((void*)&respBuffer[MST_RESP_OFFSET], (void*)gDeviceproperty->productInfo.pcbSN.pcbSerialNumber, sizeof(PCBSerialNumber_t));
            Mrvl_MemCopy((void*)&respBuffer[MST_RESP_OFFSET], (void*)gDeviceproperty->productInfo.pcbSN.pcbSerialNumber, sizeof(PCBSerialNumber_t));
            pResp->length = 0x08 + sizeof(PCBSerialNumber_t);
            break;
        default:
            status = cMFCmd_CanNotExecuteCommand;
            break;
    }

    pResp->status    = status;
    pResp->subStatus = 0;

    return respBuffer;
}

static uint8_t* MfCmdReadNandChipID(uint8_t *buffer, uint32_t length)
{
    uint32_t channel, ce, lun,idx;
    uint8_t* chipIdbuffer;
    uint16_t chipid_resp_offest;
    ManualIoAddress_t nandAddr = {0};
    MfCmdSts_t status  = cMFCmd_Sucess;
    Error_t error = cEcNoError;
    tMF_RES_Hdr *pResp1 = (tMF_RES_Hdr *)respBuffer;
    tMF_RES_NAND_CHIP_ID *pResp2 = (tMF_RES_NAND_CHIP_ID *)&respBuffer[MST_RESP_OFFSET];
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    chipIdbuffer = (uint8_t *)DDR_AllocBuffer("Chip Id Buffer", CHIP_ID_LOG_SIZE, 8);
    MEM_CLR(chipIdbuffer, ALIGN_CEIL(CHIP_ID_LOG_SIZE,8));
    MEM_CLR(pResp1, ALIGN_CEIL(MST_RESP_BUFFER_SIZE,8));

    if ((buffer[1] != 0) || (buffer[2] != 0x8) || (buffer[6] != 0)) //inspect DiagnosBmp and other input is valid
    {
        pResp1->status = cMFCmd_InvalidCommand;
    }
    #if (FT0_SUPPORT_SCAN_CHIPID == TRUE)
    else
    {
        chipid_resp_offest = 0;
        for (channel = 0; channel < gNfInfo.numCh; channel++)
        {
            for (ce = 0; ce < gNfInfo.numCe; ce++)
            {
                for (lun = 0; lun < gNfInfo.numLun; lun++)
                {
                    MEM_CLR(chipIdbuffer, CHIP_ID_LOG_SIZE);
                    nandAddr.channel= channel;
                    nandAddr.ce= ce;
                    nandAddr.lun= lun;
                    D_PRINTF("Channel | %d , Ce | %d , Lun | %d\n",nandAddr.channel,nandAddr.ce,nandAddr.lun);

                    if(Pkg_UROM_Read_ChipID(&nandAddr,chipIdbuffer)!=cEcNoError)
                        status = cMFCmd_NandChipIdReadError;

                    chipid_resp_offest = (channel * DEVICE_MAX_SUPPORT_CE * DEVICE_MAX_SUPPORT_LUN + ce * DEVICE_MAX_SUPPORT_LUN + lun) * NAND_CHIP_ID;


                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO1_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO2_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO3_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO4_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO5_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO6_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO7_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO8_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO9_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO10_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO11_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO12_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO13_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+WAF_NO1_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+WAF_NO2_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+XADD_MAP1_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+XADD_MAP2_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+YADD_MAP1_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+YADD_MAP2_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PARAM_VER1_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PARAM_VER2_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PARAM_VER3_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PARAM_VER4_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER1_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER2_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER3_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER4_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER5_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER6_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER7_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER8_OFFEST);
                    pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER9_OFFEST);
                }

            }

        }
    }
    #endif
    pResp1->status    = status;
    pResp1->subStatus = 0;
    pResp1->length    = 0x2008;

    return respBuffer;
}

static uint8_t* MfCmdDownloadFW(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    Error_t error = cEcNoError;
    uint8_t* pFwBuffer = NULL;
    uint32_t imageSize;
    DfwActFlag_t  fwActFlag;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);

    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);

    pFwBuffer = (uint8_t*)buffer + sizeof(tMF_CMD_Hdr);
    // pFwBuffer = (uint8_t*)HW_DDR_R8DWFW_ADDR + sizeof(tMF_CMD_Hdr);
    imageSize = length - sizeof(tMF_CMD_Hdr);

    fwActFlag.b.slot        = DFW_NVME_SLOT1;
    fwActFlag.b.nandProgram = DISABLE;
    fwActFlag.b.forceUpdate = ENABLE;
    fwActFlag.b.download    = ENABLE;
    fwActFlag.b.bootNewFw   = ENABLE;
    fwActFlag.b.fwSignCheck = DISABLE;
    fwActFlag.b.allUpdate   = ENABLE;

    #if (_GENERATION_ != GENERATION_VAIL_E1L)
    if(pFwCfg->ddrInfo.status != DRAM_INIT_INDICATOR_GOOD)
    {
        status = cMFCmd_FwUpdtErr;
        // D_PRINTF("[HMOD] Dram Init Fail|%X o_O\n", error);
        error  = cEcHalDramInitFail;
        // return;
    }
    #endif

    /// Receiving firmware by Uart.
    if (error == cEcNoError)
    {
        error = FirmwareImage_Download(pFwBuffer, imageSize, &fwActFlag, NULL);
    }

    if (error != cEcNoError)
    {
        // D_PRINTF("[HMOD] Fail|%X o_O\n", error);
        status = cMFCmd_FwUpdtErr;
    }

    // cMFCmd_FwSignatureChkErr
    // cMFCmd_FwUpdtErr
    // cMFCmd_FwDecryptionErr
    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x10;
    return respBuffer;
}

static uint8_t* MfCmdClearPartitionBlock(uint8_t *buffer, uint32_t length)
{
    uint32_t ii;
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;

    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x10;

    return respBuffer;
}

static uint8_t* MfCmdMst2FactoryRom(uint8_t *buffer, uint32_t length)
{
    uint32_t ii, address, retryCount, numOfSectors;
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Error_t error = cEcNoError;

    // 1. clear spi
    retryCount = 3;
    error = HalSflash_EraseChip(deviceId, retryCount, pSfDevices, CHIP_ERASE_TIMEOUT_US);

    if (error != cEcNoError)
    {
        status = cMFCmd_CanNotExecuteCommand;
        Debug_Log(cLogMonitor, cLogInfo, ("CmdEraseAllSflash failed (%X)\n", error));
    }

    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x08;

    return respBuffer;
}

static uint8_t* MfCmdVersionInformation(uint8_t *buffer, uint32_t length)
{
    uint32_t ii;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    uint8_t *pVersion  = (uint8_t*)&respBuffer[MST_RESP_OFFSET];
    FirmwareInformation_t *pFwInfo;

    pFwInfo = FirmwareInformation_GetFirmwareInfoPtr();
    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);

    // External version number // 8 bytes
    MEM_COPY((void*)pVersion, (void*)pFwInfo->firmwareRevision, 8);
    pVersion += 8;
    // SVN revision
    // MEM_COPY((void*)pVersion, (void*)pFwInfo->svnRevision, 10);
    // pVersion += 10;

    pResp->status    = cMFCmd_Sucess;
    pResp->subStatus = 0;
    pResp->length    = (uint32_t)(pVersion - respBuffer);

    return respBuffer;
}

static uint8_t* MfCmdWriteScreeningParameter(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status  = cMFCmd_CanNotExecuteCommand;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    tMF_CMD_Hdr *pCmd = (tMF_CMD_Hdr*)buffer;
    uint8_t *pSpbuffer = (uint8_t*)buffer + sizeof(tMF_CMD_Hdr);

    if(pCmd->subCmd == 0)
    {
        if(SP_erase() == cEcNoError)
        {
            status = SP_Write(pSpbuffer);
        }
    }
    else
        status = cMFCmd_InvalidCommand;

    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x8;
    return respBuffer;
}

static uint8_t* MfCmdReadMNTData(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_CMD_Hdr *pCmd = (tMF_CMD_Hdr*)buffer;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);


    if(pCmd->subCmd == 0)
    {
        MEM_COPY((void*)&respBuffer[MST_RESP_OFFSET], (void*)gLog_Format, sizeof(Log_Format_t));
    }
    else
    {
        status = cMFCmd_InvalidCommand;
        pResp->status    = status;
        pResp->subStatus = 0;
        pResp->length    = 0x08;
    }
    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x6008;
    return respBuffer;
}

static uint8_t* MfCmdEraseScreeningParameterLog(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status = cMFCmd_CanNotExecuteCommand;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    tMF_CMD_Hdr *pCmd = (tMF_CMD_Hdr*)buffer;

    if((pCmd->subCmd) & (BIT(0))||(pCmd->subCmd) & (BIT(1)))
    {
        if((pCmd->subCmd) & (BIT(0)))
        {
            if(SP_erase() == cEcNoError)
                status    = cMFCmd_Sucess;
            else
                status    = cMFCmd_SflashErFail;
        }
        if((pCmd->subCmd) & (BIT(1)))
        {
            if(LF_erase() == cEcNoError)
                status    = cMFCmd_Sucess;
            else
                status    = cMFCmd_SflashErFail;
        }
    }
    else
        status = cMFCmd_InvalidCommand;


    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    pResp->status = status;
    pResp->subStatus = 0;
    pResp->length    = 0x8;
    return respBuffer;
}


static void MFG_JobWait(uint32_t jobCnt,tMF_RES_Hdr *resp1,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3)
{
    uint32_t timeout = 0;

    while ((gFioJobInfo->jobIssueCnt != gFioJobInfo->jobDoneCnt) || (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT]))
    {
        if (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT] > 0)
        {
            Media_ProcessJob();
        }

        Fcl_HandleIoCmdCompletion();

        if (gFioJobInfo->jobCnt[FIO_JOB_POOL_DONE])
        {
            MFG_ProcJobComplete(resp1,resp2,resp3);
        }

        if (gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE] >= jobCnt)
        {
            break;
        }
    }
}


static void MFG_ProcJobComplete(tMF_RES_Hdr *resp1,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3)
{
    FioJob_t   *pJob;
    Paa_t paaDone;
    MsgReqCq_t Msg ;
    pJob = Fio_PopJob(FIO_JOB_POOL_DONE);
    if ((pJob->reqHdr.status & FIO_ERR_HANDLE_MASK) && ((pJob->reqHdr.op == cReqMediaEraseSlc)||(pJob->reqHdr.op == cReqMediaWriteSlc)||(pJob->reqHdr.op == cReqMediaReadSlc)))
    {
        paaDone.all = gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)].all;
        resp1->status = cMFCmd_NandBadWiring;
        RECORD_BAD_CHIP_BMP(paaDone.b.ch,paaDone.b.ce,paaDone.b.lun);
        resp2->diagnosBmp |= BIT(NAND_DIAGNOSE_WIRINGINSPECT);

        if (pJob->reqHdr.op == cReqMediaEraseSlc)
        {
            resp2->WiringFailEntry[gWiringFailIdx].ErrType = WIRINGINSPECT_ERASE_FAIL;
            gEraseFailBmp[paaDone.b.ch][paaDone.b.ce][paaDone.b.lun][paaDone.b.plane] = 1;
        }
        else if (pJob->reqHdr.op == cReqMediaWriteSlc)
        {
            resp2->WiringFailEntry[gWiringFailIdx].ErrType = WIRINGINSPECT_PROGRAM_FAIL;
        }
        else if (pJob->reqHdr.op == cReqMediaReadSlc)
        {
            resp2->WiringFailEntry[gWiringFailIdx].ErrType = WIRINGINSPECT_READ_FAIL;
        }
        resp2->WiringFailEntry[gWiringFailIdx].Channel      = paaDone.b.ch;
        resp2->WiringFailEntry[gWiringFailIdx].Ce           = paaDone.b.ce;
        resp2->WiringFailEntry[gWiringFailIdx].Lun          = paaDone.b.lun;
        resp2->WiringFailEntry[gWiringFailIdx].Block        = paaDone.b.plane;
        gWiringFailIdx++;
    }
    else if ((pJob->reqHdr.status & FIO_ERR_HANDLE_MASK) && (pJob->reqHdr.op ==cReqMediaErase) && (gIBBTableOffest < IBB_ENTRY_LOG_SIZE)) //IBB
    {
        MEM_COPY((uint8_t*)(&(Msg.error)), (uint8_t*)(&(pJob->error)) , sizeof(Error_t));
        // paaDone.all = gFioPaaBuf[MFG_GET_BUF_IDX(pJob->reqHdr.rid)].all;
        paaDone.b.ch = DIE_TO_CH(pJob->reqHdr.die);
        paaDone.b.ce = DIE_TO_CE(pJob->reqHdr.die);
        paaDone.b.lun = DIE_TO_LN(pJob->reqHdr.die);
        paaDone.b.block = pJob->sq.paaL.ru;
        resp2->diagnosBmp |= BIT(NAND_DIAGNOSE_IBBSCAN);
        for (uint8_t i = 0;i < gNfInfo.numPlane;i++)
        {
            if ((Msg.error & BIT(i)))
            {
                // D_PRINTF("[  E  ] ch = %x , ce = %x , lun = %x, plane = %x , block = %x  \n",paaDone.b.ch,paaDone.b.ce,paaDone.b.lun,i,paaDone.b.block);
                RECORD_IBB_ENTRY(paaDone.b.ch, paaDone.b.ce, paaDone.b.lun, i, paaDone.b.block, IBB_ERASE_FAIL);
                resp2->IBBperPl[MFG_IBB_DIE_MAPPING(paaDone.b.lun, paaDone.b.ce, paaDone.b.ch)][i]++;
                MFG_CLR_PU_RU_PL_BMP(LEH_TO_DIE(paaDone.b.lun, paaDone.b.ce, paaDone.b.ch), paaDone.b.block,i);
            }
        }
    }
    Fio_PushJob(FIO_JOB_POOL_FREE, pJob);
}
static void MFG_ScanDefect(tMF_RES_Hdr *resp1,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3)
{
    uint32_t block, page, paaIdx, buffPg;
    uint8_t die,ch, ce, lun, plane, frag, issueCnt;
    FioJob_t *pJob = NULL;
    MAFPba4B_t paaAddr;
    gScanBuffer = (uint8_t *)DDR_AllocBuffer("ScanDefect ReadBuffer", sizeof(uint16_t) * MBYTE, 8);
    uint16_t* BlkRepeatBuff = (uint16_t*)DDR_AllocBuffer("BlkRepeatBuff",gNfInfo.numDie * gNfInfo.numPlane * sizeof(uint16_t), 8);
    MEM_CLR(gScanBuffer ,ALIGN_CEIL(sizeof(uint16_t) * MBYTE, 8));
    MEM_CLR(BlkRepeatBuff ,ALIGN_CEIL(gNfInfo.numDie * gNfInfo.numPlane * sizeof(uint16_t), 8));

    for (block = 0; block < gNfInfo.numBlockLogical; block++)
    {
        for (page = 0; page < gNfInfo.numPage; page += (gNfInfo.numPage - 1))
        {
            for (plane = 0; plane < gNfInfo.numPlane; plane++)
            {
                for (lun = 0; lun < gNfInfo.numLun; lun++)
                {
                    for (ce = 0; ce < gNfInfo.numCe; ce++)
                    {
                        for (ch = 0; ch < gNfInfo.numCh; ch++)
                        {
                            if (MFG_CHK_PU_RU_PL_VALID(LEH_TO_DIE(lun, ce, ch),block,plane) && ( *(BlkRepeatBuff+(LEH_TO_DIE(lun, ce, ch)*gNfInfo.numPlane + plane)) != block))
                            {
                                pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
                                FIO_JobInit(pJob);
                                pJob->reqHdr.rid = (ch * gNfInfo.numCe * gNfInfo.numLun) + (ce * gNfInfo.numLun) + lun;
                                paaIdx = FIO_GET_BUF_IDX(pJob->reqHdr.rid);

                                paaAddr.b.wl           = page / gNfInfo.bitsPerCell;
                                paaAddr.b.plane        = plane;
                                paaAddr.b.block        = block;
                                paaAddr.b.ch           = ch;
                                paaAddr.b.clst         = 0;
                                paaAddr.b.pageType     = page % gNfInfo.bitsPerCell;
                                paaAddr.b.ce           = ce;
                                paaAddr.b.lun          = lun;
                                pJob->sq.paaAddr     = paaAddr.all32;
                                pJob->reqHdr.op = cReqMediaScanDefect;
                                pJob->reqHdr.cpuId = (_CLUSTER_ * 4 + _CORE_);
                                pJob->reqHdr.die = LEH_TO_DIE(lun, ce, ch);
                                pJob->reqHdr.auFmt = cMediaAuFmtLong;
                                pJob->reqHdr.readFlowCtrl = cXferFwll;
                                pJob->sq.paaCnt = 4;
                                issueCnt = (lun * gNfInfo.numCe * gNfInfo.numCh) + (ce * gNfInfo.numCh) + ch;
                                // pJob->sq.paaAddr = (uint32_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)];
                                pJob->sq.bufAddr = (((uint32_t)gScanBuffer) + (issueCnt * gNfInfo.sizeFullPage)) >> SSD_ADDR_SHIFT;
                                //D_PRINTF("ce = %d , ch = %d,issueCnt = %d , bufAddr = %x\n",ce,ch,(((uint32_t)gScanBuffer) + (issueCnt * gNfInfo.sizeFullPage)));
                                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
                                Media_ProcessJob();
                            }

                        }
                    }
                }

                MFG_JobWait(FIO_MAX_JOB_NUM, resp1,resp2,resp3);

                /////////////////Record IBB/////////////////////////
                for (lun = 0; lun < gNfInfo.numLun; lun++)
                {
                    for (ce = 0; ce < gNfInfo.numCe; ce++)
                    {
                        for (ch = 0; ch < gNfInfo.numCh; ch++)
                        {
                            if(MFG_CHK_PU_RU_PL_VALID(LEH_TO_DIE(lun, ce, ch),block,plane))
                            {
                                buffPg = ((lun * gNfInfo.numCe * gNfInfo.numCh) + (ce * gNfInfo.numCh) + ch)*gNfInfo.sizeFullPage;
                                if ((*(BlkRepeatBuff+(LEH_TO_DIE(lun, ce, ch)*gNfInfo.numPlane + plane)) != block) && ((gScanBuffer[buffPg] != 0XFF) || (gScanBuffer[buffPg + gNfInfo.sizePage] != 0XFF)))
                                {
                                    *(BlkRepeatBuff+(LEH_TO_DIE(lun, ce, ch)*gNfInfo.numPlane + plane)) = block;
                                    resp2->IBBperPl[MFG_IBB_DIE_MAPPING(lun, ce, ch)][plane]++;
                                    if((gIBBTableOffest < IBB_ENTRY_LOG_SIZE))
                                    {
                                        resp3->IBBEntry[gIBBTableOffest].Ch_Ce_lun   = ch << 4 | ce << 2 | lun;
                                        resp3->IBBEntry[gIBBTableOffest].Plane_Block = block << 2 | plane;
                                        resp3->IBBEntry[gIBBTableOffest].ErrType     = IBB_READ_DATA_NOT_FF;
                                        gIBBTableOffest++;
                                    }
                                    MFG_CLR_PU_RU_PL_BMP(LEH_TO_DIE(lun, ce, ch),block,plane);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    MFG_JobWait(FIO_MAX_JOB_NUM, resp1,resp2,resp3);
}
static void Bad_Block_Check(FclTestCmd_t* pFclTestCmd,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3)
{
    DsmNotiEntry_t* pError;
    uint32_t ch, ce, lun, status,temp = 0;
    uint32_t Rstcmd = 0xFF, block,plane = 0;
    uint32_t rowaddress = 0x00;
    uint16_t coladdress = 0x00;

    Media_Reset(pFclTestCmd);
    for (lun = 0; lun < gNfInfo.numLun;lun++)
    {
        for (ce = 0;ce < gNfInfo.numCe;ce++)
        {
            for (ch = 0;ch < gNfInfo.numCh;ch++)
            {
                pFclTestCmd->field.channel = ch;
                pFclTestCmd->field.ce = ce;
                pFclTestCmd->field.lun = lun;
                pFclTestCmd->field.block = 0;
                pFclTestCmd->field.plane = plane;
                HalCpu_DelayUsec(1);
                BadBlock_Check_Pre(pFclTestCmd);

                BadBlock_Check_loop(pFclTestCmd,resp2,resp3);
            }
        }
    }
    Media_Reset(pFclTestCmd);
    for (ch = 0; ch < gNfInfo.numCh; ch++)
    {
        for (ce = 0; ce < gNfInfo.numCe; ce++)
        {
            for (lun = 0; lun < gNfInfo.numLun; lun++)
            {
                for (plane = 0; plane < gNfInfo.numPlane; plane++)
                {
                    for (block = 0; block < gNfInfo.numBlockLogical; block++)
                    {

                        if (!(MFG_CHK_PU_RU_PL_VALID(LEH_TO_DIE(lun, ce, ch), block, plane)))
                        {
                            temp++;
                        }
                    }
                    D_PRINTF("ch|%d , ce|%d , lun|%d , plane|%d  FBB = %d\n",ch,ce,lun,plane,temp);
                    temp = 0;

                }
            }
        }
    }
}
static void BadBlock_Check_Pre(FclTestCmd_t* pFclTestCmd)
{
    FclCmd_t* pFclCmd = NULL;
    uint32_t coreId = HalCpu_GetCoreId();
    DsmTrackCompletionEntry_t* pCompletion = NULL;
    uint32_t sqPendingDwCnt = 0;
    pFclCmd = Fcl_GetFclCmd();

    pFclCmd->pCmpHandler = NULL;
    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;
    pFclCmd->attributes.bits.nandCmdMode = 0;
    pFclCmd->pMediaCtx->planeCount = 1;

    pFclCmd->pMediaCtx->ioOpCode = cErase;
    pFclCmd->pMediaCtx->auCount = 0;
    pFclCmd->pMediaCtx->debugPrintDisable = 1;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)pFclTestCmd->field.channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce = (uint8_t)pFclTestCmd->field.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun = (uint8_t)pFclTestCmd->field.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.block = pFclTestCmd->field.block;
    pFclCmd->pMediaCtx->u.l2p.fields.page   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.plane  = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset = 0;
    pFclCmd->pMediaCtx->pBuffer = 0;
    pFclCmd->pMediaCtx->status = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtLong;

    pFclCmd->nandOp = cBadBlock_Check_Pre;
    sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();
    Fcl_ReleaseFclCmd(pFclCmd);
}

static void BadBlock_Check_loop(FclTestCmd_t* pFclTestCmd,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3)
{
    uint32_t ch, ce, lun, plane, block,status;


    uint32_t coreId = HalCpu_GetCoreId();
    uint32_t sqPendingDwCnt = 0;
    uint32_t auCnt;
    bool bSinglePlane;
    sqPendingDwCnt = 0;
    for (block = 0; block < gNfInfo.numBlockLogical;block++)
    {
        FclCmd_t* pFclCmd = NULL;
        pFclCmd = Fcl_GetFclCmd();

        pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;
        pFclCmd->attributes.bits.nandCmdMode = 0;
        pFclCmd->pMediaCtx->ioOpCode = cErase;
        pFclCmd->pMediaCtx->auCount = 0;
        pFclCmd->pMediaCtx->debugPrintDisable = 1;
        pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)pFclTestCmd->field.channel;
        pFclCmd->pMediaCtx->u.l2p.fields.ce = (uint8_t)pFclTestCmd->field.ce;
        pFclCmd->pMediaCtx->u.l2p.fields.lun = (uint8_t)pFclTestCmd->field.lun;
        pFclCmd->pMediaCtx->u.l2p.fields.plane = pFclTestCmd->field.plane;
        pFclCmd->pMediaCtx->u.l2p.fields.offset = 0;
        pFclCmd->pMediaCtx->pBuffer = 0;
        pFclCmd->pMediaCtx->status = cIoStatePass;
        pFclCmd->pMediaCtx->flowCtrl = cXferFwll;
        pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtNormal;
        pFclCmd->nandOp = cBadBlock_Check;

        sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
        HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
        pFclCmd = Fcl_WaitCompletion();
        status = pFclCmd->hwErrorContent->field.dw2to5.nfidSttMsg.nandSttFail.NAND_STT;

        if (status != 0)
        {
           D_PRINTF("CH : %d CE : %d LUN : %d BLK : %d Status : %2x \n ", pFclTestCmd->field.channel,  pFclTestCmd->field.ce,  pFclTestCmd->field.lun,  block, status);

           for (uint8_t pln = 0; pln < gNfInfo.numPlane; pln++)
           {
                if (GET_BIT(status, pln + READ_STATUS_71h_PLANE_BASE))
                {
                    resp2->IBBperPl[MFG_IBB_DIE_MAPPING(pFclTestCmd->field.lun, pFclTestCmd->field.ce, pFclTestCmd->field.channel)][pln]++;
                    if ((gIBBTableOffest < IBB_ENTRY_LOG_SIZE))
                    {
                        RECORD_IBB_ENTRY(pFclTestCmd->field.channel,pFclTestCmd->field.ce,pFclTestCmd->field.lun,pln,block,IBB_READ_DATA_NOT_FF);
                    }
                    MFG_CLR_PU_RU_PL_BMP(LEH_TO_DIE(pFclTestCmd->field.lun, pFclTestCmd->field.ce, pFclTestCmd->field.channel),block,pln);
                }
           }
           pFclCmd->hwErrorContent->field.dw2to5.nfidSttMsg.nandSttFail.NAND_STT = 0;
        }
       Fcl_ReleaseFclCmd(pFclCmd);
    }
}

static void Media_Reset(FclTestCmd_t* pFclTestCmd)
{
    FclCmd_t* pFclCmd = NULL;
    uint32_t coreId = HalCpu_GetCoreId();
    uint32_t sqPendingDwCnt = 0;

    //D_PRINTF("block %d\n", pFclTestCmd->field.block);

    pFclCmd = Fcl_GetFclCmd();
    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;
    pFclCmd->attributes.bits.nandCmdMode = 0;
    pFclCmd->pMediaCtx->planeCount = 1;
    pFclCmd->pMediaCtx->ioOpCode = cErase;
    pFclCmd->pMediaCtx->auCount = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = pFclTestCmd->field.channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce = pFclTestCmd->field.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun = pFclTestCmd->field.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane = pFclTestCmd->field.plane;
    pFclCmd->pMediaCtx->u.l2p.fields.offset = 0;
    pFclCmd->pMediaCtx->pBuffer = 0;
    pFclCmd->pMediaCtx->status = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtNormal;
    pFclCmd->pMediaCtx->u.l2p.fields.block = pFclTestCmd->field.block;

    pFclCmd->nandOp = cReset;
    sqPendingDwCnt += HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);

    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
    pFclCmd = Fcl_WaitCompletion();

    Fcl_ReleaseFclCmd(pFclCmd);
}

static DsmTrackCompletionEntry_t* ReadTrkComplQueueX(uint32_t delayTimeUsec)
{
    DsmTrackCompletionEntry_t *pCompletion;
    TimerTick_t lastTick;

    lastTick = HalTimer_ReadGlobalTimerTick();

    do
    {
        pCompletion = (DsmTrackCompletionEntry_t*)HalDsm_PopCqEntryUsePhaseBit(gFclDsmQueueMgr.cqPacks[0].pTrkCmplQueue, sizeof(DsmTrackCompletionEntry_t) / 4);
        if (pCompletion != NULL)
        {
            HalDsm_UpdateCqRdPtr(gFclDsmQueueMgr.cqPacks[0].pTrkCmplQueue, sizeof(DsmTrackCompletionEntry_t) / 4);
            return pCompletion;
        }

        if (HalTimer_GetElapsedTimeUsec(lastTick) >= delayTimeUsec)
        {
            break;
        }

    } while (TRUE);

    return NULL;
}