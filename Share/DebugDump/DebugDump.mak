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
INCLUDE_DIR  += -IBuffer/Ipc/
INCLUDE_DIR  += -IBuffer/BufferMsg/
INCLUDE_DIR  += -IExtra/Ipc/
INCLUDE_DIR  += -IData/DataMsg/
INCLUDE_DIR  += -ILut/LutMsg/
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
DEBUGDUMP_OBJS  =

DEBUGDUMP_OBJS += $(OBJ_DIR)/Share/DebugDump/DebugDump.o
ifeq ($(_CPU_FUNC_), ADMIN_MAIN)
DEBUGDUMP_OBJS += $(OBJ_DIR)/Share/DebugDump/DebugDumpMain.o
endif
ifeq ($(_CPU_FUNC_), LUT_MAIN)
DEBUGDUMP_OBJS += $(OBJ_DIR)/Share/DebugDump/DebugDumpFlush.o
endif
DEBUGDUMP_OBJS += $(OBJ_DIR)/Share/DebugDump/DebugDumpRecord.o
