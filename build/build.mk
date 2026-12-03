# Check that this makefile is not being run directly
ifeq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should not be directly run)
endif

# Initialize default values
CONFIG = $(wildcard $(CURDIR)/build/config/*.mk)
include $(CONFIG)

# Read toolchain for the build
BUILD_TOOLS = $(wildcard $(CURDIR)/build/build-tools/*.mk)
include $(BUILD_TOOLS)

# Adjust based on build parameters
BUILD_PARAMS = $(wildcard $(CURDIR)/build/build-params/*.mk)
include $(BUILD_PARAMS)

# Load build rules
BUILD_RULES = $(wildcard $(CURDIR)/build/build-rules/*.mk)
include $(BUILD_RULES)
