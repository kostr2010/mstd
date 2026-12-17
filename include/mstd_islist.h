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

// mstd_i(ntrusive)s(ingly-linked)list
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

// TODO: unify with the other lists the signature of the non-modifying API
// either we should receive const pointer or value. but for *q lists we can not
// just copy in the most common case -- empty list, it will not pass the header
// check

struct mstd_islist_node;
typedef struct mstd_islist_node mstd_islist_node;
struct mstd_islist_node
{
    mstd_islist_node *next;
};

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

/**
 * @brief Initialize empty list at adress `lst`;
 * Overrides any data previously held by `lst`;
 */
MSTD_API void mstd_islist_init (mstd_islist_head *_Nonnull lst);

/**
 * @brief Push the node `n` to the front of the list `lst`;
 * Overrides the values of the fields in `n`;
 */
MSTD_API void mstd_islist_push_front (mstd_islist_head *_Nonnull lst,
                                      mstd_islist_node *_Nonnull n);
/**
 * @brief Remove the first element of the `lst`;
 * `lst` should be non-empty;
 * @returns Pointer to the removed element;
 */
MSTD_API mstd_islist_node *
mstd_islist_pop_front (mstd_islist_head *_Nonnull lst);

/**
 * @brief Push the node `n` immediately after the element `pos`;
 * Overrides the values of the fields in `n`;
 */
MSTD_API void mstd_islist_push_after (mstd_islist_node *_Nonnull pos,
                                      mstd_islist_node *_Nonnull n);
/**
 * @brief Remove the node immediately after the element `pos`;
 * `pos` should not be the back element of the list;
 * @returns Pointer to the removed element;
 */
MSTD_API mstd_islist_node *
mstd_islist_pop_after (mstd_islist_node *_Nonnull pos);

/**
 * @brief Check if the list `lst` is empty;
 * @returns 1 is list is empty, 0 otherwise;
 */
MSTD_API _Bool mstd_islist_is_empty (mstd_islist_head lst);
/**
 * @brief Check in the node `n` is the last element of the list;
 * @returns 1 is node is the last element of the list, 0 otherwise;
 */
MSTD_API _Bool mstd_islist_is_back (mstd_islist_node n);

/**
 * @brief Get first element of the list `lst`;
 * `lst` should be non-empty;
 * @returns Pointer to the first element of the list;
 */
MSTD_API mstd_islist_node *mstd_islist_front (mstd_islist_head lst);
/**
 * @brief Get the next element of the list element `n`;
 * If `n` is the back element, the next element is NULL;
 * @returns Pointer to the next element if it exists, NULL otherwise;
 */
MSTD_API mstd_islist_node *mstd_islist_next (mstd_islist_node n);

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
mstd_islist_head_check (const mstd_islist_head *lst)
{
    MSTD_ERROR_IF_TRUE (lst == NULL);
    return 0;
}

MSTD_INTERNAL int
mstd_islist_node_check (const mstd_islist_node *n)
{
    MSTD_ERROR_IF_TRUE (n == NULL);
    return 0;
}

MSTD_API void
mstd_islist_init (mstd_islist_head *_Nonnull lst)
{
    MSTD_ASSERT (lst != NULL);
    lst->front = NULL;
    MSTD_ASSERT (mstd_islist_head_check (lst) == 0);
}

MSTD_API void
mstd_islist_push_front (mstd_islist_head *_Nonnull lst,
                        mstd_islist_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islist_head_check (lst) == 0);
    MSTD_ASSERT (mstd_islist_node_check (n) == 0);

    // NOTE: Do not use mstd_islist_front here;
    // It results in an error forthe empty lists;
    n->next = lst->front;
    lst->front = n;

    MSTD_ASSERT (mstd_islist_head_check (lst) == 0);
    MSTD_ASSERT (mstd_islist_node_check (n) == 0);
}

MSTD_API mstd_islist_node *
mstd_islist_pop_front (mstd_islist_head *_Nonnull lst)
{
    MSTD_ASSERT (mstd_islist_head_check (lst) == 0);
    MSTD_ASSERT (mstd_islist_is_empty (*lst) == 0);

    mstd_islist_node *pop = mstd_islist_front (*lst);
    MSTD_ASSERT (mstd_islist_node_check (pop) == 0);

    lst->front = mstd_islist_next (*pop);
    MSTD_ASSERT (mstd_islist_head_check (lst) == 0);

    return pop;
}

MSTD_API void
mstd_islist_push_after (mstd_islist_node *_Nonnull pos,
                        mstd_islist_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_islist_node_check (pos) == 0);
    MSTD_ASSERT (mstd_islist_node_check (n) == 0);

    n->next = mstd_islist_next (*pos);
    pos->next = n;

    MSTD_ASSERT (mstd_islist_node_check (pos) == 0);
    MSTD_ASSERT (mstd_islist_node_check (n) == 0);
}

MSTD_API mstd_islist_node *
mstd_islist_pop_after (mstd_islist_node *_Nonnull pos)
{
    MSTD_ASSERT (mstd_islist_node_check (pos) == 0);
    MSTD_ASSERT (mstd_islist_is_back (*pos) == 0);

    mstd_islist_node *pop = mstd_islist_next (*pos);
    MSTD_ASSERT (mstd_islist_node_check (pop) == 0);

    pos->next = mstd_islist_next (*pop);
    MSTD_ASSERT (mstd_islist_node_check (pos) == 0);

    return pop;
}

MSTD_API _Bool
mstd_islist_is_empty (mstd_islist_head lst)
{
    MSTD_ASSERT (mstd_islist_head_check (&lst) == 0);

    // NOTE: Do not use mstd_islist_front here;
    // It results in an error for the empty lists;
    return lst.front == NULL;
}

MSTD_API _Bool
mstd_islist_is_back (mstd_islist_node n)
{
    MSTD_ASSERT (mstd_islist_node_check (&n) == 0);

    return n.next == NULL;
}

MSTD_API mstd_islist_node *
mstd_islist_front (mstd_islist_head _Nonnull lst)
{
    MSTD_ASSERT (mstd_islist_head_check (&lst) == 0);
    MSTD_ASSERT (mstd_islist_is_empty (lst) == 0);

    return lst.front;
}

MSTD_API mstd_islist_node *
mstd_islist_next (mstd_islist_node _Nonnull n)
{
    MSTD_ASSERT (mstd_islist_node_check (&n) == 0);

    return n.next;
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL
#undef MSTD_ERROR_IF_TRUE

#endif // MSTD_ISLIST_IMPL
