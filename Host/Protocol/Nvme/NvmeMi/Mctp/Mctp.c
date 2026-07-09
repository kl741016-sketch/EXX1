// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file mctp.c
*
* The MCTP module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "Debug.h"
#include "AutoInit.h"
#include "HalNvmeMi.h"
#include "Mctp.h"
#include "MctpSmbus.h"
#include "MctpCmdList.h"
#include "MctpPktList.h"
#include "DeviceProperty.h"
#include "MemoryMapShared.h"
#include "NvmeMi.h"
#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
#include "TraceLogRecord.h"

#include "FirmwareConfig.h"
    #if (SUPPORT_POWER_DOWN)
    #include "IdlePowerDown.h"
    #endif
#endif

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
/// @brief Mctp packet transmit state
typedef enum
{
    cInterPacket          = 0x0,
    cEndPacket            = 0x1,
    cStartPacket          = 0x2,
    cSinglePacket         = 0x3,
} PacketState_t;

/// @brief Mctp discovered flag(only for MCTP PCIe VDM EID discovery)
enum
{
    cUndiscovered          = 0x0,
    cDiscovered            = 0x1,
};

/// @brief Mctp packet
typedef struct
{
    void    *pBuf;
    uint32_t size;
} MctpPacket_t;

/// @brief Mctp message list
typedef struct
{
    SlinkEntry_t   nextMsg;
    LinkHeadTail_t mctpMsg;

    MctpHdr_t      mctpHead;
    uint32_t       plSize;
} MctpMsgHdr_t;

/// @brief Mctp message node
typedef struct
{
    SlinkEntry_t   nextPkt;
    MctpPacket_t   pktInfo;
} MctpPktNode_t;

typedef struct{
    int8_t request;
    int8_t response;
}MctpMsg_size_t;

const MctpMsg_size_t MctpMsgSizeMax[]=
{  //request, response(not include completion code)
        {-1, -1},               // 0x00, cMctpCtrlCmdRsvd
        { 2,  3},               // 0x01, cMctpSetEndpointId
        { 0,  3},               // 0x02, cMctpGetEndpointId
        { 0,sizeof(uint64_t)*2},// 0x03, cMctpGetEndpointUuid
        { 1,  5},               // 0x04, cMctpGetVerSupport
        { 0, 1+MCTP_MT_CNT},    // 0x05, cMctpGetMsgType
        {-1, -1},               // 0x06, cMctpGetVdmSupport
        {-1, -1},               // 0x07, cMctpResolveEndpoint
        {-1, -1},               // 0x08, cMctpAllocEndpoint
        {-1, -1},               // 0x09, cMctpRouteInfoUpdate
        {-1, -1},               // 0x0A, cMctpGetRouteTabEntry
        { 0,  0},               // 0x0B, cMctpPrepareEndpDiscovery
        { 0,  0},               // 0x0C, cMctpEndpointDiscovery
        {-1, -1},               // 0x0D, cMctpDiscoveryNotify
        {-1, -1},               // 0x0E, cMctpGetNetworkId
        {-1, -1},               // 0x0F, cMctpQueryHop
        {-1, -1},               // 0x10, cMctpResolveUuid
};

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static void AddPacket(MctpXferMsg_t* pRecvMsg, uint32_t pktHdrSize, MctpPktJobPool_t dataPool, uint8_t portType);
static void InitSendMsgHdr(PacketState_t state, MctpHdr_t* pMctpHdr, MctpMsgInfo_t* pMctpMsgHdr);
static void InitSendMsgPload(void* pMctpHdr, void* pMsgPload, uint32_t ploadSize, MctpXferMsg_t* pSendMsg);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
MctpPktJobPool_t gCurrentPktPool = MCTP_PKT_POOL_1;
static uint8_t gMctpCtrlBuf[sizeof(MctpCtrlMsg_t)] = {0}; //Different commnad code has different response size
uint64_t gMctp_UUID[2] = {0};
static uint8_t gPcieVdmDiscFlag = cUndiscovered;  ///< only for MCTP PCIe EID discovery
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
//-----------------------------------------------------------------------------
/**
    @brief Receive mctp message.

    @param[in]  pMctpOps       Mctp operations and xfer info
    @param[in]  pMctpMsgList   Mctp message list

    @return     Error_t    cEcNoError       : receive message success
                           cEcInvalidCommand: fail to receive message
                           cEcInvalidParameter:Invalid parameter
**/
//-----------------------------------------------------------------------------
Error_t Mctp_MsgRecvHandler(MctpMsgHandler_t* pMctpOps, MctpMsgList_t* pMctpMsgList)
{
    Error_t error = cEcError;
    MctpXferMsg_t   recvMsg = {0};
    PacketState_t   state = 0;
    MctpMsgInfo_t*  pMctpMsgInfo    = NULL;
    MctpCmdJob_t*   pNewPktNode     = NULL;
    MctpCmdJob_t*   pOldPktNode     = NULL;
    MctpPktJob_t*   pOldPktDataNode = NULL;
    MctpErrTraceLog errTraceLogMsgBuf = {NULL};
    NvmeMiMsgHdr_t* pMiMsg = NULL;
    uint8_t  dataPool   = 0;
    uint16_t dataSize   = 0;
    uint16_t poolOffset = 0;
    uint8_t  portType   = pMctpOps->xferPortType;
    uint8_t  msgType    = 0;

    if (NULL == pMctpOps || NULL == pMctpMsgList)
    {
        return cEcInvalidParameter;
    }

    pMctpMsgInfo = (MctpMsgInfo_t *)(pMctpOps->xferInfo);

    MEM_CLR((void *)&recvMsg, sizeof(MctpXferMsg_t));
    error = pMctpOps->read(pMctpOps, &recvMsg);

    if (cEcNoError == error)
    {
        #if ((_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN) && (SUPPORT_POWER_DOWN))
        if (gIdleFlag) gIdleFlag = false;
        #endif
        poolOffset = (pMctpMsgInfo->smbus.xferType)*MCTP_CMD_POOL_CNT;
        if (pMctpOps->xferPortType != pMctpMsgInfo->smbus.xferType)
        { // If port of operation match port of message, continue processing
            return error;
        }

        #if 0
        //#if NVME_MI_PRINT_RECVHANDLER_RAWDATA
        if (recvMsg.recvBuf.buf0Size)
        {
            D_PRINTF("MCTP Buf0 Raw sz|%d\n", recvMsg.recvBuf.buf0Size);
            for (uint32_t i=0;i<recvMsg.recvBuf.buf0Size;i++)
            {
                D_PRINTF("0X%02x ", *((uint8_t*)recvMsg.recvBuf.pBuf0 + i));
                if (i%8 == 7)
                {
                    D_PRINTF("\n");
                }
            }
            D_PRINTF("\n");
        }
        if (recvMsg.recvBuf.buf1Size)
        {
            D_PRINTF("MCTP Buf1 Raw sz|%d\n", recvMsg.recvBuf.buf1Size);
            for (uint32_t i=0;i<recvMsg.recvBuf.buf1Size;i++)
            {
                D_PRINTF("0X%02x ", *((uint8_t*)recvMsg.recvBuf.pBuf1 + i));
                if (i%8 == 7)
                {
                    D_PRINTF("\n");
                }
            }
            D_PRINTF("\n");
        }
        #endif

        Debug_Log(cLogNvmeMI, cLogDebug, ("MctpHdr= 0x%x\n", pMctpMsgInfo->mctpHead.all));

        // Check packet(HdrVer/TO/EID/SOM/EOM) by DSP0236 8.6 & 8.8 & 8.9, Dropped Packets / Terminating Message Assembly/Dropped Messages
        if (pMctpMsgInfo->mctpHead.b.hdrVer != 0x01)
        {
            // Bad header version
            Debug_Log(cLogNvmeMI, cLogError, ("Mctp BHVS!\n"));
            gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state.BHVS = TRUE;
            gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot1].state.BHVS = TRUE;
            #if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
            // Record Error TraceLog
            errTraceLogMsgBuf.slotIndex = (portType*cMaxPortType)+cCmdSlot0;
            errTraceLogMsgBuf.errValue  = pMctpMsgInfo->mctpHead.b.hdrVer;
            errTraceLogMsgBuf.state     = gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state;
            TRACELOG_RECORD_ERROR(cTrMctpDropMsg, &errTraceLogMsgBuf, 4);
            #endif
            error = cEcInvalidParameter;
        }
        else if (!pMctpMsgInfo->mctpHead.b.To)
        {
            // Unexpected message tag
            Debug_Log(cLogNvmeMI, cLogError, ("Mctp BUEMT!\n"));
            gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state.BUEMT = TRUE;
            gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot1].state.BUEMT = TRUE;
            #if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
            // Record Error TraceLog
            errTraceLogMsgBuf.slotIndex = (portType*cMaxPortType)+cCmdSlot0;
            errTraceLogMsgBuf.errValue  = pMctpMsgInfo->mctpHead.b.To;
            errTraceLogMsgBuf.state     = gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state;
            TRACELOG_RECORD_ERROR(cTrMctpDropMsg, &errTraceLogMsgBuf, 4);
            #endif
            error = cEcInvalidParameter;
        }
        else if (pMctpMsgInfo->pktHdrSize != sizeof(MctpHdr_t))
        {
            // Incorrect header size
            Debug_Log(cLogNvmeMI, cLogError, ("Mctp UTUNT!\n"));
            gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state.UTUNT = TRUE;
            gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot1].state.UTUNT = TRUE;
            #if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
            // Record Error TraceLog
            errTraceLogMsgBuf.slotIndex = (portType*cMaxPortType)+cCmdSlot0;
            errTraceLogMsgBuf.errValue  = pMctpMsgInfo->pktHdrSize;
            errTraceLogMsgBuf.state     = gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state;
            TRACELOG_RECORD_ERROR(cTrMctpDropMsg, &errTraceLogMsgBuf, 4);
            #endif
            error = cEcInvalidParameter;
        }
        else if (!((pMctpMsgInfo->mctpHead.b.destEID == gMctpCmdJobInfo->head[MCTP_CMD_POOL_IDLE]->EID) || (pMctpMsgInfo->mctpHead.b.destEID == MCTP_EID_NULL) || (pMctpMsgInfo->mctpHead.b.destEID == MCTP_EID_BROADCAST)))
        {
            // Unknown destination EID
            Debug_Log(cLogNvmeMI, cLogError, ("Mctp UDSTID!\n"));
            gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state.UDSTID = TRUE;
            gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot1].state.UDSTID = TRUE;
            #if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
            // Record Error TraceLog
            errTraceLogMsgBuf.slotIndex = (portType*cMaxPortType)+cCmdSlot0;
            errTraceLogMsgBuf.errValue  = pMctpMsgInfo->mctpHead.b.destEID;
            errTraceLogMsgBuf.state     = gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state;
            TRACELOG_RECORD_ERROR(cTrMctpDropMsg, &errTraceLogMsgBuf, 4);
            #endif
            error = cEcInvalidParameter;
        }

        if (cEcNoError == error)
        {
            /// Get packet state
            state = (PacketState_t)((pMctpMsgInfo->mctpHead.b.som << 0x1) | pMctpMsgInfo->mctpHead.b.eom);
            if (cSinglePacket == state || cStartPacket == state)
            {
                if (recvMsg.recvBuf.buf0Size >= (pMctpMsgInfo->pktHdrSize + 1))
                {
                    //D_PRINTF("[-#] Mctp_MsgRx 0\n");
                    msgType = (*(uint8_t *)(recvMsg.recvBuf.pBuf0 + pMctpMsgInfo->pktHdrSize) & (~0x80));
                }
                else
                {
                    //D_PRINTF("[-#] Mctp_MsgRx 1\n");
                    msgType = (*(uint8_t *)(recvMsg.recvBuf.pBuf1 + pMctpMsgInfo->pktHdrSize - recvMsg.recvBuf.buf0Size) & (~0x80));
                }

                pOldPktNode = Mctp_CheckMsgTag(pMctpMsgInfo->mctpHead.b.msgTag, poolOffset);
                if (pOldPktNode == NULL)
                {
                    /// Create message node
                    pNewPktNode = MctpCmd_PopJob(MCTP_CMD_POOL_IDLE);
                    if (pNewPktNode == NULL)
                    {
                        Debug_Log(cLogNvmeMI, cLogError, ("Mctp drop pkt: no free node!\n"));
                        return cEcInProgress;
                    }

                    /// Add message header to message list entry
                    pNewPktNode->hdr.all  = pMctpMsgInfo->mctpHead.all;
                    pNewPktNode->dataPool = gCurrentPktPool;
                    pNewPktNode->mctpHdr  = *(MctpMsgInfo_t *)(pMctpOps->xferInfo);
                    gCurrentPktPool++;
                    if (gCurrentPktPool >= MCTP_PKT_POOL_COUNT)
                    {
                        gCurrentPktPool = MCTP_PKT_POOL_1;
                    }

                    if (MCTP_MESSAGE_TYPE_NVMEMI == msgType)
                    {
                        NvmeMiMsgHdr_t miMsgHdr = {0}; // For SMBus handle pointer access over size

                        if (portType == cPcieVdm)
                        {
                            pMiMsg = (NvmeMiMsgHdr_t *)(recvMsg.recvBuf.pBuf0 + pMctpMsgInfo->pktHdrSize);
                            pNewPktNode->CSI  = pMiMsg->NMP.Byte1.CSI;
                            pNewPktNode->MiMT = pMiMsg->NMP.Byte1.NMIMT;
                            pNewPktNode->isMCTPctrl = FALSE;
                        }
                        else
                        {
                            extern SmbusMsgQueue_t gSmbusRecvBuffer;

                            uint8_t* pTmpBuf0 = NULL;
                            uint8_t* pStartBufAddr = (uint8_t*) (gSmbusRecvBuffer.pBuf);
                            uint8_t* pEndBufAddr   = (uint8_t*) (gSmbusRecvBuffer.pBuf+SMBUS_BUF_MAX_SIZE);

                            if (recvMsg.recvBuf.buf0Size >= (pMctpMsgInfo->pktHdrSize + 1))
                            {
                                //D_PRINTF("[-#] Mctp_MsgRx 3-1\n");
                                pTmpBuf0 = (uint8_t *) (recvMsg.recvBuf.pBuf0 + pMctpMsgInfo->pktHdrSize);
                            }
                            else
                            {
                                //D_PRINTF("[-#] Mctp_MsgRx 3-2\n");
                                pTmpBuf0 = (uint8_t *) (recvMsg.recvBuf.pBuf1 + pMctpMsgInfo->pktHdrSize - recvMsg.recvBuf.buf0Size);
                            }

                            pTmpBuf0 = (pTmpBuf0 >= pEndBufAddr) ? pStartBufAddr : pTmpBuf0;
                            miMsgHdr.NMP.Byte0.all = *((uint8_t*) pTmpBuf0);

                            pTmpBuf0 = (++pTmpBuf0 >= pEndBufAddr) ? pStartBufAddr : pTmpBuf0;
                            miMsgHdr.NMP.Byte1.all = *((uint8_t*) pTmpBuf0);

                            pTmpBuf0 = (++pTmpBuf0 >= pEndBufAddr) ? pStartBufAddr : pTmpBuf0;
                            miMsgHdr.NMP.Byte2.all = *((uint8_t*) pTmpBuf0);

                            pTmpBuf0 = (++pTmpBuf0 >= pEndBufAddr) ? pStartBufAddr : pTmpBuf0;
                            miMsgHdr.NMP.Byte3.all = *((uint8_t*) pTmpBuf0);

                            pNewPktNode->CSI  = miMsgHdr.NMP.Byte1.CSI;
                            pNewPktNode->MiMT = miMsgHdr.NMP.Byte1.NMIMT;
                            pNewPktNode->isMCTPctrl = FALSE;

                            pMiMsg = &miMsgHdr;

                        }

                        uint8_t infoIndex = (portType*cMaxPortType)+(pNewPktNode->CSI);

                        Debug_Log(cLogNvmeMI, cLogDebug, ("CSI: %1x, State:%x\n", pNewPktNode->CSI, gNvmeMiInfo[infoIndex].state.SSTA));

                        if(gNvmeMiInfo[infoIndex].state.PFLG)
                        {
                            Debug_Log(cLogNvmeMI, cLogInfo, ("CSI_%d is Pause, receiving pkts but do not process it\n", infoIndex));
                        }

                        // By NVMe-MI Spec 4.2
                        // The behavior of receiving two or more overlapping Command Messages to the same Command Slot is
                        // undefined. If this results in the Management Endpoint discarding a Command Message, then this is
                        // considered receiving a Command Message to a non-Idle Command Slot (CMNICS).
                        // if (pMiMsg->NMP.Byte1.NMIMT != cControlPrimitive && !(gNvmeMiInfo[pNewPktNode->CSI].state.PFLG))
                        if (pMiMsg->NMP.Byte1.NMIMT != cControlPrimitive)
                        {
                            // if (gNvmeMiInfo[pNewPktNode->CSI].state.SSTA && pMctpMsgInfo->smbus.xferType == cSmbus)
                            if (gNvmeMiInfo[infoIndex].state.SSTA)
                            {
                                Debug_Log(cLogNvmeMI, cLogError, ("CSI_%1x CMNICS!, State:%02x\n", infoIndex, gNvmeMiInfo[infoIndex].state.SSTA));
                                gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state.CMNICS = TRUE;
                                gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot1].state.CMNICS = TRUE;
                                #if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
                                // Record Error TraceLog
                                errTraceLogMsgBuf.slotIndex = (portType*cMaxPortType)+cCmdSlot0;
                                errTraceLogMsgBuf.errValue  = gNvmeMiInfo[infoIndex].state.SSTA;
                                errTraceLogMsgBuf.state     = gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state;
                                TRACELOG_RECORD_ERROR(cTrMctpDropMsg, &errTraceLogMsgBuf, 4);
                                #endif
                                MctpCmd_PushJob(MCTP_CMD_POOL_IDLE, pNewPktNode);
                                return cEcInProgress;
                            }
                            //Command servicing transitions from Idle to the Receive state
                            gNvmeMiInfo[infoIndex].state.SSTA = MI_SSTA_RECEIVE;
                        }
                    }
                    else if (MCTP_MESSAGE_TYPE_MCTP_CONTROL == msgType)
                    {
                        pNewPktNode->isMCTPctrl = TRUE;
                        Debug_Log(cLogNvmeMI, cLogDebug, ("MCTP control!\n"));
                    }

                    MctpCmd_PushJob(MCTP_VDM_CMD_POOL_RECEIVE+poolOffset, pNewPktNode);
                }
                else
                {
                    // Receipt of a new start packet
                    Debug_Log(cLogNvmeMI, cLogDebug, ("Mctp Receipt of a new start packet!\n"));
                    // By DSP0236 8.8 Receipt of a new "start" packet
                    // Dropped old message and begins a new message assembly.
                    // This is considered an error condition.
                    pOldPktNode = MctpCmd_PopJob(MCTP_VDM_CMD_POOL_RECEIVE+poolOffset);
                    dataPool = pOldPktNode->dataPool;
                    uint8_t infoIndex = (portType*cMaxPortType)+(pOldPktNode->CSI);

                    gNvmeMiInfo[infoIndex].state.SSTA = MI_SSTA_IDLE;
                    MctpCmd_PushJob(MCTP_CMD_POOL_IDLE, pOldPktNode);

                    while (MctpPktList_GetPoolCnt(dataPool, portType))
                    {
                        // Dropped old message
                        Debug_Log(cLogNvmeMI, cLogError, ("Mctp Dropped old message!\n"));
                        pOldPktDataNode  = MctpPkt_PopJob(dataPool, portType);
                        MctpPkt_PushJob(MCTP_PKT_POOL_FREE, pOldPktDataNode, portType);
                    }
                    return cEcInvalidParameter;
                }
            }
            else
            {
                // Check packet(TAG/PSN/Transmission unit) by DSP0236 8.6 & 8.8 & 8.9, Dropped Packets / Terminating Message Assembly/Dropped Messages
                pNewPktNode = Mctp_CheckMsgTag(pMctpMsgInfo->mctpHead.b.msgTag, poolOffset);
                uint8_t infoIndex = (portType*cMaxPortType)+(pNewPktNode->CSI);
                if (pNewPktNode == NULL)
                {
                    // By DSP0236 8.6 Dropped packets
                    // Unexpected "middle" packet or "end" packet, silently discarded
                    Debug_Log(cLogNvmeMI, cLogError, ("Mctp UMEP!\n"));
                    gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state.UMEP = TRUE;
                    gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot1].state.UMEP = TRUE;
                    #if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
                    // Record Error TraceLog
                    errTraceLogMsgBuf.slotIndex = (portType*cMaxPortType)+cCmdSlot0;
                    errTraceLogMsgBuf.errValue  = 0x0;
                    errTraceLogMsgBuf.state     = gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state;
                    TRACELOG_RECORD_ERROR(cTrMctpDropMsg, &errTraceLogMsgBuf, 4);
                    #endif
                    return cEcInvalidParameter;
                }
                else
                {
                    dataSize = MctpPktList_GetSize(pNewPktNode->dataPool, portType);
                    if (pMctpMsgInfo->mctpHead.b.pktSeq == pNewPktNode->hdr.b.pktSeq + 1 || (pNewPktNode->hdr.b.pktSeq == 0x3 && pMctpMsgInfo->mctpHead.b.pktSeq == 0x0))
                    {
                        if (pNewPktNode->hdr.b.pktSeq == 0x3)
                            pNewPktNode->hdr.b.pktSeq = 0x0;
                        else
                            pNewPktNode->hdr.b.pktSeq += 0x1;
                        if (pMctpMsgInfo->mctpHead.b.eom == TRUE)
                        {
                            pNewPktNode->hdr.b.eom = TRUE;
                        }
                        else
                        {
                            // Except for EOM packet, all other packets must be the same size
                            if ((recvMsg.recvBuf.buf0Size + recvMsg.recvBuf.buf1Size - sizeof(MctpHdr_t)) != dataSize)
                            {
                                // Incorrect transmission unit
                                Debug_Log(cLogNvmeMI, cLogError, ("Mctp ITU! msgSize= %d, dataSize= %d\n", (recvMsg.recvBuf.buf0Size+recvMsg.recvBuf.buf1Size), dataSize));
                                gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state.ITU = TRUE;
                                gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot1].state.ITU = TRUE;
                                gNvmeMiInfo[infoIndex].state.SSTA = MI_SSTA_IDLE;
                                #if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
                                // Record Error TraceLog
                                errTraceLogMsgBuf.slotIndex = (portType*cMaxPortType)+cCmdSlot0;
                                errTraceLogMsgBuf.errValue  = recvMsg.recvBuf.buf0Size + recvMsg.recvBuf.buf1Size - sizeof(MctpHdr_t);
                                errTraceLogMsgBuf.state     = gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state;
                                TRACELOG_RECORD_ERROR(cTrMctpDropMsg, &errTraceLogMsgBuf, 4);
                                #endif
                                return cEcInvalidParameter;
                            }
                        }
                    }
                    else
                    {
                        // Out-of-sequence packet sequence number
                        Debug_Log(cLogNvmeMI, cLogError, ("Mctp OSPSN!\n"));
                        gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state.OSPSN = TRUE;
                        gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot1].state.OSPSN = TRUE;
                        gNvmeMiInfo[infoIndex].state.SSTA = MI_SSTA_IDLE;
                        #if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
                        // Record Error TraceLog
                        errTraceLogMsgBuf.slotIndex = (portType*cMaxPortType)+cCmdSlot0;
                        errTraceLogMsgBuf.errValue  = pMctpMsgInfo->mctpHead.b.pktSeq;
                        errTraceLogMsgBuf.state     = gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state;
                        #endif
                        return cEcInvalidParameter;
                    }
                }
            }

            Debug_Log(cLogNvmeMI, cLogDebug, ("CmdPool_%d_Cnt: %d\n", MCTP_VDM_CMD_POOL_RECEIVE+poolOffset, MctpCmdList_GetPoolCnt(MCTP_VDM_CMD_POOL_RECEIVE+poolOffset)));
            /// Add packet to message node
            AddPacket(&recvMsg, pMctpMsgInfo->pktHdrSize, pNewPktNode->dataPool, portType);

            /// Message counter increase
            if (cSinglePacket == state || cEndPacket == state)
            {
                pOldPktNode = MctpCmd_PopAssembledJob(MCTP_VDM_CMD_POOL_RECEIVE+poolOffset);
                if (pOldPktNode == NULL)
                {
                    ASSERT(0);
                }

                if (pOldPktNode->isMCTPctrl)
                {
                    D_PRINTF("[MI] push MCTP CTRL\n");
                    MctpCmd_PushJob(MCTP_VDM_CMD_POOL_MCTP_CTRL+poolOffset, pOldPktNode);

                    if (pMctpMsgInfo->smbus.xferType == 0) //VDM
                    {
                        pMctpMsgInfo->pcieVdm.pcieReqId_MctpCtrl = pMctpMsgInfo->pcieVdm.pcieReqId;
                    }
                }
                else if (pOldPktNode->MiMT == cControlPrimitive)
                {
                    D_PRINTF("[MI] push CP\n");
                    MctpCmd_PushJob(MCTP_VDM_CMD_POOL_CP0 + poolOffset + (2*(pOldPktNode->CSI)), pOldPktNode);

                    if (pMctpMsgInfo->smbus.xferType == 0) //VDM
                    {
                        pMctpMsgInfo->pcieVdm.pcieReqId_Mi = pMctpMsgInfo->pcieVdm.pcieReqId;
                    }
                }
                else
                {
                    D_PRINTF("[MI] push MiCmd\n");
                    MctpCmd_PushJob(MCTP_VDM_CMD_POOL_MiCmd0 + poolOffset + (2*(pOldPktNode->CSI)), pOldPktNode);

                    if (pMctpMsgInfo->smbus.xferType == 0) //VDM
                    {
                        pMctpMsgInfo->pcieVdm.pcieReqId_Mi = pMctpMsgInfo->pcieVdm.pcieReqId;
                    }
                }
                pMctpMsgList->msgCnt++;
            }
        }
   }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Get received message count.

    @param[in]  pMctpMsgList    received message list

    @return    uint32_t         message count
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t Mctp_GetMsgCnt(MctpMsgList_t* pMctpMsgList)
{
    return pMctpMsgList->msgCnt;
}

//-----------------------------------------------------------------------------
/**
    @brief Get message payload size.

    @param[in]  pMctpMsgList    received message list

    @return    uint32_t         message payload size
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t Mctp_GetMsgPloadSize(MctpMsgList_t* pMctpMsgList)
{
    MctpMsgHdr_t *msgHdr = NULL;

    msgHdr = STR_PTR_FROM_MEMBER(pMctpMsgList->msgListEntry.head, MctpMsgHdr_t, nextMsg);
    if (NULL != msgHdr)
    {
        return msgHdr->plSize;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Read one message from message list

    @param[in]  pMctpOps        received message operations
    @param[in]  pMctpMsgList    received message list
    @param[in]  pRecvMsg        received message

    @return     Error_t         cEcNoError: Success to read message
                                cEcInvalidCommand:Fail to read message
                                cEcInvalidParameter:Invalid parameter
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Mctp_ReconstructCmdFromLinkList(MctpMsgHandler_t* pMctpOps, MctpMsgList_t *pMctpMsgList, MctpMsgCtx_t* pRecvMsg, uint8_t pool_Index)
{
    Error_t error = cEcNoError;
    MctpCmdJob_t* pEntry = NULL;
    MctpPktJob_t* pHeadPkt = NULL;
    uint8_t dataPool = 0;
    uint8_t *pMsg = NULL;
    uint8_t cmdSlot = 0;
    uint8_t portType = pMctpOps->xferPortType;

    if (NULL == pMctpOps || NULL == pMctpMsgList || NULL == pRecvMsg)
    {
        return cEcInvalidParameter;
    }
    pRecvMsg->msg.ploadSize = 0;

    /// Pop MCTP message header
    if (MctpCmdList_GetPoolCnt(pool_Index))
    {
        pEntry = MctpCmd_PopAssembledJob(pool_Index);
        if (NULL != pEntry)
        {
            dataPool = pEntry->dataPool;
            cmdSlot  = pEntry->CSI;
            pRecvMsg->msgInfo = pEntry->mctpHdr;
            pMsg = (uint8_t *)pRecvMsg->msg.payload;
            uint8_t infoIndex = (portType*cMaxPortType)+cmdSlot;

            /// Pop MCTP packet
            while(MctpPktList_GetPoolCnt(dataPool, portType))
            {
                pHeadPkt  = MctpPkt_PopJob(dataPool, portType);
                MEM_COPY((void *)pMsg, pHeadPkt->pktInfo.pBuf, pHeadPkt->pktInfo.size);
                pRecvMsg->msg.ploadSize += pHeadPkt->pktInfo.size;

                pMsg += pHeadPkt->pktInfo.size;

                MctpPkt_PushJob(MCTP_PKT_POOL_FREE, pHeadPkt, portType);
            }
            MctpCmd_PushJob((MCTP_CMD_POOL_IDLE), pEntry);

            pMctpMsgList->msgCnt--;
            gNvmeMiInfo[infoIndex].flag.isReadyProcess = TRUE;
        }
        else
        {
            Debug_Log(cLogNvmeMI, cLogError, ("Pop Job Failed!\n"));
            error = cEcInvalidCommand;
        }
        #if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
        if (pMctpOps->xferPortType == cPcieVdm)
        {
            Debug_Log(cLogNvmeMI, cLogDebug, ("Clear VMD recvBuf\n"));
            gRecvMsgCtx.msg.recvBuf.buf0Size = 0x0;
            MEM_CLR((void *)gRecvMsgCtx.msg.recvBuf.pBuf0, NVME_MI_VAIL_VDM_MAX_UNIT_SIZE);
            MEM_CLR((void *)&gRecvMsgCtx.xferInfo, sizeof(PcieVdmXferInfo_t));
        }
        #endif
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief send message

    @param[in]  pMctpOps           send message operations
    @param[in]  pMctpMsgInfo       send message information

    @return    Error_t       cEcNoError   : Configure successful
                             cEcOutOfMemory: not enough space for message send
                             cEcInvalidParameter:Invalid parameter
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Mctp_SendMsg(MctpMsgHandler_t* pMctpOps, MctpMsgCtx_t* pMctpMsgInfo, SendCmdType_t sendCmdtype)
{
    Error_t error = cEcNoError;
    uint32_t index     = 0x0;
    uint32_t loopTimes = 0x0;
    uint32_t lastPktSize = 0x0;
    uint32_t crcCode = 0x0;
    MctpHdr_t mctpHdr = {0};
    MctpXferMsg_t sendMsg;
    MctpMsgInfo_t *pMsgInfo = NULL;
    uint32_t sendPktSize = 0x0;
    uint8_t *pTmpSendBuf = NULL;

    if (NULL == pMctpOps || NULL == pMctpMsgInfo)
    {
        return cEcInvalidParameter;
    }
    pMsgInfo = &pMctpMsgInfo->msgInfo;
    sendPktSize = pMctpOps->xferUnitSize;

    Debug_Log(cLogNvmeMI, cLogInfo, ("mctpHead|0x%X, payload|0x%X, ploadSize|%d, sendPktSize|%d, portType|%d\n",
        pMsgInfo->mctpHead, pMctpMsgInfo->msg.payload, pMctpMsgInfo->msg.ploadSize, sendPktSize, pMctpOps->xferPortType));

    if (!pMctpOps->xferPortType)
    { /// VDM
        // Init MCTP send message header
        MEM_COPY((void *)&mctpHdr, &pMsgInfo->mctpHead, sizeof(MctpHdr_t));
        mctpHdr.b.To = 0x0;  ///< set as a response message
        // Init MCTP send message payload
        pTmpSendBuf = (uint8_t *)((uint8_t *)pMctpMsgInfo->msg.payload);
        InitSendMsgPload(&mctpHdr, pTmpSendBuf, pMctpMsgInfo->msg.ploadSize, &sendMsg);

        /// send MCTP message
        error = pMctpOps->send(pMctpOps, &sendMsg, sendCmdtype);
        pTmpSendBuf = NULL;
        if (cEcNoError != error)
        {
            return error;
        }
    }
    else
    { /// SMB
        /// Split message if message size is large than xferUnitSize
        loopTimes   = pMctpMsgInfo->msg.ploadSize/sendPktSize;
        lastPktSize = pMctpMsgInfo->msg.ploadSize%sendPktSize;

        if (loopTimes)
        {
            for (index = 0; index < loopTimes; index++)
            {
                if (0 == index)
                {
                    /// Init MCTP send message header
                    InitSendMsgHdr(cStartPacket, &mctpHdr, pMsgInfo);
                }
                else if ((index + 1) == loopTimes && 0x00 == lastPktSize)
                {
                    /// Init MCTP send message header
                    InitSendMsgHdr(cEndPacket, &mctpHdr, pMsgInfo);
                }
                else
                {
                    /// Init MCTP send message header
                    InitSendMsgHdr(cInterPacket, &mctpHdr, pMsgInfo);
                }

                /// Init MCTP send message payload
                pTmpSendBuf = (uint8_t *)((uint8_t *)pMctpMsgInfo->msg.payload + index * sendPktSize);
                InitSendMsgPload(&mctpHdr, pTmpSendBuf, sendPktSize, &sendMsg);

                /// send MCTP message
                error = pMctpOps->send(pMctpOps, &sendMsg, sendCmdtype);
                pTmpSendBuf = NULL;
                if (cEcNoError != error)
                {
                    return error;
                }
            }
        }

        if (lastPktSize)
        {
            if (0 == loopTimes)
            {
                /// Init MCTP send message header
                InitSendMsgHdr(cSinglePacket, &mctpHdr, pMsgInfo);
            }
            else
            {
                /// Init MCTP send message header
                InitSendMsgHdr(cEndPacket, &mctpHdr, pMsgInfo);
            }

            /// Init MCTP send message payload
            pTmpSendBuf = (uint8_t *)((uint8_t *)pMctpMsgInfo->msg.payload + index * sendPktSize);
            InitSendMsgPload(&mctpHdr, (void *)pTmpSendBuf, lastPktSize, &sendMsg);

            /// send MCTP message
            error = pMctpOps->send(pMctpOps, &sendMsg, sendCmdtype);
            pTmpSendBuf = NULL;
            if (cEcNoError != error)
            {
                return error;
            }
        }
    }

    return error;

}

//-----------------------------------------------------------------------------
/**
    @brief Process MCTP Control Message

    @param[in] pMctpOps      Mctp operations
    @param[in] pMctpMsg      received message


    @return    Error_t       cEcInvalidParameter:Invalid parameter
                             cEcNoError:is CtrlPrimitive Message
                             cEcError:Is not a CtrlPrimitive Message
**/
//-----------------------------------------------------------------------------
#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1)) || LOADER_MI_SUPPORT_MCTPCTRL_CMD
DRAM_CODE Error_t Mctp_ProcessCtrlMsg(MctpMsgHandler_t* pMctpOps, MctpMsgCtx_t* pMctpMsg)
{
    Error_t error = cEcNoError;
    MctpCtrlReqMsgHdr_t* pReqCmd  = NULL;
    MctpCtrlMsg_t* pRespCmd = NULL;
    MctpMsgCtx_t ctrlCmdResp;
    MctpCtrlCmd_t cmdCode = cMctpCtrlCmdRsvd;
    uint8_t  reqLen = pMctpMsg->msg.ploadSize; //Length of (MCTP header + MCTP message)
    uint8_t* pReqData = NULL;
    uint8_t  portType = pMctpMsg->msgInfo.portId;
    DeviceProperty_t* pDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR;

    if (NULL == pMctpOps || NULL == pMctpMsg)
    {
        return cEcInvalidParameter;
    }

    /// Init xfer information
    ctrlCmdResp.msgInfo = pMctpMsg->msgInfo;

    /// Init pay load
    ctrlCmdResp.msg.payload = gMctpCtrlBuf;
    ASSERT(ctrlCmdResp.msg.payload != NULL);

    pReqCmd = (MctpCtrlReqMsgHdr_t *)(pMctpMsg->msg.payload);
    cmdCode = pReqCmd->b.cmdCode;
    pRespCmd = (MctpCtrlMsg_t *)ctrlCmdResp.msg.payload;
    pRespCmd->ctrlMsgHdr.b.MsgType = pReqCmd->b.MsgType;
    pRespCmd->ctrlMsgHdr.b.IC = pReqCmd->b.IC;
    pRespCmd->ctrlMsgHdr.b.Rq = 0x0;  ///< Response message
    pRespCmd->ctrlMsgHdr.b.D = pReqCmd->b.D;
    pRespCmd->ctrlMsgHdr.b.InstanceId = pReqCmd->b.InstanceId;
    pRespCmd->ctrlMsgHdr.b.cmdCode = cmdCode;
    pRespCmd->ctrlMsgHdr.b.cplCode = cMctpNoError;  ///< completion
    ctrlCmdResp.msg.ploadSize = 0x4;

    Debug_Log(cLogNvmeMI, cLogDebug, ("Resp hdr= %x, Req hdr= %x\nxferType: %02X, DiscFlag: %02x\n", pRespCmd->ctrlMsgHdr.all, &pReqCmd->all, pMctpMsg->msgInfo.smbus.xferType, gPcieVdmDiscFlag));
    TRACELOG_RECORD_INFO(cTrOobMiMCTPCtrlMsg, cmdCode, 4);
    // Check parameter
    // 1. MCTP Control not support IC. Reference to DSP0236 11.2.1 Use of Message Integrity Check
    // 2. Always got Request message
    // 3. command code support
    // 4. parameter size

    // By DSP0236 11.5 Tag Owner (TO), Request (Rq), and Datagram (D) bit usage
    // MCTP Control messages that have unexpected or incorrect flag bit values shall be silently discarded by the receiver of the message.

    Debug_Log(cLogNvmeMI, cLogInfo, ("reqLen = %d, cmdCode = 0x%02x\n", reqLen, cmdCode));
    if (pReqCmd->b.Rq)
    {
        // check command code
        if (cmdCode < cMctpCmdcnt && (MctpMsgSizeMax[cmdCode].request >= 0))
        {
            // check request data size
            if ((uint8_t)MctpMsgSizeMax[cmdCode].request >= (reqLen-sizeof(MctpCtrlReqMsgHdr_t))) //Request message header =3
            {
                if (pReqCmd->b.IC)
                {
                    Debug_Log(cLogNvmeMI, cLogError, ("Mctp BMICE!\n"));
                    gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state.BMICE = TRUE;
                    gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot1].state.BMICE = TRUE;
                    pRespCmd->ctrlMsgHdr.b.cplCode = cMctpInvalidData;
                }
            }
            else
            {
                pRespCmd->ctrlMsgHdr.b.cplCode = cMctpInvalidLength;
            }
        }
        else
        {
            pRespCmd->ctrlMsgHdr.b.cplCode = cMctpInvalidData;
        }
    }
    else
    {
        pRespCmd->ctrlMsgHdr.b.cplCode = cMctpInvalidData;
    }

    if (pRespCmd->ctrlMsgHdr.b.cplCode == cMctpNoError)
    {
        switch(cmdCode)
        {
            //By DSP0236 12.3, Set Endpoint ID command code = 0x01
            case cMctpSetEndpointId:
                Debug_Log(cLogNvmeMI, cLogDebug, ("Mctp: Set EID !, ploadSize = 0x%x\n", pMctpMsg->msg.ploadSize));
                ctrlCmdResp.msg.ploadSize = 0x7;
                MctpCtrlReqSetEID_t* ReqSetEID = (MctpCtrlReqSetEID_t *)(pMctpMsg->msg.payload+sizeof(MctpCtrlReqMsgHdr_t));

                pRespCmd->ctrlMsgPload.RespSetEID.Byte2.d.Allocate_Status = 0x00;  // Device does not use an EID pool
                pRespCmd->ctrlMsgPload.RespSetEID.Byte2.d.AssignStatus = EID_ASSIGN_STATUS_ACCEPT;
                pRespCmd->ctrlMsgPload.RespSetEID.poolSize = 0x00;
                if ((ReqSetEID->Byte1.d.reserved) || (ReqSetEID->EID == MCTP_EID_NULL) || (ReqSetEID->EID == MCTP_EID_BROADCAST))
                { // By DSP0236 12.3, EID 0xFF, 0x00 is illegal.
                    Debug_Log(cLogNvmeMI, cLogError, ("Illegal EID= 0x%02x\n", ReqSetEID->EID));
                    pRespCmd->ctrlMsgHdr.b.cplCode = cMctpInvalidData;
                }
                else if (ReqSetEID->EID >= 0x01 && ReqSetEID->EID <= 0x07)
                { // By DSP0236 8.2 Special endpoint IDs, EID 0x01~0x07 is reserved for future definition.
                    Debug_Log(cLogNvmeMI, cLogError, ("Reserved EID= 0x%02x\n", ReqSetEID->EID));
                    pRespCmd->ctrlMsgHdr.b.cplCode = cMctpInvalidData;
                }
                else
                {
                    Debug_Log(cLogNvmeMI, cLogDebug, ("Set EID: op= %01x, EID = 0x%02x\n", ReqSetEID->Byte1.d.operation, ReqSetEID->EID));
                    switch (ReqSetEID->Byte1.d.operation)
                    {
                    case EID_OP_SET:
                        if (ctrlCmdResp.msgInfo.mctpHead.b.destEID == MCTP_EID_NULL)
                        {
                            MctpCmd_SetEID(ReqSetEID->EID);
                            pRespCmd->ctrlMsgPload.RespSetEID.Byte2.d.AssignStatus = EID_ASSIGN_STATUS_ACCEPT;
                            pRespCmd->ctrlMsgPload.RespSetEID.setting = ReqSetEID->EID;
                        }
                        else
                        {
                            Debug_Log(cLogNvmeMI, cLogDebug, ("Reject! EID= %02x\n", ctrlCmdResp.msgInfo.mctpHead.b.destEID));
                            pRespCmd->ctrlMsgPload.RespSetEID.Byte2.d.AssignStatus = EID_ASSIGN_STATUS_REJECT;
                            pRespCmd->ctrlMsgPload.RespSetEID.setting = ctrlCmdResp.msgInfo.mctpHead.b.destEID;
                            pRespCmd->ctrlMsgHdr.b.cplCode = cMctpInvalidData;
                        }
                        gPcieVdmDiscFlag = cDiscovered;
                        break;
                    case EID_OP_FORCE:
                        MctpCmd_SetEID(ReqSetEID->EID);
                        pRespCmd->ctrlMsgPload.RespSetEID.setting = ReqSetEID->EID;
                        gPcieVdmDiscFlag = cDiscovered;
                        break;
                    case EID_OP_RESET:// Not support
                        pRespCmd->ctrlMsgHdr.b.cplCode = cMctpInvalidData;
                        break;
                    case EID_OP_SET_DISCOVERED_FLAG:
                        if (pMctpMsg->msgInfo.smbus.xferType == cPcieVdm)
                        {
                            gPcieVdmDiscFlag = cDiscovered;
                        }
                        else // SMBus Not Support
                        {
                            pRespCmd->ctrlMsgHdr.b.cplCode = cMctpInvalidData;
                        }
                        break;
                    default:
                        break;
                    }
                }
                break;

            //By DSP0236 12.4, Get Endpoint ID command code = 0x02
            case cMctpGetEndpointId:
                Debug_Log(cLogNvmeMI, cLogDebug, ("Mctp: Get EID: %02x\n", gMctpCmdJobInfo->head[MCTP_CMD_POOL_IDLE]->EID));
                ctrlCmdResp.msg.ploadSize = 0x7;
                pRespCmd->ctrlMsgPload.RespGetEID.EID = gMctpCmdJobInfo->head[MCTP_CMD_POOL_IDLE]->EID;
                pRespCmd->ctrlMsgPload.RespGetEID.Byte3.d.reserved0 = 0x00;
                pRespCmd->ctrlMsgPload.RespGetEID.Byte3.d.reserved1 = 0x00;
                pRespCmd->ctrlMsgPload.RespGetEID.Byte3.d.EIDType   = EID_TYPE_DYNAMIC;
                pRespCmd->ctrlMsgPload.RespGetEID.Byte3.d.epType    = EP_TYPE_SIMPLE;
                pRespCmd->ctrlMsgPload.RespGetEID.medium_spec_info  = 0x00;
                break;

            //By DSP0236 12.5, Get Endpoint UUID command code = 0x03
            case cMctpGetEndpointUuid:
                Debug_Log(cLogNvmeMI, cLogDebug, ("Mctp: Get UUID !\n"));
                ctrlCmdResp.msg.ploadSize = 0x14;
                Debug_Log(cLogNvmeMI, cLogDebug, ("UUID: 0x%x, 0x%x\n", pDeviceproperty->productInfo.UUIDUpper, pDeviceproperty->productInfo.UUIDLower));
                MEM_COPY((void *)&(pRespCmd->ctrlMsgPload.CtrlMsgData), &pDeviceproperty->productInfo.UUIDUpper, sizeof(uint64_t));
                MEM_COPY((void *)&(pRespCmd->ctrlMsgPload.CtrlMsgData)+sizeof(uint64_t), &pDeviceproperty->productInfo.UUIDLower, sizeof(uint64_t));
                break;

            //By DSP0236 12.6, Get MCTP Version Support command code = 0x04
            case cMctpGetVerSupport:
                pReqData = (uint8_t*)pReqCmd + sizeof(MctpCtrlReqMsgHdr_t);
                Debug_Log(cLogNvmeMI, cLogDebug, ("Mctp: Get MCTP Version !\nType num= %x\n", pReqData[0]));
                ctrlCmdResp.msg.ploadSize = 0x04;
                if (reqLen-sizeof(MctpCtrlReqMsgHdr_t)) // With Message Type Number
                {
                    switch (pReqData[0])
                    {
                        case 0x00: //Return MCTP control protocol message version information.
                            ctrlCmdResp.msg.ploadSize = 0x09;
                            pRespCmd->ctrlMsgPload.CtrlMsgData[0] = 0x01; // Version Number Entry count
                            *((uint32_t*)&pRespCmd->ctrlMsgPload.CtrlMsgData[1]) = MCTP_CONTROL_VERSION;
                            break;
                        case 0x01: //Return version of DSP0241
                        case 0x02: //Return version of DSP0261
                        case 0x03: //Return version of DSP0261
                        case 0x7e: //Unspecified.
                        case 0x7f: //Unspecified.
                            //Not supported
                            pRespCmd->ctrlMsgHdr.b.cplCode = cMctpSpecific;
                            break;
                        case 0x04: //Return version of MI
                            ctrlCmdResp.msg.ploadSize = 0x09;
                            pRespCmd->ctrlMsgPload.CtrlMsgData[0] = 0x01; // Version Number Entry count
                            *((uint32_t*)&pRespCmd->ctrlMsgPload.CtrlMsgData[1]) = MCTP_MI_VERSION;
                            break;
                        case 0xff: //Return MCTP base specification version information.
                            ctrlCmdResp.msg.ploadSize = 0x09;
                            pRespCmd->ctrlMsgPload.CtrlMsgData[0] = 0x01; // Version Number Entry count
                            *((uint32_t*)&pRespCmd->ctrlMsgPload.CtrlMsgData[1]) = MCTP_BASE_SPEC_VERSION;
                            break;
                        default: //Return version information for a given message type.
                            pRespCmd->ctrlMsgHdr.b.cplCode = cMctpSpecific;
                            break;
                    }
                }
                else // Without Message Type Number
                {
                    ctrlCmdResp.msg.ploadSize = 0x11;
                    pRespCmd->ctrlMsgPload.CtrlMsgData[0] = 0x03; // Version Number Entry count
                    *((uint32_t*)&pRespCmd->ctrlMsgPload.CtrlMsgData[1]) = MCTP_MI_VERSION;
                    *((uint32_t*)&pRespCmd->ctrlMsgPload.CtrlMsgData[5]) = MCTP_CONTROL_VERSION;
                    *((uint32_t*)&pRespCmd->ctrlMsgPload.CtrlMsgData[9]) = MCTP_BASE_SPEC_VERSION;
                }
                break;

            //By DSP0236 12.7, Get Message Type Support command code = 0x05
            case cMctpGetMsgType:
                Debug_Log(cLogNvmeMI, cLogDebug, ("Mctp: Get Msg Type !\n"));
                ctrlCmdResp.msg.ploadSize = 0x7;
                pRespCmd->ctrlMsgPload.CtrlMsgData[0] = MCTP_MT_CNT;
                pRespCmd->ctrlMsgPload.CtrlMsgData[1] = MCTP_MT_CONTROL;
                pRespCmd->ctrlMsgPload.CtrlMsgData[2] = MCTP_MT_NVME_MI;
                break;

            case cMctpPrepareEndpDiscovery:
                // Debug_Log(cLogNvmeMI, cLogDebug, ("Mctp: Prepare Discovery Endpoint !\n"));
                if (pMctpMsg->msgInfo.smbus.xferType == cPcieVdm)
                {
                    gPcieVdmDiscFlag = cUndiscovered;
                }
                else // SMBus Not Support
                {
                    pRespCmd->ctrlMsgHdr.b.cplCode = cMctpUnsupportedCmd;
                }
                break;

            case cMctpEndpointDiscovery:
                Debug_Log(cLogNvmeMI, cLogDebug, ("Mctp: Discovery Endpoint !xferType: %02x, DiscFlag : %02x\n", pMctpMsg->msgInfo.smbus.xferType, gPcieVdmDiscFlag));
                if (pMctpMsg->msgInfo.smbus.xferType == cPcieVdm)
                {
                    if (gPcieVdmDiscFlag == cDiscovered)
                        return error;
                }
                else // SMBus Not Support
                {
                    pRespCmd->ctrlMsgHdr.b.cplCode = cMctpUnsupportedCmd;
                }
                break;

            case cMctpDiscoveryNotify:
                // Debug_Log(cLogNvmeMI, cLogDebug, ("Mctp: Discovery Notify !\n"));
                if (pMctpMsg->msgInfo.smbus.xferType == cSmbus) // SMBus Not Support
                {
                    pRespCmd->ctrlMsgHdr.b.cplCode = cMctpUnsupportedCmd;
                }
                break;

            default:
                pRespCmd->ctrlMsgHdr.b.cplCode = cMctpUnsupportedCmd;
                Debug_Log(cLogNvmeMI, cLogDebug, ("Mctp: Unsupported Cmd !\n"));
                break;
        }
    }
    /// Send message
    if (error == cEcNoError)
    {
        error = Mctp_SendMsg(pMctpOps, &ctrlCmdResp, cMTCP_CTRL_Cmd);
        if (error != cEcNoError)
        {
            Debug_Log(cLogNvmeMI, cLogError, ("Mctp: Send resp err 0x%x !\n", error));
        }
    }
    MEM_CLR(pRespCmd->ctrlMsgPload.CtrlMsgData, sizeof(pRespCmd->ctrlMsgPload.CtrlMsgData));
    pReqCmd  = NULL;
    pRespCmd = NULL;

    return error;
}
#endif

//-----------------------------------------------------------------------------
/**
    @brief Is MCTP Control message

    @param[in] pMctpMsg      received message

    @return    Error_t       cEcInvalidParameter:Invalid parameter
                             cEcNoError:is CtrlPrimitive Message
                             cEcError:Is not a CtrlPrimitive Message
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Mctp_IsCtrlMsg(MctpMsg_t* pMctpMsg)
{
    Error_t error = cEcError;

    if (NULL == pMctpMsg)
    {
        error = cEcInvalidParameter;
    }

    //By DSP0236 11.3, MCTP control = 0x00, this field(Message Type) identifies the MCTP message as being an MCTP control message.
    if (MCTP_MESSAGE_TYPE_MCTP_CONTROL == *(uint8_t *)(pMctpMsg->payload))
    {
        error = cEcNoError;
    }

    return error;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Add received packete to message node

    @param[in] pHdr           mctp message node
    @param[in] pMsgPlSize     mctp message payload size
    @param[in] recvMsgCtx     mctp receive packet
    @param[in] pktHdrSize     packet header size

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void AddPacket(MctpXferMsg_t* pRecvMsg, uint32_t pktHdrSize, MctpPktJobPool_t dataPool, uint8_t portType)
{
    MctpPktJob_t* pPktNode = NULL;
    uint32_t pktOfst = 0;

    if (NULL == pRecvMsg)
    {
        return;
    }

    if (pRecvMsg->recvBuf.buf0Size > 0)
    {
        pPktNode = MctpPkt_PopJob(MCTP_PKT_POOL_FREE, portType);
        /// Handle the first part of MCTP packet
        if (pRecvMsg->recvBuf.buf0Size > pktHdrSize)
        {
            ASSERT(pPktNode != NULL);

            pPktNode->pktInfo.size = pRecvMsg->recvBuf.buf0Size - pktHdrSize;
            pPktNode->pktInfo.pBuf = pRecvMsg->recvBuf.pBuf0 + pktHdrSize;
        }
        /// Handle the second part of MCTP packet
        if (pRecvMsg->recvBuf.buf1Size > 0)
        {
            if (pRecvMsg->recvBuf.buf0Size > pktHdrSize)
            {
                pktOfst = pRecvMsg->recvBuf.buf0Size - pktHdrSize;
                pPktNode->pktInfo.size += pRecvMsg->recvBuf.buf1Size;
                MEM_COPY(pPktNode->pktInfo.pBuf + pktOfst, pRecvMsg->recvBuf.pBuf1, pRecvMsg->recvBuf.buf1Size);
            }
            else
            {
                pPktNode->pktInfo.size = pRecvMsg->recvBuf.buf1Size - (pktHdrSize - pRecvMsg->recvBuf.buf0Size);
                pPktNode->pktInfo.pBuf = pRecvMsg->recvBuf.pBuf1 + (pktHdrSize - pRecvMsg->recvBuf.buf0Size);
            }
        }
        MctpPkt_PushJob(dataPool, pPktNode, portType);
        // Debug_Log(cLogNvmeMI, cLogDebug, ("PktPool_%d_Cnt: %d\n", dataPool, MctpPktList_GetPoolCnt(dataPool, portType)));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Init send message header.

    @param[in]  state           mctp packet transmit state
    @param[in]  pMctpHdr        mctp message header
    @param[in]  pMctpMsgHdr     mctp xfer info

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void InitSendMsgHdr(PacketState_t state, MctpHdr_t* pMctpHdr, MctpMsgInfo_t* pMctpMsgHdr)
{
    if (NULL == pMctpHdr || NULL == pMctpMsgHdr)
    {
        return;
    }

    pMctpHdr->b.hdrVer   = pMctpMsgHdr->mctpHead.b.hdrVer;
    pMctpHdr->b.mctpRsvd = pMctpMsgHdr->mctpHead.b.mctpRsvd;
    pMctpHdr->b.destEID = pMctpMsgHdr->mctpHead.b.srcEID;
    pMctpHdr->b.srcEID  = pMctpMsgHdr->mctpHead.b.destEID;

    pMctpHdr->b.msgTag   = pMctpMsgHdr->mctpHead.b.msgTag;
    pMctpHdr->b.To       = 0x0;  ///< set as a response message

    switch(state)
    {
        case cSinglePacket:
            pMctpHdr->b.pktSeq = 0x0;
            pMctpHdr->b.som = 0x1;
            pMctpHdr->b.eom = 0x1;
            break;

        case cStartPacket:
            pMctpHdr->b.pktSeq = 0x0;
            pMctpHdr->b.som = 0x1;
            pMctpHdr->b.eom = 0x0;
            break;

        case cInterPacket:
            pMctpHdr->b.pktSeq++;
            pMctpHdr->b.som = 0x0;
            pMctpHdr->b.eom = 0x0;
            break;

        case cEndPacket:
            pMctpHdr->b.pktSeq++;
            pMctpHdr->b.som = 0x0;
            pMctpHdr->b.eom = 0x1;
            break;
        default:
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Init send message pay load

    @param[in]  pMctpHdr       mctp header address
    @param[in]  pMsgPload      mctp message payload address
    @param[in]  ploadSize      mctp message payload size
    @param[in]  pSendMsg       mctp send message

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void InitSendMsgPload(void* pMctpHdr, void* pMsgPload, uint32_t ploadSize, MctpXferMsg_t* pSendMsg)
{
    pSendMsg->sendBuf.pHdr      = pMctpHdr;             ///< Mctp Header
    pSendMsg->sendBuf.hdrSize   = sizeof(MctpHdr_t);    ///< Mctp Header Size
    pSendMsg->sendBuf.pMsgPload = pMsgPload;            ///< Mctp Payload
    pSendMsg->sendBuf.ploadSize = ploadSize;            ///< Mctp Payload Size
}

DRAM_CODE void SendDiscoverNotifyCmd()
{
    MctpMsgCtx_t cmdNBuffer = {NULL};
    MctpCtrlMsg_t* DiscNotifyCmd = cmdNBuffer.msg.payload;
    Error_t error = cEcNoError;
    MctpXferMsg_t sendMsg = {0};

    /// Init xfer information
    cmdNBuffer = (MctpMsgCtx_t)
    {
        .msgInfo.mctpHead.b.hdrVer  = 0x01,
        .msgInfo.mctpHead.b.destEID = 0x00,
        .msgInfo.mctpHead.b.srcEID  = gMctpCmdJobInfo->head[MCTP_CMD_POOL_IDLE]->EID,
        .msgInfo.mctpHead.b.msgTag  = 0x00,
        .msgInfo.mctpHead.b.To      = 0x1,
        .msgInfo.mctpHead.b.pktSeq  = 0x00,
        .msgInfo.mctpHead.b.som     = 0x1,
        .msgInfo.mctpHead.b.eom     = 0x1,
    };

    /// Init pay load
    cmdNBuffer.msg.payload  = &gMctpCtrlBuf;
    ASSERT(cmdNBuffer.msg.payload != NULL);
    cmdNBuffer.msg.ploadSize = 0x3;
    DiscNotifyCmd = cmdNBuffer.msg.payload;
    DiscNotifyCmd->ctrlMsgHdr.b.Rq        = 0x1;
    DiscNotifyCmd->ctrlMsgHdr.b.cmdCode   = cMctpDiscoveryNotify;

    InitSendMsgPload(&cmdNBuffer.msgInfo.mctpHead, cmdNBuffer.msg.payload, cmdNBuffer.msg.ploadSize, &sendMsg);

    /// send MCTP message
    error = gMiMgr[cPcieVdm].miMctpOps.send(&gMiMgr[cPcieVdm].miMctpOps, &sendMsg, cUnkown_Cmd);
    if (cEcNoError != error)
    {
        Debug_Log(cLogNvmeMI, cLogError, ("Mctp: Send Disc notify err 0x%x\n", error));
    }
}