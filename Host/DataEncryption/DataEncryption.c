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
//
//! @file
//! @brief NVME module middle layer APIs
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "DataEncryption.h"
#include "BcmPie.h"
#include "RegNvmeDatm.h"
#include "RegNvmeCmdf.h"
#include "FwConfig.h"
#include "SharedVarsSoc.h"
#include "NvmeAdminCommands.h"
#include "HalEhsmMedia.h"
#include "RegWtmBiu.h"
#include "Tcg.h"
#include "TcgCommon.h"
#include "Fde.h"
#include "SysInfo.h"
#include "SysInfoCommon.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static Error_t GetEhsmVersion(void);
static Error_t LoadEhsmPie(void* pBuffer);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
static __ALIGNED(BCM_DATA_ALIGN) uint32_t password[8] = {0x11112222, 0x33334444, 0x55556666, 0x77778888, 0x9999aaaa, 0xbbbbcccc, 0xddddeeee, 0xffff0000};
static __ALIGNED(BCM_DATA_ALIGN) uint32_t pKekWrap[32] = {0};
static __ALIGNED(BCM_DATA_ALIGN) uint32_t pMekWrap[32] = {0};
static __ALIGNED(BCM_DATA_ALIGN) uint32_t gBcmVersion[3] = {0};
ATTR_SECTION(DRAM_DATA) static __ALIGNED(BCM_DATA_ALIGN) uint32_t gKeyBuffer[MAX_KEY_BUF_SIZE_WORD] = {0};
ATTR_SECTION(DRAM_DATA) static __ALIGNED(BCM_DATA_ALIGN) uint32_t gSigBuffer[MAX_SIG_BUF_SIZE_WORD] = {0};
static __ALIGNED(BCM_DATA_ALIGN) uint8_t  gNsRange[MAX_ENCYRPTION_NS_NUMBER] = {0};
static uint32_t gRangeIndex = 0;
__ALIGNED(BCM_DATA_ALIGN) KEY_INFO_t gAesKey = {0};

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    @ brief  Get Ehsm Version

    @param[in]   pBuffer: the Image data point

    @return     Error_t   cEcNoError: get version success
                          cEcError: get version fail
**/
//-----------------------------------------------------------------------------
static Error_t GetEhsmVersion(void)
{
    Error_t error = cEcNoError;

    error = HalEhsm_BcmGetVersionInfo((uint8_t*)(uint32_t)HalCpu_GetAxiAddr((uint64_t)gBcmVersion));
    if(error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogInfo,("Failed to get eHSM version, 0x%x, 0x%x, 0x%x\n", gBcmVersion[0], gBcmVersion[1], gBcmVersion[2]));
        return cEcError;
    }
    else
    {
        Debug_Log(cLogHost, cLogInfo,("Succeeded to get eHSM version, 0x%x, 0x%x, 0x%x\n", gBcmVersion[0], gBcmVersion[1], gBcmVersion[2]));
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @ brief  Load the Ehsm PIE image

    @param[in]   pBuffer: the Image data point

    @return     Error_t   cEcNoError: no error
                          cEcError : load fail
**/
//-----------------------------------------------------------------------------
static Error_t LoadEhsmPie(void* pBuffer)
{
    TraceLogTcg_t traceLogTcg;
    Error_t error = cEcNoError;
    Status_t status = cStatusSuccess;
    Debug_Log(cLogHost, cLogInfo,("Loading PIE into eHSM..."));
    status = HalEhsm_PieImageParseAndLoad(pBuffer, gKeyBuffer, MAX_KEY_BUF_SIZE_WORD, gSigBuffer, MAX_SIG_BUF_SIZE_WORD);
    
    if(status != cStatusSuccess)
    {
        traceLogTcg.status     = (uint32_t)status;
        traceLogTcg.errorState = PIE_IMAGE_LOAD_FAIL;
        TRACELOG_RECORD_INFO(cTrSecTcg, &traceLogTcg, sizeof(TraceLogTcg_t));
        
        Debug_Log(cLogHost, cLogInfo,("Failed to load PIE image, error = %d\n", error));
        return cEcError;
    }
    Debug_Log(cLogHost, cLogInfo,("Done\n"));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @ brief Init the data encryption for hardware

    @param[in]   None

    @return      None
**/
//-----------------------------------------------------------------------------
/*void DataEncryption_Init(void)
{
    Error_t error = cEcNoError;

    Debug_Log(cLogHost, cLogInfo,("DataEncryption_Init\n"));
    for(uint32_t i = 0 ;i < MAX_ENCYRPTION_NS_NUMBER;i++)
    {
        gNsRange[i] = U8_ALL_BIT_SET;
    }

    // Disable Qarb
    HalNvme_QArbEnable(false);

    // Init BCM
    GetEhsmVersion();
    LoadEhsmPie(bcmPieRom);
    GetEhsmVersion();

    error = HalEhsm_MaesOneTimeInit(ccAesOperation, ccAesOperation, AES_IV_MODE);
    if(error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogInfo, ("BcmApi_Maes_OneTimeInit ret:%d\n", error));
    }
    error = HalEhsm_MreOneTimeInit(AES_IV_MODE);
    if(error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogInfo, ("BcmApi_Mre_OneTimeInit ret:%d\n", error));
    }
    //Init Key for MAES
    DataEncryption_MaesInit(DEFAULT_ENCRYPTION_NSID - 1,
                            DEFAULT_ENCRYPTION_START_RANGE_INDEX,
                            DEFAULT_ENCRYPTION_RANGE_COUNT,
                            DEFAULT_ENCRYPTION_START_LBA,
                            DEFAULT_ENCRYPTION_LBA_COUNT);

    // Enable Qarb
    HalNvme_QArbEnable(true);
    // rNvmeDatm.lbaFormat[0].b.AES_EN = AES_ENABLE;
    Debug_Log(cLogHost, cLogInfo,("DataEncryption_Init done! AES|%d\n",rNvmeDatm.lbaFormat[0].b.AES_EN));
}

void DataEncryption_MaesInit(uint32_t namespaceIndex, uint32_t startRangeIndex, uint32_t rangeCount, uint64_t lbaStartAddress, uint64_t lbaCount)
{
    Error_t     error = cEcNoError;
    uint32_t RangeCount = 0;
    uint32_t       nsId = namespaceIndex + 1;

    uint64_t startLba = 0;
    NvmeNamespaceBaseLba_t* pBlba = (NvmeNamespaceBaseLba_t *)(&startLba);

    uint32_t startRange = 0;
    uint32_t   endRange = 0;

    if(gNsRange[namespaceIndex] == U8_ALL_BIT_SET)
    {
        gNsRange[namespaceIndex] = gRangeIndex;
        ++gRangeIndex;
    }
    startRange = gNsRange[namespaceIndex];
    endRange   = startRange + 1;

    pBlba->b.nsId1 = nsId;
    pBlba->b.lba   = lbaStartAddress;
    Debug_Log(cLogHost, cLogInfo,("DataEncryption_MaesInit nsid:%d startRange:%d endRange:%d gRangeCnt:%d, lbaStartAddress:0x%X%08X, lbaCount:0x%X%08X, startLba:0x%X%08X\n", nsId, startRange, endRange, rangeCount, HIGH32(lbaStartAddress), LOW32(lbaStartAddress), HIGH32(lbaCount), LOW32(lbaCount), HIGH32(startLba), LOW32(startLba)));

    // Set RLUT
    error = HalEhsm_MaesSetRlut(namespaceIndex, startRange, rangeCount); //uint32_t namespaceIndex, uint32_t startRangeIndex, uint32_t rangeCount
    if(error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogInfo, ("BcmApi_Maes_SetRlut ret =%d\n", error));
        //Generate KeK and Mek
        Debug_Log(cLogHost, cLogInfo, ("BcmApi_KeyManagement_GenerateKek password:0x%x \n", (uint32_t)password));
        Debug_DumpMemU32((uint32_t)password, sizeof(password));
    }
    for( RangeCount = startRange; RangeCount <= endRange; RangeCount++)
    {
        error = HalEhsm_KeyManagementGenerateKek(RangeCount, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)password), 32, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pKekWrap));
        if(error != cEcNoError)
        {
            Debug_Log(cLogHost, cLogInfo, ("BcmApi_KeyManagement_GenerateKek ret =%d pKekWrap:0x%x \n", error, (uint32_t)pKekWrap));
            Debug_DumpMemU32((uint32_t)pKekWrap, sizeof(pKekWrap));
        }
        error = HalEhsm_KeyManagementGenerateMek(RangeCount, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)password), 32, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pKekWrap), (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pMekWrap));
        if(error != cEcNoError)
        {
            Debug_Log(cLogHost, cLogInfo, ("BcmApi_KeyManagement_GenerateMek ret =%d pMekWrap:0x%x \n", error, (uint32_t)pMekWrap));
            Debug_DumpMemU32((uint32_t)pMekWrap, sizeof(pMekWrap));
        }
        //3> Set Key
        error = HalEhsm_MaesSetRangeMek(RangeCount, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)password), 32, (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pMekWrap), (uint32_t *)HalCpu_GetAxiAddr((uint64_t)pKekWrap));
        if(error != cEcNoError)
        {
            Debug_Log(cLogHost, cLogInfo, ("BcmApi_Maes_SetRangeMek ret =%d\n", error));
        }

        error = HalEhsm_MaesSetLbaRange(RangeCount, startLba, lbaCount);
        // error = HalEhsm_MaesSetLbaRange(RangeCount, 0, lbaCount);
        if(error != cEcNoError)
        {
            Debug_Log(cLogHost, cLogInfo, ("BcmApi_Maes_SetLbaRange ret =%d\n", error));
        }
        error = HalEhsm_MaesSetRangeLock(RangeCount, ccAesRangeUnlock, ccAesRangeUnlock);
        if(error != cEcNoError)
        {
            Debug_Log(cLogHost, cLogInfo, ("BcmApi_Maes_SetRangeLock ret =%d\n", error));
        }
    }
}

void EhsmErom_Init(void)
{
    Debug_Log(cLogHost, cLogInfo,("EhsmErom_Init\n"));

    HalNvme_QArbEnable(false);

    GetEhsmVersion();
    LoadEhsmPie(bcmPieRom);
    GetEhsmVersion();

    HalNvme_QArbEnable(true);
    Debug_Log(cLogHost, cLogInfo,("EhsmErom_Init done!\n"));
}*/

// performance test 1
DRAM_CODE void DataEncryption_Init1(void)
{
    FDE_KEY_INFO_t      *pAesKeyInfo = NULL;
    FDE_INFO_PAYLOAD_t  *pFdeInfoPayload = NULL;
    Status_t status = cStatusSuccess;
    Error_t  error = cEcNoError;
    uint64_t startLba = 0;
    uint32_t rangeID = 0;
    uint32_t nsId = DEFAULT_ENCRYPTION_NSID;
    NvmeNamespaceBaseLba_t* pBlba = (NvmeNamespaceBaseLba_t *)(&startLba);
    __ALIGNED(8) uint32_t pOutputBuf[20] = { 0 };

    pFdeInfoPayload = (FDE_INFO_PAYLOAD_t*)(&smSysInfoM7->d.FdeData.all);

    pBlba->b.nsId1 = nsId;
    pBlba->b.lba   = DEFAULT_ENCRYPTION_START_LBA;
    Debug_Log(cLogHost, cLogInfo,("DataEncryption_Init1\n"));

    // 1> Disable Qarb
    HalNvme_QArbEnable(false);

    // 2> Init BCM
    Debug_Log(cLogHost, cLogInfo, ("Root of trust status:%X\n", rBiu.rootOfTrustSetupStatus.all));
    GetEhsmVersion();
    if (!rBiu.rootOfTrustSetupStatus.b.PIE_LOAD_STATUS)
        LoadEhsmPie(bcmPieRom);
    GetEhsmVersion();

    status = BcmErom_MaesInit();
    if(status != cStatusSuccess)
    {
        Debug_Log(cLogHost, cLogInfo, ("BcmErom_MaesInit ret:%d\n", status));
    }

    status = BcmErom_MreInit();
    if(status != cStatusSuccess)
    {
        Debug_Log(cLogHost, cLogInfo, ("BcmErom_MreInit ret:%d\n", status));
    }

    status = BcmErom_MaesKeyRamZeroize();
    if (status != cStatusSuccess)
    {
        Debug_Log(cLogHost, cLogInfo, ("BcmErom_MaesKeyRamZeroize ret:%d\n", status));
    }

    status = BcmErom_MaesSetEncIpMode(cAesOperation);
    if (status != cStatusSuccess)
    {
        Debug_Log(cLogHost, cLogInfo, ("BcmErom_MaesSetEncIpMode ret:%d\n", status));
    }

    status = BcmErom_MaesSetDecIpMode(cAesOperation);
    if (status != cStatusSuccess)
    {
        Debug_Log(cLogHost, cLogInfo, ("BcmErom_MaesSetDecIpMode ret:%d\n", status));
    }

    #if (TCG_ENABLE)
    // Enable global range record in FDE, disable in TCG
    status = BcmErom_MaesSetRangeRecord(cRangeRecordEnable, cRangeRecordEnable);
    if (status != cStatusSuccess)
    {
        Debug_Log(cLogHost, cLogInfo, ("BcmErom_MaesSetRangeRecord ret:%d\n", status));
    }

    //1> set RLUT
    error = BcmErom_MaesSetRlut(0, 0, 1); //uint32_t namespaceIndex, uint32_t startRangeIndex, uint32_t rangeCount
    if(error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogInfo, ("BcmApi_Maes_SetRlut ret =%d\n", error));
    }

    // LBA of each namespace is 0, Length is 0xFFFFFFFF
    status = BcmErom_MaesSetLbaRange(rangeID, U64_TO_U32_L(startLba), U64_TO_U32_H(startLba), DWORD_MASK, DWORD_MASK);
    if (status != cStatusSuccess)
    {
        TCG_PRINTF("BcmApi_Maes_SetLbaRange ret =%d\n", status);
    }

    status = BcmErom_MaesSetRangeWriteEnable(rangeID, cAesWriteEnable);
    if (status != cStatusSuccess)
    {
        TCG_PRINTF("BcmErom_MaesSetRangeWriteEnable ret =%d\n", status);
    }

    status = BcmErom_MaesSetRangeReadEnable(rangeID, cAesReadEnable);
    if (status != cStatusSuccess)
    {
        TCG_PRINTF("BcmErom_MaesSetRangeReadEnable ret =%d\n", status);
    }

    status = BcmErom_MaesSetRangeValid(rangeID, cAesRangeValid);
    if (status != cStatusSuccess)
    {
        TCG_PRINTF("BcmErom_MaesSetRangeValid ret =%d\n", status);
    }

    status = BcmErom_MaesSetRangeBypass(rangeID, cAesOperate);
    if (status != cStatusSuccess)
    {
        TCG_PRINTF("BcmErom_MaesSetRangeBypass ret =%d\n", status);
    }

    status = BcmErom_MaesSetRangeKeySize(rangeID, 256);
    if (status != cStatusSuccess)
    {
        TCG_PRINTF("BcmErom_MaesSetRangeKeySize|%d\n", status);
    }

    status = BcmErom_MaesSetKey(rangeID, (uint32_t*)gAesKey.AESKey);
    if (status != cStatusSuccess)
    {
        TCG_PRINTF("BcmErom_MaesSetKey|%d\n", status);
    }

    status = BcmErom_MaesSetXtsKey(rangeID, (uint32_t*)gAesKey.XTSKey);
    if (status != cStatusSuccess)
    {
        TCG_PRINTF("BcmErom_MaesSetXtsKey|%d\n", status);
    }

    status = BcmErom_MaesSetIv(rangeID, (uint32_t*)gAesKey.IV);
    if (status != cStatusSuccess)
    {
        TCG_PRINTF("BcmErom_MaesSetIv|%d\n", status);
    }
    
        #if (!CO_SUPPORT_CNL) 
        // if CNL is enable, this code must be commented
        // set global range for NS2 ~ NS16 to range table and key
        U64 nsid = 2; // NSID is 1-based to setting in LBA, NSID 1 has been set previously
        for (uint8_t i = LOCKING_RANGE_CNT + 1; i < (LOCKING_RANGE_CNT + 1 + (MAX_NAMESPACE_CNT - 1)); i++)
        {  
            pAesKeyInfo = &pFdeInfoPayload->FdeKeyInfo[nsid];

            MEM_COPY(gAesKey.AESKey, pAesKeyInfo->AESKey, BCM_MAES_KEY_SIZE);
            MEM_COPY(gAesKey.XTSKey, pAesKeyInfo->XTSKey, BCM_MAES_KEY_SIZE);
            MEM_COPY(gAesKey.IV, pAesKeyInfo->IV, BCM_MAES_IV_SIZE);

            // TCG_PRINTF("set global range ii|%d\n", ii);
            AplSM_MAESGlobalRangeSetting(i, (nsid << 55), 0xFFFFFFFFFFFFFFFF);
            nsid++;

            AplSM_MAESKeySetting(i, gAesKey.AESKey, gAesKey.XTSKey, gAesKey.IV);
            TCG_PRINTF("Set NSID|%d AES|%x XTS|%x IV|%x\n", nsid, gAesKey.AESKey[0], gAesKey.XTSKey[0], gAesKey.IV[0]);
        }

        // set RLUT
        for (uint8_t i = 1; i < MAX_NAMESPACE_CNT; i++)
        {
            status = BcmErom_MaesSetRlut(i, LOCKING_RANGE_CNT + i, 1);
            // TCG_PRINTF("RLUT gRangeCnt|%d\n", gRangeCnt);
            if (status != cStatusSuccess)
            {
                TCG_PRINTF("BcmErom_MaesSetRlut ret|%d\n", status);
            }
        }
        #endif
    #elif CO_SUPPORT_FDE
    status = BcmErom_MaesSetRangeRecord(cRangeRecordEnable, cRangeRecordEnable);
    if (status != cStatusSuccess)
    {
        Debug_Log(cLogHost, cLogInfo, ("BcmErom_MaesSetRangeRecord ret:%d\n", status));
    }
    #endif

    // 3> Enable Qarb
    HalNvme_QArbEnable(true);
    //rNvmeDatm.lbaFormat[0].b.AES_EN = AES_ENABLE;
    rNvmeDatm.lbaFormat[0].b.AES_EN = CO_SUPPORT_AES;
    Debug_Log(cLogHost, cLogInfo,("DataEncryption_Init1 done! AES|%x\n", rNvmeDatm.lbaFormat[0].b.AES_EN));
}
