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
//
//! @file
//! @brief Inter Processor Communication code
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "BuildPkg.h"
#include "TcgCommon.h"
#include "TcgTbl.h"
#include "HwConfig.h"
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
//  Private function prototype definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//TCG Construct the default tables here ....

/// ********************************************************///
///                     Admin Table Init                    ///
/// ********************************************************///
__ALIGNED(16) tG1 G1 = { {

//__align(4) const sTcgTblInfo cTcgTblInfo =
{TCG_TBL_ID, TCG_G1_TAG + TCG_TBL_VER},

/* AdminSP Tables */

//__align(4) const sSPInfo_Tbl cAdmSPInfo_Tbl =
{
    {   // hdr
        sizeof(sSPInfo_Tbl),
        sizeof(G1.b.mAdmSPInfo_Tbl.pty) / sizeof(sColPrty),         // ColCnt
        6,                                                          // maxCol
        sizeof(G1.b.mAdmSPInfo_Tbl.val) / sizeof(sSPInfo_TblObj),   // RowCnt
        sizeof(sSPInfo_TblObj),                                     // TblObj size
    },
    {   // pty
        {0x00,8,UID_TYPE},      // UID
        {0x01,8,UID_TYPE},      // SPID
        {0x02,sizeof(G1.b.mAdmSPInfo_Tbl.val[0].name),          STRING_TYPE},   // Name, cannot use "sizeof(sSPInfo_TblObj.name)"
      //{0x05,sizeof(cAdmSPInfo_Tbl.val[0].spSessionTimeout),   VALUE_TYPE},
        {0x06,sizeof(G1.b.mAdmSPInfo_Tbl.val[0].enabled),       VALUE_TYPE}     // Enabled (bool)
    },
    {   // val
        {UID_SPINFO, UID_SP_ADMIN, "Admin", TRUE}
    }
},

//__align(4) const sSPTemplates_Tbl cAdmSPTemplates_Tbl =
{
    {   // hdr
        sizeof(sSPTemplates_Tbl),
        sizeof(G1.b.mAdmSPTemplates_Tbl.pty) / sizeof(sColPrty),                    // colCnt
        3,                                                                          // maxCol
        sizeof(G1.b.mAdmSPTemplates_Tbl.val) / sizeof(sSPTemplates_TblObj),         // rowCnt
        sizeof(sSPTemplates_TblObj),                                                // objSize
    },
    {   // pty
        {0x00,8,UID_TYPE},     //UID
        {0x01,8,UID_TYPE},     //TemplateID
        {0x02,sizeof(G1.b.mAdmSPTemplates_Tbl.val[0].name),     STRING_TYPE},   // Name
        {0x03,sizeof(G1.b.mAdmSPTemplates_Tbl.val[0].version),  FBYTE_TYPE}     // Enabled
    },
    {   // val
        {UID_SPTEMPLATE_1, UID_TEMPLATE_BASE,  "Base",  0x00,0x00,0x00,0x02},
        {UID_SPTEMPLATE_2, UID_TEMPLATE_ADMIN, "Admin", 0x00,0x00,0x00,0x02}
    }
},

//__align(4) const sTbl_Tbl cAdmTbl_Tbl =
{
    {   // hdr
        sizeof(sTbl_Tbl),
        sizeof(G1.b.mAdmTbl_Tbl.pty) / sizeof(sColPrty),                        // colCnt
        0x0e,                                                                   // maxCol
        sizeof(G1.b.mAdmTbl_Tbl.val) / sizeof(sTbl_TblObj),                     // rowCnt
        sizeof(sTbl_TblObj),                                                    // objSize
    },
    {   // ColPty
        {0x00, 8,                                            UID_TYPE},     // UID
        {0x01, sizeof(G1.b.mAdmTbl_Tbl.val[0].name),         STRING_TYPE},  // Name
        {0x04, sizeof(G1.b.mAdmTbl_Tbl.val[0].kind),         VALUE_TYPE},   // Kind (Object or Byte)
        {0x0D, sizeof(G1.b.mAdmTbl_Tbl.val[0].mGranularity), VALUE_TYPE},   // MaxSize
        {0x0E, sizeof(G1.b.mAdmTbl_Tbl.val[0].rGranularity), VALUE_TYPE}    // MaxSize
    },
    {   // val
        {UID_TABLE_TABLE,            "Table",            TBL_K_OBJECT, 0x00, 0x00},  // R1: Table
        {UID_TABLE_SPINFO,           "SPInfo",           TBL_K_OBJECT, 0x00, 0x00},  // R2: SPInfo
        {UID_TABLE_SPTEMPLATES,      "SPTemplates",      TBL_K_OBJECT, 0x00, 0x00},  // R3:
        {UID_TABLE_METHODID,         "MethodID",         TBL_K_OBJECT, 0x00, 0x00},
        {UID_TABLE_ACCESSCONTROL,    "AccessControl",    TBL_K_OBJECT, 0x00, 0x00},
        {UID_TABLE_ACE,              "ACE",              TBL_K_OBJECT, 0x00, 0x00},
        {UID_TABLE_AUTHORITY,        "Authority",        TBL_K_OBJECT, 0x00, 0x00},
        {UID_TABLE_CPIN,             "C_Pin",            TBL_K_OBJECT, 0x00, 0x00},
        {UID_TABLE_TPERINFO,         "TPerInfo",         TBL_K_OBJECT, 0x00, 0x00},
        {UID_TABLE_TEMPLATE,         "Template",         TBL_K_OBJECT, 0x00, 0x00},
        {UID_TABLE_SP,               "SP",               TBL_K_OBJECT, 0x00, 0x00}
#if (_TCG_ == TCG_PYRITE) //&& (TCG_PYRITE_VER>=2) //cjToDO
        {UID_TABLE_REMOVALMECHANISM, "RemovalMechanism", TBL_K_OBJECT, 0x00, 0x00},
#endif
    },
},

//__align(4) const sMethod_Tbl cAdmMethod_Tbl =
{
    {   // hdr
        sizeof(sMethod_Tbl),
        sizeof(G1.b.mAdmMethod_Tbl.pty) / sizeof(sColPrty),                 // colCnt
        3,                                                                  // maxCol
        sizeof(G1.b.mAdmMethod_Tbl.val) / sizeof(sMethod_TblObj),           // rowCnt
        sizeof(sMethod_TblObj),                                             // objSize
    },
    {   //ColPty
        {0x00, 8,                                       UID_TYPE},      // UID
        {0x01, sizeof(G1.b.mAdmMethod_Tbl.val[0].name), STRING_TYPE}    // Kind (Object or Byte)
    },
    {   // val
        {UID_METHODID_NEXT,         "Next"},            // R1:
        {UID_METHODID_GETACL,       "GetACL"},
        {UID_METHODID_GET,          "Get"},
        {UID_METHODID_SET,          "Set"},
        {UID_METHODID_AUTHENTICATE, "Authenticate"},
        {UID_METHODID_REVERT,       "Revert"},
        {UID_METHODID_ACTIVATE,     "Activate"},
        {UID_METHODID_RANDOM,       "Random"}
    }
},

//__align(4) const sAdmAxsCtrl_Tbl cAdmAccessCtrl_Tbl =
{
    {   // ThisSP: + 2 rows
        {UID_THISSP,                  UID_METHODID_AUTHENTICATE,  {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_THISSP,                  UID_METHODID_RANDOM,        {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    },
    {   // Table: 12 rows
        {UID_TABLE,                   UID_METHODID_NEXT,          {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY}, // R1: Table.Next
        {UID_TABLE_TABLE,             UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY}, // R2: TableObj.Get
        {UID_TABLE_SPINFO,            UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY}, // R3: TableObj.Get
        {UID_TABLE_SPTEMPLATES,       UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY}, // R4: TableObj.Get
        {UID_TABLE_METHODID,          UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY}, // R5: TableObj.Get
        {UID_TABLE_ACCESSCONTROL,     UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY}, // R6: TableObj.Get
        {UID_TABLE_ACE,               UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY}, // R7: TableObj.Get
        {UID_TABLE_AUTHORITY,         UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY}, // R8: TableObj.Get
        {UID_TABLE_CPIN,              UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY}, // R9: TableObj.Get
        {UID_TABLE_TPERINFO,          UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY}, // R10: TableObj.Get
        {UID_TABLE_TEMPLATE,          UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY}, // R11: TableObj.Get
        {UID_TABLE_SP,                UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY}, // R12: TableObj.Get
    #if (_TCG_ == TCG_PYRITE) //&& (TCG_PYRITE_VER>=2)
        {UID_TABLE_REMOVALMECHANISM,  UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    #endif
    },
    {   // SPInfo: 1 row
        {UID_SPINFO,                  UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    },
    {   // SPTemplates: 3 row
        {UID_SPTEMPLATE,              UID_METHODID_NEXT,          {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_SPTEMPLATE_1,            UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_SPTEMPLATE_2,            UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    },
    {   // MethodID: 7 rows + 2 rows
        {UID_METHODID,                UID_METHODID_NEXT,          {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},    // R1: Table.Next
        {UID_METHODID_NEXT,           UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_METHODID_GETACL,         UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_METHODID_GET,            UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_METHODID_SET,            UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_METHODID_AUTHENTICATE,   UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_METHODID_REVERT,         UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_METHODID_ACTIVATE,       UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_METHODID_RANDOM,         UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    },
    {   // ACE: 10 rows + 2 rows
        {UID_ACE,                     UID_METHODID_NEXT,          {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_ACE_ANYBODY,             UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_ACE_ADMIN,               UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_ACE_MAKERS_SET_ENABLED,  UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    #endif
        {UID_ACE_CPIN_SID_GET_NOPIN,  UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_ACE_CPIN_SID_SET_PIN,    UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_ACE_CPIN_MSID_GET_PIN,   UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_ACE_CPIN_ADMINS_SET_PIN, UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    #endif
        {UID_ACE_TPERINFO_SET_PRESET, UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_ACE_SP_SID,              UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    #if TCG_FS_PSID
        {UID_ACE_CPIN_GET_PSID_NOPIN, UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_ACE_SP_PSID,             UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    #endif
    #if (_TCG_ == TCG_PYRITE) // && (TCG_PYRITE_VER>=2)  //ToDO: 1 row
        {UID_ACE_RMMECH_SET_RM,       UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    #endif
    },
    {   // Authority: 6 rows + 2 rows
        {UID_AUTHORITY,               UID_METHODID_NEXT,          {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_AUTHORITY_ANYBODY,       UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_AUTHORITY_ADMINS,        UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_AUTHORITY_MAKERS,        UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    #endif
        {UID_AUTHORITY_SID,           UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_AUTHORITY_MAKERS,        UID_METHODID_SET,           {UID_ACE_MAKERS_SET_ENABLED,0,0},   UID_ACE_ANYBODY},
    #endif
        {UID_AUTHORITY_SID,           UID_METHODID_SET,           {UID_ACE_MAKERS_SET_ENABLED,0,0},   UID_ACE_ANYBODY}, // for eDrive
    #if _TCG_ != TCG_PYRITE
        {UID_AUTHORITY_ADMADMIN1,     UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_AUTHORITY_ADMADMIN1,     UID_METHODID_SET,           {UID_ACE_MAKERS_SET_ENABLED,0,0},   UID_ACE_ANYBODY},
    #endif
    #if CO_SUPPORT_PSID
        {UID_AUTHORITY_PSID,          UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    #endif
    },
    {   // CPIN: 4 rows + 2 rows
        {UID_CPIN,                    UID_METHODID_NEXT,          {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},             // R1: CPIN.Next
        {UID_CPIN_SID,                UID_METHODID_GET,           {UID_ACE_CPIN_SID_GET_NOPIN,0,0},   UID_ACE_ANYBODY},  // R2: CPIN_SID.Get
        {UID_CPIN_SID,                UID_METHODID_SET,           {UID_ACE_CPIN_SID_SET_PIN,0,0},     UID_ACE_ANYBODY},    // R3: CPIN_SID.Set
        {UID_CPIN_MSID,               UID_METHODID_GET,           {UID_ACE_CPIN_MSID_GET_PIN,0,0},    UID_ACE_ANYBODY},   // R4: CPIN_MSID.Get
    #if _TCG_ != TCG_PYRITE
        {UID_CPIN_ADMADMIN1,          UID_METHODID_GET,           {UID_ACE_CPIN_SID_GET_NOPIN,0,0},   UID_ACE_ANYBODY},
        {UID_CPIN_ADMADMIN1,          UID_METHODID_SET,           {UID_ACE_CPIN_ADMINS_SET_PIN,0,0},  UID_ACE_ANYBODY},
    #endif
    #if CO_SUPPORT_PSID
      //{UID_CPIN_PSID,               UID_METHODID_GET,           {UID_ACE_CPIN_SID_Get_NOPIN,0},     UID_ACE_ANYBODY},
        {UID_CPIN_PSID,               UID_METHODID_GET,           {UID_ACE_CPIN_GET_PSID_NOPIN,0,0},  UID_ACE_ANYBODY},
        {UID_CPIN_PSID,               UID_METHODID_SET,           {UID_ACE_CPIN_SID_SET_PIN,0,0},     UID_ACE_ANYBODY},
    #endif
    },
    {   // TPerInfo: 1 row + 1 row
        {UID_TPERINFO,                UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_TPERINFO,                UID_METHODID_SET,           {UID_ACE_TPERINFO_SET_PRESET,0,0},  UID_ACE_ANYBODY},
    },
    {    // Template: 4 rows
        {UID_TEMPLATE,                UID_METHODID_NEXT,          {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_TEMPLATE_BASE,           UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_TEMPLATE_ADMIN,          UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_TEMPLATE_LOCKING,        UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
    },
    {   // SP: 7 rows
        {UID_SP,                      UID_METHODID_NEXT,          {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_SP_ADMIN,                UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_SP_LOCKING,              UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_SP_ADMIN,                UID_METHODID_REVERT,        {UID_ACE_SP_SID,UID_ACE_ADMIN,UID_ACE_SP_PSID},  UID_ACE_ANYBODY},
        {UID_SP_LOCKING,              UID_METHODID_REVERT,        {UID_ACE_SP_SID,UID_ACE_ADMIN,0},                UID_ACE_ANYBODY},
        {UID_SP_ADMIN,                UID_METHODID_ACTIVATE,      {UID_ACE_SP_SID,0,0},               UID_ACE_ANYBODY},
        {UID_SP_LOCKING,              UID_METHODID_ACTIVATE,      {UID_ACE_SP_SID,0,0},               UID_ACE_ANYBODY}
    },
    #if (_TCG_ == TCG_PYRITE) // && (TCG_PYRITE_VER>=2)
    {   // RemovalMechanism: 2 rows...
        {UID_REMOVALMECHANISM,        UID_METHODID_GET,           {UID_ACE_ANYBODY,0,0},              UID_ACE_ANYBODY},
        {UID_REMOVALMECHANISM,        UID_METHODID_GET,           {UID_ACE_RMMECH_SET_RM,0,0},        UID_ACE_ANYBODY},
    },
    #endif
    { // ColPty
        {0x01, 8,                                           UID_TYPE},      // InvokingID
        {0x02, 8,                                           UID_TYPE},      // MethodID
        {0x04, sizeof(G1.b.mAdmAxsCtrl_Tbl.thisSP[0].acl),  UIDLIST_TYPE},  // ACL
        {0x08, 8,                                           UID_TYPE}       // GetACLACL
    },
    #if _TCG_==TCG_PYRITE
        sizeof(G1.b.mAdmAxsCtrl_Tbl.pty) / sizeof(sColPrty),                 // ColCnt
        (sizeof(G1.b.mAdmAxsCtrl_Tbl.thisSP) + \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.table) + \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.spInfo) + \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.spTemplate) + \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.method) + \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.ace) + \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.authority) + \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.cpin) + \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.tperInfo) + \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.templateTbl) + \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.sp) +   \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.removalMsm)) \
        / sizeof(sAxsCtrl_TblObj),       // RowCnt
    #else
        sizeof(G1.b.mAdmAxsCtrl_Tbl.pty) / sizeof(sColPrty),                 // ColCnt
        (sizeof(G1.b.mAdmAxsCtrl_Tbl.thisSP) +    \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.table)  +    \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.spInfo) +    \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.spTemplate) + \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.method) +    \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.ace) +       \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.authority) + \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.cpin) +      \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.tperInfo) +  \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.templateTbl) +  \
        sizeof(G1.b.mAdmAxsCtrl_Tbl.sp) )        \
        / sizeof(sAxsCtrl_TblObj),       // RowCnt
    #endif
        sizeof(sAxsCtrl_TblObj),
        0x0e
},

//__align(4) const sACE_Tbl cAdmACE_Tbl =
{
    { // hdr
        sizeof(sACE_Tbl),
        sizeof(G1.b.mAdmACE_Tbl.pty) / sizeof(sColPrty),                        // colCnt
        0x04,                                                                   // maxCol
        sizeof(G1.b.mAdmACE_Tbl.val) / sizeof(sACE_TblObj),                     // RowCnt
        sizeof(sACE_TblObj),
    },
    { // pty
        { 0x00, 8,                                           UID_TYPE },      // UID
        { 0x03, sizeof(G1.b.mAdmACE_Tbl.val[0].booleanExpr), UIDLIST_TYPE },  // BooleanExpr
        { 0x04, sizeof(G1.b.mAdmACE_Tbl.val[0].col),         LIST_TYPE }      // Columns
    },
    {
        {UID_ACE_ANYBODY,             {UID_AUTHORITY_ANYBODY,0},                {0,0,0,0,0,0,0,0,0,0,0,0}},    // ACE_Anybody, col(All)
    #if _TCG_ != TCG_PYRITE
        {UID_ACE_ADMIN,               {UID_AUTHORITY_ADMINS,0},                 {0,0,0,0,0,0,0,0,0,0,0,0}},    // ACE_Admin, col(All)
        {UID_ACE_MAKERS_SET_ENABLED,  {UID_AUTHORITY_SID,0},                    {1,5,0,0,0,0,0,0,0,0,0,0}},    // ACE_Makers..., b5->col5 (col(Enabled))
    #endif
        {UID_ACE_CPIN_SID_GET_NOPIN,  {UID_AUTHORITY_ADMINS,UID_AUTHORITY_SID}, {5,0,4,5,6,7,0,0,0,0,0,0}}, // ACE_CPIN_SID_Get..., col(UID, CharSet, TryLimit, Tries, Persistence)
        {UID_ACE_CPIN_SID_SET_PIN,    {UID_AUTHORITY_SID,0},                    {1,3,0,0,0,0,0,0,0,0,0,0}},    // ACE_CPIN_SID_Set..., col(PIN)
        {UID_ACE_CPIN_MSID_GET_PIN,   {UID_AUTHORITY_ANYBODY,0},                {2,0,3,0,0,0,0,0,0,0,0,0}},    // ACE_CPIN_MSID_Get..., col(UID,PIN)
    #if _TCG_ != TCG_PYRITE
        {UID_ACE_CPIN_ADMINS_SET_PIN, {UID_AUTHORITY_ADMINS,UID_AUTHORITY_SID}, {1,3,0,0,0,0,0,0,0,0,0,0}},
    #endif
        {UID_ACE_TPERINFO_SET_PRESET, {UID_AUTHORITY_SID,0},                    {1,8,0,0,0,0,0,0,0,0,0,0}},
    #if CO_SUPPORT_PSID
        {UID_ACE_CPIN_GET_PSID_NOPIN, {UID_AUTHORITY_ANYBODY,0},                {5,0,4,5,6,7,0,0,0,0,0,0}},
    #endif
        {UID_ACE_SP_SID,              {UID_AUTHORITY_SID,0},                    {0,0,0,0,0,0,0,0,0,0,0,0}},          // ACE_SP_SID, col(All)
    #if CO_SUPPORT_PSID
        {UID_ACE_SP_PSID,             {UID_AUTHORITY_PSID,0},                   {0,0,0,0,0,0,0,0,0,0,0,0}},
    #endif
    #if (_TCG_ == TCG_PYRITE) //&& (TCG_PYRITE_VER>=2)
        {UID_ACE_RMMECH_SET_RM,       {UID_AUTHORITY_ADMINS,UID_AUTHORITY_SID}, {1,1,0,0,0,0,0,0,0,0,0,0}},
    #endif
    // ]
    }
},

//__align(4) const sAuthority_Tbl cAdmAuthority_Tbl =
{
    {   // hdr
        sizeof(sAuthority_Tbl),
        sizeof(G1.b.mAdmAuthority_Tbl.pty) / sizeof(sColPrty),                              // colCnt
        0x12,                                                                               // maxCol
        sizeof(G1.b.mAdmAuthority_Tbl.val) / sizeof(sAuthority_TblObj),                     // rowCnt
        sizeof(sAuthority_TblObj),
    },
    {   // ColPty
        {0x00, sizeof(U64),                                                           UID_TYPE},      // UID
        {0x01, sizeof(G1.b.mAdmAuthority_Tbl.val[0].name),                  STRING_TYPE},
        {0x02, sizeof(G1.b.mAdmAuthority_Tbl.val[0].commonName),            STRING_TYPE},
        {0x03, sizeof(G1.b.mAdmAuthority_Tbl.val[0].isClass),               VALUE_TYPE},    // IsClass
        {0x04, 8,                                                           UID_TYPE},      // Class
        {0x05, sizeof(G1.b.mAdmAuthority_Tbl.val[0].enabled),               VALUE_TYPE},    // Enabled
        {0x06, sizeof(secure_message),                                      VALUE_TYPE},    // Secure
        {0x07, sizeof(hash_protocol),                                       VALUE_TYPE},    // HashAndSign
        {0x08, sizeof(G1.b.mAdmAuthority_Tbl.val[0].presentCertificate),    VALUE_TYPE},    // PresentCertificate (bool)
        {0x09, sizeof(auth_method),                                         VALUE_TYPE},    // Operation
        {0x0A, 8,                                                           UID_TYPE},      // Credential (UID)
        {0x0B, 8,                                                           UID_TYPE},      // ResponseSign
        {0x0C, 8,                                                           UID_TYPE}       // ResponseExch
    },
    {
        {UID_AUTHORITY_ANYBODY, "Anybody", "", FALSE,UID_NULL, TRUE, SECURE_None, HASH_None, FALSE, AUTH_None,    UID_NULL, UID_NULL, UID_NULL},
        {UID_AUTHORITY_ADMINS,  "Admins",  "", TRUE, UID_NULL, TRUE, SECURE_None, HASH_None, FALSE, AUTH_None,    UID_NULL, UID_NULL, UID_NULL},
    #if _TCG_ != TCG_PYRITE
        {UID_AUTHORITY_MAKERS,  "Makers",  "", TRUE, UID_NULL, TRUE, SECURE_None, HASH_None, FALSE, AUTH_None,    UID_NULL, UID_NULL, UID_NULL},
    #endif
        {UID_AUTHORITY_SID,     "SID",     "", FALSE,UID_NULL, TRUE, SECURE_None, HASH_None, FALSE, AUTH_Password,UID_CPIN_SID, UID_NULL, UID_NULL},
    #if _TCG_ != TCG_PYRITE
        {UID_AUTHORITY_ADMADMIN1,"Admin1", "", FALSE,UID_AUTHORITY_ADMINS,FALSE,SECURE_None, HASH_None,FALSE,AUTH_Password,UID_CPIN_ADMADMIN1,UID_NULL,UID_NULL},
    #endif
    #if TCG_FS_PSID
        {UID_AUTHORITY_PSID,    "PSID",    "", FALSE,UID_NULL, TRUE, SECURE_None, HASH_None, FALSE, AUTH_Password,UID_CPIN_PSID, UID_NULL, UID_NULL}
    #endif
    }
},

//__align(4) const sCPin_Tbl cAdmCPin_Tbl =
{
    { // hdr
        sizeof(sCPin_Tbl),
        sizeof(G1.b.mAdmCPin_Tbl.pty) / sizeof(sColPrty),        // colCnt
        0x07,                                                    // maxCol
        sizeof(G1.b.mAdmCPin_Tbl.val) / sizeof(sCPin_TblObj),    // rowCnt
        sizeof(sCPin_TblObj),                                    // objSize
    },
    { // pty
        { 0x00, sizeof(G1.b.mAdmCPin_Tbl.val[0].uid),        UID_TYPE },      // UID
        { 0x01, sizeof(G1.b.mAdmCPin_Tbl.val[0].name),       STRING_TYPE },   // Name
        { 0x03, sizeof(G1.b.mAdmCPin_Tbl.val[0].cPin),       VBYTE_TYPE },    // PIN
        { 0x04, sizeof(G1.b.mAdmCPin_Tbl.val[0].charSet),    UID_TYPE },      // CharSet
        { 0x05, sizeof(G1.b.mAdmCPin_Tbl.val[0].tryLimit),   VALUE_TYPE },    // TryLimit
        { 0x06, sizeof(G1.b.mAdmCPin_Tbl.val[0].tries),      VALUE_TYPE },    // Tries
        { 0x07, sizeof(G1.b.mAdmCPin_Tbl.val[0].persistence),VALUE_TYPE }     // Persistence
    },
    { // val
        {   UID_CPIN_SID, "C_PIN_SID", // uid, name
            { 0, { '1','2', '3', '4', '5', '6', '7', '8', '9', '0' }, { 0 }}, // sCPin : cPinTag, cPin_val (my_MSID_password), salt
              UID_NULL, 7, 0, FALSE }, // charSet, tryLimit, tries, persistence

        {   UID_CPIN_MSID, "C_PIN_MSID",
            { 0, { 'm', 'y', '_', 'M', 'S', 'I', 'D', '_', 'p', 'a', 's', 's', 'w', 'o', 'r', 'd' }, { 0 }},
              UID_NULL, 0, 0, FALSE },

    #if _TCG_ != TCG_PYRITE
        {   UID_CPIN_ADMADMIN1, "C_PIN_Admin1",
            { 0, { 0 }, { 0 }},
              UID_NULL, 0, 0, FALSE },
    #endif

    #if TCG_FS_PSID
        {   UID_CPIN_PSID, "C_PIN_PSID",
            { 0, { 0 }, { 0 }}, // sCPin : cPinTag, cPin_val (my_MSID_password), salt
              UID_NULL, 5, 0, FALSE }
    #endif
    },
},

//__align(4) const sTPerInfo_Tbl cAdmTPerInfo_Tbl =
{
    { // hdr
        sizeof(sTPerInfo_Tbl),
        sizeof(G1.b.mAdmTPerInfo_Tbl.pty) / sizeof(sColPrty),                               // colCnt
        0x08,                                                                               // maxCol
        sizeof(G1.b.mAdmTPerInfo_Tbl.val) / sizeof(sTPerInfo_TblObj),                       // rowCnt
        sizeof(sTPerInfo_TblObj),                                                           // objSize
    },
    { // ColPty
        {0x00, 8,                                                       UID_TYPE},          // UID
        {0x04, sizeof(G1.b.mAdmTPerInfo_Tbl.val[0].firmwareVersion),    VALUE_TYPE},        // UID
        {0x05, sizeof(G1.b.mAdmTPerInfo_Tbl.val[0].protocolVersion),    VALUE_TYPE},        // ProtocolVersion
        {0x07, sizeof(G1.b.mAdmTPerInfo_Tbl.val[0].ssc),                STRINGLIST_TYPE},   // SSC
        {0x08, sizeof(G1.b.mAdmTPerInfo_Tbl.val[0].preset),             VALUE_TYPE},
    },
    { // val
        {UID_TPERINFO, TPER_FW_VERSION, 0x01, SSC_STRING, FALSE}                            // double '\0' for String List ends.
    }
},

//__align(4) const sTemplate_Tbl cAdmTemplate_Tbl =
{
    {   // hdr
        sizeof(sTemplate_Tbl),
        sizeof(G1.b.mAdmTemplate_Tbl.pty) / sizeof(sColPrty),                       // colCnt
        0x04,                                                                       // maxCol
        sizeof(G1.b.mAdmTemplate_Tbl.val) / sizeof(sTemplate_TblObj),               // rowCnt
        sizeof(sTemplate_TblObj),
    },
    {   //ColPty
        {0x00, 8,                                                   UID_TYPE},      // UID
        {0x01, sizeof(G1.b.mAdmTemplate_Tbl.val[0].name),           STRING_TYPE},   // Name
        {0x02, sizeof(G1.b.mAdmTemplate_Tbl.val[0].revision),       VALUE_TYPE},    // Revision Number
        {0x03, sizeof(G1.b.mAdmTemplate_Tbl.val[0].instances),      VALUE_TYPE},    // Instances
        {0x04, sizeof(G1.b.mAdmTemplate_Tbl.val[0].maxInstances),   VALUE_TYPE}     // Max Instances
    },
    {   // val
        {UID_TEMPLATE_BASE,   "Base",    1, 2, 2},
        {UID_TEMPLATE_ADMIN,  "Admin",   1, 1, 1},
        {UID_TEMPLATE_LOCKING,"Locking", 1, 1, 1}
    }
},

//__align(4) const sSP_Tbl cAdmSP_Tbl =
{
    { // hdr
        sizeof(sSP_Tbl),
        sizeof(G1.b.mAdmSP_Tbl.pty) / sizeof(sColPrty),                 // colCnt
        0x07,                                                           // maxCol
        sizeof(G1.b.mAdmSP_Tbl.val) / sizeof(sSP_TblObj),               // RowCnt
        sizeof(sSP_TblObj),
    },
    { // ColPty
        {0x00, 8,                                       UID_TYPE},      // UID
        {0x01, sizeof(G1.b.mAdmSP_Tbl.val[0].name),     STRING_TYPE},
        {0x06, sizeof(life_cycle_state),                VALUE_TYPE},    // LifeCycle
        {0x07, sizeof(G1.b.mAdmSP_Tbl.val[0].frozen),   VALUE_TYPE}     // Frozen (bool)
    },
    {
        {UID_SP_ADMIN,   "Admin",   manufactured,          FALSE},
        {UID_SP_LOCKING, "Locking", manufactured_inactive, FALSE}
    }
},

#if (_TCG_ == TCG_PYRITE) //&& (TCG_PYRITE_VER>=2)
//__align(4) const sRemovalMechanism_Tbl cRemovalMechanism_Tbl=
{
    { // hdr
        sizeof(sRemovalMsm_Tbl),
        sizeof(G1.b.mAdmRemovalMsm_Tbl.pty) / sizeof(sColPrty),             // colCnt
        0x01,                                                               // maxCol
        sizeof(G1.b.mAdmRemovalMsm_Tbl.val) / sizeof(sRemovalMsm_TblObj),   // RowCnt
        sizeof(sRemovalMsm_TblObj),
    },
    { // pty
        { 0x00,8,UID_TYPE },     //UID
        { 0x01,sizeof(G1.b.mAdmRemovalMsm_Tbl.val[0].activeRM),VALUE_TYPE },   //bool
    },
    {
        {UID_REMOVALMECHANISM, 0x01 }
    },
},
#endif


    TCG_END_TAG


} };

/// ********************************************************///
///                     Locking Table Init                  ///
/// ********************************************************///
/* LockingSP Tables */
__ALIGNED(16) tG2 G2 = { {

{TCG_TBL_ID, TCG_G2_TAG + TCG_TBL_VER},

//__align(4) const sSPInfo_Tbl cLckSPInfo_Tbl =
{
    {   // hdr
        sizeof(sSPInfo_Tbl),
        sizeof(G2.b.mLckSPInfo_Tbl.pty) / sizeof(sColPrty),               // colCnt
        0x06,                                                             // maxCol
        sizeof(G2.b.mLckSPInfo_Tbl.val) / sizeof(sSPInfo_TblObj),         // rowCnt
        sizeof(sSPInfo_TblObj),                                           // objSize
    },
    {   // pty
        {0x00, 8, UID_TYPE},                                              // UID
        {0x01, 8, UID_TYPE},                                              // SPID
        {0x02, sizeof(G2.b.mLckSPInfo_Tbl.val[0].name), STRING_TYPE},     // Name, cannot use "sizeof(sSPInfo_TblObj.name)"
        {0x06, sizeof(G2.b.mLckSPInfo_Tbl.val[0].enabled), VALUE_TYPE}    // Enabled
    },
    {
        {UID_SPINFO, UID_SP_LOCKING, "Locking", TRUE}
    }
},

//__align(4) const sSPTemplates_Tbl cLckSPTemplates_Tbl =
{
    { // hdr
        sizeof(sSPTemplates_Tbl),
        sizeof(G2.b.mLckSPTemplates_Tbl.pty) / sizeof(sColPrty),              // colCnt
        0x03,                                                                 // maxCol
        sizeof(G2.b.mLckSPTemplates_Tbl.val) / sizeof(sSPTemplates_TblObj),   // owCnt
        sizeof(sSPTemplates_TblObj),                                          // objSize
    },
    { // pty
        {0x00,8,UID_TYPE},                                                  // UID
        {0x01,8,UID_TYPE},                                                  // TemplateID
        {0x02,sizeof(G2.b.mLckSPTemplates_Tbl.val[0].name),STRING_TYPE},    // Name
        {0x03,sizeof(G2.b.mLckSPTemplates_Tbl.val[0].version),FBYTE_TYPE}   // Version
    },
    {
        {UID_SPTEMPLATE_1, UID_TEMPLATE_BASE,   "Base",   0x00,0x00,0x00,0x02},
        {UID_SPTEMPLATE_2, UID_TEMPLATE_LOCKING,"Locking",0x00,0x00,0x00,0x02}
    }
},

//__align(4) const sLckTbl_Tbl cLckTbl_Tbl =
{
    {   // hdr
        sizeof(sLckTbl_Tbl),
        sizeof(G2.b.mLckTbl_Tbl.pty) / sizeof(sColPrty),                 // colCnt
        0x0E,                                                            // maxCol
        sizeof(G2.b.mLckTbl_Tbl.val) / sizeof(sLckTbl_TblObj),           // rowCnt
        sizeof(sLckTbl_TblObj),
    },
    {   // ColPty
        {0x00,8,UID_TYPE},                                               // UID
        {0x01,sizeof(G2.b.mLckTbl_Tbl.val[0].name), STRING_TYPE},        // Name
        {0x04,sizeof(G2.b.mLckTbl_Tbl.val[0].kind), VALUE_TYPE},         // Kind (Object or Byte)
        {0x07,sizeof(G2.b.mLckTbl_Tbl.val[0].rows), VALUE_TYPE},         // Rows
        {0x0D,sizeof(G2.b.mLckTbl_Tbl.val[0].mGranularity), VALUE_TYPE},
        {0x0E,sizeof(G2.b.mLckTbl_Tbl.val[0].rGranularity), VALUE_TYPE}  // MaxSize
    },
    {
    #if _TCG_ != TCG_PYRITE
        {UID_TABLE_TABLE,       "Table",        TBL_K_OBJECT, 15+DSTBL_MAX_NUM-1,     0x00,   0x00},  // R1: Table
        {UID_TABLE_SPINFO,      "SPInfo",       TBL_K_OBJECT, 1,                      0x00,   0x00},  // R2:
        {UID_TABLE_SPTEMPLATES, "SPTemplates",  TBL_K_OBJECT, 2,                      0x00,   0x00},  // R3:
        {UID_TABLE_METHODID,    "MethodID",     TBL_K_OBJECT, LCK_METHOD_TBLOBJ_CNT,  0x00,   0x00},
        {UID_TABLE_ACCESSCONTROL,"AccessControl",TBL_K_OBJECT,LCK_ACCESSCTRL_TBLOBJ_CNT,0x00,0x00},
        {UID_TABLE_ACE,         "ACE",          TBL_K_OBJECT, LCK_ACE_TBLOBJ_CNT,     0x00,   0x00},
        {UID_TABLE_AUTHORITY,   "Authority",    TBL_K_OBJECT, LCK_AUTHORITY_TBLOBJ_CNT,0x00,   0x00},
        {UID_TABLE_CPIN,        "C_Pin",        TBL_K_OBJECT, LCK_CPIN_TBLOBJ_CNT,    0x00,   0x00},  // row
        {UID_TABLE_SECRETPROTECT,"SecretProtect",TBL_K_OBJECT,1,                      0x00,   0x00},
        {UID_TABLE_LOCKINGINFO, "LockingInfo",  TBL_K_OBJECT, 1,                      0x00,   0x00},
        {UID_TABLE_LOCKING,     "Locking",      TBL_K_OBJECT, LOCKING_RANGE_CNT+1,    0x00,   0x00},  // row
        {UID_TABLE_MBRCONTROL,  "MBRControl",   TBL_K_OBJECT, 1,                      0x00,   0x00},
        {UID_TABLE_MBR,         "MBR",          TBL_K_BYTE,   TCG_MBR_LEN,            0x01,   0x01},  // VU/VU
        {UID_TABLE_K_AES_256,   "K_AES_256",    TBL_K_OBJECT, LOCKING_RANGE_CNT+1,    0x00,   0x00},  // row
        {UID_TABLE_DATASTORE,   "DataStore",    TBL_K_BYTE,   TCG_DATASTORE_LEN,      0x01,   0x01},  // VU/VU
        {UID_TABLE_DATASTORE2|UID_FF,  "DataStore2",   TBL_K_BYTE,   0x00,            0x01,   0x01},  // VU/VU
        {UID_TABLE_DATASTORE3|UID_FF,  "DataStore3",   TBL_K_BYTE,   0x00,            0x01,   0x01},  // VU/VU
        {UID_TABLE_DATASTORE4|UID_FF,  "DataStore4",   TBL_K_BYTE,   0x00,            0x01,   0x01},  // VU/VU
        {UID_TABLE_DATASTORE5|UID_FF,  "DataStore5",   TBL_K_BYTE,   0x00,            0x01,   0x01},  // VU/VU
        {UID_TABLE_DATASTORE6|UID_FF,  "DataStore6",   TBL_K_BYTE,   0x00,            0x01,   0x01},  // VU/VU
        {UID_TABLE_DATASTORE7|UID_FF,  "DataStore7",   TBL_K_BYTE,   0x00,            0x01,   0x01},  // VU/VU
        {UID_TABLE_DATASTORE8|UID_FF,  "DataStore8",   TBL_K_BYTE,   0x00,            0x01,   0x01},  // VU/VU
        {UID_TABLE_DATASTORE9|UID_FF,  "DataStore9",   TBL_K_BYTE,   0x00,            0x01,   0x01}   // VU/VU
    #else
        {UID_TABLE_TABLE,       "Table",        TBL_K_OBJECT, 13,                     0x00,   0x00},  // R1: Table
        {UID_TABLE_SPINFO,      "SPInfo",       TBL_K_OBJECT, 1,                      0x00,   0x00},  // R2:
        {UID_TABLE_SPTEMPLATES, "SPTemplates",  TBL_K_OBJECT, 2,                      0x00,   0x00},  // R3:
        {UID_TABLE_METHODID,    "MethodID",     TBL_K_OBJECT, LCK_METHOD_TBLOBJ_CNT,  0x00,   0x00},
        {UID_TABLE_ACCESSCONTROL,"AccessControl",TBL_K_OBJECT,LCK_ACCESSCTRL_TBLOBJ_CNT,0x00, 0x00},
        {UID_TABLE_ACE,         "ACE",          TBL_K_OBJECT, LCK_ACE_TBLOBJ_CNT,     0x00,   0x00},
        {UID_TABLE_AUTHORITY,   "Authority",    TBL_K_OBJECT, LCK_AUTHORITY_TBLOBJ_CNT,0x00,  0x00},
        {UID_TABLE_CPIN,        "C_Pin",        TBL_K_OBJECT, LCK_CPIN_TBLOBJ_CNT,    0x00,   0x00},  // row
      //{UID_TABLE_SECRETPROTECT,"SecretProtect",TBL_K_OBJECT,1,                      0x00,   0x00},
        {UID_TABLE_LOCKINGINFO, "LockingInfo",  TBL_K_OBJECT, 1,                      0x00,   0x00},
        {UID_TABLE_LOCKING,     "Locking",      TBL_K_OBJECT, LOCKING_RANGE_CNT+1,    0x00,   0x00},  // row
        {UID_TABLE_MBRCONTROL,  "MBRControl",   TBL_K_OBJECT, 1,                      0x00,   0x00},
        {UID_TABLE_MBR,         "MBR",          TBL_K_BYTE,   TCG_MBR_LEN,            0x01,   0x01},  // VU/VU
      //{UID_TABLE_K_AES_256,   "K_AES_256",    TBL_K_OBJECT, LOCKING_RANGE_CNT+1,    0x00,   0x00},  // row
        {UID_TABLE_DATASTORE,   "DataStore",    TBL_K_BYTE,   TCG_DATASTORE_LEN,      0x01,   0x01},  // VU/VU
    #endif
    }
},

//__align(4) const sLckMethod_Tbl cLckMethod_Tbl =
{
    {   // hdr
        sizeof(sLckMethod_Tbl),
        sizeof(G2.b.mLckMethod_Tbl.pty) / sizeof(sColPrty),               // colCnt
        0x03,                                                             // maxCol
        sizeof(G2.b.mLckMethod_Tbl.val) / sizeof(sMethod_TblObj),         // rowCnt
        sizeof(sMethod_TblObj),
    },
    {   // ColPty
        {0x00,8,UID_TYPE},                                          // UID
        {0x01,sizeof(G2.b.mLckMethod_Tbl.val[0].name),STRING_TYPE}  // Kind (Object or Byte)
    },
    {   // val
        {UID_METHODID_NEXT,         "Next"},        // R1:
        {UID_METHODID_GETACL,       "GetACL"},
    #if _TCG_ != TCG_PYRITE
        {UID_METHODID_GENKEY,       "GenKey"},
    #endif
        {UID_METHODID_REVERTSP,     "RevertSP"},
        {UID_METHODID_GET,          "Get"},
        {UID_METHODID_SET,          "Set"},
        {UID_METHODID_AUTHENTICATE, "Authenticate"},
        {UID_METHODID_RANDOM,       "Random"},
    #if _TCG_ != TCG_PYRITE
        {UID_METHODID_REACTIVATE,   "Reactivate"},
        {UID_METHODID_ERASE,        "Erase"}
    #endif
    }
},

//__align(4) const sLckAccessCtrl_Tbl cLckAccessCtrl_Tbl =
{
    {   // SP: 3 row + 1 rows
        {UID_THISSP,    UID_METHODID_REVERTSP,      {UID_ACE_ADMIN,  0,0,0},UID_ACE_ANYBODY},
        {UID_THISSP,    UID_METHODID_AUTHENTICATE,  {UID_ACE_ANYBODY,0,0,0},UID_ACE_ANYBODY},
        {UID_THISSP,    UID_METHODID_RANDOM,        {UID_ACE_ANYBODY,0,0,0},UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_THISSP,    UID_METHODID_REACTIVATE,    {UID_ACE_SP_REACTIVATE_ADMIN,0,0,0},UID_ACE_ANYBODY},
    #endif
    },
    {   // Table: 15 rows + 1 row
        {UID_TABLE,             UID_METHODID_NEXT,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},  // R1: Table.Next
        {UID_TABLE_TABLE,       UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},  // R2: TableObj.Get
        {UID_TABLE_SPINFO,      UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},  // R3: TableObj.Get
        {UID_TABLE_SPTEMPLATES, UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_METHODID,    UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_ACCESSCONTROL,UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_ACE,         UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_AUTHORITY,   UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_CPIN,        UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_TABLE_SECRETPROTECT,UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    #endif
        {UID_TABLE_LOCKINGINFO, UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_LOCKING,     UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_MBRCONTROL,  UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_MBR,         UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_TABLE_K_AES_256,   UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    #endif
        {UID_TABLE_DATASTORE,   UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_TABLE_DATASTORE2,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_DATASTORE3,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_DATASTORE4,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_DATASTORE5,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_DATASTORE6,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_DATASTORE7,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_DATASTORE8,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_TABLE_DATASTORE9,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    #endif
    },
    {   // SPInfo: 1 row
        {UID_SPINFO,            UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    },
    {   // SPTemplates: 3 row
        {UID_SPTEMPLATE,        UID_METHODID_NEXT,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_SPTEMPLATE_1,      UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_SPTEMPLATE_2,      UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    },
    {   // MethodID: 7 rows + 2 rows
        {UID_METHODID,          UID_METHODID_NEXT,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},   // R1: Method.Next
        {UID_METHODID_NEXT,     UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_METHODID_GETACL,   UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_METHODID_GENKEY,   UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    #endif
        {UID_METHODID_REVERTSP, UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_METHODID_GET,      UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_METHODID_SET,      UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_METHODID_AUTHENTICATE,UID_METHODID_GET,{UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_METHODID_RANDOM,   UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_METHODID_REACTIVATE,UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_METHODID_ERASE,    UID_METHODID_GET,   {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    #endif
    },
    {   // ACE: 65 rows + 58 rows
        {UID_ACE,                             UID_METHODID_NEXT,  {UID_ACE_ANYBODY,    0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_ANYBODY,                     UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_ADMIN,                       UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_ACE_ANYBODY_GET_COMMONNAME,      UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_ADMINS_SET_COMMONNAME,       UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
    #endif
        {UID_ACE_ACE_GET_ALL,                 UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_ACE_GET_ALL,                 UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_ACE_SET_BOOLEANEXPRESSION,   UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_AUTHORITY_GET_ALL,           UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_AUTHORITY_GET_ALL,           UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_AUTHORITY_SET_ENABLED,       UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},

        {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,  UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_C_PIN_ADMINS_SET_PIN,        UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_C_PIN_USER1_SET_PIN,         UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_C_PIN_USER2_SET_PIN,         UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_ACE_C_PIN_USER3_SET_PIN,   UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_C_PIN_USER4_SET_PIN,   UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_C_PIN_USER5_SET_PIN,   UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_C_PIN_USER6_SET_PIN,   UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_C_PIN_USER7_SET_PIN,   UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_C_PIN_USER8_SET_PIN,   UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_C_PIN_USER9_SET_PIN,   UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
    #endif
        {UID_ACE_C_PIN_USER1_SET_PIN,   UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_C_PIN_USER2_SET_PIN,   UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_ACE_C_PIN_USER3_SET_PIN,   UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_C_PIN_USER4_SET_PIN,   UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},      // to User8 for Opal2
        {UID_ACE_C_PIN_USER5_SET_PIN,   UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},      // to User8 for Opal2
        {UID_ACE_C_PIN_USER6_SET_PIN,   UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},      // to User8 for Opal2
        {UID_ACE_C_PIN_USER7_SET_PIN,   UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},      // to User8 for Opal2
        {UID_ACE_C_PIN_USER8_SET_PIN,   UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},      // to User8 for Opal2
        {UID_ACE_C_PIN_USER9_SET_PIN,   UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},      // to User8 for Opal2

        {UID_ACE_K_AES_256_GLOBALRANGE_GENKEY,UID_METHODID_GET,{UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_GLOBALRANGE_GENKEY,UID_METHODID_SET,{UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE1_GENKEY, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE1_GENKEY, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE2_GENKEY, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE2_GENKEY, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE3_GENKEY, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE3_GENKEY, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE4_GENKEY, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE4_GENKEY, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE5_GENKEY, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE5_GENKEY, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE6_GENKEY, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE6_GENKEY, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE7_GENKEY, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE7_GENKEY, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_K_AES_256_RANGE8_GENKEY, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},  // to Range8 for opal2
        {UID_ACE_K_AES_256_RANGE8_GENKEY, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_K_AES_MODE,            UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
    #endif
        {UID_ACE_LOCKING_GRANGE_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_GRANGE_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_ACE_LOCKING_RANGE1_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE1_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE2_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE2_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE3_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE3_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE4_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE4_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE5_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE5_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE6_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE6_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE7_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE7_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE8_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE8_GET_RANGESTARTTOACTIVEKEY,UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
    #endif
        {UID_ACE_LOCKING_GRANGE_SET_RDLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_GRANGE_SET_RDLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_ACE_LOCKING_RANGE1_SET_RDLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE1_SET_RDLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE2_SET_RDLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE2_SET_RDLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE3_SET_RDLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE3_SET_RDLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE4_SET_RDLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE4_SET_RDLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE5_SET_RDLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE5_SET_RDLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE6_SET_RDLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE6_SET_RDLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE7_SET_RDLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE7_SET_RDLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE8_SET_RDLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE8_SET_RDLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
    #endif
        {UID_ACE_LOCKING_GRANGE_SET_WRLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_GRANGE_SET_WRLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_ACE_LOCKING_RANGE1_SET_WRLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE1_SET_WRLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE2_SET_WRLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE2_SET_WRLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE3_SET_WRLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE3_SET_WRLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE4_SET_WRLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE4_SET_WRLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE5_SET_WRLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE5_SET_WRLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE6_SET_WRLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE6_SET_WRLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE7_SET_WRLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE7_SET_WRLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE8_SET_WRLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE8_SET_WRLOCKED, UID_METHODID_SET, {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
    #endif
        {UID_ACE_LOCKING_GLBLRNG_ADMINS_SET, UID_METHODID_GET,  {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_ACE_LOCKING_ADMINS_RANGESTARTTOLOCKED, UID_METHODID_GET, {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
    #endif
        {UID_ACE_MBRCONTROL_ADMINS_SET, UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_MBRCONTROL_SET_DONE,   UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_MBRCONTROL_SET_DONE,   UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE_GET_ALL,     UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE_GET_ALL,     UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE_SET_ALL,     UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE_SET_ALL,     UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE // *** 32 rows
        {UID_ACE_DATASTORE2_GET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE2_GET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE2_SET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE2_SET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE3_GET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE3_GET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE3_SET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE3_SET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE4_GET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE4_GET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE4_SET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE4_SET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE5_GET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE5_GET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE5_SET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE5_SET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE6_GET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE6_GET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE6_SET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE6_SET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE7_GET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE7_GET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE7_SET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE7_SET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE8_GET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE8_GET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE8_SET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE8_SET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE9_GET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE9_GET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE9_SET_ALL,    ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_DATASTORE9_SET_ALL,    ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},

        {UID_ACE_LOCKING_GRANGE_SET_READTOLOR,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE1_SET_READTOLOR,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE2_SET_READTOLOR,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE3_SET_READTOLOR,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE4_SET_READTOLOR,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE5_SET_READTOLOR,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE6_SET_READTOLOR,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE7_SET_READTOLOR,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE8_SET_READTOLOR,  ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE1_SET_RANGE,      ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE2_SET_RANGE,      ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE3_SET_RANGE,      ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE4_SET_RANGE,      ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE5_SET_RANGE,      ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE6_SET_RANGE,      ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE7_SET_RANGE,      ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE8_SET_RANGE,      ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},

        {UID_ACE_CPIN_ANYBODY_GET_NOPIN,        ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_SP_REACTIVATE_ADMIN,            UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_SP_REACTIVATE_ADMIN,            UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},

        {UID_ACE_LOCKING_GRANGE_ERASE,          ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_GRANGE_ERASE,          ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE1_ERASE,          ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE1_ERASE,          ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE2_ERASE,          ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE2_ERASE,          ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE3_ERASE,          ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE3_ERASE,          ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE4_ERASE,          ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE4_ERASE,          ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE5_ERASE,          ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE5_ERASE,          ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE6_ERASE,          ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE6_ERASE,          ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE7_ERASE,          ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE7_ERASE,          ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE8_ERASE,          ~UID_METHODID_GET,  {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_ACE_LOCKING_RANGE8_ERASE,          ~UID_METHODID_SET,  {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0}, UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_ACE_USER1_SET_COMMONNAME,        UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER2_SET_COMMONNAME,        UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER3_SET_COMMONNAME,        UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER4_SET_COMMONNAME,        UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER5_SET_COMMONNAME,        UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER6_SET_COMMONNAME,        UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER7_SET_COMMONNAME,        UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER8_SET_COMMONNAME,        UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER9_SET_COMMONNAME,        UID_METHODID_GET,   {UID_ACE_ACE_GET_ALL,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER1_SET_COMMONNAME,        UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER2_SET_COMMONNAME,        UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER3_SET_COMMONNAME,        UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER4_SET_COMMONNAME,        UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER5_SET_COMMONNAME,        UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER6_SET_COMMONNAME,        UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER7_SET_COMMONNAME,        UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER8_SET_COMMONNAME,        UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0},    UID_ACE_ANYBODY},
        {UID_ACE_USER9_SET_COMMONNAME,        UID_METHODID_SET,   {UID_ACE_ACE_SET_BOOLEANEXPRESSION,0,0,0},    UID_ACE_ANYBODY},
    #endif
    #endif
    },
    {    // Authority: 28 rows
        {UID_AUTHORITY,         UID_METHODID_NEXT,      {UID_ACE_ANYBODY,0,0,0},               UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_AUTHORITY_ANYBODY, UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_ADMINS,  UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_ADMIN1,  UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_ADMIN2,  UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_ADMIN3,  UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_ADMIN4,  UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_USERS,   UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER1,   UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER2,   UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER3,   UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER4,   UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER5,   UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER6,   UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER7,   UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER8,   UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER9,   UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,UID_ACE_ANYBODY_GET_COMMONNAME,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_ADMIN1,  UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,UID_ACE_ADMINS_SET_COMMONNAME,0,0},  UID_ACE_ANYBODY},
        {UID_AUTHORITY_ADMIN2,  UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,UID_ACE_ADMINS_SET_COMMONNAME,0,0},  UID_ACE_ANYBODY},
        {UID_AUTHORITY_ADMIN3,  UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,UID_ACE_ADMINS_SET_COMMONNAME,0,0},  UID_ACE_ANYBODY},
        {UID_AUTHORITY_ADMIN4,  UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,UID_ACE_ADMINS_SET_COMMONNAME,0,0},  UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER1,   UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,UID_ACE_USER1_SET_COMMONNAME,0,0},   UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER2,   UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,UID_ACE_USER2_SET_COMMONNAME,0,0},   UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER3,   UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,UID_ACE_USER3_SET_COMMONNAME,0,0},   UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER4,   UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,UID_ACE_USER4_SET_COMMONNAME,0,0},   UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER5,   UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,UID_ACE_USER5_SET_COMMONNAME,0,0},   UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER6,   UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,UID_ACE_USER6_SET_COMMONNAME,0,0},   UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER7,   UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,UID_ACE_USER7_SET_COMMONNAME,0,0},   UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER8,   UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,UID_ACE_USER8_SET_COMMONNAME,0,0},   UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER9,   UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,UID_ACE_USER9_SET_COMMONNAME,0,0},   UID_ACE_ANYBODY},
    #else
        {UID_AUTHORITY_ANYBODY, UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,0,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_ADMINS,  UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,0,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_ADMIN1,  UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,0,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_USERS,   UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,0,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER1,   UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,0,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER2,   UID_METHODID_GET,       {UID_ACE_AUTHORITY_GET_ALL,0,0,0},     UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER1,   UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,0,0,0}, UID_ACE_ANYBODY},
        {UID_AUTHORITY_USER2,   UID_METHODID_SET,       {UID_ACE_AUTHORITY_SET_ENABLED,0,0,0}, UID_ACE_ANYBODY},
    #endif
    },
    {   // CPIN: 25 rows
        {UID_CPIN,       UID_METHODID_NEXT, {UID_ACE_ANYBODY,0,0,0},            UID_ACE_ANYBODY},           // R1: CPIN.Next
    #if _TCG_ != TCG_PYRITE
        {UID_CPIN_ADMIN1, UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},   // R2:
        {UID_CPIN_ADMIN1, UID_METHODID_SET, {UID_ACE_C_PIN_ADMINS_SET_PIN,0,0,0},       UID_ACE_ANYBODY},
        {UID_CPIN_ADMIN2, UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},
        {UID_CPIN_ADMIN2, UID_METHODID_SET, {UID_ACE_C_PIN_ADMINS_SET_PIN,0,0,0},       UID_ACE_ANYBODY},
        {UID_CPIN_ADMIN3, UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},
        {UID_CPIN_ADMIN3, UID_METHODID_SET, {UID_ACE_C_PIN_ADMINS_SET_PIN,0,0,0},       UID_ACE_ANYBODY},
        {UID_CPIN_ADMIN4, UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},
        {UID_CPIN_ADMIN4, UID_METHODID_SET, {UID_ACE_C_PIN_ADMINS_SET_PIN,0,0,0},       UID_ACE_ANYBODY},
        {UID_CPIN_USER1,  UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},
        {UID_CPIN_USER1,  UID_METHODID_SET, {UID_ACE_C_PIN_USER1_SET_PIN,0,0,0},        UID_ACE_ANYBODY},
        {UID_CPIN_USER2,  UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},
        {UID_CPIN_USER2,  UID_METHODID_SET, {UID_ACE_C_PIN_USER2_SET_PIN,0,0,0},        UID_ACE_ANYBODY},
        {UID_CPIN_USER3,  UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},
        {UID_CPIN_USER3,  UID_METHODID_SET, {UID_ACE_C_PIN_USER3_SET_PIN,0,0,0},        UID_ACE_ANYBODY},
        {UID_CPIN_USER4,  UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},
        {UID_CPIN_USER4,  UID_METHODID_SET, {UID_ACE_C_PIN_USER4_SET_PIN,0,0,0},        UID_ACE_ANYBODY},
        {UID_CPIN_USER5,  UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},
        {UID_CPIN_USER5,  UID_METHODID_SET, {UID_ACE_C_PIN_USER5_SET_PIN,0,0,0},        UID_ACE_ANYBODY},
        {UID_CPIN_USER6,  UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},
        {UID_CPIN_USER6,  UID_METHODID_SET, {UID_ACE_C_PIN_USER6_SET_PIN,0,0,0},        UID_ACE_ANYBODY},
        {UID_CPIN_USER7,  UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},
        {UID_CPIN_USER7,  UID_METHODID_SET, {UID_ACE_C_PIN_USER7_SET_PIN,0,0,0},        UID_ACE_ANYBODY},
        {UID_CPIN_USER8,  UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},
        {UID_CPIN_USER8,  UID_METHODID_SET, {UID_ACE_C_PIN_USER8_SET_PIN,0,0,0},        UID_ACE_ANYBODY},
        {UID_CPIN_USER9,  UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},
        {UID_CPIN_USER9,  UID_METHODID_SET, {UID_ACE_C_PIN_USER9_SET_PIN,0,0,0},        UID_ACE_ANYBODY},
    #else
        {UID_CPIN_ADMIN1, UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},   // R2:
        {UID_CPIN_ADMIN1, UID_METHODID_SET, {UID_ACE_C_PIN_ADMINS_SET_PIN,0,0,0},       UID_ACE_ANYBODY},
        {UID_CPIN_USER1,  UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},
        {UID_CPIN_USER1,  UID_METHODID_SET, {UID_ACE_C_PIN_USER1_SET_PIN,0,0,0},        UID_ACE_ANYBODY},
        {UID_CPIN_USER2,  UID_METHODID_GET, {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,0,0,0}, UID_ACE_ANYBODY},
        {UID_CPIN_USER2,  UID_METHODID_SET, {UID_ACE_C_PIN_USER2_SET_PIN,0,0,0},        UID_ACE_ANYBODY},
    #endif
    },
    #if _TCG_ != TCG_PYRITE    // SecretPortect: +2 rows
    {
        {UID_SECRETPROTECT,     UID_METHODID_NEXT,    {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_SECRETPROTECT_256, UID_METHODID_GET,     {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    },
    #endif

    {   // LockingInfo: 1 row
        {UID_LOCKINGINFO,       UID_METHODID_GET,     {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    },
    {   // Locking: 11 rows + 8 rows
        {UID_LOCKING,           UID_METHODID_NEXT,    {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_LOCKING_GRANGE,    UID_METHODID_GET,     {UID_ACE_LOCKING_GRANGE_GET_RANGESTARTTOACTIVEKEY,  UID_ACE_ANYBODY_GET_COMMONNAME,0,0}, UID_ACE_ANYBODY},
        {UID_LOCKING_GRANGE,    UID_METHODID_SET,     {UID_ACE_LOCKING_GLBLRNG_ADMINS_SET,        UID_ACE_LOCKING_GRANGE_SET_RDLOCKED,  UID_ACE_LOCKING_GRANGE_SET_WRLOCKED,UID_ACE_ADMINS_SET_COMMONNAME},  UID_ACE_ANYBODY},           //ACL: >1
        {UID_LOCKING_GRANGE,    ~UID_METHODID_ERASE,  {UID_ACE_LOCKING_GRANGE_ERASE,0,0,0}, UID_ACE_ANYBODY},

        {UID_LOCKING_RANGE1,    UID_METHODID_GET,     {UID_ACE_LOCKING_RANGE1_GET_RANGESTARTTOACTIVEKEY,  UID_ACE_ANYBODY_GET_COMMONNAME,0,0}, UID_ACE_ANYBODY},
        {UID_LOCKING_RANGE1,    UID_METHODID_SET,     {UID_ACE_LOCKING_ADMINS_RANGESTARTTOLOCKED, UID_ACE_LOCKING_RANGE1_SET_RDLOCKED,  UID_ACE_LOCKING_RANGE1_SET_WRLOCKED,UID_ACE_ADMINS_SET_COMMONNAME},  UID_ACE_ANYBODY}, //ACL: >1
        {UID_LOCKING_RANGE1,    ~UID_METHODID_ERASE,  {UID_ACE_LOCKING_RANGE1_ERASE,0,0,0}, UID_ACE_ANYBODY},

        {UID_LOCKING_RANGE2,    UID_METHODID_GET,     {UID_ACE_LOCKING_RANGE2_GET_RANGESTARTTOACTIVEKEY,  UID_ACE_ANYBODY_GET_COMMONNAME,0,0}, UID_ACE_ANYBODY},
        {UID_LOCKING_RANGE2,    UID_METHODID_SET,     {UID_ACE_LOCKING_ADMINS_RANGESTARTTOLOCKED, UID_ACE_LOCKING_RANGE2_SET_RDLOCKED,  UID_ACE_LOCKING_RANGE2_SET_WRLOCKED,UID_ACE_ADMINS_SET_COMMONNAME},  UID_ACE_ANYBODY}, //ACL: >1
        {UID_LOCKING_RANGE2,    ~UID_METHODID_ERASE,  {UID_ACE_LOCKING_RANGE2_ERASE,0,0,0}, UID_ACE_ANYBODY},

        {UID_LOCKING_RANGE3,    UID_METHODID_GET,     {UID_ACE_LOCKING_RANGE3_GET_RANGESTARTTOACTIVEKEY,  UID_ACE_ANYBODY_GET_COMMONNAME,0,0}, UID_ACE_ANYBODY},
        {UID_LOCKING_RANGE3,    UID_METHODID_SET,     {UID_ACE_LOCKING_ADMINS_RANGESTARTTOLOCKED, UID_ACE_LOCKING_RANGE3_SET_RDLOCKED,  UID_ACE_LOCKING_RANGE3_SET_WRLOCKED,UID_ACE_ADMINS_SET_COMMONNAME},  UID_ACE_ANYBODY}, //ACL: >1
        {UID_LOCKING_RANGE3,    ~UID_METHODID_ERASE,  {UID_ACE_LOCKING_RANGE3_ERASE,0,0,0}, UID_ACE_ANYBODY},

        {UID_LOCKING_RANGE4,    UID_METHODID_GET,     {UID_ACE_LOCKING_RANGE4_GET_RANGESTARTTOACTIVEKEY,  UID_ACE_ANYBODY_GET_COMMONNAME,0,0}, UID_ACE_ANYBODY},
        {UID_LOCKING_RANGE4,    UID_METHODID_SET,     {UID_ACE_LOCKING_ADMINS_RANGESTARTTOLOCKED, UID_ACE_LOCKING_RANGE4_SET_RDLOCKED,  UID_ACE_LOCKING_RANGE4_SET_WRLOCKED,UID_ACE_ADMINS_SET_COMMONNAME},  UID_ACE_ANYBODY}, //ACL: >1
        {UID_LOCKING_RANGE4,    ~UID_METHODID_ERASE,  {UID_ACE_LOCKING_RANGE4_ERASE,0,0,0}, UID_ACE_ANYBODY},

        {UID_LOCKING_RANGE5,    UID_METHODID_GET,     {UID_ACE_LOCKING_RANGE5_GET_RANGESTARTTOACTIVEKEY,  UID_ACE_ANYBODY_GET_COMMONNAME,0,0}, UID_ACE_ANYBODY},
        {UID_LOCKING_RANGE5,    UID_METHODID_SET,     {UID_ACE_LOCKING_ADMINS_RANGESTARTTOLOCKED, UID_ACE_LOCKING_RANGE5_SET_RDLOCKED,  UID_ACE_LOCKING_RANGE5_SET_WRLOCKED,UID_ACE_ADMINS_SET_COMMONNAME},  UID_ACE_ANYBODY}, //ACL: >1
        {UID_LOCKING_RANGE5,    ~UID_METHODID_ERASE,  {UID_ACE_LOCKING_RANGE5_ERASE,0,0,0}, UID_ACE_ANYBODY},

        {UID_LOCKING_RANGE6,    UID_METHODID_GET,     {UID_ACE_LOCKING_RANGE6_GET_RANGESTARTTOACTIVEKEY,  UID_ACE_ANYBODY_GET_COMMONNAME,0,0}, UID_ACE_ANYBODY},
        {UID_LOCKING_RANGE6,    UID_METHODID_SET,     {UID_ACE_LOCKING_ADMINS_RANGESTARTTOLOCKED, UID_ACE_LOCKING_RANGE6_SET_RDLOCKED,  UID_ACE_LOCKING_RANGE6_SET_WRLOCKED,UID_ACE_ADMINS_SET_COMMONNAME},  UID_ACE_ANYBODY}, //ACL: >1
        {UID_LOCKING_RANGE6,    ~UID_METHODID_ERASE,  {UID_ACE_LOCKING_RANGE6_ERASE,0,0,0}, UID_ACE_ANYBODY},

        {UID_LOCKING_RANGE7,    UID_METHODID_GET,     {UID_ACE_LOCKING_RANGE7_GET_RANGESTARTTOACTIVEKEY,  UID_ACE_ANYBODY_GET_COMMONNAME,0,0}, UID_ACE_ANYBODY},
        {UID_LOCKING_RANGE7,    UID_METHODID_SET,     {UID_ACE_LOCKING_ADMINS_RANGESTARTTOLOCKED, UID_ACE_LOCKING_RANGE7_SET_RDLOCKED,  UID_ACE_LOCKING_RANGE7_SET_WRLOCKED,UID_ACE_ADMINS_SET_COMMONNAME},  UID_ACE_ANYBODY}, //ACL: >1
        {UID_LOCKING_RANGE7,    ~UID_METHODID_ERASE,  {UID_ACE_LOCKING_RANGE7_ERASE,0,0,0}, UID_ACE_ANYBODY},

        {UID_LOCKING_RANGE8,    UID_METHODID_GET,     {UID_ACE_LOCKING_RANGE8_GET_RANGESTARTTOACTIVEKEY,  UID_ACE_ANYBODY_GET_COMMONNAME,0,0}, UID_ACE_ANYBODY},
        {UID_LOCKING_RANGE8,    UID_METHODID_SET,     {UID_ACE_LOCKING_ADMINS_RANGESTARTTOLOCKED, UID_ACE_LOCKING_RANGE8_SET_RDLOCKED,  UID_ACE_LOCKING_RANGE8_SET_WRLOCKED,UID_ACE_ADMINS_SET_COMMONNAME},  UID_ACE_ANYBODY}, //ACL: >1
        {UID_LOCKING_RANGE8,    ~UID_METHODID_ERASE,  {UID_ACE_LOCKING_RANGE8_ERASE,0,0,0}, UID_ACE_ANYBODY},
    #else
        {UID_LOCKING_GRANGE,    UID_METHODID_GET,     {UID_ACE_LOCKING_GRANGE_GET_RANGESTARTTOACTIVEKEY,0,0,0}, UID_ACE_ANYBODY},
        {UID_LOCKING_GRANGE,    UID_METHODID_SET,     {UID_ACE_LOCKING_GLBLRNG_ADMINS_SET,  UID_ACE_LOCKING_GRANGE_SET_RDLOCKED,  UID_ACE_LOCKING_GRANGE_SET_WRLOCKED,0}, UID_ACE_ANYBODY}, //ACL: >1
    #endif
    },
    {   // MBRControl: 2 rows
        {UID_MBRCONTROL,        UID_METHODID_GET,     {UID_ACE_ANYBODY,0,0,0},               UID_ACE_ANYBODY},
        {UID_MBRCONTROL,        UID_METHODID_SET,     {UID_ACE_MBRCONTROL_ADMINS_SET,UID_ACE_MBRCONTROL_SET_DONE,0,0}, UID_ACE_ANYBODY}, //ACL>1
    },
    {   // MBR: 2 rows
        {UID_MBR,               UID_METHODID_GET,     {UID_ACE_ANYBODY,0,0,0}, UID_ACE_ANYBODY},
        {UID_MBR,               UID_METHODID_SET,     {UID_ACE_ADMIN,0,0,0},   UID_ACE_ANYBODY},
    },
    #if _TCG_ != TCG_PYRITE // K_AES: 10 rows + 8 rows
    {
        {UID_K_AES_256_GRANGE_KEY, UID_METHODID_GENKEY,     {UID_ACE_K_AES_256_GLOBALRANGE_GENKEY,0,0,0}, UID_ACE_ANYBODY},
        {UID_K_AES_256_GRANGE_KEY, UID_METHODID_GET,        {UID_ACE_K_AES_MODE,0,0,0},              UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE1_KEY, UID_METHODID_GENKEY,     {UID_ACE_K_AES_256_RANGE1_GENKEY,0,0,0}, UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE1_KEY, UID_METHODID_GET,        {UID_ACE_K_AES_MODE,0,0,0},              UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE2_KEY, UID_METHODID_GENKEY,     {UID_ACE_K_AES_256_RANGE2_GENKEY,0,0,0}, UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE2_KEY, UID_METHODID_GET,        {UID_ACE_K_AES_MODE,0,0,0},              UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE3_KEY, UID_METHODID_GENKEY,     {UID_ACE_K_AES_256_RANGE3_GENKEY,0,0,0}, UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE3_KEY, UID_METHODID_GET,        {UID_ACE_K_AES_MODE,0,0,0},              UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE4_KEY, UID_METHODID_GENKEY,     {UID_ACE_K_AES_256_RANGE4_GENKEY,0,0,0}, UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE4_KEY, UID_METHODID_GET,        {UID_ACE_K_AES_MODE,0,0,0},              UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE5_KEY, UID_METHODID_GENKEY,     {UID_ACE_K_AES_256_RANGE5_GENKEY,0,0,0}, UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE5_KEY, UID_METHODID_GET,        {UID_ACE_K_AES_MODE,0,0,0},              UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE6_KEY, UID_METHODID_GENKEY,     {UID_ACE_K_AES_256_RANGE6_GENKEY,0,0,0}, UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE6_KEY, UID_METHODID_GET,        {UID_ACE_K_AES_MODE,0,0,0},              UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE7_KEY, UID_METHODID_GENKEY,     {UID_ACE_K_AES_256_RANGE7_GENKEY,0,0,0}, UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE7_KEY, UID_METHODID_GET,        {UID_ACE_K_AES_MODE,0,0,0},              UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE8_KEY, UID_METHODID_GENKEY,     {UID_ACE_K_AES_256_RANGE8_GENKEY,0,0,0}, UID_ACE_ANYBODY},
        {UID_K_AES_256_RANGE8_KEY, UID_METHODID_GET,        {UID_ACE_K_AES_MODE,0,0,0},              UID_ACE_ANYBODY},
    },
    #endif

    {   // DataStore: 2 rows
        {UID_DATASTORE,     UID_METHODID_GET,   {UID_ACE_DATASTORE_GET_ALL,0,0,0},  UID_ACE_ANYBODY},
        {UID_DATASTORE,     UID_METHODID_SET,   {UID_ACE_DATASTORE_SET_ALL,0,0,0},  UID_ACE_ANYBODY},
    #if _TCG_ != TCG_PYRITE
        {UID_DATASTORE2,    ~UID_METHODID_GET,  {UID_ACE_DATASTORE2_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE2,    ~UID_METHODID_SET,  {UID_ACE_DATASTORE2_SET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE3,    ~UID_METHODID_GET,  {UID_ACE_DATASTORE3_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE3,    ~UID_METHODID_SET,  {UID_ACE_DATASTORE3_SET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE4,    ~UID_METHODID_GET,  {UID_ACE_DATASTORE4_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE4,    ~UID_METHODID_SET,  {UID_ACE_DATASTORE4_SET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE5,    ~UID_METHODID_GET,  {UID_ACE_DATASTORE5_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE5,    ~UID_METHODID_SET,  {UID_ACE_DATASTORE5_SET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE6,    ~UID_METHODID_GET,  {UID_ACE_DATASTORE6_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE6,    ~UID_METHODID_SET,  {UID_ACE_DATASTORE6_SET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE7,    ~UID_METHODID_GET,  {UID_ACE_DATASTORE7_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE7,    ~UID_METHODID_SET,  {UID_ACE_DATASTORE7_SET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE8,    ~UID_METHODID_GET,  {UID_ACE_DATASTORE8_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE8,    ~UID_METHODID_SET,  {UID_ACE_DATASTORE8_SET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE9,    ~UID_METHODID_GET,  {UID_ACE_DATASTORE9_GET_ALL,0,0,0}, UID_ACE_ANYBODY},
        {UID_DATASTORE9,    ~UID_METHODID_SET,  {UID_ACE_DATASTORE9_SET_ALL,0,0,0}, UID_ACE_ANYBODY},
    #endif
    },
    {   // ColPty
        {0x01,8,UID_TYPE},                                                  // InvokingID
        {0x02,8,UID_TYPE},                                                  // MethodID
        {0x04,sizeof(G2.b.mLckAxsCtrl_Tbl.thisSP[0].acl), UIDLIST_TYPE},     // ACL
        {0x08,8,UID_TYPE}                //GetACLACL
    },
    sizeof(G2.b.mLckAxsCtrl_Tbl.pty)/sizeof(sColPrty),                   // colCnt
    #if _TCG_==TCG_PYRITE
        (sizeof(G2.b.mLckAxsCtrl_Tbl.thisSP) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.table) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.spInfo) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.spTemplate) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.method) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.ace) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.authority) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.cpin) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.lckingInfo) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.lcking) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.mbrCtrl) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.mbr) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.datastore))   \
            / sizeof(sAxsCtrl_TblObj),   // rowCnt
    #else
        (sizeof(G2.b.mLckAxsCtrl_Tbl.thisSP) +     \
        sizeof(G2.b.mLckAxsCtrl_Tbl.table) +      \
        sizeof(G2.b.mLckAxsCtrl_Tbl.spInfo) +     \
        sizeof(G2.b.mLckAxsCtrl_Tbl.spTemplate) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.method) +     \
        sizeof(G2.b.mLckAxsCtrl_Tbl.ace) +        \
        sizeof(G2.b.mLckAxsCtrl_Tbl.authority) +  \
        sizeof(G2.b.mLckAxsCtrl_Tbl.cpin) +       \
        sizeof(G2.b.mLckAxsCtrl_Tbl.secretPrtct) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.lckingInfo) + \
        sizeof(G2.b.mLckAxsCtrl_Tbl.lcking) +     \
        sizeof(G2.b.mLckAxsCtrl_Tbl.mbrCtrl) +    \
        sizeof(G2.b.mLckAxsCtrl_Tbl.mbr) +        \
        sizeof(G2.b.mLckAxsCtrl_Tbl.kaes) +       \
        sizeof(G2.b.mLckAxsCtrl_Tbl.datastore))   \
        / sizeof(sAxsCtrl_TblObj),       // rowCnt
    #endif
        sizeof(sAxsCtrl_TblObj),         // objSize
        0x0e
},

#if _TCG_!=TCG_PYRITE
//__align(4) const sSecretProtect_Tbl cLckSecretProtect_Tbl =
{
    {   // hdr
        sizeof(sSecretProtect_Tbl),
        sizeof(G2.b.mLckSecretProtect_Tbl.pty) / sizeof(sColPrty),                     // colCnt
        0x03,                                                                          // maxCol
        sizeof(G2.b.mLckSecretProtect_Tbl.val) / sizeof(sSecretProtect_TblObj),        // RowCnt
        sizeof(sSecretProtect_Tbl),
    },
    {   // ColPty
        {0x00,8,UID_TYPE},                                                              // UID
        {0x01,8,UID_TYPE},                                                              // table
        {0x02,sizeof(G2.b.mLckSecretProtect_Tbl.val[0].colNumber),VALUE_TYPE},          // colNumber
        {0x03,sizeof(G2.b.mLckSecretProtect_Tbl.val[0].protectMechanism),LIST_TYPE},    // protectMechanisms
    },
    {
        {UID_SECRETPROTECT_256, UID_K_AES_256, 0x03, {0x01,0x01,0x00}}      // ProtectMechanisms=1 for eDrive
    }
},
#endif

//__align(4) const sLockingInfo_Tbl cLckLockingInfo_Tbl =
{
    { // hdr
        sizeof(sLockingInfo_Tbl),
        sizeof(G2.b.mLckLockingInfo_Tbl.pty) / sizeof(sColPrty),                       // colCnt
        0x60001,                                                                       // maxCol
        sizeof(G2.b.mLckLockingInfo_Tbl.val) / sizeof(sLockingInfo_TblObj),            // rowCnt
        sizeof(sLockingInfo_TblObj),
    },
    {   // ColPty
        {0x00, 8,                                                               UID_TYPE},     // UID
        {0x01, sizeof(G2.b.mLckLockingInfo_Tbl.val[0].name),                    STRING_TYPE},  // name
        {0x02, sizeof(G2.b.mLckLockingInfo_Tbl.val[0].version),                 VALUE_TYPE},   // version
        {0x03, sizeof(G2.b.mLckLockingInfo_Tbl.val[0].encryptSupport),          VALUE_TYPE},   // encryptSupport
        {0x04, sizeof(G2.b.mLckLockingInfo_Tbl.val[0].maxRanges),               VALUE_TYPE},   // maxRange
        {0x07, sizeof(G2.b.mLckLockingInfo_Tbl.val[0].alignentReuired),         VALUE_TYPE},   // AlignmentRequired
        {0x08, sizeof(G2.b.mLckLockingInfo_Tbl.val[0].logicalBlockSize),        VALUE_TYPE},   // LogicalBlcokSize
        {0x09, sizeof(G2.b.mLckLockingInfo_Tbl.val[0].alignmentGranularity),    VALUE_TYPE},   // AlignmentGranularity
        {0x0A, sizeof(G2.b.mLckLockingInfo_Tbl.val[0].lowestAlignedLBA),        VALUE_TYPE},   // LowestAlignedLBA
        {0x60000, sizeof(G2.b.mLckLockingInfo_Tbl.val[0].singleUserModeRange),     UID2_TYPE},    // 0x60 -> 0x600000
        {0x60001, sizeof(G2.b.mLckLockingInfo_Tbl.val[0].rangeStartLengthPolicy),  VALUE_TYPE}    // RangeStartLengthPolicy
    },
    {
    #if _TCG_ != TCG_PYRITE
        {UID_LOCKINGINFO, "", 0x01, 0x01, LOCKING_RANGE_CNT, TRUE, HAU_SIZE, TCG_ALIGNMENTGRANULARITY, 0, {0,0,0,0,0,0,0,0,0}, 1}  // 512B, 8KB/page
    #else
        {UID_LOCKINGINFO, "", 0x01, 0x00, LOCKING_RANGE_CNT, TRUE, HAU_SIZE, TCG_ALIGNMENTGRANULARITY, 0, {0}, 1 }
    #endif
  }
},


    TCG_END_TAG


} };  // G2 init end

__ALIGNED(16) tG3 G3 ={ {
{TCG_TBL_ID, TCG_G3_TAG + TCG_TBL_VER},

//__align(4) const sLckACE_Tbl cLckACE_Tbl =
{
    {   // hdr
        sizeof(sLckACE_Tbl),
        sizeof(G3.b.mLckACE_Tbl.pty) / sizeof(sColPrty),                    // colCnt
        0x04,                                                               // maxCol
        sizeof(G3.b.mLckACE_Tbl.val) / sizeof(sLckACE_TblObj),              // rowCnt
        sizeof(sLckACE_TblObj),
    },
    { // ColPty
        {0x00,8,UID_TYPE},                                                  // UID
        {0x03,sizeof(G3.b.mLckACE_Tbl.val[0].booleanExpr),UIDLIST_TYPE},    // BooleanExpr
        {0x04,sizeof(G3.b.mLckACE_Tbl.val[0].col),LIST_TYPE}                // Columns
    },
    {
        {UID_ACE_ANYBODY,               {UID_AUTHORITY_ANYBODY,0,0,0,0,0,0,0,0,0,0,0,0,0},  {0,0,0,0,0,0,0,0,0,0,0,0}}, //ACE_Anybody, col(All)
        {UID_ACE_ADMIN,                 {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {0,0,0,0,0,0,0,0,0,0,0,0}}, //ACE_Admin, col(All)
    #if _TCG_ != TCG_PYRITE
        {UID_ACE_ANYBODY_GET_COMMONNAME,{UID_AUTHORITY_ANYBODY, 0,0,0,0,0,0,0,0,0,0,0,0,0}, {2,0,2,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_ADMINS_SET_COMMONNAME, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {1,2,0,0,0,0,0,0,0,0,0,0}}, //CommonName
    #endif
        {UID_ACE_ACE_GET_ALL,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_ACE_SET_BOOLEANEXPRESSION,{UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0},{1,3,0,0,0,0,0,0,0,0,0,0}}, //BooleanExpr
        {UID_ACE_AUTHORITY_GET_ALL,     {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_AUTHORITY_SET_ENABLED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {1,5,0,0,0,0,0,0,0,0,0,0}}, //Enabled

        {UID_ACE_C_PIN_ADMINS_GET_ALL_NOPIN,{UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0},{5,0,4,5,6,7,0,0,0,0,0,0}},    // ACE_CPIN_SID_Get..., col(UID, CharSet, TryLimit, Tries, Persistence)
        {UID_ACE_C_PIN_ADMINS_SET_PIN,  {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {1,3,0,0,0,0,0,0,0,0,0,0}},     // ACE_CPIN_SID_Set..., col(PIN)
        {UID_ACE_C_PIN_USER1_SET_PIN,   {UID_AUTHORITY_ADMINS,UID_AUTHORITY_USER1,0,0,0,0,0,0,0,0,0,0,0,0},  {1,3,0,0,0,0,0,0,0,0,0,0}},   //Boolean>1
        {UID_ACE_C_PIN_USER2_SET_PIN,   {UID_AUTHORITY_ADMINS,UID_AUTHORITY_USER2,0,0,0,0,0,0,0,0,0,0,0,0},  {1,3,0,0,0,0,0,0,0,0,0,0}},   //Boolean>1
    #if _TCG_ != TCG_PYRITE
        {UID_ACE_C_PIN_USER3_SET_PIN,   {UID_AUTHORITY_ADMINS,UID_AUTHORITY_USER3,0,0,0,0,0,0,0,0,0,0,0,0},  {1,3,0,0,0,0,0,0,0,0,0,0}},   //Boolean>1
        {UID_ACE_C_PIN_USER4_SET_PIN,   {UID_AUTHORITY_ADMINS,UID_AUTHORITY_USER4,0,0,0,0,0,0,0,0,0,0,0,0},  {1,3,0,0,0,0,0,0,0,0,0,0}},   //Boolean>1
        {UID_ACE_C_PIN_USER5_SET_PIN,   {UID_AUTHORITY_ADMINS,UID_AUTHORITY_USER5,0,0,0,0,0,0,0,0,0,0,0,0},  {1,3,0,0,0,0,0,0,0,0,0,0}},   //Boolean>1
        {UID_ACE_C_PIN_USER6_SET_PIN,   {UID_AUTHORITY_ADMINS,UID_AUTHORITY_USER6,0,0,0,0,0,0,0,0,0,0,0,0},  {1,3,0,0,0,0,0,0,0,0,0,0}},   //Boolean>1
        {UID_ACE_C_PIN_USER7_SET_PIN,   {UID_AUTHORITY_ADMINS,UID_AUTHORITY_USER7,0,0,0,0,0,0,0,0,0,0,0,0},  {1,3,0,0,0,0,0,0,0,0,0,0}},   //Boolean>1
        {UID_ACE_C_PIN_USER8_SET_PIN,   {UID_AUTHORITY_ADMINS,UID_AUTHORITY_USER8,0,0,0,0,0,0,0,0,0,0,0,0},  {1,3,0,0,0,0,0,0,0,0,0,0}},   //Boolean>1
        {UID_ACE_C_PIN_USER9_SET_PIN,   {UID_AUTHORITY_ADMINS,UID_AUTHORITY_USER9,0,0,0,0,0,0,0,0,0,0,0,0},  {1,3,0,0,0,0,0,0,0,0,0,0}},   //Boolean>1

        {UID_ACE_K_AES_256_GLOBALRANGE_GENKEY, {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_K_AES_256_RANGE1_GENKEY, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_K_AES_256_RANGE2_GENKEY, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_K_AES_256_RANGE3_GENKEY, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_K_AES_256_RANGE4_GENKEY, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_K_AES_256_RANGE5_GENKEY, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_K_AES_256_RANGE6_GENKEY, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_K_AES_256_RANGE7_GENKEY, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_K_AES_256_RANGE8_GENKEY, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_K_AES_MODE,              {UID_AUTHORITY_ANYBODY,0,0,0,0,0,0,0,0,0,0,0,0,0},  {1,4,0,0,0,0,0,0,0,0,0,0}},
    #endif

    #if _TCG_ != TCG_PYRITE
        {UID_ACE_LOCKING_GRANGE_GET_RANGESTARTTOACTIVEKEY, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0}, {8,3,4,5,6,7,8,9,10,0,0,0}},
        {UID_ACE_LOCKING_RANGE1_GET_RANGESTARTTOACTIVEKEY, {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0}, {8,3,4,5,6,7,8,9,10,0,0,0}},
        {UID_ACE_LOCKING_RANGE2_GET_RANGESTARTTOACTIVEKEY, {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0}, {8,3,4,5,6,7,8,9,10,0,0,0}},
        {UID_ACE_LOCKING_RANGE3_GET_RANGESTARTTOACTIVEKEY, {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0}, {8,3,4,5,6,7,8,9,10,0,0,0}},
        {UID_ACE_LOCKING_RANGE4_GET_RANGESTARTTOACTIVEKEY, {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0}, {8,3,4,5,6,7,8,9,10,0,0,0}},
        {UID_ACE_LOCKING_RANGE5_GET_RANGESTARTTOACTIVEKEY, {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0}, {8,3,4,5,6,7,8,9,10,0,0,0}},
        {UID_ACE_LOCKING_RANGE6_GET_RANGESTARTTOACTIVEKEY, {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0}, {8,3,4,5,6,7,8,9,10,0,0,0}},
        {UID_ACE_LOCKING_RANGE7_GET_RANGESTARTTOACTIVEKEY, {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0}, {8,3,4,5,6,7,8,9,10,0,0,0}},
        {UID_ACE_LOCKING_RANGE8_GET_RANGESTARTTOACTIVEKEY, {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0}, {8,3,4,5,6,7,8,9,10,0,0,0}},
        {UID_ACE_LOCKING_GRANGE_SET_RDLOCKED, {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0}, {1,7,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE1_SET_RDLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,7,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE2_SET_RDLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,7,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE3_SET_RDLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,7,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE4_SET_RDLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,7,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE5_SET_RDLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,7,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE6_SET_RDLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,7,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE7_SET_RDLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,7,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE8_SET_RDLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,7,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_GRANGE_SET_WRLOCKED, {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0},{1,8,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE1_SET_WRLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,8,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE2_SET_WRLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,8,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE3_SET_WRLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,8,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE4_SET_WRLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,8,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE5_SET_WRLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,8,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE6_SET_WRLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,8,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE7_SET_WRLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,8,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE8_SET_WRLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},    {1,8,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_GLBLRNG_ADMINS_SET,        {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0}, {5,5,6,7,8,9,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_ADMINS_RANGESTARTTOLOCKED, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{7,3,4,5,6,7,8,9,0,0,0,0}},
    #else
        {UID_ACE_LOCKING_GRANGE_GET_RANGESTARTTOACTIVEKEY, {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0}, {8,3,4,5,6,7,8,9,10,0,0,0}},
        {UID_ACE_LOCKING_GRANGE_SET_RDLOCKED,         {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0}, {1,7,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_GRANGE_SET_WRLOCKED,         {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0},{1,8,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_GLBLRNG_ADMINS_SET,          {UID_AUTHORITY_ADMINS,0,0,0,0,0,0,0,0,0,0,0,0,0}, {5,5,6,7,8,9,0,0,0,0,0,0}},
    #endif
        {UID_ACE_MBRCONTROL_ADMINS_SET,               {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{3,1,2,3,0,0,0,0,0,0,0,0}},
        {UID_ACE_MBRCONTROL_SET_DONE,                 {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{2,2,3,0,0,0,0,0,0,0,0,0}},

        {UID_ACE_DATASTORE_GET_ALL,                   {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE_SET_ALL,                   {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}}
    #if _TCG_ != TCG_PYRITE
       ,{UID_ACE_DATASTORE2_GET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE2_SET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE3_GET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE3_SET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE4_GET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE4_SET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE5_GET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE5_SET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE6_GET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE6_SET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE7_GET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE7_SET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE8_GET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE8_SET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE9_GET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_DATASTORE9_SET_ALL|UID_FF,           {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}}
       ,{UID_ACE_SP_REACTIVATE_ADMIN,                 {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_GRANGE_SET_READTOLOR|UID_FF, {UID_AUTHORITY_USER1,0,0,0,0,0,0,0,0,0,0,0,0,0},{5,5,6,7,8,9,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE1_SET_READTOLOR|UID_FF, {UID_AUTHORITY_USER2,0,0,0,0,0,0,0,0,0,0,0,0,0},{5,5,6,7,8,9,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE2_SET_READTOLOR|UID_FF, {UID_AUTHORITY_USER3,0,0,0,0,0,0,0,0,0,0,0,0,0},{5,5,6,7,8,9,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE3_SET_READTOLOR|UID_FF, {UID_AUTHORITY_USER4,0,0,0,0,0,0,0,0,0,0,0,0,0},{5,5,6,7,8,9,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE4_SET_READTOLOR|UID_FF, {UID_AUTHORITY_USER5,0,0,0,0,0,0,0,0,0,0,0,0,0},{5,5,6,7,8,9,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE5_SET_READTOLOR|UID_FF, {UID_AUTHORITY_USER6,0,0,0,0,0,0,0,0,0,0,0,0,0},{5,5,6,7,8,9,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE6_SET_READTOLOR|UID_FF, {UID_AUTHORITY_USER7,0,0,0,0,0,0,0,0,0,0,0,0,0},{5,5,6,7,8,9,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE7_SET_READTOLOR|UID_FF, {UID_AUTHORITY_USER8,0,0,0,0,0,0,0,0,0,0,0,0,0},{5,5,6,7,8,9,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE8_SET_READTOLOR|UID_FF, {UID_AUTHORITY_USER9,0,0,0,0,0,0,0,0,0,0,0,0,0},{5,5,6,7,8,9,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE1_SET_RANGE|UID_FF,     {UID_AUTHORITY_USER2,0,0,0,0,0,0,0,0,0,0,0,0,0},{2,3,4,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE2_SET_RANGE|UID_FF,     {UID_AUTHORITY_USER3,0,0,0,0,0,0,0,0,0,0,0,0,0},{2,3,4,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE3_SET_RANGE|UID_FF,     {UID_AUTHORITY_USER4,0,0,0,0,0,0,0,0,0,0,0,0,0},{2,3,4,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE4_SET_RANGE|UID_FF,     {UID_AUTHORITY_USER5,0,0,0,0,0,0,0,0,0,0,0,0,0},{2,3,4,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE5_SET_RANGE|UID_FF,     {UID_AUTHORITY_USER6,0,0,0,0,0,0,0,0,0,0,0,0,0},{2,3,4,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE6_SET_RANGE|UID_FF,     {UID_AUTHORITY_USER7,0,0,0,0,0,0,0,0,0,0,0,0,0},{2,3,4,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE7_SET_RANGE|UID_FF,     {UID_AUTHORITY_USER8,0,0,0,0,0,0,0,0,0,0,0,0,0},{2,3,4,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE8_SET_RANGE|UID_FF,     {UID_AUTHORITY_USER9,0,0,0,0,0,0,0,0,0,0,0,0,0},{2,3,4,0,0,0,0,0,0,0,0,0}},

        {UID_ACE_CPIN_ANYBODY_GET_NOPIN|UID_FF,     {UID_AUTHORITY_ANYBODY, 0,0,0,0,0,0,0,0,0,0,0,0,0}, {5,0,4,5,6,7,0,0,0,0,0,0}},
        {UID_ACE_SP_REACTIVATE_ADMIN,               {UID_AUTHORITY_ANYBODY, 0,0,0,0,0,0,0,0,0,0,0,0,0}, { 0,0,0,0,0,0,0,0,0,0,0,0}},

        {UID_ACE_LOCKING_GRANGE_ERASE|UID_FF,       {UID_AUTHORITY_ADMINS, UID_AUTHORITY_USER1,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE1_ERASE|UID_FF,       {UID_AUTHORITY_ADMINS, UID_AUTHORITY_USER2,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE2_ERASE|UID_FF,       {UID_AUTHORITY_ADMINS, UID_AUTHORITY_USER3,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE3_ERASE|UID_FF,       {UID_AUTHORITY_ADMINS, UID_AUTHORITY_USER4,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE4_ERASE|UID_FF,       {UID_AUTHORITY_ADMINS, UID_AUTHORITY_USER5,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE5_ERASE|UID_FF,       {UID_AUTHORITY_ADMINS, UID_AUTHORITY_USER6,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE6_ERASE|UID_FF,       {UID_AUTHORITY_ADMINS, UID_AUTHORITY_USER7,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE7_ERASE|UID_FF,       {UID_AUTHORITY_ADMINS, UID_AUTHORITY_USER8,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},
        {UID_ACE_LOCKING_RANGE8_ERASE|UID_FF,       {UID_AUTHORITY_ADMINS, UID_AUTHORITY_USER9,0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}},

        {UID_ACE_USER1_SET_COMMONNAME,  {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {1,2,0,0,0,0,0,0,0,0,0,0}}, //CommonName
        {UID_ACE_USER2_SET_COMMONNAME,  {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {1,2,0,0,0,0,0,0,0,0,0,0}}, //CommonName
        {UID_ACE_USER3_SET_COMMONNAME,  {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {1,2,0,0,0,0,0,0,0,0,0,0}}, //CommonName
        {UID_ACE_USER4_SET_COMMONNAME,  {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {1,2,0,0,0,0,0,0,0,0,0,0}}, //CommonName
        {UID_ACE_USER5_SET_COMMONNAME,  {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {1,2,0,0,0,0,0,0,0,0,0,0}}, //CommonName
        {UID_ACE_USER6_SET_COMMONNAME,  {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {1,2,0,0,0,0,0,0,0,0,0,0}}, //CommonName
        {UID_ACE_USER7_SET_COMMONNAME,  {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {1,2,0,0,0,0,0,0,0,0,0,0}}, //CommonName
        {UID_ACE_USER8_SET_COMMONNAME,  {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {1,2,0,0,0,0,0,0,0,0,0,0}}, //CommonName
        {UID_ACE_USER9_SET_COMMONNAME,  {UID_AUTHORITY_ADMINS, 0,0,0,0,0,0,0,0,0,0,0,0,0},  {1,2,0,0,0,0,0,0,0,0,0,0}}, //CommonName
    #endif
    }
},

//__align(4) const sLckAuthority_Tbl cLckAuthority_Tbl =
{
    { // hdr
        sizeof(sLckAuthority_Tbl),
        sizeof(G3.b.mLckAuthority_Tbl.pty) / sizeof(sColPrty),              // colCnt
        0x12,                                                               // maxCol
        sizeof(G3.b.mLckAuthority_Tbl.val) / sizeof(sAuthority_TblObj),     // RowCnt
        sizeof(sAuthority_TblObj),
    },
    { //ColPty
        {0x00,8,UID_TYPE},                                                          // UID
        {0x01,sizeof(G3.b.mLckAuthority_Tbl.val[0].name),STRING_TYPE},
        {0x02,sizeof(G3.b.mLckAuthority_Tbl.val[0].commonName),STRING_TYPE},
        {0x03,sizeof(G3.b.mLckAuthority_Tbl.val[0].isClass),VALUE_TYPE},            // IsClass (bool)
        {0x04,8,UID_TYPE},                                                          // Class
        {0x05,sizeof(G3.b.mLckAuthority_Tbl.val[0].enabled),VALUE_TYPE},            // Enabled (bool)
        {0x06,sizeof(secure_message),VALUE_TYPE},                                   // Secure
        {0x07,sizeof(hash_protocol),VALUE_TYPE},                                    // HashAndSign
        {0x08,sizeof(G3.b.mLckAuthority_Tbl.val[0].presentCertificate),VALUE_TYPE}, // PresentCertificate (bool)
        {0x09,sizeof(auth_method),VALUE_TYPE},                                      // Operation
        {0x0A,8,UID_TYPE},      //Credential (UID)
        {0x0B,8,UID_TYPE},      //ResponseSign
        {0x0C,8,UID_TYPE}       //ResponseExch
    },
    {
        {UID_AUTHORITY_ANYBODY,"Anybody",   "", FALSE,UID_NULL,            TRUE, SECURE_None, HASH_None, FALSE, AUTH_None,     UID_NULL,        UID_NULL, UID_NULL},
        {UID_AUTHORITY_ADMINS, "Admins",    "", TRUE, UID_NULL,            TRUE, SECURE_None, HASH_None, FALSE, AUTH_None,     UID_NULL,        UID_NULL, UID_NULL},
        {UID_AUTHORITY_ADMIN1, "Admin1",    "", FALSE,UID_AUTHORITY_ADMINS,TRUE, SECURE_None, HASH_None, FALSE, AUTH_Password, UID_CPIN_ADMIN1, UID_NULL, UID_NULL},
    #if _TCG_ != TCG_PYRITE
        {UID_AUTHORITY_ADMIN2, "Admin2",    "", FALSE,UID_AUTHORITY_ADMINS,FALSE,SECURE_None, HASH_None, FALSE, AUTH_Password, UID_CPIN_ADMIN2, UID_NULL, UID_NULL},
        {UID_AUTHORITY_ADMIN3, "Admin3",    "", FALSE,UID_AUTHORITY_ADMINS,FALSE,SECURE_None, HASH_None, FALSE, AUTH_Password, UID_CPIN_ADMIN3, UID_NULL, UID_NULL},
        {UID_AUTHORITY_ADMIN4, "Admin4",    "", FALSE,UID_AUTHORITY_ADMINS,FALSE,SECURE_None, HASH_None, FALSE, AUTH_Password, UID_CPIN_ADMIN4, UID_NULL, UID_NULL},
    #endif
        {UID_AUTHORITY_USERS,  "Users ",    "", TRUE, UID_NULL,            TRUE, SECURE_None, HASH_None, FALSE, AUTH_None,     UID_NULL,        UID_NULL, UID_NULL},
        {UID_AUTHORITY_USER1,  "User1",     "", FALSE,UID_AUTHORITY_USERS, FALSE,SECURE_None, HASH_None, FALSE, AUTH_Password, UID_CPIN_USER1,  UID_NULL, UID_NULL},
        {UID_AUTHORITY_USER2,  "User2",     "", FALSE,UID_AUTHORITY_USERS, FALSE,SECURE_None, HASH_None, FALSE, AUTH_Password, UID_CPIN_USER2,  UID_NULL, UID_NULL},
    #if _TCG_ != TCG_PYRITE
        {UID_AUTHORITY_USER3,  "User3",     "", FALSE,UID_AUTHORITY_USERS, FALSE,SECURE_None, HASH_None, FALSE, AUTH_Password, UID_CPIN_USER3,  UID_NULL, UID_NULL},
        {UID_AUTHORITY_USER4,  "User4",     "", FALSE,UID_AUTHORITY_USERS, FALSE,SECURE_None, HASH_None, FALSE, AUTH_Password, UID_CPIN_USER4,  UID_NULL, UID_NULL},
        {UID_AUTHORITY_USER5,  "User5",     "", FALSE,UID_AUTHORITY_USERS, FALSE,SECURE_None, HASH_None, FALSE, AUTH_Password, UID_CPIN_USER5,  UID_NULL, UID_NULL},
        {UID_AUTHORITY_USER6,  "User6",     "", FALSE,UID_AUTHORITY_USERS, FALSE,SECURE_None, HASH_None, FALSE, AUTH_Password, UID_CPIN_USER6,  UID_NULL, UID_NULL},
        {UID_AUTHORITY_USER7,  "User7",     "", FALSE,UID_AUTHORITY_USERS, FALSE,SECURE_None, HASH_None, FALSE, AUTH_Password, UID_CPIN_USER7,  UID_NULL, UID_NULL},
        {UID_AUTHORITY_USER8,  "User8",     "", FALSE,UID_AUTHORITY_USERS, FALSE,SECURE_None, HASH_None, FALSE, AUTH_Password, UID_CPIN_USER8,  UID_NULL, UID_NULL},
        {UID_AUTHORITY_USER9,  "User9",     "", FALSE,UID_AUTHORITY_USERS, FALSE,SECURE_None, HASH_None, FALSE, AUTH_Password, UID_CPIN_USER9,  UID_NULL, UID_NULL}
    #endif
    }
},

//__align(4) const sLckCPin_Tbl cLckCPin_Tbl =
{
    {   // hdr
        sizeof(sLckAuthority_Tbl),
        sizeof(G3.b.mLckCPin_Tbl.pty) / sizeof(sColPrty),       // colCnt
        0x07,                                                   // maxCol
        sizeof(G3.b.mLckCPin_Tbl.val) / sizeof(sCPin_TblObj),   // rowCnt
        sizeof(sCPin_TblObj),
    },
    {   // ColPty
        {0x00, sizeof(G3.b.mLckCPin_Tbl.val[0].uid),         UID_TYPE},   // UID
        {0x01, sizeof(G3.b.mLckCPin_Tbl.val[0].name),        STRING_TYPE},
      //{0x03, sizeof(U8*),VALUE_TYPE},                                  // PIN, check later ...
        {0x03, sizeof(G3.b.mLckCPin_Tbl.val[0].cPin),        VBYTE_TYPE}, // PIN
        {0x04, sizeof(G3.b.mLckCPin_Tbl.val[0].charSet),     UID_TYPE},   // CharSet
        {0x05, sizeof(G3.b.mLckCPin_Tbl.val[0].tryLimit),    VALUE_TYPE}, // TryLimit
        {0x06, sizeof(G3.b.mLckCPin_Tbl.val[0].tries),       VALUE_TYPE}, // Tries
        {0x07, sizeof(G3.b.mLckCPin_Tbl.val[0].persistence), VALUE_TYPE}  // Persistence (bool)
    },
    { // val
        {   UID_CPIN_ADMIN1, "C_PIN_Admin1", // uid, name
            //{15,'<','M','S','I','D','_','p','a','s','s','w','o','r','d','>', \
            //0,   0,   0,   0,    0,   0,   0,   0,    0,   0,   0,   0},
            { 0, { 0 }, { 0 } }, // sCPin : cPinTag, cPin_val, salt
             UID_NULL, 5, 0, FALSE }, // pwdTag, charSet, tryLimit, tries, persistence

    #if _TCG_ != TCG_PYRITE
        {   UID_CPIN_ADMIN2, "C_PIN_Admin2",
            { 0, { 0 }, { 0 } },
              UID_NULL, 5, 0, FALSE },

        {   UID_CPIN_ADMIN3, "C_PIN_Admin3",
            { 0, { 0 }, { 0 } },
              UID_NULL, 5, 0, FALSE },

        {   UID_CPIN_ADMIN4, "C_PIN_Admin4",
            { 0, { 0 }, { 0 } },
              UID_NULL, 5, 0, FALSE },
    #endif

        {   UID_CPIN_USER1, "C_PIN_User1",
            { 0, { 0 }, { 0 } },
              UID_NULL, 5, 0, FALSE },

        {   UID_CPIN_USER2, "C_PIN_User2",
            { 0, { 0 }, { 0 } },
              UID_NULL, 5, 0, FALSE },

    #if _TCG_ != TCG_PYRITE
        {   UID_CPIN_USER3, "C_PIN_User3",
            { 0, { 0 }, { 0 } },
              UID_NULL, 5, 0, FALSE },

        {   UID_CPIN_USER4, "C_PIN_User4",
            { 0, { 0 }, { 0 } },
              UID_NULL, 5, 0, FALSE },

        {   UID_CPIN_USER5, "C_PIN_User5",
            { 0, { 0 }, { 0 } },
              UID_NULL, 5, 0, FALSE },

        {   UID_CPIN_USER6, "C_PIN_User6",
            { 0, { 0 }, { 0 } },
              UID_NULL, 5, 0, FALSE },

        {   UID_CPIN_USER7, "C_PIN_User7",
            { 0, { 0 }, { 0 } },
              UID_NULL, 5, 0, FALSE },

        {   UID_CPIN_USER8, "C_PIN_User8",
            { 0, { 0 }, { 0 } },
              UID_NULL, 5, 0, FALSE },

        {   UID_CPIN_USER9, "C_PIN_User9",
            { 0, { 0 }, { 0 } },
              UID_NULL, 5, 0, FALSE },
    #endif
    }
},

//__align(4) const sLocking_Tbl cLckLocking_Tbl =
{
    {   // hdr
        sizeof(sLocking_Tbl),
        sizeof(G3.b.mLckLocking_Tbl.pty) / sizeof(sColPrty),          // colCnt
        0x13,                                                         // maxCol
        sizeof(G3.b.mLckLocking_Tbl.val) / sizeof(sLocking_TblObj),   // rowCnt
        sizeof(sLocking_TblObj),
    },
    { // ColPty
        {0x00,8,UID_TYPE},                                                  // UID
        {0x01,sizeof(G3.b.mLckLocking_Tbl.val[0].name),STRING_TYPE},        // name
        {0x02,sizeof(G3.b.mLckLocking_Tbl.val[0].commonName),STRING_TYPE},
        {0x03,sizeof(G3.b.mLckLocking_Tbl.val[0].rangeStart),VALUE_TYPE},   // rangeStart
        {0x04,sizeof(G3.b.mLckLocking_Tbl.val[0].rangeLength),VALUE_TYPE},
        {0x05,1,VALUE_TYPE},                                                // readLockEnabled
        {0x06,1,VALUE_TYPE},                                                // writeLockEnabled
        {0x07,1,VALUE_TYPE},                                                // readLocked
        {0x08,1,VALUE_TYPE},                                                // writeLocked
        {0x09,sizeof(G3.b.mLckLocking_Tbl.val[0].lockOnReset),LIST_TYPE},   // LockOnReset
        {0x0A,8,UID_TYPE}                                                   // ActiveKey
    },
    {
    #if _TCG_ != TCG_PYRITE
        {UID_LOCKING_GRANGE,      "Locking_GlobalRange", "", 0x00,0x00, 0,0,0,0, {1,PowerCycle,0,0},UID_K_AES_256_GRANGE_KEY},
        {UID_LOCKING_RANGE1,      "Locking_Range1",      "", 0x00,0x00, 0,0,0,0, {1,PowerCycle,0,0},UID_K_AES_256_RANGE1_KEY},
        {UID_LOCKING_RANGE2,      "Locking_Range2",      "", 0x00,0x00, 0,0,0,0, {1,PowerCycle,0,0},UID_K_AES_256_RANGE2_KEY},
        {UID_LOCKING_RANGE3,      "Locking_Range3",      "", 0x00,0x00, 0,0,0,0, {1,PowerCycle,0,0},UID_K_AES_256_RANGE3_KEY},
        {UID_LOCKING_RANGE4,      "Locking_Range4",      "", 0x00,0x00, 0,0,0,0, {1,PowerCycle,0,0},UID_K_AES_256_RANGE4_KEY},
        {UID_LOCKING_RANGE5,      "Locking_Range5",      "", 0x00,0x00, 0,0,0,0, {1,PowerCycle,0,0},UID_K_AES_256_RANGE5_KEY},
        {UID_LOCKING_RANGE6,      "Locking_Range6",      "", 0x00,0x00, 0,0,0,0, {1,PowerCycle,0,0},UID_K_AES_256_RANGE6_KEY},
        {UID_LOCKING_RANGE7,      "Locking_Range7",      "", 0x00,0x00, 0,0,0,0, {1,PowerCycle,0,0},UID_K_AES_256_RANGE7_KEY},
        {UID_LOCKING_RANGE8,      "Locking_Range8",      "", 0x00,0x00, 0,0,0,0, {1,PowerCycle,0,0},UID_K_AES_256_RANGE8_KEY}
    #else
        {UID_LOCKING_GRANGE,      "Locking_GlobalRange", "", 0x00,0x00, 0,0,0,0, {1,PowerCycle,0,0},UID_NULL},
    #endif
    }
},

//__align(4) const sMbrCtrl_Tbl cLckMbrCtrl_Tbl=
{
    {   // hdr
        sizeof(sMbrCtrl_Tbl),
        sizeof(G3.b.mLckMbrCtrl_Tbl.pty) / sizeof(sColPrty),                  // colCnt
        0x03,                                                                 // maxCol
        sizeof(G3.b.mLckMbrCtrl_Tbl.val) / sizeof(sMbrCtrl_TblObj),           // rowCnt
        sizeof(sMbrCtrl_TblObj),
    },
    {   //ColPty
        {0x00, 8, UID_TYPE},                                                 // UID
        {0x01,sizeof(G3.b.mLckMbrCtrl_Tbl.val[0].enable), VALUE_TYPE},       // Enable
        {0x02,sizeof(G3.b.mLckMbrCtrl_Tbl.val[0].done), VALUE_TYPE},         // Done
        {0x03,sizeof(G3.b.mLckMbrCtrl_Tbl.val[0].doneOnReset), LIST_TYPE}    // DoneOnReset
    },
    {
        {UID_MBRCONTROL, 0, 0, {1, PowerCycle, 0, 0}}
    }
},

#if _TCG_ != TCG_PYRITE
//__align(4) const sKAES_Tbl cLckKAES_256_Tbl =
{
    {   // hdr
        sizeof(sKAES_Tbl),
        sizeof(G3.b.mLckKAES_256_Tbl.pty) / sizeof(sColPrty),           // colCnt
        0x04,                                                           // maxCol
        sizeof(G3.b.mLckKAES_256_Tbl.val) / sizeof(sKAES_TblObj),       // rowCnt
        sizeof(sKAES_TblObj),
    },
    {   // ColPty
        {0x00,8,UID_TYPE},                                              // UID
        //{ 0x03,sizeof(G3.b.mLckKAES_256_Tbl.val[0].key),FBYTE_TYPE },
        {0x04,sizeof(G3.b.mLckKAES_256_Tbl.val[0].mode),VALUE_TYPE}     // mode
    },
    {
        {UID_K_AES_256_GRANGE_KEY,  AES_XTS},
        {UID_K_AES_256_RANGE1_KEY,  AES_XTS},
        {UID_K_AES_256_RANGE2_KEY,  AES_XTS},
        {UID_K_AES_256_RANGE3_KEY,  AES_XTS},
        {UID_K_AES_256_RANGE4_KEY,  AES_XTS},
        {UID_K_AES_256_RANGE5_KEY,  AES_XTS},
        {UID_K_AES_256_RANGE6_KEY,  AES_XTS},
        {UID_K_AES_256_RANGE7_KEY,  AES_XTS},
        {UID_K_AES_256_RANGE8_KEY,  AES_XTS}
    },
},

// reserved
0,

//__align(4) const sWrappedKey mWrappedKey[LOCKING_RANGE_CNT+1]=
{
    //                     (U32)idx, (S32)state, (U32)icv[4], (U32)sDEK[LOCKING_RANGE_CNT+1]
    { (U32)UID_K_AES_256_GRANGE_KEY, 0xFFFFFFFF, { 0 },      {
                                                             { 0x11111111, 0x22222222, 0x33333333, 0x44444444, 0x55555555, 0x66666666, 0x77777777, 0x88888888 },   // (U32)AES_XTS[8]
                                                             { 0x12345678, 0x23456781, 0x34567812, 0x45678123, 0x56781234, 0x67812345, 0x78123456, 0x81234567 },   // (U32)XTS_Key[8]
                                                             { 0x87654321, 0x76543218, 0x65432187, 0x54321876                                                 }    // (U32)IV[4]
                                                             },
                                                             { 0 } // (U32)Salt[8]
    },
    //                     (U32)idx, (S32)state, (U32)icv[4], (U32)sDEK[LOCKING_RANGE_CNT+1], (U32)Salt[8]
    { (U32)UID_K_AES_256_RANGE1_KEY, 0xFFFFFFFF, { 0 },       { { 0 }, { 0 }, { 0 } },        { 0 } },
    { (U32)UID_K_AES_256_RANGE2_KEY, 0xFFFFFFFF, { 0 },       { { 0 }, { 0 }, { 0 } },        { 0 } },
    { (U32)UID_K_AES_256_RANGE3_KEY, 0xFFFFFFFF, { 0 },       { { 0 }, { 0 }, { 0 } },        { 0 } },
    { (U32)UID_K_AES_256_RANGE4_KEY, 0xFFFFFFFF, { 0 },       { { 0 }, { 0 }, { 0 } },        { 0 } },
    { (U32)UID_K_AES_256_RANGE5_KEY, 0xFFFFFFFF, { 0 },       { { 0 }, { 0 }, { 0 } },        { 0 } },
    { (U32)UID_K_AES_256_RANGE6_KEY, 0xFFFFFFFF, { 0 },       { { 0 }, { 0 }, { 0 } },        { 0 } },
    { (U32)UID_K_AES_256_RANGE7_KEY, 0xFFFFFFFF, { 0 },       { { 0 }, { 0 }, { 0 } },        { 0 } },
    { (U32)UID_K_AES_256_RANGE8_KEY, 0xFFFFFFFF, { 0 },       { { 0 }, { 0 }, { 0 } },        { 0 } }
},

//__align(4) const sWrappedOpalKey mOpalWrapKEK[TCG_AdminCnt + TCG_UserCnt + 1]=
{
    //                  (U32)idx, (S32)state, (U32)icv[4], (U32)WrappedOpalKEK[8], (U32)Salt[8]
    { (U32)UID_AUTHORITY_ANYBODY, 0xFFFFFFFF, { 0 },       { 0 },                  { 0 } },
    { (U32)UID_AUTHORITY_ADMIN1,  0xFFFFFFFF, { 0 },       { 0 },                  { 0 } },
    { (U32)UID_AUTHORITY_ADMIN2,  0xFFFFFFFF, { 0 },       { 0 },                  { 0 } },
    { (U32)UID_AUTHORITY_ADMIN3,  0xFFFFFFFF, { 0 },       { 0 },                  { 0 } },
    { (U32)UID_AUTHORITY_ADMIN4,  0xFFFFFFFF, { 0 },       { 0 },                  { 0 } },
    { (U32)UID_AUTHORITY_USER1,   0xFFFFFFFF, { 0 },       { 0 },                  { 0 } },
    { (U32)UID_AUTHORITY_USER2,   0xFFFFFFFF, { 0 },       { 0 },                  { 0 } },
    { (U32)UID_AUTHORITY_USER3,   0xFFFFFFFF, { 0 },       { 0 },                  { 0 } },
    { (U32)UID_AUTHORITY_USER4,   0xFFFFFFFF, { 0 },       { 0 },                  { 0 } },
    { (U32)UID_AUTHORITY_USER5,   0xFFFFFFFF, { 0 },       { 0 },                  { 0 } },
    { (U32)UID_AUTHORITY_USER6,   0xFFFFFFFF, { 0 },       { 0 },                  { 0 } },
    { (U32)UID_AUTHORITY_USER7,   0xFFFFFFFF, { 0 },       { 0 },                  { 0 } },
    { (U32)UID_AUTHORITY_USER8,   0xFFFFFFFF, { 0 },       { 0 },                  { 0 } },
    { (U32)UID_AUTHORITY_USER9,   0xFFFFFFFF, { 0 },       { 0 },                  { 0 } }
},

#endif

    TCG_END_TAG


} };    // G3 init end

/* End of File */
