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

test_all: run_mstd_algo_test
test_all: run_mstd_arr_test
test_all: run_mstd_bits_test
test_all: run_mstd_idlist_test
test_all: run_mstd_idlistq_test
test_all: run_mstd_ilist_test
test_all: run_mstd_islist_test
test_all: run_mstd_islistq_test
test_all: run_mstd_span_test
test_all: run_mstd_strview_test
test_all: run_mstd_view_test
