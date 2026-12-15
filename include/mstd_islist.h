#ifndef MSTD_ISLIST_H_INCLUDE_GUARD
#define MSTD_ISLIST_H_INCLUDE_GUARD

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

// https://man.freebsd.org/cgi/man.cgi?query=queue&sektion=3
// https://github.com/freebsd/freebsd-src/blob/main/share/man/man3/queue.3
// https://github.com/freebsd/freebsd-src/blob/main/sys/sys/queue.h
// https://man7.org/linux/man-pages/man3/circleq.3.html
// https://man7.org/linux/man-pages/man3/tailq.3.html
// https://man7.org/linux/man-pages/man3/list.3.html
// https://man7.org/linux/man-pages/man3/stailq.3.html
// https://man7.org/linux/man-pages/man3/slist.3.html
// https://man7.org/linux/man-pages/man7/queue.7.html
// https://codebrowser.dev/glibc/glibc/misc/sys/queue.h.html
// https://www.kernel.org/doc/html/latest/core-api/list.html
// https://learn.microsoft.com/en-us/windows-hardware/drivers/kernel/singly-and-doubly-linked-lists

struct mstd_islist_node
{
    mstd_islist_node *next;
};
typedef struct mstd_islist_node mstd_islist_node;

struct mstd_islist_head
{
    mstd_islist_node *begin;
    mstd_islist_node **end;
};
typedef struct mstd_islist_head mstd_islist_head;

#undef MSTD_API

#endif // MSTD_ISLIST_H_INCLUDE_GUARD

#ifdef MSTD_ISLIST_IMPL

#include <assert.h>
#define MSTD_ASSERT(cond) assert (cond)

#include <string.h>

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
mstd_ISLIST_node_check (const mstd_ilist_node *n)
{
    return 0;
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL
#undef MSTD_ERROR_IF_TRUE

#endif // MSTD_ISLIST_IMPL
