//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file Pcie.h
*
* Pcie module APIs Header files
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalPciePhy.h"
#include "HalPcieLink.h"
#include "ErrorCodes.h"
/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef enum _ErrorStatus
{
    BadDllp         = 0,
    BadTlp          = 1,
    RcvErr          = 2,
    ReplayTimeout   = 3,
    ReplayRollover  = 4,
    FcProt          = 5,
    DllpProt        = 6,
    CplTimeout      = 7,
    Qoverflow       = 8,
    UnexpCpl        = 9,
    CplUr           = 10,
    CplCa           = 11,
    RcvdReqCa       = 12,
    RcvdReqUr       = 13,
    Ecrc            = 14,
    MalformedTlp    = 15,
    CplPoisoned     = 16,
    WreqPoisoned    = 17,
    SlvDpErr        = 18,
    MstrDpErr       = 19,
    AppParity0      = 20,
    AppParity1      = 21,
    AppParity2      = 22,
    TotalErr        = 23
} ErrorStatus;

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
typedef void (*CiiAddrMatchHandler_t)(uint32_t ciiAddrMatchId);

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
 * @Brief PCIe intr initialization
 *
 * @param[in ]  N/A

 * @return      N/A
 */
//-----------------------------------------------------------------------------
void Pcie_IntrInit(void);


void Pcie_Reboot(void);

//-----------------------------------------------------------------------------
/**
    @brief Pcie link init

    @param[in]  portId          Pcie port index

    @return     Error_t         cEcNoError   Pcie link successfully reset
**/
//-----------------------------------------------------------------------------
Error_t Pcie_LinkInit(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Pcie link config

    @param[in]  portId          Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void Pcie_LinkConfig(PciePort_t portId);

/**
 *   @brief Pcie phy re-initial
 *
 *   @param[in]  portId          Pcie port index
 *   @param[in]  pPciePortType   Pcie prot type 0:dual port, 1:single port
 *   @return     Error_t         cEcNoError   Pcie phy successfully reinit
 */
Error_t Pcie_ReInitialPhy(PciePort_t portId, PciePortType_t pciePortType);

//-----------------------------------------------------------------------------
/**
 * @Brief Polling interrupt status to process PREST# interrupt
 *
 * @param[in ]  N/A
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------
void Pcie_PerstResetHandling(void);

//-----------------------------------------------------------------------------
/**
 * @Brief Handle NSSR
 *
 * @param[in]  portId          Pcie port index
 * @return      N/A
 */
//-----------------------------------------------------------------------------
void Pcie_SubsystemResetHandling(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @Brief Dump PCIe error counter.

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void HalPcieErr_DumpErrorCounter(uint32_t portId);

//-----------------------------------------------------------------------------
/**
 * @Brief Pcie CII intercept Pcie register
 *
 * @param[in]    ciiAddrMatchId             CII Address Match Id
 * @param[in]    ciiRegAddrMatchCtrlInfo    CII Register address match control information
 * @param[in]    pcieCiiMatchHandler        CII Address match hanlder
 *
 * @return       Error_t                    cEcInvalidParameter: CII address match Id is invalid or
                                                                 CII address match handler is invalid
                                            cEcUnsupported:      CII is unsupported
                                            cEcNoError           CII intercept register success
 */
//-----------------------------------------------------------------------------
Error_t Pcie_CfgInterceptReg(uint32_t ciiAddrMatchId, PcieCiiAddrMatchCtrlInfo_t ciiRegAddrMatchCtrlInfo, CiiAddrMatchHandler_t ciiAddrMatchHandler);

