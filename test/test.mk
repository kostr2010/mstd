# Check that this makefile is not being run directly
ifeq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should not be directly run)
endif

# Canary testing
# For each include/*.h file create canary files and test that they compile
HEADER_FILES=$(wildcard $(CURDIR)/include/*.h)

$(OUTDIR)/canaries/%.canary.c: $(CURDIR)/include/%.h $(CURDIR)/test/scripts/gen_canary_test.sh
	$(CURDIR)/test/scripts/gen_canary_test.sh $* $(OUTDIR)

run_%_canary_test: $(OUTDIR)/canaries/%.canary.c
	$(CC) $(CFLAGS) -c -o /dev/null $< -D CANARY_0
	$(CC) $(CFLAGS) -c -o /dev/null $< -D CANARY_1
	$(CC) $(CFLAGS) -c -o /dev/null $< -D CANARY_2
	$(CC) $(CFLAGS) -c -o /dev/null $< -D CANARY_3

CANARY_TEST_TARGETS=$(HEADER_FILES:$(CURDIR)/include/%.h=run_%_canary_test)

# Regular tests
# Each test/*.test.c file is automatically compiled and executed
TEST_FILES=$(wildcard $(CURDIR)/test/*.test.c)
TEST_DEPS=$(TEST_FILES:$(CURDIR)/%.c=$(OUTDIR)/%.d)
include $(wildcard $(TEST_DEPS))

$(OUTDIR)/%_test: $(OUTDIR)/test/%.test.o
	$(CC) $(CFLAGS) -o $@ $<

run_%_test: $(OUTDIR)/%_test
	$<

TEST_TARGETS=$(TEST_FILES:$(CURDIR)/test/%.test.c=run_%_test)

test_all: $(CANARY_TEST_TARGETS) $(TEST_TARGETS) 
