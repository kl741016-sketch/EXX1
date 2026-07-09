// ============================================================================
//
//     Copyright (c) Marvell Corporation 2000-2015  -  All rights reserved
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
#pragma once

#include "InitCfg.h"
#include "SysTypes.h"
#include "MemorySection.h"

typedef void (*init_ep_t) (void);

#define _tostring(x)            #x

#define AUTO_INIT_SECT(_qual)   section(".sysinit."_tostring(_qual))

/*
 * DEFINE_INIT_ENTRY registers an automatic initialization entry point. The given
 * function 'init_entry' will be called implicitly during system initialization.
 * Since there are multiple register auto-init entries, to control the execution
 * order might be important. The second parameter '_qual' of DEFINE_INIT_ENTRY is
 * used to control the execution order. basically you can treat _qual as a C string
 * without quota '"'. The smaller string will be called earlier. For strings which
 * are equal, the execution order is unpredictable (might depend on link order).
 */
#ifdef __GNUC__
#define DEFINE_INIT_ENTRY(init_entry, _qual) \
        const init_ep_t ATTR_USED ATTRIBUTE(AUTO_INIT_SECT(_qual)) _##init_entry = init_entry;
#else
#define DEFINE_INIT_ENTRY(init_entry, _qual) \
        const init_ep_t ATTR_USED ATTRIBUTE(AUTO_INIT_SECT(_qual)) _##init_entry = init_entry;
#endif

#if defined(LITE_BUILD) || defined(TL_BUILD)
#undef DEFINE_INIT_ENTRY
#define DEFINE_INIT_ENTRY(init_entry, _qual)
#endif

