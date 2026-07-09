#-----------------------------------------------------------------------------
#
# Copyright (c) 2020-2022 Marvell. All rights reserved.
# The following file is subject to the limited use license agreement by and
# between Marvell and you, your employer or other entity on behalf of whom
# you act. In the absence of such license agreement the following file is
# subject to Marvell's standard Limited Use License Agreement.
#
#-----------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IShare/InterProcess/
INCLUDE_DIR  += -IMedia/
INCLUDE_DIR  += -IHost/

ifneq ($(_CLUSTER_), $(CLUSTER_ID_EX))
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IHost/Common/
INCLUDE_DIR  += -IEngi/
endif

INCLUDE_DIR  += -IShare/Cache/
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
INTER_PROCESS_OBJS  =
INTER_PROCESS_OBJS += $(OBJ_DIR)/Share/InterProcess/Ipc.o
