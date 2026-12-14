#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MSTD_STRVIEW_IMPL
#include "include/mstd_strview.h"

#define MSTD_TEST_IMPL
#include "include/mstd_test.h"

#include "include/mstd_macro.h"

MSTD_TEST (test_mstd_strview_basic)
{
    MSTD_MACRO_UNUSED_VAR (env);

    char s[] = "Hello, world!";

    mstd_strview sv = mstd_strview_new (s, sizeof (s));

    MSTD_TEST_ASSERT_EQ (mstd_strview_front (sv), s);
    MSTD_TEST_ASSERT_EQ (mstd_strview_len (sv), sizeof (s));

    MSTD_TEST_ASSERT_EQ (mstd_strview_front (sv), s);
    MSTD_TEST_ASSERT_EQ (mstd_strview_back (sv), s + sizeof (s) - 1);

    size_t idx = 0;
    do
        {
            MSTD_TEST_ASSERT_EQ (mstd_strview_at (sv, idx), s + idx);
        }
    while (mstd_strview_at (sv, idx++) != mstd_strview_back (sv));

    {
        const char t[] = "Hello, world!";
        mstd_strview svt = sv;
        MSTD_TEST_ASSERT_EQ (mstd_strview_len (svt), sizeof (t));
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_strview_front (svt), t, sizeof (t)));
    }

    {
        const char t[] = "Hello, world!";
        mstd_strview svt = mstd_strview_subview (sv, 0, mstd_strview_len (sv));
        MSTD_TEST_ASSERT_EQ (mstd_strview_len (svt), sizeof (t));
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_strview_front (svt), t, sizeof (t)));
    }

    {
        const char t[] = "Hello";
        mstd_strview svt = mstd_strview_subview (sv, 0, sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_strview_len (svt), sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_strview_front (svt), t, sizeof (t) - 1));
    }

    {
        const char t[] = "world";
        mstd_strview svt = mstd_strview_subview (sv, sizeof ("Hello, ") - 1,
                                                 sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_strview_len (svt), sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_strview_front (svt), t, sizeof (t) - 1));
    }

    {
        const char t[] = "Hell";
        mstd_strview svt = mstd_strview_get_first_n (sv, sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (mstd_strview_len (svt), sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_strview_front (svt), t, sizeof (t) - 1));
    }

    {
        const char t[] = "world!";
        mstd_strview svt
            = mstd_strview_remove_first_n (sv, sizeof ("Hello, ") - 1);
        MSTD_TEST_ASSERT_EQ (mstd_strview_len (svt), sizeof (t));
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_strview_front (svt), t, sizeof (t)));
    }

    {
        const char t[] = "world!";
        mstd_strview svt = mstd_strview_get_last_n (sv, sizeof (t));
        MSTD_TEST_ASSERT_EQ (mstd_strview_len (svt), sizeof (t));
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_strview_front (svt), t, sizeof (t)));
    }

    {
        const char t[] = "Hello";
        mstd_strview svt
            = mstd_strview_remove_last_n (sv, sizeof (", world!"));
        MSTD_TEST_ASSERT_EQ (mstd_strview_len (svt), sizeof (t) - 1);
        MSTD_TEST_ASSERT_EQ (
            0, strncmp (mstd_strview_front (svt), t, sizeof (t) - 1));
    }

    {
        mstd_strview t = mstd_strview_new (
            "Hello, world!", MSTD_MACRO_ARR_LEN ("Hello, world!"));
        size_t i = mstd_strview_find (t, ',');
        MSTD_TEST_ASSERT_NEQ (SIZE_MAX, i);
        mstd_strview svt
            = mstd_strview_remove_last_n (sv, mstd_strview_len (t) - i);
        MSTD_TEST_ASSERT_EQ (mstd_strview_len (svt),
                             MSTD_MACRO_ARR_LEN ("Hello") - 1);
        MSTD_TEST_ASSERT_EQ (0, strncmp (mstd_strview_front (svt), "Hello",
                                         MSTD_MACRO_ARR_LEN ("Hello") - 1));
    }

    {
        mstd_strview t = mstd_strview_new (
            "Hello, world!", MSTD_MACRO_ARR_LEN ("Hello, world!"));
        size_t i = mstd_strview_rfind (t, ',');
        MSTD_TEST_ASSERT_NEQ (SIZE_MAX, i);
        mstd_strview svt
            = mstd_strview_remove_last_n (sv, mstd_strview_len (t) - i);
        MSTD_TEST_ASSERT_EQ (mstd_strview_len (svt),
                             MSTD_MACRO_ARR_LEN ("Hello") - 1);
        MSTD_TEST_ASSERT_EQ (0, strncmp (mstd_strview_front (svt), "Hello",
                                         MSTD_MACRO_ARR_LEN ("Hello") - 1));
    }

    {
        mstd_strview t = mstd_strview_new (
            "Hello, world!", MSTD_MACRO_ARR_LEN ("Hello, world!"));
        size_t i = mstd_strview_find (t, ',');
        MSTD_TEST_ASSERT_NEQ (SIZE_MAX, i);
        mstd_strview svt = mstd_strview_get_first_n (sv, i);
        MSTD_TEST_ASSERT_EQ (mstd_strview_len (svt),
                             MSTD_MACRO_ARR_LEN ("Hello") - 1);
        MSTD_TEST_ASSERT_EQ (0, strncmp (mstd_strview_front (svt), "Hello",
                                         MSTD_MACRO_ARR_LEN ("Hello") - 1));
    }

    {
        mstd_strview t = mstd_strview_new (
            "Hello, world!", MSTD_MACRO_ARR_LEN ("Hello, world!"));
        size_t i = mstd_strview_rfind (t, ',');
        MSTD_TEST_ASSERT_NEQ (SIZE_MAX, i);
        mstd_strview svt = mstd_strview_get_first_n (sv, i);
        MSTD_TEST_ASSERT_EQ (mstd_strview_len (svt),
                             MSTD_MACRO_ARR_LEN ("Hello") - 1);
        MSTD_TEST_ASSERT_EQ (0, strncmp (mstd_strview_front (svt), "Hello",
                                         MSTD_MACRO_ARR_LEN ("Hello") - 1));
    }
}

MSTD_TEST_SUITE (test_suite_mstd_strview, test_mstd_strview_basic);

static void
mstd_strview_pretest (mstd_test test, void *_Nullable env,
                      mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (env);
    MSTD_MACRO_UNUSED_VAR (params);

    printf ("Running test %s \n", test.name);
}

static void
mstd_strview_posttest (mstd_test test, void *_Nullable env,
                       mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (test);
    MSTD_MACRO_UNUSED_VAR (env);
    MSTD_MACRO_UNUSED_VAR (params);
}

int
main (void)
{
    if (mstd_test_suite_run (test_suite_mstd_strview, NULL,
                             MSTD_TEST_PARAMS_NONE, mstd_strview_pretest,
                             mstd_strview_posttest)
        != 0)
        {
            return EXIT_FAILURE;
        }
    return EXIT_SUCCESS;
}
