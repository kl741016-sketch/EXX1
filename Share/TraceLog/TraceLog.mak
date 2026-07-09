#
#   **********************************************************
#   (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
#   Confidential.
#   **********************************************************
#

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IShare/
INCLUDE_DIR  += -IShare/Inc/
INCLUDE_DIR  += -IShare/TraceLog
INCLUDE_DIR  += -IExtra/Ipc
INCLUDE_DIR  += -IHost/Protocol/Nvme/Cmd/Admin/
INCLUDE_DIR  += -IHost/Protocol/
INCLUDE_DIR  += -IHost/Ipc/
INCLUDE_DIR  += -IBuffer/Ipc/
INCLUDE_DIR  += -ILut/Ipc/
INCLUDE_DIR  += -IMedia/Ipc/
INCLUDE_DIR  += -IExtra/

INCLUDE_DIR  += -IShare/Lib/
INCLUDE_DIR  += -IShare/Uart/
INCLUDE_DIR  += -IShare/Debug/
INCLUDE_DIR  += -IShare/Cpu/
INCLUDE_DIR  += -IShare/SysInfo/
INCLUDE_DIR  += -IShare/Firmware/
INCLUDE_DIR  += -IShare/Fio/


#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
TRACELOG_OBJS      =

TRACELOG_OBJS      += $(OBJ_DIR)/Share/TraceLog/TraceLogRecord.o
TRACELOG_OBJS      += $(OBJ_DIR)/Share/TraceLog/TraceLogWindow.o
TRACELOG_OBJS      += $(OBJ_DIR)/Share/TraceLog/TraceLogPub.o

ifeq ($(_CPU_FUNC_), EXTRA_MAIN)
TRACELOG_OBJS      += $(OBJ_DIR)/Share/TraceLog/TraceLogMain.o
TRACELOG_OBJS      += $(OBJ_DIR)/Share/TraceLog/TraceLog.o
TRACELOG_OBJS      += $(OBJ_DIR)/Share/TraceLog/TraceLogBlock.o
TRACELOG_OBJS      += $(OBJ_DIR)/Share/TraceLog/TraceLogSnapshot.o
TRACELOG_OBJS      += $(OBJ_DIR)/Share/TraceLog/TraceLogUtil.o
endif

