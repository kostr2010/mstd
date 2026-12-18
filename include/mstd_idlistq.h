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

// https://man.freebsd.org/cgi/man.cgi?query=queue&sektion=3
// https://github.com/freebsd/freebsd-src/blob/main/share/man/man3/queue.3
// https://github.com/freebsd/freebsd-src/blob/main/sys/sys/queue.h
// https://man7.org/linux/man-pages/man3/circleq.3.html
// https://man7.org/linux/man-pages/man3/tailq.3.html
// https://man7.org/linux/man-pages/man3/list.3.html
// https://man7.org/linux/man-pages/man3/stailq.3.html
// https://man7.org/linux/man-pages/man7/queue.7.html
// https://codebrowser.dev/glibc/glibc/misc/sys/queue.h.html
// https://www.kernel.org/doc/html/latest/core-api/list.html
// https://learn.microsoft.com/en-us/windows-hardware/drivers/kernel/singly-and-doubly-linked-lists

// mstd_i(ntrusive)d(oubly-linked)listq(ueue)
// Doubly-linked list; With back-reference;
// Based on the:
// - https://man7.org/linux/man-pages/man3/tailq.3.html
// - https://github.com/freebsd/freebsd-src/blob/main/sys/sys/queue.h
// - https://github.com/openbsd/src/blob/master/sys/sys/queue.h
// Disadvantages:
// - Additional conditional expressions on push_front, push_after etc.
// - mstd_idlistq_head IS NOT COPYABLE due to pointers to the end and front.
// Advantages:
// - O(1) push_back, back, concat etc.
// Use when:
// - LRU cache
// - General purpose list

// TODO: unify with the other lists the signature of the non-modifying API
// either we should receive const pointer or value. but for *q lists we can not
// just copy in the most common case -- empty list, it will not pass the header
// check

struct mstd_idlistq_node;
typedef struct mstd_idlistq_node mstd_idlistq_node;
struct mstd_idlistq_node
{
    mstd_idlistq_node *next;
    mstd_idlistq_node **prev;
};

struct mstd_idlistq_head
{
    mstd_idlistq_node *front;
    mstd_idlistq_node **end;
};
typedef struct mstd_idlistq_head mstd_idlistq_head;

/**
 * @brief Cast pointer to the list node to it's wrapping struct;
 * `node_ptr` is the pointer to the list node;
 * `T` is the type of the struct that wraps the list node;
 * `prop` is the name of the field of the list node in the wrapping struct;
 */
#define mstd_idlist_node_deref(node_ptr, T, prop)                             \
    ((T *)((void *)((char *)(node_ptr) - offsetof (T, prop))))
#define mstd_idlist_node_deref_const(node_ptr, T, prop)                       \
    ((const T *)((const void *)((const char *)(node_ptr)                      \
                                - offsetof (T, prop))))

/**
 * @brief Initialize empty list at adress `lst`;
 * Overrides any data previously held by `lst`;
 */
MSTD_API void mstd_idlistq_init (mstd_idlistq_head *_Nonnull lst);

#undef MSTD_API

#endif // MSTD_IDLISTQ_H_INCLUDE_GUARD

#define MSTD_IDLISTQ_IMPL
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
mstd_idlistq_node_check (const mstd_idlistq_node *n)
{
    MSTD_ERROR_IF_TRUE (n == NULL);
    MSTD_ERROR_IF_TRUE ((n->next != NULL) && (n->next->prev != &(n->next)));
    MSTD_ERROR_IF_TRUE (n->prev == NULL);
    MSTD_ERROR_IF_TRUE (*(n->prev) != n);

    return 0;
}

MSTD_INTERNAL int
mstd_idlistq_head_check (const mstd_idlistq_head *h)
{
    MSTD_ERROR_IF_TRUE (h == NULL);
    MSTD_ERROR_IF_TRUE (h->end == NULL);
    MSTD_ERROR_IF_TRUE (*(h->end) != NULL);
    MSTD_ERROR_IF_TRUE ((h->front == NULL) && (h->end != &h->front));
    MSTD_ERROR_IF_TRUE ((h->front != NULL)
                        && (mstd_idlist_node_check (h->front) != 0));
    return 0;
}

MSTD_API void
mstd_idlistq_init (mstd_idlistq_head *_Nonnull lst)
{
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL
#undef MSTD_ERROR_IF_TRUE

#endif // MSTD_IDLISTQ_IMPL
