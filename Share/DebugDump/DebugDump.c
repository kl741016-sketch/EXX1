/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

//=============================================================================
//
//! @file
//! @brief debug dump code
//!
//=============================================================================
/***********************************************************************************
*                                                                                  *
* Include files                                                        *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "Debug.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"
#include "HalSflash.h"
#include "SerialFlash.h"
#include "Mathematics.h"
#include "FirmwareConfig.h"
#include "MrvlGen.h"
#include "RegPmu.h"
#include "HalCpu.h"
#include "ArmIntrinsics.h"
#include "SharedVarsApi.h"
#if (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
#include "DebugDumpMain.h"
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#include "DebugDumpFlush.h"
#else
#include "DebugDumpRecord.h"
#endif

#if (_CLUSTER_ != CLUSTER_ID2)
#include "HalIrqGic.h"
#endif
#include "TraceLogRecord.h"
#include "TraceLogSnapshot.h"
#include "string.h"
/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
#pragma pack(1)
typedef struct
{
    uint32_t        symbol;
    uint32_t        line;
    U8              file[MINIDUMP_FILE_LENGTH];
}AdminModeTraceLog_t;
#pragma pack()

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
DRAM_DATA AdminModeTraceLog_t gAdModeTr = {0};
/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
void DebugDump_BootFailFaMode   (void);
#if (LOADER == DISABLE)
void DebugDump_SetFailParameter (FailBitmapSymbolName_t symbol);
#endif
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Mini Dump NOR Read

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDump_MiniDumpNorRead (uint32_t bufAddr, uint32_t flashAddr, uint32_t size, uint32_t offset)
{
    Error_t error = cEcNoError;
    MEM_CLR((uint8_t*)bufAddr, size);

    error = HalSflash_Read(cSfDeviceIndex0, (void *)bufAddr, (flashAddr + offset), size, SerailFlash_GetDeviceTable());
    if (error != cEcNoError)
    {
        MEM_CLR((uint8_t*)bufAddr, size);
        Debug_Log(cLogDebugDump, cLogError,("[DD] Nor Read error\n"));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Mini Dump NOR Write

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDump_MiniDumpNorWrite (uint32_t bufAddr, uint32_t flashAddr, uint32_t writeSize, uint32_t eraseCnt, uint32_t offset)
{
    Error_t error = cEcNoError;

    if (eraseCnt != 0)
    {
        error = HalSflash_EraseSector(cSfDeviceIndex0, (flashAddr + offset), eraseCnt, 3, SerailFlash_GetDeviceTable());
        if (error != cEcNoError)
        {
            Debug_Log(cLogDebugDump, cLogError,("[DD] Nor Erase error\n"));
        }
    }

    error = HalSflash_Program(cSfDeviceIndex0, (void *)bufAddr, (flashAddr + offset), writeSize, SerailFlash_GetDeviceTable());
    if (error != cEcNoError)
    {
        Debug_Log(cLogDebugDump, cLogError,("[DD] Nor Write error\n"));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Debug dump fail trigger

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDump_Trigger(FailBitmapSymbolName_t symbol, uint32_t exceptionAddress, uint32_t stackPointer, Cstr_t file, uint32_t line)
{
    MEM_CLR((void *)&gAdModeTr, sizeof(AdminModeTraceLog_t));
    gAdModeTr.symbol = symbol;
    gAdModeTr.line   = line;
    DD_COPY_BUFFER(gAdModeTr.file, file, strlen(file));
    
    #if (LOADER  != DISABLE)
        BEGIN_MULTI_CS(cSpinLockDebugDump);
        DebugDump_MiniDumpNorRead((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 0);

        if (smDebugDumpInfo.killSysInfo == false)
        {
            smTrCloseIpcFlag = true;
            TRACELOG_RECORD_ERROR(cTrAdminMode, &gAdModeTr, sizeof(AdminModeTraceLog_t));
            
            smDebugFeature.symbol = symbol;
            SharedVarApi_SetLedPattern(symbol + DD_LED_PATTERN_IDX_SHIFT);
            Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Loader Trigger! Fail|%d\n", symbol));

            if (MINIDUMPBITMAP & BIT(symbol))
            {
                DebugDumpRecord_FillMiniDumpHeader(symbol, file, line);
                DebugDumpRecord_FillMiniDumpBody  (exceptionAddress, stackPointer, NULL);
            }

            Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Mini Dump Write|%x\n", smDebugDumpInfo.lastMiniDumpIdx));
            DebugDump_MiniDumpNorWrite ((uint32_t)MINIDUMP, SFH_ADDR(MINIDUMP), HW_DDR_MINIDUMP_SIZE, MD_SECTOR_COUNT, smDebugDumpInfo.lastMiniDumpIdx * HW_DDR_MINIDUMP_SIZE);
            Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Write Finish\n"));

            Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Info Write r %d|w %d\n", smDebugDumpInfo.rdMiniDumpIdx, smDebugDumpInfo.lastMiniDumpIdx));
            smDebugDumpInfo.symbol         = symbol;
            smDebugDumpInfo.noFailOccurred = false;
            smDebugDumpInfo.adminMode      = true;
            smDebugDumpInfo.loaderFlush    = true;
            smDebugDumpInfo.rdMiniDumpIdx  = smDebugDumpInfo.lastMiniDumpIdx;
            if (++smDebugDumpInfo.lastMiniDumpIdx >= MD_MAX_NUM)
            {
                smDebugDumpInfo.lastMiniDumpIdx = (MD_MAX_NUM - 1);
            }

            DebugDump_MiniDumpNorWrite((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 1, 0);
            Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Write Finish\n"));

            FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
            pFwCfg->bootMode         = cInitBootColdFAMode;
            FirmwareConfig_UpdateCRC();
        }
        END_MULTI_CS(cSpinLockDebugDump);
    #else
        if ((!smDebugFeature.trigger) && (smSrsVucInfo.operationMode != ADMIN_MODE) && (smDebugFeature.finishRecord == DD_FIRST_RECORD) && (!smDebugFeature.FAMode) && smPlpChargeStatus[2] == TRUE)
        {
            smTrCloseIpcFlag = true;
            TRACELOG_RECORD_ERROR(cTrAdminMode, &gAdModeTr, sizeof(AdminModeTraceLog_t));
            TraceLogRecord_AdminModeFlush();

            // Record Debug Dump Information
            DebugDump_SetFailParameter(symbol);

            // Fill dump header and payload
            DebugDumpRecord_FillMiniDumpHeader(symbol, file, line);
            DebugDumpRecord_CaptureData(0);

            #if ((_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) || (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN))
                if (smDebugFeature.bootFinishBitMap & BIT(_CPU_FUNC_))
                {
                    smDebugFeature.occurred      = true;
                    smDebugFeature.finishRecord |= BIT(_CPU_FUNC_);

                    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
                        bool bTimeout = false;
                        Mrvl_WaitUntil((smDebugFeature.finishRecord == ALL_CPU_RECORD_FINISH), DD_WAIT_TIME, &bTimeout);
                        smDebugFeature.notifyLut    = true;
                        smDebugFeature.FAMode       = true;
                        DebugDumpFlush_ProcData(cDD_Write, (smDramC0FtlFragTblAddr & FD_PAE_64BIT_MASK), 0);
                    #else
                        while(true)
                        {
                            DebugDumpMain_CheckFailOccurred();
                            if (smDebugFeature.notifyLut == true) break;
                        }
                    #endif
                }
                else
                {
                    DebugDump_BootFailFaMode();
                    Debug_Log(cLogDebugDump, cLogWarning, ("[DD] Boot Fail|%d Bmp|%x\n", symbol, smDebugFeature.bootFinishBitMap));
                }
            #else
                bool bTimeout = false;
                Mrvl_WaitUntil((smDebugFeature.bootFinishBitMap & BIT(CPU_FUNC_ADMIN_MAIN)), DD_WAIT_TIME, &bTimeout);
                if (bTimeout == true)
                {
                    DebugDump_BootFailFaMode();
                    Debug_Log(cLogDebugDump, cLogWarning, ("[DD] Admin Boot Fail Bmp|%x\n", symbol, smDebugFeature.bootFinishBitMap));
                }
                else
                {
                    smDebugFeature.occurred          = true;
                    smDebugFeature.finishRecord     |= BIT(_CPU_FUNC_);
                    smDebugFeature.bootFinishBitMap |= BIT(_CPU_FUNC_);
                    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
                        HalIrqGic_SoftGenerateIrq(cIrqSgiId0, cIrqTargetAll, 0);
                    #endif
                }
            #endif
        }
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Debug Dump recovery to R/W mode

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDump_Recovery(bool ksi)
{
    DebugDump_MiniDumpNorRead((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 0);

    //close FA mode
    smDebugDumpInfo.adminMode     = false;
    smDebugDumpInfo.killSysInfo   = ksi;
    smDebugDumpInfo.initCnt       = 0;
    #if (LOADER == DISABLE)
    smSrsVucInfo.operationMode    = RW_MODE;
    #endif
    smDebugFeature.trigger        = false;
    smDebugFeature.occurred       = false;
    smDebugFeature.FAMode         = false;
    smDebugFeature.notifyLut      = false;
    smDebugFeature.wrFinish       = false;
    smDebugFeature.finishRecord   = DD_FIRST_RECORD;

    DebugDump_MiniDumpNorWrite((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 1, 0);

    Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Erase FA mode flag\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief Debug Dump Info Clear

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDump_InfoClear (void)
{
    DebugDump_MiniDumpNorRead((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 0);

    smDebugFeature.wrFinish          = false;

    //Clear NAND Info
    smDebugDumpInfo.fullDumpExist    = false;
    smDebugDumpInfo.fullDumpInfo.all = 0;
    MEM_CLR((void *)smDebugDumpInfo.badBlock, sizeof(smDebugDumpInfo.badBlock));

    //Clear Nor Info
    smDebugDumpInfo.lastMiniDumpIdx  = 0;
    smDebugDumpInfo.rdMiniDumpIdx    = 0;

    DebugDump_MiniDumpNorWrite((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 1, 0);
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
void DebugDump_BootFailFaMode (void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
    pFwCfg->bootMode         = cInitBootColdFAMode;
    FirmwareConfig_UpdateCRC();
}

#if (LOADER == DISABLE)
void DebugDump_SetFailParameter (FailBitmapSymbolName_t symbol)
{
    MINIDUMP->header.status    = smSrsVucInfo.operationMode;
    smSrsVucInfo.operationMode = ADMIN_MODE;
    smDebugFeature.symbol      = symbol;
    smDebugFeature.trigger     = true;
    SharedVarApi_SetLedPattern(symbol + DD_LED_PATTERN_IDX_SHIFT);

    HalSflash_Read(cSfDeviceIndex0, (void *)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), SerailFlash_GetDeviceTable());
    smDebugDumpInfo.symbol         = symbol;
    smDebugDumpInfo.noFailOccurred = false;
    smDebugDumpInfo.adminMode      = true;

    HalSflash_EraseSector(cSfDeviceIndex0, SFH_ADDR(MINIDUMPINFO), 1, 3, SerailFlash_GetDeviceTable());
    HalSflash_Program(cSfDeviceIndex0, (void *)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), SerailFlash_GetDeviceTable());

    Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Trigger! Fail|%d\n", symbol));
}
#endif

#if (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
DRAM_CODE void DebugDump_AllocatePlpExDump(void)
{
    smPlpExDumpM7 = (PlpExDump_t*)MEM_AllocSids(HW_DDR_PLPEXDUMP_SIZE, 8);
    smPlpExDumpR8 = (PlpExDump_t*)((((uint32_t)smPlpExDumpM7) - HW_IDS_M7_ADDR) + HW_IDS_R8_ADDR);
    D_PRINTF("[PLP ] Allocate IDS|%x.%x\n", (uint32_t)smPlpExDumpM7, (uint32_t)smPlpExDumpR8);
}
#endif

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
DRAM_CODE void DebugDump_PrintPlpExDump(uint8_t area)
{
    if (PLPEXDUMP->d.PlpExDumpHeader.signature == PLPEXDUMP_SIGNATURE)
    {
        Debug_Log(cLogDebugDump, cLogInfo, ("Plp Debug Dump start\n"));
        Debug_Log(cLogDebugDump, cLogInfo, ("Plp Header\n"));
        Debug_Log(cLogDebugDump, cLogInfo, ("Sig|%x Reason|%s POS|%x.%x\n", PLPEXDUMP->d.PlpExDumpHeader.signature,
        (char*)PLPEXDUMP->d.PlpExDumpHeader.reason, PLPEXDUMP->d.PlpExDumpHeader.powerOnSeconds[1], PLPEXDUMP->d.PlpExDumpHeader.powerOnSeconds[0]));
        Debug_Log(cLogDebugDump, cLogInfo, ("FW|%s Ver|%x CPUD|%x stat|%x\n", (char*)PLPEXDUMP->d.PlpExDumpHeader.fwRevision, PLPEXDUMP->d.PlpExDumpHeader.version,
        PLPEXDUMP->d.PlpExDumpHeader.cpuID, PLPEXDUMP->d.PlpExDumpHeader.status));

        switch (area)
        {
            case R8CPURegister:
            {
                Debug_Log(cLogDebugDump, cLogInfo, ("Plp R8\n"));
                for (uint8_t cpuId = 0; cpuId < 8; cpuId++)
                {
                    Debug_Log(cLogDebugDump, cLogInfo, ("R8[%d]\n", cpuId));
                    Debug_DumpMemU32((uint32_t)&PLPEXDUMP->d.CpuR8_regDump[cpuId], sizeof(R8CPURegister_t));
                }
                break;
            }
            case M7CPURegister:
            {
                Debug_Log(cLogDebugDump, cLogInfo, ("Plp M7\n"));
                for (uint8_t cpuId = 0; cpuId < 2; cpuId++)
                {
                    Debug_Log(cLogDebugDump, cLogInfo, ("M7[%d]\n", cpuId));
                    Debug_DumpMemU32((uint32_t)&PLPEXDUMP->d.CpuM7_regDump[cpuId], sizeof(M7CPURegister_t));
                }
                break;
            }
            case PlpExDumpIpcSqMgr:
            {
                Debug_Log(cLogDebugDump, cLogInfo, ("Plp IpcSq\n"));
                Debug_DumpMemU32((uint32_t)&PLPEXDUMP->d.IpcSqMgr, sizeof(PlpExDumpIpcSqMgr_t));
                break;
            }
            case PlpExDumpIpcCqMgr:
            {
                Debug_Log(cLogDebugDump, cLogInfo, ("Plp IpcCq\n"));
                Debug_DumpMemU32((uint32_t)&PLPEXDUMP->d.IpcCqMgr, sizeof(PlpExDumpIpcCqMgr_t));
                break;
            }
            case HWRegister:
            {
                Debug_Log(cLogDebugDump, cLogInfo, ("Plp HW\n"));
                Debug_DumpMemU32((uint32_t)&PLPEXDUMP->d.HWReg, sizeof(HWRegister_t));
                break;
            }
            case PlpExDumpStackData:
            {
                Debug_Log(cLogDebugDump, cLogInfo, ("Plp StackData\n"));
                for (uint8_t cpuId = 0; cpuId < 10; cpuId++)
                {
                    Debug_Log(cLogDebugDump, cLogInfo, ("Stack Data[%d]\n", cpuId));
                    Debug_DumpMemU32((uint32_t)&PLPEXDUMP->d.stackData[cpuId], sizeof(PlpExDumpStackData_t));
                }
                break;
            }
            case PlpExDumpPoolInfo:
            {
                Debug_Log(cLogDebugDump, cLogInfo, ("Plp Pool\n"));
                Debug_DumpMemU32((uint32_t)&PLPEXDUMP->d.PoolInfo, sizeof(PlpExDumpPoolInfo_t));
                break;
            }
            case PlpExDumpPlpVariables:
            {
                Debug_Log(cLogDebugDump, cLogInfo, ("Plp PlpVar\n"));
                Debug_DumpMemU32((uint32_t)&PLPEXDUMP->d.PlpVariables, sizeof(PlpExDumpPlpVariables_t));
                break;
            }
            case PlpExDumpGcVariables:
            {
                Debug_Log(cLogDebugDump, cLogInfo, ("Plp GcVar\n"));
                Debug_DumpMemU32((uint32_t)&PLPEXDUMP->d.GcVariables, sizeof(PlpExDumpGcVariables_t));
                break;
            }
            default:
            {
                break;
            }
        }
    }
    else
    {
        Debug_Log(cLogDebugDump, cLogInfo, ("No valid Plp Excpetion Dump\n"));
    }
}
#endif
void DebugDump_PlpExDump(void)
{
    DebugDumpRecord_FillPlpExDump();
}

void DebugDump_AddInitCnt(void)
{
    extern TracelogSnapshot_t* pTracelogSnapshot;

    DebugDump_MiniDumpNorRead((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 0);
    
    if (smDebugDumpInfo.initCnt >= 0xFFFFFFFF) smDebugDumpInfo.initCnt = 1;
    else                                       smDebugDumpInfo.initCnt ++;
    
    pTracelogSnapshot->initCnt = smDebugDumpInfo.initCnt;

    D_PRINTF("Init Cnt %d|%d\n", pTracelogSnapshot->initCnt, smDebugDumpInfo.initCnt);
    DebugDump_MiniDumpNorWrite((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 1, 0);
}