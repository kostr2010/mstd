#ifndef UTIL_CUSTOM_ALLOCATORS_H
#define UTIL_CUSTOM_ALLOCATORS_H

#include "include/mstd_alloc.h"
#include "include/mstd_macro.h"

#include <stdlib.h>

static void *
stdlib_alloc (void *resource, size_t bytes_align, size_t bytes_count)
{
    MSTD_MACRO_UNUSED_VAR (resource);
    MSTD_MACRO_UNUSED_VAR (bytes_align);

    return malloc (bytes_count);
}

static void
stdlib_free (void *ptr, void *resource, size_t bytes_count_old)
{
    MSTD_MACRO_UNUSED_VAR (resource);
    MSTD_MACRO_UNUSED_VAR (bytes_count_old);

    free (ptr);
}

static void *
stdlib_realloc (void *ptr, void *resource, size_t bytes_count_old,
                size_t bytes_count_new)
{
    MSTD_MACRO_UNUSED_VAR (resource);
    MSTD_MACRO_UNUSED_VAR (bytes_count_old);

    return realloc (ptr, bytes_count_new);
}

mstd_alloc stdlib_alloc_new (void);

mstd_alloc
stdlib_alloc_new (void)
{
    return (mstd_alloc){
        .alloc = stdlib_alloc,
        .free = stdlib_free,
        .realloc = stdlib_realloc,
        .resource = NULL,
    };
}

#endif // UTIL_CUSTOM_ALLOCATORS_H
