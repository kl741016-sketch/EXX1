# **********************************************************
# (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
# Confidential.
# **********************************************************

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode

INCLUDE_DIR  += -I$(HAL_DIR)/Inc/
INCLUDE_DIR  += -ISBL/Src/
INCLUDE_DIR  += -IShare/Inc/
INCLUDE_DIR  += -IShare/Loader/
INCLUDE_DIR  += -IShare/SysInfo/
INCLUDE_DIR  += -IShare/Plp/

INCLUDE_DIR  += -IHost/Protocol/
INCLUDE_DIR  += -IHost/Protocol/Nvme/Cmd/Admin/

INCLUDE_DIR  += -IMedia/Fcl
INCLUDE_DIR  += -IMedia/Nand
INCLUDE_DIR  += -IMedia/Nand/Tsb
INCLUDE_DIR  += -IMedia/Fcl/Mdl
INCLUDE_DIR  += -IMedia/Ipc
INCLUDE_DIR  += -IMedia/FclFio
INCLUDE_DIR  += -IMedia/MediaSsd
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IShare/Inc/
#INCLUDE_DIR  += -IShare/DeviceProperty/
INCLUDE_DIR  += -IShare/ScreeningParameter/
INCLUDE_DIR  += -IShare/Mst/
#INCLUDE_DIR  += -IShare/ReadRetry/

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
include Host/Protocol/Nvme/NvmeMi/NvmeMi.mak

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
SBL_OBJS     =

SBL_OBJS   += $(OBJ_DIR)/SBL/Src/SBL_Boot.o
SBL_OBJS   += $(OBJ_DIR)/SBL/Src/SBL_Main.o
#SBL_OBJS   += $(OBJ_DIR)/Share/DeviceProperty/DeviceProperty.o
SBL_OBJS   += $(OBJ_DIR)/Share/ScreeningParameter/ScreeningParameter.o
ifeq ($(_FW_TYPE_), FW_MAF)
SBL_OBJS   += $(OBJ_DIR)/SBL/Src/SBL_MstCmds.o
endif
SBL_OBJS   += $(OBJ_DIR)/Share/Svc/Svc.o
SBL_OBJS   += $(OBJ_DIR)/SBL/Src/SBL_MonitorCmds.o
SBL_OBJS   += $(HOST_NVMEMI_OBJS)
SBL_OBJS   += $(HOST_MCTP_OBJS)
SBL_OBJS   += $(HOST_MCTP_SMBUS_OBJS)
