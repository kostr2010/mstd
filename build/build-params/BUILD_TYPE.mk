# Check that this makefile is not being run directly
ifeq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should not be directly run)
endif

# desc: Configure project build type.
# name: BUILD_TYPE
# values: RELEASE DEBUG
# default: RELEASE

BUILD_TYPE_VALUES = RELEASE DEBUG

# Load default value
ifeq ($(BUILD_TYPE),)
BUILD_TYPE = RELEASE
endif

$(info BUILD_TYPE=$(BUILD_TYPE))

define BUILD_TYPE_RELEASE_CFLAGS
-O3
endef

define BUILD_TYPE_DEBUG_CFLAGS
-g \
-O0
endef

ifeq ($(BUILD_TYPE),RELEASE)
CFLAGS += $(BUILD_TYPE_RELEASE_CFLAGS)
else ifeq ($(BUILD_TYPE),DEBUG)
CFLAGS += $(BUILD_TYPE_DEBUG_CFLAGS)
else
$(error Bad BUILD_TYPE value ($(BUILD_TYPE))! Expected one of $(BUILD_TYPE_VALUES))
endif
