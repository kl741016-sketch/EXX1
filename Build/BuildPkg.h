#pragma once
// ============================================================================
//
//     Copyright (c) Marvell Corporation 2000-2012  -  All rights reserved
//
//  This computer program contains confidential and proprietary information,
//  and  may NOT  be reproduced or transmitted, in whole or in part,  in any
//  form,  or by any means electronic, mechanical, photo-optical, or  other-
//  wise, and  may NOT  be translated  into  another  language  without  the
//  express written permission from Marvell Corporation.
//
// ============================================================================
// =      C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L       =
// ============================================================================
//
//! @file
//! @brief <b> Header file package for Platform Build </b>
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include
//-----------------------------------------------------------------------------
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <setjmp.h>
#include <time.h>

#include "BuildCommon.h"
#include "DeviceTypes.h"
#include "SysTypes.h"
#include "MessageTypes.h"
#include "ErrorCodes.h"
#include "LinkList.h"
#include "Mathematics.h"
#include "BitArray.h"
//#include "SharedVarsSoc.h"

//#include "MemoryMap.h"
#include "HwLimits.h"
#include "FwLimits.h"
#include "HwConfig.h"
#include "FwConfig.h"
//#include "NamingRule.h"
#include _NAND_PKG_
#include "TargetRef.h"
#include "Debug.h"

#include "AutoInit.h"
#include "InitCfg.h"
