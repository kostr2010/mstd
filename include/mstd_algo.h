#ifndef MSTD_ALGO_H_INCLUDE_GUARD
#define MSTD_ALGO_H_INCLUDE_GUARD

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

// NOTE: All array-based algorithms rely on 6.5.8 [Relational operators]
// ...If two pointers to object types both point to the same object, or
// both point one past the last element of the same array object, they
// compare equal. If the objects pointed to are members of the same
// aggregate object, pointers to structure members declared later compare
// greater than pointers to members declared earlier in the structure, and
// pointers to array elements with larger subscript values compare greater
// than pointers to elements of the same array with lower subscript values.
// ...If the expression P points to an element of an array object and the
// expression Q points to the last element of the same array object, the
// pointer expression Q+1 compares greater than P. In all other cases, the
// behavior is undefined.

/**
 * @brief Sort an array `[begin, end)` using predicate `cmp`;
 * `begin` is a pointer to the first element of the array;
 * `end` is a pointer to the element-after-last of the same array;
 * Array consists of elements of type `T`;
 * `elem_size` is equal to `sizeof(T)`;
 * `cmp` returns non-zero if `l` is ordered before `r`, zero otherwise;
 * `cmp` expects two arguments of type `const T*`;
 * O(N logN) complexity;
 */
MSTD_API void mstd_algo_qsort (void *_Nonnull begin, void *_Nonnull end,
                               size_t elem_size,
                               int (*cmp) (const void *l, const void *r));
/**
 * @brief Given partitioned array `[begin, end)`, find lower bound of `val`;
 * `begin` is a pointer to the first element of the array;
 * `end` is a pointer to the element-after-last of the same array;
 * Array must be partitioned with respect to `bool(cmp(i, val))`;
 * An array [begin, end) is partitioned with respect to a predicate `p` if:
 * Exists a point `b` such that:
 * For any `e` in `[begin, b)` expression `p(e)` is non-zero (true);
 * For any `e` in `[b, end)` expression `p(e)` is zero (false);
 * Array consists of elements of type `T`;
 * `elem_size` is equal to `sizeof(T)`;
 * `cmp` returns non-zero if `l` is ordered before `r`, zero otherwise;
 * `cmp` expects two arguments of type `const T*`;
 * O(logN) complexity;
 * @returns Pointer to the first element not ordered before `val` or `end`;
 */
MSTD_API void *mstd_algo_lower_bound (
    void *_Nonnull begin, void *_Nonnull end, size_t elem_size,
    int (*cmp) (const void *l, const void *r), const void *_Nonnull val);
MSTD_API const void *mstd_algo_lower_bound_const (
    const void *_Nonnull begin, const void *_Nonnull end, size_t elem_size,
    int (*cmp) (const void *l, const void *r), const void *_Nonnull val);

/**
 * @brief Given partitioned array `[begin, end)`, find lower bound of `val`;
 * `begin` is a pointer to the first element of the array;
 * `end` is a pointer to the element-after-last of the same array;
 * Array must be partitioned with respect to `bool(cmp(i, val))`;
 * An array [begin, end) is partitioned with respect to a predicate `p` if:
 * Exists a point `b` such that:
 * For any `e` in `[begin, b)` expression `p(e)` is non-zero (true);
 * For any `e` in `[b, end)` expression `p(e)` is zero (false);
 * Array consists of elements of type `T`;
 * `elem_size` is equal to `sizeof(T)`;
 * `cmp` returns non-zero if `l` is ordered before `r`, zero otherwise;
 * `cmp` expects two arguments of type `const T*`;
 * O(logN) complexity;
 * @returns Pointer to the first element ordered after `val` or `end`;
 */
MSTD_API void *mstd_algo_upper_bound (
    void *_Nonnull begin, void *_Nonnull end, size_t elem_size,
    int (*cmp) (const void *l, const void *r), const void *_Nonnull val);
MSTD_API const void *mstd_algo_upper_bound_const (
    const void *_Nonnull begin, const void *_Nonnull end, size_t elem_size,
    int (*cmp) (const void *l, const void *r), const void *_Nonnull val);

/**
 * @brief Partition an array `[begin, end)` using predicate `p`;
 * `begin` is a pointer to the first element of the array;
 * `end` is a pointer to the element-after-last of the same array;
 * Array consists of elements of type `T`;
 * `elem_size` is equal to `sizeof(T)`;
 * An array [begin, end) is partitioned with respect to a predicate `p` if:
 * Exists a point `b` such that:
 * For any `e` in `[begin, b)` expression `p(e)` is non-zero (true);
 * For any `e` in `[b, end)` expression `p(e)` is zero (false);
 * O(N) complexity;
 * @returns Point `b` represented by a pointer;
 */
MSTD_API void *mstd_algo_partition (void *_Nonnull begin, void *_Nonnull end,
                                    size_t elem_size,
                                    int (*p) (const void *v));
/**
 * @brief Same as `mstd_algo_partition`, but predicate is parametrized;
 * `param` is passed to predicate `p` as second argument;
 * `param` should NOT point to an element of an array `[begin, end)`;
 */
MSTD_API void *mstd_algo_partition_param (
    void *_Nonnull begin, void *_Nonnull end, size_t elem_size,
    int (*p) (const void *v, const void *param), const void *_Nullable param);

// MSTD_API void *mstd_algo_stable_partition (void *_Nonnull begin,
//                                                 void *_Nonnull end,
//                                                 size_t elem_size,
//                                                 int (*p) (const void *v));

// MSTD_API void *mstd_algo_stable_partition_param (
//     void *_Nonnull begin, void *_Nonnull end, size_t elem_size,
//     int (*p) (const void *v, const void *param), const void *_Nullable
//     param);

#undef MSTD_API

#endif // MSTD_ALGO_H_INCLUDE_GUARD

#ifdef MSTD_ALGO_IMPL

#include <assert.h>
#define MSTD_ASSERT(cond) assert (cond)

#include <string.h>

#ifdef MSTD_MAKE_STATIC
#define MSTD_API static
#else
#define MSTD_API extern
#endif // MSTD_MAKE_STATIC

#define MSTD_INTERNAL static inline

MSTD_INTERNAL void
mstd_algo_swap_bytewise (void *l, void *r, size_t data_size)
{
#define SCRATCH_SIZE 256

    MSTD_ASSERT (l != NULL);
    MSTD_ASSERT (r != NULL);
    MSTD_ASSERT (data_size != 0);

    // Fastpath for small data;
    if (data_size <= SCRATCH_SIZE)
        {
            // scratch arena to quickly swap small enough values
            char scratch[SCRATCH_SIZE] = { 0 };
            memcpy (scratch, l, data_size);
            memcpy (l, r, data_size);
            memcpy (r, scratch, data_size);
        }
    // Slowpath;
    else
        {
            for (size_t i = 0; i < data_size; ++i)
                {
                    char *cl = (char *)l + i;
                    char *cr = (char *)r + i;
                    char tmp = *cl;
                    *cl = *cr;
                    *cr = tmp;
                }
        }
#undef SCRATCH_SIZE
}

MSTD_INTERNAL
void *
mstd_algo_qsort_lomuto_partition (void *begin, void *end, void *pivot,
                                  size_t elem_size,
                                  int (*cmp) (const void *l, const void *r))
{
    MSTD_ASSERT (begin != NULL);
    MSTD_ASSERT (end != NULL);
    MSTD_ASSERT (pivot != NULL);
    MSTD_ASSERT (cmp != NULL);
    MSTD_ASSERT (elem_size != 0);
    MSTD_ASSERT (begin < end);
    MSTD_ASSERT (pivot >= begin);
    MSTD_ASSERT (pivot < end);
    MSTD_ASSERT ((size_t)((char *)end - (char *)begin) % elem_size == 0);

    // Initialize pointer `boundary` at the start;
    // It represents the boundary of elements strictly smaller than the pivot;
    char *boundary = begin;

    // Traverse the array using pointer `iter`;
    for (char *iter = begin; iter < (char *)end; iter += elem_size)
        {
            // If `*iter < *pivot`, swap `*boundary` with `*iter`;
            if (!cmp (iter, pivot))
                {
                    continue;
                }
            // Fastpath for when iter == boundary;
            if (boundary == iter)
                {
                    // Increment `iter`;
                    boundary += elem_size;
                    continue;
                }
            // Move pointer to the pivot if pointed to value changes;
            if (iter == pivot)
                {
                    pivot = boundary;
                }
            else if (boundary == pivot)
                {
                    pivot = iter;
                }
            mstd_algo_swap_bytewise (iter, boundary, elem_size);
            // Increment `iter`;
            boundary += elem_size;
        }

    // Swap `*boundary` with the `*pivot`;
    mstd_algo_swap_bytewise (pivot, boundary, elem_size);

    return boundary;
}

MSTD_API void
mstd_algo_qsort (void *_Nonnull begin, void *_Nonnull end, size_t elem_size,
                 int (*cmp) (const void *l, const void *r))
{
    MSTD_ASSERT (begin != NULL);
    MSTD_ASSERT (end != NULL);
    MSTD_ASSERT (elem_size != 0);
    MSTD_ASSERT (cmp != NULL);
    MSTD_ASSERT (begin <= end);
    MSTD_ASSERT ((size_t)((char *)end - (char *)begin) % elem_size == 0);

    size_t count = (size_t)((char *)end - (char *)begin) / elem_size;

    if (count < 2)
        {
            return;
        }

    // TODO: Maybe set pivot to median element for better performance;
    void *pivot = (char *)begin + elem_size * (count / 2);
    void *partition
        = mstd_algo_qsort_lomuto_partition (begin, end, pivot, elem_size, cmp);

    mstd_algo_qsort (begin, partition, elem_size, cmp);
    mstd_algo_qsort ((char *)partition + elem_size, end, elem_size, cmp);
}

MSTD_INTERNAL
size_t
mstd_algo_lower_bound_impl (const char *_Nonnull begin,
                            const char *_Nonnull end, size_t elem_size,
                            int (*cmp) (const void *l, const void *r),
                            const void *_Nonnull val)
{
    MSTD_ASSERT (begin != NULL);
    MSTD_ASSERT (end != NULL);
    MSTD_ASSERT (elem_size != 0);
    MSTD_ASSERT (cmp != NULL);
    MSTD_ASSERT (val != NULL);
    MSTD_ASSERT (begin <= end);
    MSTD_ASSERT ((size_t)(end - begin) % elem_size == 0);

    if (begin == end)
        {
            return 0;
        }

    const char *l = begin;
    const char *r = end - elem_size;
    const char *res = end;

    while (l <= r)
        {
            const size_t idx = ((size_t)(r - l) / elem_size / 2);
            const char *mid = l + idx * elem_size;
            MSTD_ASSERT ((size_t)(mid - begin) % elem_size == 0);

            if (!cmp (mid, val))
                {
                    res = mid;
                    r = mid - elem_size;
                }
            else
                {
                    l = mid + elem_size;
                }
        }

    return (size_t)(res - begin) / elem_size;
}

MSTD_API void *
mstd_algo_lower_bound (void *_Nonnull begin, void *_Nonnull end,
                       size_t elem_size,
                       int (*cmp) (const void *l, const void *r),
                       const void *_Nonnull val)
{
    size_t res = mstd_algo_lower_bound_impl (begin, end, elem_size, cmp, val);

    return (char *)begin + res * elem_size;
}

MSTD_API const void *
mstd_algo_lower_bound_const (const void *_Nonnull begin,
                             const void *_Nonnull end, size_t elem_size,
                             int (*cmp) (const void *l, const void *r),
                             const void *_Nonnull val)
{
    size_t res = mstd_algo_lower_bound_impl (begin, end, elem_size, cmp, val);

    return (const char *)begin + res * elem_size;
}

MSTD_INTERNAL
size_t
mstd_algo_upper_bound_impl (const char *_Nonnull begin,
                            const char *_Nonnull end, size_t elem_size,
                            int (*cmp) (const void *l, const void *r),
                            const void *_Nonnull val)
{
    MSTD_ASSERT (begin != NULL);
    MSTD_ASSERT (end != NULL);
    MSTD_ASSERT (elem_size != 0);
    MSTD_ASSERT (cmp != NULL);
    MSTD_ASSERT (val != NULL);
    MSTD_ASSERT (begin <= end);
    MSTD_ASSERT ((size_t)(end - begin) % elem_size == 0);

    if (begin == end)
        {
            return 0;
        }

    const char *l = begin;
    const char *r = end - elem_size;
    const char *res = end;

    while (l <= r)
        {
            const size_t idx = ((size_t)(r - l) / elem_size / 2);
            const char *mid = l + idx * elem_size;
            MSTD_ASSERT ((size_t)(mid - begin) % elem_size == 0);

            if (cmp (val, mid))
                {
                    res = mid;
                    r = mid - elem_size;
                }
            else
                {
                    l = mid + elem_size;
                }
        }

    return (size_t)(res - begin) / elem_size;
}

MSTD_API void *
mstd_algo_upper_bound (void *_Nonnull begin, void *_Nonnull end,
                       size_t elem_size,
                       int (*cmp) (const void *l, const void *r),
                       const void *_Nonnull val)
{
    size_t res = mstd_algo_upper_bound_impl (begin, end, elem_size, cmp, val);

    return (char *)begin + res * elem_size;
}

MSTD_API const void *
mstd_algo_upper_bound_const (const void *_Nonnull begin,
                             const void *_Nonnull end, size_t elem_size,
                             int (*cmp) (const void *l, const void *r),
                             const void *_Nonnull val)
{
    size_t res = mstd_algo_upper_bound_impl (begin, end, elem_size, cmp, val);

    return (const char *)begin + res * elem_size;
}

MSTD_API void *
mstd_algo_partition (void *_Nonnull begin, void *_Nonnull end,
                     size_t elem_size, int (*p) (const void *v))
{
    MSTD_ASSERT (begin != NULL);
    MSTD_ASSERT (end != NULL);
    MSTD_ASSERT (p != NULL);
    MSTD_ASSERT (elem_size != 0);
    MSTD_ASSERT (begin < end);
    MSTD_ASSERT ((size_t)((char *)end - (char *)begin) % elem_size == 0);

    char *boundary = begin;

    for (char *iter = begin; iter < (char *)end; iter += elem_size)
        {
            if (!p (iter))
                {
                    continue;
                }
            if (boundary != iter)
                {
                    mstd_algo_swap_bytewise (iter, boundary, elem_size);
                }
            boundary += elem_size;
        }

    return boundary;
}

MSTD_API void *
mstd_algo_partition_param (void *_Nonnull begin, void *_Nonnull end,
                           size_t elem_size,
                           int (*p) (const void *v, const void *param),
                           const void *_Nullable param)
{
    MSTD_ASSERT (begin != NULL);
    MSTD_ASSERT (end != NULL);
    MSTD_ASSERT (p != NULL);
    MSTD_ASSERT (elem_size != 0);
    MSTD_ASSERT (begin < end);
    MSTD_ASSERT ((size_t)((char *)end - (char *)begin) % elem_size == 0);
    MSTD_ASSERT (param < begin || param >= end);

    char *boundary = begin;

    for (char *iter = begin; iter < (char *)end; iter += elem_size)
        {
            if (!p (iter, param))
                {
                    continue;
                }
            if (boundary != iter)
                {
                    mstd_algo_swap_bytewise (iter, boundary, elem_size);
                }
            boundary += elem_size;
        }

    return boundary;
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL
#undef MSTD_ERROR_IF_TRUE

#endif // MSTD_ALGO_IMPL
