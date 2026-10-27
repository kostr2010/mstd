# Check that this makefile is not being run directly
ifeq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should not be directly run)
endif

# desc: Enable certain sanitizers for C code.
# name: C_SANITIZERS
# values: NONE ASAN TSAN UBSAN
# default: NONE

C_SANITIZERS_VALUES = NONE ASAN TSAN UBSAN

# Load default value
ifeq ($(C_SANITIZERS),)
C_SANITIZERS = NONE
endif

$(info C_SANITIZERS=$(C_SANITIZERS))

# Sanitizers. Adress sanitizer
# NOTE: Incompatible with C_SANITIZERS_TSAN_CFLAGS
# NOTE: Requires ASAN_OPTIONS="detect_invalid_pointer_pairs=2"
define C_SANITIZERS_ASAN_CFLAGS
-fsanitize=address \
-fsanitize-address-use-after-scope \
-fsanitize=pointer-compare \
-fsanitize=pointer-subtract \
-fsanitize=leak
endef

# Sanitizers. Thread sanitizer
# NOTE: Incompatible with the C_SANITIZERS_ASAN_CFLAGS
define C_SANITIZERS_TSAN_CFLAGS
-fsanitize=thread
endef

# Sanitizers. Undefined behaviour sanitizer
define C_SANITIZERS_UBSAN_CFLAGS
-fsanitize=undefined \
-fsanitize=shift \
-fsanitize=shift-exponent \
-fsanitize=shift-base \
-fsanitize=integer-divide-by-zero \
-fsanitize=unreachable \
-fsanitize=vla-bound \
-fsanitize=null \
-fsanitize=signed-integer-overflow \
-fsanitize=bounds \
-fsanitize=alignment \
-fsanitize=object-size \
-fsanitize=float-divide-by-zero \
-fsanitize=float-cast-overflow \
-fsanitize=nonnull-attribute \
-fsanitize=returns-nonnull-attribute \
-fsanitize=bool \
-fsanitize=enum \
-fsanitize=vptr \
-fsanitize=pointer-overflow \
-fsanitize=builtin
endef

ifeq ($(CC),gcc)
C_SANITIZERS_UBSAN_CFLAGS += -fsanitize=bounds-strict
endif

ifeq ($(C_SANITIZERS),ASAN)
CFLAGS += $(C_SANITIZERS_ASAN_CFLAGS)
else ifeq ($(C_SANITIZERS),TSAN)
CFLAGS += $(C_SANITIZERS_TSAN_CFLAGS)
else ifeq ($(C_SANITIZERS),UBSAN)
CFLAGS += $(C_SANITIZERS_UBSAN_CFLAGS)
else ifeq ($(C_SANITIZERS),NONE)
# Do nothing
else
$(error Bad C_SANITIZERS value ($(C_SANITIZERS))! Expected one of $(C_SANITIZERS_VALUES))
endif
