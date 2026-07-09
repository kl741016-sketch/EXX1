# **********************************************************
# (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
# Confidential.
# **********************************************************

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode

INCLUDE_DIR += -IShare/SysInfo
INCLUDE_DIR += -IShare/Inc
INCLUDE_DIR += -IShare/Cache/
INCLUDE_DIR += -IShare/Fio
INCLUDE_DIR += -IMedia/FclFio
INCLUDE_DIR += -IMedia/Fcl
INCLUDE_DIR += -IShare/TraceLog/
#INCLUDE_DIR += -IShare/UncTable
#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------


#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
SYSINFO_OBJS    =

ifneq ($(_LOADER_),)

ifeq ($(_LOADER_), SBL)
SYSINFO_OBJS    += $(OBJ_DIR)/Share/SysInfo/SysInfoInit.o
endif

else
SYSINFO_OBJS    += $(OBJ_DIR)/Share/SysInfo/SysInfo.o
SYSINFO_OBJS    += $(OBJ_DIR)/Share/Fio/Fio.o
endif
