# -----------------------------------------------------------------------------
#
# Copyright (c) 2016-2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition/
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode/

INCLUDE_DIR  += -IShare/
INCLUDE_DIR  += -IShare/Inc/

INCLUDE_DIR  += -IHal/
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IHal/MrvlGenLib/

INCLUDE_DIR  += -IShare/Dram/
INCLUDE_DIR  += -IShare/Debug/
INCLUDE_DIR  += -IShare/Taa/

INCLUDE_DIR  += -IMedia/FclFio/

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
TAA_OBJS      =
ifneq ($(_CACHE_), CACHE_RAMDRIVE)
TAA_OBJS      += $(OBJ_DIR)/Share/Taa/Taa.o
endif
