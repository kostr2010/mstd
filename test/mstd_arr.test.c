#include <stdio.h>
#include <stdlib.h>

#define MSTD_ARR_IMPL
#include "include/mstd_arr.h"

#define MSTD_TEST_IMPL
#include "include/mstd_test.h"

#include "include/mstd_macro.h"
#include "test/util/custom_allocators.h"

MSTD_TEST (test_mstd_arr_empty)
{
    const mstd_alloc alloc = *((mstd_alloc *)(env));
    int *a = NULL;

    MSTD_MACRO_SCOPE (a = mstd_arr_new (int, alloc), mstd_arr_delete (a))
    {
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 0);
    }
}

MSTD_TEST (test_mstd_arr_basic)
{
    const mstd_alloc alloc = *((mstd_alloc *)(env));
    unsigned *a = NULL;

    MSTD_MACRO_SCOPE (a = mstd_arr_new (unsigned, alloc), mstd_arr_delete (a))
    {
        MSTD_TEST_ASSERT (a);

        static const unsigned TARGET_LEN = 10;
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 0);
        unsigned *a_new = mstd_arr_fit (a, TARGET_LEN);
        MSTD_TEST_ASSERT (a_new);
        a = a_new;
        for (unsigned i = 0; i < TARGET_LEN; ++i)
            {
                MSTD_TEST_ASSERT (mstd_arr_len (a) == i);
                MSTD_TEST_ASSERT (mstd_arr_cap (a) >= mstd_arr_len (a));
                mstd_arr_push (a, i);
                MSTD_TEST_ASSERT (mstd_arr_len (a) == i + 1);
                MSTD_TEST_ASSERT (mstd_arr_cap (a) >= mstd_arr_len (a));
            }
        MSTD_TEST_ASSERT (mstd_arr_len (a) == TARGET_LEN);
        MSTD_TEST_ASSERT (mstd_arr_cap (a) >= TARGET_LEN);
        for (unsigned i = TARGET_LEN; i > 0; --i)
            {
                MSTD_TEST_ASSERT (mstd_arr_len (a) == i);
                MSTD_TEST_ASSERT (mstd_arr_cap (a) >= mstd_arr_len (a));
                mstd_arr_pop (a);
                MSTD_TEST_ASSERT (mstd_arr_len (a) == i - 1);
                MSTD_TEST_ASSERT (mstd_arr_cap (a) >= mstd_arr_len (a));
            }
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 0);
    }
}

MSTD_TEST (test_mstd_arr_resizing)
{
    const mstd_alloc alloc = *((mstd_alloc *)(env));
    int *a = NULL;

    MSTD_MACRO_SCOPE (a = mstd_arr_new (int, alloc), mstd_arr_delete (a))
    {
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 0);
        a = mstd_arr_shrink (a);
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 0);
        MSTD_TEST_ASSERT (mstd_arr_cap (a) > 0);
        a = mstd_arr_fit (a, 7);
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_cap (a) > mstd_arr_len (a));
        MSTD_TEST_ASSERT ((mstd_arr_cap (a) & (mstd_arr_cap (a) - 1)) == 0);
        a = mstd_arr_fit_exact (a, 37);
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_cap (a) > mstd_arr_len (a));
        MSTD_TEST_ASSERT ((mstd_arr_cap (a) & (mstd_arr_cap (a) - 1)) != 0);
        size_t old_cap = mstd_arr_cap (a);
        a = mstd_arr_shrink (a);
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_cap (a) > mstd_arr_len (a));
        MSTD_TEST_ASSERT (mstd_arr_cap (a) < old_cap);
        MSTD_TEST_ASSERT ((mstd_arr_cap (a) & (mstd_arr_cap (a) - 1)) == 0);
    }

    MSTD_MACRO_SCOPE (a = mstd_arr_new (int, alloc), mstd_arr_delete (a))
    {
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 0);
        a = mstd_arr_shrink_exact (a);
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 0);
        MSTD_TEST_ASSERT (mstd_arr_cap (a) == 0);
        a = mstd_arr_fit_exact (a, 1);
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 0);
        MSTD_TEST_ASSERT (mstd_arr_cap (a) == 1);
        a = mstd_arr_fit_exact (a, 1);
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 0);
        MSTD_TEST_ASSERT (mstd_arr_cap (a) == 1);
        mstd_arr_push (a, 10);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 1);
        MSTD_TEST_ASSERT (mstd_arr_cap (a) == 1);
        MSTD_TEST_ASSERT (a[0] == 10);
        a = mstd_arr_fit (a, 1);
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 1);
        const size_t new_cap = mstd_arr_cap (a);
        MSTD_TEST_ASSERT (new_cap >= 2);
        a = mstd_arr_fit (a, 1);
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 1);
        MSTD_TEST_ASSERT (mstd_arr_cap (a) == new_cap);
        MSTD_TEST_ASSERT (mstd_arr_cap (a) > mstd_arr_len (a));
        a = mstd_arr_shrink_exact (a);
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_cap (a) == mstd_arr_len (a));
        mstd_arr_pop (a);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 0);
        MSTD_TEST_ASSERT (mstd_arr_cap (a) == 1);
    }
}

MSTD_TEST (test_mstd_arr_copy)
{
    const mstd_alloc alloc = *((mstd_alloc *)(env));
    int *a = NULL;
    int *a_cpy = NULL;

    static const size_t TARGET_COUNT = 128;
    MSTD_MACRO_SCOPE (a = mstd_arr_new (int, alloc), mstd_arr_delete (a))
    {
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 0);
        for (size_t i = 0; i < TARGET_COUNT; ++i)
            {
                a = mstd_arr_fit (a, 1);
                MSTD_TEST_ASSERT (a);
                mstd_arr_push (a, (int)(i * 2));
            }
        MSTD_TEST_ASSERT (mstd_arr_len (a) == TARGET_COUNT);
        a_cpy = mstd_arr_copy (a, alloc);

        MSTD_MACRO_SCOPE_FIN_ONLY (mstd_arr_delete (a_cpy))
        {
            MSTD_TEST_ASSERT (a_cpy);
            MSTD_TEST_ASSERT (mstd_arr_len (a_cpy) == mstd_arr_len (a));
            MSTD_TEST_ASSERT (mstd_arr_cap (a_cpy) == mstd_arr_cap (a));
            for (size_t i = 0; i < TARGET_COUNT; ++i)
                {
                    MSTD_TEST_ASSERT (a_cpy[i] == a[i]);
                }
        }
    }
}

MSTD_TEST_SUITE (test_suite_mstd_arr, test_mstd_arr_empty, test_mstd_arr_basic,
                 test_mstd_arr_resizing, test_mstd_arr_copy);

static void
mstd_arr_pretest (mstd_test test, void *_Nullable env, mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (params);
    printf ("Running test %s \n", test.name);

    mstd_alloc *alloc = (mstd_alloc *)(env);
    tracking_resource *resource = (tracking_resource *)(alloc->resource);
    MSTD_TEST_ASSERT (resource->allocated == 0);
}

static void
mstd_arr_posttest (mstd_test test, void *_Nullable env,
                   mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (test);
    MSTD_MACRO_UNUSED_VAR (params);

    mstd_alloc *alloc = (mstd_alloc *)(env);
    tracking_resource *resource = (tracking_resource *)(alloc->resource);
    MSTD_TEST_ASSERT (resource->allocated == 0);
}

int
main (void)
{
    tracking_resource r = { .allocated = 0 };
    mstd_alloc alloc = tracking_alloc_new (&r);

    if (mstd_test_suite_run (test_suite_mstd_arr, &alloc,
                             MSTD_TEST_PARAMS_NONE, mstd_arr_pretest,
                             mstd_arr_posttest)
        != 0)
        {
            return EXIT_FAILURE;
        }
    return EXIT_SUCCESS;
}
