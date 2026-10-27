# Check that this makefile is not being run directly
ifeq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should not be directly run)
endif

############
# .d <- .c #
############

# $(OUTDIR)/path/to/file.d <- $(CURDIR)/path/to/file.c
$(OUTDIR)/%.d : $(CURDIR)/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -M -E $< -o $@
	sed -i 's|.*.o[ ]*:|$(@:%.d=%.o) $@ :|g' $@
