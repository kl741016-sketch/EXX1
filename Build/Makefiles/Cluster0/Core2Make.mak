
# -----------------------------------------------------------------------------
#
# Copyright (c) 2021-2021 SSSTC International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
include Share/Share.mak                 # Build Share


ifeq ($(_CPU_FUNC_), HOST_MAIN)
	include Host/Host.mak               # Build Host Core
else ifeq ($(_CPU_FUNC_), DATA1_MAIN)
	include Data/Data.mak       # Build Data1 Core
else ifeq ($(_CPU_FUNC_), MEDIA_MAIN)
	include Media/Media.mak             # Build Media Core
else ifeq ($(_CPU_FUNC_), LUT_MAIN)
	include Lut/LutMain.mak
else ifeq ($(_CPU_FUNC_), BUFF_MAIN)
	include Buffer/BufferMain.mak
else

endif

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
BUILD_OBJS += $(SHARE_OBJS)

ifeq ($(_CPU_FUNC_), HOST_MAIN)
	BUILD_OBJS += $(HOST_OBJS)
else ifeq ($(_CPU_FUNC_), DATA1_MAIN)
	BUILD_OBJS += $(DATA_OBJS)
else ifeq ($(_CPU_FUNC_), MEDIA_MAIN)
	BUILD_OBJS += $(MEDIA_OBJS)
else ifeq ($(_CPU_FUNC_), LUT_MAIN)
	BUILD_OBJS += $(LUT_OBJS)
else ifeq ($(_CPU_FUNC_), BUFF_MAIN)
	BUILD_OBJS += $(BUFF_OBJS)
else

endif
