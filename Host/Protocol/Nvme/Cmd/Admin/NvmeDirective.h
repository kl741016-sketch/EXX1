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
#include "NvmeAdminCommands.h"
#include "SharedVarsSoc.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#define DIRE_TYPE_IDENTIFY              0x00
#define DIRE_TYPE_NORMAL                0x00  // Normal
#define DIRE_TYPE_STREAMS               0x01  // Stream

#define SIZE_STREAM_INFO                (sizeof(StreamInfo_t))
#define SIZE_DIRE_EN                    (sizeof(NvmeDirectiveEn_t))
#define SIZE_DIRE_MGR                   (1024)
#define SIZE_DIRE_RSVD                  (SIZE_DIRE_MGR - SUP_NUM_OF_NAMESPACES * (SIZE_STREAM_INFO + SIZE_DIRE_EN) - 4)
#define STREAM_SWS                      (4)   //TODO: Need to check stream settings
#define STREAM_SGS                      (767)

#define CMDF_SHIFT_DTYPE                (0x14)
#define CMDF_SHIFT_DSPEC                (0x10)
#define CMDF_SHIFT_PUID                 (0x8)

#define CMDF_MASK_DTYPE                 (0x00F00000)
#define CMDF_MASK_DSPEC                 (0xFFFF0000)

#define CMDF_MASK_PUID                  (0xFF00) //Temp use 0xFF for B5 (128, 256) PUs
#define CMDF_MASK_RU_STREAM_ID          (0x000F)

#define TOTAL_SECTOR_PER_RU             ((gNfInfo.numPage - gNfInfo.numProgUnit) * gNfInfo.numPlane * gNfInfo.numFrag)

// ---- Receive
#define IDENTIFY_OP_RETURNPARA          01

#define STREAM_OP_RETURNPARA            01
#define STREAM_OP_GETSTA                02
#define STREAM_OP_ALLOCRES              03


// ---- Send
#define IDENTIFY_OP_ENABLEDIRE          01

#define STREAM_OP_RELIDENT              01
#define STREAM_OP_RELRES                02

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

/// @brief NVMe Admin Command structure - Directive



/// @brief NVMe Admin Command structure - Directive Send
typedef  struct
{
    AdminCommandCommon_t DW9_0; ///< DW9..0

    uint32_t NUMD;              ///< Number of Dwords       (DW10)
    uint32_t DOPER:8;           ///< Directive Operation    (DW11 bits[7:0])
    uint32_t DTYPE:8;           ///< Directive Type         (DW11 bits[15:8])
    uint32_t DSPEC:16;          ///< Directive Specific     (DW11 bits[31:16])

    union
    {
        uint32_t dw12;                  ///< DW12
        struct                          ///< --- Enable Directive
        {
            uint32_t enable_ENDIR:1;    ///< Specifies the Directive Type for which to provide event notification
            uint32_t enable_resv1:7;    ///< Reserve
            uint32_t enable_DTYPE:8;    ///< This field specifies the Directive Type to enable or disable
            uint32_t enable_resv16:16;  ///< Reserve
        };
    };
    uint32_t reserved11[3];     ///< DW15..13
} NvmeAdminDirectiveSendCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminDirectiveSendCommand_t) == 64, "NVMe command size shall be 64");

typedef union 
{
    uint16_t all;
    struct
    {
        uint16_t RUstream  :4;
        uint16_t resved11_4  :4;
        uint16_t PUID        :8;
    };
}Dspec_t;
COMPILE_ASSERT(sizeof(Dspec_t) == sizeof(uint16_t), "Dspec size shall be 2");

/// @brief NVMe Admin Command structure - Directive Recieve
typedef  struct
{
    AdminCommandCommon_t DW9_0;  ///< DW9..0
    uint32_t NUMD;               ///< Number of Dwords       (DW10)
    uint16_t DOPER:8;            ///< Directive Operation    (DW11 bits[7:0])
    uint16_t DTYPE:8;            ///< Directive Type         (DW11 bits[15:8])
    union
    {
        uint16_t DSPEC;           ///< Directive Specific     (DW11 bits[31:16])
        struct                    ///< --- HD mode
        {
            uint16_t RUstream:4;
            uint16_t resved11_4:4;
            uint16_t PUID:8;
        };
    };
    union
    {
        uint32_t DW12;           ///< DW12
        struct                   ///< --- Stream
        {
            uint32_t NSR   :16;  ///< This field specifies the number of streams resources the host is requesting be allocated
            uint32_t resv16:16;  ///< Reserve
        };
    };

    uint32_t reserved13[3];      ///< DW15..13
} NvmeAdminDirectiveRecieveCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminDirectiveRecieveCommand_t) == 64, "NVMe command size shall be 64");

/// @brief Direct Return Parameter
typedef struct
{
    // Directives Supported
    uint32_t supp_Identify  :1;  // DW0
    uint32_t supp_Streams   :1;
    uint32_t reserved_0     :30;
    uint32_t reserved_1[7];      // DW1 ~ DW7

    // Directives Enable
    uint32_t enab_Identify  :1;  // DW8
    uint32_t enab_Streams   :1;
    uint32_t reserved_8     :30;
    uint32_t reserved_9[7];      // DW9 ~ DW15

    uint32_t reserved_16[1008];  // DW16 ~ DW1023
} DirecIdentifyReturnPara_t;
COMPILE_ASSERT(sizeof(DirecIdentifyReturnPara_t) == 4096, "Return Parameters Data Structure size shall be 4096");


/// @brief Stream Return Parameter
typedef struct
{
    // Directives Supported
    uint32_t msl:16;     // Max Stream Limit                 -- DW0
    uint32_t nssa:16;    // NVM Subsystem Streams Available
    uint32_t nsso:16;    // NVM Subsystem Streams Open       -- DW1
    uint32_t nssc:8;     // NVM Subsystem Stream Capability
    uint32_t rsv_1:8;
    uint32_t rsv_2[2];   //                                  -- DW2 ~ 3
    uint32_t sws;        // Stream Write Size                -- DW4
    uint32_t sgs:16;     // Stream Granularity Size          -- DW5
    uint32_t nsa:16;     // Namespace Streams Allocated
    uint32_t nso:16;     // Namespace Streams Open           -- DW6
    uint32_t rsv_3:16;
    uint32_t rsv_4;      //                                  -- DW7
} StreamReturnPara_t;
COMPILE_ASSERT(sizeof(StreamReturnPara_t) == 32, "Return Parameters Data Structure size shall be 32");



//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
#if CO_SUPPORT_DIRECTIVES
extern NvmeDirectiveMgr_t   gDirectiveMgr;
#endif
//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
extern void DirectiveMgr_Init(void);
extern Error_t SendDirective2Hp(HostAdminCmdCtx_t* pHostCmd, bool isRecovery);
#endif

