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
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode/

INCLUDE_DIR  += -IShare/
INCLUDE_DIR  += -IShare/Inc/

INCLUDE_DIR  += -IHal/
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IHal/MrvlGenLib/
INCLUDE_DIR  += -ITest/Xor/

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
XOR_OBJS      =

XOR_OBJS      += $(OBJ_DIR)/Share/Xor/Xor.o
