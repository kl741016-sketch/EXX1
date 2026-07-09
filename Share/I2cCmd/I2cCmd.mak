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
INCLUDE_DIR  += -IShare/I2cCmd/
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
I2CCMD_OBJS  =
I2CCMD_OBJS  += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmePmCommands.o
I2CCMD_OBJS  += $(OBJ_DIR)/Share/I2cCmd/I2cCmd.o
I2CCMD_OBJS  += $(OBJ_DIR)/Share/I2cCmd/SmbusI2c.o
