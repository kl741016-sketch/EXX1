# -----------------------------------------------------------------------------
#
# Copyright (c) 2016-2018 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -ITest/Monitor
INCLUDE_DIR  += -IShare/Monitor
INCLUDE_DIR  += -IMedia
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
TEST_MON_OBJS  =

# ifeq ($(_CPU_FUNC_), MEDIA_MAIN)
#     ifeq ($(_MEDIA_), MEDIA_NAND)
#         TEST_MON_OBJS += $(OBJ_DIR)/Test/Monitor/TestMediaCommands.o
#     endif
# endif

ifeq ($(_CPU_FUNC_), HOST_MAIN)
    TEST_MON_OBJS += $(OBJ_DIR)/Test/Monitor/TestHostCommands.o
endif
