/***********************************************************************************
*
*
* The serial flash module APIs header file.
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalSflash.h"
#include "MstTool.h"

//NAND Configure
#define NAND_MAX_CHANNEL            16
#define NAND_MAX_CE                 4
#define NAND_MAX_LUN                4
// #if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
#define NAND_MAX_DIE               256
#define NAND_MAX_BLOCK             1662
#define NAND_MAX_PLANE             2
// #else
// #define NAND_MAX_DIE                    (128)
// #define NAND_MAX_BLOCK                  (916)
// #define NAND_MAX_PLANE          (4)
// #endif

#define NAND_MAX_ERROR_BLOCK_PER_PLANE   40
#define NAND_SCREEN_TLC_ERRORLOGNUM     ((NAND_MAX_CHANNEL * NAND_MAX_CE * NAND_MAX_LUN * NAND_MAX_PLANE * NAND_MAX_ERROR_BLOCK_PER_PLANE) * (NAND_MAX_BLOCK - SI_SLC_RU_PER_PU) / NAND_MAX_BLOCK)
#define NAND_SCREEN_SLC_ERRORLOGNUM     ((NAND_MAX_CHANNEL * NAND_MAX_CE * NAND_MAX_LUN * NAND_MAX_PLANE * NAND_MAX_ERROR_BLOCK_PER_PLANE) * SI_SLC_RU_PER_PU / NAND_MAX_BLOCK)
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
void ScreeningProp_OnetimeInit(void);
Error_t SP_erase(void);
Error_t LF_erase(void);
int SP_Write(uint8_t *pBuffer);
int LF_Read(uint8_t* pBuffer,uint32_t TlcErrorNum);
void ScreeningProp_AgingInit(void);
void Log_Write(void);

typedef enum AgScrCmp_t
{
    // Global       0x00..0x01
    cAgScreening_NoError                   = 0x00,
    cAgScreening_TimeOut                   = 0x01,
    // Screening Type  
    cAgScreening_PLP                       = 0x02,
    cAgScreening_SRAM                      = 0x04,
    cAgScreening_DRAM                      = 0x06,
    cAgScreening_SNF                       = 0x08,
    cAgScreening_NANDTLC                   = 0x0A,
    cAgScreening_NANDSLC                   = 0x0C,
    cAgScreening_LifeEndTest               = 0x0E,
    cAgScreening_InvalidSCP                = 0x0F,
    // PLP Error    0x20...
    cAgScreening_PlpFailCircuit            = 0x20,
    cAgScreening_PlpFailCompleteCorrectly  = 0x21,
    cAgScreening_PlpFailLeakTest           = 0x22,
    cAgScreening_PlpFailTimeOut            = 0x23,
    cAgScreening_PlpCapOverRange           = 0x24,
    // SRAM Error   0x30...
    cAgScreening_SramDataCompareErr        = 0x30,
    // DRAM Error   0x4x...
    cAgScreening_DramInitialErr            = 0x40,
    cAgScreening_DramDiagnoseFail          = 0x41,
    cAgScreening_DramSelfRefreshFail       = 0x42,
    cAgScreening_DramDataCompareErr        = 0x43,
    // Sflash Error  0x5x...
    cAgScreening_SflashWrFail              = 0x50,
    cAgScreening_SflashRdFail              = 0x51,
    cAgScreening_SflashErFail              = 0x52,
    cAgScreening_SflashCmpFail             = 0x53,
    // Nand Error    0x6x
    cAgScreening_NandPBBOverThreshold      = 0x60,
    
} AgScrCmp_t;

enum
{
    PLP_Test = 0,
    SRAM_Test,
    DRAM_Test,
    SNF_Test,
    NAND_TLC_Test,
    NAND_SLC_Test
};

enum
{
    Byte0to3 = 0,
    Byte4to7,
    Byte8to11,
};

typedef struct
{
    uint32_t Signature;                         ///< (bytes[03:00])
    uint32_t Format_Version;                    ///< (bytes[07:04])
    uint8_t reserved8[8];                       ///< (bytes[15:8])
    uint8_t Name[32];                           ///< The name of Execution parameter set, Expect that Execution parameter set file name is to be set(bytes[47:16])
    uint32_t Wait_time;                         ///< Wait time before test start(bytes[51:48])
    uint32_t reserved52;                        ///< (bytes[55:52])
    uint32_t PLP_Setting;                       ///< PLP Diagnosis setting(bytes[59:56])
    uint32_t SRAM_cyc_num;                      ///< SRAM Screening cyc number(bytes[63:60])
    uint32_t SRAM_timeout;                      ///< SRAM Screening time out setting(bytes[67:64])
    uint32_t DRAM_cyc_num;                      ///< DRAM Screening cyc number(bytes[71:68])
    uint32_t DRAM_timeout;                      ///< DRAM Screening time out setting(bytes[75:72])
    uint32_t SPI_cyc_num;                       ///< SPI Flash Screening cyc number(bytes[79:76])
    uint32_t SPI_timeout;                       ///< SPI Flash Screening time out setting(bytes[83:80])
    uint32_t TLC_cyc_num;                       ///< NAND (TLC) Screening cyc number(bytes[87:84])
    uint32_t TLC_timeout;                       ///< NAND (TLC) Screening time out setting(bytes[91:88])
    uint32_t SLC_cyc_num;                       ///< NAND (SLC) Screening cyc number to be tested(bytes[95:92])
    uint32_t SLC_timeout;                       ///< NAND (SLC) Screening time out setting(bytes[99:96])
    uint32_t  NAND_Life_End_Test_Count;          ///< NAND Life End Test Count(bytes[104:100])
    uint32_t LED_blinking_pattern_PLP;          ///< LED blinking pattern shows normal finish no matter Fatal error is detected during PLP Diagnosis(bytes[114:111])
    uint32_t LED_blinking_pattern_SRAM;         ///< LED blinking pattern shows normal finish no matter Fatal error is detected during SRAM Screening(bytes[118:115])
    uint32_t LED_blinking_pattern_DRAM;         ///< LED blinking pattern shows normal finish no matter Fatal error is detected during DRAM Screening(bytes[122:119])
    uint32_t LED_blinking_pattern_SPI;          ///< LED blinking pattern shows normal finish no matter Fatal error is detected during SPI FLASH Screening(bytes[126:123])
    uint32_t LED_blinking_pattern_NAND;         ///< LED blinking pattern shows normal finish no matter Fatal error is detected during NAND Screening(bytes[130:127])
    uint32_t PLP_CHAR_MEAS;                     ///< PLP Characteristics Measurement(bytes[134:131])
    uint32_t PLP_CHAR_PARM;                     ///< PLP Characteristics Parameters(bytes[138:135])
    uint32_t THR_PBB_count;                     ///< Threshold of Product Bad Block (PBB) count per plane per screening (bytes[142:139])
    uint32_t Simultaneous_OP_CHIP_NUM;          ///< Simultaneous operation chip number (bytes[146:143])
    uint32_t Switch_BB_Read_Error;              ///< Switch Bad Block registration at the Read Error (bytes[150:147])
    uint32_t Init_RAND_TLC;                     ///< Initial randomize seed for NAND (TLC) Screening (bytes[154:151])
    uint32_t Init_RAND_SLC;                     ///< Initial randomize seed for NAND (SLC) Screening (bytes[158:155])
    uint32_t NAND_Screening_Error_log_cut;      ///< NAND Screening Error log cut (bytes[162:159])
    uint32_t En_ReadRetry_OP;                   ///< Enable ReadRetry Operation during NAND Screening(bytes[166:163])
    uint32_t Switch_BB_Retry_Read_Pass;         ///< Switch Bad Block registration at the Retry Read Pass(bytes[170:167])
    uint32_t Max_Block;                         ///< Maximum Block to do NAND test(bytes[174:171])
    uint16_t Cap_leak_test_No_of_loops;         ///< Cap leak test - No of loops(bytes[176:175])
    uint16_t Cap_leak_test_Period;              ///< Cap leak test - Period(bytes[178:177])
    uint32_t Cap_leak_test_CURR_THR;            ///< Cap leak test - Current threshold(bytes[182:179])
    uint32_t Cap_leak_test_RES_THR;             ///< Cap leak test - Resistance threshold(bytes[186:183])
    uint32_t reserved187;                       ///< (bytes[190:187])
    uint32_t DataSet_Zebra_DRAM;                ///< Data Set at Zebra pattern DRAM Screening (bytes[194:191])
    uint32_t DataSet_March_DRAM;                ///< Data Set at March pattern DRAM Screening (bytes[198:195])
    uint32_t Exe_BurstAccess;                   ///< Execute BurstAccess at DRAM Screening (bytes[202:199])
    uint32_t Exe_SelfRefresh;                   ///< Execute SelfRefresh at DRAM Screening (bytes[206:203])
    uint32_t TWMTest_Execution_Flag;            ///< Timing Window Margin Test Execution Flag(bytes[210:207])
    uint32_t TWMTest_SPI_MIN;                   ///< Timing Window Margin Test SPI (Min)(bytes[214:211])
    uint32_t TWMTest_SPI_MAX;                   ///< Timing Window Margin Test SPI (Max)(bytes[218:215])
    uint32_t TWMTest_DRAM_MIN;                  ///< Timing Window Margin Test DRAM (Min)(bytes[222:219])
    uint32_t TWMTest_DRAM_MAX;                  ///< Timing Window Margin Test DRAM (Max)(bytes[226:223])
    uint32_t TWMTest_NAND_MIN;                  ///< Timing Window Margin Test NAND (Min)(bytes[230:227])
    uint32_t TWMTest_NAND_MAX;                  ///< Timing Window Margin Test NAND (Max)(bytes[234:231])
    uint32_t Vol_Margin;                        ///< Voltage Margin Test Execution Flag(bytes[238:235])
    uint32_t VWM_SPI_MIN;                       ///< Voltage Window Margin Test SPI (Min)(bytes[242:239])
    uint32_t VWM_SPI_MAX;                       ///< Voltage Window Margin Test SPI (Max)(bytes[246:243])
    uint32_t VWM_DRAM_MIN;                      ///< Voltage Window Margin Test DRAM (Min)(bytes[250:247])
    uint32_t VWM_DRAM_MAX;                      ///< Voltage Window Margin Test DRAM (Max)(bytes[254:251])
    uint32_t VWM_SOC_MIN;                       ///< Voltage Window Margin Test SoC (Min)(bytes[258:255])
    uint32_t VWM_SOC_MAX;                       ///< Voltage Window Margin Test SoC (Max)(bytes[262:259])
    uint32_t VWM_NAND_MIN;                      ///< Voltage Window Margin Test NAND (Min)(bytes[266:263])
    uint32_t VWM_NAND_MAX;                      ///< Voltage Window Margin Test NAND (Max)(bytes[270:267])
    uint32_t reserved271;                       ///< Reserved for Execute Screening parameter (0 Padding)(bytes[274:271)
    uint8_t reserved275[276];                   ///< BurstAccess test data1 at DRAM Screening(bytes[550:275])
    uint8_t BurstAccess_test_data1[512];        ///< BurstAccess test data1 at DRAM Screening(bytes[1062:551])
    uint8_t BurstAccess_test_data2[512];        ///< BurstAccess test data2 at DRAM Screening(bytes[1574:1063])
    uint8_t BurstAccess_test_data3[512];        ///< BurstAccess test data3 at DRAM Screening(bytes[2086:1575])
    uint8_t BurstAccess_test_data4[512];        ///< BurstAccess test data4 at DRAM Screening(bytes[2598:2087])
    uint8_t BurstAccess_test_data5[512];        ///< BurstAccess test data5 at DRAM Screening(bytes[3110:2599])
    uint8_t BurstAccess_test_data6[512];        ///< BurstAccess test data6 at DRAM Screening(bytes[3622:3111])
    uint8_t BurstAccess_test_data7[512];        ///< BurstAccess test data7 at DRAM Screening(bytes[4134:3623])
    uint8_t BurstAccess_test_data8[512];        ///< BurstAccess test data8 at DRAM Screening(bytes[4646:4135])
    uint8_t reserved4647[3552];                 ///< BurstAccess test data1 at DRAM Screening(bytes[8198:4647])
} ScreeningParameter_t;
COMPILE_ASSERT((sizeof(ScreeningParameter_t) == 8192), "ScreeningParameter_t shall be equal 8192 bytes size");
extern ScreeningParameter_t*       gScreeningParameter;

typedef struct
{
    uint32_t Firmware_ID[4];
    uint32_t Firmware_Revision_Ex[2];
    uint32_t Firmware_Revision_In;
    uint32_t Screening_Module_Revision;
} Screening_FW_Revision_Information_t;
COMPILE_ASSERT((sizeof(Screening_FW_Revision_Information_t) == 32), "ScreeningParameter_t shall be less than 16384 bytes size");

typedef struct
{
    uint32_t PCB_SN[8];
    uint32_t Manufacturing_Line_Information[4];
    uint32_t Manufacturing_Time[4];
    uint32_t Controller_Model_Number[10];
    uint32_t Serial_Number[5];
    uint32_t WWN[2];
    uint32_t OEM_ID[2];
    uint16_t Device_Nominal_Form_Factor;
    uint8_t Board_Variation;
    uint8_t ASIC_revision;
} HW_Specific_Information_t;
COMPILE_ASSERT((sizeof(HW_Specific_Information_t) == 144), "ScreeningParameter_t shall be less than 16384 bytes size");

typedef struct
{
    uint16_t SSD_Nominal_Capacity;
    uint16_t DRAM_Capacity;
    uint32_t Max_Native_Capacity[2];
} Capacity_Information_t;

typedef struct ATTR_PACKED
{
    uint8_t  Number_of_Channel;
    uint8_t  Number_of_Ce;
    uint8_t  Number_of_Lun;
    uint8_t  Number_of_Chip_Per_Ce;
    uint8_t  Number_of_Plane;
    uint16_t Number_of_Block;
    uint16_t Number_of_Page;
    uint16_t Page_Size;
    uint8_t  Reserved[13];
} NAND_Property_Information_t;

typedef struct
{
    uint16_t reserved;
    uint8_t NAND_ID_Data1;
    uint8_t NAND_ID_Data2;
    uint8_t NAND_ID_Data3;
    uint8_t NAND_ID_Data4;
    uint8_t NAND_ID_Data5;
    uint8_t NAND_ID_Data6;
} NAND_ID_t;

typedef struct
{
    uint32_t Leak_Current;
    uint32_t Leak_Resistance;
    uint32_t Raw_Data[20];
} Cap_Leak_Test_Result_t;

typedef struct
{
    uint32_t Screening_Execution_Parameter_Set_Name[8];
    uint32_t Wait_time_before_Screening_start;
    uint32_t reserved[3];
} Screening_Execution_Parameter_Information_Whole_t;

typedef struct
{
    uint32_t Number_of_SRAM_Screening_repeat_time;
    uint32_t SRAM_Screening_timeout;
    uint32_t Number_of_DRAM_Screening_repeat_time;
    uint32_t DRAM_Screening_timeout;
    uint32_t SPI_Flash_Screening_cyc_number;
    uint32_t SPI_Flash_Screening_time_out_setting;
    uint32_t Number_of_TLC_NAND_Screening_repeat_time;
    uint32_t TLC_NAND_Screening_timeout;
    uint32_t Number_of_SLC_NAND_Screening_repeat_time;
    uint32_t SLC_NAND_Screening_timeout;
    uint32_t reserved;
} Screening_Execution_Parameter_Information_Cyclic_t;

typedef struct
{
    uint32_t Normal_LED_blinking_regardless_of_fatal_error_during_PLP_diagnosis;
    uint32_t Normal_LED_blinking_regardless_of_fatal_error_during_SRAM_screening;
    uint32_t Normal_LED_blinking_regardless_of_fatal_error_during_DRAM_screening;
    uint32_t LED_blinking_pattern_shows_normal_finish_no_matter_Fatal_error_is_detected_during_SPI_Flash_Screening;
    uint32_t Normal_LED_blinking_regardless_of_fatal_error_during_NAND_screening;
} Screening_Execution_Parameter_Information_LED_t;

typedef struct
{
    uint32_t Threshold_value_of_Increased_Bad_Blocks_per_NAND_Plane;
    uint32_t Maximum_Chip_Number_simultaneously_driven;
    uint32_t Set_Read_Error_as_NonFatal;
    uint32_t Initial_randomize_seed_value_for_TLC_NAND_screening;
    uint32_t Initial_randomize_seed_value_for_SLC_NAND_screening;
    uint32_t NAND_Screening_error_log_cut;
    uint32_t NAND_Screening_Read_Retry;
    uint32_t DRAM_Screening_Zebra_pattern_data_set;
    uint32_t DRAM_Screening_March_pattern_data_set;
    uint32_t DRAM_Screening_Burst_data_set;
    uint32_t DRAM_Screening_SelfRefresh_data_set;
    uint32_t reserved8916[5];
} Screening_Execution_Parameter_Information_Individual_t;

typedef struct
{
    uint32_t SRAM_Screening_Error_Log_Offset;
    uint32_t SRAM_Screening_Error_Log_Size;
    uint32_t DRAM_Screening_Error_Log_Offset;
    uint32_t DRAM_Screening_Error_Log_Size;
    uint32_t SPI_Screening_Error_Log_Offset;
    uint32_t SPI_Screening_Error_Log_Size;
    uint32_t NAND_Screening_Error_Log_Offset;
    uint32_t NAND_Screening_Error_Log_Size;
    uint32_t Life_End_Test_TLC_Error_Num;
    uint32_t Life_End_Test_SLC_Error_Num;
    uint32_t Life_End_Test_Error_Log_Offset;
    uint32_t Life_End_Test_Error_Log_Size;
} Screening_Execution_Log_Table_Information_t;

typedef struct
{
    uint32_t Erase_Status_Fail_Count;
    uint32_t Write_Status_Fail_Count;
    uint32_t Read_Error_Count;
    uint32_t Retry_Read_Error_Count;
    uint32_t Total_Increased_PBB_Count;
    uint32_t Num_total_Bad_Blocks;
} NAND_Screening_Result_Summary_for_the_current_screening_parameters_t;

typedef struct
{
    uint16_t Static_capacitance;
    uint16_t Voltage;
    uint16_t Charging_time;
} PLP_Diagnosis_Result_Summary_t;
COMPILE_ASSERT((sizeof(PLP_Diagnosis_Result_Summary_t) == 6), "ScreeningParameter_t shall be less than 16384 bytes size");

typedef struct
{
    uint32_t TWMTest_Execution_Flag;
    uint32_t TWMTest_SPI_MIN;
    uint32_t TWMTest_SPI_MAX;
    uint32_t TWMTest_DRAM_MIN;
    uint32_t TWMTest_DRAM_MAX;
    uint32_t TWMTest_NAND_MIN;
    uint32_t TWMTest_NAND_MAX;
} Timing_Window_Margin_Parameter_Information_t;

typedef struct
{
    uint32_t Vol_Margin_Execution_Flag;
    uint32_t VWM_SPI_MIN;
    uint32_t VWM_SPI_MAX;
    uint32_t VWM_DRAM_MIN;
    uint32_t VWM_DRAM_MAX;
    uint32_t VWM_SOC_MIN;
    uint32_t VWM_SOC_MAX;
    uint32_t VWM_NAND_MIN;
    uint32_t VWM_NAND_MAX;
} Voltage_Window_Margin_Parameter_Information_t;
COMPILE_ASSERT((sizeof(Voltage_Window_Margin_Parameter_Information_t) == 36), "ScreeningParameter_t shall be less than 16384 bytes size");

typedef struct
{
    uint8_t BurstAccess_test_data1[512];
    uint8_t BurstAccess_test_data2[512];
    uint8_t BurstAccess_test_data3[512];
    uint8_t BurstAccess_test_data4[512];
    uint8_t BurstAccess_test_data5[512];
    uint8_t BurstAccess_test_data6[512];
    uint8_t BurstAccess_test_data7[512];
    uint8_t BurstAccess_test_data8[512];
} Screening_Execution_Parameter_Information_DRAM_t;

typedef struct
{
    uint8_t Source_file_name_in_which_the_problem_occurred[44];
    uint32_t Line_number_in_the_source_file_at_which_the_problem_occurred;
    uint32_t Link_pointer_that_indicate_the_position_at_which_the_problem_occurred;
    uint32_t Screening_elapsed_time_at_which_the_problem_occurred;
    uint8_t Temperature_when_the_problem_occurred;
    uint8_t reserved[3];
    uint32_t Debug_Option_setting;
} Debug_Data_t;
COMPILE_ASSERT((sizeof(Debug_Data_t) == 64), "ScreeningParameter_t shall be less than 16384 bytes size");

typedef struct
{
    uint8_t Sram_No;
    uint8_t Pattern_No;
    uint8_t Temp_Inf;
    uint8_t Reserved;
    uint32_t Loop_Count;
    uint32_t Error_Time;
    uint32_t Error_Address;
    uint32_t Read_Data[4];
} SRAM_Error_Log_t;
COMPILE_ASSERT((sizeof(SRAM_Error_Log_t) == 32), "SRAM_Error_Log_t shall be  32 bytes size");

typedef struct
{
    uint32_t Access_Pattern_No;
    uint32_t Data1;
    uint32_t Data2;
    uint8_t Temp_Inf;
    uint8_t Reserved13[3];
    uint32_t Loop_Count;
    uint32_t Error_Time;
    uint32_t Error_Address;
    uint32_t Read_Data;
    uint32_t Expected_Data;
    uint8_t Reserved36[28];
    uint32_t Read_Data_Burst[512];
    uint32_t Expected_Data_Burst[512];
} DRAM_Error_Log_t;
COMPILE_ASSERT((sizeof(DRAM_Error_Log_t) == 4160), "DRAM_Error_Log_t shall be  32 bytes size");
typedef struct 
{
    uint32_t SPI_Error_Description  :16;
    uint32_t Temp_Info              :8;
    uint32_t Rsvd0                  :8;
    uint32_t Loop_Count;
    uint32_t Error_Time;
    uint32_t Rsvd1;
    uint32_t Error_Address;
    uint32_t Read_Data              :16;
    uint32_t Expected_Data          :16;
}SNF_Error_Log_t;
COMPILE_ASSERT((sizeof(SNF_Error_Log_t) == 24), "SNF_Error_Log_t shall be  32 bytes size");
typedef struct ATTR_PACKED
{
    uint16_t  SPI_Error_Description;
    uint16_t  Temp_Inf              :8;
    uint16_t  Rsvd0                 :8;
    uint32_t  Loop_Count;
    uint16_t  Emergency_Power_Off   :8;
    uint16_t  Rsvd1                 :8; 
    uint32_t  Test_Time;
    uint8_t   Rsvd[10];  
}SNF_END_Log_t;
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t plane        :2;
        uint32_t block        :12;
        uint32_t lun          :2;
        uint32_t ce           :2;
        uint32_t channel      :4;
        uint32_t reserved     :10;
    } b;
}AgErrorLogPaa_t;
typedef struct
{
    uint16_t         NAND_error_description;
    uint8_t          Temp_Inf;
    uint8_t          Reserved;
    uint32_t         Loop_Count;
    uint32_t         Error_Time;
    uint32_t         Randomize_key;
    AgErrorLogPaa_t  NAND_BLK_Address;
    uint16_t         NAND_Page_Address;
    uint16_t         Corrected_Bit_Count;
} NAND_Error_Log_t;

typedef struct ATTR_PACKED
{
    uint16_t  NAND_mode_description;
    uint8_t   Temp_Inf;
    uint8_t   Reserved1;
    uint32_t  Loop_Count;
    uint8_t   Emergency_power_off;
    uint8_t   Reserved2; 
    uint32_t  Test_Time;
    uint8_t   Reserved3[10];  
}NAND_MODE_END_Log_t;
COMPILE_ASSERT((sizeof(NAND_MODE_END_Log_t) == 24), "NAND_MODE_END_Log_t shall be 24 bytes size");

typedef struct
{
    union
    {
        uint32_t time;     
        uint32_t cycle;  
        struct
        {
            uint32_t type           : 8; 
            uint32_t temp           : 8;
            uint32_t UexpPowerOff   : 8; 
            uint32_t error          : 8;
        }b;
    };
}AgingSreenDoneLog_t;
COMPILE_ASSERT((sizeof(AgingSreenDoneLog_t) == 4), "AgingSreenDoneLog_t shall be 4 Bytes size");

typedef struct
{
    AgingSreenDoneLog_t Screening_Completion_Log[7][3]; //0:PLP 1:SRAM 2:DRAM 3:SNF 4:NANDTLC 5:NANDSLC
} Screening_Completion_HIST_t;
COMPILE_ASSERT((sizeof(Screening_Completion_HIST_t) == 84), "ScreeningParameter_t shall be less than 16384 bytes size");

typedef struct ATTR_PACKED
{
    uint32_t Signature;                                         ///< (bytes[03:00])
    uint32_t Log_Format_Version;                                ///< (bytes[07:04])
    uint32_t CURR_Screening_Exe_STAT;                           ///< Current Screening Execution Status(bytes[11:8])
    uint32_t reserved1;
    Screening_Completion_HIST_t Screening_Completion_HIST;      ///< Screening Completion History(bytes[99:16])
    uint32_t reserved2;
    Screening_FW_Revision_Information_t Screening_FW_Revision_Information;
    HW_Specific_Information_t HW_Specific_Information;
    Capacity_Information_t Capacity_Information;
    NAND_Property_Information_t NAND_Property_Information;
    NAND_ID_t NANDID;
    Cap_Leak_Test_Result_t Cap_Leak_Test_Result;
    uint8_t reserved3[76];
    uint8_t NAND_Chip_ID[8192];
    Screening_Execution_Parameter_Information_Whole_t Screening_Execution_Parameter_Information;
    Screening_Execution_Parameter_Information_Cyclic_t Screening_Execution_Parameter_Information_Cyclic;
    Screening_Execution_Parameter_Information_LED_t Screening_Execution_Parameter_Information_LED;
    Screening_Execution_Parameter_Information_Individual_t Screening_Execution_Parameter_Information_Individual;
    Screening_Execution_Log_Table_Information_t Screening_Execution_Log_Table_Information;
    NAND_Screening_Result_Summary_for_the_current_screening_parameters_t NAND_Screening_Result_Summary_for_the_current_screening_parameters;
    uint16_t IBB_Number_Pre_Increased_PBB_Num[1024];
    uint16_t PBB_Number_current_screening[1024];
    uint16_t Total_Bad_Block_Number_Summation[1024];
    PLP_Diagnosis_Result_Summary_t PLP_Diagnosis_Result_Summary;
    Timing_Window_Margin_Parameter_Information_t Timing_Window_Margin_Parameter_Information;
    Voltage_Window_Margin_Parameter_Information_t Voltage_Window_Margin_Parameter_Information;
    uint8_t reserved4[118];
    Screening_Execution_Parameter_Information_DRAM_t Screening_Execution_Parameter_Information_DRAM;
    Debug_Data_t Debug_Data;
    uint8_t reserved5[808];
    uint32_t SLC_Error_Num;
    uint32_t TLC_Error_Num;
    SRAM_Error_Log_t SRAM_Error_Log;
    DRAM_Error_Log_t DRAM_Error_Log;
    SNF_Error_Log_t SNF_Error_Log;
    SNF_END_Log_t SNF_End_Log;
    NAND_MODE_END_Log_t NAND_SLC_End_Log;
    NAND_Error_Log_t NAND_SLC_Error_Log[NAND_SCREEN_SLC_ERRORLOGNUM];
    NAND_MODE_END_Log_t NAND_TLC_End_Log;
    NAND_Error_Log_t NAND_TLC_Error_Log[NAND_SCREEN_TLC_ERRORLOGNUM];
} Log_Format_t;
COMPILE_ASSERT((sizeof(Log_Format_t) == 516020), "ScreeningParameter_t shall be less than 16384 bytes size");

extern ScreeningParameter_t*       gScreeningParameter;
extern Log_Format_t*               gLog_Format;

#ifdef __cplusplus
}
#endif
