# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------
BUFF_INCLUDE_DIR  += -IShare/Inc
BUFF_INCLUDE_DIR  += -IShare/InterProcess
BUFF_INCLUDE_DIR  += -IHal
BUFF_INCLUDE_DIR  += -IHal/Inc
BUFF_INCLUDE_DIR  += -IHal/MrvlGenLib
BUFF_INCLUDE_DIR  += -IBuffer/Ipc
BUFF_INCLUDE_DIR  += -IBuffer/
BUFF_INCLUDE_DIR  += -IBuffer/PlmtCtrl/
BUFF_INCLUDE_DIR  += -IBuffer/BufferDbg/
BUFF_INCLUDE_DIR  += -IBuffer/BufferMsg/
BUFF_INCLUDE_DIR  += -IBuffer/P2L/
BUFF_INCLUDE_DIR += -IShare/TraceLog
#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
include Buffer/Ipc/BufferIpc.mak          			# IPC queue allocate and configure interfaces
include Buffer/BufferMsg/BufferMsg.mak    	# Msg queue
include Buffer/ruMgr/ruMgr.mak            			# RuMgr
include Buffer/PlmtCtrl/PlmtCtrl.mak     			# Placement Control
include Buffer/P2L/P2L.mak    	          				# P2L
include Buffer/RMWrite/RMWrite.mak        		# Read Modify Write
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
BUFF_OBJS    =
BUFF_OBJS    += $(OBJ_DIR)/Buffer/BufferMain.o
BUFF_OBJS    += $(OBJ_DIR)/Buffer/BufferMon.o
BUFF_OBJS    += $(BUFF_IPC_OBJS)
BUFF_OBJS    += $(BUFF_MSG_OBJS)
BUFF_OBJS    += $(RU_OBJS)
BUFF_OBJS    += $(PLMT_OBJS)
BUFF_OBJS    += $(BUFF_DBG_OBJS)
BUFF_OBJS    += $(P2L_OBJS)
BUFF_OBJS    += $(RMW_OBJS)

