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
#include "SysTypes.h"
#include "HalSflash.h"
#include "FtlCommon.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#define TCG_PRINTF(F,args...)           Debug_Log(cLogTcg, cLogInfo, ("[TCG] " F, ##args)) ///< Debug message print out
#define __ALIGNED(x)                     __attribute__((aligned(x)))

#define zOK                             (0)
#define zNG                             (-1)

#define TCG_GENERAL_BUF_SIZE            (1U * MBYTE)
#define TCG_GENERAL_BUF_RW_CPY_SIZE     (TCG_GENERAL_BUF_SIZE / 2)

#define tcgSiMisc                       SYSINFO->d.Security.d.Misc.d.TcgMisc
#define tcgSiShVar                      tcgSiMisc.d.shareVar

#define TCG_BUF_LEN                     (MAX_COMPKT_SZ)        // size = 128KB + 4096

#define TPER_FW_VERSION                 (0x00)          //uint32

/**
    <------- MBR -------><---- DS ----> | <----- temp MBR -----><-- temp DS -->
    <       128MB       ><  10.125MB  > | <      128MB         ><  10.125MB   >
    <       32768       ><   2592     > | <         temp data                 >
                                        v
                                      35360 = 32768 + 2592

    MBR size = 128 MB
    DS  size = 10.125 MB

    MBR_LAA_CNT = 128 MB / 4096 = 32768
    DS_LAA_CNT  = 10.125 MB / 4096 = 2592

    MBR BMP array len = 32768 / 32 = 1024
    DS  BMP array len = 2592 / 32  = 81

    Total BMP array len  = MBR_BMP_LEN + DS_BMP_LEN = 1105
    Total BMP array size = 1105 * 4 = 4420 bytes
**/

#define TCG_MBR_LEN                         (0x08000000)      // 128 MB
#define TCG_DATASTORE_LEN                   (0x00A20000)      // 10.125 MB

#define TCG_MBR_LAA_CNT                     (FTL_MBR_LAA_CNT)
#define TCG_DS_LAA_CNT                      (FTL_DS_LAA_CNT)
#define TCG_MBRDS_LAA_CNT                   (FTL_MBRDS_LAA_CNT)

#define TCG_MBR_START_LAA_IDX               (0)
#define TCG_DS_START_LAA_IDX                (TCG_MBR_LAA_CNT)

#define TCG_MBR_BMP_LEN                     (1024)
#define TCG_DS_BMP_LEN                      (81)
#define TCG_MBRDS_BMP_LEN                   (1105)

#define TCG_MBR_CLEAR                       (0x1)
#define TCG_DS_CLEAR                        (0x2)
#define TCG_TEMP_MBR_CLEAR                  (0x4)
#define TCG_TEMP_DS_CLEAR                   (0x8)


// TCG Status Definition
#define TCG_ACTIVATED                       0x01
#define MBR_SHADOW_MODE                     0x02
#define TCG_NO_PSID                         0x04
#define TCG_TBL_ERR                         0x08

// #define GLOBAL_RANGE_CNT                1
// #define LOCAL_RANGE_CNT                 32
// #define LOCKING_RANGE_CNT               (GLOBAL_RANGE_CNT + LOCAL_RANGE_CNT)
// #define NG_LOCKING_RANGE_START          (LOCAL_RANGE_CNT)

// Block SID Auth status
// #define SID_VALUE_CHANGED               0x10
#define SID_BLOCKED                         0x20
#define SID_HW_RESET                        0x40

#define TCG_DOMAIN_NORMAL                   0
#define TCG_DOMAIN_SHADOW                   1
#define TCG_DOMAIN_DUMMY                    2
#define TCG_DOMAIN_ERROR                    3


// NAND config parameter EPX setting
#define CFG_UDATA_PER_PAGE              16384           //1page = 16K
#define mNUM_AU_PER_PAGE                CFG_UDATA_PER_PAGE/2048
#define CFG_PAGE_ADDR_BIT_CNT           8
#define CFG_CH_BIT_CNT                  gNfInfo.bitsCh   //CH
#define CFG_CE_BIT_CNT                  gNfInfo.bitsCe   //CE
#define CFG_CHANNEL_CNT                 (1 << CFG_CH_BIT_CNT)
#define CFG_CE_CNT                      (1 << CFG_CE_BIT_CNT)
#define CFG_LBA_PER_LAA                 (4096 / 512)

#define L2P_PAGE_CNT                    5               // ED1 setting

#define TCG_SSC_EDRIVE                  0xEE
#define TCG_SSC_OPAL                    0xDD
#define TCG_SSC_PYRITE                  0xCC

#define TCG_G1_TAG                      0x11110000
#define TCG_G2_TAG                      0x22220000
#define TCG_G3_TAG                      0x33330000
#define TCG_END_TAG                     0x454E4454

#define TCG_MISCNOR_VER                 0x00000001    //0.0001
#define TCG_NOR_DFTBL_IDX               3
#define TCG_NOR_DFTBL_CNT               1

//ATA definition
#define ATA_TRUSTED_RECEIVE         0x5C
#define ATA_TRUSTED_RECEIVE_DMA     0x5D
#define ATA_TRUSTED_SEND            0x5E
#define ATA_TRUSTED_SEND_DMA        0x5F

//TPer Definition
#if 1 //_TCG_==TCG_OPAL
    #define BASE_COMID              0x1001      //0x07FE
#elif _TCG_==TCG_EDRV
    #define BASE_COMID              0x1002
#elif _TCG_==TCG_PYRITE
    #define BASE_COMID              0x1003
#endif
#define BASE_SPSESSION_ID           0x1001


#define PropertiesAmount            25
#define HostPropertiesCnt           6
#define TperPropertiesCnt           15

//H2TP properties table
#define HOST_MAX_COMPKT_SZ          0x800
#define HOST_MAX_PKT_SZ             0x7EC
#define HOST_MAX_INDTKN_SZ          0x7C8

// TP2H properties table
#define MAX_COMPKT_SZ               (0xC000)  //change from 0x2000 to 0x2494 for WareSystem AP
#define MAX_PKT_SZ                  (MAX_COMPKT_SZ-20)
#define MAX_INDTKN_SZ               (MAX_COMPKT_SZ-56)

#define TCG_ACT_IN_OPAL()           (mSgUser.range == 0)                // activated in Opal_Mode
#define TCG_ACT_IN_ALL_SU()         ((mSgUser.range & 0x1ff) == 0x1ff)  // activated in Entire_Single_User_Mode

#define eMaxSetParamCnt             32

#define TCG_LAA_ACCESS_ENABLE           (TRUE)
#define TCG_LAA_ACCESS_TIMEOUT          (10) // seconds

#define MAX_NAMESPACE_CNT               (16)

#define TcgSyInTableFlush()    SyIn_Synchronize(SI_AREA_SECURITY, SYSINFO_WRITE, SI_SYNC_BY_TCG, TCG_SFH_DBG_TAG, NULL, TRUE)

#if 1//_SIGNPOLICY_ == SIGNPOLICY_Debug
    #define TCG_SFH_DBG_TAG (DWTAG2HEX('D', 'B', 'G', 'T'))
#endif

#if _TCG_ != TCG_PYRITE
  #if _TCG_ == TCG_EDRV
    #define TCG_DEVICE_TYPE             TCG_SSC_EDRIVE
  #else
    #define TCG_DEVICE_TYPE             TCG_SSC_OPAL
  #endif

  #define TCG_TBL_ID                    0x4F70616C  //Opal
  #define TCG_TBL_VER                   0x0330

  #define LOCKING_RANGE_CNT             8   //total locking range: 9 (=1+8, including global range)
  #define TCG_ADMINCNT                  4
  #define TCG_USERCNT                   (LOCKING_RANGE_CNT+1)

  #define TCG_FS_BLOCK_SID_AUTH         TRUE
  #define TCG_FS_PSID                   TRUE
#else
  #define TCG_DEVICE_TYPE               TCG_SSC_PYRITE

  #define TCG_TBL_ID                    0x50797269  //Pyri
  #define TCG_TBL_VER                   0x0320

  #define LOCKING_RANGE_CNT             0   //GlobalRange only
  #define TCG_ADMINCNT                  1
  #define TCG_USERCNT                   2
  #define TCG_FS_BLOCK_SID_AUTH         FALSE
#if 0 //(TCG_PYRITE_VER==1)   //Mark off this setting, use Pyrite2 table for Pyrite1
  #define TCG_FS_PSID                   FALSE
#else
  #define TCG_FS_PSID                   TRUE
#endif
  #define LOCKING_RANGE_CNT         0   //GlobalRange only
  #define TCG_ADMINCNT              1
  #define TCG_USERCNT               2
#endif

#if _TCG_ == TCG_NONE   // FDE Drive (for Facebook)
    #define AES_RANGE_CNT               NVME_NUM_OF_NAMESPACES
#else                   // TCG Drive
    #define AES_RANGE_CNT               (LOCKING_RANGE_CNT + 1)
#endif

#define TCG_LOGICALBLOCKSIZE            512
//#define TCG_ALIGNMENTGRANULARITY      (CFG_UDATA_PER_PAGE/LBA_SIZE_IN_BYTE)  //8KB=16LBA, 16KB=32LBA
#define TCG_ALIGNMENTGRANULARITY        (HAU_SIZE/512)       // 4KB = 8LBA

#define TCG_LOWESTALIGNED_LBA           0
#define G4G5_LAA_AMOUNT_LIMIT           0x4800  // ED1 setting, 18432

#define DSTBL_ALIGNMENT                 1       //byte
#define DSTBL_MAX_NUM                   (LOCKING_RANGE_CNT + 1)

#define AES_KEY_UN_WRAP_OPAL_LEN        (640/32)
#define AES_KEY_UN_WRAP_TCG_OPAL_LEN    32

#define BCM_BUF_DWSZ                    0x1000  //4KB x 4
//------------------------------------------------------
#define UID_NULL                        (0x0000000000000000)

//UID for SessionManager
#define UID_THISSP                      0x00000000000001
#define SMUID                           0x000000000000FF
//SessionManager Method UID
#define SM_MTD_PROPERTIES               0x000000000000FF01      // Properties
#define SM_MTD_STARTSESSION             0x000000000000FF02      // StartSession
#define SM_MTD_SYNCSESSION              0x000000000000FF03      // SyncSession
// #define SM_MTD_StartTrustedSession      0x000000000000FF04    // StartTrustedSession
// #define SM_MTD_SyncTrustedSession       0x000000000000FF05    // SyncTrustedSession
#define SM_MTD_CLOSESESSION             0x000000000000FF06      // CloseSession

//UID for Column Type
#define UID_CT_AUTHORITY_OBJECT_REF     (0x0000000500000C05)
#define UID_CT_BOOLEAN_ACE              (0x000000050000040E)

//UID for AdminSP:
//SPInfo Table
//#define UID_ADMIN_SPINFO_ADMIN            (0x0000000200000001)
#define UID_SPINFO                      (0x0000000200000001)

//SPTemplate Table
#define UID_SPTEMPLATE                  (0x0000000300000000)
#define UID_SPTEMPLATE_1                (0x0000000300000001)
#define UID_SPTEMPLATE_2                (0x0000000300000002)

//Table Table
#define UID_TABLE                       (0x0000000100000000)
#define UID_TABLE_TABLE                 (0x0000000100000001)
#define UID_TABLE_SPINFO                (0x0000000100000002)
#define UID_TABLE_SPTEMPLATES           (0x0000000100000003)
#define UID_TABLE_METHODID              (0x0000000100000006)
#define UID_TABLE_ACCESSCONTROL         (0x0000000100000007)
#define UID_TABLE_ACE                   (0x0000000100000008)
#define UID_TABLE_AUTHORITY             (0x0000000100000009)
#define UID_TABLE_CPIN                  (0x000000010000000B)
#define UID_TABLE_TPERINFO              (0x0000000100000201)
#define UID_TABLE_TEMPLATE              (0x0000000100000204)
#define UID_TABLE_SP                    (0x0000000100000205)
#define UID_TABLE_REMOVALMECHANISM      (0x0000000100001101)    //Pyrite v2.00

//MethodID Table
#define UID_METHODID                    (0x0000000600000000)
#define UID_METHODID_NEXT               (0x0000000600000008)
#define UID_METHODID_GETACL             (0x000000060000000D)
#define UID_METHODID_GET                (0x0000000600000016)
#define UID_METHODID_SET                (0x0000000600000017)
#define UID_METHODID_AUTHENTICATE       (0x000000060000001C)    //Opal2
#define UID_METHODID_REVERT             (0x0000000600000202)
#define UID_METHODID_ACTIVATE           (0x0000000600000203)
#define UID_METHODID_RANDOM             (0x0000000600000601)    //Opal2
#define UID_METHODID_GENKEY             (0x0000000600000010)
#define UID_METHODID_REVERTSP           (0x0000000600000011)
#define UID_METHODID_REACTIVATE         (0x0000000600000801)    //SingleUserMode FS
#define UID_METHODID_ERASE              (0x0000000600000803)    //SingleUserMode FS


//AccessControl Table: x
#define UID_ACCESSCONTROL               (0x0000000700000000)

//ACE Table
#define UID_ACE                         (0x0000000800000000)
#define UID_ACE_ANYBODY                 (0x0000000800000001)
#define UID_ACE_ADMIN                   (0x0000000800000002)
#define UID_ACE_MAKERS_SET_ENABLED      (0x0000000800030001)
#define UID_ACE_CPIN_SID_GET_NOPIN      (0x0000000800008C02)
#define UID_ACE_CPIN_SID_SET_PIN        (0x0000000800008C03)
#define UID_ACE_CPIN_MSID_GET_PIN       (0x0000000800008C04)
#define UID_ACE_CPIN_GET_PSID_NOPIN     (0x00000008000100e1)    //PSID
#define UID_ACE_CPIN_ADMINS_SET_PIN     (0x000000080003A001)    //Opal2
#define UID_ACE_TPERINFO_SET_PRESET     (0x0000000800030003)    //Opal2
#define UID_ACE_SP_SID                  (0x0000000800030002)
#define UID_ACE_SP_PSID                 (0x00000008000100e0)

//Authority Table
#define UID_AUTHORITY                   (0x0000000900000000)
#define UID_AUTHORITY_ANYBODY           (0x0000000900000001)
#define UID_AUTHORITY_ADMINS            (0x0000000900000002)
#define UID_AUTHORITY_MAKERS            (0x0000000900000003)
#define UID_AUTHORITY_SID               (0x0000000900000006)
#define UID_AUTHORITY_PSID              (0x000000090001FF01)    //eDrive

#define UID_AUTHORITY_ADMADMIN1         (0x0000000900000201)
#define UID_AUTHORITY_ADMADMIN2         (0x0000000900000202)
#define UID_AUTHORITY_ADMADMIN3         (0x0000000900000203)
#define UID_AUTHORITY_ADMADMIN4         (0x0000000900000204)

//C_PIN Table
#define UID_CPIN                        (0x0000000B00000000)    //CPIN Table
#define UID_CPIN_SID                    (0x0000000B00000001)
#define UID_CPIN_MSID                   (0x0000000B00008402)

#define UID_CPIN_ADMADMIN1              (0x0000000B00000201)
#define UID_CPIN_ADMADMIN2              (0x0000000B00000202)
#define UID_CPIN_ADMADMIN3              (0x0000000B00000203)
#define UID_CPIN_ADMADMIN4              (0x0000000B00000204)

#define UID_CPIN_PSID                   (0x0000000B0001FF01)    //eDriver

//TPerInfo Table
#define UID_TPERINFO                    (0x0000020100030001)

//Template Table
#define UID_TEMPLATE                    (0x0000020400000000)
#define UID_TEMPLATE_BASE               (0x0000020400000001)
#define UID_TEMPLATE_ADMIN              (0x0000020400000002)
#define UID_TEMPLATE_LOCKING            (0x0000020400000006)
#define UID_TEMPLATE_INTERFACECONTROL   (0x0000020400000007)

//SP Table
#define UID_SP                          (0x0000020500000000)
#define UID_SP_ADMIN                    (0x0000020500000001)
#define UID_SP_LOCKING                  (0x0000020500000002)

//UID for LockingSP:
//SPInfo Table
//#define UID_LOCKING_SPInfo_Locking      (0x0000000200000001)

//SPTemplate Table, ?? check Table 245 and Table 21 ??
//#define UID_LOCKING_SPTemplate_Base     (0x0000000300000001)
//#define UID_LOCKING_SPTemplate_Locking  (0x0000000300000002)
//#define UID_LOCKING_SPTemplate_InterfaceControl (0x0000000300000003)

//Table Table
//#define UID_TABLE_TABLE       (0x0000000100000001)
//#define UID_TABLE_SPInfo      (0x0000000100000002)
//#define UID_TABLE_SPTemplates (0x0000000100000003)
//#define UID_TABLE_METHODID    (0x0000000100000006)
//#define UID_TABLE_AccessControl   (0x0000000100000007)
//#define UID_TABLE_ACE            (0x0000000100000008)
//#define UID_TABLE_AUTHORITY   (0x0000000100000009)
//#define UID_TABLE_CPIN        (0x000000010000000B)
#define UID_TABLE_SECRETPROTECT         (0x000000010000001D)    //Opal2
#define UID_TABLE_LOCKINGINFO           (0x0000000100000801)
#define UID_TABLE_LOCKING               (0x0000000100000802)
#define UID_TABLE_MBRCONTROL            (0x0000000100000803)
#define UID_TABLE_MBR                   (0x0000000100000804)
#define UID_TABLE_K_AES_128             (0x0000000100000805)
#define UID_TABLE_K_AES_256             (0x0000000100000806)
#define UID_TABLE_RESTRICTEDCOMMANDS    (0x0000000100000C01)

#define UID_TABLE_DATASTORE     (0x0000000100001001)
#define UID_TABLE_DATASTORE2    (0x0000000100001002)    //FS: DataStore
#define UID_TABLE_DATASTORE3    (0x0000000100001003)
#define UID_TABLE_DATASTORE4    (0x0000000100001004)
#define UID_TABLE_DATASTORE5    (0x0000000100001005)
#define UID_TABLE_DATASTORE6    (0x0000000100001006)
#define UID_TABLE_DATASTORE7    (0x0000000100001007)
#define UID_TABLE_DATASTORE8    (0x0000000100001008)
#define UID_TABLE_DATASTORE9    (0x0000000100001009)


//MethodID Table

//AccessControl Table: x

//ACE Table
//#define UID_ACE_ANYBODY         (0x0000000800000001)
//#define UID_ACE_ADMIN           (0x0000000800000002)
#define UID_ACE_ANYBODY_GET_COMMONNAME      (0x0000000800000003)    //Opal2
#define UID_ACE_ADMINS_SET_COMMONNAME       (0x0000000800000004)    //Opal2
#define UID_ACE_ACE_GET_ALL                 (0x0000000800038000)
#define UID_ACE_ACE_SET_BOOLEANEXPRESSION   (0x0000000800038001)
#define UID_ACE_AUTHORITY_GET_ALL           (0x0000000800039000)
#define UID_ACE_AUTHORITY_SET_ENABLED       (0x0000000800039001)
#define UID_ACE_USER1_SET_COMMONNAME        (0x0000000800044001)    //Opal2
#define UID_ACE_USER2_SET_COMMONNAME        (0x0000000800044002)    //Opal2
#define UID_ACE_USER3_SET_COMMONNAME        (0x0000000800044003)    //Opal2
#define UID_ACE_USER4_SET_COMMONNAME        (0x0000000800044004)    //Opal2
#define UID_ACE_USER5_SET_COMMONNAME        (0x0000000800044005)    //Opal2
#define UID_ACE_USER6_SET_COMMONNAME        (0x0000000800044006)    //Opal2
#define UID_ACE_USER7_SET_COMMONNAME        (0x0000000800044007)    //Opal2
#define UID_ACE_USER8_SET_COMMONNAME        (0x0000000800044008)    //Opal2
#define UID_ACE_USER9_SET_COMMONNAME        (0x0000000800044009)    //Opal2

#define UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN  (0x000000080003A000)
#define UID_ACE_C_PIN_ADMINS_SET_PIN        (0x000000080003A001)
#define UID_ACE_C_PIN_USER_SET_PIN          (0x000000080003A800)
#define UID_ACE_C_PIN_USER1_SET_PIN         (0x000000080003A801)
#define UID_ACE_C_PIN_USER2_SET_PIN         (0x000000080003A802)
#define UID_ACE_C_PIN_USER3_SET_PIN         (0x000000080003A803)
#define UID_ACE_C_PIN_USER4_SET_PIN         (0x000000080003A804)
#define UID_ACE_C_PIN_USER5_SET_PIN         (0x000000080003A805)
#define UID_ACE_C_PIN_USER6_SET_PIN         (0x000000080003A806)
#define UID_ACE_C_PIN_USER7_SET_PIN         (0x000000080003A807)
#define UID_ACE_C_PIN_USER8_SET_PIN         (0x000000080003A808)
#define UID_ACE_C_PIN_USER9_SET_PIN         (0x000000080003A809)

#define UID_ACE_K_AES_MODE                      (0x000000080003BFFF)
#define UID_ACE_K_AES_256_GLOBALRANGE_GENKEY    (0x000000080003B800)
#define UID_ACE_K_AES_256_RANGE1_GENKEY         (0x000000080003B801)
#define UID_ACE_K_AES_256_RANGE2_GENKEY         (0x000000080003B802)
#define UID_ACE_K_AES_256_RANGE3_GENKEY         (0x000000080003B803)
#define UID_ACE_K_AES_256_RANGE4_GENKEY         (0x000000080003B804)
#define UID_ACE_K_AES_256_RANGE5_GENKEY         (0x000000080003B805)
#define UID_ACE_K_AES_256_RANGE6_GENKEY         (0x000000080003B806)
#define UID_ACE_K_AES_256_RANGE7_GENKEY         (0x000000080003B807)
#define UID_ACE_K_AES_256_RANGE8_GENKEY         (0x000000080003B808)
#define UID_ACE_LOCKING_GRANGE_GET_RANGESTARTTOACTIVEKEY   (0x000000080003D000)
#define UID_ACE_LOCKING_RANGE1_GET_RANGESTARTTOACTIVEKEY   (0x000000080003D001)
#define UID_ACE_LOCKING_RANGE2_GET_RANGESTARTTOACTIVEKEY   (0x000000080003D002)
#define UID_ACE_LOCKING_RANGE3_GET_RANGESTARTTOACTIVEKEY   (0x000000080003D003)
#define UID_ACE_LOCKING_RANGE4_GET_RANGESTARTTOACTIVEKEY   (0x000000080003D004)
#define UID_ACE_LOCKING_RANGE5_GET_RANGESTARTTOACTIVEKEY   (0x000000080003D005)
#define UID_ACE_LOCKING_RANGE6_GET_RANGESTARTTOACTIVEKEY   (0x000000080003D006)
#define UID_ACE_LOCKING_RANGE7_GET_RANGESTARTTOACTIVEKEY   (0x000000080003D007)
#define UID_ACE_LOCKING_RANGE8_GET_RANGESTARTTOACTIVEKEY   (0x000000080003D008)
#define UID_ACE_LOCKING_GRANGE_SET_RDLOCKED         (0x000000080003E000)
#define UID_ACE_LOCKING_RANGE1_SET_RDLOCKED         (0x000000080003E001)
#define UID_ACE_LOCKING_RANGE2_SET_RDLOCKED         (0x000000080003E002)
#define UID_ACE_LOCKING_RANGE3_SET_RDLOCKED         (0x000000080003E003)
#define UID_ACE_LOCKING_RANGE4_SET_RDLOCKED         (0x000000080003E004)
#define UID_ACE_LOCKING_RANGE5_SET_RDLOCKED         (0x000000080003E005)
#define UID_ACE_LOCKING_RANGE6_SET_RDLOCKED         (0x000000080003E006)
#define UID_ACE_LOCKING_RANGE7_SET_RDLOCKED         (0x000000080003E007)
#define UID_ACE_LOCKING_RANGE8_SET_RDLOCKED         (0x000000080003E008)
#define UID_ACE_LOCKING_GRANGE_SET_WRLOCKED         (0x000000080003E800)
#define UID_ACE_LOCKING_RANGE1_SET_WRLOCKED         (0x000000080003E801)
#define UID_ACE_LOCKING_RANGE2_SET_WRLOCKED         (0x000000080003E802)
#define UID_ACE_LOCKING_RANGE3_SET_WRLOCKED         (0x000000080003E803)
#define UID_ACE_LOCKING_RANGE4_SET_WRLOCKED         (0x000000080003E804)
#define UID_ACE_LOCKING_RANGE5_SET_WRLOCKED         (0x000000080003E805)
#define UID_ACE_LOCKING_RANGE6_SET_WRLOCKED         (0x000000080003E806)
#define UID_ACE_LOCKING_RANGE7_SET_WRLOCKED         (0x000000080003E807)
#define UID_ACE_LOCKING_RANGE8_SET_WRLOCKED         (0x000000080003E808)
#define UID_ACE_LOCKING_GLBLRNG_ADMINS_SET          (0x000000080003F000)
#define UID_ACE_LOCKING_ADMINS_RANGESTARTTOLOCKED   (0x000000080003F001)
#define UID_ACE_MBRCONTROL_ADMINS_SET               (0x000000080003F800)
#define UID_ACE_MBRCONTROL_SET_DONE                 (0x000000080003F801)
#define UID_ACE_DATASTORE_GET_ALL                   (0x000000080003FC00)
#define UID_ACE_DATASTORE_SET_ALL                   (0x000000080003FC01)
#define UID_ACE_DATASTORE2_GET_ALL                  (0x000000080003FC02)    //FS_DataStore
#define UID_ACE_DATASTORE2_SET_ALL                  (0x000000080003FC03)    //FS_DataStore
#define UID_ACE_DATASTORE3_GET_ALL                  (0x000000080003FC04)    //FS_DataStore
#define UID_ACE_DATASTORE3_SET_ALL                  (0x000000080003FC05)    //FS_DataStore
#define UID_ACE_DATASTORE4_GET_ALL                  (0x000000080003FC06)    //FS_DataStore
#define UID_ACE_DATASTORE4_SET_ALL                  (0x000000080003FC07)    //FS_DataStore
#define UID_ACE_DATASTORE5_GET_ALL                  (0x000000080003FC08)    //FS_DataStore
#define UID_ACE_DATASTORE5_SET_ALL                  (0x000000080003FC09)    //FS_DataStore
#define UID_ACE_DATASTORE6_GET_ALL                  (0x000000080003FC0A)    //FS_DataStore
#define UID_ACE_DATASTORE6_SET_ALL                  (0x000000080003FC0B)    //FS_DataStore
#define UID_ACE_DATASTORE7_GET_ALL                  (0x000000080003FC0C)    //FS_DataStore
#define UID_ACE_DATASTORE7_SET_ALL                  (0x000000080003FC0D)    //FS_DataStore
#define UID_ACE_DATASTORE8_GET_ALL                  (0x000000080003FC0E)    //FS_DataStore
#define UID_ACE_DATASTORE8_SET_ALL                  (0x000000080003FC0F)    //FS_DataStore
#define UID_ACE_DATASTORE9_GET_ALL                  (0x000000080003FC10)    //FS_DataStore
#define UID_ACE_DATASTORE9_SET_ALL                  (0x000000080003FC11)    //FS_DataStore

#define UID_ACE_LOCKING_GRANGE_SET_READTOLOR        (0x0000000800040000)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE1_SET_READTOLOR        (0x0000000800040001)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE2_SET_READTOLOR        (0x0000000800040002)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE3_SET_READTOLOR        (0x0000000800040003)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE4_SET_READTOLOR        (0x0000000800040004)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE5_SET_READTOLOR        (0x0000000800040005)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE6_SET_READTOLOR        (0x0000000800040006)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE7_SET_READTOLOR        (0x0000000800040007)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE8_SET_READTOLOR        (0x0000000800040008)    //FS: SingleUserMode

#define UID_ACE_LOCKING_RANGE1_SET_RANGE            (0x0000000800041001)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE2_SET_RANGE            (0x0000000800041002)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE3_SET_RANGE            (0x0000000800041003)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE4_SET_RANGE            (0x0000000800041004)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE5_SET_RANGE            (0x0000000800041005)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE6_SET_RANGE            (0x0000000800041006)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE7_SET_RANGE            (0x0000000800041007)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE8_SET_RANGE            (0x0000000800041008)    //FS: SingleUserMode

#define UID_ACE_CPIN_ANYBODY_GET_NOPIN              (0x0000000800042000)    //FS: SingleUserMode
#define UID_ACE_SP_REACTIVATE_ADMIN                 (0x0000000800042001)    //FS: SingleUserMode

#define UID_ACE_LOCKING_GRANGE_ERASE                (0x0000000800043000)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE1_ERASE                (0x0000000800043001)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE2_ERASE                (0x0000000800043002)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE3_ERASE                (0x0000000800043003)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE4_ERASE                (0x0000000800043004)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE5_ERASE                (0x0000000800043005)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE6_ERASE                (0x0000000800043006)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE7_ERASE                (0x0000000800043007)    //FS: SingleUserMode
#define UID_ACE_LOCKING_RANGE8_ERASE                (0x0000000800043008)    //FS: SingleUserMode


//Authority Table
//#define UID_AUTHORITY_ANYBODY (0x0000000900000001)
//#define UID_AUTHORITY_ADMINS  (0x0000000900000002)
#define UID_AUTHORITY_ADMINX    (0x0000000900010000)
#define UID_AUTHORITY_ADMIN1    (0x0000000900010001)
#define UID_AUTHORITY_ADMIN2    (0x0000000900010002)
#define UID_AUTHORITY_ADMIN3    (0x0000000900010003)
#define UID_AUTHORITY_ADMIN4    (0x0000000900010004)
#define UID_AUTHORITY_USERS     (0x0000000900030000)
#define UID_AUTHORITY_USER1     (0x0000000900030001)
#define UID_AUTHORITY_USER2     (0x0000000900030002)
#define UID_AUTHORITY_USER3     (0x0000000900030003)
#define UID_AUTHORITY_USER4     (0x0000000900030004)
#define UID_AUTHORITY_USER5     (0x0000000900030005)
#define UID_AUTHORITY_USER6     (0x0000000900030006)
#define UID_AUTHORITY_USER7     (0x0000000900030007)
#define UID_AUTHORITY_USER8     (0x0000000900030008)
#define UID_AUTHORITY_USER9     (0x0000000900030009)

//C_PIN Table
#define UID_CPIN_ADMIN1         (0x0000000B00010001)
#define UID_CPIN_ADMIN2         (0x0000000B00010002)
#define UID_CPIN_ADMIN3         (0x0000000B00010003)
#define UID_CPIN_ADMIN4         (0x0000000B00010004)
#define UID_CPIN_USER1          (0x0000000B00030001)
#define UID_CPIN_USER2          (0x0000000B00030002)
#define UID_CPIN_USER3          (0x0000000B00030003)
#define UID_CPIN_USER4          (0x0000000B00030004)
#define UID_CPIN_USER5          (0x0000000B00030005)
#define UID_CPIN_USER6          (0x0000000B00030006)
#define UID_CPIN_USER7          (0x0000000B00030007)
#define UID_CPIN_USER8          (0x0000000B00030008)
#define UID_CPIN_USER9          (0x0000000B00030009)

//SecretProtect
#define UID_SECRETPROTECT       (0x0000001D00000000)
#define UID_SECRETPROTECT_128   (0x0000001D0000001D)    //Opal2
#define UID_SECRETPROTECT_256   (0x0000001D0000001E)    //Opal2

//LockingInfo Table
#define UID_LOCKINGINFO         (0x0000080100000001)

//Locking Table
#define UID_LOCKING             (0x0000080200000000)
#define UID_LOCKING_GRANGE      (0x0000080200000001)
#define UID_LOCKING_RANGE1      (0x0000080200030001)
#define UID_LOCKING_RANGE2      (0x0000080200030002)
#define UID_LOCKING_RANGE3      (0x0000080200030003)
#define UID_LOCKING_RANGE4      (0x0000080200030004)
#define UID_LOCKING_RANGE5      (0x0000080200030005)
#define UID_LOCKING_RANGE6      (0x0000080200030006)
#define UID_LOCKING_RANGE7      (0x0000080200030007)
#define UID_LOCKING_RANGE8      (0x0000080200030008)
#define UID_LOCKING_RANGE       (0x0000080200030000)

//MBRControl Table
#define UID_MBRCONTROL          (0x0000080300000001)

#define UID_MBR                 (0x0000080400000000)

//K_AES_256 Table
#define UID_K_AES_256               (0x0000000100000806)    //(0x0000080600000000)
#define UID_K_AES_256_GRANGE_KEY    (0x0000080600000001)
#define UID_K_AES_256_RANGE1_KEY    (0x0000080600030001)
#define UID_K_AES_256_RANGE2_KEY    (0x0000080600030002)
#define UID_K_AES_256_RANGE3_KEY    (0x0000080600030003)
#define UID_K_AES_256_RANGE4_KEY    (0x0000080600030004)
#define UID_K_AES_256_RANGE5_KEY    (0x0000080600030005)
#define UID_K_AES_256_RANGE6_KEY    (0x0000080600030006)
#define UID_K_AES_256_RANGE7_KEY    (0x0000080600030007)
#define UID_K_AES_256_RANGE8_KEY    (0x0000080600030008)

#define UID_DATASTORETYPE       (0x0000100000000000)
#define UID_DATASTORE           (0x0000100100000000)
#define UID_DATASTORE2          (0x0000100200000000)    //FS: DataStore
#define UID_DATASTORE3          (0x0000100300000000)    //FS: DataStore
#define UID_DATASTORE4          (0x0000100400000000)    //FS: DataStore
#define UID_DATASTORE5          (0x0000100500000000)    //FS: DataStore
#define UID_DATASTORE6          (0x0000100600000000)    //FS: DataStore
#define UID_DATASTORE7          (0x0000100700000000)    //FS: DataStore
#define UID_DATASTORE8          (0x0000100800000000)    //FS: DataStore
#define UID_DATASTORE9          (0x0000100900000000)    //FS: DataStore
//#define UID_DSx                 (0x00FF000000000000)
//#define UID_DS2                 (0x00F1000000000000)
//#define UID_DS3                 (0x00F2000000000000)
//#define UID_DS4                 (0x00F3000000000000)
//#define UID_DS5                 (0x00F4000000000000)
//#define UID_DS6                 (0x00F5000000000000)
//#define UID_DS7                 (0x00F6000000000000)
//#define UID_DS8                 (0x00F7000000000000)
//#define UID_DS9                 (0x00F8000000000000)

//#define UID_SUR0                (0xF000000000000000)    //FS: SingleUserMode
//#define UID_SUR1                (0xF100000000000000)    //FS: SingleUserMode
//#define UID_SUR2                (0xF200000000000000)    //FS: SingleUserMode
//#define UID_SUR3                (0xF100000000000000)    //FS: SingleUserMode
//#define UID_SUR4                (0xF100000000000000)    //FS: SingleUserMode
//#define UID_SUR5                (0xF100000000000000)    //FS: SingleUserMode
//#define UID_SUR6                (0xF100000000000000)    //FS: SingleUserMode
//#define UID_SUR7                (0xF100000000000000)    //FS: SingleUserMode
//#define UID_SUR8                (0xF100000000000000)    //FS: SingleUserMode
#define UID_FF                  (0xFFFFFFFF00000000)

//Token Definition
#define TOK_STARTLIST           0xF0
#define TOK_ENDLIST             0xF1
#define TOK_STARTNAME           0xF2
#define TOK_ENDNAME             0xF3
#define TOK_CALL                0xF8
#define TOK_ENDOFDATA           0xF9
#define TOK_ENDOFSESSION        0xFA
#define TOK_STARTTRANSACTION    0xFB
#define TOK_ENDTRANSACTION      0xFC
#define TOK_EMPTY               0xFF

//Method Status Code Definition
#define STS_SUCCESS                     0x00
#define STS_NOT_AUTHORIZED              0x01
//#define STS_OBSOLETE                       0x02
#define STS_OVER_MAX_SUBPACKETS         0x02
#define STS_SP_BUSY                     0x03
#define STS_SP_FAILED                   0x04
#define STS_SP_DISABLED                 0x05
#define STS_SP_FROZEN                   0x06
#define STS_NO_SESSIONS_AVAILABLE       0x07
#define STS_UNIQUENESS_CONFLICT         0x08
#define STS_INSUFFICIENT_SPACE          0x09
#define STS_INSUFFICIENT_ROWS           0x0A
#define STS_INVALID_METHOD              0x0B
#define STS_INVALID_PARAMETER           0x0C
//0x0D
//0x0E
#define STS_TPER_MALFUNCTION            0x0F
#define STS_TRANSACTION_FAILURE         0x10
#define STS_RESPONSE_OVERFLOW           0x11
#define STS_AUTHORITY_LOCKED_OUT        0x12
#define STS_FAIL                        0x3F

#define STS_SUCCESS_THEN_ABORT          0xE0FF    //internal use only, status is success but need to close session (RevertSP)
#define STS_STAY_IN_IF_SEND             0xF0FF    //internal use only, it should keep gTcgCmdState at "ST_AWAIT_IF_SEND"
#define STS_SESSION_ABORT               0xFFFF    //internal use only
#define STS_1667_NO_DATA_RETURN         0xF8FF

//#ifdef TCG_EDRIVE
#define TCG_1667_PROBECMD               0x0001  //Index (HiByte) + Cmd (LoByte)
#define TCG_1667_GETSILOCAP             0x0101
#define TCG_1667_TRANSFER               0x0102
#define TCG_1667_RESET                  0x0103
#define TCG_1667_GETRESULT              0x0104
#define TCG_1667_TPERRESET              0x0105

#define STS_1667_SUCCESS                0x00
#define STS_1667_FAILURE                0x80
#define STS_1667_INV_PARAMETER_COMBI    0xF7
#define STS_1667_INV_PARAMETER_LENGTH   0xF8
#define STS_1667_INCONSISTENT_PCLENGTH  0xF9
#define STS_1667_INV_SILO               0xFA
#define STS_1667_INCOMPLETE_COMMAND     0xFB
#define STS_1667_INV_PARAMETER          0xFC
#define STS_1667_SP_SEQUENCE_REJECTION  0xFD
#define STS_1667_NO_PROBE               0xFE
#define STS_1667_RESERVED_FUNCTION      0xFF

#define STS_1667_DEFAULT_BEHAVIOR       0x01    //Probe Silo
#define STS_1667_UNSUPPORTED_HOST_VER   0x81

#define STS_1667_INV_TX_LEN_ON_POUT     0x81    //TCG Silo
#define STS_1667_INV_TCG_COMID          0x82
#define STS_1667_TCG_SYNC_VIOLATION     0x83

//error code for TCG SIIS
#define STS_TPER_SUCCESS                    STS_1667_SUCCESS
#define STS_TPER_INVALID_SEC_PID_PARAM      STS_1667_INV_TCG_COMID
#define STS_TPER_INVALID_TX_PARAM_SEND      STS_1667_INV_TX_LEN_ON_POUT
#define STS_TPER_OTHER_INVALID_CMD_PARAM    STS_1667_INV_TCG_COMID
#define STS_TPER_SYNC_PROTOCOL_VIOLATION    STS_1667_TCG_SYNC_VIOLATION
#define STS_TPER_DATA_PROTECTION_ERROR      //
#define STS_TPER_INVALID_SEC_STATE          //
#define STS_TPER_ACCESS_DENIED              //

//  Constants definitions: EP7 AplSecureModule.h
#define SHA256_DIGEST_SIZE      (256 / 8)

#define PBKDF2_SALT_LEN         32
#define PBKDF2_ITER_CNT         10
//DRBG
#define KDF_MAX_INPUT_LEN   60
#define KDF_MAX_ITERATIONS  255
#define KDF_KEY_SIZE        32
#define KDF_HASH_SIZE       KDF_KEY_SIZE
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define LoByte(i) *((U8*)&i)
#define HiByte(i) *(((U8*)&i)+1)
#define LoWord(i) *((U16*)&i)
#define HiWord(i) *(((U16*)&i)+1)
#define LoLong(i) *((U32*)&i)
#define HiLong(i) *(((U32*)&i)+1)
#define mBIT(n)   (1 << (n))

#define TCG_PRINTF(F,args...)        Debug_Log(cLogTcg, cLogInfo, ("[TCG] " F, ##args)) ///< Debug message print out

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
typedef union
{
    U32    all;
    struct
    {
        U32 page   : 10;
        U32 cell   : 8;
        U32 rsvd   : 14;
    }pc;
} tTcgLogAddr;
typedef struct
{
    U8      dev;
    U8      ch;
    U8      il;
    U8      page;
    U8      row;
} tTcgAdrForm;

typedef enum{
    tIDLE,
    tREAD,
    tWRITE,
    tERASE
} sTcgNvOpType;

typedef enum{
    zGRP1,
    zGRP2,
    zGRP3,
    zGRP4,
    zDATASTORE,
    zMBR,
    zGRP5,
    zMBRTMP,
    zDATASTORETMP
} sTcgGroupZone;

typedef struct
{
    sTcgNvOpType    NvOpType;
    sTcgGroupZone   NvOpGrp;
    U32             NvOpLaaStartIdx;
    U16             NvOpPageCnt;
    U8*             NvOpBufAddr;
    U32             NvOpSeqRdIndex;
    U32             NvOpBaseBlkNo;
    U8              NvOpMultiPageRead;
    U32             NvOpSeqWrIndex;
} sTcg2RWtaskInfo;

//Session Manager param
typedef enum
{
    SESSION_CLOSE,
    SESSION_START,
    SESSION_NG,
    SESSION_NAN = 0x7FFFFFFF
} tSESSION_STATE;

typedef enum
{
    TRNSCTN_IDLE,
    TRNSCTN_ACTIVE,
    TRNSCTN_NAN = 0x7FFFFFFF
} tTRNSCTN_STATE;

typedef enum
{
    ATOM_HALFUID,
    ATOM_UID,
    ATOM_BYTES,
    ATOM_INT,
    ATOM_UNKNOW,
    ATOM_NAN = 0x7FFFFFFF
} tATOM_DEC_TYPE;

typedef enum
{
    BROP_FORMAT_BACKUP,     // Bridge Operater before tcg format and initial
    BROP_FORMAT_RESTORE,    // Bridge Operater after tcg format and initial
    BROP_FWUPDATE_BACKUP,   // Bridge Operater before FW Update
    BROP_FWUPDATE_RESTORE,  // Bridge Operater after FW Update
    BROP_FOB_FORMAT,        // Bridge Operater for FOB Format
    BROP_NAN = 0x7FFFFFFF
} BridgeRoutineOP_t;

typedef enum
{
    TCGHOSTSUBOP_NVMERESETEVENT = 0,
    TCGHOSTSUBOP_NVMECHECKADMIN,
    TCGHOSTSUBOP_ISNSMAEXECUTABLE,
    TCGHOSTSUBOP_NOTIFYNSCHANGE,
    TCGHOSTSUBOP_PREPAREFWUPDATE,
    TCGHOSTSUBOP_CRYPTOFORMAT,
    TCGHOSTSUBOP_SANITIZIE,
    TCGHOSTSUBOP_PSIDACTIVATE,

    TCGHOSTSUBOP_LAST
} TcgHostMsgSubOpTbl_t;

typedef enum{
    TPER_PROCESSING_DONE = 0,
    SET_LOCAL_RANGE_FAIL,
    SET_GLOBAL_RANGE_FAIL,
    SET_KEY_FAIL,
    INVOKING_TCG_TABLE,
    PIE_IMAGE_LOAD_FAIL,
    METHOD_SET_ERROR,
} TcgTraceLogError_t;

typedef enum
{
    cSECURITY_INFO  = 0x00,  ///< Security protocol information
    cTCG_PID_01     = 0x01,
    cTCG_PID_02     = 0x02,

    cNVME_PID_EA    = 0xEA,

    cIEEE1667_PID   = 0xEE,
    cATA_SECURITY   = 0xEF,  ///< ATA Device Server Password Security
    cCCFC_PID       = 0xFC,  ///< KIC Crypto Common Factory Command
    cHAVUC_PID      = 0xFF,
} SecuritySendCmdSECP_t;

typedef struct
{
    U32 IV[4];
    U32 XTSKey[8];
    U32 Tag;
}sTcgRootKeyInfo;

typedef struct
{
    U32 Tag;
    U32 Version;
    U32 ProgramIdx;
}sTcgHeader_Nor;

typedef struct
{
    sTcgHeader_Nor  Header;
    sTcgRootKeyInfo RootKeyInfoNew;
    sTcgRootKeyInfo RootKeyInfoCur;
    U32             CRC;
}sTcgMiscData_Nor;

typedef struct
{
    uint16_t      laas;       ///< laaStart
    uint16_t      laae;       ///< laaEnd
    uint16_t      ssdIndex;   ///< SSD index
    PVOID         pBuffer;    ///< buffer pointer
    uint32_t      param[2];   ///< test function specific parameter 1..6
}sTcgMediaMsg;

//========================================================
// TCG Table Structure Definition and Declaration
//========================================================
#if _TCG_ != TCG_PYRITE         // Opal or eDrv, must include PSID
  #define ADM_ACCESSCTRL_TBLOBJ_CNT     (63 + 5)  //include PSID
  #define ADM_ACE_TBLOBJ_CNT            (11)
  #define ADM_AUTHORITY_TBLOBJ_CNT      (5 + 1)
  #define ADM_CPIN_TBLOBJ_CNT           (3 + 1)
  #define SSC_STRING                    "Opal\0"    //For TPerInfoTbl.SSC
#else
  #if CO_SUPPORT_PSID
  #define ADM_ACCESSCTRL_TBLOBJ_CNT     (63 + 5 - 9)  //include PSID
  #define ADM_ACE_TBLOBJ_CNT            (11 - 3)
  #define ADM_AUTHORITY_TBLOBJ_CNT      (3 + 1)
  #define ADM_CPIN_TBLOBJ_CNT           (2 + 1)
  #else
  #define ADM_ACCESSCTRL_TBLOBJ_CNT     (63+5-12)  //no PSID support
  #define ADM_ACE_TBLOBJ_CNT            (11-5)
  #define ADM_AUTHORITY_TBLOBJ_CNT      (3)
  #define ADM_CPIN_TBLOBJ_CNT           (2)
  #endif

  #define SSC_STRING                    "Pyrite\0"
#endif

//Column Type:
//      VALUE_TYPE: uinteger (get: value)
//      FBYTE_TYPE: byte sequence with fixed length (column size)  (get: Ax b1 ...)
//      VBYTE_TYPE: byte sequence with variable length, first byte is the length (Ax b1...)
//      LIST_TYPE: first byte is the length... (get: F0 b1 ... F1)
//      STRING_TYPE: string in char array (get: Ax ...)
//      STRINGLIST_TYPE: string list in char array, ending with double '/0' (get: F0 Ax ... F1)
typedef enum  {
    VALUE_TYPE,
    FBYTE_TYPE,
    VBYTE_TYPE,
    UID_TYPE,
    LIST_TYPE,
    STRING_TYPE,
    STRINGLIST_TYPE,
    UIDLIST_TYPE,
    UID2_TYPE
} eColType;

#pragma pack(1)
//Column Property
typedef struct
{
    U32   colNo;    //column number
    U8    size;     //column byte count
    U8    colType;  //colType
    U8    dummy[2];
}sColPrty;
#pragma pack()

/* AdminSP Table Declaration */
#pragma pack(1)
typedef struct
{
    U32     ID;
    U32     ver;
} sTcgTblInfo;
#pragma pack()

#pragma pack(1)
typedef struct
{
    U32     tblSize;
    U32     colCnt;
    U32     maxCol;
    U16     rowCnt;
    U16     objSize;
} sTcgTblHdr;
#pragma pack()
//--------------------------------------------------------
// SPInfo Table prototype:
//--------------------------------------------------------
#pragma pack(1)
typedef struct
{
    U64     uid;       //col#0, UID
    U64     spid;
    U8      name[8];
    //U8 size;
    //U8 sizeInUse;
    //U32 spSessionTimeout;
    U32     enabled;   //bool
}sSPInfo_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct
{
    sTcgTblHdr      hdr;
    sColPrty        pty[4];  //column property (# and bytes)
    sSPInfo_TblObj  val[1];  //row obj
}sSPInfo_Tbl;
#pragma pack()

//--------------------------------------------------------
// SPTemplates Table prototype:
//--------------------------------------------------------
#pragma pack(1)
typedef struct
{
    U64     uid;        //col#0, UID
    U64     templateId;
    U8      name[8];
    U8      version[4];
}sSPTemplates_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct
{
    sTcgTblHdr          hdr;
    sColPrty            pty[4];     //column property (# and bytes)
    sSPTemplates_TblObj val[2];     //row obj
}sSPTemplates_Tbl;
#pragma pack()

//--------------------------------------------------------
// Table Table prototype:
//--------------------------------------------------------
#define TBL_K_OBJECT 1
#define TBL_K_BYTE   2

#pragma pack(1)
typedef struct
{
    U64     uid;            //col#0, UID
    U8      name[16];
    U16     kind;           //col#4, Kind
    U8      mGranularity;   //col#13, manGranularity    //maxSize;
    U8      rGranularity;   //col#14
} sTbl_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct
{
    sTcgTblHdr  hdr;
    sColPrty    pty[5];   //column property (# and bytes)
    #if (_TCG_==TCG_PYRITE)   //&& (TCG_PYRITE_VER>=2)
    sTbl_TblObj val[12];  //row obj
    #else
    sTbl_TblObj val[11];  //row obj
    #endif
}sTbl_Tbl;
#pragma pack()

//--------------------------------------------------------
// MethodID Table prototype, Read-Only
//--------------------------------------------------------
#pragma pack(1)
typedef struct
{
    U64     uid;        //col#1, InvokingID
    U8      name[16];   //col#2, MethodID //cj: 12->16
} sMethod_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct
{
    sTcgTblHdr     hdr;
    sColPrty       pty[2];  //column property (# and bytes)
    sMethod_TblObj val[8];  //row obj
} sMethod_Tbl;
#pragma pack()

//--------------------------------------------------------
// AccessControl Table prototype, Read-Only
//--------------------------------------------------------
#define ACCESSCTRL_ACL_CNT    4

#pragma pack(1)
typedef struct
{
    U64 invID;                    //col#1, InvokingID
    U64 mtdID;                    //col#2, MethodID
    U64 acl[ACCESSCTRL_ACL_CNT];  //col#4, it should be a ACL "UIDList_Type"
    U64 getAclAcl;                //col#8, GetACLACL
}sAxsCtrl_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct
{
    sAxsCtrl_TblObj val[ADM_ACCESSCTRL_TBLOBJ_CNT];
    sColPrty        pty[4];        //column property (# and bytes)
    U8 colCnt;                     //=4;
    U8 rowCnt;                     //=4;
    U8 objSize;                    //table object size
    U8 maxCol;                     //maximum column number in TCG spec
}sAccessCtrl_Tbl;
#pragma pack()

#pragma pack(1)
typedef struct
{
    sAxsCtrl_TblObj thisSP[2];
#if _TCG_ == TCG_PYRITE
    sAxsCtrl_TblObj table[13];
#else
    sAxsCtrl_TblObj table[12];
#endif
    sAxsCtrl_TblObj spInfo[1];
    sAxsCtrl_TblObj spTemplate[3];
    sAxsCtrl_TblObj method[9];
#if _TCG_ == TCG_PYRITE
    sAxsCtrl_TblObj ace[13];
    sAxsCtrl_TblObj authority[6];
    sAxsCtrl_TblObj cpin[6];
#else
    sAxsCtrl_TblObj ace[12];
    sAxsCtrl_TblObj authority[10];
    sAxsCtrl_TblObj cpin[8];
#endif
    sAxsCtrl_TblObj tperInfo[2];
    sAxsCtrl_TblObj templateTbl[4];
    sAxsCtrl_TblObj sp[7];
#if _TCG_ == TCG_PYRITE
    sAxsCtrl_TblObj removalMsm[2];
#endif
    sColPrty    pty[4];             //column property (# and bytes)
    U8 colCnt;                      //=4;
    U8 rowCnt;                      //=4;
    U8 objSize;                     //table object size
    U8 maxCol;                      //maximum column number in TCG spec
}sAdmAxsCtrl_Tbl;
#pragma pack()

//--------------------------------------------------------
// ACE Table prototype:
//--------------------------------------------------------
#define ADM_ACE_BOOLEXPR_CNT    2
#define ACE_COLUMNS_CNT         12
#pragma pack(1)
typedef struct {
    U64 uid;
    U64 booleanExpr[ADM_ACE_BOOLEXPR_CNT];  //5.1.3.3 ACE_expression,  uidref to an Authority object + boolean_ACE (AND = 0 and OR = 1)
                                            //for Opal drive, boolean_ACE should be "OR" only, so we only need to store lower 4B uid of an Authority object
                                            //UID List, Admins OR SID
    U8  col[12];                            //VBYTE_TYPE, ?? how to deal with?  bit# stands for col#?
} sACE_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct
{
    sTcgTblHdr  hdr;
    sColPrty    pty[3];        //column cnt
    sACE_TblObj val[ADM_ACE_TBLOBJ_CNT]; //row cnt
}sACE_Tbl;
#pragma pack()
//--------------------------------------------------------
// Authority Table prototype:
//--------------------------------------------------------
typedef enum  {AUTH_None=0, AUTH_Password, AUTH_Exchange, AUTH_Sign, AUTH_SymK, AUTh_NAN=0x7fffffff} auth_method;
typedef enum  {SECURE_None=0, HMAC_SHA_256, SECURE_NAN=0x7fffffff} secure_message ;
typedef enum  {HASH_None=0, SHA_1, SHA_256, SHA_384, SHA_512, HASH_NAN=0x7fffffff} hash_protocol;
typedef enum  {GRP_1=1, GRP_2=2, GRP_3=3, GRP_ALL=0xff} grp_define;

#pragma pack(1)
typedef struct
{
    U64             uid;
    U8              name[8];
    U8              commonName[32];     //Opal2
    U32             isClass;            //bool
    U64             Class;
    U32             enabled;            //bool
    secure_message  secure;
    hash_protocol   HashAndSign;
    U32             presentCertificate; //bool
    auth_method     operation;
    U64             credential;
    U64             responseSign;
    U64             responseExch;
} sAuthority_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct
{
    sTcgTblHdr  hdr;
    sColPrty    pty[13];       //column cnt
    sAuthority_TblObj val[ADM_AUTHORITY_TBLOBJ_CNT];     //row cnt  , include PSID
}sAuthority_Tbl;
#pragma pack()

//--------------------------------------------------------
// CPIN Table prototype:
//--------------------------------------------------------
#define CPIN_TBL_INVALID    0x00000000
#define CPIN_TBL_VALID      0x4350494E // CPIN
#define CPIN_SALT_LEN       32
#define CPIN_LENGTH         32

#pragma pack(1)
typedef struct
{
    U32 cPin_Tag;
    U8  cPin_val[CPIN_LENGTH];      // 32
    U8  cPin_salt[CPIN_SALT_LEN];   // 32
}sCPin;
#pragma pack()

#pragma pack(1)
typedef struct {
    U64     uid;
    U8      name[16];   //cj: 12->16
    sCPin   cPin;       // 32 + 32 + 4
    U64     charSet;
    U32     tryLimit;
    U32     tries;
    U32     persistence; //bool
} sCPin_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct {
    sTcgTblHdr    hdr;
    sColPrty      pty[7];        //column cnt
    sCPin_TblObj  val[ADM_CPIN_TBLOBJ_CNT];  //include PSID
} sCPin_Tbl;
#pragma pack()

//--------------------------------------------------------
// TPerInfo Table prototype:
//--------------------------------------------------------
#pragma pack(1)
typedef struct {
    U64 uid;
    U32 firmwareVersion;
    U32 protocolVersion;
    U8  ssc[8];
    U32 preset;
} sTPerInfo_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct {
    sTcgTblHdr hdr;
    sColPrty   pty[5];    //column cnt
    sTPerInfo_TblObj val[1];
} sTPerInfo_Tbl;
#pragma pack()

//--------------------------------------------------------
// Template Table prototype:
//--------------------------------------------------------
#pragma pack(1)
typedef struct {
    U64     uid;
    U8      name[12];
    U32     revision;
    U32     instances;
    U32     maxInstances;
} sTemplate_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct
{
    sTcgTblHdr  hdr;
    sColPrty    pty[5];    //column cnt
    sTemplate_TblObj val[3];
} sTemplate_Tbl;
#pragma pack()

//--------------------------------------------------------
// SP Table prototype:
//--------------------------------------------------------
typedef enum
{
    issued                  = 0,
    manufactured_inactive   = 8,
    manufactured            = 9,
    //manufactured_disabled=10
    LIFE_CYCLE_NAN          = 0x7FFFFFFF
} life_cycle_state;

#pragma pack(1)
typedef struct {
    U64                 uid;
    U8                  name[8];
    life_cycle_state    lifeCycle;
    U32                 frozen;    //bool
} sSP_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct
{
    sTcgTblHdr  hdr;
    sColPrty    pty[4];    //column cnt
    sSP_TblObj  val[2];
} sSP_Tbl;
#pragma pack()

//--------------------------------------------------------
// RemovalMechanism Table prototype:
//--------------------------------------------------------
#pragma pack(1)
typedef struct {
    U64 uid;
    U32 activeRM;    //bool
} sRemovalMsm_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct {
    sTcgTblHdr hdr;
    sColPrty pty[2];    //column cnt
    sRemovalMsm_TblObj val[1];
} sRemovalMsm_Tbl;
#pragma pack()

/// @brief Host media access message structure (MG_TCG_PERF.*)
typedef struct
{
    MsgHdr_t      hdr;        ///< message common header
    Error_t       error;      ///< error code
    Msg_t*        next;       ///< pointer of next msg

    uint16_t      otherItem;
    PVOID         pBuffer;    ///< buffer pointer
    uint32_t      param[3];   ///< test function specific parameter 1..6
} MsgTcgOther_t;
COMPILE_ASSERT(sizeof(MsgTcgOther_t) <= sizeof(Msg_t), "shall be less than Msg_t size");

/* LockingSP Table Declaration */
#if _TCG_ != TCG_PYRITE
  #define LCK_TABLE_TBLOBJ_CNT          (15+DSTBL_MAX_NUM-1)
  #define LCK_METHOD_TBLOBJ_CNT         (10)
  #define LCK_ACCESSCTRL_TBLOBJ_CNT     (258+((DSTBL_MAX_NUM-1)*7)+65)
  #define LCK_ACE_TBLOBJ_CNT            (69+((DSTBL_MAX_NUM-1)*2)+31)
#else
  #define LCK_TABLE_TBLOBJ_CNT          (13)
  #define LCK_METHOD_TBLOBJ_CNT         (10-3)
  #define LCK_ACCESSCTRL_TBLOBJ_CNT     (84)
  #define LCK_ACE_TBLOBJ_CNT            (18)
#endif
#define LCK_AUTHORITY_TBLOBJ_CNT        (TCG_ADMINCNT+TCG_USERCNT+3)  // 16 or 6
#define LCK_CPIN_TBLOBJ_CNT             (TCG_ADMINCNT+TCG_USERCNT)    // 13 or 3

//--------------------------------------------------------
// SPInfo Table prototype:
//--------------------------------------------------------
//const sSPInfo_Tbl cLckSPInfo_Tbl;

//--------------------------------------------------------
// SPTemplates Table prototype:
//--------------------------------------------------------
//const sSPTemplates_Tbl cLckSPTemplates_Tbl;

//--------------------------------------------------------
// Table Table prototype, Read-Only
//--------------------------------------------------------
#pragma pack(1)
typedef struct
{
    U64    uid;                 //col#0, UID
    U8     name[16];
    U32    kind;                //col#4, Kind
    U32    rows;                //col#7, Rows
    U16    mGranularity;        //col#13, manGranularity    //maxSize;
    U16    rGranularity;        //col#14
} sLckTbl_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct
{
    sTcgTblHdr      hdr;
    sColPrty        pty[6];                     //column property (# and bytes)
    sLckTbl_TblObj  val[LCK_TABLE_TBLOBJ_CNT];  //row obj
} sLckTbl_Tbl;
#pragma pack()

//--------------------------------------------------------
// MethodID Table prototype, Read-Only
//--------------------------------------------------------
#pragma pack(1)
typedef struct
{
    sTcgTblHdr      hdr;
    sColPrty        pty[2];                       //column property (# and bytes)
    sMethod_TblObj  val[LCK_METHOD_TBLOBJ_CNT];   //row obj
}sLckMethod_Tbl;
#pragma pack()
//--------------------------------------------------------
// AccessControl Table prototype, Read-Only
//--------------------------------------------------------
//#define LCK_ACCESSCTRL_ACL_CNT    4
//#pragma pack(1)
//typedef struct
//{
//    U64 invID;                 //col#1, InvokingID
//    U64 mtdID;                 //col#2, MethodID
//    U64 acl[ACCESSCTRL_ACL_CNT];      //col#4, it should be a ACL "UIDList_Type"
//    U64 getAclAcl;             //col#8, GetACLACL
//}sLckAxsCtrl_TblObj;
//#pragma pack()

#pragma pack(1)
typedef struct
{
    //sLckAccessCtrl_TblObj val[LCK_ACCESSCTRL_TBLOBJ_CNT]; //row obj
    sAxsCtrl_TblObj thisSP[4];
    sAxsCtrl_TblObj table[24];
    sAxsCtrl_TblObj spInfo[1];
    sAxsCtrl_TblObj spTemplate[3];
    sAxsCtrl_TblObj method[11];
    sAxsCtrl_TblObj ace[201];
    sAxsCtrl_TblObj authority[30];
    sAxsCtrl_TblObj cpin[27];
#if _TCG_!=TCG_PYRITE
    sAxsCtrl_TblObj secretPrtct[2];
#endif
    sAxsCtrl_TblObj lckingInfo[1];
    sAxsCtrl_TblObj lcking[28];
    sAxsCtrl_TblObj mbrCtrl[2];
    sAxsCtrl_TblObj mbr[2];
#if _TCG_!=TCG_PYRITE
    sAxsCtrl_TblObj kaes[18];
#endif
    sAxsCtrl_TblObj datastore[18];
    sColPrty        pty[4];             //column property (# and bytes)
    U16             colCnt;
    U16             rowCnt;
    U16             objSize;            //table object size
    U16             maxCol;             //maximum column number in TCG spec
}sLckAxsCtrl_Tbl;
#pragma pack()

//--------------------------------------------------------
// ACE Table prototype:
//--------------------------------------------------------
#define LCK_ACE_BOOLEXPR_CNT    14  //(TCG_AdminCnt+TCG_UserCnt+1)
#pragma pack(1)
typedef struct {
    U64     uid;
    U64     booleanExpr[LCK_ACE_BOOLEXPR_CNT];  //UID List,  AdminX (4) + UserY (8) + Admins + Users
    U8      col[ACE_COLUMNS_CNT];               //VBYTE_TYPE, ?? how to deal with?  bit# stands for col#?  //size 9->12
}sLckACE_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct {
    sTcgTblHdr  hdr;
    sColPrty pty[3];            //column cnt
    sLckACE_TblObj val[LCK_ACE_TBLOBJ_CNT];  //row cnt  +25
}sLckACE_Tbl;
#pragma pack()

//--------------------------------------------------------
// Authority Table prototype:
//--------------------------------------------------------
//#pragma pack(1)
//typedef struct
//{
//    U64     uid;
//    U8      name[8];
//    U8      commonName[32];         //Opal2
//    U32     isClass;                //bool
//    U64     Class;
//    U32     enabled;                //bool
//    secure_message  secure;
//    hash_protocol   HashAndSign;
//    U32     presentCertificate;     //bool
//    auth_method operation;
//    U64     credential;
//    U64     responseSign;
//    U64     responseExch;
//} sLckAuthority_TblObj;
//#pragma pack()

#pragma pack(1)
typedef struct
{
    sTcgTblHdr        hdr;
    sColPrty          pty[13];  //column cnt
    sAuthority_TblObj val[LCK_AUTHORITY_TBLOBJ_CNT];  //row cnt
} sLckAuthority_Tbl;
#pragma pack()

//--------------------------------------------------------
// CPIN Table prototype:
//--------------------------------------------------------
#pragma pack(1)
typedef struct {
    sTcgTblHdr   hdr;
    sColPrty     pty[7];  //column cnt
    sCPin_TblObj val[LCK_CPIN_TBLOBJ_CNT];
}sLckCPin_Tbl;
#pragma pack()

//--------------------------------------------------------
// SecretProtect Table prototype:
//--------------------------------------------------------
#pragma pack(1)
typedef struct {
    U64     uid;
    U64     table;
    U8      colNumber;
    U8      protectMechanism[3];
}sSecretProtect_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct
{
    sTcgTblHdr              hdr;
    sColPrty                pty[4];   //column cnt
    sSecretProtect_TblObj   val[1];
}sSecretProtect_Tbl;
#pragma pack()

//--------------------------------------------------------
// LockingInfo Table prototype:
//--------------------------------------------------------
#pragma pack(1)
typedef struct
{
    U64     uid;
    U8      name[8];
    U8      version;
    U8      encryptSupport;
    U8      maxRanges;
    U8      alignentReuired;
    U16     logicalBlockSize;
    U8      alignmentGranularity;
    U8      lowestAlignedLBA;
    U64     singleUserModeRange[LOCKING_RANGE_CNT+1];   //Range N <-> User N+1
    U32     rangeStartLengthPolicy;
}sLockingInfo_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct {
    sTcgTblHdr          hdr;
    sColPrty            pty[11];    //column cnt
    sLockingInfo_TblObj val[1];
}sLockingInfo_Tbl;
#pragma pack()

//--------------------------------------------------------
// Locking Table prototype:
//--------------------------------------------------------
typedef enum
{
    PowerCycle  = 0,
    Hardware    = 1,
    HotPlug     = 2,
    Programmatic= 3
}reset_types;

#pragma pack(1)
typedef struct {
    U64     uid;
    U8      name[20];
    U8      commonName[32];
    U64     rangeStart;
    U64     rangeLength;
    U8      readLockEnabled;
    U8      writeLockEnabled;
    U8      readLocked;
    U8      writeLocked;
    U8      lockOnReset[4];
    U64     activeKey;
}sLocking_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct {
    sTcgTblHdr      hdr;
    sColPrty        pty[11];            //column cnt
    sLocking_TblObj val[LOCKING_RANGE_CNT+1];
}sLocking_Tbl;
#pragma pack()

//--------------------------------------------------------
// MBRControl Table prototype:
//--------------------------------------------------------
#pragma pack(1)
typedef struct {
    U64    uid;
    U32    enable;
    U32    done;
    U8     doneOnReset[4];  //List, first byte is the element count
}sMbrCtrl_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct {
    sTcgTblHdr      hdr;
    sColPrty        pty[4];             //column cnt
    sMbrCtrl_TblObj val[1];
}sMbrCtrl_Tbl;
#pragma pack()

//--------------------------------------------------------
// K_AES Table prototype:
//--------------------------------------------------------
typedef enum
{
    AES_ECB=0,
    AES_CBC=1,
    AES_CTR=5,
    AES_XTS=7
}symmetric_mode_media;

#pragma pack(1)
typedef struct {
    U64  uid;
    //U8    name[32];
    //U32 key[8];   //moved to "sWrappedKey mWKey[LOCKING_RANGE_CNT + 1];"
    //symmetric_mode_media  mode;
    U32  mode;
}sKAES_TblObj;
#pragma pack()

#pragma pack(1)
typedef struct {
    sTcgTblHdr   hdr;
    sColPrty     pty[2];             //column cnt
    sKAES_TblObj val[LOCKING_RANGE_CNT+1];
}sKAES_Tbl;
#pragma pack()

#define TCG_KEY_WRAPPED   0x57524150        // WRAP
#define TCG_KEY_UNWRAPPED 0x554e5750        // UNWP
#define TCG_KEY_NULL      (-1)
#define TO_RAW_KEY_BUF    0x00              // to rawkey
#define TO_MTBL_KEYTBL    0x01              // to wkey

#pragma pack(4)
typedef struct
{
    U32 AES_key[8];
    U32 XTS_key[8];
    U32 IV[4];
}sDEK;
#pragma pack()

#pragma pack(4)
typedef struct
{
    U32 WrapKey;
    U32 Klen;
    U32 WrapIV;
    U32 IVlen;
} KeyWrapParam_t;
#pragma pack()

#pragma pack(1)
typedef struct
{
    U32  idx;
    S32  state;
    U32  icv[4];
    sDEK DEK;
    U32  Salt[8];
}sWrappedKey;
#pragma pack()

#pragma pack(1)
typedef struct
{
    U32  idx;
    S32  state; // WrappedKey State = Salt State
    U32  icv[4];
    U32  WrappedOpalKEK[8];
    U32  Salt[8];
}sWrappedOpalKey;
#pragma pack()

#pragma pack(4)
typedef struct
{
    U32 idx;
    U32 valid;
    U32 val[8];
}sSaltTbl;
#pragma pack()

#pragma pack(4)
typedef union
{
    struct
    {
        sTcgTblInfo       mTcgTblInfo;          //c
        sSPInfo_Tbl       mAdmSPInfo_Tbl;       //c
        sSPTemplates_Tbl  mAdmSPTemplates_Tbl;  //c
        sTbl_Tbl          mAdmTbl_Tbl;          //c
        sMethod_Tbl       mAdmMethod_Tbl;       //c
        sAdmAxsCtrl_Tbl   mAdmAxsCtrl_Tbl;      //c
        sACE_Tbl          mAdmACE_Tbl;          //c
        sAuthority_Tbl    mAdmAuthority_Tbl;    //m
        sCPin_Tbl         mAdmCPin_Tbl;         //m
        sTPerInfo_Tbl     mAdmTPerInfo_Tbl;     //m
        sTemplate_Tbl     mAdmTemplate_Tbl;     //c
        sSP_Tbl           mAdmSP_Tbl;           //m
    #if (_TCG_ == TCG_PYRITE)
        sRemovalMsm_Tbl   mAdmRemovalMsm_Tbl;   //m
    #endif
        U32               mEndTag;
    } b;    // 1980h bytes(8K)

    U8 all[8 * KBYTE];                          ///< All bits.
}tG1;
#pragma pack()

#pragma pack(4)
typedef union
{
    struct
    {
        sTcgTblInfo             mTcgTblInfo;            //c
        sSPInfo_Tbl             mLckSPInfo_Tbl;         //c
        sSPTemplates_Tbl        mLckSPTemplates_Tbl;    //c
        sLckTbl_Tbl             mLckTbl_Tbl;            //m
        sLckMethod_Tbl          mLckMethod_Tbl;         //c
        sLckAxsCtrl_Tbl         mLckAxsCtrl_Tbl;        //m
#if _TCG_!=TCG_PYRITE
        sSecretProtect_Tbl      mLckSecretProtect_Tbl;  //c
#endif
        sLockingInfo_Tbl        mLckLockingInfo_Tbl;    //m
        U32                     mEndTag;
    } b;    // 57e4h bryts(32K)
    U8 all[24 * KBYTE];                                 ///< All bits.
}tG2;
#pragma pack()

#pragma pack(4)
typedef union
{
    struct
    {
        sTcgTblInfo         mTcgTblInfo;                    //c
        sLckACE_Tbl         mLckACE_Tbl;                    //m
        sLckAuthority_Tbl   mLckAuthority_Tbl;              //m
        sLckCPin_Tbl        mLckCPin_Tbl;                   //m
        sLocking_Tbl        mLckLocking_Tbl;                //m
        sMbrCtrl_Tbl        mLckMbrCtrl_Tbl;                //m
#if _TCG_ != TCG_PYRITE
        sKAES_Tbl           mLckKAES_256_Tbl;               //c
        uint32_t            reserved;
        sWrappedKey         mWKey[LOCKING_RANGE_CNT + 1];   //m // 8+1
        sWrappedOpalKey     mOpalWrapKEK[TCG_ADMINCNT + TCG_USERCNT + 1];    // 4+9+1
#endif
        U32                 mEndTag;
    } b;    // 4dc0h byte
    U8 all[24 * KBYTE];                                     ///< All bits.
}tG3;
#pragma pack()

typedef struct {
    U64 rangeStart;
    U64 rangeEnd;
    U32 rangeNo;
    U64 blkcnt;
    U32 readLocked;
    U32 writeLocked;
} sEnabledLockingTable;
COMPILE_ASSERT(sizeof(sEnabledLockingTable) == 40, "s40 bytes!");

typedef struct
{
    S32 state;
    U32 AES_key[8];
    U32 XTS_key[8];
    U32 IV[4];
} sRawKey;

typedef struct
{
    uint64_t            methodID;
    uint64_t            invokingID;
    uint32_t            tperResult;
    uint32_t            status;
    uint8_t             setKeyStatus;
    uint8_t             setRangeStatus;
    uint8_t             reserved[2];
    TcgTraceLogError_t  errorState;
} TraceLogTcg_t;

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
extern U32 mTcgStatus;        //TCG status variable for others
extern U16 mReadLockedStatus;   // b0=1: GlobalRange is Read-Locked, b1~b8=1: RangeN is Read-Locked.
extern U16 mWriteLockedStatus;  // b0=1: GlobalRange is Write-Locked, b1~b8=1: RangeN is Write-Locked.
extern U8  gTcgInitStat;

extern sEnabledLockingTable mLockingRangeTable[LOCKING_RANGE_CNT+1];
extern tG1 G1;
extern tG2 G2;
extern tG3 G3;

extern sRawKey mRawKey[LOCKING_RANGE_CNT + 1];
//extern  U8 tcgKEK[32];
