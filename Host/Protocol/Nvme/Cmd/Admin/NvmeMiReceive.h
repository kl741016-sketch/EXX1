#pragma once
/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/


//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "NvmeMi.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
typedef enum
{
    cCHSCF_RDY   = 0x0001,
    cCHSCF_CFS   = 0x0002,
    cCHSCF_SHST  = 0x0004,

    cCHSCF_NSSRO = 0x0010,
    cCHSCF_CECO  = 0x0020,
    cCHSCF_NAC   = 0x0040,
    cCHSCF_FA    = 0x0080,

    cCHSCF_CSTS  = 0x0100,
    cCHSCF_CTEMP = 0x0200,
    cCHSCF_PDLU  = 0x0400,
    cCHSCF_SPARE = 0x0800,
    cCHSCF_CWARN = 0x1000,
} CHSCF_Type_t;

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NVMe Admin Command structure - NVMe-MI Receive command
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0
    NvmeMiCmdReqMsg_t ReqMsg;      ///< DW13..10
    uint32_t reserved14[2];        ///< DW15..14
} NvmeAdminNvmeMiReceiveCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminNvmeMiReceiveCommand_t)==64, "NVMe command size shall be 64");

//@brief NVM Subsystem Health Status Poll - NVMe Management Dword 1
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t  rsvd0_30:31;                                   ///< Reserved (bits[30:00])
        uint32_t  CS:1;                                          ///< Clear Status (CS) (bits[31])
    } b;
} NVMSubsystemHealthStatusPollCmdDw1_t;

//@brief NVM Subsystem Status (NSS)
typedef union
{
    uint8_t all;
    struct
    {
        uint8_t  rsvd0_1:2;                                      ///< Reserved (bits[01:00])
        uint8_t  P1LA:1;                                         ///< Port 1 PCIe Link Active (P1LA) (bits[02])
        uint8_t  P0LA:1;                                         ///< Port 0 PCIe Link Active (P0LA) (bits[03])
        uint8_t  RNR:1;                                          ///< Reset Not Required (RNR) (bits[04])
        uint8_t  DF:1;                                           ///< Drive Functional (DF) (bits[05])
        uint8_t  rsvd6_7:2;                                      ///< Reserved (bits[07:06])
    } b;
} NVMSubsystemStatus_t;

//@brief Composite Controller Status (CCS)
typedef union
{
    uint16_t all;
    struct
    {
        uint16_t  RDY:1;                                         ///< Ready (RDY) (bits[00])
        uint16_t  CFS:1;                                         ///< Controller Fatal Status (CFS) (bits[01])
        uint16_t  SHST:1;                                        ///< Shutdown Status (SHST) (bits[02])
        uint16_t  rsvd3:1;                                       ///< Reserved (bits[03])
        uint16_t  NSSRO:1;                                       ///< NVM Subsystem Reset Occurred (NSSRO) (bits[04])
        uint16_t  CECO:1;                                        ///< Controller Enable Change Occurred (CECO) (bits[05])
        uint16_t  NAC:1;                                         ///< Namespace Attribute Changed (NAC) (bits[06])
        uint16_t  FA:1;                                          ///< Firmware Activated (FA) (bits[07])
        uint16_t  CSTS:1;                                        ///< Controller Status Change (CSTS) (bits[08])
        uint16_t  CTEMP:1;                                       ///< Composite Temperature Change (CTEMP) (bits[09])
        uint16_t  PDLU:1;                                        ///< Percentage Used (PDLU) (bits[10])
        uint16_t  SPARE:1;                                       ///< Available Spare (SPARE) (bits[11])
        uint16_t  CWARN:1;                                       ///< Critical Warning (CWARN) (bits[12])
        uint16_t  rsvd13_15:3;                                   ///< Reserved (bits[15:13])
    } b;
} CompositeControllerStatus_t;

/// @brief NVM Subsystem Health Data Structure(NSHDS)
typedef  struct
{
    NVMSubsystemStatus_t NSS;                                    ///< NVM Subsystem Status (NSS) (bytes[00])
    uint8_t  SW;                                                 ///< Smart Warnings (SW) (bytes[01])
    uint8_t  CTEMP;                                              ///< Composite Temperature (CTEMP) (bytes[02])
    uint8_t  PDLU;                                               ///< Percentage Drive Life Used (PDLU) (bytes[03])
    CompositeControllerStatus_t CCS;                             ///< Composite Controller Status (CCS) (bytes[05:04])
    uint8_t  reserved06[2];                                      ///< Reserved (bytes[07:06])
} NVMSubsystemHealthDataStructure_t;
COMPILE_ASSERT(sizeof(NVMSubsystemHealthDataStructure_t)==8, "NSHDS size shall be 8");

//@brief Controller Health Status Poll – NVMe Management Dword 0
typedef union
{
    uint32_t all;
    struct
    {
        uint16_t  SCTLID;                                        ///< Starting Controller ID (SCTLID) (bits[15:00])
        uint8_t   MAXRENT;                                       ///< Maximum Response Entries (MAXRENT) (bits[23:16])
        uint8_t   INCF:1;                                        ///< Include PCI Functions (INCF) (bits[24])
        uint8_t   INCPF:1;                                       ///< Include SR-IOV Physical Functions (INCPF) (bits[25])
        uint8_t   INCVF:1;                                       ///< Include SR-IOV Virtual Functions (INCVF) (bits[26])
        uint8_t   rsvd27_30:4;                                   ///< Reserved (bits[30:27])
        uint8_t   ALL:1;                                         ///< Report All (ALL) (bits[31])
    } b;
} ControllerHealthStatusPollCmdDw0_t;

//@brief Controller Health Status Poll – NVMe Management Dword 1
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t  CSTS:1;                                        ///< Controller Status Changes (CSTS) (bits[00])
        uint32_t  CTEMP:1;                                       ///< Composite Temperature Changes (CTEMP) (bits[01])
        uint32_t  PDLU:1;                                        ///< Percentage Used (PDLU) (bits[02])
        uint32_t  SPARE:1;                                       ///< Available Spare (SPARE) (bits[03])
        uint32_t  CWARN:1;                                       ///< Critical Warning (CWARN) (bits[04])
        uint32_t  rsvd5_30:26;                                   ///< Reserved (bits[30:05])
        uint32_t  CCF:1;                                         ///< Clear Changed Flags (CCF) (bits[31])
    } b;
} ControllerHealthStatusPollCmdDw1_t;

//@brief Controller Status (CSTS)
typedef union
{
    uint16_t all;
    struct
    {
        uint16_t  RDY:1;                                         ///< Ready (RDY) (bits[00])
        uint16_t  CFS:1;                                         ///< Controller Fatal Status (CFS) (bits[01])
        uint16_t  SHST:2;                                        ///< Shutdown Status (SHST) (bits[03:02])
        uint16_t  NSSRO:1;                                       ///< NVM Subsystem Reset Occurred (NSSRO) (bits[04])
        uint16_t  CECO:1;                                        ///< Controller Enable Change Occurred (CECO) (bits[05])
        uint16_t  NAC:1;                                         ///< Namespace Attribute Changed (NAC) (bits[06])
        uint16_t  FA:1;                                          ///< Firmware Activated (FA) (bits[07])
        uint16_t  rsvd8_15:8;                                    ///< Reserved (bits[15:08])
    } b;
} ControllerStatus_t;

//@brief Critical Warning (CWARN)
typedef union
{
    uint8_t all;
    struct
    {
        uint8_t  ST:1;                                           ///< Spare Threshold (ST) (bits[00])
        uint8_t  TAUT:1;                                         ///< Temperature Above or Under Threshold (TAUT) (bits[01])
        uint8_t  RD:1;                                           ///< Reliability Degraded (RD) (bits[02])
        uint8_t  RO:1;                                           ///< Read Only (RO) (bits[03])
        uint8_t  VMBF:1;                                         ///< Volatile Memory Backup Failed (VMBF) (bits[04])
        uint8_t  rsvd5_7:3;                                      ///< Reserved (bits[07:05])
    } b;
} CriticalWarning_t;

/// @brief Controller Health Data Structure (CHDS)
typedef  struct
{
    uint16_t CTLID;                                              ///< Controller Identifier (CTLID) (bytes[01:00])
    ControllerStatus_t CSTS;                                     ///< Controller Status (CSTS) (bytes[03:02])
    uint16_t CTEMP;                                              ///< Composite Temperature (CTEMP) (bytes[05:04])
    uint8_t  PDLU;                                               ///< Percentage Used (PDLU) (bytes[06])
    uint8_t  SPARE;                                              ///< Available Spare (SPARE) (bytes[07])
    CriticalWarning_t CWARN;                                     ///< Critical Warning (CWARN) (bytes[08])
    uint8_t  reserved09[7];                                      ///< Reserved (bytes[15:09])
} ControllerHealthDataStructure_t;
COMPILE_ASSERT(sizeof(ControllerHealthDataStructure_t)==16, "CHDS size shall be 16");

//@brief Controller Health Status Changed Flags (CHSCF)
typedef union
{
    uint16_t all;
    struct
    {
        uint16_t  RDY:1;                                         ///< Ready (RDY) (bits[00])
        uint16_t  CFS:1;                                         ///< Controller Fatal Status (CFS) (bits[01])
        uint16_t  SHST:1;                                        ///< Shutdown Status (SHST) (bits[02])
        uint16_t  rsvd3:1;                                       ///< Reserved (bits[03])
        uint16_t  NSSRO:1;                                       ///< NVM Subsystem Reset Occurred (NSSRO) (bits[04])
        uint16_t  CECO:1;                                        ///< Controller Enable Change Occurred (CECO) (bits[05])
        uint16_t  NAC:1;                                         ///< Namespace Attribute Changed (NAC) (bits[06])
        uint16_t  FA:1;                                          ///< Firmware Activated (FA) (bits[07])
        uint16_t  CSTS:1;                                        ///< Controller Status Change (CSTS) (bits[08])
        uint16_t  CTEMP:1;                                       ///< Composite Temperature Change (CTEMP) (bits[09])
        uint16_t  PDLU:1;                                        ///< Percentage Used (PDLU) (bits[10])
        uint16_t  SPARE:1;                                       ///< Available Spare (SPARE) (bits[11])
        uint16_t  CWARN:1;                                       ///< Critical Warning (CWARN) (bits[12])
        uint16_t  rsvd13_15:3;                                   ///< Reserved (bits[15:13])
    } b;
} ControllerHealthStatusChangedFlags_t;

/// @brief Controller Health Status
#pragma pack(1)
typedef  struct
{
    ControllerHealthDataStructure_t CHDS;
    ControllerHealthStatusChangedFlags_t CHSCF;
    uint16_t CCEN:1;
    uint16_t reserved:15;
} ControllerHealthStatus_t;
#pragma pack()
COMPILE_ASSERT(sizeof(ControllerHealthStatus_t)==20, "Controller Health Status size shall be 18");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern NVMSubsystemHealthDataStructure_t gInBandNSHDS;
extern ControllerHealthStatus_t gInBandCHS[];

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
extern void NvmeMiReceive_Init(void);
extern void NvmeMiReceive_Reset(uint32_t funId);
extern void NvmeMiReceive_SetCHDS(uint32_t funId, CHSCF_Type_t chscf);

