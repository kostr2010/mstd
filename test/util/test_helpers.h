#ifndef UTIL_TEST_HELPERS_H
#define UTIL_TEST_HELPERS_H

#include <sys/time.h>

#include "include/mstd_alloc.h"
#include "include/mstd_macro.h"
#include "include/mstd_test.h"

struct TestEnv
{
    struct timeval tik;
    struct timeval tok;
    struct mstd_alloc alloc;
};
typedef struct TestEnv TestEnv;

static void
pretest (mstd_test test, void *env, mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (params);

    gettimeofday (&(((TestEnv *)env)->tik), NULL);
    printf ("%s start\n", test.name);
}

static void
posttest (mstd_test test, void *env, mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (test);
    MSTD_MACRO_UNUSED_VAR (params);

    gettimeofday (&(((TestEnv *)env)->tok), NULL);
    long usec_d
        = ((TestEnv *)env)->tok.tv_usec - ((TestEnv *)env)->tik.tv_usec;
    printf ("  elapsed %ld.%03ldms\n", usec_d / 1000, usec_d % 1000);
    ((TestEnv *)env)->tik = (struct timeval){ 0 };
    ((TestEnv *)env)->tok = (struct timeval){ 0 };
}

#endif // UTIL_TEST_HELPERS_H
