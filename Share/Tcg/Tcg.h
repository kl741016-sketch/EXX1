#pragma once
// ============================================================================
//
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
//
//  This computer program contains confidential and proprietary information,
//  and may NOT be reproduced or transmitted, in whole or in part, in any form,
//  or by any means electronic, mechanical, photo-optical, or otherwise, and
//  may NOT be translated into another language without the express written
//  permission from LITEON Corporation.
//
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
//
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "TcgCommon.h"
#include "HalEhsmCommon.h"
#include "Ipc.h"
#include "MessageTypes.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#define CRYPRIMI_BUFSZ            (4 * KBYTE)
//#define _TCG_DEBUG_       //for temporary debug code only
//#define _TCG_LAB_RESCUE_ONLY

// #define TCG_BUF_LEN (16*KBYTE)*3             // size=16K
#define DECBUF_LEN  (16*KBYTE)*3             //16*1024    // size=16K
#define LAA_LEN     CFG_UDATA_PER_PAGE

#define TCG_OVLIM_DISABLED

//#define FORCE_TO_CLEAR_ERASED_COUNT

// KEY_NO 0 is for FTL etc...
// KEY_NO 1 is for user data non-specific region (global)
// KEY_NO 2~9 for user data specific regions
#define GLOBAL_AES_KEY_NO           1
//#define TCG_REGION_TEST

#define TCG_RD_ERR_DESC_NO_MAX_SIZE  CFG_CHANNEL_CNT * CFG_CE_CNT * TCG_DISC_CNT_PER_PAGE

#define TCG_SILO_TXH_LEN            0x20    //TCG Silo transfer command header length

#define HeadOfEachBlk_Cnt           3

#define TCG_GROUP1_MARK             0x54434731
#define TCG_GROUP1_START_CELL_NO   0
#define TCG_GROUP1_CELLS           1
#define TCG_GROUP1_END_CELL_NO     (TCG_GROUP1_START_CELL_NO+TCG_GROUP1_CELLS)
#define TCG_GROUP2_MARK             0x54434732
#define TCG_GROUP2_START_CELL_NO   TCG_GROUP1_END_CELL_NO
#define TCG_GROUP2_CELLS           2
#define TCG_GROUP2_END_CELL_NO     (TCG_GROUP2_START_CELL_NO+TCG_GROUP2_CELLS)
#define TCG_GROUP3_MARK             0x54434733
#define TCG_GROUP3_START_CELL_NO   TCG_GROUP2_END_CELL_NO
#define TCG_GROUP3_CELLS           2
#define TCG_GROUP3_END_CELL_NO     (TCG_GROUP3_START_CELL_NO+TCG_GROUP3_CELLS)

#define TCG_DISC_CNT_PER_PAGE       2
#define TCG_LAA_CNT_PER_DESC        2
#define TCG_WRITE_LOOP_TEST         (FALSE)

#define TCG_IPCC_TIMEOUT            20
//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define soutb(a) {}
#define soutb2(a,b) {}
#define soutb3(a, b, c) {}
#define soutb4(a, b, c, d) {}
#define soutw(a) {}
#define soutd(a) {}
#define souts(a) {}
#define sout64(a) {}
#define ResetAllCache() {}


//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
// typedef struct
// {
//     U8      cmd;
//     U8      protocolID;  //0x01, 0x02, or 0x06
//     U16     length;      //ByteCnt for NVMe
//     U16     comID;
// } sAtaCmd;

typedef struct
{
    char    *name;
    U32     val;
} sProperties;

typedef union
{
  	U64     all;
  	U32     dw[2];
  	U8      bytes[8];
} UID64;

typedef struct
{
    U8      rsv[6];
    U16     kind;
    U32     length;
} sSubPktFmt;

typedef struct
{
    U32     tsn;
    U32     hsn;
    U32     seqNo;
    U8      rsv[2];
    U16     ackType;
    U32     ack;
    U32     length;
} sPktFmt;

typedef struct
{
    U8          rsv[4];
    U16         comID;
    U16         comIDExt;
    U32         outstanding;
    U32         minTx;
    U32         length;
    sPktFmt     mPktFmt;
    sSubPktFmt  mSubPktFmt;
    U8          payload[TCG_BUF_LEN \
                        -sizeof(U8)*4 \
                        -sizeof(U16) \
                        -sizeof(U16) \
                        -sizeof(U32) \
                        -sizeof(U32) \
                        -sizeof(U32) \
                        -sizeof(sPktFmt)  \
                        -sizeof(sSubPktFmt)];
} sCmdPkt;

typedef struct
{
    U8  cmd;
    U8  protocolID;
    U8  len;
    U16 comID;
} sTcgCmd;

/* typedef struct
{
    U8 InvokingUID[8];
    U8 MethodUID[8];
    ...
} sTcgCmdParam; */

typedef struct  // ED1 setting
{
    U64             HtAuthorityClass;   //added for Authority Class: Null / Admins / Users
    UID64           SPID;               //AdminSP or LockingSP
    UID64           HtSgnAuthority;     //3, Authority obj
    U32             hostSessionID;
    U32             SPSessionID;        //assigned by TPer
    tSESSION_STATE  state;
    tTRNSCTN_STATE  transactionState;
    U8              HtChallenge[36];    //0
    U8              write;
    U8              status[3];
} sSessionManager;

typedef struct
{
    U32             invokingUID;
    tATOM_DEC_TYPE  type;
} sWrTypeAdjustment;
typedef struct
{
    U32     offset;
    U32     length;
} sDataStoreAddr;

typedef struct
{
    U8      cnt;
    U8      policy;
    U16     range;    //b0=1 for GRange is SingleUser, bN=1 for RangeN is SingleUser
} sSgUser;

typedef union
{
    U16 all;
    struct
    {
        U16 TempMBRCommit: 1;
        U16 TempDsCommit : 1;
        U16 TempMBRClear : 1;
        U16 TempDsClear  : 1;
        U16 MBRClear     : 1;
        U16 DSClear      : 1;
        U16 reserved     :10;
    }b;
} TcgBackgroundCmdFlag_t;

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
typedef enum
{
    ST_POWER_OFF,
    ST_AWAIT_IF_SEND,
    ST_PROCESSING,
    ST_AWAIT_IF_RECV,
    ST_NAN = 0x7FFFFFFF
} tTCG_CMD_STATE;

typedef enum
{
    MON_TCG_TEST,           // 0
    MON_TCG_DUMP_RANGE,     // 1
    MON_TCG_DUMP_TABLE,     // 2
    MON_TCG_RNG_VALID_SET,  // 3
    MON_TCG_SET_RANGE,      // 4
    MON_TCG_GET_ENTROPY,    // 5
    MON_TCG_CALC_CBC,       // 6
    MON_TCG_MAES_XTS,       // 7
    MON_TCG_HASH_HMAC,      // 8
    MON_TCG_ADMIN_IPC,      // 9
    MON_TCG_CHG_KEY,        // A
    MON_TCG_MBRCONTROL,     // B
    MON_TCG_MBRSHADOW,      // C
    MON_TCG_WRITE_TEST,     // D
} tTCG_MON_CMD_OP;

typedef enum{
    TCG_SYIN_G1,
    TCG_SYIN_G2,
    TCG_SYIN_G3,
    TCG_SYIN_ALL,
    TCG_SYIN_LAST
} tTcgSyInGrp;

enum
{
    TCG_RDSTATE_SUCESS   = 0,
    TCG_RDSTATE_CONTINUE,
    TCG_RDSTATE_MAIN_NOTEXIST,
    TCG_RDSTATE_TEMP_NOTEXIST,
};
//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------
extern tG1  G1;
extern tG2  G2;
extern tG3  G3;

extern U32  gRdTcgMBRbyNormalRdCmd;                      // Non-TrustCmd read TcgMBR area, 1-> Non-TrustCmd,  0->TrustCmd
extern PVOID   gTcgTmpBuf;
extern bool    gEnableTCGTest;
//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------
void      Tcg_OneTimeInit(void);
void      TcgShareVar_init(void);
BOOL      TcgSyInCkDataIntegrity(void);
void      TcgSyInCheckBlock(void);
void      Tcg_Init(void);
void      Tcg_ProcAdminCmd(IpcAdminCmdEntry_t* pTcgMsg);
void      Tcg_SecurityCmd(IpcAdminCmdEntry_t* pTcgMsg);
uint16_t  Tcg_TperProcessing(IpcAdminCmdEntry_t* pTcgMsg);   //mtCMDQ_ENTRY *psNewCmdQentry)
uint16_t  Tcg_StreamDecode(void);
uint16_t  Tcg_InvokingTcgTable(void);
uint16_t  Tcg_InvokingSessionManager(void);
uint16_t  TcgCmdPktParser(U8 *buf, IpcAdminCmdEntry_t* pTcgMsg);
void      Tcg_Init(void);
void      Tcg_MonCmd(MsgMon_t *pMsg);
uint16_t  Level0_Discovery(uint8_t *);
void      TcgCmdPkt4NoData(void);
void      Tcg_GenPBKDF(U8 *pSrc, U8 SrcLen, sCPin *pCPin);
void      Tcg_ClearSaltTblGenSalt(void);
void      Tcg_ResetSessionManager(void);
U32       IsG1Blank(void);
U32       IsG2Blank(void);
U32       IsG3Blank(void);
U32       IsDSBlank(void);
U32       IsG1G2G3AllBlank(void);
U32       IsG1G2G3OneOfBlank(void);
void      TcgMedia_SyInReadTable(tTcgSyInGrp group, BOOL ReadDefault);
void      TcgMedia_SyInWriteTable(tTcgSyInGrp group, BOOL WriteDefault);
void      TcgMedia_SyInSaveCTblIDVer(void);
void      TcgMedia_SyInSaveMTblIDVer(void);
int       ChkDefaultTblPattern(void);
void      TcgBridgeRoutine(BridgeRoutineOP_t BROP);
void      TcgBridgeBackupLockStatus(void);
void      TcgBridgeRestoreLckStatus(void);
void      TcgBridgeFOBFormat(void);
void      CPinTbl_Reset(void);
void      MbrCtrlTbl_Reset(U8 type);
void      LockingTbl_Reset(U8 type);
void      SingleUser_Update(void);
void      DataStoreAddr_Update(void);
void      TcgUpdateRawKey(U8 range);
void      LockingRangeTable_Update(void);
void      Supported_Security_Protocol(U8 *);
void      HandleComIDResponse(U8* buf, IpcAdminCmdEntry_t* pTcgMsg);
U16       HandleComIDRequest(U8* buf);
void      ClearMtableChangedFlag(void);
void      HostPropertiesReset(void);
void      Tcg_ReadNAND2Mtable(void);
void      Tcg_WriteMtable2NAND(void);
int       Write2Mtable(U8 *tBuf, U32 tLen, U32 setColNo, U8 MultiAuthority_idx);
U16       TcgAbortSession(void);
void      TcgPreformat(U8 IsTcgInit);
U16       TcgCmdPktParser(U8* buf, IpcAdminCmdEntry_t* pTcgMsg);
U16       TcgCmdPkt4Response(void);
void      TcgStackReset(void);
U16       TcgTperReset(void);
void      TcgHardReset(void);
U16       TcgRespPktUpdate(U8 addStatus);
void      DumpRangeInfo(void);
U16       H2TP_Properties(void);
U16       ChkMethodStatus(void);
void      Get_OpalKDF(U8 *pPwd, U8 len, U32 auth, U32 *pOpalKEK);
#if CO_SUPPORT_AES
void      Aes_KeyWrap(U8 range, U32* pKEK);
void      Aes_KeyUnWrap(U8 range, U32* pKEK, U8 target);
void      Get_KeyWrap_KEK(U8 *pPwd, U8 len, U8 range, U32 *pKEK2, BOOL bGenSalt);
U8        SingleUserGetRange(U64 auth);
void      TcgChangeKey(U8 rangeNo);
void      Tcg_ResetKey(IpcAdminCmdEntry_t* pCmd, uint32_t opCode);
void      TcgOpalEraseKEK(U32 auth);
int       TcgOpalWrapKEK(U8* chanllege, U8 len, U32 auth);
int       TcgOpalUnWrapKEK(U8* chanllege, U8 len, U32 auth);
void      TcgUpdateWKey(U8 range);
void      TcgUpdateRawKey(U8 range);
void      TcgEraseKey(U8 rangeNo);
#endif
U16       HostSigningAuthorityCheck(void);
Error_t   AplSM_MAESKeyRamZeroize(void);
Error_t   AplSM_MAESRangeSetting(uint32_t Range, uint64_t StrLba, uint64_t LbaCnt);
Error_t   AplSM_MAESGlobalRangeSetting(uint32_t Range, uint64_t StrLba, uint64_t LbaCnt);
Error_t   AplSM_MAESRangeRecordReset(void);
Error_t   AplSM_MAESKeySetting(uint32_t Range, uint32_t *AesKey, uint32_t *XtsKey, uint32_t *IV);
void      AplSM_Sha256(U8 *src, U32 len, U8 *dest);
void      AplSM_AES_KeyWrap(U32 *d_src, U32 *d_dest, U32 d_len, U32 *param_src, U32 *iv_dest);
void      AplSM_AES_KeyUnWrap(U32 *d_src, U32 *d_dest, U32 d_len, U32 *param_src, U32 *iv_dest);
void      AplSM_GenKey(U32 *pData, U32 numSamples);
void      AplSM_PBKDF2(U32* src, U32 srcLen, U32* salt, U32* dest);
Status_t  AplSM_KDF(U8* pKey, U8* pFixedInputData, U32 FixedInputDataLength, U8* pOutput, U32 outputLength);
Error_t   AplSM_OTP_Read(U32 OtpID, U32* dest);

int       TcgAccessControlCheck(void);
int       FetchAxsCtrlTbl(U64 spid, U16 *pByteCnt, U16 *pRowCnt);
int       AdminAceBooleanExprChk(BOOL bNotGetACL);
int       LockingAceBooleanExprChk(BOOL bNotGetACL);

void      DataStore_Setting(U8 cnt, U32 * DSTblSize);
void      SingleUser_Setting(void);
int       AceColumnsChk(U32 iCol);
int       IsMsidCompare(U8 rawNum);
U16       Method_Revert(void);
U16       Method_Activate(void);
U16       Method_GetACL(void);
U16       Method_Next(void);
U16       Method_RevertSP(void);
U16       Method_Authenticate(void);
U16       Method_Random(void);
U16       Method_Reactivate(void);
U16       Method_GenKey(void);
U16       Method_Erase(void);
U16       Method_Get(void);
U16       Method_Set(void);
int       LockingTbl_RangeChk(U64 uid, U64 rangeStart, U64 rangeLength);
Error_t   TCGOTHER_InitAesKeyRng(MsgTcgOther_t* pTcgMsg);
void      SingleUser_Setting(void);

Error_t   TCG_ReadLAA(U32 laaS, U32 laaCnt, U8* pBuffer, U32 bitmap, U32 clearAll, U32 waitDone);
Error_t   TCG_WriteLAA(U32 laaS, U32 laaCnt, U8* pBuffer, U32 bitmap, U32 clearAll, U32 waitDone);

void      Tcg_MBRShadowModeSet(uint8_t enable);
#if CO_SUPPORT_BLOCK_SID_AUTH
U16       IsCPinSIDChanged(void);
U16       TcgBlkSIDAuthentication(U8 *buf);
#endif

int       TcgMedia_GetKEK(void);
