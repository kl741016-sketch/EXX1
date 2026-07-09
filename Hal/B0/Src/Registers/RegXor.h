//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//!
//! @brief XOR64 Registers
//!
//=============================================================================

// Generated with Dullahan v1.4.4.62b2c23

#pragma once

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------

#include <stddef.h>
#include <stdint.h>
#include "SharedStruct.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PATTERN_MATCH_ADDR_EXT0     :8;      ///<BIT [7:0] PATTERN_MATCH_ADDR_EXT0
        uint32_t PATTERN_MATCH_ADDR_EXT1     :8;      ///<BIT [15:8] PATTERN_MATCH_ADDR_EXT1
        uint32_t PATTERN_MATCH_ADDR_EXT2     :8;      ///<BIT [23:16] PATTERN_MATCH_ADDR_EXT2
        uint32_t PATTERN_MATCH_ADDR_EXT3     :8;      ///<BIT [31:24] PATTERN_MATCH_ADDR_EXT3
    } b;
} PatternMatchBaseAddressExtension03_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LL1_TBLBASEADDREXT          :6;      ///<BIT [5:0] LL1_TblBaseAddrExt
        uint32_t RSVD_6_7                    :2;      ///<BIT [7:6] reserved1
        uint32_t LL1_STARTINDXADDREXT        :6;      ///<BIT [13:8] LL1_StartIndxAddrExt
        uint32_t RSVD_14_15                  :2;      ///<BIT [15:14] reserved2
        uint32_t LL1_STARTLBAEXT             :6;      ///<BIT [21:16] LL1_StartLBAExt
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] reserved
    } b;
} LinkedList1SubsegmentDescTableExtendedAddress_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMD_RP1                     :16;     ///<BIT [15:0] CMD_RP1
        uint32_t CMD_SP1                     :16;     ///<BIT [31:16] CMD_SP1
    } b;
} CommandFifoCmdStopPointer1AndReadPointer1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RD_CH1_SINGLE_ERR_CNT_L     :16;     ///<BIT [15:0] RD_CH1_SINGLE_ERR_CNT_L
        uint32_t RD_CH1_SINGLE_ERR_CNT_H     :16;     ///<BIT [31:16] RD_CH1_SINGLE_ERR_CNT_H
    } b;
} RdCh1SingleErrCnt_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMD_FIFO_DEPTH              :16;     ///<BIT [15:0] CMD_FIFO_DEPTH
        uint32_t CMD_WP_INC2                 :1;      ///<BIT [16] CMD_WP_INC2
        uint32_t RSVD_17                     :1;      ///<BIT [17] CMD_WP_DEC2
        uint32_t PAUSE2                      :1;      ///<BIT [18] PAUSE2
        uint32_t CMD_RSP_PENDING             :1;      ///<BIT [19] CMD_RSP_PENDING
        uint32_t CMD_FIFO_WR_LOG_EN          :1;      ///<BIT [20] CMD_FIFO_WR_LOG_EN
        uint32_t RSVD_21                     :1;      ///<BIT [21] Reserved21
        uint32_t CMD_FIFO_SSTEP              :1;      ///<BIT [22] CMD_FIFO_SSTEP
        uint32_t PAUSE_CLR                   :1;      ///<BIT [23] PAUSE_CLR
        uint32_t RSVD_24_26                  :3;      ///<BIT [26:24] Reserved26_24
        uint32_t CMD_FIFO_CHK_ERR            :1;      ///<BIT [27] CMD_FIFO_CHK_ERR
        uint32_t CMD_FIFO_CHK_EN             :1;      ///<BIT [28] CMD_FIFO_CHK_EN
        uint32_t CMD_FIFO_ERR_CONT           :1;      ///<BIT [29] CMD_FIFO_ERR_CONT
        uint32_t SP_EN                       :1;      ///<BIT [30] SP_EN
        uint32_t RSVD_31                     :1;      ///<BIT [31] Reserved31
    } b;
} CommandFifoDepthAndWpControl2_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMD_CNT1                    :16;     ///<BIT [15:0] CMD_CNT1
        uint32_t CMD_WP1                     :16;     ///<BIT [31:16] CMD_WP1
    } b;
} CommandFifoCmdCount1AndWp1_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STARTCOMMAND                :1;      ///<BIT [0] StartCommand
        uint32_t DMAENABLE                   :1;      ///<BIT [1] DMAEnable
        uint32_t XORFUNCSEL                  :3;      ///<BIT [4:2] XORFuncSEL
        uint32_t RSVD_5                      :1;      ///<BIT [5] dmac_intr_clr
        uint32_t XORSTOPATMISCOMPR           :1;      ///<BIT [6] XORStopAtMiscompr
        uint32_t XORBUFF2WRBKDIS             :1;      ///<BIT [7] XORBuff2WrBkDis
        uint32_t SDRAMTESTENABLE             :1;      ///<BIT [8] SDRAMTestEnable
        uint32_t SDRAMTSTLBACRCFRMT          :2;      ///<BIT [10:9] SDRAMTstLBACRCFrmt
        uint32_t SDRAMTSTPATTERN             :2;      ///<BIT [12:11] SDRAMTstPattern
        uint32_t SDRAMTSTINCRDIS             :1;      ///<BIT [13] SDRAMTstIncrDis
        uint32_t SDRAMTSTWREN                :1;      ///<BIT [14] SDRAMTstWrEn
        uint32_t SOFTRESET                   :1;      ///<BIT [15] SoftReset
        uint32_t RSVD_16                     :1;      ///<BIT [16] XORDFlw2Enable1
        uint32_t RSVD_17                     :1;      ///<BIT [17] XORDFlw1Enable1
        uint32_t RSVD_18                     :1;      ///<BIT [18] XORDFlw2Enable0
        uint32_t RSVD_19                     :1;      ///<BIT [19] XORDFlw1Enable0
        uint32_t RSVD_20_21                  :2;      ///<BIT [21:20] XORDFlwDirection
        uint32_t IGNOREXORCRCERROR           :1;      ///<BIT [22] IgnoreXORCRCError
        uint32_t IGNOREXORBECCERROR          :1;      ///<BIT [23] IgnoreXORBECCError
        uint32_t IGNORELBAERROR              :1;      ///<BIT [24] IgnoreLBAError
        uint32_t SDRAMTSTWRINCRDIS           :1;      ///<BIT [25] SDRAMTstWrIncrDis
        uint32_t XORFUNCSELEXT               :1;      ///<BIT [26] XORFuncSELExt
        uint32_t SDRAMPATFIXEN               :1;      ///<BIT [27] SDRAMPatFixEn
        uint32_t CLR_ECC_CNTR                :1;      ///<BIT [28] CLR_ECC_CNTR
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] reserved
    } b;
} Command0And1_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t REFTAGCHECK                 :1;      ///<BIT [0] RefTagCheck
        uint32_t APPLTAGCHECK                :1;      ///<BIT [1] ApplTagCheck
        uint32_t GUARDCHECK                  :1;      ///<BIT [2] GuardCheck
        uint32_t RSVD_3                      :1;      ///<BIT [3] COMPDataChkEna
        uint32_t DISDPCHKIFAPPLTAGSFF        :1;      ///<BIT [4] DisDPChkIfApplTagsFF
        uint32_t DISDPCHKIFREFTAGSFF         :1;      ///<BIT [5] DisDPChkIfRefTagsFF
        uint32_t DISDPCHKIFAPPLREFTAGSFF     :1;      ///<BIT [6] DisDPChkIfApplRefTagsFF
        uint32_t DISNXTADDRCMPR              :1;      ///<BIT [7] DisNxtAddrCmpr
        uint32_t IGNOREREFTAGMISCMPR         :1;      ///<BIT [8] IgnoreRefTagMisCmpr
        uint32_t IGNOREAPPTAGMISCMPR         :1;      ///<BIT [9] IgnoreAppTagMisCmpr
        uint32_t IGNOREGRDMISCMPR            :1;      ///<BIT [10] IgnoreGrdMisCmpr
        uint32_t IGNR_ECC_SINGLE_ERR         :1;      ///<BIT [11] Ignr_ECC_SINGLE_ERR
        uint32_t IGNRSTSMISCMPR              :1;      ///<BIT [12] IgnrSTSMisCmpr
        uint32_t STS_CHK                     :1;      ///<BIT [13] STS_CHK
        uint32_t STS_EN                      :1;      ///<BIT [14] STS_EN
        uint32_t IGNRAES_DBL_ECC_ERR         :1;      ///<BIT [15] IgnrAES_DBL_ECC_ERR
        uint32_t IGNR_B_WR_TO                :1;      ///<BIT [16] Ignr_B_WR_TO
        uint32_t IGNR_B_WR_FFERR             :1;      ///<BIT [17] Ignr_B_WR_FFERR
        uint32_t IGNR_B_WR_ABRESP            :1;      ///<BIT [18] Ignr_B_WR_ABRESP
        uint32_t IGNR_AES_ERR                :1;      ///<BIT [19] Ignr_AES_ERR
        uint32_t IGNR_B_RD_TO                :1;      ///<BIT [20] Ignr_B_RD_TO
        uint32_t IGNR_B_RD_RSP_ERR           :1;      ///<BIT [21] Ignr_B_RD_RSP_ERR
        uint32_t IGNR_B_RD_BLEN_ERR          :1;      ///<BIT [22] Ignr_B_RD_BLEN_ERR
        uint32_t IGNR_AES_WRENCRYPTERR       :1;      ///<BIT [23] Ignr_AES_WrEncryptERR
        uint32_t IGNR_WRFF_DBL_ECC_ERR       :1;      ///<BIT [24] Ignr_WRFF_DBL_ECC_ERR
        uint32_t IGNR_RDFF_DBL_ECC_ERR_B1    :1;      ///<BIT [25] Ignr_RDFF_DBL_ECC_ERR_B1
        uint32_t IGNR_RDFF_DBL_ECC_ERR_B2    :1;      ///<BIT [26] Ignr_RDFF_DBL_ECC_ERR_B2
        uint32_t IGNR_SSDPARERR              :1;      ///<BIT [27] Ignr_SSDParERR
        uint32_t ERRORSTOPIMMEDIATE          :1;      ///<BIT [28] ErrorStopImmediate
        uint32_t RDB2CH_IGROPERR             :1;      ///<BIT [29] RDB2CH_IgrOpErr
        uint32_t RDB1CH_IGROPERR             :1;      ///<BIT [30] RDB1CH_IgrOpErr
        uint32_t WRCH_IGROPERR               :1;      ///<BIT [31] WRCH_IgrOpErr
    } b;
} Command2And3_t;

/// @brief 0x10
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AESWRCHRESET                :1;      ///<BIT [0] AESWrCHReset
        uint32_t AESRDCHRESET                :1;      ///<BIT [1] AESRdCHReset
        uint32_t LLA_PARERRCLR               :1;      ///<BIT [2] LLA_ParErrCLR
        uint32_t RST_RC1                     :1;      ///<BIT [3] RST_RC1
        uint32_t RST_RC2                     :1;      ///<BIT [4] RST_RC2
        uint32_t RST_WC                      :1;      ///<BIT [5] RST_WC
        uint32_t RSVD_6_15                   :10;     ///<BIT [15:6] Reserved
        uint32_t PAUSE_RB1                   :1;      ///<BIT [16] PAUSE_RB1
        uint32_t PAUSE_RB2                   :1;      ///<BIT [17] PAUSE_RB2
        uint32_t PAUSE_WC                    :1;      ///<BIT [18] PAUSE_WC
        uint32_t RSVD_19_22                  :4;      ///<BIT [22:19] Reserved
        uint32_t RSVD_23                     :1;      ///<BIT [23] IgnoreCompHdrErr
        uint32_t PULSES                      :8;      ///<BIT [31:24] PULSES
    } b;
} DebugCommandRegister_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LL1_FIXEDADDR               :1;      ///<BIT [0] LL1_FixedAddr
        uint32_t LL2_FIXEDADDR               :1;      ///<BIT [1] LL2_FixedAddr
        uint32_t LL3_FIXEDADDR               :1;      ///<BIT [2] LL3_FixedAddr
        uint32_t LLA_ADDRMODE                :1;      ///<BIT [3] LLA_AddrMode
        uint32_t LL1_LBASRCHEN               :1;      ///<BIT [4] LL1_LBASrchEN
        uint32_t LL2_LBASRCHEN               :1;      ///<BIT [5] LL2_LBASrchEN
        uint32_t LL3_LBASRCHEN               :1;      ///<BIT [6] LL3_LBASrchEN
        uint32_t LLA_PARDIS                  :1;      ///<BIT [7] LLA_ParDis
        uint32_t RDBUFF_AES_CTRL             :2;      ///<BIT [9:8] RdBuff_AES_Ctrl
        uint32_t WRBUFF_AES_CTRL             :2;      ///<BIT [11:10] WrBuff_AES_Ctrl
        uint32_t SS_SIZE                     :4;      ///<BIT [15:12] SS_SIZE
        uint32_t XORMPECCEN                  :1;      ///<BIT [16] XORMPECCEn
        uint32_t XORLBAEN                    :1;      ///<BIT [17] XORLBAEn
        uint32_t XORDATAPADEN                :1;      ///<BIT [18] XORDataPadEn
        uint32_t HLBA_FF_EN                  :1;      ///<BIT [19] HLBA_FF_En
        uint32_t XORMPECCEN2                 :1;      ///<BIT [20] XORMPECCEn2
        uint32_t XORLBAEN2                   :1;      ///<BIT [21] XORLBAEn2
        uint32_t XORDATAPADEN2               :1;      ///<BIT [22] XORDataPadEn2
        uint32_t HLBA_FF_EN2                 :1;      ///<BIT [23] HLBA_FF_En2
        uint32_t HGRD_EN2                    :1;      ///<BIT [24] HGRD_En2
        uint32_t HAPP_EN2                    :1;      ///<BIT [25] HAPP_En2
        uint32_t HREF_EN2                    :2;      ///<BIT [27:26] HREF_En2
        uint32_t HLBA_32_EN                  :1;      ///<BIT [28] HLBA_32_En
        uint32_t LL_WORDADR_MODE             :1;      ///<BIT [29] LL_WordAdr_Mode
        uint32_t XORDATAFORMAT               :2;      ///<BIT [31:30] XORDataFormat
    } b;
} Cfg0Register_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t C_ID                        :4;      ///<BIT [3:0] C_ID
        uint32_t CR_LEN                      :4;      ///<BIT [7:4] CR_LEN
        uint32_t CR_LOCK                     :2;      ///<BIT [9:8] CR_LOCK
        uint32_t CW_LOCK                     :2;      ///<BIT [11:10] CW_LOCK
        uint32_t CR_PROT                     :3;      ///<BIT [14:12] CR_PROT
        uint32_t CW_LASTBUFFDIS              :1;      ///<BIT [15] CW_LastBuffDis
        uint32_t CW_PROT                     :3;      ///<BIT [18:16] CW_PROT
        uint32_t CW_BUFFABLE                 :1;      ///<BIT [19] CW_BuffAble
        uint32_t CR_MAXREQ                   :4;      ///<BIT [23:20] CR_MAXREQ
        uint32_t STRICTARB                   :1;      ///<BIT [24] StrictArb
        uint32_t ARBBEATLIM                  :6;      ///<BIT [30:25] ArbBeatLim
        uint32_t C_LEN_2X                    :1;      ///<BIT [31] C_LEN_2X
    } b;
} DabCfgRegister_t;

/// @brief 0x1C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CW_LEN                      :4;      ///<BIT [3:0] CW_LEN
        uint32_t CW_MAXRSP                   :4;      ///<BIT [7:4] CW_MAXRSP
        uint32_t CTO                         :8;      ///<BIT [15:8] CTO
        uint32_t RD_CH1_AES_ERR              :1;      ///<BIT [16] RD_CH1_AES_ERR
        uint32_t RSVD_17                     :1;      ///<BIT [17] RSVD1
        uint32_t WR_CH_AES_ERR               :1;      ///<BIT [18] WR_CH_AES_ERR
        uint32_t RSVD_19_20                  :2;      ///<BIT [20:19] RSVD2 
        uint32_t LL1_PAR_ERR                 :1;      ///<BIT [21] LL1_PAR_ERR
        uint32_t LL2_PAR_ERR                 :1;      ///<BIT [22] LL2_PAR_ERR
        uint32_t LL3_PAR_ERR                 :1;      ///<BIT [23] LL3_PAR_ERR
        uint32_t RDCH1_GRDMISCPR             :1;      ///<BIT [24] RDCH1_GrdMisCpr
        uint32_t RDCH2_GRDMISCPR             :1;      ///<BIT [25] RDCH2_GrdMisCpr
        uint32_t RSVD_26_31                  :6;      ///<BIT [31:26] Reserved
    } b;
} AdditionalCfgRegisterForDabAndAuxOperationStatus_t;

/// @brief 0x20
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t XOROPCMPLT                  :1;      ///<BIT [0] XOROPCmplt
        uint32_t XORCMPRFAIL                 :1;      ///<BIT [1] XORCmprFail
        uint32_t SDRAMTESTFAIL               :1;      ///<BIT [2] SDRAMTestFail
        uint32_t STSTAGMISCMPR               :1;      ///<BIT [3] STSTagMisCmpr
        uint32_t XORCRCERROR                 :2;      ///<BIT [5:4] XORCRCError
        uint32_t ECC_SINGLE_ERR              :1;      ///<BIT [6] ECC_SINGLE_ERR
        uint32_t RSVD_7                      :1;      ///<BIT [7] Comp_Hdr_Error
        uint32_t REFTAGMISCMPR               :1;      ///<BIT [8] RefTagMisCmpr
        uint32_t APPLTAGMISCMPR              :1;      ///<BIT [9] ApplTagMisCmpr
        uint32_t GRDMISCMPR                  :1;      ///<BIT [10] GrdMisCmpr
        uint32_t BUFF1BECCERROR              :1;      ///<BIT [11] Buff1BECCError
        uint32_t BUFF1LBAERROR               :1;      ///<BIT [12] Buff1LBAError
        uint32_t BUFF2BECCERROR              :1;      ///<BIT [13] Buff2BECCError
        uint32_t BUFF2LBAERROR               :1;      ///<BIT [14] Buff2LBAError
        uint32_t XOR_E2E_FAIL                :1;      ///<BIT [15] XOR_E2E_FAIL
        uint32_t B_WR_TO                     :1;      ///<BIT [16] B_WR_TO
        uint32_t B_WR_FFERR                  :1;      ///<BIT [17] B_WR_FFERR
        uint32_t B_WR_ABRESP                 :1;      ///<BIT [18] B_WR_ABRESP
        uint32_t AES_ERR                     :1;      ///<BIT [19] AES_ERR
        uint32_t B_RD_TO                     :1;      ///<BIT [20] B_RD_TO
        uint32_t B_RD_RSP_ERR                :1;      ///<BIT [21] B_RD_RSP_ERR
        uint32_t B_RD_BLEN_ERR               :1;      ///<BIT [22] B_RD_BLEN_ERR
        uint32_t RSVD_23                     :1;      ///<BIT [23] AES_WrEncryptERR
        uint32_t WRFF_DBL_ECC_ERR            :1;      ///<BIT [24] WRFF_DBL_ECC_ERR
        uint32_t RDFF_DBL_ECC_ERR_B1         :1;      ///<BIT [25] RDFF_DBL_ECC_ERR_B1
        uint32_t RDFF_DBL_ECC_ERR_B2         :1;      ///<BIT [26] RDFF_DBL_ECC_ERR_B2
        uint32_t SSD_PARERR                  :1;      ///<BIT [27] SSD_ParERR
        uint32_t OP_CMPL_RDBUFF1             :1;      ///<BIT [28] OP_CMPL_RDBUFF1
        uint32_t OP_CMPL_RDBUFF2             :1;      ///<BIT [29] OP_CMPL_RDBUFF2
        uint32_t OP_CMPL_WRBUFF              :1;      ///<BIT [30] OP_CMPL_WRBUFF
        uint32_t OP_CMPL_ENG                 :1;      ///<BIT [31] OP_CMPL_ENG
    } b;
} DmacStatus_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t XOROPCMPLT                  :1;      ///<BIT [0] XOROPCmplt
        uint32_t XORCMPRFAIL                 :1;      ///<BIT [1] XORCmprFail
        uint32_t SDRAMTESTFAIL               :1;      ///<BIT [2] SDRAMTestFail
        uint32_t ALLUNMSKERROR               :1;      ///<BIT [3] AllUnMskERROR
        uint32_t XORCRCERROR                 :1;      ///<BIT [4] XORCRCError
        uint32_t STSTAGMISCMPR               :1;      ///<BIT [5] STSTagMisCmpr
        uint32_t ECC_SINGLE_ERR              :1;      ///<BIT [6] ECC_SINGLE_ERR
        uint32_t COMP_HDR_ERROR              :1;      ///<BIT [7] Comp_Hdr_Error
        uint32_t REFTAGMISCMPR               :1;      ///<BIT [8] RefTagMisCmpr
        uint32_t APPLTAGMISCMPR              :1;      ///<BIT [9] ApplTagMisCmpr
        uint32_t GRDMISCMPR                  :1;      ///<BIT [10] GrdMisCmpr
        uint32_t BUFF1BECCERROR              :1;      ///<BIT [11] Buff1BECCError
        uint32_t BUFF1LBAERROR               :1;      ///<BIT [12] Buff1LBAError
        uint32_t BUFF2BECCERROR              :1;      ///<BIT [13] Buff2BECCError
        uint32_t BUFF2LBAERROR               :1;      ///<BIT [14] Buff2LBAError
        uint32_t XOR_E2E_FAIL                :1;      ///<BIT [15] XOR_E2E_FAIL
        uint32_t B_WR_TO                     :1;      ///<BIT [16] B_WR_TO
        uint32_t B_WR_FFERR                  :1;      ///<BIT [17] B_WR_FFERR
        uint32_t B_WR_ABRESP                 :1;      ///<BIT [18] B_WR_ABRESP
        uint32_t AES_ERR                     :1;      ///<BIT [19] AES_ERR
        uint32_t B_RD_TO                     :1;      ///<BIT [20] B_RD_TO
        uint32_t B_RD_RSP_ERR                :1;      ///<BIT [21] B_RD_RSP_ERR
        uint32_t B_RD_BLEN_ERR               :1;      ///<BIT [22] B_RD_BLEN_ERR
        uint32_t RSVD_23                     :1;      ///<BIT [23] AES_WrEncryptERR
        uint32_t WRFF_DBL_ECC_ERR            :1;      ///<BIT [24] WRFF_DBL_ECC_ERR
        uint32_t RDFF_DBL_ECC_ERR_B1         :1;      ///<BIT [25] RDFF_DBL_ECC_ERR_B1
        uint32_t RDFF_DBL_ECC_ERR_B2         :1;      ///<BIT [26] RDFF_DBL_ECC_ERR_B2
        uint32_t SSD_PARERR                  :1;      ///<BIT [27] SSD_ParERR
        uint32_t OP_CMPL_RDBUFF1             :1;      ///<BIT [28] OP_CMPL_RDBUFF1
        uint32_t OP_CMPL_RDBUFF2             :1;      ///<BIT [29] OP_CMPL_RDBUFF2
        uint32_t OP_CMPL_WRBUFF              :1;      ///<BIT [30] OP_CMPL_WRBUFF
        uint32_t OP_CMPL_ENG                 :1;      ///<BIT [31] OP_CMPL_ENG
    } b;
} MaskedDmacStatus_t;

/// @brief 0x4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WRITE_APP                   :16;     ///<BIT [15:0] WRITE_APP
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} WriteBufferApplicationTag_t;

/// @brief 0x50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WRBUFF_FFTHRSHLD            :8;      ///<BIT [7:0] WrBuff_FFThrshld
        uint32_t RDBUFF_FFTHRSHLD            :8;      ///<BIT [15:8] RdBuff_FFThrshld
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} ReadWriteBuffersFifoThr_t;

/// @brief 0x54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LL1                         :4;      ///<BIT [3:0] LL1
        uint32_t LL2                         :4;      ///<BIT [7:4] LL2
        uint32_t RSVD_8_11                   :4;      ///<BIT [11:8] Res11_8
        uint32_t LL3                         :4;      ///<BIT [15:12] LL3
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Res31_16
    } b;
} Xor64Reserved1_t;

/// @brief 0x7C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t E2EINDEX                    :8;      ///<BIT [7:0] E2EIndex
        uint32_t BUFFHOSTBLOCKRATIO          :8;      ///<BIT [15:8] BuffHostBlockRatio
        uint32_t FIRSTHOSTBLOCKRATIO         :8;      ///<BIT [23:16] FirstHostBlockRatio
        uint32_t FIRSTHOSTBLOCK_RATIO_EN     :1;      ///<BIT [24] FirstHostBlock_Ratio_En
        uint32_t STS_FIELD                   :7;      ///<BIT [31:25] STS_FIELD
    } b;
} E2eControl_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t APPTAGMASK                  :16;     ///<BIT [15:0] AppTagMask
        uint32_t E2EINDEX_EXT                :8;      ///<BIT [23:16] E2EIndex_ext
        uint32_t GUARD_SIZE                  :2;      ///<BIT [25:24] Guard_Size
        uint32_t GUARD_BYTE_SWAP             :1;      ///<BIT [26] Guard_byte_swap
        uint32_t RSVD_27_31                  :5;      ///<BIT [31:27] Reserved
    } b;
} ApplicationTagMaskAndE2eindexExtend_t;

/// @brief 0x94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RD_CH1                      :10;     ///<BIT [9:0] RD_CH1
        uint32_t RD_CH2                      :10;     ///<BIT [19:10] RD_CH2
        uint32_t WR_CH                       :10;     ///<BIT [29:20] WR_CH
        uint32_t RSVD_30_31                  :2;      ///<BIT [31:30] reserved
    } b;
} AesNameSpaceAndRangeSelects_t;

/// @brief 0x98
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t USE_READ_CH2_LBA            :1;      ///<BIT [0] Use_READ_CH2_LBA
        uint32_t USE_WR_XORDATAFORMAT        :1;      ///<BIT [1] Use_Wr_XORDataFormat
        uint32_t USE_RD_CH2_AES_RANGE_CTRL   :1;      ///<BIT [2] Use_RD_CH2_AES_RANGE_CTRL
        uint32_t AES_CLK_EN                  :1;      ///<BIT [3] AES_CLK_EN
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] RD_CH_AES_SKIP_SZ
        uint32_t RSVD_8_11                   :4;      ///<BIT [11:8] WR_CH_AES_SKIP_SZ
        uint32_t HREF_EN                     :2;      ///<BIT [13:12] HREF_En
        uint32_t USE_SD_PAT_SEED             :1;      ///<BIT [14] Use_SD_PAT_SEED
        uint32_t BCRC_FROM_AES_ENC           :1;      ///<BIT [15] BCRC_from_AES_ENC
        uint32_t CMDQ_STOP_EN                :1;      ///<BIT [16] CMDQ_Stop_En
        uint32_t AESTWKOVLP                  :1;      ///<BIT [17] AesTwkOvlp
        uint32_t AESTWKBYP                   :1;      ///<BIT [18] AesTwkByp
        uint32_t AESNMSPINLBA                :1;      ///<BIT [19] AesNmSpInLBA
        uint32_t RDCH2SHRAES_EN              :1;      ///<BIT [20] RdCh2ShrAES_en
        uint32_t MPECCPADEN                  :1;      ///<BIT [21] MPECCPadEn
        uint32_t MPECCPADEN2                 :1;      ///<BIT [22] MPECCPadEn2
        uint32_t HLBA_FIELD_32               :1;      ///<BIT [23] HLBA_FIELD_32
        uint32_t WR_XORDATAFORMAT            :2;      ///<BIT [25:24] Wr_XORDataFormat
        uint32_t RSVD_26                     :1;      ///<BIT [26] SAS_BCRC_En
        uint32_t RDCH_REQBRK_EN              :1;      ///<BIT [27] RdCH_ReqBrk_En
        uint32_t HLBA_BF_BLK_EN              :1;      ///<BIT [28] HLBA_BF_BLK_en
        uint32_t XOR32PATH_EN                :1;      ///<BIT [29] XOR32Path_En
        uint32_t CMDQ_INV_EN                 :1;      ///<BIT [30] CMDQ_Inv_En
        uint32_t WRCH_REQBRK_EN              :1;      ///<BIT [31] WrCH_ReqBrk_En
    } b;
} Cfg1Register_t;

/// @brief 0xA4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SEP_MODE_EN                 :1;      ///<BIT [0] SEP_Mode_EN
        uint32_t SEP_RD_AHEAD_EN             :1;      ///<BIT [1] SEP_Rd_Ahead_EN
        uint32_t RSVD_2_3                    :2;      ///<BIT [3:2] Reserved3
        uint32_t SCALE_FACTOR                :4;      ///<BIT [7:4] Scale_Factor
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved31_8
    } b;
} MpeccSeparateModeSelect_t;

/// @brief 0xAC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DMA_DONE_INT                :1;      ///<BIT [0] DMA_done_INT
        uint32_t DMA_DONE_ERR_INT1           :1;      ///<BIT [1] DMA_done_err_INT1
        uint32_t CMDFIFO_DONE_INT1           :1;      ///<BIT [2] CMDFIFO_done_INT1
        uint32_t STOPPOINTER_INT1            :1;      ///<BIT [3] stoppointer_INT1
        uint32_t DMA_DONE_ERR_INT2           :1;      ///<BIT [4] DMA_done_err_INT2
        uint32_t CMDFIFO_DONE_INT2           :1;      ///<BIT [5] CMDFIFO_done_INT2
        uint32_t STOPPOINTER_INT2            :1;      ///<BIT [6] stoppointer_INT2
        uint32_t DMA_DONE_ERR_INT3           :1;      ///<BIT [7] DMA_done_err_INT3
        uint32_t CMDFIFO_DONE_INT3           :1;      ///<BIT [8] CMDFIFO_done_INT3
        uint32_t STOPPOINTER_INT3            :1;      ///<BIT [9] stoppointer_INT3
        uint32_t DMA_DONE_ERR_INT4           :1;      ///<BIT [10] DMA_done_err_INT4
        uint32_t CMDFIFO_DONE_INT4           :1;      ///<BIT [11] CMDFIFO_done_INT4
        uint32_t STOPPOINTER_INT4            :1;      ///<BIT [12] stoppointer_INT4
        uint32_t DMA_DONE_ERR_INT5           :1;      ///<BIT [13] DMA_done_err_INT5
        uint32_t CMDFIFO_DONE_INT5           :1;      ///<BIT [14] CMDFIFO_done_INT5
        uint32_t STOPPOINTER_INT5            :1;      ///<BIT [15] stoppointer_INT5
        uint32_t DMA_DONE_INT_MASK           :1;      ///<BIT [16] DMA_done_INT_MASK
        uint32_t DMA_DONE_ERR_INT1_MASK      :1;      ///<BIT [17] DMA_done_err_INT1_MASK
        uint32_t CMDFIFO_DONE_INT1_MASK      :1;      ///<BIT [18] CMDFIFO_done_INT1_MASK
        uint32_t STOPPOINTER_INT1_MASK       :1;      ///<BIT [19] stoppointer_INT1_MASK
        uint32_t DMA_DONE_ERR_INT2_MASK      :1;      ///<BIT [20] DMA_done_err_INT2_MASK
        uint32_t CMDFIFO_DONE_INT2_MASK      :1;      ///<BIT [21] CMDFIFO_done_INT2_MASK
        uint32_t STOPPOINTER_INT2_MASK       :1;      ///<BIT [22] stoppointer_INT2_MASK
        uint32_t DMA_DONE_ERR_INT3_MASK      :1;      ///<BIT [23] DMA_done_err_INT3_MASK
        uint32_t CMDFIFO_DONE_INT3_MASK      :1;      ///<BIT [24] CMDFIFO_done_INT3_MASK
        uint32_t STOPPOINTER_INT3_MASK       :1;      ///<BIT [25] stoppointer_INT3_MASK
        uint32_t DMA_DONE_ERR_INT4_MASK      :1;      ///<BIT [26] DMA_done_err_INT4_MASK
        uint32_t CMDFIFO_DONE_INT4_MASK      :1;      ///<BIT [27] CMDFIFO_done_INT4_MASK
        uint32_t STOPPOINTER_INT4_MASK       :1;      ///<BIT [28] stoppointer_INT4_MASK
        uint32_t DMA_DONE_ERR_INT5_MASK      :1;      ///<BIT [29] DMA_done_err_INT5_MASK
        uint32_t CMDFIFO_DONE_INT5_MASK      :1;      ///<BIT [30] CMDFIFO_done_INT5_MASK
        uint32_t STOPPOINTER_INT5_MASK       :1;      ///<BIT [31] stoppointer_INT5_MASK
    } b;
} IntrControlAndStatusInsideDmac_t;

/// @brief 0xC0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PATTERNSEARCHEN             :1;      ///<BIT [0] PatternSearchEn
        uint32_t PATTERNSEARCHWIDTH          :1;      ///<BIT [1] PatternSearchWidth
        uint32_t PATTERNSEARCHMODE           :1;      ///<BIT [2] PatternSearchMode
        uint32_t ZEROCOUNTEN                 :1;      ///<BIT [3] ZeroCountEn
        uint32_t ZEROCOUNTSEL                :1;      ///<BIT [4] ZeroCountSel
        uint32_t SEARCHWREN                  :1;      ///<BIT [5] SearchWrEn
        uint32_t SEARCHLBAEN                 :1;      ///<BIT [6] SearchLBAEn
        uint32_t SEARCHMAXDIS                :1;      ///<BIT [7] SearchMaxDis
        uint32_t PATTERNSEARCHLIMIT          :5;      ///<BIT [12:8] PatternSearchLimit
        uint32_t SEARCHADRRVRD               :1;      ///<BIT [13] SearchAdrRvrd
        uint32_t SEARCHPPFIFOEN              :1;      ///<BIT [14] SearchPPFifoEn
        uint32_t SEARCHPPFIFOUP              :1;      ///<BIT [15] SearchPPFifoUp
        uint32_t BURSTVALIDSZ                :7;      ///<BIT [22:16] BurstValidSz
        uint32_t PATTERNSEARCHEN2            :1;      ///<BIT [23] PatternSearchEn2
        uint32_t BURSTVALIDSZ2               :7;      ///<BIT [30:24] BurstValidSz2
        uint32_t PATTERNSEARCHCHSEL          :1;      ///<BIT [31] PatternSearchCHSel
    } b;
} Searchctrl_t;

/// @brief 0xC4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SCRAMBLEEN                  :1;      ///<BIT [0] ScrambleEn
        uint32_t SCRAMBLESEL                 :1;      ///<BIT [1] ScrambleSel
        uint32_t SCRAMBLECHK                 :1;      ///<BIT [2] ScrambleChk
        uint32_t RSVD_3                      :1;      ///<BIT [3] reserved
        uint32_t SCRAMBLEEN2                 :1;      ///<BIT [4] ScrambleEn2
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] Reserved31_4
    } b;
} Scramblectrl_t;

/// @brief 0x11C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AXIPARITYEN                 :1;      ///<BIT [0] AxiParityEn
        uint32_t AXIPARITYSEL                :1;      ///<BIT [1] AxiParitySel
        uint32_t PDLVMC_DMAC                 :1;      ///<BIT [2] PDLVMC_dmac
        uint32_t PDFVSSM_DMAC                :1;      ///<BIT [3] PDFVSSM_dmac
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] Reserved7_4
        uint32_t AXIPARITYERRSTATUS          :8;      ///<BIT [15:8] AxiParityErrStatus
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved31_16
    } b;
} Axiparctrl_t;

/// @brief 0x120
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BIT7_0                      :8;      ///<BIT [7:0] bit7_0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved31_8
    } b;
} Intstatus_t;

/// @brief 0x124
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BIT7_0                      :8;      ///<BIT [7:0] bit7_0
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved31_8
    } b;
} Intmask_t;

/// @brief 0x12C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMD_FIFO_DEPTH              :16;     ///<BIT [15:0] CMD_FIFO_DEPTH
        uint32_t CMD_WP_INC1                 :1;      ///<BIT [16] CMD_WP_INC1
        uint32_t RSVD_17                     :1;      ///<BIT [17] CMD_WP_DEC1
        uint32_t PAUSE1                      :1;      ///<BIT [18] PAUSE1
        uint32_t CMD_RSP_PENDING             :1;      ///<BIT [19] CMD_RSP_PENDING
        uint32_t CMD_FIFO_WR_LOG_EN          :1;      ///<BIT [20] CMD_FIFO_WR_LOG_EN
        uint32_t CMD_FIFO_MODE_EXT           :1;      ///<BIT [21] CMD_FIFO_MODE_EXT
        uint32_t CMD_FIFO_SSTEP              :1;      ///<BIT [22] CMD_FIFO_SSTEP
        uint32_t PAUSE_CLR                   :1;      ///<BIT [23] PAUSE_CLR
        uint32_t RSVD_24_25                  :2;      ///<BIT [25:24] Reserved25_24
        uint32_t CMD_FIFO_SEP_EN             :1;      ///<BIT [26] CMD_FIFO_SEP_EN
        uint32_t CMD_FIFO_CHK_ERR            :1;      ///<BIT [27] CMD_FIFO_CHK_ERR
        uint32_t CMD_FIFO_CHK_EN             :1;      ///<BIT [28] CMD_FIFO_CHK_EN
        uint32_t CMD_FIFO_ERR_CONT           :1;      ///<BIT [29] CMD_FIFO_ERR_CONT
        uint32_t SP_EN                       :1;      ///<BIT [30] SP_EN
        uint32_t CMD_FIFO_MODE               :1;      ///<BIT [31] CMD_FIFO_MODE
    } b;
} CommandFifoDepthAndWpControl1_t;

/// @brief 0x1A0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SEP_CMD_OVRD                :16;     ///<BIT [15:0] SEP_CMD_OVRD
        uint32_t AES_CMD_OVRD                :16;     ///<BIT [31:16] AES_CMD_OVRD
    } b;
} LbaAndMpeccSeparateModeOverride_t;

/// @brief 0x1A4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SEP_BASE_ADDR_EXT           :8;      ///<BIT [7:0] SEP_BASE_ADDR_EXT
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} SeparateBaseAddressExtension_t;

/// @brief 0x1A8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMDQ_BASE1_EXT              :8;      ///<BIT [7:0] CMDQ_BASE1_EXT
        uint32_t CMDQ_BASE2_EXT              :8;      ///<BIT [15:8] CMDQ_BASE2_EXT
        uint32_t CMDQ_BASE3_EXT              :8;      ///<BIT [23:16] CMDQ_BASE3_EXT
        uint32_t CMDQ_BASE4_EXT              :8;      ///<BIT [31:24] CMDQ_BASE4_EXT
    } b;
} CmdqBaseAddressExtension14_t;

/// @brief 0x1AC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMDQ_BASE5_EXT              :8;      ///<BIT [7:0] CMDQ_BASE5_EXT
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] rsvd_8_31
    } b;
} CommandQueueBaseAddressExtension5_t;

/// @brief 0x1C0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMD_FIFO_WB_ADDR_0_EXT      :8;      ///<BIT [7:0] CMD_FIFO_WB_ADDR_0_EXT
        uint32_t CMD_FIFO_WB_ADDR_1_EXT      :8;      ///<BIT [15:8] CMD_FIFO_WB_ADDR_1_EXT
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} CmdFifoWriteBackAddressExtension_t;

/// @brief 0x1CC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RD_CH1_DOUBLE_ERR_CNT_L     :16;     ///<BIT [15:0] RD_CH1_DOUBLE_ERR_CNT_L
        uint32_t RD_CH1_DOUBLE_ERR_CNT_H     :16;     ///<BIT [31:16] RD_CH1_DOUBLE_ERR_CNT_H
    } b;
} RdCh1DoubleErrCnt_t;

/// @brief 0x1D4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RD_CH2_DOUBLE_ERR_CNT_L     :16;     ///<BIT [15:0] RD_CH2_DOUBLE_ERR_CNT_L
        uint32_t RD_CH2_DOUBLE_ERR_CNT_H     :16;     ///<BIT [31:16] RD_CH2_DOUBLE_ERR_CNT_H
    } b;
} RdCh2DoubleErrCntH_t;

/// @brief 0x1D8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WR_CH_SINGLE_ERR_CNT_L      :16;     ///<BIT [15:0] WR_CH_SINGLE_ERR_CNT_L
        uint32_t WR_CH_SINGLE_ERR_CNT_H      :16;     ///<BIT [31:16] WR_CH_SINGLE_ERR_CNT_H
    } b;
} WrChSingleErrCnt_t;

/// @brief 0x1DC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WR_CH_DOUBLE_ERR_CNT_L      :16;     ///<BIT [15:0] WR_CH_DOUBLE_ERR_CNT_L
        uint32_t WR_CH_DOUBLE_ERR_CNT_H      :16;     ///<BIT [31:16] WR_CH_DOUBLE_ERR_CNT_H
    } b;
} WrChDoubleErrCnt_t;

/// @brief 0x204
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t AES_ENG1_STATUS             :8;      ///<BIT [7:0] AES_ENG1_STATUS
        uint32_t AES_ENG3_STATUS             :8;      ///<BIT [15:8] AES_ENG3_STATUS
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] rsvd_16_31
    } b;
} AesEngStatus_t;

typedef struct
{
    uint32_t xorIndirect[2];                                                // 0x0 : XOR64Indirect / XOR Indirect Registers.
    Command0And1_t command0And1;                                            // 0x8 : CMD0_1 / Command 0 and 1.
    Command2And3_t command2And3;                                            // 0xC : CMD2_3 / Command 2 and 3.
    DebugCommandRegister_t debugCommandRegister;                            // 0x10 : DEBUG_CMD / Debug Command Register.
    Cfg0Register_t cfg0Register;                                            // 0x14 : Cfg0 / Configuration 0 Register.
    DabCfgRegister_t dabCfgRegister;                                        // 0x18 : CfgDAB / DAB Configuration Register.
    AdditionalCfgRegisterForDabAndAuxOperationStatus_t additionalCfgRegisterForDabAndAuxOperationStatus;// 0x1C : CfgDABx_AUX_Status / Additional Configuration Register for DAB and            Auxiliary Operation Status.
    DmacStatus_t dmacStatus;                                                // 0x20 : XORStatus / DMAC Status.
    MaskedDmacStatus_t maskedDmacStatus;                                    // 0x24 : MaskedXORStatus / Masked DMAC Status.
    uint32_t blockCount;                                                    // 0x28 : XORBlockCount / Block Count.
    uint32_t blockSize;                                                     // 0x2C : XORBlockSize / Block Size.
    uint32_t readBufferBlockSize;                                           // 0x30 : ReadBuffBlockSize / Read Buffer Block Size.
    uint32_t writeBufferBlockSize;                                          // 0x34 : WriteBuffBlockSize / Write Buffer Block Size.
    uint32_t readBufferLogicalBlockAddress[2];                              // 0x38 : READ_LBA0 / Read Buffer Logical Block Address 0.
    uint32_t writeBufferLogicalBlockAddress[2];                             // 0x40 : WRITE_LBA0 / Write Buffer Logical Block Address 0.
    uint32_t writeBufferLogicalBlockAddressReferenceTag;                    // 0x48 : WRITE_LBART / Write Buffer Logical Block Address Reference Tag.
    WriteBufferApplicationTag_t writeBufferApplicationTag;                  // 0x4C : WRITE_APP / Write Buffer Application Tag.
    ReadWriteBuffersFifoThr_t readWriteBuffersFifoThr;                      // 0x50 : WrBuff_FFThrshld_RdBuff_FFThrshld / Read Write Buffers FIFO Threshold.
    Xor64Reserved1_t xor64Reserved1;                                        // 0x54 : AddrZone / Reserved.
    uint32_t linkedList1SubsegmentDescTableBaseAddress;                     // 0x58 : LL1_TblBaseAddr / Linked List 1 Sub-segment Descriptor Table Base address.
    uint32_t linkedList1StartIndexOrAddress;                                // 0x5C : LL1_StartIndxAddr / Linked List 1 Start Index or Address.
    uint32_t linkedList1SsdStartLba;                                        // 0x60 : LL1_StartLBA / Linked List 1 SSD Start LBA.
    uint32_t linkedList2SubsegmentDescTableBaseAddress;                     // 0x64 : LL2_TblBaseAddr / Linked List 2 Sub-segment Descriptor Table Base address.
    uint32_t subsegmentDesc2StartAddressOrIndex;                            // 0x68 : LL2_StartIndxAddr / Sub-segment Descriptor 2 Start Address or Index.
    uint32_t linkedList2SsdStartLba;                                        // 0x6C : LL2_StartLBA / Linked List 2 SSD Start LBA.
    uint32_t linkedList3SubsegmentDescTableBaseAddress;                     // 0x70 : LL3_TblBaseAddr / Linked List 3 Sub-segment Descriptor Table Base address.
    uint32_t subsegmentDesc3StartAddressOrIndex;                            // 0x74 : LL3_StartIndxAddr / Sub-segment Descriptor 3 Start Address or Index.
    uint32_t linkedList3SsdStartLba;                                        // 0x78 : LL3_StartLBA / Linked List 3 SSD Start LBA.
    E2eControl_t e2eControl;                                                // 0x7C : E2E_Control / E2E Control.
    ApplicationTagMaskAndE2eindexExtend_t applicationTagMaskAndE2eindexExtend;// 0x80 : AppTagMask_E2EIndex_ext / Application Tag Mask and E2EIndex Extend.
    uint32_t writeChannelLogicalBlockGuardCrcSeeLsb;                        // 0x84 : GRD_WR_CRC_SEED_LSB / Write Channel Logical Block Guard CRC See LSB
    uint32_t writeChannelLogicalBlockGuardCrcSeeMsb;                        // 0x88 : GRD_WR_CRC_SEED_MSB / Write Channel Logical Block Guard CRC See MSB
    uint32_t ramsTimingCfg;                                                 // 0x8C : RAM_Config / RAMs Timing Configuration.
    uint8_t rsvd90[4];                                                      // 0x90 : rsvd_90 / rsvd_90
    AesNameSpaceAndRangeSelects_t aesNameSpaceAndRangeSelects;              // 0x94 : AES_NAME_SPACE / AES Name Space and Range selects.
    Cfg1Register_t cfg1Register;                                            // 0x98 : Cfg1 / Configuration 1 Register.
    uint32_t readBufferChannel2LogicalBlockAddress[2];                      // 0x9C : READ_CH2_LBA0 / Read Buffer Channel 2 Logical Block Address 0.
    MpeccSeparateModeSelect_t mpeccSeparateModeSelect;                      // 0xA4 : SEP_Mode / MPECC Separate mode select.
    uint32_t mpeccSeparateModeSeparateFieldStartingAddress;                 // 0xA8 : SEP_BaseAddr / MPECC separate mode separate field starting address.
    IntrControlAndStatusInsideDmac_t intrControlAndStatusInsideDmac;        // 0xAC : INTCON / Interrupt Control and Status Inside DMAC.
    uint8_t rsvdB0[16];                                                     // 0xB0 : rsvd_b0 / rsvd_b0
    Searchctrl_t searchctrl;                                                // 0xC0 : SearchCtrl / SearchCtrl.
    Scramblectrl_t scramblectrl;                                            // 0xC4 : ScrambleCtrl / ScrambleCtrl.
    uint32_t searchpattern;                                                 // 0xC8 : SearchPattern / SearchPattern.
    uint32_t searchpatternmask;                                             // 0xCC : SearchPatternMask / SearchPatternMask.
    uint32_t scrambleseed;                                                  // 0xD0 : ScrambleSeed / ScrambleSeed.
    uint32_t ptrnmatchcount;                                                // 0xD4 : PtrnMatchCount / PtrnMatchCount.
    uint32_t ptrnmatchaddr[16];                                             // 0xD8 : PtrnMatchAddr0 / PtrnMatchAddr0.
    uint32_t zerocount;                                                     // 0x118 : ZeroCount / ZeroCount.
    Axiparctrl_t axiparctrl;                                                // 0x11C : AxiParCtrl / AxiParCtrl.
    Intstatus_t intstatus;                                                  // 0x120 : IntStatus / IntStatus.
    Intmask_t intmask;                                                      // 0x124 : IntMask / IntMask.
    uint32_t commandFifo1StartingAddress;                                   // 0x128 : CMD_FIFO_BASE1 / Command FIFO1 starting address.
    CommandFifoDepthAndWpControl1_t commandFifoDepthAndWpControl1;          // 0x12C : CMD_FIFO_CTRL1 / Command FIFO depth and WP control1.
    CommandFifoCmdCount1AndWp1_t commandFifoCmdCount1AndWp1;                // 0x130 : CMD_FIFO_CNT1 / Command FIFO cmd count1 and wp1.
    CommandFifoCmdStopPointer1AndReadPointer1_t commandFifoCmdStopPointer1AndReadPointer1;// 0x134 : CMD_FIFO_SPRP1 / Command FIFO cmd Stop Pointer 1 and Read Pointer 1.
    uint32_t commandFifo2StartingAddress;                                   // 0x138 : CMD_FIFO_BASE2 / Command FIFO2 starting address.
    CommandFifoDepthAndWpControl2_t commandFifoDepthAndWpControl2;          // 0x13C : CMD_FIFO_CTRL2 / Command FIFO depth and WP control2.
    CommandFifoCmdCount1AndWp1_t commandFifoCmdCount2AndWp2;                // 0x140 : CMD_FIFO_CNT2 / Command FIFO cmd count2 and wp2.
    CommandFifoCmdStopPointer1AndReadPointer1_t commandFifoCmdStopPointer2AndReadPointer2;// 0x144 : CMD_FIFO_SPRP2 / Command FIFO cmd stop pointer 2 and read pointer 2.
    uint32_t commandFifo3StartingAddress;                                   // 0x148 : CMD_FIFO_BASE3 / Command FIFO3 starting address.
    CommandFifoDepthAndWpControl2_t commandFifoDepthAndWpControl3;          // 0x14C : CMD_FIFO_CTRL3 / Command FIFO depth and WP control3.
    CommandFifoCmdCount1AndWp1_t commandFifoCmdCount3AndWp3;                // 0x150 : CMD_FIFO_CNT3 / Command FIFO Cmd Count3 and WP3.
    CommandFifoCmdStopPointer1AndReadPointer1_t commandFifoCmdStopPointer3AndReadPointer3;// 0x154 : CMD_FIFO_SPRP3 / Command FIFO cmd stop pointer 3 and read pointer 3.
    uint32_t commandFifo4StartingAddress;                                   // 0x158 : CMD_FIFO_BASE4 / Command FIFO4 starting address.
    CommandFifoDepthAndWpControl2_t commandFifoDepthAndWpControl4;          // 0x15C : CMD_FIFO_CTRL4 / Command FIFO depth and WP control4.
    CommandFifoCmdCount1AndWp1_t commandFifoCmdCount4AndWp4;                // 0x160 : CMD_FIFO_CNT4 / Command FIFO cmd count4 and wp4.
    CommandFifoCmdStopPointer1AndReadPointer1_t commandFifoCmdStopPointer4AndReadPointer4;// 0x164 : CMD_FIFO_SPRP4 / Command FIFO Cmd Stop Pointer 4 and Read Pointer 4.
    uint32_t commandFifo5StartingAddress;                                   // 0x168 : CMD_FIFO_BASE5 / Command FIFO5 starting address.
    CommandFifoDepthAndWpControl2_t commandFifoDepthAndWpControl5;          // 0x16C : CMD_FIFO_CTRL5 / Command FIFO depth and WP control5.
    CommandFifoCmdCount1AndWp1_t commandFifoCmdCount5AndWp5;                // 0x170 : CMD_FIFO_CNT5 / Command FIFO cmd count5 and wp5.
    CommandFifoCmdStopPointer1AndReadPointer1_t commandFifoCmdStopPointer5AndReadPointer5;// 0x174 : CMD_FIFO_SPRP5 / Command FIFO Cmd Stop Pointer 5 and Read Pointer 5.
    uint32_t commandFifo4WriteBackAddress;                                  // 0x178 : CMD_FIFO_WB_ADDR0 / Command FIFO4 write back address.
    uint32_t commandFifo5WriteBackAddress;                                  // 0x17C : CMD_FIFO_WB_ADDR1 / Command FIFO5 write back address.
    uint32_t sdramTestPatternSeed;                                          // 0x180 : SDRAM_TSTPAT_SEED / SDRAM Test Pattern Seed
    uint8_t rsvd184[12];                                                    // 0x184 : rsvd_184 / rsvd_184
    LinkedList1SubsegmentDescTableExtendedAddress_t linkedList1SubsegmentDescTableExtendedAddress[3];// 0x190 : LL1_TblAddrExt / Linked List 1 Sub-segment Descriptor Table Extended address.
    uint32_t sdramTestPatternMask;                                          // 0x19C : SDRAM_TSTPAT_MASK / SDRAM Test Pattern Mask.
    LbaAndMpeccSeparateModeOverride_t lbaAndMpeccSeparateModeOverride;      // 0x1A0 : SEP_AES_CMD_OVRD / LBA and MPECC Separate Mode Override.
    SeparateBaseAddressExtension_t separateBaseAddressExtension;            // 0x1A4 : SEP_BASE_ADDR_EXT / SEPARATE BASE ADDRESS EXTENSION
    CmdqBaseAddressExtension14_t cmdqBaseAddressExtension14;                // 0x1A8 : CMDQ_BASE_EXT1_4 / CMDQ BASE ADDRESS EXTENSION1_4
    CommandQueueBaseAddressExtension5_t commandQueueBaseAddressExtension5;  // 0x1AC : CMDQ_BASE_EXT5 / COMMAND QUEUE BASE ADDRESS EXTENSION5
    PatternMatchBaseAddressExtension03_t patternMatchBaseAddressExtension03[4];// 0x1B0 : PATTERN_MATCH_ADDR_EXT0_3 / PATTERN MATCH BASE ADDRESS EXTENSION0_3
    CmdFifoWriteBackAddressExtension_t cmdFifoWriteBackAddressExtension;    // 0x1C0 : CMD_FIFO_WB_ADDR_EXT / CMD_FIFO WRITE BACK ADDRESS EXTENSION
    uint8_t rsvd1c4[4];                                                     // 0x1C4 : rsvd_1c4 / rsvd_1c4
    RdCh1SingleErrCnt_t rdCh1SingleErrCnt;                                  // 0x1C8 : RD_CH1_SINGLE_ERR_CNT / RD_CH1_SINGLE_ERR_CNT
    RdCh1DoubleErrCnt_t rdCh1DoubleErrCnt;                                  // 0x1CC : RD_CH1_DOUBLE_ERR_CNT / RD_CH1_DOUBLE_ERR_CNT
    RdCh1SingleErrCnt_t rdCh2SingleErrCnt;                                  // 0x1D0 : RD_CH2_SINGLE_ERR_CNT / RD_CH2_SINGLE_ERR_CNT
    RdCh2DoubleErrCntH_t rdCh2DoubleErrCntH;                                // 0x1D4 : RD_CH2_DOUBLE_ERR_CNT / RD_CH2_DOUBLE_ERR_CNT_H
    WrChSingleErrCnt_t wrChSingleErrCnt;                                    // 0x1D8 : WR_CH_SINGLE_ERR_CNT / WR_CH_SINGLE_ERR_CNT
    WrChDoubleErrCnt_t wrChDoubleErrCnt;                                    // 0x1DC : WR_CH_DOUBLE_ERR_CNT / WR_CH_DOUBLE_ERR_CNT
    uint32_t storageTagMsb;                                                 // 0x1E0 : STORAGE_TAG_MSB / STORAGE_TAG_MSB
    uint32_t storageTagLsb;                                                 // 0x1E4 : STORAGE_TAG_LSB / STORAGE_TAG_LSB
    uint32_t storageTagMaskMsb;                                             // 0x1E8 : STORAGE_TAG_MASK_MSB / STORAGE_TAG_MASK_MSB
    uint32_t storageTagMaskLsb;                                             // 0x1EC : STORAGE_TAG_MASK_LSB / STORAGE_TAG_MASK_LSB
    uint32_t refTagMsb;                                                     // 0x1F0 : REF_TAG_MSB / REF_TAG_MSB
    uint32_t logicalBlockGuardCrcSeedLsbCh1;                                // 0x1F4 : GRD1_CRC_SEED_LSB / Logical Block Guard CRC Seed LSB CH1
    uint32_t logicalBlockGuardCrcSeedMsbCh1;                                // 0x1F8 : GRD1_CRC_SEED_MSB / Logical Block Guard CRC Seed MSB CH1
    uint32_t logicalBlockGuardCrcSeedLsbCh2;                                // 0x1FC : GRD2_CRC_SEED_LSB / Logical Block Guard CRC Seed LSB CH2
    uint32_t logicalBlockGuardCrcSeeMsbCh2;                                 // 0x200 : GRD2_CRC_SEED_MSB / Logical Block Guard CRC See MSB CH2
    AesEngStatus_t aesEngStatus;                                            // 0x204 : AES_ENG_STATUS / AES_ENG_STATUS
} Xor64_t;

COMPILE_ASSERT(offsetof(Xor64_t,xorIndirect)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,command0And1)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,command2And3)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,debugCommandRegister)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,cfg0Register)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,dabCfgRegister)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,additionalCfgRegisterForDabAndAuxOperationStatus)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,dmacStatus)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,maskedDmacStatus)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,blockCount)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,blockSize)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,readBufferBlockSize)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,writeBufferBlockSize)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,readBufferLogicalBlockAddress)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,writeBufferLogicalBlockAddress)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,writeBufferLogicalBlockAddressReferenceTag)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,writeBufferApplicationTag)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,readWriteBuffersFifoThr)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,xor64Reserved1)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,linkedList1SubsegmentDescTableBaseAddress)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,linkedList1StartIndexOrAddress)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,linkedList1SsdStartLba)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,linkedList2SubsegmentDescTableBaseAddress)==0x64,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,subsegmentDesc2StartAddressOrIndex)==0x68,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,linkedList2SsdStartLba)==0x6C,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,linkedList3SubsegmentDescTableBaseAddress)==0x70,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,subsegmentDesc3StartAddressOrIndex)==0x74,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,linkedList3SsdStartLba)==0x78,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,e2eControl)==0x7C,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,applicationTagMaskAndE2eindexExtend)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,writeChannelLogicalBlockGuardCrcSeeLsb)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,writeChannelLogicalBlockGuardCrcSeeMsb)==0x88,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,ramsTimingCfg)==0x8C,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,aesNameSpaceAndRangeSelects)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,cfg1Register)==0x98,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,readBufferChannel2LogicalBlockAddress)==0x9C,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,mpeccSeparateModeSelect)==0xA4,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,mpeccSeparateModeSeparateFieldStartingAddress)==0xA8,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,intrControlAndStatusInsideDmac)==0xAC,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,searchctrl)==0xC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,scramblectrl)==0xC4,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,searchpattern)==0xC8,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,searchpatternmask)==0xCC,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,scrambleseed)==0xD0,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,ptrnmatchcount)==0xD4,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,ptrnmatchaddr)==0xD8,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,zerocount)==0x118,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,axiparctrl)==0x11C,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,intstatus)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,intmask)==0x124,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,commandFifo1StartingAddress)==0x128,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,commandFifoDepthAndWpControl1)==0x12C,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,commandFifo2StartingAddress)==0x138,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,commandFifo3StartingAddress)==0x148,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,commandFifo4StartingAddress)==0x158,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,commandFifo5StartingAddress)==0x168,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,commandFifo4WriteBackAddress)==0x178,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,commandFifo5WriteBackAddress)==0x17C,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,sdramTestPatternSeed)==0x180,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,sdramTestPatternMask)==0x19C,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,lbaAndMpeccSeparateModeOverride)==0x1A0,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,separateBaseAddressExtension)==0x1A4,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,cmdqBaseAddressExtension14)==0x1A8,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,commandQueueBaseAddressExtension5)==0x1AC,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,cmdFifoWriteBackAddressExtension)==0x1C0,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,rdCh1DoubleErrCnt)==0x1CC,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,rdCh2DoubleErrCntH)==0x1D4,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,wrChSingleErrCnt)==0x1D8,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,wrChDoubleErrCnt)==0x1DC,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,storageTagMsb)==0x1E0,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,storageTagLsb)==0x1E4,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,storageTagMaskMsb)==0x1E8,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,storageTagMaskLsb)==0x1EC,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,refTagMsb)==0x1F0,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,logicalBlockGuardCrcSeedLsbCh1)==0x1F4,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,logicalBlockGuardCrcSeedMsbCh1)==0x1F8,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,logicalBlockGuardCrcSeedLsbCh2)==0x1FC,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,logicalBlockGuardCrcSeeMsbCh2)==0x200,"check register structure offset");
COMPILE_ASSERT(offsetof(Xor64_t,aesEngStatus)==0x204,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Xor64_t rXor64; ///< 0x1410B000
extern volatile Xor64_t rXor64Fpp; ///< 0xF410B000
