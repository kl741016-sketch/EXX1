# -----------------------------------------------------------------------------
#
# Copyright (c) 2019-2020 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
include Share/Share.mak                # Build Share
include Host/Host.mak

ifeq  ($(_UNIT_TEST_),ENABLE)
include Test/Test.mak
endif

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
BUILD_OBJS +=

BUILD_OBJS += $(SHARE_OBJS)
BUILD_OBJS += $(HOST_OBJS)

ifeq  ($(_UNIT_TEST_),ENABLE)
BUILD_OBJS += $(TEST_OBJS)
endif
