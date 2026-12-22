#ifndef UTIL_TEST_HELPERS_H
#define UTIL_TEST_HELPERS_H

#include <sys/time.h>

#include "include/mstd_alloc.h"
#include "include/mstd_macro.h"
#include "include/mstd_test.h"

struct TestEnv
{
    struct timeval suite_tik;
    struct timeval suite_tok;
    struct timeval test_tik;
    struct timeval test_tok;
    struct mstd_alloc alloc;
};
typedef struct TestEnv TestEnv;

static void
test_suite_init (mstd_test_suite suite, void *env)
{
    gettimeofday (&(((TestEnv *)env)->suite_tik), NULL);
    printf ("[SUITE] %s\n", suite.name);
}

static void
test_suite_fin (mstd_test_suite suite, void *env)
{
    MSTD_MACRO_UNUSED_VAR (suite);

    gettimeofday (&(((TestEnv *)env)->suite_tok), NULL);
    long usec_d = ((TestEnv *)env)->suite_tok.tv_usec
                  - ((TestEnv *)env)->suite_tik.tv_usec;
    printf ("[SUITE] %s elapsed %ld.%03ldms\n", suite.name, usec_d / 1000,
            usec_d % 1000);
    ((TestEnv *)env)->suite_tik = (struct timeval){ 0 };
    ((TestEnv *)env)->suite_tok = (struct timeval){ 0 };
}

static void
test_init (mstd_test test, void *env)
{
    gettimeofday (&(((TestEnv *)env)->test_tik), NULL);
    printf ("\t[TEST] %s\n", test.name);
}

static void
test_fin (mstd_test test, void *env)
{
    MSTD_MACRO_UNUSED_VAR (test);

    gettimeofday (&(((TestEnv *)env)->test_tok), NULL);
    long usec_d = ((TestEnv *)env)->test_tok.tv_usec
                  - ((TestEnv *)env)->test_tik.tv_usec;
    printf ("\t[TEST] %s elapsed %ld.%03ldms\n", test.name, usec_d / 1000,
            usec_d % 1000);
    ((TestEnv *)env)->test_tik = (struct timeval){ 0 };
    ((TestEnv *)env)->test_tok = (struct timeval){ 0 };
}

#endif // UTIL_TEST_HELPERS_H
