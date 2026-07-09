// ============================================================================
//
//     Copyright (c) LITEON Corporation  -  All rights reserved
//
//  This computer program contains confidential and proprietary information,
//  and  may NOT  be reproduced or transmitted, in whole or in part,  in any
//  form,  or by any means electronic, mechanical, photo-optical, or  other-
//  wise, and  may NOT  be translated  into  another  language  without  the
//  express written permission from Marvell Corporation.
//
// ============================================================================
// =      C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L       =
// ============================================================================
//
//! @file
//! @brief Inter Processor Communication code
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#define SP_LOCKING_IDX          1   //UID_SP_Locking row index

#define CPIN_SID_IDX            0   //CPIN_SID row index
#define CPIN_MSID_IDX           1   //CPIN_MSID row index
#define CPIN_MSID_LEN          16   //CPIN_MSID row index
#if _TCG_ != TCG_PYRITE
    #define CPIN_PSID_IDX       3   //CPIN_PSID row index
#else
    #define CPIN_PSID_IDX       2
#endif
#define LCK_CPIN_ADMIN1_IDX     0   // Lck CPIN_Admin1_IDX
#define SI_LOCKING_RANGE_CNT    (8 + 1)   // total locking range = 9 (= 1 + 8, including global range)
#define TCG_OTF_RSV_SIZE        928 // 352
//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define PREFORMAT_STRING    "preformat"
#define ERASE_ALL_TAG       "erase all"
#define PREFORMAT_START_TAG "preformat start"
#define PREFORMAT_END_TAG   "preformat end  "
#define DEFECT_STRING       "DftTbl_03"
#define ERASED_CNT_STRING   "EraCntTbl_03"

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct
{
    sRawKey mRawKey[SI_LOCKING_RANGE_CNT];  // 0x039C // 36 * 9 = 324 bytes = 0x144 byte
    BOOL    InitStat;
    U8      SMBRDone;                       // 1 bytes
    U8      b1667Probed;                    // 1 bytes
    U8      RdLock[SI_LOCKING_RANGE_CNT];   // 8 + 1 ranges = 9 bytes
    U8      WrLock[SI_LOCKING_RANGE_CNT];   // 8 + 1 ranges = 9 bytes
} tcgOTFBackupInfo_t;                       // 344 bytes
COMPILE_ASSERT(sizeof(tcgOTFBackupInfo_t) < (TCG_OTF_RSV_SIZE), "TCG OTF OVER SPACE");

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
//  Private function prototype definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function prototype definitions:
//-----------------------------------------------------------------------------
