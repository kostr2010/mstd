#ifndef UTIL_CUSTOM_ALLOCATORS_H
#define UTIL_CUSTOM_ALLOCATORS_H

#include "include/mstd_alloc.h"

#include <assert.h>
#include <stdlib.h>

struct tracking_resource
{
    size_t allocated;
};
typedef struct tracking_resource tracking_resource;

static void *
tracking_alloc (void *resource, size_t bytes_align, size_t bytes_count)
{
    MSTD_MACRO_UNUSED_VAR (bytes_align);
    assert (resource);

    tracking_resource *r = (tracking_resource *)(resource);
    r->allocated += bytes_count;
    return malloc (bytes_count);
}

static void
tracking_free (void *ptr, void *resource, size_t bytes_count_old)
{
    assert (ptr);
    assert (resource);

    tracking_resource *r = (tracking_resource *)(resource);
    assert (r->allocated >= bytes_count_old);
    r->allocated -= bytes_count_old;
    free (ptr);
}

static void *
tracking_realloc (void *ptr, void *resource, size_t bytes_count_old,
                  size_t bytes_count_new)
{
    assert (ptr);
    assert (resource);

    tracking_resource *r = (tracking_resource *)(resource);
    r->allocated += bytes_count_new;
    r->allocated -= bytes_count_old;
    return realloc (ptr, bytes_count_new);
}

static mstd_alloc
tracking_alloc_new (tracking_resource *resource)
{
    assert (resource);

    return (mstd_alloc){
        .alloc = tracking_alloc,
        .free = tracking_free,
        .realloc = tracking_realloc,
        .resource = resource,
    };
}

#endif // UTIL_CUSTOM_ALLOCATORS_H
