// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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
* @file Mathematics.c
*
* <Mathematics code>
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#if _CLUSTER_ == 2
    MODULE_SECTION_IDS
#endif
#include <stdlib.h>
#include "SysTypes.h"
#include "Mathematics.h"
#include "HalTimer.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "Debug.h"
#include "BuildPkg.h"
/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

// Poly: 0x142F290A
DRAM_CODE uint32_t crc32table[256] =
{
    0x00000000L, 0xF26B8303L, 0xE13B70F7L, 0x1350F3F4L,
    0xC79A971FL, 0x35F1141CL, 0x26A1E7E8L, 0xD4CA64EBL,
    0x8AD958CFL, 0x78B2DBCCL, 0x6BE22838L, 0x9989AB3BL,
    0x4D43CFD0L, 0xBF284CD3L, 0xAC78BF27L, 0x5E133C24L,
    0x105EC76FL, 0xE235446CL, 0xF165B798L, 0x030E349BL,
    0xD7C45070L, 0x25AFD373L, 0x36FF2087L, 0xC494A384L,
    0x9A879FA0L, 0x68EC1CA3L, 0x7BBCEF57L, 0x89D76C54L,
    0x5D1D08BFL, 0xAF768BBCL, 0xBC267848L, 0x4E4DFB4BL,
    0x20BD8EDEL, 0xD2D60DDDL, 0xC186FE29L, 0x33ED7D2AL,
    0xE72719C1L, 0x154C9AC2L, 0x061C6936L, 0xF477EA35L,
    0xAA64D611L, 0x580F5512L, 0x4B5FA6E6L, 0xB93425E5L,
    0x6DFE410EL, 0x9F95C20DL, 0x8CC531F9L, 0x7EAEB2FAL,
    0x30E349B1L, 0xC288CAB2L, 0xD1D83946L, 0x23B3BA45L,
    0xF779DEAEL, 0x05125DADL, 0x1642AE59L, 0xE4292D5AL,
    0xBA3A117EL, 0x4851927DL, 0x5B016189L, 0xA96AE28AL,
    0x7DA08661L, 0x8FCB0562L, 0x9C9BF696L, 0x6EF07595L,
    0x417B1DBCL, 0xB3109EBFL, 0xA0406D4BL, 0x522BEE48L,
    0x86E18AA3L, 0x748A09A0L, 0x67DAFA54L, 0x95B17957L,
    0xCBA24573L, 0x39C9C670L, 0x2A993584L, 0xD8F2B687L,
    0x0C38D26CL, 0xFE53516FL, 0xED03A29BL, 0x1F682198L,
    0x5125DAD3L, 0xA34E59D0L, 0xB01EAA24L, 0x42752927L,
    0x96BF4DCCL, 0x64D4CECFL, 0x77843D3BL, 0x85EFBE38L,
    0xDBFC821CL, 0x2997011FL, 0x3AC7F2EBL, 0xC8AC71E8L,
    0x1C661503L, 0xEE0D9600L, 0xFD5D65F4L, 0x0F36E6F7L,
    0x61C69362L, 0x93AD1061L, 0x80FDE395L, 0x72966096L,
    0xA65C047DL, 0x5437877EL, 0x4767748AL, 0xB50CF789L,
    0xEB1FCBADL, 0x197448AEL, 0x0A24BB5AL, 0xF84F3859L,
    0x2C855CB2L, 0xDEEEDFB1L, 0xCDBE2C45L, 0x3FD5AF46L,
    0x7198540DL, 0x83F3D70EL, 0x90A324FAL, 0x62C8A7F9L,
    0xB602C312L, 0x44694011L, 0x5739B3E5L, 0xA55230E6L,
    0xFB410CC2L, 0x092A8FC1L, 0x1A7A7C35L, 0xE811FF36L,
    0x3CDB9BDDL, 0xCEB018DEL, 0xDDE0EB2AL, 0x2F8B6829L,
    0x82F63B78L, 0x709DB87BL, 0x63CD4B8FL, 0x91A6C88CL,
    0x456CAC67L, 0xB7072F64L, 0xA457DC90L, 0x563C5F93L,
    0x082F63B7L, 0xFA44E0B4L, 0xE9141340L, 0x1B7F9043L,
    0xCFB5F4A8L, 0x3DDE77ABL, 0x2E8E845FL, 0xDCE5075CL,
    0x92A8FC17L, 0x60C37F14L, 0x73938CE0L, 0x81F80FE3L,
    0x55326B08L, 0xA759E80BL, 0xB4091BFFL, 0x466298FCL,
    0x1871A4D8L, 0xEA1A27DBL, 0xF94AD42FL, 0x0B21572CL,
    0xDFEB33C7L, 0x2D80B0C4L, 0x3ED04330L, 0xCCBBC033L,
    0xA24BB5A6L, 0x502036A5L, 0x4370C551L, 0xB11B4652L,
    0x65D122B9L, 0x97BAA1BAL, 0x84EA524EL, 0x7681D14DL,
    0x2892ED69L, 0xDAF96E6AL, 0xC9A99D9EL, 0x3BC21E9DL,
    0xEF087A76L, 0x1D63F975L, 0x0E330A81L, 0xFC588982L,
    0xB21572C9L, 0x407EF1CAL, 0x532E023EL, 0xA145813DL,
    0x758FE5D6L, 0x87E466D5L, 0x94B49521L, 0x66DF1622L,
    0x38CC2A06L, 0xCAA7A905L, 0xD9F75AF1L, 0x2B9CD9F2L,
    0xFF56BD19L, 0x0D3D3E1AL, 0x1E6DCDEEL, 0xEC064EEDL,
    0xC38D26C4L, 0x31E6A5C7L, 0x22B65633L, 0xD0DDD530L,
    0x0417B1DBL, 0xF67C32D8L, 0xE52CC12CL, 0x1747422FL,
    0x49547E0BL, 0xBB3FFD08L, 0xA86F0EFCL, 0x5A048DFFL,
    0x8ECEE914L, 0x7CA56A17L, 0x6FF599E3L, 0x9D9E1AE0L,
    0xD3D3E1ABL, 0x21B862A8L, 0x32E8915CL, 0xC083125FL,
    0x144976B4L, 0xE622F5B7L, 0xF5720643L, 0x07198540L,
    0x590AB964L, 0xAB613A67L, 0xB831C993L, 0x4A5A4A90L,
    0x9E902E7BL, 0x6CFBAD78L, 0x7FAB5E8CL, 0x8DC0DD8FL,
    0xE330A81AL, 0x115B2B19L, 0x020BD8EDL, 0xF0605BEEL,
    0x24AA3F05L, 0xD6C1BC06L, 0xC5914FF2L, 0x37FACCF1L,
    0x69E9F0D5L, 0x9B8273D6L, 0x88D28022L, 0x7AB90321L,
    0xAE7367CAL, 0x5C18E4C9L, 0x4F48173DL, 0xBD23943EL,
    0xF36E6F75L, 0x0105EC76L, 0x12551F82L, 0xE03E9C81L,
    0x34F4F86AL, 0xC69F7B69L, 0xD5CF889DL, 0x27A40B9EL,
    0x79B737BAL, 0x8BDCB4B9L, 0x988C474DL, 0x6AE7C44EL,
    0xBE2DA0A5L, 0x4C4623A6L, 0x5F16D052L, 0xAD7D5351L
};


// CRC16-XMODEM poly=0x1021, init=0x0, XorVal=0x0, no input reflected, no result reflected
uint16_t crc16table[256] =
{
    0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50A5, 0x60C6, 0x70E7,
    0x8108, 0x9129, 0xA14A, 0xB16B, 0xC18C, 0xD1AD, 0xE1CE, 0xF1EF,
    0x1231, 0x0210, 0x3273, 0x2252, 0x52B5, 0x4294, 0x72F7, 0x62D6,
    0x9339, 0x8318, 0xB37B, 0xA35A, 0xD3BD, 0xC39C, 0xF3FF, 0xE3DE,
    0x2462, 0x3443, 0x0420, 0x1401, 0x64E6, 0x74C7, 0x44A4, 0x5485,
    0xA56A, 0xB54B, 0x8528, 0x9509, 0xE5EE, 0xF5CF, 0xC5AC, 0xD58D,
    0x3653, 0x2672, 0x1611, 0x0630, 0x76D7, 0x66F6, 0x5695, 0x46B4,
    0xB75B, 0xA77A, 0x9719, 0x8738, 0xF7DF, 0xE7FE, 0xD79D, 0xC7BC,
    0x48C4, 0x58E5, 0x6886, 0x78A7, 0x0840, 0x1861, 0x2802, 0x3823,
    0xC9CC, 0xD9ED, 0xE98E, 0xF9AF, 0x8948, 0x9969, 0xA90A, 0xB92B,
    0x5AF5, 0x4AD4, 0x7AB7, 0x6A96, 0x1A71, 0x0A50, 0x3A33, 0x2A12,
    0xDBFD, 0xCBDC, 0xFBBF, 0xEB9E, 0x9B79, 0x8B58, 0xBB3B, 0xAB1A,
    0x6CA6, 0x7C87, 0x4CE4, 0x5CC5, 0x2C22, 0x3C03, 0x0C60, 0x1C41,
    0xEDAE, 0xFD8F, 0xCDEC, 0xDDCD, 0xAD2A, 0xBD0B, 0x8D68, 0x9D49,
    0x7E97, 0x6EB6, 0x5ED5, 0x4EF4, 0x3E13, 0x2E32, 0x1E51, 0x0E70,
    0xFF9F, 0xEFBE, 0xDFDD, 0xCFFC, 0xBF1B, 0xAF3A, 0x9F59, 0x8F78,
    0x9188, 0x81A9, 0xB1CA, 0xA1EB, 0xD10C, 0xC12D, 0xF14E, 0xE16F,
    0x1080, 0x00A1, 0x30C2, 0x20E3, 0x5004, 0x4025, 0x7046, 0x6067,
    0x83B9, 0x9398, 0xA3FB, 0xB3DA, 0xC33D, 0xD31C, 0xE37F, 0xF35E,
    0x02B1, 0x1290, 0x22F3, 0x32D2, 0x4235, 0x5214, 0x6277, 0x7256,
    0xB5EA, 0xA5CB, 0x95A8, 0x8589, 0xF56E, 0xE54F, 0xD52C, 0xC50D,
    0x34E2, 0x24C3, 0x14A0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405,
    0xA7DB, 0xB7FA, 0x8799, 0x97B8, 0xE75F, 0xF77E, 0xC71D, 0xD73C,
    0x26D3, 0x36F2, 0x0691, 0x16B0, 0x6657, 0x7676, 0x4615, 0x5634,
    0xD94C, 0xC96D, 0xF90E, 0xE92F, 0x99C8, 0x89E9, 0xB98A, 0xA9AB,
    0x5844, 0x4865, 0x7806, 0x6827, 0x18C0, 0x08E1, 0x3882, 0x28A3,
    0xCB7D, 0xDB5C, 0xEB3F, 0xFB1E, 0x8BF9, 0x9BD8, 0xABBB, 0xBB9A,
    0x4A75, 0x5A54, 0x6A37, 0x7A16, 0x0AF1, 0x1AD0, 0x2AB3, 0x3A92,
    0xFD2E, 0xED0F, 0xDD6C, 0xCD4D, 0xBDAA, 0xAD8B, 0x9DE8, 0x8DC9,
    0x7C26, 0x6C07, 0x5C64, 0x4C45, 0x3CA2, 0x2C83, 0x1CE0, 0x0CC1,
    0xEF1F, 0xFF3E, 0xCF5D, 0xDF7C, 0xAF9B, 0xBFBA, 0x8FD9, 0x9FF8,
    0x6E17, 0x7E36, 0x4E55, 0x5E74, 0x2E93, 0x3EB2, 0x0ED1, 0x1EF0
};
/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/
static uint8_t mCrc8(uint8_t inCrc, uint8_t inData);
static uint8_t* GetCrcTable(void);

/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/
/// The variable is zerofilled at startup, which is equivalent to "nullptr"
uint8_t* pCrcLookup;

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Function Proto-type Without Header Include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/

uint8_t CalculateCrc(const uint8_t * pData, uint32_t dataBufferLength)
{
    uint32_t i;
    uint8_t  crc = 0;
    uint8_t  add = 1; // To prevent all zero data to return a checksum of zero

    for (i = 0; i < dataBufferLength; i++)
    {
        if (*pData != 0)
        {
           add = 0;
        }

        crc = mCrc8(crc, *pData++);
    }
    return crc + add;
}

uint8_t ContinueCalculateCrc(uint8_t crc, const uint8_t * pData, uint32_t dataBufferLength)
{
    uint32_t i;
    uint8_t  add = 1; // To prevent all zero data to return a checksum of zero

    for (i = 0; i < dataBufferLength; i++)
    {
        if (*pData != 0)
        {
           add = 0;
        }

        crc = mCrc8(crc, *pData++);
    }
    return crc + add;
}

uint8_t mCrc8(uint8_t inCrc, uint8_t inData)
{
    uint8_t   i;
    uint8_t   data;

    data = inCrc ^ inData;

    for (i = 0; i < 8; i++)
    {
        if ((data & 0x80) != 0)
        {
            data = ((data << 1)& 0xFF);
            data ^= 0x07;
        }
        else
        {
            data = ((data << 1)& 0xFF);
        }
    }

    return data;
}

uint32_t CalculateHighestCommonDenominator(uint32_t value1, uint32_t value2)
{
    while (value1 != value2)
    {
        if (value1 > value2)
        {
            value1 -= value2;
        }
        else
        {
            value2 -= value1;
        }
    }
    return value1;
}

uint32_t CalculateLeastCommonMultiple(uint32_t value1, uint32_t value2)
{
    return (value1 * value2) / CalculateHighestCommonDenominator(value1, value2);
}

uint8_t CopyAndCalculateCrc(uint8_t* pDestination, uint8_t* pSource, uint32_t length)
{
    uint8_t  crc = 0;
    uint8_t  add = 1; // to prevent all zero data to return a checksum of zero
    const uint32_t unitSize = ((length % sizeof(uint32_t)) == 0) ? sizeof(uint32_t) : 1;
    uint8_t* pCrcTable = GetCrcTable();
    ASSERT(pCrcTable != NULL);

    if (unitSize == sizeof(uint32_t))
    {
        uint32_t* pSourceU32      = REINTERPRET_CAST(uint32_t*, pSource);
        uint32_t* pDestinationU32 = REINTERPRET_CAST(uint32_t*, pDestination);
        uint32_t i;

        for (i = 0; i < (length / sizeof(uint32_t)); i++)
        {
            uint32_t copy = pSourceU32[i];
            uint8_t* pDestU8 = (uint8_t*)&copy;

            pDestinationU32[i] = copy;
            if (copy != 0)
            {
               add = 0;
            }

            crc = pCrcTable[crc ^ pDestU8[0]];
            crc = pCrcTable[crc ^ pDestU8[1]];
            crc = pCrcTable[crc ^ pDestU8[2]];
            crc = pCrcTable[crc ^ pDestU8[3]];
        }
    }
    else
    {
        uint32_t i;

        for (i = 0; i < length; i++)
        {
            uint8_t copy = pSource[i];
            pDestination[i] = copy;
            if (copy != 0)
            {
               add = 0;
            }
            crc = pCrcTable[crc ^ copy];
        }
    }

    return crc + add;
}

uint8_t CopyAndCalculateChecksum(uint8_t* pDestination, uint8_t* pSource, uint32_t length)
{
    const uint32_t unitSize = ((length % sizeof(uint32_t)) == 0) ? sizeof(uint32_t) : 1;

    uint8_t checkSum = 0;

    if (unitSize == sizeof(uint32_t))
    {
        uint32_t* pSourceU32      = REINTERPRET_CAST(uint32_t*, pSource);
        uint32_t* pDestinationU32 = REINTERPRET_CAST(uint32_t*, pDestination);
        uint32_t  i;

        for (i = 0; i < (length / sizeof(uint32_t)); i++)
        {
            uint32_t copy = pSourceU32[i];
            uint8_t* pDestU8;

            pDestinationU32[i] = copy;
            pDestU8   = (uint8_t*)&copy;
            checkSum += pDestU8[0] + pDestU8[1] + pDestU8[2] + pDestU8[3];
        }
    }
    else
    {
        uint32_t i;

        for (i = 0; i < length; i++)
        {
            pDestination[i] = pSource[i];
            checkSum       += pDestination[i];
        }
    }

    return checkSum;
}


uint32_t CalcSum32(const uint32_t* pData, uint32_t len)
{
    uint32_t  chksum = 0;
    while (len)
    {
        chksum += *pData;
        len--;
        pData++;
    }
    chksum = (~chksum + 1);
    return chksum;
}

//-----------------------------------------------------------------------------
/**
    @brief Make a CRC32 value for check

    @param[in]  *pData     The pointer of data buffer
    @param[in]  len        The length of data buffer

    @return     uint32_t   The Crc32 number calculated
**/
//-----------------------------------------------------------------------------
uint32_t CalcCrc32(const uint8_t* pData, uint32_t len)
{
    uint32_t crc = 0xFFFFFFFF;
    while (len-- > 0)
    {
        crc = (crc >> 8) ^ crc32table[(crc ^ (*pData++)) & 0xFF];
    }
    return crc ^ 0xFFFFFFFF;
}

//-----------------------------------------------------------------------------
/**
    @brief Make a CRC32 value for check

    @param[in]  *pData     The pointer of data buffer
    @param[in]  len        The length of data buffer

    @return     uint32_t   The Crc32 number calculated
**/
//-----------------------------------------------------------------------------
uint32_t CalcCrc32c(const uint8_t *pData, uint32_t len, uint32_t remainder)
{
    uint32_t crc = (remainder) ? (remainder ^ 0xFFFFFFFF) : (0xFFFFFFFF);
    while (len-- > 0)
    {
        crc = (crc >> 8) ^ crc32table[(crc ^ (*pData++)) & 0xFF];
    }
    return crc ^ 0xFFFFFFFF;
}

//-----------------------------------------------------------------------------
/**
    @brief Make a CRC32 value for check

    @param[in]  *pData     The pointer of data buffer
    @param[in]  len        The length of data buffer

    @return     uint32_t   The Crc32 number calculated
**/
//-----------------------------------------------------------------------------
uint16_t CalcCrc16(const uint8_t* pData, uint32_t len)
{
    uint16_t crc = 0x0;
    while (len-- > 0)
    {
        crc = (crc << 8) ^ crc16table[((crc >> 8) ^ (*pData++)) & 0xFF];
    }
    return crc;
}

//-----------------------------------------------------------------------------
/**
    @brief Make a CRC32 value for check

    @param[in]  *pData     The pointer of data buffer
    @param[in]  len        The length of data buffer

    @return     uint32_t   The Crc32 number calculated
**/
//-----------------------------------------------------------------------------
uint16_t Crc16(uint8_t Data, uint16_t crc)
{
    return crc = (crc << 8) ^ crc16table[((crc >> 8) ^ Data) & 0xFF];
}

int32_t GetRandomNumber(int32_t minimum, int32_t maximum)
{
    SRAND(HalTimer_ReadGlobalTimerTick());

    ASSERT(minimum <= maximum);

    int32_t random = RAND();

    return (random % ((maximum + 1) - minimum)) + minimum;
}

uint32_t CountNumberOfOnesInArray(const uint32_t pData[], uint32_t numberOfWordsInArray)
{
    uint32_t numberOfOnes = 0;
    uint32_t idx;

    for (idx = 0 ; idx < numberOfWordsInArray ; idx++)
    {
        numberOfOnes += ((uint32_t)CountNumberOfOnes(pData[idx]));
    }

    return numberOfOnes;
}

//-----------------------------------------------------------------------------
//  Private functions
//-----------------------------------------------------------------------------

/**
 * Provide 256-bytes CRC lookup table
 *
 * @return Pointer to CRC lookup table
**/
static uint8_t* GetCrcTable(void)
{
    uint32_t inputByte;

    if (pCrcLookup == NULL)
    {
        pCrcLookup = (uint8_t*) DDR_AllocBuffer("Crc Lookup Table", 256, 8);
        if (pCrcLookup == NULL)
        {
            return NULL;
        }
        MEM_CLR(pCrcLookup , ALIGN_CEIL(256 , 8));

        for (inputByte = 0; inputByte < 256; inputByte++)
        {
            uint8_t outputByte = (uint8_t)inputByte;

            for (int i = 0; i < 8; i++)
            {
                if ((outputByte & 0x80) != 0)
                {
                    outputByte = (outputByte << 1) & 0xFF;
                    outputByte ^= 0x07;
                }
                else
                {
                    outputByte = (outputByte << 1) & 0xFF;
                }
            }
            pCrcLookup[inputByte] = outputByte;
        }
    }

    return pCrcLookup;
}
