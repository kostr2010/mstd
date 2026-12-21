# Check that this makefile is not being run directly
ifeq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should not be directly run)
endif

TEST_FILES=$(wildcard $(CURDIR)/test/*.test.c)
TEST_DEPS=$(TEST_FILES:$(CURDIR)/%.c=$(OUTDIR)/%.d)
include $(wildcard $(TEST_DEPS))

$(OUTDIR)/%_test: $(OUTDIR)/test/%.test.o
	$(CC) $(CFLAGS) -o $@ $<

run_%_test : $(OUTDIR)/%_test
	$(info )
	$<

TEST_TARGETS=$(TEST_FILES:$(CURDIR)/test/%.test.c=run_%_test)

test_all: $(TEST_TARGETS)
