/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
//#include "BuildPkg.h"
#include "DeviceTypes.h"
#include "MemIo.h"

// #if CHK_CODE_TYPE(CODE_MAIN)
// #include "SysInfo.h"
// #endif

#include "NamingRule.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "FirmwareRevision.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------
void Firmware_ID_strcat(void);
void NamingRule_HandleModelName(void);
void NamingRule_HandleFWName(void);
void NamingRule_HandleFW_ID_Name(void);
void String_OneTimeInitInit(void);

uint32_t NamingRule_GetCapacityIndex(uint32_t UserSizeInGB);
uint32_t NamingRule_SetCapacityString(uint32_t index);

//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------


DRAM_DATA uint8_t  SSSTcModelName[NVME_ID_BYTEMAX_MODELNAME   + NVME_ID_BYTE_SPARE];      //Internal FW Revision
DRAM_DATA uint8_t  SSSTcFWRevision[NVME_ID_BYTEMAX_FWREVISION + NVME_ID_BYTE_SPARE];      //External FW Revision
//uint8_t  SSSTcFWID[NVME_ID_BYTEMAX_FIRMWARE + NVME_ID_BYTE_SPARE];              //Firmware ID

DRAM_DATA Firmware_ID_String_t Firmware_ID_String;
DRAM_DATA Firmware_ID_t        Firmware_ID;    
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//#if (_CPU_NAME_ == CPU_HOST)
//-----------------------------------------------------------------------------
/**
    NamingRule one time initialization function

    @param[in]  initMode
**/
//-----------------------------------------------------------------------------
DRAM_CODE
void AplNamingRule_OneTimeInit()
{

 
    MEM_SET(&SSSTcModelName[0],   0x20 ,NVME_ID_BYTEMAX_MODELNAME);
    MEM_SET(&SSSTcFWRevision[0],  0x20 ,NVME_ID_BYTEMAX_FWREVISION);
    //MEM_SET(&SSSTcFWID[0],      0x30 ,NVME_ID_BYTEMAX_FIRMWARE);

    #if(_DEFAULT_ == TRUE)    
    {

        //MEM_COPY(&SSSTcFWID, FWID, MIN(sizeof(FWID), NVME_ID_BYTEMAX_FIRMWARE));
        MEM_COPY(SSSTcModelName, IN_REVISION, MIN(sizeof(IN_REVISION), NVME_ID_BYTEMAX_MODELNAME));
        
        Firmware_ID.Struct_info = FW_DATA_INFO;
        Firmware_ID.Costomize = FW_CUSTOMIZE_INFO;
        Firmware_ID.Hardware = FW_HW_INFO;
        Firmware_ID.Major_version = FW_MAJOR;
        Firmware_ID.Minor_version = FW_MINOR_MAJOR;

    }
    #elif(_DEFAULT_ == FALSE)  
    {
        String_OneTimeInitInit();

        NamingRule_HandleModelName(); // take care model name
        NamingRule_HandleFWName();    // take care FW name
        NamingRule_HandleFW_ID_Name();

        //String Termination
        MEM_SET(&SSSTcModelName[NVME_ID_BYTEMAX_MODELNAME],   0x00, NVME_ID_BYTE_SPARE);
        MEM_SET(&SSSTcFWRevision[NVME_ID_BYTEMAX_FWREVISION], 0x00, NVME_ID_BYTE_SPARE);

        //copy to smSysinfo     
        //MEM_COPY(smSysInfoM7->d.MPInfo.d.DriveFWID, SSSTcFWID, NVME_ID_BYTEMAX_FIRMWARE + NVME_ID_BYTE_SPARE);    // FW_ID    (FWID)


    }
    #endif

    Debug_Log(cLogSysLog, cLogAllLevels, ("[Driv] Internal FW  |%s\n", SSSTcModelName));
    Debug_Log(cLogSysLog, cLogAllLevels, ("[Driv] External FW  |%s\n", FW_REVISION));

    Debug_Log(cLogSysLog, cLogAllLevels, ("[Driv] FW_Data      |%4x\n", Firmware_ID.Struct_info));
    Debug_Log(cLogSysLog, cLogAllLevels, ("[Driv] FW_Customize |%4x\n", Firmware_ID.Costomize));
    Debug_Log(cLogSysLog, cLogAllLevels, ("[Driv] FW_Hardware  |%4x\n", Firmware_ID.Hardware));
    Debug_Log(cLogSysLog, cLogAllLevels, ("[Driv] FW_Major     |%4x\n", Firmware_ID.Major_version));
    Debug_Log(cLogSysLog, cLogAllLevels, ("[Driv] FW_Minor     |%4x\n", Firmware_ID.Minor_version));
    
}
//#endif


//-----------------------------------------------------------------------------
/**
    Init FW_ID_Name
**/
//-----------------------------------------------------------------------------
DRAM_CODE
void String_OneTimeInitInit(void)
{
    MEM_SET(&Firmware_ID_String.Struct_info[0],     0x20 ,NVME_ID_FIRMWARE_ID_INFO);
    MEM_SET(&Firmware_ID_String.Costomize[0],       0x20 ,NVME_ID_FIRMWARE_ID_INFO);
    MEM_SET(&Firmware_ID_String.Hardware[0],        0x20 ,NVME_ID_FIRMWARE_ID_INFO);
    MEM_SET(&Firmware_ID_String.Major_version[0],   0x20 ,NVME_ID_FIRMWARE_ID_INFO);
    MEM_SET(&Firmware_ID_String.Minor_version[0],   0x20 ,NVME_ID_FIRMWARE_ID_INFO);
}

//-----------------------------------------------------------------------------
/**
    Assign Internal FW Revision
**/
//-----------------------------------------------------------------------------
DRAM_CODE
void NamingRule_HandleModelName(void)
{
    
    MEM_COPY(&SSSTcModelName[0], _MODEL_NAME_, strlen(_MODEL_NAME_));
}

//-----------------------------------------------------------------------------
/**
    Assign External FW Revision
**/
//-----------------------------------------------------------------------------
DRAM_CODE
void NamingRule_HandleFWName(void)
{
    MEM_COPY(&SSSTcFWRevision[0], _FW_REV_, strlen(_FW_REV_));

}


//-----------------------------------------------------------------------------
/**
    Assign FW_ID
**/
//-----------------------------------------------------------------------------
DRAM_CODE
void NamingRule_HandleFW_ID_Name(void)
{
    MEM_COPY(&Firmware_ID_String.Struct_info[0],   _STRUCT_INFO_,   strlen(_STRUCT_INFO_));
    MEM_COPY(&Firmware_ID_String.Costomize[0],     _COSTOMIZE_,     strlen(_COSTOMIZE_));
    MEM_COPY(&Firmware_ID_String.Hardware[0],      _HARDWARE_,      strlen(_HARDWARE_));
    MEM_COPY(&Firmware_ID_String.Major_version[0], _MAJOR_VERSION_, strlen(_MAJOR_VERSION_));
    MEM_COPY(&Firmware_ID_String.Minor_version[0], _MINOR_VERSION_, strlen(_MINOR_VERSION_));
    
    #if(_DEFAULT_ == TRUE)
    //Firmware_ID_strcat();

    #elif(_DEFAULT_ == FALSE) 
        ///char to HEX
        if(Firmware_ID_String.Struct_info[0] != 0x20)
        {
            Firmware_ID.Struct_info = HexStr2Int(&Firmware_ID_String.Struct_info[0], strlen(_STRUCT_INFO_));
        }

        if(Firmware_ID_String.Costomize[0] != 0x20)
        {
            Firmware_ID.Costomize = HexStr2Int(&Firmware_ID_String.Costomize[0], strlen(_COSTOMIZE_));
        }

        if(Firmware_ID_String.Hardware[0] != 0x20)
        {

            Firmware_ID.Hardware = HexStr2Int(&Firmware_ID_String.Hardware[0], strlen(_HARDWARE_));
        }

        if(Firmware_ID_String.Major_version[0] != 0x20)
        {
            Firmware_ID.Major_version = HexStr2Int(&Firmware_ID_String.Major_version[0], strlen(_MAJOR_VERSION_));
        }

        if(Firmware_ID_String.Minor_version[0] != 0x20)
        {
            Firmware_ID.Minor_version = HexStr2Int(&Firmware_ID_String.Minor_version[0], strlen(_MINOR_VERSION_));
        }
    #endif

}
DRAM_CODE
int HexStr2Int(uint8_t *buf, uint32_t strlen )
{
    uint32_t len = strlen;
    uint32_t temp;
    uint32_t result = 0;
    
    for(int i=0 ; i < len ; i++)
    {
        if(*buf >='A' && *buf <='Z')
            temp = *buf-'A'+10;
        else if(*buf >='a' && *buf <='z')
            temp =*buf-'a'+10;
        else
            temp = *buf-'0';
        result *= 16;
        result += temp;
        buf++;    
    }
    return result;
}

/*
DRAM_CODE
void Firmware_ID_strcat(void)
{
    uint32_t len = NVME_ID_BYTEMAX_FIRMWARE;
    SSSTcFWID[0] = '0';
    SSSTcFWID[1] = 'x';
    MEM_COPY(&SSSTcFWID[2], Firmware_ID_String.Struct_info, strlen(_STRUCT_INFO_));
    SSSTcFWID[6] ='_';
    MEM_COPY(&SSSTcFWID[7], Firmware_ID_String.Costomize, strlen(_COSTOMIZE_));
    SSSTcFWID[11] ='_';
    MEM_COPY(&SSSTcFWID[12], Firmware_ID_String.Hardware, strlen(_HARDWARE_));
    SSSTcFWID[16] ='_';
    MEM_COPY(&SSSTcFWID[17], Firmware_ID_String.Major_version, strlen(_MAJOR_VERSION_));
    SSSTcFWID[21] ='_';
    MEM_COPY(&SSSTcFWID[22], Firmware_ID_String.Minor_version, strlen(_MINOR_VERSION_));
    SSSTcFWID[26] ='_';
    MEM_SET(&SSSTcFWID[27], '0', 4);     //Reserved
    SSSTcFWID[31] ='_';
    MEM_SET(&SSSTcFWID[32], '0', 4);   
    SSSTcFWID[36] ='_';
    MEM_SET(&SSSTcFWID[37], '0', 4);
}
*/
//-----------------------------------------------------------------------------
/**
    Assign cacpacity character of model name

    @param[in]  capacity in GB
    @retun      capacity index
**/
//-----------------------------------------------------------------------------
// uint32_t NamingRule_GetCapacityIndex(uint32_t UserSizeInGB)
// {
//     uint32_t  i;

//     for (i = 0; i < FW_CAPACITY_COUNT; i++)
//     {
//         if (UserSizeInGB == gCapacityMap[_OP_][i].CapacityInGb)
//         {
//             return i;
//         }
//     }

//     ASSERT(0);

//     return 0;
// }

//-----------------------------------------------------------------------------
/**
    Convert capacity to ascii number

    @param[in]  current capacity index
    @retun      capacity index after modified
**/
//-----------------------------------------------------------------------------
// uint32_t NamingRule_SetCapacityString(uint32_t index)
// {
//     #if (_MEDIA_ == MEDIA_DRAM)
//     SET_MODEL_STRING(index, MODEL_STRING_RAMDISK)
//     #else

//     uint32_t size = gCapacityMap[_OP_][gCapacityIndex].CapacityInGb;
//     uint32_t numOfDigit = 0;
//     uint8_t  byteArray[6];

//     while (size)
//     {
//         byteArray[numOfDigit++] = (size % 10) + '0';
//         size /= 10;
//     }

//     do
//     {
//         LiteOnModelName[index++] = byteArray[--numOfDigit];
//     } while (numOfDigit);

//     #endif

//     return index;
// }

/* End of File */
