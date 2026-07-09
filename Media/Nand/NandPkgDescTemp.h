// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file NandPkgDescTemp.h
*
* <Header files of Descriptor templates>
*
***********************************************************************************/

#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
/// @brief NAND JOB descriptor definitions

/*
DC[ 17 : 18]             //0:No Chain Or End of Chain /1:Channel Chain /2:Target Chain /3:LUN Chain
PRI[16]                  //0:Low Priority/1:High Priority
TSD[13]                  //0:Enable successful track completion status /1:Disable successful track completion status
DQL[12]                  //0:Disable fetching the desc from same FCT desc Queue /1:Enable fetching the desc from same FCT desc Queue
*/
#define NAND_RESET_BASE_DW2                                0x00000000
#define NAND_READ_ID_BASE_DW2                              0x00000000
#define NAND_GET_FEATURE_BASE_DW2                          0x00000000
#define NAND_SET_FEATURE_BASE_DW2                          0x00000000
#define NAND_SP_READ_BASE_DW2                              0x00000000
#define NAND_MP_READ_BASE_DW2                              0x00000000
#define NAND_SP_WRITE_BASE_DW2                             0x00000000
#define NAND_MP_WRITE_BASE_DW2                             0x00000000
#define NAND_ERASE_BASE_DW2                                0x00000000
#define NAND_READ_BUFFER_BASE_DW2                          0x40000000
/*
DTYPE = 0h (Read), 1h (Program), 8h (Zero Read):
  START SSD PTR[31:16]    //This field is only valid when the SSD Jump field of this descriptor is set
  JU [10]                 //0:Disable SSD Jump / 1:Enable  SSD Jump
  HCA[9]                  //0:Disable, 1:Enable
  MMC[7]                  //0:Disable Media Metadata Compare / 1:Enable Media Metadata Compare
  MMH[5:4]                //0:Extract Using Linked List / 1:Extract Using queue / 2:Drop
  HLC[3]                  //0:Disable Host LBA Compare / 1:Enable Host LBA Compare
DTYPE = 5h (Admin Program):
  NAND ADMIN DATA[63:32]
*/
#define NAND_SP_READ_BASE_DW5                              0x00000000
#define NAND_MP_READ_BASE_DW5                              0x00000000
#define NAND_SP_WRITE_BASE_DW5                             0x00000000
#define NAND_MP_WRITE_BASE_DW5                             0x00000000
#define NAND_ERASE_BASE_DW5                                0x00000000

/*
JSE[10]                 //0:Disable Job Execution Status / 1:Enable Job Execution Status
LAD[9]                  //0:Do not deactivate LUN Level Abort / 1:Deactivate LUN Level Abort
LI[8]                   //0:Disallow lun interleave /1:Allow lun interleave
ITG[7]                  //0:1 plane / 1:2 plane / 2:4 plane / 3: 8 plane corver by interleave ID field
IT ID[3 : 0]            //the target NAND planes Interleave ID of this descriptor
*/
#define NAND_ADMIN_BASE_DW7                                0x00000000
#define NAND_SP_READ_BASE_DW7                              0x00000000
#define NAND_MP_READ_BASE_DW7                              0x00000000
#define NAND_SP_WRITE_BASE_DW7                             0x00000000
#define NAND_MP_WRITE_BASE_DW7                             0x00000000
#define NAND_ERASE_BASE_DW7                                0x00000000

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define NAND_ADMIN_BASE_DESC_SIZE                                       11

///@brief Desc Configuration information for DW0
#define NAND_DES_CH_ID_LSB                                         28                     /// CHANNEL_ID
#define NAND_DES_DEV_ID_LSB                                        24                     /// DEVICE ID
#define NAND_DES_VOL_ID_LSB                                        20                     /// VOLUME ID
#define NAND_DES_LUN_ID_LSB                                        16                     /// LUN ID
///@brief Desc Configuration information for DW1
#define NAND_DES_HOST_CMD_INDEX_LSB                                16                     /// Host CMD Index
#define NAND_DES_ISOLATION_SET_ID_LSB                              8                      /// Isolation Set ID
///@brief Desc Configuration information for DW2
#define NAND_DES_EC_LSB                                            31                     /// Error Correction Configuration Enable
#define NAND_DES_ASE_LSB                                           30                     /// AU Decoding Status Enable
#define NAND_DES_ENT_LSB                                           29                     /// ECU Transfer Done Notification
#define NAND_DES_IDU                                               28                     /// Descriptor Command ID Usage
#define NAND_DES_NAGD_LSB                                          24                     /// Number of Additional Generic Data
#define NAND_DES_RIM_LSB                                           22                     /// RAID ID Incremental Mode
#define NAND_DES_SAE_LSB                                           21                     /// Selective Abort Enable
#define NAND_DES_RAM_LSB                                           20                     /// Row Address Mode
#define NAND_DES_CAM_LSB                                           19                     /// Col Address Mode
#define NAND_DES_DC_LSB                                            17                     /// Descriptor Chain
#define NAND_DES_PRI_LSB                                           16                     /// Descriptor Priority
#define NAND_DES_FD_LSB                                            15                     /// First Descriptor
#define NAND_DES_LD_LSB                                            14                     /// Last Descriptor
#define NAND_DES_TSD_LSB                                           13                     /// Successful Track Completion Status Disable
#define NAND_DES_DAL_LSB                                           12                     /// Descriptor Arbitration Lock
///@brief Desc Configuration information for DW3
#define NAND_DES_RAID_CMD_LSB                                      28                     /// RAID Command
#define NAND_DES_ST_RAID_ID_LSB                                    16                     /// Start RAID ID
#define NAND_DES_XFER_SIZE_LSB                                     8                      /// Transfer Data Size
#define NAND_DES_NPLV_LSB                                          6                      /// Number of Plane
///@brief Desc Configuration information for DW4
#define NAND_DES_PLSS_LSB                                          24                     /// Page Level Scrambler Seed
#define NAND_DES_PESS_LSB                                          16                     /// Program-Erase Cycle Scrambler Seed
#define NAND_DES_ST_AUSS_IDX_LSB                                   12                     /// Start AU Scrambler Seed Index
///@brief Desc Configuration information for DW5
#define NAND_DES_START_SSD_PT_LSB                                  16                     /// Start SSD Pointer
#define NAND_DES_SEG_SEL_LSB                                       12                     /// Segment Select
#define NAND_DES_JU_LSB                                            10                     /// SSD Jump
#define NAND_DES_HWL_LSB                                           8                      /// Hardware Linked List Enable
#define NAND_DES_MMC_LSB                                           7                      /// Media Metadata Compare Enable
#define NAND_DES_MMH_LSB                                           4                      /// Media Metadata Handling Mode
#define NAND_DES_HLC_LSB                                           3                      /// Host LBA Compare Enable
///@brief Desc Configuration information for DW6
///@brief Desc Configuration information for DW7
#define NAND_DES_PW_ADJ_LSB                                        28                     /// Phase Wait Time Adjustment Value
#define NAND_DES_PC_PTR_LSB                                        24                     /// Power Credit Pointer
#define NAND_DES_PCC_LSB                                           22                     /// Power Credit Control
#define NAND_DES_AU_FMT_LSB                                        16                     /// AU Format
#define NAND_DES_ETS_LSB                                           12                     /// Exceptional Operation Lookup Table Select
#define NAND_DES_JSE_LSB                                           10                     /// Job Execution Status Enable
#define NAND_DES_LAD_LSB                                           9                      /// LUN Abort Deactivation
#define NAND_DES_LI_LSB                                            8                      /// LUN Interleave
#define NAND_DES_ITG_LSB                                           6                      /// Interleave ID Granularity
///@brief Desc Configuration information for DW8
#define NAND_DES_EE_ENABLE_LSB                                     24                     /// Phase Wait Time Adjustment Value
#define NAND_DES_EE_IMMUNE_LSB                                     16                     /// Power Credit Pointer
///@brief Desc Configuration information for DW9
#define NAND_DES_COL_ADDR_LSB                                      16                     /// Column addr info

///@brief Desc BIT
#define NAND_DES_DW2_ASE                                           B_30                   /// AU Decoding Notification Enable

//@brief Desc AGD0
#define NAND_DES_AGD0_Add                                          8
#define NAND_DES_AGD0_Data0                                        16
#define NAND_DES_AGD0_Data1                                        24
#define NAND_DES_AGD1_Data3                                        8

/*
CH[31:28]               //Channel ID
DEV[27:24]              //Device ID
VOL[23:20]              //Volume ID
LUN[19:16]              //LUN ID
TRACK ID[10:0]          //Track ID
*/
#define NAND_DESC_DW0(ch,dev,vol,lun,trackId)                     ( ((ch) << NAND_DES_CH_ID_LSB)\
                                                                  | ((dev) << NAND_DES_DEV_ID_LSB)\
                                                                  | ((vol) << NAND_DES_VOL_ID_LSB)\
                                                                  | ((lun) << NAND_DES_LUN_ID_LSB)\
                                                                  | (trackId))

/*
HCMD INDEX[25:16]       //Host Command Index
Isolation Set ID[13:8]  //The Isolation Set ID points to an Isolation Set
DTYPE[0]                //0:Read Type/1:Write Type/2:Erase  Type/4:Admin Read Type/5:Admin Write Type/7:Queue Fill Type/8:Zero Read Type/12:Erase Examine Read Type
*/
#define NAND_DESC_DW1(hcmdIndex,isoSetId,descType)                ( ((hcmdIndex) << NAND_DES_HOST_CMD_INDEX_LSB)\
                                                                  | ((isoSetId) << NAND_DES_ISOLATION_SET_ID_LSB)\
                                                                  | (descType))

/*
EC [31]                  //0:Disable EC Config/1:Enable EC Config
NAGD[25:24]              //0:0 DWord (No Additional Generic data)
                         //1:1 Dword (4 Additional Generic data)
                         //2:2 Dwrods (8 Additional Generic data)
                         //3:3 Dwrods (12 Additional Generic data)
RIM[23:22]               //0:Continue Increment
                         //1:1-Plane Increment
                         //2:2-Plane Increment
                         //3:4-Plane Increment
RAM[20]                  //0:Increment Row Address Mode/1:Random Row Address Mode
CAM[19]                  //0:Single Column Address Mode/1:Random Column Address Mode
DC[ 17 : 18]             //0:No Chain Or End of Chain /1:Channel Chain /2:Target Chain /3:LUN Chain
PRI[16]                  //0:Low Priority/1:High Priority
FD[15]                   //0:Not the frist DESC in a track /1:the frist DESC in a track
LD[14]                   //0:Not the last DESC in a track /1:the last DESC in a track
TSD[13]                  //0:Enable successful track completion status /1:Disable successful track completion status
DQL[12]                  //0:Disable fetching the desc from same FCT desc Queue /1:Enable fetching the desc from same FCT desc Queue
*/
#define NAND_DESC_DW2(ec, nagd, rim, sae, ram, cam, dc, pri, fd, ld, baseDw2)      ((ec << NAND_DES_EC_LSB)\
                                                                    | (nagd << NAND_DES_NAGD_LSB)\
                                                                    | (rim << NAND_DES_RIM_LSB)\
                                                                    | (sae << NAND_DES_SAE_LSB)\
                                                                    | (ram << NAND_DES_RAM_LSB)\
                                                                    | (cam << NAND_DES_CAM_LSB)\
                                                                    | (dc << NAND_DES_DC_LSB)\
                                                                    | (pri << NAND_DES_PRI_LSB)\
                                                                    | (fd << NAND_DES_FD_LSB)\
                                                                    | (ld << NAND_DES_LD_LSB)\
                                                                    | baseDw2)

#define NAND_DESC_DEEPRETRY_DW2(ec, IDU, nagd, rim, sae, ram, cam, dc, pri, fd, ld, baseDw2)  ((ec << NAND_DES_EC_LSB)\
                                                                                             | (IDU << NAND_DES_IDU)\
                                                                                             | (nagd << NAND_DES_NAGD_LSB)\
                                                                                             | (rim << NAND_DES_RIM_LSB)\
                                                                                             | (sae << NAND_DES_SAE_LSB)\
                                                                                             | (ram << NAND_DES_RAM_LSB)\
                                                                                             | (cam << NAND_DES_CAM_LSB)\
                                                                                             | (dc << NAND_DES_DC_LSB)\
                                                                                             | (pri << NAND_DES_PRI_LSB)\
                                                                                             | (fd << NAND_DES_FD_LSB)\
                                                                                             | (ld << NAND_DES_LD_LSB)\
                                                                                             | baseDw2)

/*
RAID CMD[31:28]          //This field specifies the operations related to the RAID operation
START RAID ID[26:16]     //This field specifies the start RAID ID that is used to generate the RAID ID(s) for the RAID operation
XFER SIZE[15:8]          //DTYPE=0/1/8, it's the Number of AU; DTYPE=4/5,it's the NAND Admin data size
NPLV[7:6]                //This field specifies the number of NAND Page Level that is involved in the data transfer requested by this descriptor
                         //0=1 page level, 1=2 page level, 2=3 page level, 3=4 page level
NumPlane[3:0]            //his field specifies the total number of NAND Plane that is involved in the data transfer requested by this descriptor
                         //0=1 plane, 1=2 planes,...,7=8 planes, else=reserved
*/
#define NAND_DESC_DW3(raidCmd,stRaidId,xferSize,nplv,numPl)       ((raidCmd << NAND_DES_RAID_CMD_LSB)\
                                                                  | (stRaidId << NAND_DES_ST_RAID_ID_LSB)\
                                                                  | (xferSize << NAND_DES_XFER_SIZE_LSB)\
                                                                  | (nplv << NAND_DES_NPLV_LSB)\
                                                                  | numPl)

/*
PLSS[31:24]             //Page Level Scrambler Seed
PESS[23:16]             //Program-Erase Cycle Scrambler Seed
ST AUSS IDX[15:12]      //Start AU Scrambler Seed Index
*/
#define NAND_DESC_DW4(plss,pess,stAussIdx)                        ((plss << NAND_DES_PLSS_LSB)\
                                                                  | (pess << NAND_DES_PESS_LSB)\
                                                                  | (stAussIdx << NAND_DES_ST_AUSS_IDX_LSB))

/*
DTYPE = 0h (Read), 1h (Program), 8h (Zero Read):
  SEG SEL[15:12]          //Segment Select
  HWL[8]                  //0:Disable Hardware Linked List / 1:Enable Hardware Linked List
DTYPE = 5h (Admin Program):
  NAND ADMIN DATA[63:32]
*/
#define NAND_DESC_DW5(hwllEn,segSel,MMH,baseDw5,ju,ssdIdx)        ((hwllEn << NAND_DES_HWL_LSB)\
                                                                  | (segSel << NAND_DES_SEG_SEL_LSB)\
                                                                  | (MMH << NAND_DES_MMH_LSB)\
                                                                  | (baseDw5)\
                                                                  | (ju << NAND_DES_JU_LSB)\
                                                                  | (ssdIdx << NAND_DES_START_SSD_PT_LSB))

#define NAND_DESC_ADMIN_DW5(adminData63To32)                      (adminData63To32)
/*
DTYPE = 0h (Read), 1h (Program), 8h (Zero Read):
  ST AU ID[7:0]           //This field specifies the AU ID of the first AU of this descriptor
DTYPE = 5h (Admin Program):
  NAND ADMIN DATA[31:0]
*/
#define NAND_DESC_DW6(startAuId)                                  (startAuId)
#define NAND_DESC_ADMIN_DW6(adminData31To0)                       adminData31To0

/*
PwAdj[31 : 28]          //Phase Wait Time Adjustment Magnitude
PcPtr[27 : 24]          //Power Credit Pointer
Pcc  [23 : 22]          //Power Credit Control   0:No Action / 1:Consume / 2:Return / 3:Consume and Return
AuFmt[20 : 16]          //AU Format
Ets  [14 : 12]          //Exceptional Operation Lookup Table Select
*/
#define NAND_DESC_DW7(pwAdj,pcPtr,pcc,auFmt,ets,li,itg,baseDw7)   ((pwAdj  << NAND_DES_PW_ADJ_LSB)\
                                                                  | (pcPtr << NAND_DES_PC_PTR_LSB)\
                                                                  | (pcc   << NAND_DES_PCC_LSB)\
                                                                  | (auFmt << NAND_DES_AU_FMT_LSB)\
                                                                  | (ets   << NAND_DES_ETS_LSB)\
                                                                  | (li    << NAND_DES_LI_LSB)\
                                                                  | (itg   << NAND_DES_ITG_LSB)\
                                                                  | baseDw7)

/*
EE Enable[31:24]        //Exceptional Event Enable
                        //0:Cache Read
                        //1:Suspend
                        //2:Interleave Plane Read
                        //3:Erase Background read
                        //4:Data In suspend
                        //other:reserved
EE Immune[23:16]        //Exceptional Event Immune
                        //0:Cache Read
                        //1:Suspend
                        //2:Interleave Plane Read
                        //3:Erase Background read
                        //4:Data In suspend
                        //other:reserved
MSPTR[12:0]             //Micro Sequence Pointer
*/
#define NAND_DESC_DW8(eeEn,eeImmune,msPtr)                        ((eeEn << NAND_DES_EE_ENABLE_LSB)\
                                                                  | (eeImmune << NAND_DES_EE_IMMUNE_LSB)\
                                                                  | msPtr)

/*
CAI[31:16]              //Column Address Information,The definition of this field depends on the Column Address Mode (CAM) field of this descriptor
                        //CAM=0, Column Address
                        //CAM=1, Column Address Pointer
GDS[15:0]               //Generic Data Select, this entire field contains 8 Generic Data Selects (sub-fields)
*/
#define NAND_DESC_DW9(colAddrInfo,gds)                            ((colAddrInfo << NAND_DES_COL_ADDR_LSB) | gds)

/*
AGD
*/
#define NAND_DESC_AGD0(data1,data0,featureAdd,lun)                ((data1 << NAND_DES_AGD0_Data1) | (data0 << NAND_DES_AGD0_Data0) |(featureAdd << NAND_DES_AGD0_Add)|lun)
#define NAND_DESC_AGD1(data3,data2)                               ((data3 << NAND_DES_AGD1_Data3) | data2)
#define NAND_DESC_AGD2(data3,data2,data1,data0)                   ((data3 << 24) | (data2 << 16) | (data1 << 8)| data0)

#define DSM_DES_ADDIT_DW_SIZE                                     (5)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

typedef struct
{
    DsmDescEntryBase_t         descBase;                                ///< DW[0-9]
    uint32_t                   dioAdditField[DSM_DES_ADDIT_DW_SIZE];    ///< DW[10-13] Row Address Field for each plane when RAM = 1
                                                                        ///< DW[10-19] Could expend for Row Address/Additional Generic Data
} FctDescriptor_t;
COMPILE_ASSERT((15*4) == sizeof(FctDescriptor_t), "sizeof(FctDescriptor_t) shall be (15 * 4) bytes!");

/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
