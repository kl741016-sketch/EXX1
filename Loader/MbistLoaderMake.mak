# -----------------------------------------------------------------------------
#
# Copyright (c) 2000-2018 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Create Variable For MBIST
#------------------------------------------------------------------------------
MBIST = y

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------
include Loader/Src/Loader_Main.mak                 # Build main
BUILD_OBJS += $(MAIN_OBJS)

include Share/Loader_Share.mak                     # Build Share
BUILD_OBJS += $(SHARE_OBJS)

