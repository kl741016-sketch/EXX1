# -----------------------------------------------------------------------------
#
# Copyright (c) 2021 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition/
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode/

INCLUDE_DIR  += -I$(HAL_DIR)/
INCLUDE_DIR  += -I$(HAL_DIR)/Inc/
INCLUDE_DIR  += -I$(HAL_DIR)/MrvlGenLib/

INCLUDE_DIR  += -IShare/Inc/
INCLUDE_DIR  += -IShare/Lib/
INCLUDE_DIR  += -IShare/Cpu/
INCLUDE_DIR  += -IShare/Clock/
INCLUDE_DIR  += -IShare/Mpu/
INCLUDE_DIR  += -IShare/Debug/
INCLUDE_DIR  += -IShare/Dram/
INCLUDE_DIR  += -IShare/Ecc/
INCLUDE_DIR  += -IShare/SerialFlash/
INCLUDE_DIR  += -IShare/Firmware/
INCLUDE_DIR  += -IMedia/
INCLUDE_DIR  += -IMedia/Nand/
INCLUDE_DIR  += -IMedia/Nand/Tsb
INCLUDE_DIR  += -IMedia/Fcl/
INCLUDE_DIR  += -IMedia/FclFio
INCLUDE_DIR  += -IMedia/Fcl/FclLib/
INCLUDE_DIR  += -IShare/UncTable/
ifdef MBIST
INCLUDE_DIR  += -IShare/Mbist/
endif
ifeq ($(_LOADER_), SBL)
INCLUDE_DIR  += -IShare/SysInfo/
INCLUDE_DIR  += -IShare/Cache/
INCLUDE_DIR  += -IShare/DeviceProperty/
INCLUDE_DIR  += -IShare/ReadRetry/
endif
ifeq ($(_FW_TYPE_), FW_MAF)
INCLUDE_DIR  += -IShare/Plp/
INCLUDE_DIR  += -IShare/Mst/
endif
# ifeq ($(_LOADER_), IceLoader)
# INCLUDE_DIR  += -IShare/DeviceProperty/
# endif
INCLUDE_DIR  += -IShare/DebugDump/
INCLUDE_DIR  += -IShare/Telemetry/
#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------
include Share/Lib/Loader_Lib.mak                # Build Kernel component
include Share/Cpu/Cpu.mak                       # Build CPU component
include Share/Clock/Clock.mak                   # Build Clock component
include Share/Mpu/Mpu.mak                       # Build MPU component
include Share/Uart/Uart.mak                     # Build Uart component
include Share/Debug/Loader_Debug.mak            # Build Debug component
include Share/Monitor/Monitor.mak               # Build Monitor component
include Share/Firmware/Firmware.mak             # Build Firmware component
include Share/Dram/Dram.mak                     # Build Dram component
include Share/Ecc/MemoryEcc.mak                 # Build Ecc component
include Share/SerialFlash/SerialFlash.mak       # Build SerialFlash component
include Share/SharedVars/SharedVars.mak
include Share/Loader/Loader.mak
include Share/I2cCmd/I2cCmd.mak                 # Build I2cCmdBuf component
include Share/Tcg/Tcg.mak

ifdef MBIST
include Share/Mbist/Mbist.mak                   # Build MBIST component
endif
ifeq ($(_LOADER_), SBL)
include Share/SysInfo/SysInfo.mak               # Build SysInfo component
include Share/Cache/Cache.mak
include Share/DeviceProperty/DeviceProperty.mak
include Share/ReadRetry/ReadRetry.mak           # Build Read Retry component
endif
ifeq ($(_FW_TYPE_), FW_MAF)
include Share/Plp/Plp.mak                       # Build Plp component
include Share/Mst/Mst.mak
endif
include Share/DebugDump/DebugDump.mak           # Build WorkLoadLog component
include Share/TraceLog/TraceLog.mak             # Build TraceLog component
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
SHARE_OBJS      =

SHARE_OBJS      += $(LIB_OBJS)
SHARE_OBJS      += $(CPU_OBJS)
SHARE_OBJS      += $(CLOCK_OBJS)
SHARE_OBJS      += $(UART_OBJS)
SHARE_OBJS      += $(DEBUG_OBJS)
SHARE_OBJS      += $(FIRMWARE_OBJS)
SHARE_OBJS      += $(LOADER_OBJS)
SHARE_OBJS      += $(DRAM_OBJS)
SHARE_OBJS      += $(ECC_OBJS)
SHARE_OBJS      += $(SPI_OBJS)
SHARE_OBJS      += $(SHARED_VARIABLE_OBJS)
SHARE_OBJS      += $(I2CCMD_OBJS)
SHARE_OBJS      += $(DEBUGDUMP_OBJS)
SHARE_OBJS	    += $(TRACELOG_OBJS)
ifdef MBIST
SHARE_OBJS      += $(MBIST_OBJS)
endif
ifeq ($(_LOADER_), SBL)
SHARE_OBJS      += $(SYSINFO_OBJS)
SHARE_OBJS      += $(CACHE_OBJS)
SHARE_OBJS      += $(DP_OBJS)
SHARE_OBJS      += $(READRETRY_OBJS)
endif
ifeq ($(_FW_TYPE_), FW_MAF)
SHARE_OBJS      += $(PLP_OBJS)
SHARE_OBJS      += $(MST_OBJS)
endif
