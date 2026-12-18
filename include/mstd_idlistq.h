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
#define mstd_idlistq_node_deref(node_ptr, T, prop)                            \
    ((T *)((void *)((char *)(node_ptr) - offsetof (T, prop))))
#define mstd_idlistq_node_deref_const(node_ptr, T, prop)                      \
    ((const T *)((const void *)((const char *)(node_ptr)                      \
                                - offsetof (T, prop))))

/**
 * @brief Initialize empty list at adress `lst`;
 * Overrides any data previously held by `lst`;
 */
MSTD_API void mstd_idlistq_init (mstd_idlistq_head *_Nonnull lst);

/**
 * @brief Push the node `n` to the front of the list `lst`;
 * Overrides the values of the fields in `n`;
 */
MSTD_API void mstd_idlistq_push_front (mstd_idlistq_head *_Nonnull lst,
                                       mstd_idlistq_node *_Nonnull n);
/**
 * @brief Remove the first element of the `lst`;
 * `lst` should be non-empty;
 * @returns Pointer to the removed element;
 */
MSTD_API mstd_idlistq_node *
mstd_idlistq_pop_front (mstd_idlistq_head *_Nonnull lst);

/**
 * @brief Push the node `n` to the back of the list `lst`;
 * Overrides the values of the fields in `n`;
 */
MSTD_API void mstd_idlistq_push_back (mstd_idlistq_head *_Nonnull lst,
                                      mstd_idlistq_node *_Nonnull n);
/**
 * @brief Remove the last element of the `lst`;
 * `lst` should be non-empty;
 * @returns Pointer to the removed element;
 */
MSTD_API mstd_idlistq_node *
mstd_idlistq_pop_back (mstd_idlistq_head *_Nonnull lst);

/**
 * @brief Push the node `n` immediately after the element `pos`;
 * `lst` is the list `pos` belongs to;
 * Overrides the values of the fields in `n`;
 */
MSTD_API void mstd_idlistq_push_after (mstd_idlistq_head *_Nonnull lst,
                                       mstd_idlistq_node *_Nonnull pos,
                                       mstd_idlistq_node *_Nonnull n);
/**
 * @brief Push the node `n` immediately before the element `pos`;
 * Overrides the values of the fields in `n`;
 */
MSTD_API void mstd_idlistq_push_before (mstd_idlistq_node *_Nonnull pos,
                                        mstd_idlistq_node *_Nonnull n);
/**
 * @brief Remove the node `n` from the list it belongs to;
 */
MSTD_API void mstd_idlistq_pop_node (mstd_idlistq_head *_Nonnull lst,
                                     mstd_idlistq_node *_Nonnull n);

/**
 * @brief Append elements of the list `r` to the end of the list `l`;
 * After concatenation, list `r` is a valid empty list;
 */
MSTD_API void mstd_idlistq_concat (mstd_idlistq_head *_Nonnull l,
                                   mstd_idlistq_head *_Nonnull r);

/**
 * @brief Check if the list `lst` is empty;
 * @returns 1 is list is empty, 0 otherwise;
 */
MSTD_API _Bool mstd_idlistq_is_empty (const mstd_idlistq_head *_Nonnull lst);

/**
 * @brief Get first element of the list `lst`;
 * `lst` should be non-empty;
 * @returns Pointer to the first element of the list;
 */
MSTD_API mstd_idlistq_node *
mstd_idlistq_front (const mstd_idlistq_head *_Nonnull lst);
/**
 * @brief Get last element of the list `lst`;
 * `lst` should be non-empty;
 * @returns Pointer to the last element of the list;
 */
MSTD_API mstd_idlistq_node *
mstd_idlistq_back (const mstd_idlistq_head *_Nonnull lst);
/**
 * @brief Get the next element of the list element `n`;
 * If `n` is the back element, the next element is NULL;
 * @returns Pointer to the next element if it exists, NULL otherwise;
 */
MSTD_API mstd_idlistq_node *
mstd_idlistq_next (const mstd_idlistq_node *_Nonnull n);
/**
 * @brief Get the previous element of the element `n` of the list `lst`;
 * If `n` is the front element, the previous element is NULL;
 * If `n` does not belong to the `lst`, behaviour is undefined;
 * @returns Pointer to the previous element if it exists, NULL otherwise;
 */
MSTD_API mstd_idlistq_node *
mstd_idlistq_prev (const mstd_idlistq_head *_Nonnull lst,
                   const mstd_idlistq_node *_Nonnull n);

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
mstd_idlistq_node_check (const mstd_idlistq_node *n)
{
    MSTD_ERROR_IF_TRUE (n == NULL);
    MSTD_ERROR_IF_TRUE ((n->next != NULL) && (n->next->prev != &(n->next)));
    MSTD_ERROR_IF_TRUE (n->prev == NULL);
    MSTD_ERROR_IF_TRUE (*(n->prev) != n);

    return 0;
}

MSTD_INTERNAL int
mstd_idlistq_head_check (const mstd_idlistq_head *lst)
{
    MSTD_ERROR_IF_TRUE (lst == NULL);
    MSTD_ERROR_IF_TRUE (lst->end == NULL);
    MSTD_ERROR_IF_TRUE (*(lst->end) != NULL);
    MSTD_ERROR_IF_TRUE ((lst->front == NULL) && (lst->end != &lst->front));
    MSTD_ERROR_IF_TRUE ((lst->front != NULL)
                        && (mstd_idlistq_node_check (lst->front) != 0));
    return 0;
}

MSTD_API void
mstd_idlistq_init (mstd_idlistq_head *_Nonnull lst)
{
    MSTD_ASSERT (lst != NULL);
    lst->front = NULL;
    lst->end = &(lst->front);
    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
}

MSTD_API void
mstd_idlistq_push_front (mstd_idlistq_head *_Nonnull lst,
                         mstd_idlistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
    MSTD_ASSERT (n != NULL);

    if (mstd_idlistq_is_empty (lst))
        {
            n->next = lst->front;
            n->prev = &(lst->front);
            lst->end = &(n->next);
            lst->front = n;
        }
    else
        {
            mstd_idlistq_push_before (mstd_idlistq_front (lst), n);
        }

    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_idlistq_node_check (n) == 0);
}

MSTD_API mstd_idlistq_node *
mstd_idlistq_pop_front (mstd_idlistq_head *_Nonnull lst)
{
    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
    MSTD_ASSERT (!mstd_idlistq_is_empty (lst));

    mstd_idlistq_node *pop = mstd_idlistq_front (lst);
    MSTD_ASSERT (mstd_idlistq_node_check (pop) == 0);

    mstd_idlistq_node *new_head = mstd_idlistq_next (pop);
    if (new_head == NULL)
        {
            MSTD_ASSERT (mstd_idlistq_back (lst) == pop);
            mstd_idlistq_init (lst);
        }
    else
        {
            MSTD_ASSERT (mstd_idlistq_node_check (new_head) == 0);
            new_head->prev = &(lst->front);
            lst->front = new_head;
        }

    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);

    return pop;
}

MSTD_API void
mstd_idlistq_push_back (mstd_idlistq_head *_Nonnull lst,
                        mstd_idlistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
    MSTD_ASSERT (n != NULL);

    n->next = NULL;
    n->prev = lst->end;
    *(lst->end) = n;
    lst->end = &(n->next);

    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_idlistq_node_check (n) == 0);
}

MSTD_API mstd_idlistq_node *
mstd_idlistq_pop_back (mstd_idlistq_head *_Nonnull lst)
{
    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
    MSTD_ASSERT (!mstd_idlistq_is_empty (lst));

    mstd_idlistq_node *pop = mstd_idlistq_back (lst);
    MSTD_ASSERT (mstd_idlistq_node_check (pop) == 0);

    mstd_idlistq_node *new_tail = mstd_idlistq_prev (lst, pop);
    if (new_tail == NULL)
        {
            MSTD_ASSERT (mstd_idlistq_back (lst) == pop);
            mstd_idlistq_init (lst);
        }
    else
        {
            MSTD_ASSERT (mstd_idlistq_node_check (new_tail) == 0);
            new_tail->next = NULL;
            lst->end = &(new_tail->next);
        }

    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);

    return pop;
}

MSTD_API void
mstd_idlistq_push_after (mstd_idlistq_head *_Nonnull lst,
                         mstd_idlistq_node *_Nonnull pos,
                         mstd_idlistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_idlistq_node_check (pos) == 0);
    MSTD_ASSERT (n != NULL);

    mstd_idlistq_node *next = mstd_idlistq_next (pos);
    if (next == NULL)
        {
            MSTD_ASSERT (mstd_idlistq_back (lst) == pos);
            mstd_idlistq_push_back (lst, n);
        }
    else
        {
            MSTD_ASSERT (mstd_idlistq_node_check (next) == 0);
            next->prev = &(n->next);
            n->next = next;
            n->prev = &(pos->next);
            pos->next = n;
        }

    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_idlistq_node_check (pos) == 0);
    MSTD_ASSERT (mstd_idlistq_node_check (n) == 0);
}

MSTD_API void
mstd_idlistq_push_before (mstd_idlistq_node *_Nonnull pos,
                          mstd_idlistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_idlistq_node_check (pos) == 0);
    MSTD_ASSERT (n != NULL);

    n->next = pos;
    n->prev = pos->prev;

    *pos->prev = n;
    pos->prev = &n->next;

    MSTD_ASSERT (mstd_idlistq_node_check (pos) == 0);
    MSTD_ASSERT (mstd_idlistq_node_check (n) == 0);
}

MSTD_API void
mstd_idlistq_pop_node (mstd_idlistq_head *_Nonnull lst,
                       mstd_idlistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_idlistq_node_check (n) == 0);

    mstd_idlistq_node *next = mstd_idlistq_next (n);

    *(n->prev) = next;
    if (next == NULL)
        {
            MSTD_ASSERT (mstd_idlistq_back (lst) == n);
            lst->end = n->prev;
        }
    else
        {
            next->prev = n->prev;
        }

    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
}

MSTD_API void
mstd_idlistq_concat (mstd_idlistq_head *_Nonnull l,
                     mstd_idlistq_head *_Nonnull r)
{
    MSTD_ASSERT (mstd_idlistq_head_check (l) == 0);
    MSTD_ASSERT (mstd_idlistq_head_check (r) == 0);

    if (mstd_idlistq_is_empty (r))
        {
            return;
        }
    mstd_idlistq_node *r_front = mstd_idlistq_front (r);
    r_front->prev = l->end;
    *(l->end) = r_front;
    l->end = r->end;

    mstd_idlistq_init (r);

    MSTD_ASSERT (mstd_idlistq_node_check (r_front) == 0);
    MSTD_ASSERT (mstd_idlistq_head_check (l) == 0);
    MSTD_ASSERT (mstd_idlistq_head_check (r) == 0);
}

MSTD_API _Bool
mstd_idlistq_is_empty (const mstd_idlistq_head *_Nonnull lst)
{
    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
    return lst->front == NULL;
}

MSTD_API mstd_idlistq_node *
mstd_idlistq_front (const mstd_idlistq_head *_Nonnull lst)
{
    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_idlistq_is_empty (lst) == 0);

    return lst->front;
}

MSTD_API mstd_idlistq_node *
mstd_idlistq_back (const mstd_idlistq_head *_Nonnull lst)
{
    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_idlistq_is_empty (lst) == 0);

    _Static_assert (
        offsetof (mstd_idlistq_node, next) == 0,
        "This cast only works if the 'next' field is the first field");

    return (mstd_idlistq_node *)(lst->end);
}

MSTD_API mstd_idlistq_node *
mstd_idlistq_next (const mstd_idlistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_idlistq_node_check (n) == 0);

    return n->next;
}

MSTD_API mstd_idlistq_node *
mstd_idlistq_prev (const mstd_idlistq_head *_Nonnull lst,
                   const mstd_idlistq_node *_Nonnull n)
{
    MSTD_ASSERT (mstd_idlistq_head_check (lst) == 0);
    MSTD_ASSERT (mstd_idlistq_is_empty (lst) == 0);
    MSTD_ASSERT (mstd_idlistq_node_check (n) == 0);

    if (mstd_idlistq_front (lst) == n)
        {
            return NULL;
        }

    _Static_assert (
        offsetof (mstd_idlistq_node, next) == 0,
        "This cast only works if the 'next' field is the first field");

    return (mstd_idlistq_node *)(n->prev);
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL
#undef MSTD_ERROR_IF_TRUE

#endif // MSTD_IDLISTQ_IMPL
