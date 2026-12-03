#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MSTD_TEST_IMPL
#include "include/mstd_test.h"

#define MSTD_ALGO_IMPL
#define MSTD_MAKE_STATIC
#include "include/mstd_algo.h"

#include "include/mstd_macro.h"

static int
int_cmp (const void *l, const void *r)
{
    const int *li = (const int *)l;
    const int *ri = (const int *)r;
    return *li < *ri;
}

static void
check_partitioned_int_cmp (const void *begin, const void *end,
                           const void *boundary, size_t elem_size,
                           const void *p)
{
    for (const char *iter = begin; (const void *)iter < boundary;
         iter += elem_size)
        {
            MSTD_TEST_ASSERT (int_cmp (iter, p));
        }
    for (const char *iter = boundary; (const void *)iter < end;
         iter += elem_size)
        {
            MSTD_TEST_ASSERT (!int_cmp (iter, p));
        }
}

static int
int_p1 (const void *v)
{
    const int *i = (const int *)v;
    return *i < 10;
}

static void
check_partitioned_int_p1 (const void *begin, const void *end,
                          const void *boundary, size_t elem_size)
{
    for (const char *iter = begin; (const void *)iter < boundary;
         iter += elem_size)
        {
            MSTD_TEST_ASSERT (int_p1 (iter));
        }
    for (const char *iter = boundary; (const void *)iter < end;
         iter += elem_size)
        {
            MSTD_TEST_ASSERT (!int_p1 (iter));
        }
}

MSTD_TEST (test_mstd_algo_qsort_empty)
{
    MSTD_MACRO_UNUSED_VAR (env);

    int in[] = { 0 };
    int out[] = { 0 };

    MSTD_TEST_ASSERT_EQ (sizeof (in) / sizeof (int),
                         sizeof (out) / sizeof (int));

    // empty array, begin == end
    mstd_algo_qsort (in, in, sizeof (int), int_cmp);
}

MSTD_TEST (test_mstd_algo_qsort_trivial)
{
    MSTD_MACRO_UNUSED_VAR (env);

    int in[] = { 1 };
    int out[] = { 1 };

    MSTD_TEST_ASSERT_EQ (sizeof (in) / sizeof (int),
                         sizeof (out) / sizeof (int));
    const size_t count = sizeof (in) / sizeof (int);

    mstd_algo_qsort (in, in + count, sizeof (int), int_cmp);

    for (size_t i = 0; i < count; ++i)
        {
            MSTD_TEST_ASSERT_EQ (in[i], out[i]);
        }
}

MSTD_TEST (test_mstd_algo_qsort_sorted)
{
    MSTD_MACRO_UNUSED_VAR (env);

    {
        int in[] = { 1, 2 };
        int out[] = { 1, 2 };

        MSTD_TEST_ASSERT_EQ (sizeof (in) / sizeof (int),
                             sizeof (out) / sizeof (int));
        const size_t count = sizeof (in) / sizeof (int);

        mstd_algo_qsort (in, in + count, sizeof (int), int_cmp);

        for (size_t i = 0; i < count; ++i)
            {
                MSTD_TEST_ASSERT_EQ (in[i], out[i]);
            }
    }

    {
        int in[] = { 1, 2, 3 };
        int out[] = { 1, 2, 3 };

        MSTD_TEST_ASSERT_EQ (sizeof (in) / sizeof (int),
                             sizeof (out) / sizeof (int));
        const size_t count = sizeof (in) / sizeof (int);

        mstd_algo_qsort (in, in + count, sizeof (int), int_cmp);

        for (size_t i = 0; i < count; ++i)
            {
                MSTD_TEST_ASSERT_EQ (in[i], out[i]);
            }
    }

    {
        int in[] = { 1, 2, 3, 4, 5, 6, 7, 8 };
        int out[] = { 1, 2, 3, 4, 5, 6, 7, 8 };

        MSTD_TEST_ASSERT_EQ (sizeof (in) / sizeof (int),
                             sizeof (out) / sizeof (int));
        const size_t count = sizeof (in) / sizeof (int);

        mstd_algo_qsort (in, in + count, sizeof (int), int_cmp);

        for (size_t i = 0; i < count; ++i)
            {
                MSTD_TEST_ASSERT_EQ (in[i], out[i]);
            }
    }
}

MSTD_TEST (test_mstd_algo_qsort_reversed)
{
    MSTD_MACRO_UNUSED_VAR (env);

    {
        int in[] = { 2, 1 };
        int out[] = { 1, 2 };

        MSTD_TEST_ASSERT_EQ (sizeof (in) / sizeof (int),
                             sizeof (out) / sizeof (int));
        const size_t count = sizeof (in) / sizeof (int);

        mstd_algo_qsort (in, in + count, sizeof (int), int_cmp);

        for (size_t i = 0; i < count; ++i)
            {
                MSTD_TEST_ASSERT_EQ (in[i], out[i]);
            }
    }

    {
        int in[] = { 3, 2, 1 };
        int out[] = { 1, 2, 3 };

        MSTD_TEST_ASSERT_EQ (sizeof (in) / sizeof (int),
                             sizeof (out) / sizeof (int));
        const size_t count = sizeof (in) / sizeof (int);

        mstd_algo_qsort (in, in + count, sizeof (int), int_cmp);

        for (size_t i = 0; i < count; ++i)
            {
                MSTD_TEST_ASSERT_EQ (in[i], out[i]);
            }
    }

    {
        int in[] = { 8, 7, 6, 5, 4, 3, 2, 1 };
        int out[] = { 1, 2, 3, 4, 5, 6, 7, 8 };

        MSTD_TEST_ASSERT_EQ (sizeof (in) / sizeof (int),
                             sizeof (out) / sizeof (int));
        const size_t count = sizeof (in) / sizeof (int);

        mstd_algo_qsort (in, in + count, sizeof (int), int_cmp);

        for (size_t i = 0; i < count; ++i)
            {
                MSTD_TEST_ASSERT_EQ (in[i], out[i]);
            }
    }
}

MSTD_TEST (test_mstd_algo_qsort_repeated)
{
    MSTD_MACRO_UNUSED_VAR (env);

    {
        int in[] = { 6, 5, 7, 5, 8 };
        int out[] = { 5, 5, 6, 7, 8 };

        MSTD_TEST_ASSERT_EQ (sizeof (in) / sizeof (int),
                             sizeof (out) / sizeof (int));
        const size_t count = sizeof (in) / sizeof (int);

        mstd_algo_qsort (in, in + count, sizeof (int), int_cmp);

        for (size_t i = 0; i < count; ++i)
            {
                MSTD_TEST_ASSERT_EQ (in[i], out[i]);
            }
    }

    {
        int in[] = { 7, 8, 6, 8, 5, 7, 6, 5, 8 };
        int out[] = { 5, 5, 6, 6, 7, 7, 8, 8, 8 };

        MSTD_TEST_ASSERT_EQ (sizeof (in) / sizeof (int),
                             sizeof (out) / sizeof (int));
        const size_t count = sizeof (in) / sizeof (int);

        mstd_algo_qsort (in, in + count, sizeof (int), int_cmp);

        for (size_t i = 0; i < count; ++i)
            {
                MSTD_TEST_ASSERT_EQ (in[i], out[i]);
            }
    }

    {
        int in[] = { 1, 5, 2, 5, 3, 5, 4, 5, 6, 5, 7, 5, 8 };
        int out[] = { 1, 2, 3, 4, 5, 5, 5, 5, 5, 5, 6, 7, 8 };

        MSTD_TEST_ASSERT_EQ (sizeof (in) / sizeof (int),
                             sizeof (out) / sizeof (int));
        const size_t count = sizeof (in) / sizeof (int);

        mstd_algo_qsort (in, in + count, sizeof (int), int_cmp);

        for (size_t i = 0; i < count; ++i)
            {
                MSTD_TEST_ASSERT_EQ (in[i], out[i]);
            }
    }

    {
        int in[] = { 3, 3, 3, 3, 3, 3 };
        int out[] = { 3, 3, 3, 3, 3, 3 };

        MSTD_TEST_ASSERT_EQ (sizeof (in) / sizeof (int),
                             sizeof (out) / sizeof (int));
        const size_t count = sizeof (in) / sizeof (int);

        mstd_algo_qsort (in, in + count, sizeof (int), int_cmp);

        for (size_t i = 0; i < count; ++i)
            {
                MSTD_TEST_ASSERT_EQ (in[i], out[i]);
            }
    }
}

MSTD_TEST (test_mstd_algo_lower_bound_empty)
{
    MSTD_MACRO_UNUSED_VAR (env);

    int in[] = { 1 };

    int needle = 10;
    void *res = mstd_algo_lower_bound (in, in, sizeof (int), int_cmp, &needle);
    const void *res_const
        = mstd_algo_lower_bound_const (in, in, sizeof (int), int_cmp, &needle);

    MSTD_TEST_ASSERT_EQ (res, res_const);
    MSTD_TEST_ASSERT_EQ (res, in);
    MSTD_TEST_ASSERT_EQ (res_const, in);
}

MSTD_TEST (test_mstd_algo_lower_bound_trivial)
{
    MSTD_MACRO_UNUSED_VAR (env);

    int in[] = { 1 };
    const size_t count = sizeof (in) / sizeof (int);

    void *res
        = mstd_algo_lower_bound (in, in + count, sizeof (int), int_cmp, in);
    const void *res_const = mstd_algo_lower_bound_const (
        in, in + count, sizeof (int), int_cmp, in);
    MSTD_TEST_ASSERT_EQ (res, res_const);
    MSTD_TEST_ASSERT_EQ (res, in);
    MSTD_TEST_ASSERT_EQ (res_const, in);

    int needle = 2;
    res = mstd_algo_lower_bound (in, in + count, sizeof (int), int_cmp,
                                 &needle);
    res_const = mstd_algo_lower_bound_const (in, in + count, sizeof (int),
                                             int_cmp, &needle);
    MSTD_TEST_ASSERT_EQ (res, res_const);
    MSTD_TEST_ASSERT_EQ (res, in + count);
    MSTD_TEST_ASSERT_EQ (res_const, in + count);
}

MSTD_TEST (test_mstd_algo_lower_bound)
{
    MSTD_MACRO_UNUSED_VAR (env);

    int in[] = { 1, 3, 5, 7, 9, 11 };
    const size_t count = sizeof (in) / sizeof (int);

    for (size_t i = 0; i < count * 2; ++i)
        {
            int needle = (int)i;
            int expected = (needle & ~0x1) / 2;

            void *res = mstd_algo_lower_bound (in, in + count, sizeof (int),
                                               int_cmp, &needle);
            const void *res_const = mstd_algo_lower_bound_const (
                in, in + count, sizeof (int), int_cmp, &needle);

            MSTD_TEST_ASSERT_EQ (res, res_const);
            MSTD_TEST_ASSERT_EQ (res, in + expected);
            MSTD_TEST_ASSERT_EQ (res_const, in + expected);
        }
}

MSTD_TEST (test_mstd_algo_upper_bound_empty)
{
    MSTD_MACRO_UNUSED_VAR (env);

    int in[] = { 0 };

    int needle = 10;
    void *res = mstd_algo_upper_bound (in, in, sizeof (int), int_cmp, &needle);
    const void *res_const
        = mstd_algo_upper_bound_const (in, in, sizeof (int), int_cmp, &needle);

    MSTD_TEST_ASSERT_EQ (res, res_const);
    MSTD_TEST_ASSERT_EQ (res, in);
    MSTD_TEST_ASSERT_EQ (res_const, in);
}

MSTD_TEST (test_mstd_algo_upper_bound_trivial)
{
    MSTD_MACRO_UNUSED_VAR (env);

    int in[] = { 1 };
    const size_t count = sizeof (in) / sizeof (int);

    int needle = in[0];
    void *res
        = mstd_algo_upper_bound (in, in + count, sizeof (int), int_cmp, in);
    const void *res_const = mstd_algo_upper_bound_const (
        in, in + count, sizeof (int), int_cmp, in);
    MSTD_TEST_ASSERT_EQ (res, res_const);
    MSTD_TEST_ASSERT_EQ (res, in + count);
    MSTD_TEST_ASSERT_EQ (res_const, in + count);

    needle = 2;
    res = mstd_algo_upper_bound (in, in + count, sizeof (int), int_cmp,
                                 &needle);
    res_const = mstd_algo_upper_bound_const (in, in + count, sizeof (int),
                                             int_cmp, &needle);
    MSTD_TEST_ASSERT_EQ (res, res_const);
    MSTD_TEST_ASSERT_EQ (res, in + count);
    MSTD_TEST_ASSERT_EQ (res_const, in + count);

    needle = 0;
    res = mstd_algo_upper_bound (in, in + count, sizeof (int), int_cmp,
                                 &needle);
    res_const = mstd_algo_upper_bound_const (in, in + count, sizeof (int),
                                             int_cmp, &needle);
    MSTD_TEST_ASSERT_EQ (res, res_const);
    MSTD_TEST_ASSERT_EQ (res, in);
    MSTD_TEST_ASSERT_EQ (res_const, in);
}

MSTD_TEST (test_mstd_algo_upper_bound)
{
    MSTD_MACRO_UNUSED_VAR (env);

    int in[] = { 1, 3, 5, 7, 9, 11 };
    const size_t count = sizeof (in) / sizeof (int);

    for (size_t i = 0; i < count * 2; ++i)
        {
            int needle = (int)i;
            int expected = (needle + 1) / 2;

            void *res = mstd_algo_upper_bound (in, in + count, sizeof (int),
                                               int_cmp, &needle);
            const void *res_const = mstd_algo_upper_bound_const (
                in, in + count, sizeof (int), int_cmp, &needle);

            MSTD_TEST_ASSERT_EQ (res, res_const);
            MSTD_TEST_ASSERT_EQ (res, in + expected);
            MSTD_TEST_ASSERT_EQ (res_const, in + expected);
        }
}

MSTD_TEST (test_mstd_algo_partition_empty)
{
    MSTD_MACRO_UNUSED_VAR (env);

    {
        int in[] = { 0 };
        const size_t count = sizeof (in) / sizeof (int);

        void *res = mstd_algo_partition (in, in + count, sizeof (int), int_p1);
        check_partitioned_int_p1 (in, in + count, res, sizeof (int));
    }

    {
        int in[] = { 0 };
        const size_t count = sizeof (in) / sizeof (int);

        int param = 10;
        void *res = mstd_algo_partition_param (in, in + count, sizeof (int),
                                               int_cmp, &param);
        check_partitioned_int_cmp (in, in + count, res, sizeof (int), &param);
    }
}

MSTD_TEST (test_mstd_algo_partition_trivial)
{
    MSTD_MACRO_UNUSED_VAR (env);

    {
        int in[] = { 1 };
        const size_t count = sizeof (in) / sizeof (int);

        void *res = mstd_algo_partition (in, in + count, sizeof (int), int_p1);
        check_partitioned_int_p1 (in, in + count, res, sizeof (int));
    }

    {
        int in[] = { 1 };
        const size_t count = sizeof (in) / sizeof (int);

        int param = 10;
        void *res = mstd_algo_partition_param (in, in + count, sizeof (int),
                                               int_cmp, &param);
        check_partitioned_int_cmp (in, in + count, res, sizeof (int), &param);
    }

    {
        int in[] = { 11 };
        const size_t count = sizeof (in) / sizeof (int);

        void *res = mstd_algo_partition (in, in + count, sizeof (int), int_p1);
        check_partitioned_int_p1 (in, in + count, res, sizeof (int));
    }

    {
        int in[] = { 11 };
        const size_t count = sizeof (in) / sizeof (int);

        int param = 10;
        void *res = mstd_algo_partition_param (in, in + count, sizeof (int),
                                               int_cmp, &param);
        check_partitioned_int_cmp (in, in + count, res, sizeof (int), &param);
    }

    {
        int in[] = { 1, 11 };
        const size_t count = sizeof (in) / sizeof (int);

        void *res = mstd_algo_partition (in, in + count, sizeof (int), int_p1);
        check_partitioned_int_p1 (in, in + count, res, sizeof (int));
    }

    {
        int in[] = { 1, 11 };
        const size_t count = sizeof (in) / sizeof (int);

        int param = 10;
        void *res = mstd_algo_partition_param (in, in + count, sizeof (int),
                                               int_cmp, &param);
        check_partitioned_int_cmp (in, in + count, res, sizeof (int), &param);
    }

    {
        int in[] = { 1, 11, 111 };
        const size_t count = sizeof (in) / sizeof (int);

        void *res = mstd_algo_partition (in, in + count, sizeof (int), int_p1);
        check_partitioned_int_p1 (in, in + count, res, sizeof (int));
    }

    {
        int in[] = { 1, 11, 111 };
        const size_t count = sizeof (in) / sizeof (int);

        int param = 10;
        void *res = mstd_algo_partition_param (in, in + count, sizeof (int),
                                               int_cmp, &param);
        check_partitioned_int_cmp (in, in + count, res, sizeof (int), &param);
    }
}

MSTD_TEST (test_mstd_algo_partition)
{
    MSTD_MACRO_UNUSED_VAR (env);

    {
        int in[] = { 10, 1 };
        const size_t count = sizeof (in) / sizeof (int);

        void *res = mstd_algo_partition (in, in + count, sizeof (int), int_p1);
        check_partitioned_int_p1 (in, in + count, res, sizeof (int));
    }

    {
        int in[] = { 10, 1 };
        const size_t count = sizeof (in) / sizeof (int);

        int param = 10;
        void *res = mstd_algo_partition_param (in, in + count, sizeof (int),
                                               int_cmp, &param);
        check_partitioned_int_cmp (in, in + count, res, sizeof (int), &param);
    }

    {
        int in[] = { 10, 1, 11 };
        const size_t count = sizeof (in) / sizeof (int);

        void *res = mstd_algo_partition (in, in + count, sizeof (int), int_p1);
        check_partitioned_int_p1 (in, in + count, res, sizeof (int));
    }

    {
        int in[] = { 10, 1, 11 };
        const size_t count = sizeof (in) / sizeof (int);

        int param = 10;
        void *res = mstd_algo_partition_param (in, in + count, sizeof (int),
                                               int_cmp, &param);
        check_partitioned_int_cmp (in, in + count, res, sizeof (int), &param);
    }

    {
        int in[] = { 10, 1, 11, 0 };
        const size_t count = sizeof (in) / sizeof (int);

        void *res = mstd_algo_partition (in, in + count, sizeof (int), int_p1);
        check_partitioned_int_p1 (in, in + count, res, sizeof (int));
    }

    {
        int in[] = { 10, 1, 11, 0 };
        const size_t count = sizeof (in) / sizeof (int);

        int param = 10;
        void *res = mstd_algo_partition_param (in, in + count, sizeof (int),
                                               int_cmp, &param);
        check_partitioned_int_cmp (in, in + count, res, sizeof (int), &param);
    }

    {
        int in[] = { 10, 1, 11, 0, 5, 13 };
        const size_t count = sizeof (in) / sizeof (int);

        void *res = mstd_algo_partition (in, in + count, sizeof (int), int_p1);
        check_partitioned_int_p1 (in, in + count, res, sizeof (int));
    }

    {
        int in[] = { 10, 1, 11, 0, 5, 13 };
        const size_t count = sizeof (in) / sizeof (int);

        int param = 10;
        void *res = mstd_algo_partition_param (in, in + count, sizeof (int),
                                               int_cmp, &param);
        check_partitioned_int_cmp (in, in + count, res, sizeof (int), &param);
    }
}

MSTD_TEST_SUITE (test_suite_mstd_algo, test_mstd_algo_qsort_empty,
                 test_mstd_algo_qsort_trivial, test_mstd_algo_qsort_sorted,
                 test_mstd_algo_qsort_reversed, test_mstd_algo_qsort_repeated,
                 test_mstd_algo_lower_bound_empty,
                 test_mstd_algo_lower_bound_trivial,
                 test_mstd_algo_lower_bound, test_mstd_algo_upper_bound_empty,
                 test_mstd_algo_upper_bound_trivial,
                 test_mstd_algo_upper_bound, test_mstd_algo_partition_empty,
                 test_mstd_algo_partition_trivial, test_mstd_algo_partition);

static void
mstd_algo_pretest (mstd_test test, void *_Nullable env,
                   mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (env);
    MSTD_MACRO_UNUSED_VAR (params);
    printf ("Running test %s \n", test.name);
}

static void
mstd_algo_posttest (mstd_test test, void *_Nullable env,
                    mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (test);
    MSTD_MACRO_UNUSED_VAR (env);
    MSTD_MACRO_UNUSED_VAR (params);
}

int
main (void)
{
    if (mstd_test_suite_run (test_suite_mstd_algo, NULL, MSTD_TEST_PARAMS_NONE,
                             mstd_algo_pretest, mstd_algo_posttest)
        != 0)
        {
            return EXIT_FAILURE;
        }
    return EXIT_SUCCESS;
}
