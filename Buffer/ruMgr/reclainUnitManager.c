/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file
//! @brief reclaimUnit Manager code
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "reclainUnitManager.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "BufMgr.h"
#include "SharedVarsSoc.h"
#include "PlacementCtrl.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
DRAM_CODE CSTR poolStr[RU_STATE_MAX] = {    "FRE"   , "ERSD"  , "OPH0"  , "OPH1"  , "OPH2"  , "OPGC"  ,
                                            "CL0"   , "CL1"   , "CL2"   , "CANM0" , "CANM1" , "CANM2" ,
                                            "CANL0" , "CANL1" , "CANL2" , "GC"    , "WFR"   , "WFF"   ,
                                            "ERRH"  , "ERRML" , "WFAIL" , "LEAK"  , "DEF"   , "TCG"    };
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static void     RuManager_GlobalVarAlloc(void);
       void     RUInfoInit(void);
       void     RUListInit(uint32_t activateMode);
static void     RU_Remapping(void);
void            RU_DumpPuRuCnt();
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
//__align(4)
ruMgrPuRuNode_t*   gRuNode;
ruMgrSruNode_t*    gSRuNodeBuff;
parallelUintMgr_t* gPuMgr;
uint32_t*          gSRUVac;
uint8_t*           gRuPlBM;
uint32_t           gTotalEc = 0;

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#if (VPINFO_ENABLE == TRUE)
uint16_t*          gSRUFullPlaneCnt;
#endif
#endif

capacityMgr_t      gCapacityMgr;
#if (_RAW_SIZE_13_OP_ == ENABLE)
uint16_t*          gRuPuCnt;
#endif
//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    RU Initial
**/
//-----------------------------------------------------------------------------
DRAM_CODE void RuManager_OneTimeInit(InitBootMode_t initMode)
{
    RuManager_GlobalVarAlloc();
    RuManager_GlobalVarInit(initMode);
}

//-----------------------------------------------------------------------------
/**
    RU Global Variable Allocate

    @return N/A
 **/
//-----------------------------------------------------------------------------
DRAM_CODE static void RuManager_GlobalVarAlloc(void)
{
    #if (_RAW_SIZE_13_OP_ == ENABLE)
    gRuPuCnt            = DDR_AllocBuffer("RuPuCnt"     , sizeof(uint16_t)          * MAX_RU_CNT_PER_PU * 2                                             , 8);
    #endif
    //-----------------------------------------------  DTCM  -----------------------------------------------
    #if (VPINFO_ENABLE == TRUE)
    gSRUFullPlaneCnt    = MEM_AllocDtcm(                  sizeof(uint16_t)          * MAX_RU_CNT_PER_PU                                                 , 8);
    #endif
    //-----------------------------------------------  DRAM  -----------------------------------------------
    gRuNode             = DDR_AllocBuffer("RuNode"      , sizeof(ruMgrPuRuNode_t)   * MAX_DIE_NUM        * MAX_RU_CNT_PER_PU                            , 8);
    gRuPlBM             = DDR_AllocBuffer("RuPlBM"      , sizeof(uint8_t)           * ((SI_MAX_PU_PER_RU * SI_MAX_RU_PER_PU * SI_MAX_PL_PER_RU) >> 3)   , 8);
    gCapacityMgr.pRuCnt = DDR_AllocBuffer("CapMgr"      , sizeof(uint16_t)          * MAX_DIE_NUM                                                       , 8);
    gPuMgr              = MEM_AllocSids(                  sizeof(parallelUintMgr_t) * MAX_TOTAL_PU_NUM                                                  , 8);
    gSRuNodeBuff        = MEM_AllocSids(                  sizeof(ruMgrSruNode_t)    * MAX_RU_CNT_PER_PU                                                 , 8);

    smRuPlBM            = (uint32_t)gRuPlBM;
    smSRuNodeBuff       = (uint32_t)gSRuNodeBuff;
    smRuNode            = (uint32_t)gRuNode;
    smPuMgr             = (uint32_t)gPuMgr;
    #if (VPINFO_ENABLE == TRUE)
    smSRUFullPlaneCnt   = HalCpu_GetAxiAddr((uint32_t)gSRUFullPlaneCnt);      //AXI address
    #endif
    gSRUVac             = (uint32_t*)smSruVac;
}

//-----------------------------------------------------------------------------
/**
    SEF Global Variable Initialization

    @return N/A
 **/
//-----------------------------------------------------------------------------
DRAM_CODE void RuManager_GlobalVarInit(InitBootMode_t initMode)
{
    uint32_t puAddrOfst;
    uint16_t puId, ruId, pl;

    //-----------------------------------------------  DRAM  -----------------------------------------------
    #if (_RAW_SIZE_13_OP_ == ENABLE)
    MEM_CLR(gRuPuCnt            , ALIGN_CEIL(sizeof(uint16_t)             * MAX_RU_CNT_PER_PU * 2                                           , 8));
    #endif
    //-----------------------------------------------  DRAM  -----------------------------------------------

    MEM_CLR(gCapacityMgr.pRuCnt , ALIGN_CEIL(sizeof(uint16_t)             * MAX_DIE_NUM                                                     , 8));
    gCapacityMgr.minCnt = 0;

    MEM_COPY(gRuPlBM            , &SYSINFO->d.PuRuPlBmp,  sizeof(uint8_t) * ((SI_MAX_PU_PER_RU * SI_MAX_RU_PER_PU * SI_MAX_PL_PER_RU) >> 3));

    #if (VPINFO_ENABLE == TRUE)
    MEM_CLR(gSRUFullPlaneCnt, sizeof(uint16_t)          * MAX_RU_CNT_PER_PU);
    #endif

    //-----------------------------------------------  IDS  ------------------------------------------------

    if (initMode != cInitBootFwUpdated)
    {
        MEM_CLR(gPuMgr          , ALIGN_CEIL(sizeof(parallelUintMgr_t)    * MAX_TOTAL_PU_NUM                                                , 8));
        MEM_CLR(gSRuNodeBuff    , ALIGN_CEIL(sizeof(ruMgrSruNode_t)       * MAX_RU_CNT_PER_PU                                               , 8));
    }

    D_PRINTF("[SI] RUInfoTag|%X\n", SYSINFO->d.Header.d.SubHeader[cSiAreaPuMgr].d.dwValidTag);
    D_PRINTF("[SI] RUListTag|%X\n", SYSINFO->d.Header.d.SubHeader[cSiAreaRuNodeList].d.dwValidTag);

    if (initMode != cInitBootFwUpdated)
    {
        // #if (BLOCKLIST_INIT_ENABLE == TRUE)
        // SYSINFO->d.Header.d.SubHeader[cSiAreaPuMgr].d.dwValidTag = 0;
        // #endif

        if ((SYSINFO->d.Header.d.SubHeader[cSiAreaPuMgr].d.dwValidTag != SI_TAG_PUMGR) ||
            ((SYSINFO->d.FtlData.d.PorQbtTag == 0) && (SYSINFO->d.FtlData.d.SporPbtTag == 0)))
        {
            D_PRINTF("[SI] RUInfoInit\n");
            RUInfoInit();
            SYSINFO->d.Header.d.SubHeader[cSiAreaPuMgr].d.dwValidTag    = SI_TAG_PUMGR;
            // SYSINFO->d.Header.d.SubHeader[cSiAreaRuMgrVac].d.dwValidTag = SI_TAG_RUMGRVAC;
        }
        else if (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_NOCLSMART || SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_NOCLSMART)
        {
            D_PRINTF("No Clear Smart Tag\n");
            RUInfoInit();
        }


        // #if (BLOCKLIST_INIT_ENABLE == TRUE)
        // SYSINFO->d.Header.d.SubHeader[cSiAreaRuNodeList].d.dwValidTag = 0;
        // #endif

        if ((SYSINFO->d.Header.d.SubHeader[cSiAreaRuNodeList].d.dwValidTag != SI_TAG_RUNODE) ||
            ((SYSINFO->d.FtlData.d.PorQbtTag == 0) && (SYSINFO->d.FtlData.d.SporPbtTag == 0)))
        {
            D_PRINTF("[SI] RUListInit\n");
            RUListInit(0);
            SYSINFO->d.Header.d.SubHeader[cSiAreaRuNodeList].d.dwValidTag = SI_TAG_RUNODE;
        }
        else if (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_NOCLSMART || SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_NOCLSMART)
        {
            D_PRINTF("No Clear Smart Tag\n");
            RUListInit(0);
        }

        if (smAdminModeRecoveryRebuild)
        {
            // Recovery EC
            D_PRINTF("Recovery EC info start\n");
            ruMgrSruNode_t* pRuSysPtr;
            pRuSysPtr = (ruMgrSruNode_t*)&SYSINFO->d.RuNodeList.all[NODE_OFFSET];

            for (uint32_t i = 0; i <  MAX_RU_CNT_PER_PU; i++)
            {
                gSRuNodeBuff[i].eraseCnt = pRuSysPtr[i].eraseCnt;

                if (i >= SI_SLC_RU_PER_PU)
                {
                    gTotalEc += gSRuNodeBuff[i].eraseCnt;
                }
            }
            D_PRINTF("Recovery EC info end\n");
        }
    }
}

//-----------------------------------------------------------------------------
/**
    SEF Init Block List Information

    @param[in]  initial
**/
//-----------------------------------------------------------------------------
DRAM_CODE void RUInfoInit(void)
{
    uint16_t puId, ruId, state;
    for (puId = 0; puId < MAX_TOTAL_PU_NUM; puId++)
    {
        for (state = RU_STATE_FREE; state < RU_STATE_MAX; state++)
        {
            PU_POOL_HEAD(puId,state) = WORD_MASK;
            PU_POOL_TAIL(puId,state) = WORD_MASK;
            PU_POOL_CNT(puId,state)  = 0;
        }
    }
    for (ruId = 0; ruId < MAX_RU_CNT_PER_PU; ruId++)
    {
        SRU_NODE_PREV(ruId) = SRU_NODE_NEXT(ruId) = WORD_MASK;
    }
}

DRAM_CODE void RUListInit(uint32_t activateMode)
{
#if (SMALL_SIZE_TEST == DISABLE)
    uint64_t capSize = 0, oneBlkSize = 0;
    uint32_t puCapCalBmp[8] = {0}, overProvision = 0;
#endif
    uint32_t totalCnt = 0;
    uint16_t chkPool, ruId, puId, pl, minCnt = WORD_MASK, minRuCnt, minIdx = WORD_MASK, checkRuCnt = WORD_MASK, puCount;
    uint8_t  planeThresCnt;
    uint32_t plane3Cnt = 0, plane3Temp = 0;

    planeThresCnt = MIN_PL_CNT;

    for (puId = 0; puId < MAX_DIE_NUM; puId++)
    {
        for (ruId = SI_SLC_RU_PER_PU; ruId < MAX_RU_CNT_PER_PU; ruId++)
        {
            PU_RU_NODE_V_PLCNT(puId,ruId) = 0;
            PU_RU_NODE_V_PLBMP(puId,ruId) = 0;

            for (pl = 0; pl < MAX_PL_PER_RU; pl++)
            {
                if (CHK_RU_PL_VALID(puId,ruId,pl))
                {
                    PU_RU_NODE_V_PLCNT(puId,ruId)++;
                    PU_RU_NODE_V_PLBMP(puId,ruId) |= 1 << (pl);
                }
            }

            if (PU_RU_NODE_V_PLCNT(puId,ruId) >= planeThresCnt)
            {
                #if (SMALL_SIZE_TEST == DISABLE)
                // capSize += (PU_RU_NODE_V_PLCNT(puId,ruId) * gNfInfo.numFrag * gNfInfo.numPage * (4 * KBYTE));
                if ((puCapCalBmp[puId>>5] & BIT(puId & 31)) == 0)
                {
                    oneBlkSize += (PU_RU_NODE_V_PLCNT(puId,ruId) * gNfInfo.numFrag * gNfInfo.numPage * (4 * KBYTE));
                    puCapCalBmp[puId>>5] |= BIT(puId & 31);
                }
                #endif

                #if (TEST_WEAR_LEVELING)
                if ((ruId % 3) == 0)
                {
                    uint16_t ec = RANDOM(6000);

                    ec += 1000;
                    SRU_NODE_EC(ruId) = ec;
                }
                #endif

                #if (_RAW_SIZE_13_OP_ == ENABLE)
                if (SYSINFO->d.Header.d.SubHeader[cSiAreaRuNodeList].d.dwValidTag != SI_TAG_RUNODE) RU_PushList(   RU_STATE_FREE, ruId, RU_SORT_TAIL, cRuSortCnt4);
                else                                                                                RU_PopPushList(RU_STATE_FREE, ruId, RU_SORT_TAIL);
                #else
                PU_RU_NODE_ST(puId,ruId) = RU_STATE_FREE;
                PU_POOL_CNT(puId, RU_STATE_FREE)++;
                #endif

                #if (VPINFO_ENABLE == TRUE)
                #if (PLP_3PLANE_TEST)
                // if (((RANDOM(6) == 0) || (puId == 0x3F)) && PU_RU_NODE_V_PLCNT(puId,ruId) == gNfInfo.numPlane)
                if (ruId < (MAX_RU_CNT_PER_PU / 2) && (puId != 50 && puId != 51) && PU_RU_NODE_V_PLCNT(puId,ruId) == gNfInfo.numPlane)
                {
                    PU_RU_NODE_V_PLCNT(puId,ruId)--;
                    PU_RU_NODE_V_PLBMP(puId,ruId) &= ~(1 << (RANDOM(4)));
                }
                #endif

                if (PU_RU_NODE_V_PLCNT(puId,ruId) == gNfInfo.numPlane)
                {
                    gSRUFullPlaneCnt[ruId]++;
                }
                #endif
            }
            else
            {
                #if (_RAW_SIZE_13_OP_ == ENABLE)
                if (SYSINFO->d.Header.d.SubHeader[cSiAreaRuNodeList].d.dwValidTag != SI_TAG_RUNODE) RU_PushList(   RU_STATE_DEFECT, ruId, RU_SORT_TAIL, cRuSortCnt4);
                else                                                                                RU_PopPushList(RU_STATE_DEFECT, ruId, RU_SORT_TAIL);
                #else
                PU_RU_NODE_ST(puId,ruId) = RU_STATE_DEFECT;
                PU_POOL_CNT(puId, RU_STATE_DEFECT)++;
                #endif
            }

            #if (ERROR_BITMAP_POR_SPOR_TEST)
            if (((puId <= 01) || (puId >= (MAX_DIE_NUM - 2))) && (ruId >= 0x40))
                RU_PopPushList(RU_STATE_DEFECT, ruId, RU_SORT_TAIL);
            #endif
        }

        puCount   = PU_POOL_CNT(puId, RU_STATE_FREE);
        minCnt    = MIN(minCnt, puCount);
        totalCnt += puCount;
    }

    uint32_t sRuCount = 0;
    uint32_t fullRuCnt = 0;
    uint32_t avaPuCnt = 0, destPool, checkRu, fullPlCnt = 0;

    #if (SMALL_SIZE_TEST == ENABLE)
    uint64_t capSize;
    uint32_t tolCnt, avaCnt, selCnt;

    if (MAX_DIE_NUM == 256)
    {
        capSize = (uint64_t)310 * GBYTE;
    }
    else if (MAX_DIE_NUM == 128)
    {
        capSize = (uint64_t)336 * GBYTE + 256 * MBYTE;
    }
    else
    {
        capSize = (uint64_t)349 * GBYTE + 384 * MBYTE;
    }
    tolCnt = (capSize / (4 * KBYTE) / (MAX_AU_CNT_PER_RU)) + 1;
    avaCnt = selCnt = (tolCnt / 3);

    smHostCapSize = E2EDISK_CAP;
    smNandCapSize = capSize;

    #if (SUPPORT_READ_ONLY_MODE)
    smNmInitGoodRuCnt = smCurrOpGoodRuCnt = tolCnt;

    Debug_Log(cLogCommon, cLogInfo, ("[RU  ] NM|%d Curr|%d\n",
        smNmInitGoodRuCnt , smCurrOpGoodRuCnt));
    #endif
    D_PRINTF("[RUMI] CAP|%2X.%8X Total|%X Ava|%X Cnt|%2d\n", U64_TO_U32_H(capSize), U64_TO_U32_L(capSize), tolCnt, selCnt, (selCnt / MAX_DIE_NUM));
    #endif

    uint32_t invalidCnt = 0, defInvalidCnt = 0, maxPlCnt = gNfInfo.numPlane;

    totalCnt = (MAX_RU_CNT_PER_PU - SI_SLC_RU_PER_PU) * MAX_DIE_NUM * maxPlCnt;

    for (checkRu = SI_SLC_RU_PER_PU; checkRu < MAX_RU_CNT_PER_PU; checkRu++)
    {
        #if (SMALL_SIZE_TEST == ENABLE)
        if (checkRu == (MAX_RU_CNT_PER_PU / 3))
        {
            selCnt = avaCnt;
        }
        else if (checkRu == ((MAX_RU_CNT_PER_PU * 2) / 3))
        {
            selCnt = tolCnt - (2 * avaCnt);
        }
        #endif
        for (uint32_t checkPu = 0; checkPu < MAX_DIE_NUM; checkPu++)
        {
            if (PU_RU_NODE_ST(checkPu, checkRu) != RU_STATE_DEFECT)
            {
                #if (VPINFO_ENABLE == TRUE)
                if (PU_RU_NODE_V_PLCNT(checkPu, checkRu) == planeThresCnt)
                {
                    plane3Temp++;
                    invalidCnt++;
                }
                else
                #endif
                {
                    fullPlCnt++;
                }
                avaPuCnt++;
            }
            else
            {
                defInvalidCnt++;
            }
        }

        totalCnt -= ((invalidCnt * (maxPlCnt - planeThresCnt)) + (defInvalidCnt * maxPlCnt));

        if (avaPuCnt == gNfInfo.numDie) fullRuCnt++;

        SRU_NODE_VALID_PU_CNT(checkRu) = avaPuCnt;

        if ((avaPuCnt < MIN_AVA_PU_CNT) || (fullPlCnt < MIN_FULL_PL_RU_CNT_PER_SRU))
        {
            if (fullPlCnt < MIN_FULL_PL_RU_CNT_PER_SRU)
            {
                Debug_Log(cLogCommon, cLogInfo, ("[RUMI] SRU|0x%4x Full planeCnt < MIN_FULL_PL_RU_CNT_PER_SRU\n", checkRu));
            }

            destPool  = RU_STATE_DEFECT;
            totalCnt -= ((avaPuCnt - invalidCnt) * maxPlCnt + invalidCnt * planeThresCnt);
        }
        else
        {
            plane3Cnt += plane3Temp;
            destPool  = RU_STATE_FREE;
            sRuCount++;
        }

        plane3Temp = 0;

        #if (SMALL_SIZE_TEST == ENABLE)
        uint8_t ruTag = FALSE;

        if (destPool == RU_STATE_FREE)
        {
            if (selCnt)
            {
                if (selCnt < avaPuCnt)
                {
                    selCnt  = 0;
                }
                else
                {
                    selCnt -= avaPuCnt;
                }
                ruTag = TRUE;
            }
            if (ruTag == FALSE)
            {
                sRuCount--;
                destPool  = RU_STATE_DEFECT;
                totalCnt -= avaPuCnt;
            }
        }
        #endif

        #if (TEST_WEAR_LEVELING)
        uint16_t ec = RANDOM(6000);

        ec += 1000;
        SRU_NODE_EC(checkRu) = ec;
        #endif

        RU_PushList(destPool, checkRu, RU_SORT_TAIL, cRuSortCnt4);

        avaPuCnt        = 0;
        fullPlCnt       = 0;
        invalidCnt      = 0;
        defInvalidCnt   = 0;
    }

    #if (VPINFO_ENABLE == TRUE)
    Debug_Log(cLogCommon, cLogInfo, ("[RUMI] ===================================\n"));
    Debug_Log(cLogCommon, cLogInfo, ("[RUMI] ======== ADD 3PL Total|%d ========\n", plane3Cnt));
    Debug_Log(cLogCommon, cLogInfo, ("[RUMI] ===================================\n"));
    #endif

#if (SMALL_SIZE_TEST == DISABLE)

    switch(gNfInfo.numDie)
    {
        case DIE_NUM_4T:
        {
            smHostCapSize = E2EDISK_CAP_DAT3_4TB;
            break;
        }
        case DIE_NUM_8T:
        {
            smHostCapSize = E2EDISK_CAP_DAT3_8TB;
            break;
        }
        case DIE_NUM_16T:
        {
            smHostCapSize = E2EDISK_CAP_DAT3_16TB;
            break;
        }
        default:
        {
            D_PRINTF("[RU] numDie|%d\n", gNfInfo.numDie);
            ASSERT(0);
        }
    }

    uint32_t raidDieCnt = (RAID_FEATURE_ENABLE) ? 1 : 0; /* OneBinOK */

    maxPlCnt = gNfInfo.numPlane;

    uint32_t validPuCnt = 0;

    #if (VPINFO_ENABLE == TRUE)
    uint32_t noFullPlCnt = 0;
    #endif

    for (uint32_t calSru = SI_SLC_RU_PER_PU; calSru < MAX_RU_CNT_PER_PU; calSru++)
    {
        if (SRU_NODE_ST(calSru) != RU_STATE_DEFECT)
        {
            for (uint32_t calPu = 0; calPu < MAX_DIE_NUM; calPu++)
            {
                if (PU_RU_NODE_ST(calPu, calSru) != RU_STATE_DEFECT)
                {
                    validPuCnt++;
                    #if (VPINFO_ENABLE == TRUE)
                    if (PU_RU_NODE_V_PLCNT(calPu, calSru) != maxPlCnt)
                    {
                        noFullPlCnt++;
                    }
                    #endif
                }
            }
        }

        #if (VPINFO_ENABLE == TRUE)
        capSize += (((U64)validPuCnt - (U64)noFullPlCnt) * (U64)gNfInfo.numPlane * (U64)gNfInfo.numFrag * (U64)gNfInfo.numPage * (4 * KBYTE));
        capSize += ((U64)noFullPlCnt * ((U64)gNfInfo.numPlane - 1) * (U64)gNfInfo.numFrag * (U64)gNfInfo.numPage * (4 * KBYTE));

        noFullPlCnt = 0;
        #else
        capSize += ((U64)validPuCnt * (U64)maxPlCnt * (U64)gNfInfo.numFrag * (U64)gNfInfo.numPage * (4 * KBYTE));
        #endif

        validPuCnt = 0;
    }

    if (raidDieCnt == 1)
    {

        totalCnt    -= sRuCount * maxPlCnt;
        capSize     -= ((U64)sRuCount * (U64)gNfInfo.numPlane * (U64)gNfInfo.numFrag * (U64)gNfInfo.numPage * (U64)(4 * KBYTE));
    }


    #if (SUPPORT_READ_ONLY_MODE)
    smNmInitGoodRuCnt   = totalCnt;
    smCurrOpGoodRuCnt   = totalCnt;

    Debug_Log(cLogCommon, cLogInfo, ("[RU  ] Total|%d Curr|%d\n",smNmInitGoodRuCnt , smCurrOpGoodRuCnt));
    #endif

    smNandCapSize = capSize;

    if (U64_TO_U32_H(capSize) > U64_TO_U32_H(smHostCapSize))
    {
        overProvision = ((U64_TO_U32_H(capSize) - U64_TO_U32_H(smHostCapSize)) * 100) / U64_TO_U32_H(smHostCapSize);
        Debug_Log(cLogCommon, cLogInfo, ("[RU  ] CAPSIZE HOST.NAND|%x%x.%x%x OP|%3d\n", U64_TO_U32_H(smHostCapSize), U64_TO_U32_L(smHostCapSize), U64_TO_U32_H(capSize), U64_TO_U32_L(capSize), overProvision));
    }
    else if (U64_TO_U32_H(capSize) == U64_TO_U32_H(smHostCapSize))
    {
        if (U64_TO_U32_L(capSize) >= U64_TO_U32_L(smHostCapSize))
        {
            overProvision = ((U64_TO_U32_H(capSize) - U64_TO_U32_H(smHostCapSize)) * 100) / U64_TO_U32_H(smHostCapSize);
            Debug_Log(cLogCommon, cLogInfo, ("[RU  ] CAPSIZE HOST.NAND|%x%x.%x%x OP|%3d\n", U64_TO_U32_H(smHostCapSize), U64_TO_U32_L(smHostCapSize), U64_TO_U32_H(capSize), U64_TO_U32_L(capSize), overProvision));
        }
        else
        {
            Debug_Log(cLogCommon, cLogError, ("[RU  ] NOT ENOUGH CAPSIZE HOST.NAND|%x%x.%x%x\n", U64_TO_U32_H(smHostCapSize), U64_TO_U32_L(smHostCapSize), U64_TO_U32_H(capSize), U64_TO_U32_L(capSize)));
            ASSERT(0);
        }
    }
    else
    {
        Debug_Log(cLogCommon, cLogError, ("[RU  ] NOT ENOUGH CAPSIZE HOST.NAND|%x%x.%x%x\n", U64_TO_U32_H(smHostCapSize), U64_TO_U32_L(smHostCapSize), U64_TO_U32_H(capSize), U64_TO_U32_L(capSize)));
        ASSERT(0);
    }
    #if _RAW_SIZE_13_OP_ == (ENABLE)
    if (overProvision < RAW_SIZE_OP_RATIO)
    {
        ASSERT(0);
    }
    else
    {
        capSize       = RUListInit_ResizeOpNormal( capSize);
        smNandCapSize = capSize;
        RU_DumpPuRuCnt();
    }

    #endif
#else
smHostCapSize = E2EDISK_CAP;
#endif

    #if (BOOT_LOG_DEBUG == TRUE)
    Debug_Log(cLogCommon, cLogInfo, ("[RU  ] RUList INIT done\n"));
    for (puId = 0;puId < MAX_TOTAL_PU_NUM;puId++)
    {
        if (PU_POOL_CNT(puId,RU_STATE_FREE) == 0)
        {
            Debug_Log(cLogCommon, cLogInfo, ("[RU  ] PU|%3x P|%s H|0x%x T|0x%x C|%4d\n",
                puId, poolStr[RU_STATE_FREE]
                , PU_POOL_HEAD(puId,RU_STATE_FREE)
                , PU_POOL_TAIL(puId,RU_STATE_FREE)
                , PU_POOL_CNT(puId,RU_STATE_FREE)));
        }
    }
    #endif
}

DRAM_CODE void RU_StoreToStatic(WarmBootBackUpRuMi_t* ptr)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
    D_PRINTF("[RUMI] pFwCfg->bootMode|%d\n", pFwCfg->bootMode);
    // -------------------------- RUMI --------------------------

    // ----------------------------------------------------------
}

DRAM_CODE void RU_LoadFromStatic(WarmBootBackUpRuMi_t* ptr)
{
    InitBootMode_t bootMode = FirmwareConfig_GetFirmwareConfigPtr(TRUE)->bootMode;
    if (bootMode == cInitBootFwUpdated)
    {
        MEM_COPY(gPuMgr              , &SYSINFO->d.PuMgr                      ,  sizeof(parallelUintMgr_t) * MAX_TOTAL_PU_NUM);
        MEM_COPY(gRuNode             , &SYSINFO->d.RuNodeList                 ,  sizeof(ruMgrPuRuNode_t)   * MAX_DIE_NUM * MAX_RU_CNT_PER_PU);
        MEM_COPY(gSRuNodeBuff        , &SYSINFO->d.RuNodeList.all[NODE_OFFSET],  sizeof(ruMgrSruNode_t)    * MAX_RU_CNT_PER_PU);
        MEM_COPY(gSRUVac             , &SYSINFO->d.RuMgrVac                   ,  sizeof(uint32_t)          * MAX_RU_CNT_PER_PU);
        // ----------------------------------------------------------
        for (uint32_t sru = SI_SLC_RU_PER_PU; sru < MAX_RU_CNT_PER_PU; sru++)
        {
            gTotalEc += SRU_NODE_EC(sru);
        }
    }
    #if 0
    else if (bootMode == cInitBootRecovery)
    {
        MEM_COPY(gPuMgr              , &SYSINFO->d.PuMgr                      ,  sizeof(parallelUintMgr_t) * MAX_TOTAL_PU_NUM);
        MEM_COPY(gRuNode             , &SYSINFO->d.RuNodeList                 ,  sizeof(ruMgrPuRuNode_t)   * MAX_TOTAL_PU_NUM  * MAX_RU_CNT_PER_PU);
        MEM_COPY(gSRuNodeBuff        , &SYSINFO->d.RuNodeList.all[NODE_OFFSET],  sizeof(ruMgrSruNode_t)    * MAX_RU_CNT_PER_PU);
        MEM_COPY(gBadBlock           , &SYSINFO->d.TlcBadBlk                  ,  sizeof(BadBlockMgr_t)     * BAD_BLOCK_CNT); // 8KB
        gBadBlockCnt = SYSINFO->d.FtlData.d.gBadBlockCnt;
        smSrsVucInfo.badBlockQuanity = SYSINFO->d.FtlData.d.gBadBlockCnt;
    }
    #endif
    MEM_COPY(&smNandCapSize      , &SYSINFO->d.FtlData.d.nandCapSize      , (sizeof(uint64_t)));
}

#if (_RAW_SIZE_13_OP_ == ENABLE)
DRAM_CODE uint64_t RUListInit_ResizeOpNormal(uint64_t capSize)
{
    uint32_t overProvision = 0  , diff , puCnt ,val;
    uint16_t puId, ruId ,minPu ,minRuPuCnt;

    #if (SUPPORT_READ_ONLY_MODE)
    uint32_t totalRuCnt = smNmInitGoodRuCnt;
    #endif

    for (ruId = SI_SLC_RU_PER_PU; ruId < MAX_RU_CNT_PER_PU; ruId++)
    {
        gRuPuCnt[ruId] = 0;
        for (puId = 0; puId < MAX_DIE_NUM; puId++)
        {
            if (PU_RU_NODE_ST(puId, ruId) != RU_STATE_DEFECT )
            {
                gRuPuCnt[ruId]++;
            }
        }
        //Debug_Log(cLogCommon, cLogInfo, ("[RU] ruId %d puCnt|%d\n" ,ruId , gRuPuCnt[ruId] ));
    }
    for (uint32_t sub = 0 ; sub < 1000 ; sub++)
    {
        ruId = 0xFFFF;
        minRuPuCnt = 0xFFFF;
        for (uint16_t ru = MAX_RU_CNT_PER_PU - 1; ru >= SI_SLC_RU_PER_PU; ru--)
        {
            if (minRuPuCnt > gRuPuCnt[ru] && PU_RU_NODE_ST(SRU_PU_ID, ru) != RU_STATE_DEFECT)
            {
                ruId       = ru;
                minRuPuCnt = gRuPuCnt[ru];
            }
        }
        if (ruId != 0xFFFF)
        {
            for (uint16_t pu = 0; pu < MAX_DIE_NUM; pu++)
            {
                if (PU_RU_NODE_ST(pu, ruId) != RU_STATE_DEFECT)
                {
                    RU_PopPushList(RU_STATE_DEFECT, ruId, RU_SORT_TAIL);
                    capSize -=  (PU_RU_NODE_V_PLCNT(pu,ruId) * gNfInfo.numFrag * gNfInfo.numPage * (4 * KBYTE));
                    totalRuCnt--;
                }
            }
            RU_PopPushList(RU_STATE_DEFECT, ruId, RU_SORT_TAIL);
            gRuPuCnt[ruId] = 0;
        }
        else
        {
            ASSERT(0);
        }
        overProvision = ((capSize - (smHostCapSize)) * 100) / (smHostCapSize) ;

        Debug_Log(cLogCommon, cLogInfo, ("[RU  ] CAPSIZE HOST.NAND|%x%x.%x%x OP|%3d\n", U64_TO_U32_H(smHostCapSize), U64_TO_U32_L(smHostCapSize), U64_TO_U32_H(capSize), U64_TO_U32_L(capSize), overProvision));
        if (overProvision <= RAW_SIZE_OP_RATIO) break;
    }

    #if (SUPPORT_READ_ONLY_MODE)
    //smNmInitGoodRuCnt   = totalRuCnt;
    smCurrOpGoodRuCnt   = totalRuCnt;
    #endif

    return capSize;
}
#endif
//-----------------------------------------------------------------------------
/**
    RU Mark defect
**/
//-----------------------------------------------------------------------------
void RU_MarkDefect(void)
{
    uint16_t ch, ce, lun, puId, ruId, idx, pl;
    // Plist Mark Rmp
    // Set Free Reserved Block Index
    for (lun = 0; lun < gNfInfo.numLun; lun++)
    {
        for (ce = 0; ce < gNfInfo.numCe; ce++)
        {
            for (ch = 0; ch < gNfInfo.numCh; ch++)
            {
                // if (SYSINFO->d.Header.d.SubHeader[cSiAreaPlist2].d.dwValidTag == SI_TAG_PLIST2)
                // {
                //     for (idx = 0; idx < SYSINFO->d.PlistCnt.d.PListCntTotal.wCount[ch][ce][lun]; idx++)
                //     {
                //         ruId         = SYSINFO->d.PList2.wList[ch][ce][lun][idx] / gNfInfo.numPlane;
                //         puId         = LEH_TO_DIE(lun, ce, ch);
                //         pl           = SYSINFO->d.PList2.wList[ch][ce][lun][idx] & gNfInfo.PlaneMask;
                //         CLR_PU_RU_PL_BMP(puId,ruId,pl); //RU_SetRuPlBM(puId,ruId,pl,TRUE);
                //     }
                // }
            }
        }
    }
}

void RU_Remapping(void)//TODO:use for sysinfo blk
{
    uint16_t ruId, puId, freeIdx, pl;
    uint32_t rmpOfst, curOfst;
    // Plist Mark Rmp
    // Set Free Reserved Block Index
    for (puId = 0; puId < MAX_DIE_NUM; puId++)
    {
        for (pl = 0; pl < MAX_PL_PER_RU; pl++)
        {
            freeIdx = MAX_RU_CNT_PER_PU;
            for (ruId = 0; ruId < SI_SLC_RU_PER_PU; ruId++)
            {
                curOfst = PU_RU_2_BLKOFST(puId,ruId,pl);
                while(!CHK_RU_PL_VALID(puId,ruId,pl))//(gR2PTable[curOfst] == DEFECT_RU_TAG)
                {
                    if (CHK_RU_PL_VALID(puId,freeIdx,pl))
                    {
                        SET_PU_RU_PL_BMP(puId,ruId,pl);
                        CLR_PU_RU_PL_BMP(puId,freeIdx,pl);
                        // gR2PTable[curOfst] = freeIdx;
                        // RU_SetRuPlBM(puId,ruId,pl,freeIdx);
                        // RU_SetRuPlBM(puId,freeIdx,pl,DEFECT_RU_TAG);
                    }
                    if (freeIdx <= ruId)
                      break;
                    freeIdx--;
                }
            }
        }
    }
}
void RU_SetRuPlBM(uint16_t puId, uint16_t ruId, uint8_t pl, uint16_t err)
{
    // uint32_t byteOfst = PU_RU_2_BYTEOFST(puId,ruId);
    // uint8_t  bitOfst  = PU_RU_2_BITOFST(ruId,pl);

    if (err)
    {
        CLR_PU_RU_PL_BMP(puId,ruId,pl);// BIT_CLR(gRuPlBM[byteOfst], BIT(bitOfst));
        PU_RU_NODE_V_PLCNT(puId,ruId)--;
    }
    else
    {
        SET_PU_RU_PL_BMP(puId,ruId,pl);// BIT_SET(gRuPlBM[byteOfst], BIT(bitOfst));
        PU_RU_NODE_V_PLCNT(puId,ruId)++;
    }
}

//-----------------------------------------------------------------------------
/**
    Pop head ru from selected pool

    @param[in]  puId
    @param[in]  pool

    @return  ru
**/
//-----------------------------------------------------------------------------
uint16_t RU_PopHead(uint16_t pool)
{
    uint16_t firRu, secRu, nextRu, curEsn;
    uint16_t ru = WORD_MASK, puId = SRU_PU_ID;

    if (PU_POOL_CNT(puId,pool))
    {
        ru = PU_POOL_HEAD(puId,pool);

        if (ru == PU_POOL_TAIL(puId,pool))
        {
            PU_POOL_HEAD(puId,pool) = PU_POOL_TAIL(puId,pool) = WORD_MASK;
        }
        else
        {
            PU_POOL_HEAD(puId,pool) = SRU_NODE_NEXT(ru);
            SRU_NODE_PREV(SRU_NODE_NEXT(ru)) = WORD_MASK;
        }
        SRU_NODE_NEXT(ru) = SRU_NODE_PREV(ru) = WORD_MASK;
        PU_POOL_CNT(puId,pool)--;
    }

    if (WORD_MASK == ru)
    {
        RuMgrPrintf("pu|%3X pool|%d run out of blk\n", puId, pool);
        ASSERT(0);
    }
    return ru;
}

//-----------------------------------------------------------------------------
/**
    Pop specific ru from selected pool

    @param[in]  puId
    @param[in]  pool
    @param[in]  ru

    @return  N/A
**/
//-----------------------------------------------------------------------------
void RU_PopList(uint16_t pool, uint16_t ru)
{
    uint16_t prevRu, nextRu, puId = SRU_PU_ID;
    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogPopListErrInfo_t TraceLogPopListErrInfo = {0};
    #endif

    if (SRU_NODE_ST(ru) != pool || ru >= MAX_RU_CNT_PER_PU || PU_POOL_CNT(puId,pool) == 0)
    {
        RuMgrPrintf("Pop RU.Pool.PuId.Sts.Cnt|0x%x.%d.0x%x.%d.%d INVAILD\n", ru, pool, puId,SRU_NODE_ST(ru), PU_POOL_CNT(puId,pool));

        //Tracelog
        #if (BUF_TRACELOG_ENABLE == TRUE)
        TraceLogPopListErrInfo.ru     = ru;
        TraceLogPopListErrInfo.status = SRU_NODE_ST(ru);
        TraceLogPopListErrInfo.pool   = pool;
        TraceLogPopListErrInfo.blkCnt = PU_POOL_CNT(puId,pool);

        TRACELOG_RECORD_INFO(cTrPopListError, &TraceLogPopListErrInfo, sizeof(TraceLogPopListErrInfo_t));
        #endif
        ASSERT(FALSE);
    }
    if (PU_POOL_CNT(puId,pool) > 1)
    {
        prevRu = SRU_NODE_PREV(ru);
        nextRu = SRU_NODE_NEXT(ru);
        if (ru == PU_POOL_HEAD(puId,pool))
        {
            SRU_NODE_PREV(nextRu) = WORD_MASK;
            PU_POOL_HEAD(puId,pool) = nextRu;
        }
        else if (ru == PU_POOL_TAIL(puId,pool))
        {
            SRU_NODE_NEXT(prevRu) = WORD_MASK;
            PU_POOL_TAIL(puId,pool) = prevRu;
        }
        else
        {
            SRU_NODE_NEXT(prevRu) = nextRu;
            SRU_NODE_PREV(nextRu) = prevRu;
        }
    }
    else if (PU_POOL_CNT(puId,pool) == 1)
    {
        PU_POOL_HEAD(puId,pool) = PU_POOL_TAIL(puId,pool) = WORD_MASK;
    }
    SRU_NODE_PREV(ru) = SRU_NODE_NEXT(ru) = WORD_MASK;
    PU_POOL_CNT(puId,pool)--;
}

//-----------------------------------------------------------------------------
/**
    Push specific ru to destination pool

    @param[in]  puId
    @param[in]  destination pool
    @param[in]  ru
    @param[in]  sort rule

    @return  N/A
**/
//-----------------------------------------------------------------------------
void RU_PushList(uint16_t pool, uint16_t ru, uint32_t sortRule, uint8_t sortCnt)
{
    uint32_t curEc, compEc;
    uint32_t tailRu, headRu, ruId, puId = SRU_PU_ID;

    if (ru >= MAX_RU_CNT_PER_PU || sortRule >= RU_SORT_MAX)
    {
        RuMgrPrintf("Push RU.Pool|%8X.%S Rule|%d V|%3X INVAILD\n", ru, poolStr[pool], sortRule, puId);
        ASSERT(FALSE);
    }

    if (PU_POOL_CNT(puId,pool) == 0)
    {
        PU_POOL_HEAD(puId,pool) = PU_POOL_TAIL(puId,pool) = ru;
    }
    else
    {
        headRu = PU_POOL_HEAD(puId,pool);
        tailRu = PU_POOL_TAIL(puId,pool);

        if (sortRule == RU_SORT_EC)
        {
            curEc  = SRU_NODE_EC(ru);
            compEc = SRU_NODE_EC(tailRu);
            if ((curEc >= compEc) || (PU_POOL_CNT(puId,RU_STATE_FREE) <= sortCnt))
            {
                sortRule = RU_SORT_TAIL;
            }
            if ((sortCnt == cRuSortCnt0) && (curEc <= SRU_NODE_EC(headRu)))
            {
                sortRule = RU_SORT_HEAD;
            }
        }

        if (sortRule == RU_SORT_TAIL)
        {
            SRU_NODE_PREV(ru)       = tailRu;
            SRU_NODE_NEXT(tailRu)   = ru;
            PU_POOL_TAIL(puId,pool) = ru;
        }
        else if (sortRule == RU_SORT_HEAD)
        {
            SRU_NODE_NEXT(ru)       = headRu;
            SRU_NODE_PREV(headRu)   = ru;
            PU_POOL_HEAD(puId,pool) = ru;
        }
        else if (sortRule == RU_SORT_EC)
        {
            for (ruId = 1; ruId <= PU_POOL_CNT(puId,pool); ruId++)
            {
                compEc = SRU_NODE_EC(headRu);

                if ((ruId > sortCnt) && (curEc <= compEc))
                {
                    SRU_NODE_PREV(ru) = SRU_NODE_PREV(headRu);
                    SRU_NODE_NEXT(ru) = headRu;
                    SRU_NODE_NEXT(SRU_NODE_PREV(headRu)) = ru;
                    SRU_NODE_PREV(headRu) = ru;
                    break;
                }
                else
                {
                    headRu = SRU_NODE_NEXT(headRu);
                }
            }
        }
    }

    PU_POOL_CNT(puId,pool)++;
    SRU_NODE_ST(ru) = pool;
}

//-----------------------------------------------------------------------------
/**
    Pop RU from Own Pool and Push to Destination Pool

    @param[in]  puId
    @param[in]  destination pool
    @param[in]  reclaimUnit
    @param[in]  sort rule
**/
//-----------------------------------------------------------------------------
void RU_PopPushList(uint16_t pool, uint16_t ru, uint32_t sortRule)
{
    RU_PopList(SRU_NODE_ST(ru), ru);
    RU_PushList(pool, ru, sortRule, cRuSortCnt4);
}

#if (_RAW_SIZE_13_OP_ == ENABLE)
DRAM_CODE void RU_DumpPuRuCnt()
{
    for (uint32_t puId = 0; puId < MAX_DIE_NUM; puId++)
    {
             Debug_Log(cLogCommon, cLogInfo, ("[RU][PU]%d puRuCnt %d \n" ,puId,PU_POOL_CNT(puId, RU_STATE_FREE) ));
    }
    for (uint32_t ruId = SI_SLC_RU_PER_PU; ruId < MAX_RU_CNT_PER_PU; ruId++)
    {
        gRuPuCnt[ruId] = 0;
        for (uint32_t puId = 0; puId < MAX_DIE_NUM; puId++)
        {
            if (PU_RU_NODE_ST(puId, ruId) != RU_STATE_DEFECT )
            {
                gRuPuCnt[ruId]++;
            }
        }
        Debug_Log(cLogCommon, cLogInfo, ("[RU] ruId %d puCnt|%d\n" ,ruId , gRuPuCnt[ruId] ));
    }
}
#endif
//-----------------------------------------------------------------------------
/**
    RU Dump Manager
**/
//-----------------------------------------------------------------------------
DRAM_CODE void RU_DumpManager(uint32_t* param)
{
    uint16_t  error;
    uint16_t  count, ru;
    uint16_t  op,lv,puId,ruId,pool;
    #define ERR_COUNT_MISMATCH      B_0
    #define ERR_INVALID_RUID        B_1
    #define ERR_RU_POOL             B_2
    op   = param[0];
    puId = param[1];
    pool = param[2];
    ruId = param[3];
    lv   = param[4];

    switch(op)
    {
        case cRuDumpSruByPool:  // DRUMI 0 0 0 0 0
        {
            uint32_t currVac, vacFloat;
            uint16_t startPu, endPu, ruCnt, ratio, chkPuCnt, puCnt;

            Debug_Log(cLogMediaFtlLut, cLogInfo, ("----------smMaxEsn|%x----------\n", smMaxEsn));

            startPu = puId = SRU_PU_ID;
            endPu   = (startPu + 1);

            for (pool = RU_STATE_FREE; pool < RU_STATE_MAX; pool++)
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("P|%6s H|0x%4x T|0x%4x C|%4d\n"
                , poolStr[pool]
                , PU_POOL_HEAD(puId, pool)
                , PU_POOL_TAIL(puId, pool)
                , PU_POOL_CNT(puId, pool)));

                ruId  = PU_POOL_HEAD(puId, pool);
                ruCnt = PU_POOL_CNT(puId, pool);
                while ((ruCnt--) && (lv >= cRuDumpLevelPartial))
                {
                    currVac     = GC_CHK_SRU_AXI_VAC(ruId);
                    chkPuCnt    = SRU_NODE_VALID_PU_CNT(ruId);
                    puCnt       = (chkPuCnt == 0) ? MAX_DIE_NUM : chkPuCnt;
                    ratio       = 100 * currVac / (puCnt * MAX_AU_CNT_PER_RU);
                    vacFloat    = ((1000 * currVac / (puCnt * MAX_AU_CNT_PER_RU)) % 10);

                    #if (VPINFO_ENABLE == TRUE)
                    Debug_Log(cLogMediaFtlLut, cLogInfo, ("0x%4x<--SRU|0x%4x-->0x%4x EC|0x%4x ESN|0x%4x D|%1d S|%1d FMT|%1d TCG|%1d VPC|%3d FPC|%3d VAC|%8d R|%3d.%d(%%)\n"
                    , SRU_NODE_PREV(ruId)
                    , ruId
                    , SRU_NODE_NEXT(ruId)
                    , SRU_NODE_EC(ruId)
                    , SRU_NODE_ESN(ruId)
                    , SRU_NODE_DONE(ruId)
                    , SRU_NODE_STRM(ruId)
                    , SRU_NODE_AFTER_FORMAT(ruId)
                    , SRU_NODE_TCG(ruId)
                    , chkPuCnt
                    , gSRUFullPlaneCnt[ruId]
                    , currVac
                    , ratio
                    , vacFloat
                    ));
                    #else
                    Debug_Log(cLogMediaFtlLut, cLogInfo, ("0x%4x<--SRU|0x%4x-->0x%4x EC|0x%4x ESN|0x%4x D|%1d S|%1d FMT|%1d TCG|%1d VPC|%3d VAC|%8d R|%3d.%d(%%)\n"
                    , SRU_NODE_PREV(ruId)
                    , ruId
                    , SRU_NODE_NEXT(ruId)
                    , SRU_NODE_EC(ruId)
                    , SRU_NODE_ESN(ruId)
                    , SRU_NODE_DONE(ruId)
                    , SRU_NODE_STRM(ruId)
                    , SRU_NODE_AFTER_FORMAT(ruId)
                    , SRU_NODE_TCG(ruId)
                    , chkPuCnt
                    , currVac
                    , ratio
                    , vacFloat
                    ));
                    #endif

                    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                    if (chkPuCnt != 0) chkPuCnt -= 1;
                    #endif

                    if ((chkPuCnt != 0) && (gSruValidPuCnt[ruId] != chkPuCnt))
                    {
                        Debug_Log(cLogMediaFtlLut, cLogInfo, ("SRU|0x%4x warning valid pu count not match %3d <-> %3d\n",
                            ruId, chkPuCnt, gSruValidPuCnt[ruId]));
                    }

                    if ((pool >= RU_STATE_ERROR_HIGH) && (lv >= cRuDumpLevelPartial))
                    {
                        Debug_Log(cLogMediaFtlLut, cLogInfo, ("RU|0x%4x WL|%1d ProgError|%1d AUXF|%1d\n", ruId, SRU_NODE_WEAR_LEVELING(ruId), PU_RU_NODE_PROG_ERROR(puId,ruId), SRU_NODE_AUXFAIL(ruId)));
                    }

                    ruId = SRU_NODE_NEXT(ruId);
                }
            }
            break;
        }
        case cRuDumpRuByPool:   // DRUMI 1 0 0 0 0
        {
            uint16_t startPu, endPu, ruCnt, startRu, endRu;

            if (lv == cRuDumpLevelAll)
            {
                startPu = 0;
                endPu   = SRU_PU_ID;
                startRu = SI_SLC_RU_PER_PU;
                endRu   = MAX_RU_CNT_PER_PU;
            }
            else
            {
                startPu = puId;
                endPu   = (startPu + 1);
                startRu = ruId;
                endRu   = (startRu + 1);
            }

            for (puId = startPu; puId < endPu; puId++)
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("PU|0x%3x FRECNT|%4d DEFCNT|%4d\n"
                , puId, PU_POOL_CNT(puId, RU_STATE_FREE), PU_POOL_CNT(puId, RU_STATE_DEFECT)));

                if (lv >= cRuDumpLevelPartial)
                {
                    for (ruId = startRu; ruId < endRu; ruId++)
                    {
                        Debug_Log(cLogMediaFtlLut, cLogInfo, ("PU|0x%3x  RU|0x%4X P|%6s VP|%1d VPBMP|0x%1X FAILPBMP|%1x PROG_ERR|%1d BAD|%1d\n"
                        , puId, ruId, poolStr[PU_RU_NODE_ST(puId, ruId)]
                        , PU_RU_NODE_V_PLCNT(puId, ruId), PU_RU_NODE_V_PLBMP(puId, ruId), PU_RU_NODE_FAIL_PLBMP(puId, ruId)
                        , PU_RU_NODE_PROG_ERROR(puId, ruId)
                        , PU_RU_NODE_BAD(puId, ruId)));
                    }
                }
            }
            break;
        }
        case cSRuBitMap:
        {
            uint32_t sRu, die, avaCnt = 0, planeBmp, planeCnt, temp, idx = 0, startSRu, endSRu;

            if (lv == cRuDumpLevelAll)  //drumi 2 0 0 0 A
            {
                startSRu = SI_SLC_RU_PER_PU;
                endSRu   = gNfInfo.numBlockLogical;
            }
            else                        //drumi 2 0 0 SRU 0
            {
                if (ruId < SI_SLC_RU_PER_PU)
                {
                    Debug_Log(cLogMediaFtlLut, cLogInfo, ("SRU|0x%4X -> Can't dump slc information!\n", ruId));
                    return;
                }

                startSRu = ruId;
                endSRu   = (startSRu + 1);
            }

            for (uint32_t sRu = startSRu; sRu < endSRu; sRu++)
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("\n"));
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("SRU|0x%4X------\n", sRu));

                for (die = 0; die < gNfInfo.numDie; die++)
                {
                    planeCnt    = PU_RU_NODE_V_PLCNT(die, sRu);
                    temp        = PU_RU_NODE_V_PLBMP(die, sRu);
                    planeBmp    = idx = 0;

                    while (idx < MAX_PL_PER_RU)
                    {
                        if (BIT(idx) & temp)
                        {
                            planeBmp |= (1 << (idx * 4));
                        }

                        idx++;
                    }

                    if (PU_RU_NODE_ST(die, sRu) == RU_STATE_DEFECT)
                    {
                        Debug_Log(cLogMediaFtlLut, cLogInfo, ("Die %3d X, plane count : %d, plane Bitmap : %4xb\n", die, planeCnt, planeBmp));
                    }
                    else
                    {
                        Debug_Log(cLogMediaFtlLut, cLogInfo, ("Die %3d O, plane count : %d, plane Bitmap : %4xb\n", die, planeCnt, planeBmp));
                        avaCnt++;
                    }
                }

                Debug_Log(cLogMediaFtlLut, cLogInfo, ("SRU|0x%4X------Ava Pu count :%3d\n", sRu, avaCnt));
                avaCnt = 0;
            }
            break;
        }
        #if (VPINFO_ENABLE == TRUE)
        case cSRuFullPlaneCnt:
        {
            uint32_t sRu, startSRu, endSRu;

            if (lv == cRuDumpLevelAll)  //drumi 3 0 0 0 A
            {
                startSRu = SI_SLC_RU_PER_PU;
                endSRu   = gNfInfo.numBlockLogical;
            }
            else                        //drumi 3 0 0 SRU 0
            {
                if (ruId < SI_SLC_RU_PER_PU)
                {
                    Debug_Log(cLogMediaFtlLut, cLogInfo, ("SRU|0x%4X -> Can't dump slc information!\n", ruId));
                    return;
                }

                startSRu = ruId;
                endSRu   = (startSRu + 1);
            }

            for (uint32_t sRu = startSRu; sRu < endSRu; sRu++)
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("SRU|0x%4X------Full Plane RU count/Total RU count : %3d/%3d\n", sRu, gSRUFullPlaneCnt[sRu], gNfInfo.numDie));
            }

            break;
        }
        #endif
        default:
            break;
    }

    for (puId = 0;puId < MAX_TOTAL_PU_NUM;puId++)
    {
        for (pool = 0; pool < RU_STATE_MAX; pool++)
        {
            error = 0;
            count = 0;
            ru = PU_POOL_HEAD(puId, pool);

            while ((puId == SRU_PU_ID) && (ru != WORD_MASK) && count < PU_POOL_CNT(puId, pool))
            {
                if (ru >= gNfInfo.numBlockLogical)  error |= ERR_INVALID_RUID;
                if (SRU_NODE_ST(ru) != pool) error |= ERR_RU_POOL;

                ru = SRU_NODE_NEXT(ru);
                count++;
            }

            if ((puId == SRU_PU_ID) && (count != PU_POOL_CNT(puId,pool))) error |= ERR_COUNT_MISMATCH;

            if (error)  Debug_Log(cLogMediaFtlLut, cLogInfo, ("PU:[%3x] P[%3d]:%2d ERR:%04X\n"
            , puId, pool, PU_POOL_CNT(puId,pool), error));
        }
    }
    if (error == 0) Debug_Log(cLogMediaFtlLut, cLogInfo, ("RULIST CHK PASS\n"));

}
