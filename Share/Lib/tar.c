/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

/***********************************************************************************
*
* @file tar.c
*
* <tar code>
*
***********************************************************************************/
#include <stdlib.h>
#include "SysTypes.h"
#include "tar.h"


/**
 * @brief Return the number passed in as 8^n.
 *
 * Used to convert octal number in tar header to decimal we can use.
 *
 * @param[in] n The exponent of 8.
 *
 * @return 8^n.
 */
static uint32_t power8(uint32_t n)
{
    uint32_t retval = 1;
    uint32_t ii;
    for (ii = 1; ii <= n; ii++)
        retval = retval * 8;
    return (retval);
}
/**
 * @brief Given a TAR header, return the size of the record (not including the TAR header)
 * @param[in] tarHeader - pointer in memory to the header
 * @returns size of record.
 */
uint32_t getRecordSize(tar_header_t *tarHeader)
{
    uint32_t recordSize, ii;

    recordSize = 0;

    if ((tarHeader->size[0] >= ASCII_ZERO) && (tarHeader->size[0] <= (ASCII_ZERO+9)))
    {
        for (ii = 0; ii < 11; ii++)
        {
            recordSize += ((tarHeader->size[ii]) - ASCII_ZERO) * power8(10 - ii);
        }
    }

    return(recordSize);
}

/**
 * @brief Returns the number of records in a TAR file, as well as the byte size.
 *
 * @param[in] tarAddress Byte address of the tar record in memory.  (DDR or BRAM)
 * @param[out] tarSize Number of bytes in the TAR file, including the two blank records
 *        at the end of the archive.
 *
 * @return  Number of records found in the TAR file.
 */
uint32_t getTarNumRecords(uint64_t tarAddress, uint32_t * tarSize)
{
    uint32_t numRecords;
    uint32_t recordSize;
    uint64_t address64 = 0;
    tar_header_t *tarHeader;

    numRecords = 0;
    *tarSize = 0;
    address64 = tarAddress;

    do
    {
        tarHeader = (tar_header_t*)address64;

        recordSize = getRecordSize(tarHeader);

       /*
        * If this record is not blank, increment counts and go to the next address.
        * Else, this is the last record we are going to look at.
        */
        if (recordSize)
        {
           /*
    	    * round the size to an even number of records
    	    */
            recordSize = (recordSize + (TAR_RECORD_SIZE - 1)) & ~(TAR_RECORD_SIZE - 1);
            numRecords++;
            *tarSize += recordSize + TAR_RECORD_SIZE;   // sizes do not include headers
            address64 += (recordSize + TAR_RECORD_SIZE);
        }
        else
        {
            *tarSize += 2 * TAR_RECORD_SIZE;    // there are two blank records at the end of a tar archive
        }
    } while (recordSize);

    return (numRecords);
}

/*
 * @brief Returns the address for a given record in a TAR file.
 *
 * @param[in] tarAddress byte address of the tar record in memory (DDR, BRAM, SPI, I2C).
 * @param[in] recordNumber   The record that we are fetching from the archive (zero based).
 *
 * @return Address of the specified record in the tar archive.
 */
uint64_t getTarRecordAddress(uint64_t tarAddress, uint32_t recordNumber)
{
    uint32_t tag;
    uint32_t numRecords;
    uint32_t recordSize;
    uint64_t address64 = 0;
    tar_header_t *tarHeader;

    numRecords = 0;
    address64  = tarAddress;

    while (numRecords < recordNumber)
    {
        tarHeader = (tar_header_t*)address64;

        recordSize = getRecordSize(tarHeader);
        /*
         * round up to an even number of records
         */
        recordSize = (recordSize + (TAR_RECORD_SIZE - 1)) & ~(TAR_RECORD_SIZE - 1);

        // if (!recordSize)
        //     LOG_ERR("Ran out of TAR records before the one desired was found\n");

       /*
	    * If this is the last record, then advance the pointer to it.  If not, advance the pointer to the next record.
	    */
        numRecords++;
        address64 += (recordSize + TAR_RECORD_SIZE);
    }
    return (address64);
}
