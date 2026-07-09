#	**********************************************************
#	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
#	Confidential.
#	**********************************************************

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition/
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode/

INCLUDE_DIR  += -IShare/
INCLUDE_DIR  += -IShare/Inc/

INCLUDE_DIR  += -IHal/
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IHal/MrvlGenLib/

INCLUDE_DIR  += -IShare/Temperature/
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
TEMPERATURE_OBJS  =

TEMPERATURE_OBJS  += $(OBJ_DIR)/Share/Temperature/Temperature.o
