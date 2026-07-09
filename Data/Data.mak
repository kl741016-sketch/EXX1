# -----------------------------------------------------------------------------
#
#�   **********************************************************
#�   (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
#�   Confidential.
#�   **********************************************************
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
DATA_INCLUDE_DIR  = -IMrvlDefinition
DATA_INCLUDE_DIR += -IMrvlDefinition/ErrorCode

DATA_INCLUDE_DIR += -IShare/Inc
DATA_INCLUDE_DIR += -IShare/InterProcess

DATA_INCLUDE_DIR += -IHal
DATA_INCLUDE_DIR += -IHal/Inc
DATA_INCLUDE_DIR += -IHal/MrvlGenLib

DATA_INCLUDE_DIR += -IHost/Common
DATA_INCLUDE_DIR += -IShare/Cache
#DATA_INCLUDE_DIR += -IShare/Inc
DATA_INCLUDE_DIR += -IData/Ipc
DATA_INCLUDE_DIR += -IData/Fio
# DATA_INCLUDE_DIR += -IData/DataDbg
DATA_INCLUDE_DIR += -IData/Meta
# DATA_INCLUDE_DIR += -IData/Meta/Ftl
#DATA_INCLUDE_DIR += -IShare/Ftl/
DATA_INCLUDE_DIR += -IData/Meta/BlkMgr
DATA_INCLUDE_DIR += -IData/DataMsg
DATA_INCLUDE_DIR += -IShare/DeviceProperty/

DATA_INCLUDE_DIR += -IShare/TraceLog
#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
ifneq ($(_DATA_), DATA_NONE)
include $(HAL_DIR)/Hal_R8.mak             # Build Host hardware abstraction layer component
endif

include Data/DataMsg/DataMsg.mak          # Msg queue
include Share/Cache/Cache.mak             # Cache
include Data/Ipc/DataIpc.mak              # IPC queue allocate and configure interfaces
include Data/Fio/Fio.mak
include Share/DeviceProperty/DeviceProperty.mak # Build DeviceProperty component

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
DATA_OBJS   =

DATA_OBJS  += $(CACHE_OBJS)
DATA_OBJS  += $(DATA_IPC_OBJS)
DATA_OBJS  += $(DATA_FIO_OBJS)
DATA_OBJS  += $(DATA_MSG_OBJS)
DATA_OBJS  += $(DP_OBJS)

ifneq (,$(filter $(_CORE_),1))
  DATA_OBJS  += $(OBJ_DIR)/Data/DataMain.o
  DATA_OBJS  += $(OBJ_DIR)/Data/Data0Mon.o
else ifneq (,$(filter $(_CORE_),3))
  DATA_OBJS  += $(OBJ_DIR)/Data/DataMain.o
  DATA_OBJS  += $(OBJ_DIR)/Data/Data1Mon.o
  DATA_OBJS  += $(DATA_META_OBJS)
  # DATA_OBJS  += $(DATA_FTL_OBJS)
  DATA_OBJS  += $(DATA_BLKMGR_OBJS)
endif
