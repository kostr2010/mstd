#ifndef MSTD_ISLISTQ_H_INCLUDE_GUARD
#define MSTD_ISLISTQ_H_INCLUDE_GUARD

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

// Singly-linked list; With back-reference;
// Based on the:
// - https://man7.org/linux/man-pages/man3/stailq.3.html
// - https://github.com/freebsd/freebsd-src/blob/main/sys/sys/queue.h
// Disadvantages:
// - Additional conditional expressions on push_front, push_after etc.
// Advantages:
// - O(1) push_back, back, concat
// Use when:
// - FIFO queue

struct mstd_islistq_node
{
    mstd_islistq_node *next;
};
typedef struct mstd_islistq_node mstd_islistq_node;

struct mstd_islistq_head
{
    mstd_islistq_node *front;
    mstd_islistq_node **end;
};
typedef struct mstd_islistq_head mstd_islistq_head;

/**
 * @brief Cast pointer to the list node to it's wrapping struct;
 * `node_ptr` is the pointer to the list node;
 * `T` is the type of the struct that wraps the list node;
 * `prop` is the name of the field of the list node in the wrapping struct;
 */
#define mstd_islistq_node_deref(node_ptr, T, prop)                            \
    ((T *)((void *)((char *)node_ptr - offsetof (T, prop))))
#define mstd_islistq_node_deref_const(node_ptr, T, prop)                      \
    ((const T *)((const void *)((const char *)node_ptr - offsetof (T, prop))))

MSTD_API void mstd_islistq_init (mstd_islistq_head *_Nonnull h);

MSTD_API void mstd_islistq_push_front (mstd_islistq_head *_Nonnull h,
                                       mstd_islistq_node *_Nonnull n);
MSTD_API mstd_islistq_node *
mstd_islistq_pop_front (mstd_islistq_head *_Nonnull h);

MSTD_API void mstd_islistq_push_back (mstd_islistq_head *_Nonnull h,
                                      mstd_islistq_node *_Nonnull n);

MSTD_API void mstd_islistq_push_after (mstd_islistq_head *_Nonnull h,
                                       mstd_islistq_node *_Nonnull before,
                                       mstd_islistq_node *_Nonnull after);
MSTD_API mstd_islistq_node *
mstd_islistq_pop_after (mstd_islistq_head *_Nonnull h,
                        mstd_islistq_node *_Nonnull n);

MSTD_API void mstd_islistq_concat (mstd_islistq_head *_Nonnull l,
                                   mstd_islistq_head *_Nonnull r);

MSTD_API _Bool mstd_islistq_is_empty (mstd_islistq_head h);
MSTD_API _Bool mstd_islist_is_back (mstd_islistq_node n);

MSTD_API mstd_islistq_node *mstd_islistq_front (mstd_islistq_head *_Nonnull h);
MSTD_API const mstd_islistq_node *
mstd_islistq_front_const (const mstd_islistq_head *_Nonnull h);

MSTD_API mstd_islistq_node *mstd_islistq_back (mstd_islistq_head *_Nonnull h);
MSTD_API const mstd_islistq_node *
mstd_islistq_back_const (const mstd_islistq_head *_Nonnull h);

MSTD_API mstd_islistq_node *mstd_islistq_next (mstd_islistq_node *_Nonnull n);
MSTD_API const mstd_islistq_node *
mstd_islistq_next_const (const mstd_islistq_node *_Nonnull n);

#undef MSTD_API

#endif // MSTD_ISLISTQ_H_INCLUDE_GUARD

#ifdef MSTD_ISLISTQ_IMPL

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
mstd_islistq_head_check (const mstd_islistq_head *h)
{
    MSTD_ERROR_IF_TRUE (h == NULL);
    MSTD_ERROR_IF_TRUE (h->end == NULL);
    MSTD_ERROR_IF_TRUE (*(h->end) != NULL);
    return 0;
}

MSTD_INTERNAL int
mstd_islistq_node_check (const mstd_islistq_node *n)
{
    MSTD_ERROR_IF_TRUE (n == NULL);
    return 0;
}

MSTD_API void
mstd_islistq_init (mstd_islistq_head *_Nonnull h)
{
    MSTD_ASSERT (h != NULL);
    h->front = NULL;
    h->end = &(h->front);
}

MSTD_API void
mstd_islistq_push_front (mstd_islistq_head *_Nonnull h,
                         mstd_islistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islistq_head_check (h) == 0);
    MSTD_ASSERT (mstd_islistq_node_check (n) == 0);

    if (mstd_islistq_is_empty (*h))
        {
            h->end = &(n->next);
        }

    n->next = mstd_islistq_front (h);
    h->front = n;
}

MSTD_API mstd_islistq_node *
mstd_islistq_pop_front (mstd_islistq_head *_Nonnull h)
{
    MSTD_ASSERT (mstd_islistq_head_check (h) == 0);
    MSTD_ASSERT (mstd_islistq_is_empty (*h) == 0);

    mstd_islistq_node *pop = mstd_islistq_front (h);
    h->front = mstd_islistq_next (pop);
    return pop;
}

MSTD_API void
mstd_islistq_push_back (mstd_islistq_head *_Nonnull h,
                        mstd_islistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islistq_node_check (h) == 0);
    MSTD_ASSERT (mstd_islistq_node_check (n) == 0);

    n->next = NULL;
    *(h->end) = n;
    h->end = &(n->next);
}

MSTD_API void
mstd_islistq_push_after (mstd_islistq_head *_Nonnull h,
                         mstd_islistq_node *_Nonnull before,
                         mstd_islistq_node *_Nonnull after)
{
    MSTD_ASSERT (mstd_islistq_node_check (before) == 0);
    MSTD_ASSERT (mstd_islistq_node_check (after) == 0);

    if (mstd_islist_is_back (*before))
        {
            mstd_islistq_push_back (h, after);
            return;
        }

    after->next = mstd_islistq_next (before);
    before->next = after;
}

MSTD_API mstd_islistq_node *
mstd_islistq_pop_after (mstd_islistq_head *_Nonnull h,
                        mstd_islistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islistq_head_check (h) == 0);
    MSTD_ASSERT (mstd_islistq_node_check (n) == 0);

    mstd_islistq_node *pop = mstd_islistq_next (n);
    n->next = mstd_islistq_next (pop);
    if (mstd_islist_is_back (*n))
        {
            h->end = &(n->next);
        }
    return pop;
}

MSTD_API void
mstd_islistq_concat (mstd_islistq_head *_Nonnull l,
                     mstd_islistq_head *_Nonnull r)
{
    MSTD_ASSERT (mstd_islistq_head_check (l) == 0);
    MSTD_ASSERT (mstd_islistq_head_check (r) == 0);

    if (mstd_islistq_is_empty (*r))
        {
            return;
        }

    *(l->end) = mstd_islistq_front (r);
    l->end = r->end;

    mstd_islistq_init (r);
}

MSTD_API _Bool
mstd_islistq_is_empty (mstd_islistq_head h)
{
    MSTD_ASSERT (mstd_islistq_head_check (&h) == 0);

    return h.front == NULL;
}

MSTD_API _Bool
mstd_islist_is_back (mstd_islistq_node n)
{
    MSTD_ASSERT (mstd_islistq_node_check (&n) == 0);

    return n.next == NULL;
}

MSTD_API mstd_islistq_node *
mstd_islistq_front (mstd_islistq_head *_Nonnull h)
{
    MSTD_ASSERT (mstd_islistq_head_check (h) == 0);
    MSTD_ASSERT (mstd_islistq_is_empty (*h) == 0);

    return h->front;
}

MSTD_API const mstd_islistq_node *
mstd_islistq_front_const (const mstd_islistq_head *_Nonnull h)
{
    MSTD_ASSERT (mstd_islistq_head_check (h) == 0);
    MSTD_ASSERT (mstd_islistq_is_empty (*h) == 0);

    return h->front;
}

MSTD_API mstd_islistq_node *
mstd_islistq_back (mstd_islistq_head *_Nonnull h)
{
    MSTD_ASSERT (mstd_islistq_head_check (h) == 0);

    _Static_assert (
        offsetof (mstd_islistq_node, next) == 0,
        "This cast only works if the 'next' field is the first field");

    return (mstd_islistq_node *)(h->end);
}

MSTD_API const mstd_islistq_node *
mstd_islistq_back_const (const mstd_islistq_head *_Nonnull h)
{
    MSTD_ASSERT (mstd_islistq_head_check (h) == 0);

    _Static_assert (
        offsetof (mstd_islistq_node, next) == 0,
        "This cast only works if the 'next' field is the first field");

    return (const mstd_islistq_node *)(h->end);
}

MSTD_API mstd_islistq_node *
mstd_islistq_next (mstd_islistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islistq_node_check (n) == 0);

    return n->next;
}

MSTD_API const mstd_islistq_node *
mstd_islistq_next_const (const mstd_islistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islistq_node_check (n) == 0);

    return n->next;
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL
#undef MSTD_ERROR_IF_TRUE

#endif // MSTD_ISLISTQ_IMPL
