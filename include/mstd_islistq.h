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

// mstd_i(ntrusive)s(ingly-linked)listq(ueue)
// Singly-linked list; With back-reference;
// Based on the:
// - https://man7.org/linux/man-pages/man3/stailq.3.html
// - https://github.com/freebsd/freebsd-src/blob/main/sys/sys/queue.h
// Disadvantages:
// - Additional conditional expressions on push_front, push_after etc.
// - Empty islistq IS NOT COPYABLE due to pointer to the end
// Advantages:
// - O(1) push_back, back, concat etc.
// Use when:
// - FIFO queue

// TODO: unify with the other lists the signature of the non-modifying API
// either we should receive const pointer or value. but for *q lists we can not
// just copy in the most common case -- empty list, it will not pass the header
// check

struct mstd_islistq_node;
typedef struct mstd_islistq_node mstd_islistq_node;
struct mstd_islistq_node
{
    mstd_islistq_node *next;
};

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

/**
 * @brief Initialize empty list at adress `lst`;
 * Overrides any data previously held by `lst`;
 */
MSTD_API void mstd_islistq_init (mstd_islistq_head *_Nonnull lst);

/**
 * @brief Push the node `n` to the front of the list `lst`;
 * Overrides the values of the fields in `n`;
 */
MSTD_API void mstd_islistq_push_front (mstd_islistq_head *_Nonnull lst,
                                       mstd_islistq_node *_Nonnull n);
/**
 * @brief Remove the first element of the `lst`;
 * `lst` should be non-empty;
 * @returns Pointer to the removed element;
 */
MSTD_API mstd_islistq_node *
mstd_islistq_pop_front (mstd_islistq_head *_Nonnull lst);

/**
 * @brief Push the node `n` to the back of the list `lst`;
 * Overrides the values of the fields in `n`;
 */
MSTD_API void mstd_islistq_push_back (mstd_islistq_head *_Nonnull lst,
                                      mstd_islistq_node *_Nonnull n);

/**
 * @brief Push the node `n` immediately after the element `pos`;
 * `lst` is the list `pos` belongs to;
 * Overrides the values of the fields in `n`;
 */
MSTD_API void mstd_islistq_push_after (mstd_islistq_head *_Nonnull lst,
                                       mstd_islistq_node *_Nonnull pos,
                                       mstd_islistq_node *_Nonnull n);
/**
 * @brief Remove the node immediately after the element `pos`;
 * `lst` is the list `pos` belongs to;
 * `pos` should not be the back element of the list;
 * @returns Pointer to the removed element;
 */
MSTD_API mstd_islistq_node *
mstd_islistq_pop_after (mstd_islistq_head *_Nonnull lst,
                        mstd_islistq_node *_Nonnull pos);

/**
 * @brief Append elements of the list `r` to the end of the list `l`;
 * After concatenation, list `r` is a valid empty list;
 */
MSTD_API void mstd_islistq_concat (mstd_islistq_head *_Nonnull l,
                                   mstd_islistq_head *_Nonnull r);

/**
 * @brief Check if the list `lst` is empty;
 * @returns 1 is list is empty, 0 otherwise;
 */
MSTD_API _Bool mstd_islistq_is_empty (const mstd_islistq_head *_Nonnull lst);
/**
 * @brief Check in the node `n` is the last element of the list;
 * @returns 1 is node is the last element of the list, 0 otherwise;
 */
MSTD_API _Bool mstd_islistq_is_back (const mstd_islistq_node *_Nonnull n);

/**
 * @brief Get first element of the list `lst`;
 * `lst` should be non-empty;
 * @returns Pointer to the first element of the list;
 */
MSTD_API mstd_islistq_node *
mstd_islistq_front (const mstd_islistq_head *_Nonnull lst);
/**
 * @brief Get last element of the list `lst`;
 * `lst` should be non-empty;
 * @returns Pointer to the last element of the list;
 */
MSTD_API mstd_islistq_node *
mstd_islistq_back (const mstd_islistq_head *_Nonnull lst);
/**
 * @brief Get the next element of the list element `n`;
 * If `n` is the back element, the next element is NULL;
 * @returns Pointer to the next element if it exists, NULL otherwise;
 */
MSTD_API mstd_islistq_node *
mstd_islistq_next (const mstd_islistq_node *_Nonnull n);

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
mstd_islistq_head_check (const mstd_islistq_head *lst)
{
    MSTD_ERROR_IF_TRUE (lst == NULL);
    MSTD_ERROR_IF_TRUE (lst->end == NULL);
    MSTD_ERROR_IF_TRUE (*(lst->end) != NULL);
    return 0;
}

MSTD_INTERNAL int
mstd_islistq_node_check (const mstd_islistq_node *n)
{
    MSTD_ERROR_IF_TRUE (n == NULL);
    return 0;
}

MSTD_API void
mstd_islistq_init (mstd_islistq_head *_Nonnull lst)
{
    MSTD_ASSERT (lst != NULL);
    lst->front = NULL;
    lst->end = &(lst->front);
    MSTD_ASSERT (mstd_islistq_head_check (lst) == 0);
}

MSTD_API void
mstd_islistq_push_front (mstd_islistq_head *_Nonnull lst,
                         mstd_islistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_islistq_node_check (n) == 0);

    // NOTE: Do not use mstd_islistq_front here;
    // It results in an error for the empty lists;
    n->next = lst->front;
    if (mstd_islistq_is_empty (lst))
        {
            lst->end = &(n->next);
        }
    lst->front = n;

    MSTD_ASSERT (mstd_islistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_islistq_node_check (n) == 0);
}

MSTD_API mstd_islistq_node *
mstd_islistq_pop_front (mstd_islistq_head *_Nonnull lst)
{
    MSTD_ASSERT (mstd_islistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_islistq_is_empty (lst) == 0);

    mstd_islistq_node *pop = mstd_islistq_front (lst);
    MSTD_ASSERT (mstd_islistq_node_check (pop) == 0);

    lst->front = mstd_islistq_next (pop);
    if (mstd_islistq_is_back (pop))
        {
            lst->end = &(lst->front);
        }
    MSTD_ASSERT (mstd_islistq_head_check (lst) == 0);

    return pop;
}

MSTD_API void
mstd_islistq_push_back (mstd_islistq_head *_Nonnull lst,
                        mstd_islistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_islistq_node_check (n) == 0);

    n->next = NULL;
    *(lst->end) = n;
    lst->end = &(n->next);

    MSTD_ASSERT (mstd_islistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_islistq_node_check (n) == 0);
}

MSTD_API void
mstd_islistq_push_after (mstd_islistq_head *_Nonnull lst,
                         mstd_islistq_node *_Nonnull pos,
                         mstd_islistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_islistq_node_check (pos) == 0);
    MSTD_ASSERT (mstd_islistq_node_check (n) == 0);

    if (mstd_islistq_is_back (pos))
        {
            mstd_islistq_push_back (lst, n);
        }
    else
        {
            n->next = mstd_islistq_next (pos);
            pos->next = n;
        }

    MSTD_ASSERT (mstd_islistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_islistq_node_check (pos) == 0);
    MSTD_ASSERT (mstd_islistq_node_check (n) == 0);
}

MSTD_API mstd_islistq_node *
mstd_islistq_pop_after (mstd_islistq_head *_Nonnull lst,
                        mstd_islistq_node *_Nonnull pos)
{
    MSTD_ASSERT (mstd_islistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_islistq_node_check (pos) == 0);
    MSTD_ASSERT (mstd_islistq_is_back (pos) == 0);

    mstd_islistq_node *pop = mstd_islistq_next (pos);
    MSTD_ASSERT (mstd_islistq_node_check (pop) == 0);

    pos->next = mstd_islistq_next (pop);
    if (mstd_islistq_is_back (pop))
        {
            lst->end = &(pos->next);
        }

    MSTD_ASSERT (mstd_islistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_islistq_node_check (pos) == 0);

    return pop;
}

MSTD_API void
mstd_islistq_concat (mstd_islistq_head *_Nonnull l,
                     mstd_islistq_head *_Nonnull r)
{
    MSTD_ASSERT (mstd_islistq_head_check (l) == 0);
    MSTD_ASSERT (mstd_islistq_head_check (r) == 0);

    if (mstd_islistq_is_empty (r))
        {
            return;
        }

    *(l->end) = mstd_islistq_front (r);
    l->end = r->end;

    mstd_islistq_init (r);

    MSTD_ASSERT (mstd_islistq_head_check (l) == 0);
    MSTD_ASSERT (mstd_islistq_head_check (r) == 0);
}

MSTD_API _Bool
mstd_islistq_is_empty (const mstd_islistq_head *_Nonnull lst)
{
    MSTD_ASSERT (mstd_islistq_head_check (lst) == 0);

    // NOTE: Do not use mstd_islistq_front here;
    // It results in an error for the empty lists;
    return lst->front == NULL;
}

MSTD_API _Bool
mstd_islistq_is_back (const mstd_islistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islistq_node_check (n) == 0);

    return n->next == NULL;
}

MSTD_API mstd_islistq_node *
mstd_islistq_front (const mstd_islistq_head *_Nonnull lst)
{
    MSTD_ASSERT (mstd_islistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_islistq_is_empty (lst) == 0);

    return lst->front;
}

MSTD_API mstd_islistq_node *
mstd_islistq_back (const mstd_islistq_head *_Nonnull lst)
{
    MSTD_ASSERT (mstd_islistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_islistq_is_empty (lst) == 0);

    _Static_assert (
        offsetof (mstd_islistq_node, next) == 0,
        "This cast only works if the 'next' field is the first field");

    return (mstd_islistq_node *)(lst->end);
}

MSTD_API mstd_islistq_node *
mstd_islistq_next (const mstd_islistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islistq_node_check (n) == 0);

    return n->next;
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL
#undef MSTD_ERROR_IF_TRUE

#endif // MSTD_ISLISTQ_IMPL
