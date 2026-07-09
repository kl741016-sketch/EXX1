//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file HalPcieDump.c
//! @brief PCIe module middle layer APIs
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "HalPcieDump.h"
#include "HalPciePhy.h"
#include "HalPcieLink.h"
#include "HalApb.h"
#include "SysTypes.h"
#include "MrvlGen.h"
#include "RegPcie.h"
#include "RegPcieX4Assist.h"
#include "RegPcieIatuX2.h"
#include "RegPcieIatuX4.h"
#include "RegPciePfMaskX4.h"
#include "RegPciePfMaskX2.h"
#include "RegPciePfX2.h"
#include "RegPcieVfX4.h"
#include "RegPciePhyTop.h"
#include "RegPcieX2Assist.h"
#include "RegPhyWrapper.h"
#include "NvmeGetLogPage.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
//#define FLOAT_TO_INTEGER_FACTOR       10000   //1 * 1000 * 1000

#define FLOAT_TO_INTEGER_FACTOR_GOOD     10 * 1000
#define FLOAT_TO_INTEGER_FACTOR_BETTER   100 * 1000
#define FLOAT_TO_INTEGER_FACTOR_BEST     1000 * 1000


#define BER_THRESHOLD_1             10            // Equal to  (0.0000001) * FLOAT_TO_INTEGER_FACTOR.
                                                  // SHOULD be updated with FLOAT_TO_INTEGER_FACTOR accordingly.
#define BER_THRESHOLD_2             100           // Equal to  (0.00001) * FLOAT_TO_INTEGER_FACTOR.
                                                  // SHOULD be updated with FLOAT_TO_INTEGER_FACTOR accordingly.
#define PHY_0                       (0)           // PCIe phy index 0.
#define PHY_1                       (1)           // PCIe phy index 1.
#define MAX_PHY                     (1)           // PCIe maxinum phy number.
#define MAX_LANE                    (1)           // PCIe maxinum lan number by phy.
#define PHY_0_REGISTER_END_ADDRESS  (0x100ce800) //(0x100ce730)  // PCIe phy 0 register end address
#define PHY_1_REGISTER_END_ADDRESS  (0x100ee800) //(0x100ee730)  // PCIe phy 1 register end address
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct
{
    //Given variable
    int32_t phaseSkip;              // Set the skip value on the phase in the EOM edge search routine
    int32_t voltageSkip;            // Set the skip value on the voltage in the EOM edge search routine

    //input variable
    int32_t noPlotLoop;             // 0= eye plotting enabled, any number = loop count of eyeheight/eyewidth printing without plotting the eye
    int32_t phaseMapStep;           // Set the step value on the phase when plotting the eye diagram
    int32_t voltageMapStep;         // Set the step value on the phase when plotting the eye diagram

    //running variable
    int32_t leftEdge;               // estimated left edge of eye
    int32_t rightEdge;              // estimated right edge of eye
    int32_t topEdge;                // estimated top edge of eye
    int32_t eyeCenter;              // estimated eye center
    int32_t eyeWidth;               // eye width
    int32_t eyeHeight;              // eye height
}PcieEom_t;

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static Error_t InitEom(PciePort_t portId);
static void SetPhase(PciePrintf_t printf, PciePort_t portId, int32_t nTargetPhase);
static void SetLane(PciePrintf_t printf, PciePort_t portId, uint32_t lane);
static void SetVoltage(PciePort_t portId, int32_t nTargetVoltage);
static Error_t StartEyeStat(PciePort_t portId);
static uint64_t GetErrorCounter(PciePort_t portId, int32_t eyeHalf);
static uint64_t GetSampleCounter(PciePort_t portId, int32_t eyeHalf);
static uint32_t GetBer(PciePrintf_t printf, PciePort_t portId, int32_t nPhase, int32_t nVoltage, int32_t eyeHalf, uint32_t Quality);
static void FindEyeEdges(PciePrintf_t printf, PcieRxPhyEomLaneDescriptor_t* pPcieEomLaneData, PciePort_t portId, PcieEom_t* pPcieEomParam, uint32_t laneNum, uint32_t Quality, Lane_Descriptor_t *Lane_Descriptor);
static void MapEye(PciePrintf_t printf, PcieRxPhyEomLaneDescriptor_t* pPcieEomLaneData, PciePort_t portId, PcieEom_t* pPcieEomParam, uint32_t Quality ,Lane_Descriptor_t* Lane_Descriptor, uint8_t* BuffAddr);
static PciePort_t GetLanePciePort(PciePrintf_t printf, uint32_t lane);
static void ConfigDumpInfo(PciePrintf_t printf, uint32_t pciePhy, uint32_t pcieLane);
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Dumps PCIe debug information.

    @param[in]  printf         stand for that the 'printf' function will be input as an input parameter
    @param[in]  pcieDumpFlag   Each Bit of this value stands for:
                               BIT(0): Dump PCIe PF info
                               BIT(1): Dump PCIe Core info
                               BIT(2): Dump PCIe PHY info
                               BIT(3): Dump PCIe IATU info
                               BIT(4): Dump PCIe Mask info
                               BIT(5): Dump PCIe Vf info
                               BIT(6): Dump Pcie Eom for all 4 lanes

    @return     None
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpInfo(PciePrintf_t printf, uint32_t pcieDumpFlag)
{
    if (pcieDumpFlag & cDumpPciePf)
    {
        HalPcie_DumpPfInfo(printf);
    }

    if (pcieDumpFlag & cDumpPcieCore)
    {
        HalPcie_DumpCoreInfo(printf);
    }

    if (pcieDumpFlag & cDumpPciePhy)
    {
        HalPcie_DumpPhyInfo(printf);
    }

    if (pcieDumpFlag & cDumpPcieIatu)
    {
        HalPcie_DumpIatuInfo(printf);
    }

    if (pcieDumpFlag & cDumpPcieMask)
    {
        HalPcie_DumpMaskInfo(printf);
    }

    if (pcieDumpFlag & cDumpPcieVf)
    {
        HalPcie_DumpVfInfo(printf);
    }

    if (pcieDumpFlag & cDumpPcieEom)
    {
        HalPcie_DumpEom(printf, NULL, cPcieLane0, 0, 1, 1, No_quality, NULL, NULL);
        HalPcie_DumpEom(printf, NULL, cPcieLane1, 0, 1, 1, No_quality, NULL, NULL);
        HalPcie_DumpEom(printf, NULL, cPcieLane2, 0, 1, 1, No_quality, NULL, NULL);
        HalPcie_DumpEom(printf, NULL, cPcieLane3, 0, 1, 1, No_quality, NULL, NULL);
    }

}

//-----------------------------------------------------------------------------
/**
    @brief Dump PCIe Pf Register Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpPfInfo(PciePrintf_t printf)
{
    printf("\n[Pcie Pf Regs]\n");
    if (HalApb_GetGpioLatchInputValue(cPin7) == cPcieSinglePort)
    {
        if (HalPcie_PhyIsPclkEnabled(cPciePort0))
        {
            printf("PciePfX4 Regs: \n");
            //HalPcie_DumpMemU32(printf, (uint32_t)&rPciePfX4, sizeof(rPciePfX4));
            HalPcie_DumpMemU32(printf, (uint32_t)&rPciePfX4, 0xC8C);
        }
        else
        {
            printf("Pcie pclk0 output is disable, PCIe PF X4 Dump failed\n");
        }
    }
    else
    {
        if (HalPcie_PhyIsPclkEnabled(cPciePort0))
        {
            printf("PciePfX4 Regs: \n");
            HalPcie_DumpMemU32(printf, (uint32_t)&rPciePfX4, sizeof(rPciePfX4));
        }
        else
        {
            printf("Pcie pclk0 output is disable, PCIe PF X4 Dump failed\n");
        }

        if (HalPcie_PhyIsPclkEnabled(cPciePort1))
        {
             printf("PciePfX2 Regs: \n");
             HalPcie_DumpMemU32(printf, (uint32_t)&rPciePfX2, sizeof(rPciePfX2));
        }
        else
        {
            printf("Pcie pclk1 output is disable, PCIe PF X2 Dump failed\n");
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump PCIe Core Register Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpCoreInfo(PciePrintf_t printf)
{
    printf("\n[Pcie Core Info Regs]\n");
    if (HalApb_GetGpioLatchInputValue(cPin7) == cPcieSinglePort)
    {
        if (HalPcie_PhyIsPclkEnabled(cPciePort0))
        {
            printf("rPcieAssistX4 Regs: \n");
            HalPcie_DumpMemU32(printf, (uint32_t)&rPcieAssistX4, sizeof(rPcieAssistX4));
        }
        else
        {
            printf("Pcie pclk0 output is disable, PCIe Assist X4 Dump failed\n");
        }
    }
    else
    {
        if (HalPcie_PhyIsPclkEnabled(cPciePort0))
        {
            printf("rPcieAssistX4 Regs: \n");
            HalPcie_DumpMemU32(printf, (uint32_t)&rPcieAssistX4, sizeof(rPcieAssistX4));
        }
        else
        {
            printf("Pcie pclk0 output is disable, PCIe Assist X4 Dump failed\n");
        }

        if (HalPcie_PhyIsPclkEnabled(cPciePort1))
        {
             printf("rPcieAssistX2 Regs: \n");
             HalPcie_DumpMemU32(printf, (uint32_t)&rPcieAssistX2, sizeof(rPcieAssistX2));
        }
        else
        {
            printf("Pcie pclk1 output is disable, PCIe Assist X2 Dump failed\n");
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump PCIe Iatu X2 and X4 Register Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpIatuInfo(PciePrintf_t printf)
{
    printf("\n[Pcie Iatu Info Regs]\n");
    if (HalApb_GetGpioLatchInputValue(cPin7) == cPcieSinglePort)
    {
        if (HalPcie_PhyIsPclkEnabled(cPciePort0))
        {
            printf("rPcieIatuX4 Regs: \n");
            HalPcie_DumpMemU32(printf, (uint32_t)&rPcieIatuX4, sizeof(rPcieIatuX4));
        }
        else
        {
            printf("Pcie pclk0 output is disable, PCIe Iatu X4 Dump failed\n");
        }
    }
    else
    {
        if (HalPcie_PhyIsPclkEnabled(cPciePort0))
        {
            printf("rPcieIatuX4 Regs: \n");
            HalPcie_DumpMemU32(printf, (uint32_t)&rPcieIatuX4, sizeof(rPcieIatuX4));
        }
        else
        {
            printf("Pcie pclk0 output is disable, PCIe Iatu X4 failed\n");
        }

        if (HalPcie_PhyIsPclkEnabled(cPciePort1))
        {
             printf("rPcieIatuX2 Regs: \n");
             HalPcie_DumpMemU32(printf, (uint32_t)&rPcieIatuX2, sizeof(rPcieIatuX2));
        }
        else
        {
            printf("Pcie pclk1 output is disable, PCIe Iatu X2 Dump failed\n");
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump PCIe Mask X2 and X4 Register Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpMaskInfo(PciePrintf_t printf)
{
    printf("\n[Pcie Mask Info Regs]\n");
    if (HalApb_GetGpioLatchInputValue(cPin7) == cPcieSinglePort)
    {
        if (HalPcie_PhyIsPclkEnabled(cPciePort0))
        {
            printf("rPciePfMaskX4 Regs: \n");
            HalPcie_DumpMemU32(printf, (uint32_t)&rPciePfMaskX4, sizeof(rPciePfMaskX4));
        }
        else
        {
            printf("Pcie pclk0 output is disable, PCIe Mask X4 Dump failed\n");
        }
    }
    else
    {
        if (HalPcie_PhyIsPclkEnabled(cPciePort0))
        {
            printf("rPciePfMaskX4 Regs: \n");
            HalPcie_DumpMemU32(printf, (uint32_t)&rPciePfMaskX4, sizeof(rPciePfMaskX4));
        }
        else
        {
            printf("Pcie pclk0 output is disable, PCIe Mask X4 failed\n");
        }

        if (HalPcie_PhyIsPclkEnabled(cPciePort1))
        {
             printf("rPciePfMaskX2 Regs: \n");
             HalPcie_DumpMemU32(printf, (uint32_t)&rPciePfMaskX2, sizeof(rPciePfMaskX2));
        }
        else
        {
            printf("Pcie pclk1 output is disable, PCIe Mask X2 Dump failed\n");
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump PCIe Vf X2 and X4 Register Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpVfInfo(PciePrintf_t printf)
{
    printf("\n[Pcie Vf Info Regs]\n");
    if (HalPcie_PhyIsPclkEnabled(cPciePort0))
    {
        HalPcie_DumpMemU32(printf, (uint32_t)&rPcieVfX4, sizeof(rPcieVfX4));
    }
    else
    {
        printf("Pcie pclk output is disable, PCIe Vf X4 Dump failed\n");
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump PCIe Phy and PCIe Phy TOP Register Debug Info.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpPhyInfo(PciePrintf_t printf)
{
    uint32_t pciePhy     = 0;
    uint32_t pcieLane    = 0;
    
    printf("\n[Pcie Phy Info Regs]\n");
    if (HalApb_GetGpioLatchInputValue(cPin7) == cPcieSinglePort)
    {
        if (HalPcie_PhyIsPclkEnabled(cPciePort0))
        {
            printf("\n[rPciePhyTop0 Regs Single Port]\n");

            for (pciePhy = 0; pciePhy <= MAX_PHY; pciePhy++)
            {
                for (pcieLane = 0; pcieLane < MAX_LANE; pcieLane++)
                {
                    ConfigDumpInfo(printf, pciePhy, pcieLane);
                }
            }
            
            printf("\n[rPhyWrapper Regs]\n");
            HalPcie_DumpMemU32(printf, (uint32_t)&rPhyWrapper, sizeof(rPhyWrapper));
        }
        else
        {
            printf("Pcie pclk0 output is disable, PCIe Phy 0 Dump failed\n");
        }
    }
    else
    {
        if (HalPcie_PhyIsPclkEnabled(cPciePort0))
        {
            printf("\n[rPciePhyTop0 Regs Dual Port]\n");
            for (pcieLane = 0; pcieLane < MAX_LANE; pcieLane++)
            {
               ConfigDumpInfo(printf, pciePhy, pcieLane);
            }
        }
        else
        {
            printf("Pcie pclk0 output is disable, PCIe Phy 0 failed\n");
        }

        if (HalPcie_PhyIsPclkEnabled(cPciePort1))
        {
            pciePhy = 1;
            printf("\n[rPciePhyTop1 Regs]\n");
            for (pcieLane = 0; pcieLane < MAX_LANE; pcieLane++)
            {
                ConfigDumpInfo(printf, pciePhy, pcieLane);
            }
        }
        else
        {
            printf("Pcie pclk1 output is disable, PCIe Phy 1 Dump failed\n");
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Dump PCIe Phy Info for Marvell.

    @param[in]  printf   stand for that the 'printf' function will be input as an input parameter

    @return     none
**/
//-----------------------------------------------------------------------------
static void ConfigDumpInfo(PciePrintf_t printf, uint32_t pciePhy, uint32_t pcieLane)
{
    uint32_t endOfRegAddress = PHY_0_REGISTER_END_ADDRESS;

    if(pciePhy == PHY_1)
    {
       endOfRegAddress = PHY_1_REGISTER_END_ADDRESS;
    }
    printf("\n[Phy%d, Lane%d]\n",pciePhy,pcieLane);
    // HalPcie_PhyLaneSwitch(pciePhy, pcieLane);
    HalPcie_DumpMemU32(printf, (uint32_t)&rPciePhyTop[pciePhy], (endOfRegAddress - (uint32_t)&rPciePhyTop[pciePhy]) + sizeof(uint32_t));
 }

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the Register inforamtion.

    @param[in] printf                     stand for that the 'printf' function will be input as an input parameter
    @param[in] address                    start data address to dump
    @param[in] dumpByteSize               byte size to dump

    @return None.
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpMemU32(PciePrintf_t printf, uint32_t address, uint32_t dumpByteSize)
{
    uint32_t count = 0;         //number of data to print(Dword)
    uint32_t itemPerLine = 4;   //display dwords per line
    uint32_t* pData = (uint32_t *)address;
    uint32_t i;

    count = dumpByteSize/sizeof(uint32_t);

    while(count > 0)
    {
        for (i = 0; count > 0 && i < itemPerLine; count--, i++)
        {
            if(i == 0)
            {
                printf("0x%x:",address);
                address += itemPerLine * 4;
            }
            printf(" %08x", *pData);

            if ((i == itemPerLine - 1) || (count == 1))
            {
                printf("\n");
            }

            pData++;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief EOM capture main routine

    @param[in]  printf             stand for that the 'printf' function will be input as an input parameter
    @param[in]  pPcieEomLaneData   Pcie Rx Phy Eom Lane buffer pointer
    @param[in]  laneNum            Set the Lane/Port number for target RX EOM function
    @param[in]  noplotloop         0= eye plotting enabled, any number = loop count of eyeheight/eyewidth printing without plotting the eye
    @param[in]  phaseMapStep       Set the step value on the phase when plotting the eye diagram
    @param[in]  voltageMapStep     Set the step value on the voltage when plotting the eye diagram

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_DumpEom(PciePrintf_t printf, PcieRxPhyEomLaneDescriptor_t* pPcieEomLaneData,  uint32_t laneNum, uint32_t noplotloop, uint32_t phaseMapStep, uint32_t voltageMapStep, uint32_t Quality, Lane_Descriptor_t* Lane_Descriptor, uint8_t* BuffAddr)
{ 
    int32_t i;
    PciePort_t portId;
    PcieEom_t PciePomParam;
    uint32_t pcieSpeed;
    uint32_t dfe_res_0;
    uint32_t phase_per_UI;
    float ui;
    float uiDecimal;
    uint8_t status = 0;
	uint8_t MonCmd = FALSE;
    PciePomParam.phaseSkip          = 4;
    PciePomParam.voltageSkip        = 4;
    PciePomParam.noPlotLoop         = noplotloop;
    PciePomParam.phaseMapStep       = phaseMapStep;
    PciePomParam.voltageMapStep     = voltageMapStep;
    PciePomParam.leftEdge           = 0;
    PciePomParam.rightEdge          = 0;
    PciePomParam.topEdge            = 0;
    PciePomParam.eyeCenter          = 0;
    PciePomParam.eyeWidth           = 0;
    PciePomParam.eyeHeight          = 0;

	if(Quality == No_quality)
    {
        MonCmd = TRUE;

    }
	if (pPcieEomLaneData != NULL)
    {
        pPcieEomLaneData->pcieEomDescHeader.Lane   = laneNum;
        pPcieEomLaneData->pcieEomDescHeader.MS     = 0;
        pPcieEomLaneData->pcieEomDescHeader.Eye    = 0;
        pPcieEomLaneData->pcieEomDescHeader.Top    = 0;
        pPcieEomLaneData->pcieEomDescHeader.Bottom = 0;
        pPcieEomLaneData->pcieEomDescHeader.Left   = 0;
        pPcieEomLaneData->pcieEomDescHeader.Right  = 0;
        pPcieEomLaneData->pcieEomDescHeader.NROWS  = 0;
        pPcieEomLaneData->pcieEomDescHeader.NCLOS  = 0;
        pPcieEomLaneData->pcieEomDescHeader.VSLEN  = PCIE_EOM_LANE_DESC_VENDOR_SIZE;
    }

    portId = GetLanePciePort(printf, laneNum);
    if (portId >= cPciePortNum)
    {
        return;
    }

    if (HalApb_GetGpioLatchInputValue(cPin7) == cPcieSinglePort)
    {
        if (!HalPcie_PhyIsPclkEnabled(cPciePort0))    //check single port Phy ready
        {
            printf("Pcie Port: %d Phy Not Ready, Please Check\r\n", cPciePort0);
            return;
        }
        else
        {
            if (!HalPcie_LinkIsDataLinkLayerUp(cPciePort0))  //check single port link ready for 4 lanes on 1 port
            {
                printf("Pcie Port: %d Link Not Ready, Please Check\r\n", cPciePort0);
                return;
            }
        }
    }
    else // Dual port Mode
    {
        if (!HalPcie_PhyIsPclkEnabled(portId))    //check port Phy ready
        {
            printf("Pcie Port: %d Phy Not Ready, Please Check\r\n", portId);
            return;
        }
        else
        {
            if (!HalPcie_LinkIsDataLinkLayerUp(portId))  //check single port link ready for 4 lanes on 2 port (0:1 for port0, 2,3 for port1)
            {
                printf("Pcie Port: %d Link Not Ready, Please Check\r\n", portId);
                return;
            }
        }
    }

    if (pPcieEomLaneData == NULL)
    {
        printf("Start Lane: %d Eom Dump\r\n", laneNum);
    }

    // Disable Broadcast to access individual Lane
    rPciePhyTop[portId].commonSystem.b.BROADCAST = 0;

    //set lane
    SetLane(printf, portId, laneNum);

    //set Lane number
    for (i = 0; i < 5; i++)    // to allow to find the eye opening in several passes(5x)
    {
        // Start EOM
        if (pPcieEomLaneData == NULL)
        {
            printf("InitEOM\r\n");
        }

        status = InitEom(portId);
        if (status)
        {
            printf("InitEOM Fail \r\n");
        }

        // Find the eye edges for faster mapping
        if (pPcieEomLaneData == NULL)
        {
            printf("FindEyeEdges\r\n");
        }

        if(MonCmd == TRUE)
        {
            FindEyeEdges(printf, pPcieEomLaneData, portId, &PciePomParam, laneNum, No_quality ,NULL);
        }
        else 
        {
            FindEyeEdges(printf, pPcieEomLaneData, portId, &PciePomParam, laneNum, Quality, Lane_Descriptor);
            if(smEomAbort == TRUE)
            {
                return;
            }
        }

        if (PciePomParam.eyeWidth != 0)   // retry if no eye found
        {
            break;   // eye opening already found
        }
    }

    if (PciePomParam.eyeWidth != 0)
    {
        // Map Eye
        if (pPcieEomLaneData == NULL)
        {
            printf("MapEye\r\n");
        }

        // option: override toEdge to start from topmost
        //topEdge = 0x3F;

        if (PciePomParam.noPlotLoop == 0)
        {
            PciePomParam.eyeCenter = 0;

            if(MonCmd == TRUE)
            {
                MapEye(printf, pPcieEomLaneData, portId, &PciePomParam, No_quality, NULL, NULL);
            }
            else
            {
                MapEye(printf, pPcieEomLaneData, portId, &PciePomParam, Quality, Lane_Descriptor, BuffAddr);   // in comphy-28G override eyeCenter = 0
                if(smEomAbort == TRUE)
                {
                    return;
                }
            
            }
        }
        else
        {
            for (i=1; i <= PciePomParam.noPlotLoop; i++)
            {
                if (pPcieEomLaneData == NULL)
                {
                    printf("\n Measuring Eye height and Eye width\r\n");
                }
                PciePomParam.eyeCenter = 0;
                MapEye(printf, pPcieEomLaneData, portId, &PciePomParam, No_quality, NULL, NULL);   // in comphy-28G override eyeCenter = 0
            }
        }

        //which = "EP";
        if (HalApb_GetGpioLatchInputValue(cPin7) == cPcieSinglePort)
        {
            pcieSpeed = rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_LINK_SPEED;
            if (pPcieEomLaneData == NULL)
            {
                printf("Single Port Pcie Port 0 Gen=%d\r\n", pcieSpeed);
            }
        }
        else
        {
            if (portId == cPciePort0)
            {
                pcieSpeed = rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_LINK_SPEED;
                if (pPcieEomLaneData == NULL)
                {
                    printf("Dual Port Pcie Port 0 Gen=%d\r\n", pcieSpeed);
                }
            }
            else //Pcie Port 1
            {
                pcieSpeed = rPciePfX2.pciePfX2LinkControlLinkStatus.b.PCIE_CAP_LINK_SPEED;
                if (pPcieEomLaneData == NULL)
                {
                    printf("Dual Port Pcie Port 1 Gen=%d\r\n", pcieSpeed);
                }
            }
        }

        switch (pcieSpeed)
        {
            case cPcieGen2:
                dfe_res_0 = (((rPciePhyTop[portId].rsvd60b4[1]) >> 3) & 0x3);
                phase_per_UI = 128;
                break;

            case cPcieGen3:
                dfe_res_0 = (((rPciePhyTop[portId].rsvd60b4[2]) >> 3) & 0x3);
                phase_per_UI = 128;
                break;

            case cPcieGen4:
                dfe_res_0 = (((rPciePhyTop[portId].rsvd60b4[3]) >> 3) & 0x3);
                phase_per_UI = 64;
                break;

            case cPcieGen5:
                dfe_res_0 = (((rPciePhyTop[portId].rsvd60b4[4]) >> 3) & 0x3);
                phase_per_UI = 64;
                break;

            default: // cPcieGen1
                dfe_res_0 = (((rPciePhyTop[portId].rsvd60b4[0]) >> 3) & 0x3);
                phase_per_UI = 128;
                break;
        }

        ui = (float)((float)PciePomParam.eyeWidth / (float)phase_per_UI);
        uiDecimal = (float)ui - (int)ui;

        if (pPcieEomLaneData == NULL)
        {
            printf("dfe_res_f0=%d\r\n", dfe_res_0);
            printf("[%d] H = %d mV = %d [mV]\r\n", laneNum, PciePomParam.eyeHeight, (PciePomParam.eyeHeight * (dfe_res_0 + 2)));
            printf("[%d] W = %d UI = %d.%d [UI]\r\n", laneNum, PciePomParam.eyeWidth, (int)ui, (int)(uiDecimal * 1000));
        }
    }
    else
    {
        if(MonCmd != TRUE)
        {
            MEM_COPY((uint8_t*)BuffAddr, (uint8_t*)Lane_Descriptor, sizeof(Lane_Descriptor_t));
        }
        printf("\r\n Eye Not Found!!!\r\n");
    }

    // Restore original settings

    rPciePhyTop[portId].firmwareTrainControl2.b.ESM_EN_LANE = 0; // Disable EOM

    // Re-enable Broadcast to access all Lanes (NOTE: ASSUMING BROADCAST IS ENABLED BEFORE EOM CALL)
    rPciePhyTop[portId].commonSystem.b.BROADCAST = 1;

    if (pPcieEomLaneData == NULL)
    {
        printf("End Lane: %d Eom Dump\r\n", laneNum);
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
//  Eom Code Start
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief EOM module initialization

    @param[in]  portId          Pcie Port Id

    @return     none
**/
//-----------------------------------------------------------------------------
static Error_t InitEom(PciePort_t portId)
{
    bool timeout;
    //uint32_t EOMrdy;

    // Disable EOM to reset EOM logic
    rPciePhyTop[portId].firmwareTrainControl2.b.ESM_PHASE_LANE_9_0 = 0;
    rPciePhyTop[portId].firmwareDfeControl1.b.ESM_VOLTAGE_LANE_7_0 = 0;

    // Disable EOM
    rPciePhyTop[portId].firmwareTrainControl2.b.ESM_EN_LANE = 0;
    Mrvl_WaitUntil((rPciePhyTop[portId].firmwareDfeControl1.b.EOM_READY_LANE == 0), 10000, &timeout);
    if(timeout)
    {
        return cEcTimeOut;
    }

    // Enable EOM
    rPciePhyTop[portId].firmwareTrainControl2.b.ESM_EN_LANE = 1;
    Mrvl_WaitUntil((rPciePhyTop[portId].firmwareDfeControl1.b.EOM_READY_LANE == 1), 100000, &timeout);
    if(timeout)
    {
        return cEcTimeOut;
    }

    // EOM Population Initialization
     rPciePhyTop[portId].firmwareCdsControl1.b.EOM_BER_LANE_3_0 = 0x6;   // Target 10^-6 BER

     return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief set lane

    @param[in]  printf          stand for that the 'printf' function will be input as an input parameter
    @param[in]  portId          Pcie Port Id
    @param[in]  lane            Set the Lane/Port number for target RX EOM function

    @return     none
**/
//-----------------------------------------------------------------------------
static void SetLane(PciePrintf_t printf, PciePort_t portId, uint32_t lane)
{
    if(lane >= 2)
    {
        lane -=2;
    }

    switch(lane)
    {
        case 0:
            rPciePhyTop[portId].commonSystem.b.LANE_SEL_2_0 = 0;
            break;
        case 1:
            rPciePhyTop[portId].commonSystem.b.LANE_SEL_2_0 = 1;
            break;
        default:
            printf("ERROR:  Wrong PCIe Lane number. \n");
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set Phase (x coordinate)

    @param[in]  printf          stand for that the 'printf' function will be input as an input parameter
    @param[in]  portId          Pcie Port Id
    @param[in]  nTargetPhase    Target Phase

    @return     none
**/
//-----------------------------------------------------------------------------
static void SetPhase(PciePrintf_t printf, PciePort_t portId, int32_t nTargetPhase)
{
    if(nTargetPhase > 0x3FF) // illegal 10-bit 2's complement
    {
        printf("illegal Phase!!!\n");
    }
    else
    {
        rPciePhyTop[portId].firmwareTrainControl2.b.ESM_PHASE_LANE_9_0 = nTargetPhase;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set Voltage (y-coordinate)

    @param[in]  portId            Pcie Port Id
    @param[in]  nTargetVoltage    Target Voltage

    @return     none
**/
//-----------------------------------------------------------------------------
static void SetVoltage(PciePort_t portId, int32_t nTargetVoltage)
{
    rPciePhyTop[portId].firmwareDfeControl1.b.ESM_VOLTAGE_LANE_7_0 = nTargetVoltage;
}

//-----------------------------------------------------------------------------
/**
    @brief Start EOM statistics collection

    @param[in]  portId            Pcie Port Id

    @return     none
**/
//-----------------------------------------------------------------------------
static Error_t StartEyeStat(PciePort_t portId)
{
    bool timeout;
    //uint32_t EOMstate;

    // Clear the BER check Start bit
    rPciePhyTop[portId].firmwareDfeControl1.b.EOM_DFE_CALL_LANE = 0;
    // positive edge
    // Start the BER check
    rPciePhyTop[portId].firmwareDfeControl1.b.EOM_DFE_CALL_LANE = 1;

    // Wait for BER check completion
    Mrvl_WaitUntil((rPciePhyTop[portId].firmwareDfeControl1.b.EOM_DFE_CALL_LANE == 0), 1000000000, &timeout);
    if(timeout)
    {
        return cEcTimeOut;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get lane Pcie port

    @param[in]  printf          stand for that the 'printf' function will be input as an input parameter
    @param[in]  lane            lane number

    @return     Pcie Port Id
**/
//-----------------------------------------------------------------------------
static PciePort_t GetLanePciePort(PciePrintf_t printf, uint32_t lane)
{
    PciePort_t portId = cPciePortNum; // Invalid Port ID

    switch(lane)
    {
        case 0:
        case 1:
            portId = cPciePort0;
            break;
        case 2:
        case 3:
            portId = cPciePort1;
            break;
        default:
            printf("ERROR:  Wrong PCIe Lane number. \r\n");
            break;
    }

    return portId;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the number of errors accumulated

    @param[in]  portId            Pcie Port Id
    @param[in]  eyeHalf           eyeHalf=0 for Top, =1 for Bottom

    @return     total Error count
**/
//-----------------------------------------------------------------------------
static uint64_t GetErrorCounter(PciePort_t portId, int32_t eyeHalf)
{
    uint64_t nCount;

    if (eyeHalf == 0)   // top Eye Half
    {
        nCount = 0x100000000ULL * (uint64_t)(rPciePhyTop[portId].firmwareEsmCounterHigh.b.EOM_ERR_P_CNT_LANE_39_32);
        nCount += (uint64_t)(rPciePhyTop[portId].firmwareEsmErrPCounterLowEomErrPCntLane310);
    }
    else   // bottom Eye Half
    {
        nCount = 0x100000000ULL * (uint64_t)(rPciePhyTop[portId].firmwareEsmCounterHigh.b.EOM_ERR_N_CNT_LANE_39_32);
        nCount += (uint64_t)(rPciePhyTop[portId].firmwareEsmErrNCounterLowEomErrNCntLane310);
    }

    return nCount;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the number of samples performed

    @param[in]  portId            Pcie Port Id
    @param[in]  eyeHalf           eyeHalf=0 for Top, =1 for Bottom

    @return     total Valid Sample count
**/
//-----------------------------------------------------------------------------
static uint64_t GetSampleCounter(PciePort_t portId, int32_t eyeHalf)
{
    uint64_t nCount;

    if (eyeHalf == 0)   // top Eye Half
    {
        nCount = 0x100000000 * (uint64_t)(rPciePhyTop[portId].firmwareEsmCounterHigh.b.EOM_POP_P_CNT_LANE_39_32);
        nCount += (uint64_t)(rPciePhyTop[portId].firmwareEsmPopPCounterLowEomPopPCntLane310);
    }
    else   // bottom Eye Half
    {
        nCount = 0x100000000 * (uint64_t)(rPciePhyTop[portId].firmwareEsmCounterHigh.b.EOM_POP_N_CNT_LANE_39_32);
        nCount += (uint64_t)(rPciePhyTop[portId].firmwareEsmPopNCounterLowEomPopNCntLane310);
    }

    return nCount;
}

//-----------------------------------------------------------------------------
/**
    @brief Claculate BER at given location point

    @param[in]  printf          stand for that the 'printf' function will be input as an input parameter
    @param[in]  portId           Pcie Port Id
    @param[in]  nPhase           target phase
    @param[in]  nVoltage         target voltage
    @param[in]  eyeHalf          eyeHalf=0 for Top, =1 for Bottom

    @return     Bit Error Rate
**/
//-----------------------------------------------------------------------------
static uint32_t GetBer(PciePrintf_t printf, PciePort_t portId, int32_t nPhase, int32_t nVoltage, int32_t eyeHalf, uint32_t Quality)
{
    uint64_t errors = 0;
    uint64_t samples = 0;
   
    uint64_t errors_count = 0;
    uint64_t samples_count = 0;
    uint32_t berr;
    uint32_t ii, loop; 
    SetVoltage(portId, nVoltage);
    
    SetPhase(printf, portId, nPhase);
    StartEyeStat(portId);
    //uint32_t test = 0;        
    errors = GetErrorCounter(portId, eyeHalf);
    samples = GetSampleCounter(portId, eyeHalf);

    if((Quality == Good_quality) || (Quality == No_quality))
    {
        berr = (uint32_t)((errors * FLOAT_TO_INTEGER_FACTOR_GOOD) / samples);
    }
    else if(Quality == Better_quality)
    {
        berr = (uint32_t)((errors * FLOAT_TO_INTEGER_FACTOR_BETTER) / samples);
    }
    else if(Quality == Best_quality)
    {
        berr = (uint32_t)((errors * FLOAT_TO_INTEGER_FACTOR_BEST) / samples);
    }
	else
	{
        berr = (uint32_t)((errors * FLOAT_TO_INTEGER_FACTOR_GOOD) / samples);
    }
    // printf("[debug]berr:%d samplesH:%u  samplesL:%u \r\n",berr, HIGH32(samples), LOW32(samples));
    // printf("[debug]errorsH:%u  errorsL:%u\r\n", HIGH32(errors), LOW32(errors));
    return berr;
}

//-----------------------------------------------------------------------------
/**
    @brief Prints a symbol based on the value of BER level

    @param[in]  printf           stand for that the 'printf' function will be input as an input parameter
    @param[in]  berr             The BER value measured

    @return     none
**/
//-----------------------------------------------------------------------------
static void PlotSymbol(PciePrintf_t printf, int32_t berr)
{
    // if (berr == 0)
    // {
    //     printf(".");
    // }
    // else if (berr < BER_THRESHOLD_1)
    // {   // 0.001
    //     printf("*");
    // }
    // else if (berr < BER_THRESHOLD_2)
    // {  // 0.100
    //     printf("+");
    // }
    // else
    // {
    //     printf("#");
    // }
     
    if (berr == 0)
    {
        printf(".");
    }
    else if (berr > 0)
    {   // 0.001
        printf("#");
    }

}

//-----------------------------------------------------------------------------
/**
    @brief Save a symbol based on the value of BER level

    @param[in]  printf           stand for that the 'printf' function will be input as an input parameter
    @param[in]  berr             The BER value measured

    @return     none
**/
//-----------------------------------------------------------------------------
static void PrintableEye(PciePrintf_t printf, int32_t berr, Lane_Descriptor_t* Lane_Descriptor, uint8_t *Printable, int32_t hight, int32_t width)
{

    if(berr == 0)
    {

        *((uint8_t *)Printable + width) =  0x30;
    }
    else if(berr > 0)
    {

        *((uint8_t *)Printable + width) =  0x31;
    }

    
}



static void Save2Buff(uint8_t *Printable, int32_t hight, int32_t width,uint8_t* BuffAddr)
{
    
    MEM_COPY((uint8_t *)(BuffAddr + hight * width ) , Printable, width);
    MEM_CLR(Printable, width);

}
//-----------------------------------------------------------------------------
/**
    @brief Finds the Eye left edge, right edge, top edge

    @param[in]  printf             stand for that the 'printf' function will be input as an input parameter
    @param[in]  pPcieEomLaneData   Pcie Rx Phy Eom Lane buffer pointer
    @param[in]  portId             Pcie Port Id
    @param[in]  pPcieEomParam      Pointer to Pcie Eom parameter

    @return     none
**/
//-----------------------------------------------------------------------------
static void FindEyeEdges(PciePrintf_t printf, PcieRxPhyEomLaneDescriptor_t* pPcieEomLaneData, PciePort_t portId, PcieEom_t* pPcieEomParam, uint32_t laneNum, uint32_t Quality, Lane_Descriptor_t *Lane_Descriptor)
{
    int32_t nVoltage, Left, Right, Top, Bottom;
    int32_t nPhase;
    int32_t errorRate;
    int8_t Scan_Success;    //Measurement Status
    // EOM Population smaller
    //gCurPcieLane->cdsCtrl1.b.EOM_BER_LANE = 0x5;   // Target 10^-5 BER
    if((Quality == Good_quality) || (Quality == No_quality))
    {
        rPciePhyTop[portId].firmwareCdsControl1.b.EOM_BER_LANE_3_0 = 0x6;   // Target 10^-4 BER
    }
    else if(Quality == Better_quality)
    {
        rPciePhyTop[portId].firmwareCdsControl1.b.EOM_BER_LANE_3_0 = 0x7;
    }
    else if(Quality == Best_quality)
    {
        rPciePhyTop[portId].firmwareCdsControl1.b.EOM_BER_LANE_3_0 = 0x8;
    }
    pPcieEomParam->eyeWidth  = 0;
    pPcieEomParam->leftEdge  = 0;
    pPcieEomParam->rightEdge = 0;
    pPcieEomParam->topEdge   = 0;
    pPcieEomParam->eyeCenter = 0;
    pPcieEomParam->phaseSkip = 1;
    pPcieEomParam->voltageSkip = 1;

    Left = 0;
    Right = 0;
    Top = 0;
    Bottom = 0;
    if (pPcieEomLaneData == NULL)
    {
        printf("Scanning Phase\r\n");
    }

    nPhase = 0;
    errorRate = GetBer(printf, portId, nPhase, 0, 0, Quality);
    if (pPcieEomLaneData == NULL)
    {
        printf("nPhase:  0x%x, BER: %07d e-4 \r\n", 0, errorRate);
    }

    if (errorRate == 0)
    {
        // Find Left Edge
        nPhase = pPcieEomParam->phaseSkip;
        pPcieEomParam->leftEdge = nPhase;
        while (nPhase <= 0x1FF)
        {
            //if abort event happen
            if(smEomAbort == TRUE)
            {
                return;
            }
            
            
            errorRate = GetBer(printf, portId, nPhase, 0, 0, Quality);
            if (pPcieEomLaneData == NULL)
            {
                printf("nPhase:  0x%x, BER: %07d e-4 \r\n", nPhase, errorRate);
            }

            pPcieEomParam->leftEdge = nPhase;
            if (errorRate != 0)
            {
                break;
            }
            nPhase += pPcieEomParam->phaseSkip;

        }
        Left = nPhase -1;
        // Find Right Edge
        nPhase = 0x3FF;  // -1 in 10-bit 2's complement
        pPcieEomParam->rightEdge = nPhase;
        while (nPhase >= 0x200)  // -512 in 10-bit 2's complement
        {
            //if abort event happen
            if(smEomAbort == TRUE)
            {
                return;
            }
            
            
            errorRate = GetBer(printf, portId, nPhase, 0, 0, Quality);
            if (pPcieEomLaneData == NULL)
            {
                printf("nPhase:  0x%x, BER: %07d e-4 \r\n", nPhase, errorRate);
            }

            pPcieEomParam->rightEdge = nPhase;
            if (errorRate != 0)
            {
                break;
            }
            nPhase -= pPcieEomParam->phaseSkip;
            
        }
        Right = 0x400 - nPhase -1;
        pPcieEomParam->eyeWidth = pPcieEomParam->leftEdge + (0x400 - pPcieEomParam->rightEdge);
        if ((pPcieEomParam->eyeWidth / 2) < pPcieEomParam->leftEdge)
        {
            pPcieEomParam->eyeCenter = pPcieEomParam->leftEdge - (pPcieEomParam->eyeWidth / 2);
        }
        else
        {
            pPcieEomParam->eyeCenter = 0x400 + (pPcieEomParam->eyeWidth / 2) - pPcieEomParam->leftEdge;
        }

        if (pPcieEomLaneData == NULL)
        {
            printf("Scanning Voltage\r\n");
        }

        // Find Top Edge
        printf("Scanning Top Voltage\r\n");
        nPhase = 0;
        nVoltage = pPcieEomParam->voltageSkip;
        pPcieEomParam->topEdge = nVoltage;
        errorRate = 0;
        while ((nVoltage <= 0x3F) && (errorRate == 0))
        {
            
            //if abort event happen
            if(smEomAbort == TRUE)
            {
                return;
            }
                    
            
            errorRate = GetBer(printf, portId, nPhase, nVoltage, 0, Quality);  // top eye half
            if (pPcieEomLaneData == NULL)
            {
                printf("nPhase:  0x%x, nVoltage: %d, BER: %07d e-4 \r\n", nPhase, nVoltage, errorRate);
            }

            if (nVoltage <= 0x3F)
            {
                pPcieEomParam->topEdge = nVoltage;
                if (errorRate != 0)
                {
                    break;
                }
                nVoltage += pPcieEomParam->voltageSkip;
            }
            else
            {
                pPcieEomParam->topEdge = 0x3F;
            }    
        }
        Top = nVoltage;

        // Find Bottom Edge
        nPhase = 0;
        nVoltage = pPcieEomParam->voltageSkip;
        pPcieEomParam->topEdge = nVoltage;
        errorRate = 0;
        printf("Scanning Bottom Voltage\r\n");
        while ((nVoltage <= 0x3F) && (errorRate == 0))
        {
            
            //if abort event happen
            if(smEomAbort == TRUE)
            {
                return;
            }
                    
            errorRate = GetBer(printf, portId, nPhase, nVoltage, 1, Quality);  // top eye half
            if (pPcieEomLaneData == NULL)
            {
                printf("nPhase:  0x%x, nVoltage: %d, BER: %07d e-4 \r\n", nPhase, nVoltage, errorRate);
            }

            if (nVoltage <= 0x3F)
            {
                pPcieEomParam->topEdge = nVoltage;
                if (errorRate != 0)
                {
                    break;
                }
                nVoltage += pPcieEomParam->voltageSkip;
            }
            else
            {
                pPcieEomParam->topEdge = 0x3F;
            }
        }
        Bottom = nVoltage;


        if (pPcieEomLaneData == NULL)
        {
            printf("\n Estimated Left edge is at:  %d  0x%x\r\n", Left, Left);
            printf(" Estimated Center is at:       %d  0x%x\r\n", pPcieEomParam->eyeCenter, pPcieEomParam->eyeCenter);
            printf(" Estimated Right edge is at:   %d  0x%x\r\n", Right, Right);
            printf(" Estimated Eye width is:       %d  0x%x\r\n", pPcieEomParam->eyeWidth, pPcieEomParam->eyeWidth);
            printf(" Estimated Eye top is:         %d  0x%x\r\n", Top, Top);
            printf(" Estimated Eye Bottom is:      %d  0x%x\r\n", Bottom, Bottom);
        	Scan_Success = TRUE;  // Measurement Successful:
		}
    }
    else   // no Eye Found
    {
        pPcieEomParam->eyeWidth = 0;
        pPcieEomParam->leftEdge = 0;
        pPcieEomParam->rightEdge = 0;
        pPcieEomParam->topEdge = 0;
        pPcieEomParam->eyeCenter = 0;

        nPhase = 1;
        while (nPhase <= 0x1FF)
        {
             errorRate = GetBer(printf, portId, nPhase, 0, 0, Quality);
            if (pPcieEomLaneData == NULL)
            {
                printf("nPhase:  0x%x, BER: %07d e-4 \r\n\n", nPhase, errorRate);
            }

            nPhase += pPcieEomParam->phaseSkip;
        }
        nPhase = 0x3FF;
        while (nPhase >= 0x200)
        {
            errorRate = GetBer(printf, portId, nPhase, 0, 0, Quality);
            if (pPcieEomLaneData == NULL)
            {
                printf("nPhase:  0x%x, BER: %07d e-4 \r\n\n", nPhase, errorRate);
				nPhase -= pPcieEomParam->phaseSkip;
            }
			Scan_Success = FALSE;  // Measurement not Successful:
        }
	}
    if(Lane_Descriptor != NULL)
    {
        uint8_t EyeNum = laneNum;
        uint8_t edgeNum = 2;
        
        MEM_CLR(Lane_Descriptor, sizeof(Lane_Descriptor_t));
        Lane_Descriptor->Status = Scan_Success;
        Lane_Descriptor->Lane = laneNum;
        Lane_Descriptor->Eye = 0x01;
        
        if (Scan_Success ==  TRUE)
        {
            //Lane_Descriptor->Lane = laneNum;
            //Lane_Descriptor->Eye = 0x01;
            Lane_Descriptor->Top = pPcieEomParam->topEdge;
            Lane_Descriptor->Bottom = Top;
            Lane_Descriptor->Left = Bottom;
            Lane_Descriptor->Right = pPcieEomParam->eyeWidth - pPcieEomParam->leftEdge;
            Lane_Descriptor->VSLEN = 0;
        } 
    }

}

//-----------------------------------------------------------------------------
/**
    @brief Plots map of the eye diagram

    @param[in]  printf           stand for that the 'printf' function will be input as an input parameter
    @param[in]  pPcieEomLaneData Pcie Rx Phy Eom Lane buffer pointer
    @param[in]  portId           Pcie Port Id
    @param[in]  pPcieEomParam    Pointer to Pcie Eom parameter

    @return     none
**/
//-----------------------------------------------------------------------------
static void MapEye(PciePrintf_t printf, PcieRxPhyEomLaneDescriptor_t* pPcieEomLaneData, PciePort_t portId, PcieEom_t* pPcieEomParam, uint32_t Quality ,Lane_Descriptor_t* Lane_Descriptor, uint8_t* BuffAddr)
{
    uint32_t leftLeftEdge;
    uint32_t voltageEdge;
    uint32_t nPhase, width;
    uint32_t nVoltage, hight;
    uint32_t nPhaseOffset;
    uint32_t rightEdgeOffset;
    uint32_t berr;
    uint32_t leftEyeFound;
    uint32_t eyeOpenCount;
    uint32_t eyeWidth_array[5] = {0, 0, 0, 0, 0};   // allow 5x eye openings
    uint32_t eyeOpen;
	uint8_t Printable[300] = {0x30};
    uint8_t* pPcieRxPhyEomPayload = NULL;
    uint8_t* PrintBuffAddr = NULL;


   
    if(Lane_Descriptor != NULL)
    {
        PrintBuffAddr = BuffAddr + sizeof(Lane_Descriptor_t);
    }

    if((Quality == Good_quality) || (Quality == No_quality))
    {
        rPciePhyTop[portId].firmwareCdsControl1.b.EOM_BER_LANE_3_0 = 0x6;   // Target 10^-4 BER
    }
    else if(Quality == Better_quality)
    {
        rPciePhyTop[portId].firmwareCdsControl1.b.EOM_BER_LANE_3_0 = 0x7;
    }
    else if(Quality == Best_quality)
    {
        rPciePhyTop[portId].firmwareCdsControl1.b.EOM_BER_LANE_3_0 = 0x8;
    }

    pPcieEomParam->eyeWidth = 0;
    pPcieEomParam->eyeHeight = 0;

    // add more x-axis points for plotting
    if ((pPcieEomParam->leftEdge + pPcieEomParam->phaseMapStep) > 0x1FF)
    {
        leftLeftEdge = 0x1FF;
    }
    else
    {
        leftLeftEdge = pPcieEomParam->leftEdge + pPcieEomParam->phaseMapStep;
    }
    rightEdgeOffset = leftLeftEdge + (0x400 - pPcieEomParam->rightEdge) + 2 * pPcieEomParam->phaseMapStep;
    
    // add more y-axis points for plotting
    if ((pPcieEomParam->topEdge + pPcieEomParam->voltageMapStep) > 0x3F)
    {
        voltageEdge = 0x3F;
    }
    else
    {
        voltageEdge = pPcieEomParam->topEdge + pPcieEomParam->voltageMapStep;
    }

    if (pPcieEomLaneData != NULL)
    {
        pPcieEomLaneData->pcieEomDescHeader.NCLOS = (rightEdgeOffset / pPcieEomParam->phaseMapStep) + 1;
        pPcieEomLaneData->pcieEomDescHeader.NROWS = ((voltageEdge / pPcieEomParam->voltageMapStep) * 2) + 1;
        pPcieRxPhyEomPayload = (uint8_t*)pPcieEomLaneData->printableEye;
    }

    if (pPcieEomParam->noPlotLoop == 0)
    {
        if (pPcieEomLaneData == NULL)
        {
            //print("Map the eye digram at given edges")
            printf("Map the eye digram between left phase= %d, 0x%x   to right phase=  %d, -%d, 0x%x \r\n", leftLeftEdge, leftLeftEdge, pPcieEomParam->rightEdge, (0x400 - pPcieEomParam->rightEdge), pPcieEomParam->rightEdge);
        }
    }

    // Upper Half of Eye
    nVoltage = voltageEdge;
    leftEyeFound = 0;
    eyeOpenCount = 0;
    hight = 0;

    while (nVoltage >= 0)
    {
        if (pPcieEomParam->noPlotLoop == 0)
        {
            if (pPcieEomLaneData == NULL)
            {
                printf("%02d ", nVoltage);
            }
			width = 0;
        }
        nPhase = leftLeftEdge;
        nPhaseOffset = 0;

        while (nPhaseOffset <= rightEdgeOffset)
        {
            if ((pPcieEomParam->noPlotLoop == 0) || (nPhase == pPcieEomParam->eyeCenter) || (nVoltage == 0))
            {
                berr = GetBer(printf, portId, nPhase, nVoltage, 0, Quality);  // top eye half
            }
            else
            {
                berr = 1;
            }

            if (pPcieEomParam->noPlotLoop == 0)
            {
                if (pPcieEomLaneData != NULL)
                {
                    *(pPcieRxPhyEomPayload++) = berr ? '1' : '0';
                }
                else
               	{
                    PlotSymbol(printf, berr);
					if(Lane_Descriptor != NULL)
					{
						PrintableEye(printf, berr, Lane_Descriptor, (uint8_t *)Printable, hight, width);
					}
               	}
            }

            if ((nPhase == pPcieEomParam->eyeCenter) && (berr == 0))
            {
                pPcieEomParam->eyeHeight += pPcieEomParam->voltageMapStep;
                if (pPcieEomLaneData != NULL)
                {
                    if (nVoltage > 0)
                    {
                        pPcieEomLaneData->pcieEomDescHeader.Top++; //not include 0.
                    }
                }
            }

            if (nVoltage == 0)
            {
                if (berr == 0)
                {
                    if (pPcieEomLaneData != NULL)
                    {
                        if (nPhase <= 0x1FF)
                        {
                            pPcieEomLaneData->pcieEomDescHeader.Left++;
                        }
                        else if (nPhase <= 0x3FF)
                        {
                            pPcieEomLaneData->pcieEomDescHeader.Right++;
                        }
                    }
                }

                if ((berr == 0) && (leftEyeFound == 0))
                {
                    leftEyeFound = 1;
                    eyeOpenCount += 1;
                    eyeWidth_array[eyeOpenCount-1] = 0;
                }
                else if ((berr != 0) && (leftEyeFound != 0))
                {
                    leftEyeFound = 0;
                }

                if ((berr == 0) && (leftEyeFound != 0))
                {
                    eyeWidth_array[eyeOpenCount-1] += 1;
                }
            }

            if (nPhase == 0)
            {
                nPhase = 0x3FF;
            }
            else
            {
                nPhase -= 1;
            }
            ++width;
            nPhaseOffset += 1;


            //if abort event happen
            if(smEomAbort == TRUE)
            {
                return;
            }

        }

        if (pPcieEomParam->noPlotLoop == 0)
        {
            if (pPcieEomLaneData == NULL)
            {
                printf("\r\n");
            }
        }

        if (nVoltage == 0)
        {
            break;
        }
        else if (nVoltage > pPcieEomParam->voltageMapStep)
        {
            nVoltage -= pPcieEomParam->voltageMapStep;
        }
        else
        {
            nVoltage = 0;
        }

        if(Lane_Descriptor != NULL)
        {
            Save2Buff((uint8_t *)Printable, hight, width, PrintBuffAddr );
        }
        ++hight ;
    }
 
    // Lower Half of Eye
    nVoltage = pPcieEomParam->voltageMapStep;
    while (nVoltage <= voltageEdge)
    {
        if (pPcieEomParam->noPlotLoop == 0)
        {
            if (pPcieEomLaneData == NULL)
            {
                printf("%02d ",nVoltage);
            }
			width = 0;
        }

        nPhase = leftLeftEdge;
        nPhaseOffset = 0;
        while (nPhaseOffset <= rightEdgeOffset)
        {
            if ((pPcieEomParam->noPlotLoop == 0) || (nPhase == pPcieEomParam->eyeCenter))
            {
                berr = GetBer(printf, portId, nPhase, nVoltage, 1, Quality);  // bottom eye half
            }
            else
            {
                berr = 1;
            }
            if(Lane_Descriptor != NULL)
            {

            }
            if (pPcieEomParam->noPlotLoop == 0)
            {
                if (pPcieEomLaneData != NULL)
                {
                    *(pPcieRxPhyEomPayload++) = berr ? '1' : '0';
                }
                else
                {
                    PlotSymbol(printf, berr);
					if(Lane_Descriptor != NULL)
                	{
                    	PrintableEye(printf, berr, Lane_Descriptor, (uint8_t *)Printable, hight, width);
                	}
                }
            }

            if ((nPhase == pPcieEomParam->eyeCenter) && (berr == 0))
            {
                pPcieEomParam->eyeHeight = pPcieEomParam->eyeHeight + pPcieEomParam->voltageMapStep;
                if (pPcieEomLaneData != NULL)
                {
                    pPcieEomLaneData->pcieEomDescHeader.Bottom++;
                }
            }

            if (nPhase == 0)
            {
                nPhase = 0x3FF;   // -1 in 2's complement
            }
            else
            {
                nPhase -= 1;

            }
            nPhaseOffset += 1;
            ++width;


            //if abort event happen
            if(smEomAbort == TRUE)
            {
                return;
            }

        }

        nVoltage += pPcieEomParam->voltageMapStep;

        if(Lane_Descriptor != NULL)
		{
			Save2Buff((uint8_t *)Printable, hight, width, PrintBuffAddr );
		}
		++hight ;
		
		
		if (pPcieEomParam->noPlotLoop == 0)
        {
            if (pPcieEomLaneData == NULL)
            {
                printf("\r\n");
            }
        }
    }
    

	if(Lane_Descriptor != NULL)
	{
        Lane_Descriptor->Status = 0x01;
        Lane_Descriptor->NROWS = hight;
        Lane_Descriptor->NCOLS = width;

        MEM_COPY((uint8_t*)BuffAddr, (uint8_t*)Lane_Descriptor, sizeof(Lane_Descriptor_t));
        
    }


    // if more than one eye-opening get the maximum one
    pPcieEomParam->eyeWidth = eyeWidth_array[eyeOpenCount-1];
    if (eyeOpenCount > 1)
    {
        for (eyeOpen=1; eyeOpen <= eyeOpenCount; eyeOpen++)
        {
            if (eyeWidth_array[eyeOpen-1] > pPcieEomParam->eyeWidth)
            {
                pPcieEomParam->eyeWidth = eyeWidth_array[eyeOpen-1];
            }
        }
    }

    if (pPcieEomLaneData != NULL)
    {
        pPcieEomLaneData->pcieEomDescHeader.Eye = eyeOpenCount;
        pPcieEomLaneData->pcieEomDescHeader.MS = 1;
    }
    else
    {
        printf("\r\n Measured eye height at phase=0x%x is:  %d   0x%x\r\n", pPcieEomParam->eyeCenter, pPcieEomParam->eyeHeight, pPcieEomParam->eyeHeight);
        printf(" Measured eye width at voltage=0x0 is:   %d   0x%x\r\n", pPcieEomParam->eyeWidth, pPcieEomParam->eyeWidth);
    }
}




//----------------------------------------------------------------------------- 
//  Eom Code End
//-----------------------------------------------------------------------------

