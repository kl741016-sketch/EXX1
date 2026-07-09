#pragma once

#ifdef __cplusplus
extern "C" {
#endif
//-----------------------------------------------------------------------------
//  include header files:
//-----------------------------------------------------------------------------
#include "SysInfoCommon.h"

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

//Purge BitMap
#define PURGE_SI_MISC          SI_AREA_MISC
#define PURGE_SI_PLSTCNT       SI_AREA_PLSTCNT
#define PURGE_SI_TCG           SI_AREA_TCG
#define PURGE_SI_MPINFO        SI_AREA_MPINFO
#define PURGE_SI_NVME          SI_AREA_NVME
#define PURGE_SI_LOGINFO       SI_AREA_LOGINFO
#define PURGE_SI_AGING         SI_AREA_AGING
#define PURGE_SI_GLIST         SI_AREA_GLIST
#define PURGE_SI_UNCT          SI_AREA_UNCT
#define PURGE_SI_NVEC          SI_AREA_NVEC
#define PURGE_SI_FTL           SI_AREA_FTL         // MON>PG A
#define PURGE_SI_ECNT          SI_AREA_ECNT
#define PURGE_SI_FDE           SI_AREA_FDE
#define PURGE_SI_PLIST1        SI_AREA_PLIST1
#define PURGE_SI_PLIST2        SI_AREA_PLIST2
#define PURGE_SI_PURUPLBMP        SI_AREA_PURUPLBMP
#define PURGE_SI_FTL_RMPBLK       SI_AREA_FTL_RMPBLK
#define PURGE_LOGINFO_ERROR    B_18
#define PURGE_LOGINFO_SMART    B_19

#define PURGE_SI_MISC_PCINFO   B_20               // MON>PG 14

#define PURGE_NOR_FW           B_24
#define PURGE_NOR_HWINFO       B_25
#define PURGE_NOR_QI_HEADER    B_26               // MON>PG 1A
#define PURGE_NOR_QI_BODY      B_27
#define PURGE_NOR_SYINBU       B_28
#define PURGE_NOR_TCG          B_29
#define PURGE_NOR_OVERRIDE     B_30
#define PURGE_NOR_JOURNAL      B_31

#define PURGE_HOST_UNCT        B_33              // MON>PG 21

#define PURGE_NAND_SYSTEM_W    B_34
#define PURGE_NAND_SYSTEM_WO   B_35

#define PURGE_USER_VALID       B_36
#define PURGE_USER_COMPLETE    B_37
#define PURGE_USER_SECURITY    B_38

#define PURGE_MASK_NOR         (PURGE_NOR_FW        | \
                                PURGE_NOR_HWINFO    | \
                                PURGE_NOR_QI_HEADER | \
                                PURGE_NOR_QI_BODY   | \
                                PURGE_NOR_SYINBU    | \
                                PURGE_NOR_TCG       | \
                                PURGE_NOR_OVERRIDE  | \
                                PURGE_NOR_JOURNAL)

#define PURGE_MASK_NAND        (PURGE_NAND_SYSTEM_W | PURGE_NAND_SYSTEM_WO)
#define PURGE_MASK_USER_DATA   (PURGE_USER_VALID | PURGE_USER_COMPLETE | PURGE_USER_SECURITY)
#define PURGE_MASK_CPU0        (PURGE_MASK_NOR | PURGE_LOGINFO_ERROR | PURGE_LOGINFO_SMART | PURGE_HOST_UNCT | PURGE_MASK_USER_DATA)
#define PURGE_MASK_SYIN        (WORD_MASK | PURGE_SI_MISC_PCINFO)

#define PURGE_PKG_CLEAR_DISK    PURGE_MASK_NOR
#define PURGE_PKG_CLEAR_SI     (PURGE_NOR_QI_HEADER | PURGE_NOR_QI_BODY)

#define PURGE_NOR_SPLITCNT    8
#define PURGE_NOR_START       24
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief Purge error
typedef enum {
    PURGE_ERR_NON    = 0,
    PURGE_ERR_FAIL,
    PURGE_ERR_NULL   = 0x7FFFFFFF
} tPG_ERR;

//! @brief: FTL scan L2P stage
enum
{
    PURGE_FORMAT_ERASEALL=0,
    PURGE_FORMAT_ERASEUSED,
    PURGE_FORMAT_SPOR,
    PURGE_FORMAT_TABLECLEAR,
    PURGE_FORMAT_DELNAMESPACE,
    PURGE_FORMAT_CRENAMESPACE,
    PURGE_FORMAT_MAX,
};

enum
{
    HOST_FORMAT_UPDATEINFO=0,
    HOST_FROMAT_CLRBITMAP,
};

//! @brief: Security stage for FOB format and Nvme_Format
typedef enum
{
    PURGE_SEC_DEFAULT       = 0,
    PURGE_SEC_CHANGEKEY,
    PURGE_SEC_FOBFORMAT,
}tPG_SECTYPE;

typedef struct {
    U16     dwStartSector; //  4B
    U16     dwSectorCnt;   //  4B
} tPG_NORTABLE;

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------

tPG_ERR Purge_Center(U64 PurgeBitMap);
void    Purge_Dump(void);

//-----------------------------------------------------------------------------
//  Inline function reference
//-----------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif
/* End of File */

