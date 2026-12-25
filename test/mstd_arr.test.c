#include <stdio.h>
#include <stdlib.h>

#include "util/custom_allocators.h"
#include "util/test_helpers.h"

#include "include/mstd_macro.h"

#define MSTD_TEST_IMPL
#include "include/mstd_test.h"
#undef MSTD_TEST_IMPL

#define MSTD_ARR_IMPL
#define MSTD_MAKE_STATIC
#include "include/mstd_arr.h"
#undef MSTD_MAKE_STATIC
#undef MSTD_ARR_IMPL

MSTD_TEST (test_mstd_arr_empty, test_init, test_fin)
{
    const mstd_alloc alloc = ((TestEnv *)env)->alloc;
    int *a = NULL;

    MSTD_MACRO_SCOPE (a = mstd_arr_new (int, alloc), mstd_arr_delete (a))
    {
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 0);
    }
}

MSTD_TEST (test_mstd_arr_basic, test_init, test_fin)
{
    const mstd_alloc alloc = ((TestEnv *)env)->alloc;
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

MSTD_TEST (test_mstd_arr_resizing, test_init, test_fin)
{
    const mstd_alloc alloc = ((TestEnv *)env)->alloc;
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

MSTD_TEST (test_mstd_arr_copy, test_init, test_fin)
{
    const mstd_alloc alloc = ((TestEnv *)env)->alloc;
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

MSTD_TEST (test_mstd_arr_resize, test_init, test_fin)
{
    const mstd_alloc alloc = ((TestEnv *)env)->alloc;
    int *a = NULL;

    static const int TARGET_VALUE = 137;
    static const size_t TARGET_COUNT = 128;
    MSTD_MACRO_SCOPE (a = mstd_arr_new (int, alloc), mstd_arr_delete (a))
    {
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == 0);

        a = mstd_arr_resize (a, TARGET_COUNT);
        MSTD_TEST_ASSERT (a);
        MSTD_TEST_ASSERT (mstd_arr_len (a) == TARGET_COUNT);

        a[TARGET_COUNT - 1] = TARGET_VALUE;
        MSTD_TEST_ASSERT_EQ (*mstd_arr_at (a, TARGET_COUNT - 1), TARGET_VALUE);

        a[TARGET_COUNT / 2] = TARGET_VALUE;
        MSTD_TEST_ASSERT_EQ (*mstd_arr_at (a, TARGET_COUNT / 2), TARGET_VALUE);

        // Check that no reallocation happens;
        (void)mstd_arr_resize (a, TARGET_COUNT);

        MSTD_TEST_ASSERT (mstd_arr_len (a) == TARGET_COUNT);
        MSTD_TEST_ASSERT_EQ (*mstd_arr_at (a, TARGET_COUNT - 1), TARGET_VALUE);
        MSTD_TEST_ASSERT_EQ (*mstd_arr_at (a, TARGET_COUNT / 2), TARGET_VALUE);

        // Check that no reallocation happens;
        (void)mstd_arr_resize (a, TARGET_COUNT / 2 + 1);

        MSTD_TEST_ASSERT (mstd_arr_len (a) == TARGET_COUNT / 2 + 1);
        MSTD_TEST_ASSERT_EQ (*mstd_arr_at (a, TARGET_COUNT / 2), TARGET_VALUE);
    }
}

MSTD_TEST_SUITE (mstd_arr_test, test_suite_init, test_suite_fin,
                 test_mstd_arr_empty, test_mstd_arr_basic,
                 test_mstd_arr_resizing, test_mstd_arr_copy,
                 test_mstd_arr_resize);

int
main (void)
{
    TestEnv tenv = { 0 };
    tenv.alloc = stdlib_alloc_new ();
    if (mstd_test_suite_run (mstd_arr_test, &tenv, MSTD_TEST_PARAMS_NONE) != 0)
        {
            return EXIT_FAILURE;
        }
    return EXIT_SUCCESS;
}
