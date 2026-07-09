#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition/
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode/
INCLUDE_DIR  += -IShare/Inc
INCLUDE_DIR  += -IShare/
INCLUDE_DIR  += -IShare/Fde/
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
FDE_OBJS  =
ifeq ($(_CPU_FUNC_), EXTRA_MAIN)
		FDE_OBJS  += $(OBJ_DIR)/Share/Fde/Fde.o
endif
