# Check that this makefile is not being run directly
ifeq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should not be directly run)
endif

############
# .o <- .c #
############

# $(OUTDIR)/path/to/file.o <- $(CURDIR)/path/to/file.c
$(OUTDIR)/%.o : $(CURDIR)/%.c $(OUTDIR)/%.d
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -fPIC -c -o $@ $<
