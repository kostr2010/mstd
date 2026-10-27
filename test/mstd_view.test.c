#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MSTD_VIEW_IMPL
#include "include/mstd_view.h"

#define MSTD_TEST_IMPL
#include "include/mstd_test.h"

#include "include/mstd_macro.h"

MSTD_TEST (test_mstd_view_basic)
{
    MSTD_MACRO_UNUSED_VAR (env);

    char s[] = "Hello, world!";

    mstd_view sv = mstd_view_new (char, s, sizeof (s));

    MSTD_TEST_ASSERT_EQ (mstd_view_front (sv), s);
    MSTD_TEST_ASSERT_EQ (mstd_view_len (sv), sizeof (s));

    MSTD_TEST_ASSERT_EQ (mstd_view_front (sv), s);
    MSTD_TEST_ASSERT_EQ (mstd_view_back (sv), s + sizeof (s) - 1);

    size_t i = 0;
    do
        {
            MSTD_TEST_ASSERT_EQ (mstd_view_at (sv, i), s + i);
        }
    while (mstd_view_at (sv, i++) != mstd_view_back (sv));

    {
        const char t[] = "Hello, world!";
        mstd_view svt = sv;
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt), sizeof (t));
        MSTD_TEST_ASSERT_EQ (0,
                             strncmp (mstd_view_front (svt), t, sizeof (t)));
    }

    {
        const char t[] = "Hello, world!";
        mstd_view svt = mstd_view_subview (sv, 0, mstd_view_len (sv));
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt), sizeof (t));
        MSTD_TEST_ASSERT_EQ (0,
                             strncmp (mstd_view_front (svt), t, sizeof (t)));
    }

    {
        const char t[] = "Hello";
        mstd_view svt = mstd_view_subview (sv, 0, sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt), sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_view_front (svt), t, sizeof (t) - 1));
    }

    {
        const char t[] = "world";
        mstd_view svt
            = mstd_view_subview (sv, sizeof ("Hello, ") - 1, sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt), sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_view_front (svt), t, sizeof (t) - 1));
    }

    {
        const char t[] = "Hell";
        mstd_view svt = mstd_view_get_first_n (sv, sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt), sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_view_front (svt), t, sizeof (t) - 1));
    }

    {
        const char t[] = "world!";
        mstd_view svt = mstd_view_remove_first_n (sv, sizeof ("Hello, ") - 1);
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt), sizeof (t));
        MSTD_TEST_ASSERT_EQ (0,
                             strncmp (mstd_view_front (svt), t, sizeof (t)));
    }

    {
        const char t[] = "world!";
        mstd_view svt = mstd_view_get_last_n (sv, sizeof (t));
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt), sizeof (t));
        MSTD_TEST_ASSERT_EQ (0,
                             strncmp (mstd_view_front (svt), t, sizeof (t)));
    }

    {
        const char t[] = "Hello";
        mstd_view svt = mstd_view_remove_last_n (sv, sizeof (", world!"));
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt), sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_view_front (svt), t, sizeof (t) - 1));
    }
}

MSTD_TEST (test_mstd_view_basic_int)
{
    MSTD_MACRO_UNUSED_VAR (env);

    int s[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    mstd_view sv = mstd_view_new (int, s, sizeof (s) / sizeof (int));

    MSTD_TEST_ASSERT_EQ (mstd_view_front (sv), s);
    MSTD_TEST_ASSERT_EQ (mstd_view_len (sv), sizeof (s) / sizeof (int));

    MSTD_TEST_ASSERT_EQ (mstd_view_front (sv), s);
    MSTD_TEST_ASSERT_EQ (mstd_view_back (sv),
                         s + sizeof (s) / sizeof (int) - 1);

    for (size_t i = 0; i < sizeof (s) / sizeof (int); ++i)
        {
            MSTD_TEST_ASSERT_EQ (mstd_view_at (sv, i), s + i);
        }

    {
        const int t[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
        mstd_view svt = sv;
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt), sizeof (t) / sizeof (int));
        MSTD_TEST_ASSERT_EQ (0, memcmp (mstd_view_front (svt), t,
                                        sizeof (t) / sizeof (int) - 1));
    }

    {
        const int t[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
        mstd_view svt = mstd_view_subview (sv, 0, mstd_view_len (sv));
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt), sizeof (t) / sizeof (int));
        MSTD_TEST_ASSERT_EQ (0, memcmp (mstd_view_front (svt), t,
                                        sizeof (t) / sizeof (int) - 1));
    }

    {
        const int t[] = { 1, 2, 3, 4 };
        mstd_view svt
            = mstd_view_subview (sv, 0, sizeof (t) / sizeof (int) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt),
                             sizeof (t) / sizeof (int) - 1);
        MSTD_TEST_ASSERT_EQ (0, memcmp (mstd_view_front (svt), t,
                                        sizeof (t) / sizeof (int) - 1));
    }

    {
        const int t[] = { 5, 6, 7, 8, 9, 10 };
        mstd_view svt
            = mstd_view_subview (sv, 4, sizeof (t) / sizeof (int) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt),
                             sizeof (t) / sizeof (int) - 1);
        MSTD_TEST_ASSERT_EQ (0, memcmp (mstd_view_front (svt), t,
                                        sizeof (t) / sizeof (int) - 1));
    }

    {
        const int t[] = { 1, 2, 3, 4 };
        mstd_view svt
            = mstd_view_get_first_n (sv, sizeof (t) / sizeof (int) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt),
                             sizeof (t) / sizeof (int) - 1);
        MSTD_TEST_ASSERT_EQ (0, memcmp (mstd_view_front (svt), t,
                                        sizeof (t) / sizeof (int) - 1));
    }

    {
        const int t[] = { 5, 6, 7, 8, 9, 10 };
        mstd_view svt = mstd_view_remove_first_n (sv, 4);
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt), sizeof (t) / sizeof (int));
        MSTD_TEST_ASSERT_EQ (
            0, memcmp (mstd_view_front (svt), t, sizeof (t) / sizeof (int)));
    }

    {
        const int t[] = { 6, 7, 8, 9, 10 };
        mstd_view svt = mstd_view_get_last_n (sv, sizeof (t) / sizeof (int));
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt), sizeof (t) / sizeof (int));
        MSTD_TEST_ASSERT_EQ (
            0, memcmp (mstd_view_front (svt), t, sizeof (t) / sizeof (int)));
    }

    {
        const int t[] = { 1, 2, 3, 4 };
        mstd_view svt = mstd_view_remove_last_n (sv, 6);
        MSTD_TEST_ASSERT_EQ (mstd_view_len (svt), sizeof (t) / sizeof (int));
        MSTD_TEST_ASSERT_EQ (
            0, memcmp (mstd_view_front (svt), t, sizeof (t) / sizeof (int)));
    }
}

MSTD_TEST_SUITE (test_suite_mstd_view, test_mstd_view_basic,
                 test_mstd_view_basic_int);

static void
mstd_view_pretest (mstd_test test, void *_Nullable env,
                   mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (env);
    MSTD_MACRO_UNUSED_VAR (params);

    printf ("Running test %s \n", test.name);
}

static void
mstd_view_posttest (mstd_test test, void *_Nullable env,
                    mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (test);
    MSTD_MACRO_UNUSED_VAR (env);
    MSTD_MACRO_UNUSED_VAR (params);
}

int
main (void)
{
    if (mstd_test_suite_run (test_suite_mstd_view, NULL, MSTD_TEST_PARAMS_NONE,
                             mstd_view_pretest, mstd_view_posttest)
        != 0)
        {
            return EXIT_FAILURE;
        }
    return EXIT_SUCCESS;
}
