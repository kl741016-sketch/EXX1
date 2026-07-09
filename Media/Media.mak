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
MEDIA_INCLUDE_DIR  += -IMedia/Fcl/Mdl
MEDIA_INCLUDE_DIR  += -IMedia/Ipc
MEDIA_INCLUDE_DIR  += -IMedia/FclFio
MEDIA_INCLUDE_DIR  += -IMedia/MediaSsd
MEDIA_INCLUDE_DIR  += -IMedia/DRR
MEDIA_INCLUDE_DIR  += -IHal/Inc/
MEDIA_INCLUDE_DIR  += -IShare/InterProcess/
MEDIA_INCLUDE_DIR  += -IShare/Cache/
MEDIA_INCLUDE_DIR  += -IShare/Inc/
MEDIA_INCLUDE_DIR  += -IShare/Npd/
MEDIA_INCLUDE_DIR  += -IShare/ReadRetry/
MEDIA_INCLUDE_DIR  += -ITest/Taa/
MEDIA_INCLUDE_DIR  += -IShare/Raid/
MEDIA_INCLUDE_DIR  += -IShare/TraceLog/
MEDIA_INCLUDE_DIR  += -IShare/Raid/
#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
-include Media/Fcl/Fcl.mak
-include Media/FclFio/FclFio.mak
-include Media/MediaSsd/MediaSsd.mak
-include Media/DRR/DRR.mak
-include Share/Share.mak
-include Share/Cache/Cache.mak
-include Share/Npd/Npd.mak
-include Share/ReadRetry/ReadRetry.mak
-include Media/Ipc/MediaIpc.mak
-include Test/Taa/TestTaa.mak

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
MEDIA_OBJS   =

ifeq ($(_MEDIA_), MEDIA_DRAM)
    MEDIA_OBJS  += $(MEDIA_IPC_OBJS)
    MEDIA_OBJS  += $(MEDIA_FCLFIO_OBJS)
    MEDIA_OBJS  += $(CACHE_OBJS)
    MEDIA_OBJS  += $(MEDIA_SSD_OBJS)
else
    MEDIA_OBJS  += $(MEDIA_FCL_OBJS)
    MEDIA_OBJS  += $(MEDIA_IPC_OBJS)
    MEDIA_OBJS  += $(MEDIA_FCLFIO_OBJS)
    MEDIA_OBJS  += $(MEDIA_LWFQ_OBJS)
    MEDIA_OBJS  += $(MEDIA_DRR_OBJS)
    MEDIA_OBJS  += $(READRETRY_OBJS)
    MEDIA_OBJS  += $(NPD_OBJS)
    MEDIA_OBJS  += $(RU_OBJS)
    MEDIA_OBJS  += $(OBJ_DIR)/Media/MediaMain.o
    MEDIA_OBJS  += $(OBJ_DIR)/Media/MediaTest.o
    MEDIA_OBJS  += $(OBJ_DIR)/Media/MediaCalibration.o
    MEDIA_OBJS  += $(OBJ_DIR)/Media/Nand/NandPkg.o
    MEDIA_OBJS  += $(OBJ_DIR)/Media/PowerCreditCtrl.o

    MEDIA_OBJS  += $(MEDIA_SSD_OBJS)
ifeq ($(_NAND_VENDOR_), TSB)
    MEDIA_OBJS  += $(OBJ_DIR)/Media/Nand/Tsb/TSB_3D_TLC.o
    MEDIA_OBJS  += $(OBJ_DIR)/Media/Nand/Tsb/TSB_RRT.o
endif

MEDIA_OBJS  += $(OBJ_DIR)/Media/MediaUtil.o
MEDIA_OBJS  += $(CACHE_OBJS)

ifneq ($(_CPU_FUNC_), MEDIA_MAIN)
    MEDIA_OBJS  += $(OBJ_DIR)/Media/MediaWeak.o
endif

endif

MEDIA_OBJS  += $(OBJ_DIR)/Media/MediaMon.o

$(MEDIA_OBJS)   : INCLUDE_DIR += $(MEDIA_INCLUDE_DIR)
