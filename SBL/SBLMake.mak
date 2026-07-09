# **********************************************************
# (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
# Confidential.
# **********************************************************

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------
include SBL/Src/SBL_Main.mak                 # Build main
BUILD_OBJS += $(SBL_OBJS)

include Share/Loader_Share.mak               # Build Share
BUILD_OBJS += $(SHARE_OBJS)

include Media/Loader_Media.mak               # Build Media
BUILD_OBJS += $(MEDIA_OBJS)

include Share/Fio/Fio.mak
BUILD_OBJS += $(FIO_OBJS)

include Host/Protocol/Pcie/Host_Pcie.mak                # Build PCIe
BUILD_OBJS += $(HOST_PCIE_OBJS)
