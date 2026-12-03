# Check that this makefile is not being run directly
ifeq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should not be directly run)
endif

# desc: Path to the output directory
# name: OUTDIR
# values: .*
# default: .out

# Load default value
ifeq ($(OUTDIR),)
OUTDIR = .out
endif

$(info OUTDIR=$(OUTDIR))
