// ====================================================================================
//
// == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
/*
		This computer program contains confidential and proprietary information, and may
		NOT be reproduced or transmitted, in whole or in part, in any form, or by any means
		electronic, mechanical, photo-optical, or otherwise, and may NOT be translated
		into another language without the express written permission from Solid State
		Storage Technology Corporation, SSSTC.
*/
// == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
//
//=====================================================================================
#pragma once
/***********************************************************************************
*                                                                                  *
* Include files                                                        *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "HwConfig.h"

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
// NameSpace PI Error
#pragma pack(1)
typedef struct
{
	uint32_t piGuardFail;
	uint32_t piApptagFail;
	uint32_t piReftagFail;

}Stat_NVMe_NSID_t;
#pragma pack()

//Telemetry Information
#pragma pack(1)
typedef struct
{
	// Pcie Error Cnt
	uint64_t num_Warm_Rst;
	uint64_t num_Hot_Rst;
	uint64_t num_Func_Rst;
	uint64_t num_Warm_Rst_DuringCmd; 
	uint64_t num_Hot_Rst_DuringCmd; 
	uint64_t num_Func_Rst_DuringCmd;
	uint32_t num_Warm_Rst_DuringBoot;
	uint32_t num_Hot_Rst_DuringBoot;
	uint32_t num_Func_Rst_DuringBoot;
	uint32_t num_RTS;     // Number of Replay Timer Timeout Status 
	uint32_t num_RRS;     // Number of REPLAY_NUM Rollover Status
	uint32_t num_BDS;     // Number of Bad DLLP Status (BDS)
	uint32_t num_BTS;     // Number of Bad TLP Status  (BTS)
	uint32_t num_RES;     // Number of Receiver Error Status (RES)
	uint32_t num_CTS;     // Number of Completion Timeout Status (CTS)

	// Nvme Info
	uint64_t num_TrimCmd;
	uint64_t num_E3D_fail;
	uint32_t num_Ctrl_Rst_DuringCmd; 
	uint32_t num_nssr_DuringCmd;
	Stat_NVMe_NSID_t NSID[SUP_NUM_OF_NAMESPACES];

} TeleInfo_t;
#pragma pack()

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
void TeleInfo_OneTimeInit (void);
void TeleInfo_Backup      (void);