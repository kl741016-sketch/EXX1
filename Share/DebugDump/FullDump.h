/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "MemoryMapShared.h"
#include "RegNvmeCreg.h"
#include "RegNvmeCmdf.h"
#include "RegNvmeDatm.h"
#include "RegNvmePktm.h"
#include "RegNvmeQarb.h"
#include "RegNvmeStsm.h"
#include "RegNvmeBsrm.h"
#include "RegNvmeCsrm.h"
#include "RegNvmeCent.h"
#include "RegNvmeMi.h"
#include "RegNvmeFwscqe.h"
#include "NvmeSramData.h"
#include "RegNvmeHwll.h"
#include "RegMcod.h"
#include "RegTaa.h"
#include "RegXor.h"
#include "RegDsm.h"
#include "RegEcu.h"
#include "RegFlc.h"
#include "RegNfid.h"
#include "RegBds.h"
#include "RegFct.h"
/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define FULLDUMP_SIGNATURE                  (0x12345678)
#define FULLDUMP_MAJOR_VERSION              (0x00)
#define FULLDUMP_MINOR_VERSION              (0x01)
#define FULLDUMP_REASON_LENGTH              (28)
#define SECTION_INFO_NUM                    (22)
#define FULLDUMP_FILE_LENGTH                (100)
#define FULLDUMP_HEADER_SIZE                (1528)

// Full dump format info
#define C0C0_SIZE                           (0x00040000)
#define C0C1_SIZE                           (0x00040000)
#define C0C2_SIZE                           (0x00040000)
#define C0C3_SIZE                           (0x00040000)
#define C1C0_SIZE                           (0x00020000)
#define C1C1_SIZE                           (0x00020000)
#define C1C2_SIZE                           (0x00020000)
#define C1C3_SIZE                           (0x00020000)
#define C2C0_SIZE                           (0x00008000)
#define C2C1_SIZE                           (0x00008000)
#define DD_IDS_SIZE                         (HW_IDS_SHARED_SIZE + 0x800)

//NVMe Registers size
#define NVME_CREG_SIZE                      (sizeof(rNvmeCreg))
#define NVME_CMDF_SIZE                      (sizeof(rNvmeCmdf))
#define NVME_BSRM_SIZE                      (sizeof(rNvmeBsrm))
#define NVME_CSRM_SIZE                      (sizeof(rNvmeCsrm))
#define NVME_DATM_SIZE                      (sizeof(rNvmeDatm))
#define NVME_QARB_SIZE                      (sizeof(rNvmeQarb))
#define NVME_PKTM_SIZE                      (sizeof(rNvmePktm))
#define NVME_STSM_SIZE                      (sizeof(rNvmeStsm))
#define NVME_CENT_SIZE                      (sizeof(rNvmeCent))
#define NVME_HWLL_SIZE                      (sizeof(rNvmeHwll))
#define NVME_FWSCQE_SIZE                    (sizeof(rNvmeFwscqe))
#define NVME_MI_SIZE                        (sizeof(rNvmeMi))
#define NVME_CONTROLLER_SIZE                (sizeof(rNvmeController))
#define NVME_BITMAP_SIZE                    (sizeof(rNvmeBitmap))
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
//  ########################### Full dump header #############################
//-----------------------------------------------------------------------------
typedef struct 
{
    uint32_t         signature;
    uint16_t         majorVersion;
    uint16_t         minorVersion;
    uint64_t         pos;
    U8               reason[FULLDUMP_REASON_LENGTH];
    U8               file[FULLDUMP_FILE_LENGTH];
    uint32_t         line;
}FullDumpHeader_t;

//-----------------------------------------------------------------------------
//  ########################### Full dump body ##############################
//-----------------------------------------------------------------------------
typedef struct 
{
    uint8_t nvmeCreg[NVME_CREG_SIZE];
    uint8_t nvmeCmdf[NVME_CMDF_SIZE];
    uint8_t nvmeBsrm[NVME_BSRM_SIZE];
    uint8_t nvmeCsrm[NVME_CSRM_SIZE];
    uint8_t nvmeDatm[NVME_DATM_SIZE];
    uint8_t nvmeQarb[NVME_QARB_SIZE];
    uint8_t nvmePktm[NVME_PKTM_SIZE];
    uint8_t nvmeStsm[NVME_STSM_SIZE];
    uint8_t nvmeCent[NVME_CENT_SIZE];
    uint8_t nvmeHwll[NVME_HWLL_SIZE];
    uint8_t nvmeFwscqe[NVME_FWSCQE_SIZE];
    uint8_t nvmeMi[NVME_MI_SIZE];
    uint8_t nvmeCtrler[NVME_CONTROLLER_SIZE];
    uint8_t nvmeBitmap[NVME_BITMAP_SIZE];
}NvmeHWReg_t;
