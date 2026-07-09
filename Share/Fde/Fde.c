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
#include "BuildPkg.h"
#include "SysTypes.h"
#include "Fde.h"
#include "SysInfo.h"
#include "SysInfoCommon.h"
#include "HalTimer.h"
#include "HalEhsmMedia.h"
#include "HalEhsmCommon.h"
#include "HalEhsmIromWrapper.h"
#include "HalEhsmMediaWrapper.h"
#include "DataEncryption.h"
#include "RegNvmeDatm.h"
#include "RegNvmeCmdf.h"
#include "DeviceDataFormat.h"
#include "TraceLogRecord.h"
#include "ExtraProcessorIpc.h"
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
__ALIGNED(BCM_DATA_ALIGN) FDE_KEY_INFO_t gAesKeyInfo;
uint8_t  *gFdeBuf = NULL;

__ALIGNED(8) uint32_t gKicAesKey_1[8] = {0x9F7D7B70, 0xFCE1EAD7, 0x360AC03C, 0xE4523D97, 0x721E6201, 0x43259480, 0xAFBE8701, 0x3E73704E};
__ALIGNED(8) uint32_t gKicXtsKey_1[8] = {0xB3A0AE74, 0xAFFDF49F, 0x56A010C4, 0xBF027817, 0x991C970C, 0x23EEB34D, 0xF22A6DF1, 0x81417846};
__ALIGNED(8) uint32_t gKicIvKey_1[4]  = {0x09000000, 0x00000000, 0x00000000, 0x00000000};

__ALIGNED(8) uint32_t gKicAesKey_2[8] = {0x707B7D9F, 0xD7EAE1FC, 0x3CC00A36, 0x973D52E4, 0x01621E72, 0x80942543, 0x0187BEAF, 0x4E70733E};
__ALIGNED(8) uint32_t gKicXtsKey_2[8] = {0x74AEA0B3, 0x9FF4FDAF, 0xC410A056, 0x177802BF, 0x0C971C99, 0x4DB3EE23, 0xF16D2AF2, 0x46784181};
__ALIGNED(8) uint32_t gKicIvKey_2[4]  = {0x00000009, 0x00000000, 0x00000000, 0x00000000};

__ALIGNED(8) uint32_t gNistAesKey[8] = {0xC561A61E, 0x0E3A948D, 0x2FE40148, 0x1447094B, 0x8E9F7F9E, 0xC7D0683E, 0xBD105250, 0x7C0E1A31};
__ALIGNED(8) uint32_t gNistXtsKey[8] = {0xFD3FE1D6, 0x8D8D41F2, 0x04C01119, 0xA38DA5CD, 0xE2B719D6, 0x581E14B9, 0x39EA8E31, 0x081BF42C};
__ALIGNED(8) uint32_t gNistIvKey[4]  = {0x26D9F8AD, 0xD24A4627, 0x848E42F0, 0x6475F8A9};

TraceLogFde_t gTraceLogFde;

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    First time initialization for FDE
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Fde_FirstTimeInit(void)
{
    FDE_INFO_PAYLOAD_t *pFdeInfoPayload;

    //clear All FdeData
    memset(SYSINFO->d.FdeData.all, 0, SI_PAYLOAD_SIZE_FDE);

    pFdeInfoPayload = (FDE_INFO_PAYLOAD_t*)SYSINFO->d.FdeData.all;

    //Fde Header Init
    SYSINFO->d.MiscData.d.ZeroLaaExistTag                       = 0;
    SYSINFO->d.Header.d.SubHeader[cSiAreaFdeData].d.dwValidTag  = SI_TAG_FDE;
    pFdeInfoPayload->FdeAreaHeader.AESKeyType                   = FDE_KEY_TYPE;
    pFdeInfoPayload->FdeAreaHeader.FDEValidTag                  = SI_TAG_FDE;
    pFdeInfoPayload->FdeAreaHeader.NumOfNameSpace               = SUP_NUM_OF_NAMESPACES;

    //Reset Each NameSpace Aes Info & program Key to BCM
    if (Fde_ResetAllKey()) return cEcError;

    SyIn_Synchronize(SI_AREA_FDE, SYSINFO_WRITE, SI_SYNC_BY_FDE, SI_REQUEST_DEFAULT_ID, NULL, TRUE);

    return cEcNoError;
}
//-----------------------------------------------------------------------------
/**
    FDE Maes key setting
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Fde_MAESKeySetting(uint32_t rangeID)
{
    Status_t status = cStatusSuccess;
    uint32_t *pAesKey = NULL;
    uint32_t *pXtsKey = NULL;
    uint32_t *pIv = NULL;


    pAesKey = (uint32_t *)(HalCpu_GetAxiAddr((uint64_t)(gAesKeyInfo.AESKey)));
    pXtsKey = (uint32_t *)(HalCpu_GetAxiAddr((uint64_t)(gAesKeyInfo.XTSKey)));
    pIv     = (uint32_t *)(HalCpu_GetAxiAddr((uint64_t)(gAesKeyInfo.IV)));

    status = BcmErom_MaesSetRangeKeySize(rangeID, 256);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmErom_MaesSetRangeKeySize|%d\n", status);
        gTraceLogFde.maesStatus[rangeID] = ((uint32_t)FDE_TRACELOG_KEYSIZE << 16) || (uint32_t)status;
        TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));

        return cEcError;
    }

    status = BcmErom_MaesSetKey(rangeID, pAesKey);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmErom_MaesSetKey|%d\n", status);
        gTraceLogFde.maesStatus[rangeID] = ((uint32_t)FDE_TRACELOG_SETKEY << 16) || (uint32_t)status;
        TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));

        return cEcError;
    }

    status = BcmErom_MaesSetXtsKey(rangeID, pXtsKey);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmErom_MaesSetXtsKey|%d\n", status);
        gTraceLogFde.maesStatus[rangeID] = ((uint32_t)FDE_TRACELOG_SETXTS << 16) || (uint32_t)status;
        TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));

        return cEcError;
    }

    status = BcmErom_MaesSetIv(rangeID, pIv);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmErom_MaesSetIv|%d\n", status);
        gTraceLogFde.maesStatus[rangeID] = ((uint32_t)FDE_TRACELOG_SETIV << 16) || (uint32_t)status;
        TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));

        return cEcError;
    }

    // clean key cache when setting key
    status = BcmErom_MaesFlushRangeRecord();
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmErom_MaesFlushRangeRecord|%d\n", status);
        gTraceLogFde.maesStatus[rangeID] = ((uint32_t)FDE_TRACELOG_FLUSHRECORD << 16) || (uint32_t)status;
        TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));

        return cEcError;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    FDE Get AES key information by EROM api
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Fde_MAESGetKey(uint32_t rangeID)
{
    // FDE_PRINTF("%s\n", __FUNCTION__);
    uint32_t *pAesKey = NULL;
    uint32_t *pXtsKey = NULL;
    uint32_t *pIv = NULL;

    pAesKey = (uint32_t *)(HalCpu_GetAxiAddr((uint64_t)(gAesKeyInfo.AESKey)));
    pXtsKey = (uint32_t *)(HalCpu_GetAxiAddr((uint64_t)(gAesKeyInfo.XTSKey)));
    pIv     = (uint32_t *)(HalCpu_GetAxiAddr((uint64_t)(gAesKeyInfo.IV)));

    BcmErom_MaesGetKey(rangeID, pAesKey);
    BcmErom_MaesGetXtsKey(rangeID, pXtsKey);
    BcmErom_MaesGetIv(rangeID, pIv);
}
//-----------------------------------------------------------------------------
/**
    FDE Maes range setting
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Fde_MAESRangeSetting(uint32_t rangeID, AesWriteEnable_t aesWriteRange, AesReadEnable_t aesReadRange)
{
    Status_t status = cStatusSuccess;
    uint64_t lba = 0, length = 0xFFFFFFFF;
    HlbaData_t* hLba  = (HlbaData_t *)&lba;

    status = BcmErom_MaesSetRlut(rangeID, rangeID, 1);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmErom_MaesSetRlut ret|%d\n", status);
        gTraceLogFde.maesStatus[rangeID] = ((uint32_t)FDE_TRACELOG_RLUT << 16) || (uint32_t)status;
        TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));

        return cEcError;
    }

    // LBA of each namespace is 0, Length is 0xFFFFFFFF
    hLba->b.NSID = rangeID + 1;
    status = BcmErom_MaesSetLbaRange(rangeID, U64_TO_U32_L(lba), U64_TO_U32_H(lba), DWORD_MASK, DWORD_MASK);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmApi_Maes_SetLbaRange ret|%d\n", status);
        gTraceLogFde.maesStatus[rangeID] = ((uint32_t)FDE_TRACELOG_LBARANGE << 16) || (uint32_t)status;
        TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));

        return cEcError;
    }

    status = BcmErom_MaesSetRangeWriteEnable(rangeID, aesWriteRange);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmErom_MaesSetRangeWriteEnable ret|%d\n", status);
        gTraceLogFde.maesStatus[rangeID] = ((uint32_t)FDE_TRACELOG_WRENABLE << 16) || (uint32_t)status;
        TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));

        return cEcError;
    }

    status = BcmErom_MaesSetRangeReadEnable(rangeID, aesReadRange);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmErom_MaesSetRangeReadEnable ret|%d\n", status);
        gTraceLogFde.maesStatus[rangeID] = ((uint32_t)FDE_TRACELOG_RDENABLE << 16) || (uint32_t)status;
        TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));

        return cEcError;
    }

    status = BcmErom_MaesSetRangeValid(rangeID, cAesRangeValid);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmErom_MaesSetRangeValid ret|%d\n", status);
        gTraceLogFde.maesStatus[rangeID] = ((uint32_t)FDE_TRACELOG_RANGEVALID << 16) || (uint32_t)status;
        TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));

        return cEcError;
    }

    status = BcmErom_MaesSetRangeBypass(rangeID, cAesOperate);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmErom_MaesSetRangeBypass ret|%d\n", status);
        gTraceLogFde.maesStatus[rangeID] = ((uint32_t)FDE_TRACELOG_RANGEBYPASS << 16) || (uint32_t)status;
        TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));

        return cEcError;
    }

    return cEcNoError;
}

DRAM_CODE Error_t Fde_MAESLocalRangeSetting(uint32_t rangeID, uint32_t nsid, uint32_t lbaStart, uint32_t lbaCnt, AesWriteEnable_t aesWriteRange, AesReadEnable_t aesReadRange)
{
    Status_t status = cStatusSuccess;
    uint64_t lba = 0, length = 0xFFFFFFFF;
    HlbaData_t* hLba  = (HlbaData_t *)&lba;

    FDE_PRINTF("%s lbaS|%x lbaCnt|%x nsid|%x\n", __FUNCTION__, lbaStart, lbaCnt, nsid);

    hLba->b.NSID = nsid;
    hLba->b.LBA  = lbaStart;

    status = BcmErom_MaesSetLbaRange(rangeID, U64_TO_U32_L(lba), U64_TO_U32_H(lba), lbaCnt, 0);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmApi_Maes_SetLbaRange ret|%d\n", status);
    }

    status = BcmErom_MaesSetRangeWriteEnable(rangeID, aesWriteRange);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmErom_MaesSetRangeWriteEnable ret|%d\n", status);
    }

    status = BcmErom_MaesSetRangeReadEnable(rangeID, aesReadRange);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmErom_MaesSetRangeReadEnable ret|%d\n", status);
    }

    status = BcmErom_MaesSetRangeValid(rangeID, cAesRangeValid);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmErom_MaesSetRangeValid ret|%d\n", status);
    }

    status = BcmErom_MaesSetRangeBypass(rangeID, cAesOperate);
    if (status != cStatusSuccess)
    {
        FDE_PRINTF("BcmErom_MaesSetRangeBypass ret|%d\n", status);
    }

    return cEcNoError;
}
//-----------------------------------------------------------------------------
/**
    FDE Maes range getting
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Fde_MAESGetRange(uint32_t rangeID)
{
    __ALIGNED(BCM_DATA_ALIGN) FDE_RANGE_INFO_t rangeInfo;
    uint32_t *pLbaH = NULL;
    uint32_t *pLbaL = NULL;
    uint32_t *pLbaCntH = NULL;
    uint32_t *pLbaCntL = NULL;

    FDE_PRINTF("%s\n", __FUNCTION__);

    pLbaH      = (uint32_t *)(HalCpu_GetAxiAddr((uint64_t)(&rangeInfo.lbaH)));
    pLbaL      = (uint32_t *)(HalCpu_GetAxiAddr((uint64_t)(&rangeInfo.lbaL)));
    pLbaCntH   = (uint32_t *)(HalCpu_GetAxiAddr((uint64_t)(&rangeInfo.lbaCntH)));
    pLbaCntL   = (uint32_t *)(HalCpu_GetAxiAddr((uint64_t)(&rangeInfo.lbaCntL)));

    BcmErom_MaesGetLbaRange(rangeID, pLbaL, pLbaH, pLbaCntL, pLbaCntH);

    FDE_PRINTF("lba %x %x lbaCnt %x %x \n", rangeInfo.lbaH, rangeInfo.lbaL, rangeInfo.lbaCntH, rangeInfo.lbaCntL);
}

DRAM_CODE void Fde_MonCmd(MsgMon_t *pMsg)
{
    Error_t error = cEcNoError;
    Status_t status = cStatusSuccess;
    FDE_INFO_PAYLOAD_t *pFdeInfoPayload;
    uint32_t nsid = pMsg->param[1], keyPattern = pMsg->param[2];

    pFdeInfoPayload = (FDE_INFO_PAYLOAD_t*)SYSINFO->d.FdeData.all;

    switch (pMsg->param[0])
    {
        case MON_FDE_DUMP:            // FDE 0 NSID
        {
            Fde_DumpInfo(nsid);
        }
            break;
        case MON_FDE_MAES_GET_KEY:    // FDE 1 NSID
        {
            Fde_MAESGetKey(nsid);
        }
            break;
        case MON_FDE_SET_TEST_KEY:    // FDE 2 NSID KEYPATTERN
        {
            Fde_SetTestKey(nsid, keyPattern);
        }
            break;
        case MON_FDE_RESET_ALL_KEY:   // FDE 3
        {
            Fde_ResetAllKey();
        }
            break;
        case MON_FDE_SET_RANGE:       // FDE 4 NSID
        {
            Fde_SetNSRange(nsid, TRUE);
        }
            break;
        case MON_FDE_BACKUP_KEY:      // FDE 5 NSID
        {
            FDE_PRINTF("Backup key\n");
            Fde_BackupKey(nsid);
        }
            break;
        case MON_FDE_DUMP_BACKUP_KEY: // FDE 6
        {
            D_PRINTF("Dump AES backup KEY");

            for (int k = 0; k < FDE_KEY_ARRAY_LEN; k++)
            {
                if (k % 4 == 0) D_PRINTF("\n");
                if (k % 4 != 0) D_PRINTF("  ");
                D_PRINTF("0x%8X", pFdeInfoPayload->FdeKeyInfoBackup.AESKey[k]);
            }
            D_PRINTF("\n");
        }
            break;
        case MON_FDE_RESTORE_KEY:     // FDE 7 NSID
        {
            FDE_PRINTF("Restore key\n");
            Fde_RestoreKey(nsid);
        }
            break;
        case MON_FDE_MAES_RANGE_LOCK: // FDE 8 AESWRITE AESREAD (1: RANGE LOCK ENABLE, 0: RANGE LOCK DISABLE)
        {
            AesWriteEnable_t aesWriteEnable = (pMsg->param[1])? cAesWriteEnable : cAesWriteDisable;
            AesReadEnable_t aesReadEnable   = (pMsg->param[1])? cAesReadEnable : cAesReadDisable;

            Fde_MAESRangeSetting(nsid, aesWriteEnable, aesReadEnable);
        }
            break;

        case MON_FDE_AES_ENABLE:      // FDE 9 ENABLE
        {
            rNvmeDatm.lbaFormat[0].b.AES_EN = pMsg->param[1];
            FDE_PRINTF("AES_EN|%x\n", rNvmeDatm.lbaFormat[0].b.AES_EN);
        }
            break;
        case MON_FDE_DEVICE_FORMAT:   // FDE A
        {
            DeviceDataFormatId_t formatId = DEFAULT_DEVICEDATA_FORMAT;    // Need to update

            FDE_PRINTF("DeviceDataFormat_GetAesEnableStatus|%x default|%d\n", DeviceDataFormat_GetAesEnableStatus(formatId), DEFAULT_DEVICEDATA_FORMAT);
        }
            break;
        case MON_FDE_SET_LOCAL_RANGE:  // FDE B rangeId nsid lbaStart lbaCount
        {
            FDE_PRINTF("rangeID|%x nsid|%x lbaStart|%x lbaCnt|%x \n", pMsg->param[1], pMsg->param[2], pMsg->param[3], pMsg->param[4]);

            Fde_SetLocalRange(pMsg->param[1], pMsg->param[2], pMsg->param[3], pMsg->param[4], TRUE);
        }
            break;
        case MON_FDE_DUMP_RANGE:  // FDE C rangeID
        {
            FDE_PRINTF("DUMP_RANGE\n");

            Status_t status;
            uint32_t rangeIdx;

            AesIpMode_t ipMode;
            status = BcmErom_MaesGetEncIpMode(&ipMode);
            if (status)
                D_PRINTF("Err 1, %d\n", status);
            else
                D_PRINTF("EncIpMode|%d\n", ipMode);

            status = BcmErom_MaesGetDecIpMode(&ipMode);
            if (status)
                D_PRINTF("Err 2, %d\n", status);
            else
                D_PRINTF("DecIpMode|%d\n", ipMode);

            for (rangeIdx = 0; rangeIdx <= pMsg->param[1]; rangeIdx++)
            {
                D_PRINTF("\n --- rangeIdx|%d --- \n", rangeIdx);

                {
                    AesWriteEnable_t aesWrEnable;
                    AesReadEnable_t  aesRdEnable;
                    AesRangeBypass_t bypass;
                    AesRangeValid_t  valid;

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
        }
            break;
        case MON_FDE_SET_RLUT:   // FDE D namespace startRangeIdx rangeCount
        {
            Status_t status = cStatusSuccess;

            status = BcmErom_MaesSetRlut(pMsg->param[1], pMsg->param[2], pMsg->param[3]);
            if (status != cStatusSuccess)
            {
                FDE_PRINTF("BcmErom_MaesSetRlut ret|%d\n", status);
            }
        }
        default:
            break;
    }
}
//-----------------------------------------------------------------------------
/**
    One time initialization for FDE
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Fde_OneTimeInit(void)
{
    FDE_KEY_INFO_t *pAesKeyInfo = NULL;
    uint32_t nsid = 0;
    bool     bTimeout = false;

#if FDE_TEST_KEY
    MEM_COPY(gAesKeyInfo.AESKey, gNistAesKey, BCM_MAES_KEY_SIZE);
    MEM_COPY(gAesKeyInfo.XTSKey, gNistXtsKey, BCM_MAES_KEY_SIZE);
    MEM_COPY(gAesKeyInfo.IV, gNistIvKey, BCM_MAES_IV_SIZE);

    Fde_MAESKeySetting(nsid);
    Fde_MAESRangeSetting(nsid, cAesWriteEnable, cAesReadEnable);
#else
    if(SYSINFO->d.Header.d.SubHeader[cSiAreaFdeData].d.dwValidTag != SI_TAG_FDE)
    {
        // if first time init FDE
        FDE_PRINTF("Sysinfo Tag inValid\n");

        return Fde_FirstTimeInit();
    }
    else
    {
        if (Fde_HeaderCheck()) return cEcError;
        FDE_PRINTF("FDE tag is valid\n");

        // Each namespace is mapping to one locking range
        for (nsid = 0; nsid < SUP_NUM_OF_NAMESPACES; nsid ++)
        {
            if (Fde_SearchKey(nsid, &pAesKeyInfo) == cEcError)
            {
                continue;
            }
            MEM_COPY(gAesKeyInfo.AESKey, pAesKeyInfo->AESKey, BCM_MAES_KEY_SIZE);
            MEM_COPY(gAesKeyInfo.XTSKey, pAesKeyInfo->XTSKey, BCM_MAES_KEY_SIZE);
            MEM_COPY(gAesKeyInfo.IV, pAesKeyInfo->IV, BCM_MAES_IV_SIZE);

            Fde_MAESKeySetting(nsid);
            Fde_MAESRangeSetting(nsid, cAesWriteEnable, cAesReadEnable);
        }
    }
#endif

    return cEcNoError;
}
//-----------------------------------------------------------------------------
/**
    FDE set range to each namespace

    @param[in]:
        nsid          : ID number of nameSpace
        isResetRange  : TRUE : Reset MAES range and key
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Fde_SetNSRange(uint8_t nsid, BOOL isResetRange)
{
    FDE_KEY_INFO_t        *pAesKeyInfo     = NULL;
    FDE_INFO_PAYLOAD_t    *pFdeInfoPayload = NULL;
    __ALIGNED(8) uint32_t pOutputBuf[20] = { 0 };
    __ALIGNED(8) uint32_t pInputBuf[20]  = { 0 };

    pFdeInfoPayload = (FDE_INFO_PAYLOAD_t*)(&SYSINFO->d.FdeData.all);
    pAesKeyInfo = &pFdeInfoPayload->FdeKeyInfo[nsid];

    if(!isResetRange)
        if (Fde_SearchKey(nsid, &pAesKeyInfo)) return cEcError;

    if (HalEhsm_BcmGenRanBits(FDE_MAES_MKEK_BIT, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pOutputBuf)))
    {
        FDE_PRINTF("Gen MEK fail\n");
        gTraceLogFde.genKeyFail[nsid] = TRUE;
        TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));
        return cEcError;
    }

    MEM_COPY(gAesKeyInfo.AESKey, pOutputBuf, BCM_MAES_KEY_SIZE);
    MEM_COPY(gAesKeyInfo.XTSKey, &pOutputBuf[8], BCM_MAES_KEY_SIZE);
    MEM_COPY(gAesKeyInfo.IV, &pOutputBuf[16], BCM_MAES_IV_SIZE);

    // Set MAES
    Fde_MAESRangeSetting(nsid, cAesWriteEnable, cAesReadEnable);
    Fde_MAESKeySetting(nsid);

    // Save MEK
    MEM_COPY(pFdeInfoPayload->FdeKeyInfo[nsid].AESKey, pOutputBuf, BCM_MAES_KEY_SIZE);
    MEM_COPY(pFdeInfoPayload->FdeKeyInfo[nsid].XTSKey, &pOutputBuf[8], BCM_MAES_KEY_SIZE);
    MEM_COPY(pFdeInfoPayload->FdeKeyInfo[nsid].IV, &pOutputBuf[16], BCM_MAES_IV_SIZE);

    pFdeInfoPayload->FdeKeyInfo[nsid].AESKeyType      = FDE_KEY_TYPE;
    pFdeInfoPayload->FdeKeyInfo[nsid].NameSpaceIdx0   = nsid;
    pFdeInfoPayload->FdeKeyInfo[nsid].StartLba        = 0;
    pFdeInfoPayload->FdeKeyInfo[nsid].SecCnt          = DWORD_MASK;
    pFdeInfoPayload->FdeKeyInfo[nsid].Checksum        = Fde_CaculateCheckSum(pAesKeyInfo);

    SyIn_Synchronize(SI_AREA_FDE, SYSINFO_WRITE, SI_SYNC_BY_FDE, SI_REQUEST_DEFAULT_ID, NULL, TRUE);

    return cEcNoError;
}

// for test only
DRAM_CODE Error_t Fde_SetLocalRange(uint8_t rangeID, uint32_t nsid, uint32_t lbaS, uint32_t lbaCnt, BOOL isResetRange)
{
    __ALIGNED(8) uint32_t pOutputBuf[20] = { 0 };
    __ALIGNED(8) uint32_t pInputBuf[20] = { 0 };

    if (HalEhsm_BcmGenRanBits(FDE_MAES_MKEK_BIT, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pOutputBuf)))
    {
        FDE_PRINTF("Gen MEK fail\n");
        return cEcError;
    }

    MEM_COPY(gAesKeyInfo.AESKey, pOutputBuf, BCM_MAES_KEY_SIZE);
    MEM_COPY(gAesKeyInfo.XTSKey, &pOutputBuf[8], BCM_MAES_KEY_SIZE);
    MEM_COPY(gAesKeyInfo.IV, &pOutputBuf[16], BCM_MAES_IV_SIZE);

    // Set MAES
    Fde_MAESLocalRangeSetting(rangeID, nsid, lbaS, lbaCnt, cAesWriteEnable, cAesReadEnable);
    Fde_MAESKeySetting(rangeID);

    return cEcNoError;
}
//-----------------------------------------------------------------------------
/**
    FDE Reset All Namespace Aes Key
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Fde_ResetAllKey(void)
{
    Error_t error;
    uint8_t nsid = 0;
    FDE_PRINTF("%s\n", __FUNCTION__);

    for (nsid = 0; nsid < SUP_NUM_OF_NAMESPACES; nsid++)
    {
        error = Fde_SetNSRange(nsid , TRUE);
        if (error) return error;
    }

    return cEcNoError;
}
//-----------------------------------------------------------------------------
/**
    FDE backup AES key to sysinfo
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Fde_BackupKey(uint32_t nsid)
{
    Error_t             error = cEcNoError;
    FDE_INFO_PAYLOAD_t  *pFdeInfoPayload = NULL;

    pFdeInfoPayload = (FDE_INFO_PAYLOAD_t*)(&SYSINFO->d.FdeData.all);
    D_PRINTF("AES KEY backup before:", nsid);

    for (int k = 0; k < FDE_KEY_ARRAY_LEN; k++)
    {
        if (k % 4 == 0) D_PRINTF("\n");
        if (k % 4 != 0) D_PRINTF("  ");
        D_PRINTF("0x%8X", pFdeInfoPayload->FdeKeyInfoBackup.AESKey[k]);
    }
    D_PRINTF("\n");

    MEM_COPY(&pFdeInfoPayload->FdeKeyInfoBackup, &pFdeInfoPayload->FdeKeyInfo[nsid], sizeof(FDE_KEY_INFO_t));

    D_PRINTF("AES KEY backup after", nsid);
    for (int k = 0; k < FDE_KEY_ARRAY_LEN; k++)
    {
        if (k % 4 == 0) D_PRINTF("\n");
        if (k % 4 != 0) D_PRINTF("  ");
        D_PRINTF("0x%8X", pFdeInfoPayload->FdeKeyInfoBackup.AESKey[k]);
    }

    return error;
}
//-----------------------------------------------------------------------------
/**
    FDE Restore backup Key
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Fde_RestoreKey(uint32_t nsid)
{
    Error_t             error = cEcNoError;
    FDE_INFO_PAYLOAD_t  *pFdeInfoPayload = NULL;

    pFdeInfoPayload = (FDE_INFO_PAYLOAD_t*)(&SYSINFO->d.FdeData.all);

    D_PRINTF("AES KEY[0] before:", nsid);

    for (int k = 0; k < FDE_KEY_ARRAY_LEN; k++)
    {
        if (k % 4 == 0) D_PRINTF("\n");
        if (k % 4 != 0) D_PRINTF("  ");
        D_PRINTF("0x%8X", pFdeInfoPayload->FdeKeyInfo[nsid].AESKey[k]);
    }
    D_PRINTF("\n");

    MEM_COPY(&pFdeInfoPayload->FdeKeyInfo[nsid], &pFdeInfoPayload->FdeKeyInfoBackup, sizeof(FDE_KEY_INFO_t));

    D_PRINTF("AES KEY[0] before:", nsid);

    for (int k = 0; k < FDE_KEY_ARRAY_LEN; k++)
    {
        if (k % 4 == 0) D_PRINTF("\n");
        if (k % 4 != 0) D_PRINTF("  ");
        D_PRINTF("0x%8X", pFdeInfoPayload->FdeKeyInfo[nsid].AESKey[k]);
    }
    D_PRINTF("\n");

    MEM_COPY(gAesKeyInfo.AESKey, pFdeInfoPayload->FdeKeyInfo[nsid].AESKey, BCM_MAES_KEY_SIZE);
    MEM_COPY(gAesKeyInfo.XTSKey, pFdeInfoPayload->FdeKeyInfo[nsid].XTSKey, BCM_MAES_KEY_SIZE);
    MEM_COPY(gAesKeyInfo.IV, pFdeInfoPayload->FdeKeyInfo[nsid].IV, BCM_MAES_IV_SIZE);

    Fde_MAESRangeSetting(nsid, cAesWriteEnable, cAesReadEnable);
    Fde_MAESKeySetting(nsid);

    return error;
}

//-----------------------------------------------------------------------------
/**
    FDE Set test key to specified namespace
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Fde_SetTestKey(uint32_t nsid, uint32_t keyPattern)
{
    FDE_PRINTF("%s\n", __FUNCTION__);

    switch (keyPattern) {
        case 0:
        {
            MEM_COPY(gAesKeyInfo.AESKey, gKicAesKey_1, BCM_MAES_KEY_SIZE);
            MEM_COPY(gAesKeyInfo.XTSKey, gKicXtsKey_1, BCM_MAES_KEY_SIZE);
            MEM_COPY(gAesKeyInfo.IV, gKicIvKey_1, BCM_MAES_IV_SIZE);
        }
            break;
        case 1:
        {
            MEM_COPY(gAesKeyInfo.AESKey, gKicAesKey_2, BCM_MAES_KEY_SIZE);
            MEM_COPY(gAesKeyInfo.XTSKey, gKicXtsKey_2, BCM_MAES_KEY_SIZE);
            MEM_COPY(gAesKeyInfo.IV, gKicIvKey_2, BCM_MAES_IV_SIZE);
        }
            break;
        case 2:
        {
            MEM_COPY(gAesKeyInfo.AESKey, gNistAesKey, BCM_MAES_KEY_SIZE);
            MEM_COPY(gAesKeyInfo.XTSKey, gNistXtsKey, BCM_MAES_KEY_SIZE);
            MEM_COPY(gAesKeyInfo.IV, gNistIvKey, BCM_MAES_IV_SIZE);
        }
            break;
        default:
            break;
    }

    Debug_DumpMemU8((uint32_t)gAesKeyInfo.AESKey, 32);
    FDE_PRINTF("--\n", __FUNCTION__);

    Debug_DumpMemU8((uint32_t)gAesKeyInfo.XTSKey, 32);
    FDE_PRINTF("--\n", __FUNCTION__);

    Debug_DumpMemU8((uint32_t)gAesKeyInfo.IV, 32);
    FDE_PRINTF("--\n", __FUNCTION__);

    Fde_MAESRangeSetting(nsid, cAesWriteEnable, cAesReadEnable);
    Fde_MAESKeySetting(nsid);
}
//-----------------------------------------------------------------------------
/**
    FDE Sysinfo Area Header Check
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Fde_HeaderCheck(void)
{
    FDE_AREA_HEADER_t    *pFdeAreaHeader;

    pFdeAreaHeader = (FDE_AREA_HEADER_t*)(&SYSINFO->d.FdeData.all);

    if ((pFdeAreaHeader->FDEValidTag != SI_TAG_FDE)
     || (pFdeAreaHeader->NumOfNameSpace != SUP_NUM_OF_NAMESPACES)
     || (pFdeAreaHeader->AESKeyType != FDE_KEY_TYPE))
    {
        FDE_PRINTF("tag|%x NS|%x type|%x\n", pFdeAreaHeader->FDEValidTag, pFdeAreaHeader->NumOfNameSpace, pFdeAreaHeader->AESKeyType);
        return cEcError;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    FDE Search Key
    @param[in]:
        Namespace  : ID Number of NameSpace
        pAesKeyInfo: Pointer Pointer of AesKeyInfo

    Note!: Need to sync sysinfo after search key
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Fde_SearchKey(uint8_t nsid, FDE_KEY_INFO_t **pAesKeyInfo)
{
    FDE_INFO_PAYLOAD_t   *pFdeInfoPayload = NULL;

    pFdeInfoPayload = (FDE_INFO_PAYLOAD_t *)SYSINFO->d.FdeData.all;
    *pAesKeyInfo = &pFdeInfoPayload->FdeKeyInfo[nsid];

    if (((*pAesKeyInfo)->NameSpaceIdx0 == nsid)           // NSID Check
     && ((*pAesKeyInfo)->AESKeyType    == FDE_KEY_TYPE)   // Key Type Check
     && ((*pAesKeyInfo)->Checksum      == Fde_CaculateCheckSum(*pAesKeyInfo)))
    {
        return cEcNoError;
    }
    // FDE_PRINTF("NS|%x type|%x Checksum|%x\n", (*pAesKeyInfo)->NameSpaceIdx0, (*pAesKeyInfo)->AESKeyType, (*pAesKeyInfo)->Checksum);

    FDE_PRINTF("Search Key Fail, NameSpace[%d]\n", nsid);
    gTraceLogFde.searchKeyFail[nsid] = TRUE;
    TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));

    return cEcError;
}

//-----------------------------------------------------------------------------
/**
    FDE Caculate Check Sum

    @param[in]:
        pAesKeyInfo: pointer of AES Key Information
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t Fde_CaculateCheckSum(FDE_KEY_INFO_t *pAesKeyInfo)
{
    uint32_t checkSum = 0;
    uint32_t *ptr;

    for (ptr = (uint32_t *)pAesKeyInfo; ptr < &pAesKeyInfo->Checksum; ptr++)
    {
        checkSum += *ptr;
    }

    return checkSum;
}

//-----------------------------------------------------------------------------
/**
    FDE reset key when format/sanitize crypto erase 

    @param[in]:
        pCmd    : Admin command entry
        opCpode : Command operation
**/
//-----------------------------------------------------------------------------
Error_t Fde_FormatResetKey(IpcAdminCmdEntry_t* pCmd, uint32_t opCode)
{
    Error_t error = cEcNoError;    
    TimerTick_t lastTick      = HalTimer_ReadGlobalTimerTick();

    Debug_Log(cLogFde, cLogInfo, ("[FDE] op|0x%2x nsid|0x%x flag|0x%x\n", opCode, pCmd->fde.nsid, pCmd->fde.flag));
    switch (opCode)
    {
        case cExtraOpFormat:
        {
            if (pCmd->fde.nsid == DWORD_MASK)
            {
                IPCCEx2Buffer_t bufferSyncEntry;
                MEM_CLR((void *)&bufferSyncEntry, sizeof(IPCCEx2Buffer_t));

                if (pCmd->fde.flag) Fde_ResetAllKey();

                bufferSyncEntry.opCode = cBufferOpFormat;
                bufferSyncEntry.nsId   = WORD_MASK;
                bufferSyncEntry.dw10   = pCmd->fde.dw10;

                do
                {   
                    if (HalTimer_GetElapsedTimeSec(lastTick) > FDE_IPCC_TIMEOUT)
                    {
                        Debug_Log(cLogFde, cLogError, ("[FDE] Format all ns IPCC time out\n"));
                        gTraceLogFde.fdeTimeout = cExtraOpFormat;
                        TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));
                        break;
                    }
                    error = Extra_SendSyncMsg(cEx2Buffer_SqSyncCmd, &bufferSyncEntry, sizeof(IPCCEx2Buffer_t));
                } while (error != cEcNoError);
            }
            else
            {
                IPCCEx2Buffer_t bufferSyncEntry;
                MEM_CLR((void *)&bufferSyncEntry, sizeof(IPCCEx2Buffer_t));

                if (pCmd->fde.flag) Fde_SetNSRange(pCmd->fde.nsid, TRUE);

                bufferSyncEntry.opCode = cBufferOpFormat;
                bufferSyncEntry.nsId   = pCmd->fde.nsid;
                bufferSyncEntry.dw10   = pCmd->fde.dw10;

                do
                {   
                    if (HalTimer_GetElapsedTimeSec(lastTick) > FDE_IPCC_TIMEOUT)
                    {
                        Debug_Log(cLogFde, cLogError, ("[FDE] Format 1 ns IPCC time out\n"));
                        gTraceLogFde.fdeTimeout = cExtraOpFormat;
                        TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));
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

            Fde_ResetAllKey();

            adminStsEntry.pCallBackState = pCmd->pCallBackState;
            adminStsEntry.hostCmdId      = pCmd->hostCmdId;
            adminStsEntry.state          = TRUE;
            adminStsEntry.isMiCmd        = pCmd->isMiCmd;

            do
            {
                if (HalTimer_GetElapsedTimeSec(lastTick) > FDE_IPCC_TIMEOUT)
                {
                    Debug_Log(cLogFde, cLogError, ("[FDE] Sanitize IPCC time out\n"));
                    gTraceLogFde.fdeTimeout = cExtraOpFdeSanitize;
                    TRACELOG_RECORD_INFO(cTrSecFde, &gTraceLogFde, sizeof(TraceLogFde_t));

                    break;
                } 
                error = Extra_SendSyncMsg(cExAd_SqAdCmd, &adminStsEntry, sizeof(IpcAdminStatusEntry_t));
            } while (error != cEcNoError);
        }  
            break;
        default:
            Debug_Log(cLogFde, cLogInfo, ("[FDE] Err op|0x%2x \n", opCode));
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
        Dump key information of namespace

        @param[in]:
            Namespace: ID Number of NameSpace
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Fde_DumpInfo(uint32_t nsid)
{
    uint8_t i = nsid, k;
    FDE_INFO_PAYLOAD_t *pFdeInfoPayload;

    pFdeInfoPayload = (FDE_INFO_PAYLOAD_t*)(&SYSINFO->d.FdeData.all);
    D_PRINTF("\n");
    D_PRINTF("==============FDE SYSINFO HEADER==============\n");
    D_PRINTF("        FDEValidTag:    0x%8X            \n", pFdeInfoPayload->FdeAreaHeader.FDEValidTag);
    D_PRINTF("        NumOfNameSpace: 0x%8X            \n", pFdeInfoPayload->FdeAreaHeader.NumOfNameSpace);
    D_PRINTF("        AESKeyType:     0x%8X            \n", pFdeInfoPayload->FdeAreaHeader.AESKeyType);
    D_PRINTF("==============FDE SYSINFO HEADER==============\n");
    // for (i = 0; i < 16; i ++) // EJ5 maximum namespace
    {
        D_PRINTF("\n");
        D_PRINTF("=================FDE KEY INFO[%d]=============\n", i);
        D_PRINTF("NsId0:      0x%8X  ", pFdeInfoPayload->FdeKeyInfo[i].NameSpaceIdx0);
        D_PRINTF("AESKeyType: 0x%8X\n", pFdeInfoPayload->FdeKeyInfo[i].AESKeyType);
        D_PRINTF("StartLba:   0x%8X  ", pFdeInfoPayload->FdeKeyInfo[i].StartLba);
        D_PRINTF("SecCnt:     0x%8X\n", pFdeInfoPayload->FdeKeyInfo[i].SecCnt);
        D_PRINTF("ChkSum:     0x%8X                 \n", pFdeInfoPayload->FdeKeyInfo[i].Checksum);
        D_PRINTF("==============================================\n");
        D_PRINTF("AES KEY:                                      ");

        for (k = 0; k < FDE_KEY_ARRAY_LEN; k++)
        {
            if (k % 4 == 0) D_PRINTF("\n");
            if (k % 4 != 0) D_PRINTF("  ");
            D_PRINTF("0x%8X", pFdeInfoPayload->FdeKeyInfo[i].AESKey[k]);
        }
        D_PRINTF("\n");
        D_PRINTF("XTS KEY:");
        for (k = 0; k < FDE_KEY_ARRAY_LEN; k++)
        {
            if (k % 4 == 0) D_PRINTF("\n");
            if (k % 4 != 0) D_PRINTF("  ");
            D_PRINTF("0x%8X", pFdeInfoPayload->FdeKeyInfo[i].XTSKey[k]);
        }
        D_PRINTF("\n");
        D_PRINTF("IV:");
        for (k = 0; k < FDE_IV_ARRAY_LEN; k++)
        {
            if (k % 4 == 0) D_PRINTF("\n");
            if (k % 4 != 0) D_PRINTF("  ");
            D_PRINTF("0x%8X", pFdeInfoPayload->FdeKeyInfo[i].IV[k]);
        }
        D_PRINTF("\n");
        D_PRINTF("==============================================\n");

    }
    return cEcNoError;
}
//-----------------------------------------------------------------------------
/**
    AES256 ECB mode Encrypt or Decrypt data

    @param[in]:
        pDataBuf: The data buffer pointer
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Fde_AesProcessing(uint32_t *pDataBuf, bool isEncrypt, uint32_t dataLenByte)
{
    Error_t error = cEcNoError;
    uint32_t *pKey = NULL;
    uint32_t *pInputBuf = pDataBuf;
    uint32_t *pOutputBuf = pDataBuf;

    if (HalEhsm_BcmAesZeroize()) error = cEcError;
    if (HalEhsm_BcmAesInit((isEncrypt) ? cAesEncrypt : cAesDecrypt, cAesKey256bit, cAesEcb, 0)) error = cEcError;
    if (HalEhsm_BcmAesLoadKey(cAesKey256bit, LOAD_RKEK, 0, 0)) error = cEcError;
    if (HalEhsm_BcmAesProcess((uint32_t *)HalCpu_GetAxiAddr((uint64_t)pInputBuf),
                              (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pOutputBuf),
                              dataLenByte, 1, 1000000000, 1, NULL, NULL)) error = cEcError;

    D_PRINTF("pOutputBuf:\n");
    Debug_DumpMemU8((uint32_t) pOutputBuf, dataLenByte);

    return error;
}
