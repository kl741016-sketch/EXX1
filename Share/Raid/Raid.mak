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
INCLUDE_DIR  += -IShare/Raid/

INCLUDE_DIR += -IMedia
INCLUDE_DIR += -IMedia/Fcl
INCLUDE_DIR += -IMedia/Fcl/FclLib
INCLUDE_DIR += -IMedia/Nand
MEDIA_INCLUDE_DIR  += -IMedia/Nand/Tsb
MEDIA_INCLUDE_DIR  += -IMedia/Nand/Micron
INCLUDE_DIR += -IHost/Ipc
#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------

ifeq ($(_FTL_), FTL_SIMPLE)
    ifeq ($(_CACHE_), CACHE_SIMPLE)
        RAID_OBJS += $(OBJ_DIR)/Share/Raid/Raid.o
    endif
endif
