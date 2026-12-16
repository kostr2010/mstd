#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util/test_helpers.h"

#include "include/mstd_macro.h"

#define MSTD_TEST_IMPL
#include "include/mstd_test.h"

#define MSTD_ISLIST_IMPL
#define MSTD_MAKE_STATIC
#include "include/mstd_islist.h"

MSTD_TEST (mstd_islist_simple) {}

MSTD_TEST_SUITE (tests, mstd_islist_simple);

int
main (void)
{
    TestEnv tenv = { 0 };
    if (mstd_test_suite_run (tests, &tenv, MSTD_TEST_PARAMS_NONE, pretest,
                             posttest)
        != 0)
        {
            return EXIT_FAILURE;
        }
    return EXIT_SUCCESS;
}
