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
// https://man7.org/linux/man-pages/man7/queue.7.html
// https://codebrowser.dev/glibc/glibc/misc/sys/queue.h.html
// https://www.kernel.org/doc/html/latest/core-api/list.html
// https://learn.microsoft.com/en-us/windows-hardware/drivers/kernel/singly-and-doubly-linked-lists

// Singly-linked list; No back-reference;
// Based on the:
// - https://man7.org/linux/man-pages/man3/slist.3.html
// - https://github.com/freebsd/freebsd-src/blob/main/sys/sys/queue.h
// Disadvantages:
// - No trivial access to back element
// Advantages:
// - Smallest memory footprint
// - No runtime overhead on push / pop
// Use when:
// - LIFO stack

struct mstd_islist_node
{
    mstd_islist_node *next;
};
typedef struct mstd_islist_node mstd_islist_node;

struct mstd_islist_head
{
    mstd_islist_node *front;
};
typedef struct mstd_islist_head mstd_islist_head;

/**
 * @brief Cast pointer to the list node to it's wrapping struct;
 * `node_ptr` is the pointer to the list node;
 * `T` is the type of the struct that wraps the list node;
 * `prop` is the name of the field of the list node in the wrapping struct;
 */
#define mstd_islist_node_deref(node_ptr, T, prop)                             \
    ((T *)((void *)((char *)node_ptr - offsetof (T, prop))))
#define mstd_islist_node_deref_const(node_ptr, T, prop)                       \
    ((const T *)((const void *)((const char *)node_ptr - offsetof (T, prop))))

MSTD_API void mstd_islist_init (mstd_islist_head *_Nonnull h);

MSTD_API void mstd_islist_push_front (mstd_islist_head *_Nonnull h,
                                      mstd_islist_node *_Nonnull n);
MSTD_API mstd_islist_node *
mstd_islist_pop_front (mstd_islist_head *_Nonnull h);

MSTD_API void mstd_islist_push_after (mstd_islist_node *_Nonnull before,
                                      mstd_islist_node *_Nonnull after);
MSTD_API mstd_islist_node *
mstd_islist_pop_after (mstd_islist_node *_Nonnull n);

MSTD_API _Bool mstd_islist_is_empty (mstd_islist_head h);
MSTD_API _Bool mstd_islist_is_back (mstd_islist_node n);

MSTD_API mstd_islist_node *mstd_islist_front (mstd_islist_head *_Nonnull h);
MSTD_API const mstd_islist_node *
mstd_islist_front_const (const mstd_islist_head *_Nonnull h);

MSTD_API mstd_islist_node *mstd_islist_next (mstd_islist_node *_Nonnull n);
MSTD_API const mstd_islist_node *
mstd_islist_next_const (const mstd_islist_node *_Nonnull n);

#undef MSTD_API

#endif // MSTD_ISLIST_H_INCLUDE_GUARD

#ifdef MSTD_ISLIST_IMPL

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
mstd_ilist_head_check (const mstd_islist_head *h)
{
    MSTD_ERROR_IF_TRUE (h == NULL);
    return 0;
}

MSTD_INTERNAL int
mstd_ilist_node_check (const mstd_islist_node *n)
{
    MSTD_ERROR_IF_TRUE (n == NULL);
    return 0;
}

MSTD_API void
mstd_islist_init (mstd_islist_head *_Nonnull h)
{
    MSTD_ASSERT (h != NULL);
    h->front = NULL;
}

MSTD_API void
mstd_islist_push_front (mstd_islist_head *_Nonnull h,
                        mstd_islist_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islist_head_check (h) == 0);
    MSTD_ASSERT (mstd_islist_node_check (n) == 0);

    n->next = mstd_islist_front (h);
    h->front = n;
}

MSTD_API mstd_islist_node *
mstd_islist_pop_front (mstd_islist_head *_Nonnull h)
{
    MSTD_ASSERT (mstd_islist_head_check (h) == 0);
    MSTD_ASSERT (mstd_islist_is_empty (*h) == 0);

    mstd_islist_node *pop = mstd_islist_front (h);
    h->front = mstd_islist_next (pop);
    return pop;
}

MSTD_API void
mstd_islist_push_after (mstd_islist_node *_Nonnull before,
                        mstd_islist_node *_Nonnull after)
{
    MSTD_ASSERT (mstd_islist_node_check (before) == 0);
    MSTD_ASSERT (mstd_islist_node_check (after) == 0);

    after->next = mstd_islist_next (before);
    before->next = after;
}

MSTD_API mstd_islist_node *
mstd_islist_pop_after (mstd_islist_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islist_node_check (n) == 0);

    mstd_islist_node *pop = mstd_islist_next (n);
    n->next = mstd_islist_next (pop);
    return pop;
}

MSTD_API _Bool
mstd_islist_is_empty (mstd_islist_head h)
{
    MSTD_ASSERT (mstd_islist_head_check (h) == 0);

    return h.front == NULL;
}

MSTD_API _Bool
mstd_islist_is_back (mstd_islist_node n)
{
    MSTD_ASSERT (mstd_islist_node_check (n) == 0);

    return n.next == NULL;
}

MSTD_API mstd_islist_node *
mstd_islist_front (mstd_islist_head *_Nonnull h)
{
    MSTD_ASSERT (mstd_islist_head_check (h) == 0);
    MSTD_ASSERT (mstd_islist_is_empty (*h) == 0);

    return h->front;
}

MSTD_API const mstd_islist_node *
mstd_islist_front_const (const mstd_islist_head *_Nonnull h)
{
    MSTD_ASSERT (mstd_islist_head_check (h) == 0);
    MSTD_ASSERT (mstd_islist_is_empty (*h) == 0);

    return h->front;
}

MSTD_API mstd_islist_node *
mstd_islist_next (mstd_islist_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islist_node_check (n) == 0);

    return n->next;
}

MSTD_API const mstd_islist_node *
mstd_islist_next_const (const mstd_islist_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islist_node_check (n) == 0);

    return n->next;
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL
#undef MSTD_ERROR_IF_TRUE

#endif // MSTD_ISLIST_IMPL
