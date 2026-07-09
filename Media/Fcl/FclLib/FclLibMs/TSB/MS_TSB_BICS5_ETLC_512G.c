//-----------------------------------------------------------------------------
//
// Copyright (c) 2019 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file MS_TSB__CTLC_512G.c
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------
#define DATA_SECTION_NFID_OP        ATTR_SECTION(ids_nfid_ms_op)
#define DATA_SECTION_NFID_BC        ATTR_SECTION(ids_nfid_ms_bc)
#define DATA_SECTION_NFID_BC_WOIF   ATTR_SECTION(ids_nfid_ms_bc_woif)

DATA_SECTION_NFID_OP      ATTR_USED const uint32_t msOpBeginSignature = 0xDFDFDFDF;         ///< Operation sequence begin signature to void the memory overwritten
DATA_SECTION_NFID_BC      ATTR_USED const uint32_t msBcBeginSignature = 0xDFDFDFDF;         ///< Bus control begin signature to void the memory overwritten
DATA_SECTION_NFID_BC_WOIF ATTR_USED const uint32_t msBcBeginSignatureWoIf = 0xDFDFDFDF;     ///< Bus control begin signature to void the memory overwritten

// Bus Control Table (normal) (w/ IF chip)
DATA_SECTION_NFID_BC ATTR_USED const uint32_t msBusCtrlTbl[] =
{
    0x0400b1ab, //BusSeq: tCMD_ //bt ptr d0 h0 tCMD_
    0x0400b1b3, //BusSeq: tADDR_ //bt ptr d1 h1 tADDR_
    0x05009567, //BusSeq: tIDLE_NON_DET_ //bt ptr d2 h2 tIDLE_NON_DET_
    0x03c09164, //BusSeq: tIDLE_tCS_tCMD_ //bt ptr d3 h3 tIDLE0_
    0x06c09168, //bt ptr d4 h4 tCS0_CLE1
    0x0400b1ab, //bt ptr d5 h5 tCMD_
    0x03c09564, //BusSeq: tIDLE_tCS_tCMD_tWHR_ //bt ptr d6 h6 tIDLE_
    0x06c09168, //bt ptr d7 h7 tCS0_CLE1
    0x0400b1aa, //bt ptr d8 h8 tCMD_
    0x1e409561, //bt ptr d9 h9 tWHR_
    0x0400b1aa, //BusSeq: tCMD_tWHR2_ //bt ptr d10 ha tCMD_
    0x9b009161, //bt ptr d11 hb tWHR2_
    0x0400b5b2, //BusSeq: tADDR_tADL_ //bt ptr d12 hc tADDR1_
    0x4b409161, //bt ptr d13 hd tADL_
    0x0400b1b2, //BusSeq: tADDR_tWHR_ //bt ptr d14 he tADDR_
    0x1e409161, //bt ptr d15 hf tWHR0_
    0x0400b1b2, //BusSeq: tADDR_tWHRT_ //bt ptr d16 h10 tADDR_
    0x9b009161, //bt ptr d17 h11 tWHRT_
    0x07c09160, //BusSeq: tDDR_DataOut //bt ptr d18 h12 tWPRE2_
    0x0021b962, //bt ptr d19 h13 DATA_OUT_DDR_
    0x04409160, //bt ptr d20 h14 tWPST2_
    0x0b809169, //bt ptr d21 h15 tWPSTH_CE0_ALE0_CLE1_
    0x07c09160, //BusSeq: tDDR_DataOut_CE0_CLE0 //bt ptr d22 h16 tWPRE2_
    0x0021b962, //bt ptr d23 h17 DATA_OUT_DDR_
    0x04409160, //bt ptr d24 h18 tWPST2_
    0x0b809161, //bt ptr d25 h19 tWPSTH_CE0_ALE0_CLE0_
    0x07c09160, //BusSeq: tDDR_DataOut_CE1_CLE0 //bt ptr d26 h1a tWPRE2_
    0x0021b962, //bt ptr d27 h1b DATA_OUT_DDR_
    0x04409160, //bt ptr d28 h1c tWPST2_
    0x0b809165, //bt ptr d29 h1d tWPSTH_CE1_ALE0_CLE0_
    0x07c09160, //BusSeq: tDDR_DataOut_WRITE_TRAIN //bt ptr d30 h1e tWPRE2_
    0x0021b962, //bt ptr d31 h1f DATA_OUT_DDR_
    0x19409160, //bt ptr d32 h20 tWPSTT_
    0x0b809165, //bt ptr d33 h21 tWPSTH_CE1_ALE0_CLE0_
    0x03c09564, //BusSeq: tIDLE_tCS_tCMD_tWB_tIDLE_ //bt ptr d34 h22 tIDLE_
    0x06c09168, //bt ptr d35 h23 tCS0_CLE1
    0x0400b1aa, //bt ptr d36 h24 tCMD_
    0x1b809561, //bt ptr d37 h25 tWB_
    0x0400b1aa, //BusSeq: tCMD_tWB_ //bt ptr d38 h26 tCMD_
    0x1b809161, //bt ptr d39 h27 tWB2_
    0x0400b1aa, //BusSeq: tCMD_tWB_tIDLE_ //bt ptr d40 h28 tCMD_
    0x1b809160, //bt ptr d41 h29 tWB2_
    0x03c09165, //bt ptr d42 h2a tIDLE0_
    0x0400b5b2, //BusSeq: tADDR_tWB_tIDLE_ //bt ptr d43 h2b tADDR1_
    0x1b809560, //bt ptr d44 h2c tWB_
    0x03c09565, //bt ptr d45 h2d tIDLE_
    0x0400b5b2, //BusSeq: tADDR_tWB_ //bt ptr d46 h2e tADDR1_
    0x1b809561, //bt ptr d47 h2f tWB_
    0x07c0d060, //BusSeq: tDDR_DataIn //bt ptr d48 h30 tRPRE2_
    0x07c05060, //bt ptr d49 h31 tRDRST_L_
    0x01c0d060, //bt ptr d50 h32 tRDRST2_H_
    0x0023c662, //bt ptr d51 h33 DATA_IN_DDR_
    0x0b40c060, //bt ptr d52 h34 tRPST_
    0x0b808065, //bt ptr d53 h35 tRPSTH_CE1_ALE0_CLE0_
    0x0400d560, //BusSeq: tSDR_LegacyDataIn //bt ptr d54 h36 tRPRE_RE1_
    0x07c04560, //bt ptr d55 h37 tRDRST_L_RE1_
    0x01c0c560, //bt ptr d56 h38 tRDRST_H_RE1_
    0x0420c262, //bt ptr d57 h39 DATA_IN_SDR_LGC_
    0x03c09165, //bt ptr d58 h3a tIDLE0_
    0x0400d060, //BusSeq: tSDR_ToggleDataIn //bt ptr d59 h3b tRPRE_
    0x07c05060, //bt ptr d60 h3c tRDRST_L_
    0x01c0d060, //bt ptr d61 h3d tRDRST_H_
    0x0122c662, //bt ptr d62 h3e DATA_IN_SDR_TGL_
    0x0b40c060, //bt ptr d63 h3f tRPST_
    0x0b808065, //bt ptr d64 h40 tRPSTH_CE1_ALE0_CLE0_
    0x04009160, //BusSeq: tSDR_ToggleDataOut //bt ptr d65 h41 tWPRE_
    0x0420b962, //bt ptr d66 h42 DATA_OUT_SDR_TGL_
    0x1b809160, //bt ptr d67 h43 tWB2_
    0x0b809165, //bt ptr d68 h44 tWPSTH_CE1_ALE0_CLE0_
    0x07c09160, //BusSeq: tSDR_ToggleDataOut_CE0 //bt ptr d69 h45 tWPRE2_
    0x0420b962, //bt ptr d70 h46 DATA_OUT_SDR_TGL_
    0x1b809160, //bt ptr d71 h47 tWB2_
    0x0b809161, //bt ptr d72 h48 tWPSTH_CE0_ALE0_CLE0_
    0x03c09564, //BusSeq: tIDLE_tCS_tCMD_BBC //bt ptr d73 h49 TEST_MODE_tIDLE0_
    0x06c09560, //bt ptr d74 h4a TEST_MODE_tCS0_
    0x0b00b5aa, //bt ptr d75 h4b TEST_MODE_tCMD_
    0x7d009565, //bt ptr d76 h4c TEST_MODE_tIDLE1_
    0x04009560, //BusSeq: tSDR_LegacyDataOut //bt ptr d77 h4d TEST_MODE_tWPRE_
    0x0320b5a2, //bt ptr d78 h4e TEST_MODE_DATA_OUT_
    0x04409560, //bt ptr d79 h4f TEST_MODE_tWPST_
    0x0b809565, //bt ptr d80 h50 TEST_MODE_tWPSTH_CE1_ALE0_CLE0_
    0x0400d560, //BusSeq: tSDR_LegacyDataIn_BBC //bt ptr d81 h51 tRPRE_RE1_
    0x07c04560, //bt ptr d82 h52 tRDRST_L_RE1_
    0x01c0c560, //bt ptr d83 h53 tRDRST_H_RE1_
    0x0420c262, //bt ptr d84 h54 DATA_IN_SDR_LGC_
    0x03c09565, //bt ptr d85 h55 TEST_MODE_tIDLE0_
    0x03c09564, //BusSeq: tIDLE_tCS_tCMD_WO_IDLE1 //bt ptr d86 h56 TEST_MODE_tIDLE0_
    0x06c09160, //bt ptr d87 h57 tCS_
    0x0b00b5ab, //bt ptr d88 h58 TEST_MODE_tCMD_
    0x04009160, //BusSeq: tSDR_ToggleDataOut_SFEAT //bt ptr d89 h59 tWPRE_
    0x0420b962, //bt ptr d90 h5a DATA_OUT_SDR_TGL_
    0x1b809160, //bt ptr d91 h5b tWB2_
    0x0b809164, //bt ptr d92 h5c tWPSTH_CE1_ALE0_CLE0_
    0x4b009165, //bt ptr d93 h5d tFEATWT_
    0x00000000, //BusSeq: pad_end //bt ptr d94 h5e zeros
};

// Bus Control Table w/o IF chip
DATA_SECTION_NFID_BC_WOIF ATTR_USED const uint32_t msBusCtrlTblWoIf[] =
{
    0x0400b1ab, //BusSeq: tCMD_ //bt ptr d0 h0 tCMD_
    0x0400b1b3, //BusSeq: tADDR_ //bt ptr d1 h1 tADDR_
    0x05009567, //BusSeq: tIDLE_NON_DET_ //bt ptr d2 h2 tIDLE_NON_DET_
    0x03c09164, //BusSeq: tIDLE_tCS_tCMD_ //bt ptr d3 h3 tIDLE0_
    0x05009168, //bt ptr d4 h4 tCS0_CLE1
    0x0400b1ab, //bt ptr d5 h5 tCMD_
    0x03c09564, //BusSeq: tIDLE_tCS_tCMD_tWHR_ //bt ptr d6 h6 tIDLE_
    0x05009168, //bt ptr d7 h7 tCS0_CLE1
    0x0400b1aa, //bt ptr d8 h8 tCMD_
    0x1e009561, //bt ptr d9 h9 tWHR_
    0x0400b1aa, //BusSeq: tCMD_tWHR2_ //bt ptr d10 ha tCMD_
    0x4b009161, //bt ptr d11 hb tWHR2_
    0x0400b5b2, //BusSeq: tADDR_tADL_ //bt ptr d12 hc tADDR1_
    0x4b009161, //bt ptr d13 hd tADL_
    0x0400b1b2, //BusSeq: tADDR_tWHR_ //bt ptr d14 he tADDR_
    0x1e009161, //bt ptr d15 hf tWHR0_
    0x0400b1b2, //BusSeq: tADDR_tWHRT_ //bt ptr d16 h10 tADDR_
    0x4b009161, //bt ptr d17 h11 tWHRT_
    0x06409160, //BusSeq: tDDR_DataOut //bt ptr d18 h12 tWPRE2_
    0x0021b962, //bt ptr d19 h13 DATA_OUT_DDR_
    0x06409160, //bt ptr d20 h14 tWPST2_
    0x06409169, //bt ptr d21 h15 tWPSTH_CE0_ALE0_CLE1_
    0x06409160, //BusSeq: tDDR_DataOut_CE0_CLE0 //bt ptr d22 h16 tWPRE2_
    0x0021b962, //bt ptr d23 h17 DATA_OUT_DDR_
    0x06409160, //bt ptr d24 h18 tWPST2_
    0x06409161, //bt ptr d25 h19 tWPSTH_CE0_ALE0_CLE0_
    0x06409160, //BusSeq: tDDR_DataOut_CE1_CLE0 //bt ptr d26 h1a tWPRE2_
    0x0021b962, //bt ptr d27 h1b DATA_OUT_DDR_
    0x06409160, //bt ptr d28 h1c tWPST2_
    0x06409165, //bt ptr d29 h1d tWPSTH_CE1_ALE0_CLE0_
    0x06409160, //BusSeq: tDDR_DataOut_WRITE_TRAIN //bt ptr d30 h1e tWPRE2_
    0x0021b962, //bt ptr d31 h1f DATA_OUT_DDR_
    0x19409160, //bt ptr d32 h20 tWPSTT_
    0x06409165, //bt ptr d33 h21 tWPSTH_CE1_ALE0_CLE0_
    0x03c09564, //BusSeq: tIDLE_tCS_tCMD_tWB_tIDLE_ //bt ptr d34 h22 tIDLE_
    0x05009168, //bt ptr d35 h23 tCS0_CLE1
    0x0400b1aa, //bt ptr d36 h24 tCMD_
    0x19009561, //bt ptr d37 h25 tWB_
    0x0400b1aa, //BusSeq: tCMD_tWB_ //bt ptr d38 h26 tCMD_
    0x19009161, //bt ptr d39 h27 tWB2_
    0x0400b1aa, //BusSeq: tCMD_tWB_tIDLE_ //bt ptr d40 h28 tCMD_
    0x19009160, //bt ptr d41 h29 tWB2_
    0x03c09165, //bt ptr d42 h2a tIDLE0_
    0x0400b5b2, //BusSeq: tADDR_tWB_tIDLE_ //bt ptr d43 h2b tADDR1_
    0x19009560, //bt ptr d44 h2c tWB_
    0x03c09565, //bt ptr d45 h2d tIDLE_
    0x0400b5b2, //BusSeq: tADDR_tWB_ //bt ptr d46 h2e tADDR1_
    0x19009561, //bt ptr d47 h2f tWB_
    0x0780d060, //BusSeq: tDDR_DataIn //bt ptr d48 h30 tRPRE2_
    0x07c05060, //bt ptr d49 h31 tRDRST_L_
    0x01c0d060, //bt ptr d50 h32 tRDRST2_H_
    0x0023c662, //bt ptr d51 h33 DATA_IN_DDR_
    0x0780c060, //bt ptr d52 h34 tRPST_
    0x07808065, //bt ptr d53 h35 tRPSTH_CE1_ALE0_CLE0_
    0x03c0d560, //BusSeq: tSDR_LegacyDataIn //bt ptr d54 h36 tRPRE_RE1_
    0x07c04560, //bt ptr d55 h37 tRDRST_L_RE1_
    0x01c0c560, //bt ptr d56 h38 tRDRST_H_RE1_
    0x0420c262, //bt ptr d57 h39 DATA_IN_SDR_LGC_
    0x03c09165, //bt ptr d58 h3a tIDLE0_
    0x03c0d060, //BusSeq: tSDR_ToggleDataIn //bt ptr d59 h3b tRPRE_
    0x07c05060, //bt ptr d60 h3c tRDRST_L_
    0x01c0d060, //bt ptr d61 h3d tRDRST_H_
    0x0122c662, //bt ptr d62 h3e DATA_IN_SDR_TGL_
    0x0780c060, //bt ptr d63 h3f tRPST_
    0x07808065, //bt ptr d64 h40 tRPSTH_CE1_ALE0_CLE0_
    0x03c09160, //BusSeq: tSDR_ToggleDataOut //bt ptr d65 h41 tWPRE_
    0x0420b962, //bt ptr d66 h42 DATA_OUT_SDR_TGL_
    0x19009160, //bt ptr d67 h43 tWB2_
    0x06409165, //bt ptr d68 h44 tWPSTH_CE1_ALE0_CLE0_
    0x06409160, //BusSeq: tSDR_ToggleDataOut_CE0 //bt ptr d69 h45 tWPRE2_
    0x0420b962, //bt ptr d70 h46 DATA_OUT_SDR_TGL_
    0x19009160, //bt ptr d71 h47 tWB2_
    0x06409161, //bt ptr d72 h48 tWPSTH_CE0_ALE0_CLE0_
    0x03c09564, //BusSeq: tIDLE_tCS_tCMD_BBC //bt ptr d73 h49 TEST_MODE_tIDLE0_
    0x05009560, //bt ptr d74 h4a TEST_MODE_tCS0_
    0x0b00b5aa, //bt ptr d75 h4b TEST_MODE_tCMD_
    0x7d009565, //bt ptr d76 h4c TEST_MODE_tIDLE1_
    0x03c09560, //BusSeq: tSDR_LegacyDataOut //bt ptr d77 h4d TEST_MODE_tWPRE_
    0x0320b5a2, //bt ptr d78 h4e TEST_MODE_DATA_OUT_
    0x01c09560, //bt ptr d79 h4f TEST_MODE_tWPST_
    0x06409565, //bt ptr d80 h50 TEST_MODE_tWPSTH_CE1_ALE0_CLE0_
    0x03c0d560, //BusSeq: tSDR_LegacyDataIn_BBC //bt ptr d81 h51 tRPRE_RE1_
    0x07c04560, //bt ptr d82 h52 tRDRST_L_RE1_
    0x01c0c560, //bt ptr d83 h53 tRDRST_H_RE1_
    0x0420c262, //bt ptr d84 h54 DATA_IN_SDR_LGC_
    0x03c09565, //bt ptr d85 h55 TEST_MODE_tIDLE0_
    0x03c09564, //BusSeq: tIDLE_tCS_tCMD_WO_IDLE1 //bt ptr d86 h56 TEST_MODE_tIDLE0_
    0x05009160, //bt ptr d87 h57 tCS_
    0x0b00b5ab, //bt ptr d88 h58 TEST_MODE_tCMD_
    0x03c09160, //BusSeq: tSDR_ToggleDataOut_SFEAT //bt ptr d89 h59 tWPRE_
    0x0420b962, //bt ptr d90 h5a DATA_OUT_SDR_TGL_
    0x19009160, //bt ptr d91 h5b tWB2_
    0x06409164, //bt ptr d92 h5c tWPSTH_CE1_ALE0_CLE0_
    0x4b009165, //bt ptr d93 h5d tFEATWT_
    0x00000000, //BusSeq: pad_end //bt ptr d94 h5e zeros
};

DATA_SECTION_NFID_OP ATTR_USED const uint32_t msOperationTable[] =
{
    //Operation: cMsBusyCheck at Addr d0
    0x00002102, //phase: Busy_StatusWait memory entry d0//offset h0//phase0 d0
    0x00004205, //memory entry d1//offset h1//phase0 d1
    0x00010320, //memory entry d2//offset h2//task0 d0
    0x00000078, //memory entry d3//offset h3//task0 d1
    0x00230e30, //memory entry d4//offset h4//task1 d0
    0x0e003ba1, //memory entry d5//offset h5//task2 d0
    0x00400000, //memory entry d6//offset h6//task2 d1

    //Operation: cMsReset at Addr d7
    0x00000001, //phase: Reset_Command memory entry d7//offset h7//phase0 d0
    0x00000002, //memory entry d8//offset h8//phase0 d1
    0x000122a0, //memory entry d9//offset h9//task0 d0
    0x000000ff, //memory entry d10//offset ha//task0 d1
    0x00002102, //phase: Reset_StatusWait memory entry d11//offset hb//phase1 d0
    0x00004004, //memory entry d12//offset hc//phase1 d1
    0x00010620, //memory entry d13//offset hd//task0 d0
    0x00000070, //memory entry d14//offset he//task0 d1
    0x0e3036a1, //memory entry d15//offset hf//task1 d0
    0x01400000, //memory entry d16//offset h10//task1 d1

    //Operation: cMsAseDevRst at Addr d17
    0x00000001, //phase: AseDevReset_Command memory entry d17//offset h11//phase0 d0
    0x00000002, //memory entry d18//offset h12//phase0 d1
    0x000122a0, //memory entry d19//offset h13//task0 d0
    0x000000ff, //memory entry d20//offset h14//task0 d1
    0x00002102, //phase: AseDevReset_StatusWait memory entry d21//offset h15//phase1 d0
    0x00004004, //memory entry d22//offset h16//phase1 d1
    0x00010620, //memory entry d23//offset h17//task0 d0
    0x00000070, //memory entry d24//offset h18//task0 d1
    0x0e3036a1, //memory entry d25//offset h19//task1 d0
    0x01400000, //memory entry d26//offset h1a//task1 d1

    //Operation: cMsPowerOnReset at Addr d27
    0x30000001, //phase: PowerOn_Reset_Command memory entry d27//offset h1b//phase0 d0
    0x00003102, //memory entry d28//offset h1c//phase0 d1
    0x000122a0, //memory entry d29//offset h1d//task0 d0
    0x000000ff, //memory entry d30//offset h1e//task0 d1
    0x00000100, //phase: PowerOn_ResetWaitTime memory entry d31//offset h1f//phase1 d0
    0x00000001, //memory entry d32//offset h20//phase1 d1
    0x03e80282, //memory entry d33//offset h21//task0 d0

    //Operation: cMsAseLunRst at Addr d34
    0x300000c1, //phase: AseLunRst_Command memory entry d34//offset h22//phase0 d0
    0x00000003, //memory entry d35//offset h23//phase0 d1
    0x00010320, //memory entry d36//offset h24//task0 d0
    0x000000fa, //memory entry d37//offset h25//task0 d1
    0x00230cb0, //memory entry d38//offset h26//task1 d0
    0x00002102, //phase: AseLunRst_StatusWait memory entry d39//offset h27//phase1 d0
    0x00004005, //memory entry d40//offset h28//phase1 d1
    0x00010320, //memory entry d41//offset h29//task0 d0
    0x00000078, //memory entry d42//offset h2a//task0 d1
    0x00230e30, //memory entry d43//offset h2b//task1 d0
    0x0e303ba1, //memory entry d44//offset h2c//task2 d0
    0x01400000, //memory entry d45//offset h2d//task2 d1

    //Operation: cMsAseVolLunSel at Addr d46
    0x00000100, //phase: PhaseDoNothing memory entry d46//offset h2e//phase0 d0
    0x00000000, //memory entry d47//offset h2f//phase0 d1

    //Operation: cMsZqCalibration at Addr d48
    0x20000001, //phase: PhaseZqCalibrationCommand memory entry d48//offset h30//phase0 d0
    0x00000703, //memory entry d49//offset h31//phase0 d1
    0x00010320, //memory entry d50//offset h32//task0 d0
    0x000000f9, //memory entry d51//offset h33//task0 d1
    0x003e2eb0, //memory entry d52//offset h34//task1 d0
    0x00000100, //phase: PhaseZqCalibrationReadStatus memory entry d53//offset h35//phase1 d0
    0x00000004, //memory entry d54//offset h36//phase1 d1
    0x00010620, //memory entry d55//offset h37//task0 d0
    0x00000070, //memory entry d56//offset h38//task0 d1
    0x00303ba1, //memory entry d57//offset h39//task1 d0
    0x01000000, //memory entry d58//offset h3a//task1 d1

    //Operation: cMsReadId at Addr d59
    0x20000100, //phase: ReadId_Command memory entry d59//offset h3b//phase0 d0
    0x00000004, //memory entry d60//offset h3c//phase0 d1
    0x00010320, //memory entry d61//offset h3d//task0 d0
    0x00000090, //memory entry d62//offset h3e//task0 d1
    0x003e0e30, //memory entry d63//offset h3f//task1 d0
    0x00003681, //memory entry d64//offset h40//task2 d0

    //Operation: cMsSetFeatureDdr at Addr d65
    0x20000001, //phase: SetFeatureDdr_Command memory entry d65//offset h41//phase0 d0
    0x00000604, //memory entry d66//offset h42//phase0 d1
    0x00010320, //memory entry d67//offset h43//task0 d0
    0x000000ef, //memory entry d68//offset h44//task0 d1
    0x003e0c30, //memory entry d69//offset h45//task1 d0
    0x00004580, //memory entry d70//offset h46//task2 d0
    0x00000100, //phase: SetFeatureDdr_Wait memory entry d71//offset h47//phase1 d0
    0x00000001, //memory entry d72//offset h48//phase1 d1
    0x03e80282, //memory entry d73//offset h49//task0 d0

    //Operation: cMsSetFeatureDdrByLUN at Addr d74
    0x20000001, //phase: SetFeatureDdrByLUN_Command memory entry d74//offset h4a//phase0 d0
    0x00000605, //memory entry d75//offset h4b//phase0 d1
    0x00010320, //memory entry d76//offset h4c//task0 d0
    0x000000d5, //memory entry d77//offset h4d//task0 d1
    0x00000140, //memory entry d78//offset h4e//task1 d0
    0x003e0c30, //memory entry d79//offset h4f//task2 d0
    0x00004580, //memory entry d80//offset h50//task3 d0
    0x00000100, //phase: SetFeatureDdrByLUN_Wait memory entry d81//offset h51//phase1 d0
    0x00000001, //memory entry d82//offset h52//phase1 d1
    0x03e80282, //memory entry d83//offset h53//task0 d0

    //Operation: cMsGetFeatureDdr at Addr d84
    0x20000001, //phase: GetFeatureDdr_Command memory entry d84//offset h54//phase0 d0
    0x00000603, //memory entry d85//offset h55//phase0 d1
    0x00010320, //memory entry d86//offset h56//task0 d0
    0x000000ee, //memory entry d87//offset h57//task0 d1
    0x003e2eb0, //memory entry d88//offset h58//task1 d0
    0x00000100, //phase: GetFeatureDdr_ReadBytes memory entry d89//offset h59//phase1 d0
    0x00000001, //memory entry d90//offset h5a//phase1 d1
    0x00003b81, //memory entry d91//offset h5b//task0 d0

    //Operation: cMsGetFeatureDdrByLUN at Addr d92
    0x20000001, //phase: GetFeatureDdrByLUN_Command memory entry d92//offset h5c//phase0 d0
    0x00000604, //memory entry d93//offset h5d//phase0 d1
    0x00010320, //memory entry d94//offset h5e//task0 d0
    0x000000d4, //memory entry d95//offset h5f//task0 d1
    0x00000140, //memory entry d96//offset h60//task1 d0
    0x003e2eb0, //memory entry d97//offset h61//task2 d0
    0x00000100, //phase: GetFeatureDdrByLUN_ReadBytes memory entry d98//offset h62//phase1 d0
    0x00000001, //memory entry d99//offset h63//phase1 d1
    0x00003b81, //memory entry d100//offset h64//task0 d0

    //Operation: cMsDccTrainingPageRegRead at Addr d101
    0x20000800, //phase: SpRegRead memory entry d101//offset h65//phase0 d0
    0x00000006, //memory entry d102//offset h66//phase0 d1
    0x00010320, //memory entry d103//offset h67//task0 d0
    0x00000005, //memory entry d104//offset h68//task0 d1
    0x00200130, //memory entry d105//offset h69//task1 d0
    0x00010a20, //memory entry d106//offset h6a//task2 d0
    0x000000e0, //memory entry d107//offset h6b//task2 d1
    0x00003091, //memory entry d108//offset h6c//task3 d0
    0x00000100, //phase: RegReadReadStatus memory entry d109//offset h6d//phase1 d0
    0x00000004, //memory entry d110//offset h6e//phase1 d1
    0x00010620, //memory entry d111//offset h6f//task0 d0
    0x00000070, //memory entry d112//offset h70//task0 d1
    0x00303ba1, //memory entry d113//offset h71//task1 d0
    0x01000000, //memory entry d114//offset h72//task1 d1

    //Operation: cMsLunReadDqTraining at Addr d115
    0x20000900, //phase: LunReadDqTraining memory entry d115//offset h73//phase0 d0
    0x00000004, //memory entry d116//offset h74//phase0 d1
    0x00010320, //memory entry d117//offset h75//task0 d0
    0x00000062, //memory entry d118//offset h76//task0 d1
    0x00031030, //memory entry d119//offset h77//task1 d0
    0x00003091, //memory entry d120//offset h78//task2 d0

    //Operation: cMsLunWriteDqTrainingDataWrite at Addr d121
    0x20000800, //phase: LunWriteDqTrainingDataWrite memory entry d121//offset h79//phase0 d0
    0x00000004, //memory entry d122//offset h7a//phase0 d1
    0x00010320, //memory entry d123//offset h7b//task0 d0
    0x00000063, //memory entry d124//offset h7c//task0 d1
    0x003b0c30, //memory entry d125//offset h7d//task1 d0
    0x00001e90, //memory entry d126//offset h7e//task2 d0
    0x00000100, //phase: LunWriteDqTrainingReadStatus memory entry d127//offset h7f//phase1 d0
    0x00000004, //memory entry d128//offset h80//phase1 d1
    0x00010620, //memory entry d129//offset h81//task0 d0
    0x00000070, //memory entry d130//offset h82//task0 d1
    0x00303ba1, //memory entry d131//offset h83//task1 d0
    0x01000000, //memory entry d132//offset h84//task1 d1

    //Operation: cMsLunWriteDqTrainingDataRead at Addr d133
    0x20000900, //phase: LunWriteDqTrainingDataRead memory entry d133//offset h85//phase0 d0
    0x00000004, //memory entry d134//offset h86//phase0 d1
    0x00010320, //memory entry d135//offset h87//task0 d0
    0x00000064, //memory entry d136//offset h88//task0 d1
    0x003b1030, //memory entry d137//offset h89//task1 d0
    0x00003091, //memory entry d138//offset h8a//task2 d0

    //Operation: cMsIFDccTrainingDataWrite at Addr d139
    0x20000800, //phase: IFChipTrainingDataWrite memory entry d139//offset h8b//phase0 d0
    0x00000004, //memory entry d140//offset h8c//phase0 d1
    0x00010320, //memory entry d141//offset h8d//task0 d0
    0x00000080, //memory entry d142//offset h8e//task0 d1
    0x00200c30, //memory entry d143//offset h8f//task1 d0
    0x00001a90, //memory entry d144//offset h90//task2 d0
    0x00000100, //phase: IFChipReadStatus memory entry d145//offset h91//phase1 d0
    0x00000004, //memory entry d146//offset h92//phase1 d1
    0x00010620, //memory entry d147//offset h93//task0 d0
    0x00000070, //memory entry d148//offset h94//task0 d1
    0x00303ba1, //memory entry d149//offset h95//task1 d0
    0x01000000, //memory entry d150//offset h96//task1 d1

    //Operation: cMsIFDccTrainingDataRead at Addr d151
    0x20000800, //phase: IFChipTrainingDataRead memory entry d151//offset h97//phase0 d0
    0x00000004, //memory entry d152//offset h98//phase0 d1
    0x00010320, //memory entry d153//offset h99//task0 d0
    0x00000005, //memory entry d154//offset h9a//task0 d1
    0x00201030, //memory entry d155//offset h9b//task1 d0
    0x00003091, //memory entry d156//offset h9c//task2 d0
    0x00000100, //phase: IFChipReadStatus memory entry d157//offset h9d//phase1 d0
    0x00000004, //memory entry d158//offset h9e//phase1 d1
    0x00010620, //memory entry d159//offset h9f//task0 d0
    0x00000070, //memory entry d160//offset ha0//task0 d1
    0x00303ba1, //memory entry d161//offset ha1//task1 d0
    0x01000000, //memory entry d162//offset ha2//task1 d1

    //Operation: cMsRegWrite at Addr d163
    0x20000901, //phase: RegWrite_Command memory entry d163//offset ha3//phase0 d0
    0x00000104, //memory entry d164//offset ha4//phase0 d1
    0x00020320, //memory entry d165//offset ha5//task0 d0
    0x00008501, //memory entry d166//offset ha6//task0 d1
    0x00200c30, //memory entry d167//offset ha7//task1 d0
    0x00001290, //memory entry d168//offset ha8//task2 d0

    //Operation: cMsSpTlcCellRead at Addr d169
    0x20000101, //phase: SpTlcRead_ReadPage memory entry d169//offset ha9//phase0 d0
    0x00020206, //memory entry d170//offset haa//phase0 d1
    0x40010320, //memory entry d171//offset hab//task0 d0
    0x00010020, //memory entry d172//offset hac//task1 d0
    0x00000000, //memory entry d173//offset had//task1 d1
    0x00200130, //memory entry d174//offset hae//task2 d0
    0x000128a0, //memory entry d175//offset haf//task3 d0
    0x00000030, //memory entry d176//offset hb0//task3 d1

    //Operation: cMsSpSlcCellRead at Addr d177
    0x20040001, //phase: SpSlcCellRead_Command memory entry d177//offset hb1//phase0 d0
    0x00001005, //memory entry d178//offset hb2//phase0 d1
    0x00020320, //memory entry d179//offset hb3//task0 d0
    0x000000a2, //memory entry d180//offset hb4//task0 d1
    0x00200130, //memory entry d181//offset hb5//task1 d0
    0x000128a0, //memory entry d182//offset hb6//task2 d0
    0x00000030, //memory entry d183//offset hb7//task2 d1
    0x00002102, //phase: SpSlcCellRead_Statuswait_tRead memory entry d184//offset hb8//phase1 d0
    0x0000c705, //memory entry d185//offset hb9//phase1 d1
    0x00010320, //memory entry d186//offset hba//task0 d0
    0x00000078, //memory entry d187//offset hbb//task0 d1
    0x00230e30, //memory entry d188//offset hbc//task1 d0
    0x0e003ba1, //memory entry d189//offset hbd//task2 d0
    0x00400000, //memory entry d190//offset hbe//task2 d1

    //Operation: cMsSpSlcRead at Addr d191
    0x20000001, //phase: SpSlcRead_Command memory entry d191//offset hbf//phase0 d0
    0x00001005, //memory entry d192//offset hc0//phase0 d1
    0x00020320, //memory entry d193//offset hc1//task0 d0
    0x000000a2, //memory entry d194//offset hc2//task0 d1
    0x00200130, //memory entry d195//offset hc3//task1 d0
    0x000128a0, //memory entry d196//offset hc4//task2 d0
    0x00000030, //memory entry d197//offset hc5//task2 d1
    0x00002002, //phase: SpSlcRead_Statuswait_tRead memory entry d198//offset hc6//phase1 d0
    0x00004705, //memory entry d199//offset hc7//phase1 d1
    0x00010320, //memory entry d200//offset hc8//task0 d0
    0x00000078, //memory entry d201//offset hc9//task0 d1
    0x00230e30, //memory entry d202//offset hca//task1 d0
    0x0e003ba1, //memory entry d203//offset hcb//task2 d0
    0x00400000, //memory entry d204//offset hcc//task2 d1
    0x00000900, //phase: SpSlcRead_ReadBytes memory entry d205//offset hcd//phase2 d0
    0x00000006, //memory entry d206//offset hce//phase2 d1
    0x00010320, //memory entry d207//offset hcf//task0 d0
    0x00000005, //memory entry d208//offset hd0//task0 d1
    0x00200130, //memory entry d209//offset hd1//task1 d0
    0x00010a20, //memory entry d210//offset hd2//task2 d0
    0x000000e0, //memory entry d211//offset hd3//task2 d1
    0x00003091, //memory entry d212//offset hd4//task3 d0

    //Operation: cMsSpTlcRead at Addr d213
    0xa0000001, //phase: SpTlcRead_ReadPage memory entry d213//offset hd5//phase0 d0
    0x00020206, //memory entry d214//offset hd6//phase0 d1
    0x40010320, //memory entry d215//offset hd7//task0 d0
    0x00010020, //memory entry d216//offset hd8//task1 d0
    0x00000000, //memory entry d217//offset hd9//task1 d1
    0x00200130, //memory entry d218//offset hda//task2 d0
    0x000128a0, //memory entry d219//offset hdb//task3 d0
    0x00000030, //memory entry d220//offset hdc//task3 d1
    0x00000900, //phase: SpTlcRead_RegRead memory entry d221//offset hdd//phase1 d0
    0x00000006, //memory entry d222//offset hde//phase1 d1
    0x00010320, //memory entry d223//offset hdf//task0 d0
    0x00000005, //memory entry d224//offset he0//task0 d1
    0x00200130, //memory entry d225//offset he1//task1 d0
    0x00010a20, //memory entry d226//offset he2//task2 d0
    0x000000e0, //memory entry d227//offset he3//task2 d1
    0x00003091, //memory entry d228//offset he4//task3 d0

    //Operation: cMsIprRead at Addr d229
    0x20040001, //phase: IprRead_Command memory entry d229//offset he5//phase0 d0
    0x00000206, //memory entry d230//offset he6//phase0 d1
    0x40010320, //memory entry d231//offset he7//task0 d0
    0x00010020, //memory entry d232//offset he8//task1 d0
    0x00000000, //memory entry d233//offset he9//task1 d1
    0x00200130, //memory entry d234//offset hea//task2 d0
    0x000126a0, //memory entry d235//offset heb//task3 d0
    0x00000030, //memory entry d236//offset hec//task3 d1
    0x20000002, //phase: Busy_IprStatusWait memory entry d237//offset hed//phase1 d0
    0x0000ca05, //memory entry d238//offset hee//phase1 d1
    0x00010320, //memory entry d239//offset hef//task0 d0
    0x00000078, //memory entry d240//offset hf0//task0 d1
    0x00230e30, //memory entry d241//offset hf1//task1 d0
    0x0e003ba1, //memory entry d242//offset hf2//task2 d0
    0x00400000, //memory entry d243//offset hf3//task2 d1
    0x00000900, //phase: IprRead_ReadBytes memory entry d244//offset hf4//phase2 d0
    0x00000006, //memory entry d245//offset hf5//phase2 d1
    0x00010320, //memory entry d246//offset hf6//task0 d0
    0x00000005, //memory entry d247//offset hf7//task0 d1
    0x00200130, //memory entry d248//offset hf8//task1 d0
    0x00010a20, //memory entry d249//offset hf9//task2 d0
    0x000000e0, //memory entry d250//offset hfa//task2 d1
    0x00003091, //memory entry d251//offset hfb//task3 d0

    //Operation: cMsIprFastRead at Addr d252
    0x20040001, //phase: IprFastRead_Command memory entry d252//offset hfc//phase0 d0
    0x00000208, //memory entry d253//offset hfd//phase0 d1
    0x00010320, //memory entry d254//offset hfe//task0 d0
    0x00000036, //memory entry d255//offset hff//task0 d1
    0x40010020, //memory entry d256//offset h100//task1 d0
    0x00010020, //memory entry d257//offset h101//task2 d0
    0x00000000, //memory entry d258//offset h102//task2 d1
    0x00200130, //memory entry d259//offset h103//task3 d0
    0x000128a0, //memory entry d260//offset h104//task4 d0
    0x00000030, //memory entry d261//offset h105//task4 d1
    0x20000002, //phase: Busy_IprFastStatusWait memory entry d262//offset h106//phase1 d0
    0x0000ca05, //memory entry d263//offset h107//phase1 d1
    0x00010320, //memory entry d264//offset h108//task0 d0
    0x00000078, //memory entry d265//offset h109//task0 d1
    0x00230e30, //memory entry d266//offset h10a//task1 d0
    0x0e003ba1, //memory entry d267//offset h10b//task2 d0
    0x00400000, //memory entry d268//offset h10c//task2 d1
    0x00000900, //phase: IprFastRead_ReadBytes memory entry d269//offset h10d//phase2 d0
    0x00000006, //memory entry d270//offset h10e//phase2 d1
    0x00010320, //memory entry d271//offset h10f//task0 d0
    0x00000005, //memory entry d272//offset h110//task0 d1
    0x00200130, //memory entry d273//offset h111//task1 d0
    0x00010a20, //memory entry d274//offset h112//task2 d0
    0x000000e0, //memory entry d275//offset h113//task2 d1
    0x00003091, //memory entry d276//offset h114//task3 d0

    //Operation: cMsMpSlcRead at Addr d277
    0x30000250, //phase: MpSlcRead_Command1stSet memory entry d277//offset h115//phase0 d0
    0x00000006, //memory entry d278//offset h116//phase0 d1
    0x40010320, //memory entry d279//offset h117//task0 d0
    0x00010020, //memory entry d280//offset h118//task1 d0
    0x00000000, //memory entry d281//offset h119//task1 d1
    0x00200130, //memory entry d282//offset h11a//task2 d0
    0x000128a0, //memory entry d283//offset h11b//task3 d0
    0x00000032, //memory entry d284//offset h11c//task3 d1
    0x00002282, //phase: MpSlcRead_DataBusyWait memory entry d285//offset h11d//phase1 d0
    0x00004705, //memory entry d286//offset h11e//phase1 d1
    0x00010320, //memory entry d287//offset h11f//task0 d0
    0x00000078, //memory entry d288//offset h120//task0 d1
    0x00230e30, //memory entry d289//offset h121//task1 d0
    0x0e003ba1, //memory entry d290//offset h122//task2 d0
    0x00400000, //memory entry d291//offset h123//task2 d1
    0x10000001, //phase: MpSlcRead_Command2ndSet memory entry d292//offset h124//phase2 d0
    0x00001005, //memory entry d293//offset h125//phase2 d1
    0x00010320, //memory entry d294//offset h126//task0 d0
    0x00000000, //memory entry d295//offset h127//task0 d1
    0x00200130, //memory entry d296//offset h128//task1 d0
    0x000128a0, //memory entry d297//offset h129//task2 d0
    0x00000030, //memory entry d298//offset h12a//task2 d1
    0x300020c2, //phase: MpSlcRead_StatusWait_tRead memory entry d299//offset h12b//phase3 d0
    0x00004705, //memory entry d300//offset h12c//phase3 d1
    0x00010320, //memory entry d301//offset h12d//task0 d0
    0x00000078, //memory entry d302//offset h12e//task0 d1
    0x00230e30, //memory entry d303//offset h12f//task1 d0
    0x0e003ba1, //memory entry d304//offset h130//task2 d0
    0x00400000, //memory entry d305//offset h131//task2 d1
    0x300009c0, //phase: MpSlcRead_ReadBytes memory entry d306//offset h132//phase4 d0
    0x00000006, //memory entry d307//offset h133//phase4 d1
    0x00010320, //memory entry d308//offset h134//task0 d0
    0x00000005, //memory entry d309//offset h135//task0 d1
    0x00200130, //memory entry d310//offset h136//task1 d0
    0x00010a20, //memory entry d311//offset h137//task2 d0
    0x000000e0, //memory entry d312//offset h138//task2 d1
    0x00003091, //memory entry d313//offset h139//task3 d0

    //Operation: cMsMpTlcRead at Addr d314
    0x30000250, //phase: MpTlcRead_Command1stSet memory entry d314//offset h13a//phase0 d0
    0x00000006, //memory entry d315//offset h13b//phase0 d1
    0x40010320, //memory entry d316//offset h13c//task0 d0
    0x00010020, //memory entry d317//offset h13d//task1 d0
    0x00000000, //memory entry d318//offset h13e//task1 d1
    0x00200130, //memory entry d319//offset h13f//task2 d0
    0x000128a0, //memory entry d320//offset h140//task3 d0
    0x00000032, //memory entry d321//offset h141//task3 d1
    0x00002282, //phase: MpTlcRead_DataCacheBusyWait memory entry d322//offset h142//phase1 d0
    0x00004705, //memory entry d323//offset h143//phase1 d1
    0x00010320, //memory entry d324//offset h144//task0 d0
    0x00000078, //memory entry d325//offset h145//task0 d1
    0x00230e30, //memory entry d326//offset h146//task1 d0
    0x0e003ba1, //memory entry d327//offset h147//task2 d0
    0x00400000, //memory entry d328//offset h148//task2 d1
    0x10000001, //phase: MpTlcRead_Command2ndSet memory entry d329//offset h149//phase2 d0
    0x00001006, //memory entry d330//offset h14a//phase2 d1
    0x40010320, //memory entry d331//offset h14b//task0 d0
    0x00010320, //memory entry d332//offset h14c//task1 d0
    0x00000000, //memory entry d333//offset h14d//task1 d1
    0x00200130, //memory entry d334//offset h14e//task2 d0
    0x000128a0, //memory entry d335//offset h14f//task3 d0
    0x00000030, //memory entry d336//offset h150//task3 d1
    0x300020c2, //phase: MpTlcRead_StatusWait memory entry d337//offset h151//phase3 d0
    0x00004705, //memory entry d338//offset h152//phase3 d1
    0x00010320, //memory entry d339//offset h153//task0 d0
    0x00000078, //memory entry d340//offset h154//task0 d1
    0x00230e30, //memory entry d341//offset h155//task1 d0
    0x0e003ba1, //memory entry d342//offset h156//task2 d0
    0x00400000, //memory entry d343//offset h157//task2 d1
    0x300009c0, //phase: MpTlcRead_ReadBytes memory entry d344//offset h158//phase4 d0
    0x00000006, //memory entry d345//offset h159//phase4 d1
    0x00010320, //memory entry d346//offset h15a//task0 d0
    0x00000005, //memory entry d347//offset h15b//task0 d1
    0x00200130, //memory entry d348//offset h15c//task1 d0
    0x00010a20, //memory entry d349//offset h15d//task2 d0
    0x000000e0, //memory entry d350//offset h15e//task2 d1
    0x00003091, //memory entry d351//offset h15f//task3 d0

    //Operation: cMsReadRetryTlcOneDesc at Addr d352
    0x20000400, //phase: ReadRetryTlcOneDesc_ParameterSet memory entry d352//offset h160//phase0 d0
    0x00000005, //memory entry d353//offset h161//phase0 d1
    0x00010320, //memory entry d354//offset h162//task0 d0
    0x000000d5, //memory entry d355//offset h163//task0 d1
    0x00000140, //memory entry d356//offset h164//task1 d0
    0x81010c20, //memory entry d357//offset h165//task2 d0
    0x820459a0, //memory entry d358//offset h166//task3 d0
    0x20000001, //phase: ReadRetryTlcOneDesc_ReadRetry memory entry d359//offset h167//phase1 d0
    0x00000206, //memory entry d360//offset h168//phase1 d1
    0x40010320, //memory entry d361//offset h169//task0 d0
    0x00010020, //memory entry d362//offset h16a//task1 d0
    0x00000000, //memory entry d363//offset h16b//task1 d1
    0x00200130, //memory entry d364//offset h16c//task2 d0
    0x000128a0, //memory entry d365//offset h16d//task3 d0
    0x00000030, //memory entry d366//offset h16e//task3 d1
    0x00002002, //phase: ReadRetryTlcOneDesc_StatusCheck_tRead memory entry d367//offset h16f//phase2 d0
    0x00004705, //memory entry d368//offset h170//phase2 d1
    0x00010320, //memory entry d369//offset h171//task0 d0
    0x00000078, //memory entry d370//offset h172//task0 d1
    0x00230e30, //memory entry d371//offset h173//task1 d0
    0x0e003ba1, //memory entry d372//offset h174//task2 d0
    0x00400000, //memory entry d373//offset h175//task2 d1
    0x00000c00, //phase: ReadRetryTlcOneDesc_DataIn memory entry d374//offset h176//phase3 d0
    0x00000006, //memory entry d375//offset h177//phase3 d1
    0x00010320, //memory entry d376//offset h178//task0 d0
    0x00000005, //memory entry d377//offset h179//task0 d1
    0x00200130, //memory entry d378//offset h17a//task1 d0
    0x00010a20, //memory entry d379//offset h17b//task2 d0
    0x000000e0, //memory entry d380//offset h17c//task2 d1
    0x00003091, //memory entry d381//offset h17d//task3 d0
    0x20000100, //phase: ReadRetryTlcOneDesc_TerminateReadRetry memory entry d382//offset h17e//phase4 d0
    0x00000006, //memory entry d383//offset h17f//phase4 d1
    0x00010320, //memory entry d384//offset h180//task0 d0
    0x000000d5, //memory entry d385//offset h181//task0 d1
    0x00000140, //memory entry d386//offset h182//task1 d0
    0x81010c20, //memory entry d387//offset h183//task2 d0
    0x000459a0, //memory entry d388//offset h184//task3 d0
    0x00000000, //memory entry d389//offset h185//task3 d1

    //Operation: cMsReadRetrySlcOneDesc at Addr d390
    0x20000400, //phase: ReadRetrySlcOneDesc_ParmeterSet memory entry d390//offset h186//phase0 d0
    0x00000005, //memory entry d391//offset h187//phase0 d1
    0x00010320, //memory entry d392//offset h188//task0 d0
    0x000000d5, //memory entry d393//offset h189//task0 d1
    0x00000c40, //memory entry d394//offset h18a//task1 d0
    0x81010c20, //memory entry d395//offset h18b//task2 d0
    0x820459a0, //memory entry d396//offset h18c//task3 d0
    0x20000001, //phase: ReadRetrySlcOneDesc_ReadRetry memory entry d397//offset h18d//phase1 d0
    0x00001005, //memory entry d398//offset h18e//phase1 d1
    0x00020320, //memory entry d399//offset h18f//task0 d0
    0x000000a2, //memory entry d400//offset h190//task0 d1
    0x00200130, //memory entry d401//offset h191//task1 d0
    0x000128a0, //memory entry d402//offset h192//task2 d0
    0x00000030, //memory entry d403//offset h193//task2 d1
    0x00002002, //phase: ReadRetrySlcOneDesc_StatusCheck_tRead memory entry d404//offset h194//phase2 d0
    0x00004705, //memory entry d405//offset h195//phase2 d1
    0x00010320, //memory entry d406//offset h196//task0 d0
    0x00000078, //memory entry d407//offset h197//task0 d1
    0x00230e30, //memory entry d408//offset h198//task1 d0
    0x0e003ba1, //memory entry d409//offset h199//task2 d0
    0x00400000, //memory entry d410//offset h19a//task2 d1
    0x00000c00, //phase: ReadRetrySlcOneDesc_DataIn memory entry d411//offset h19b//phase3 d0
    0x00000006, //memory entry d412//offset h19c//phase3 d1
    0x00010320, //memory entry d413//offset h19d//task0 d0
    0x00000005, //memory entry d414//offset h19e//task0 d1
    0x00200130, //memory entry d415//offset h19f//task1 d0
    0x00010a20, //memory entry d416//offset h1a0//task2 d0
    0x000000e0, //memory entry d417//offset h1a1//task2 d1
    0x00003091, //memory entry d418//offset h1a2//task3 d0
    0x20000100, //phase: ReadRetrySlcOneDesc_TerminateReadRetry memory entry d419//offset h1a3//phase4 d0
    0x00000006, //memory entry d420//offset h1a4//phase4 d1
    0x00010320, //memory entry d421//offset h1a5//task0 d0
    0x000000d5, //memory entry d422//offset h1a6//task0 d1
    0x00000c40, //memory entry d423//offset h1a7//task1 d0
    0x81010c20, //memory entry d424//offset h1a8//task2 d0
    0x000459a0, //memory entry d425//offset h1a9//task3 d0
    0x00000000, //memory entry d426//offset h1aa//task3 d1

    //Operation: cMsSpSlcWrite at Addr d427
    0x20000801, //phase: SpSlcWrite_ProgramPage memory entry d427//offset h1ab//phase0 d0
    0x00001806, //memory entry d428//offset h1ac//phase0 d1
    0x00020320, //memory entry d429//offset h1ad//task0 d0
    0x000080a2, //memory entry d430//offset h1ae//task0 d1
    0x00200c30, //memory entry d431//offset h1af//task1 d0
    0x00001210, //memory entry d432//offset h1b0//task2 d0
    0x000128a0, //memory entry d433//offset h1b1//task3 d0
    0x00000010, //memory entry d434//offset h1b2//task3 d1
    0x00002102, //phase: SpSlcWrite_StatusWait_tProg memory entry d435//offset h1b3//phase1 d0
    0x00004805, //memory entry d436//offset h1b4//phase1 d1
    0x00010320, //memory entry d437//offset h1b5//task0 d0
    0x00000078, //memory entry d438//offset h1b6//task0 d1
    0x00230e30, //memory entry d439//offset h1b7//task1 d0
    0x0e103ba1, //memory entry d440//offset h1b8//task2 d0
    0x04400000, //memory entry d441//offset h1b9//task2 d1

    //Operation: cMsSpTlcWrite at Addr d442
    0x20000800, //phase: SpTlcWrite_Command1stSetLSB memory entry d442//offset h1ba//phase0 d0
    0x00000007, //memory entry d443//offset h1bb//phase0 d1
    0x41010320, //memory entry d444//offset h1bc//task0 d0
    0x00010020, //memory entry d445//offset h1bd//task1 d0
    0x00000080, //memory entry d446//offset h1be//task1 d1
    0x00200c30, //memory entry d447//offset h1bf//task2 d0
    0x00001210, //memory entry d448//offset h1c0//task3 d0
    0x000128a0, //memory entry d449//offset h1c1//task4 d0
    0x0000001a, //memory entry d450//offset h1c2//task4 d1
    0x00002002, //phase: SpTlcWrite_DataCacheBusyWait1stSetLSB memory entry d451//offset h1c3//phase1 d0
    0x00004705, //memory entry d452//offset h1c4//phase1 d1
    0x00010320, //memory entry d453//offset h1c5//task0 d0
    0x00000078, //memory entry d454//offset h1c6//task0 d1
    0x00230e30, //memory entry d455//offset h1c7//task1 d0
    0x0e003ba1, //memory entry d456//offset h1c8//task2 d0
    0x00400000, //memory entry d457//offset h1c9//task2 d1
    0x00000800, //phase: SpTlcWrite_Command1stSetCSB memory entry d458//offset h1ca//phase2 d0
    0x00000007, //memory entry d459//offset h1cb//phase2 d1
    0x42010320, //memory entry d460//offset h1cc//task0 d0
    0x00010020, //memory entry d461//offset h1cd//task1 d0
    0x00000080, //memory entry d462//offset h1ce//task1 d1
    0x00200c30, //memory entry d463//offset h1cf//task2 d0
    0x00001210, //memory entry d464//offset h1d0//task3 d0
    0x000128a0, //memory entry d465//offset h1d1//task4 d0
    0x0000001a, //memory entry d466//offset h1d2//task4 d1
    0x00002002, //phase: SpTlcWrite_DataCacheBusyWait1stSetCSB memory entry d467//offset h1d3//phase3 d0
    0x00004705, //memory entry d468//offset h1d4//phase3 d1
    0x00010320, //memory entry d469//offset h1d5//task0 d0
    0x00000078, //memory entry d470//offset h1d6//task0 d1
    0x00230e30, //memory entry d471//offset h1d7//task1 d0
    0x0e003ba1, //memory entry d472//offset h1d8//task2 d0
    0x00400000, //memory entry d473//offset h1d9//task2 d1
    0x00000801, //phase: SpTlcWrite_Command2ndSetMSB memory entry d474//offset h1da//phase4 d0
    0x00000107, //memory entry d475//offset h1db//phase4 d1
    0x43010320, //memory entry d476//offset h1dc//task0 d0
    0x00010020, //memory entry d477//offset h1dd//task1 d0
    0x00000080, //memory entry d478//offset h1de//task1 d1
    0x00200c30, //memory entry d479//offset h1df//task2 d0
    0x00001210, //memory entry d480//offset h1e0//task3 d0
    0x000128a0, //memory entry d481//offset h1e1//task4 d0
    0x00000010, //memory entry d482//offset h1e2//task4 d1
    0x00002102, //phase: SpTlcWrite_StatusWait_tProg memory entry d483//offset h1e3//phase5 d0
    0x0000d005, //memory entry d484//offset h1e4//phase5 d1
    0x00010320, //memory entry d485//offset h1e5//task0 d0
    0x00000078, //memory entry d486//offset h1e6//task0 d1
    0x00230e30, //memory entry d487//offset h1e7//task1 d0
    0x0e303ba1, //memory entry d488//offset h1e8//task2 d0
    0x01400000, //memory entry d489//offset h1e9//task2 d1

    //Operation: cMsMpSlcWrite at Addr d490
    0x30000a50, //phase: MpSlcWrite_Command memory entry d490//offset h1ea//phase0 d0
    0x00000006, //memory entry d491//offset h1eb//phase0 d1
    0x00020320, //memory entry d492//offset h1ec//task0 d0
    0x000080a2, //memory entry d493//offset h1ed//task0 d1
    0x00200c30, //memory entry d494//offset h1ee//task1 d0
    0x00001210, //memory entry d495//offset h1ef//task2 d0
    0x000128a0, //memory entry d496//offset h1f0//task3 d0
    0x00000011, //memory entry d497//offset h1f1//task3 d1
    0x00002282, //phase: MpSlcWrite_DataCacheBusyWait memory entry d498//offset h1f2//phase1 d0
    0x00004705, //memory entry d499//offset h1f3//phase1 d1
    0x00010320, //memory entry d500//offset h1f4//task0 d0
    0x00000078, //memory entry d501//offset h1f5//task0 d1
    0x00230e30, //memory entry d502//offset h1f6//task1 d0
    0x0e003ba1, //memory entry d503//offset h1f7//task2 d0
    0x00400000, //memory entry d504//offset h1f8//task2 d1
    0x10000800, //phase: MpSlcWrite_Confirm memory entry d505//offset h1f9//phase2 d0
    0x00001806, //memory entry d506//offset h1fa//phase2 d1
    0x00020320, //memory entry d507//offset h1fb//task0 d0
    0x000080a2, //memory entry d508//offset h1fc//task0 d1
    0x00200c30, //memory entry d509//offset h1fd//task1 d0
    0x00001210, //memory entry d510//offset h1fe//task2 d0
    0x000128a0, //memory entry d511//offset h1ff//task3 d0
    0x00000010, //memory entry d512//offset h200//task3 d1
    0x300021c2, //phase: MpSlcWrite_StatusWait_tProg memory entry d513//offset h201//phase3 d0
    0x0000c805, //memory entry d514//offset h202//phase3 d1
    0x00010320, //memory entry d515//offset h203//task0 d0
    0x00000078, //memory entry d516//offset h204//task0 d1
    0x00230e30, //memory entry d517//offset h205//task1 d0
    0x0e103ba1, //memory entry d518//offset h206//task2 d0
    0x04400000, //memory entry d519//offset h207//task2 d1

    //Operation: cMsMpTlcWrite at Addr d520
    0x30000a50, //phase: MpTlcWrite_Command1stSetLSB memory entry d520//offset h208//phase0 d0
    0x00000007, //memory entry d521//offset h209//phase0 d1
    0x41010320, //memory entry d522//offset h20a//task0 d0
    0x00010020, //memory entry d523//offset h20b//task1 d0
    0x00000080, //memory entry d524//offset h20c//task1 d1
    0x00200c30, //memory entry d525//offset h20d//task2 d0
    0x00001210, //memory entry d526//offset h20e//task3 d0
    0x000128a0, //memory entry d527//offset h20f//task4 d0
    0x00000011, //memory entry d528//offset h210//task4 d1
    0x00002282, //phase: MpTlcWrite_DataCacheBusy1stSetLSB memory entry d529//offset h211//phase1 d0
    0x00004705, //memory entry d530//offset h212//phase1 d1
    0x00010320, //memory entry d531//offset h213//task0 d0
    0x00000078, //memory entry d532//offset h214//task0 d1
    0x00230e30, //memory entry d533//offset h215//task1 d0
    0x0e003ba1, //memory entry d534//offset h216//task2 d0
    0x00400000, //memory entry d535//offset h217//task2 d1
    0x10000a00, //phase: MpTlcWrite_Command2ndSetLSB memory entry d536//offset h218//phase2 d0
    0x00000007, //memory entry d537//offset h219//phase2 d1
    0x41010320, //memory entry d538//offset h21a//task0 d0
    0x00010020, //memory entry d539//offset h21b//task1 d0
    0x00000080, //memory entry d540//offset h21c//task1 d1
    0x00200c30, //memory entry d541//offset h21d//task2 d0
    0x00001210, //memory entry d542//offset h21e//task3 d0
    0x000128a0, //memory entry d543//offset h21f//task4 d0
    0x0000001a, //memory entry d544//offset h220//task4 d1
    0x00002202, //phase: MpTlcWrite_DataCacheBusy2ndSetLSB memory entry d545//offset h221//phase3 d0
    0x00004705, //memory entry d546//offset h222//phase3 d1
    0x00010320, //memory entry d547//offset h223//task0 d0
    0x00000078, //memory entry d548//offset h224//task0 d1
    0x00230e30, //memory entry d549//offset h225//task1 d0
    0x0e003ba1, //memory entry d550//offset h226//task2 d0
    0x00400000, //memory entry d551//offset h227//task2 d1
    0x30000a50, //phase: MpTlcWrite_Command1stSetCSB memory entry d552//offset h228//phase4 d0
    0x00000007, //memory entry d553//offset h229//phase4 d1
    0x42010320, //memory entry d554//offset h22a//task0 d0
    0x00010020, //memory entry d555//offset h22b//task1 d0
    0x00000080, //memory entry d556//offset h22c//task1 d1
    0x00200c30, //memory entry d557//offset h22d//task2 d0
    0x00001210, //memory entry d558//offset h22e//task3 d0
    0x000128a0, //memory entry d559//offset h22f//task4 d0
    0x00000011, //memory entry d560//offset h230//task4 d1
    0x00002282, //phase: MpTlcWrite_DataCacheBusy1stSetCSB memory entry d561//offset h231//phase5 d0
    0x00004705, //memory entry d562//offset h232//phase5 d1
    0x00010320, //memory entry d563//offset h233//task0 d0
    0x00000078, //memory entry d564//offset h234//task0 d1
    0x00230e30, //memory entry d565//offset h235//task1 d0
    0x0e003ba1, //memory entry d566//offset h236//task2 d0
    0x00400000, //memory entry d567//offset h237//task2 d1
    0x10000a00, //phase: MpTlcWrite_Command2ndSetCSB memory entry d568//offset h238//phase6 d0
    0x00000007, //memory entry d569//offset h239//phase6 d1
    0x42010320, //memory entry d570//offset h23a//task0 d0
    0x00010020, //memory entry d571//offset h23b//task1 d0
    0x00000080, //memory entry d572//offset h23c//task1 d1
    0x00200c30, //memory entry d573//offset h23d//task2 d0
    0x00001210, //memory entry d574//offset h23e//task3 d0
    0x000128a0, //memory entry d575//offset h23f//task4 d0
    0x0000001a, //memory entry d576//offset h240//task4 d1
    0x00002202, //phase: MpTlcWrite_DataCacheBusy2ndSetCSB memory entry d577//offset h241//phase7 d0
    0x00004705, //memory entry d578//offset h242//phase7 d1
    0x00010320, //memory entry d579//offset h243//task0 d0
    0x00000078, //memory entry d580//offset h244//task0 d1
    0x00230e30, //memory entry d581//offset h245//task1 d0
    0x0e003ba1, //memory entry d582//offset h246//task2 d0
    0x00400000, //memory entry d583//offset h247//task2 d1
    0x30000a50, //phase: MpTlcWrite_Command1stSetMSB memory entry d584//offset h248//phase8 d0
    0x00000007, //memory entry d585//offset h249//phase8 d1
    0x43010320, //memory entry d586//offset h24a//task0 d0
    0x00010020, //memory entry d587//offset h24b//task1 d0
    0x00000080, //memory entry d588//offset h24c//task1 d1
    0x00200c30, //memory entry d589//offset h24d//task2 d0
    0x00001210, //memory entry d590//offset h24e//task3 d0
    0x000128a0, //memory entry d591//offset h24f//task4 d0
    0x00000011, //memory entry d592//offset h250//task4 d1
    0x00002282, //phase: MpTlcWrite_DataCacheBusy2ndSetMSB memory entry d593//offset h251//phase9 d0
    0x00004705, //memory entry d594//offset h252//phase9 d1
    0x00010320, //memory entry d595//offset h253//task0 d0
    0x00000078, //memory entry d596//offset h254//task0 d1
    0x00230e30, //memory entry d597//offset h255//task1 d0
    0x0e003ba1, //memory entry d598//offset h256//task2 d0
    0x00400000, //memory entry d599//offset h257//task2 d1
    0x10000801, //phase: MpTlcWrite_CommandConfirmMSB memory entry d600//offset h258//phase10 d0
    0x00000107, //memory entry d601//offset h259//phase10 d1
    0x43010320, //memory entry d602//offset h25a//task0 d0
    0x00010020, //memory entry d603//offset h25b//task1 d0
    0x00000080, //memory entry d604//offset h25c//task1 d1
    0x00200c30, //memory entry d605//offset h25d//task2 d0
    0x00001210, //memory entry d606//offset h25e//task3 d0
    0x000128a0, //memory entry d607//offset h25f//task4 d0
    0x00000010, //memory entry d608//offset h260//task4 d1
    0x300021c2, //phase: MpTlcWrite_StatusWait_tProg memory entry d609//offset h261//phase11 d0
    0x0000d005, //memory entry d610//offset h262//phase11 d1
    0x00010320, //memory entry d611//offset h263//task0 d0
    0x00000078, //memory entry d612//offset h264//task0 d1
    0x00230e30, //memory entry d613//offset h265//task1 d0
    0x0e103ba1, //memory entry d614//offset h266//task2 d0
    0x01400000, //memory entry d615//offset h267//task2 d1

    //Operation: cMsSpTlcWriteWithPsEnable at Addr d616
    0x20000800, //phase: SpTlcWriteWithPsEnable_Command1stSetLSB memory entry d616//offset h268//phase0 d0
    0x00000007, //memory entry d617//offset h269//phase0 d1
    0x41010320, //memory entry d618//offset h26a//task0 d0
    0x00010020, //memory entry d619//offset h26b//task1 d0
    0x00000080, //memory entry d620//offset h26c//task1 d1
    0x00200c30, //memory entry d621//offset h26d//task2 d0
    0x00001210, //memory entry d622//offset h26e//task3 d0
    0x000128a0, //memory entry d623//offset h26f//task4 d0
    0x0000001a, //memory entry d624//offset h270//task4 d1
    0x00002002, //phase: SpTlcWriteWithPsEnable_DataCacheBusyLSB memory entry d625//offset h271//phase1 d0
    0x00004705, //memory entry d626//offset h272//phase1 d1
    0x00010320, //memory entry d627//offset h273//task0 d0
    0x00000078, //memory entry d628//offset h274//task0 d1
    0x00230e30, //memory entry d629//offset h275//task1 d0
    0x0e003ba1, //memory entry d630//offset h276//task2 d0
    0x00400000, //memory entry d631//offset h277//task2 d1
    0x00000800, //phase: SpTlcWriteWithPsEnable_Command1stSetCSB memory entry d632//offset h278//phase2 d0
    0x00000007, //memory entry d633//offset h279//phase2 d1
    0x42010320, //memory entry d634//offset h27a//task0 d0
    0x00010020, //memory entry d635//offset h27b//task1 d0
    0x00000080, //memory entry d636//offset h27c//task1 d1
    0x00200c30, //memory entry d637//offset h27d//task2 d0
    0x00001210, //memory entry d638//offset h27e//task3 d0
    0x000128a0, //memory entry d639//offset h27f//task4 d0
    0x0000001a, //memory entry d640//offset h280//task4 d1
    0x00002002, //phase: SpTlcWriteWithPsEnable_DataCacheBusyCSB memory entry d641//offset h281//phase3 d0
    0x00004705, //memory entry d642//offset h282//phase3 d1
    0x00010320, //memory entry d643//offset h283//task0 d0
    0x00000078, //memory entry d644//offset h284//task0 d1
    0x00230e30, //memory entry d645//offset h285//task1 d0
    0x0e003ba1, //memory entry d646//offset h286//task2 d0
    0x00400000, //memory entry d647//offset h287//task2 d1
    0x00024801, //phase: SpTlcWriteWithPsEnable_Command2ndSetMSB memory entry d648//offset h288//phase4 d0
    0x00000107, //memory entry d649//offset h289//phase4 d1
    0x43010320, //memory entry d650//offset h28a//task0 d0
    0x00010020, //memory entry d651//offset h28b//task1 d0
    0x00000080, //memory entry d652//offset h28c//task1 d1
    0x00200c30, //memory entry d653//offset h28d//task2 d0
    0x00001210, //memory entry d654//offset h28e//task3 d0
    0x000128a0, //memory entry d655//offset h28f//task4 d0
    0x00000010, //memory entry d656//offset h290//task4 d1
    0x00002102, //phase: SpTlcWriteWithPsEnable_StatusWait_tProg memory entry d657//offset h291//phase5 d0
    0x0000d005, //memory entry d658//offset h292//phase5 d1
    0x00010320, //memory entry d659//offset h293//task0 d0
    0x00000078, //memory entry d660//offset h294//task0 d1
    0x00230e30, //memory entry d661//offset h295//task1 d0
    0x0e303ba1, //memory entry d662//offset h296//task2 d0
    0x01400000, //memory entry d663//offset h297//task2 d1

    //Operation: cMsMpTlcWriteWithPsEnable at Addr d664
    0x30000a50, //phase: MpTlcWriteWithPsEnable_Command1stSetLSB memory entry d664//offset h298//phase0 d0
    0x00000007, //memory entry d665//offset h299//phase0 d1
    0x41010320, //memory entry d666//offset h29a//task0 d0
    0x00010020, //memory entry d667//offset h29b//task1 d0
    0x00000080, //memory entry d668//offset h29c//task1 d1
    0x00200c30, //memory entry d669//offset h29d//task2 d0
    0x00001210, //memory entry d670//offset h29e//task3 d0
    0x000126a0, //memory entry d671//offset h29f//task4 d0
    0x00000011, //memory entry d672//offset h2a0//task4 d1
    0x00000282, //phase: MpTlcWriteWithPsEnable_DataCacheBusy1stSetLSB memory entry d673//offset h2a1//phase1 d0
    0x00004705, //memory entry d674//offset h2a2//phase1 d1
    0x00010320, //memory entry d675//offset h2a3//task0 d0
    0x00000078, //memory entry d676//offset h2a4//task0 d1
    0x00230e30, //memory entry d677//offset h2a5//task1 d0
    0x0e003ba1, //memory entry d678//offset h2a6//task2 d0
    0x00400000, //memory entry d679//offset h2a7//task2 d1
    0x10000a00, //phase: MpTlcWriteWithPsEnable_Command2ndSetLSB memory entry d680//offset h2a8//phase2 d0
    0x00000007, //memory entry d681//offset h2a9//phase2 d1
    0x41010320, //memory entry d682//offset h2aa//task0 d0
    0x00010020, //memory entry d683//offset h2ab//task1 d0
    0x00000080, //memory entry d684//offset h2ac//task1 d1
    0x00200c30, //memory entry d685//offset h2ad//task2 d0
    0x00001210, //memory entry d686//offset h2ae//task3 d0
    0x000126a0, //memory entry d687//offset h2af//task4 d0
    0x0000001a, //memory entry d688//offset h2b0//task4 d1
    0x00000202, //phase: MpTlcWriteWithPsEnable_DataCacheBusy2ndSetLSB memory entry d689//offset h2b1//phase3 d0
    0x00004705, //memory entry d690//offset h2b2//phase3 d1
    0x00010320, //memory entry d691//offset h2b3//task0 d0
    0x00000078, //memory entry d692//offset h2b4//task0 d1
    0x00230e30, //memory entry d693//offset h2b5//task1 d0
    0x0e003ba1, //memory entry d694//offset h2b6//task2 d0
    0x00400000, //memory entry d695//offset h2b7//task2 d1
    0x30000a50, //phase: MpTlcWriteWithPsEnable_Command1stSetCSB memory entry d696//offset h2b8//phase4 d0
    0x00000007, //memory entry d697//offset h2b9//phase4 d1
    0x42010320, //memory entry d698//offset h2ba//task0 d0
    0x00010020, //memory entry d699//offset h2bb//task1 d0
    0x00000080, //memory entry d700//offset h2bc//task1 d1
    0x00200c30, //memory entry d701//offset h2bd//task2 d0
    0x00001210, //memory entry d702//offset h2be//task3 d0
    0x000126a0, //memory entry d703//offset h2bf//task4 d0
    0x00000011, //memory entry d704//offset h2c0//task4 d1
    0x00000282, //phase: MpTlcWriteWithPsEnable_DataCacheBusy1stSetCSB memory entry d705//offset h2c1//phase5 d0
    0x00004705, //memory entry d706//offset h2c2//phase5 d1
    0x00010320, //memory entry d707//offset h2c3//task0 d0
    0x00000078, //memory entry d708//offset h2c4//task0 d1
    0x00230e30, //memory entry d709//offset h2c5//task1 d0
    0x0e003ba1, //memory entry d710//offset h2c6//task2 d0
    0x00400000, //memory entry d711//offset h2c7//task2 d1
    0x10000a00, //phase: MpTlcWriteWithPsEnable_Command2ndSetCSB memory entry d712//offset h2c8//phase6 d0
    0x00000007, //memory entry d713//offset h2c9//phase6 d1
    0x42010320, //memory entry d714//offset h2ca//task0 d0
    0x00010020, //memory entry d715//offset h2cb//task1 d0
    0x00000080, //memory entry d716//offset h2cc//task1 d1
    0x00200c30, //memory entry d717//offset h2cd//task2 d0
    0x00001210, //memory entry d718//offset h2ce//task3 d0
    0x000126a0, //memory entry d719//offset h2cf//task4 d0
    0x0000001a, //memory entry d720//offset h2d0//task4 d1
    0x00000202, //phase: MpTlcWriteWithPsEnable_DataCacheBusy2ndSetCSB memory entry d721//offset h2d1//phase7 d0
    0x00004705, //memory entry d722//offset h2d2//phase7 d1
    0x00010320, //memory entry d723//offset h2d3//task0 d0
    0x00000078, //memory entry d724//offset h2d4//task0 d1
    0x00230e30, //memory entry d725//offset h2d5//task1 d0
    0x0e003ba1, //memory entry d726//offset h2d6//task2 d0
    0x00400000, //memory entry d727//offset h2d7//task2 d1
    0x30000a50, //phase: MpTlcWriteWithPsEnable_Command1stSetMSB memory entry d728//offset h2d8//phase8 d0
    0x00000007, //memory entry d729//offset h2d9//phase8 d1
    0x43010320, //memory entry d730//offset h2da//task0 d0
    0x00010020, //memory entry d731//offset h2db//task1 d0
    0x00000080, //memory entry d732//offset h2dc//task1 d1
    0x00200c30, //memory entry d733//offset h2dd//task2 d0
    0x00001210, //memory entry d734//offset h2de//task3 d0
    0x000126a0, //memory entry d735//offset h2df//task4 d0
    0x00000011, //memory entry d736//offset h2e0//task4 d1
    0x00000282, //phase: MpTlcWriteWithPsEnable_DataCacheBusy1stSetMSB memory entry d737//offset h2e1//phase9 d0
    0x00004705, //memory entry d738//offset h2e2//phase9 d1
    0x00010320, //memory entry d739//offset h2e3//task0 d0
    0x00000078, //memory entry d740//offset h2e4//task0 d1
    0x00230e30, //memory entry d741//offset h2e5//task1 d0
    0x0e003ba1, //memory entry d742//offset h2e6//task2 d0
    0x00400000, //memory entry d743//offset h2e7//task2 d1
    0x10024801, //phase: MpTlcWriteWithPsEnable_Command2ndSetMSB memory entry d744//offset h2e8//phase10 d0
    0x0000c107, //memory entry d745//offset h2e9//phase10 d1
    0x43010320, //memory entry d746//offset h2ea//task0 d0
    0x00010020, //memory entry d747//offset h2eb//task1 d0
    0x00000080, //memory entry d748//offset h2ec//task1 d1
    0x00200c30, //memory entry d749//offset h2ed//task2 d0
    0x00001210, //memory entry d750//offset h2ee//task3 d0
    0x000126a0, //memory entry d751//offset h2ef//task4 d0
    0x00000010, //memory entry d752//offset h2f0//task4 d1
    0x300021c2, //phase: MpTlcWrite_StatusWait_tProg memory entry d753//offset h2f1//phase11 d0
    0x0000c705, //memory entry d754//offset h2f2//phase11 d1
    0x00010320, //memory entry d755//offset h2f3//task0 d0
    0x00000078, //memory entry d756//offset h2f4//task0 d1
    0x00230e30, //memory entry d757//offset h2f5//task1 d0
    0x0e103ba1, //memory entry d758//offset h2f6//task2 d0
    0x01400000, //memory entry d759//offset h2f7//task2 d1

    //Operation: cMsSpSlcErase at Addr d760
    0x20000001, //phase: SpSlcErase_CommandAndConfirm memory entry d760//offset h2f8//phase0 d0
    0x00000305, //memory entry d761//offset h2f9//phase0 d1
    0x00020320, //memory entry d762//offset h2fa//task0 d0
    0x000060a2, //memory entry d763//offset h2fb//task0 d1
    0x00230130, //memory entry d764//offset h2fc//task1 d0
    0x000128a0, //memory entry d765//offset h2fd//task2 d0
    0x000000d0, //memory entry d766//offset h2fe//task2 d1
    0x00002102, //phase: SpSlcErase_StatusWait_tErase memory entry d767//offset h2ff//phase1 d0
    0x0000d805, //memory entry d768//offset h300//phase1 d1
    0x00010320, //memory entry d769//offset h301//task0 d0
    0x00000078, //memory entry d770//offset h302//task0 d1
    0x00230e30, //memory entry d771//offset h303//task1 d0
    0x0e103ba1, //memory entry d772//offset h304//task2 d0
    0x04400000, //memory entry d773//offset h305//task2 d1

    //Operation: cMsSpTlcErase at Addr d774
    0x20000001, //phase: SpTlcErase_CommandAndConfirm memory entry d774//offset h306//phase0 d0
    0x00000305, //memory entry d775//offset h307//phase0 d1
    0x00010320, //memory entry d776//offset h308//task0 d0
    0x00000060, //memory entry d777//offset h309//task0 d1
    0x00230130, //memory entry d778//offset h30a//task1 d0
    0x000128a0, //memory entry d779//offset h30b//task2 d0
    0x000000d0, //memory entry d780//offset h30c//task2 d1
    0x00002102, //phase: SpTlcErase_StatusWait_tErase memory entry d781//offset h30d//phase1 d0
    0x0000d805, //memory entry d782//offset h30e//phase1 d1
    0x00010320, //memory entry d783//offset h30f//task0 d0
    0x00000078, //memory entry d784//offset h310//task0 d1
    0x00230e30, //memory entry d785//offset h311//task1 d0
    0x0e103ba1, //memory entry d786//offset h312//task2 d0
    0x01400000, //memory entry d787//offset h313//task2 d1

    //Operation: cMsMpSlcErase at Addr d788
    0x00000400, //phase: MpSlcErase_Prefix_Command memory entry d788//offset h314//phase0 d0
    0x00000002, //memory entry d789//offset h315//phase0 d1
    0x000122a0, //memory entry d790//offset h316//task0 d0
    0x000000a2, //memory entry d791//offset h317//task0 d1
    0x300004c0, //phase: MpSlcErase_Command memory entry d792//offset h318//phase1 d0
    0x00000003, //memory entry d793//offset h319//phase1 d1
    0x00010320, //memory entry d794//offset h31a//task0 d0
    0x00000060, //memory entry d795//offset h31b//task0 d1
    0x002301b0, //memory entry d796//offset h31c//task1 d0
    0x00002001, //phase: MpSlcErase_Confirm memory entry d797//offset h31d//phase2 d0
    0x00004302, //memory entry d798//offset h31e//phase2 d1
    0x000128a0, //memory entry d799//offset h31f//task0 d0
    0x000000d0, //memory entry d800//offset h320//task0 d1
    0x300021c2, //phase: MpSlcErase_StatusWait_tErase memory entry d801//offset h321//phase3 d0
    0x0000d805, //memory entry d802//offset h322//phase3 d1
    0x00010320, //memory entry d803//offset h323//task0 d0
    0x00000078, //memory entry d804//offset h324//task0 d1
    0x00230e30, //memory entry d805//offset h325//task1 d0
    0x0e103ba1, //memory entry d806//offset h326//task2 d0
    0x04400000, //memory entry d807//offset h327//task2 d1

    //Operation: cMsMpTlcErase at Addr d808
    0x300004c0, //phase: MpTlcErase_Command memory entry d808//offset h328//phase0 d0
    0x00000003, //memory entry d809//offset h329//phase0 d1
    0x00010320, //memory entry d810//offset h32a//task0 d0
    0x00000060, //memory entry d811//offset h32b//task0 d1
    0x002301b0, //memory entry d812//offset h32c//task1 d0
    0x00002001, //phase: MpTlcErase_Confirm memory entry d813//offset h32d//phase1 d0
    0x00004302, //memory entry d814//offset h32e//phase1 d1
    0x000128a0, //memory entry d815//offset h32f//task0 d0
    0x000000d0, //memory entry d816//offset h330//task0 d1
    0x300021c2, //phase: MpTlcErase_StatusWait_tErase memory entry d817//offset h331//phase2 d0
    0x0000d305, //memory entry d818//offset h332//phase2 d1
    0x00010320, //memory entry d819//offset h333//task0 d0
    0x00000078, //memory entry d820//offset h334//task0 d1
    0x00230e30, //memory entry d821//offset h335//task1 d0
    0x0e103ba1, //memory entry d822//offset h336//task2 d0
    0x01400000, //memory entry d823//offset h337//task2 d1

    //Operation: cMsSpTlcEraseWithEsEnable at Addr d824
    0x20024001, //phase: SpTlcEraseWithEsEnable_Command memory entry d824//offset h338//phase0 d0
    0x00000305, //memory entry d825//offset h339//phase0 d1
    0x00010320, //memory entry d826//offset h33a//task0 d0
    0x00000060, //memory entry d827//offset h33b//task0 d1
    0x00230130, //memory entry d828//offset h33c//task1 d0
    0x000128a0, //memory entry d829//offset h33d//task2 d0
    0x000000d0, //memory entry d830//offset h33e//task2 d1
    0x00002102, //phase: SpTlcEraseWithEsEnable_StatusWait_tErase memory entry d831//offset h33f//phase1 d0
    0x0000d805, //memory entry d832//offset h340//phase1 d1
    0x00010320, //memory entry d833//offset h341//task0 d0
    0x00000078, //memory entry d834//offset h342//task0 d1
    0x00230e30, //memory entry d835//offset h343//task1 d0
    0x0e103ba1, //memory entry d836//offset h344//task2 d0
    0x01400000, //memory entry d837//offset h345//task2 d1

    //Operation: cMsMpTlcEraseWithEsEnable at Addr d838
    0x300004c0, //phase: MpTlcEraseWithEsEnable_Command1stSet memory entry d838//offset h346//phase0 d0
    0x00000003, //memory entry d839//offset h347//phase0 d1
    0x00010320, //memory entry d840//offset h348//task0 d0
    0x00000060, //memory entry d841//offset h349//task0 d1
    0x002301b0, //memory entry d842//offset h34a//task1 d0
    0x00024001, //phase: MpTlcEraseWithEsEnable_Command2ndSet memory entry d843//offset h34b//phase1 d0
    0x0000c302, //memory entry d844//offset h34c//phase1 d1
    0x000126a0, //memory entry d845//offset h34d//task0 d0
    0x000000d0, //memory entry d846//offset h34e//task0 d1
    0x300021c2, //phase: MpTlcEraseWithEsEnable_StatusWait_tErase memory entry d847//offset h34f//phase2 d0
    0x0000d805, //memory entry d848//offset h350//phase2 d1
    0x00010320, //memory entry d849//offset h351//task0 d0
    0x00000078, //memory entry d850//offset h352//task0 d1
    0x00230e30, //memory entry d851//offset h353//task1 d0
    0x0e103ba1, //memory entry d852//offset h354//task2 d0
    0x01400000, //memory entry d853//offset h355//task2 d1

    //Operation: cMsSpSlcEraseWithEsEnable at Addr d854
    0x20020001, //phase: SpSlcEraseWithEsEnable_Command memory entry d854//offset h356//phase0 d0
    0x00000305, //memory entry d855//offset h357//phase0 d1
    0x00020320, //memory entry d856//offset h358//task0 d0
    0x000060a2, //memory entry d857//offset h359//task0 d1
    0x00230130, //memory entry d858//offset h35a//task1 d0
    0x000128a0, //memory entry d859//offset h35b//task2 d0
    0x000000d0, //memory entry d860//offset h35c//task2 d1
    0x00002102, //phase: SpSlcEraseWithEsEnable_StatusWait_tErase memory entry d861//offset h35d//phase1 d0
    0x0000d805, //memory entry d862//offset h35e//phase1 d1
    0x00010320, //memory entry d863//offset h35f//task0 d0
    0x00000078, //memory entry d864//offset h360//task0 d1
    0x00230e30, //memory entry d865//offset h361//task1 d0
    0x0e103ba1, //memory entry d866//offset h362//task2 d0
    0x04400000, //memory entry d867//offset h363//task2 d1

    //Operation: cMsMpSlcEraseWithEsEnable at Addr d868
    0x00000400, //phase: MpSlcErase_Prefix_CommandWithEsEnable memory entry d868//offset h364//phase0 d0
    0x00000002, //memory entry d869//offset h365//phase0 d1
    0x000122a0, //memory entry d870//offset h366//task0 d0
    0x000000a2, //memory entry d871//offset h367//task0 d1
    0x300004c0, //phase: MpSlcErase_CommandWithEsEnable memory entry d872//offset h368//phase1 d0
    0x00000003, //memory entry d873//offset h369//phase1 d1
    0x00010320, //memory entry d874//offset h36a//task0 d0
    0x00000060, //memory entry d875//offset h36b//task0 d1
    0x002301b0, //memory entry d876//offset h36c//task1 d0
    0x00022001, //phase: MpSlcErase_ConfirmWithEsEnable memory entry d877//offset h36d//phase2 d0
    0x00004302, //memory entry d878//offset h36e//phase2 d1
    0x000128a0, //memory entry d879//offset h36f//task0 d0
    0x000000d0, //memory entry d880//offset h370//task0 d1
    0x300021c2, //phase: MpSlcErase_StatusWait_tEraseWithEsEnable memory entry d881//offset h371//phase3 d0
    0x0000d805, //memory entry d882//offset h372//phase3 d1
    0x00010320, //memory entry d883//offset h373//task0 d0
    0x00000078, //memory entry d884//offset h374//task0 d1
    0x00230e30, //memory entry d885//offset h375//task1 d0
    0x0e103ba1, //memory entry d886//offset h376//task2 d0
    0x04400000, //memory entry d887//offset h377//task2 d1

    //Operation: cMsProgramSuspendLun0 at Addr d888
    0x00000001, //phase: ProgramSuspendLun0_SuspendCommand memory entry d888//offset h378//phase0 d0
    0x00005304, //memory entry d889//offset h379//phase0 d1
    0x00010320, //memory entry d890//offset h37a//task0 d0
    0x000000f1, //memory entry d891//offset h37b//task0 d1
    0x000126a0, //memory entry d892//offset h37c//task1 d0
    0x000000a7, //memory entry d893//offset h37d//task1 d1
    0x00000102, //phase: ProgramSuspendLun0_StatusWait memory entry d894//offset h37e//phase1 d0
    0x0000c704, //memory entry d895//offset h37f//phase1 d1
    0x00010620, //memory entry d896//offset h380//task0 d0
    0x000000f1, //memory entry d897//offset h381//task0 d1
    0x0e303ba1, //memory entry d898//offset h382//task1 d0
    0x20400000, //memory entry d899//offset h383//task1 d1

    //Operation: cMsProgramSuspendLun1 at Addr d900
    0x00000001, //phase: ProgramSuspendLun1_SuspendCommand memory entry d900//offset h384//phase0 d0
    0x00005304, //memory entry d901//offset h385//phase0 d1
    0x00010320, //memory entry d902//offset h386//task0 d0
    0x000000f2, //memory entry d903//offset h387//task0 d1
    0x000126a0, //memory entry d904//offset h388//task1 d0
    0x000000a7, //memory entry d905//offset h389//task1 d1
    0x00000102, //phase: ProgramSuspendLun1_StatusWait memory entry d906//offset h38a//phase1 d0
    0x0000c704, //memory entry d907//offset h38b//phase1 d1
    0x00010620, //memory entry d908//offset h38c//task0 d0
    0x000000f2, //memory entry d909//offset h38d//task0 d1
    0x0e303ba1, //memory entry d910//offset h38e//task1 d0
    0x20400000, //memory entry d911//offset h38f//task1 d1

    //Operation: cMsProgramSuspendLun2 at Addr d912
    0x00000001, //phase: ProgramSuspendLun2_SuspendCommand memory entry d912//offset h390//phase0 d0
    0x00005304, //memory entry d913//offset h391//phase0 d1
    0x00010320, //memory entry d914//offset h392//task0 d0
    0x000000f3, //memory entry d915//offset h393//task0 d1
    0x000126a0, //memory entry d916//offset h394//task1 d0
    0x000000a7, //memory entry d917//offset h395//task1 d1
    0x00000102, //phase: ProgramSuspendLun2_StatusWait memory entry d918//offset h396//phase1 d0
    0x0000c704, //memory entry d919//offset h397//phase1 d1
    0x00010620, //memory entry d920//offset h398//task0 d0
    0x000000f3, //memory entry d921//offset h399//task0 d1
    0x0e303ba1, //memory entry d922//offset h39a//task1 d0
    0x20400000, //memory entry d923//offset h39b//task1 d1

    //Operation: cMsProgramSuspendLun3 at Addr d924
    0x00000001, //phase: ProgramSuspendLun3_SuspendCommand memory entry d924//offset h39c//phase0 d0
    0x00005304, //memory entry d925//offset h39d//phase0 d1
    0x00010320, //memory entry d926//offset h39e//task0 d0
    0x000000f4, //memory entry d927//offset h39f//task0 d1
    0x000126a0, //memory entry d928//offset h3a0//task1 d0
    0x000000a7, //memory entry d929//offset h3a1//task1 d1
    0x00000102, //phase: ProgramSuspendLun3_StatusWait memory entry d930//offset h3a2//phase1 d0
    0x0000c704, //memory entry d931//offset h3a3//phase1 d1
    0x00010620, //memory entry d932//offset h3a4//task0 d0
    0x000000f4, //memory entry d933//offset h3a5//task0 d1
    0x0e303ba1, //memory entry d934//offset h3a6//task1 d0
    0x20400000, //memory entry d935//offset h3a7//task1 d1

    //Operation: cMsProgramResumeLun0 at Addr d936
    0x00000100, //phase: ProgramResumeLun0_ResumeCommand memory entry d936//offset h3a8//phase0 d0
    0x00000004, //memory entry d937//offset h3a9//phase0 d1
    0x00010320, //memory entry d938//offset h3aa//task0 d0
    0x000000f1, //memory entry d939//offset h3ab//task0 d1
    0x000126a0, //memory entry d940//offset h3ac//task1 d0
    0x00000048, //memory entry d941//offset h3ad//task1 d1

    //Operation: cMsProgramResumeLun1 at Addr d942
    0x00000100, //phase: ProgramResumeLun1_ResumeCommand memory entry d942//offset h3ae//phase0 d0
    0x00000004, //memory entry d943//offset h3af//phase0 d1
    0x00010320, //memory entry d944//offset h3b0//task0 d0
    0x000000f2, //memory entry d945//offset h3b1//task0 d1
    0x000126a0, //memory entry d946//offset h3b2//task1 d0
    0x00000048, //memory entry d947//offset h3b3//task1 d1

    //Operation: cMsProgramResumeLun2 at Addr d948
    0x00000100, //phase: ProgramResumeLun2_ResumeCommand memory entry d948//offset h3b4//phase0 d0
    0x00000004, //memory entry d949//offset h3b5//phase0 d1
    0x00010320, //memory entry d950//offset h3b6//task0 d0
    0x000000f3, //memory entry d951//offset h3b7//task0 d1
    0x000126a0, //memory entry d952//offset h3b8//task1 d0
    0x00000048, //memory entry d953//offset h3b9//task1 d1

    //Operation: cMsProgramResumeLun3 at Addr d954
    0x00000100, //phase: ProgramResumeLun3_ResumeCommand memory entry d954//offset h3ba//phase0 d0
    0x00000004, //memory entry d955//offset h3bb//phase0 d1
    0x00010320, //memory entry d956//offset h3bc//task0 d0
    0x000000f4, //memory entry d957//offset h3bd//task0 d1
    0x000126a0, //memory entry d958//offset h3be//task1 d0
    0x00000048, //memory entry d959//offset h3bf//task1 d1

    //Operation: cMsEraseSuspend at Addr d960
    0x00000401, //phase: EraseSuspend_SuspendCommand memory entry d960//offset h3c0//phase0 d0
    0x00001303, //memory entry d961//offset h3c1//phase0 d1
    0x00010320, //memory entry d962//offset h3c2//task0 d0
    0x000000fa, //memory entry d963//offset h3c3//task0 d1
    0x00230eb0, //memory entry d964//offset h3c4//task1 d0
    0x00002102, //phase: EraseSuspend_SuspendStatusCheck memory entry d965//offset h3c5//phase1 d0
    0x00004805, //memory entry d966//offset h3c6//phase1 d1
    0x00010320, //memory entry d967//offset h3c7//task0 d0
    0x00000078, //memory entry d968//offset h3c8//task0 d1
    0x00230e30, //memory entry d969//offset h3c9//task1 d0
    0x0e003ba1, //memory entry d970//offset h3ca//task2 d0
    0x00400000, //memory entry d971//offset h3cb//task2 d1

    //Operation: cMsSpSlcEraseResume at Addr d972
    0x00000400, //phase: SpSlcEraseResume_ResumeCommand memory entry d972//offset h3cc//phase0 d0
    0x00000002, //memory entry d973//offset h3cd//phase0 d1
    0x000203a0, //memory entry d974//offset h3ce//task0 d0
    0x0000a227, //memory entry d975//offset h3cf//task0 d1
    0x20000400, //phase: SpSlcEraseResume_Erase1stSet memory entry d976//offset h3d0//phase1 d0
    0x00000003, //memory entry d977//offset h3d1//phase1 d1
    0x00010020, //memory entry d978//offset h3d2//task0 d0
    0x00000060, //memory entry d979//offset h3d3//task0 d1
    0x002301b0, //memory entry d980//offset h3d4//task1 d0
    0x00000100, //phase: SpSlcEraseResume_Erase2ndSet memory entry d981//offset h3d5//phase2 d0
    0x00000002, //memory entry d982//offset h3d6//phase2 d1
    0x000128a0, //memory entry d983//offset h3d7//task0 d0
    0x000000d0, //memory entry d984//offset h3d8//task0 d1

    //Operation: cMsMpSlcEraseResume at Addr d985
    0x00000400, //phase: MpSlcEraseResume_ResumeCommand memory entry d985//offset h3d9//phase0 d0
    0x00000002, //memory entry d986//offset h3da//phase0 d1
    0x000203a0, //memory entry d987//offset h3db//task0 d0
    0x0000a227, //memory entry d988//offset h3dc//task0 d1
    0x300004c0, //phase: MpSlcEraseResume_Erase1stSet memory entry d989//offset h3dd//phase1 d0
    0x00000003, //memory entry d990//offset h3de//phase1 d1
    0x00010020, //memory entry d991//offset h3df//task0 d0
    0x00000060, //memory entry d992//offset h3e0//task0 d1
    0x002301b0, //memory entry d993//offset h3e1//task1 d0
    0x00000100, //phase: MpSlcEraseResume_Erase2ndSet memory entry d994//offset h3e2//phase2 d0
    0x00000002, //memory entry d995//offset h3e3//phase2 d1
    0x000128a0, //memory entry d996//offset h3e4//task0 d0
    0x000000d0, //memory entry d997//offset h3e5//task0 d1

    //Operation: cMsSpTlcEraseResume at Addr d998
    0x00000400, //phase: SpTlcEraseResume_ResumeCommand memory entry d998//offset h3e6//phase0 d0
    0x00000002, //memory entry d999//offset h3e7//phase0 d1
    0x000103a0, //memory entry d1000//offset h3e8//task0 d0
    0x00000027, //memory entry d1001//offset h3e9//task0 d1
    0x20000400, //phase: SpTlcEraseResume_Erase1stSet memory entry d1002//offset h3ea//phase1 d0
    0x00000003, //memory entry d1003//offset h3eb//phase1 d1
    0x00010020, //memory entry d1004//offset h3ec//task0 d0
    0x00000060, //memory entry d1005//offset h3ed//task0 d1
    0x002301b0, //memory entry d1006//offset h3ee//task1 d0
    0x00000100, //phase: SpTlcEraseResume_Erase2ndSet memory entry d1007//offset h3ef//phase2 d0
    0x00000002, //memory entry d1008//offset h3f0//phase2 d1
    0x000128a0, //memory entry d1009//offset h3f1//task0 d0
    0x000000d0, //memory entry d1010//offset h3f2//task0 d1

    //Operation: cMsMpTlcEraseResume at Addr d1011
    0x00000400, //phase: MpTlcEraseResume_ResumeCommand memory entry d1011//offset h3f3//phase0 d0
    0x00000002, //memory entry d1012//offset h3f4//phase0 d1
    0x000103a0, //memory entry d1013//offset h3f5//task0 d0
    0x00000027, //memory entry d1014//offset h3f6//task0 d1
    0x300004c0, //phase: MpTlcEraseResume_Erase1stSet memory entry d1015//offset h3f7//phase1 d0
    0x00000003, //memory entry d1016//offset h3f8//phase1 d1
    0x00010020, //memory entry d1017//offset h3f9//task0 d0
    0x00000060, //memory entry d1018//offset h3fa//task0 d1
    0x002301b0, //memory entry d1019//offset h3fb//task1 d0
    0x00000100, //phase: MpTlcEraseResume_Erase2ndSet memory entry d1020//offset h3fc//phase2 d0
    0x00000002, //memory entry d1021//offset h3fd//phase2 d1
    0x000126a0, //memory entry d1022//offset h3fe//task0 d0
    0x000000d0, //memory entry d1023//offset h3ff//task0 d1

    //Operation: cMsNoBusySetFeatureByLUN at Addr d1024
    0x20000000, //phase: NoBusySetFeature_Command0 memory entry d1024//offset h400//phase0 d0
    0x00000009, //memory entry d1025//offset h401//phase0 d1
    0x00020320, //memory entry d1026//offset h402//task0 d0
    0x0000c55c, //memory entry d1027//offset h403//task0 d1
    0x003e0030, //memory entry d1028//offset h404//task1 d0
    0x00010020, //memory entry d1029//offset h405//task2 d0
    0x00000056, //memory entry d1030//offset h406//task2 d1
    0x00010e20, //memory entry d1031//offset h407//task3 d0
    0x00000000, //memory entry d1032//offset h408//task3 d1
    0x000141a0, //memory entry d1033//offset h409//task4 d0
    0x00000001, //memory entry d1034//offset h40a//task4 d1
    0x00000000, //phase: NoBusySetFeature_Command1 memory entry d1035//offset h40b//phase1 d0
    0x00000007, //memory entry d1036//offset h40c//phase1 d1
    0x003e0330, //memory entry d1037//offset h40d//task0 d0
    0x00010020, //memory entry d1038//offset h40e//task1 d0
    0x00000056, //memory entry d1039//offset h40f//task1 d1
    0x00010e20, //memory entry d1040//offset h410//task2 d0
    0x00000003, //memory entry d1041//offset h411//task2 d1
    0x000141a0, //memory entry d1042//offset h412//task3 d0
    0x00000010, //memory entry d1043//offset h413//task3 d1
    0x00000000, //phase: NoBusySetFeature_Command2 memory entry d1044//offset h414//phase2 d0
    0x0000000a, //memory entry d1045//offset h415//phase2 d1
    0x00010320, //memory entry d1046//offset h416//task0 d0
    0x00000056, //memory entry d1047//offset h417//task0 d1
    0x00020120, //memory entry d1048//offset h418//task1 d0
    0x00000601, //memory entry d1049//offset h419//task1 d1
    0x00010020, //memory entry d1050//offset h41a//task2 d0
    0x00000056, //memory entry d1051//offset h41b//task2 d1
    0x00010e20, //memory entry d1052//offset h41c//task3 d0
    0x000000ff, //memory entry d1053//offset h41d//task3 d1
    0x000141a0, //memory entry d1054//offset h41e//task4 d0
    0x00000001, //memory entry d1055//offset h41f//task4 d1
    0x00000000, //phase: NoBusySetFeature_Command3 memory entry d1056//offset h420//phase3 d0
    0x00000006, //memory entry d1057//offset h421//phase3 d1
    0x00010320, //memory entry d1058//offset h422//task0 d0
    0x00000000, //memory entry d1059//offset h423//task0 d1
    0x00010120, //memory entry d1060//offset h424//task1 d0
    0x00000078, //memory entry d1061//offset h425//task1 d1
    0x00010aa0, //memory entry d1062//offset h426//task2 d0
    0x000000ea, //memory entry d1063//offset h427//task2 d1
    0x00000000, //phase: NoBusySetFeature_Command4 memory entry d1064//offset h428//phase4 d0
    0x00000006, //memory entry d1065//offset h429//phase4 d1
    0x00010320, //memory entry d1066//offset h42a//task0 d0
    0x00000057, //memory entry d1067//offset h42b//task0 d1
    0x00010e20, //memory entry d1068//offset h42c//task1 d0
    0x00000078, //memory entry d1069//offset h42d//task1 d1
    0x000141a0, //memory entry d1070//offset h42e//task2 d0
    0x00000010, //memory entry d1071//offset h42f//task2 d1
    0x00000000, //phase: NoBusySetFeature_Command5 memory entry d1072//offset h430//phase5 d0
    0x00000007, //memory entry d1073//offset h431//phase5 d1
    0x003e0330, //memory entry d1074//offset h432//task0 d0
    0x00010020, //memory entry d1075//offset h433//task1 d0
    0x00000056, //memory entry d1076//offset h434//task1 d1
    0x00010e20, //memory entry d1077//offset h435//task2 d0
    0x000000ff, //memory entry d1078//offset h436//task2 d1
    0x000141a0, //memory entry d1079//offset h437//task3 d0
    0x00000000, //memory entry d1080//offset h438//task3 d1
    0x00000000, //phase: NoBusySetFeature_Command6 memory entry d1081//offset h439//phase6 d0
    0x00000006, //memory entry d1082//offset h43a//phase6 d1
    0x00010320, //memory entry d1083//offset h43b//task0 d0
    0x00000056, //memory entry d1084//offset h43c//task0 d1
    0x00010e20, //memory entry d1085//offset h43d//task1 d0
    0x00000003, //memory entry d1086//offset h43e//task1 d1
    0x000141a0, //memory entry d1087//offset h43f//task2 d0
    0x00000000, //memory entry d1088//offset h440//task2 d1
    0x00000000, //phase: NoBusySetFeature_Command7 memory entry d1089//offset h441//phase7 d0
    0x00000006, //memory entry d1090//offset h442//phase7 d1
    0x00010320, //memory entry d1091//offset h443//task0 d0
    0x00000056, //memory entry d1092//offset h444//task0 d1
    0x00010e20, //memory entry d1093//offset h445//task1 d0
    0x00000001, //memory entry d1094//offset h446//task1 d1
    0x000141a0, //memory entry d1095//offset h447//task2 d0
    0x00000000, //memory entry d1096//offset h448//task2 d1
    0x00000001, //phase: NoBusySetFeature_Command8 memory entry d1097//offset h449//phase8 d0
    0x00000002, //memory entry d1098//offset h44a//phase8 d1
    0x000122a0, //memory entry d1099//offset h44b//task0 d0
    0x000000ff, //memory entry d1100//offset h44c//task0 d1
    0x00000100, //phase: NoBusySetFeature_Wait memory entry d1101//offset h44d//phase9 d0
    0x00000001, //memory entry d1102//offset h44e//phase9 d1
    0x03e80282, //memory entry d1103//offset h44f//task0 d0

    //Operation: cMsReadRetryTlcSSR at Addr d1104
    0x20000401, //phase: ReadRetryTlcSSR_ParameterSet memory entry d1104//offset h450//phase0 d0
    0x00000605, //memory entry d1105//offset h451//phase0 d1
    0x00010320, //memory entry d1106//offset h452//task0 d0
    0x000000d5, //memory entry d1107//offset h453//task0 d1
    0x00000c40, //memory entry d1108//offset h454//task1 d0
    0x81010c20, //memory entry d1109//offset h455//task2 d0
    0x840441a0, //memory entry d1110//offset h456//task3 d0
    0x00002402, //phase: ReadRetryTlcSSR_SetfeatureStatusCheck memory entry d1111//offset h457//phase1 d0
    0x00004605, //memory entry d1112//offset h458//phase1 d1
    0x00010320, //memory entry d1113//offset h459//task0 d0
    0x00000078, //memory entry d1114//offset h45a//task0 d1
    0x00230e30, //memory entry d1115//offset h45b//task1 d0
    0x0e003ba1, //memory entry d1116//offset h45c//task2 d0
    0x00400000, //memory entry d1117//offset h45d//task2 d1
    0x20000401, //phase: ReadRetryTlcSSR_ReadRetry memory entry d1118//offset h45e//phase2 d0
    0x00000208, //memory entry d1119//offset h45f//phase2 d1
    0x00010320, //memory entry d1120//offset h460//task0 d0
    0x000000c9, //memory entry d1121//offset h461//task0 d1
    0x82010120, //memory entry d1122//offset h462//task1 d0
    0x00010020, //memory entry d1123//offset h463//task2 d0
    0x00000000, //memory entry d1124//offset h464//task2 d1
    0x00200130, //memory entry d1125//offset h465//task3 d0
    0x000128a0, //memory entry d1126//offset h466//task4 d0
    0x00000030, //memory entry d1127//offset h467//task4 d1
    0x00002402, //phase: ReadRetryTlcSSR_StatusCheck_tRead memory entry d1128//offset h468//phase3 d0
    0x00004205, //memory entry d1129//offset h469//phase3 d1
    0x00010320, //memory entry d1130//offset h46a//task0 d0
    0x00000078, //memory entry d1131//offset h46b//task0 d1
    0x00230e30, //memory entry d1132//offset h46c//task1 d0
    0x0e003ba1, //memory entry d1133//offset h46d//task2 d0
    0x00400000, //memory entry d1134//offset h46e//task2 d1
    0x00000c00, //phase: ReadRetryTlcSSR_DataIn memory entry d1135//offset h46f//phase4 d0
    0x00000006, //memory entry d1136//offset h470//phase4 d1
    0x00010320, //memory entry d1137//offset h471//task0 d0
    0x00000005, //memory entry d1138//offset h472//task0 d1
    0x00200130, //memory entry d1139//offset h473//task1 d0
    0x00010a20, //memory entry d1140//offset h474//task2 d0
    0x000000e0, //memory entry d1141//offset h475//task2 d1
    0x00003091, //memory entry d1142//offset h476//task3 d0
    0x20000401, //phase: ReadRetryTlcSSR_TerminateReadRetry memory entry d1143//offset h477//phase5 d0
    0x00000606, //memory entry d1144//offset h478//phase5 d1
    0x00010320, //memory entry d1145//offset h479//task0 d0
    0x000000d5, //memory entry d1146//offset h47a//task0 d1
    0x00000c40, //memory entry d1147//offset h47b//task1 d0
    0x81010c20, //memory entry d1148//offset h47c//task2 d0
    0x000441a0, //memory entry d1149//offset h47d//task3 d0
    0x00000000, //memory entry d1150//offset h47e//task3 d1
    0x00002102, //phase: ReadRetryTlcSSR_TerminateStatusCheck memory entry d1151//offset h47f//phase6 d0
    0x00004605, //memory entry d1152//offset h480//phase6 d1
    0x00010320, //memory entry d1153//offset h481//task0 d0
    0x00000078, //memory entry d1154//offset h482//task0 d1
    0x00230e30, //memory entry d1155//offset h483//task1 d0
    0x0e003ba1, //memory entry d1156//offset h484//task2 d0
    0x00400000, //memory entry d1157//offset h485//task2 d1

    //Operation: cMsReadRetryDlaTlcOneDesc at Addr d1158
    0x20000400, //phase: ReadRetryDlaTlcOneDesc_ParameterSet memory entry d1158//offset h486//phase0 d0
    0x00000005, //memory entry d1159//offset h487//phase0 d1
    0x00010320, //memory entry d1160//offset h488//task0 d0
    0x000000d5, //memory entry d1161//offset h489//task0 d1
    0x00000140, //memory entry d1162//offset h48a//task1 d0
    0x81010c20, //memory entry d1163//offset h48b//task2 d0
    0x820459a0, //memory entry d1164//offset h48c//task3 d0
    0x20000001, //phase: ReadRetryDlaTlcOneDesc_ReadRetry memory entry d1165//offset h48d//phase1 d0
    0x00000208, //memory entry d1166//offset h48e//phase1 d1
    0x00010320, //memory entry d1167//offset h48f//task0 d0
    0x00000026, //memory entry d1168//offset h490//task0 d1
    0x40010020, //memory entry d1169//offset h491//task1 d0
    0x00010020, //memory entry d1170//offset h492//task2 d0
    0x00000000, //memory entry d1171//offset h493//task2 d1
    0x00200130, //memory entry d1172//offset h494//task3 d0
    0x000128a0, //memory entry d1173//offset h495//task4 d0
    0x00000030, //memory entry d1174//offset h496//task4 d1
    0x00002002, //phase: ReadRetryDlaTlcOneDesc_StatusCheck_tRead memory entry d1175//offset h497//phase2 d0
    0x00004705, //memory entry d1176//offset h498//phase2 d1
    0x00010320, //memory entry d1177//offset h499//task0 d0
    0x00000078, //memory entry d1178//offset h49a//task0 d1
    0x00230e30, //memory entry d1179//offset h49b//task1 d0
    0x0e003ba1, //memory entry d1180//offset h49c//task2 d0
    0x00400000, //memory entry d1181//offset h49d//task2 d1
    0x00000c00, //phase: ReadRetryDlaTlcOneDesc_DataIn memory entry d1182//offset h49e//phase3 d0
    0x00000006, //memory entry d1183//offset h49f//phase3 d1
    0x00010320, //memory entry d1184//offset h4a0//task0 d0
    0x00000005, //memory entry d1185//offset h4a1//task0 d1
    0x00200130, //memory entry d1186//offset h4a2//task1 d0
    0x00010a20, //memory entry d1187//offset h4a3//task2 d0
    0x000000e0, //memory entry d1188//offset h4a4//task2 d1
    0x00003091, //memory entry d1189//offset h4a5//task3 d0
    0x20000100, //phase: ReadRetryDlaTlcOneDesc_TerminateReadRetry memory entry d1190//offset h4a6//phase4 d0
    0x00000006, //memory entry d1191//offset h4a7//phase4 d1
    0x00010320, //memory entry d1192//offset h4a8//task0 d0
    0x000000d5, //memory entry d1193//offset h4a9//task0 d1
    0x00000140, //memory entry d1194//offset h4aa//task1 d0
    0x81010c20, //memory entry d1195//offset h4ab//task2 d0
    0x000459a0, //memory entry d1196//offset h4ac//task3 d0
    0x00000000, //memory entry d1197//offset h4ad//task3 d1

    //Operation: cMsFastIBBScan at Addr d1198
    0xa0000001, //phase: FastIBBScan_Command0 memory entry d1198//offset h4ae//phase0 d0
    0x00000206, //memory entry d1199//offset h4af//phase0 d1
    0x00014920, //memory entry d1200//offset h4b0//task0 d0
    0x00000061, //memory entry d1201//offset h4b1//task0 d1
    0x00014920, //memory entry d1202//offset h4b2//task1 d0
    0x00000040, //memory entry d1203//offset h4b3//task1 d1
    0x000149a0, //memory entry d1204//offset h4b4//task2 d0
    0x0000008f, //memory entry d1205//offset h4b5//task2 d1
    0xa0000001, //phase: FastIBBScan_Command1 memory entry d1206//offset h4b6//phase1 d0
    0x00000206, //memory entry d1207//offset h4b7//phase1 d1
    0x00014920, //memory entry d1208//offset h4b8//task0 d0
    0x00000055, //memory entry d1209//offset h4b9//task0 d1
    0x00010c20, //memory entry d1210//offset h4ba//task1 d0
    0x000000ff, //memory entry d1211//offset h4bb//task1 d1
    0x00014da0, //memory entry d1212//offset h4bc//task2 d0
    0x00000000, //memory entry d1213//offset h4bd//task2 d1
    0xa0000001, //phase: FastIBBScan_Command2 memory entry d1214//offset h4be//phase2 d0
    0x00000206, //memory entry d1215//offset h4bf//phase2 d1
    0x00014920, //memory entry d1216//offset h4c0//task0 d0
    0x00000055, //memory entry d1217//offset h4c1//task0 d1
    0x00010c20, //memory entry d1218//offset h4c2//task1 d0
    0x00000000, //memory entry d1219//offset h4c3//task1 d1
    0x00014da0, //memory entry d1220//offset h4c4//task2 d0
    0x00000001, //memory entry d1221//offset h4c5//task2 d1
    0xa0000001, //phase: FastIBBScan_Command3 memory entry d1222//offset h4c6//phase3 d0
    0x00000206, //memory entry d1223//offset h4c7//phase3 d1
    0x00014920, //memory entry d1224//offset h4c8//task0 d0
    0x00000055, //memory entry d1225//offset h4c9//task0 d1
    0x00010c20, //memory entry d1226//offset h4ca//task1 d0
    0x00000001, //memory entry d1227//offset h4cb//task1 d1
    0x00014da0, //memory entry d1228//offset h4cc//task2 d0
    0x00000000, //memory entry d1229//offset h4cd//task2 d1
    0xa0000001, //phase: FastIBBScan_Command4 memory entry d1230//offset h4ce//phase4 d0
    0x00000202, //memory entry d1231//offset h4cf//phase4 d1
    0x000149a0, //memory entry d1232//offset h4d0//task0 d0
    0x000000bb, //memory entry d1233//offset h4d1//task0 d1
    0xa0000001, //phase: FastIBBScan_Command5 memory entry d1234//offset h4d2//phase5 d0
    0x00000202, //memory entry d1235//offset h4d3//phase5 d1
    0x000149a0, //memory entry d1236//offset h4d4//task0 d0
    0x0000002a, //memory entry d1237//offset h4d5//task0 d1
    0xa0000001, //phase: FastIBBScan_Command6 memory entry d1238//offset h4d6//phase6 d0
    0x00000206, //memory entry d1239//offset h4d7//phase6 d1
    0x00014920, //memory entry d1240//offset h4d8//task0 d0
    0x00000055, //memory entry d1241//offset h4d9//task0 d1
    0x00010c20, //memory entry d1242//offset h4da//task1 d0
    0x00000001, //memory entry d1243//offset h4db//task1 d1
    0x00014da0, //memory entry d1244//offset h4dc//task2 d0
    0x00000018, //memory entry d1245//offset h4dd//task2 d1
    0xa0000101, //phase: FastIBBScan_Command7 memory entry d1246//offset h4de//phase7 d0
    0x00000203, //memory entry d1247//offset h4df//phase7 d1
    0x00014920, //memory entry d1248//offset h4e0//task0 d0
    0x00000000, //memory entry d1249//offset h4e1//task0 d1
    0x00200cb0, //memory entry d1250//offset h4e2//task1 d0

    //Operation: cMsBadBlock_Check at Addr d1251
    0x20000001, //phase: BadBlock_Check memory entry d1251//offset h4e3//phase0 d0
    0x00000702, //memory entry d1252//offset h4e4//phase0 d1
    0x000156a0, //memory entry d1253//offset h4e5//task0 d0
    0x000000bb, //memory entry d1254//offset h4e6//task0 d1
    0x00002102, //phase: GetFeatureSdr_StatusWait memory entry d1255//offset h4e7//phase1 d0
    0x0000c704, //memory entry d1256//offset h4e8//phase1 d1
    0x00015620, //memory entry d1257//offset h4e9//task0 d0
    0x00000071, //memory entry d1258//offset h4ea//task0 d1
    0x0e3051a1, //memory entry d1259//offset h4eb//task1 d0
    0x01400000, //memory entry d1260//offset h4ec//task1 d1

    //Operation: cMsDisRead_Mode_Entry at Addr d1261
    0xa0000101, //phase: Test_Mode memory entry d1261//offset h4ed//phase0 d0
    0x00000204, //memory entry d1262//offset h4ee//phase0 d1
    0x00010320, //memory entry d1263//offset h4ef//task0 d0
    0x0000005c, //memory entry d1264//offset h4f0//task0 d1
    0x000103a0, //memory entry d1265//offset h4f1//task1 d0
    0x000000c5, //memory entry d1266//offset h4f2//task1 d1

    //Operation: cMsDisRead_PreDis at Addr d1267
    0xa0000101, //phase: PreDis memory entry d1267//offset h4f3//phase0 d0
    0x00000204, //memory entry d1268//offset h4f4//phase0 d1
    0x00010320, //memory entry d1269//offset h4f5//task0 d0
    0x00000055, //memory entry d1270//offset h4f6//task0 d1
    0x003e0c30, //memory entry d1271//offset h4f7//task1 d0
    0x44014da0, //memory entry d1272//offset h4f8//task2 d0

    //Operation: cMsDisRead_DisToggleA at Addr d1273
    0xa0000101, //phase: DisToggle_A memory entry d1273//offset h4f9//phase0 d0
    0x00020205, //memory entry d1274//offset h4fa//phase0 d1
    0x00020320, //memory entry d1275//offset h4fb//task0 d0
    0x000000bc, //memory entry d1276//offset h4fc//task0 d1
    0x00200130, //memory entry d1277//offset h4fd//task1 d0
    0x000128a0, //memory entry d1278//offset h4fe//task2 d0
    0x000000ae, //memory entry d1279//offset h4ff//task2 d1

    //Operation: cMsDisRead_DisToggleB at Addr d1280
    0xa0000001, //phase: DisToggle_Ba memory entry d1280//offset h500//phase0 d0
    0x00020202, //memory entry d1281//offset h501//phase0 d1
    0x000228a0, //memory entry d1282//offset h502//task0 d0
    0x0000003d, //memory entry d1283//offset h503//task0 d1
    0x00000900, //phase: DisToggle_Bb memory entry d1284//offset h504//phase1 d0
    0x00000006, //memory entry d1285//offset h505//phase1 d1
    0x00010320, //memory entry d1286//offset h506//task0 d0
    0x00000005, //memory entry d1287//offset h507//task0 d1
    0x00200130, //memory entry d1288//offset h508//task1 d0
    0x00010a20, //memory entry d1289//offset h509//task2 d0
    0x000000e0, //memory entry d1290//offset h50a//task2 d1
    0x00003091, //memory entry d1291//offset h50b//task3 d0

    //Operation: cMsDisRead_DisToggleA_SLC at Addr d1292
    0xa0000101, //phase: DisToggle_A memory entry d1292//offset h50c//phase0 d0
    0x00020205, //memory entry d1293//offset h50d//phase0 d1
    0x00030320, //memory entry d1294//offset h50e//task0 d0
    0x0000a2bc, //memory entry d1295//offset h50f//task0 d1
    0x00200130, //memory entry d1296//offset h510//task1 d0
    0x000128a0, //memory entry d1297//offset h511//task2 d0
    0x000000ae, //memory entry d1298//offset h512//task2 d1

    //Operation: cMsDisRead_DisToggleB_SLC at Addr d1299
    0xa0000001, //phase: DisToggle_Ba memory entry d1299//offset h513//phase0 d0
    0x00020202, //memory entry d1300//offset h514//phase0 d1
    0x000328a0, //memory entry d1301//offset h515//task0 d0
    0x00003da2, //memory entry d1302//offset h516//task0 d1
    0x00000900, //phase: DisToggle_Bb memory entry d1303//offset h517//phase1 d0
    0x00000006, //memory entry d1304//offset h518//phase1 d1
    0x00010320, //memory entry d1305//offset h519//task0 d0
    0x00000005, //memory entry d1306//offset h51a//task0 d1
    0x00200130, //memory entry d1307//offset h51b//task1 d0
    0x00010a20, //memory entry d1308//offset h51c//task2 d0
    0x000000e0, //memory entry d1309//offset h51d//task2 d1
    0x00003091, //memory entry d1310//offset h51e//task3 d0

    //Operation: cMsTempRead7C at Addr d1311
    0x00000100, //phase: Temp_ReadBytes memory entry d1311//offset h51f//phase0 d0
    0x00000003, //memory entry d1312//offset h520//phase0 d1
    0x00010620, //memory entry d1313//offset h521//task0 d0
    0x0000007c, //memory entry d1314//offset h522//task0 d1
    0x00003b81, //memory entry d1315//offset h523//task1 d0
};

DATA_SECTION_NFID_OP      ATTR_USED const uint32_t msOpEndSignature = 0xFDFDFDFD;           ///< Operation sequence end signature to void the memory overwritten
DATA_SECTION_NFID_BC      ATTR_USED const uint32_t msBcEndSignature = 0xFDFDFDFD;           ///< Bus control end signature to void the memory overwritten
DATA_SECTION_NFID_BC_WOIF ATTR_USED const uint32_t msBcEndSignatureWoIf = 0xFDFDFDFD;       ///< Bus control end signature to void the memory overwritten
//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------
