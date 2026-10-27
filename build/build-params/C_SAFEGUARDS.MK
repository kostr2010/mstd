# Check that this makefile is not being run directly
ifeq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should not be directly run)
endif

# desc: Enable or disable safety code instrumentation options like stack protection, hardened conditionals, etc for C code.
# name: C_SAFEGUARDS
# values: ON OFF
# default: ON

C_SAFEGUARDS_VALUES = ON OFF

# Load default value
ifeq ($(C_SAFEGUARDS),)
C_SAFEGUARDS = OFF
endif

$(info C_SAFEGUARDS=$(C_SAFEGUARDS))

define C_SAFEGUARDS_ON_CFLAGS
-fstack-protector-strong \
-fstack-clash-protection \
-fcf-protection=full
endef

ifeq ($(C_SAFEGUARDS),ON)
CFLAGS += $(C_SAFEGUARDS_ON_CFLAGS)
else ifeq ($(C_SAFEGUARDS),OFF)
# Do nothing
else
$(error Bad C_SAFEGUARDS value ($(C_SAFEGUARDS))! Expected one of $(C_SAFEGUARDS_VALUES))
endif
