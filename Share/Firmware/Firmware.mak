# -----------------------------------------------------------------------------
#
# Copyright (c) 2016-2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode

INCLUDE_DIR  += -IShare
INCLUDE_DIR  += -IShare/Inc
INCLUDE_DIR  += -IShare/Lib
INCLUDE_DIR  += -IShare/Kernel
INCLUDE_DIR  += -IShare/Debug
INCLUDE_DIR  += -IShare/Timer
INCLUDE_DIR  += -IShare/SerialFlash
INCLUDE_DIR  += -IShare/ThermalThrottling

INCLUDE_DIR  += -IHal
INCLUDE_DIR  += -IHal/Inc
INCLUDE_DIR  += -IHal/MrvlGenLib

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
FIRMWARE_OBJS       =

FIRMWARE_OBJS      += $(OBJ_DIR)/Share/Firmware/FirmwareInformation.o
ifneq ($(filter $(_CPU_FUNC_), HOST_MAIN ADMIN_MAIN LUT_MAIN MEDIA_MAIN), )
FIRMWARE_OBJS      += $(OBJ_DIR)/Share/Firmware/FirmwareImage.o
FIRMWARE_OBJS      += $(OBJ_DIR)/Share/Firmware/Secure.o
endif
FIRMWARE_OBJS      += $(OBJ_DIR)/Share/Firmware/FirmwareConfig.o
