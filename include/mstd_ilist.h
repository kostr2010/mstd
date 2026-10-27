#ifndef MSTD_ILIST_H_INCLUDE_GUARD
#define MSTD_ILIST_H_INCLUDE_GUARD

#include <stddef.h>

#ifndef _Nullable
#define _Nullable
#endif // _Nullable

#ifndef _Nonnull
#define _Nonnull
#endif // _Nonnull

#ifdef MSTD_MAKE_STATIC
#define MSTD_ILIST_API static
#else
#define MSTD_ILIST_API extern
#endif // MSTD_MAKE_STATIC

// Intrusive doubly-linked list implementation;
// Memory: O(N)
// Access: O(N);
// Insert / Erase: O(1);

struct mstd_ilist_node
{
    struct mstd_ilist_node *next;
    struct mstd_ilist_node *prev;
};
typedef struct mstd_ilist_node mstd_ilist_node;

struct mstd_ilist
{
    mstd_ilist_node head;
};
typedef struct mstd_ilist mstd_ilist;

/**
 * @brief Cast pointer to the list node to it's wrapping struct;
 * `node` is the pointer to the list node;
 * `T` is the type of the struct that's wrapping the `node`;
 * `prop` is the name of the field of the list node in the wrapping struct;
 */
#define mstd_ilist_node_unpack(node, T, prop)                                 \
    ((T *)((void *)((char *)node - offsetof (T, prop))))

/**
 * @brief Define new variable `name` with type `mstd_ilist`;
 * Variable is initialized as an empty list;
 */
#define mstd_ilist_new(name)                                                  \
    mstd_ilist name = (mstd_ilist)                                            \
    {                                                                         \
        .head = (mstd_ilist_node) { .prev = &name.head, .next = &name.head }  \
    }

/**
 * @brief Check whether list is empty;
 * `elem` is an element of the list;
 * @returns 1 is list is empty, 0 otherwise;
 */
MSTD_ILIST_API int mstd_ilist_is_empty (const mstd_ilist *_Nonnull lst);

/**
 * @brief Get the length of the ilist in elements;
 * `elem` is an element of the list;
 */
MSTD_ILIST_API size_t mstd_ilist_len (const mstd_ilist *_Nonnull lst);

/**
 * @brief Get the `idx`-th element of the `ilist`;
 * `idx` must be strictly less than mstd_ilist_len(lst);
 */
MSTD_ILIST_API mstd_ilist_node *mstd_ilist_at (const mstd_ilist *_Nonnull,
                                               size_t idx);
/**
 * @brief Same as `mstd_ilist_at`, but const;
 */
MSTD_ILIST_API const mstd_ilist_node *
mstd_ilist_at_const (const mstd_ilist *_Nonnull lst, size_t idx);
/**
 * @brief Get the first element of the `ilist`;
 * mstd_ilist_len(lst) must be non-zero;
 */
MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_front (const mstd_ilist *_Nonnull lst);
/**
 * @brief Same as `mstd_ilist_front`, but const;
 */
MSTD_ILIST_API const mstd_ilist_node *
mstd_ilist_front_const (const mstd_ilist *_Nonnull lst);
/**
 * @brief Get the last element of the `ilist`;
 * mstd_ilist_len(lst) must be non-zero;
 */
MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_back (const mstd_ilist *_Nonnull lst);
/**
 * @brief Same as `mstd_ilist_back`, but const;
 */
MSTD_ILIST_API const mstd_ilist_node *
mstd_ilist_back_const (const mstd_ilist *_Nonnull lst);
/**
 * @brief Get the head element of the `ilist`;
 * Head is used to indicate both element-after-back and element-before-front;
 */
MSTD_ILIST_API const mstd_ilist_node *
mstd_ilist_head (const mstd_ilist *_Nonnull lst);

/**
 * @brief Insert `elem` before the `pivot` element;
 * @returns Pointer to the inserted element;
 */
MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_insert_before (mstd_ilist_node *_Nonnull pivot,
                          mstd_ilist_node *_Nonnull elem);
/**
 * @brief Insert `elem` after the `pivot` element;
 * @returns Pointer to the inserted element;
 */
MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_insert_after (mstd_ilist_node *_Nonnull pivot,
                         mstd_ilist_node *_Nonnull elem);
/**
 * @brief Remove `elem` from the list it belongs to;
 * @returns Pointer to the erased element;
 */
MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_erase (mstd_ilist_node *_Nonnull elem);
/**
 * @brief Remove last element of the list with the `head` head element;
 * Identical to the mstd_ilist_erase(mstd_ilist_back(head));
 */
MSTD_ILIST_API mstd_ilist_node *mstd_ilist_pop_back (mstd_ilist *_Nonnull lst);
/**
 * @brief Remove first element of the list with the `head` head element;
 * Identical to the mstd_ilist_erase(mstd_ilist_front(head));
 */
MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_pop_front (mstd_ilist *_Nonnull lst);
/**
 * @brief Insert `elem` at the end of the list with the `head` head element;
 * Identical to the mstd_ilist_insert_before(elem, head);
 */
MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_push_back (mstd_ilist *_Nonnull lst,
                      mstd_ilist_node *_Nonnull elem);

/**
 * @brief Insert `elem` at the start of the list with the `head` head element;
 * Identical to the mstd_ilist_insert_after(elem, head);
 */
MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_push_front (mstd_ilist *_Nonnull lst,
                       mstd_ilist_node *_Nonnull elem);

#endif // MSTD_ILIST_H_INCLUDE_GUARD

#ifdef MSTD_ILIST_IMPL

#ifndef MSTD_ASSERT
#include <assert.h>
#define MSTD_ASSERT(cond) assert (cond)
#endif // MSTD_ASSERT

#define MSTD_ILIST_INTERNAL static inline

#define MSTD_ILIST_ERROR_IF_TRUE(cond)                                        \
    if ((cond))                                                               \
        {                                                                     \
            return __LINE__;                                                  \
        }

MSTD_ILIST_INTERNAL int
mstd_ilist_node_check (const mstd_ilist_node *n)
{
    MSTD_ILIST_ERROR_IF_TRUE (n == NULL);
    MSTD_ILIST_ERROR_IF_TRUE (n->prev == NULL);
    MSTD_ILIST_ERROR_IF_TRUE (n->next == NULL);
    MSTD_ILIST_ERROR_IF_TRUE (n->next == n && n->prev != n);
    MSTD_ILIST_ERROR_IF_TRUE (n->next != n && n->prev == n);
    MSTD_ILIST_ERROR_IF_TRUE (n->prev->next != n);
    MSTD_ILIST_ERROR_IF_TRUE (n->next->prev != n);
    return 0;
}

MSTD_ILIST_API int
mstd_ilist_is_empty (const mstd_ilist *_Nonnull lst)
{
    MSTD_ASSERT (mstd_ilist_node_check (&lst->head) == 0);

    return lst->head.next == &lst->head;
}

MSTD_ILIST_API size_t
mstd_ilist_len (const mstd_ilist *_Nonnull lst)
{
    MSTD_ASSERT (mstd_ilist_node_check (&lst->head) == 0);

    if (mstd_ilist_is_empty (lst))
        {
            return 0;
        }

    size_t cnt = 0;
    for (const mstd_ilist_node *cur = mstd_ilist_front (lst);
         cur != mstd_ilist_back (lst)->next; cur = cur->next)
        {
            ++cnt;
        }
    return cnt;
}

MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_at (const mstd_ilist *_Nonnull lst, size_t idx)
{
    MSTD_ASSERT (mstd_ilist_node_check (&lst->head) == 0);
    MSTD_ASSERT (idx < mstd_ilist_len (lst));

    mstd_ilist_node *cur = mstd_ilist_front (lst);
    for (size_t cnt = 0; cnt < idx; ++cnt)
        {
            cur = cur->next;
        }
    return cur;
}

MSTD_ILIST_API const mstd_ilist_node *
mstd_ilist_at_const (const mstd_ilist *_Nonnull lst, size_t idx)
{
    return mstd_ilist_at (lst, idx);
}

MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_front (const mstd_ilist *_Nonnull lst)
{
    MSTD_ASSERT (mstd_ilist_node_check (&lst->head) == 0);
    MSTD_ASSERT (!mstd_ilist_is_empty (lst));

    return lst->head.next;
}

MSTD_ILIST_API const mstd_ilist_node *
mstd_ilist_front_const (const mstd_ilist *_Nonnull lst)
{
    return mstd_ilist_front (lst);
}

MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_back (const mstd_ilist *_Nonnull lst)
{
    MSTD_ASSERT (mstd_ilist_node_check (&lst->head) == 0);
    MSTD_ASSERT (!mstd_ilist_is_empty (lst));

    return lst->head.prev;
}

MSTD_ILIST_API const mstd_ilist_node *
mstd_ilist_back_const (const mstd_ilist *_Nonnull lst)
{
    return mstd_ilist_back (lst);
}

MSTD_ILIST_API const mstd_ilist_node *
mstd_ilist_head (const mstd_ilist *_Nonnull lst)
{
    MSTD_ASSERT (mstd_ilist_node_check (&lst->head) == 0);
    return &(lst->head);
}

MSTD_ILIST_INTERNAL mstd_ilist_node *
mstd_ilist_insert (mstd_ilist_node *_Nonnull prev,
                   mstd_ilist_node *_Nonnull next,
                   mstd_ilist_node *_Nonnull elem)
{
    MSTD_ASSERT (elem != NULL);
    MSTD_ASSERT (mstd_ilist_node_check (prev) == 0);
    MSTD_ASSERT (mstd_ilist_node_check (next) == 0);
    MSTD_ASSERT (prev->next == next);
    MSTD_ASSERT (next->prev == prev);

    elem->prev = prev;
    elem->next = next;

    prev->next = elem;
    next->prev = elem;

    MSTD_ASSERT (mstd_ilist_node_check (elem) == 0);

    return elem;
}

MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_insert_before (mstd_ilist_node *_Nonnull pivot,
                          mstd_ilist_node *_Nonnull elem)
{
    MSTD_ASSERT (pivot != NULL);

    return mstd_ilist_insert (pivot->prev, pivot, elem);
}

MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_insert_after (mstd_ilist_node *_Nonnull pivot,
                         mstd_ilist_node *_Nonnull elem)
{
    MSTD_ASSERT (pivot != NULL);

    return mstd_ilist_insert (pivot, pivot->next, elem);
}

MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_erase (mstd_ilist_node *_Nonnull elem)
{
    MSTD_ASSERT (mstd_ilist_node_check (elem) == 0);

    mstd_ilist_node *prev = elem->prev;
    MSTD_ASSERT (mstd_ilist_node_check (prev) == 0);

    mstd_ilist_node *next = elem->next;
    MSTD_ASSERT (mstd_ilist_node_check (next) == 0);

    next->prev = prev;
    prev->next = next;

    MSTD_ASSERT (mstd_ilist_node_check (prev) == 0);
    MSTD_ASSERT (mstd_ilist_node_check (next) == 0);

    return elem;
}

MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_pop_back (mstd_ilist *_Nonnull lst)
{
    MSTD_ASSERT (mstd_ilist_node_check (&lst->head) == 0);
    MSTD_ASSERT (!mstd_ilist_is_empty (lst));

    return mstd_ilist_erase (mstd_ilist_back (lst));
}

MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_pop_front (mstd_ilist *_Nonnull lst)
{
    MSTD_ASSERT (mstd_ilist_node_check (&lst->head) == 0);
    MSTD_ASSERT (!mstd_ilist_is_empty (lst));

    return mstd_ilist_erase (mstd_ilist_front (lst));
}

MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_push_back (mstd_ilist *_Nonnull lst, mstd_ilist_node *_Nonnull elem)
{
    return mstd_ilist_insert_before (&lst->head, elem);
}

MSTD_ILIST_API mstd_ilist_node *
mstd_ilist_push_front (mstd_ilist *_Nonnull lst,
                       mstd_ilist_node *_Nonnull elem)
{
    return mstd_ilist_insert_after (&lst->head, elem);
}

#undef MSTD_ILIST_ERROR_IF_TRUE

#undef MSTD_ILIST_INTERNAL

#endif // MSTD_ILIST_IMPL
