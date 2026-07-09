/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

#pragma once
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "FirmwareVersion.h"
#include "SysTypes.h"
//-----------------------------------------------------------------------------
//  Constants definitions: NVMe Setting
//-----------------------------------------------------------------------------
// NVMe Identify
#define NVME_ID_BYTEMAX_SERIALNUMBER    20
#define NVME_ID_BYTEMAX_MODELNAME       8      //Internal FW Revision
#define NVME_ID_BYTEMAX_FWREVISION      8      //External FW Revision
#define NVME_ID_BYTEMAX_FIRMWARE        41     //Firmware ID
#define NVME_ID_BYTE_SPARE              4
#define NVME_ID_FIRMWARE_ID_INFO        4


//-----------------------------------------------------------------------------
//  Constants definitions: ModelName Naming Rule
//-----------------------------------------------------------------------------
#define IN_REVISION    IN_MAJOR_CODE IN_MINOR_CODE IN_MINIMUM_CODE
#define FWID           FW_DATA_INFO FW_CUSTOMIZE_INFO FW_HW_INFO FW_MAJOR FW_MINOR_MAJOR FW_RESERVED
//----------------------- ------------------------------------------------------
//  Constants definitions: HW Naming Rule
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Constants definitions: FW Naming Rule
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macro
//-----------------------------------------------------------------------------
#define SET_MODEL_STRING(index, string)     {MEM_COPY(&LiteOnModelName[index], string, sizeof(string) - 1); \
//                                              index += sizeof(string) - 1;}

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct CapacityMap_t
{
    uint16_t CapacityInGb;
    uint8_t  CapacityChar;
    uint8_t  Reserved;
} CapacityMap_t;

typedef struct
{
    uint8_t Struct_info[4];
    uint8_t Costomize[4];
    uint8_t Hardware[4];
    uint8_t Major_version[4];
    uint8_t Minor_version[4];
    uint8_t reverse0[4];
    uint8_t reverse1[4];
    uint8_t reverse2[4];
}Firmware_ID_String_t;

typedef struct
{
    uint16_t Struct_info;
    uint16_t Costomize;
    uint16_t Hardware;
    uint16_t Major_version;
    uint16_t Minor_version;
}Firmware_ID_t;

//-----------------------------------------------------------------------------
//  Exported variable reference

extern  uint8_t  SSSTcModelName[NVME_ID_BYTEMAX_MODELNAME   + NVME_ID_BYTE_SPARE];      //Internal FW Revision
extern  uint8_t  SSSTcFWRevision[NVME_ID_BYTEMAX_FWREVISION + NVME_ID_BYTE_SPARE];      //External FW Revision
extern  Firmware_ID_t   Firmware_ID;
//extern  uint8_t  SSSTcFWID[NVME_ID_BYTEMAX_FIRMWARE + NVME_ID_BYTE_SPARE];          //Firmware ID

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
void AplNamingRule_OneTimeInit();

int HexStr2Int(uint8_t *buf, uint32_t strlen );
/* End of File */
