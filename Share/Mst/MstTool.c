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
* @file Manufacture.c
*
* The Loader Manufacture code.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "CharIo.h"
#include "MemIo.h"
#include "Uart.h"
#include "Debug.h"
#include "MstTool.h"
#include "Xmodem.h"
#include "HalUart.h"
#include "HalApb.h"
#include "MemorySection.h"
#include "MemAlloc.h"
#include "FwConfig.h"
#include "SharedVarsSoc.h"
#include "Aging.h"
#include "HalSflash.h"
#include "SysInfoCommon.h"
/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
#define MST_CMD_BUFFER_SIZE     4096     ///< maximum number of command buffer size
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
static void MST_ExecuteCmd(uint8_t* pBuffer, uint32_t length);
static void MST_MakeErrResp(uint8_t error);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
static uint8_t gMfcmdBuffer[MST_CMD_BUFFER_SIZE];     ///< Command string buffer
/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/
extern const tMF_CMD_TBL MfCmdList[];
extern const uint32_t cNumberOfMfCommands;
tSI_PAYLOAD_MPINFO* gMPInfoBuf;
uint16_t gFTStatusFail = NULL;
#if ((AGING_MST_UART_ENABLE == TRUE) && (CHK_FW_TYPE(FW_AGING)))
uint8_t* respBuffer;
#else
IDS_DATA_ZI uint8_t respBuffer[MST_RESP_BUFFER_SIZE];
#endif

#if((_LOADER_NAME_  == LOADER_SBL)&&(CHK_FW_TYPE(FW_MAF)))
uint8_t* SBL_DramBuffer;
#endif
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
//-----------------------------------------------------------------------------
/**
    @brief Start Manufacture program.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void MST_ServiceLoop(void)
{
    uint8_t*  pCmd;
    uint8_t** pBuffPtr;
    uint32_t error;
    uint32_t xferLength;
    uint32_t currentProgramCount = __current_pc();
    tMF_CMD_Hdr cmdHdr;
    uint8_t retry = 3;
    SfDeviceIndex_t            deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    Debug_Log(cLogMonitor, cLogAllLevels, ("\nNow PC |%X Welcome to Loader:\n", currentProgramCount));
    #if ((AGING_MST_UART_ENABLE == TRUE) && (CHK_FW_TYPE(FW_AGING)))
    respBuffer = (uint8_t*)DDR_AllocBuffer("RESPBUFFER", MBYTE, 8);
    MEM_CLR((void*)respBuffer, ALIGN_CEIL(MBYTE,8));
    #endif

    #if((_LOADER_NAME_  == LOADER_SBL)&&(CHK_FW_TYPE(FW_MAF)))
    SBL_DramBuffer = (uint8_t*)DDR_AllocBuffer("RESPBUFFER", MBYTE, 8);
    MEM_CLR((void*)SBL_DramBuffer,ALIGN_CEIL(MBYTE, 8));
    #endif

    gMPInfoBuf = (tSI_PAYLOAD_MPINFO*)DDR_AllocBuffer("MPInfo Buffer", SI_PAYLOAD_SIZE_MPINFO,  8);
    MEM_CLR((void*)gMPInfoBuf, ALIGN_CEIL(MBYTE, 8));
    #if(CHK_FW_TYPE(FW_AGING))
    {
        HalSflash_Aging_Read(deviceId, (uint8_t*)gMPInfoBuf, SFH_ADDR(MPINFO), SI_PAYLOAD_SIZE_MPINFO, pSfDevices);
    }
    #endif
    smAgUartSwitch    = AGING_UARTSWITCH_INIT;
    // Purge Rx FIFO
    HalUart_PurgeRxFiFo(400);
    while(TRUE)
    {
        while (smAgUartSwitch != AGING_UARTSWITCH_ENTRANCE_AGING) // has already entrance Aging
        {
            pCmd     = gMfcmdBuffer;
            pBuffPtr = &pCmd;
            /// 1. Blocked until get the command.
            error = XmodemCRC_Receive(pBuffPtr, MST_CMD_BUFFER_SIZE, &xferLength);

            Debug_Log(cLogMonitor, cLogAllLevels, ("result:0x%x length:0x%x\n", error, xferLength));

            Mrvl_MemCopy((void*)&cmdHdr, (void*)pCmd, sizeof(tMF_CMD_Hdr));
            if (cmdHdr.cmd == 0x30)
            {
                #if(CHK_FW_TYPE(FW_MAF))
                gMPInfoBuf->d.StationCode[0].FunctionBoard = (uint8_t)gFTStatusFail;
                #elif(CHK_FW_TYPE(FW_AGING))
                gMPInfoBuf->d.StationCode[0].FunctionFinal = gFTStatusFail;
                #endif
                if(HalSflash_EraseSector(deviceId, SFH_ADDR(MPINFO), SFH_MPINFO_COUNT, retry, pSfDevices) == cEcNoError)
                {
                    HalSflash_Program(deviceId, (uint8_t*)gMPInfoBuf, SFH_ADDR(MPINFO), SI_PAYLOAD_SIZE_MPINFO, pSfDevices);
                }
            }
            
            /// 2. Executes the command.
            if(error == cEcNoError)
            {
                MST_ExecuteCmd(pCmd, xferLength);
            }
        }
        // Debug_BufferOutCtrl(ENABLE);
        // HalIrqGic_RegisterHandler(cIrqUartRx, Monitor_UartRxIsr, ENABLE);
    }
}

static void MST_ExecuteCmd(uint8_t* pBuffer, uint32_t length)
{
    uint8_t i, CmdIndex;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    tMF_CMD_Hdr cmdHdr;
    uint8_t * bufferAdd;
    uint8_t retry = 3;

    // 1. Copy command Header from buffer
    Mrvl_MemCopy((void*)&cmdHdr, (void*)pBuffer, sizeof(tMF_CMD_Hdr));

    // 2. Get the command index.
    CmdIndex  = BYTE_MASK;
    for (i = 0; i < cNumberOfMfCommands; i++)
    {
        if (cmdHdr.cmd == MfCmdList[i].cmd)
        {
            CmdIndex = i;
            break;
        }
    }

    Debug_Log(cLogMonitor, cLogAllLevels, ("\nExecCmd[%d]:0x%x len:0x%x\n", CmdIndex, pBuffer, length));
    // 3. Excute the command.
    if (CmdIndex == BYTE_MASK)
    {
        MST_MakeErrResp(cMFCmd_InvalidCommand);
    }
    else if ((MfCmdList[CmdIndex].inlength != 0) && (cmdHdr.length != MfCmdList[CmdIndex].inlength))
    {
        Debug_Log(cLogMonitor, cLogAllLevels, ("\nExecCmd[%d]:0x%x len:0x%x exp:0x%x\n", CmdIndex, pBuffer, length, MfCmdList[CmdIndex].inlength));

        MST_MakeErrResp(cMFCmd_CommandParamSizeIllegal);
    }
    else
    {
        if(smAgUartSwitch==AGING_UARTSWITCH_ENTRANCE_AGING)
            return;
        smAgUartSwitch =AGING_UARTSWITCH_RECEIVE_UART_CMD;
        bufferAdd = MfCmdList[CmdIndex].pFunc(pBuffer, cmdHdr.length);
    }
    
    gFTStatusFail |= pResp->status;


    // 3. Purge Rx FIFO
    // HalUart_PurgeRxFiFo(400);
    // 4. Send response.
    XmodemCRC_Send(bufferAdd, pResp->length);
}

static void MST_MakeErrResp(uint8_t error)
{
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;

    // make response error packet
    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    pResp->status    = error;
    pResp->subStatus = 0;
    pResp->length    = 0x12;
}
