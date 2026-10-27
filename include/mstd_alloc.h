#ifndef MSTD_ALLOC_H_INCLUDE_GUARD
#define MSTD_ALLOC_H_INCLUDE_GUARD

#include <stddef.h>

#ifndef _Nullable
#define _Nullable
#endif // _Nullable

#ifndef _Nonnull
#define _Nonnull
#endif // _Nonnull

#ifdef MSTD_MAKE_STATIC
#define MSTD_ALLOC_API static
#else
#define MSTD_ALLOC_API extern
#endif // MSTD_MAKE_STATIC

// https://web.archive.org/web/20150307090036/http://www.sgi.com/tech/stl/alloc.html

typedef void *(*mstd_alloc_alloc) (void *_Nullable resource, size_t align,
                                   size_t bytes_count);

typedef void (*mstd_alloc_free) (void *_Nullable ptr, void *_Nullable resource,
                                 size_t bytes_count_old);

typedef void *(*mstd_alloc_realloc) (void *_Nullable ptr,
                                     void *_Nullable resource,
                                     size_t bytes_count_old,
                                     size_t bytes_count_new);

struct mstd_alloc
{
    mstd_alloc_alloc _Nonnull alloc;
    mstd_alloc_free _Nonnull free;
    mstd_alloc_realloc _Nonnull realloc;
    void *_Nullable resource;
};
typedef struct mstd_alloc mstd_alloc;

#endif // MSTD_ALLOC_H_INCLUDE_GUARD
