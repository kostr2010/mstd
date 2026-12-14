#ifndef MSTD_SPAN_H_INCLUDE_GUARD
#define MSTD_SPAN_H_INCLUDE_GUARD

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

// Non-owning modifying view implementation;
// No internal allocations;
// Memory: O(1)
// Access: O(1);
// Insert / Erase: -;

struct mstd_span
{
    void *data;
    size_t count;
    size_t elem_size;
};
typedef struct mstd_span mstd_span;

/**
 * @brief Create new non-owning non-constant view on `data` buffer;
 * `data` is an array of `count` elements of type `T`;
 * `data` points to the memory chunk of at least `count * elem_size` bytes;
 * `elem_size` is equal to `sizeof(T)`;
 * @returns Span with the parameters that were given;
 */
#define mstd_span_new(T, data, count)                                         \
    (mstd_span_new_impl (data, count, sizeof (T)))
MSTD_API mstd_span mstd_span_new_impl (void *_Nonnull data, size_t count,
                                       size_t elem_size);

/**
 * @brief Get data that `sp` views;
 */
MSTD_API void *mstd_span_data (mstd_span sp);
/**
 * @brief Get number of elements in `sp`;
 */
MSTD_API size_t mstd_span_len (mstd_span sp);
/**
 * @brief Get the size of the element of `sp` in bytes;
 */
MSTD_API size_t mstd_span_elem_size (mstd_span sp);

/**
 * @brief Get the `idx`-th element of the `sp`;
 * `idx` must be strictly less than mstd_span_len(sp);
 * @returns Pointer to the element;
 */
MSTD_API void *mstd_span_at (mstd_span sp, size_t idx);
/**
 * @brief Same as `mstd_span_at`, but const;
 */
MSTD_API const void *mstd_span_at_const (mstd_span sp, size_t idx);
/**
 * @brief Get the first element of the `sp`;
 * mstd_span_len(sp) must be non-zero;
 * @returns Pointer to the element;
 */
MSTD_API void *mstd_span_front (mstd_span sp);
/**
 * @brief Same as `mstd_span_front`, but const;
 */
MSTD_API const void *mstd_span_front_const (mstd_span sp);
/**
 * @brief Get the last element of the `sp`;
 * mstd_span_len(sp) must be non-zero;
 * @returns Pointer to the element;
 */
MSTD_API void *mstd_span_back (mstd_span sp);
/**
 * @brief Same as `mstd_span_back`, but const;
 */
MSTD_API const void *mstd_span_back_const (mstd_span sp);

/**
 * @brief Remove first `n` elements of the `sp`;
 * `n` must be less or equal to mstd_span_len(sp);
 * @returns New view that does not have first `n` elements;
 */
MSTD_API mstd_span mstd_span_remove_first_n (mstd_span sp, size_t n);
/**
 * @brief Get first `n` elements of the `sp`;
 * `n` must be less or equal to mstd_span_len(sp);
 * @returns New view that has first `n` elements of `sp`;
 */
MSTD_API mstd_span mstd_span_get_first_n (mstd_span sp, size_t n);
/**
 * @brief Remove last `n` elements of the `sp`;
 * `n` must be less or equal to mstd_span_len(sp);
 * @returns New view that does not have last `n` elements;
 */
MSTD_API mstd_span mstd_span_remove_last_n (mstd_span sp, size_t n);
/**
 * @brief Get last `n` elements of the `sp`;
 * `n` must be less or equal to mstd_span_len(sp);
 * @returns New view that has last `n` elements;
 */
MSTD_API mstd_span mstd_span_get_last_n (mstd_span sp, size_t n);
/**
 * @brief Create subview of `sp` starting at `pos` and of length `len`;
 * `pos` + `len` must be less or equal to mstd_span_len(sp);
 * @returns New subview;
 */
MSTD_API mstd_span mstd_span_subspan (mstd_span sp, size_t pos, size_t len);

#undef MSTD_API

#endif // MSTD_SPAN_H_INCLUDE_GUARD

#ifdef MSTD_SPAN_IMPL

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
mstd_span_check (mstd_span sp)
{
    MSTD_ERROR_IF_TRUE (sp.data == NULL);
    MSTD_ERROR_IF_TRUE (sp.elem_size == 0);
    return 0;
}

MSTD_API mstd_span
mstd_span_new_impl (void *_Nonnull data, size_t count, size_t elem_size)
{
    MSTD_ASSERT (data != NULL);
    MSTD_ASSERT (elem_size > 0);
    return (mstd_span){ .data = data, .count = count, .elem_size = elem_size };
}

MSTD_API void *
mstd_span_data (mstd_span sp)
{
    MSTD_ASSERT (mstd_span_check (sp) == 0);
    return sp.data;
}

MSTD_API size_t
mstd_span_len (mstd_span sp)
{
    MSTD_ASSERT (mstd_span_check (sp) == 0);
    return sp.count;
}

MSTD_API size_t
mstd_span_elem_size (mstd_span sp)
{
    MSTD_ASSERT (mstd_span_check (sp) == 0);
    return sp.elem_size;
}

MSTD_API void *
mstd_span_at (mstd_span sp, size_t idx)
{
    MSTD_ASSERT (mstd_span_check (sp) == 0);
    MSTD_ASSERT (idx < mstd_span_len (sp));
    return (char *)mstd_span_data (sp) + mstd_span_elem_size (sp) * idx;
}

MSTD_API const void *
mstd_span_at_const (mstd_span sp, size_t idx)
{
    return mstd_span_at (sp, idx);
}

MSTD_API void *
mstd_span_front (mstd_span sp)
{
    MSTD_ASSERT (mstd_span_check (sp) == 0);
    MSTD_ASSERT (mstd_span_len (sp) > 0);
    return mstd_span_data (sp);
}

MSTD_API const void *
mstd_span_front_const (mstd_span sp)
{
    return mstd_span_front (sp);
}

MSTD_API void *
mstd_span_back (mstd_span sp)
{
    MSTD_ASSERT (mstd_span_check (sp) == 0);
    MSTD_ASSERT (mstd_span_len (sp) > 0);
    return (char *)mstd_span_data (sp)
           + mstd_span_elem_size (sp) * (mstd_span_len (sp) - 1);
}

MSTD_API const void *
mstd_span_back_const (mstd_span sp)
{
    return mstd_span_back (sp);
}

MSTD_API mstd_span
mstd_span_remove_first_n (mstd_span sp, size_t n)
{
    MSTD_ASSERT (mstd_span_check (sp) == 0);
    MSTD_ASSERT (n <= mstd_span_len (sp));
    return mstd_span_subspan (sp, n, mstd_span_len (sp) - n);
}

MSTD_API mstd_span
mstd_span_get_first_n (mstd_span sp, size_t n)
{
    MSTD_ASSERT (mstd_span_check (sp) == 0);
    MSTD_ASSERT (n <= mstd_span_len (sp));
    return mstd_span_subspan (sp, 0, n);
}

MSTD_API mstd_span
mstd_span_remove_last_n (mstd_span sp, size_t n)
{
    MSTD_ASSERT (mstd_span_check (sp) == 0);
    MSTD_ASSERT (n <= mstd_span_len (sp));
    return mstd_span_subspan (sp, 0, mstd_span_len (sp) - n);
}

MSTD_API mstd_span
mstd_span_get_last_n (mstd_span sp, size_t n)
{
    MSTD_ASSERT (mstd_span_check (sp) == 0);
    MSTD_ASSERT (n <= mstd_span_len (sp));
    return mstd_span_subspan (sp, mstd_span_len (sp) - n, n);
}

MSTD_API mstd_span
mstd_span_subspan (mstd_span sp, size_t pos, size_t len)
{
    MSTD_ASSERT (mstd_span_check (sp) == 0);
    MSTD_ASSERT (pos + len <= mstd_span_len (sp));
    void *new_data
        = (char *)mstd_span_data (sp) + mstd_span_elem_size (sp) * pos;
    return mstd_span_new_impl (new_data, len, mstd_span_elem_size (sp));
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL
#undef MSTD_ERROR_IF_TRUE

#endif // MSTD_SPAN_IMPL
