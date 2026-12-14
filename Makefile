# Check that this makefile is root
ifneq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should be the root makefile)
endif

# Warn about unset variables
MAKEFLAGS += --warn-undefined-variables

# Load build config and read all build values from it
BUILD_CONFIG = $(CURDIR)/build.config
ifneq (,$(wildcard $(BUILD_CONFIG)))
$(info Found build.config)
include $(BUILD_CONFIG)
endif

# Keep intermediate files
.SECONDARY:

include $(CURDIR)/build/build.mk

include $(CURDIR)/test/test.mk

clean:
	rm -rf $(OUTDIR)

.PHONY : clean
