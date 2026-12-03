# Check that this makefile is not being run directly
ifeq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should not be directly run)
endif

# desc: Configure project C compiler.
# name: CC
# values: *
# default: $(CC)

$(info CC=$(CC))

# Verification
ifeq ($(shell which $(CC)),)
$(error CC not found ($(CC))!)
else
$(info Found CC: $(shell which $(CC)))
endif
