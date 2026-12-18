#ifndef MSTD_IDLIST_H_INCLUDE_GUARD
#define MSTD_IDLIST_H_INCLUDE_GUARD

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

// mstd_i(ntrusive)d(oubly-linked)list
// Doubly-linked list; No back-reference;
// Based on the:
// - https://man7.org/linux/man-pages/man3/list.3.html
// - https://github.com/freebsd/freebsd-src/blob/main/sys/sys/queue.h
// - https://github.com/openbsd/src/blob/master/sys/sys/queue.h
// Disadvantages:
// - No trivial access to back element
// - Non-empty mstd_idlist_head IS NOT COPYABLE due to pointer to the front.
// Advantages:
// - No runtime overhead on push / pop
// - No head required for removal / appending
// Use when:
// - Object registry / bucket

// TODO: unify with the other lists the signature of the non-modifying API
// either we should receive const pointer or value. but for *q lists we can not
// just copy in the most common case -- empty list, it will not pass the header
// check

struct mstd_idlist_node;
typedef struct mstd_idlist_node mstd_idlist_node;
struct mstd_idlist_node
{
    mstd_idlist_node *next;
    mstd_idlist_node **prev;
};

struct mstd_idlist_head
{
    mstd_idlist_node *front;
};
typedef struct mstd_idlist_head mstd_idlist_head;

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
 * @brief Create new empty list;
 */
MSTD_API mstd_idlist_head mstd_idlist_new (void);

/**
 * @brief Push the node `n` to the front of the list `lst`;
 * Overrides the values of the fields in `n`;
 */
MSTD_API void mstd_idlist_push_front (mstd_idlist_head *_Nonnull lst,
                                      mstd_idlist_node *_Nonnull n);
/**
 * @brief Remove the first element of the `lst`;
 * `lst` should be non-empty;
 * @returns Pointer to the removed element;
 */
MSTD_API mstd_idlist_node *
mstd_idlist_pop_front (mstd_idlist_head *_Nonnull lst);

/**
 * @brief Push the node `n` immediately after the element `pos`;
 * Overrides the values of the fields in `n`;
 */
MSTD_API void mstd_idlist_push_after (mstd_idlist_node *_Nonnull pos,
                                      mstd_idlist_node *_Nonnull n);
/**
 * @brief Push the node `n` immediately before the element `pos`;
 * Overrides the values of the fields in `n`;
 */
MSTD_API void mstd_idlist_push_before (mstd_idlist_node *_Nonnull pos,
                                       mstd_idlist_node *_Nonnull n);
/**
 * @brief Remove the node `n` from the list it belongs to;
 */
MSTD_API void mstd_idlist_pop_node (mstd_idlist_node *_Nonnull n);

/**
 * @brief Check if the list `lst` is empty;
 * @returns 1 is list is empty, 0 otherwise;
 */
MSTD_API _Bool mstd_idlist_is_empty (const mstd_idlist_head *_Nonnull lst);

/**
 * @brief Get first element of the list `lst`;
 * `lst` should be non-empty;
 * @returns Pointer to the first element of the list;
 */
MSTD_API mstd_idlist_node *
mstd_idlist_front (const mstd_idlist_head *_Nonnull lst);
/**
 * @brief Get the next element of the list element `n`;
 * If `n` is the back element, the next element is NULL;
 * @returns Pointer to the next element if it exists, NULL otherwise;
 */
MSTD_API mstd_idlist_node *
mstd_idlist_next (const mstd_idlist_node *_Nonnull n);
/**
 * @brief Get the previous element of the element `n` of the list `lst`;
 * If `n` is the front element, the previous element is NULL;
 * If `n` does not belong to the `lst`, behaviour is undefined;
 * @returns Pointer to the previous element if it exists, NULL otherwise;
 */
MSTD_API mstd_idlist_node *
mstd_idlist_prev (const mstd_idlist_head *_Nonnull lst,
                  const mstd_idlist_node *_Nonnull n);

#undef MSTD_API

#endif // MSTD_IDLIST_H_INCLUDE_GUARD

#ifdef MSTD_IDLIST_IMPL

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
mstd_idlist_node_check (const mstd_idlist_node *n)
{
    MSTD_ERROR_IF_TRUE (n == NULL);
    MSTD_ERROR_IF_TRUE ((n->next != NULL) && (n->next->prev != &(n->next)));
    MSTD_ERROR_IF_TRUE (n->prev == NULL);
    MSTD_ERROR_IF_TRUE (*(n->prev) != n);

    return 0;
}

MSTD_INTERNAL int
mstd_idlist_head_check (const mstd_idlist_head *lst)
{
    MSTD_ERROR_IF_TRUE (lst == NULL);
    MSTD_ERROR_IF_TRUE ((lst->front != NULL)
                        && (mstd_idlist_node_check (lst->front) != 0));
    return 0;
}

MSTD_API mstd_idlist_head
mstd_idlist_new (void)
{
    return (mstd_idlist_head){ .front = NULL };
}

MSTD_API void
mstd_idlist_push_front (mstd_idlist_head *_Nonnull lst,
                        mstd_idlist_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_idlist_head_check (lst) == 0);
    MSTD_ASSERT (n != NULL);

    if (mstd_idlist_is_empty (lst))
        {
            lst->front = n;
            n->next = NULL;
            n->prev = &(lst->front);
        }
    else
        {
            mstd_idlist_push_before (mstd_idlist_front (lst), n);
        }

    MSTD_ASSERT (mstd_idlist_head_check (lst) == 0);
    MSTD_ASSERT (mstd_idlist_node_check (n) == 0);
}

MSTD_API
mstd_idlist_node *
mstd_idlist_pop_front (mstd_idlist_head *_Nonnull lst)
{
    MSTD_ASSERT (mstd_idlist_head_check (lst) == 0);
    MSTD_ASSERT (mstd_idlist_is_empty (lst) == 0);

    mstd_idlist_node *pop = mstd_idlist_front (lst);
    MSTD_ASSERT (mstd_idlist_node_check (pop) == 0);

    mstd_idlist_node *new_head = mstd_idlist_next (pop);
    lst->front = new_head;
    if (new_head != NULL)
        {
            MSTD_ASSERT (mstd_idlist_node_check (new_head) == 0);
            new_head->prev = &(lst->front);
        }

    MSTD_ASSERT (mstd_idlist_head_check (lst) == 0);

    return pop;
}

MSTD_API void
mstd_idlist_push_after (mstd_idlist_node *_Nonnull pos,
                        mstd_idlist_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_idlist_node_check (pos) == 0);
    MSTD_ASSERT (n != NULL);

    n->next = pos->next;
    n->prev = &(pos->next);

    if (n->next != NULL)
        n->next->prev = &(n->next);

    pos->next = n;

    MSTD_ASSERT (mstd_idlist_node_check (pos) == 0);
    MSTD_ASSERT (mstd_idlist_node_check (n) == 0);
}

MSTD_API void
mstd_idlist_push_before (mstd_idlist_node *_Nonnull pos,
                         mstd_idlist_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_idlist_node_check (pos) == 0);
    MSTD_ASSERT (n != NULL);

    n->next = pos;
    n->prev = pos->prev;

    *pos->prev = n;
    pos->prev = &n->next;

    MSTD_ASSERT (mstd_idlist_node_check (pos) == 0);
    MSTD_ASSERT (mstd_idlist_node_check (n) == 0);
}

MSTD_API void
mstd_idlist_pop_node (mstd_idlist_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_idlist_node_check (n) == 0);

    *n->prev = n->next;

    if (n->next != NULL)
        {
            n->next->prev = n->prev;
            MSTD_ASSERT (mstd_idlist_node_check (n->next) == 0);
        }
}

MSTD_API _Bool
mstd_idlist_is_empty (const mstd_idlist_head *_Nonnull lst)
{
    MSTD_ASSERT (mstd_idlist_head_check (lst) == 0);

    return lst->front == NULL;
}

MSTD_API mstd_idlist_node *
mstd_idlist_front (const mstd_idlist_head *_Nonnull lst)
{
    MSTD_ASSERT (mstd_idlist_head_check (lst) == 0);

    return lst->front;
}

MSTD_API mstd_idlist_node *
mstd_idlist_next (const mstd_idlist_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_idlist_node_check (n) == 0);

    return n->next;
}

MSTD_API mstd_idlist_node *
mstd_idlist_prev (const mstd_idlist_head *_Nonnull lst,
                  const mstd_idlist_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_idlist_head_check (lst) == 0);
    MSTD_ASSERT (mstd_idlist_node_check (n) == 0);

    if (lst->front == n)
        {
            return NULL;
        }

    _Static_assert (
        offsetof (mstd_idlist_node, next) == 0,
        "This cast only works if the 'next' field is the first field");

    return (mstd_idlist_node *)(n->prev);
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL
#undef MSTD_ERROR_IF_TRUE

#endif // MSTD_IDLIST_IMPL
