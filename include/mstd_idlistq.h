#ifndef MSTD_IDLISTQ_H_INCLUDE_GUARD
#define MSTD_IDLISTQ_H_INCLUDE_GUARD

#include <stddef.h>

#ifndef _Nullable
#define _Nullable
#endif // _Nullable

#ifndef _Nonnull
#define _Nonnull
#endif // _Nonnull

#ifdef MSTD_MAKE_STATIC
#define MSTD_API static
#else
#define MSTD_API extern
#endif // MSTD_MAKE_STATIC

#undef MSTD_API

#endif // MSTD_IDLISTQ_H_INCLUDE_GUARD

#ifdef MSTD_IDLISTQ_IMPL

#include <assert.h>
#define MSTD_ASSERT(cond) assert (cond)

#ifdef MSTD_MAKE_STATIC
#define MSTD_API static
#else
#define MSTD_API extern
#endif // MSTD_MAKE_STATIC

#define MSTD_INTERNAL static inline

#define MSTD_ERROR_IF_TRUE(cond)                                              \
    if ((cond))                                                               \
        {                                                                     \
            return __LINE__;                                                  \
        }

MSTD_INTERNAL int
mstd_idlistq_head_check (const mstd_ilist_head *h)
{
    MSTD_ERROR_IF_TRUE (h == NULL);
    return 0;
}

MSTD_INTERNAL int
mstd_idlistq_node_check (const mstd_ilist_node *n)
{
    MSTD_ERROR_IF_TRUE (n == NULL);
    return 0;
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL
#undef MSTD_ERROR_IF_TRUE

#endif // MSTD_IDLISTQ_IMPL
