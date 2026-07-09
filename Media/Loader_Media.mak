# -----------------------------------------------------------------------------
#
# Copyright (c) 2020 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
MEDIA_INCLUDE_DIR  += -IMedia/Fcl
MEDIA_INCLUDE_DIR  += -IMedia/Nand
MEDIA_INCLUDE_DIR  += -IMedia/Nand/Tsb
MEDIA_INCLUDE_DIR  += -IMedia/Nand/Micron
MEDIA_INCLUDE_DIR  += -IMedia/Fcl/Mdl
MEDIA_INCLUDE_DIR  += -IMedia/Ipc
MEDIA_INCLUDE_DIR  += -IMedia/FclFio
MEDIA_INCLUDE_DIR  += -IMedia/MediaSsd
MEDIA_INCLUDE_DIR  += -IHal/Inc/
MEDIA_INCLUDE_DIR  += -IShare/InterProcess/
MEDIA_INCLUDE_DIR  += -IShare/Cache/
MEDIA_INCLUDE_DIR  += -IShare/Inc/
MEDIA_INCLUDE_DIR  += -IShare/Raid/
MEDIA_INCLUDE_DIR  += -ITest/Taa/
MEDIA_INCLUDE_DIR  += -IShare/Raid/
#MEDIA_INCLUDE_DIR  += -IShare/ReadRetry/

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
-include Media/Fcl/Fcl.mak
-include Media/FclFio/FclFio.mak
# -include Share/Share.mak
-include Media/MediaSsd/MediaSsd.mak
-include Share/Cache/Cache.mak
#-include Share/ReadRetry/ReadRetry.mak
-include Media/Ipc/MediaIpc.mak
-include Test/Taa/TestTaa.mak

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
MEDIA_OBJS   =

ifeq ($(_MEDIA_), MEDIA_NAND)
MEDIA_OBJS  += $(MEDIA_FCL_OBJS)
MEDIA_OBJS  += $(MEDIA_FCLFIO_OBJS)
#MEDIA_OBJS  += $(READRETRY_OBJS)
MEDIA_OBJS  += $(OBJ_DIR)/Media/MediaMain.o
MEDIA_OBJS  += $(OBJ_DIR)/Media/MediaTest.o
MEDIA_OBJS  += $(OBJ_DIR)/Media/Nand/NandPkg.o
MEDIA_OBJS  += $(OBJ_DIR)/Media/PowerCreditCtrl.o

ifeq ($(_NAND_VENDOR_), TSB)
    MEDIA_OBJS  += $(OBJ_DIR)/Media/Nand/Tsb/TSB_3D_TLC.o
    MEDIA_OBJS  += $(OBJ_DIR)/Media/Nand/Tsb/TSB_RRT.o
endif

MEDIA_OBJS  += $(MEDIA_SSD_OBJS)
MEDIA_OBJS  += $(OBJ_DIR)/Media/MediaUtil.o
# MEDIA_OBJS  += $(CACHE_OBJS)
# MEDIA_OBJS  += $(OBJ_DIR)/Media/MediaMon.o
endif

$(MEDIA_OBJS)   : INCLUDE_DIR += $(MEDIA_INCLUDE_DIR)
