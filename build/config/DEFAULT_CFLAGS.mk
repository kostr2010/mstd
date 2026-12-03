# Check that this makefile is not being run directly
ifeq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should not be directly run)
endif

# desc: Default C compilation flags
# name: DEFAULT_CFLAGS
# NOTE: possibly re-introduce -Wpadded

define DEFAULT_CFLAGS
-I $(CURDIR) \
-std=c11 \
-Wpedantic \
-pedantic-errors \
-Wall \
-Wextra \
-Werror \
-Wdouble-promotion \
-Wformat=2 \
-Wformat-nonliteral \
-Wformat-security \
-Wnull-dereference \
-Wimplicit-fallthrough \
-Wshift-negative-value \
-Wshift-overflow \
-Wunused \
-Wunused-parameter \
-Wunused-result \
-Wunused-const-variable \
-Wuninitialized \
-fstrict-aliasing \
-Wconversion \
-Warray-bounds \
-Wincompatible-pointer-types \
-Wint-conversion \
-Wdiv-by-zero \
-Wswitch-default \
-Wfloat-equal \
-Wshadow \
-Wundef \
-Wbad-function-cast \
-Wcast-align \
-Wcast-function-type \
-Wwrite-strings \
-Wconversion \
-Wenum-conversion \
-Wlogical-not-parentheses \
-Wstrict-prototypes \
-Wold-style-definition \
-Wmissing-prototypes \
-Wmissing-declarations \
-Wredundant-decls \
-Winline \
-Winvalid-pch \
-Wcast-qual
endef

ifeq ($(CC),clang)
	DEFAULT_CFLAGS += -Wstring-plus-int
	DEFAULT_CFLAGS += -Walloca
	DEFAULT_CFLAGS += -Wignored-qualifiers
	DEFAULT_CFLAGS += -Wzero-length-array
	DEFAULT_CFLAGS += -Wlong-long
else
	DEFAULT_CFLAGS += -Wformat-overflow=2
	DEFAULT_CFLAGS += -Wformat-signedness
	DEFAULT_CFLAGS += -Wformat-truncation=2
	DEFAULT_CFLAGS += -Wmaybe-uninitialized
	DEFAULT_CFLAGS += -Wstrict-aliasing=3
	DEFAULT_CFLAGS += -Wstringop-overflow
	DEFAULT_CFLAGS += -Walloc-zero
	DEFAULT_CFLAGS += -Wattribute-alias
	DEFAULT_CFLAGS += -Wduplicated-branches
	DEFAULT_CFLAGS += -Wduplicated-cond
	DEFAULT_CFLAGS += -Wdiscarded-qualifiers
	DEFAULT_CFLAGS += -Wdiscarded-array-qualifiers
	DEFAULT_CFLAGS += -Wzero-length-bounds
	DEFAULT_CFLAGS += -Wunsafe-loop-optimizations
	DEFAULT_CFLAGS += -Wjump-misses-init
	DEFAULT_CFLAGS += -Wlogical-op
	DEFAULT_CFLAGS += -Wunsuffixed-float-constants
endif

CFLAGS = $(DEFAULT_CFLAGS)
