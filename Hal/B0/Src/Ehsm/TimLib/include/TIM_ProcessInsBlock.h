//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

#ifndef __TIM_PROCESS_INS_BLOCK_H__
#define __TIM_PROCESS_INS_BLOCK_H__

#include <stdint.h>
#include <stddef.h>
// #include "Typedef.h"

#define MAX_PARAMS 8
#define TIM_INST_STACK_SIZE 128

#define IR(p, i) ((p & (0x0003 << (i * 2))) >> (i * 2))

typedef enum
{
    INSTRUCTION_NOP  = 1,
    INSTRUCTION_MOVB = 2,
    INSTRUCTION_MOVW = 3,
    INSTRUCTION_MOVD = 4,
    INSTRUCTION_MOVQ = 5,
    INSTRUCTION_ADD  = 6,
    INSTRUCTION_SUB  = 7,
    INSTRUCTION_MUL  = 8,
    INSTRUCTION_DIV  = 9,
    INSTRUCTION_MOD  = 10,
    INSTRUCTION_OR   = 11,
    INSTRUCTION_XOR  = 12,
    INSTRUCTION_AND  = 13,
    INSTRUCTION_NOT  = 14,
    INSTRUCTION_ASR  = 15,
    INSTRUCTION_ASL  = 16,
    INSTRUCTION_LSR  = 17,
    INSTRUCTION_LSL  = 18,
    INSTRUCTION_ROR  = 19,
    INSTRUCTION_ROL  = 20,
    INSTRUCTION_CMP  = 21,
    INSTRUCTION_B    = 22,
    INSTRUCTION_BNE  = 23,
    INSTRUCTION_BEQ  = 24,
    INSTRUCTION_BGT  = 25,
    INSTRUCTION_BGE  = 26,
    INSTRUCTION_BLT  = 27,
    INSTRUCTION_BLE  = 28,
    INSTRUCTION_DELAY = 29,
    INSTRUCTION_CLOCK = 30,
    INSTRUCTION_END   = 31,
    INSTRUCTION_CALL  = 32,
    INSTRUCTION_RETURN = 33,
    INSTRUCTION_MPU_REGION = 34,
    INSTRUCTION_MPU_ON_OFF = 35,

    NUM_INSTRUCTIONS
} TIM_INSTRUCTIONS_E;

typedef union
{
    struct
    {
        UINT32_T opcode : 8;
        UINT32_T param_cnt : 3;
        UINT32_T rsvd1 : 5;
        UINT32_T param_flags : 14;
        UINT32_T rsvd2 : 2;
    } fields;
    UINT32_T value;
} INS_T;

#pragma pack(push, 1)
typedef struct
{
    INS_T instruction;
    size_t params[1];
} INS_STRUCT_T;
#pragma pack(pop)
typedef struct
{
    UINT8_T zero : 1;
    UINT8_T negative : 1;
    UINT8_T rsvd : 6;
} STATUS_T;

// Function pointers to execute instructions
typedef INS_STRUCT_T *(*PROCESS_T)(INS_STRUCT_T *pInsAddr);

typedef struct
{
    UINT8_T *pstartOfTIM;
    UINT8_T *pstartOfBlock;
    UINT8_T *pendOfBlock;

    // Current context of instructions
    size_t *paramLocation[MAX_PARAMS]; // Scratch memory for saving parameters
    STATUS_T status;
    UINT8_T *callStack[TIM_INST_STACK_SIZE]; // For call and return instructions
    int16_t index;                             // Index to return instruction

    PROCESS_T Process[NUM_INSTRUCTIONS];

} TIM_ProcessInsBlock_T;

void TIM_InstructionInit();
UINT32_T ProcessTIM_Instructions(UINT8_T *pstartOfIB, UINT8_T *pStartOfTIM);

// All instructions
INS_STRUCT_T *Instruction_NOP(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_MOVB(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_MOVW(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_MOVD(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_MOVQ(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_ADD(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_SUB(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_MUL(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_DIV(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_MOD(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_OR(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_XOR(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_AND(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_NOT(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_ASR(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_ASL(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_LSR(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_LSL(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_ROR(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_ROL(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_CMP(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_B(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_BNE(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_BEQ(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_BGT(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_BGE(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_BLT(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_BLE(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_DELAY(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_CLOCK(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_END(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_CALL(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_RETURN(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_MPU_REGION(INS_STRUCT_T *pInsAddr);
INS_STRUCT_T *Instruction_MPU_ON_OFF(INS_STRUCT_T *pInsAddr);

#endif //__TIM_PROCESS_INS_BLOCK_H__
