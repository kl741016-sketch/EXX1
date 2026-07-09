#
# **********************************************************
# (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
# Confidential.
# **********************************************************
#

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition/
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode/

INCLUDE_DIR  += -IShare/
INCLUDE_DIR  += -IShare/Inc/
INCLUDE_DIR  += -IShare/Fio/

INCLUDE_DIR  += -IHal/
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IHal/MrvlGenLib/
INCLUDE_DIR  += -ILut/Aging/

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
MST_OBJS      =

MST_OBJS     += $(OBJ_DIR)/Share/Mst/MstTool.o
