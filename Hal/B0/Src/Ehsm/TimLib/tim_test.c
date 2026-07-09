//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "TIM.h"
#include "tim_lib.h"
#include "Callbacks.h"
#include "eHSM.h"

struct TIMlib_Callbacks_s cb;

extern EHSM_COMMAND cmd;

/***********************************************
 * Library callbacks that need to be implemented
 ***********************************************/

/*
 * Test eHSM command handler which just prints out the parameters to be sent to
 * eHSM.
 */
UINT32_T TIM_Test_eHSM_Command()
{
#if DEBUG == 1
    int i;

    for (i = 0; i < 16; i++) {
        printf("%s(): parameter[%d]: 0x%x\n", __func__, i, cmd.args[i]);
    }
    printf("%s(): opcode=%d\n", __func__, cmd.opcode);
#endif
    return TIM_NO_ERROR;
}

/*
 * Returns the CPU we are executing from.  Just return 0 here for the test program
 */
UINT32_T TIM_Test_GET_CPU_IDHandler()
{
    return 0;
}

UINT32_T TIM_Test_GET_EHSM_BASE_ADDR()
{
    return 0x19000000;  //this is for Vail, other platform may have different value
}

/*
 * Callback if there is any translation that needs to be done for an address that is
 * sent to eHSM.  For the test program just return the same address
 */
UINT8_T *TIM_Test_SecurityConvertAddr(UINT8_T *buffer, UINT32_T cpuID)
{
    return buffer;
}

/*
 * Allocates a memory region within the heap by the given size.
 */
VOID_PTR TIM_Test_AllocMEM(UINT32_T size)
{
    VOID_PTR pAddr = (UINT32_T *)malloc(size);
    // Note: The return address to satisfy the eHSM alignment request.
    return pAddr;
}

/*
 * Deallocates a memory region pointed by the given pointer.
 */
void TIM_Test_FreeMEM(VOID_PTR pbuff)
{
    free(pbuff);
}

#if eHSM == 64
// those routings are for OCTEON only, other platforms may use different one
static inline UINT32_T xcp_ld_u32(UINT32_T winx, UINT64_T ptr)
{
    return *((volatile UINT32_T *)((UINT32_T)(ptr & 0x00fffffc) | 0xb8000000 | ((winx & 0x3) << 24)));
}

static inline UINT64_T nodeptr(UINT32_T node, UINT64_T ptr) {
    return ptr + ((UINT64_T)node << 44);
}

UINT32_T TIM_Test_CSR_READ32(UINT64_T ptr)
{
#define LCL_XCP_CSR   0xb1000000
#define RSL_32B_PHY_SEC_WIN     1
#define XCPX_CFG__BASE                                     (0x82C000000200ULL)
#define XCPX_WINX_ADDR(offset_a,offset_b)                  (0x82C000000400ULL|(uint64_t)(offset_a)<<36|(uint64_t)(offset_b)<<4)
#define LCL_XCP_CFG (*(volatile uint32_t *)((XCPX_CFG__BASE & 0x00ffffff ) | LCL_XCP_CSR))
#define LCL_XCP_WINX_ADDR(x) (*(volatile uint32_t *)((XCPX_WINX_ADDR(0,(x)) & 0x00ffffff ) | LCL_XCP_CSR))
    UINT32_T node;
    node = (LCL_XCP_CFG >> 4) & 0x3;
    LCL_XCP_WINX_ADDR(RSL_32B_PHY_SEC_WIN) = (UINT32_T)(0x1fffffff & (nodeptr(node, ptr) >> 24));
    return xcp_ld_u32(RSL_32B_PHY_SEC_WIN, ptr);
}
#endif

int main(int argc, char **argv)
{
    FILE *fptr;
    uint8_t header[TIM_LOCAL_BUFFER_SIZE];
    TIMHEADER_T *pHeader;
    uint8_t *pTIM;
    TIMBLOCKHDR_T *pCurrentBlock;
    size_t rc;
    void *pCurrentAddress, *pNextAddress = NULL, *pDummyMIH = NULL;
    uint32_t error;
    TIM_SizeInfo sizeInfo;

    /* Assign callbacks */
    cb.eHSM_CommandHandler = &TIM_Test_eHSM_Command;
    cb.GET_CPU_IDHandler = &TIM_Test_GET_CPU_IDHandler;
    cb.SecurityConvertAddrHandler = &TIM_Test_SecurityConvertAddr;
    cb.GET_EHSM_BASE_ADDRHandler = &TIM_Test_GET_EHSM_BASE_ADDR;
    cb.AllocateBufferHandler = &TIM_Test_AllocMEM;
    cb.DeallocateBufferHandler = &TIM_Test_FreeMEM;

#if eHSM == 64
    cb.GET_EHSM_BASE_ADDRHandler = &TIM_Test_CSR_READ32;
#endif

    TIMLib_Info libInfo;

    TIM_GetLibInfo(&libInfo);
    printf("TIM lib ver %X.%X\nARCH: %s eHSM=%d %d-byte aligned\n", libInfo.majVer, libInfo.buildNum, libInfo.pArchName, libInfo.eHSMArch, libInfo.alignLen);

    if (argc < 2) {
        fprintf(stderr, "Need TIM file name\n");
        return 1;
    }

    fptr = fopen(argv[1], "rb");
    if (fptr == NULL)
    {
        fprintf(stderr, "Could not open %s\n", argv[1]);
        return 1;
    }

    /* Read TIM header first */
    rc = fread(&header, TIM_LOCAL_BUFFER_SIZE, 1, fptr);
    if (rc != 1)
    {
        fprintf(stderr, "TIM header read does not match: Expected: 1, Got: %zu\n", rc);
        fclose(fptr);
        return 1;
    }

    /* Verify header structure identifier */
    pHeader = (TIMHEADER_T *)header;
    if (pHeader->Hdr.StructID != TIM_HEADER_STRUCT_ID)
    {
        fprintf(stderr, "TIM header incorrect: Expected %08x Got %08x\n", TIM_HEADER_STRUCT_ID, pHeader->Hdr.StructID);
        fclose(fptr);
        return 1;
    }
    printf("Number of blocks in TIM: %d\n", pHeader->NumBlocks);

    /* Get TIM Size Info */
    rc = TIM_GetSize((size_t *)header, &sizeInfo);
    if (rc != TIM_NO_ERROR) {
        fprintf(stderr, "TIM_GetSize() failed, rc=%zu\n", rc);
        fclose(fptr);
        return 1;
    }
    printf("Size of TIM: %d\n", sizeInfo.totalSize);

    /* Malloc a buffer for the whole TIM */
    pTIM = (uint8_t *)malloc(sizeInfo.totalSize);
    if (pTIM == NULL)
    {
        fprintf(stderr, "Malloc for pTimBody failed\n");
        fclose(fptr);
    }
    memcpy(pTIM, pHeader, TIM_LOCAL_BUFFER_SIZE);

    /* Read the rest of the TIM */
    rc = fread(pTIM + TIM_LOCAL_BUFFER_SIZE, 1, pHeader->SignedTimSize, fptr);
    printf("Read %zu bytes for TIM blocks\n", rc);

    /* TIM Check Sum */
    rc = TIM_CheckSum((size_t *)pTIM);
    if (rc != TIM_NO_ERROR) {
        fprintf(stderr, "Checksum of TIM failed\n");
        free(pTIM);
        fclose(fptr);
        return 1;
    }
    printf("TIM checksum succeeded\n");

    /* Verify TIM digital signature */
    TIM_VerifyTIMDS((void *)pTIM);

    /* Loop through TIM blocks */
    error = TIM_NO_ERROR;
    pCurrentAddress = (size_t *)pTIM;

    while (error == TIM_NO_ERROR) {
        pCurrentBlock = (TIMBLOCKHDR_T *)pCurrentAddress;
        printf("Current block: address=0x%p opcode=%d\n", pCurrentAddress, pCurrentBlock->Opcode);

        switch (pCurrentBlock->Opcode) {
        case TIM_OPERATION_KEY_WITH_TOKEN:
            error = TIM_VerifyKey(pTIM, pCurrentAddress);
            printf("error: 0x%x\n", error);
            break;
        case TIM_INS_BLK:
            /* Execute TIM instructions */
            printf("Execute TIM Instruction block\n");
            error = TIM_ProcessInstructionBlock(pCurrentAddress, (size_t *)pTIM);
            printf("error: %d\n", error);
            break;
        case TIM_OPERATION_HASHIMAGE:
            printf("Processing hash image block\n");
            error = TIM_HashImage((size_t *)pTIM, pCurrentAddress);
            printf("error: 0x%x\n", error);
            break;
        case TIM_OPERATION_UNWRAP_KEY:
            printf("Processing unwrap key block\n");
            uint32_t keyId = 0x12345678;
            error = TIM_UnwrapKey((size_t *)pTIM, keyId);
            printf("error: 0x%x\n", error);
            break;
        case TIM_OPERATION_MEASURE_IMAGE:
            /*
             *  Notice:
             *          1. The image is presumed to have already been loaded and saved the measurement header.
             *          2. The input DICE_SCHEME_ID could be read from EHSM_BOOTROM_STATUS.
             */
            printf("Processing measure image block\n");
            // Assign pDummyMIH to image's measurement header
            error = TIM_MeasureImage((size_t *)pTIM, pCurrentAddress, DICE_HMAC_SHA2_256, pDummyMIH);
            printf("error: 0x%x\n", error);
            break;
        default:
            break;
        }

        /*
         * Make sure coming out of the swtich statement that error is coming from
         * the TIM block handler
         */
          if (error != TIM_NO_ERROR)
               break;

        /* This needs to be the last error set so we break out of the loop when the TIM is processed */
        error = TIM_GetNextTIMBlock((size_t *)pTIM, pCurrentAddress, &pNextAddress);
        printf("Error from TIM_GetNextTIMBlock: %d\n", error);

        pCurrentAddress = pNextAddress;
    }

    free(pTIM);
    fclose(fptr);
    return 0;
}
