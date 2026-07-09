# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR     += -IShare/Firmware/
INCLUDE_DIR     += -IShare/Monitor/
INCLUDE_DIR     += -IShare/SerialFlash/
INCLUDE_DIR     += -IShare/Xor/
INCLUDE_DIR     += -ITest/Pae/
INCLUDE_DIR     += -IData/
INCLUDE_DIR     += -IData/Meta/Ftl/
INCLUDE_DIR     += -ILut/
INCLUDE_DIR     += -ILut/Ipc
#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
MONITOR_OBJS     =

ifeq ($(_FW_TYPE_), FW_AGING)
MONITOR_OBJS    += $(OBJ_DIR)/Share/Monitor/MonMstCmd.o
MONITOR_OBJS    += $(OBJ_DIR)/Share/ScreeningParameter/ScreeningParameter.o
MONITOR_OBJS    += $(OBJ_DIR)/Share/DeviceProperty/DeviceProperty.o
endif

MONITOR_OBJS    += $(OBJ_DIR)/Share/Monitor/Monitor.o
MONITOR_OBJS    += $(OBJ_DIR)/Share/Monitor/MonCmd.o
MONITOR_OBJS    += $(OBJ_DIR)/Share/Monitor/MonCmdHost.o
#MONITOR_OBJS    += $(OBJ_DIR)/Share/Monitor/MonCmdEngine.o
MONITOR_OBJS    += $(OBJ_DIR)/Share/Monitor/MonCmdFtl.o
MONITOR_OBJS    += $(OBJ_DIR)/Share/Monitor/MonCmdXfer.o
MONITOR_OBJS    += $(OBJ_DIR)/Share/Monitor/MonCmdAdmin.o
MONITOR_OBJS    += $(OBJ_DIR)/Share/Monitor/MonCmdMedia.o
MONITOR_OBJS    += $(OBJ_DIR)/Share/Monitor/MonCmdExtra.o
MONITOR_OBJS    += $(OBJ_DIR)/Share/Monitor/MonCmdBuffer.o

# ifneq ($(_FE_CORES_), 1)
# MONITOR_OBJS += $(OBJ_DIR)/Share/Monitor/E2eDriver/MonitorIpcc.o
# else
# MONITOR_OBJS += $(OBJ_DIR)/Share/Monitor/RamDriver/MonitorIpcc.o
# endif
