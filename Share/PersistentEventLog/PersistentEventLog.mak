#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR += -IHost/Protocol/
INCLUDE_DIR += -IShare/PersistentEventLog/

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
PERSISTENT_EVENT_LOG_OBJS  =
PERSISTENT_EVENT_LOG_OBJS += $(OBJ_DIR)/Share/PersistentEventLog/PersistentEventLog.o

