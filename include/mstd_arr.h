#ifndef MSTD_ARR_H_INCLUDE_GUARD
#define MSTD_ARR_H_INCLUDE_GUARD

#include "mstd_alloc.h"
#include <stddef.h> // for max_align_t;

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

// Dynamic array implementation;
// Preserves data type; No internal allocations;
// Memory: O(N)
// Access: O(1);
// Insert / Erase: O(N);

// Force header alignment to be able to safely allocate it before payload,
// since 6.7.2.1 guarantees that sizeof(T) % _Alignof(T) == 0;
struct __attribute__ ((aligned (_Alignof (max_align_t)))) mstd_arr_header
{
    size_t elem_align;
    size_t elem_size;
    size_t elem_count;
    size_t elem_cap;
    mstd_alloc alloc;
};
typedef struct mstd_arr_header mstd_arr_header;
_Static_assert (sizeof (mstd_arr_header) % _Alignof (max_align_t) == 0, "");

/**
 * @brief Same as T*;
 * Use this macro to annotate that there is a mstd_arr_header prepended;
 */
#define mstd_arr(T) T *

/**
 * @brief Create empty array and initialize it's header;
 * `T` is the type of an array element;
 * `elem_align` is the alignment of `T` in bytes;
 * `elem_align` must be <= _Alignof(max_align_t);
 * `elem_align` must be a power of 2;
 * `elem_size` is the size of `T` in bytes;
 * `alloc` is used for all allocations and deallocations in the array;
 * `alloc` only allocates chunks of `sizeof(mstd_arr_header) + N * sizeof(T)`;
 * @returns NULL on fail; Pointer to the new array otherwise;
 */
#define mstd_arr_new(T, alloc)                                                \
    (T *)(mstd_arr_new_impl (_Alignof (T), sizeof (T), (alloc)))
MSTD_API void *mstd_arr_new_impl (size_t elem_align, size_t elem_size,
                                  mstd_alloc alloc);
/**
 * @brief Free memory taken by `arr` and it's header;
 * Invalidates all pointers to the elements of `arr`;
 */
MSTD_API void mstd_arr_delete (void *_Nonnull arr);
/**
 * @brief Copy the contents and the header of the `arr`;
 * `alloc` is used to initialize new array;
 * `alloc` is used for all further allocations and deallocations in this array;
 * @returns NULL on fail; Pointer to the new array otherwise;
 */
MSTD_API void *mstd_arr_copy (void *_Nonnull arr, mstd_alloc alloc);

/**
 * @brief Get length of the `arr` in elements;
 */
MSTD_API size_t mstd_arr_len (const void *_Nonnull arr);
/**
 * @brief Get capacity of the `arr` in elements;
 */
MSTD_API size_t mstd_arr_cap (const void *_Nonnull arr);

/**
 * @brief Get element of the `arr` at index `idx`;
 * Behaviour is undefined if `idx` >= `mstd_arr_len(arr)`;
 */
#define mstd_arr_at(arr, idx) ((arr) + (idx))
/**
 * @brief Get first element of the `arr`;
 */
#define mstd_arr_front(arr) (arr)
/**
 * @brief Get last element of the `arr`;
 * Behaviour is undefined if `mstd_arr_len(arr) == 0`;
 */
#define mstd_arr_back(arr) ((arr) + ((mstd_arr_len (arr)) - 1))

/**
 * @brief Shrink `arr` capacity to the closest power of 2;
 * No effect if `arr` capacity is less than or equal to the closest power of 2;
 * Does not change the length of the arr;
 * @returns Pointer to the possibly reallocated array;
 */
MSTD_API void *mstd_arr_shrink (void *_Nonnull arr);
/**
 * @brief Shrink `arr` capacity to exactly it's length;
 * No effect if `arr` capacity is equal to it's length;
 * Does not change the length of the arr;
 * @returns Pointer to the possibly reallocated array;
 */
MSTD_API void *mstd_arr_shrink_exact (void *_Nonnull arr);
/**
 * @brief Ensure `arr` can fit at least `count` more elements;
 * If current length + `count` > current capacity, reallocation occurs;
 * New capacity >= current length + `count`;
 * Otherwise, nothing happens;
 * Does not change the length of the arr;
 * @returns Pointer to the possibly reallocated array otherwise;
 */
MSTD_API void *mstd_arr_fit (void *_Nonnull arr, size_t count);
/**
 * @brief Ensure `arr` can fit `count` more elements;
 * If current length + `count` > current capacity, reallocation occurs;
 * New capacity = current length + `count`;
 * Otherwise, nothing happens;
 * Does not change the length of the `arr`;
 * @returns Pointer to the possibly reallocated array otherwise;
 */
MSTD_API void *mstd_arr_fit_exact (void *_Nonnull arr, size_t count);

/**
 * @brief Shrink `arr` length by one;
 * Current length should be greater than zero;
 * Does not change the capacity of the `arr`; Thus, does not reallocate data;
 */
MSTD_API void mstd_arr_pop (void *_Nonnull arr);
/**
 * @brief Push the element to the end of the `arr` and increase length by one;
 * Does not change the capacity of the `arr`; Thus, does not reallocate data;
 * Before use, ensure that the `arr` can fit the inserted element;
 * @returns Inserted value;
 */
#define mstd_arr_push(arr, val)                                               \
    (++(((mstd_arr_header *)((void *)((char *)arr                             \
                                      - sizeof (mstd_arr_header))))           \
            ->elem_count),                                                    \
     (arr)[mstd_arr_len (arr) - 1] = (val))

/**
 * @brief Change length of the `arr`;
 * If `new_len` < current length, the length of array is reduced;
 * If `new_len` == current length, nothing changes;
 * If `new_len` > current length, the length of array is increased;
 * When length is increased:
 *   - New elements are not initialized;
 *   - Reallocation may occur if `new_len` > current capacity;
 * @returns Possibly reallocated array;
 */
MSTD_API void *mstd_arr_resize (void *_Nonnull arr, size_t new_len);

#undef MSTD_API

#endif // MSTD_ARR_H_INCLUDE_GUARD

#ifdef MSTD_ARR_IMPL

#include <assert.h>
#define MSTD_ASSERT(cond) assert (cond)

#include <string.h> // for memcpy;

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
mstd_arr_check_header (const mstd_arr_header *h)
{
    MSTD_ERROR_IF_TRUE (h == NULL)
    MSTD_ERROR_IF_TRUE (h->elem_count > h->elem_cap)
    MSTD_ERROR_IF_TRUE (h->alloc.alloc == NULL)
    MSTD_ERROR_IF_TRUE (h->alloc.free == NULL)
    MSTD_ERROR_IF_TRUE (h->alloc.realloc == NULL)
    return 0;
}

MSTD_INTERNAL size_t
upper_power_of_2 (size_t n)
{
    // convert to a sequence of `1`
    for (size_t shift = 1; shift < sizeof (size_t); shift = shift << 1)
        {
            n |= n >> shift;
        }
    // overflow the sequence of `1`
    ++n;
    return n;
}

MSTD_INTERNAL void *
mstd_arr_do_reallocate (mstd_arr_header *h, size_t elem_cap_new)
{
    MSTD_ASSERT (mstd_arr_check_header (h) == 0);

    const size_t elem_size = h->elem_size;
    const size_t elem_cap = h->elem_cap;
    const size_t bytes_count_old
        = sizeof (mstd_arr_header) + elem_size * elem_cap;
    const size_t bytes_count_new
        = sizeof (mstd_arr_header) + elem_size * elem_cap_new;

    mstd_arr_header *arr_new = h->alloc.realloc (
        h, h->alloc.resource, bytes_count_old, bytes_count_new);
    if (arr_new == NULL)
        {
            return NULL;
        }
    MSTD_ASSERT (mstd_arr_check_header (arr_new) == 0);

    arr_new->elem_cap = elem_cap_new;
    return (void *)((char *)arr_new + sizeof (mstd_arr_header));
}

MSTD_INTERNAL mstd_arr_header *
mstd_arr_get_header (void *_Nonnull arr)
{
    MSTD_ASSERT (arr);

    mstd_arr_header *h = (void *)((char *)arr - sizeof (mstd_arr_header));
    MSTD_ASSERT (mstd_arr_check_header (h) == 0);

    return h;
}

MSTD_INTERNAL const mstd_arr_header *
mstd_arr_get_header_const (const void *_Nonnull arr)
{
    MSTD_ASSERT (arr);

    const mstd_arr_header *h
        = (const void *)((const char *)arr - sizeof (mstd_arr_header));
    MSTD_ASSERT (mstd_arr_check_header (h) == 0);

    return h;
}

MSTD_API void *
mstd_arr_new_impl (size_t elem_align, size_t elem_size, mstd_alloc alloc)
{
#define MSTD_ARR_INIT_ELEM_CAP 2

    MSTD_ASSERT (alloc.alloc);
    MSTD_ASSERT (alloc.free);
    MSTD_ASSERT (alloc.realloc);
    // Due to the header prepending, larger alignments are not supported
    MSTD_ASSERT (elem_align <= _Alignof (max_align_t));
    MSTD_ASSERT ((elem_align & (elem_align - 1)) == 0);

    const size_t bytes_count
        = sizeof (mstd_arr_header) + MSTD_ARR_INIT_ELEM_CAP * elem_size;
    void *buffer
        = alloc.alloc (alloc.resource, _Alignof (max_align_t), bytes_count);
    if (buffer == NULL)
        {
            return NULL;
        }
    *(mstd_arr_header *)buffer
        = (mstd_arr_header){ .alloc = alloc,
                             .elem_align = elem_align,
                             .elem_size = elem_size,
                             .elem_count = 0,
                             .elem_cap = MSTD_ARR_INIT_ELEM_CAP };
    MSTD_ASSERT (mstd_arr_check_header (buffer) == 0);

    return (char *)(buffer) + sizeof (mstd_arr_header);

#undef MSTD_ARR_INIT_ELEM_CAP
}

MSTD_API void
mstd_arr_delete (void *_Nonnull arr)
{
    MSTD_ASSERT (arr);

    mstd_arr_header *h = mstd_arr_get_header (arr);
    MSTD_ASSERT (mstd_arr_check_header (h) == 0);
    const size_t elem_cap = h->elem_cap;
    const size_t elem_size = h->elem_size;
    const size_t bytes_count = sizeof (mstd_arr_header) + elem_cap * elem_size;
    h->alloc.free (h, h->alloc.resource, bytes_count);
}

MSTD_API void *
mstd_arr_copy (void *_Nonnull arr, mstd_alloc alloc)
{
    MSTD_ASSERT (arr);

    mstd_arr_header *h = mstd_arr_get_header (arr);
    MSTD_ASSERT (mstd_arr_check_header (h) == 0);

    void *new_arr = mstd_arr_new_impl (h->elem_align, h->elem_size, alloc);
    if (new_arr == NULL)
        {
            return NULL;
        }

    MSTD_ASSERT (mstd_arr_check_header (mstd_arr_get_header (new_arr)) == 0);

    new_arr
        = mstd_arr_do_reallocate (mstd_arr_get_header (new_arr), h->elem_cap);
    if (new_arr == NULL)
        {
            return NULL;
        }

    mstd_arr_get_header (new_arr)->elem_count = h->elem_count;

    (void)memcpy (new_arr, arr, h->elem_count * h->elem_size);

    return new_arr;
}

MSTD_API size_t
mstd_arr_len (const void *_Nonnull arr)
{
    MSTD_ASSERT (arr);

    const mstd_arr_header *h = mstd_arr_get_header_const (arr);
    MSTD_ASSERT (mstd_arr_check_header (h) == 0);

    return h->elem_count;
}

MSTD_API size_t
mstd_arr_cap (const void *_Nonnull arr)
{
    MSTD_ASSERT (arr);

    const mstd_arr_header *h = mstd_arr_get_header_const (arr);
    MSTD_ASSERT (mstd_arr_check_header (h) == 0);

    return h->elem_cap;
}

MSTD_API void *
mstd_arr_shrink (void *_Nonnull arr)
{
    MSTD_ASSERT (arr);

    mstd_arr_header *h = (mstd_arr_header *)mstd_arr_get_header (arr);
    MSTD_ASSERT (mstd_arr_check_header (h) == 0);

    const size_t cur_cap = h->elem_cap;
    const size_t pow = upper_power_of_2 (h->elem_count);
    if (cur_cap <= pow)
        {
            return arr;
        }
    return mstd_arr_do_reallocate (h, pow);
}

MSTD_API void *
mstd_arr_shrink_exact (void *_Nonnull arr)
{
    MSTD_ASSERT (arr);

    mstd_arr_header *h = (mstd_arr_header *)mstd_arr_get_header (arr);
    MSTD_ASSERT (mstd_arr_check_header (h) == 0);

    const size_t elem_count = h->elem_count;
    return mstd_arr_do_reallocate (h, elem_count);
}

MSTD_API void *
mstd_arr_fit_exact (void *_Nonnull arr, size_t count)
{
    MSTD_ASSERT (arr);

    mstd_arr_header *h = (mstd_arr_header *)mstd_arr_get_header (arr);
    MSTD_ASSERT (mstd_arr_check_header (h) == 0);

    const size_t elem_cap = h->elem_cap;
    const size_t elem_count = h->elem_count;
    const size_t elem_count_new = elem_count + count;
    if (elem_count_new <= elem_cap)
        {
            return arr;
        }
    return mstd_arr_do_reallocate (h, elem_count_new);
}

MSTD_API void *
mstd_arr_fit (void *_Nonnull arr, size_t count)
{
    MSTD_ASSERT (arr);

    mstd_arr_header *h = (mstd_arr_header *)mstd_arr_get_header (arr);
    MSTD_ASSERT (mstd_arr_check_header (h) == 0);

    const size_t elem_cap = h->elem_cap;
    const size_t elem_count = h->elem_count;
    const size_t elem_count_new = elem_count + count;
    if (elem_count_new <= elem_cap)
        {
            return arr;
        }
    return mstd_arr_do_reallocate (h, upper_power_of_2 (elem_count_new));
}

MSTD_API void
mstd_arr_pop (void *_Nonnull arr)
{
    MSTD_ASSERT (arr);
    MSTD_ASSERT (mstd_arr_len (arr) > 0);

    mstd_arr_header *h = (mstd_arr_header *)mstd_arr_get_header (arr);
    MSTD_ASSERT (mstd_arr_check_header (h) == 0);

    --(h->elem_count);
}

/**
 * @brief Change length of the `arr`;
 * If `new_len` < current length, the length of array is reduced;
 * If `new_len` == current length, nothing changes;
 * If `new_len` > current length, the length of array is increased;
 * When length is increased:
 *   - New elements are not initialized;
 *   - Reallocation may occur if `new_len` > current capacity;
 * @returns Possibly reallocated array;
 */
MSTD_API void *
mstd_arr_resize (void *_Nonnull arr, size_t new_len)
{
    MSTD_ASSERT (arr);
    const size_t cur_len = mstd_arr_len (arr);
    if (cur_len == new_len)
        {
            return arr;
        }

    void *new_arr = arr;
    const size_t cur_cap = mstd_arr_cap (arr);
    if (new_len > cur_cap)
        {
            MSTD_ASSERT (new_len > cur_len);
            new_arr = mstd_arr_fit (arr, new_len - cur_len);
        }
    MSTD_ASSERT (arr);

    mstd_arr_header *h = (mstd_arr_header *)mstd_arr_get_header (new_arr);
    MSTD_ASSERT (mstd_arr_check_header (h) == 0);

    h->elem_count = new_len;

    return new_arr;
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL
#undef MSTD_ERROR_IF_TRUE

#endif // MSTD_ARR_IMPL
