// ============================================================================
//
// ==        Copyright (c) SSSTC Corporation  -  All rights reserved        ==
//
//  This computer program contains confidential and proprietary information,
//  and may NOT be reproduced or transmitted, in whole or in part, in any form,
//  or by any means electronic, mechanical, photo-optical, or otherwise, and
//  may NOT be translated into another language without the express written
//  permission from SSSTC Corporation.
//
// ==        Copyright (c) SSSTC Corporation  -  All rights reserved        ==
//
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
// #include "MemorySection.h"
// MODULE_SECTION_DRAM

#include "BuildPkg.h"
#include "TcgCommon.h"
#include "Tcg.h"
#include "NvmeAdminCommands.h"
#include "ExtraProcessorIpc.h"
#include "NvmeStatusCodes.h"
#include "SharedVarsSoc.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "ErrorCodes.h"
#include "SysInfo.h"
#include "SysInfoCommon.h"
#include "SysTypes.h"
#include "SysInfoTypes.h"
#include "FirmwareImage.h"
#include "FirmwareConfig.h"
#include "HalEhsmIrom.h"
#include "HalEhsmIromWrapper.h"
#include "HalEhsmMedia.h"
#include "HalNvmeQArb.h"
#include "Cache.h"
#include "CacheInc.h"
#include "DeviceProperty.h"
#include "MessageTypes.h"
#include "Ipc.h"
#include "Fde.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
DRAM_DATA sEnabledLockingTable      mLockingRangeTable[LOCKING_RANGE_CNT+1];
TraceLogTcg_t gTraceLogTcg;
// #include "FastSection.h"
/****** for speed up ******/
uint32_t      mTcgStatus;             //TCG status variable for others
uint16_t      mReadLockedStatus;      // b0=1: GlobalRange is Read-Locked, b1~b8=1: RangeN is Read-Locked.
uint16_t      mWriteLockedStatus;     // b0=1: GlobalRange is Write-Locked, b1~b8=1: RangeN is Write-Locked.
uint32_t      gRdTcgMBRbyNormalRdCmd = FALSE; //Non-TrustCmd read TcgMBR area, 1-> Non-TrustCmd,  0->TrustCmd
uint32_t      gRangeCnt = 0;
uint32_t      gTcgMsgOpCode;
uint8_t       gTcgInitStat = FALSE;

uint8_t*      gTcgHstTxRxBuf = NULL;
uint8_t*      gDataBuf = NULL;       // buffer for IF-RECV data block (packet), temp only...
uint8_t*      gDecBuf = NULL;
sCmdPkt*      mCmdPkt;
sSgUser       mSgUser;

sAtaCmd       mAtaCmd;        //stored trusted command parameter
extern tSI_PAYLOAD         *smSysInfoM7;
// extern CacheManager_t*     gCacheMgr;

//OpalWrapKey Definition
#define KW_OPAL_SIZE                (sizeof(G3.b.mOpalWrapKEK) / sizeof(sWrappedOpalKey))
__ALIGNED(8) U32         OpalKDF[8];

__ALIGNED(16) sRawKey RawKey[LOCKING_RANGE_CNT + 1];
#ifdef CO_SUPPORT_KEY_WRAP
__ALIGNED(8) uint32_t WrapKEK[8];
__ALIGNED(8) uint32_t WrapIV[4];
__ALIGNED(8) uint32_t WrapPara[4];
__ALIGNED(8) uint32_t WrapKeyOut[20];
__ALIGNED(8) uint32_t WrapIVOut[4];
#endif


__ALIGNED(8) sDataStoreAddr    mDataStoreAddr[DSTBL_MAX_NUM];
__ALIGNED(8) tTCG_CMD_STATE    gTcgCmdState;
__ALIGNED(8) sTcg2RWtaskInfo   _mTcg2RWtaskInfo_bak;

__ALIGNED(8) sSessionManager mSessionManager;

uint32_t    SendHostSectorCnt;   //bytecnt for NVMe
uint8_t     statusCode[3];       //status code list for method encoding (core 3.2.4.2)

uint32_t    ploadLen;            //payload length in the subpacket
uint16_t    iPload;              //index for payload access
__ALIGNED(8) uint16_t    iDataBuf;            //index (pointer) for gDataBuf
uint16_t    rcvCmdPktLen;        //cmdPktLen for IF-RECV

uint16_t    tgtComID = 0x0000;   //tgtComID from IF-Send, for MS eDrive requirement...

bool        bControlSession;     //InvokingUID should be Session Manager only...
bool        bKeyChanged = FALSE;

// TCG global variables for Access Control
UID64       invokingUID, methodUID;   //InvokingID and MethodID from payload
U64         getAclAclUid;             //from AccessControl

bool    G1MtableChanged     = FALSE;        // group1  Mtable
bool    G2MtableChanged     = FALSE;        // group2  Mtable
bool    G3MtableChanged     = FALSE;        // group3  Mtable
bool    G4MBRChanged        = FALSE;        // group4  MBR
bool    G6DataStoreChanged  = FALSE;        // group6  Data Store
bool    LockingTabChanged   = FALSE;        // range start or range length of locking table was changed
bool    TableError          = FALSE;
bool    bLockingRangeChanged = FALSE;        // range start or range length of locking table was changed
bool    gEnableTCGTest      = FALSE;

uint32_t* pMbrModifyBmp = NULL;

#ifdef CO_SUPPORT_KEY_WRAP
bool         gRawKeyUpdate;
uint8_t      gRawKeyUpdateRange;
#endif
bool         Tcg_RdWrProcessing;     //TCG RD/WR NAND processing

uint32_t     mPOutLength;            // copied from pTcgMsg->tcg.length
uint32_t     mPInLength;             // copied from pTcgMsg->tcg.length
uint32_t     mPCLength;              //P_OUT Payload Content Length (B0~B3)
uint16_t     siloIdxCmd;             //HiByte: Index, LoByte: Cmd, this parameter is also used to identify whether the Silo command is processing or not!!
uint16_t     SiloComID;
uint8_t      b1667Probed;
uint8_t      m1667Status;
uint8_t      mHandleComIDRequest;    //for ProtocolID=2
uint8_t      mHandleComIDResponse;

char    preformat_id_string[16];

uint16_t     TcgPageEccCount;
U32     gTcgG4Defects, gTcgG5Defects;
PVOID   gTcgTmpBuf = NULL;

__ALIGNED(16) U8 tcgKEK[32];  // KEK for TcgTbl
#ifdef FTL_FORWARD_CLOSE
uint16_t TCG_FTLReqFirstCloseBlk;
#endif

//  Parameters: EP7 AplSecureModule
uint32_t *bcmBuf;
uint32_t *bcmTmpBuf1;
uint32_t *bcmTmpBuf2;
uint32_t *bcmTmpBuf3;

// PBKDF2
__ALIGNED(8) U32 dU[8];
__ALIGNED(8) U32 dR[8];

// KDF
// AplsmInput[] and AplsmDigest[] should be replaced by dU[] and dR[] ??
__ALIGNED(8) U8 AplsmInput[64];
__ALIGNED(8) U8 AplsmDigest[32];

#if (_GENERATION_ == GENERATION_VAIL_B0)
__ALIGNED(8) U8 KDFFixedInput[] = "SSSTC Enterprise SSD B0";
#else
__ALIGNED(8) U8 KDFFixedInput[] = "SSSTC Enterprise SSD Others";
#endif

typedef struct AplSM_MAESRangeInfo_t
{
    uint32_t Range;
    uint32_t WrEn;
    uint32_t RdEn;
    uint32_t RngBypass;
    uint32_t RngValid;
    uint32_t lbaL;
    uint32_t lbaH;
    uint32_t lbaCountL;
    uint32_t lbaCountH;
    uint32_t KeySize;
} AplSM_MAESRangeInfo_t;

typedef struct AplSM_MAESKeyInfo_t
{
    uint32_t Range;
    uint32_t AesKey[8];
    uint32_t XtsKey[8];
    uint32_t IV[4];
    uint32_t KeySize;
} AplSM_MAESKeyInfo_t;

uint8_t gBcmInitStat = FALSE;

__ALIGNED(4) AplSM_MAESRangeInfo_t AES_RangeInfo;
__ALIGNED(4) AplSM_MAESKeyInfo_t   AES_KeyInfo;

// following is for Properties
// H2TP properties data struct configuration
char strMaxComPktSz[]=      "MaxComPacketSize";
char strMaxRespComPktSz[]=  "MaxResponseComPacketSize";
char strMaxPktSz[]=         "MaxPacketSize";
char strMaxIndTknSz[]=      "MaxIndTokenSize";
char strMaxPkt[]=           "MaxPackets";
char strMaxSubPkt[]=        "MaxSubpackets";
char strMaxMtd[]=           "MaxMethods";
char strMaxSess[]=          "MaxSessions";
char strAuth[]=             "MaxAuthentications";
char strTranLmt[]=          "MaxTransactionLimit";
char strDefSessTmOut[]=     "DefSessionTimeout";
//char str11[]=               "MaxReadSessions";
//char str12[]=               "MaxAggTokenSize";

//char str13[]=               "MaxSessionTimeout";
//char str14[]=               "MinSessionTimeout";
//char str15[]=               "DefTransTimeout";
//char str16[]=               "MaxTransTimeout";
//char str17[]=               "MinTransTimeout";
//char str18[]=               "MaxComIDTime";
char strContTkn[]=          "ContinuedTokens";
char strSeqNum[]=           "SequenceNumbers";
char strAckNak[]=           "AckNak";
char strAsync[]=            "Asynchronous";
//char str23[]=               "MaxSessionTimeout";
//char str24[]=               "MinSessionTimeout";

sProperties mHostProperties[HostPropertiesCnt]=
{
    {strMaxComPktSz,    HOST_MAX_COMPKT_SZ},    //MaxComPacketSize
    {strMaxPktSz,       HOST_MAX_PKT_SZ},       //MaxPacketSize
    {strMaxIndTknSz,    HOST_MAX_INDTKN_SZ},    //MaxIndTokenSize
    {strMaxPkt,         1},                     //MaxPackets
    {strMaxSubPkt,      1},                     //MaxSubpackets
    {strMaxMtd,         1},                     //MaxMethods
};

sProperties mTperProperties[TperPropertiesCnt]=
{
    {strMaxComPktSz,    MAX_COMPKT_SZ},         //MaxComPacketSize
    {strMaxRespComPktSz, MAX_COMPKT_SZ},
    {strMaxPktSz,       MAX_PKT_SZ},            //MaxPacketSize
    {strMaxIndTknSz,    MAX_INDTKN_SZ},         //MaxIndTokenSize
    {strMaxPkt,         1},                     //MaxPackets
    {strMaxSubPkt,      1},                     //MaxSubpackets
    {strMaxMtd,         1},                     //MaxMethods
    {strContTkn,        0},
    {strSeqNum,         0},
    {strAckNak,         0},
    {strAsync,          0},
    {strMaxSess,        1},
    {strAuth,           2},
    {strTranLmt,        1},
    {strDefSessTmOut,   0},
};

sAxsCtrl_TblObj*   pAxsCtrlTbl;
sColPrty*  pInvColPty;          // ColPty address for the Invoking Table, for "Method_Set()"
U8*   pInvokingTbl;             // address for Invoking TcgTbl
struct {
    U64   aclUid;
    U8    aceColumns[ACE_COLUMNS_CNT];
} aclBackup[ACCESSCTRL_ACL_CNT];

sWrTypeAdjustment cWrTypeAdjustment[]= \
{ \
    {0x00000008,ATOM_UID},      //ACE
    {0x00000009,ATOM_INT},      //Authority
    {0x0000000B,ATOM_BYTES},    //C_PIN
    {0x00000802,ATOM_INT},      //Locking
    {0x00000803,ATOM_INT},      //MBRControl
    {0x00000804,ATOM_BYTES},    //MBR
    {0x00001001,ATOM_BYTES},    //Data Store
    {0x00000201,ATOM_INT}       //TPerInfo
};

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Codes: EP7 Tcg, TcgCore, TcgMedia...
//-----------------------------------------------------------------------------
DRAM_CODE void Tcg_ShareVarInit(void)
{
    MEM_CLR(&tcgSiShVar               , sizeof(tcgShareVar_t));

    gTcgHstTxRxBuf   = (uint8_t*) DDR_AllocBuffer("TCG transfer buffer",    (TCG_BUF_LEN + 4096),                   8);
    gDataBuf         = (uint8_t*) DDR_AllocBuffer("TCG data buffer",        TCG_BUF_LEN,                            8); // buffer for IF-RECV data block (packet), temp only...
    mCmdPkt          = (sCmdPkt*) DDR_AllocBuffer("TCG cmd pkt",            sizeof(sCmdPkt),                        8);
    gTcgTmpBuf       = (void*)    DDR_AllocBuffer("TCG buffer for methods", TCG_GENERAL_BUF_SIZE,                   512);     // allocate 1MB for TCG using
    bcmBuf           = (uint32_t*)DDR_AllocBuffer("BCM APL buffer",         BCM_BUF_DWSZ,                           16);
    bcmTmpBuf1       = (uint32_t*)DDR_AllocBuffer("BCM buffer1",            0x400,                                  16);
    bcmTmpBuf2       = (uint32_t*)DDR_AllocBuffer("BCM buffer2",            0x400,                                  16);
    bcmTmpBuf3       = (uint32_t*)DDR_AllocBuffer("BCM buffer3",            0x400,                                  16);
    pMbrModifyBmp    = (uint32_t*)DDR_AllocBuffer("pMbrModifyBmp",          TCG_MBRDS_BMP_LEN * sizeof(uint32_t),   8);

    MEM_CLR(pMbrModifyBmp, TCG_MBRDS_BMP_LEN * sizeof(uint32_t));

    // smOtfTcgBakData.InitStat      = FALSE;
    tcgSiShVar.TableError         = FALSE;
    tcgSiShVar.TrimReq            = FALSE;
    tcgSiShVar.FED_RstCacheRegen  = FALSE;
    tcgSiShVar.pHstTxRxBuf        = (uint32_t*)gTcgHstTxRxBuf; // tcg transfer buffer for host
    tcgSiShVar.pLockingRangeTable = (sEnabledLockingTable*)mLockingRangeTable;
}

// void Tcg_Init(void)
DRAM_CODE void Tcg_OneTimeInit(void)
{
    bool          bTimeout = false;
    Mrvl_WaitUntil((CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutSysInfo) && CHK_INIT_BMP(CPU_FUNC_ADMIN_MAIN, cInitBmpAdmNsInt)), 80 * 1000 * 1000, &bTimeout);
    if (bTimeout)
    {
        TCG_PRINTF("Extra Init TO\n");
        // SharedVarsSoc_Dump();
        // ASSERT(FALSE);
    }

    TCG_PRINTF("Tcg_OneTimeInit\n");
    Tcg_ShareVarInit();

    tcgSiShVar.TableError = TcgSyInCkDataIntegrity();

    if (tcgSiShVar.TableError)
    {
        #if 1//((TCG_FS_PSID) && (_CUSTOMER_ != CUSTOMER_RD) && (_CUSTOMER_ != CUSTOMER_DQ))   // For MP firmware, if there is no PSID Backup, Tcginit Reture Error
            if (smSysInfoM7->d.MPInfo.d.TagPSID != SI_TAG_TCG)
            {
                TCG_PRINTF("TagPSID|%X != SI_TAG_TCG|%X\n", smSysInfoM7->d.MPInfo.d.TagPSID, SI_TAG_TCG);
                tcgSiShVar.mTcgStatus = TCG_TBL_ERR;
                // return cEcError;
            }
        #endif

        TcgPreformat(TRUE);

        #if TCG_FS_PSID
            if (smSysInfoM7->d.MPInfo.d.TagPSID == SI_TAG_TCG)
            {
                MEM_COPY(G1.b.mAdmCPin_Tbl.val[CPIN_PSID_IDX].cPin.cPin_val, smSysInfoM7->d.MPInfo.d.PSID, CPIN_LENGTH + CPIN_SALT_LEN);
                SyIn_Synchronize(SI_AREA_SECURITY, SYSINFO_WRITE, SI_SYNC_BY_TCG, NULL, NULL, TRUE);
            }
        #endif
    }

    Tcg_Init();

    #if TCG_FS_PSID
        if (smSysInfoM7->d.MPInfo.d.TagPSID != SI_TAG_TCG)
        {
            if (IsMsidCompare(CPIN_PSID_IDX) == zNG)   // PSID exist on G1 table (PSID != MSID)
            {
                TCG_PRINTF("IsMsidCompare(CPIN_PSID_IDX) == zNG\n");
                MEM_COPY(smSysInfoM7->d.MPInfo.d.PSID, G1.b.mAdmCPin_Tbl.val[CPIN_PSID_IDX].cPin.cPin_val, CPIN_LENGTH + CPIN_SALT_LEN); // Copy PSID to MP_Info
                smSysInfoM7->d.MPInfo.d.TagPSID = SI_TAG_TCG;
                SyIn_Synchronize(SI_AREA_MISC | SI_AREA_NOR, SYSINFO_WRITE, SI_SYNC_BY_TCG, NULL, NULL, TRUE);
            }
        }
    #endif
}

DRAM_CODE void Tcg_Init(void)
{
    TCG_PRINTF("%s\n", __FUNCTION__);
    FirmwareConfig_t *pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    InitBootMode_t initMode = pFwCfg->bootMode;

    // --------Initial Tcg Device Type--------*
    #if (_GENERATION_ == GENERATION_VAIL_B0)
        tcgSiMisc.d.devType = TCG_DEVICE_TYPE;
    #else
        // when model is defined by EEPROM
        if ((tcgSiMisc.d.devType != TCG_SSC_EDRIVE)
         && (tcgSiMisc.d.devType != TCG_SSC_OPAL)
         && (tcgSiMisc.d.devType != TCG_SSC_PYRITE))
        {
            tcgSiMisc.d.devType = TCG_DEVICE_TYPE;
            // Initial to edriver if there is no identify tcg driver
        }
    #endif

    TCG_PRINTF("DevType|%2X\n", tcgSiMisc.d.devType);

    // --------Initial Tcg Device Type--------&

    TcgMedia_GetKEK();

    gTcgCmdState = ST_AWAIT_IF_SEND;
    mSessionManager.SPSessionID = BASE_SPSESSION_ID - 1;    //0x1001
    Tcg_ResetSessionManager();

    mHandleComIDRequest     = 0x00;

    #if _TCG_ == TCG_EDRV
        //b1667Probed = 0x00;
        tcgSiShVar.siloIdxCmd  = 0x00;
        tcgSiShVar.SiloComID   = BASE_COMID; //0x00;     // eDrive won't call GetSiloCap to get ComID @ Power-On
    #endif

    // TCG_TBL_IN_SYIN
    // First Time Write c Table to sysinfo
    if ((tcgSiMisc.d.cId == 0) && (tcgSiMisc.d.cVer == 0))
    {
        //cj: why not check c-table directly?
        TCG_PRINTF("WriteDefaultTable\n");
        MEM_CLR(&smSysInfoM7->d.Security.d.TcgcTbl, sizeof(tSI_TCG_TBL));
        MEM_CLR(&smSysInfoM7->d.Security.d.TcgmTbl, sizeof(tSI_TCG_TBL));
        //cj: clear m-Table too?

        // Gen Salt and PBKDF2 for SID/PSID
        // Change Ctbl's init content
        Tcg_ClearSaltTblGenSalt();

        TcgMedia_SyInWriteTable(TCG_SYIN_ALL, TRUE);
        TcgSyInTableFlush();
    }

    // build TCG table -----------------
    if (IsG1G2G3AllBlank())
    {
        TCG_PRINTF("IsG1G2G3AllBlank() == TRUE\n");        //TCG_NewTable: copy ctbl 2 mtbl
        TcgMedia_SyInReadTable(TCG_SYIN_ALL, TRUE);

        #if CO_SUPPORT_AES
            TcgChangeKey(0);    // generate GRange Key only
        #endif

        TcgMedia_SyInWriteTable(TCG_SYIN_ALL, FALSE);
        TcgSyInTableFlush();

        TCG_WriteLAA(0x0, 0x0, NULL, 0xF, TCG_TEMP_DS_CLEAR|TCG_TEMP_MBR_CLEAR|TCG_DS_CLEAR|TCG_MBR_CLEAR, TRUE);
    }
    else
    {
        TCG_PRINTF("IsG1G2G3AllBlank() == FALSE\n");

        if (IsG1G2G3OneOfBlank())
        {
            tcgSiShVar.TableError = TRUE;
        }
        else
        {   // Fetch M-Table:
            TcgMedia_SyInReadTable(TCG_SYIN_ALL, FALSE);
        }
    }

    // check TcgTbl version first, if the version doesnot match, skip AesKey Initialization.
    if (tcgSiShVar.TableError)
    {
        tcgSiShVar.mTcgStatus = TCG_TBL_ERR;
        TCG_PRINTF("TCGTableErr G1bnk|%X G2bnk|%X G3bnk|%X\n", IsG1Blank(), IsG2Blank(), IsG3Blank());
    }
    else
    {
        if (ChkDefaultTblPattern())
        {
        // not matched, AES should be disabled!!
            tcgSiShVar.mTcgStatus = TCG_TBL_ERR;
            tcgSiShVar.TableError = TRUE;
        }
        else
        {
            tcgSiShVar.mTcgStatus = 0;

            if (G1.b.mAdmSP_Tbl.val[SP_LOCKING_IDX].lifeCycle == manufactured)
            {
                tcgSiShVar.mTcgStatus |= TCG_ACTIVATED;
            }

            if (initMode == cInitBootFwUpdated)
            {
                TcgBridgeRoutine(BROP_FWUPDATE_RESTORE);
                // EP3 todo: need to add "TcgBackupVar2EEP()" in MonCmd Reboot
            }
            else
            {
                CPinTbl_Reset();

                // Locking Table Initialization
                MbrCtrlTbl_Reset(PowerCycle);   // G3.b.mLckMbrCtrl_Tbl.val[0].done should be zero after power on reset. (POWER CYCLE)
                LockingTbl_Reset(PowerCycle);   // LckLocking_Tbl "PowerOnReset"
            }

            SingleUser_Update();
            DataStoreAddr_Update();

            #if CO_SUPPORT_KEY_WRAP
            #if CO_SUPPORT_AES
                for (U8 range = 0; range < LOCKING_RANGE_CNT + 1; range++)
                {
                    TcgUpdateRawKey(range);
                }
                TCG_PRINTF("Update Raw Key done\n");
            #endif
            #endif

            LockingRangeTable_Update(); // Update ranges, keys, and Read/Write LockedTable for Media Read/Write control
        }
    }

    ClearMtableChangedFlag();
    bLockingRangeChanged = FALSE;

    #ifdef _TCG_RESET_PSID
        // Copy H-mac (MSID 2 PSID)
        Tcg_GenPBKDF(G1.b.mAdmCPin_Tbl.val[CPIN_PSID_IDX].cPin.cPin_val, CPIN_MSID_LEN, &G1.b.mAdmCPin_Tbl.val[CPIN_PSID_IDX].cPin);

        // TCG_TBL_IN_SYIN
        TcgMedia_SyInWriteTable(TCG_SYIN_G1, FALSE);
        TcgSyInTableFlush();
        TCG_PRINTF("Rst PSID OK\n");
    #endif

    //Method_Debug_Revert();
    #ifdef _TCG_LAB_RESCUE_ONLY
        // to Lock any rd & wr in rescue mode
        U8 i;
        for (i = 0; i <= LOCKING_RANGE_CNT; i++)
        {
            mLockingRangeTable[i].writeLocked=1;
            mLockingRangeTable[i].readLocked=1;
        }
        TCG_PRINTF("!!Watch out, Locked all ranges _TCG_LAB_RESCUE_ONLY\n");
    #endif

    smOtfTcgBakData.InitStat = TRUE;
}

DRAM_CODE BOOL TcgSyInCkDataIntegrity(void)
{
    // --------Check PreFormat Tag--------*
    TCG_PRINTF("TcgNorEepIdx|%X\n", tcgSiMisc.d.eepProgIdx);
    if (strcmp((char *)tcgSiMisc.d.preformatId, PREFORMAT_END_TAG) != 0)
    {
        TCG_PRINTF("preformatId|%s\n", tcgSiMisc.d.preformatId);
        return TRUE;
    }
    // --------Check PreFormat Tag--------&

    return FALSE;
}

DRAM_CODE void Tcg_SecurityCmd(IpcAdminCmdEntry_t* pTcgMsg)
{
    IpcAdminStatusEntry_t pEntry = {0};
    uint32_t  result = 0;
    Error_t error = cEcNoError;
    if(pTcgMsg->tcg.length == 0)
    {
        pEntry.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY); //cEcRxFisSize;
        return;
    }
    // TCG_PRINTF("%s| \n", __FUNCTION__);

    result = Tcg_TperProcessing(pTcgMsg);

    if(result != STS_TPER_SUCCESS)
    {
        gTraceLogTcg.tperResult = result;
        gTraceLogTcg.errorState = TPER_PROCESSING_DONE;
        TRACELOG_RECORD_INFO(cTrSecTcg, &gTraceLogTcg, sizeof(TraceLogTcg_t));

        TCG_PRINTF("TCG Err|%02x\n", result);
        switch(result)
        {
            case STS_TPER_SYNC_PROTOCOL_VIOLATION:
                pEntry.error = Nvme_MakeGenericCommandErrorCode(cCommandSequenceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                break;
            default:
                pEntry.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                break;
        }
    }
    pEntry.security.length  = pTcgMsg->tcg.length;
    pEntry.pCallBackState   = pTcgMsg->pCallBackState;
    pEntry.state            = TRUE;

    do
    {
        error = Extra_SendSyncMsg(cExAd_SqAdCmd, &pEntry, sizeof(IpcAdminStatusEntry_t));
    } while (error != cEcNoError);
}

//
// Tcg_TperProcessing() is splitted from original Tcg_SecurityCmd() due to 1667 requirement.
//
// It will handle TCG defined IF-SEND/IF-RECV commands, and return TCG command processing
// result according to the 1667 definition.
//
// For host payload from IF-SEND, if it is 1667 (0xEE) protocol, then it is transferred in
// SiloCmdProcessing() and the TCG ComPkt is decoded here with 0x20 byte offset (1667 header size).
//
// For TPer response data (for IF-RECV), if it is 1667 (0xEE) protocol, then it is encoded with
// 0x20 byte offset.
DRAM_CODE uint16_t Tcg_TperProcessing(IpcAdminCmdEntry_t* pTcgMsg)   //mtCMDQ_ENTRY *psNewCmdQentry)
{
    uint16_t result = STS_TPER_SUCCESS;

    TCG_PRINTF("%s OP|%02X PID|%02X len|%04X ComID|%04X tgtComID|%4X gTcgCmdState|%d bControlSession|%D pTcgMsg addr|%x\n",__FUNCTION__, pTcgMsg->tcg.opCode, pTcgMsg->tcg.protocolID, pTcgMsg->tcg.length, pTcgMsg->tcg.comID, tgtComID, gTcgCmdState, bControlSession, &pTcgMsg);
    if (pTcgMsg->tcg.opCode == cExtraOpTcgReceive)
    {
        // TCG_PRINTF("=> TCG CMD=%02X PID=%02X ByteCnt=%04X ComID=%04X gTcgCmdState=%02X\n",pTcgMsg->tcg.opCode, pTcgMsg->tcg.protocolID, pTcgMsg->tcg.length, pTcgMsg->tcg.comID, gTcgCmdState);

        if(pTcgMsg->tcg.length == 0)
            return STS_TPER_OTHER_INVALID_CMD_PARAM; //STS_1667_INV_TCG_COMID;

        MEM_SET(gTcgHstTxRxBuf, 0x00, (TCG_BUF_LEN + 4096));   //clear send buffer

        if(pTcgMsg->tcg.protocolID == 0x01)
        {
            if(pTcgMsg->tcg.comID == 0x0001)
            {   // Level0 discovery
                //put response data to ATA buffer directly...

                Level0_Discovery(gTcgHstTxRxBuf);

                if(tgtComID == 0x0001) // SEND-RECV pair
                {
                    D_PRINTF("gTcgCmdState set to ST_AWAIT_IF_SEND\n");
                    gTcgCmdState = ST_AWAIT_IF_SEND;
                }

                return STS_TPER_SUCCESS;
            }
            //else if(pTcgMsg->tcg.comID!=BASE_COMID)
            else if(pTcgMsg->tcg.comID != tgtComID)
            {
                //psNewCmdQentry->mErrorCode=mEC_INV_COMMAND;
                return STS_TPER_OTHER_INVALID_CMD_PARAM; //STS_1667_INV_TCG_COMID;
            }

            //TODO: if gTcgCmdState=ST_AWAIT_IF_SEND, return "no further data"
        }
        else if(pTcgMsg->tcg.protocolID == 0x00)
        { // check ATA8
            if(pTcgMsg->tcg.comID == 0x0000)
            {   // Supported Protocols...
                //put response data to ATA buffer directly...
                Supported_Security_Protocol(gTcgHstTxRxBuf);

                //gTcgCmdState = ST_AWAIT_IF_RECV;
                return STS_TPER_SUCCESS;
            }
            else if(pTcgMsg->tcg.comID == 0x0001)
            {   // Certificate Data... no data

                //gTcgCmdState = ST_AWAIT_IF_RECV;
                return STS_TPER_SUCCESS;  //STS_1667_INV_TCG_COMID;
            }
            else
                return STS_TPER_OTHER_INVALID_CMD_PARAM;    //STS_1667_INV_TCG_COMID;

        }
        else if(pTcgMsg->tcg.protocolID == 0x02)
        { //TODO?
            if((pTcgMsg->tcg.comID == BASE_COMID) && (pTcgMsg->tcg.length))  //(pTcgMsg->tcg.length==1)??
            {
                HandleComIDResponse(gTcgHstTxRxBuf, pTcgMsg);     //deal with STACK_RESET only, Core 3.3.4.7.5
                return STS_TPER_SUCCESS;
            }
            else
            { // GetComID, not supported
                TCG_PRINTF("ComID not supported %4X\n", pTcgMsg->tcg.comID);
                return STS_TPER_OTHER_INVALID_CMD_PARAM;    //STS_1667_INV_TCG_COMID;
            }
        }
        else
        { //ProtocolID!=0,1,2
            TCG_PRINTF("PID not supported %2X %4X\n",pTcgMsg->tcg.protocolID, pTcgMsg->tcg.comID);

            return STS_TPER_INVALID_SEC_PID_PARAM;    //STS_1667_INV_TCG_COMID;
        }
    }
    else
    { // pTcgMsg->tcg.opCode==ATA_TRUSTED_SEND || ATA_TRUSTED_SEND_DMA

        // TCG_PRINTF("=> TCG CMD=%02X PID=%02X ByteCnt=%04X ComID=%04X gTcgCmdState=%02X\n",pTcgMsg->tcg.opCode, pTcgMsg->tcg.protocolID, pTcgMsg->tcg.length, pTcgMsg->tcg.comID, gTcgCmdState);

        if(pTcgMsg->tcg.protocolID == 0x02)
        {
            if((pTcgMsg->tcg.comID == BASE_COMID) && (pTcgMsg->tcg.length))  //(pTcgMsg->tcg.length==1)??
            { //deal with STACK_RESET only, Core 3.3.4.7.5
                HandleComIDRequest(gTcgHstTxRxBuf);
            }
            else if((pTcgMsg->tcg.comID == 0x0004) && pTcgMsg->tcg.length)
            { //TPer reset, Opal2 3.2.3
                if(TcgTperReset() == FALSE)
                    return STS_TPER_OTHER_INVALID_CMD_PARAM;  //STS_1667_INV_TCG_COMID;
            }
#if CO_SUPPORT_BLOCK_SID_AUTH
            else if((pTcgMsg->tcg.comID == 0x0005) && pTcgMsg->tcg.length)
            {
                if(TcgBlkSIDAuthentication(gTcgHstTxRxBuf)!=STS_SUCCESS)
                    return STS_TPER_OTHER_INVALID_CMD_PARAM;  //STS_1667_INV_PARAMETER;
            }
#endif
            else
                return STS_TPER_OTHER_INVALID_CMD_PARAM;      //STS_1667_INV_TCG_COMID;

            return STS_TPER_SUCCESS;

        }
        else if(gTcgCmdState == ST_AWAIT_IF_RECV)
        {
            if(pTcgMsg->tcg.length)
            {
                TCG_PRINTF("Error: STS_TPER_SYNC_PROTOCOL_VIOLATION\n");
                return STS_TPER_SYNC_PROTOCOL_VIOLATION;        //STS_1667_TCG_SYNC_VIOLATION
            }
        }
        else if((pTcgMsg->tcg.length == 0) || (pTcgMsg->tcg.length > MAX_COMPKT_SZ))   //add one sector for eDrive  //(MAX_COMPKT_SZ/512)))
        {
            if(siloIdxCmd)  //1667 protocol
            {
                if(pTcgMsg->tcg.length > (MAX_COMPKT_SZ+512)) //cj test only
                {
                    TCG_PRINTF("!!NG SC\n");
                    return STS_TPER_INVALID_TX_PARAM_SEND;
                }
            }
            else   //TCG2.0 non-eDriver
            {
                TCG_PRINTF("!!NG SC\n");
                return  STS_TPER_INVALID_TX_PARAM_SEND; //STS_1667_INV_TCG_COMID;
            }
        }
        else if(pTcgMsg->tcg.protocolID != 0x01)
        {
            TCG_PRINTF("!!NG PID\n");
            return STS_TPER_INVALID_SEC_PID_PARAM;      //STS_1667_INV_TCG_COMID;
        }
        else if(pTcgMsg->tcg.comID == 0x0001)
        { //Level0_Discovery for IF-Send: do nothing
            // HostTx2TcgBuf(pHcmdQ, gTcgHstTxRxBuf);
            TCG_PRINTF("IF-Send Level 0 Discovery\n");
            tgtComID = 0x0001;
            gTcgCmdState = ST_AWAIT_IF_RECV;
            return STS_TPER_SUCCESS;
        }
        else if(pTcgMsg->tcg.comID != BASE_COMID)
        {
            TCG_PRINTF("!!NG ComID\n");
            return STS_TPER_OTHER_INVALID_CMD_PARAM;    //STS_1667_INV_TCG_COMID;
        }

        tgtComID = BASE_COMID;
    }

    //ProtocolID==1 for the following state processing :
    switch(gTcgCmdState){
        case ST_AWAIT_IF_SEND:
            // TCG_PRINTF("ST_AWAIT_IF_SEND\n");
            if(pTcgMsg->tcg.opCode==cExtraOpTcgSend)
            {
                // Get data from host and store in ATACmdBuf
                // HostTx2TcgBuf(pTcgMsg, gTcgHstTxRxBuf);

                gTcgCmdState = ST_PROCESSING;
            }
            else
            { //ATA_TRUSTED_RECEIVE
                TcgCmdPkt4NoData();
                MEM_COPY(gTcgHstTxRxBuf, gDataBuf, TCG_BUF_LEN);    //sector count?
                break;
            }
        case ST_PROCESSING:
            // TCG_PRINTF("ST_PROCESSING\n");
            result = TcgCmdPktParser(gTcgHstTxRxBuf, pTcgMsg);

            if(result== STS_SESSION_ABORT)
            {
                //soutb3(0x5C, 0xFE, 0x32);   //!!NG:...

                Tcg_ResetSessionManager();
                TcgAbortSession();

                gTcgCmdState = ST_AWAIT_IF_RECV;
                break;
            }
            else if(result == STS_STAY_IN_IF_SEND)
            {
                //soutb3(0x5C, 0xFE, 0x33);   //!!NG:...
                gTcgCmdState = ST_AWAIT_IF_SEND;
                break;
            }

            //prepare CmdPacket in dataBuffer[] (for IF-RECV)
            TcgCmdPkt4Response();

            if(result != STS_SUCCESS)
            {
                gDataBuf[iDataBuf++] = TOK_STARTLIST;
                gDataBuf[iDataBuf++] = TOK_ENDLIST;
                gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

                //add status to reponse buffer and update length
                statusCode[0] = result;
                statusCode[1] = 0;
                statusCode[2] = 0;
                TcgRespPktUpdate(TRUE);

                gTcgCmdState = ST_AWAIT_IF_RECV;
                break;
            }

            //Decode the payload, process the data, and prepare the response payload ...
            //  ex: SessionManager, SP, Table processing ...
            result = Tcg_StreamDecode();
            //soutw(result);
            if(result == STS_STAY_IN_IF_SEND)
            {
                TCG_PRINTF("!!NG: StreamDecode NG -> Stay in IF-SEND\n");
                gTcgCmdState = ST_AWAIT_IF_SEND;
                break;
            }

            if(result == STS_SESSION_ABORT)
            { //prepare payload for "Close Session"
                TCG_PRINTF("!!NG: StreamDecode NG -> Abort Session\n");
                Tcg_ResetSessionManager();
                TcgAbortSession();
            }
            else if(result == STS_RESPONSE_OVERFLOW)
            {
                TcgCmdPkt4Response();
                gDataBuf[iDataBuf++] = TOK_STARTLIST;
                gDataBuf[iDataBuf++] = TOK_ENDLIST;
                gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

                //add status to reponse buffer and update length
                statusCode[0] = result;
                statusCode[1] = 0;
                statusCode[2] = 0;
                TcgRespPktUpdate(TRUE);
            }
            TCG_PRINTF("gTcgCmdState = ST_AWAIT_IF_RECV, ST_PROCESSING done\n");
            gTcgCmdState = ST_AWAIT_IF_RECV;
            break;

        case ST_AWAIT_IF_RECV:
            // TCG_PRINTF("ST_AWAIT_IF_RECV\n");
            if(pTcgMsg->tcg.opCode == cExtraOpTcgReceive)
            { //if(IF-RECV is able to retrieve the entire response resulting from the IF-SEND ...

                //if xfer length is not enough...
                if(pTcgMsg->tcg.length < rcvCmdPktLen)
                {
                    MEM_COPY(gTcgHstTxRxBuf, gDataBuf, 8);
                    gTcgHstTxRxBuf[10] = HiByte(rcvCmdPktLen);    //OutstandingData
                    gTcgHstTxRxBuf[11] = LoByte(rcvCmdPktLen);

                    gTcgHstTxRxBuf[14] = HiByte(rcvCmdPktLen);    //MinTransfer
                    gTcgHstTxRxBuf[15] = LoByte(rcvCmdPktLen);

                    gTcgCmdState = ST_AWAIT_IF_RECV;
                    break;
                }

                //put response data to ATA buffer...
                MEM_COPY(gTcgHstTxRxBuf, gDataBuf, TCG_BUF_LEN);    //sector count?

                gTcgCmdState = ST_AWAIT_IF_SEND;
            }
            else
            { //ATA_TRUSTED_SEND
                //error, still need to get data from host and store in ATACmdBuf!!
                /* mHostClrIntrStatus(m_tHBI_INT_bits_fwXferDone);
                            mHostSetBitAtMode (m_tHOST_BUS_INTERFACE_ATmode0_bits_writeDir);

                            // get the packet from host
                            mHostSetTaskFileReg(mTF_CYL_LOW_REG, 1);    // program sector counts
                            mHostSetTaskFileReg(mTF_CYL_HIGH_REG, 0x0); // program rd or wr direction, in this case, it is write
                            xferdone = 0;

                            // set up the buffer link list
                            bufAddr = mBfrGetBufferAdrsFromCPUdirectAccessAdrs((mtUP_ADDRESS)&ATACmdBuf);
                            mBfrForHost(bufAddr, 1, 0, mWRITE_OP);
                            mHBIsetCxsbFwReqNonQDataXfer(1, 0, mWRITE_OP, FALSE);
                            while (xferdone != 1)
                            {
                                if (mCurrentSystemState() != mPOWER_UP_STATE)
                                {
                                    return -1;
                                }
                                mKrnlWaitForEvents(0);              // let others have the CPU while I am waiting
                            }     */
            }
            break;
        default:
            break;
    }
    return STS_TPER_SUCCESS; // zOK;
}

DRAM_CODE void Tcg_ProcAdminCmd(IpcAdminCmdEntry_t* pTcgMsg)
{
    IpcAdminStatusEntry_t IpcAdminMsg = {0};
    Error_t error = cEcNoError;

    // Error_t error = TcgProcHostMsgTbl[pTcgMsg->tcg.subOpCode](pTcgMsg);

    IpcAdminMsg.opcode = pTcgMsg->tcg.param[0];
    IpcAdminMsg.error  = error;

    if(Extra_SendSyncMsg(cExAd_SqTcgCmd, &IpcAdminMsg, sizeof(IpcAdminStatusEntry_t))) TCG_PRINTF("no ipcc\n",__FUNCTION__);

    TCG_PRINTF("%s op|%d subOp|%d err|%x\n",__FUNCTION__, pTcgMsg->tcg.param[0], pTcgMsg->tcg.subOpCode, IpcAdminMsg.error);
}

// check if the atom header is "byte sequence" type or not
// [OUT] *length: the length of the byte sequence
DRAM_CODE U16 AtomDecoding_ByteHdr(U32* length)
{
    U16 result;
    U8  byte;
    U8  errCode = 0x00;  //no error
    for (;;)
    {
        if (iPload >= mCmdPkt->mSubPktFmt.length)
        {
            errCode = 0x10;
            result = STS_SESSION_ABORT;
            goto ChkByte_Err;
        }

        byte = mCmdPkt->payload[iPload++];
        if (byte != 0xff)
            break;
    }

    if ((byte & 0x80) == 0x00)
    {  // Tiny Atom
        errCode = 0x20;
        result = STS_INVALID_PARAMETER;
        goto ChkByte_Err;
    }
    else if ((byte & 0xC0) == 0x80)
    { // Short Atom, 0-15 bytes of data
        if (byte & 0x20)
        { // byte sequence
            if (byte & 0x10)
            { // TODO: continued into another atom
                errCode = 0x40;
                result = STS_INVALID_PARAMETER;
                goto ChkByte_Err;
            }

            *length = byte & 0x0f;
        }
        else
        {
            // integer
            errCode = 0x50;
            result = STS_INVALID_PARAMETER;
            goto ChkByte_Err;
        }
    }
    else if ((byte & 0xE0) == 0xC0)
    {
        // Medium Atom: 1-2047 bytes
        if (byte & 0x10)
        {
            // byte sequence
            if (byte & 0x08)
            {
                // TODO: Continued into another atom
                errCode = 0x70;
                result = STS_INVALID_PARAMETER;
                goto ChkByte_Err;
            }

            *length = (byte & 0x07) * 0x100 + mCmdPkt->payload[iPload++];
        }
        else
        {
            // integer
            errCode = 0x80;
            result = STS_INVALID_PARAMETER;
            goto ChkByte_Err;
        }
    }
    else if ((byte & 0xFC) == 0xe0)
    {
        // Long Atom
        if (byte & 0x02)
        {
            // byte sequence
            U32 tmp32;

            if (byte & 0x01)
            {
                // TODO: Continued into another atom
                errCode = 0x90;
                result = STS_INVALID_PARAMETER;
                goto ChkByte_Err;
            }

            tmp32 = mCmdPkt->payload[iPload++];
            tmp32 = tmp32 * 0x100 + mCmdPkt->payload[iPload++];
            tmp32 = tmp32 * 0x100 + mCmdPkt->payload[iPload++];
            *length = tmp32;
        }
        else
        {
            errCode = 0xA0;
            result = STS_INVALID_PARAMETER;
            goto ChkByte_Err;
        }
    }
    else
    {
        errCode = 0xB0;    // unknow Token
        result = STS_INVALID_PARAMETER;
        goto ChkByte_Err;
    }
    return STS_SUCCESS;
ChkByte_Err:
    TCG_PRINTF("AtomDecoding err %2X\n", errCode);
    return result;
}

// Atom Decoding, only accept "Byte" and the byte length must be "8"
// output the result (U64) to *data
DRAM_CODE U16 AtomDecoding_Uid2(U8* data)
{
    U8 j;
    U16 result;
    U32 len = 0;

    result = AtomDecoding_ByteHdr(&len);
    if ((result != STS_SUCCESS) || (len != sizeof(U64)))
        return result;

    for (j = 8; j>0; j--)
        *(data + j - 1) = mCmdPkt->payload[iPload++];

    return STS_SUCCESS;
}

// Atom Decoding, only accept "Byte" and the byte length must be "4"
// Output the result (U32) to data
DRAM_CODE U16 AtomDecoding_HUid2(U8* data)
{
    U8 j;
    U16 result;
    U32 len = 0;

    result = AtomDecoding_ByteHdr(&len);
    if ((result != STS_SUCCESS) || (len != 4))
        return result;

    for (j = 4; j>0; j--)
        *(data + j - 1) = mCmdPkt->payload[iPload++];

    return STS_SUCCESS;
}

//
//Atom Decoding for unsigned integer
//    *data: integer buffer for output
//  datalen: buffer length
//
//  Return STS_INVALID_PARAMETER if the sizeof(unsigned integer) > buffer size (datalen)
//
DRAM_CODE U16 AtomDecoding_Uint(U8 *data, U32 dataLen)
{
    U32 j, len = 0;
    U8 byte, err;

    for (;;)
    {
        if (iPload >= mCmdPkt->mSubPktFmt.length)
        {
            err = 0x10;
            goto AtomDecoding_Uint_Abort;
        }

        byte = mCmdPkt->payload[iPload++];
        if (byte != 0xff)
            break;
    }

    for (j = 0; j < dataLen; j++)
        data[j] = 0;

    if (byte < 64)
    {  //Tiny atom, 0~63
        data[0] = byte;
        return STS_SUCCESS;
    }
    else if ((byte & 0xF0) == 0x80)
    { //Short Atom, unsigned integer
        len = byte & 0x0f;
    }
    else if ((byte & 0xF8) == 0xc0)
    { //Medium Atom, unsigned integer
        HiByte(LoWord(len)) = byte & 0x07;
        LoByte(LoWord(len)) = mCmdPkt->payload[iPload++];
    }
    else if (byte == 0xe0)
    {  //Long Atom, unsigned integer
        LoByte(HiWord(len)) = mCmdPkt->payload[iPload++];
        HiByte(LoWord(len)) = mCmdPkt->payload[iPload++];
        LoByte(LoWord(len)) = mCmdPkt->payload[iPload++];
    }
    else
    { // unknow Token
        err = 0x20;
        goto AtomDecoding_Uint_Abort;
    }

    if (len == 0)
    {
        err = 0x30;
        goto AtomDecoding_Uint_Err2;
    }

    if (len > dataLen)
    { // check if the data outside the buffer are all zero
        for (j = 0; j < (len - dataLen); j++)
        {
            if (mCmdPkt->payload[iPload++] != 0)
            {
                byte = 0x50;
                goto AtomDecoding_Uint_Err2;
            }
        }
        len = dataLen;
    }

    for (j = len; j > 0; j--)
        data[j - 1] = mCmdPkt->payload[iPload++];

    return STS_SUCCESS;

AtomDecoding_Uint_Abort:
    TCG_PRINTF("AtomDecoding_UInt Abt: %2X\n", err);
    return STS_SESSION_ABORT;

AtomDecoding_Uint_Err2:
    TCG_PRINTF("AtomDecoding_UInt Err: %2X\n", err);
    return STS_INVALID_PARAMETER;
}

// skip Empty Token (0xff), and return the next non-empty payload
// (iPload will be updated to the non-empty payload)
DRAM_CODE U8 ChkToken(void)
{
    U8 data;
    for (;;)
    {
        data = mCmdPkt->payload[iPload++];
        if (data != 0xff)
            return data;

        if (iPload > mCmdPkt->mSubPktFmt.length)
            return 0xff;    //NG
    }
}

// Encode the Byte Sequence into Atom (Core 3.2.2.3.1)
// This function will only encode the Atom Header and write it directly to "gDataBuf[iDataBuf++]".
//
// Return the Byte Count written to gDataBuf[].
DRAM_CODE int AtomEncoding_ByteHdr(U32 length)
{
    //Byte Sequence,  write Header only
    if (length <= 15)
    { //Short Atom, length=0~15
        gDataBuf[iDataBuf++] = 0xA0 + (U8)length;
        return 1;
    }
    else if (length <= 2047)
    { //Medium Atom
        gDataBuf[iDataBuf++] = 0xD0 + HiByte(LoWord(length));
        gDataBuf[iDataBuf++] = LoByte(LoWord(length));
        return 2;
    }
    else
    { //Long Atom
        gDataBuf[iDataBuf++] = 0xE2;
        gDataBuf[iDataBuf++] = LoByte(HiWord(length));
        gDataBuf[iDataBuf++] = HiByte(LoWord(length));
        gDataBuf[iDataBuf++] = LoByte(LoWord(length));
        return 4;
    }
}

DRAM_CODE int AtomEncoding_ByteSeq(U8* data, U32 len)
{
    int cnt = AtomEncoding_ByteHdr(len);

    for (U32 i32 = 0; i32 < len; i32++) //UID
        gDataBuf[iDataBuf++] = data[i32];
    return (cnt + len);
}

// Ex: encodes a U64 integer to the byte sequence on gDataBuf[]
DRAM_CODE int AtomEncoding_Int2Byte(U8* data, U32 byteSize)
{
    int cnt = AtomEncoding_ByteHdr(byteSize);

    for (U32 i32 = 1; i32 <= byteSize; i32++) //UID
        gDataBuf[iDataBuf++] = data[byteSize - i32];
    return (cnt + byteSize);
}

//
// Encode the Integer Value into Atom
//
// This function will encode the Atom Header + Data, and write them directly to "gDataBuf[iDataBuf++]".
// It only deals with the unsigned value.
//
// Return the Byte Count written to gDataBuf[].
DRAM_CODE int AtomEncoding_Integer(U8 *data, U8 size)
{
    //Integer value,  write Header + data
    U8 i;

    for (i = size; i > 0; i--)
    {
        if (*(data + i - 1) != 0)
            break;
    }

    size = i;

    if (size <= 1)
    {
        if (*data <= 63) //Tiny Atom 0~63
            gDataBuf[iDataBuf++] = *data;
        else
        {
            gDataBuf[iDataBuf++] = 0x81;
            gDataBuf[iDataBuf++] = *data;
        }
    }
    else if (size <= 15)
    { //size>=2, <=15
      //Short Atom, length=0~15
        gDataBuf[iDataBuf++] = 0x80 + size;

        for (i = size; i>0; i--)
            gDataBuf[iDataBuf++] = *(data + i - 1);
    }
    else
        return zNG;

    return zOK;
}
/***********************************************************
 *TcgMethodStatus4Response(void):
 *
 *  dataBuffer for IF-RECV
 *  1. Add the Method Status List
 *  2. Update the payload length
 *
 *  return 0 if no error.
 ***********************************************************/
DRAM_CODE U16 TcgRespPktUpdate(U8 addStatus)
{
    U16 j;
    TCG_PRINTF("%s ", __FUNCTION__);

    //add Method Status List
    if (addStatus == TRUE)
    { //No method status fo CloseSession
        //Status list
        gDataBuf[iDataBuf++] = TOK_STARTLIST;    //0xF0
        gDataBuf[iDataBuf++] = statusCode[0];    //Status: OK, TODO: update error code here...
        gDataBuf[iDataBuf++] = statusCode[1];
        gDataBuf[iDataBuf++] = statusCode[2];
        gDataBuf[iDataBuf++] = TOK_ENDLIST;      //0xF1
    }

    iDataBuf -= 56;
    gDataBuf[52] = 0x00;          //SubPacket length, padding is not included
    gDataBuf[53] = 0x00;
    gDataBuf[54] = (U8)(iDataBuf / 256);
    gDataBuf[55] = (U8)(iDataBuf);

    j = iDataBuf % 4;
    if (j)
        j = 4 - j;

    iDataBuf += j + 12;           //Packet length, padding is included
    gDataBuf[40] = 0x00;
    gDataBuf[41] = 0x00;
    gDataBuf[42] = (U8)(iDataBuf / 256);
    gDataBuf[43] = (U8)(iDataBuf);

    iDataBuf += 24;               //ComPacket length, padding is included
    gDataBuf[16] = 0x00;
    gDataBuf[17] = 0x00;
    gDataBuf[18] = (U8)(iDataBuf / 256);
    gDataBuf[19] = (U8)(iDataBuf);

    rcvCmdPktLen = iDataBuf + 20;

    if (iDataBuf > mHostProperties[1].val)   //hostMaxPacketSize)
    {
        D_PRINTF("pktSz > MaxPktSz %4X %X\n", rcvCmdPktLen, mHostProperties[1].val);
        return  STS_RESPONSE_OVERFLOW;
    }

    if (rcvCmdPktLen > mHostProperties[0].val)   //hostMaxComPacketSize)
    {
        D_PRINTF("pktSz > MaxComPktSz %4X %X\n", rcvCmdPktLen, mHostProperties[0].val);
        return  STS_RESPONSE_OVERFLOW;
    }

    if ((U32)(iDataBuf-36) > mHostProperties[2].val)   //hostIndTokenSize)
    {
        D_PRINTF("indTokenSz > MaxPktSz %4X %X\n", rcvCmdPktLen, mHostProperties[2].val);
        return  STS_SESSION_ABORT;  //STS_RESPONSE_OVERFLOW;
    }
    D_PRINTF("success\n");
    return STS_SUCCESS;
}

/***********************************************************
* Decode and process Method invoked at SessionManager layer
* return 0 if success
***********************************************************/
DRAM_CODE U16 Tcg_InvokingSessionManager(void)
{
    U64 uid;
    U32 j;
    U16 result = STS_SUCCESS;
    U8 byte, errCode = 0;
    // Invoking UID: Session Manager
    switch (methodUID.all)
    {
        case SM_MTD_PROPERTIES:
            result = H2TP_Properties();
            return result;
        case SM_MTD_STARTSESSION:
            TCG_PRINTF("<<< Start Session...\n");
            if (mSessionManager.state == SESSION_START)
            {   /* session already started, error */
                if (bControlSession)
                {
                    errCode = 0x02;   result = STS_NO_SESSIONS_AVAILABLE;
                }
                else
                {
                    errCode = 0x04;   result = STS_NOT_AUTHORIZED;
                }

                goto SYNC_REPLY;
            }

            // TODO: clear session manager first
            // ref: Core3.2.4.1, Parameters
            //1. Start List token
            if ((byte = ChkToken()) != TOK_STARTLIST)
            {
                errCode = 0x10; result=STS_STAY_IN_IF_SEND; goto MNG_EXIT;
            }

            //2. Required parameters: HostSessionID:uint, SPID:uid, write:bool
            if (AtomDecoding_Uint((U8*)&mSessionManager.hostSessionID, sizeof(mSessionManager.hostSessionID)) != STS_SUCCESS)
            {
                errCode = 0x12; result = STS_STAY_IN_IF_SEND;   goto MNG_EXIT;
            }

            if (AtomDecoding_Uid2(mSessionManager.SPID.bytes) != STS_SUCCESS)
            {
                errCode=0x14;   result = STS_STAY_IN_IF_SEND;   goto MNG_EXIT;
            }

            if ((mSessionManager.SPID.all != UID_SP_ADMIN) && (mSessionManager.SPID.all != UID_SP_LOCKING))
            {
                errCode = 0x18; result = STS_INVALID_PARAMETER; goto SYNC_REPLY;
            }

            if (mSessionManager.SPID.all == UID_SP_LOCKING)
            {
                if (G1.b.mAdmSP_Tbl.val[SP_LOCKING_IDX].lifeCycle != manufactured)
                { //inactive
                    TCG_PRINTF("!!NG: Not Activate Yet\n");
                    errCode = 0x1A; result = STS_INVALID_PARAMETER;
                    goto SYNC_REPLY;
                }
            }

            //Write-enabled bit
            if (AtomDecoding_Uint(&mSessionManager.write, sizeof(mSessionManager.write)) != STS_SUCCESS)
            {
                errCode = 0x20; result = STS_STAY_IN_IF_SEND;   goto MNG_EXIT;
            }

            if ((mSessionManager.write != 0x00) && (mSessionManager.write != 0x01))
            {
                errCode = 0x22; result = STS_INVALID_PARAMETER; goto SYNC_REPLY;
            }

            //3. Optional parameters, must be in order: [0]HostSessionID=byte, [3]HostSigningAuthority=uid
            mSessionManager.HtSgnAuthority.all = UID_AUTHORITY_ANYBODY;
            mSessionManager.HtChallenge[0] = 0;

            if ((byte = ChkToken()) == TOK_STARTNAME) // 3.1 Start Name token
            {
                //while (iPload<ploadLen)
                // 3.2 encoded name, 3.3 encoded value, 3.4 End Name token

                // Check Tiny Token
                if (AtomDecoding_Uint(&byte, sizeof(byte)) != STS_SUCCESS)
                {
                    errCode = 0x24;
                    result  = STS_INVALID_PARAMETER;       //need to check ...
                    goto SYNC_REPLY;
                }

                if (byte == 0x00)
                { // HostChallenge
                    U32 len;

                    result = AtomDecoding_ByteHdr(&len);
                    if (result == STS_SUCCESS)
                    {
                        if (len > CPIN_LENGTH)
                        {
                            result = STS_INVALID_PARAMETER;       //need to check ...
                            goto SYNC_REPLY;
                        }

                        MEM_CLR(mSessionManager.HtChallenge, sizeof(mSessionManager.HtChallenge));
                        mSessionManager.HtChallenge[0] = (U8)len;
                        for (j = 0; j < len; j++)
                            mSessionManager.HtChallenge[j + 1] = mCmdPkt->payload[iPload++];

                        if (ChkToken() != TOK_ENDNAME)
                        {
                            errCode = 0x30; result = STS_STAY_IN_IF_SEND;   goto MNG_EXIT;
                        }

                        if (ChkToken() != TOK_STARTNAME)
                            goto END_LIST;

                        if (AtomDecoding_Uint(&byte, sizeof(byte)) != STS_SUCCESS)
                        {
                            errCode = 0x32; result = STS_INVALID_PARAMETER; goto SYNC_REPLY;    //need to check ...

                        }
                    }
                }

                if (byte == 0x03)
                {//HostSigningAuthority
                    if (AtomDecoding_Uid2(mSessionManager.HtSgnAuthority.bytes) != STS_SUCCESS)
                    {
                        errCode = 0x34; result = STS_STAY_IN_IF_SEND; goto MNG_EXIT;
                    }

                    if (ChkToken() != TOK_ENDNAME)
                    {
                        errCode = 0x36; result = STS_STAY_IN_IF_SEND; goto MNG_EXIT;
                    }

                    // Get EndList
                    byte = ChkToken();
                    if (byte == TOK_STARTNAME)
                    { //more optional parameters..., A6-3-4-2-1(3)
                        errCode = 0x38; result = STS_INVALID_PARAMETER; goto SYNC_REPLY;
                    }
                }
                else
                {
                    //more optional parameters...
                    errCode=0x3A;   result = STS_INVALID_PARAMETER; goto END_LIST;
                }
            }
END_LIST:
            if (byte != TOK_ENDLIST)
            {
                errCode = 0x40; result = STS_STAY_IN_IF_SEND;   goto MNG_EXIT;
            }

            //4. End of Data token
            if (ChkToken() != TOK_ENDOFDATA)
            {
                errCode = 0x42; result = STS_STAY_IN_IF_SEND;   goto MNG_EXIT;
            }

            //5. Status Code list
            result = ChkMethodStatus();
            if (result == STS_SESSION_ABORT)
            {
                errCode = 0x44; result  = STS_STAY_IN_IF_SEND;  goto MNG_EXIT;  //Control Session, A6-3-8-6-1
            }

            TCG_PRINTF("... SP:%02X AUTH:%08X\n",(U8)mSessionManager.SPID.all, (U32)mSessionManager.HtSgnAuthority.all);

            if (result == STS_SUCCESS)
            { //papyload check ok, check authority...  prepare SyncSession data
            #if (TCG_FS_PSID == FALSE)  // PSID is not supported!!
                if (mSessionManager.HtSgnAuthority.all == UID_AUTHORITY_PSID)
                    result = STS_NOT_AUTHORIZED;
                else
            #endif
            #if TCG_FS_BLOCK_SID_AUTH
                if ((tcgSiShVar.mTcgStatus & SID_BLOCKED) && (mSessionManager.HtSgnAuthority.all == UID_AUTHORITY_SID))
                    result = STS_NOT_AUTHORIZED;
                else
            #endif
                result = HostSigningAuthorityCheck();
                if (result == STS_SUCCESS)
                { // SessionStart OK!
                    mSessionManager.state=SESSION_START;
                    mSessionManager.SPSessionID += 1;   //start from 0x1001;   //assigned by device, add 1 per session start-up ok

                    TCG_PRINTF("Sync Session %04X\n", mSessionManager.SPSessionID);
                    //result =  STS_SUCCESS;
            #if CO_SUPPORT_KEY_WRAP
            #if CO_SUPPORT_AES
                    if (mSessionManager.SPID.all == UID_SP_LOCKING)
                    {
                        if (TCG_ACT_IN_OPAL())
                        {
                            TcgOpalUnWrapKEK(&mSessionManager.HtChallenge[1], mSessionManager.HtChallenge[0], mSessionManager.HtSgnAuthority.dw[0]);
                        }
                        else if (TCG_ACT_IN_ALL_SU())
                        {
                            Get_KeyWrap_KEK(&mSessionManager.HtChallenge[1], mSessionManager.HtChallenge[0], SingleUserGetRange(mSessionManager.HtSgnAuthority.all), WrapKEK, FALSE);
                        }
                    }
            #endif
            #endif
                }
                else
                { // authority check NG!
                    TCG_PRINTF("!!NG: AuthorityCheck %04X\n", result);
                    //errCode=0x10;
                    //result = STS_INVALID_PARAMETER;
                }
            }

SYNC_REPLY:

        //prepare payload: SyncSession data
        gDataBuf [iDataBuf++] = TOK_CALL;
        AtomEncoding_Int2Byte(invokingUID.bytes, sizeof(U64));

        uid = SM_MTD_SYNCSESSION;
        AtomEncoding_Int2Byte((U8*)&uid, sizeof(U64));

        gDataBuf[iDataBuf++] = TOK_STARTLIST;

        gDataBuf[iDataBuf++] = 0x84; //short atom
        gDataBuf[iDataBuf++] = HiByte(HiWord(mSessionManager.hostSessionID));
        gDataBuf[iDataBuf++] = LoByte(HiWord(mSessionManager.hostSessionID));
        gDataBuf[iDataBuf++] = HiByte(LoWord(mSessionManager.hostSessionID));
        gDataBuf[iDataBuf++] = LoByte(LoWord(mSessionManager.hostSessionID));

        if (result == STS_SUCCESS)
        {
            gDataBuf[iDataBuf++] = 0x84; //short atom
            gDataBuf[iDataBuf++] = HiByte(HiWord(mSessionManager.SPSessionID));
            gDataBuf[iDataBuf++] = LoByte(HiWord(mSessionManager.SPSessionID));
            gDataBuf[iDataBuf++] = HiByte(LoWord(mSessionManager.SPSessionID));
            gDataBuf[iDataBuf++] = LoByte(LoWord(mSessionManager.SPSessionID));
        }
        else
            gDataBuf[iDataBuf++] = 0x00;

        gDataBuf[iDataBuf++] = TOK_ENDLIST;
        gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

MNG_EXIT:
        if (errCode)
        {
            TCG_PRINTF("!!NG: SessionManager %02X\n", errCode);
        }
        return result;

        default:
            return  STS_STAY_IN_IF_SEND;
    }
}

DRAM_CODE void ClearMtableChangedFlag(void)
{
    G1MtableChanged     = FALSE;
    G2MtableChanged     = FALSE;
    G3MtableChanged     = FALSE;
    G4MBRChanged        = FALSE;
    G6DataStoreChanged  = FALSE;
#if CO_SUPPORT_KEY_WRAP
    gRawKeyUpdate       = FALSE;
#endif

    MEM_CLR(pMbrModifyBmp, TCG_MBRDS_BMP_LEN * sizeof(uint32_t));
}

/***********************************************************
 *  Tcg_InvokingTcgTable(void)
 *  TCG Table Method decodes and processes
 *  return 0 if success
***********************************************************/
DRAM_CODE uint16_t Tcg_InvokingTcgTable(void)
{
    BOOL  invIdIsFound = FALSE;
    U16   result = STS_SUCCESS;
    int   status;

    if (methodUID.all != UID_METHODID_GETACL)
    {
        //1. AccessControl checking, get ACL here
        status = TcgAccessControlCheck();   // (&invIdIsFound);
        if (status == zNG)
        {
            return STS_NOT_AUTHORIZED;   //0x01  // DM Script v7.0, InvID or MtdID not found!
        }

        //2. ACE BooleanExpr checking
        if (mSessionManager.SPID.all == UID_SP_ADMIN)
        {
            status = AdminAceBooleanExprChk(TRUE);
        }
        else
        {
            status = LockingAceBooleanExprChk(TRUE);
        }
        TCG_PRINTF("AceBoolExpChk|%2X\n", status);
        if (status == zNG)
        {
            if (methodUID.all != UID_METHODID_GET)     // test cases 3.1.5
                return STS_NOT_AUTHORIZED;   //0x01
            else
            {
                gDataBuf[iDataBuf++] = TOK_STARTLIST;
                gDataBuf[iDataBuf++] = TOK_ENDLIST;
                gDataBuf[iDataBuf++] = TOK_ENDOFDATA;
                return STS_SUCCESS;
            }
        }
    }
    //3. Authority checking
    //result=AdminAuthorityCheck();
    //if (result == zNG) return zNG;

    gTraceLogTcg.methodID   = methodUID.all;
    gTraceLogTcg.invokingID = invokingUID.all;
    TRACELOG_RECORD_INFO(cTrSecTcg, &gTraceLogTcg, sizeof(TraceLogTcg_t));

    //4. Method Operation (decode the parameters, then do the required action!)
    switch (methodUID.all)
    {
        case UID_METHODID_NEXT:
            result = Method_Next();
            break;

        case UID_METHODID_GETACL:
            result = Method_GetACL();
            break;
        #if CO_SUPPORT_AES
        case UID_METHODID_GENKEY:   // LockingSP only
            result = Method_GenKey();
            break;
        #endif
        case UID_METHODID_REVERTSP:  // LockingSP only
            result = Method_RevertSP();
            break;
        case UID_METHODID_GET:
            result = Method_Get();
            break;
        case UID_METHODID_SET:
            if (mSessionManager.write == 0x00)   // check write bit in start session payload
            {
                return STS_INVALID_METHOD;
            }

            result = Method_Set();
            if (result == STS_SUCCESS)
            {
                if (mSessionManager.transactionState == TRNSCTN_IDLE)
                {
                    Tcg_WriteMtable2NAND();

                    #if CO_SUPPORT_KEY_WRAP
                    #if CO_SUPPORT_AES
                        if (gRawKeyUpdate)   // entire ranges are at single user mode
                            TcgUpdateRawKey(gRawKeyUpdateRange);
                    #endif
                    #endif

                    ClearMtableChangedFlag();

                //cj tested [
                    if (U64_TO_U32_H(invokingUID.all) == U64_TO_U32_H(UID_LOCKING))
                    {
                        LockingRangeTable_Update();
                    }

                    if (U64_TO_U32_H(invokingUID.all) == U64_TO_U32_H(UID_MBRCONTROL))
                    {
                        if ((G3.b.mLckMbrCtrl_Tbl.val[0].enable == TRUE) && (G3.b.mLckMbrCtrl_Tbl.val[0].done == FALSE))
                        {
                            tcgSiShVar.mTcgStatus |= MBR_SHADOW_MODE;
                            Tcg_MBRShadowModeSet(TRUE);
                        }
                        else
                        {
                            tcgSiShVar.mTcgStatus &= (~MBR_SHADOW_MODE);
                            Tcg_MBRShadowModeSet(FALSE);
                        }
                    }
                //]
                }
                    //else { //transcation active
                    //Core 3.3.7.3:
                    //    Changes made within a transaction SHALL be visible within that transaction.
                    // If the transaction is aborted, those changes SHALL be rolled back.
                    //    Changes that affect other aspects of the TPer (i.e. hardware settings) SHALL occur when associated
                    // changes are successfully committed.
                //} //transcation active
            }
            else
            {
                Tcg_ReadNAND2Mtable();
                ClearMtableChangedFlag();
            }
            break;

        case UID_METHODID_AUTHENTICATE:
            result = Method_Authenticate();
            break;

        case UID_METHODID_REVERT:  // AdminSP only
            result = Method_Revert();
            break;

        case UID_METHODID_ACTIVATE: // AdminSP only
            result = Method_Activate();
            break;

        case UID_METHODID_RANDOM:
            result = Method_Random();
            break;

    #if _TCG_ != TCG_PYRITE
        case UID_METHODID_REACTIVATE:  // LockingSP only
            result = Method_Reactivate();
            break;
        case UID_METHODID_ERASE:
            #if CO_SUPPORT_AES
            result = Method_Erase();
            #endif
            break;
    #endif
    }
    return result;
}

/***********************************************************
 *  Tcg_StreamDecode(void):
 *  Decode the subpacket payload here. See Core 3.2.4.2
 *  =>  Method Header + Parameters + Status
 *
 *  Payload is decoded from TOK_Call (0xF8) to MethodUID only in this subrourtine.
 *  The remaining payload decoding (TOK_STARTLIST, ...) should be followed by the
 *  corresponding function call.
 *
 *  Response Data (gDataBuf[]) should also be prepared here.
 *
 *  return 0 if no error.
 ***********************************************************/
DRAM_CODE uint16_t Tcg_StreamDecode(void)  //sCmdPkt*  mPkt)
{
    uint16_t result = STS_SUCCESS;
    uint8_t byte;
    U32 tmp32;
    TCG_PRINTF("%s ", __FUNCTION__);

    iPload = 0;   //reset payload index

    if (bControlSession)
    {
        //Session is not started => Control Session, only accept SMUID
        //Control Session, TSN/HSN=0x00, A6-3-1...
        byte = ChkToken();
        D_PRINTF("gets data from payload:%2x, index:%d, bControlSession = 1\n", byte, iPload-1);
        if (byte == TOK_CALL)
        {   //1. Call token, start of a method invocation...

            //2. check method header:
             // get Invoking UID
            if (AtomDecoding_Uid2(invokingUID.bytes) != STS_SUCCESS)
            {
                D_PRINTF("err result|0x10\n");
                return STS_STAY_IN_IF_SEND;
            }

            if (invokingUID.all != SMUID)
            {
                D_PRINTF("err result|0x20\n");
                return STS_STAY_IN_IF_SEND;
            }

            // get Method UID
            if (AtomDecoding_Uid2(methodUID.bytes) != STS_SUCCESS)
            {
                D_PRINTF("err result|0x30\n");
                return STS_STAY_IN_IF_SEND;
            }

            result = Tcg_InvokingSessionManager();
            if (result != STS_SUCCESS)
            {
                if (result & 0xff00)   // STS_SESSION_ABORT or STS_STAY_IN_IF_SEND
                {
                    D_PRINTF("err result|0x40\n");
                    return result;
                }

                //gDataBuf[iDataBuf++]=TOK_STARTLIST;   // remark for Wave's response on 1/18 2013 mail.
                //gDataBuf[iDataBuf++]=TOK_ENDLIST;
                //gDataBuf[iDataBuf++]=TOK_ENDOFDATA;
            }

            //add status to reponse buffer and update length
            statusCode[0] = (U8)result;
            statusCode[1] = 0;
            statusCode[2] = 0;
            TcgRespPktUpdate(TRUE);
            TCG_PRINTF("%s success\n", __FUNCTION__);
            return result;
        }
        else
        {
            D_PRINTF("err result|0x50\n");
            return STS_STAY_IN_IF_SEND;
        }
    }
    else
    {
        //TSN/HSN!=0x00, Session is started => Regular Session, A6-0-1...
        // 0. check Control Tokens first
        byte = ChkToken();
        D_PRINTF("gets data from payload:%2x, index:%d, bControlSession = 0\n", byte, iPload-1);
        if (byte == TOK_CALL)
        {
            //1. Call token, start of a method invocation...

            //2. check method header:
            // get Invoking UID
            if (AtomDecoding_Uid2(invokingUID.bytes) != STS_SUCCESS)
            {
                D_PRINTF("err result|0x60\n");
                result = STS_NOT_AUTHORIZED;
                goto UPDATE_STATUS;
            }

            // get Method UID
            if (AtomDecoding_Uid2(methodUID.bytes) != STS_SUCCESS)
            {
                D_PRINTF("err result|0x70\n");
                result = STS_NOT_AUTHORIZED;
                goto UPDATE_STATUS;
            }

            //3. parameters...
            //4. End of data
            //5. Status code list
            if (invokingUID.all == SMUID)
            { // Session Manager
                result = Tcg_InvokingSessionManager();
            }
            else
            {
                result = Tcg_InvokingTcgTable();
            }
UPDATE_STATUS:
            if (result != STS_SUCCESS)
            {
                if ((result == STS_SESSION_ABORT) || (result == STS_STAY_IN_IF_SEND))
                {
                    D_PRINTF("err result|0x80\n");
                    return result;
                }

                if (result == STS_SUCCESS_THEN_ABORT)
                {
                    //??? D10-3-3-1-1
                    Tcg_ResetSessionManager();
                    result = STS_SUCCESS;
                }

                if (result == STS_OVER_MAX_SUBPACKETS)
                {
                    D_PRINTF("err result|0x02\n");
                    return STS_SESSION_ABORT;
                }

                gDataBuf[iDataBuf++] = TOK_STARTLIST;   //cj: need these lines for RevertSP, 02/15/2013 // remark for Wave's response on 1/18 2013 mail.
                gDataBuf[iDataBuf++] = TOK_ENDLIST;
                gDataBuf[iDataBuf++] = TOK_ENDOFDATA;
            }
            //add status to reponse buffer and update length
            statusCode[0] = (U8)result;
            statusCode[1] = 0;
            statusCode[2] = 0;
            result = TcgRespPktUpdate(TRUE);
            TCG_PRINTF("%s success\n", __FUNCTION__);

            return result;
        }
        else if (byte == TOK_ENDOFSESSION)
        {
            //EOD, no status ...
            // for (j = 0; j < 3; j++)     mSessionManager.status[j] = mCmdPkt->payload[iPload++];
            {
                TCG_PRINTF("Close Session >>>\n");
                invokingUID.all = SMUID;
                methodUID.all   = SM_MTD_CLOSESESSION;

                Tcg_ResetSessionManager();

                //prepare payload
                gDataBuf[iDataBuf++] = TOK_ENDOFSESSION;
                TcgRespPktUpdate(FALSE);

                TCG_PRINTF("%s success\n", __FUNCTION__);
                return STS_SUCCESS;
            }
        }
        else if (byte == TOK_STARTTRANSACTION)
        {
            result = AtomDecoding_Uint((U8*)&tmp32, sizeof(tmp32));
            TCG_PRINTF("TransactionStart Status=%04X, State=%02X\n", result, mSessionManager.transactionState);
            if (result != STS_SUCCESS) // no status code
                return STS_SESSION_ABORT;

            if (mSessionManager.transactionState != TRNSCTN_IDLE)
                return STS_SESSION_ABORT;  // found Transaction token

            MEM_CLR(pMbrModifyBmp, TCG_MBRDS_BMP_LEN * sizeof(uint32_t));
            // Enable Transaction
            gDataBuf[iDataBuf++] = TOK_STARTTRANSACTION;
            gDataBuf[iDataBuf++] = 0;    // ok, for response Transaction status
            TcgRespPktUpdate(FALSE);
            mSessionManager.transactionState     = TRNSCTN_ACTIVE;
            bKeyChanged   = FALSE;
#if CO_SUPPORT_KEY_WRAP
            gRawKeyUpdate = FALSE;
#endif

            TCG_PRINTF("TransactionStart\n");
            return STS_SUCCESS;

        }
        else if (byte == TOK_ENDTRANSACTION)
        {
            result = AtomDecoding_Uint((U8*)&tmp32, sizeof(tmp32));
            TCG_PRINTF("TransactionEnd Status=%04X, State=%02X\n", result, mSessionManager.transactionState);
            if (result != STS_SUCCESS) //no status code
                return STS_SESSION_ABORT;

            if (mSessionManager.transactionState != TRNSCTN_ACTIVE)
                return STS_SESSION_ABORT;

            gDataBuf[iDataBuf++] = TOK_ENDTRANSACTION;

            if (tmp32 == 0)
            { //transaction commit
                TCG_PRINTF("TransactionEnd|Commit!\n");
                gDataBuf[iDataBuf++] = 0;

                if (bKeyChanged) // set TRUE only method_genkey and method_erase
                {
                    tcgSiShVar.FED_RstCacheRegen = TRUE;
                    #if CO_SUPPORT_KEY_WRAP
                    #if CO_SUPPORT_AES
                        // for method_genkey
                        if (gRawKeyUpdate) TcgUpdateWKey(gRawKeyUpdateRange);
                    #endif
                    #endif

                    bKeyChanged = FALSE;
                }

                Tcg_WriteMtable2NAND();

             #if CO_SUPPORT_KEY_WRAP
             #if CO_SUPPORT_AES
                 // for method_set, method_genkey, method_erase
                 if (gRawKeyUpdate) TcgUpdateRawKey(gRawKeyUpdateRange);
             #endif
             #endif

                if (G3MtableChanged)
                {
                    // D4-1-4-1-1: only update LockingRange after Transaction is done!
                    LockingRangeTable_Update(); // update AES key/range setting if changed.
                }

                ClearMtableChangedFlag();
                //D5-1-3-1-1
                if ((G3.b.mLckMbrCtrl_Tbl.val[0].enable == TRUE) && (G3.b.mLckMbrCtrl_Tbl.val[0].done == FALSE))
                {
                    tcgSiShVar.mTcgStatus |= MBR_SHADOW_MODE;
                    // Status_t status = cStatusSuccess;

                    Tcg_MBRShadowModeSet(TRUE);
                }
                else
                {
                    tcgSiShVar.mTcgStatus &= (~MBR_SHADOW_MODE);
                    // Status_t status = cStatusSuccess;

                    Tcg_MBRShadowModeSet(FALSE);
                }

                //D8-1-3-1-1
            }
            else //if (tmp32)
            { //transaction abort
                TCG_PRINTF("TransactionEnd|Abort!\n");
                gDataBuf[iDataBuf++] = 1;

                Tcg_ReadNAND2Mtable();

                #if CO_SUPPORT_KEY_WRAP
                #if CO_SUPPORT_AES
                if (bKeyChanged)
                {
                    // set TRUE only method_genkey and method_erase
                    // Use Old KEK to Unwrap Old WKey.
                    Get_KeyWrap_KEK((U8 *)&mSessionManager.HtChallenge[1], mSessionManager.HtChallenge[0], SingleUserGetRange(mSessionManager.HtSgnAuthority.all), WrapKEK, FALSE);
                    TcgUpdateRawKey(gRawKeyUpdateRange);
                }
                #endif
                #endif
                bKeyChanged = FALSE;

                ClearMtableChangedFlag();

                //mTcgStatus = 0;
                //if (G1.b.mAdmSP_Tbl.val[SP_LOCKING_IDX].lifeCycle == manufactured_inactive)
                //    mTcgStatus |= TCG_ACTIVATED;

                //if ((G3.b.mLckMbrCtrl_Tbl.val[0].enable == TRUE) && (G3.b.mLckMbrCtrl_Tbl.val[0].done == FALSE))
                //    mTcgStatus |= MBR_SHADOW_MODE;

                //LockingRangeTable_Update();
            }
            TcgRespPktUpdate(FALSE);
            mSessionManager.transactionState = TRNSCTN_IDLE;

            return STS_SUCCESS;
        }
        else
        {   //Invalid token, session abort! (Test Cases 3.1.5)
            return STS_SESSION_ABORT;
        }
        //return result;
    }

    TCG_PRINTF("%s success\n", __FUNCTION__);
    return  result;
}

DRAM_CODE void Tcg_MonCmd(MsgMon_t *pMsg)
{
    switch (pMsg->param[0])
    {
        case MON_TCG_TEST:
        {
        }
            break;

        case MON_TCG_DUMP_RANGE:
        {
            TCG_PRINTF("DUMP_RANGE\n");

            Status_t status;
            uint32_t rangeIdx;

            AesIpMode_t ipMode;
            status = BcmErom_MaesGetEncIpMode((uint32_t *)HalCpu_GetAxiAddr((uint64_t)&ipMode));
            if (status)
                D_PRINTF("Err 1, %d\n", status);
            else
                D_PRINTF("EncIpMode|%d\n", ipMode);

            status = BcmErom_MaesGetDecIpMode((uint32_t *)HalCpu_GetAxiAddr((uint64_t)&ipMode));
            if (status)
                D_PRINTF("Err 2, %d\n", status);
            else
                D_PRINTF("DecIpMode|%d\n", ipMode);

            for (rangeIdx = 0; rangeIdx <= LOCKING_RANGE_CNT; rangeIdx++)
            {
                D_PRINTF("\n --- rangeIdx|%d --- \n", rangeIdx);

                {
                    AesWriteEnable_t aesWrEnable;
                    AesReadEnable_t  aesRdEnable;
                    AesRangeBypass_t bypass;
                    AesRangeValid_t valid;

                    status = BcmErom_MaesGetRangeWriteEnable(rangeIdx, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)&aesWrEnable));
                    if (status)
                        D_PRINTF("Err|%d\n", status);

                    status = BcmErom_MaesGetRangeReadEnable(rangeIdx, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)&aesRdEnable));
                    if (status)
                        D_PRINTF("Err|%d\n", status);

                    status = BcmErom_MaesGetRangeBypass(rangeIdx, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)&bypass));
                    if (status)
                        D_PRINTF("Err|%d\n", status);

                    status = BcmErom_MaesGetRangeValid(rangeIdx, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)&valid));
                    if (status)
                        D_PRINTF("Err|%d\n", status);

                    D_PRINTF("WrEn|%d, RdEn|%d, bypass|%d, valid|%d\n", aesWrEnable, aesRdEnable, bypass, valid);
                }
                {
                    uint32_t lbaL;
                    uint32_t lbaH;
                    uint32_t lbaCountL;
                    uint32_t lbaCountH;
                    status = BcmErom_MaesGetLbaRange(rangeIdx,
                                    (uint32_t *)HalCpu_GetAxiAddr((uint64_t)&lbaL),
                                    (uint32_t *)HalCpu_GetAxiAddr((uint64_t)&lbaH),
                                    (uint32_t *)HalCpu_GetAxiAddr((uint64_t)&lbaCountL),
                                    (uint32_t *)HalCpu_GetAxiAddr((uint64_t)&lbaCountH));
                    if (status)
                        D_PRINTF("Err|%d\n", status);
                    else
                        D_PRINTF("lba|0x%08X_%08X, lbaCnt|0x%08X_%08X\n", lbaH, lbaL, lbaCountH, lbaCountL);
                }
                {
                    uint32_t bitSize;
                    status = BcmErom_MaesGetRangeKeySize(rangeIdx, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)&bitSize));
                    if (status)
                        D_PRINTF("Err|%d\n", status);
                    else
                        D_PRINTF("keyBitSize|%d\n", bitSize);

                    static uint32_t* pOutBuff = NULL;
                    if (pOutBuff == NULL)
                        pOutBuff = (uint32_t*)DDR_AllocBuffer("pOutBuff", 32, 16);

                    status = BcmErom_MaesGetKey(rangeIdx, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pOutBuff));
                    if (status)
                        D_PRINTF("Err|%d\n", status);
                    else
                    {
                        D_PRINTF("Key\n");
                        Debug_DumpMemU8((uint32_t) pOutBuff, 32);
                    }

                    status = BcmErom_MaesGetXtsKey(rangeIdx, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pOutBuff));
                    if (status)
                        D_PRINTF("Err|%d\n", status);
                    else
                    {
                        D_PRINTF("Xts\n");
                        Debug_DumpMemU8((uint32_t) pOutBuff, 32);
                    }


                    status = BcmErom_MaesGetIv(rangeIdx, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pOutBuff));
                    if (status)
                        D_PRINTF("Err|%d\n", status);
                    else
                    {
                        D_PRINTF("IV\n");
                        Debug_DumpMemU8((uint32_t) pOutBuff, 16);
                    }
                }
            }

            D_PRINTF("gRangeCnt|%d\n", gRangeCnt);
            DumpRangeInfo();
        }
            break;

        case MON_TCG_DUMP_TABLE:
        {
            uint32_t rangeIdx;
            for (rangeIdx = 0; rangeIdx <= LOCKING_RANGE_CNT; rangeIdx++)
            {
                TCG_PRINTF("rangeIdx|%d rangeNo|%d lbaS|%x %x lbaE|%x %x rl|%1x wl|%1x\n",
                    rangeIdx,
                    mLockingRangeTable[rangeIdx].rangeNo,
                    U64_TO_U32_H(mLockingRangeTable[rangeIdx].rangeStart),
                    U64_TO_U32_L(mLockingRangeTable[rangeIdx].rangeStart),
                    U64_TO_U32_H(mLockingRangeTable[rangeIdx].rangeEnd),
                    U64_TO_U32_L(mLockingRangeTable[rangeIdx].rangeEnd),
                    mLockingRangeTable[rangeIdx].readLocked,
                    mLockingRangeTable[rangeIdx].writeLocked
                );

            }
        }
            break;

        case MON_TCG_RNG_VALID_SET:
        {
            // tcg 3 0 1 1 1
            // tcg 3 0 1 0 1  => read:Disable

            TCG_PRINTF("RNG_VALID_SET\n");

            HalNvme_QArbEnable(false);

            uint32_t rangeID = pMsg->param[1];
            Status_t status = cStatusSuccess;

            AesWriteEnable_t wrEn = pMsg->param[2] ? cAesWriteEnable : cAesWriteDisable;
            AesReadEnable_t rdEn = pMsg->param[3] ? cAesReadEnable : cAesReadDisable;
            AesRangeValid_t validEn = pMsg->param[4] ? cAesRangeValid : cAesRangeInvalid;

            TCG_PRINTF("range|%d, wrEn|%d, rdEn|%d\n", rangeID, wrEn, rdEn);

            status = BcmErom_MaesSetRangeWriteEnable(rangeID, wrEn);
            if (status != cStatusSuccess)
            {
                TCG_PRINTF("BcmErom_MaesSetRangeWriteEnable|%d\n", status);
            }

            status = BcmErom_MaesSetRangeReadEnable(rangeID, rdEn);
            if (status != cStatusSuccess)
            {
                TCG_PRINTF("BcmErom_MaesSetRangeReadEnable|%d\n", status);
            }

            status = BcmErom_MaesSetRangeValid(rangeID, validEn);
            if (status != cStatusSuccess)
            {
                TCG_PRINTF("BcmErom_MaesSetRangeValid|%d\n", status);
            }

            HalNvme_QArbEnable(true);

            #if 1
            G3.b.mLckLocking_Tbl.val[pMsg->param[1] + 1].readLocked       = !rdEn;
            G3.b.mLckLocking_Tbl.val[pMsg->param[1] + 1].writeLocked      = !wrEn;
            LockingRangeTable_Update();
            #endif
        }
            break;

        case MON_TCG_SET_RANGE:
        {
            // tcg 4

            #include "DataEncryption.h"
            #include "RegNvmeDatm.h"

            __ALIGNED(8) uint32_t AES_XTS_DKey[8] = {
                0xc561a61e,
                0x0e3a948d,
                0x2fe40148,
                0x1447094b,
                0x8e9f7f9e,
                0xc7d0683e,
                0xbd105250,
                0x7c0e1a31,
            };

            __ALIGNED(8) uint32_t AES_XTS_TKey[8] = {
                0xfd3fe1d6,
                0x8d8d41f2,
                0x04c01119,
                0xa38da5cd,
                0xe2b719d6,
                0x581e14b9,
                0x39ea8e31,
                0x081bf42c,
            };

            __ALIGNED(8) uint32_t tweakValue[4] = {
                0x26d9f8ad,
                0xd24a4627,
                0x848e42f0,
                0x6475f8a9,
            };

            Status_t status = cStatusSuccess;
            uint32_t rangeID = 0;

            HalNvme_QArbEnable(false);

            /* ----------- RLUT range setting ----------- */
            // 1 local range + 1 global range
            status = BcmErom_MaesSetRlut(0, 0, 2);

            if (status != cStatusSuccess)
            {
                TCG_PRINTF("BcmErom_MaesSetRlut ret:%d\n", status);
            }

            /* ----------- Range 0 (Local Range)----------- */
            {
                TCG_PRINTF("-------- Set Range0 Key --------\n");

                status = BcmErom_MaesSetRangeKeySize(rangeID, 256);
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetRangeKeySize|%d\n", status);
                }

                // set Dkey
                TCG_PRINTF("Dkey:\n");
                Debug_DumpMemU8((U32)AES_XTS_DKey, sizeof(AES_XTS_DKey));
                status = BcmErom_MaesSetKey(rangeID, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)AES_XTS_DKey));
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetKey|%d\n", status);
                }

                // set TKey
                TCG_PRINTF("Tkey:\n");
                Debug_DumpMemU8((U32)AES_XTS_TKey, sizeof(AES_XTS_TKey));
                status = BcmErom_MaesSetXtsKey(rangeID, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)AES_XTS_TKey));
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetXtsKey|%d\n", status);
                }

                // set IV
                TCG_PRINTF("IV:\n");
                Debug_DumpMemU8((U32)tweakValue, sizeof(tweakValue));
                status = BcmErom_MaesSetIv(rangeID, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)tweakValue));
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetIv|%d\n", status);
                }


                TCG_PRINTF("-- Set Range0 MaesRangeTable --\n");
                status = BcmErom_MaesSetRangeBypass(rangeID, cAesOperate);
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetRangeBypass|%d\n", status);
                }

                status = BcmErom_MaesSetRangeWriteEnable(rangeID, cAesWriteEnable);
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetRangeWriteEnable|%d\n", status);
                }

                status = BcmErom_MaesSetRangeReadEnable(rangeID, cAesReadEnable);
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetRangeReadEnable|%d\n", status);
                }

                // Local Range
                #if 1
                uint64_t startLba = (uint64_t)(0x0080000000000000);
                uint64_t lbaCnt = (uint64_t) (0x40010);
                #else
                uint64_t startLba = (uint64_t)(0x0080000000000000);
                uint64_t lbaCnt = (uint64_t) (0x1000);
                #endif

                status = BcmErom_MaesSetLbaRange(rangeID,
                                                 U64_TO_U32_L(startLba),
                                                 U64_TO_U32_H(startLba),
                                                 U64_TO_U32_L(lbaCnt),
                                                 U64_TO_U32_H(lbaCnt));
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetLbaRange|%d\n", status);
                }

                status = BcmErom_MaesSetRangeValid(rangeID, cAesRangeValid);
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetRangeValid|%d\n", status);
                }
            }


            /* ----------- Range 1 (Global Range)----------- */
            {
                rangeID = 1;
                TCG_PRINTF("-------- Set Range1 Key --------\n");

                status = BcmErom_MaesSetRangeKeySize(rangeID, 256);
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetRangeKeySize|%d\n", status);
                }

                // set Dkey
                TCG_PRINTF("Dkey:\n");
                Debug_DumpMemU8((U32)AES_XTS_DKey, sizeof(AES_XTS_DKey));
                status = BcmErom_MaesSetKey(rangeID, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)AES_XTS_DKey));
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetKey|%d\n", status);
                }

                // set TKey
                TCG_PRINTF("Tkey:\n");
                Debug_DumpMemU8((U32)AES_XTS_TKey, sizeof(AES_XTS_TKey));
                status = BcmErom_MaesSetXtsKey(rangeID, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)AES_XTS_TKey));
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetXtsKey|%d\n", status);
                }

                // set IV
                TCG_PRINTF("IV:\n");
                Debug_DumpMemU8((U32)tweakValue, sizeof(tweakValue));
                status = BcmErom_MaesSetIv(rangeID, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)tweakValue));
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetIv|%d\n", status);
                }


                TCG_PRINTF("-- Set Range1 MaesRangeTable --\n");
                status = BcmErom_MaesSetRangeBypass(rangeID, cAesOperate);
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetRangeBypass|%d\n", status);
                }

                status = BcmErom_MaesSetRangeWriteEnable(rangeID, cAesWriteEnable);
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetRangeWriteEnable|%d\n", status);
                }

                status = BcmErom_MaesSetRangeReadEnable(rangeID, cAesReadEnable);
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetRangeReadEnable|%d\n", status);
                }

                // Global range
                #if 1
                status = BcmErom_MaesSetLbaRange(rangeID, 0x0, 0x0, 0xffffffff, 0xffffffff);
                #else
                if (pMsg->param[1] == 0)
                {
                    status = BcmErom_MaesSetLbaRange(rangeID, 0x0, 0x00800000, 0xffffffff, 0xffffffff);
                }
                else
                {
                    uint64_t lbaCnt = (uint64_t) (SYSINFO->d.NVMeData.d.testCapSize / 512);
                    status = BcmErom_MaesSetLbaRange(rangeID, 0x0, 0x00800000, U64_TO_U32_L(lbaCnt), U64_TO_U32_H(lbaCnt));
                }
                #endif

                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetLbaRange|%d\n", status);
                }

                status = BcmErom_MaesSetRangeValid(rangeID, cAesRangeValid);
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetRangeValid|%d\n", status);
                }
            }
            status = BcmErom_MaesFlushRangeRecord();
            if (status != cStatusSuccess)
            {
                TCG_PRINTF("BcmErom_MaesFlushRangeRecord ret|%d\n", status);
            }

            HalNvme_QArbEnable(true);

            rNvmeDatm.lbaFormat[0].b.AES_EN = 1;

            #if 1
            uint64_t startLba = (uint64_t)(0x0080000000000000);
            uint64_t lbaCnt = (uint64_t) (0x40010);

            G3.b.mLckLocking_Tbl.val[1].rangeStart       = startLba;
            G3.b.mLckLocking_Tbl.val[1].rangeLength      = lbaCnt;
            G3.b.mLckLocking_Tbl.val[1].readLockEnabled  = TRUE;
            G3.b.mLckLocking_Tbl.val[1].writeLockEnabled = TRUE;
            G3.b.mLckLocking_Tbl.val[1].readLocked       = FALSE;
            G3.b.mLckLocking_Tbl.val[1].writeLocked      = FALSE;

            LockingRangeTable_Update();

            TCG_PRINTF("0x%X, 0x%X\n", mLockingRangeTable, tcgSiShVar.pLockingRangeTable);
            #endif
        }
            break;

        case MON_TCG_GET_ENTROPY:
        {
            // tcg 5
            /* ----------- ENTROPY ----------- */
            TCG_PRINTF("GET_ENTROPY\n");
            __ALIGNED(8) uint32_t pEntropy[8] = { 0 };

            MEM_CLR(pEntropy, 8 * sizeof(uint32_t));

            if (HalEhsm_BcmGetEntropy((uint32_t *)HalCpu_GetAxiAddr((uint64_t)pEntropy), 32/4, cRaw))
                TCG_PRINTF("Err 1\n");

            Debug_DumpMemU8((uint32_t) pEntropy, 32);

            /* ----------- GEN RANDOM BITS ----------- */
            TCG_PRINTF("Gen Random Bits\n");
            __ALIGNED(8) uint32_t pOutputBuf[8] = { 0 };

            if (HalEhsm_BcmGenRanBits(256, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pOutputBuf)))
                TCG_PRINTF("Err2\n");

            Debug_DumpMemU8((uint32_t) pOutputBuf, 32);

            D_PRINTF("Done!\n");
        }
            break;

        case MON_TCG_CALC_CBC:
        {
            /*
                encrypt: tcg 6
                decrypt: tcg 6 1
            */

            TCG_PRINTF("CALC CBC\n");

            __ALIGNED(8) uint32_t pKey[8] = { 0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7 };
            __ALIGNED(8) uint32_t pIV[8] =  { 0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7 };

            __ALIGNED(8) uint32_t pInputBuf[8]  = { 0x11111111, 0x22222222, 0x33333333, 0x44444444,
                                                    0x55555555, 0x66666666, 0x77777777, 0x88888888 };

            __ALIGNED(8) uint32_t pOutputBuf[8] = { 0 };

            static __ALIGNED(8) uint32_t pLastOutputBuf[8] = { 0 };

            AesOp_t direction = cAesEncrypt;

            if (pMsg->param[1])
            {
                TCG_PRINTF("DECRPYT\n");
                direction = cAesDecrypt;

                TCG_PRINTF("Copy Last output\n");
                for (uint32_t i=0; i<8; i++)
                {
                    pInputBuf[i] = pLastOutputBuf[i];
                }
            }
            else
            {
                TCG_PRINTF("ENCRPYT\n");
                direction = cAesEncrypt;
            }

            pKey[0] = pMsg->param[2]; // Modify Key

            MEM_CLR(pOutputBuf, 8 * sizeof(uint32_t));

            if (HalEhsm_BcmAesZeroize())
                TCG_PRINTF("Err 1\n");

            if (HalEhsm_BcmAesInit(direction, cAesKey256bit, cAesCbc, 0))
                TCG_PRINTF("Err 2\n");

            if (HalEhsm_BcmAesLoadKey(cAesKey256bit, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pKey), 0, 0))
                TCG_PRINTF("Err 3\n");

            if (HalEhsm_BcmAesLoadIv((uint32_t *)HalCpu_GetAxiAddr((uint64_t)pIV), 0))
                TCG_PRINTF("Err 4\n");

            if (HalEhsm_BcmAesProcess((uint32_t *)HalCpu_GetAxiAddr((uint64_t)pInputBuf),
                                      (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pOutputBuf),
                                      32, 1, 1000000000, 1, NULL, NULL))
                TCG_PRINTF("Err 5\n");


            D_PRINTF("pKey:\n");
            Debug_DumpMemU8((uint32_t) pKey, 32);

            D_PRINTF("pInputBuf:\n");
            Debug_DumpMemU8((uint32_t) pInputBuf, 32);

            D_PRINTF("pOutputBuf:\n");
            Debug_DumpMemU8((uint32_t) pOutputBuf, 32);

            for (uint32_t i=0; i<8; i++)
            {
                pLastOutputBuf[i] = pOutputBuf[i];
            }
        }
            break;

        case MON_TCG_MAES_XTS:
        {
            /*
                encrypt: tcg 7
                decrypt: tcg 7 1
            */

            __ALIGNED(8) uint32_t pOutputBuf[8] = { 0 };
            AesOp_t direction = cAesEncrypt;

            __ALIGNED(8) uint32_t* pDKey = NULL;
            __ALIGNED(8) uint32_t* pTKey = NULL;
            __ALIGNED(8) uint32_t* pTweakValue  = NULL;
            __ALIGNED(8) uint32_t* pInputBuf = NULL;

            /*
                DataUnitLen = 256
                Key = 1ea661c58d943a0e4801e42f4b0947149e7f9f8e3e68d0c7505210bd311a0e7cd6e13ffdf2418d8d1911c004cda58da3d619b7e2b9141e58318eea392cf41b08
                i = adf8d92627464ad2f0428e84a9f87564
                PT = 2eedea52cd8215e1acc647e810bbc3642e87287f8d2e57e36c0a24fbc12a202e
                CT = cbaad0e2f6cea3f50b37f934d46a9b130b9d54f07e34f36af793e86f73c6d7db
            */

            __ALIGNED(8) uint32_t AES_XTS_DKey_Enc[8] = {
                0xc561a61e,
                0x0e3a948d,
                0x2fe40148,
                0x1447094b,
                0x8e9f7f9e,
                0xc7d0683e,
                0xbd105250,
                0x7c0e1a31,
            };

            __ALIGNED(8) uint32_t AES_XTS_TKey_Enc[8] = {
                0xfd3fe1d6,
                0x8d8d41f2,
                0x04c01119,
                0xa38da5cd,
                0xe2b719d6,
                0x581e14b9,
                0x39ea8e31,
                0x081bf42c,
            };

            __ALIGNED(8) uint32_t AES_XTS_Tweak_Enc[4] = {
                0x26d9f8ad,
                0xd24a4627,
                0x848e42f0,
                0x6475f8a9,
            };

            __ALIGNED(8) uint32_t pInputBufEnc[8] = {
                0x52eaed2e,
                0xe11582cd,
                0xe847c6ac,
                0x64c3bb10,
                0x7f28872e,
                0xe3572e8d,
                0xfb240a6c,
                0x2e202ac1,
            };

            //------------------------------------------------
            /*
                [DECRYPT]

                COUNT = 1
                DataUnitLen = 256
                Key = d6c4cf73c639e025654dd3232fe3aa7138f21bc8922271b4a6c0af999100b6b5e380ec7ec8da88e6816cd7f4f26e7ac0f86e4caac3be55234ebcd4347cda2fa5
                i = 041f41fa30b78898040b5e0ecba27d2b
                CT = d083f37a6160ac25c3229800ae0721d94bf6a9ff2f73a418544e6c787cbcd34a
                PT = b8f33dd38c138daca227728e19b62c4ad5ad516ee2c3af3431097ff281956d7d
            */

            __ALIGNED(8) uint32_t AES_XTS_DKey_Dec[8] = {
                0x73cfc4d6,
                0x25e039c6,
                0x23d34d65,
                0x71aae32f,
                0xc81bf238,
                0xb4712292,
                0x99afc0a6,
                0xb5b60091,
            };

            __ALIGNED(8) uint32_t AES_XTS_TKey_Dec[8] = {
                0x7eec80e3,
                0xe688dac8,
                0xf4d76c81,
                0xc07a6ef2,
                0xaa4c6ef8,
                0x2355bec3,
                0x34d4bc4e,
                0xa52fda7c,
            };

            __ALIGNED(8) uint32_t AES_XTS_Tweak_Dec[4] = {
                0xfa411f04,
                0x9888b730,
                0x0e5e0b04,
                0x2b7da2cb,
            };

            __ALIGNED(8) uint32_t pInputBufDec[8] = {
                0x7af383d0,
                0x25ac6061,
                0x009822c3,
                0xd92107ae,
                0xffa9f64b,
                0x18a4732f,
                0x786c4e54,
                0x4ad3bc7c,
            };

            MEM_CLR(pOutputBuf, 8 * sizeof(uint32_t));

            if (pMsg->param[1])
            {
                TCG_PRINTF("DEC\n");

                direction = cAesDecrypt;
                pDKey        = AES_XTS_DKey_Dec;
                pTKey        = AES_XTS_TKey_Dec;
                pTweakValue  = AES_XTS_Tweak_Dec;
                pInputBuf    = pInputBufDec;

            }
            else
            {
                TCG_PRINTF("ENC\n");

                direction = cAesEncrypt;
                pDKey        = AES_XTS_DKey_Enc;
                pTKey        = AES_XTS_TKey_Enc;
                pTweakValue  = AES_XTS_Tweak_Enc;
                pInputBuf    = pInputBufEnc;
            }

            if (HalEhsm_BcmAesZeroize())
                TCG_PRINTF("Err 1\n");

            if (HalEhsm_BcmAesInit(direction, cAesKey256bit, cAesXts, 0))
                TCG_PRINTF("Err 2\n");

            if (HalEhsm_BcmAesLoadKey(cAesKey256bit, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pDKey), 0, 0))
                TCG_PRINTF("Err 3\n");

            if (HalEhsm_BcmAesLoadKey(cAesKey256bit, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pTKey), 1, 0))
                TCG_PRINTF("Err 4\n");

            if (HalEhsm_BcmAesLoadIv((uint32_t *)HalCpu_GetAxiAddr((uint64_t)pTweakValue), 0))
                TCG_PRINTF("Err 5\n");

            if (HalEhsm_BcmAesProcess((uint32_t *)HalCpu_GetAxiAddr((uint64_t)pInputBuf),
                                      (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pOutputBuf),
                                       32, 1, 1000000000, 1, NULL, NULL))
                TCG_PRINTF("Err 6\n");


            //D_PRINTF("pInputBuf:\n");
            //Debug_DumpMemU8((uint32_t) pInputBuf, 32);

            D_PRINTF("pOutputBuf:\n");
            Debug_DumpMemU8((uint32_t) pOutputBuf, 32);
        }
            break;

        case MON_TCG_HASH_HMAC:
        {
            /*
                tcg 8
            */

            __ALIGNED(8) uint32_t pInputBuf[8]  = { 0x11111111, 0x22222222, 0x33333333, 0x44444444,
                                                    0x55555555, 0x66666666, 0x77777777, 0x88888888 };

            __ALIGNED(8) uint32_t pOutputBuf[8] = { 0 };


            /* ----------- HASH ----------- */
            TCG_PRINTF("HASH\n");

            MEM_CLR(pOutputBuf, 8 * sizeof(uint32_t));

            if (HalEhsm_BcmHashZeroize())
                TCG_PRINTF("Err 1\n");

            if (HalEhsm_BcmHashInit(cSha256, 0))
                TCG_PRINTF("Err 2\n");

            if (HalEhsm_BcmHashFinal((uint32_t *)HalCpu_GetAxiAddr((uint64_t)pInputBuf),
                                     (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pOutputBuf),
                                     32,
                                     NULL))
                TCG_PRINTF("Err 3\n");

            //D_PRINTF("pInputBuf:\n");
            //Debug_DumpMemU8((uint32_t) pInputBuf, 32);

            D_PRINTF("pOutputBuf:\n");
            Debug_DumpMemU8((uint32_t) pOutputBuf, 32);

            if (HalEhsm_BcmHashZeroize())
                TCG_PRINTF("Err 4\n");


            /* ----------- HMAC ----------- */
            TCG_PRINTF("HMAC\n");

            __ALIGNED(8) uint32_t pKey[8] = { 0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7 };

            MEM_CLR(pOutputBuf, 8 * sizeof(uint32_t));

            if (HalEhsm_BcmHmacZeroize())
                TCG_PRINTF("Err 1\n");

            if (HalEhsm_BcmHmacAllInOne(cSha256,
                                        (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pKey),
                                        32,
                                        (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pInputBuf),
                                        32,
                                        0,
                                        (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pOutputBuf),
                                        NULL))
                TCG_PRINTF("Err 1\n");

            //D_PRINTF("pInputBuf:\n");
            //Debug_DumpMemU8((uint32_t) pInputBuf, 32);

            D_PRINTF("pOutputBuf:\n");
            Debug_DumpMemU8((uint32_t) pOutputBuf, 32);
        }
            break;

        case MON_TCG_ADMIN_IPC:
        {
#if 0
            uint32_t laaS, laaE, laaCnt, wrptr, rlen, offset;
            bool bTimeout = FALSE;
            static uint32_t cnt = 0;
            uint32_t* pTmp = &gTcgTmpBuf[0];

            pTmp[0] = 0x11111111 + cnt;
            pTmp[1] = 0x22222222;
            pTmp[2] = 0x33333333;
            pTmp[3] = 0x44444444;

            rlen = pMsg->param[2];
            wrptr = 0;

            while((wrptr + rlen) <= TCG_DATASTORE_LEN)
            {
                // D_PRINTF("[-#] wrptr|0x%X\n", wrptr);
                if ((wrptr + rlen) > TCG_DATASTORE_LEN)
                {
                    D_PRINTF("oversize!!!");
                    ASSERT(0);
                }

                if (rlen > 0)
                {
                    laaS   =  wrptr / CAU_SIZE + TCG_DS_START_LAA_IDX;
                    laaE   = (wrptr + rlen) / CAU_SIZE + TCG_DS_START_LAA_IDX;
                    laaCnt = laaE - laaS + 1;
                    offset = wrptr % CAU_SIZE;

                    ASSERT(laaCnt <= 32);

                    uint64_t mbrBmp = smSysInfoM7->d.Security.d.TcgMbrDsBmp[(laaS >> 5)+1];
                    mbrBmp <<= 32;
                    mbrBmp |= smSysInfoM7->d.Security.d.TcgMbrDsBmp[laaS >> 5];

                    mbrBmp = mbrBmp >> (laaS & 0x1F);

                    MEM_SET((U8*)gTcgTmpBuf, 0x00, laaCnt * CAU_SIZE);

                    if (pMsg->param[1])
                    {
                        if (offset || ((wrptr + rlen) % CAU_SIZE))
                        {
                            TCG_ReadLAA(laaS, laaCnt, (U8*)gTcgTmpBuf, (uint32_t)mbrBmp, 0, TRUE);
                            TCG_PRINTF("laaS|%X, laaE|%X, laaCnt|%X, offset|%X\n", laaS, laaE, laaCnt, offset);
                        }

                        MEM_COPY((U8 *)gTcgTmpBuf + offset, gTcgTmpBuf, rlen);

                        TCG_WriteLAA(laaS, laaCnt, (U8*)gTcgTmpBuf, (uint32_t)mbrBmp, 0, TRUE);
                        cnt++;
                    }
                    else
                    {
                        TCG_ReadLAA(laaS, laaCnt, (U8*)gTcgTmpBuf, (uint32_t)mbrBmp, 0, TRUE);
                        TCG_PRINTF("DlaaS|%X, laaE|%X, laaCnt|%X, offset|%X\n", laaS, laaE, laaCnt, offset);
                    }
                }

                wrptr += rlen;
            }

#else
            if (pMsg->param[1] == 0)
            {
                static uint32_t cnt = 0;
                uint32_t* pTmp = &gTcgTmpBuf[0];

                pTmp[0] = 0x11111111 + cnt;
                pTmp[1] = 0x22222222;
                pTmp[2] = 0x33333333;
                pTmp[3] = 0x44444444;

                //smSysInfoM7->d.Security.d.TcgMbrDsBmp[0] = pMsg->param[3];
                //D_PRINTF("MbrBmp: 0x%X\n", smSysInfoM7->d.Security.d.TcgMbrDsBmp[0]);
                TCG_WriteLAA(0x0, pMsg->param[2], (U8*)gTcgTmpBuf, smSysInfoM7->d.Security.d.TcgMbrDsBmp[0], 0x0, TRUE);
                cnt++;

                D_PRINTF("gTcgTmpBuf:\n");
                Debug_DumpMemU8((uint32_t) gTcgTmpBuf, 32);
            }
            else if (pMsg->param[1] == 1)
            {
                MEM_CLR(gTcgTmpBuf, 256);

                D_PRINTF("gTcgTmpBuf:\n");
                Debug_DumpMemU8((uint32_t) gTcgTmpBuf, 32);

                //smSysInfoM7->d.Security.d.TcgMbrDsBmp[0] = pMsg->param[3];
                //D_PRINTF("MbrBmp: 0x%X\n", smSysInfoM7->d.Security.d.TcgMbrDsBmp[0]);
                TCG_ReadLAA(0x0, pMsg->param[2], (U8*)gTcgTmpBuf, smSysInfoM7->d.Security.d.TcgMbrDsBmp[0], 0x0, TRUE);

                D_PRINTF("gTcgTmpBuf:\n");
                Debug_DumpMemU8((uint32_t) gTcgTmpBuf, 32);
            }
            else
            {
                TCG_WriteLAA(0x0, 0x0, NULL, 0xF, TCG_TEMP_DS_CLEAR|TCG_TEMP_MBR_CLEAR|TCG_DS_CLEAR|TCG_MBR_CLEAR, TRUE);
            }
#endif
        }
            break;

        case MON_TCG_CHG_KEY:
        {
            for (uint32_t i = pMsg->param[1]; i <= LOCKING_RANGE_CNT; i++)
            {
                D_PRINTF("%d\n", i);

                D_PRINTF("mWKey|0x%X, %d, AES|0x%X, %d, XTS|0x%X, %d, IV|0x%X, %d\n",
                        &G3.b.mWKey[i], TEST_ALIGNED(&G3.b.mWKey[i], 8),
                        G3.b.mWKey[i].DEK.AES_key, TEST_ALIGNED(G3.b.mWKey[i].DEK.AES_key, 8),
                        G3.b.mWKey[i].DEK.XTS_key, TEST_ALIGNED(G3.b.mWKey[i].DEK.XTS_key, 8),
                        G3.b.mWKey[i].DEK.IV,      TEST_ALIGNED(G3.b.mWKey[i].DEK.IV, 8));
                #if CO_SUPPORT_AES
                TcgChangeKey(i);
                #endif
            }
        }
            break;

        case MON_TCG_MBRCONTROL:
        {
            /*
                tcg b 1 0 1

                typedef enum
                {
                    PowerCycle  = 0,
                    Hardware    = 1,
                    HotPlug     = 2,
                    Programmatic= 3
                }reset_types;
            */

            if (pMsg->param[1])
            {
                G3.b.mLckMbrCtrl_Tbl.val[0].enable         = pMsg->param[2];
                G3.b.mLckMbrCtrl_Tbl.val[0].done           = pMsg->param[3];
                G3.b.mLckMbrCtrl_Tbl.val[0].doneOnReset[1] = pMsg->param[4];
            }

            D_PRINTF("EN|0x%02X, Done|0x%02X, DOR|0x%02X\n",
                    G3.b.mLckMbrCtrl_Tbl.val[0].enable,
                    G3.b.mLckMbrCtrl_Tbl.val[0].done,
                    G3.b.mLckMbrCtrl_Tbl.val[0].doneOnReset[1]);
        }
            break;

        case MON_TCG_MBRSHADOW:
        {
            /*
                tcg C 1 1 => enable && done
                tcg C 1 0 => enable && not done
            */
            G3.b.mLckMbrCtrl_Tbl.val[0].enable = pMsg->param[1];
            G3.b.mLckMbrCtrl_Tbl.val[0].done = pMsg->param[2];
            if ((G3.b.mLckMbrCtrl_Tbl.val[0].enable == TRUE) && (G3.b.mLckMbrCtrl_Tbl.val[0].done == FALSE))
            {
                tcgSiShVar.mTcgStatus |= MBR_SHADOW_MODE;
                Tcg_MBRShadowModeSet(TRUE);
            }
            else
            {
                tcgSiShVar.mTcgStatus &= (~MBR_SHADOW_MODE);
                Tcg_MBRShadowModeSet(FALSE);
            }
            G3MtableChanged = TRUE;
            Tcg_WriteMtable2NAND();

            tcgSiShVar.mTcgStatus |= TCG_ACTIVATED;
            D_PRINTF("mTcgStatus|0x%X\n", tcgSiShVar.mTcgStatus);

            //tcgSiShVar.mReadLockedStatus = pMsg->param[3];
            //D_PRINTF("mReadLockedStatus|0x%X\n", tcgSiShVar.mReadLockedStatus);
        }
            break;
        case MON_TCG_WRITE_TEST:
        {
            gEnableTCGTest = (gEnableTCGTest == TRUE) ? FALSE : TRUE;
            D_PRINTF("[TCG] gEnableTCGTest|%d\n", gEnableTCGTest);
            break;
        }
        default:
            break;
    }

    D_PRINTF("Done!\n");
}

/***********************************************************
* Level0_Discovery
* Prepare Level 0 Discovery response data in *buf
* ref. core spec 3.3.6
***********************************************************/
DRAM_CODE uint16_t Level0_Discovery(uint8_t* buf)
{
    // TCG_PRINTF("[TCG] %s entry\n", __FUNCTION__);
    uint16_t pt;
    uint8_t tmp=0;

    //construct L0 Discovery Header
                        // B0~B3: length
    pt = 7;             // B4~7: Data structure revision
    buf[pt++] = 0x01;
                        // B8~15: Reserved
    #if TCG_FS_PSID
    //    *((U32*)&buf[16]) = tcg_ee_PsidTag;  //B16~47: Vendor Specific
    #endif

    pt = 48;              // B16~47: Vendor Specific

    // construct TPer Feature Descriptor
    buf[pt++] = 0x00;   // B0~1: Feature Code (0x0001)
    buf[pt++] = 0x01;

    buf[pt++] = 0x10;   // B2: Version

    buf[pt++] = 0x0C;   // B3: Length
    buf[pt++] = 0x11;   // B4: Sync Supported, Streaming Supported
    pt += 11;           // B5~15: Reserved

    // construct Locking Feature Descriptor
    buf[pt++] = 0x00;   // B0~1: Feature Code (0x0002)
    buf[pt++] = 0x02;

  #if _TCG_ != TCG_PYRITE
    buf[pt++] = 0x10;   // B2: Version
  #else
    buf[pt++] = 0x20;
  #endif
    buf[pt++] = 0x0C;   // B3: Length

  #if _TCG_ != TCG_PYRITE
    tmp = 0x09;
  #else
    tmp = 0x01;         // Media Encryption (b3) = 0, MBR Shadowing Absent (b6) = 0.
  #endif

    // MBRControlSet case11(D5-1-2-2-4)check MBR_Done(b5), MBR_Enabled(b4), and Locked(b2) for B4
    if (G3.b.mLckMbrCtrl_Tbl.val[0].enable)
    {
        // check MBR_Enabled(b4)
        tmp |= 0x10;
        if (G3.b.mLckMbrCtrl_Tbl.val[0].done)   // check MRB_Done(b5) only when "enable" is true
            tmp |= 0x20;
    }

    if (G1.b.mAdmSP_Tbl.val[SP_LOCKING_IDX].lifeCycle == manufactured)
        tmp |= 0x02;    // Locking Enabled
    if (tcgSiShVar.mReadLockedStatus||tcgSiShVar.mWriteLockedStatus)
        tmp |= 0x04;    //'Locked'

    buf[pt++] = tmp;
    TCG_PRINTF("Level0|%02X\n",tmp);
    pt += 11;           // B5~15: Reserved

    // construct Geometry Reporting Feature Descriptor
    buf[pt++] = 0x00;   // B0~1: Feature Code (0x0003)
    buf[pt++] = 0x03;
    buf[pt++] = 0x10;   // B2: Version
    buf[pt++] = 0x1C;   // B3: Length
    buf[pt++] = 0x01;   // B4: ALIGN
    pt += 7;            // B5~11: Reserved
    pt += 2;            // B12~15: LogicalBlockSize 512
    buf[pt++] = (uint8_t)(HAU_SIZE / 256);
    buf[pt++] = (uint8_t)HAU_SIZE;
    pt += 7;            // B16~23: AlignmentGranularity
    buf[pt++] = TCG_ALIGNMENTGRANULARITY;
    pt += 8;            // B24~31: LowestAlignedLBA

#if _TCG_ != TCG_PYRITE
    // construct Single User Mode Feature Descriptor
    buf[pt++] = 0x02;   // B0~1: Feature Code (0x0201)
    buf[pt++] = 0x01;
    buf[pt++] = 0x10;   // B2: Version
    buf[pt++] = 0x0C;   // B3: Length
    pt += 3;            // B4~7: # of Locking Objects Supported:
    buf[pt++] = LOCKING_RANGE_CNT + 1;

    if (mSgUser.range)  // B8: b2~Policy, b1~All, b0~Any
        tmp = 1;
    else
        tmp = 0;

    if ((mSgUser.range & 0x1ff) == 0x1ff)    //EntireLocking
        tmp |= 0x02;

    if (mSgUser.policy)
        tmp |= 0x04;
    buf[pt++] =tmp;
    pt += 7;            // B9~15: Reserved

    // construct DataStore Table Feature Descriptor
    buf[pt++] = 0x02;   // B0~1: Feature Code (0x0202)
    buf[pt++] = 0x02;
    buf[pt++] = 0x10;   // B2: Version
    buf[pt++] = 0x0C;   // B3: Length
    pt += 2;            // B4~5 Reserved
    buf[pt++] = 0x00;   // B6~7: Max. # of DataStore tables
    buf[pt++] = DSTBL_MAX_NUM;
    buf[pt++] = (uint8_t)(TCG_DATASTORE_LEN >> 24);      // B8~11: Max total size of DataStore tables
    buf[pt++] = (uint8_t)(TCG_DATASTORE_LEN >> 16);
    buf[pt++] = (uint8_t)(TCG_DATASTORE_LEN >> 8);
    buf[pt++] = (uint8_t)TCG_DATASTORE_LEN;
    buf[pt++] = (uint8_t)(DSTBL_ALIGNMENT >> 24);    // B12~15: table size alignment
    buf[pt++] = (uint8_t)(DSTBL_ALIGNMENT >> 16);
    buf[pt++] = (uint8_t)(DSTBL_ALIGNMENT >> 8);
    buf[pt++] = (uint8_t)DSTBL_ALIGNMENT;

    // construct Opal SSC Feature Descriptor
    buf[pt++] = 0x02;   // B0~1: Feature Code (0x0203)
    buf[pt++] = 0x03;
    buf[pt++] = 0x10;   // B2: Version
    buf[pt++] = 0x10;   // B3: Length

    buf[pt++] = (uint8_t)(BASE_COMID / 256); // B4~5: Base ComID
    buf[pt++] = (uint8_t)BASE_COMID;
    buf[pt++] = 0x00;   // B6~B7: Number of ComIDs
    buf[pt++] = 0x01;

  #if 1 //def 1  //TCG_EDRIVE
    buf[pt++] = 0x00;   // B8: x Range Crossing enabled
  #else
    buf[pt++] = 0x01;   // B8: x Range Crossing  TODO: 0x00 to support Range Crossing for eDrive?
  #endif

    buf[pt++] = 0;      // B9-10: Admin Authorities
    buf[pt++] = TCG_ADMINCNT;
    buf[pt++] = 0;      // B11-12: User Authorities
    buf[pt++] = TCG_USERCNT;
    buf[pt++] = 0x00;   // B13: Initial C_PIN_SID
    buf[pt++] = 0x00;   // B14: Behavior of C_PIN_SID PIN upon Revert
    pt += 5;            // B15-19, Reserved
#else
    // construct Pyrite SSC Feature Descriptor
#if (TCG_PYRITE_VER >= 2)
    buf[pt++] = 0x03;     //B0~1: Feature Code (0x0303) Pyrite 2.0
    buf[pt++] = 0x03;
#else
    buf[pt++] = 0x03;     //B0~1: Feature Code (0x0302) Pyrite 1.0
    buf[pt++] = 0x02;
#endif
    buf[pt++] = 0x10;   // B2: Version
    buf[pt++] = 0x10;   // B3: Length

    buf[pt++] = (U8)(BASE_COMID / 256); //B4~5: Base ComID
    buf[pt++] = (U8)BASE_COMID;
    buf[pt++] = 0x00;   // B6~B7: Number of ComIDs
    buf[pt++] = 0x01;
    pt += (5 + 2 + 5);      // B8-12: Reserved,
                        // B13: Initial C_PIN_SID, B14: Behavior of C_PIN_SID PIN upon Revert
                        // B15-19, Reserved
    #if (TCG_PYRITE_VER >= 2)
    //construct Data Removal Mechanism Feature Descriptor
    buf[pt++] = 0x04;     //B0~1: Feature Code (0x0404)
    buf[pt++] = 0x04;
    buf[pt++] = 0x10;     //B2: Version
    buf[pt++] = 0x1C;     //B3: Length
    buf[pt++] = 0x01;     //B4: Data Removal Mechanism=1: Block Erasure
    pt += 3;              //B5-7: Data Removal Time for Mechanism 0
    buf[pt++] = 0x00;     //B8-10: Data Removal Time for Mechanism 1
  #if (BUILD_FW_256GB == TRUE)
    buf[pt++] = 20;       //
  #else
    buf[pt++] = 30;       //
  #endif
    buf[pt++] = 0x00;     //
    pt += 21;           //B11-31
  #endif
#endif

#if TCG_FS_BLOCK_SID_AUTH
    // construct Block SID Authentication Feature Descriptor
    buf[pt++] = 0x04;   //B0~1: Feature Code (0x0402)
    buf[pt++] = 0x02;
    buf[pt++] = 0x10;   //B2: Version
    buf[pt++] = 0x0C;   //B3: Length

    tmp = 0x00;
    if (IsCPinSIDChanged())
        tmp |= 0x01;
    if (tcgSiShVar.mTcgStatus & SID_BLOCKED)
        tmp |= 0x02;

    buf[pt++] = tmp;    // B4: SID Blocked State / SID Value State

    tmp = 0x00;
    if (tcgSiShVar.mTcgStatus & SID_HW_RESET)
        tmp |= 0x01;
    buf[pt++] = tmp;    // B5: Hardware Reset

    pt += 10;           // B6-10: Reserved
#endif

    // update Length of Parameter Data
    pt -= 4;
    buf[2] = HiByte(pt);
    buf[3] = LoByte(pt);
    // TCG_PRINTF("[TCG] Level 0 response length=%04X\n", pt);

    return (pt + 4 + 1);
}

/***********************************************************
* Level0_Discovery
* Prepare Level 0 Discovery response data in *buf
* ref. core spec 3.3.6
***********************************************************/
DRAM_CODE void Supported_Security_Protocol(U8* buf)
{
    // TCG_PRINTF("[TCG] %s entry\n", __FUNCTION__);
    U16 i, pt;

    pt = 0;
    //Reserved
    for (i = 0; i < 6; i++)
        buf[pt++]=0;

    //List Length
    buf[pt++] = 0x00;
#if _TCG_ == TCG_EDRV
    buf[pt++] = 0x04;

    //List
    buf[pt++] = 0x00;
    buf[pt++] = 0x01;
    buf[pt++] = 0x02;
    buf[pt++] = 0xEE;   //IEEE1667
#else
    buf[pt++] = 0x03;

    //List
    buf[pt++] = 0x00;
    buf[pt++] = 0x01;
    buf[pt++] = 0x02;
#endif

    return;
}

DRAM_CODE void HandleComIDResponse(U8* buf, IpcAdminCmdEntry_t* pTcgMsg)
{
    // TCG_PRINTF("[TCG] %s Stack_Reset Response: %2X %2X\n", __FUNCTION__, mHandleComIDRequest, mHandleComIDResponse);

    //cj ToDO: return NG if mHandleComIDRequest==0? (no request, no response?) 2016/05/17
    buf[0] = HiByte(pTcgMsg->tcg.comID);
    buf[1] = LoByte(pTcgMsg->tcg.comID);
    //buf[2]=0;
    //buf[3]=0;

    if (mHandleComIDRequest == 2)
    {
        //buf[4]=0;                     //Request Code
        //buf[5]=0;
        //buf[6]=0;
        buf[7] = 2;

        //buf[8]=0;                     //Reserved
        //buf[9]=0;

        //buf[10]=0;                     //Available Data Length
        buf[11] = 4;

        if (mHandleComIDResponse != 0x00)
            buf[15] = 1;          // Failure
    }
    else
    { //No Response Available
        buf[0] = HiByte(pTcgMsg->tcg.comID);
        buf[1] = LoByte(pTcgMsg->tcg.comID);
    }

    mHandleComIDRequest = 0;
}

DRAM_CODE void TcgCmdPkt4NoData(void)
{
    U16 i = 0;
    U16 j;

    MEM_SET(gDataBuf, 0x00, TCG_BUF_LEN);   //clear Tcg Recv Buffer

    for (j = 0; j < 4; j++)
        gDataBuf[i++] = 0x00;

    gDataBuf[i++] = (U8)(BASE_COMID / 256);    //ComID
    gDataBuf[i++] = (U8)(BASE_COMID);
    gDataBuf[i++] = 0x00;        //Ext ComID, 0x0000 for static ComID
    gDataBuf[i++] = 0x00;
    for (j = 0; j < 4; j++)            //OutstandingData
        gDataBuf[i++] = 0x00;
    for (j = 0; j < 4; j++)            //MinTransfer
        gDataBuf[i++] = 0x00;
    for (j = 0; j < 4; j++)            //Length, should be updated later
        gDataBuf[i++] = 0x00;

}

DRAM_CODE void Tcg_GenPBKDF(U8 *pSrc, U8 SrcLen, sCPin *pCPin)
{
    AplSM_GenKey((U32 *)pCPin->cPin_salt, 8);
    TCG_PRINTF("AplSM_GenKey pass\n");

    AplSM_PBKDF2((U32 *)pSrc,               // pwd src
                 (U32)SrcLen,               // pwd len
                 (U32 *)pCPin->cPin_salt,   // Salt val
                 (U32 *)pCPin->cPin_val);   // dest

    pCPin->cPin_Tag = CPIN_TBL_VALID;
}

DRAM_CODE void Tcg_ClearSaltTblGenSalt(void)
{
    // Gen SID Salt & PBDKF. Use MSID create SID's PBKDF2 to cover in default SID
    Tcg_GenPBKDF(G1.b.mAdmCPin_Tbl.val[CPIN_MSID_IDX].cPin.cPin_val,
                 CPIN_MSID_LEN,
                 &G1.b.mAdmCPin_Tbl.val[CPIN_SID_IDX].cPin);

    // Gen PSID Salt & PBDKF
    Tcg_GenPBKDF(G1.b.mAdmCPin_Tbl.val[CPIN_MSID_IDX].cPin.cPin_val,
                 CPIN_MSID_LEN,
                 &G1.b.mAdmCPin_Tbl.val[CPIN_PSID_IDX].cPin);
}

DRAM_CODE void Tcg_ResetSessionManager(void)
{
    U32 i;
    TCG_PRINTF("RsetSessMgr\n");
    mSessionManager.hostSessionID = 0;

    //for (i = 0; i < mSessionManager.HtChallenge[0]; i++)
    for (i = 0; i <= CPIN_LENGTH; i++)
        mSessionManager.HtChallenge[i] = 0;

    MEM_CLR(WrapKEK, sizeof(WrapKEK));
    mSessionManager.HtSgnAuthority.all = UID_NULL;
    mSessionManager.SPID.all = UID_NULL;

    //mSessionManager.SPSessionID = 0x1001;     //assigned by TPer

    mSessionManager.state = SESSION_CLOSE;

    if (mSessionManager.transactionState == TRNSCTN_ACTIVE)
    { //Transaction abort!!
        Tcg_ReadNAND2Mtable();
        ClearMtableChangedFlag();
    }
    mSessionManager.transactionState = TRNSCTN_IDLE;

    #if CO_SUPPORT_KEY_WRAP  // cj: required or not?
        if (TCG_ACT_IN_OPAL())
        {
            MEM_CLR(OpalKDF, sizeof(OpalKDF));
        }
    #endif

    //TODO: construct payload for response
    //gDataBuf[iDataBuf++] = TOK_EndOfSession;
}

DRAM_CODE U32 IsG1Blank(void)
{
    // TCG_TBL_IN_SYIN
    return (smSysInfoM7->d.Security.d.TcgmTbl.G1.b.mTcgTblInfo.ID == 0);
}

DRAM_CODE U32 IsG2Blank(void)
{
    // TCG_TBL_IN_SYIN
    return (smSysInfoM7->d.Security.d.TcgmTbl.G2.b.mTcgTblInfo.ID == 0);
}

DRAM_CODE U32 IsG3Blank(void)
{
    // TCG_TBL_IN_SYIN
    return (smSysInfoM7->d.Security.d.TcgmTbl.G3.b.mTcgTblInfo.ID == 0);
}

DRAM_CODE U32 IsG1G2G3AllBlank(void)
{
    return (IsG1Blank() && IsG2Blank() && IsG3Blank());
}

DRAM_CODE U32 IsG1G2G3OneOfBlank(void)
{
    return (IsG1Blank() || IsG2Blank() || IsG3Blank());
}

DRAM_CODE void TcgNoKeyWrap(U8 rangeNo)
{
    if (smOtfTcgBakData.mRawKey[rangeNo].state != TCG_KEY_UNWRAPPED)
    {
        TCG_PRINTF("<NoKW> NG!! %02x\n", (U8)smOtfTcgBakData.mRawKey[rangeNo].state);
        return;
    }

    MEM_COPY(G3.b.mWKey[rangeNo].DEK.AES_key, smOtfTcgBakData.mRawKey[rangeNo].AES_key, sizeof(G3.b.mWKey[0].DEK.AES_key));
    MEM_COPY(G3.b.mWKey[rangeNo].DEK.XTS_key, smOtfTcgBakData.mRawKey[rangeNo].XTS_key, sizeof(G3.b.mWKey[0].DEK.XTS_key));
    MEM_COPY(G3.b.mWKey[rangeNo].DEK.IV,      smOtfTcgBakData.mRawKey[rangeNo].IV,      sizeof(G3.b.mWKey[0].DEK.IV));

    MEM_CLR(G3.b.mWKey[rangeNo].icv, sizeof(G3.b.mWKey[0].icv));
    G3.b.mWKey[rangeNo].state = (S32) TCG_KEY_UNWRAPPED;
}

DRAM_CODE void TcgEraseKey(U8 rangeNo)
{
    //G3.b.mWKey[rangeNo].idx     = 0xFFFFFFFF;
    G3.b.mWKey[rangeNo].state = TCG_KEY_NULL; // Null Key

    MEM_CLR(G3.b.mWKey[rangeNo].icv, sizeof(G3.b.mWKey[0].icv));
    MEM_CLR(G3.b.mWKey[rangeNo].DEK.AES_key, sizeof(G3.b.mWKey[0].DEK.AES_key));
    MEM_CLR(G3.b.mWKey[rangeNo].DEK.XTS_key, sizeof(G3.b.mWKey[0].DEK.XTS_key));
    MEM_CLR(G3.b.mWKey[rangeNo].DEK.IV, sizeof(G3.b.mWKey[0].DEK.IV));

    MEM_COPY(smOtfTcgBakData.mRawKey[rangeNo].AES_key, G3.b.mWKey[rangeNo].DEK.AES_key, sizeof(G3.b.mWKey[0].DEK.AES_key));
    MEM_COPY(smOtfTcgBakData.mRawKey[rangeNo].XTS_key, G3.b.mWKey[rangeNo].DEK.XTS_key, sizeof(G3.b.mWKey[0].DEK.XTS_key));
    MEM_COPY(smOtfTcgBakData.mRawKey[rangeNo].IV,      G3.b.mWKey[rangeNo].DEK.IV,      sizeof(G3.b.mWKey[0].DEK.IV));

    smOtfTcgBakData.mRawKey[rangeNo].state = G3.b.mWKey[rangeNo].state;
}

//Generate a new key, and update to G3.b.mLckKAES_256_Tbl[]
DRAM_CODE void TcgChangeKey(U8 rangeNo)
{
    if (rangeNo)
        G3.b.mWKey[rangeNo].idx = (U32)UID_LOCKING_RANGE1 + rangeNo - 1;
    else
        G3.b.mWKey[rangeNo].idx = (U32)UID_LOCKING_GRANGE;

    G3.b.mWKey[rangeNo].state   = TCG_KEY_UNWRAPPED;

    MEM_CLR(G3.b.mWKey[rangeNo].icv, sizeof(G3.b.mWKey[0].icv));

    AplSM_GenKey(G3.b.mWKey[rangeNo].DEK.AES_key, 8);
    AplSM_GenKey(G3.b.mWKey[rangeNo].DEK.XTS_key, 8);
    AplSM_GenKey(G3.b.mWKey[rangeNo].DEK.IV,      4);

    MEM_COPY(smOtfTcgBakData.mRawKey[rangeNo].AES_key, G3.b.mWKey[rangeNo].DEK.AES_key, sizeof(G3.b.mWKey[0].DEK.AES_key));
    MEM_COPY(smOtfTcgBakData.mRawKey[rangeNo].XTS_key, G3.b.mWKey[rangeNo].DEK.XTS_key, sizeof(G3.b.mWKey[0].DEK.XTS_key));
    MEM_COPY(smOtfTcgBakData.mRawKey[rangeNo].IV     , G3.b.mWKey[rangeNo].DEK.IV     , sizeof(G3.b.mWKey[0].DEK.IV     ));

    smOtfTcgBakData.mRawKey[rangeNo].state = G3.b.mWKey[rangeNo].state;

    TCG_PRINTF("%02x AESkey|%08x-%08x ", rangeNo, G3.b.mWKey[rangeNo].DEK.AES_key[0], G3.b.mWKey[rangeNo].DEK.AES_key[1]);
    D_PRINTF("XTSkey|%08x-%08x "     , G3.b.mWKey[rangeNo].DEK.XTS_key[0], G3.b.mWKey[rangeNo].DEK.XTS_key[1]);
    D_PRINTF("IV|%08x-%08x\n"        , G3.b.mWKey[rangeNo].DEK.IV[0],      G3.b.mWKey[rangeNo].DEK.IV[1]);
}

DRAM_CODE void Tcg_ResetKey(IpcAdminCmdEntry_t* pCmd, uint32_t opCode)
{
    FDE_INFO_PAYLOAD_t    *pFdeInfoPayload = NULL;
    FDE_KEY_INFO_t        *pAesKeyInfo     = NULL;
    TimerTick_t lastTick      = HalTimer_ReadGlobalTimerTick();
    Status_t status;
    Error_t error;
    uint64_t nsid = 1;
    uint32_t i = 0, rangeIdx;
    __ALIGNED(8) uint32_t pOutputBuf[20] = { 0 };
        
    pFdeInfoPayload = (FDE_INFO_PAYLOAD_t*)(&SYSINFO->d.FdeData.all);
    pAesKeyInfo = &pFdeInfoPayload->FdeKeyInfo[nsid];

    TCG_PRINTF("%s OP|%2d\n", __FUNCTION__, opCode);
    
    HalNvme_QArbEnable(false);

    switch (opCode)
    {
        case cExtraOpFormat:
        {
            if (pCmd->fde.nsid == DWORD_MASK)
            {
                IPCCEx2Buffer_t bufferSyncEntry;
                MEM_CLR((void *)&bufferSyncEntry, sizeof(IPCCEx2Buffer_t));

                if (pCmd->fde.flag) 
                {
                    TcgChangeKey(0);    // for Global Range
                    for (U8 j = 1; j <= LOCKING_RANGE_CNT; j++)
                        TcgEraseKey(j); // Erase Key (7a)

                    // update keys to Key RAM and NAND, no need to check the Transaction State for Revert
                    LockingRangeTable_Update();

                    nsid = 2; // NSID is 1-based to setting in LBA, NSID 1 has been set previously
                    for (i = LOCKING_RANGE_CNT + 1; i < (LOCKING_RANGE_CNT + 1 + (MAX_NAMESPACE_CNT - 1)); i++)
                    {
                        if (HalEhsm_BcmGenRanBits(640, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pOutputBuf)))
                        {
                            TCG_PRINTF("Gen MEK fail\n");
                        }

                        MEM_COPY(AES_KeyInfo.AesKey, pOutputBuf, BCM_MAES_KEY_SIZE);
                        MEM_COPY(AES_KeyInfo.XtsKey, &pOutputBuf[8], BCM_MAES_KEY_SIZE);
                        MEM_COPY(AES_KeyInfo.IV, &pOutputBuf[16], BCM_MAES_IV_SIZE);
                        
                        MEM_COPY(pFdeInfoPayload->FdeKeyInfo[nsid].AESKey, pOutputBuf, BCM_MAES_KEY_SIZE);
                        MEM_COPY(pFdeInfoPayload->FdeKeyInfo[nsid].XTSKey, &pOutputBuf[8], BCM_MAES_KEY_SIZE);
                        MEM_COPY(pFdeInfoPayload->FdeKeyInfo[nsid].IV, &pOutputBuf[16], BCM_MAES_IV_SIZE);
                        
                        pFdeInfoPayload->FdeKeyInfo[nsid].AESKeyType      = FDE_KEY_TYPE;
                        pFdeInfoPayload->FdeKeyInfo[nsid].NameSpaceIdx0   = nsid;
                        pFdeInfoPayload->FdeKeyInfo[nsid].StartLba        = 0;
                        pFdeInfoPayload->FdeKeyInfo[nsid].SecCnt          = DWORD_MASK;
                        pFdeInfoPayload->FdeKeyInfo[nsid].Checksum        = Fde_CaculateCheckSum(pAesKeyInfo);

                        // TCG_PRINTF("set global range ii|%d\n", ii);
                        AplSM_MAESGlobalRangeSetting(i, (nsid << 55), 0xFFFFFFFFFFFFFFFF);
                        nsid++;

                        AplSM_MAESKeySetting(i, AES_KeyInfo.AesKey, AES_KeyInfo.XtsKey, AES_KeyInfo.IV);
                    }
                    // set RLUT
                    for (i = 1; i < MAX_NAMESPACE_CNT; i++)
                    {
                        status = BcmErom_MaesSetRlut(i, LOCKING_RANGE_CNT + i, 1);
                        if (status != cStatusSuccess)
                        {
                            TCG_PRINTF("BcmErom_MaesSetRlut ret|%d\n", status);
                        }
                    }
                }

                bufferSyncEntry.opCode = cBufferOpFormat;
                bufferSyncEntry.nsId   = WORD_MASK;
                bufferSyncEntry.dw10   = pCmd->fde.dw10;

                do
                {   
                    if (HalTimer_GetElapsedTimeSec(lastTick) > TCG_IPCC_TIMEOUT)
                    {
                        TCG_PRINTF("Format all ns IPCC time out\n");
                        break;
                    }
                    error = Extra_SendSyncMsg(cEx2Buffer_SqSyncCmd, &bufferSyncEntry, sizeof(IPCCEx2Buffer_t));
                } while (error != cEcNoError);
            }
            else
            {
                IPCCEx2Buffer_t bufferSyncEntry;
                MEM_CLR((void *)&bufferSyncEntry, sizeof(IPCCEx2Buffer_t));

                if (pCmd->fde.flag) 
                {
                    if (pCmd->fde.nsid == 1) // namespace 1
                    {
                        TcgChangeKey(0);    // for Global Range
                        for (U8 j = 1; j <= LOCKING_RANGE_CNT; j++)
                            TcgEraseKey(j); // Erase Key (7a)

                        // update keys to Key RAM and NAND, no need to check the Transaction State for Revert
                        LockingRangeTable_Update();
                    }
                    else // namespace 2 ~ 16 
                    {
                        nsid = 2; // NSID is 1-based to setting in LBA, NSID 1 has been set previously
                        for (i = LOCKING_RANGE_CNT + 1; i < (LOCKING_RANGE_CNT + 1 + (MAX_NAMESPACE_CNT - 1)); i++)
                        {
                            if (HalEhsm_BcmGenRanBits(640, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pOutputBuf)))
                            {
                                TCG_PRINTF("Gen MEK fail\n");
                            }

                            MEM_COPY(AES_KeyInfo.AesKey, pOutputBuf, BCM_MAES_KEY_SIZE);
                            MEM_COPY(AES_KeyInfo.XtsKey, &pOutputBuf[8], BCM_MAES_KEY_SIZE);
                            MEM_COPY(AES_KeyInfo.IV, &pOutputBuf[16], BCM_MAES_IV_SIZE);
                            
                            MEM_COPY(pFdeInfoPayload->FdeKeyInfo[nsid].AESKey, pOutputBuf, BCM_MAES_KEY_SIZE);
                            MEM_COPY(pFdeInfoPayload->FdeKeyInfo[nsid].XTSKey, &pOutputBuf[8], BCM_MAES_KEY_SIZE);
                            MEM_COPY(pFdeInfoPayload->FdeKeyInfo[nsid].IV, &pOutputBuf[16], BCM_MAES_IV_SIZE);

                            pFdeInfoPayload->FdeKeyInfo[nsid].AESKeyType      = FDE_KEY_TYPE;
                            pFdeInfoPayload->FdeKeyInfo[nsid].NameSpaceIdx0   = nsid;
                            pFdeInfoPayload->FdeKeyInfo[nsid].StartLba        = 0;
                            pFdeInfoPayload->FdeKeyInfo[nsid].SecCnt          = DWORD_MASK;
                            pFdeInfoPayload->FdeKeyInfo[nsid].Checksum        = Fde_CaculateCheckSum(pAesKeyInfo);

                            // TCG_PRINTF("set global range ii|%d\n", ii);
                            AplSM_MAESGlobalRangeSetting(i, (nsid << 55), 0xFFFFFFFFFFFFFFFF);
                            nsid++;

                            AplSM_MAESKeySetting(i, AES_KeyInfo.AesKey, AES_KeyInfo.XtsKey, AES_KeyInfo.IV);
                        }
                    }
                }

                bufferSyncEntry.opCode = cBufferOpFormat;
                bufferSyncEntry.nsId   = pCmd->fde.nsid;
                bufferSyncEntry.dw10   = pCmd->fde.dw10;

                do
                {   
                    if (HalTimer_GetElapsedTimeSec(lastTick) > TCG_IPCC_TIMEOUT)
                    {
                        TCG_PRINTF("Format 1 ns IPCC time out\n");
                        break;
                    } 
                    error = Extra_SendSyncMsg(cEx2Buffer_SqSyncCmd, &bufferSyncEntry, sizeof(IPCCEx2Buffer_t));
                } while (error != cEcNoError);
            }
        }
            break;
        case cExtraOpFdeSanitize:
        {
            IpcAdminStatusEntry_t adminStsEntry;
            MEM_CLR((void *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));

            TcgChangeKey(0);    // for Global Range
            for (U8 j = 1; j <= LOCKING_RANGE_CNT; j++)
                TcgEraseKey(j); // Erase Key (7a)

            // update keys to Key RAM and NAND, no need to check the Transaction State for Revert
            LockingRangeTable_Update();

            nsid = 2; // NSID is 1-based to setting in LBA, NSID 1 has been set previously
            for (i = LOCKING_RANGE_CNT + 1; i < (LOCKING_RANGE_CNT + 1 + (MAX_NAMESPACE_CNT - 1)); i++)
            {
                if (HalEhsm_BcmGenRanBits(640, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pOutputBuf)))
                {
                    TCG_PRINTF("Gen MEK fail\n");
                }

                MEM_COPY(AES_KeyInfo.AesKey, pOutputBuf, BCM_MAES_KEY_SIZE);
                MEM_COPY(AES_KeyInfo.XtsKey, &pOutputBuf[8], BCM_MAES_KEY_SIZE);
                MEM_COPY(AES_KeyInfo.IV, &pOutputBuf[16], BCM_MAES_IV_SIZE);
                
                MEM_COPY(pFdeInfoPayload->FdeKeyInfo[nsid].AESKey, pOutputBuf, BCM_MAES_KEY_SIZE);
                MEM_COPY(pFdeInfoPayload->FdeKeyInfo[nsid].XTSKey, &pOutputBuf[8], BCM_MAES_KEY_SIZE);
                MEM_COPY(pFdeInfoPayload->FdeKeyInfo[nsid].IV, &pOutputBuf[16], BCM_MAES_IV_SIZE);

                pFdeInfoPayload->FdeKeyInfo[nsid].AESKeyType      = FDE_KEY_TYPE;
                pFdeInfoPayload->FdeKeyInfo[nsid].NameSpaceIdx0   = nsid;
                pFdeInfoPayload->FdeKeyInfo[nsid].StartLba        = 0;
                pFdeInfoPayload->FdeKeyInfo[nsid].SecCnt          = DWORD_MASK;
                pFdeInfoPayload->FdeKeyInfo[nsid].Checksum        = Fde_CaculateCheckSum(pAesKeyInfo);

                // TCG_PRINTF("set global range ii|%d\n", ii);
                AplSM_MAESGlobalRangeSetting(i, (nsid << 55), 0xFFFFFFFFFFFFFFFF);
                nsid++;

                AplSM_MAESKeySetting(i, AES_KeyInfo.AesKey, AES_KeyInfo.XtsKey, AES_KeyInfo.IV);
            }
            // set RLUT
            for (i = 1; i < MAX_NAMESPACE_CNT; i++)
            {
                status = BcmErom_MaesSetRlut(i, LOCKING_RANGE_CNT + i, 1);
                if (status != cStatusSuccess)
                {
                    TCG_PRINTF("BcmErom_MaesSetRlut ret|%d\n", status);
                }
            }

            adminStsEntry.pCallBackState = pCmd->pCallBackState;
            adminStsEntry.hostCmdId      = pCmd->hostCmdId;
            adminStsEntry.state          = TRUE;
            adminStsEntry.isMiCmd        = pCmd->isMiCmd;

            do
            {
                if (HalTimer_GetElapsedTimeSec(lastTick) > TCG_IPCC_TIMEOUT)
                {
                    TCG_PRINTF("Sanitize IPCC time out\n");
                    break;
                } 
                error = Extra_SendSyncMsg(cExAd_SqAdCmd, &adminStsEntry, sizeof(IpcAdminStatusEntry_t));
            } while (error != cEcNoError);
        }  
            break;
        default:
            TCG_PRINTF("Err op|0x%2x \n", opCode);
            break;
    }

    HalNvme_QArbEnable(true);
    SyIn_Synchronize(SI_AREA_FDE, SYSINFO_WRITE, SI_SYNC_BY_FDE, SI_REQUEST_DEFAULT_ID, NULL, TRUE);

    TCG_PRINTF("Reset key done\n");
}

#if CO_SUPPORT_AES
#if CO_SUPPORT_KEY_WRAP

//translate Authority to Range No for Single User Mode
//In Single User Mode User1 vs. global range, User2 vs. Range 1 ... or User(N+1) vs. RangeN
DRAM_CODE U8 SingleUserGetRange(U64 auth)
{
    U32 rngIdx = 0xFFFF;
    U8  rngNo = 0xFF;
    if (((U32)auth < (U32)UID_AUTHORITY_USER1) || ((U32)auth > (U32)UID_AUTHORITY_USER9))
    {
        TCG_PRINTF("NG! SingleUserGetRange, Auth:%x%x\n", U64_TO_U32_H(auth), U64_TO_U32_L(auth));
        return 0xFF;
    }

    rngNo = (U8)(auth - UID_AUTHORITY_USER1);

    if (auth == UID_AUTHORITY_USER1)
    {
        rngIdx = (U32)UID_K_AES_256_GRANGE_KEY; // G Range vs User 1
    }
    else
    {
        rngIdx = (U32)(auth - 1);   // Range N vs User(N+1)
    }

    // Double Check
    if ( G3.b.mWKey[rngNo].idx != rngIdx)
    {
        return 0xFF;
    }

    return rngNo;
}

// Get KDF from Chanllege
// Todo: Seed and Hash Cnt?
DRAM_CODE void Get_KeyWrap_KEK(U8 *pPwd, U8 len, U8 range, U32 *pKEK2, BOOL bGenSalt)
{
    U8 y;
    TCG_PRINTF("Get_KeyWrap_KEK, range:%x\n", range);

    if (range > LOCKING_RANGE_CNT)
    {
        TCG_PRINTF("invalid range\n");
        return;
    }

    if (bGenSalt || (G3.b.mWKey[range].state != TCG_KEY_WRAPPED))
    {
        TCG_PRINTF("GenSalt\n");
        AplSM_GenKey(G3.b.mWKey[range].Salt, 8);
        G3.b.mWKey[range].state = TCG_KEY_UNWRAPPED;
    }

    AplSM_PBKDF2((U32 *)pPwd, (U32)len, G3.b.mWKey[range].Salt, pKEK2);
}

DRAM_CODE void Get_OpalKDF(U8 *pPwd, U8 len, U32 auth, U32 *pOpalKEK)
{
    U8 y;

    for (y = 0; y < (TCG_ADMINCNT + TCG_USERCNT + 1); y++)
    {
        if (auth == G3.b.mOpalWrapKEK[y].idx)
            break;
    }

    if (G3.b.mOpalWrapKEK[y].state != TCG_KEY_WRAPPED)
    {
        AplSM_GenKey(G3.b.mOpalWrapKEK[y].Salt, 8);
        G3.b.mOpalWrapKEK[y].state = TCG_KEY_UNWRAPPED;
    }

    AplSM_PBKDF2((U32 *)pPwd, (U32)len, G3.b.mOpalWrapKEK[y].Salt, pOpalKEK);
}

// Wrap "WrapKEK" (by OpalKDF) to "G3.b.mOpalWrapKEK[]"
DRAM_CODE int TcgOpalWrapKEK(U8* chanllege, U8 len, U32 auth)
{
    U32 checksum = 0;
    U32 y;

    TCG_PRINTF("<OpalWKEK> ");

    for (y = 0; y < KW_OPAL_SIZE; y++)
    {
        if (auth == G3.b.mOpalWrapKEK[y].idx)
            break;
    }
    if (y == KW_OPAL_SIZE)
    {
        TCG_PRINTF("!!NG\n");
        return -1;
    }

    Get_OpalKDF(chanllege, len, auth, OpalKDF);

    for (int i = 0; i < 8; i++)
        checksum += (U32)WrapKEK[i];

    WrapIV[0] = checksum;
    WrapIV[1] = G3.b.mOpalWrapKEK[y].idx;

    // Fill parameters in
    WrapPara[0] = (U32)OpalKDF;
    WrapPara[1] = 256;
    WrapPara[2] = (U32)WrapIV;
    WrapPara[3] = 128;

    // Start to wrap key
#ifdef _TCG_DEBUG
    for (int i = 0; i < 1; i++)
        TCG_PRINTF("<- %x\n", G3.b.mOpalWrapKEK[y].WrappedOpalKEK[i]);
#endif
    AplSM_AES_KeyWrap(WrapKEK, WrapKeyOut, AES_KEY_UN_WRAP_OPAL_LEN, WrapPara, WrapIVOut);
#ifdef _TCG_DEBUG
    for (int i = 0; i < 1; i++)
        TCG_PRINTF("-> %x\n", WrapKeyOut[i]);
#endif

    MEM_COPY(G3.b.mOpalWrapKEK[y].WrappedOpalKEK, WrapKeyOut, sizeof(WrapKeyOut));
    MEM_COPY(G3.b.mOpalWrapKEK[y].icv, WrapIVOut, sizeof(WrapIVOut));
    G3.b.mOpalWrapKEK[y].state = TCG_KEY_WRAPPED;

    D_PRINTF("\n");
    return 0;
}

// Unwrap "G3.b.mOpalWrapKEK[]" (by OpalKDF) to WrapKEK"
DRAM_CODE int TcgOpalUnWrapKEK(U8* chanllege, U8 len, U32 auth)
{
    U32 checksum = 0;
    U32 y;

    TCG_PRINTF("<OpalUwKEK> ");
    for (y = 0; y < KW_OPAL_SIZE; y++)
    {
        if (auth == G3.b.mOpalWrapKEK[y].idx)
            break;
    }
    if (y == KW_OPAL_SIZE)
    {
        TCG_PRINTF("!!NG\n");
        return -1;
    }

    if (G3.b.mOpalWrapKEK[y].state != TCG_KEY_WRAPPED)
    {
        TCG_PRINTF("%02x NULL NG\n", y);
        MEM_CLR(OpalKDF, sizeof(OpalKDF)); // clear OpalKEK
        return -1;
    }

    Get_OpalKDF(chanllege, len, auth, OpalKDF); // OpalKDF=PBKDF2

    // To unwrap "G3.b.mWOpalKey[i]" with WrapKEK
    WrapPara[0] = (U32)OpalKDF;
    WrapPara[1] = 256;
    WrapPara[2] = (U32)G3.b.mOpalWrapKEK[y].icv;
    WrapPara[3] = 128;

    #ifdef _TCG_DEBUG
    for (int i = 0; i < 1; i++)
        TCG_PRINTF(" <- %x\n", G3.b.mOpalWrapKEK[y].WrappedOpalKEK[i]);
    #endif
    AplSM_AES_KeyUnWrap(G3.b.mOpalWrapKEK[y].WrappedOpalKEK, WrapKeyOut, AES_KEY_UN_WRAP_OPAL_LEN, WrapPara, WrapIVOut);

    for (int i = 0; i < 8; i++)
        checksum += (U32)WrapKeyOut[i];

    // copy to OpalKEK[];
    if ((checksum == WrapIVOut[0]) && (G3.b.mOpalWrapKEK[y].idx == WrapIVOut[1]))
    {
        MEM_COPY(WrapKEK, WrapKeyOut, sizeof(WrapKeyOut));
    #ifdef _TCG_DEBUG
        for (int i = 0; i < 1; i++)
            TCG_PRINTF("-> %x\n", G3.b.mOpalWrapKEK[y].WrappedOpalKEK[i]);
    #endif
        TCG_PRINTF("\n");
        return 0;
    }
    else
    {   // Un-Wrap process fail
        TCG_PRINTF("UW NG %08x\n", WrapKeyOut[0]);
        for (int i = 0; i < 1; i++)   D_PRINTF(" %x", WrapKeyOut[i]);
        return -1;
    }
}

// Erase "G3.b.mOpalWrapKEK[]"
DRAM_CODE void TcgOpalEraseKEK(U32 auth)
{
    U32 y;
    TCG_PRINTF("<OpalErKEK>\n");
    for (y = 0; y < KW_OPAL_SIZE; y++)
    {
        if (auth == G3.b.mOpalWrapKEK[y].idx)
            break;
    }
    if (y == KW_OPAL_SIZE)
    {
        TCG_PRINTF("!! NG\n");
        return;
    }
    MEM_CLR(G3.b.mOpalWrapKEK[y].WrappedOpalKEK, sizeof(G3.b.mOpalWrapKEK[0].WrappedOpalKEK));
    MEM_CLR(G3.b.mOpalWrapKEK[y].icv, sizeof(G3.b.mOpalWrapKEK[0].icv));
    G3.b.mOpalWrapKEK[y].state = TCG_KEY_NULL;
}

// Wrap the Range Key (G3.b.mWKey[range].DEK.AES_key) with KEK
DRAM_CODE void Aes_KeyWrap(U8 range, U32* pKEK)
{
    U32 checksum = 0;
    U32 *tmp;

    if (G3.b.mWKey[range].state != TCG_KEY_UNWRAPPED)
    {
        TCG_PRINTF("<KW> !!G3.WK[%2x].state = %x\n", range, G3.b.mWKey[range].state);
        return;
    }

    TCG_PRINTF("<KW>G3Rng|%2x\n", range);

    tmp = (U32*)(&G3.b.mWKey[range].DEK.AES_key[0]);

    for (int i = 0; i < AES_KEY_UN_WRAP_OPAL_LEN; i++)
    {
        checksum += *tmp;
        tmp++;
    }

    MEM_CLR(WrapIV, sizeof(WrapIV));
    WrapIV[0] = checksum;
    WrapIV[1] = range;

    // Fill parameters in
    WrapPara[0] = (U32) pKEK;
    WrapPara[1] = 256;
    WrapPara[2] = (U32) WrapIV;
    WrapPara[3] = 128;

    // Start to wrap key
#ifdef _TCG_DEBUG
    for (int i = 0; i < 1; i++)
        TCG_PRINTF("<- %x\n", G3.b.mWKey[range].DEK.AES_key[i]);
#endif
    AplSM_AES_KeyWrap(G3.b.mWKey[range].DEK.AES_key, WrapKeyOut, AES_KEY_UN_WRAP_OPAL_LEN, WrapPara, WrapIVOut);
#ifdef _TCG_DEBUG
    for (int i = 0; i < 1; i++)
        TCG_PRINTF("-> %x\n", WrapKeyOut[i]);
#endif

    MEM_COPY(G3.b.mWKey[range].DEK.AES_key, WrapKeyOut, sizeof(WrapKeyOut));
    MEM_COPY(G3.b.mWKey[range].icv, WrapIVOut,  sizeof(WrapIVOut));
    G3.b.mWKey[range].state = TCG_KEY_WRAPPED;

    // *WCS TFS Item 168977 [Security] The device does not wipe sensitive data from the memory
    checksum = 0;
    MEM_CLR(WrapIV, sizeof(WrapIV));
    MEM_CLR(WrapPara, sizeof(WrapPara));
    MEM_CLR(WrapIVOut, sizeof(WrapIVOut));
    MEM_CLR(WrapKeyOut, sizeof(WrapKeyOut));
    // &WCS TFS Item 168977 [Security] The device does not wipe sensitive data from the memory
}

// UnWrap the Range Key (G3.b.mWKey[range].key) with KEK
DRAM_CODE void Aes_KeyUnWrap(U8 range, U32* pKEK, U8 target)
{
    U32 checksum=0;
    U32 *tmp;

    if ((G3.b.mWKey[range].state == TCG_KEY_UNWRAPPED) && (target==TO_RAW_KEY_BUF))
    {
        TCG_PRINTF("<KUW> no action Rng=%2x\n", range);
        MEM_COPY(smOtfTcgBakData.mRawKey[range].AES_key, G3.b.mWKey[range].DEK.AES_key, sizeof(smOtfTcgBakData.mRawKey[range].AES_key));
        smOtfTcgBakData.mRawKey[range].state = (S32) TCG_KEY_UNWRAPPED;
        return;
    }

    if (G3.b.mWKey[range].state != TCG_KEY_WRAPPED)
    {
        TCG_PRINTF("<KUW> !!G3.WK[%2x].state = %x\n", range, G3.b.mWKey[range].state);
        return;
    }

    WrapPara[0] = (U32) pKEK;
    WrapPara[1] = 256;
    WrapPara[2] = (U32) G3.b.mWKey[range].icv;
    WrapPara[3] = 128;

    // Start to Un-Wrap
    if (target == TO_MTBL_KEYTBL)
        TCG_PRINTF("<KUW> G3 Rng=%2x\n", range);
    else
        TCG_PRINTF("<KUW> RK Rng=%2x\n", range);
#ifdef _TCG_DEBUG
    for (int i = 0; i < 1; i++)
        TCG_PRINTF(" <- %x\n", G3.b.mWKey[range].DEK.AES_key[i]);
#endif
    AplSM_AES_KeyUnWrap(G3.b.mWKey[range].DEK.AES_key, WrapKeyOut, AES_KEY_UN_WRAP_OPAL_LEN, WrapPara, WrapIVOut);

    tmp = (U32 *)(&WrapKeyOut[0]);
    for (int i = 0; i < AES_KEY_UN_WRAP_OPAL_LEN; i++)
    {
        checksum += *tmp;
        tmp++;
    }

    if ((checksum == WrapIVOut[0]) && (range == WrapIVOut[1]))
    {
        // Un-Wrap process pass!
        if (target == TO_MTBL_KEYTBL)   // G3
        {
            MEM_COPY(G3.b.mWKey[range].DEK.AES_key, WrapKeyOut, sizeof(WrapKeyOut));
            MEM_CLR(G3.b.mWKey[range].icv, sizeof(WrapIVOut));
            G3.b.mWKey[range].state = (S32) TCG_KEY_UNWRAPPED;
#ifdef _TCG_DEBUG
            for (int i = 0; i < 1; i++)
                TCG_PRINTF("-> %x\n", G3.b.mWKey[range].DEK.AES_key[i]);
#endif
        }
        else
        {
            MEM_COPY(smOtfTcgBakData.mRawKey[range].AES_key, WrapKeyOut, sizeof(WrapKeyOut));
            smOtfTcgBakData.mRawKey[range].state = (S32) TCG_KEY_UNWRAPPED;
#ifdef _TCG_DEBUG
            for (int i = 0; i < 1; i++)
                TCG_PRINTF("-> %x\n", smOtfTcgBakData.mRawKey[range].AES_key[i]);
#endif
        }
    }
    else
    {
        // Un-Wrap process fail
        TCG_PRINTF("!! UnWrapNG->%x\n", WrapKeyOut[0]);
        //for (int i = 0; i < 1; i++)   D_PRINTF(" %x", WrapKeyOut[i]);
    }

    // *WCS TFS Item 168977 [Security] The device does not wipe sensitive data from the memory
    checksum = 0;
    MEM_CLR(WrapIV, sizeof(WrapIV));
    MEM_CLR(WrapPara, sizeof(WrapPara));
    MEM_CLR(WrapIVOut, sizeof(WrapIVOut));
    MEM_CLR(WrapKeyOut, sizeof(WrapKeyOut));
    // &WCS TFS Item 168977 [Security] The device does not wipe sensitive data from the memory
}

//*******************************************************************************************
// fetch WKey to RawKey
//*******************************************************************************************
//1. If G3 key state is unwrap or null -> copy G3 key to RawKey Array (smOtfTcgBakData.RawKey[])
//2. If G3 key state is wrap state(LockEnableds are true) ->
//      (1) readlocked=1 and writelocked=1 => clear raw key
//      (2) else => unwrap G3 key
DRAM_CODE void TcgUpdateRawKey(U8 range)
{
    if (G3.b.mWKey[range].state == TCG_KEY_WRAPPED)
    {
        // both write_lock_enable and read_lock_enable are true
        if ((G3.b.mLckLocking_Tbl.val[range].readLocked)
        &&  (G3.b.mLckLocking_Tbl.val[range].writeLocked))
        {
            MEM_CLR(smOtfTcgBakData.mRawKey[range].AES_key, sizeof(G3.b.mWKey[range].DEK.AES_key));
            MEM_CLR(smOtfTcgBakData.mRawKey[range].XTS_key, sizeof(G3.b.mWKey[range].DEK.XTS_key));
            MEM_CLR(smOtfTcgBakData.mRawKey[range].IV,      sizeof(G3.b.mWKey[range].DEK.IV));
            smOtfTcgBakData.mRawKey[range].state = (S32) TCG_KEY_NULL;
        }
        else // readLocked or writeLocked is false
        {
            Aes_KeyUnWrap(range, WrapKEK, TO_RAW_KEY_BUF);// Un-Wrap to RawKey
        }
    }
    else // the G3 key of the range is in unwrap state or null key state
    {
        MEM_COPY(smOtfTcgBakData.mRawKey[range].AES_key, G3.b.mWKey[range].DEK.AES_key, sizeof(G3.b.mWKey[range].DEK.AES_key));
        MEM_COPY(smOtfTcgBakData.mRawKey[range].XTS_key, G3.b.mWKey[range].DEK.XTS_key, sizeof(G3.b.mWKey[range].DEK.XTS_key));
        MEM_COPY(smOtfTcgBakData.mRawKey[range].IV     , G3.b.mWKey[range].DEK.IV     , sizeof(G3.b.mWKey[range].DEK.IV));
        smOtfTcgBakData.mRawKey[range].state = G3.b.mWKey[range].state;
    }
}

//*******************************************************************************************
// Update WKey only
//*******************************************************************************************
// 1. If readlockenabled=1 & writelockenabled=1 & G3 key is at unwrap state
//    -> wrap G3 key
// 2. else if the G3 key is at wrap state
//    -> unwrap G3 key
DRAM_CODE void TcgUpdateWKey(U8 range)
{
    if ((G3.b.mWKey[range].state == TCG_KEY_UNWRAPPED)
     && (G3.b.mLckLocking_Tbl.val[range].writeLockEnabled)
     && (G3.b.mLckLocking_Tbl.val[range].readLockEnabled))
    {
        Aes_KeyWrap((U8) range, WrapKEK);
    }
    else if ((G3.b.mWKey[range].state == TCG_KEY_WRAPPED)
          && (!G3.b.mLckLocking_Tbl.val[range].writeLockEnabled
           || !G3.b.mLckLocking_Tbl.val[range].readLockEnabled))
    {
        Aes_KeyUnWrap(range, WrapKEK, TO_MTBL_KEYTBL);
    }
}
#endif
#endif

DRAM_CODE void TcgMedia_SyInWriteTable(tTcgSyInGrp group, BOOL WriteDefault)
{
    tSI_TCG_TBL *SyInTcgTbl;

    TCG_PRINTF("SyInWrite");
    if (WriteDefault)    // C Table
    {
        SyInTcgTbl = &smSysInfoM7->d.Security.d.TcgcTbl;
        D_PRINTF("Default");
    }
    else                // M Table
    {
        SyInTcgTbl = &smSysInfoM7->d.Security.d.TcgmTbl;
    }

    switch (group)
    {
        case TCG_SYIN_ALL: // Write All
        case TCG_SYIN_G1:
            MEM_COPY(&SyInTcgTbl->G1, &G1, sizeof(tG1));
            D_PRINTF("G1");
            if (group == TCG_SYIN_G1) break;

        case TCG_SYIN_G2:
            MEM_COPY(&SyInTcgTbl->G2, &G2, sizeof(tG2));
            D_PRINTF("G2");
            if (group == TCG_SYIN_G2) break;

        case TCG_SYIN_G3:
            MEM_COPY(&SyInTcgTbl->G3, &G3, sizeof(tG3));
            D_PRINTF("G3");
            break;

        default:
            D_PRINTF("SyinErrorGroup");
    }
    D_PRINTF("\n");

    if (WriteDefault)    // C Table
    {
        TcgMedia_SyInSaveCTblIDVer();
    }
    else                // M Table
    {
        TcgMedia_SyInSaveMTblIDVer();
    }

    return;
}

//================================================================================
//  System Read/Write
//================================================================================
DRAM_CODE void TcgMedia_SyInSaveCTblIDVer(void)
{
    // --------Save cTable ID to Sysinfo--------*
    TCG_PRINTF("cTblID|%x ver|%x\n", G1.b.mTcgTblInfo.ID, G1.b.mTcgTblInfo.ver);

    // Save cTable ID Ver to Sysinfo
    strcpy((char *)tcgSiMisc.d.cIdTxt , "cID");
    tcgSiMisc.d.cId = G1.b.mTcgTblInfo.ID;
    strcpy((char *)tcgSiMisc.d.cVerTxt , "Ver");
    tcgSiMisc.d.cVer = G1.b.mTcgTblInfo.ver;
    // --------Save cTable ID to Sysinfo--------&
}

DRAM_CODE void TcgMedia_SyInSaveMTblIDVer(void)
{
    // --------Save mTable ID to Sysinfo--------*
    TCG_PRINTF("mTblID|%x ver|%x\n", G1.b.mTcgTblInfo.ID, G1.b.mTcgTblInfo.ver);

    // Save mTable ID Ver to Sysinfo
    strcpy((char *)tcgSiMisc.d.mIdTxt, "mID");
    tcgSiMisc.d.mId = G1.b.mTcgTblInfo.ID;
    strcpy((char *)tcgSiMisc.d.mVerTxt, "Ver");
    tcgSiMisc.d.mVer = G1.b.mTcgTblInfo.ver;
    // --------Save mTable ID to Sysinfo--------&
}

DRAM_CODE void TcgMedia_SyInReadTable(tTcgSyInGrp group, BOOL ReadDefault)
{
    tSI_TCG_TBL *SyInTcgTbl;

    TCG_PRINTF("SyInRead");
    if (ReadDefault)    // C Table
    {
        SyInTcgTbl = &smSysInfoM7->d.Security.d.TcgcTbl;
        D_PRINTF("Default");
    }
    else                // M Table
    {
        SyInTcgTbl = &smSysInfoM7->d.Security.d.TcgmTbl;
    }

    switch (group)
    {
        case TCG_SYIN_ALL:
        case TCG_SYIN_G1:
            MEM_COPY(&G1, &SyInTcgTbl->G1, sizeof(tG1));
            D_PRINTF("G1");
            if (group == TCG_SYIN_G1) break;

        case TCG_SYIN_G2:
            MEM_COPY(&G2, &SyInTcgTbl->G2, sizeof(tG2));
            D_PRINTF("G2");
            if (group == TCG_SYIN_G2) break;

        case TCG_SYIN_G3:
            MEM_COPY(&G3, &SyInTcgTbl->G3, sizeof(tG3));
            D_PRINTF("G3");
            break;

        default:
            D_PRINTF("SyinErrorGroup");
    }
    D_PRINTF("\n");

    if ((group == TCG_SYIN_G1) || (group == TCG_SYIN_ALL))
    {
        TCG_PRINTF("SID|");
        for (U8 j = 0; j < 5; j++)
            D_PRINTF("%02X", G1.b.mAdmCPin_Tbl.val[CPIN_SID_IDX].cPin.cPin_val[j]);
    #if TCG_FS_PSID
        D_PRINTF("  PSID|");
        for (U8 j = 0; j < 5; j++)
            D_PRINTF("%02X", G1.b.mAdmCPin_Tbl.val[CPIN_PSID_IDX].cPin.cPin_val[j]);
    #endif
        D_PRINTF("\n");
    }

    return;
}

DRAM_CODE int ChkDefaultTblPattern(void)
{
    if ((G1.b.mTcgTblInfo.ID != TCG_TBL_ID)
        || (G1.b.mTcgTblInfo.ver != (TCG_G1_TAG + TCG_TBL_VER)))
    {
        TCG_PRINTF("Tbl1Err %X|%X|%X|%X\n", TCG_TBL_ID, G1.b.mTcgTblInfo.ID, (TCG_G1_TAG + TCG_TBL_VER), G1.b.mTcgTblInfo.ver);
    }
    else if ((G2.b.mTcgTblInfo.ID != TCG_TBL_ID)
        || (G2.b.mTcgTblInfo.ver != (TCG_G2_TAG + TCG_TBL_VER)))
    {
        TCG_PRINTF("Tbl2Err %X|%X|%X|%X\n", TCG_TBL_ID, G2.b.mTcgTblInfo.ID, (TCG_G2_TAG + TCG_TBL_VER), G2.b.mTcgTblInfo.ver);
    }
    else if ((G3.b.mTcgTblInfo.ID != TCG_TBL_ID)
        || (G3.b.mTcgTblInfo.ver != (TCG_G3_TAG + TCG_TBL_VER)))
    {
        TCG_PRINTF("Tbl3Err %X|%X|%X|%X\n", TCG_TBL_ID, G3.b.mTcgTblInfo.ID, (TCG_G3_TAG + TCG_TBL_VER), G3.b.mTcgTblInfo.ver);
    }
    else if ((G1.b.mEndTag != TCG_END_TAG) || (G2.b.mEndTag != TCG_END_TAG) || (G3.b.mEndTag != TCG_END_TAG))
    {
        TCG_PRINTF("TblEndErr %x|%x|%x\n", G1.b.mEndTag, G2.b.mEndTag, G3.b.mEndTag);
    }
    else
    {
        TCG_PRINTF("TcgTbl ver=%08x\n", TCG_TBL_VER);
        return zOK;
    }

    D_PRINTF("[TCG ]\033[7;31m TcgTbl Err!!\033[m\n");
    return zNG;
}

DRAM_CODE void TcgBridgeRoutine(BridgeRoutineOP_t BROP)
{
    switch (BROP)
    {
#if 0
        case BROP_FORMAT_BACKUP:
            TcgBridgeBackup();
            break;

        case BROP_FORMAT_RESTORE:
            TcgBridgeRestore();
            break;
#endif
        case BROP_FWUPDATE_BACKUP:   // Bridge Operater before OTF FW Update
            TcgBridgeBackupLockStatus();
            break;

        case BROP_FWUPDATE_RESTORE:  // Bridge Operater after OTFFW Update
            TcgBridgeRestoreLckStatus();
            break;

        case BROP_FOB_FORMAT:
            TcgBridgeFOBFormat();
            break;

        default:
            break;
    }
}

// reset CPin tries count
DRAM_CODE void CPinTbl_Reset(void)
{
    U8 j;

    for (j = 0; j < G1.b.mAdmCPin_Tbl.hdr.rowCnt; j++)
    {
        G1.b.mAdmCPin_Tbl.val[j].tries = 0;
    }

    for (j = 0; j < G3.b.mLckCPin_Tbl.hdr.rowCnt; j++)
    {
        G3.b.mLckCPin_Tbl.val[j].tries = 0;
    }
}

//
//MbrCtrlTbl Power-On or Porgrammatic Reset
//
//  set 'Done' bit according to reset type and DoneOnReset setting
//
DRAM_CODE void MbrCtrlTbl_Reset(U8 type)
{
    U8 i;

    for (i = 1; i <= G3.b.mLckMbrCtrl_Tbl.val[0].doneOnReset[0]; i++)
    {
        if (G3.b.mLckMbrCtrl_Tbl.val[0].doneOnReset[i] == type)
        {
//souts("MBR DOR!");
            G3.b.mLckMbrCtrl_Tbl.val[0].done = FALSE;
            break;
        }
    }

    if ((G3.b.mLckMbrCtrl_Tbl.val[0].enable == TRUE) && (G3.b.mLckMbrCtrl_Tbl.val[0].done == FALSE))
    {
        tcgSiShVar.mTcgStatus |= MBR_SHADOW_MODE;
        Status_t status = cStatusSuccess;

        Tcg_MBRShadowModeSet(TRUE);
    }
    else
    {
        tcgSiShVar.mTcgStatus &= (~MBR_SHADOW_MODE);
        Status_t status = cStatusSuccess;

        Tcg_MBRShadowModeSet(FALSE);
    }
    return;
}

DRAM_CODE void SingleUser_Update(void)
{
    if ((tcgSiShVar.mTcgStatus&TCG_ACTIVATED) == 0)
    {
        G2.b.mLckLockingInfo_Tbl.val[0].rangeStartLengthPolicy = 1; // set default as 1
        mSgUser.range = 0;
        mSgUser.cnt = 0;
        return;
    }

    mSgUser.policy = G2.b.mLckLockingInfo_Tbl.val[0].rangeStartLengthPolicy;
    if (G2.b.mLckLockingInfo_Tbl.val[0].singleUserModeRange[0] == UID_LOCKING)
    {
        // EntireLocking
        mSgUser.range = 0xFFFF;
        mSgUser.cnt   = LOCKING_RANGE_CNT + 1;
    }
    else
    {
        U64 tmp64;
        U8 i, j;

        mSgUser.range = 0;
        mSgUser.cnt   = 0;
        for (i = 0; i < (LOCKING_RANGE_CNT + 1); i++)
        {
            tmp64 = G2.b.mLckLockingInfo_Tbl.val[0].singleUserModeRange[i];
            if (tmp64)
            {
                for (j = 0; j < (LOCKING_RANGE_CNT + 1); j++)
                {
                    if (tmp64 == G3.b.mLckLocking_Tbl.val[j].uid)
                    {
                        mSgUser.range |= (0x01 << j);
                        mSgUser.cnt++;
                        break;
                    }
                }
            }
            else
            {
                break;
            }
        }
    }

}

DRAM_CODE void DataStoreAddr_Update(void)
{
    U32 offset = 0;
    U8  i = 0, tblRow;

    for (tblRow = 0; tblRow < G2.b.mLckTbl_Tbl.hdr.rowCnt; tblRow++)
    {
        if (G2.b.mLckTbl_Tbl.val[tblRow].uid == UID_TABLE_DATASTORE)
            break;
    }

    mDataStoreAddr[0].offset = 0;
    mDataStoreAddr[0].length = G2.b.mLckTbl_Tbl.val[tblRow].rows;
    TCG_PRINTF("DS00: %08X %08X\n", mDataStoreAddr[0].offset, mDataStoreAddr[0].length);
    for (i = 1; i < DSTBL_MAX_NUM; i++)
    {
        offset += G2.b.mLckTbl_Tbl.val[tblRow + i - 1].rows;

        mDataStoreAddr[i].offset = offset;
        mDataStoreAddr[i].length = G2.b.mLckTbl_Tbl.val[tblRow + i].rows;

        if (mDataStoreAddr[i].length)
        {
            TCG_PRINTF("DS%02X: %08X %08X\n", i, mDataStoreAddr[i].offset, mDataStoreAddr[i].length);
        }
    }
}

//deal with STACK_RESET only, Core 3.3.4.7.5
DRAM_CODE U16 HandleComIDRequest(U8* buf)
{
    U8  errCode = 0;
    U16 tmp16;
    U16 i = 0;
    U32 tmp32 = 0;
    //mtBUFFER_ADDRESS bufAddr;

    // Get data from host and store in ATACmdBuf
    // TCG_PRINTF("[TCG] %s: ", __FUNCTION__);

    HiByte(tmp16) = buf[i++];       //should be the same as the ComID @ ATA register
    LoByte(tmp16) = buf[i++];
    if (tmp16 != BASE_COMID)   //mAtaCmd.ComID)
    {
        TCG_PRINTF("tmp brings %2X\n", tmp16);
        errCode = 0xF0;   goto REQUEST_NG;
    }

    HiByte(tmp16) = buf[i++];       //0x0000 for static ComID
    LoByte(tmp16) = buf[i++];
    if (tmp16 != 0x00)
    {
        errCode = 0xF1;   goto REQUEST_NG;
    }

    HiByte(HiWord(tmp32)) = buf[i++];
    LoByte(HiWord(tmp32)) = buf[i++];
    HiByte(LoWord(tmp32)) = buf[i++];
    LoByte(LoWord(tmp32)) = buf[i++];

    if (tmp32 != 0x02)                 // TODO: how to reponse if not STACK_RESET request?
    {
        errCode = 0xF2;   goto REQUEST_NG;
    }
#if 0  //reserved bytes, ignore for DM test.
    for (;i < (mAtaCmd.length * 512); i++)
    {
        if (buf[i]!=0)
        {
            errCode = 0xF3;   goto REQUEST_NG;
        }
    }
#endif
    TcgStackReset();

    //MEM_SET(gDataBuf, 0x00, TCG_BUF_LEN);    // Clear Tcg Recv Buffer
    //for (i = 0; i < 7;i++)
    //    gDataBuf[i]=buf[i];
    //gDataBuf[11]=0x04;                   // Available Data Length

    TCG_PRINTF("OK\n");
    return TRUE;


REQUEST_NG:
    mHandleComIDRequest  = 0x02;       //TODO: need to check...
    mHandleComIDResponse = 0x01;
    //gDataBuf[15]=0x01;                   //00 00 00 01 for Failure

    TCG_PRINTF("NG %2X\n", errCode);
    return TRUE;
}

DRAM_CODE void TcgStackReset(void)
{
    //TCG_PRINTF("TcgSReset\n");
    //STACT_RESET processing
    if (mSessionManager.state == SESSION_START)
        Tcg_ResetSessionManager();

    HostPropertiesReset();

    mHandleComIDRequest  = 0x02;
    mHandleComIDResponse = 0x00;

    gTcgCmdState=ST_AWAIT_IF_SEND;       //need to reply status...
}

DRAM_CODE U16 TcgTperReset(void)
{
    TCG_PRINTF("%s: ", __FUNCTION__);

    if (G1.b.mAdmTPerInfo_Tbl.val[0].preset == TRUE)
    {
        D_PRINTF("OK\n");
        if (mSessionManager.state == SESSION_START)
            Tcg_ResetSessionManager();

        HostPropertiesReset();

        LockingTbl_Reset(Programmatic);     // LckLocking_Tbl "ProgrammaReset"
        LockingRangeTable_Update();         //Update Read/Write LockedTable for Media Read/Write control

        MbrCtrlTbl_Reset(Programmatic);

        gTcgCmdState = ST_AWAIT_IF_SEND;

        return TRUE;
    }
    else
    {
        D_PRINTF("NG\n");
        return FALSE;
    }
}

DRAM_CODE void TcgHardReset(void)
{
    TCG_PRINTF("HardReset\n");

    if (mSessionManager.state == SESSION_START)
        Tcg_ResetSessionManager();

    HostPropertiesReset();

    LockingTbl_Reset(PowerCycle);       // LckLocking_Tbl "ProgrammaReset"
    LockingRangeTable_Update();         // Update Read/Write LockedTable for Media Read/Write control

    MbrCtrlTbl_Reset(PowerCycle);
#if CO_SUPPORT_BLOCK_SID_AUTH
    if (tcgSiShVar.mTcgStatus & SID_HW_RESET)
        tcgSiShVar.mTcgStatus &= ~(SID_BLOCKED + SID_HW_RESET);      // Clear Events are reset when a Clear Event occurs
#endif
    gTcgCmdState = ST_AWAIT_IF_SEND;
}

DRAM_CODE int Write2Mtable(U8 *tBuf, U32 tLen, U32 setColNo, U8 listIdx)
{
    U64 uidAuthClass;
    U8  errCode = 0;
    U8  i = 0;
    U8  y;

    TCG_PRINTF("M_Set|Col<%X> Len<%X> ", (U32)setColNo, (U32)tLen);

    switch (invokingUID.all >> 32)
    {
    case UID_ACE >> 32:
            if (mSessionManager.SPID.all == UID_SP_ADMIN)
            {
                errCode = 0x80; goto Exit_Write2Mtable;
            }
            else if (mSessionManager.SPID.all == UID_SP_LOCKING)
            {
                for (y = 0; y < G3.b.mLckACE_Tbl.hdr.rowCnt; y++)
                {
                    if (invokingUID.all == G3.b.mLckACE_Tbl.val[y].uid)
                        break;
                }
                if (y == G3.b.mLckACE_Tbl.hdr.rowCnt)
                {
                    errCode = 0x81; goto Exit_Write2Mtable;
                }
                switch (setColNo)
                {
                    case 3:  //BooleanExpr
                        //ACE_C_PIN_UserX_Set_PIN shall only accept "Admins" and "Admins OR UserX"
                        if ((invokingUID.all & 0xFFFFFFFFFFFFFF00) == UID_ACE_C_PIN_USER_SET_PIN)
                        {
                            if (listIdx == 0)
                            {
                                // 1st Auth must be Admins
                                if (*(U64 *)tBuf != UID_AUTHORITY_ADMINS)
                                {
                                    errCode = 0x85; goto Exit_Write2Mtable;
                                }
                                else
                                {
                                    G3.b.mLckACE_Tbl.val[y].booleanExpr[1] = 0; //clear next cell
                                }
                            }
                            else if (listIdx == 1)
                            {
                                // must be userMMMM
                                //User UID can only be UserX
                                uidAuthClass = *(U64 *)tBuf & 0xFFFFFFFFFFFFFF00;
                                if (uidAuthClass != UID_AUTHORITY_USERS)
                                {
                                    errCode = 0x86; goto Exit_Write2Mtable;
                                }

                                i = *(U64 *)tBuf & 0xFF;
                                if (i != (invokingUID.all & 0xff))
                                {
                                    errCode = 0x87; goto Exit_Write2Mtable;
                                }
                            }
                            else //too many elements
                            {
                                errCode = 0x88; goto Exit_Write2Mtable;
                            }
                        }
                        else
                        {
                            if (listIdx >= LCK_ACE_BOOLEXPR_CNT)
                            {
                                errCode = 0x8A; goto Exit_Write2Mtable;
                            }

                            uidAuthClass = *(U64 *)tBuf & 0xFFFFFFFFFFFFFF00;
                            i = *(U64 *)tBuf & 0xFF;
                            if (uidAuthClass == UID_AUTHORITY_ADMINX)
                            {
                                if (i > TCG_ADMINCNT)
                                {
                                    errCode = 0x8B; goto Exit_Write2Mtable;
                                }
                            }
                            else if (uidAuthClass == UID_AUTHORITY_USERS)
                            {
                                if (i > TCG_USERCNT)
                                {
                                    errCode = 0x8C; goto Exit_Write2Mtable;
                                }
                            }
                            else if ((*(U64 *)tBuf != UID_AUTHORITY_ADMINS) &&  (*(U64 *)tBuf != UID_AUTHORITY_ANYBODY))  // EHDD
                            {
                                errCode = 0x8D; goto Exit_Write2Mtable;
                            }

                            // test case D1-1-1-1-13  , (n user_x, 1 admin_x)
                            if (listIdx)
                            {
                                uidAuthClass = *(U64 *)tBuf;
                                for (i = 0; i < listIdx; i++)
                                {
                                    if (uidAuthClass == (G3.b.mLckACE_Tbl.val[y].booleanExpr[i]))
                                    {
                                        errCode = 0x8E; goto Exit_Write2Mtable;
                                    }
                                }
                            }
                            else
                            {
                                // (listIdx==0) // 1st element
                                for (i = 0; i < LCK_ACE_BOOLEXPR_CNT; i++)
                                {
                                    G3.b.mLckACE_Tbl.val[y].booleanExpr[i] = 0;
                                }
                            }
                        }

                        G3.b.mLckACE_Tbl.val[y].booleanExpr[listIdx] = *(U64 *)tBuf;
                        G3MtableChanged = TRUE;
                        break;
                    default:
                        errCode = 0x8F; goto Exit_Write2Mtable;
                }
            }
            break; // case 0x00000008 : ACE table

    case UID_AUTHORITY >> 32:
            if (mSessionManager.SPID.all == UID_SP_ADMIN)
            {
                for (y = 0; y < G1.b.mAdmAuthority_Tbl.hdr.rowCnt; y++)
                {
                    if (invokingUID.all == G1.b.mAdmAuthority_Tbl.val[y].uid)
                        break;
                    }
                if (y == G1.b.mAdmAuthority_Tbl.hdr.rowCnt)
                {
                    errCode = 0x90; goto Exit_Write2Mtable;
                }
                switch (setColNo)
                {
                    case 5: // Enabled
                        D_PRINTF("* %02X", tBuf[0]);
                        if (((*(BOOL *)tBuf) != 0) && ((*(BOOL *)tBuf) != 1))
                        {  // for Lenovo provide script (TCGMain_AutoBrief_PCIe.srt)
                            errCode = 0x9d; goto Exit_Write2Mtable;
                        }

                        G1.b.mAdmAuthority_Tbl.val[y].enabled = *(BOOL *)tBuf;
                        G1MtableChanged = TRUE;
                        break;

                    default:
                        errCode = 0x91; goto Exit_Write2Mtable;
                }
            }
            else if (mSessionManager.SPID.all == UID_SP_LOCKING)
            {
                for (y = 0; y < G3.b.mLckAuthority_Tbl.hdr.rowCnt; y++)
                {
                    if (invokingUID.all == G3.b.mLckAuthority_Tbl.val[y].uid)
                        break;
                }
                if (y == G3.b.mLckAuthority_Tbl.hdr.rowCnt)
                {
                    errCode = 0x92; goto Exit_Write2Mtable;
                }
                switch (setColNo)
                {
                    case 2: // CommonName
                        MEM_CLR(G3.b.mLckAuthority_Tbl.val[y].commonName, sizeof(G3.b.mLckAuthority_Tbl.val[y].commonName));
                        MEM_COPY(G3.b.mLckAuthority_Tbl.val[y].commonName, tBuf, tLen);
                        G3MtableChanged = TRUE;
                        break;

                    case 5: // Enabled
                        D_PRINTF("* %02X", tBuf[0]);
                        if (((*(BOOL *)tBuf) != 0) && ((*(BOOL *)tBuf) != 1))
                        {  // for Lenovo provide script (TCGMain_AutoBrief_PCIe.srt)
                            errCode=0xb2; goto Exit_Write2Mtable;
                        }

                        G3.b.mLckAuthority_Tbl.val[y].enabled = *(BOOL *)tBuf;
                        G3MtableChanged = TRUE;
                    #if CO_SUPPORT_KEY_WRAP
                    #if CO_SUPPORT_AES
                            if (TCG_ACT_IN_OPAL())
                            {
                                uidAuthClass = UID_CPIN + invokingUID.dw[0];
                                for (y = 0; y < G3.b.mLckCPin_Tbl.hdr.rowCnt; y++)
                                {
                                    if (uidAuthClass == G3.b.mLckCPin_Tbl.val[y].uid)
                                        break;
                                }
                                if (G3.b.mLckCPin_Tbl.val[y].cPin.cPin_Tag == CPIN_TBL_INVALID)
                                { // no password
                                    if (tBuf == FALSE)
                                    {
                                        TcgOpalEraseKEK((U32)uidAuthClass);
                                    }
                                    else
                                    {
                                        TcgOpalWrapKEK(NULL, 0, (U32)uidAuthClass);
                                    }
                                }
                            }
                    #endif
                    #endif
                        break;
                    default:
                        errCode = 0x94; goto Exit_Write2Mtable;
                }
            }
            break;  // case 0x00000009 : Authority table

    case UID_CPIN >> 32:
            if (mSessionManager.SPID.all == UID_SP_ADMIN)
            {
                for (y = 0; y < G1.b.mAdmCPin_Tbl.hdr.rowCnt; y++)
                {
                    if (invokingUID.all == G1.b.mAdmCPin_Tbl.val[y].uid)
                        break;
                }
                if (y == G1.b.mAdmCPin_Tbl.hdr.rowCnt)
                {
                    errCode = 0xB0; goto Exit_Write2Mtable;
                }
                switch (setColNo)
                {
                    case 3: // PIN
                        if (tLen > CPIN_LENGTH)
                        {
                            errCode = 0xB1; goto Exit_Write2Mtable;
                        }
                    #if TCG_FS_PSID
                            if (G1.b.mAdmCPin_Tbl.val[y].uid == UID_CPIN_PSID)
                            {
                                // check PSID PW is written or not?
                                if ((IsMsidCompare(y) == zNG) || (IsMsidCompare(CPIN_SID_IDX) == zNG))
                                {
                                    errCode = 0xB2; goto Exit_Write2Mtable;
                                }
                                else
                                { // copy G1 cTbl to mTbl, other G1 data might be reverted too.
                                    TcgMedia_SyInReadTable(TCG_SYIN_G1, TRUE);
                                }
                            }
                    #endif
                    #if CO_SUPPORT_KEY_WRAP
                            if (G1.b.mAdmCPin_Tbl.val[y].uid == UID_CPIN_SID)
                            {
                                mSessionManager.HtChallenge[0] = tLen;
                                for (i = 0; i < tLen; i++)
                                    mSessionManager.HtChallenge[i + 1] = tBuf[i];
                            }
                    #endif
                        if (tLen)
                        {
                            //TCG_PRINTF("%08x\n", *(U32*)tBuf);
                            Tcg_GenPBKDF(tBuf, (U8)tLen, &G1.b.mAdmCPin_Tbl.val[y].cPin);
                            // *WCS TFS Item 168904 [Security] Current implementation disclosure the info about passwords length
                            //G1.b.mAdmCPin_Tbl.val[y].pwd[0] = SHA256_DIGEST_SIZE;
                            // &WCS TFS Item 168904 [Security] Current implementation disclosure the info about passwords length
                        #if TCG_FS_PSID
                                if (G1.b.mAdmCPin_Tbl.val[y].uid == UID_CPIN_PSID)
                                {
                                    #if 1
                                        //update c-table
                                        TcgMedia_SyInWriteTable(TCG_SYIN_G1, TRUE);
                                        SyIn_Synchronize(SI_AREA_SECURITY, SYSINFO_WRITE, SI_SYNC_BY_TCG, NULL, NULL, TRUE);

                                        MEM_COPY(smSysInfoM7->d.MPInfo.d.PSID, G1.b.mAdmCPin_Tbl.val[CPIN_PSID_IDX].cPin.cPin_val, CPIN_LENGTH + CPIN_SALT_LEN);
                                        smSysInfoM7->d.MPInfo.d.TagPSID = SI_TAG_TCG;
                                        SyIn_Synchronize(SI_AREA_SECURITY, SYSINFO_WRITE, SI_SYNC_BY_TCG, NULL, NULL, TRUE);
                                    #else
                                        //update c-table
                                        TcgMedia_SyInWriteTable(TCG_SYIN_G1, TRUE);
                                        SyIn_Synchronize(SI_AREA_SECURITY, SYSINFO_WRITE, SI_SYNC_BY_TCG);

                                        MEM_COPY(smSysInfo->d.MPInfo.d.PSID, G1.b.mAdmCPin_Tbl.val[CPIN_PSID_IDX].cPin.cPin_val, CPIN_LENGTH + CPIN_SALT_LEN);
                                        smSysInfo->d.MPInfo.d.TagPSID = SI_TAG_TCG;
                                        SyIn_Synchronize(SI_AREA_NOR, SYSINFO_WRITE, SI_SYNC_BY_TCG);
                                    #endif
                                }
                        #endif
                        }
                        else
                        {
                            MEM_CLR(&G1.b.mAdmCPin_Tbl.val[y].cPin, sizeof(sCPin));
                        }
                        G1MtableChanged = TRUE;
                        break; // case 3 : PIN

                    default:
                        errCode = 0xB3; goto Exit_Write2Mtable;
                }
            }
            else if (mSessionManager.SPID.all == UID_SP_LOCKING)
            {
                for (y = 0; y < G3.b.mLckCPin_Tbl.hdr.rowCnt; y++)
                {
                    if (invokingUID.all == G3.b.mLckCPin_Tbl.val[y].uid)
                        break;
                }
                if (y == G3.b.mLckCPin_Tbl.hdr.rowCnt)
                {
                    errCode = 0xB4; goto Exit_Write2Mtable;
                }
                switch (setColNo)
                {
                    case 3:
                        if (tLen > CPIN_LENGTH)
                        {
                            errCode = 0xB5; goto Exit_Write2Mtable;
                        }

                        if (tLen)
                        {
                            Tcg_GenPBKDF(tBuf, (U32)tLen, &G3.b.mLckCPin_Tbl.val[y].cPin);
                            // *WCS TFS Item 168904 [Security] Current implementation disclosure the info about passwords length
                            //G3.b.mLckCPin_Tbl.val[y].pwd[0] = SHA256_DIGEST_SIZE;   // sha256
                            // &*WCS TFS Item 168904 [Security] Current implementation disclosure the info about passwords length

                            //TCG_PRINTF("* LckCPIN: L%02X ",G3.b.mLckCPin_Tbl.val[y].pwd[0]);
                            TCG_PRINTF("* LckCPIN: Src|%08X", *(U32*)tBuf);
                            //TCG_DBG_P(" -> %08X", *(U32 *)G3.b.mLckCPin_Tbl.val[y].cPin.cPin_val);
                            D_PRINTF("\n");
                        }
                        else
                        {
                            MEM_CLR(&G3.b.mLckCPin_Tbl.val[y].cPin, sizeof(sCPin));
                        }
                        // Change CPIN, Use Old KEK unwrap key and use new KEK wrap again.
                    #if CO_SUPPORT_KEY_WRAP
                    #if CO_SUPPORT_AES
                            if (TCG_ACT_IN_OPAL())
                            {
                                uidAuthClass = UID_AUTHORITY + invokingUID.dw[0]; // e.g (0x0000000900000000) + 00030001
                                for (y = 0; y < G3.b.mLckAuthority_Tbl.hdr.rowCnt; y++)
                                {
                                    if (uidAuthClass == G3.b.mLckAuthority_Tbl.val[y].uid)
                                        break;
                                }
                                if ((tLen == 0) && (G3.b.mLckAuthority_Tbl.val[y].enabled == 0))
                                { // no password
                                    TcgOpalEraseKEK((U32)uidAuthClass);
                                }
                                else
                                {
                                    TcgOpalWrapKEK(tBuf, tLen, (U32)uidAuthClass);
                                }
                            }
                            else if (TCG_ACT_IN_ALL_SU())   // entire ranges are at single user mode
                            {
                                int j = SingleUserGetRange(invokingUID.all);
                                if (j < LOCKING_RANGE_CNT + 1)
                                {
                                    if ((G3.b.mLckLocking_Tbl.val[j].writeLockEnabled)
                                     && (G3.b.mLckLocking_Tbl.val[j].readLockEnabled))
                                    {
                                        Aes_KeyUnWrap(j, WrapKEK, TO_MTBL_KEYTBL);
                                        // Use New CPIN to ReWrap Key
                                        Get_KeyWrap_KEK(tBuf, (U8) tLen, j, WrapKEK, TRUE);
                                        Aes_KeyWrap(j, WrapKEK);
                                    }
                                }
                            }
                    #endif
                    #endif
                        G3MtableChanged = TRUE;
                        break; // case 3

                    default:
                        errCode = 0xB6; goto Exit_Write2Mtable;
                }
            }
            break;  // case 0x0000000B : C_PIN table

    case UID_LOCKING >> 32:  // Locking
            for (y = 0; y < G3.b.mLckLocking_Tbl.hdr.rowCnt; y++)
            {
                 if (invokingUID.all == G3.b.mLckLocking_Tbl.val[y].uid)
                        break;
            }
            if (y == G3.b.mLckLocking_Tbl.hdr.rowCnt)
            {
                errCode = 0xC0; goto Exit_Write2Mtable;
            }
            switch (setColNo)
            {
                    case 2:  // CommonName
                        MEM_CLR(G3.b.mLckLocking_Tbl.val[y].commonName, sizeof(G3.b.mLckLocking_Tbl.val[y].commonName));
                        MEM_COPY(G3.b.mLckLocking_Tbl.val[y].commonName, tBuf, tLen);

                        G3MtableChanged = TRUE;
                        break;  // case 2 : CommonName

                    case 3: // RangeStart
                        D_PRINTF("* %08X-%08X", *((U32 *)tBuf + 1), *((U32 *)tBuf));   //,Locking_Wr_RangeStart);
                    #if 0
                            // boundary need check ULink
                            if (*((U64 *)tBuf) & 0x000000000000000F)
                            {
                                errCode = 0xC1;
                                goto Exit_Write2Mtable;
                            }
                    #endif
                        G3.b.mLckLocking_Tbl.val[y].rangeStart = *((U64 *)tBuf);
                        bLockingRangeChanged = TRUE;
                        G3MtableChanged = TRUE;
                        break;  // case 3 : RangeStart

                    case 4:  //RangeLength
                        D_PRINTF("* %08X-%08X", *((U32 *)tBuf + 1), *((U32 *)tBuf));    //,Locking_Wr_RangeLength);
                    #if 0
                            // boundary need check ULink
                            if (*((U64 *)tBuf) & 0x000000000000000F)
                            {
                                errCode = 0xC2;
                                goto Exit_Write2Mtable;
                            }
                    #endif
                        G3.b.mLckLocking_Tbl.val[y].rangeLength = *((U64 *)tBuf);
                        bLockingRangeChanged = TRUE;
                        G3MtableChanged = TRUE;
                        break;  // case 4 : RangeLength

                    case 5:  //ReadLockEnable
                        D_PRINTF("* %02X", tBuf[0]);  //,Locking_Wr_ReadLockEnable);
                        G3.b.mLckLocking_Tbl.val[y].readLockEnabled = tBuf[0];

                    #if CO_SUPPORT_KEY_WRAP
                    #if CO_SUPPORT_AES
                            if (TCG_ACT_IN_OPAL() || TCG_ACT_IN_ALL_SU())
                            {
                                TcgUpdateWKey(y);

                                gRawKeyUpdate = TRUE;
                                gRawKeyUpdateRange = y;
                            }
                    #endif
                    #endif
                        G3MtableChanged = TRUE;
                        break;  // case 5 :ReadLockEnable

                    case 6:  //WriteLockEnable
                        D_PRINTF("* %02X", tBuf[0]);  //,Locking_Wr_WriteLockEnable);
                        G3.b.mLckLocking_Tbl.val[y].writeLockEnabled = tBuf[0];

                    #if CO_SUPPORT_KEY_WRAP
                    #if CO_SUPPORT_AES
                            if (TCG_ACT_IN_OPAL() || TCG_ACT_IN_ALL_SU())
                            {
                                TcgUpdateWKey(y);

                                gRawKeyUpdate = TRUE;
                                gRawKeyUpdateRange = y;
                            }
                    #endif
                    #endif
                        G3MtableChanged = TRUE;
                        break;  // case 6: WriteLockEnable

                    case 7:  //ReadLock
                        D_PRINTF("* %02X", tBuf[0]);   //,Locking_Wr_ReadLock);
                        G3.b.mLckLocking_Tbl.val[y].readLocked = tBuf[0];

                        //no need to write ReadLock to NAND if lockOnReset is PowerCycle and readLockEnabled=1
                        //(since fw will auto set ReadLock=true)
                        //if ((G3.b.mLckLocking_Tbl.val[y].readLockEnabled == 0)
                        //  ||(G3.b.mLckLocking_Tbl.val[y].lockOnReset[1] != PowerCycle))
                    #if CO_SUPPORT_KEY_WRAP
                            if (TCG_ACT_IN_OPAL() || TCG_ACT_IN_ALL_SU())
                            {
                                gRawKeyUpdate = TRUE;
                                gRawKeyUpdateRange = y;
                            }
                    #endif
                        G3MtableChanged = TRUE;
                        break;  // case 7 : ReadLock

                    case 8:  //WriteLock
                        D_PRINTF("* %02X", tBuf[0]);   //,Locking_Wr_WriteLock);
                        G3.b.mLckLocking_Tbl.val[y].writeLocked = tBuf[0];

                        //if ((G3.b.mLckLocking_Tbl.val[y].writeLockEnabled == 0)
                        //  ||(G3.b.mLckLocking_Tbl.val[y].lockOnReset[1] != PowerCycle))
                    #if CO_SUPPORT_KEY_WRAP
                            if (TCG_ACT_IN_OPAL() || TCG_ACT_IN_ALL_SU())
                            {
                                gRawKeyUpdate = TRUE;
                                gRawKeyUpdateRange = y;
                            }
                    #endif
                        G3MtableChanged = TRUE;
                        break;  // case 8: WriteLock

                    case 9:  //LockOnReset, { PowerCycle } or { PowerCycle, Programmatic }
                        if (listIdx == 0)
                        {
                            if (*tBuf != PowerCycle)
                            {
                                errCode = 0xC7; goto Exit_Write2Mtable;
                            }
                            MEM_CLR(G3.b.mLckLocking_Tbl.val[y].lockOnReset, sizeof(G3.b.mLckLocking_Tbl.val[y].lockOnReset));
                        }
                        else if (listIdx == 1)
                        {
                            if (*tBuf != Programmatic)
                            {
                                errCode =0xC8; goto Exit_Write2Mtable;
                            }
                        }
                        else
                        {
                            errCode =0xC9; goto Exit_Write2Mtable;
                        }

                        i = listIdx + 1;
                        G3.b.mLckLocking_Tbl.val[y].lockOnReset[0] = i;
                        G3.b.mLckLocking_Tbl.val[y].lockOnReset[i] = tBuf[0];
                        G3MtableChanged = TRUE;
                        break;
                    default:
                        errCode = 0xCA; goto Exit_Write2Mtable;
            }   // switch (setColNo)
            break;  // case 0x00000802 : Locking

    case UID_MBRCONTROL >> 32:    // MBRControl
            for (y = 0; y < G3.b.mLckMbrCtrl_Tbl.hdr.rowCnt; y++)
            {
                if (invokingUID.all == G3.b.mLckMbrCtrl_Tbl.val[y].uid)
                    break;
            }
            if (y == G3.b.mLckMbrCtrl_Tbl.hdr.rowCnt)
            {
                errCode = 0xD0; goto Exit_Write2Mtable;
            }
            switch (setColNo)
            {
                case 1:  // Enable
                        D_PRINTF("* %02X", tBuf[0]);
                        G3.b.mLckMbrCtrl_Tbl.val[y].enable = tBuf[0];
                        G3MtableChanged = TRUE;
                        ResetAllCache();    // note : ResetAllCache() = {}
                        break;

                case 2:  // Done
                        D_PRINTF("* %02X", tBuf[0]);
                        G3.b.mLckMbrCtrl_Tbl.val[y].done = tBuf[0];

                        // no need to write "Done' to NAND if doneOnReset is PowerCycle and Enable=1
                        // (since fw will auto set Done=false)
                        if (G3.b.mLckMbrCtrl_Tbl.val[y].enable == 0)
                        //||(G3.b.mLckMbrCtrl_Tbl.val[y].doneOnReset!=PowerCycle))
                        {
                            G3MtableChanged = TRUE;
                        }
                        ResetAllCache();       //note : ResetAllCache() = {}
                        break;

                case 3:  //DoneOnReset
                        D_PRINTF("* %02X", tBuf[0]);
                        if (listIdx == 0)
                        {
                            if (*tBuf != PowerCycle)
                            {
                                errCode = 0xD1; goto Exit_Write2Mtable;
                            }
                        }
                        else if (listIdx == 1)
                        {
                            if (*tBuf != Programmatic)
                            {
                                errCode = 0xD2; goto Exit_Write2Mtable;
                            }
                            MEM_CLR(G3.b.mLckMbrCtrl_Tbl.val[y].doneOnReset, sizeof(G3.b.mLckMbrCtrl_Tbl.val[y].doneOnReset));
                        }
                        else
                        {
                            errCode = 0xD3; goto Exit_Write2Mtable;
                        }
                        i = listIdx + 1;
                        G3.b.mLckMbrCtrl_Tbl.val[y].doneOnReset[0] = i;
                        G3.b.mLckMbrCtrl_Tbl.val[y].doneOnReset[i] = tBuf[0];
                        G3MtableChanged = TRUE;
                        break;  // case 3 : DoneOnReset

                default:
                        errCode = 0xD4; goto Exit_Write2Mtable;
            }
            break;  // case 0x00000803 : MBRControl

    case UID_MBR >> 32:  // @LockingSP
    {
            U32 laaS, laaE, laaCnt, wrptr, rlen, offset;
            bool bTimeout = FALSE;

            if ((setColNo + tLen) > TCG_MBR_LEN)
            {
                errCode = 0xD5; goto Exit_Write2Mtable;
            }

            rlen  = tLen;     // rlen = wr remain length
            wrptr = setColNo; // wr point

            if (rlen > 0)
            {
                laaS   =  wrptr / CAU_SIZE;
                laaE   = (wrptr + rlen) / CAU_SIZE;
                laaCnt = laaE - laaS + 1;
                offset = wrptr % CAU_SIZE;

                TCG_PRINTF("laaS|%X, laaE|%X, laaCnt|%X, offset|%X\n", laaS, laaE, laaCnt, offset);
                ASSERT(laaCnt <= 32);

                uint64_t mbrBmp = smSysInfoM7->d.Security.d.TcgMbrDsBmp[(laaS >> 5)+1];
                mbrBmp <<= 32;
                mbrBmp |= smSysInfoM7->d.Security.d.TcgMbrDsBmp[laaS >> 5];

                mbrBmp = mbrBmp >> (laaS & 0x1F);

                if (mSessionManager.transactionState == TRNSCTN_ACTIVE)
                {
                    mbrBmp = ~mbrBmp;
                    G4MBRChanged = TRUE;

                    uint64_t modifyBmp = (1 << laaCnt) - 1;
                    modifyBmp <<= (laaS & 0x1F);

                    pMbrModifyBmp[(laaS >> 5)    ] |= modifyBmp & 0xFFFFFFFF;
                    pMbrModifyBmp[(laaS >> 5) + 1] |= modifyBmp >> 32;
                    TCG_PRINTF("mbrBmp|%X_%X, modifyBmp|%X_%X\npMbrModifyBmp|%X_%X\n", U64_TO_U32_H(mbrBmp), U64_TO_U32_L(mbrBmp), U64_TO_U32_H(modifyBmp), U64_TO_U32_L(modifyBmp), pMbrModifyBmp[(laaS >> 5) + 1], pMbrModifyBmp[(laaS >> 5)]);
                }

                MEM_SET((U8*)gTcgTmpBuf, 0x00, laaCnt * CAU_SIZE);

                if (offset || ((setColNo + tLen) % CAU_SIZE))
                {
                    TCG_ReadLAA(laaS, laaCnt, (U8*)gTcgTmpBuf, (uint32_t)mbrBmp, 0, TRUE);
                }

                MEM_COPY((U8 *)gTcgTmpBuf + offset, tBuf, rlen);

                TCG_WriteLAA(laaS, laaCnt, (U8*)gTcgTmpBuf, (uint32_t)mbrBmp, 0, TRUE);
            }
    }
            break;  // case 0x00000804 : MBR

    case UID_DATASTORE  >> 32:   // @LockingSP
    case UID_DATASTORE2 >> 32:
    case UID_DATASTORE3 >> 32:
    case UID_DATASTORE4 >> 32:
    case UID_DATASTORE5 >> 32:
    case UID_DATASTORE6 >> 32:
    case UID_DATASTORE7 >> 32:
    case UID_DATASTORE8 >> 32:
    case UID_DATASTORE9 >> 32:
    {
            y = ((invokingUID.all >> 32) & 0xff) - 1;

            if ((setColNo + tLen) > mDataStoreAddr[y].length)
            {
                errCode = 0xE0; goto Exit_Write2Mtable;
            }

            // for test case A13-2-1-3-9
            if (tLen > 0)
            {
                U32 laaS, laaE, laaCnt, wrptr, rlen, destOffset;
                U16 bufCpyCnt;

                rlen  = tLen;     // rlen = wr remain length
                wrptr = setColNo; // wr point

                if (rlen > 0)
                {
                    laaS = (wrptr          / CAU_SIZE) + TCG_DS_START_LAA_IDX;
                    laaE = ((wrptr + rlen) / CAU_SIZE) + TCG_DS_START_LAA_IDX;
                    laaCnt     = laaE - laaS + 1;
                    destOffset = wrptr % CAU_SIZE;

                    TCG_PRINTF("laaS|%X, laaE|%X, laaCnt|%X, offset|%X\n", laaS, laaE, laaCnt, destOffset);
                    ASSERT(laaCnt <= 32);

                    uint64_t dsBmp = smSysInfoM7->d.Security.d.TcgMbrDsBmp[(laaS >> 5)+1];
                    dsBmp <<= 32;
                    dsBmp |= smSysInfoM7->d.Security.d.TcgMbrDsBmp[laaS >> 5];

                    dsBmp = dsBmp >> (laaS & 0x1F);

                    if (mSessionManager.transactionState == TRNSCTN_ACTIVE) // Write G5
                    {
                        dsBmp = ~dsBmp;
                        G6DataStoreChanged = TRUE;

                        uint64_t modifyBmp = (1 << laaCnt) - 1;
                        modifyBmp <<= (laaS & 0x1F);

                        pMbrModifyBmp[(laaS >> 5)    ] |= modifyBmp & 0xFFFFFFFF;
                        pMbrModifyBmp[(laaS >> 5) + 1] |= modifyBmp >> 32;
                        TCG_PRINTF("dsBmp|%X_%X, modifyBmp|%X_%X\npMbrModifyBmp|%X_%X\n", U64_TO_U32_H(dsBmp), U64_TO_U32_L(dsBmp), U64_TO_U32_H(modifyBmp), U64_TO_U32_L(modifyBmp), pMbrModifyBmp[(laaS >> 5) + 1], pMbrModifyBmp[(laaS >> 5)]);
                    }

                    MEM_SET((U8*)gTcgTmpBuf                              , 0x00, laaCnt * CAU_SIZE);
                    MEM_SET((U8*)gTcgTmpBuf + TCG_GENERAL_BUF_RW_CPY_SIZE, 0x00, laaCnt * CAU_SIZE);

                    if (destOffset || ((setColNo + tLen) % CAU_SIZE))
                    {
                        TCG_ReadLAA(laaS, laaCnt, (U8*)gTcgTmpBuf, (uint32_t)dsBmp, 0, TRUE);
                    }

                    MEM_COPY((U8 *)gTcgTmpBuf + destOffset, tBuf, rlen);

                    TCG_WriteLAA(laaS, laaCnt, (U8*)gTcgTmpBuf, (uint32_t)dsBmp, 0, TRUE);
                }
            }
    }
            break;  // case 0x00001009:

    case UID_TPERINFO >> 32:  // @AdminSP
        //if (invokingUID.all != 0x0000020100030001)
        //{
        //    errCode = 0x20;
        //    goto Exit_Write2Mtable;
        //}

        switch (setColNo)
        {
        case 0x08:  //ProgrammaticResetEnable
            G1.b.mAdmTPerInfo_Tbl.val[0].preset = tBuf[0];
            G1MtableChanged = TRUE;
            break;

        default:
            errCode = 0xF0; goto Exit_Write2Mtable;
        }
        break;

    default:
        errCode = 0xF1; goto Exit_Write2Mtable;
    }

    D_PRINTF("\n");
    return zOK;

Exit_Write2Mtable:
    TCG_PRINTF("Write2Mtable() errCode=%02X\n", errCode);
    return zNG;
}

DRAM_CODE void Tcg_WriteMtable2NAND(void)
{
    TCG_PRINTF("%s\n", __FUNCTION__);
    if (mSessionManager.write != 0x00)   // check write bit in start session payload
    {
        // TCG_TBL_IN_SYIN
        if (G1MtableChanged)    TcgMedia_SyInWriteTable(TCG_SYIN_G1, FALSE);
        if (G2MtableChanged)    TcgMedia_SyInWriteTable(TCG_SYIN_G2, FALSE);
        if (G3MtableChanged)    TcgMedia_SyInWriteTable(TCG_SYIN_G3, FALSE);

        if (G1MtableChanged || G2MtableChanged || G3MtableChanged)
        {
            TcgSyInTableFlush();
        }

        if (G4MBRChanged || G6DataStoreChanged)
        {
            for (uint32_t i = 0; i < TCG_MBRDS_BMP_LEN; i++)
                smSysInfoM7->d.Security.d.TcgMbrDsBmp[i] ^= pMbrModifyBmp[i];
        }
    }
}

DRAM_CODE void Tcg_ReadNAND2Mtable(void)
{
    // TCG_TBL_IN_SYIN
    if (G1MtableChanged) TcgMedia_SyInReadTable(TCG_SYIN_G1, FALSE);
    if (G2MtableChanged) TcgMedia_SyInReadTable(TCG_SYIN_G2, FALSE);
    if (G3MtableChanged) TcgMedia_SyInReadTable(TCG_SYIN_G3, FALSE);
}

//reset TPer's knowledge of Host Properties...
DRAM_CODE void HostPropertiesReset(void)
{
    //reset TPer's knowledge of Host Properties...
    mHostProperties[0].val = HOST_MAX_COMPKT_SZ;
    mHostProperties[1].val = HOST_MAX_PKT_SZ;
    mHostProperties[2].val = HOST_MAX_INDTKN_SZ;
    mHostProperties[3].val = 1;
    mHostProperties[4].val = 1;
    mHostProperties[5].val = 1;
}

#if TCG_FS_BLOCK_SID_AUTH
DRAM_CODE U16 IsCPinSIDChanged(void)
{
    U8 tmp[CPIN_LENGTH];
    U8 j;

    TCG_PRINTF("%s: ", __FUNCTION__);
    // PBKDF(MSID -> tmp)
    AplSM_PBKDF2((U32 *)G1.b.mAdmCPin_Tbl.val[CPIN_MSID_IDX].cPin.cPin_val, CPIN_MSID_LEN, (U32 *)G1.b.mAdmCPin_Tbl.val[CPIN_SID_IDX].cPin.cPin_salt, (U32 *)tmp);
    // compare tmp & SID
    for (j = 0; j < CPIN_LENGTH; j++)
    {
        if (G1.b.mAdmCPin_Tbl.val[CPIN_SID_IDX].cPin.cPin_val[j] != tmp[j])
        {
            D_PRINTF(" TRUE\n");
            return TRUE;
        }
    }
    D_PRINTF(" FALSE\n");

    return FALSE;
}

DRAM_CODE U16 TcgBlkSIDAuthentication(U8 *buf)
{
    U16 status;
    TCG_PRINTF("BlkSIDAuth\n");

    if (IsCPinSIDChanged())
    {
        status = STS_SUCCESS;
    }
    else if (tcgSiShVar.mTcgStatus&SID_BLOCKED)
    {
        status = STS_INVALID_PARAMETER;
    }
    else
    {
        tcgSiShVar.mTcgStatus |= SID_BLOCKED;

        if (buf[0] & 0x01)
            tcgSiShVar.mTcgStatus |= SID_HW_RESET;

        status = STS_SUCCESS;
        //gTcgCmdState=ST_AWAIT_IF_SEND;
    }

    return status;
}
#endif
/***********************************************************
 *TcgCmdPktParser(BYTE* buf):
 *  IF-SEND data block is placed into structure "mCmdPkt"
 *  Packet format should be checked here.
 *
 *  If session has not started yet, HSN and TSN should be zero. HSN is initially
 *  transmitted in the StartSession method, and TSN is initially transmitted in
 *  the SyncSession method.
 *
 *  return STS_SUCCESS if no error. Check Test Cases 3.1.4
 ***********************************************************/
DRAM_CODE U16 TcgCmdPktParser(U8* buf, IpcAdminCmdEntry_t* pTcgMsg)
{
    U16 result  = STS_SUCCESS;
    U8  errcode = 0x00;

    //buf to CmdPkt ...
    register U16 i = 0;
    register U16 j = 0;
    TCG_PRINTF("dump tcg cmd pkt byte info:\n");
    for (j = 0;j < 56;j += 8)
    {
        TCG_PRINTF("%2x: %2x %2x %2x %2x %2x %2x %2x %2x\n", j, buf[j], buf[j+1], buf[j+2], buf[j+3], buf[j+4], buf[j+5], buf[j+6], buf[j+7]);
    }

    for (j = 0; j < 4; j++)
        mCmdPkt->rsv[j] = buf[i++];         //i:0~3

    HiByte(mCmdPkt->comID) = buf[i++];      //should be the same as the ComID @ ATA register
    LoByte(mCmdPkt->comID) = buf[i++];      //i:4~5
    if (mCmdPkt->comID!=pTcgMsg->tcg.comID)
    {
        TCG_PRINTF("mCmdPkt->comID %4X != pTcgMsg->tcg.comID %4X\n", mCmdPkt->comID, pTcgMsg->tcg.comID);
        result = STS_STAY_IN_IF_SEND;     errcode = 0x10;   goto EXIT0;
    }

    HiByte(mCmdPkt->comIDExt) = buf[i++];   //0x0000 for static ComID
    LoByte(mCmdPkt->comIDExt) = buf[i++];   //i:6~7
    if (mCmdPkt->comIDExt != 0x00)
    {
        result = STS_STAY_IN_IF_SEND;     errcode = 0x20;   goto EXIT0;
    }

    HiByte(HiWord(mCmdPkt->outstanding)) = buf[i++];
    LoByte(HiWord(mCmdPkt->outstanding)) = buf[i++];
    HiByte(LoWord(mCmdPkt->outstanding)) = buf[i++];
    LoByte(LoWord(mCmdPkt->outstanding)) = buf[i++];    //i:8~11

    HiByte(HiWord(mCmdPkt->minTx)) = buf[i++];
    LoByte(HiWord(mCmdPkt->minTx)) = buf[i++];
    HiByte(LoWord(mCmdPkt->minTx)) = buf[i++];
    LoByte(LoWord(mCmdPkt->minTx)) = buf[i++];          //i:12~15

    HiByte(HiWord(mCmdPkt->length)) = buf[i++];
    LoByte(HiWord(mCmdPkt->length)) = buf[i++];
    HiByte(LoWord(mCmdPkt->length)) = buf[i++];
    LoByte(LoWord(mCmdPkt->length)) = buf[i++];         //i:16~19
    if (mCmdPkt->length > (U32)pTcgMsg->tcg.length)
    {
        result=STS_STAY_IN_IF_SEND;     errcode = 0x30;
#if _TCG_ == TCG_EDRV
//        ErrStatus1667=STS_1667_INCOMPLETE_COMMAND;
#endif
        goto EXIT0;
    }

    if (mCmdPkt->length < 24)
    {
        result = STS_STAY_IN_IF_SEND;     errcode = 0x40;   goto EXIT0;
    }

    //PktFmt
    HiByte(HiWord(mCmdPkt->mPktFmt.tsn)) = buf[i++];    //should be zero if session not started yet
    LoByte(HiWord(mCmdPkt->mPktFmt.tsn)) = buf[i++];
    HiByte(LoWord(mCmdPkt->mPktFmt.tsn)) = buf[i++];
    LoByte(LoWord(mCmdPkt->mPktFmt.tsn)) = buf[i++];    //i:20~23

    HiByte(HiWord(mCmdPkt->mPktFmt.hsn)) = buf[i++];    //should be zero if session not started yet
    LoByte(HiWord(mCmdPkt->mPktFmt.hsn)) = buf[i++];
    HiByte(LoWord(mCmdPkt->mPktFmt.hsn)) = buf[i++];
    LoByte(LoWord(mCmdPkt->mPktFmt.hsn)) = buf[i++];    //i:24~27
    //discarded if TSN/HSN are wrong...

    HiByte(HiWord(mCmdPkt->mPktFmt.seqNo)) = buf[i++];  //incrementing counter, need to check?
    LoByte(HiWord(mCmdPkt->mPktFmt.seqNo)) = buf[i++];
    HiByte(LoWord(mCmdPkt->mPktFmt.seqNo)) = buf[i++];
    LoByte(LoWord(mCmdPkt->mPktFmt.seqNo)) = buf[i++];  //i:28~31

    mCmdPkt->mPktFmt.rsv[0] = buf[i++];
    mCmdPkt->mPktFmt.rsv[1] = buf[i++];                 //i:32~33

    HiByte(mCmdPkt->mPktFmt.ackType) = buf[i++];
    LoByte(mCmdPkt->mPktFmt.ackType) = buf[i++];        //i:34~35

    HiByte(HiWord(mCmdPkt->mPktFmt.ack)) = buf[i++];
    LoByte(HiWord(mCmdPkt->mPktFmt.ack)) = buf[i++];
    HiByte(LoWord(mCmdPkt->mPktFmt.ack)) = buf[i++];
    LoByte(LoWord(mCmdPkt->mPktFmt.ack)) = buf[i++];    //i:36~39

    HiByte(HiWord(mCmdPkt->mPktFmt.length)) = buf[i++];
    LoByte(HiWord(mCmdPkt->mPktFmt.length)) = buf[i++];
    HiByte(LoWord(mCmdPkt->mPktFmt.length)) = buf[i++];
    LoByte(LoWord(mCmdPkt->mPktFmt.length)) = buf[i++]; //i:40~43

    if (mCmdPkt->mPktFmt.length < 0x200 - 48)
    {
        for (j = 56;j < mCmdPkt->mPktFmt.length + 48;j += 8)
        {
            TCG_PRINTF("%2x: %2x %2x %2x %2x %2x %2x %2x %2x\n", j, buf[j], buf[j+1], buf[j+2], buf[j+3], buf[j+4], buf[j+5], buf[j+6], buf[j+7]);
        }
    }
    //if length not fit or length<12, Regular Session aborted or packet discarded for Control Session...
    if ((mCmdPkt->mPktFmt.length > (mCmdPkt->length - 24)) || (mCmdPkt->mPktFmt.length < 12))
    {
#if _TCG_ == TCG_EDRV
//        ErrStatus1667 = STS_1667_NO_DATA_RETURN;
#endif
        if (mSessionManager.state == SESSION_START)
        {
            result = STS_SESSION_ABORT;     errcode = 0x50;     goto EXIT0;
        }
        else
        {
            result = STS_STAY_IN_IF_SEND;   errcode = 0x60;     goto EXIT0;
        }
    }

    //SubPktFmt
    for (j = 0; j < 6; j++)
        mCmdPkt->mSubPktFmt.rsv[j] = buf[i++];              //i:44~49

    HiByte(mCmdPkt->mSubPktFmt.kind) = buf[i++];            //zeros for data subpackets.
    LoByte(mCmdPkt->mSubPktFmt.kind) = buf[i++];            //i;50~51

    HiByte(HiWord(mCmdPkt->mSubPktFmt.length)) = buf[i++];
    LoByte(HiWord(mCmdPkt->mSubPktFmt.length)) = buf[i++];
    HiByte(LoWord(mCmdPkt->mSubPktFmt.length)) = buf[i++];
    LoByte(LoWord(mCmdPkt->mSubPktFmt.length)) = buf[i++];  //i:52~55

    //if length exceeds the packet, Regular Session aborted or packet discarded for Control Session...
    if (mCmdPkt->mSubPktFmt.length > (mCmdPkt->mPktFmt.length - 12))
    {
        if (mSessionManager.state == SESSION_START)
        {
            result = STS_SESSION_ABORT;     errcode = 0x70;     goto EXIT0;
        }
        else
        {
            result = STS_STAY_IN_IF_SEND;   errcode = 0x80;     goto EXIT0;
        }
    }

    ploadLen=mCmdPkt->mSubPktFmt.length;

#if 0
    for (j=0; i<TCG_BUF_LEN; j++)   //length
        mCmdPkt->payload[j]=buf[i++];
#else
    //copy trusted send cmd buffer to mCmdPkt->payload buffer
    MEM_COPY((void *)(&mCmdPkt->payload[0]), (void *)(&buf[i]), sizeof(mCmdPkt->payload));  //i:56
#endif

    //CmdPkt format checking...
    if ((mCmdPkt->mPktFmt.tsn == 0) && (mCmdPkt->mPktFmt.hsn == 0))
    { //Session Manager call only, for Test Cases A11-3-5-6-1-1
        bControlSession = TRUE;
        return STS_SUCCESS;
    }

    else if (mSessionManager.state == SESSION_START)
    {
        if ((mCmdPkt->mPktFmt.tsn != mSessionManager.SPSessionID) || (mCmdPkt->mPktFmt.hsn != mSessionManager.hostSessionID))
        {
            result = STS_STAY_IN_IF_SEND;   errcode = 0x90;     goto EXIT0;
        }

        bControlSession = FALSE;   //Regular Session
    }
    else //if (mSessionManager.state == SESSION_CLOSE)
    {
        if ((mCmdPkt->mPktFmt.tsn != 0) || (mCmdPkt->mPktFmt.hsn != 0))
        {
            result = STS_STAY_IN_IF_SEND;   errcode = 0xA0;     goto EXIT0;
        } //A8-1-1-1-1(3)

        bControlSession = TRUE;
    }

    //Token checking...
EXIT0:
    if (result != STS_SUCCESS)
    {
        if (result == STS_STAY_IN_IF_SEND)
        {
            TCG_PRINTF("!!NG: TcgCmdPktParser|Stay in IF-SEND");
        }
        else
        {
            TCG_PRINTF("!!NG: TcgCmdPktParser|Abort Session");
        }
        D_PRINTF("|%2X\n", errcode);
    }

    return result;

}

/***********************************************************
 *TcgAbortSession(void):
 *
 *  dataBuffer for IF-RECV
 *  1. Add the Method Status List
 *  2. Update the payload length
 *
 *  return STS_SUCCESS if no error.
 ***********************************************************/
DRAM_CODE U16 TcgAbortSession(void)
{

    U16 j;

    MEM_SET(gDataBuf, 0x00, TCG_BUF_LEN);   //clear Tcg Recv Buffer
    //ComPkt
    gDataBuf[4] = (U8)(BASE_COMID / 256);    //ComID
    gDataBuf[5] = (U8)(BASE_COMID);

    //Construct payload  for "Close Session"
    iDataBuf = 56;

    gDataBuf[iDataBuf++] = TOK_CALL;
    // Session Manager
    gDataBuf[iDataBuf++] = 0xA8;
    for (j = 0; j < 7; j++)
        gDataBuf[iDataBuf++] = 0x00;
    gDataBuf[iDataBuf++] = 0xFF;

    // Close Session
    gDataBuf[iDataBuf++] = 0xA8;
    for (j = 0; j < 6; j++)
        gDataBuf[iDataBuf++] = 0x00;
    gDataBuf[iDataBuf++] = 0xFF;
    gDataBuf[iDataBuf++] = 0x06;

    gDataBuf[iDataBuf++] = TOK_STARTLIST;

    gDataBuf[iDataBuf++] = 0x84; // Short atom
    gDataBuf[iDataBuf++] = HiByte(HiWord(mSessionManager.hostSessionID));
    gDataBuf[iDataBuf++] = LoByte(HiWord(mSessionManager.hostSessionID));
    gDataBuf[iDataBuf++] = HiByte(LoWord(mSessionManager.hostSessionID));
    gDataBuf[iDataBuf++] = LoByte(LoWord(mSessionManager.hostSessionID));

    gDataBuf[iDataBuf++] = 0x84; //short atom
    gDataBuf[iDataBuf++] = HiByte(HiWord(mSessionManager.SPSessionID));
    gDataBuf[iDataBuf++] = LoByte(HiWord(mSessionManager.SPSessionID));
    gDataBuf[iDataBuf++] = HiByte(LoWord(mSessionManager.SPSessionID));
    gDataBuf[iDataBuf++] = LoByte(LoWord(mSessionManager.SPSessionID));

    gDataBuf[iDataBuf++] = TOK_ENDLIST;
    gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

    //add status to reponse buffer and update length
    statusCode[0] = 0;
    statusCode[1] = 0;
    statusCode[2] = 0;
    TcgRespPktUpdate(TRUE);

    return STS_SUCCESS;
}

/***********************************************************
 *TcgCmdRespPkt(void):
 *
 *  Only prepare the Command Response Packet in Buffer, Payload and Status
 *  should be prepared in TcgStreamDecode
 *
 *  return 0 if no error.
 ***********************************************************/
DRAM_CODE U16 TcgCmdPkt4Response(void)
{
    U16 i = 0;
    U16 j;

    MEM_SET(gDataBuf, 0x00, TCG_BUF_LEN);   //clear Tcg Recv Buffer

    for (j = 0; j < 4; j++)
        gDataBuf[i++] = 0x00;

    gDataBuf[i++] = (U8)(BASE_COMID/256);    //ComID
    gDataBuf[i++] = (U8)(BASE_COMID);
    gDataBuf[i++] = 0x00;        //Ext ComID, 0x0000 for static ComID
    gDataBuf[i++] = 0x00;
    for (j = 0; j < 4; j++)            // OutstandingData
        gDataBuf[i++] = 0x00;
    for (j = 0; j < 4; j++)            // MinTransfer
        gDataBuf[i++] = 0x00;
    for (j = 0; j < 4; j++)            // Length, should be updated later
        gDataBuf[i++] = 0x00;

    //PktFmt
    gDataBuf[i++] = HiByte(HiWord(mCmdPkt->mPktFmt.tsn));     //TSN, should be zero if session not started yet
    gDataBuf[i++] = LoByte(HiWord(mCmdPkt->mPktFmt.tsn));
    gDataBuf[i++] = HiByte(LoWord(mCmdPkt->mPktFmt.tsn));
    gDataBuf[i++] = LoByte(LoWord(mCmdPkt->mPktFmt.tsn));
    gDataBuf[i++] = HiByte(HiWord(mCmdPkt->mPktFmt.hsn));     //HSN, should be zero if session not started yet
    gDataBuf[i++] = LoByte(HiWord(mCmdPkt->mPktFmt.hsn));
    gDataBuf[i++] = HiByte(LoWord(mCmdPkt->mPktFmt.hsn));
    gDataBuf[i++] = LoByte(LoWord(mCmdPkt->mPktFmt.hsn));
    gDataBuf[i++] = HiByte(HiWord(mCmdPkt->mPktFmt.seqNo));   //incrementing counter, need to check?
    gDataBuf[i++] = LoByte(HiWord(mCmdPkt->mPktFmt.seqNo));
    gDataBuf[i++] = HiByte(LoWord(mCmdPkt->mPktFmt.seqNo));
    gDataBuf[i++] = LoByte(LoWord(mCmdPkt->mPktFmt.seqNo));

    // all '0' for the rest ...
    /*gDataBuf[i++] = 0x00;    // rsv
    gDataBuf[i++] = 0x00;
    gDataBuf[i++] = 0x00;     // AckType
    gDataBuf[i++] = 0x00;
    for (j = 0; j < 4; j++)  // ack
        gDataBuf[i++]=0x00;
    for (j = 0; j < 4; j++)  // Length, should be updated later
        gDataBuf[i++]=0x00;

    // SubPktFmt
    for (j=0; j<6; j++)
        gDataBuf[i++]=0x00;

    gDataBuf[i++]=0x00;      //kind, zeros for data subpackets.
    gDataBuf[i++]=0x00;
    for (j = 0; j < 4; j++) // Length, should be updated later
        gDataBuf[i++]=0x00; */

    iDataBuf = 56;

    return 0;
}

//
//LockingTbl Power-On Reset
//      It will check in each range and
// i) set 'ReadLocked' bit if 'ReadLockEnabled' is set,
// ii) set 'WriteLocked' bit if 'WriteLockEnabled' is set
//
DRAM_CODE void LockingTbl_Reset(U8 type)
{
    U8 i,j;

    for (i = 0; i <= LOCKING_RANGE_CNT; i++)
    {
        for (j = 1; j <= G3.b.mLckLocking_Tbl.val[i].lockOnReset[0]; j++)
        {
            if (G3.b.mLckLocking_Tbl.val[i].lockOnReset[j] == type)
            {
                if (G3.b.mLckLocking_Tbl.val[i].readLockEnabled)
                    G3.b.mLckLocking_Tbl.val[i].readLocked = TRUE;

                if (G3.b.mLckLocking_Tbl.val[i].writeLockEnabled)
                    G3.b.mLckLocking_Tbl.val[i].writeLocked = TRUE;

#if _TCG_!=TCG_PYRITE
                // Fetch range key...
                if (G3.b.mWKey[i].state == TCG_KEY_UNWRAPPED)
                {
                    MEM_COPY(smOtfTcgBakData.mRawKey[i].AES_key, G3.b.mWKey[i].DEK.AES_key, sizeof(G3.b.mWKey[0].DEK.AES_key));
                    MEM_COPY(smOtfTcgBakData.mRawKey[i].XTS_key, G3.b.mWKey[i].DEK.XTS_key, sizeof(G3.b.mWKey[0].DEK.XTS_key));
                    MEM_COPY(smOtfTcgBakData.mRawKey[i].IV,      G3.b.mWKey[i].DEK.IV,      sizeof(G3.b.mWKey[0].DEK.IV));
                    smOtfTcgBakData.mRawKey[i].state = G3.b.mWKey[i].state;
                }
                else
                {
                    MEM_CLR(smOtfTcgBakData.mRawKey[i].AES_key, sizeof(G3.b.mWKey[0].DEK.AES_key));
                    MEM_CLR(smOtfTcgBakData.mRawKey[i].XTS_key, sizeof(G3.b.mWKey[0].DEK.XTS_key));
                    MEM_CLR(smOtfTcgBakData.mRawKey[i].IV,      sizeof(G3.b.mWKey[0].DEK.IV));
                    smOtfTcgBakData.mRawKey[i].state = (S32) TCG_KEY_NULL;
                }
            // #ifdef _TCG_DEBUG
            //     TCG_PRINTF("<RK> %02x-%08x-%08x\n", (U8)smOtfTcgBakData.mRawKey[i].state, smOtfTcgBakData.mRawKey[i].key[0], smOtfTcgBakData.mRawKey[i].key[1]);
            // #else
            //     TCG_PRINTF("<RK> %08x\n", (U8)smOtfTcgBakData.mRawKey[i].state);
            // #endif
#endif
                break;
            }
        }
    }
}

//
// Update "mReadLockedTable[]" and "mWriteLockedTable[]" for easier/faster ATA Kernel access.
//
//      These two tables are extracted from "G3.b.mLckLocking_Tbl" for Media Read/Write control.
//      The object sequence in these tables are sorted according to the "ragneStart" in "G3.b.mLckLocking_Tbl".
//      LockingTbl_RangeChk() should be run to avoid range overlapping.
//
//      Table Object:     [rangeNo, rangeStart, rangeEnd]
//      rangeNo=0 for GlobalRange, and it should be located at the last effective row in the tables if it is locked.
//
DRAM_CODE void LockingRangeTable_Update(void)
{
    U64 tmpRangeStart,tmpRangeLength,tmpRangeEnd;
    U8 i,k,iSort;
    gRangeCnt = 0;

    tcgSiShVar.mReadLockedStatus = 0;
    tcgSiShVar.mWriteLockedStatus = 0;

    //establish the table ...
    for (i = 1; i <= LOCKING_RANGE_CNT; i++)   // skip GloblaRange here
    {
        //check if this is an effective range
        tmpRangeLength = G3.b.mLckLocking_Tbl.val[i].rangeLength;
        //D_PRINTF("** %02X %08X\n", i, tmpRangeLength);
        if (tmpRangeLength == 0)    // not an effective range, skip
            continue;

        tmpRangeStart = G3.b.mLckLocking_Tbl.val[i].rangeStart;
        tmpRangeEnd   =  tmpRangeStart + (tmpRangeLength - 1);

        //sorting in "mLockingRangeTable[]"
        for (iSort = 0; iSort < gRangeCnt; iSort++)
        {
            if (tmpRangeStart < mLockingRangeTable[iSort].rangeStart)
                break;
        }

        if (gRangeCnt) // previous range data existed in the table, update them first
        {
            for (k = gRangeCnt; k > iSort; k--)
            {
                mLockingRangeTable[k].rangeNo     = mLockingRangeTable[k - 1].rangeNo;
                mLockingRangeTable[k].rangeStart  = mLockingRangeTable[k - 1].rangeStart;
                mLockingRangeTable[k].rangeEnd    = mLockingRangeTable[k - 1].rangeEnd;
                mLockingRangeTable[k].blkcnt      = mLockingRangeTable[k - 1].blkcnt;
                mLockingRangeTable[k].readLocked  = mLockingRangeTable[k - 1].readLocked;
                mLockingRangeTable[k].writeLocked = mLockingRangeTable[k - 1].writeLocked;
            }
        }

        //add the new object
        mLockingRangeTable[iSort].rangeNo    = i;
        mLockingRangeTable[iSort].rangeStart = tmpRangeStart; //0x0080000000000000 | tmpRangeStart;
        mLockingRangeTable[iSort].rangeEnd   = tmpRangeEnd; //0x0080000000000000 | tmpRangeEnd;
        mLockingRangeTable[iSort].blkcnt     = tmpRangeLength;  //added for AltaPlus
        //D_PRINTF("bct: %02X %08X\n", i, mLockingRangeTable[iSort].blkcnt);


        if (G3.b.mLckLocking_Tbl.val[i].readLockEnabled && G3.b.mLckLocking_Tbl.val[i].readLocked)
        { //this range is Read-Locked
            mLockingRangeTable[iSort].readLocked = 0x01;
            tcgSiShVar.mReadLockedStatus |= (0x01 << i);
        }
        else
            mLockingRangeTable[iSort].readLocked = 0x00;

        if (G3.b.mLckLocking_Tbl.val[i].writeLockEnabled && G3.b.mLckLocking_Tbl.val[i].writeLocked)
        { //this range is Write-Locked
            mLockingRangeTable[iSort].writeLocked = 0x01;
            tcgSiShVar.mWriteLockedStatus |= (0x01 << i);
        }
        else
            mLockingRangeTable[iSort].writeLocked = 0x00;

        gRangeCnt++;
    }

    // Add GlobalRange as the last object
    mLockingRangeTable[gRangeCnt].rangeNo    = 0;
    mLockingRangeTable[gRangeCnt].rangeStart = 0; //0x0080000000000000;
    mLockingRangeTable[gRangeCnt].rangeEnd   = 0xFFFFFFFFFFFFFFFF;
    mLockingRangeTable[gRangeCnt].blkcnt     = (SYSINFO->d.NVMeData.d.testCapSize / 512);

    if (G3.b.mLckLocking_Tbl.val[0].readLockEnabled && G3.b.mLckLocking_Tbl.val[0].readLocked)
    { // Global range is Read-Locked
        mLockingRangeTable[gRangeCnt].readLocked = 0x01;
        tcgSiShVar.mReadLockedStatus |= 0x01;
    }
    else
        mLockingRangeTable[gRangeCnt].readLocked = 0x00;

    if (G3.b.mLckLocking_Tbl.val[0].writeLockEnabled && G3.b.mLckLocking_Tbl.val[0].writeLocked)
    { // Global range is Write-Locked
        mLockingRangeTable[gRangeCnt].writeLocked = 0x01;
        tcgSiShVar.mWriteLockedStatus |= 0x01;
    }
    else
        mLockingRangeTable[gRangeCnt].writeLocked = 0x00;

    if (gRangeCnt != LOCKING_RANGE_CNT)
    {
        // Update the last row for TcgRangeCheck()
        mLockingRangeTable[LOCKING_RANGE_CNT].rangeNo     = 0;
        mLockingRangeTable[LOCKING_RANGE_CNT].rangeStart  = 0;
        mLockingRangeTable[LOCKING_RANGE_CNT].rangeEnd    = 0;
        mLockingRangeTable[LOCKING_RANGE_CNT].readLocked  = mLockingRangeTable[gRangeCnt].readLocked;
        mLockingRangeTable[LOCKING_RANGE_CNT].writeLocked = mLockingRangeTable[gRangeCnt].writeLocked;
    }

    tcgSiShVar.rangeCnt = gRangeCnt;

    //++gRangeCnt;
#if CO_SUPPORT_AES
    //temporary closed
    // AplSMCore_AesEnable(NULL);
    TCGOTHER_InitAesKeyRng(NULL);
#endif
    SyIn_Synchronize(SI_AREA_SECURITY, SYSINFO_WRITE, SI_SYNC_BY_TCG, NULL, NULL, TRUE);

    DumpRangeInfo();

    // Need to take care of MBR-S condition ...
}

DRAM_CODE void DumpRangeInfo(void)
{
    uint16_t i;

    //TCG_PRINTF("RdLck: %4X, WrLck: %4X, tcgStatus: %2X, su: %04X/%2X\n", tcgSiShVar.mReadLockedStatus, tcgSiShVar.mWriteLockedStatus, tcgSiShVar.mTcgStatus, mSgUser.range, mSgUser.policy);
    TCG_PRINTF("RdLck: %4X, WrLck: %4X, tcgStatus: %2X\n", tcgSiShVar.mReadLockedStatus, tcgSiShVar.mWriteLockedStatus, tcgSiShVar.mTcgStatus);
    for (i = 0; i < LOCKING_RANGE_CNT + 1; i++)
    {
        TCG_PRINTF("#%2X R:%2X W:%2X *%X ~ &%X %X_%X\n", tcgSiShVar.pLockingRangeTable[i].rangeNo, tcgSiShVar.pLockingRangeTable[i].readLocked,
                                                   tcgSiShVar.pLockingRangeTable[i].writeLocked, (uint32_t)tcgSiShVar.pLockingRangeTable[i].rangeStart,
                                                   (uint32_t)tcgSiShVar.pLockingRangeTable[i].rangeEnd, U64_TO_U32_H(tcgSiShVar.pLockingRangeTable[i].blkcnt), U64_TO_U32_L(tcgSiShVar.pLockingRangeTable[i].blkcnt));

        if (tcgSiShVar.pLockingRangeTable[i].rangeNo == 0x00)
            break;
    }
}

//-------------------------------------------------
//  get Tcg Table encryption Key
//-------------------------------------------------
DRAM_CODE int TcgMedia_GetKEK(void)
{
    U32 *pt;
    U32 i, j, len;

    pt = (U32*)tcgKEK;

    if (sizeof(smSysInfoM7->d.MPInfo.d.SerialNumberPCBA) > sizeof(tcgKEK))
        len = sizeof(tcgKEK);
    else
        len = sizeof(smSysInfoM7->d.MPInfo.d.SerialNumberPCBA);

    // MemCopyU32(pt, (U32 *)&smSysInfoM7->d.MPInfo.d.SerialNumberPCBA[0], sizeof(smSysInfoM7->d.MPInfo.d.SerialNumberPCBA)/4);
    memcpy(tcgKEK, &smSysInfoM7->d.MPInfo.d.SerialNumberPCBA[0], len);
    TCG_PRINTF("PCBA %X %X %X %X ", pt[0], pt[1], pt[2], pt[3]);

    for (i = 1; i <= 2; i++)
    {
        pt[0] += i;
        AplSM_Sha256((U8*)pt, len, (U8*)pt);
    }

    D_PRINTF("=> %X\n", pt[0]);
    return zOK;
}

DRAM_CODE U16 H2TP_Properties(void)
{
    U32 data, len, tmpHostPty[HostPropertiesCnt];
    U16 kk, result, j;
    U8  byte, slen, hitHostPty[HostPropertiesCnt];
    U8  str[36], hostPtyCnt = 0;

    D_PRINTF("H2TP Properties\n");
    for (kk = 0; kk < HostPropertiesCnt; kk++)
    {
        tmpHostPty[kk] = mHostProperties[kk].val;
        hitHostPty[kk] = 0;
    }

    //parameter check
    if (ChkToken() != TOK_STARTLIST)    //List1, test cases 3.1.5
        goto TOKEN_ERROR;    //return STS_SESSION_ABORT;

    byte = ChkToken();
    //if (byte == TOK_ENDLIST)   //no  Host Properties
    //    goto END_LIST;

    if (byte == TOK_STARTNAME) //Name1
    { //check host properties
        if (AtomDecoding_Uint(&byte, sizeof(byte)) != STS_SUCCESS)
        {
            result = STS_INVALID_PARAMETER; goto STATUS_ERROR;
        }

        if (byte == 0x00)
        { // Host Properties
            if (ChkToken() == TOK_STARTLIST)
            { //L2
                while ((byte = ChkToken()) != 0xff)
                {
                    if (byte == TOK_STARTNAME)
                    {
                        if (AtomDecoding_ByteHdr(&len) != STS_SUCCESS)   //name
                        {
                            result = STS_INVALID_PARAMETER; goto STATUS_ERROR;
                        }

                        if (len > (sizeof(str) - 1))
                        {
                            result = STS_INVALID_PARAMETER; goto STATUS_ERROR;
                        }
                        MEM_CLR(str, sizeof(str));
                        MEM_COPY(str, &mCmdPkt->payload[iPload], len);
                        iPload += len;

                        if (AtomDecoding_Uint((U8*)&data, sizeof(data)) != STS_SUCCESS) //value
                        {
                            result = STS_INVALID_PARAMETER; goto STATUS_ERROR;
                        }

                        hostPtyCnt++;

                        for (kk = 0; kk < HostPropertiesCnt; kk++)
                        {
                            if (strcmp((char*)str, mHostProperties[kk].name) == 0)
                            {
                                if (hitHostPty[kk] == 0)
                                    hitHostPty[kk]++;
                                else
                                {
                                    result = STS_INVALID_PARAMETER;  goto STATUS_ERROR;
                                }   //A6-3-4-2-1(2)

                                if (kk == 0)
                                {
                                    if (data < HOST_MAX_COMPKT_SZ)
                                        data = HOST_MAX_COMPKT_SZ;

                                    //mHostProperties[0].val=data;
                                    tmpHostPty[0] = data;
                                }
                                else if (kk == 1)
                                {
                                    if (data < HOST_MAX_PKT_SZ)
                                        data = HOST_MAX_PKT_SZ;
  //souts("PktSz");
                                    //mHostProperties[1].val=data;
                                    tmpHostPty[1] = data;
                                }
                                else if (kk == 2)
                                {
                                    if (data < HOST_MAX_INDTKN_SZ)
                                        data = HOST_MAX_INDTKN_SZ;
 //souts("IndTokSz:");
                                    //mHostProperties[2].val=data;
                                    tmpHostPty[2] = data;
                                }
                                break;
                            }
                        }

                        if (ChkToken() != TOK_ENDNAME) //EndName2
                        {
                            result = STS_INVALID_PARAMETER; goto STATUS_ERROR;
                        }
                    }
                    else if (byte == TOK_ENDLIST) //EndList2
                        break;
                    else
                    {
                        result = STS_INVALID_PARAMETER; goto STATUS_ERROR;
                    }
                }
            }
        }
        else
        {
            result = STS_INVALID_PARAMETER; goto STATUS_ERROR;
        }

        if ((byte = ChkToken()) != TOK_ENDNAME)   //EndName1
        {
            result = STS_INVALID_PARAMETER; goto STATUS_ERROR;
        }

        byte = ChkToken();
        if (byte == TOK_STARTNAME)
        {
            result = STS_INVALID_PARAMETER; goto STATUS_ERROR;
        }   //A6-3-4-2-1(2), encoded twice!
    }
    //else //NG within parameters
    //    goto TOKEN_ERROR;    //return STS_INVALID_PARAMETER;

//END_LIST:
    if (byte != TOK_ENDLIST)   //EndList1
        goto TOKEN_ERROR;

    if (ChkToken() != TOK_ENDOFDATA)
        goto TOKEN_ERROR;

    //status list check
    result = ChkMethodStatus();
    if (result == STS_SESSION_ABORT)
        goto TOKEN_ERROR;
    if (result != STS_SUCCESS)
        goto STATUS_ERROR;  //return result;

//cj test: Subpackets > 1 [
    kk = iPload % 4;
    if (kk) iPload += (4 - kk);

    if ((U32)(iPload + 12 + 12) <= mCmdPkt->mPktFmt.length)
    {
        iPload += 8; //reserved  + kind
        HiByte(HiWord(data)) = mCmdPkt->payload[iPload++];
        LoByte(HiWord(data)) = mCmdPkt->payload[iPload++];
        HiByte(LoWord(data)) = mCmdPkt->payload[iPload++];
        LoByte(LoWord(data)) = mCmdPkt->payload[iPload++];

        if (data) goto TOKEN_ERROR;
    }
// ]

    //Success!!
    TCG_PRINTF("Host Properties success, preparing TPer Properties\n");
    for (kk = 0; kk < HostPropertiesCnt; kk++)
        mHostProperties[kk].val = tmpHostPty[kk];

    //prepare payload for reply: TperPerperties data

    gDataBuf [iDataBuf++] = TOK_CALL;
    gDataBuf [iDataBuf++] = 0xA8;
    for (j = 8; j != 0; )
        gDataBuf[iDataBuf++] = invokingUID.bytes[--j];   //SessionManagerUID

    gDataBuf [iDataBuf++] = 0xA8;
    for (j = 8; j != 0; )
        gDataBuf[iDataBuf++] = methodUID.bytes[--j];      //PropertiesUID

    gDataBuf[iDataBuf++] = TOK_STARTLIST;
    gDataBuf[iDataBuf++] = TOK_STARTLIST;

    for (kk = 0;kk < TperPropertiesCnt; kk++)
    {
        gDataBuf[iDataBuf++] = TOK_STARTNAME;

        slen = (U8)strlen(mTperProperties[kk].name);

        if (slen < 0x10)
            gDataBuf[iDataBuf++] = 0xA0 + slen;
        else
        {
            gDataBuf[iDataBuf++] = 0xD0;
            gDataBuf[iDataBuf++] = slen;
        }

        for (j = 0; j < slen; j++)
        {
            byte = *(mTperProperties[kk].name+j);
            gDataBuf[iDataBuf++] = byte;
        }
        AtomEncoding_Integer((U8 *)&mTperProperties[kk].val, sizeof(mTperProperties[0].val));
    //D_PRINTF("%02X %08X\n", kk, mTperProperties[kk].val);

        gDataBuf[iDataBuf++] = TOK_ENDNAME;
    }

    gDataBuf[iDataBuf++] = TOK_ENDLIST;

    if (hostPtyCnt)
    {
        gDataBuf[iDataBuf++] = TOK_STARTNAME;
        gDataBuf[iDataBuf++] = 0x00;
        gDataBuf[iDataBuf++] = TOK_STARTLIST;

        for (kk = 0; kk < HostPropertiesCnt; kk++)
        {
            gDataBuf[iDataBuf++] = TOK_STARTNAME;

            slen = (U8)strlen(mHostProperties[kk].name);

            if (slen < 0x10)
                gDataBuf[iDataBuf++] = 0xA0 + slen;
            else
            {
                gDataBuf[iDataBuf++] = 0xD0;
                gDataBuf[iDataBuf++] = slen;
            }

            for (j = 0; j < slen; j++)
            {
                byte = *(mHostProperties[kk].name+j);
                gDataBuf[iDataBuf++] = byte;
            }
            AtomEncoding_Integer((U8 *)&mHostProperties[kk].val, sizeof(mHostProperties[0].val));
            gDataBuf[iDataBuf++] = TOK_ENDNAME;
        }

        gDataBuf[iDataBuf++] = TOK_ENDLIST;
        gDataBuf[iDataBuf++] = TOK_ENDNAME;
    }

    gDataBuf[iDataBuf++] = TOK_ENDLIST;
    gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

    return STS_SUCCESS;

STATUS_ERROR:
    gDataBuf[iDataBuf++] = TOK_STARTLIST;
    gDataBuf[iDataBuf++] = TOK_ENDLIST;
    gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

    return result;

TOKEN_ERROR:
    if (bControlSession)
        return STS_STAY_IN_IF_SEND;
    else
        return STS_SESSION_ABORT;
}

//
// update statusCode[] from payload and check if status = "F0 00 00 00 F1"
// return STS_SUCCESS if ok.
//
DRAM_CODE U16 ChkMethodStatus(void)
{
    if (ChkToken() != TOK_STARTLIST)
        return STS_SESSION_ABORT;

    if (AtomDecoding_Uint(&statusCode[0], sizeof(statusCode[0]))  != STS_SUCCESS)
        return STS_SESSION_ABORT;

    if (AtomDecoding_Uint(&statusCode[1], sizeof(statusCode[1])) != STS_SUCCESS)
        return STS_SESSION_ABORT;

    if (AtomDecoding_Uint(&statusCode[2], sizeof(statusCode[2])) != STS_SUCCESS)
        return STS_SESSION_ABORT;

    if (statusCode[0] != 0x00) // status NG, method call fail!
        return statusCode[0];

    if (ChkToken() != TOK_ENDLIST)
        return STS_SESSION_ABORT;
    else
        return STS_SUCCESS;
}

DRAM_CODE void TcgPreformat(U8 IsTcgInit)
{
    //U32 DefChanMap;

    TCG_PRINTF("%s\n", __FUNCTION__);

    TcgBridgeRoutine(BROP_FOB_FORMAT);

    strcpy((char *)tcgSiMisc.d.preformatId, PREFORMAT_START_TAG);
    SyIn_Synchronize(SI_AREA_SECURITY, SYSINFO_WRITE, SI_SYNC_BY_TCG, NULL, NULL, TRUE);

    // TCG_TBL_IN_SYIN
    TCG_PRINTF("ClearSyInTableID\n");
    MEM_CLR(&smSysInfoM7->d.Security.d.TcgcTbl, sizeof(tSI_TCG_TBL));
    MEM_CLR(&smSysInfoM7->d.Security.d.TcgmTbl, sizeof(tSI_TCG_TBL));
    tcgSiMisc.d.mId   = 0;
    tcgSiMisc.d.cId   = 0;
    tcgSiMisc.d.mVer  = 0;
    tcgSiMisc.d.cVer  = 0;
    tcgSiMisc.d.eepProgIdx = 0;

    // ID : tcg pre-format ID for tcgInit()
    //strcpy(preformat_id_string, PREFORMAT_STRING);

    strcpy((char *)tcgSiMisc.d.preformatId, PREFORMAT_END_TAG);
    SyIn_Synchronize(SI_AREA_SECURITY, SYSINFO_WRITE, SI_SYNC_BY_TCG, NULL, NULL, TRUE);

    if (IsTcgInit == TRUE)
    {
        if (ChkDefaultTblPattern() == zOK)
        {
            tcgSiShVar.TableError = FALSE;
            Tcg_Init(); // reset and clear cache
        }
        else
        {
            TCG_PRINTF("DefaultTableError Need POR\n");
        }
    }
}

DRAM_CODE Error_t TCG_ReadLAA(U32 laaS, U32 laaCnt, U8* pBuffer, U32 bitmap, U32 clearAll, U32 waitDone)
{
    bool bTimeout = FALSE;
    Error_t error = cEcNoError;

    // Extra -> Admin -> Data
    D_PRINTF("TCG_ReadLAA\n");

    smTcgRdWrLaaDone = FALSE;

    IpcAdminStatusEntry_t msg = { 0 };
    msg.opcode    = cAdminOpTcgReadLaa;
    msg.pCallBack = NULL;
    msg.param0    = (laaCnt << 16) | (laaS & 0xFFFF);
    msg.param1    = (uint32_t)pBuffer;
    msg.param2    = bitmap;
    msg.param3    = clearAll;

#if (TCG_LAA_ACCESS_ENABLE)
    do
    {
        error = Extra_SendSyncMsg(cExAd_SqAdCmd, &msg, sizeof(IpcAdminStatusEntry_t));
    } while (error != cEcNoError);

    if (waitDone)
    {
        Mrvl_WaitUntil((smTcgRdWrLaaDone == TRUE), TCG_LAA_ACCESS_TIMEOUT * 1000 * 1000, &bTimeout);
        if (bTimeout)
        {
            D_PRINTF("R smTcgRdWrLaaDone timeout !!!\n");
            return cEcTimeOut;
        }
    }
#endif
    return cEcNoError;
}

DRAM_CODE Error_t TCG_WriteLAA(U32 laaS, U32 laaCnt, U8* pBuffer, U32 bitmap, U32 clearAll, U32 waitDone)
{
    bool bTimeout = FALSE;
    Error_t error = cEcNoError;

    // Extra -> Admin -> Buffer
    // D_PRINTF("TCG_WriteLAA\n");

    smTcgRdWrLaaDone = FALSE;

    IpcAdminStatusEntry_t msg = { 0 };
    msg.opcode    = cAdminOpTcgWriteLaa;
    msg.pCallBack = NULL;
    msg.param0    = (laaCnt << 16) | (laaS & 0xFFFF);
    msg.param1    = (uint32_t)pBuffer;
    msg.param2    = bitmap;
    msg.param3    = clearAll;

#if (TCG_LAA_ACCESS_ENABLE)
    do
    {
        error = Extra_SendSyncMsg(cExAd_SqAdCmd, &msg, sizeof(IpcAdminStatusEntry_t));
    } while (error != cEcNoError);


    if (waitDone)
    {
        Mrvl_WaitUntil((smTcgRdWrLaaDone == TRUE), TCG_LAA_ACCESS_TIMEOUT * 1000 * 1000, &bTimeout);
        if (bTimeout)
        {
            D_PRINTF("W smTcgRdWrLaaDone timeout !!!\n");
            return cEcTimeOut;
        }
    }
#endif
    return cEcNoError;
}

DRAM_CODE U16 HostSigningAuthorityCheck(void)
{
    U64 tgtCPinUid;
    U16 j,i,k;
    U16 authRowCnt, cpinRowCnt;
    U8 digest[SHA256_DIGEST_SIZE];

    sAuthority_TblObj *pAuthTblObj;
    sCPin_TblObj *pCPinTblObj;


    // *WCS TFS Item 168903 [Security] Timing Attacks on Hash Comparison
    BOOL bCpinChkFail;
    BOOL bCpinChkPass;
    // *WCS TFS Item 168903 [Security] Timing Attacks on Hash Comparison

    if (mSessionManager.SPID.all == UID_SP_ADMIN)
    {
        TCG_PRINTF("Pull G1 Authority table\n");
        authRowCnt   = G1.b.mAdmAuthority_Tbl.hdr.rowCnt;
        pAuthTblObj  = G1.b.mAdmAuthority_Tbl.val;

        cpinRowCnt   = G1.b.mAdmCPin_Tbl.hdr.rowCnt;
        pCPinTblObj  = G1.b.mAdmCPin_Tbl.val;
    }
    else
    {
        TCG_PRINTF("Pull G3 Authority table\n");
        authRowCnt   = G3.b.mLckAuthority_Tbl.hdr.rowCnt;
        pAuthTblObj  = G3.b.mLckAuthority_Tbl.val;

        cpinRowCnt   = G3.b.mLckCPin_Tbl.hdr.rowCnt;
        pCPinTblObj  = G3.b.mLckCPin_Tbl.val;
    }


    for (j = 0; j < authRowCnt; j++)
    { // row# (4) can be acquired from Table tbl;
        if (mSessionManager.HtSgnAuthority.all == pAuthTblObj[j].uid)
        {
            mSessionManager.HtAuthorityClass = pAuthTblObj[j].Class;
            if (pAuthTblObj[j].isClass == TRUE)
                return STS_INVALID_PARAMETER;   //UID is a class

            if (pAuthTblObj[j].enabled == FALSE) //UID disabled!
                return STS_NOT_AUTHORIZED;      //core v2.0 r2.0 5.3.4.1.4
                //STS_INVALID_PARAMETER;        //test case v1.0

            if (pAuthTblObj[j].operation == AUTH_Password)
            {
                //if (mSessionManager.HtChallenge[0]==0) //lengh=0: no password
                //    return STS_INVALID_PARAMETER;

                tgtCPinUid = pAuthTblObj[j].credential;

                for (i = 0; i < cpinRowCnt; i++)
                {
                    if (tgtCPinUid == pCPinTblObj[i].uid)
                    {
                        if (pCPinTblObj[i].tryLimit != 0)
                        { // check tries count
                            if (pCPinTblObj[i].tries >= pCPinTblObj[i].tryLimit)
                            {
                                TCG_PRINTF("tryLimit %2X %2X %2X\n", i, pCPinTblObj[i].tryLimit, pCPinTblObj[i].tries);
                                return STS_AUTHORITY_LOCKED_OUT;
                            }
                        }

                        //password checking...
                        TCG_PRINTF("Length|%02X/Tag|%02X ", mSessionManager.HtChallenge[0], pCPinTblObj[i].cPin.cPin_Tag);
                        D_PRINTF("p: %08X\n", *(U32*)mSessionManager.HtChallenge);

                        // *WCS TFS Item 168904 [Security] Current implementation disclosure the info about passwords length
                        if ((mSessionManager.HtChallenge[0] == 0) && (pCPinTblObj[i].cPin.cPin_Tag == CPIN_TBL_INVALID))
                        {
                            pCPinTblObj[i].tries = 0;
                            return STS_SUCCESS;
                        }

                        if (mSessionManager.HtChallenge[0] != 0) //password length
                        {
                            if (pCPinTblObj[i].cPin.cPin_Tag == CPIN_TBL_VALID)
                            {
                                // &WCS TFS Item 168904 [Security] Current implementation disclosure the info about passwords length
                                AplSM_PBKDF2((U32 *)(&mSessionManager.HtChallenge[1]), (U32)mSessionManager.HtChallenge[0], (U32 *)pCPinTblObj[i].cPin.cPin_salt, (U32 *)digest);

                                // TCG_PRINTF("H|%08X ...\n",*(U32*)digest);
                                // *WCS TFS Item 168903 [Security] Timing Attacks on Hash Comparison
                                bCpinChkFail = FALSE;
                                bCpinChkPass = FALSE;
                                for (k = 0; k < SHA256_DIGEST_SIZE; k++)
                                {
                                    if (pCPinTblObj[i].cPin.cPin_val[k] != digest[k]) //password compare NG
                                    {
                                        bCpinChkFail = TRUE;
                                    }
                                    else
                                    {
                                        bCpinChkPass = TRUE;
                                    }
                                }

                                if (bCpinChkFail)
                                {
                                    TCG_PRINTF("NG@: ");
                                    for (j = 1; j <= 31; j++)
                                        D_PRINTF("%2X", pCPinTblObj[i].cPin.cPin_val[j]);
                                    D_PRINTF("...\n");

                                    TCG_PRINTF("digest@: ");
                                    for (j = 0; j < 32; j++) D_PRINTF("%2X",digest[j]);  D_PRINTF("...\n");

                                    goto CPin_NG;
                                }
                                else
                                {
                                    TCG_PRINTF("OK@: ");
                                    for (j = 1; j <= 31; j++)
                                        D_PRINTF("%2X", pCPinTblObj[i].cPin.cPin_val[j]);
                                    D_PRINTF("...\n");
                                    TCG_PRINTF("digest@: ");
                                    for (j = 0; j < 32; j++) D_PRINTF("%2X",digest[j]);  D_PRINTF("...\n");
                                }

                                if (bCpinChkPass)
                                {
                                    TCG_PRINTF("PASS\n");
                                }
                                // &WCS TFS Item 168903 [Security] Timing Attacks on Hash Comparison

                                pCPinTblObj[i].tries = 0;
                                return STS_SUCCESS;
                            }
                            else
                            {
                                 goto CPin_NG;
                            }
                        }
                        // *WCS TFS Item 168904 [Security] Current implementation disclosure the info about passwords length
                        else
                        // &WCS TFS Item 168904 [Security] Current implementation disclosure the info about passwords length
                        {
                            return STS_INVALID_PARAMETER;
                        }
CPin_NG:
                        if (pCPinTblObj[i].tries < pCPinTblObj[i].tryLimit)
                            pCPinTblObj[i].tries++;

                        TCG_PRINTF("# tryLimit tries: %2X %2X %2X\n", i, pCPinTblObj[i].tryLimit, pCPinTblObj[i].tries);
                        return STS_NOT_AUTHORIZED;
                    }
                }
            }
            else if (mSessionManager.HtSgnAuthority.all == UID_AUTHORITY_ANYBODY)
            { //no password (ex. Anybody)
                if (mSessionManager.HtChallenge[0] <= 32)   // password length<=32
                    return STS_SUCCESS;
            }

            return STS_INVALID_PARAMETER;
        }
    }

    return STS_INVALID_PARAMETER;  //HostSigningAuthority UID nonexistent
}

/***********************************************************
* Admin table getACL method
* ref. core spec 5.3.3.13
***********************************************************/
DRAM_CODE U16 Method_GetACL(void)
{
    int zSTS=STS_SUCCESS;
    U16 j;
    U8 found = 0;
    U8 errCode = 0x00;  //no error

    if (invokingUID.all != UID_ACCESSCONTROL)
    {
        zSTS=STS_NOT_AUTHORIZED; errCode=0x01; goto exit_Method_GetACL;
    }

    if (ChkToken() != TOK_STARTLIST)
    {
        zSTS=STS_SESSION_ABORT; errCode=0x08; goto exit_Method_GetACL;
    }
    if (AtomDecoding_Uid2(invokingUID.bytes) != STS_SUCCESS)
    {
        zSTS = STS_INVALID_PARAMETER;
        errCode = 0x11; goto exit_Method_GetACL;
    }
    if (AtomDecoding_Uid2(methodUID.bytes) != STS_SUCCESS)
    {
        zSTS = STS_INVALID_PARAMETER;
        errCode=0x21; goto exit_Method_GetACL;
    }

    if (ChkToken() != TOK_ENDLIST)
    {
        zSTS = STS_SESSION_ABORT; errCode = 0x23; goto exit_Method_GetACL;
    }
    if (ChkToken() != TOK_ENDOFDATA)
    {
        zSTS = STS_SESSION_ABORT; errCode = 0x24; goto exit_Method_GetACL;
    }

    //status list check
    zSTS = ChkMethodStatus();
    if (zSTS != STS_SUCCESS)
    {
        errCode = 0x70; goto exit_Method_GetACL;
    }

    TCG_PRINTF("Method_GetACL: ");

    if (TcgAccessControlCheck() == zNG)
    {
        zSTS = STS_NOT_AUTHORIZED;
        errCode = 0x31;
        goto exit_Method_GetACL;
    }
    if (mSessionManager.SPID.all == UID_SP_ADMIN)
        zSTS = AdminAceBooleanExprChk(FALSE);
    else
        zSTS = LockingAceBooleanExprChk(FALSE);
    if (zSTS == zNG)
    {
        errCode = 0x32; goto exit_Method_GetACL;
    }

    gDataBuf[iDataBuf++] = TOK_STARTLIST;
    gDataBuf[iDataBuf++] = TOK_STARTLIST;

    for (j = 0; j < ACCESSCTRL_ACL_CNT; j++)
    {
        if (aclBackup[j].aclUid == UID_NULL)
            break;

        AtomEncoding_Int2Byte((U8*)&aclBackup[j].aclUid, sizeof(U64));
    }

    gDataBuf[iDataBuf++] = TOK_ENDLIST;
    gDataBuf[iDataBuf++] = TOK_ENDLIST;
    gDataBuf[iDataBuf++] = TOK_ENDOFDATA;
    statusCode[0] = 0;
    statusCode[1] = 0;
    statusCode[2] = 0;

exit_Method_GetACL:
    D_PRINTF("%x\n", errCode);
    return zSTS;
}

DRAM_CODE int TcgAccessControlCheck(void)     //(BOOL* invIdIsFound)
{
    //sAxsCtrl_TblObj *pAxsCtrlTbl = NULL;
    int result = zNG;
    U16 rowCnt = 0, byteCnt, i;
    U8 j;

    TCG_PRINTF("inv[%08X_%08X] mtd[%08X_%08X]\n", (U32)(invokingUID.all >> 32), (U32)(invokingUID.all), (U32)(methodUID.all >> 32), (U32)(methodUID.all));

    MEM_SET(aclBackup, 0, sizeof(aclBackup));
    if (FetchAxsCtrlTbl(mSessionManager.SPID.all, &byteCnt, &rowCnt) != zOK)
        goto CHK_END;   // return zNG;

    //pAxsCtrlTbl = (sAxsCtrl_TblObj*)tcgTblBuf;

    for (i = 0; i < rowCnt; i++)
    { // search for InvokingID
        if (pAxsCtrlTbl[i].invID == invokingUID.all)
        {
            //invIdIsFound=TRUE;
            if (pAxsCtrlTbl[i].mtdID == methodUID.all)
            {    //InvokingID/MethodID ok, store ACL list and getAclAcl uid
                for (j = 0; j < ACCESSCTRL_ACL_CNT; j++)
                    aclBackup[j].aclUid = pAxsCtrlTbl[i].acl[j];

                getAclAclUid = pAxsCtrlTbl[i].getAclAcl;

                result = zOK;   // return zOK;
                goto CHK_END;
            }
        }
        else if ((pAxsCtrlTbl[i].invID >> 32) > (invokingUID.all >> 32))
        {
            //if (invIdIsFound) // out of InvokingUID search, NG
            break;
        }
    }

CHK_END:
    TCG_PRINTF("AccessCtrlChk|%2X\n", result);
    return result;
}

DRAM_CODE int FetchAxsCtrlTbl(U64 spid, U16 *pByteCnt, U16 *pRowCnt)
{
    U32 invID_H32 = (U32)(invokingUID.all >> 32);

    //MEM_CLR(&invTblHdr, sizeof(invTblHdr));
    pAxsCtrlTbl = NULL;
    pInvColPty  = NULL;

    if (spid == UID_SP_ADMIN)
    {
        switch (invID_H32) //High DW
        {
        case 0: //UID_ThisSP >> 32:
            pInvokingTbl = NULL;
            //invokingTblSize = 0;

            //pAxsCtrlTbl = offsetof(tG1, b.mAdmAxsCtrl_Tbl.thisSP);
            pAxsCtrlTbl = G1.b.mAdmAxsCtrl_Tbl.thisSP;
            *pByteCnt = sizeof(G1.b.mAdmAxsCtrl_Tbl.thisSP);
            break;
        case UID_TABLE >> 32:
            pInvokingTbl = (U8*)&G1.b.mAdmTbl_Tbl;
            //invokingTblSize = sizeof(G1.b.mAdmTbl_Tbl);

            pAxsCtrlTbl = G1.b.mAdmAxsCtrl_Tbl.table;
            *pByteCnt = sizeof(G1.b.mAdmAxsCtrl_Tbl.table);
            break;
        case UID_SPINFO >> 32:
            pInvokingTbl = (U8*)&G1.b.mAdmSPInfo_Tbl;
            //invokingTblSize = sizeof(G1.b.mAdmSPInfo_Tbl);

            pAxsCtrlTbl = G1.b.mAdmAxsCtrl_Tbl.spInfo;
            *pByteCnt = sizeof(G1.b.mAdmAxsCtrl_Tbl.spInfo);
            break;
        case UID_SPTEMPLATE >> 32:
            pInvokingTbl = (U8*)&G1.b.mAdmSPTemplates_Tbl;
            //invokingTblSize = sizeof(G1.b.mAdmSPTemplates_Tbl);

            pAxsCtrlTbl = G1.b.mAdmAxsCtrl_Tbl.spTemplate;
            *pByteCnt = sizeof(G1.b.mAdmAxsCtrl_Tbl.spTemplate);
            break;
        case UID_METHODID >> 32:
            pInvokingTbl = (U8*)&G1.b.mAdmMethod_Tbl;
            //invokingTblSize = sizeof(G1.b.mAdmMethod_Tbl);

            pAxsCtrlTbl = G1.b.mAdmAxsCtrl_Tbl.method;
            *pByteCnt = sizeof(G1.b.mAdmAxsCtrl_Tbl.method);
            break;
        case UID_ACE >> 32:
            pInvokingTbl = (U8*)&G1.b.mAdmACE_Tbl;
            //invokingTblSize = sizeof(G1.b.mAdmACE_Tbl);

            pAxsCtrlTbl = G1.b.mAdmAxsCtrl_Tbl.ace;
            *pByteCnt = sizeof(G1.b.mAdmAxsCtrl_Tbl.ace);
            break;
        case UID_AUTHORITY >> 32:
            pInvokingTbl = (U8*)&G1.b.mAdmAuthority_Tbl;
            //invokingTblSize = sizeof(G1.b.mAdmAuthority_Tbl);

            pAxsCtrlTbl = G1.b.mAdmAxsCtrl_Tbl.authority;
            *pByteCnt = sizeof(G1.b.mAdmAxsCtrl_Tbl.authority);
            break;
        case UID_CPIN >> 32:
            pInvokingTbl = (U8*)&G1.b.mAdmCPin_Tbl;
            //invokingTblSize = sizeof(G1.b.mAdmCPin_Tbl);

            pAxsCtrlTbl = G1.b.mAdmAxsCtrl_Tbl.cpin;
            *pByteCnt = sizeof(G1.b.mAdmAxsCtrl_Tbl.cpin);
            break;
        case UID_TPERINFO >> 32:
            pInvokingTbl = (U8*)&G1.b.mAdmTPerInfo_Tbl;
            //invokingTblSize = sizeof(G1.b.mAdmTPerInfo_Tbl);

            pAxsCtrlTbl = G1.b.mAdmAxsCtrl_Tbl.tperInfo;
            *pByteCnt = sizeof(G1.b.mAdmAxsCtrl_Tbl.tperInfo);
            break;
        case UID_TEMPLATE >> 32:
            pInvokingTbl = (U8*)&G1.b.mAdmTemplate_Tbl;
            //invokingTblSize = sizeof(G1.b.mAdmTemplate_Tbl);

            pAxsCtrlTbl = G1.b.mAdmAxsCtrl_Tbl.templateTbl;
            *pByteCnt = sizeof(G1.b.mAdmAxsCtrl_Tbl.templateTbl);
            break;
        case UID_SP >> 32:
            pInvokingTbl = (U8*)&G1.b.mAdmSP_Tbl;
            //invokingTblSize = sizeof(G1.b.mAdmSP_Tbl);

            pAxsCtrlTbl = G1.b.mAdmAxsCtrl_Tbl.sp;
            *pByteCnt = sizeof(G1.b.mAdmAxsCtrl_Tbl.sp);
            break;
        default:
            pInvokingTbl = NULL;
            //invokingTblSize = 0;

            TCG_PRINTF("AxsCtrl: NO InvID!!\n");
            return zNG;
        }

        //FetchTcgTbl((U8*)pAxsCtrlTbl, *pByteCnt);     //Fetch the part of AxsCtrl table
        *pRowCnt = *pByteCnt / sizeof(sAxsCtrl_TblObj);
    }
    else // if (spid == UID_SP_Locking)
    {
        switch (invID_H32) //High DW
        {
        case 0:  //UID_ThisSP >> 32:
            pInvokingTbl = NULL;
            //invokingTblSize = 0;

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.thisSP;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.thisSP);
            break;
        case UID_TABLE >> 32:
            pInvokingTbl = (U8*)&G2.b.mLckTbl_Tbl;
            //invokingTblSize = sizeof(G2.b.mLckTbl_Tbl);

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.table;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.table);
            break;
        case UID_SPINFO >> 32:
            pInvokingTbl = (U8*)&G2.b.mLckSPInfo_Tbl;
            //invokingTblSize = sizeof(G2.b.mLckSPInfo_Tbl);

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.spInfo;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.spInfo);
            break;
        case UID_SPTEMPLATE >> 32:
            pInvokingTbl = (U8*)&G2.b.mLckSPTemplates_Tbl;
            //invokingTblSize = sizeof(G2.b.mLckSPTemplates_Tbl);

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.spTemplate;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.spTemplate);
            break;
        case UID_METHODID >> 32:
            pInvokingTbl = (U8*)&G2.b.mLckMethod_Tbl;
            //invokingTblSize = sizeof(G2.b.mLckMethod_Tbl);

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.method;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.method);
            break;
        case UID_ACE >> 32:
            pInvokingTbl = (U8*)&G3.b.mLckACE_Tbl;
            //invokingTblSize = sizeof(G3.b.mLckACE_Tbl);

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.ace;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.ace);
            break;
        case UID_AUTHORITY >> 32:
            pInvokingTbl = (U8*)&G3.b.mLckAuthority_Tbl;
            //invokingTblSize = sizeof(G3.b.mLckAuthority_Tbl);

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.authority;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.authority);
            break;
        case UID_CPIN >> 32:
            pInvokingTbl = (U8*)&G3.b.mLckCPin_Tbl;
            //invokingTblSize = sizeof(G3.b.mLckCPin_Tbl);

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.cpin;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.cpin);
            break;
#if _TCG_ != TCG_PYRITE
        case UID_SECRETPROTECT >> 32:
            pInvokingTbl = (U8*)&G2.b.mLckSecretProtect_Tbl;
            //invokingTblSize = sizeof(G2.b.mLckSecretProtect_Tbl);

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.secretPrtct;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.secretPrtct);
            break;
#endif
        case UID_LOCKINGINFO >> 32:
            pInvokingTbl = (U8*)&G2.b.mLckLockingInfo_Tbl;
            //invokingTblSize = sizeof(G2.b.mLckLockingInfo_Tbl);

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.lckingInfo;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.lckingInfo);
            break;
        case UID_LOCKING >> 32:
            pInvokingTbl = (U8*)&G3.b.mLckLocking_Tbl;
            //invokingTblSize = sizeof(G3.b.mLckLocking_Tbl);

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.lcking;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.lcking);
            break;
        case UID_MBRCONTROL >> 32:
            pInvokingTbl = (U8*)&G3.b.mLckMbrCtrl_Tbl;
            //invokingTblSize = sizeof(G3.b.mLckMbrCtrl_Tbl);

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.mbrCtrl;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.mbrCtrl);
            break;
        case UID_MBR >> 32:
            pInvokingTbl = NULL;
            //invokingTblSize = 0;

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.mbr;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.mbr);
            break;
#if _TCG_ != TCG_PYRITE
        case UID_K_AES_256_GRANGE_KEY >> 32:
            pInvokingTbl = (U8*)&G3.b.mLckKAES_256_Tbl;
            //invokingTblSize = sizeof(G3.b.mLckKAES_256_Tbl);

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.kaes;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.kaes);
            break;
#endif
        case UID_DATASTORE  >> 32:
        case UID_DATASTORE2 >> 32:
        case UID_DATASTORE3 >> 32:
        case UID_DATASTORE4 >> 32:
        case UID_DATASTORE5 >> 32:
        case UID_DATASTORE6 >> 32:
        case UID_DATASTORE7 >> 32:
        case UID_DATASTORE8 >> 32:
        case UID_DATASTORE9 >> 32:
            pInvokingTbl = NULL;
            //invokingTblSize = 0;

            pAxsCtrlTbl = G2.b.mLckAxsCtrl_Tbl.datastore;
            *pByteCnt = sizeof(G2.b.mLckAxsCtrl_Tbl.datastore);
            break;
        default:
            pInvokingTbl = NULL;
            //invokingTblSize = 0;

            TCG_PRINTF("AxsCtrl: NO InvID!!\n");
            return zNG;
        }

        //FetchTcgTbl((U8*)pAxsCtrlTbl, *pByteCnt);     //Fetch the part of AxsCtrl table
        *pRowCnt = *pByteCnt / sizeof(sAxsCtrl_TblObj);
    }

    if (pInvokingTbl)
    {
        //MEM_COPY(&invTblHdr, pInvokingTbl, sizeof(invTblHdr));
        pInvColPty = (sColPrty*)(pInvokingTbl + sizeof(sTcgTblHdr));
    }

    return zOK;
}

//
// check BooleanExpr column in ACE table with the HostSigningAuthority
// Return zOK if the authority is passed, else return zNG.
//
//
// 1. look up ACE table object from aclUid
// 2. get the booleanExpr of that ACE table object for authority check
// 3. return OK if requested authority is "Anybody", or requested authority is the same as host signed in,
//
DRAM_CODE int AdminAceBooleanExprChk(BOOL bNotGetACL)
{
    U64 tmp64;
    U16 i, j, iAcl, iAclBk = 0;
    int sts = zNG;

    if (bNotGetACL)
    {
        for (iAcl = 0; iAcl < ACCESSCTRL_ACL_CNT; iAcl++)
        {
            if (aclBackup[iAcl].aclUid == UID_NULL)
                break;

            for (i = 0; i < G1.b.mAdmACE_Tbl.hdr.rowCnt; i++)
            {
                if (G1.b.mAdmACE_Tbl.val[i].uid == aclBackup[iAcl].aclUid)
                {
                    aclBackup[iAcl].aclUid = UID_NULL;   // reset, back it up only if it passes the "BooleanExpr" check ...

                    //check BooleanExpr
                    for (j = 0; j < ADM_ACE_BOOLEXPR_CNT; j++)
                    {
                        tmp64 = G1.b.mAdmACE_Tbl.val[i].booleanExpr[j];
                        if (tmp64 == UID_NULL)
                        { //no more BooleansExpr list
                            break;   //for j-loop
                        }
                        else if ((tmp64 == UID_AUTHORITY_ANYBODY)
                              || (tmp64 == mSessionManager.HtSgnAuthority.all)
                              || (tmp64 == mSessionManager.HtAuthorityClass))
                        {
                            // backup "uid" and "col" for Method_Get/Method_Set
                            aclBackup[iAclBk].aclUid = G1.b.mAdmACE_Tbl.val[i].uid;
                            for (j = 0; j < ACE_COLUMNS_CNT; j++)
                               aclBackup[iAclBk].aceColumns[j] = G1.b.mAdmACE_Tbl.val[i].col[j];
                            iAclBk++;

                            sts = zOK;
                            break;    //for j-loop
                        }
                    }
                    break;  //for i-loop
                }
            }
        }
    }
    else
    { // MethodGetACL: GetACLACL
        for (i = 0; i < G1.b.mAdmACE_Tbl.hdr.rowCnt; i++)
        {
            if (G1.b.mAdmACE_Tbl.val[i].uid == getAclAclUid)
            {
                //check BooleanExpr
                for (j = 0; j < ADM_ACE_BOOLEXPR_CNT; j++)
                {
                    tmp64 = G1.b.mAdmACE_Tbl.val[i].booleanExpr[j];
                    if (tmp64 == UID_NULL)
                    { //no more BooleanExpr list
                        break;      //for j-loop
                    }
                    else if ((tmp64 == UID_AUTHORITY_ANYBODY)
                          || (tmp64 == mSessionManager.HtSgnAuthority.all)
                          || (tmp64 == mSessionManager.HtAuthorityClass))
                    {
                         sts = zOK; //return zOK;     //at least one authority from ACL list is PASS!
                         goto CHK_END;
                    }
                }
                break;  //for i-loop
            }
        }
    }
CHK_END:
    return  sts;
}

DRAM_CODE int LockingAceBooleanExprChk(BOOL bNotGetACL)
{
    U64 tmp64;
    U16 i, j, iAcl, iAclBk = 0;
    int sts = zNG;

    if (bNotGetACL)
    {
        for (iAcl = 0; iAcl < ACCESSCTRL_ACL_CNT; iAcl++)
        {
            if (aclBackup[iAcl].aclUid == UID_NULL)
                break;

            for (i = 0; i < G3.b.mLckACE_Tbl.hdr.rowCnt; i++)
            {
                if (G3.b.mLckACE_Tbl.val[i].uid == aclBackup[iAcl].aclUid)
                {
                    aclBackup[iAcl].aclUid = UID_NULL;   // reset, back it up only if it passes the "BooleanExpr" check ...

                    for (j = 0; j < LCK_ACE_BOOLEXPR_CNT; j++)
                    {
                        tmp64 = G3.b.mLckACE_Tbl.val[i].booleanExpr[j];
                        if (tmp64 == 0) // no more BooleanExpr list
                            break;          //for j-loop

                        if ((tmp64 == UID_AUTHORITY_ANYBODY)
                           || (tmp64 == mSessionManager.HtSgnAuthority.all)
                           || (tmp64 == mSessionManager.HtAuthorityClass))
                        {
                           // back up "uid" and "col" for Method_Get/Method_Set
                           aclBackup[iAclBk].aclUid = G3.b.mLckACE_Tbl.val[i].uid;
                           for (j = 0; j < ACE_COLUMNS_CNT; j++)
                               aclBackup[iAclBk].aceColumns[j] = G3.b.mLckACE_Tbl.val[i].col[j];
                           iAclBk++;

                           sts = zOK;
                           break;    //for j-loop
                        }
                    }
                    break;  //for i-loop
                }
            }
        }
    }
    else
    { //MethodGetACL: GetACLACL
        for (i = 0;i < G3.b.mLckACE_Tbl.hdr.rowCnt; i++)
        {
            if (G3.b.mLckACE_Tbl.val[i].uid == getAclAclUid)
            {
                //check BooleanExpr
                for (j = 0; j < LCK_ACE_BOOLEXPR_CNT; j++)
                {
                    tmp64 = G3.b.mLckACE_Tbl.val[i].booleanExpr[j];
                    if (tmp64 == 0) // no more BooleanExpr list
                        break;          //for j-loop
                    else if ((tmp64 == UID_AUTHORITY_ANYBODY)
                            || (tmp64 == mSessionManager.HtSgnAuthority.all)
                            || (tmp64 == mSessionManager.HtAuthorityClass))
                    {
                        sts = zOK; //return zOK;     // at least one authority from ACL list is PASS!
                        goto CHK_END;
                    }
                }
                break;  //for i-loop
            }
        }
    }
CHK_END:
    return  sts;
}

// Check if column index "iCol" is in the ACE "Columns" column or not (Method_Get / Method_Set)
DRAM_CODE int AceColumnsChk(U32 iCol)
{
    U16 i, k;

    for (i = 0; i < ACCESSCTRL_ACL_CNT; i++)
    {
        if (aclBackup[i].aclUid == UID_NULL)
            return zNG;

        if (aclBackup[i].aceColumns[0] == 0x00)
        { // All
            return zOK;
        }

        for (k = 1; k <= aclBackup[i].aceColumns[0]; k++)
        {
            if (aclBackup[i].aceColumns[k] == iCol)
            {
                return zOK;
            }
        }
    }

    return zNG;
}

DRAM_CODE int IsMsidCompare(U8 rawNum)
{
    TCG_PRINTF("%s\n", __FUNCTION__);
    U16 i;
    U8 cpin[CPIN_LENGTH];

    AplSM_PBKDF2((U32*)G1.b.mAdmCPin_Tbl.val[CPIN_MSID_IDX].cPin.cPin_val,
                 CPIN_MSID_LEN,
                 (U32*)G1.b.mAdmCPin_Tbl.val[rawNum].cPin.cPin_salt,
                 (U32 *)cpin);

    for (i = 0; i < CPIN_LENGTH; i++)
    {
        if (G1.b.mAdmCPin_Tbl.val[rawNum].cPin.cPin_val[i] != cpin[i])
            return zNG;
    }

    return zOK;
}

DRAM_CODE U16 Method_Revert(void)
{
#if CO_SUPPORT_AES
    BOOL doBgTrim = FALSE;
#endif
    U16 result;

    //parameter check
    if (ChkToken() != TOK_STARTLIST)    //test cases 3.1.5
        return STS_SESSION_ABORT;

    if (ChkToken() != TOK_ENDLIST)      //test cases 3.1.5
        return STS_SESSION_ABORT;

    if (ChkToken() != TOK_ENDOFDATA)    //test cases 3.1.5
        return STS_SESSION_ABORT;

    //status list check
    result = ChkMethodStatus();
    if (result != STS_SUCCESS)
        return result;

    if (mSessionManager.transactionState == TRNSCTN_ACTIVE)
        return STS_SESSION_ABORT;   //no definition in Test Case!!

    if (invokingUID.all == UID_SP_ADMIN)
    {
        TCG_PRINTF("M_Revert: AdminSP\n");

        // TODO:
        // 1. This session SHALL be aborted.
        // 2. if ATA security feature set is not diabled, then bit 1 in word 82 in IDENTIFY DEVICE SHALL be set to 1,
        //    and bit 1 in word 85 and all bits in word 89, 90, 92 and 128 SHALL be set to appropriate values.
        // 3. LockingEnbabled bit in Locking Feature Descriptor in Level 0 SHALL be set to 0. (v)
        // 4. LifeCycleState column of the Locking SP object in the SP table, SHALL be set to 0x08. (v)
        // 5. a startup of a session to the Locking SP SHALL fail. (v)
        // 6. The PIN value of SID object in the C_PIN table is set to the value of MSID credential.
        // 7. If the Locking SP is in Manufactured state:
        //       a. All the data in the User LBA Range SHALL be cryptographically erased.
        //       b. All the values in DataStore table SHALL be the value in its OFS.
        //       c. All the values in MBR table SHALL be the value in its OFS.
        // 8. If the Locking SP is in Manufactured-Inactive state:
        //       All the data in user LBA range SHALL NOT change.
        // ?  The entire TPer SHALL revert to its OFS.

        //copy MSID to SID ... (6)

        if (G1.b.mAdmSP_Tbl.val[SP_LOCKING_IDX].lifeCycle == manufactured)
        {
#if (_TCG_ == TCG_PYRITE)
    #if (TCG_PYRITE_VER == 1)
            if (mSessionManager.HtSgnAuthority.all == UID_Authority_PSID)
    #endif
                VscBlockErase();
#endif
            // G1.b.mAdmSP_Tbl.val[SP_LOCKING_IDX].lifeCycle = manufactured_inactive;    // (3) (4)

            // clear MBR DS table  (7c)
            TCG_WriteLAA(0x0, 0x0, NULL, 0xF, TCG_TEMP_DS_CLEAR|TCG_TEMP_MBR_CLEAR|TCG_DS_CLEAR|TCG_MBR_CLEAR, TRUE);

            // Revert Locking SP tables (?)
            // TCG_TBL_IN_SYIN
            // Read G2 cTable
            TcgMedia_SyInReadTable(TCG_SYIN_G2, TRUE);

            // TCG_TBL_IN_SYIN
            // Read G2 cTable
            TcgMedia_SyInReadTable(TCG_SYIN_G3, TRUE);

            tcgSiShVar.mTcgStatus = 0;     // Clear Event for Block SID feature
            SingleUser_Update();

            #if CO_SUPPORT_AES
                TcgChangeKey(0);    // for Global Range
                for (U8 j = 1; j <= LOCKING_RANGE_CNT; j++)
                    TcgEraseKey(j); // Erase Key (7a)

                tcgSiShVar.FED_RstCacheRegen = TRUE;

                doBgTrim = TRUE;
            #endif
            // update keys to Key RAM and NAND, no need to check the Transaction State for Revert
            LockingRangeTable_Update();
        }

        // Revert Admin SP tables: copy cTbl to mTbl
        // TCG_TBL_IN_SYIN
        // Read G1 cTable
        TcgMedia_SyInReadTable(TCG_SYIN_G1, TRUE);

        // TCG_TBL_IN_SYIN  // Write All Table to mTable

        TcgMedia_SyInWriteTable(TCG_SYIN_ALL, FALSE);
        TcgSyInTableFlush();

        #if CO_SUPPORT_AES
            if (doBgTrim)
            {
                tcgSiShVar.TrimReq = TRUE;
                doBgTrim = FALSE;
            }
        #endif

        #if TCG_FS_BLOCK_SID_AUTH
            tcgSiShVar.mTcgStatus &= ~(SID_BLOCKED + SID_HW_RESET);    //Clear Events for a successful invocation of the Revert method on AdminSP
        #endif
        Tcg_ResetSessionManager();  //D10-1-1-1-1
        result=STS_SUCCESS;     // STS_SESSION_ABORT;
    }
    else if (invokingUID.all == UID_SP_LOCKING)
    {
        TCG_PRINTF("M_Revert: LockingSP\n");
        //TODO:
        //1. This session remains open.
        //2. if ATA security feature set is not diabled, then bit 1 in word 82 in IDENTIFY DEVICE SHALL be set to 1,
        //   and bit 1 in word 85 and all bits in word 89, 90, 92 and 128 SHALL be set to appropriate values.
        //3. LockingEnbabled bit in Locking Feature Descriptor in Level 0 SHALL be set to 0. (v)
        //4. LifeCycleState column of the Locking SP object in the SP table, SHALL be set to 0x08. (v)
        //5. a startup of a session to the Locking SP SHALL fail. (v)
        //6. x
        //7. If the Locking SP is in Manufactured state:
        //      a. All the data in the User LBA Range SHALL be cryptographically erased.
        //      b. All the values in DataStore table SHALL be the value in its OFS.
        //      c. All the values in MBR table SHALL be the value in its OFS.
        //8. If the Locking SP is in Manufactured-Inactive state:
        //      a. All the data in user LBA range SHALL NOT change.
        //      b. All the values in DataStore table SHALL be the value in its OFS.
        //      c. All the values in the MBR table SHALL be the value in its OFS.
        //?  The SP itself SHALL revert to its OFS.

        if (G1.b.mAdmSP_Tbl.val[SP_LOCKING_IDX].lifeCycle == manufactured)
        {
        #if ((_TCG_ == TCG_PYRITE) && (TCG_PYRITE_VER >= 2))
            //TcgBackup2Buffer();
            VscBlockErase();
        #endif
            G1.b.mAdmSP_Tbl.val[SP_LOCKING_IDX].lifeCycle = manufactured_inactive;    // (3) (4)
            tcgSiShVar.isLockingSPOwned = FALSE;
            //clear MBR table  (7c)
            TCG_WriteLAA(0x0, 0x0, NULL, 0xF, TCG_TEMP_DS_CLEAR|TCG_TEMP_MBR_CLEAR|TCG_DS_CLEAR|TCG_MBR_CLEAR, TRUE);

            //Revert Locking SP tables (?)
            // TCG_TBL_IN_SYIN
            TcgMedia_SyInReadTable(TCG_SYIN_G2, TRUE);

            // TCG_TBL_IN_SYIN
            TcgMedia_SyInReadTable(TCG_SYIN_G3, TRUE);

            #if CO_SUPPORT_AES
                TcgChangeKey(0);
                for (U8 j = 1; j <= LOCKING_RANGE_CNT; j++)
                    TcgEraseKey(j); // Erase Keys (7a)

                tcgSiShVar.FED_RstCacheRegen = TRUE;

                doBgTrim = TRUE;
            #endif

            #if TCG_FS_BLOCK_SID_AUTH
                tcgSiShVar.mTcgStatus &= (SID_BLOCKED + SID_HW_RESET); // Not Clear Events!
            #else
                tcgSiShVar.mTcgStatus = 0;
            #endif

            SingleUser_Update();

            //update keys to Key RAM and NAND, no need to check the Transaction State for Revert
            LockingRangeTable_Update();
            // this session remains open... x ResetSessionManager();  //D10-1-1-1-1

        }

        // TCG_TBL_IN_SYIN
        TcgMedia_SyInWriteTable(TCG_SYIN_ALL, FALSE);
        TcgSyInTableFlush();

        #if CO_SUPPORT_AES
        if (doBgTrim)
        {
            tcgSiShVar.TrimReq = TRUE;
            doBgTrim = FALSE;
        }
        #endif

        #ifdef _TCG_LAB_RESCUE_ONLY
        // to Lock any rd & wr in rescue mode
        U8 i;
        for (i = 0; i <= LOCKING_RANGE_CNT; i++)
        {
            mLockingRangeTable[i].writeLocked = 1;
            mLockingRangeTable[i].readLocked  = 1;
        }
        soutb3(0x5C, 0xFE, 0x46); //!!Watch out, Lock any write and read in _TCG_LAB_RESCUE_ONLY
        #endif

        result = STS_SUCCESS;
    }
    else
        result = STS_INVALID_PARAMETER;

    gDataBuf[iDataBuf++] = TOK_STARTLIST;
    gDataBuf[iDataBuf++] = TOK_ENDLIST;
    gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

    return result;
}

DRAM_CODE U16 Method_Activate(void)
{
#if _TCG_ != TCG_PYRITE
    U64 tmp64;
    U32 nameValue, tmp32, DSTblSize[DSTBL_MAX_NUM];
#endif
    U32 totalsize    = 0;
    U16 result       = 0;
    U16 sgUserRange  = 0;
    U8  errCode      = 0;
    U8  i, tmp8, cnt = 0;

    U8  sgUserCnt = 0;
    U8  sgUserPolicy = 1;    //admin has ownership

    // parameter check
    if (ChkToken() != TOK_STARTLIST)    //test cases 3.1.5
    {
        errCode = 0x10;  result = STS_SESSION_ABORT;  goto MTD_EXIT;
    }

    //retrieve parameter 'DataStoreTblSizes'
    tmp8 = ChkToken();
#if _TCG_ != TCG_PYRITE    //SingleUserMode and Additional DataStore
    if (tmp8 == TOK_STARTNAME)
    {
        if (invokingUID.all != UID_SP_LOCKING)   //cj added for DM test
        {
            errCode = 0x50;  result = STS_INVALID_PARAMETER;    goto MTD_EXIT;
        }

        if (AtomDecoding_Uint((U8*)&nameValue, sizeof(nameValue)) != STS_SUCCESS)
        {
            errCode = 0x20;  result = STS_INVALID_PARAMETER;  goto MTD_EXIT;
        }

        if (nameValue == 0x060000) //'SingleUserSelectionList'
        {
            //mSgUser.cnt=0;
            //mSgUser.policy=0;
            //mSgUser.range=0;

            if (ChkToken() == TOK_STARTLIST)
            { // Locking table objects list
                tmp8 = 0;
                while (ChkToken() != TOK_ENDLIST)
                {
                    iPload--;

                    if (AtomDecoding_Uid2((U8 *)&tmp64) != STS_SUCCESS)
                    {
                        errCode = 0x30; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
                    }
                    TCG_PRINTF("%08x\n", (U32)tmp64);
                    //check if it is in the locking table
                    for (i = tmp8; i < G3.b.mLckLocking_Tbl.hdr.rowCnt; i++)
                    {
                        if (G3.b.mLckLocking_Tbl.val[i].uid == tmp64)
                        {
                            //mSgUser.range[mSgUser.cnt]=i;
                            sgUserRange |= (0x01 << i);
                            sgUserCnt++;
                            tmp8 = i;
                            TCG_PRINTF("i=%02x, cnt=%02x\n", i, sgUserCnt);
                            break;
                        }
                    }

                    if (i >= G3.b.mLckLocking_Tbl.hdr.rowCnt)
                    {
                        if ((G3.b.mLckLocking_Tbl.val[0].uid == tmp64) && ((sgUserRange & 0x01) == 0))
                        {
                            TCG_PRINTF("* %08x\n", (U32)tmp64);
                            sgUserRange |= 0x01;
                            sgUserCnt++;
                            tmp8 = i;
                        }
                        else
                        {
                            errCode = 0x31; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
                        }
                    }
                }
            }
            else
            { // check if entire Locking table
                iPload--;
                if (AtomDecoding_Uid2((U8 *)&tmp64) != STS_SUCCESS)
                {
                    errCode = 0x32;   result = STS_STAY_IN_IF_SEND;     goto MTD_EXIT;
                }

                if (tmp64 != UID_LOCKING)
                {
                    errCode = 0x33;   result = STS_INVALID_PARAMETER;   goto MTD_EXIT;
                }

                sgUserCnt   = LOCKING_RANGE_CNT + 1;
                sgUserRange = 0xffff;   //EntireLocking
                // alexdebug1s(sgUserCnt, EntireLocking);
            }

            if (ChkToken() != TOK_ENDNAME)
            {
                errCode = 0x34; result=STS_INVALID_PARAMETER; goto MTD_EXIT;
            }

            if ((tmp8 = ChkToken()) != TOK_STARTNAME)
                goto CHK_ENDLIST;

            if (AtomDecoding_Uint((U8*)&nameValue, sizeof(nameValue)) != STS_SUCCESS)
            {
                errCode = 0x35; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }
        }

        if (sgUserCnt)
            sgUserPolicy = 0;   //User has ownership

        if (nameValue == 0x060001) //'RangePolicy'
        {
            if (AtomDecoding_Uint(&tmp8, sizeof(tmp8)) != STS_SUCCESS)
            {
                errCode = 0x38; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }

            if (tmp8 == 0)
            {
                if (sgUserCnt != 0) sgUserPolicy = 0;
            }
            else if (tmp8 == 1)
                sgUserPolicy = 1;
            else
            {
                errCode = 0x39; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }

            if (ChkToken() != TOK_ENDNAME)
            {
                errCode = 0x3A; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }

            if ((tmp8=ChkToken()) != TOK_STARTNAME)
                goto CHK_ENDLIST;

            if (AtomDecoding_Uint((U8*)&nameValue, sizeof(nameValue)) != STS_SUCCESS)
            {
                errCode = 0x3B; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }
        }

        //check Additional DataStore Parameter
        if (nameValue == 0x060002) //'DataStoreTblSizes'
        {
            if (ChkToken() != TOK_STARTLIST)
            {
                errCode = 0x21; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }

            while (ChkToken() != TOK_ENDLIST)
            {
                iPload--;

                if (AtomDecoding_Uint((U8*)&tmp32, sizeof(tmp32)) != STS_SUCCESS)
                {
                    errCode = 0x22; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
                }

                // *WCS TFS Item 168907 [Security] Incomplete length check
                if (tmp32 > TCG_DATASTORE_LEN) //size is too large
                {
                    errCode = 0x24; result = STS_INSUFFICIENT_SPACE; goto MTD_EXIT;
                }
                // &WCS TFS Item 168907 [Security] Incomplete length check

                if (cnt >= DSTBL_MAX_NUM)      //too many tables
                {
                    errCode = 0x23; result = STS_INSUFFICIENT_SPACE; goto MTD_EXIT;
                }

                totalsize += tmp32;
                if (totalsize > TCG_DATASTORE_LEN) //size is too large
                {
                    errCode = 0x24; result = STS_INSUFFICIENT_SPACE; goto MTD_EXIT;
                }

                if (tmp32 % DSTBL_ALIGNMENT)   //not aligned
                {
                    errCode = 0x25; result=STS_INVALID_PARAMETER; goto MTD_EXIT;
                }

                DSTblSize[cnt] = tmp32;
                cnt++;
            }

            if (ChkToken() != TOK_ENDNAME)
            {
                errCode = 0x26; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }

            tmp8 = ChkToken();
        }
        else
        {
            errCode = 0x27; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
        }
    }
#endif
CHK_ENDLIST:
    if (tmp8 != TOK_ENDLIST)      //test cases 3.1.5
    {
        errCode = 0x15; result = STS_SESSION_ABORT; goto MTD_EXIT;
    }

    if (ChkToken() != TOK_ENDOFDATA)    //test cases 3.1.5
    {
        errCode = 0x16; result = STS_SESSION_ABORT; goto MTD_EXIT;
    }

    //status list check
    result = ChkMethodStatus();
    if (result != STS_SUCCESS)
    {
        errCode = 0x17; goto MTD_EXIT;
    }

#if 0//CO_SUPPORT_ATA_SECURITY == TRUE
    //TODO: Opal 5.2.1: return fail with a status FAIL if ATA Security is enabled
    if ((pNvmeIfMgr->SecurityMgr.SecurityState != SCU_SEC1)
        && (pNvmeIfMgr->SecurityMgr.SecurityState != SCU_SEC2))
    {
        gDataBuf[iDataBuf++] = TOK_StartList;
        gDataBuf[iDataBuf++] = TOK_EndList;
        gDataBuf[iDataBuf++] = TOK_EndOfData;

        //return STS_FAIL;
        errCode=0x18; result=STS_FAIL; goto MTD_EXIT;
    }
    else
#endif
    {
//      if ((invokingUID.all == UID_SP_Locking) &&
        if (G1.b.mAdmSP_Tbl.val[SP_LOCKING_IDX].lifeCycle == manufactured_inactive)
        {
            //TODO:
            //  1. bit 1 of word 82, bit 1 of word 85 and all bits of word 89, 90, 92, 128 in the IDENTIFY DEVICE
            //     data SHALL be set to all-0.
            //  2. LockingEnabled bit in Locking Feature Descriptor in the Level 0 SHALL be set to 1. (v)
            //  3. LifeCycleState of Locking SP object in the SP table SHALL be set to 0x09. (v)
            //  4. A startup of a session to the Locking SP can succeed. (v)
            //  5. PIN for Admin1 in LockingSP should be set to SID PIN (Application Note)
            //  6. update table to NAND

            // copy SID pin to Admin pin
            MEM_COPY((U8 *)&G3.b.mLckCPin_Tbl.val[0].cPin.cPin_Tag, (U8 *)&G1.b.mAdmCPin_Tbl.val[0].cPin.cPin_Tag ,sizeof(sCPin));

#if _TCG_ != TCG_PYRITE
            mSgUser.cnt = sgUserCnt;
            mSgUser.policy = sgUserPolicy;
            mSgUser.range = sgUserRange;

            DataStore_Setting(cnt, DSTblSize);
            SingleUser_Setting();

            //cjdbg, todo: genkey according to SingleUser count...
            #if CO_SUPPORT_AES
            for (i = 1; i <= LOCKING_RANGE_CNT; i++)
                TcgChangeKey(i);
            #endif
#endif

            #if CO_SUPPORT_KEY_WRAP
            #if CO_SUPPORT_AES
                if (TCG_ACT_IN_OPAL())
                {
                    AplSM_GenKey(WrapKEK, 8);
                #ifdef _TCG_DEBUG
                    WrapKEK[0] = 0x12345678;
                #endif
                    TcgOpalWrapKEK(&mSessionManager.HtChallenge[1], mSessionManager.HtChallenge[0], (U32)UID_AUTHORITY_ADMIN1);
                }
            #endif
            #endif
            tcgSiShVar.FED_RstCacheRegen = TRUE;

            G1.b.mAdmSP_Tbl.val[SP_LOCKING_IDX].lifeCycle = manufactured;     // (3)
            tcgSiShVar.isLockingSPOwned = TRUE;
            // TCG_TBL_IN_SYIN
            TcgMedia_SyInWriteTable(TCG_SYIN_ALL, FALSE);
            TcgSyInTableFlush();

            tcgSiShVar.mTcgStatus |= TCG_ACTIVATED;
        }
        else
        {
            errCode = 0xFF;
        }

        gDataBuf[iDataBuf++] = TOK_STARTLIST;
        gDataBuf[iDataBuf++] = TOK_ENDLIST;
        gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

        result = STS_SUCCESS;
    }

MTD_EXIT:
    TCG_PRINTF("M_Activate: Err=%02X, DSCnt=%02X, SURx=%04X\n",errCode, cnt, mSgUser.range);
    return result;
}

DRAM_CODE U16 Method_Next(void)
{
    U64 where;
    U8 *ptTblObj = NULL;
    BOOL p1Found = FALSE, p2Found = FALSE;

    U16  rowCnt = 0, objSize = 0, result;
    U8   count  = 0, nextCnt = 0;
    U8   iRow, byte;

    //parameter check
    if (ChkToken() != TOK_STARTLIST)    // test cases 3.1.5
        return STS_SESSION_ABORT;

    where = 0x00;

    byte = ChkToken();
    if (byte == TOK_ENDLIST)
        goto END_LIST;

    else if (byte == TOK_STARTNAME)
    {// optional parameters: where / count
        if (AtomDecoding_Uint(&byte, sizeof(byte)) != STS_SUCCESS)
            return STS_INVALID_PARAMETER;

        if (byte == 0x00)
        { // where
            if (AtomDecoding_Uid2((U8*)&where) != STS_SUCCESS)
                return STS_INVALID_PARAMETER;

            if (ChkToken() != TOK_ENDNAME)
                return STS_INVALID_PARAMETER;

            p1Found = TRUE;

            byte = ChkToken();
            if (byte == TOK_STARTNAME) // next option parameter
            {
                if (AtomDecoding_Uint(&byte, sizeof(byte)) != STS_SUCCESS)
                    return STS_INVALID_PARAMETER;
            }
        }

        if (byte == 0x01)
        { // count
             if (AtomDecoding_Uint(&count, sizeof(count)) != STS_SUCCESS)
                 return STS_INVALID_PARAMETER;

            if (ChkToken() != TOK_ENDNAME)
                return STS_INVALID_PARAMETER;

            p2Found = TRUE;

            byte = ChkToken();
        }

        if (byte != TOK_ENDLIST)
            return STS_SESSION_ABORT;
    }
    else //NG within parameters
        return STS_SESSION_ABORT;   //A6-1-5-2-1, STS_INVALID_PARAMETER;

END_LIST:
    if (ChkToken() != TOK_ENDOFDATA)
        return STS_SESSION_ABORT;

    //status list check
    result = ChkMethodStatus();
    if (result != STS_SUCCESS)
        return result;

    //method execution:
    TCG_PRINTF("Method->Next: %08x-%08x %x\n", (U32)(where >> 32), (U32)where, count);

    //FetchTcgTbl(pInvokingTbl, invokingTblSize);

    ptTblObj = (U8 *)(pInvokingTbl + sizeof(sTcgTblHdr) + sizeof(sColPrty) * ((sTcgTblHdr *)pInvokingTbl)->colCnt);
    rowCnt   = ((sTcgTblHdr *)pInvokingTbl)->rowCnt;
    objSize  = ((sTcgTblHdr *)pInvokingTbl)->objSize;

    if (p1Found == FALSE)
    {
        where = *(U64*)ptTblObj;
        iRow = 0;
    }
    else
    { //p1Found==TRUE
        p1Found = FALSE;
        for (iRow = 0; iRow < rowCnt; iRow++)
        {
            if (*(U64 *)ptTblObj == where)
            { // table object is found!
                p1Found = TRUE;

                iRow++;
                ptTblObj += objSize;
                break;
            }
            ptTblObj += objSize;
        }

        if (p1Found == FALSE)
        {
TCG_PRINTF("not found!!\n");
            return STS_INVALID_PARAMETER;
        }
    }

    if (p2Found == FALSE)
        count = (U8)rowCnt;

    U64 tmp64;
    U32 tmp32 = invokingUID.all >>32;

    //prepare payload for response
    gDataBuf[iDataBuf++] = TOK_STARTLIST;
    gDataBuf[iDataBuf++] = TOK_STARTLIST;

    for (; iRow < rowCnt; iRow++)
    {
        tmp64 = *(U64*)ptTblObj;
        if (count)
        {
            if ((U32)(tmp64 >> 32) == tmp32) // some rows might be disabled (ex, DataStoreN)
            {
                AtomEncoding_Int2Byte(ptTblObj, sizeof(U64));
                count--;
            }
        }
        else
            break;

        ptTblObj += objSize;
    }

    gDataBuf[iDataBuf++] = TOK_ENDLIST;
    gDataBuf[iDataBuf++] = TOK_ENDLIST;
    gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

    return STS_SUCCESS;
}

DRAM_CODE U16 Method_RevertSP(void)
{
    //sWrappedKey tmpKey;
    U32 nameValue = 0;
    U16 result;
    U8  data, keepGlobalRangeKey = 0x00, j;

    //TODO:
    //0. If 'KeepGlobalRangeKey' is 1, and Locking GlobalRange is both read-locked and write-locked, fail with FAIL.
    //1. This session SHALL be aborted.
    //2. if ATA security feature set is not diabled, then bit 1 in word 82 in IDENTIFY DEVICE SHALL be set to 1,
    //   and bit 1 in word 85 and all bits in word 89, 90, 92 and 128 SHALL be set to appropriate values.
    //3. LockingEnbabled bit in Locking Feature Descriptor in Level 0 SHALL be set to 0. (v)
    //4. LifeCycleState column of the Locking SP object in the SP table, SHALL be set to 0x08. (v)
    //5. a startup of a session to the Locking SP SHALL fail. (v)
    //6. x
    //7. except GlobalRange (if 'KeepGlobalRangeKey'=1), all of the user ranges SHALL be cryptographically erased.
    //8. Whichever 'KeepGlobalRangeKey' is, all the values in DataStore table SHALL be the value in its OFS.
    //9. Whichever 'KeepGlobalRangeKey' is, all the values in MBR table SHALL be the value in its OFS.
    //?  The SP itself SHALL revert to its OFS.

    //parameter check
    if (ChkToken() != TOK_STARTLIST)    // test cases 3.1.5
        return STS_SESSION_ABORT;

    //retrieve parameter 'KeepGlobalRangeKey'
    data = ChkToken();
#if ((_TCG_ != TCG_PYRITE) || ((_TCG_ == TCG_PYRITE) && (TCG_PYRITE_VER >= 2)))
    if (data == TOK_STARTNAME)
    {
        if (AtomDecoding_Uint((U8*)&nameValue, sizeof(nameValue)) != STS_SUCCESS)
            return STS_INVALID_PARAMETER;

        if (nameValue == 0x060000)
        {
            if (AtomDecoding_Uint(&keepGlobalRangeKey, sizeof(keepGlobalRangeKey)) != STS_SUCCESS)
                return STS_INVALID_PARAMETER;

            if ((keepGlobalRangeKey != 1) && (keepGlobalRangeKey != 0))
                return STS_INVALID_PARAMETER;

            if (keepGlobalRangeKey == 1)
            {
                if (G3.b.mLckLocking_Tbl.val[0].readLocked && G3.b.mLckLocking_Tbl.val[0].writeLocked)
                    return STS_FAIL;    //(0)

                //Nvme_Security_FlushAll();
            }
        }

        if (ChkToken() != TOK_ENDNAME)
            return STS_INVALID_PARAMETER;

        data = ChkToken();
    }
#endif

    if (data != TOK_ENDLIST)            // test cases 3.1.5
        return STS_SESSION_ABORT;

    if (ChkToken() != TOK_ENDOFDATA)    // test cases 3.1.5
        return STS_SESSION_ABORT;

    //status list check
    result = ChkMethodStatus();
    if (result != STS_SUCCESS)
        return result;

    if (mSessionManager.transactionState == TRNSCTN_ACTIVE)
        return STS_SESSION_ABORT;   //no definition in Test Case!!

    TCG_PRINTF("M_RevertSP KeepGlobalRange|%X\n", keepGlobalRangeKey);
#if ((_TCG_ == TCG_PYRITE) && (TCG_PYRITE_VER >= 2))
    if (keepGlobalRangeKey != 1)
        VscBlockErase();
#endif

    // clear MBR table  (9)
    TCG_WriteLAA(0x0, 0x0, NULL, 0xF, TCG_TEMP_DS_CLEAR|TCG_TEMP_MBR_CLEAR|TCG_DS_CLEAR|TCG_MBR_CLEAR, TRUE);

    // Revert Locking SP tables (?)
    // TCG_TBL_IN_SYIN
    TcgMedia_SyInReadTable(TCG_SYIN_G3, TRUE);

    #if CO_SUPPORT_AES
        //Erase Keys (7)
        if (keepGlobalRangeKey != 1)
            TcgChangeKey(0);
        else
        {   //restore key 0
            TcgNoKeyWrap(0);
            // // eDrive is at single user mode, global range should always be at unwrap state
            // //MEM_COPY(smOtfTcgBakData.mRawKey[0].key, G3.b.mWKey[0].key, sizeof(smOtfTcgBakData.mRawKey[0].key));
            // //smOtfTcgBakData.mRawKey[0].state = G3.b.mWKey[0].state;
        }
        for (j = 1; j <= LOCKING_RANGE_CNT; j++)
            TcgEraseKey(j);
    #endif

    // TCG_TBL_IN_SYIN
    TcgMedia_SyInReadTable(TCG_SYIN_G2, TRUE);

    G1.b.mAdmSP_Tbl.val[SP_LOCKING_IDX].lifeCycle = manufactured_inactive;    // (3) (4)
    tcgSiShVar.isLockingSPOwned = FALSE;
    // TCG_TBL_IN_SYIN // Write All mTable
    TcgMedia_SyInWriteTable(TCG_SYIN_ALL, FALSE);
    TcgSyInTableFlush();

    #if CO_SUPPORT_AES
        if (keepGlobalRangeKey != 1)
            tcgSiShVar.FED_RstCacheRegen = TRUE;

        if (keepGlobalRangeKey != 1) // all keys are reset, do Block Erase in background
            tcgSiShVar.TrimReq = TRUE;
    #endif

    #if TCG_FS_BLOCK_SID_AUTH
        tcgSiShVar.mTcgStatus &= (SID_BLOCKED + SID_HW_RESET); //no Clear Events!
    #else
        tcgSiShVar.mTcgStatus = 0;
    #endif

    SingleUser_Update();
    LockingRangeTable_Update();
    //this session is abort by the status code of "STS_SUCCESS_THEN_ABORT"
    // x ResetSessionManager();  //D10-1-1-1-1
    //gDataBuf[iDataBuf++]=TOK_StartList;
    //gDataBuf[iDataBuf++]=TOK_EndList;
    //gDataBuf[iDataBuf++]=TOK_EndOfData;

#ifdef _TCG_LAB_RESCUE_ONLY
    {
        // to Lock any rd & wr in rescue mode
        U8 i;
        for (i = 0; i <= LOCKING_RANGE_CNT; i++)
        {
            mLockingRangeTable[i].writeLocked = 1;
            mLockingRangeTable[i].readLocked  = 1;
        }
        soutb3(0x5C, 0xFE, 0x46); //!!Watch out, Lock any write and read in _TCG_LAB_RESCUE_ONLY
    }
#endif

    return STS_SUCCESS_THEN_ABORT; //??? STS_SESSION_ABORT;   //D10-3-3-1-1
}

//ThisSP.Authenticate()
DRAM_CODE U16 Method_Authenticate(void)
{
    UID64 authority;
    U64 auth0=UID_NULL;
    U32 len = 0;
    U16 result;
    U8  byte, j, *pt = NULL;

    //parameter check
    if (ChkToken() != TOK_STARTLIST)    //test cases 3.1.5
        return STS_SESSION_ABORT;

    //retrieve parameter 'Authority'
    if (AtomDecoding_Uid2(authority.bytes) != STS_SUCCESS)
        return STS_INVALID_PARAMETER;

    byte = ChkToken();
    if (byte == TOK_STARTNAME)
    {
        if (AtomDecoding_Uint(&byte, sizeof(byte)) != STS_SUCCESS)
            return STS_INVALID_PARAMETER;

        if (byte == 0x00)
        {// param: Proof (HostChallenge)
            result = AtomDecoding_ByteHdr(&len);
            if (result == STS_SUCCESS)
            {
                if (len > CPIN_LENGTH)
                    return STS_INVALID_PARAMETER;

                pt = &mCmdPkt->payload[iPload];
                iPload += len;
                byte = ChkToken();
            }
        }

        if (byte != TOK_ENDNAME)
            return STS_INVALID_PARAMETER;

        byte = ChkToken();
    }

    if (byte == TOK_ENDLIST)
        goto END_LIST;
    else  //NG within parameters
        return STS_SESSION_ABORT;   //A6-1-5-2-1, STS_INVALID_PARAMETER;

END_LIST:
    if (ChkToken() != TOK_ENDOFDATA)
        return STS_STAY_IN_IF_SEND;

    //status list check
    result = ChkMethodStatus();
    if (result != STS_SUCCESS)
        return result;

    //method execution:
    // only suuport "Anybody + one authority" in a session
    if (authority.all == UID_AUTHORITY_ANYBODY)
        result = STS_SUCCESS;
    else
    { //authority!=anybody
    #if 1 //check if authority is found and not "IsClass"
        if (mSessionManager.SPID.all == UID_SP_ADMIN)
        {
            for (j = 0; j < G1.b.mAdmAuthority_Tbl.hdr.rowCnt; j++)
            { // row# (4) can be acquired from Table tbl;
                if (authority.all == G1.b.mAdmAuthority_Tbl.val[j].uid)
                {
                    if (G1.b.mAdmAuthority_Tbl.val[j].isClass == TRUE)
                        return STS_INVALID_PARAMETER;   //UID is a class
                    else
                        goto CHECK_SIGN;
                }
            }
            return STS_INVALID_PARAMETER;   //no authority found!
        }
        else
        {
            for (j = 0; j < G3.b.mLckAuthority_Tbl.hdr.rowCnt; j++)
            { // row# (4) can be acquired from Table tbl;
                if (authority.all == G3.b.mLckAuthority_Tbl.val[j].uid)
                {
                    if (G3.b.mLckAuthority_Tbl.val[j].isClass == TRUE)
                        return STS_INVALID_PARAMETER;   //UID is a class
                    else
                        goto CHECK_SIGN;
                }
            }
            return STS_INVALID_PARAMETER;   //no authority found!
        }
    CHECK_SIGN:
    #endif
        auth0 = mSessionManager.HtSgnAuthority.all;     //backup original authority
#if 1 //temperarily marked off for eDrive test ...
        if ((auth0 != UID_AUTHORITY_ANYBODY) && (auth0 != authority.all))
            result = STS_NOT_AUTHORIZED;    //return STS_SUCCESS with result=FALSE
        else
#endif
#if (TCG_FS_PSID == FALSE)  // PSID is not supported!!
        if (authority.all == UID_AUTHORITY_PSID)
            result = STS_NOT_AUTHORIZED;
        else
#endif
#if TCG_FS_BLOCK_SID_AUTH
        if ((tcgSiShVar.mTcgStatus&SID_BLOCKED) && (authority.all == UID_AUTHORITY_SID))
            result = STS_NOT_AUTHORIZED;
        else
#endif
        {
            mSessionManager.HtSgnAuthority.all = authority.all;
            MEM_CLR(mSessionManager.HtChallenge, sizeof(mSessionManager.HtChallenge));
            mSessionManager.HtChallenge[0] = (U8)len;
            MEM_COPY(&mSessionManager.HtChallenge[1], pt, len);
            result = HostSigningAuthorityCheck();
        }
    }

    gDataBuf[iDataBuf++] = TOK_STARTLIST;

    TCG_PRINTF("M_Authenticate: %08X %04X\n",(U32)authority.all,result);

    if (result == STS_SUCCESS)
    {
        gDataBuf[iDataBuf++] = 0x01;   //TRUE;
        #if CO_SUPPORT_AES
        #if CO_SUPPORT_KEY_WRAP
        if (mSessionManager.SPID.all == UID_SP_LOCKING)
        {
            if (TCG_ACT_IN_OPAL())
            {
                TcgOpalUnWrapKEK(&mSessionManager.HtChallenge[1], mSessionManager.HtChallenge[0], mSessionManager.HtSgnAuthority.dw[0]);
            }
            else if (TCG_ACT_IN_ALL_SU())
            {
                Get_KeyWrap_KEK(&mSessionManager.HtChallenge[1], mSessionManager.HtChallenge[0], SingleUserGetRange(mSessionManager.HtSgnAuthority.all), WrapKEK, FALSE);
            }
        }
        #endif
        #endif
    }
    else
    { // failed, restore authority
        mSessionManager.HtSgnAuthority.all = auth0;
        gDataBuf[iDataBuf++] = 0x00;   //FALSE;
    }
    gDataBuf[iDataBuf++] = TOK_ENDLIST;
    gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

    return STS_SUCCESS;
}

DRAM_CODE U16 Method_Random(void)
{
    U32 count, i, tmp[8];
    U16 result;

    //parameter check
    if (ChkToken() != TOK_STARTLIST)    //test cases 3.1.5
        return STS_SESSION_ABORT;

    //retrieve parameter 'Count'
    if (AtomDecoding_Uint((U8*)&count, sizeof(count)) != STS_SUCCESS)
        return STS_INVALID_PARAMETER;

    if (count > 0x20)   // OPAL spec 4.2.6.1 , The TPer SHALL support Count parameter values less than or equal to 32.
        return STS_INVALID_PARAMETER;

    if (count > (U32)(TCG_BUF_LEN - iDataBuf - 11))     //buffersize limitation: F0 82 xx yy F1 F9 F0 00 00 00 F1, iDataBuf=0x38
        return STS_RESPONSE_OVERFLOW;

    if (ChkToken() != TOK_ENDLIST)      //test cases 3.1.5
        return STS_SESSION_ABORT;

    if (ChkToken() != TOK_ENDOFDATA)  //test cases 3.1.5
        return STS_SESSION_ABORT;

    //status list check
    result = ChkMethodStatus();
    if (result != STS_SUCCESS)
        return result;

    if (mSessionManager.transactionState == TRNSCTN_ACTIVE)
        return STS_SESSION_ABORT;   //no definition in Test Case!!

    TCG_PRINTF("Mtd_RND: %X\n", count);

    gDataBuf[iDataBuf++] = TOK_STARTLIST;
    AtomEncoding_ByteHdr(count);

    AplSM_GenKey((U32*)tmp, 8);

    for (i = 0; i < count; i++)
        gDataBuf[iDataBuf++] = ((U8*)tmp)[i];

    gDataBuf[iDataBuf++] = TOK_ENDLIST;
    gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

    return STS_SUCCESS;
}

DRAM_CODE U16 Method_Reactivate(void)
{
    U64 tmp64;
    U32 nameValue, tmp32, DSTblSize[DSTBL_MAX_NUM], totalsize = 0;
    U16 result = 0;
    U16 sgUserRange = 0;
    U8  i, tmp8, dsCnt = 0, bAdmin1PIN = 0, errCode = 0;
    U8  sgUserCnt=0;
    U8  sgUserPolicy=1;    //admin has ownership
    U8  *ptr = NULL;

    //parameter check
    if (ChkToken() != TOK_STARTLIST)    //test cases 3.1.5
    {
        errCode = 0x10; result = STS_SESSION_ABORT; goto MTD_EXIT;
    }

    //retrieve parameter 'DataStoreTblSizes'
    tmp8 = ChkToken();
    if (tmp8 == TOK_STARTNAME)
    {
        if (AtomDecoding_Uint((U8*)&nameValue, sizeof(nameValue)) != STS_SUCCESS)
        {
            errCode = 0x20; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
        }

        if (nameValue == 0x060000) //'SingleUserSelectionList'
        {
            //mSgUser.cnt=0;
            //mSgUser.policy=0;
            //mSgUser.range=0;

            if (ChkToken() == TOK_STARTLIST)
            { // Locking table objects list
                tmp8 = 0;
                while (ChkToken() != TOK_ENDLIST)
                {
                    iPload--;

                    if (AtomDecoding_Uid2((U8 *)&tmp64) != STS_SUCCESS)
                    {
                        errCode=0x30; result=STS_INVALID_PARAMETER; goto MTD_EXIT;
                    }

                    //check if it is in the locking table
                    for (i = tmp8; i < G3.b.mLckLocking_Tbl.hdr.rowCnt; i++)
                    {
                        if (G3.b.mLckLocking_Tbl.val[i].uid == tmp64)
                        {
                            sgUserRange |= (0x01 << i);
                            sgUserCnt++;
                            tmp8 = i;
                            // alexdebug2s(sgUserCnt, i, LckTblObj);
                            break;
                        }
                    }

                    if (i >= G3.b.mLckLocking_Tbl.hdr.rowCnt)
                    {
                        if ((G3.b.mLckLocking_Tbl.val[0].uid == tmp64) && ((sgUserRange & 0x01) == 0) )
                        {
                            TCG_PRINTF("* %08x\n", (U32)tmp64);
                            sgUserRange |= 0x01;
                            sgUserCnt++;
                            tmp8 = i;
                        }
                        else
                        {
                            errCode = 0x31; result=STS_INVALID_PARAMETER; goto MTD_EXIT;
                        }
                    }
                }
            }
            else
            { // check if entire Locking table
                iPload--;
                if (AtomDecoding_Uid2((U8 *)&tmp64) != STS_SUCCESS)
                {
                    errCode = 0x32; result = STS_STAY_IN_IF_SEND; goto MTD_EXIT;
                }

                if (tmp64 != UID_LOCKING)
                {
                    errCode = 0x33; result=STS_INVALID_PARAMETER; goto MTD_EXIT;
                }

                sgUserCnt   = LOCKING_RANGE_CNT + 1;
                sgUserRange = 0xffff;   //EntireLocking
                // alexdebug1s(sgUserCnt,EntireLocking);
            }

            if (ChkToken() != TOK_ENDNAME)
            {
                errCode = 0x34; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }

            if ((tmp8 = ChkToken()) != TOK_STARTNAME)
                goto CHK_ENDLIST;

            if (AtomDecoding_Uint((U8*)&nameValue, sizeof(nameValue)) != STS_SUCCESS)
            {
                errCode = 0x35; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }
        }

        if (sgUserCnt)
            sgUserPolicy = 0;   //User has ownership

        if (nameValue == 0x060001) //'RangePolicy'
        {
            if (AtomDecoding_Uint(&tmp8, sizeof(tmp8)) != STS_SUCCESS)
            {
                errCode = 0x38; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }

            if (tmp8 == 0)
            {
                if (sgUserCnt != 0) sgUserPolicy = 0;
            }
            else if (tmp8 == 1)
                sgUserPolicy = 1;
            else
            {
                errCode = 0x39; result=STS_INVALID_PARAMETER; goto MTD_EXIT;
            }
            // alexdebug1s(sgUserPolicy,policy);

            if (ChkToken() != TOK_ENDNAME)
            {
                errCode = 0x3A; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }

            if ((tmp8 = ChkToken()) != TOK_STARTNAME)
                goto CHK_ENDLIST;

            if (AtomDecoding_Uint((U8*)&nameValue, sizeof(nameValue)) != STS_SUCCESS)
            {
                errCode = 0x3B; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }
        }

        if (nameValue == 0x060002) //'Admin1PIN'
        {
            //if (AtomDecoding_Uint(&tmp8, sizeof(tmp8))!=STS_SUCCESS)
            //{   errCode=0x3C;  result=STS_INVALID_PARAMETER;    goto MTD_EXIT; }

            result = AtomDecoding_ByteHdr(&tmp32);
            if (result == STS_SUCCESS)
            {
                if (tmp32 > CPIN_LENGTH)
                {
                    result  = STS_INVALID_PARAMETER;       //need to check ...
                    errCode = 0x3C;     goto MTD_EXIT;
                }

                bAdmin1PIN = 1;
                MEM_CLR(mSessionManager.HtChallenge, sizeof(mSessionManager.HtChallenge));
                mSessionManager.HtChallenge[0] = (U8)tmp32;
                for (i = 0; i < tmp32; i++)
                    mSessionManager.HtChallenge[i + 1] = mCmdPkt->payload[iPload++];
            }
            else
            {
                errCode = 0x3D; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }

            if (ChkToken() != TOK_ENDNAME)
            {
                errCode = 0x3E; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }

            if ((tmp8 = ChkToken()) != TOK_STARTNAME)
                goto CHK_ENDLIST;

            if (AtomDecoding_Uint((U8*)&nameValue, sizeof(nameValue)) != STS_SUCCESS)
            {
                errCode = 0x3F; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }
        }

        //check Additional DataStore Parameter
        if (nameValue == 0x060003) //'DataStoreTblSizes'
        {
            if (ChkToken() != TOK_STARTLIST)
            {
                errCode = 0x41; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }

            while (ChkToken() != TOK_ENDLIST)
            {
                iPload--;

                if (AtomDecoding_Uint((U8*)&tmp32, sizeof(tmp32)) != STS_SUCCESS)
                {
                    errCode = 0x42; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
                }

                // *WCS TFS Item 168907 [Security] Incomplete length check
                if (tmp32 > TCG_DATASTORE_LEN) //size is too large
                {
                    errCode = 0x24; result = STS_INSUFFICIENT_SPACE; goto MTD_EXIT;
                }
                // &WCS TFS Item 168907 [Security] Incomplete length check\

                if (dsCnt >= DSTBL_MAX_NUM)      //too many tables
                {
                    errCode = 0x43; result = STS_INSUFFICIENT_SPACE; goto MTD_EXIT;
                }

                totalsize += tmp32;
                if (totalsize > TCG_DATASTORE_LEN) //size is too large
                {
                    errCode = 0x44; result = STS_INSUFFICIENT_SPACE; goto MTD_EXIT;
                }

                if (tmp32 % DSTBL_ALIGNMENT)   //not aligned
                {
                    souts("not aligned!");
                    errCode = 0x45; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
                }

                DSTblSize[dsCnt] = tmp32;
                // alexdebugds(tmp32, DSTblSize);
                dsCnt++;
            }

            if (ChkToken() != TOK_ENDNAME)
            {
                errCode = 0x46; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
            }

            tmp8 = ChkToken();
        }
        else
        {
            errCode = 0x47; result = STS_INVALID_PARAMETER; goto MTD_EXIT;
        }
    }

CHK_ENDLIST:
    if (tmp8 != TOK_ENDLIST)      //test cases 3.1.5
    {
        errCode = 0x15; result = STS_SESSION_ABORT; goto MTD_EXIT;
    }

    if (ChkToken() != TOK_ENDOFDATA)    //test cases 3.1.5
    {
        errCode = 0x16; result = STS_SESSION_ABORT; goto MTD_EXIT;
    }

    //status list check
    result = ChkMethodStatus();
    if (result != STS_SUCCESS)
    {
        errCode = 0x17; goto MTD_EXIT;
    }

    if (mSessionManager.transactionState == TRNSCTN_ACTIVE)
    {
        errCode = 0x18; result = STS_SESSION_ABORT; goto MTD_EXIT;
    } //no definition in Test Case!!


    for (i = 0; i <= LOCKING_RANGE_CNT; i++)
    { // return FAIL if any of the locking ranges is enabled
        if (G3.b.mLckLocking_Tbl.val[i].readLockEnabled || G3.b.mLckLocking_Tbl.val[i].writeLockEnabled)
        {
            errCode = 0x19; result = STS_FAIL;  goto MTD_EXIT;
        }
    }

    //Reactivate processing...
    //restore to OFS with some exceptions... C_PIN_Admin1.PIN, RangeStart/RangeLength, K_AES

    // Backup RangeTbl
    ptr = (U8*)gTcgTmpBuf;
    for (i = 0; i <= LOCKING_RANGE_CNT; i++)
    {
        MEM_COPY(ptr, (U8 *)&G3.b.mLckLocking_Tbl.val[i].rangeStart, sizeof(G3.b.mLckLocking_Tbl.val[0].rangeStart));
        ptr +=  sizeof(G3.b.mLckLocking_Tbl.val[0].rangeStart);
        MEM_COPY(ptr, (U8 *)&G3.b.mLckLocking_Tbl.val[i].rangeLength, sizeof(G3.b.mLckLocking_Tbl.val[0].rangeLength));
        ptr +=  sizeof(G3.b.mLckLocking_Tbl.val[0].rangeLength);
    }

    if (!bAdmin1PIN)
    {// Backup sCPin
        MEM_COPY(ptr, (U8 *)&G3.b.mLckCPin_Tbl.val[LCK_CPIN_ADMIN1_IDX].cPin.cPin_Tag, sizeof(sCPin));
        //ptr += sizeof(sCPin);
    }


    // restore mTbl to OFS
    // TCG_TBL_IN_SYIN
    TcgMedia_SyInReadTable(TCG_SYIN_G2, TRUE);
    TcgMedia_SyInReadTable(TCG_SYIN_G3, TRUE);

    // Restore AesKeyTbl
    for (i = 0; i <= LOCKING_RANGE_CNT; i++)
    {
        G3.b.mWKey[i].state = TCG_KEY_UNWRAPPED;
        G3.b.mWKey[i].icv[0] = 0;
        MEM_COPY(G3.b.mWKey[i].DEK.AES_key, smOtfTcgBakData.mRawKey[i].AES_key, sizeof(smOtfTcgBakData.mRawKey[0].AES_key));
        MEM_COPY(G3.b.mWKey[i].DEK.XTS_key, smOtfTcgBakData.mRawKey[i].XTS_key, sizeof(smOtfTcgBakData.mRawKey[0].XTS_key));
        MEM_COPY(G3.b.mWKey[i].DEK.IV, smOtfTcgBakData.mRawKey[i].IV, sizeof(smOtfTcgBakData.mRawKey[0].IV));
    }

    // Restore rangeStart/rangeLength
    ptr = (U8*)gTcgTmpBuf;
    for (i = 0; i <= LOCKING_RANGE_CNT; i++)
    {
        MEM_COPY((U8 *)&G3.b.mLckLocking_Tbl.val[i].rangeStart, ptr, sizeof(G3.b.mLckLocking_Tbl.val[0].rangeStart));
        ptr +=  sizeof(G3.b.mLckLocking_Tbl.val[0].rangeStart);

        MEM_COPY((U8 *)&G3.b.mLckLocking_Tbl.val[i].rangeLength, ptr, sizeof(G3.b.mLckLocking_Tbl.val[0].rangeLength));
        ptr +=  sizeof(G3.b.mLckLocking_Tbl.val[0].rangeLength);
    }


    if (bAdmin1PIN)
    {
        Tcg_GenPBKDF(&mSessionManager.HtChallenge[1], mSessionManager.HtChallenge[0], &G3.b.mLckCPin_Tbl.val[LCK_CPIN_ADMIN1_IDX].cPin);
    }
    else
    {// Backup sCPin
        MEM_COPY((U8 *)&G3.b.mLckCPin_Tbl.val[LCK_CPIN_ADMIN1_IDX].cPin.cPin_Tag, ptr, sizeof(sCPin));
        //ptr += sizeof(sCPin);
    }

    mSgUser.cnt=sgUserCnt;
    mSgUser.policy=sgUserPolicy;
    mSgUser.range=sgUserRange;

    DataStore_Setting(dsCnt, DSTblSize);    //update group2
    SingleUser_Setting();                   //update group2/group3

    // TCG_TBL_IN_SYIN
    TcgMedia_SyInWriteTable(TCG_SYIN_G2, FALSE);
    TcgMedia_SyInWriteTable(TCG_SYIN_G3, FALSE);
    TcgSyInTableFlush();

    // cj: TcgStatus should keep the same, mTcgStatus = 0;
    LockingRangeTable_Update();

    //gDataBuf[iDataBuf++]=TOK_StartList;
    //gDataBuf[iDataBuf++]=TOK_EndList;
    //gDataBuf[iDataBuf++]=TOK_EndOfData;

    result = STS_SUCCESS_THEN_ABORT;

MTD_EXIT:
    TCG_PRINTF("M-Reactive: ec=%x, SURx=%x, DSCnt=%x\n", errCode, mSgUser.range, dsCnt); //Method->Reactivate

    return result;
}

#if CO_SUPPORT_AES
DRAM_CODE U16 Method_GenKey(void)
{
    U16 result;
    U8 keyNo=0xff;

    //parameter check
    if (ChkToken() != TOK_STARTLIST)    //test cases 3.1.5
        return STS_SESSION_ABORT;

    if (ChkToken() != TOK_ENDLIST)      //test cases 3.1.5
        return STS_SESSION_ABORT;

    if (ChkToken() != TOK_ENDOFDATA)    //test cases 3.1.5
        return STS_SESSION_ABORT;

    //status list check
    result = ChkMethodStatus();
    if (result != STS_SUCCESS)
        return result;

    //check the key range (invoking UID) and update key
    switch (invokingUID.all)
    {
        case UID_K_AES_256_GRANGE_KEY:
            keyNo = 0;
            break;
        default:
            keyNo = (U8)invokingUID.all; // - ((U8)UID_K_AES_256_Range1_Key - 1);
            break;
    }

    if (keyNo <= LOCKING_RANGE_CNT)
    {
        TCG_PRINTF("M_GenKey: %X\n", keyNo);
        TcgChangeKey(keyNo);

        //update keys to Key RAM and NAND
        if (mSessionManager.transactionState == TRNSCTN_IDLE)
        {
            #if CO_SUPPORT_KEY_WRAP
                if (TCG_ACT_IN_OPAL() || TCG_ACT_IN_ALL_SU())
                {
                    TcgUpdateWKey(keyNo); // determine if wrap new key or not
                    TcgUpdateRawKey(keyNo);
                }
            #endif

            // TCG_TBL_IN_SYIN
            TcgMedia_SyInWriteTable(TCG_SYIN_G3, FALSE);
            TcgSyInTableFlush();

            TCGOTHER_InitAesKeyRng(NULL);
            tcgSiShVar.FED_RstCacheRegen = TRUE;
        }
        else
        {
            #if CO_SUPPORT_KEY_WRAP
                if (TCG_ACT_IN_OPAL() || TCG_ACT_IN_ALL_SU())
                {
                    gRawKeyUpdate      = TRUE;
                    gRawKeyUpdateRange = (U32)keyNo;
                }
            #endif

            G3MtableChanged = TRUE;
            bKeyChanged = TRUE;
        }
        result = STS_SUCCESS;
    }
    else
        result = STS_INVALID_PARAMETER;

    gDataBuf[iDataBuf++] = TOK_STARTLIST;
    gDataBuf[iDataBuf++] = TOK_ENDLIST;
    gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

    //TODO: inform the kernel to update AES key setting if not in Transaction state
    return result;
}

DRAM_CODE U16 Method_Erase(void)
{
    U64 tmp64;
    U16 result;
    U8 range = 0xFF, i;

    //D_PRINTF("M_Erase\n");

    //parameter check
    if (ChkToken() != TOK_STARTLIST)    //test cases 3.1.5
        return STS_SESSION_ABORT;

    if (ChkToken() != TOK_ENDLIST)      //test cases 3.1.5
        return STS_SESSION_ABORT;

    if (ChkToken() != TOK_ENDOFDATA)    //test cases 3.1.5
        return STS_SESSION_ABORT;

    //status list check
    result = ChkMethodStatus();
    if (result != STS_SUCCESS)
        return result;

    //cjdbg: need to check if singleuser mode or not?
    //get the locking range (invoking UID)
    if (invokingUID.all == UID_LOCKING_GRANGE)
        range = 0;
    else
        range = (U8)invokingUID.all;

    if (range <= LOCKING_RANGE_CNT)
    {
        TCG_PRINTF("M_Erase: rng=%X\n",range);
        TcgChangeKey(range);
        G3.b.mLckLocking_Tbl.val[range].readLockEnabled  = 0x00;
        G3.b.mLckLocking_Tbl.val[range].writeLockEnabled = 0x00;
        G3.b.mLckLocking_Tbl.val[range].readLocked       = 0x00;
        G3.b.mLckLocking_Tbl.val[range].writeLocked      = 0x00;

        //search for corresponding CPIN
        tmp64 = UID_CPIN_USER1 + range;
        for (i = 0; i < G3.b.mLckCPin_Tbl.hdr.rowCnt; i++)
        {
            if (tmp64 == G3.b.mLckCPin_Tbl.val[i].uid)
            {
                MEM_CLR(&G3.b.mLckCPin_Tbl.val[i].cPin.cPin_Tag, sizeof(sCPin));
                G3.b.mLckCPin_Tbl.val[i].tries = 0;
                break;
            }
        }
    }
    else
        result = STS_INVALID_PARAMETER;

    //update keys to Key RAM and NAND
    if (mSessionManager.transactionState == TRNSCTN_IDLE)
    {
        // TCG_TBL_IN_SYIN
        TcgMedia_SyInWriteTable(TCG_SYIN_G3, FALSE);
        TcgSyInTableFlush();

        //update key and range
        LockingRangeTable_Update();

        tcgSiShVar.FED_RstCacheRegen = TRUE;
    }
    else
    {
        G3MtableChanged = TRUE;
        bKeyChanged = TRUE;
    }

    gDataBuf[iDataBuf++] = TOK_STARTLIST;
    gDataBuf[iDataBuf++] = TOK_ENDLIST;
    gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

    return result;
}
#endif

DRAM_CODE U16 Method_Get(void)
{
    U64 tmp64;
    U32 startCol = 0, endCol = 0xffffffff, maxCol = 0;
    U32 startRow = 0, endRow = 0xffffffff, i32 = 0, maxRow = 0;
    U32 colSize, tblKind;
    sColPrty *ptColPty = NULL;
    U8 *ptTblObj = NULL;

    U16 result;
    U16 rowCnt = 0, colCnt = 0, objSize = 0;
    U8  nameValue = 0, dataType, byte;  //boolExprCnt

    //retrieve the start/end column from the payload first...
    if (ChkToken() != TOK_STARTLIST)
        return STS_SESSION_ABORT;
    if (ChkToken() != TOK_STARTLIST)
       return STS_SESSION_ABORT;

    if ((invokingUID.dw[1] & 0xfffffff0) == (UID_DATASTORETYPE >> 32))
    {
        tblKind  = TBL_K_BYTE;
        startCol = ((invokingUID.all >> 32) & 0xff) - 1;
        maxRow   = mDataStoreAddr[startCol].length - 1;
    }
    else if (invokingUID.all == UID_MBR)
    {
        tblKind = TBL_K_BYTE;
        maxRow  = TCG_MBR_LEN - 1;
    }
    else
        tblKind = TBL_K_OBJECT;

    //Named Value: Table (0x00), startRow (0x01), endRow (0x02), startCol (0x03), endCol (0x04)

    byte = ChkToken();
    if (byte == TOK_STARTNAME)
    { //retrieve start/end column parameters

        if (tblKind == TBL_K_OBJECT)
        { //Object Table, retrieve startCol or endCol only
            if (AtomDecoding_Uint(&nameValue, sizeof(nameValue)) != STS_SUCCESS)
                return STS_INVALID_PARAMETER;

            if (nameValue == 0x03) //startCol
            {
                if (AtomDecoding_Uint((U8*)&startCol, sizeof(startCol)) != STS_SUCCESS)
                    return STS_INVALID_PARAMETER;

                if (ChkToken() != TOK_ENDNAME)
                    return STS_INVALID_PARAMETER;

                byte = ChkToken();
                if (byte == TOK_ENDLIST) // no more parameters
                    goto END_LIST;
                else if (byte != TOK_STARTNAME)
                    return STS_SESSION_ABORT;   //A6-1-5-2-1    //STS_INVALID_PARAMETER;

                if (AtomDecoding_Uint(&nameValue, sizeof(nameValue)) != STS_SUCCESS)
                    return STS_INVALID_PARAMETER;
            }

            if (nameValue == 0x04) //endCol
            {
                if (AtomDecoding_Uint((U8*)&endCol, sizeof(endCol)) != STS_SUCCESS)
                    return STS_INVALID_PARAMETER;

                if (ChkToken() != TOK_ENDNAME)
                    return STS_INVALID_PARAMETER;

                byte = ChkToken();
                goto END_LIST;
            }
            else
                return STS_INVALID_PARAMETER;
        }
        else
        { //retrieve startRow or endRow only
            if (AtomDecoding_Uint(&nameValue, sizeof(nameValue)) != STS_SUCCESS)
                return STS_INVALID_PARAMETER;

            if (nameValue == 0x01) //startRow
            {
                if (AtomDecoding_Uint((U8*)&startRow, sizeof(startRow)) != STS_SUCCESS)
                    return STS_INVALID_PARAMETER;

                if (ChkToken() != TOK_ENDNAME)
                    return STS_INVALID_PARAMETER;

                byte = ChkToken();
                if (byte == TOK_ENDLIST) //no more parameters
                    goto END_LIST;
                else if (byte != TOK_STARTNAME)
                    return STS_SESSION_ABORT;   //A6-1-5-2-1, STS_INVALID_PARAMETER;

                if (AtomDecoding_Uint(&nameValue, sizeof(nameValue)) != STS_SUCCESS)
                    return STS_INVALID_PARAMETER;
            }

            if (nameValue == 0x02) //endRow
            {
                if (AtomDecoding_Uint((U8*)&endRow, sizeof(endRow)) != STS_SUCCESS)
                    return STS_INVALID_PARAMETER;

                //TODO: check max row value ...

                if (ChkToken() != TOK_ENDNAME)
                    return STS_INVALID_PARAMETER;

                byte = ChkToken();
                    goto END_LIST;
            }
            else
                return STS_INVALID_PARAMETER;

            //if (endRow > rowSize) return zNG;
        }
    }

END_LIST:
    if ((byte         != TOK_ENDLIST)
       || (ChkToken() != TOK_ENDLIST)
       || (ChkToken() != TOK_ENDOFDATA))
        return STS_SESSION_ABORT;

    //FetchTcgTbl(pInvokingTbl, invokingTblSize);

    colCnt   = ((sTcgTblHdr *)pInvokingTbl)->colCnt;
    maxCol   = ((sTcgTblHdr *)pInvokingTbl)->maxCol;
    rowCnt   = ((sTcgTblHdr *)pInvokingTbl)->rowCnt;
    objSize  = ((sTcgTblHdr *)pInvokingTbl)->objSize;

    ptColPty = (sColPrty*)((U8*)pInvokingTbl + sizeof(sTcgTblHdr));
    ptTblObj = (U8*)ptColPty + sizeof(sColPrty) * colCnt;

    if (tblKind == TBL_K_OBJECT)
    {
        if (endCol == 0xffffffff) //no end parameters
            endCol = maxCol;

        if (endCol < startCol)
            return STS_INVALID_PARAMETER;

        if (endCol > maxCol)
            return STS_INVALID_PARAMETER;
    }
    else
    {
        if (endRow == 0xffffffff)
            endRow = maxRow;

        if (endRow < startRow)
            return STS_INVALID_PARAMETER;

        if (endRow > maxRow)
            return STS_INVALID_PARAMETER;

        //check if row size is over the buffer length,  F0 82 xx yy F1 F9 F0 00 00 00 F1, , iDataBuf=0x38
        if ((endRow - startRow + 1) > (U32)(TCG_BUF_LEN - iDataBuf - 11))
            return STS_RESPONSE_OVERFLOW;
    }

    //status list check
    result = ChkMethodStatus();
    if (result != STS_SUCCESS)
        return result;

    //method execution
    //prepare payload for response
    gDataBuf[iDataBuf++] = TOK_STARTLIST;

    if (tblKind == TBL_K_OBJECT)
    {
        U32 iRow, iCol, iList;

        TCG_PRINTF("M_Get sCol|%2X eCol|%2X\n", startCol , endCol);
        gDataBuf[iDataBuf++] = TOK_STARTLIST;

        for (iRow = 0; iRow < rowCnt; iRow++)
        {
            tmp64 = *((U64 *)ptTblObj);
            if (tmp64 == invokingUID.all)
            { //the table object is found!
                for (iCol = 0; iCol < colCnt;)
                {
                    if ((ptColPty->colNo) >= startCol && (ptColPty->colNo) <= endCol)
                    {
                        if (AceColumnsChk(ptColPty->colNo) == zOK) //check ACE columns first
                        {
                            gDataBuf[iDataBuf++] = TOK_STARTNAME;
                            AtomEncoding_Integer((U8*)&ptColPty->colNo, sizeof(ptColPty->colNo));

                            dataType = ptColPty->colType;
                            colSize  = ptColPty->size;
                            if (dataType == UID_TYPE)
                            {
                                AtomEncoding_Int2Byte(ptTblObj, colSize);
                            }
                            else if (dataType == FBYTE_TYPE)
                            {
                                AtomEncoding_ByteSeq(ptTblObj, colSize);
                            }
                            else if (dataType == VALUE_TYPE)
                            {
                                AtomEncoding_Integer(ptTblObj, colSize);
                            }
                            else if (dataType == VBYTE_TYPE)   // MSID_CPIN
                            {
                                sCPin *pCPIN;
                                ASSERT(invokingUID.all == UID_CPIN_MSID);
                                pCPIN = (sCPin*)ptTblObj;
                                AtomEncoding_ByteHdr(CPIN_MSID_LEN); //Get MSID lengh
                                for (i32 = 0; i32 < CPIN_MSID_LEN; i32++)
                                {
                                    gDataBuf[iDataBuf++] = pCPIN->cPin_val[i32];
                                }
                            }
                            else if (dataType == LIST_TYPE)
                            {   //TODO: how to deal with "BooleanExpr?
                                colSize = *ptTblObj;     //List sequence, check table cell[0]
                                gDataBuf[iDataBuf++] = TOK_STARTLIST;
                                for (i32 = 1; i32 <= colSize; i32++)
                                    gDataBuf[iDataBuf++] = ptTblObj[i32];
                                gDataBuf[iDataBuf++] = TOK_ENDLIST;
                            }
                            else if (dataType == STRING_TYPE)
                            {
                                for (i32 = 0; i32 < colSize; i32++)
                                {
                                    if (*(ptTblObj + i32) == 0x00)
                                    {//string end '\0'
                                        colSize = i32;
                                        break;
                                    }
                                }

                                AtomEncoding_ByteSeq(ptTblObj, colSize);
                            }
                            else if (dataType == STRINGLIST_TYPE)
                            {
                                //TODO: need to deal with more than one list ...
                                gDataBuf[iDataBuf++] = TOK_STARTLIST;
                                for (i32 = 0; i32 < colSize; i32++)
                                {
                                    if (*(ptTblObj + i32) == 0x00)
                                    {//string end '\0'
                                        colSize = i32;
                                        break;
                                    }
                                }

                                AtomEncoding_ByteSeq(ptTblObj, colSize);
                                gDataBuf[iDataBuf++] = TOK_ENDLIST;
                            }
                            else if (dataType == UIDLIST_TYPE)
                            { //mainly for "BooleanExpr"
                                colSize = sizeof(U64);
                                gDataBuf[iDataBuf++] = TOK_STARTLIST;

                                //place half-UID first (Authority_object_ref), get 1st UID
                                gDataBuf[iDataBuf++] = TOK_STARTNAME;

                                tmp64 = UID_CT_AUTHORITY_OBJECT_REF;
                                AtomEncoding_Int2Byte((U8*)&tmp64, 4);
                                AtomEncoding_Int2Byte(ptTblObj, colSize);
                                gDataBuf[iDataBuf++] = TOK_ENDNAME;

                                //get next UID
                                U32 boolExpCnt;
                                if (mSessionManager.SPID.all == UID_SP_ADMIN)
                                    boolExpCnt = ADM_ACE_BOOLEXPR_CNT;
                                else
                                    boolExpCnt = LCK_ACE_BOOLEXPR_CNT;
                                for (iList = 1; iList < boolExpCnt; iList++)
                                {
                                    //check if next UID exists or not
                                    tmp64 = *((U64 *)(ptTblObj + colSize * iList));
                                    if (tmp64)
                                    {
                                        gDataBuf[iDataBuf++] = TOK_STARTNAME;
                                        tmp64 = UID_CT_AUTHORITY_OBJECT_REF;
                                        AtomEncoding_Int2Byte((U8*)&tmp64, 4);
                                        AtomEncoding_Int2Byte(ptTblObj + colSize * iList, colSize);
                                        gDataBuf[iDataBuf++] = TOK_ENDNAME;

                                        gDataBuf[iDataBuf++] = TOK_STARTNAME;
                                        tmp64 = UID_CT_BOOLEAN_ACE;
                                        AtomEncoding_Int2Byte((U8*)&tmp64, 4);
                                        gDataBuf[iDataBuf++] = 0x01; //"OR"
                                        gDataBuf[iDataBuf++] = TOK_ENDNAME;
                                    }
                                    else
                                        break;
                                }
                                gDataBuf[iDataBuf++] = TOK_ENDLIST;
                            }
                            else if (dataType == UID2_TYPE)
                            { // UID list, for LockingInfo_SingleUserRange

                                colSize = 8;
                                tmp64 = *((U64 *)ptTblObj);
                                if (tmp64 == UID_LOCKING)
                                { //EntireLocking
                                    AtomEncoding_Int2Byte(ptTblObj, colSize);
                                }
                                else
                                { //UID list or Empty list, get next UID
                                    gDataBuf[iDataBuf++] = TOK_STARTLIST;

                                    for (iList = 0; iList <= LOCKING_RANGE_CNT; iList++)
                                    {
                                        //check if next UID exists or not
                                        tmp64 = *((U64 *)(ptTblObj + colSize * iList));
                                        if (tmp64)
                                        {
                                            AtomEncoding_Int2Byte((U8*)&tmp64, colSize);
                                        }
                                        else
                                            break;
                                    }
                                    gDataBuf[iDataBuf++] = TOK_ENDLIST;
                                }
                            }
                            gDataBuf[iDataBuf++] = TOK_ENDNAME;
                        }
                    }
                    else if ((ptColPty->colNo) > endCol)
                        break;

                    iCol++;
                    ptTblObj += ptColPty->size;    // next table cell (column)
                    ++ptColPty;                    // next colPty
                }

                break;
            }
            else
                ptTblObj += objSize;
        }

        gDataBuf[iDataBuf++] = TOK_ENDLIST;
    }
    else //if (tblKind == Byte)
    {
        TCG_PRINTF("M_Get sRow|%X eRow|%X\n", startRow, endRow);
        if (invokingUID.all != UID_MBR)
        {
            // alexdebug2ds(startCol, mDataStoreAddr[startCol].offset, idx__offset);

            //encode Atom Token...
            AtomEncoding_ByteHdr(endRow - startRow + 1);    //gDataBuf[iDataBuf]
            {
                U32 rdptr;
                U32 rlen, testLoop;

                rlen = endRow - startRow + 1;              //rlen = wr remain length
                if (rlen > TCG_BUF_LEN)
                {
                    return STS_INVALID_PARAMETER;
                }

                rdptr = startRow;         //rd point
                if (rlen > 0)
                {
                    U32 laaS, laaE, laaCnt, offset, laaSearch;
                    U16 bufCpyCnt;
                    U8  error = TCG_RDSTATE_SUCESS;
                    U8 *dest=(U8 *)gTcgTmpBuf;

                    laaS   = (rdptr / CAU_SIZE) + TCG_DS_START_LAA_IDX;
                    laaE   = ((rdptr + rlen) / CAU_SIZE) + TCG_DS_START_LAA_IDX;
                    laaCnt   = laaE - laaS + 1;
                    offset   = rdptr % CAU_SIZE;

                    ASSERT(laaCnt <= 32);

                    uint64_t dsBmp = smSysInfoM7->d.Security.d.TcgMbrDsBmp[(laaS >> 5)+1];
                    dsBmp <<= 32;
                    dsBmp |= smSysInfoM7->d.Security.d.TcgMbrDsBmp[laaS >> 5];

                    dsBmp = dsBmp >> (laaS & 0x1F);

                    if (mSessionManager.transactionState == TRNSCTN_ACTIVE)
                    {
                        dsBmp = ~dsBmp;
                    }

                    MEM_SET((U8*)gTcgTmpBuf, 0x00, laaCnt * CAU_SIZE);

                    TCG_ReadLAA(laaS, laaCnt, (U8*)gTcgTmpBuf, (uint32_t)dsBmp, 0, TRUE);

                    TCG_PRINTF("laaS|%X, laaE|%X, laaCnt|%X, offset|%X\n", laaS, laaE, laaCnt, offset);

                    MEM_COPY(&gDataBuf[iDataBuf], &dest[offset], rlen);

                    iDataBuf += rlen;
                }
            }
        }
        else
        {
            U32 rdptr;
            U32 rlen, testLoop;

            rlen = endRow - startRow + 1;              //rlen = wr remain length
            if (rlen > TCG_BUF_LEN)
            {
                return STS_INVALID_PARAMETER;
            }

            if (rlen <= 15) //Short Atom, length=0~15
                gDataBuf[iDataBuf++] = 0xA0 + (U8)rlen;
            else if (rlen <= 2047)
            { //Medium Atom
                gDataBuf[iDataBuf++] = 0xD0 + HiByte(LoWord(rlen));
                gDataBuf[iDataBuf++] = LoByte(LoWord(rlen));
            }
            else
            { //Long Atom
                gDataBuf[iDataBuf++] = 0xE2;
                gDataBuf[iDataBuf++] = LoByte(HiWord(rlen));
                gDataBuf[iDataBuf++] = HiByte(LoWord(rlen));
                gDataBuf[iDataBuf++] = LoByte(LoWord(rlen));
            }

            rdptr = startRow;         //rd point
            if (rlen > 0)
            {
                U32 laaS, laaE, laaCnt, offset, laaSearch;
                U16 bufCpyCnt;
                U8  error = TCG_RDSTATE_SUCESS;
                U8 *dest=(U8 *)gTcgTmpBuf;

#if 1
                laaS   =  rdptr / CAU_SIZE;
                laaE   = (rdptr + rlen) / CAU_SIZE;
                laaCnt   = laaE - laaS + 1;
                offset   = rdptr % CAU_SIZE;

                ASSERT(laaCnt <= 32);

                uint64_t mbrBmp = smSysInfoM7->d.Security.d.TcgMbrDsBmp[(laaS >> 5)+1];
                mbrBmp <<= 32;
                mbrBmp |= smSysInfoM7->d.Security.d.TcgMbrDsBmp[laaS >> 5];

                mbrBmp = mbrBmp >> (laaS & 0x1F);

                if (mSessionManager.transactionState == TRNSCTN_ACTIVE)
                {
                    mbrBmp = ~mbrBmp;
                }

                MEM_SET((U8*)gTcgTmpBuf, 0x00, laaCnt * CAU_SIZE);

                TCG_ReadLAA(laaS, laaCnt, (U8*)gTcgTmpBuf, (uint32_t)mbrBmp, 0, TRUE);

                TCG_PRINTF("laaS|%X, laaE|%X, laaCnt|%X, offset|%X\n", laaS, laaE, laaCnt, offset);
#endif
                MEM_COPY(&gDataBuf[iDataBuf], &dest[offset], rlen);

                iDataBuf += rlen;
            }
        }
    }

    gDataBuf[iDataBuf++] = TOK_ENDLIST;
    gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

    return STS_SUCCESS;
}

DRAM_CODE Error_t TCGOTHER_InitAesKeyRng(MsgTcgOther_t* pTcgMsg)
{
    TCG_PRINTF("%s\n", __FUNCTION__);
    sRawKey gAesKey = {0};
    U32 ii, rng, mode;
    Status_t status; 

    if (tcgSiShVar.mTcgStatus & TCG_TBL_ERR) return cEcError;

    for (ii = 0; ii <= LOCKING_RANGE_CNT; ii++)
    {
        rng = mLockingRangeTable[ii].rangeNo;
        AplSM_MAESKeySetting(ii, smOtfTcgBakData.mRawKey[rng].AES_key, smOtfTcgBakData.mRawKey[rng].XTS_key, smOtfTcgBakData.mRawKey[rng].IV);
        if (rng == 0) // global range
            break;
    }

    for (ii = 0; ii <= LOCKING_RANGE_CNT; ii++)
    {
        mode = mLockingRangeTable[ii].writeLocked + (mLockingRangeTable[ii].readLocked << 1);

        if (mLockingRangeTable[ii].rangeNo)
        {
            AplSM_MAESRangeSetting(ii, mLockingRangeTable[ii].rangeStart, mLockingRangeTable[ii].blkcnt);
        }
        else
        { // global range
            AplSM_MAESRangeSetting(ii, 0x0080000000000000, 0xFFFFFFFFFFFFFFFF);
            break;
        }
    }

    HalNvme_QArbEnable(false);
    if(gRangeCnt == 0)
    {
        status = BcmErom_MaesSetRangeRecord(cRangeRecordEnable, cRangeRecordEnable);
        if (status != cStatusSuccess)
        {
            Debug_Log(cLogHost, cLogInfo, ("BcmErom_MaesSetRangeRecord ret:%d\n", status));
        }
    }
    else
    {
        status = BcmErom_MaesSetRangeRecord(cRangeRecordEnable, cRangeRecordDisable);
        if (status != cStatusSuccess)
        {
            Debug_Log(cLogHost, cLogInfo, ("BcmErom_MaesSetRangeRecord ret:%d\n", status));
        }
    }
        
    status = BcmErom_MaesFlushRangeRecord();
    if (status != cStatusSuccess)
    {
        TCG_PRINTF("BcmErom_MaesFlushRangeRecord ret|%d\n", status);
    }
    status = BcmErom_MaesSoftReset();
    if (status != cStatusSuccess)
    {
        TCG_PRINTF("BcmErom_MaesSoftReset ret|%d\n", status);
    }
    HalNvme_QArbEnable(true);

    return cEcNoError;
}

DRAM_CODE void SingleUser_Setting(void)
{
    U16 row, k = 0;
    U8 i, step;

    TCG_PRINTF("SG_Setting: %x, %x, %04x\n", mSgUser.cnt, mSgUser.policy, mSgUser.range);

    if (mSgUser.cnt != 0)
    {
        if (mSgUser.range & 0x01)
        { //GlobalRange -> SingerUser
            //1. update AccessCtrl table
            for (row = 0; row<sizeof(G2.b.mLckAxsCtrl_Tbl.ace)/sizeof(sAxsCtrl_TblObj); row++)
            { // add ACE_Locking_GRange_Erase.Set() method
                if (G2.b.mLckAxsCtrl_Tbl.ace[row].invID == UID_ACE_LOCKING_GRANGE_ERASE)
                {
                    if (G2.b.mLckAxsCtrl_Tbl.ace[row].mtdID == ~UID_METHODID_GET)
                    {
                        G2.b.mLckAxsCtrl_Tbl.ace[row].mtdID = UID_METHODID_GET;
                    }
                    else if (G2.b.mLckAxsCtrl_Tbl.ace[row].mtdID == ~UID_METHODID_SET)
                    {
                        G2.b.mLckAxsCtrl_Tbl.ace[row].mtdID = UID_METHODID_SET;
                        break;
                    }
                }
            }

            for (row = 0; row < sizeof(G2.b.mLckAxsCtrl_Tbl.authority) / sizeof(sAxsCtrl_TblObj); row++)
            { // modify User1.Set() ACL
                if ((G2.b.mLckAxsCtrl_Tbl.authority[row].invID == UID_AUTHORITY_USER1) && (G2.b.mLckAxsCtrl_Tbl.authority[row].mtdID == UID_METHODID_SET))
                {
                    G2.b.mLckAxsCtrl_Tbl.authority[row].acl[0] = UID_ACE_USER1_SET_COMMONNAME;
                    G2.b.mLckAxsCtrl_Tbl.authority[row].acl[1] = 0;
                    G2.b.mLckAxsCtrl_Tbl.authority[row].acl[2] = 0;
                    G2.b.mLckAxsCtrl_Tbl.authority[row].acl[3] = 0;
                    break;
                }
            }
            for (row = 0; row<sizeof(G2.b.mLckAxsCtrl_Tbl.cpin) / sizeof(sAxsCtrl_TblObj); row++)
            { // modify C_PIN_User1.Get() ACL
                if ((G2.b.mLckAxsCtrl_Tbl.cpin[row].invID == UID_CPIN_USER1) && (G2.b.mLckAxsCtrl_Tbl.cpin[row].mtdID == UID_METHODID_GET))
                {
                    G2.b.mLckAxsCtrl_Tbl.cpin[row].acl[0] = UID_ACE_CPIN_ANYBODY_GET_NOPIN;
                    G2.b.mLckAxsCtrl_Tbl.cpin[row].acl[1] = 0;
                    G2.b.mLckAxsCtrl_Tbl.cpin[row].acl[2] = 0;
                    G2.b.mLckAxsCtrl_Tbl.cpin[row].acl[3] = 0;
                    break;
                }
            }
            for (row = 0; row<sizeof(G2.b.mLckAxsCtrl_Tbl.lcking) / sizeof(sAxsCtrl_TblObj); row++)
            {
                if (G2.b.mLckAxsCtrl_Tbl.lcking[row].invID == UID_LOCKING_GRANGE)
                { // modify Locking_GRange.Set() ACL
                    if (G2.b.mLckAxsCtrl_Tbl.lcking[row].mtdID == UID_METHODID_SET)
                    {
                        if (mSgUser.policy)
                        {
                            G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[0] = UID_ACE_LOCKING_GRANGE_SET_READTOLOR;
                            G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[1] = UID_ACE_ADMINS_SET_COMMONNAME;
                            G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[2] = 0;
                            G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[3] = 0;
                        }
                        else
                        {
                            G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[0] = UID_ACE_LOCKING_GRANGE_SET_READTOLOR;
                            G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[1] = UID_ACE_USER1_SET_COMMONNAME;
                            G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[2] = 0;
                            G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[3] = 0;
                        }
                    }
                    else if (G2.b.mLckAxsCtrl_Tbl.lcking[row].mtdID == ~UID_METHODID_ERASE)
                    { // add GRange.Erase
                        G2.b.mLckAxsCtrl_Tbl.lcking[row].mtdID = UID_METHODID_ERASE;
                        break;
                    }
                }
            }

            //2. update ACE table, need to follow the row sequence...
            step = 0;
            for (row = 0; row < G3.b.mLckACE_Tbl.hdr.rowCnt; row++)
            { //modify
                if (step == 0)
                {
                    if (G3.b.mLckACE_Tbl.val[row].uid == UID_ACE_C_PIN_USER1_SET_PIN)
                    {
                        G3.b.mLckACE_Tbl.val[row].booleanExpr[0] = UID_AUTHORITY_USER1;
                        for (k = 1; k < LCK_ACE_BOOLEXPR_CNT; k++)
                            G3.b.mLckACE_Tbl.val[row].booleanExpr[k] = 0;
                            step++;
                    }
                }
                else if (step == 1)
                {
                    if (G3.b.mLckACE_Tbl.val[row].uid == UID_ACE_K_AES_256_GLOBALRANGE_GENKEY)
                    {
                        G3.b.mLckACE_Tbl.val[row].booleanExpr[0] = UID_AUTHORITY_USER1;
                        for (k = 1; k < LCK_ACE_BOOLEXPR_CNT; k++)
                        G3.b.mLckACE_Tbl.val[row].booleanExpr[k] = 0;
                        step++;
                    }
                }
                else if (step == 2)
                {
                    if (G3.b.mLckACE_Tbl.val[row].uid == UID_ACE_LOCKING_GRANGE_GET_RANGESTARTTOACTIVEKEY)
                    {
                        G3.b.mLckACE_Tbl.val[row].booleanExpr[0] = UID_AUTHORITY_ANYBODY;
                        for (k = 1; k < LCK_ACE_BOOLEXPR_CNT; k++)
                            G3.b.mLckACE_Tbl.val[row].booleanExpr[k] = 0;
                        step++;
                    }
                }
                else if (step == 3)
                {
                    if ((U32)G3.b.mLckACE_Tbl.val[row].uid == (U32)UID_ACE_LOCKING_GRANGE_SET_READTOLOR)
                    { //add
                        G3.b.mLckACE_Tbl.val[row].uid = UID_ACE_LOCKING_GRANGE_SET_READTOLOR;
                        step++;
                    }
                }
                else if (step == 4)
                {
                    if ((U32)G3.b.mLckACE_Tbl.val[row].uid == (U32)UID_ACE_CPIN_ANYBODY_GET_NOPIN)
                    { //add
                        G3.b.mLckACE_Tbl.val[row].uid = UID_ACE_CPIN_ANYBODY_GET_NOPIN;
                        step++;
                    }
                }
                else if (step == 5)
                {
                    if ((U32)G3.b.mLckACE_Tbl.val[row].uid == (U32)UID_ACE_LOCKING_GRANGE_ERASE)
                    {
                        G3.b.mLckACE_Tbl.val[row].uid = UID_ACE_LOCKING_GRANGE_ERASE;
                        step++;
                    }
                }
                else if (step == 6)
                {
                    if (G3.b.mLckACE_Tbl.val[row].uid == UID_ACE_USER1_SET_COMMONNAME)
                    {
                        G3.b.mLckACE_Tbl.val[row].booleanExpr[0] = UID_AUTHORITY_USER1;
                        for (k = 1; k < LCK_ACE_BOOLEXPR_CNT; k++)
                            G3.b.mLckACE_Tbl.val[row].booleanExpr[k] = 0;
                        break;   //step++;
                    }
                }
            }

            //3. update Authority table
            for (row = 0; row < G3.b.mLckAuthority_Tbl.hdr.rowCnt; row++)
            {
                if (G3.b.mLckAuthority_Tbl.val[row].uid == UID_AUTHORITY_USER1)
                {
                    G3.b.mLckAuthority_Tbl.val[row].enabled = 1;
                    break;
                }
            }
        }

        // for Range 1~8
        for (i = 1; i <= LOCKING_RANGE_CNT; i++)
        {
            if (mSgUser.range & (0x01 << i))
            { //RangeN -> SingerUser
                //1. update AccessCtrl table
                for (row = 0; row < sizeof(G2.b.mLckAxsCtrl_Tbl.ace) / sizeof(sAxsCtrl_TblObj); row++)
                { // add ACE_Locking_GRange_Erase.Set() method
                    if (G2.b.mLckAxsCtrl_Tbl.ace[row].invID == (UID_ACE_LOCKING_RANGE1_ERASE + i - 1))
                    {
                        if (G2.b.mLckAxsCtrl_Tbl.ace[row].mtdID == ~UID_METHODID_GET)
                        {
                            G2.b.mLckAxsCtrl_Tbl.ace[row].mtdID = UID_METHODID_GET;
                        }
                        else if (G2.b.mLckAxsCtrl_Tbl.ace[row].mtdID == ~UID_METHODID_SET)
                        {
                            G2.b.mLckAxsCtrl_Tbl.ace[row].mtdID = UID_METHODID_SET;
                            break;
                        }
                    }
                }
                for (row = 0; row < sizeof(G2.b.mLckAxsCtrl_Tbl.authority) / sizeof(sAxsCtrl_TblObj); row++)
                { // modify UserN+1.Set() ACL
                    if (G2.b.mLckAxsCtrl_Tbl.authority[row].invID == (UID_AUTHORITY_USER1 + i))
                    {
                        if (G2.b.mLckAxsCtrl_Tbl.authority[row].mtdID == UID_METHODID_SET)
                        {
                            G2.b.mLckAxsCtrl_Tbl.authority[row].acl[0] = UID_ACE_USER1_SET_COMMONNAME + i;
                            G2.b.mLckAxsCtrl_Tbl.authority[row].acl[1] = 0;
                            G2.b.mLckAxsCtrl_Tbl.authority[row].acl[2] = 0;
                            G2.b.mLckAxsCtrl_Tbl.authority[row].acl[3] = 0;
                            break;
                        }
                    }
                }
                for (row = 0; row < sizeof(G2.b.mLckAxsCtrl_Tbl.cpin) / sizeof(sAxsCtrl_TblObj); row++)
                { // modify C_PIN_UserN+1.Get() ACL
                    if (G2.b.mLckAxsCtrl_Tbl.cpin[row].invID == (UID_CPIN_USER1 + i))
                    {
                        if (G2.b.mLckAxsCtrl_Tbl.cpin[row].mtdID == UID_METHODID_GET)
                        {
                            G2.b.mLckAxsCtrl_Tbl.cpin[row].acl[0] = UID_ACE_CPIN_ANYBODY_GET_NOPIN;
                            G2.b.mLckAxsCtrl_Tbl.cpin[row].acl[1] = 0;
                            G2.b.mLckAxsCtrl_Tbl.cpin[row].acl[2] = 0;
                            G2.b.mLckAxsCtrl_Tbl.cpin[row].acl[3] = 0;
                            break;
                        }
                    }
                }
                for (row = 0; row < sizeof(G2.b.mLckAxsCtrl_Tbl.lcking) / sizeof(sAxsCtrl_TblObj); row++)
                { // modify RangeN.Set() ACL
                    if (G2.b.mLckAxsCtrl_Tbl.lcking[row].invID == (UID_LOCKING_RANGE + i))
                    {
                        if (G2.b.mLckAxsCtrl_Tbl.lcking[row].mtdID == UID_METHODID_SET)
                        {
                            if (mSgUser.policy)
                            {
                                G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[0] = UID_ACE_LOCKING_RANGE1_SET_READTOLOR + i - 1;
                                G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[1] = UID_ACE_LOCKING_RANGE1_SET_RANGE + i - 1;
                                G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[2] = UID_ACE_ADMINS_SET_COMMONNAME;
                                G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[3] = 0;
                            }
                            else
                            {
                                G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[0] = UID_ACE_LOCKING_RANGE1_SET_READTOLOR + i - 1;
                                G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[1] = UID_ACE_LOCKING_RANGE1_SET_RANGE + i - 1;
                                G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[2] = UID_ACE_USER1_SET_COMMONNAME + i;
                                G2.b.mLckAxsCtrl_Tbl.lcking[row].acl[3] = 0;
                            }
                        }
                        else if (G2.b.mLckAxsCtrl_Tbl.lcking[row].mtdID == ~UID_METHODID_ERASE)
                        { // add RangeN Erase method
                            G2.b.mLckAxsCtrl_Tbl.lcking[row].mtdID = UID_METHODID_ERASE;
                            break;
                        }
                    }
                }

                //2. update ACE table
                step = 0;
                for (row = 0; row < G3.b.mLckACE_Tbl.hdr.rowCnt; row++)
                { //modify
                    if (step == 0)
                    {
                        if (G3.b.mLckACE_Tbl.val[row].uid == (UID_ACE_C_PIN_USER1_SET_PIN + i))
                        {
                            G3.b.mLckACE_Tbl.val[row].booleanExpr[0] = UID_AUTHORITY_USER1 + i;
                            for (k = 1; k < LCK_ACE_BOOLEXPR_CNT; k++)
                                G3.b.mLckACE_Tbl.val[row].booleanExpr[k] = 0;
                            step++;
                        }
                    }
                    else if (step == 1)
                    {
                        if (G3.b.mLckACE_Tbl.val[row].uid == (UID_ACE_K_AES_256_RANGE1_GENKEY + i - 1))
                        {
                            G3.b.mLckACE_Tbl.val[row].booleanExpr[0] = UID_AUTHORITY_USER1 + i;
                            for (k = 1; k < LCK_ACE_BOOLEXPR_CNT; k++)
                                G3.b.mLckACE_Tbl.val[row].booleanExpr[k] = 0;
                            step++;
                        }
                    }
                    else if (step == 2)
                    {
                        if (G3.b.mLckACE_Tbl.val[row].uid == (UID_ACE_LOCKING_RANGE1_GET_RANGESTARTTOACTIVEKEY + i - 1))
                        {
                            G3.b.mLckACE_Tbl.val[row].booleanExpr[0] = UID_AUTHORITY_ANYBODY;
                            for (k = 1; k < LCK_ACE_BOOLEXPR_CNT; k++)
                                G3.b.mLckACE_Tbl.val[row].booleanExpr[k] = 0;
                            step++;
                        }
                    }
                    else if (step == 3)
                    {
                        if ((U32)G3.b.mLckACE_Tbl.val[row].uid == (U32)(UID_ACE_LOCKING_RANGE1_SET_READTOLOR + i - 1))
                        { //add
                            G3.b.mLckACE_Tbl.val[row].uid = UID_ACE_LOCKING_RANGE1_SET_READTOLOR + i - 1;
                            step++;
                        }
                    }
                    else if (step == 4)
                    {
                        if ((U32)G3.b.mLckACE_Tbl.val[row].uid == (U32)(UID_ACE_LOCKING_RANGE1_SET_RANGE + i - 1))
                        { //add
                            G3.b.mLckACE_Tbl.val[row].uid = UID_ACE_LOCKING_RANGE1_SET_RANGE + i - 1;
                            if (mSgUser.policy)
                                G3.b.mLckACE_Tbl.val[row].booleanExpr[0] = UID_AUTHORITY_ADMINS;
                            else
                                G3.b.mLckACE_Tbl.val[row].booleanExpr[0] = UID_AUTHORITY_USER1 + i;
                            for (k = 1; k < LCK_ACE_BOOLEXPR_CNT; k++)
                                G3.b.mLckACE_Tbl.val[row].booleanExpr[k] = 0;
                            step++;
                        }
                    }
                    else if (step == 5)
                    {
                        if ((U32)G3.b.mLckACE_Tbl.val[row].uid == (U32)UID_ACE_CPIN_ANYBODY_GET_NOPIN)
                        { //add
                            G3.b.mLckACE_Tbl.val[row].uid = UID_ACE_CPIN_ANYBODY_GET_NOPIN;
                            step++;
                        }
                    }
                    else if (step == 6)
                    {
                        if ((U32)G3.b.mLckACE_Tbl.val[row].uid == (U32)(UID_ACE_LOCKING_RANGE1_ERASE + i - 1))
                        { //add
                            G3.b.mLckACE_Tbl.val[row].uid = UID_ACE_LOCKING_RANGE1_ERASE + i - 1;
                            step++;
                        }
                    }
                    else if (step == 7)
                    {
                        if (G3.b.mLckACE_Tbl.val[row].uid == (UID_ACE_USER1_SET_COMMONNAME + i))
                        {
                            G3.b.mLckACE_Tbl.val[row].booleanExpr[0] = UID_AUTHORITY_USER1 + i;
                            for (k = 1; k < LCK_ACE_BOOLEXPR_CNT; k++)
                                G3.b.mLckACE_Tbl.val[row].booleanExpr[k] = 0;
                            break;   //step++;
                        }
                    }
                }

                //3. update Authority table
                for (row = 0; row < G3.b.mLckAuthority_Tbl.hdr.rowCnt; row++)
                {
                    if (G3.b.mLckAuthority_Tbl.val[row].uid == (UID_AUTHORITY_USER1 + i))
                    {
                        G3.b.mLckAuthority_Tbl.val[row].enabled = 1;
                        break;
                    }
                }
            }
        }

        //update LockingInfo table
        MEM_CLR(G2.b.mLckLockingInfo_Tbl.val[0].singleUserModeRange, sizeof(G2.b.mLckLockingInfo_Tbl.val[0].singleUserModeRange));

        if (mSgUser.range == 0xffff) // EntireLocking
            G2.b.mLckLockingInfo_Tbl.val[0].singleUserModeRange[0] = UID_LOCKING;
        else
        {
            row = 0;
            if (mSgUser.range & 0x01)
                G2.b.mLckLockingInfo_Tbl.val[0].singleUserModeRange[row++] = UID_LOCKING_GRANGE;

            for (i = 1; i < 8; i++)
            {
                if (mSgUser.range & (0x01 << i))
                    G2.b.mLckLockingInfo_Tbl.val[0].singleUserModeRange[row++] = UID_LOCKING_RANGE + i;
            }
        }

        if (mSgUser.policy)
            G2.b.mLckLockingInfo_Tbl.val[0].rangeStartLengthPolicy = 1;
        else
            G2.b.mLckLockingInfo_Tbl.val[0].rangeStartLengthPolicy = 0;
    }
}

DRAM_CODE void DataStore_Setting(U8 cnt, U32 * DSTblSize)
{
    U32 tmp32;
    U16 j, k = 0;
    U8 i, tmp8;

    if (cnt)
    { //with additional DataStore
        TCG_PRINTF("DS_Setting: %x\n", cnt);
        //1. update TableTbl, some table objects are enabled
        for (i = 0; i < G2.b.mLckTbl_Tbl.hdr.rowCnt; i++)
        {
            tmp32 = ((U32)G2.b.mLckTbl_Tbl.val[i].uid) & 0xfffffff0;
            //alexdebugds(tmp32,LckTbl&f0);
            if (tmp32 == 0x1000)
            { //DataStore
                tmp8 = ((U8)G2.b.mLckTbl_Tbl.val[i].uid) - 1;

                if (tmp8 < cnt)
                {
                     G2.b.mLckTbl_Tbl.val[i].uid  = UID_TABLE_DATASTORE + tmp8;
                     G2.b.mLckTbl_Tbl.val[i].rows = DSTblSize[tmp8];
                }
            }
        }

        if (cnt > 1)
        {
            //2. update AccessCtrlTbl,  need to enable some rows, no need to update row count.
            for (j = 0; j < sizeof(G2.b.mLckAxsCtrl_Tbl.table) / sizeof(sAxsCtrl_TblObj); j++)
            { // Table: DataStoreObj.Get
                if (G2.b.mLckAxsCtrl_Tbl.table[j].invID == UID_TABLE_DATASTORE2)
                {
                    for (k = j; k < (j + cnt - 1); k++)
                    {
                        if (U64_TO_U32_H(G2.b.mLckAxsCtrl_Tbl.table[k].mtdID) != U64_TO_U32_H(UID_METHODID))
                            G2.b.mLckAxsCtrl_Tbl.table[k].mtdID = ~G2.b.mLckAxsCtrl_Tbl.table[k].mtdID;
                    }
                    break;
                }
            }
            for (j = 0; j < sizeof(G2.b.mLckAxsCtrl_Tbl.ace) / sizeof(sAxsCtrl_TblObj); j++)
            { //ACE_DataStore2_Get_All.Get / ACE_DataStore2_Get_All.Set / ACE_DataStore2_Set_All.Get / ACE_DataStore2_Set_All.Set
                    if (G2.b.mLckAxsCtrl_Tbl.ace[j].invID == UID_ACE_DATASTORE2_GET_ALL)
                    {
                        for (k = j; k < (j + (cnt - 1) * 4); k++)
                        {
                            if (U64_TO_U32_H(G2.b.mLckAxsCtrl_Tbl.ace[k].mtdID) != U64_TO_U32_H(UID_METHODID))
                                G2.b.mLckAxsCtrl_Tbl.ace[k].mtdID = ~G2.b.mLckAxsCtrl_Tbl.ace[k].mtdID;
                        }
                        break;
                    }
            }
            for (j = 0; j < sizeof(G2.b.mLckAxsCtrl_Tbl.datastore) / sizeof(sAxsCtrl_TblObj); j++)
            { // DataStore2.Get / DataStore2.Set
                if (G2.b.mLckAxsCtrl_Tbl.datastore[j].invID == UID_DATASTORE2)
                {
                    for (k = j; k < (j + (cnt - 1) * 2); k++)
                    {
                        if (U64_TO_U32_H(G2.b.mLckAxsCtrl_Tbl.datastore[k].mtdID) != U64_TO_U32_H(UID_METHODID))
                            G2.b.mLckAxsCtrl_Tbl.datastore[k].mtdID = ~G2.b.mLckAxsCtrl_Tbl.datastore[k].mtdID;
                    }
                    break;
                }
            }

            //3. update AceTbl, some ACE objects are enabled
            tmp8 = cnt * 2;
            for (i = 0; i < G3.b.mLckACE_Tbl.hdr.rowCnt; i++)
            {
                tmp32 = (U32)G3.b.mLckACE_Tbl.val[i].uid;
                if ((tmp32>(U32)0x03FC01) && tmp32<(U32)(0x03FC00 + cnt * 2))
                { //ACE_DataStoreX_Get_All / ACE_DataStoreX_Set_All
                    G3.b.mLckACE_Tbl.val[i].uid = UID_ACE | (U64)tmp32 ;
                }
            }
        }

        DataStoreAddr_Update();
    }
}
/**************************************************************
 *TcgBridgeBackupLockStatus(void):
 *  Backup Tcg Data that need restore after OTF reboot process
 *  =>  Backup the data to DRAM
 *  **********************************************************/
DRAM_CODE void TcgBridgeBackupLockStatus(void)
{
    U16  i;
    tcgOTFBackupInfo_t *tcgOTFBackupInfo;

    tcgOTFBackupInfo = (tcgOTFBackupInfo_t*)&smOtfTcgBakData;

    if (tcgSiShVar.mTcgStatus & TCG_ACTIVATED)
    {
        tcgOTFBackupInfo->SMBRDone = G3.b.mLckMbrCtrl_Tbl.val[0].done;

        for (i = 0; i <= LOCKING_RANGE_CNT; i++)
        {
            tcgOTFBackupInfo->RdLock[i] = G3.b.mLckLocking_Tbl.val[i].readLocked;
            tcgOTFBackupInfo->WrLock[i] = G3.b.mLckLocking_Tbl.val[i].writeLocked;
        }
    }

    #if CO_SUPPORT_KEY_WRAP
        MEM_COPY(tcgOTFBackupInfo->mRawKey, smOtfTcgBakData.mRawKey, sizeof(smOtfTcgBakData.mRawKey));
    #endif

    ASSERT(sizeof(tcgOTFBackupInfo_t) <= sizeof(smOtfTcgBakData));

    return;
}

DRAM_CODE void TcgBridgeRestoreLckStatus(void)
{
    U16 i, j;

    tcgOTFBackupInfo_t *tcgOTFBackupInfo;

    tcgOTFBackupInfo = (tcgOTFBackupInfo_t*)&smOtfTcgBakData;

    if (tcgSiShVar.mTcgStatus & TCG_ACTIVATED)
    {
        G3.b.mLckMbrCtrl_Tbl.val[0].done = tcgOTFBackupInfo->SMBRDone;

        if ((G3.b.mLckMbrCtrl_Tbl.val[0].enable == TRUE) && (G3.b.mLckMbrCtrl_Tbl.val[0].done == FALSE))
        {
            tcgSiShVar.mTcgStatus |= MBR_SHADOW_MODE;
            Status_t status = cStatusSuccess;

            Tcg_MBRShadowModeSet(TRUE);
        }
        else
        {
            tcgSiShVar.mTcgStatus &= (~MBR_SHADOW_MODE);
            Status_t status = cStatusSuccess;

            Tcg_MBRShadowModeSet(FALSE);
        }

        for (i = 0; i <= LOCKING_RANGE_CNT; i++)
        {
            G3.b.mLckLocking_Tbl.val[i].readLocked  = tcgOTFBackupInfo->RdLock[i];
            G3.b.mLckLocking_Tbl.val[i].writeLocked = tcgOTFBackupInfo->WrLock[i];
        }
    }

    #if CO_SUPPORT_KEY_WRAP
        MEM_COPY(smOtfTcgBakData.mRawKey, tcgOTFBackupInfo->mRawKey, sizeof(smOtfTcgBakData.mRawKey));
    #endif

    return;
}

DRAM_CODE void TcgBridgeFOBFormat(void)
{
    // Check if FOBformat Done before?
    if ((strcmp((char *)tcgSiMisc.d.preformatId, PREFORMAT_END_TAG) == 0))
    {
        // Read cTable to replace mtable
        // TCG_TBL_IN_SYIN
        TcgMedia_SyInReadTable(TCG_SYIN_ALL, TRUE);

        // Clear Zlaa tag
        tcgSiShVar.FED_RstCacheRegen = TRUE;
        smSysInfoM7->d.MiscData.d.ZeroLaaExistTag = 0;
        TCG_PRINTF("ClrZLaaTag|%X\n", smSysInfoM7->d.MiscData.d.ZeroLaaExistTag);
    }
}


/***********************************************************
* Admin table set method.
* ref. core spec 5.3.3.7
***********************************************************/
DRAM_CODE U16 Method_Set(void)
{
    __ALIGNED(8) U64 tmp64;
    __ALIGNED(8) U32 SetParm_ColNo[eMaxSetParamCnt];
    U32 decLen;
    U32 tmp32;
    U8  setParmCnt = 0;
    U8  Where_or_Value;  //0->Where, 1->Value, 0xff->illegal
    U8  errCode = 0;  //no error

    U8 colType = 0, colSize = 0;
    U8 i, y;
    __ALIGNED(8) U8 byte;

    int zSTS = STS_SUCCESS;

#ifdef _TCG_LAB_RESCUE_ONLY
    if (zSTS == STS_SUCCESS)
    {
        soutb3(0x5C, 0xFE, 0x45);  //!!Watch out, Lock setting in _TCG_LAB_RESCUE_ONLY
        zSTS = STS_SESSION_ABORT;
        return zSTS;
    }
#endif

    MEM_SET(SetParm_ColNo, 0x00, sizeof(SetParm_ColNo));

    if (ChkToken() != TOK_STARTLIST)
    {  //chk 0xF0
        zSTS = STS_SESSION_ABORT; errCode = 0x01; goto exit_Method_Set;
    }
    if (ChkToken() != TOK_STARTNAME)
    {  //chk 0xF2
        zSTS = STS_SESSION_ABORT; errCode = 0x02; goto exit_Method_Set;
    }
    if ((zSTS = AtomDecoding_Uint(&Where_or_Value, sizeof(Where_or_Value))) != STS_SUCCESS)
    {
        errCode = 0x03; goto exit_Method_Set;
    }

    if (((invokingUID.all & 0xfffffff0ffffffff) == UID_DATASTORETYPE) || (invokingUID.all == UID_MBR))
    { // Byte table
        tmp32 = 0;  // startRow
        if (Where_or_Value == 0x00)
        { //Where
            if ((zSTS = AtomDecoding_Uint((U8*)&tmp32, sizeof(tmp32))) != STS_SUCCESS)
            {
                errCode = 0x06; goto exit_Method_Set;
            }

            if (ChkToken() != TOK_ENDNAME)
            {  //check 0xF3
                zSTS = STS_SESSION_ABORT;   errCode = 0x08; goto exit_Method_Set;
            }

            if (ChkToken() != TOK_STARTNAME)
            {  //check F2 for "value"
                zSTS = STS_SESSION_ABORT;   errCode = 0x0A; goto exit_Method_Set;
            }
            if ((zSTS = AtomDecoding_Uint(&Where_or_Value, sizeof(Where_or_Value))) != STS_SUCCESS)
            {
                errCode = 0x0B; goto exit_Method_Set;
            }
        }

        if (Where_or_Value != 0x01)
        {  //Values ?
            zSTS = STS_INVALID_PARAMETER;   errCode = 0x0C; goto exit_Method_Set;
        }

        if ((zSTS = AtomDecoding_ByteHdr(&decLen)) != STS_SUCCESS)
        {
            errCode = 0x10; goto exit_Method_Set;
        }

        if ((iPload+decLen) >= mCmdPkt->mSubPktFmt.length)
        {
            zSTS = STS_INVALID_PARAMETER;   errCode = 0x0D; goto exit_Method_Set;
        }

        if (Write2Mtable(&mCmdPkt->payload[iPload], decLen, tmp32, 0) == zNG)
        {
            zSTS = STS_OVER_MAX_SUBPACKETS;   errCode = 0x0E; goto exit_Method_Set;
        }
        iPload += decLen;
    }
    else
    { // Object table, should omit "Where" for object table
        if (Where_or_Value != 0x01)
        {  //Values ?
            zSTS = STS_INVALID_PARAMETER;   errCode = 0x10; goto exit_Method_Set;
        }

        if (ChkToken() != TOK_STARTLIST)
        {
            zSTS = STS_SESSION_ABORT;       errCode = 0x11; goto exit_Method_Set;
        }

        while (ChkToken() == TOK_STARTNAME)
        { // ColNo + Values pairs

            if (setParmCnt >= eMaxSetParamCnt)
            {
                zSTS = STS_INVALID_PARAMETER;   errCode = 0x12; goto exit_Method_Set;
            }

            //get Column#
            if ((zSTS = AtomDecoding_Uint((U8*)&SetParm_ColNo[setParmCnt], sizeof(SetParm_ColNo[0]))) != STS_SUCCESS)
            {
                zSTS = STS_INVALID_PARAMETER;   errCode = 0x13; goto exit_Method_Set;
            }

            // test case A13-4-1-4-15, check if set the same column ?
            if (setParmCnt)
            {
                for (i = 0; i<setParmCnt; i++)
                {
                    if (SetParm_ColNo[setParmCnt] == SetParm_ColNo[i])
                    {
                        zSTS = STS_INVALID_PARAMETER;   errCode = 0x14; goto exit_Method_Set;
                    }
                }
            }

            // search the column# and get its properties
            for (i = 0; i < ((sTcgTblHdr*)pInvokingTbl)->colCnt; i++)
            {
                if ((pInvColPty[i].colNo) == SetParm_ColNo[setParmCnt])
                {
                    colType = pInvColPty[i].colType;
                    colSize = pInvColPty[i].size;
                    break;
                }
            }
            if (i == ((sTcgTblHdr*)pInvokingTbl)->colCnt) // not found
            {
                 zSTS = STS_INVALID_PARAMETER; errCode = 0x15; goto exit_Method_Set;
            }

            if (AceColumnsChk(SetParm_ColNo[setParmCnt])==zNG)
            {
                zSTS = STS_INVALID_PARAMETER; errCode = 0x16; goto exit_Method_Set;
            }

            if (ChkToken() == TOK_STARTLIST)
            { // LIST_TYPE | LISTUID_TYPE
                U8 listIdx = 0;

                if (colType == LIST_TYPE)
                { // LIST_TYPE (ex: "DoneOnReset" | "LockOnReset", ListType: F0, n1, n2, ... F1)
                    while (ChkToken() != TOK_ENDLIST)
                    {
                        iPload--;
                        if (AtomDecoding_Uint(&byte, sizeof(byte)) == STS_SUCCESS)
                        {
                            if (Write2Mtable(&byte, 1, SetParm_ColNo[setParmCnt], listIdx) == zNG)
                            {
                               zSTS = STS_INVALID_PARAMETER; errCode = 0x17; goto exit_Method_Set;
                            }
                            ++listIdx;
                        }
                    }
                }
                else if (colType == UIDLIST_TYPE)
                { // UIDLIST_TYPE (ex. ACE_Locking_Range1_Set_RdLocked_UID.Set[Values = [BooleanExpr = [User1_UID | User2_UID]]])

                    listIdx = 0;

                    while ((byte = ChkToken()) == TOK_STARTNAME)
                    {
                        if ((zSTS = AtomDecoding_HUid2((U8*)&tmp32)) != STS_SUCCESS)
                        {
                            errCode = 0x18; goto exit_Method_Set;
                        }

                        switch (tmp32)
                        {
                        case (U32)UID_CT_AUTHORITY_OBJECT_REF:
                            if ((zSTS = AtomDecoding_Uid2((U8*)&tmp64)) != STS_SUCCESS)
                            {  //Authority_object
                                zSTS = STS_SESSION_ABORT;   errCode = 0x19; goto exit_Method_Set;
                            }

                            if (ChkToken()!= TOK_ENDNAME)
                            {
                                 zSTS = STS_SESSION_ABORT;  errCode = 0x1A; goto exit_Method_Set;
                            }

                            if (Write2Mtable((U8*)&tmp64, sizeof(tmp64), SetParm_ColNo[setParmCnt], listIdx) == zNG)
                            {
                                zSTS = STS_INVALID_PARAMETER; errCode = 0x1B; goto exit_Method_Set;
                            }

                            listIdx++;
                            break;

                        case (U32)UID_CT_BOOLEAN_ACE:
                            if ((zSTS = AtomDecoding_Uint((U8*)&tmp32, sizeof(tmp32))) != STS_SUCCESS)
                            {
                                zSTS = STS_INVALID_PARAMETER; errCode = 0x1C; goto exit_Method_Set;
                            }
                            if (tmp32 != 1)
                            {  // ACE_boolean != OR
                                zSTS = STS_INVALID_PARAMETER; errCode = 0x1D; goto exit_Method_Set;
                            }
                            if (ChkToken() != TOK_ENDNAME)
                            {
                                zSTS = STS_SESSION_ABORT; errCode = 0x1E; goto exit_Method_Set;
                            }
                            break;

                        default:
                            zSTS = STS_INVALID_PARAMETER; errCode = 0x1F; goto exit_Method_Set;
                        }
                    } // while (TOK_STARTNAME)

                    if (byte != TOK_ENDLIST)
                    {
                        zSTS = STS_SESSION_ABORT; errCode = 0x20; goto exit_Method_Set;
                    }

                }
                else //if ((colType != UIDLIST_TYPE) && (colType != LIST_TYPE))
                {
                    zSTS = STS_INVALID_PARAMETER; errCode = 0x21; goto exit_Method_Set;
                }
            }
            else
            {  // Non-ListType value
                --iPload;

                if (colType == VALUE_TYPE)
                {
                    if ((zSTS = AtomDecoding_Uint((U8*)&tmp64, sizeof(tmp64))) != STS_SUCCESS)
                    {
                        errCode = 0x22; goto exit_Method_Set;
                    }

                    if (   ((colSize==1) && (tmp64>0xff))
                        || ((colSize==2) && (tmp64>0xffff))
                        || ((colSize==4) && (tmp64>0xffffffff)))
                    {
                        errCode = 0x23; goto exit_Method_Set;
                    }

                    if (Write2Mtable((U8*)&tmp64, colSize, SetParm_ColNo[setParmCnt], 0) == zNG)
                    {
                        zSTS = STS_INVALID_PARAMETER; errCode = 0x24; goto exit_Method_Set;
                    }
                }
                else if ((colType == VBYTE_TYPE) || (colType == STRING_TYPE))
                {
                    if ((zSTS = AtomDecoding_ByteHdr(&decLen)) != STS_SUCCESS)
                    {
                        errCode = 0x25; goto exit_Method_Set;
                    }

                    if (Write2Mtable(&mCmdPkt->payload[iPload], decLen, SetParm_ColNo[setParmCnt], 0) == zNG)
                    {
                        zSTS = STS_INVALID_PARAMETER; errCode = 0x26; goto exit_Method_Set;
                    }

                    iPload += decLen;
                }
            }

            if (ChkToken() != TOK_ENDNAME)
            {
                zSTS = STS_SESSION_ABORT; errCode = 0x28; goto exit_Method_Set;
            }

            setParmCnt++;
        }
        iPload--;
        if (ChkToken() != TOK_ENDLIST)
        {
            zSTS = STS_SESSION_ABORT; errCode = 0x29; goto exit_Method_Set;
        }

        if (setParmCnt == 0)
        {  // no match column
            zSTS = STS_INVALID_PARAMETER; errCode = 0x2A; goto exit_Method_Set;
        }
    }
    //    else {   zSTS=STS_INVALID_PARAMETER; errCode=0x60; goto exit_Method_Set; }

    if (ChkToken() != TOK_ENDNAME)
    {
        zSTS = STS_SESSION_ABORT; errCode = 0x2B; goto exit_Method_Set;
    }
    if (ChkToken() != TOK_ENDLIST)
    {
        zSTS = STS_SESSION_ABORT; errCode = 0x2C; goto exit_Method_Set;
    }
    if (ChkToken() != TOK_ENDOFDATA)
    {
        zSTS = STS_SESSION_ABORT; errCode = 0x2D; goto exit_Method_Set;
    }

    //status list check
    zSTS = ChkMethodStatus();
    if (zSTS != STS_SUCCESS)
    {
        errCode = 0x30; goto exit_Method_Set;
    }

    //check locking range start or range length whether has been changed
    if (bLockingRangeChanged)
    {
        bLockingRangeChanged = FALSE;
        for (y = 0; y < G3.b.mLckLocking_Tbl.hdr.rowCnt; y++)  //search row
        {
            if (invokingUID.all == G3.b.mLckLocking_Tbl.val[y].uid)
            {
                if (LockingTbl_RangeChk(G3.b.mLckLocking_Tbl.val[y].uid, G3.b.mLckLocking_Tbl.val[y].rangeStart, G3.b.mLckLocking_Tbl.val[y].rangeLength) == zNG)
                {
                    zSTS = STS_INVALID_PARAMETER; errCode = 0x31; goto exit_Method_Set;
                }
                break;
            }
        }
    }

exit_Method_Set:
    if (!errCode)
    {
        gDataBuf[iDataBuf++] = TOK_STARTLIST;
        gDataBuf[iDataBuf++] = TOK_ENDLIST;
        gDataBuf[iDataBuf++] = TOK_ENDOFDATA;

        return STS_SUCCESS;
    }
    else
    {
        //statusCode[0]=STS_INVALID_PARAMETER;   //temp.  ,   need to check in feature.
        //statusCode[1]=0;
        //statusCode[2]=0;
        gTraceLogTcg.status     = (uint32_t)errCode;
        gTraceLogTcg.errorState = METHOD_SET_ERROR;
        TRACELOG_RECORD_INFO(cTrSecTcg, &gTraceLogTcg, sizeof(TraceLogTcg_t));
        TCG_PRINTF("Admin_Set err, errCode=%02X\n", errCode);
        return zSTS;   //or STS_SESSION_ABORT
    }
}

//
// Compared the intended Locking Table uid/rangeStart/rangeLength with the other ranges.
// return zOK if there is no overlap with the other effective ranges (i.e., its rangeLength should not be zero),
// otherwise return zNG.
//
DRAM_CODE int LockingTbl_RangeChk(U64 uid, U64 rangeStart, U64 rangeLength)
{
    U64 rangeEnd = rangeStart;
    U64 tmpRangeStart, tmpRangeLength, tmpRangeEnd;
    U8 i;

    //if (rangeStart % (CFG_UDATA_PER_PAGE / LBA_SIZE_IN_BYTE))
    if (rangeStart % TCG_ALIGNMENTGRANULARITY)
    {
        soutb(0xF0);    sout64(rangeStart); //souts("!!NG: StartAlignment");
        return zNG; // not align
    }

    //if (rangeLength % (CFG_UDATA_PER_PAGE / LBA_SIZE_IN_BYTE))
    if (rangeLength % TCG_ALIGNMENTGRANULARITY)
    {
        soutb(0xF1);    sout64(rangeLength); //souts("!!NG: LengthAlignment");
        return zNG; // not align
    }

    if (rangeLength) // !=0
        rangeEnd += (rangeLength - 1);
    else
    {
        soutb(0x01);
        return zOK; //TODO: need to check... No LBAs are covered by this range (please check Test Case 3.3.4, D4-1-3-3-1)
    }

    for (i = 1; i <= LOCKING_RANGE_CNT; i++)   // skip GloblaRange here
    {
        if (uid == G3.b.mLckLocking_Tbl.val[i].uid)
            continue;

        tmpRangeStart  = G3.b.mLckLocking_Tbl.val[i].rangeStart;
        tmpRangeLength = G3.b.mLckLocking_Tbl.val[i].rangeLength;

        if (tmpRangeLength == 0) // No LBAs are covered by this range (please check Test Case 3.3.4, D4-1-3-3-1)
            continue;

        tmpRangeEnd = tmpRangeStart + (tmpRangeLength - 1);

        // check if there is any overlap between these two ranges:
        //  a. rangeStart is in this range
        //  b. rangeEnd is in this range
        //  c. rangeStart is smaller than tmpRangeStart and rangeEnd is larger than tmpRangeEnd
        if ((rangeStart >= tmpRangeStart) && (rangeStart <= tmpRangeEnd))
        {
            soutb(0xFF);
            return zNG;
        }
        if ((rangeEnd >= tmpRangeStart) && (rangeEnd <= tmpRangeEnd))
        {
            soutb(0xFE);
            return zNG;
        }
        if ((rangeStart <= tmpRangeStart) && (rangeEnd >= tmpRangeEnd))
        {
            soutb(0xFD);
            return zNG;
        }
    }

    return zOK;
}

DRAM_CODE void Tcg_MBRShadowModeSet(uint8_t enable)
{
    if (enable)
    {
        Status_t status = cStatusSuccess;
        TCG_PRINTF("Start SMBR, lock ranges, gRangeCnt|%d\n", gRangeCnt);

        // In SMBR mode, force enable locking range, and use FW range check
        for (uint32_t range = 0; range <= gRangeCnt; range++)
        {
            HalNvme_QArbEnable(false);

            status = BcmErom_MaesSetRlut(0, 0, gRangeCnt + 1);
            if (status != cStatusSuccess)
            {
                TCG_PRINTF("BcmErom_MaesSetRlut ret|%d\n", status);
            }
            status = BcmErom_MaesSetRangeWriteEnable(range, cAesWriteEnable);
            if (status != cStatusSuccess)
            {
                TCG_PRINTF("BcmErom_MaesSetRangeWriteEnable|%d\n", status);
            }
            status = BcmErom_MaesSetRangeReadEnable(range, cAesReadEnable);
            if (status != cStatusSuccess)
            {
                TCG_PRINTF("BcmErom_MaesSetRangeReadEnable|%d\n", status);
            }
            status = BcmErom_MaesSetRangeBypass(range, cAesBypass);
            if (status != cStatusSuccess)
            {
                TCG_PRINTF("BcmErom_MaesSetRangeBypass ret|%d\n", status);
            }
            status = BcmErom_MaesFlushRangeRecord();
            if (status != cStatusSuccess)
            {
                TCG_PRINTF("BcmErom_MaesFlushRangeRecord ret|%d\n", status);
            }
            HalNvme_QArbEnable(true);
        }
        // TCGOTHER_InitAesKeyRng(NULL);
    }
    else
    {
        TCG_PRINTF("End SMBR, unlock ranges\n");
        TCGOTHER_InitAesKeyRng(NULL);
    }
}
//-----------------------------------------------------------------------------
//  Codes: EP7 AplSecureModule...START
DRAM_CODE Error_t AplSM_MAESKeyRamZeroize(void)
{
    BcmErom_MaesKeyRamZeroize();
    return cEcNoError;
}

DRAM_CODE Error_t AplSM_MAESRangeSetting(uint32_t Range, uint64_t StrLba, uint64_t LbaCnt)
{
    Status_t status = cStatusSuccess;
    Error_t  error  = cEcNoError;
    uint8_t  errBmp = 0;
    
    if (!LbaCnt) return cEcError;

    TCG_PRINTF("rangeNo|%x Range|%x StrLba|%x %x LbaCnt|%x %x\n", mLockingRangeTable[Range].rangeNo, Range, U64_TO_U32_H(StrLba), U64_TO_U32_L(StrLba), U64_TO_U32_H(LbaCnt), U64_TO_U32_L(LbaCnt));
    TCG_PRINTF("writeLocked|%02x readLocked|%02x\n", mLockingRangeTable[Range].writeLocked, mLockingRangeTable[Range].readLocked);
    AesWriteEnable_t wrEnable;
    AesReadEnable_t rdEnable;
    AesRangeBypass_t aesOperate;

    if (tcgSiShVar.mTcgStatus & MBR_SHADOW_MODE)
    {
        wrEnable    = cAesWriteEnable;
        rdEnable    = cAesReadEnable;
        aesOperate  = cAesBypass;
    }
    else
    {
        wrEnable    = mLockingRangeTable[Range].writeLocked? cAesWriteDisable:cAesWriteEnable;
        rdEnable    = mLockingRangeTable[Range].readLocked? cAesReadDisable:cAesReadEnable;
        aesOperate  = cAesOperate;
    }

    HalNvme_QArbEnable(false);
    status = BcmErom_MaesSetRlut(0, 0, gRangeCnt + 1);
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(0));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetRlut ret|%d\n", status);
    }
    status = BcmErom_MaesSetRangeWriteEnable (Range, cAesWriteEnable);
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(1));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetRangeWriteEnable ret|%d\n", status);
    }
    status = BcmErom_MaesSetRangeReadEnable  (Range, cAesReadEnable);
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(2));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetRangeReadEnable ret|%d\n", status);
    }
    status = BcmErom_MaesSetRangeBypass      (Range, aesOperate);
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(3));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetRangeBypass ret|%d\n", status);
    }
    status = BcmErom_MaesSetRangeValid       (Range, cAesRangeValid);
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(4));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetRangeValid ret|%d\n", status);
    }
    status = BcmErom_MaesSetLbaRange         (Range, U64_TO_U32_L(StrLba), (0x00800000 | U64_TO_U32_H(StrLba)), U64_TO_U32_L(LbaCnt), U64_TO_U32_H(LbaCnt) & 0x007FFFFF); // first 9 bits for NSID
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(5));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetLbaRange ret|%d\n", status);
    }
    status = BcmErom_MaesFlushRangeRecord();
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(6));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesFlushRangeRecord ret|%d\n", status);
    }
    HalNvme_QArbEnable(true);

    if(errBmp)
    {
        gTraceLogTcg.setRangeStatus = errBmp;
        gTraceLogTcg.errorState = SET_LOCAL_RANGE_FAIL;
        TRACELOG_RECORD_INFO(cTrSecTcg, &gTraceLogTcg, sizeof(TraceLogTcg_t));
    }

    return error;
}

DRAM_CODE Error_t AplSM_MAESGlobalRangeSetting(uint32_t Range, uint64_t StrLba, uint64_t LbaCnt)
{
    Status_t status = cStatusSuccess;
    Error_t error = cEcNoError;
    uint8_t errBmp = 0;
    if (!LbaCnt) return cEcError;

    // TCG_PRINTF("rangeNo|%x Range|%x StrLba|%x %x LbaCnt|%x %x\n", mLockingRangeTable[Range].rangeNo, Range, U64_TO_U32_H(StrLba), U64_TO_U32_L(StrLba), U64_TO_U32_H(LbaCnt), U64_TO_U32_L(LbaCnt));
    // TCG_PRINTF("writeLocked|%02x readLocked|%02x\n", mLockingRangeTable[Range].writeLocked, mLockingRangeTable[Range].readLocked);
    AesWriteEnable_t wrEnable = cAesWriteEnable;
    AesReadEnable_t rdEnable = cAesReadEnable;
    AesRangeBypass_t aesOperate = cAesOperate;

    HalNvme_QArbEnable(false);
    status = BcmErom_MaesSetRangeWriteEnable (Range, cAesWriteEnable);
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(0));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetRangeWriteEnable ret|%d\n", status);
    }
    status = BcmErom_MaesSetRangeReadEnable  (Range, cAesReadEnable);
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(1));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetRangeReadEnable ret|%d\n", status);
    }
    status = BcmErom_MaesSetRangeBypass      (Range, aesOperate);
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(2));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetRangeBypass ret|%d\n", status);
    }
    status = BcmErom_MaesSetRangeValid       (Range, cAesRangeValid);
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(3));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetRangeValid ret|%d\n", status);
    }
    status = BcmErom_MaesSetLbaRange         (Range, U64_TO_U32_L(StrLba), U64_TO_U32_H(StrLba), U64_TO_U32_L(LbaCnt), U64_TO_U32_H(LbaCnt) & 0x007FFFFF); // first 9 bits for NSID
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(4));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetLbaRange ret|%d\n", status);
    }
    status = BcmErom_MaesFlushRangeRecord();
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(5));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesFlushRangeRecord ret|%d\n", status);
    }
    HalNvme_QArbEnable(true);

    if(errBmp)
    {
        gTraceLogTcg.setRangeStatus = errBmp;
        gTraceLogTcg.errorState = SET_GLOBAL_RANGE_FAIL;
        TRACELOG_RECORD_INFO(cTrSecTcg, &gTraceLogTcg, sizeof(TraceLogTcg_t));
    }

    return error;
}

DRAM_CODE Error_t AplSM_MAESRangeRecordReset(void)
{
    BcmErom_MaesSoftReset();
    return cEcNoError;
}

DRAM_CODE Error_t AplSM_MAESKeySetting(uint32_t Range, uint32_t *AesKey, uint32_t *XtsKey, uint32_t *IV)
{
    Status_t status = cStatusSuccess;
    Error_t  error  = cEcNoError;
    uint8_t  errBmp = 0;
    memcpy(AES_KeyInfo.AesKey, AesKey, sizeof(AES_KeyInfo.AesKey));
    memcpy(AES_KeyInfo.XtsKey, XtsKey, sizeof(AES_KeyInfo.XtsKey));
    memcpy(AES_KeyInfo.IV, IV, sizeof(AES_KeyInfo.IV));

    status = BcmErom_MaesSetRangeKeySize (Range, 256);
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(0));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetRangeKeySize ret|%d\n", status);
    }
    status = BcmErom_MaesSetKey          (Range, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)AES_KeyInfo.AesKey));
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(1));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetKey ret|%d\n", status);
    }
    status = BcmErom_MaesSetXtsKey       (Range, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)AES_KeyInfo.XtsKey));
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(2));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetXtsKey ret|%d\n", status);
    }
    status = BcmErom_MaesSetIv           (Range, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)AES_KeyInfo.IV));
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(3));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesSetIv ret|%d\n", status);
    }

    // clean key cache when setting key
    status = BcmErom_MaesFlushRangeRecord();
    if (status != cStatusSuccess)
    {
        BIT_SET(errBmp, BIT(4));
        error = cEcError;
        TCG_PRINTF("BcmErom_MaesFlushRangeRecord|%d\n", status);
    }

    if(errBmp)
    {
        gTraceLogTcg.setKeyStatus = errBmp;
        gTraceLogTcg.errorState = SET_KEY_FAIL;
        TRACELOG_RECORD_INFO(cTrSecTcg, &gTraceLogTcg, sizeof(TraceLogTcg_t));
    }

    return error;
}

DRAM_CODE void AplSM_AES_KeyWrap(U32 *d_src, U32 *d_dest, U32 d_len, U32 *param_src, U32 *iv_dest)
{
    KeyWrapParam_t *wrap_param;
    wrap_param = (KeyWrapParam_t*)param_src;

    __ALIGNED(8) uint32_t ivBuf = wrap_param->WrapIV, srcBuf[d_len], destBuf[d_len];
    MEM_COPY(srcBuf, d_src, d_len * 4);

    HalEhsm_BcmAesLoadKey(wrap_param->Klen, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)wrap_param->WrapKey), 0, 0);
    HalEhsm_BcmAesLoadIv((uint32_t *)HalCpu_GetAxiAddr((uint64_t)ivBuf), 0);
    HalEhsm_BcmAesInit(0, wrap_param->Klen, cAesKeywrap, 0);
    HalEhsm_BcmAesKeyWrapEncryptProcess((uint32_t *)HalCpu_GetAxiAddr((uint64_t)srcBuf), d_len, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)destBuf), (uint32_t *)HalCpu_GetAxiAddr((uint64_t)iv_dest));

    MEM_COPY(d_dest, destBuf, d_len * 4);
}

DRAM_CODE void AplSM_AES_KeyUnWrap(U32 *d_src, U32 *d_dest, U32 d_len, U32 *param_src, U32 *iv_dest)
{
    KeyWrapParam_t *wrap_param;
    wrap_param = (KeyWrapParam_t*)param_src;

    __ALIGNED(8) uint32_t ivBuf = wrap_param->WrapIV, srcBuf[d_len], destBuf[d_len];
    MEM_COPY(srcBuf, d_src, d_len * 4);

    HalEhsm_BcmAesLoadKey(wrap_param->Klen, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)wrap_param->WrapKey), 0, 0);
    HalEhsm_BcmAesLoadIv((uint32_t *)HalCpu_GetAxiAddr((uint64_t)ivBuf), 0);
    HalEhsm_BcmAesInit(1, wrap_param->Klen, cAesKeywrap, 0);
    HalEhsm_BcmAesKeyWrapDecryptProcess((uint32_t *)HalCpu_GetAxiAddr((uint64_t)srcBuf), d_len, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)destBuf), (uint32_t *)HalCpu_GetAxiAddr((uint64_t)iv_dest));

    MEM_COPY(d_dest, destBuf, d_len * 4);
}

DRAM_CODE void AplSM_Sha256(U8 *src, U32 len, U8 *dest)
{
    __ALIGNED(8) uint32_t srcBuf[len];
    MEM_COPY(srcBuf, src, len);
    U8* pt1 = (U8*)srcBuf;
    U8* pt2 = (U8*)bcmTmpBuf2;
    U32 i;
    U32 bytePerOp = 64;

    HalEhsm_BcmHashInit(cSha256, 0);

    while (len > bytePerOp)  // Hash update using bytePerOp
    {
        HalEhsm_BcmHashUpdate((uint32_t *)HalCpu_GetAxiAddr((uint64_t)pt1), bytePerOp, 0);
        pt1 = (U8*) (pt1 + bytePerOp);
        len -= bytePerOp;
    }

    HalEhsm_BcmHashFinal((uint32_t *)HalCpu_GetAxiAddr((uint64_t)pt1), (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pt2), len, 0);
    HalEhsm_BcmHashZeroize();

    for (i = 0; i < SHA256_DIGEST_SIZE; i++) dest[i] = *(pt2 + i);

    return;
}

DRAM_CODE void AplSM_GenKey(U32 *pData, U32 numSamples)
{
    if (numSamples > 8) return;

    HalEhsm_BcmAesKeyGen((KDF_KEY_SIZE * 8), (uint32_t *)HalCpu_GetAxiAddr((uint64_t)bcmBuf));
    AplSM_KDF((U8*)bcmBuf, KDFFixedInput, sizeof(KDFFixedInput), (U8*)(bcmBuf + 0x100), KDF_KEY_SIZE);

    MEM_COPY(pData, (bcmBuf + 0x100), (numSamples * sizeof(U32)));
    MEM_CLR(bcmBuf, KDF_KEY_SIZE);
    MEM_CLR((bcmBuf + 0x100), KDF_KEY_SIZE);
}

DRAM_CODE Status_t AplSM_KDF(U8* pKey, U8* pFixedInputData, U32 FixedInputDataLength, U8* pOutput, U32 outputLength)
{
    Status_t status = cStatusSuccess;
    U32 iterations = outputLength / KDF_HASH_SIZE;
    U32 dataIndex = 0;
    U32 i, j;

    if (!((FixedInputDataLength > KDF_MAX_INPUT_LEN) || (iterations > KDF_MAX_ITERATIONS)))
    {
        // This is the one byte counter field
        AplsmInput[0] = 1;

        // Append the fixedInputData
        for (i = 0; i < FixedInputDataLength; i++)
        {
            AplsmInput[i + 1] = pFixedInputData[i];
        }

        // Iterate until we have satisfies the output length
        for (i = 0; dataIndex < outputLength; i++)
        {
            status = HalEhsm_BcmHmacZeroize();
            if (status)  break;
            // Perform HMAC using supplied key and (counter || fixed input) as data
            status = HalEhsm_BcmHmacLoadKey(KDF_KEY_SIZE, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pKey), 2, 0);
            if (status)  break;
            status = HalEhsm_BcmHmacInit(2, 0);
            if (status)  break;
            status = HalEhsm_BcmHmacFinal((uint32_t *)HalCpu_GetAxiAddr((uint64_t)AplsmInput), (uint32_t *)HalCpu_GetAxiAddr((uint64_t)AplsmDigest), (1 + FixedInputDataLength), 0);
            if (status)  break;

            for (j = 0; j < KDF_KEY_SIZE; j++)
            {
                if (dataIndex >= outputLength) break;

                pOutput[dataIndex++] = AplsmDigest[j];
            }
            // Increment the counter
            AplsmInput[0]++;
        }
    }
    else
    {
        status = cStatusFailure;
    }

    if (status) TCG_PRINTF("AplSM_KDF() errCode|%x\n", status);
    HalEhsm_BcmHmacZeroize();

    MEM_CLR(AplsmInput,  sizeof(AplsmInput));
    MEM_CLR(AplsmDigest, sizeof(AplsmDigest));

    return status;
}

// Error_t AplSMCore_AesEnable(MsgSecBcm_t* pBcmMsg)
// {
//     Bcm_MaesClockEnable();
//     return cEcNoError;
// }

// Error_t AplSMCore_AesDisable(MsgSecBcm_t* pBcmMsg)
// {
//     Bcm_MaesClockDisable();

//     return cEcNoError;
// }

DRAM_CODE void AplSM_PBKDF2(U32* src, U32 srcLen, U32* salt, U32* dest)
{
    // src = pwd, srcLen = pwdLen, dest = dkey
    U32 hLen   = 32; // Sha256 byte length
    U32 blocks = 2;
    U8 *pBuf = (U8*)bcmTmpBuf1;
    U32 i, j;

    MEM_CLR(bcmBuf, 32);
    AplSM_Sha256((U8 *)src, srcLen, (U8 *)bcmBuf);

    for (i=1; i<=blocks; i++)
    {
        HalEhsm_BcmHmacLoadKey(32, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)bcmBuf), 0, 0); // hashAlg <hash algorithm>: (not used) >> 0
        HalEhsm_BcmHmacInit(2, 0);

        MEM_COPY(pBuf, salt, PBKDF2_SALT_LEN);
        pBuf[PBKDF2_SALT_LEN] = i>>24;
        pBuf[PBKDF2_SALT_LEN+1] = i>>16;
        pBuf[PBKDF2_SALT_LEN+2] = i>>8;
        pBuf[PBKDF2_SALT_LEN+3] = i;

        HalEhsm_BcmHmacFinal((uint32_t *)HalCpu_GetAxiAddr((uint64_t)pBuf), (uint32_t *)HalCpu_GetAxiAddr((uint64_t)dU), 8, 0); //ARG14 - srcLLAdr <address>
        MEM_COPY(dR, dU, sizeof(dR));

        for (j=2; j<=PBKDF2_ITER_CNT; j++)
        {
            HalEhsm_BcmHmacLoadKey(32, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)bcmBuf), 2, 0);
            HalEhsm_BcmHmacInit(2, 0);
            //BCM_hmac_update (dU, sizeof(dU));
            HalEhsm_BcmHmacFinal((uint32_t *)HalCpu_GetAxiAddr((uint64_t)dU), (uint32_t *)HalCpu_GetAxiAddr((uint64_t)dU), sizeof(dU), 0);

            for (U32 k=0; k<8; k++)
                dR[k] = dU[k] ^ dR[k];
        }

        for (j = 0; j < hLen / 4; j++)
        {
            dest[j] = dR[j];
            //D_PRINTF("dR[%1d]:%x ", j, dR[j]);
            //if (((j + 1) % 4) == 0) D_PRINTF("\n");
        }

        HalEhsm_BcmHmacZeroize();
        //MEM_COPY(dkey, dR, dkLen);
        MEM_CLR(dU, sizeof(dU));
        MEM_CLR(dR, sizeof(dR));
    }
}

DRAM_CODE Error_t AplSM_OTP_Read(U32 OtpID, U32* dest)
{
    Status_t status;

    // if (OtpID > OTP_RAW)
    // {
    //     D_PRINTF("[OTP] Read Err, ID = %X.\n", OtpID);
    //     return cEcError;
    // }

    status = Ehsm_OtpRead(OtpID, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)dest));

    if (status != cStatusSuccess)
    {
        D_PRINTF("[OTP] Read Cmd Err %X.\n", status);
        return cEcError;
    }

    return cEcNoError;
}

//  Codes: EP7 AplSecureModule...END
//-----------------------------------------------------------------------------
