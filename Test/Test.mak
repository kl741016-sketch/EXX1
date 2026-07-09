# -----------------------------------------------------------------------------
#
# Copyright (c) 2020 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -ITest/

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
include Test/Mpu/TestMpu.mak                # Build MPU test case component
include Test/Pae/TestPae.mak                # Build PAE test case component
include Test/Xor/TestXor.mak                # Build XOR test case component
include Test/Ela/TestEla.mak                # Build ELA test case component

#------------------------------------------------------------------------------
include Test/Mpu/TestMpu.mak                # Build MPU test case component
include Test/Pae/TestPae.mak                # Build PAE test case component
include Test/Monitor/Test_Mon.mak           # Build Monitor test case component

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
TEST_OBJS  =

TEST_OBJS += $(TEST_MPU_OBJS)               # MPU test case
TEST_OBJS += $(TEST_PAE_OBJS)               # PAE test case
TEST_OBJS += $(TEST_XOR_OBJS)               # XOR test case
 
# TEST_OBJS += $(TEST_MON_OBJS)               # Monitor test case

TEST_OBJS += $(TEST_ELA_OBJS)               # ELA test case
