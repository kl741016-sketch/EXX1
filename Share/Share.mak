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
INCLUDE_DIR  += -IShare/Lib/
INCLUDE_DIR  += -IShare/Kernel/
INCLUDE_DIR  += -IShare/Debug/
INCLUDE_DIR  += -IShare/Timer/
INCLUDE_DIR  += -IShare/Cpu/
INCLUDE_DIR  += -IShare/Mpu/
INCLUDE_DIR  += -IShare/Clock/
INCLUDE_DIR  += -IShare/SerialFlash/
INCLUDE_DIR  += -IShare/Dram/
INCLUDE_DIR  += -IShare/Ecc/
INCLUDE_DIR  += -IShare/Taa/
ifeq ($(_PLP_),INT)
INCLUDE_DIR  += -IShare/Plp/
endif
INCLUDE_DIR  += -IShare/Wdt/
INCLUDE_DIR  += -IHal/
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IHal/MrvlGenLib/
INCLUDE_DIR  += -IShare/Raid/
INCLUDE_DIR  += -IShare/SharedRegion/
INCLUDE_DIR  += -IShare/Ela/
INCLUDE_DIR  += -IShare/Tsensor/
INCLUDE_DIR  += -IShare/SyncAck/
INCLUDE_DIR  += -IShare/Cache/
INCLUDE_DIR  += -IShare/State/
INCLUDE_DIR  += -IShare/SysInfo/
INCLUDE_DIR  += -IShare/Temperature/
INCLUDE_DIR  += -IShare/Fio/
INCLUDE_DIR  += -IShare/BufMgr/
INCLUDE_DIR  += -IShare/CmdRel/
INCLUDE_DIR  += -IShare/Multichunk/
INCLUDE_DIR  += -IShare/Mcod/
INCLUDE_DIR  += -IShare/Ftl/
INCLUDE_DIR  += -IShare/Gc/
INCLUDE_DIR  += -IShare/DeviceProperty/
INCLUDE_DIR  += -IShare/ScreeningParameter/
INCLUDE_DIR  += -IShare/PersistentEventLog/
INCLUDE_DIR  += -IShare/ErrorInformationLog/
INCLUDE_DIR  += -IHost/Protocol/Nvme/Cmd/
INCLUDE_DIR  += -IHost/Protocol/Nvme/Cmd/Admin
INCLUDE_DIR  += -IShare/Purge/
INCLUDE_DIR  += -IShare/Acr
INCLUDE_DIR  += -IShare/IdlePowerDown
INCLUDE_DIR  += -IShare/WarmBoot
INCLUDE_DIR  += -IShare/DASBlinking
INCLUDE_DIR  += -IShare/UncTable/

ifeq ($(_FW_TYPE_), FW_AGING)
INCLUDE_DIR  += -IShare/Mst/
endif
INCLUDE_DIR  += -IShare/Npd/
INCLUDE_DIR  += -IShare/ReadRetry/
INCLUDE_DIR  += -IShare/WorkLoadLog/
INCLUDE_DIR  += -IShare/DebugDump/
INCLUDE_DIR  += -IShare/Svc
INCLUDE_DIR  += -IShare/Fde
INCLUDE_DIR  += -IShare/Telemetry/
INCLUDE_DIR  += -IShare/Tcg/

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------
include Share/Lib/Lib.mak                               # Build Kernel component
include Share/Boot/Boot.mak                             # Build Boot component
include Share/Clock/Clock.mak                           # Build Clock component
include Share/Mpu/Mpu.mak                               # Build MPU component
include Share/Cpu/Cpu.mak                               # Build CPU component
include Share/Kernel/Kernel.mak                         # Build Kernel component
include Share/Fiber/Share_Fiber.mak                     # Build Fiber
include Share/Timer/Timer.mak                           # Build Timer component
include Share/Uart/Uart.mak                             # Build Uart component
include Share/SerialFlash/SerialFlash.mak               # Build SerialFlash component
include Share/Debug/Debug.mak                           # Build Debug component
include Share/Monitor/Monitor.mak                       # Build Debug component
include Share/SharedVars/SharedVars.mak
include Share/InterProcess/InterProcess.mak             # Build IPC component
ifneq ($(filter $(_CPU_FUNC_), HOST_MAIN EXTRA_MAIN LUT_MAIN), )
include Share/Dram/Dram.mak                             # Build Dram component
endif
include Share/Ecc/MemoryEcc.mak                         # Build Ecc component
include Share/Taa/Taa.mak                               # Build Taa component
ifeq ($(_PLP_),INT)
include Share/Plp/Plp.mak                               # Build Plp component
endif
include Share/Wdt/Wdt.mak                               # Build Wdt component
include Share/Firmware/Firmware.mak                     # Build Firmware component
include Share/Xor/Xor.mak                               # Build Xor component
include Share/Raid/Raid.mak                             # Build Raid component
include Share/SharedRegion/SharedRegion.mak             # Build Shared Region component
include Share/Ela/Ela.mak                               # Build Ela component
include Share/Tsensor/Tsensor.mak                       # Build Tsensor component
include Share/State/State.mak                           # Build State Machine component
include Share/UncTable/UncTable.mak                     # Build Unc table component
include Share/SyncAck/SyncAck.mak                       # Build SyncAck component
include Share/SysInfo/SysInfo.mak                       # Build SysInfo component
include Share/Temperature/Temperature.mak               # Build Temperature component
include Share/Fio/Fio.mak                               # Build Fio component
include Share/BufMgr/BufMgr.mak                         # Buffer component
include Share/CmdRel/CmdRel.mak                         # CmdRelative component
include Share/Multichunk/Multichunk.mak                 # Build Multichunk component
include Share/DeviceProperty/DeviceProperty.mak         # Build DeviceProperty component
include Share/Npd/Npd.mak                               # Build NPD component
include Share/ReadRetry/ReadRetry.mak                   # Build Read Retry component
include Share/Ftl/Ftl.mak                               # Build FTL component
include Share/Mcod/Mcod.mak                             # Build Mcod component
include Share/I2cCmd/I2cCmd.mak                         # Build I2cCmdBuf component
include Share/ScreeningParameter/ScreeningParameter.mak # Build DeviceProperty component
include Share/PersistentEventLog/PersistentEventLog.mak # Build PersistentEventLog component
include Share/ErrorInformationLog/ErrorInformationLog.mak# Build ErrorInformationLog component
include Share/Purge/Purge.mak                           # Build Purge component
include Share/IdlePowerDown/IdlePowerDown.mak           # Build IdlePowerDown component
include Share/DAS/DAS.mak                               # Build DAS component
 
ifeq ($(_FW_TYPE_), FW_AGING)
include Share/Mst/Mst.mak
endif
include Share/Fde/Fde.mak                               # Build FDE
include Share/Tcg/Tcg.mak                               # Build TCG

ifneq ($(filter $(_CPU_FUNC_), HOST_MAIN LUT_MAIN BUFF_MAIN), )
include Share/Gc/Gc.mak                                 # Build Garbage collection component
include Share/Acr/Acr.mak                               # Build ACR component
endif

include Share/WarmBoot/WarmBoot.mak                     # Build ACR component
include Share/WorkLoadLog/WorkLoadLog.mak               # Build WorkLoadLog component
include Share/TraceLog/TraceLog.mak                     # Build TraceLog component
include Share/DebugDump/DebugDump.mak                   # Build DebugDump component
ifeq ($(_CPU_FUNC_), HOST_MAIN)
include Share/Svc/Svc.mak                               # Build SVC component
endif
ifneq ($(filter $(_CPU_FUNC_), HOST_MAIN ADMIN_MAIN), )
include Share/Telemetry/TeleInfo.mak                    # Build TeleInfo component
endif
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
SHARE_OBJS      =

SHARE_OBJS          += $(BOOT_OBJS)
SHARE_OBJS          += $(LIB_OBJS)
SHARE_OBJS          += $(CLOCK_OBJS)
SHARE_OBJS          += $(CPU_OBJS)
SHARE_OBJS          += $(MPU_OBJS)
SHARE_OBJS          += $(UART_OBJS)
SHARE_OBJS          += $(SPI_OBJS)
SHARE_OBJS          += $(DEBUG_OBJS)
ifneq ($(filter $(_CPU_FUNC_), HOST_MAIN EXTRA_MAIN LUT_MAIN), )
SHARE_OBJS          += $(DRAM_OBJS)
endif
SHARE_OBJS          += $(ECC_OBJS)
SHARE_OBJS          += $(XOR_OBJS)
SHARE_OBJS          += $(SHARED_REGION_OBJS)
SHARE_OBJS          += $(SHARED_VARIABLE_OBJS)
SHARE_OBJS          += $(ELA_OBJS)
# SHARE_OBJS          += $(SYNCACK_OBJS)
SHARE_OBJS          += $(UNC_OBJS)
SHARE_OBJS          += $(SYSINFO_OBJS)
SHARE_OBJS          += $(MULTICHUNK_OBJS)
SHARE_OBJS          += $(IDLEPOWERDOWN_OBJS)

ifeq ($(_PLP_),INT)
SHARE_OBJS          += $(PLP_OBJS)
endif
SHARE_OBJS          += $(FIBER_OBJS)

ifneq ($(filter $(_CPU_FUNC_), HOST_MAIN LUT_MAIN ADMIN_MAIN EXTRA_MAIN), )
SHARE_OBJS          += $(DP_OBJS)
endif
ifeq ($(_CPU_FUNC_), EXTRA_MAIN)
SHARE_OBJS          += $(TEMPERATURE_OBJS)
SHARE_OBJS          += $(TSENSOR_OBJS)
SHARE_OBJS          += $(DAS_OBJS)
SHARE_OBJS          += $(GPIO_OBJS)
endif
ifneq ($(CLUSTER_ID_EX),$(_CLUSTER_))
    SHARE_OBJS      += $(TIMER_OBJS)
    SHARE_OBJS      += $(KERNEL_OBJS)

    SHARE_OBJS      += $(WDT_OBJS)
# ------Cores specify functional share object start------
ifeq ($(_CPU_FUNC_), HOST_MAIN)
    SHARE_OBJS      += $(MONITOR_OBJS)
    SHARE_OBJS      += $(SVC_OBJS)
ifeq ($(_FW_TYPE_), FW_AGING)
    SHARE_OBJS      += $(MST_OBJS)
endif
endif

ifneq ($(filter $(_CPU_FUNC_), LUT_MAIN BUFF_MAIN), )
    SHARE_OBJS      += $(CMDREL_OBJS)
endif

ifneq ($(filter $(_CPU_FUNC_), HOST_MAIN LUT_MAIN BUFF_MAIN), )
    SHARE_OBJS      += $(GC_OBJS)
    SHARE_OBJS      += $(ACR_OBJS)
endif

ifneq ($(filter $(_CPU_FUNC_), DATA0_MAIN DATA1_MAIN LUT_MAIN BUFF_MAIN), )
    SHARE_OBJS      += $(TAA_OBJS)
    SHARE_OBJS      += $(FIO_OBJS)
    SHARE_OBJS      += $(FTL_OBJS)
    SHARE_OBJS      += $(BUFMGR_OBJS)
    SHARE_OBJS      += $(RAID_OBJS)
endif

ifneq ($(filter $(_CPU_FUNC_), HOST_MAIN DATA0_MAIN DATA1_MAIN LUT_MAIN), )
    SHARE_OBJS      += $(MCOD_OBJS)
endif

ifneq ($(filter $(_CPU_FUNC_), LUT_MAIN BUFF_MAIN MEDIA_MAIN MEDIA_PARA0 MEDIA_PARA1), )
    SHARE_OBJS      += $(NPD_OBJS)
endif

ifneq ($(filter $(_CPU_FUNC_), MEDIA_MAIN MEDIA_PARA0 MEDIA_PARA1), )
    SHARE_OBJS      += $(READRETRY_OBJS)
endif

# ------Cores specify functional share object end------
endif

#need to modify
ifeq ($(CLUSTER_ID_EX),$(_CLUSTER_))
    SHARE_OBJS          += $(I2CCMD_OBJS)
endif
SHARE_OBJS          += $(INTER_PROCESS_OBJS)
SHARE_OBJS          += $(FIRMWARE_OBJS)
SHARE_OBJS          += $(STATE_OBJS)
SHARE_OBJS          += $(PERSISTENT_EVENT_LOG_OBJS)
SHARE_OBJS          += $(ERROR_INFO_LOG_OBJS)
SHARE_OBJS          += $(PURGE_OBJS)
SHARE_OBJS          += $(TCG_OBJS)
SHARE_OBJS          += $(OBJ_DIR)/Share/Weak/ShareWeakFunctions.o
SHARE_OBJS          += $(WARMBOOT_OBJS)
SHARE_OBJS          += $(WORKLOADLOG_OBJS)
SHARE_OBJS          += $(TRACELOG_OBJS)
SHARE_OBJS          += $(DEBUGDUMP_OBJS)
SHARE_OBJS          += $(FDE_OBJS)
ifneq ($(filter $(_CPU_FUNC_), HOST_MAIN ADMIN_MAIN), )
SHARE_OBJS          += $(TELEINFO_OBJ)
endif