#	**********************************************************
#	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
#	Confidential.
#	**********************************************************

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IShare/Lib/
INCLUDE_DIR  += -IShare/Uart/
INCLUDE_DIR  += -IShare/Debug/
INCLUDE_DIR  += -IShare/Cpu/

INCLUDE_DIR  += -IShare/Inc/
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IHost/Ipc/
INCLUDE_DIR  += -IHost/Protocol/
INCLUDE_DIR  += -IHal/MrvlGenLib/
INCLUDE_DIR  += -IMedia/Ipc/
INCLUDE_DIR  += -IEngine/Fio/
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
WORKLOADLOG_OBJS  =

ifeq ($(_CPU_FUNC_), LUT_MAIN)
WORKLOADLOG_OBJS += $(OBJ_DIR)/Share/WorkLoadLog/WorkLoadLogFlush.o
endif
ifeq ($(_CPU_FUNC_), EXTRA_MAIN)
WORKLOADLOG_OBJS += $(OBJ_DIR)/Share/WorkLoadLog/WorkLoadLogMain.o
endif
WORKLOADLOG_OBJS += $(OBJ_DIR)/Share/WorkLoadLog/WorkLoadLogRecord.o
