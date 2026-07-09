#-----------------------------------------------------------------------------
#
# Copyright (c) 2020-2022 Marvell. All rights reserved.
# The following file is subject to the limited use license agreement by and
# between Marvell and you, your employer or other entity on behalf of whom
# you act. In the absence of such license agreement the following file is
# subject to Marvell's standard Limited Use License Agreement.
#
#-----------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition/

INCLUDE_DIR  += -IShare/
INCLUDE_DIR  += -IShare/Inc/

INCLUDE_DIR  += -IHal/
INCLUDE_DIR  += -IHal/Inc/

INCLUDE_DIR  += -IShare/Ecc/

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
ECC_OBJS      =

ifeq ($(CPU_TYPE), R8)
ECC_OBJS      += $(OBJ_DIR)/Share/Ecc/MemoryEccR8.o
ECC_OBJS      += $(OBJ_DIR)/Share/Ecc/MemoryEccTestR8.o
else
ECC_OBJS      += $(OBJ_DIR)/Share/Ecc/MemoryEccM7.o
ECC_OBJS      += $(OBJ_DIR)/Share/Ecc/MemoryEccTestM7.o
endif

