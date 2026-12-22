#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util/custom_allocators.h"
#include "util/test_helpers.h"

#include "include/mstd_macro.h"

#define MSTD_TEST_IMPL
#include "include/mstd_test.h"
#undef MSTD_TEST_IMPL

#define MSTD_SPAN_IMPL
#define MSTD_MAKE_STATIC
#include "include/mstd_span.h"
#undef MSTD_MAKE_STATIC
#undef MSTD_SPAN_IMPL

MSTD_TEST (test_mstd_span_basic, test_init, test_fin)
{
    MSTD_MACRO_UNUSED_VAR (env);

    char s[] = "Hello, world!";

    mstd_span sv = mstd_span_new (char, s, sizeof (s));

    MSTD_TEST_ASSERT_EQ (mstd_span_front_const (sv), s);
    MSTD_TEST_ASSERT_EQ (mstd_span_len (sv), sizeof (s));

    MSTD_TEST_ASSERT_EQ (mstd_span_front (sv), s);
    MSTD_TEST_ASSERT_EQ (mstd_span_back (sv), s + sizeof (s) - 1);

    size_t i = 0;
    do
        {
            MSTD_TEST_ASSERT_EQ (mstd_span_at_const (sv, i), s + i);
        }
    while (mstd_span_at_const (sv, i++) != mstd_span_back_const (sv));

    {
        const char t[] = "Hello, world!";
        mstd_span svt = sv;
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt), sizeof (t));
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_span_front_const (svt), t, sizeof (t)));
    }

    {
        const char t[] = "Hello, world!";
        mstd_span svt = mstd_span_subspan (sv, 0, mstd_span_len (sv));
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt), sizeof (t));
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_span_front_const (svt), t, sizeof (t)));
    }

    {
        const char t[] = "Hello";
        mstd_span svt = mstd_span_subspan (sv, 0, sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt), sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_span_front_const (svt), t, sizeof (t) - 1));
    }

    {
        const char t[] = "world";
        mstd_span svt
            = mstd_span_subspan (sv, sizeof ("Hello, ") - 1, sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt), sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_span_front_const (svt), t, sizeof (t) - 1));
    }

    {
        const char t[] = "Hell";
        mstd_span svt = mstd_span_get_first_n (sv, sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt), sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_span_front_const (svt), t, sizeof (t) - 1));
    }

    {
        const char t[] = "world!";
        mstd_span svt = mstd_span_remove_first_n (sv, sizeof ("Hello, ") - 1);
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt), sizeof (t));
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_span_front_const (svt), t, sizeof (t)));
    }

    {
        const char t[] = "world!";
        mstd_span svt = mstd_span_get_last_n (sv, sizeof (t));
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt), sizeof (t));
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_span_front_const (svt), t, sizeof (t)));
    }

    {
        const char t[] = "Hello";
        mstd_span svt = mstd_span_remove_last_n (sv, sizeof (", world!"));
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt), sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_span_front_const (svt), t, sizeof (t) - 1));
    }
}

MSTD_TEST (test_mstd_span_basic_int, test_init, test_fin)
{
    MSTD_MACRO_UNUSED_VAR (env);

    int s[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    mstd_span sv = mstd_span_new (int, s, sizeof (s) / sizeof (int));

    MSTD_TEST_ASSERT_EQ (mstd_span_front_const (sv), s);
    MSTD_TEST_ASSERT_EQ (mstd_span_len (sv), sizeof (s) / sizeof (int));

    MSTD_TEST_ASSERT_EQ (mstd_span_front (sv), s);
    MSTD_TEST_ASSERT_EQ (mstd_span_back (sv),
                         s + sizeof (s) / sizeof (int) - 1);

    for (size_t i = 0; i < sizeof (s) / sizeof (int); ++i)
        {
            MSTD_TEST_ASSERT_EQ (mstd_span_at (sv, i), s + i);
        }

    {
        const int t[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
        mstd_span svt = sv;
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt), sizeof (t) / sizeof (int));
        MSTD_TEST_ASSERT_EQ (0, memcmp (mstd_span_front_const (svt), t,
                                        sizeof (t) / sizeof (int) - 1));
    }

    {
        const int t[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
        mstd_span svt = mstd_span_subspan (sv, 0, mstd_span_len (sv));
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt), sizeof (t) / sizeof (int));
        MSTD_TEST_ASSERT_EQ (0, memcmp (mstd_span_front_const (svt), t,
                                        sizeof (t) / sizeof (int) - 1));
    }

    {
        const int t[] = { 1, 2, 3, 4 };
        mstd_span svt
            = mstd_span_subspan (sv, 0, sizeof (t) / sizeof (int) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt),
                             sizeof (t) / sizeof (int) - 1);
        MSTD_TEST_ASSERT_EQ (0, memcmp (mstd_span_front_const (svt), t,
                                        sizeof (t) / sizeof (int) - 1));
    }

    {
        const int t[] = { 5, 6, 7, 8, 9, 10 };
        mstd_span svt
            = mstd_span_subspan (sv, 4, sizeof (t) / sizeof (int) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt),
                             sizeof (t) / sizeof (int) - 1);
        MSTD_TEST_ASSERT_EQ (0, memcmp (mstd_span_front_const (svt), t,
                                        sizeof (t) / sizeof (int) - 1));
    }

    {
        const int t[] = { 1, 2, 3, 4 };
        mstd_span svt
            = mstd_span_get_first_n (sv, sizeof (t) / sizeof (int) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt),
                             sizeof (t) / sizeof (int) - 1);
        MSTD_TEST_ASSERT_EQ (0, memcmp (mstd_span_front_const (svt), t,
                                        sizeof (t) / sizeof (int) - 1));
    }

    {
        const int t[] = { 5, 6, 7, 8, 9, 10 };
        mstd_span svt = mstd_span_remove_first_n (sv, 4);
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt), sizeof (t) / sizeof (int));
        MSTD_TEST_ASSERT_EQ (0, memcmp (mstd_span_front_const (svt), t,
                                        sizeof (t) / sizeof (int)));
    }

    {
        const int t[] = { 6, 7, 8, 9, 10 };
        mstd_span svt = mstd_span_get_last_n (sv, sizeof (t) / sizeof (int));
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt), sizeof (t) / sizeof (int));
        MSTD_TEST_ASSERT_EQ (0, memcmp (mstd_span_front_const (svt), t,
                                        sizeof (t) / sizeof (int)));
    }

    {
        const int t[] = { 1, 2, 3, 4 };
        mstd_span svt = mstd_span_remove_last_n (sv, 6);
        MSTD_TEST_ASSERT_EQ (mstd_span_len (svt), sizeof (t) / sizeof (int));
        MSTD_TEST_ASSERT_EQ (0, memcmp (mstd_span_front_const (svt), t,
                                        sizeof (t) / sizeof (int) - 1));
    }
}

MSTD_TEST_SUITE (mstd_span_test, test_suite_init, test_suite_fin,
                 test_mstd_span_basic, test_mstd_span_basic_int);

int
main (void)
{
    TestEnv tenv = { 0 };
    if (mstd_test_suite_run (mstd_span_test, &tenv, MSTD_TEST_PARAMS_NONE)
        != 0)
        {
            return EXIT_FAILURE;
        }
    return EXIT_SUCCESS;
}
