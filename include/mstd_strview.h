#ifndef MSTD_STRVIEW_H_INCLUDE_GUARD
#define MSTD_STRVIEW_H_INCLUDE_GUARD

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

// Same as the `mstd_view`, but with fixed `char` data type and additional API;
// Preserves data type; No internal allocations;
// Memory: O(1)
// Access: O(1);
// Insert / Erase: -;

struct mstd_strview
{
    const char *data;
    size_t count;
};
typedef struct mstd_strview mstd_strview;

/**
 * @brief Create new non-owning constant view on `data` buffer;
 * `data` is an array of `count` elements of type `char`;
 * `data` points to the memory chunk of at least `count` bytes;
 * @returns View with the parameters that were given;
 */
MSTD_API mstd_strview mstd_strview_new (const char *_Nonnull data,
                                        size_t count);

/**
 * @brief Get data that `sv` views;
 */
MSTD_API const char *mstd_strview_data (mstd_strview sv);
/**
 * @brief Get number of elements in `sv`;
 */
MSTD_API size_t mstd_strview_len (mstd_strview sv);

/**
 * @brief Get the `idx`-th element of the `sv`;
 * `idx` must be strictly less than mstd_strview_len(sv);
 * @returns Pointer to the element;
 */
MSTD_API const char *mstd_strview_at (mstd_strview sv, size_t idx);
/**
 * @brief Get the first element of the `v`;
 * mstd_strview_len(sv) must be non-zero;
 * @returns Pointer to the element;
 */
MSTD_API const char *mstd_strview_front (mstd_strview sv);
/**
 * @brief Get the last element of the `v`;
 * mstd_strview_len(sv) must be non-zero;
 * @returns Pointer to the element;
 */
MSTD_API const char *mstd_strview_back (mstd_strview sv);

/**
 * @brief Find first occurence of the `needle` in the view;
 * @returns Position of the `needle` in the view if found, SIZE_MAX otherwise;
 */
MSTD_API size_t mstd_strview_find (mstd_strview sv, char needle);
/**
 * @brief Find first occurence of the `needle` in the view from the right;
 * @returns Position of the `needle` in the view if found, SIZE_MAX otherwise;
 */
MSTD_API size_t mstd_strview_rfind (mstd_strview sv, char needle);

/**
 * @brief Remove first `n` elements of the `sv`;
 * `n` must be less or equal to mstd_strview_len(sv);
 * @returns New view that does not have first `n` elements;
 */
MSTD_API mstd_strview mstd_strview_remove_first_n (mstd_strview sv, size_t n);
/**
 * @brief Get first `n` elements of the `sv`;
 * `n` must be less or equal to mstd_strview_len(sv);
 * @returns New view that has first `n` elements of `sv`;
 */
MSTD_API mstd_strview mstd_strview_get_first_n (mstd_strview sv, size_t n);
/**
 * @brief Remove last `n` elements of the `sv`;
 * `n` must be less or equal to mstd_strview_len(sv);
 * @returns New view that does not have last `n` elements;
 */
MSTD_API mstd_strview mstd_strview_remove_last_n (mstd_strview sv, size_t n);
/**
 * @brief Get last `n` elements of the `sv`;
 * `n` must be less or equal to mstd_strview_len(sv);
 * @returns New view that has last `n` elements;
 */
MSTD_API mstd_strview mstd_strview_get_last_n (mstd_strview sv, size_t n);
/**
 * @brief Create subview of `sv` starting at `pos` and of length `len`;
 * `pos` + `len` must be less or equal to mstd_strview_len(sv);
 * @returns New subview;
 */
MSTD_API mstd_strview mstd_strview_subview (mstd_strview sv, size_t pos,
                                            size_t len);

#undef MSTD_API

#endif // MSTD_STRVIEW_H_INCLUDE_GUARD

#ifdef MSTD_STRVIEW_IMPL

#include <stdint.h>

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
mstd_strview_check (mstd_strview sv)
{
    MSTD_ERROR_IF_TRUE (sv.data == NULL);
    return 0;
}

MSTD_API mstd_strview
mstd_strview_new (const char *_Nonnull data, size_t count)
{
    MSTD_ASSERT (data != NULL);
    return (mstd_strview){ .data = data, .count = count };
}

MSTD_API const char *
mstd_strview_data (mstd_strview sv)
{
    MSTD_ASSERT (mstd_strview_check (sv) == 0);
    return sv.data;
}

MSTD_API size_t
mstd_strview_len (mstd_strview sv)
{
    MSTD_ASSERT (mstd_strview_check (sv) == 0);
    return sv.count;
}

MSTD_API const char *
mstd_strview_at (mstd_strview sv, size_t idx)
{
    MSTD_ASSERT (mstd_strview_check (sv) == 0);
    MSTD_ASSERT (idx < mstd_strview_len (sv));
    return mstd_strview_data (sv) + idx;
}

MSTD_API const char *
mstd_strview_front (mstd_strview sv)
{
    MSTD_ASSERT (mstd_strview_check (sv) == 0);
    MSTD_ASSERT (mstd_strview_len (sv) > 0);
    return mstd_strview_data (sv);
}

MSTD_API const char *
mstd_strview_back (mstd_strview sv)
{
    MSTD_ASSERT (mstd_strview_check (sv) == 0);
    MSTD_ASSERT (mstd_strview_len (sv) > 0);
    return mstd_strview_data (sv) + mstd_strview_len (sv) - 1;
}

MSTD_API size_t
mstd_strview_find (mstd_strview sv, char needle)
{
    MSTD_ASSERT (mstd_strview_check (sv) == 0);
    for (size_t i = 0; i < mstd_strview_len (sv); ++i)
        {
            if ((*mstd_strview_at (sv, i)) == needle)
                {
                    return i;
                }
        }
    return SIZE_MAX;
}

MSTD_API size_t
mstd_strview_rfind (mstd_strview sv, char needle)
{
    MSTD_ASSERT (mstd_strview_check (sv) == 0);

    size_t i = mstd_strview_len (sv);
    do
        {
            --i;
            if ((*mstd_strview_at (sv, i)) == needle)
                {
                    return i;
                }
        }
    while (i > 0);

    return SIZE_MAX;
}

MSTD_API mstd_strview
mstd_strview_remove_first_n (mstd_strview sv, size_t n)
{
    MSTD_ASSERT (mstd_strview_check (sv) == 0);
    MSTD_ASSERT (n <= mstd_strview_len (sv));
    return mstd_strview_subview (sv, n, mstd_strview_len (sv) - n);
}

MSTD_API mstd_strview
mstd_strview_get_first_n (mstd_strview sv, size_t n)
{
    MSTD_ASSERT (mstd_strview_check (sv) == 0);
    MSTD_ASSERT (n <= mstd_strview_len (sv));
    return mstd_strview_subview (sv, 0, n);
}

MSTD_API mstd_strview
mstd_strview_remove_last_n (mstd_strview sv, size_t n)
{
    MSTD_ASSERT (mstd_strview_check (sv) == 0);
    MSTD_ASSERT (n <= mstd_strview_len (sv));
    return mstd_strview_subview (sv, 0, mstd_strview_len (sv) - n);
}

MSTD_API mstd_strview
mstd_strview_get_last_n (mstd_strview sv, size_t n)
{
    MSTD_ASSERT (mstd_strview_check (sv) == 0);
    MSTD_ASSERT (n <= mstd_strview_len (sv));
    return mstd_strview_subview (sv, mstd_strview_len (sv) - n, n);
}

MSTD_API mstd_strview
mstd_strview_subview (mstd_strview sv, size_t pos, size_t len)
{
    MSTD_ASSERT (mstd_strview_check (sv) == 0);
    MSTD_ASSERT (pos + len <= mstd_strview_len (sv));
    const char *new_data = mstd_strview_front (sv) + pos;
    return mstd_strview_new (new_data, len);
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL
#undef MSTD_ERROR_IF_TRUE

#endif // MSTD_STRVIEW_IMPL
