# Check that this makefile is not being run directly
ifeq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should not be directly run)
endif

# Verify that OUTDIR is set
ifeq ($(OUTDIR),)
$(error OUTDIR not set!)
else
$(info OUTDIR=$(OUTDIR))
endif

# Read toolchain for the build
TOOLCHAINS = $(wildcard $(CURDIR)/build/toolchains/*.mk)
include $(TOOLCHAINS)

# Initialize default values
DEFAULTS = $(wildcard $(CURDIR)/build/defaults/*.mk)
include $(DEFAULTS)

# Adjust based on build parameters
BUILD_PARAMS = $(wildcard $(CURDIR)/build/build-params/*.mk)
include $(BUILD_PARAMS)

# Load build rules
BUILD_RULES = $(wildcard $(CURDIR)/build/build-rules/*.mk)
include $(BUILD_RULES)
