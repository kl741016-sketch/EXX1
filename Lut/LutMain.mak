# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------
LUT_INCLUDE_DIR  += -IShare/Inc
LUT_INCLUDE_DIR  += -IShare/InterProcess

LUT_INCLUDE_DIR  += -IHal
LUT_INCLUDE_DIR  += -IHal/Inc
LUT_INCLUDE_DIR  += -IHal/MrvlGenLib

LUT_INCLUDE_DIR  += -ILut/Ipc
LUT_INCLUDE_DIR  += -ILut/
LUT_INCLUDE_DIR  += -ILut/miniSruMgr/
LUT_INCLUDE_DIR  += -ILut/LutDbg/
LUT_INCLUDE_DIR  += -ILut/Trim/
LUT_INCLUDE_DIR  += -ILut/FtlDump/
LUT_INCLUDE_DIR  += -IShare/Ftl/
ifeq ($(_FW_TYPE_), FW_AGING)
LUT_INCLUDE_DIR  += -ILut/Aging
LUT_INCLUDE_DIR  += -IShare/ScreeningParameter/
endif

LUT_INCLUDE_DIR += -IShare/TraceLog
#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
include Lut/Ipc/LutIpc.mak             # IPC queue allocate and configure interfaces
include Lut/LutMsg/LutMsg.mak          # Msg queue
include Lut/ruMgr/ruMgr.mak            # RuMgr
include Lut/miniSruMgr/miniSruMgr.mak  # Mini RuMgr
include Lut/LutDbg/LutDbg.mak          # Debug
include Lut/Trim/Trim.mak              # Trim
include Share/Ftl/Ftl.mak              # Build FTL component

ifeq ($(_FW_TYPE_), FW_AGING)
include Lut/Aging/Aging.mak
endif

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
LUT_OBJS    =
LUT_OBJS    += $(OBJ_DIR)/Lut/LutMain.o
LUT_OBJS    += $(OBJ_DIR)/Lut/LutMon.o
LUT_OBJS    += $(LUT_IPC_OBJS)
LUT_OBJS    += $(LUT_MSG_OBJS)
LUT_OBJS    += $(RU_OBJS)
LUT_OBJS    += $(MINISRU_OBJS)
LUT_OBJS    += $(LUT_DBG_OBJS)
LUT_OBJS    += $(FTL_OBJS)
LUT_OBJS    += $(TRIM_OBJS)
LUT_OBJS    += $(NPD_OBJS)
ifeq ($(_FW_TYPE_), FW_AGING)
LUT_OBJS    += $(LUT_AGING_OBJS)
LUT_OBJS   += $(OBJ_DIR)/Share/ScreeningParameter/ScreeningParameter.o
LUT_OBJS   += $(OBJ_DIR)/Share/DeviceProperty/DeviceProperty.o
endif
