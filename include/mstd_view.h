#ifndef MSTD_VIEW_H_INCLUDE_GUARD
#define MSTD_VIEW_H_INCLUDE_GUARD

#include <stddef.h>

#ifndef _Nullable
#define _Nullable
#endif // _Nullable

#ifndef _Nonnull
#define _Nonnull
#endif // _Nonnull

#ifdef MSTD_MAKE_STATIC
#define MSTD_VIEW_API static
#else
#define MSTD_VIEW_API extern
#endif // MSTD_MAKE_STATIC

struct mstd_view
{
    const void *data;
    size_t count;
    size_t elem_size;
};
typedef struct mstd_view mstd_view;

/**
 * @brief Create new non-owning constant view on `data` buffer;
 * `data` is an array of `count` elements of type `T`;
 * `data` points to the memory chunk of at least `count * elem_size` bytes;
 * `data` is NULL if and only if `count` is 0;
 * `elem_size` is equal to `sizeof(T)`;
 * @returns Span with the parameters that were given;
 */
#define mstd_view_new(T, data, count)                                         \
    (mstd_view_new_impl (data, count, sizeof (T)))
MSTD_VIEW_API mstd_view mstd_view_new_impl (const void *_Nonnull data,
                                            size_t count, size_t elem_size);

/**
 * @brief Get data that `v` views;
 */
MSTD_VIEW_API const void *mstd_view_data (mstd_view v);
/**
 * @brief Get number of elements in `v`;
 */
MSTD_VIEW_API size_t mstd_view_len (mstd_view v);
/**
 * @brief Get the size of the element of `v` in bytes;
 */
MSTD_VIEW_API size_t mstd_view_elem_size (mstd_view v);

/**
 * @brief Get the `idx`-th element of the `v`;
 * `idx` must be strictly less than mstd_view_len(v);
 * @returns Pointer to the element;
 */
MSTD_VIEW_API const void *mstd_view_at (mstd_view v, size_t idx);
/**
 * @brief Get the first element of the `v`;
 * mstd_view_len(v) must be non-zero;
 * @returns Pointer to the element;
 */
MSTD_VIEW_API const void *mstd_view_front (mstd_view v);
/**
 * @brief Get the last element of the `v`;
 * mstd_view_len(v) must be non-zero;
 * @returns Pointer to the element;
 */
MSTD_VIEW_API const void *mstd_view_back (mstd_view v);

/**
 * @brief Remove first `n` elements of the `v`;
 * `n` must be less or equal to mstd_view_len(v);
 * @returns New view that does not have first `n` elements;
 */
MSTD_VIEW_API mstd_view mstd_view_remove_first_n (mstd_view v, size_t n);
/**
 * @brief Get first `n` elements of the `v`;
 * `n` must be less or equal to mstd_view_len(v);
 * @returns New view that has first `n` elements of `v`;
 */
MSTD_VIEW_API mstd_view mstd_view_get_first_n (mstd_view v, size_t n);
/**
 * @brief Remove last `n` elements of the `v`;
 * `n` must be less or equal to mstd_view_len(v);
 * @returns New view that does not have last `n` elements;
 */
MSTD_VIEW_API mstd_view mstd_view_remove_last_n (mstd_view v, size_t n);
/**
 * @brief Get last `n` elements of the `v`;
 * `n` must be less or equal to mstd_view_len(v);
 * @returns New view that has last `n` elements;
 */
MSTD_VIEW_API mstd_view mstd_view_get_last_n (mstd_view v, size_t n);
/**
 * @brief Create subview of `v` starting at `pos` and of length `len`;
 * `pos` + `len` must be less or equal to mstd_view_len(v);
 * @returns New subview;
 */
MSTD_VIEW_API mstd_view mstd_view_subview (mstd_view v, size_t pos,
                                           size_t len);

#endif // MSTD_VIEW_H_INCLUDE_GUARD

#ifdef MSTD_VIEW_IMPL

#ifndef MSTD_ASSERT
#include <assert.h>
#define MSTD_ASSERT(cond) assert (cond)
#endif // MSTD_ASSERT

#define MSTD_VIEW_INTERNAL static inline

#define MSTD_VIEW_ERROR_IF_TRUE(cond)                                         \
    if ((cond))                                                               \
        {                                                                     \
            return __LINE__;                                                  \
        }

MSTD_VIEW_INTERNAL int
mstd_view_check (mstd_view v)
{
    MSTD_VIEW_ERROR_IF_TRUE (v.data == NULL && v.count != 0);
    MSTD_VIEW_ERROR_IF_TRUE (v.elem_size == 0);
    return 0;
}

MSTD_VIEW_API mstd_view
mstd_view_new_impl (const void *_Nonnull data, size_t count, size_t elem_size)
{
    return (mstd_view){ .data = data, .count = count, .elem_size = elem_size };
}

MSTD_VIEW_API const void *
mstd_view_data (mstd_view v)
{
    MSTD_ASSERT (mstd_view_check (v) == 0);
    return v.data;
}

MSTD_VIEW_API size_t
mstd_view_len (mstd_view v)
{
    MSTD_ASSERT (mstd_view_check (v) == 0);
    return v.count;
}

MSTD_VIEW_API size_t
mstd_view_elem_size (mstd_view v)
{
    MSTD_ASSERT (mstd_view_check (v) == 0);
    return v.elem_size;
}

MSTD_VIEW_API const void *
mstd_view_at (mstd_view v, size_t idx)
{
    MSTD_ASSERT (mstd_view_check (v) == 0);
    MSTD_ASSERT (idx < mstd_view_len (v));
    return (const char *)mstd_view_data (v) + mstd_view_elem_size (v) * idx;
}

MSTD_VIEW_API const void *
mstd_view_front (mstd_view v)
{
    MSTD_ASSERT (mstd_view_check (v) == 0);
    MSTD_ASSERT (mstd_view_len (v) > 0);
    return mstd_view_data (v);
}

MSTD_VIEW_API const void *
mstd_view_back (mstd_view v)
{
    MSTD_ASSERT (mstd_view_check (v) == 0);
    MSTD_ASSERT (mstd_view_len (v) > 0);
    return (const char *)mstd_view_data (v)
           + mstd_view_elem_size (v) * (mstd_view_len (v) - 1);
}

MSTD_VIEW_API mstd_view
mstd_view_remove_first_n (mstd_view v, size_t n)
{
    MSTD_ASSERT (mstd_view_check (v) == 0);
    MSTD_ASSERT (n <= mstd_view_len (v));
    return mstd_view_subview (v, n, mstd_view_len (v) - n);
}

MSTD_VIEW_API mstd_view
mstd_view_get_first_n (mstd_view v, size_t n)
{
    MSTD_ASSERT (mstd_view_check (v) == 0);
    MSTD_ASSERT (n <= mstd_view_len (v));
    return mstd_view_subview (v, 0, n);
}

MSTD_VIEW_API mstd_view
mstd_view_remove_last_n (mstd_view v, size_t n)
{
    MSTD_ASSERT (mstd_view_check (v) == 0);
    MSTD_ASSERT (n <= mstd_view_len (v));
    return mstd_view_subview (v, 0, mstd_view_len (v) - n);
}

MSTD_VIEW_API mstd_view
mstd_view_get_last_n (mstd_view v, size_t n)
{
    MSTD_ASSERT (mstd_view_check (v) == 0);
    MSTD_ASSERT (n <= mstd_view_len (v));
    return mstd_view_subview (v, mstd_view_len (v) - n, n);
}

MSTD_VIEW_API mstd_view
mstd_view_subview (mstd_view v, size_t pos, size_t len)
{
    MSTD_ASSERT (mstd_view_check (v) == 0);
    MSTD_ASSERT (pos + len <= mstd_view_len (v));
    const void *new_data
        = (const char *)mstd_view_data (v) + mstd_view_elem_size (v) * pos;
    return mstd_view_new_impl (new_data, len, mstd_view_elem_size (v));
}

#undef MSTD_VIEW_INTERNAL
#undef MSTD_VIEW_INTERNAL

#endif // MSTD_VIEW_IMPL
