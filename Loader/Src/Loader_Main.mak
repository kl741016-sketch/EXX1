# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode

INCLUDE_DIR  += -I$(HAL_DIR)/Inc/
INCLUDE_DIR  += -ILoader/Src/
INCLUDE_DIR  += -IShare/Inc/
INCLUDE_DIR  += -IShare/Loader/
INCLUDE_DIR  += -IShare/Dram/Marvell
INCLUDE_DIR  += -IShare/Mst/
INCLUDE_DIR  += -IShare/I2cCmd/
INCLUDE_DIR  += -IShare/ReadRetry/
INCLUDE_DIR  += -IShare/DeviceProperty/
INCLUDE_DIR  += -IShare/Svc
INCLUDE_DIR  += -IHost/Protocol/
INCLUDE_DIR  += -IHost/Protocol/Nvme/Cmd/Admin/
INCLUDE_DIR  += -IHost/Protocol/Nvme/Cmd/Admin/
INCLUDE_DIR  += -IHost/Protocol/Nvme/NvmeMi
INCLUDE_DIR  += -IHost/Protocol/Nvme/NvmeMi/Mctp
INCLUDE_DIR  += -IHost/Protocol/Nvme/NvmeMi/Mctp/Driver
INCLUDE_DIR  += -IHost/Protocol/Nvme/NvmeMi/Mctp/Driver/Smbus
INCLUDE_DIR  += -IHost/Protocol/Nvme/NvmeMi/Mctp/Driver/PcieVdm
INCLUDE_DIR  += -IExtra/Ipc
INCLUDE_DIR  += -IMedia/Fcl
INCLUDE_DIR  += -IMedia/Nand
INCLUDE_DIR  += -IMedia/Nand/Tsb
INCLUDE_DIR  += -IMedia/Fcl/Mdl
INCLUDE_DIR  += -IMedia/Ipc
INCLUDE_DIR  += -IMedia/FclFio
INCLUDE_DIR  += -IMedia/MediaSsd

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
include Host/Protocol/Nvme/NvmeMi/NvmeMi.mak
include Share/Svc/Svc.mak

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
MAIN_OBJS     =

MAIN_OBJS   += $(OBJ_DIR)/Loader/Src/LoaderBoot.o
MAIN_OBJS   += $(OBJ_DIR)/Loader/Src/LoaderMain.o
ifeq ($(_FW_TYPE_), FW_MAF)
MAIN_OBJS   += $(OBJ_DIR)/Loader/Src/LoaderMstCmds.o
endif
ifdef MBIST
MAIN_OBJS   += $(OBJ_DIR)/Loader/Src/LoaderMonitorMbistCmds.o
else
MAIN_OBJS   += $(OBJ_DIR)/Loader/Src/LoaderMonitorCmds.o
endif

MAIN_OBJS   += $(HOST_NVMEMI_OBJS)
MAIN_OBJS   += $(HOST_MCTP_OBJS)
MAIN_OBJS   += $(HOST_MCTP_SMBUS_OBJS)
MAIN_OBJS   += $(SVC_OBJS)
