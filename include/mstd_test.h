#ifndef MSTD_TEST_H_INCLUDE_GUARD
#define MSTD_TEST_H_INCLUDE_GUARD

#include <stddef.h>

// TODO: Provide option to override this to support --no-stdlib option
#include <assert.h>
#define MSTD_TEST_ASSERT(a) assert ((a))
#define MSTD_TEST_ASSERT_EQ(l, r) MSTD_TEST_ASSERT ((l) == (r))
#define MSTD_TEST_ASSERT_NEQ(l, r) MSTD_TEST_ASSERT ((l) != (r))
#define MSTD_TEST_ASSERT_NULL(e) MSTD_TEST_ASSERT_EQ (NULL, (e))
#define MSTD_TEST_ASSERT_NONNULL(e) MSTD_TEST_ASSERT_NEQ (NULL, (e))
#define MSTD_TEST_ASSERT_TRUE(e) MSTD_TEST_ASSERT ((e))
#define MSTD_TEST_ASSERT_FALSE(e) MSTD_TEST_ASSERT (!(e))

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

typedef void (*mstd_test_body) (void *_Nullable env);

enum mstd_test_params
{
    MSTD_TEST_PARAMS_NONE = 0x0,
    MSTD_TEST_PARAMS_SHUFFLE = 0x1 << 0,
    MSTD_TEST_PARAMS_FAIL_FAST = 0x1 << 1,
};
typedef enum mstd_test_params mstd_test_params;

struct mstd_test;
typedef struct mstd_test mstd_test;

typedef void (*mstd_test_callback) (mstd_test test, void *_Nullable env);

struct mstd_test
{
    mstd_test_callback init;
    mstd_test_callback fin;
    const char *const name;
    mstd_test_body body;
};

struct mstd_test_suite;
typedef struct mstd_test_suite mstd_test_suite;

typedef void (*mstd_test_suite_callback) (mstd_test_suite test,
                                          void *_Nullable env);

struct mstd_test_suite
{
    mstd_test_suite_callback init;
    mstd_test_suite_callback fin;
    const char *const name;
    const mstd_test *tests;
    size_t tests_count;
};

/**
 * @brief Declare test with name `n`;
 * `i` is the `mstd_test_callback` test initialization callback;
 * `f` is the `mstd_test_callback` test finalization callback;
 * Body of the test is provided by the user in the following block statement;
 * Body of the test receives environment parameter via `void* env` arg;
 */
#define MSTD_TEST(n, i, f)                                                    \
    static void n##__body (void *env);                                        \
    static const mstd_test n = {                                              \
        .name = #n,                                                           \
        .body = n##__body,                                                    \
        .init = i,                                                            \
        .fin = f,                                                             \
    };                                                                        \
    static void n##__body (void *env)

/**
 * @brief Declare test suite with name `n`;
 * `i` is the `mstd_test_suite_callback` test suite initialization callback;
 * `f` is the `mstd_test_suite_callback` test suite finalization callback;
 * Test casess for the suite are passed via `__VA_ARGS__`;
 */
#define MSTD_TEST_SUITE(n, i, f, ...)                                         \
    static const mstd_test n##__tests[] = { __VA_ARGS__ };                    \
    static const mstd_test_suite n = {                                        \
        .name = #n,                                                           \
        .tests = n##__tests,                                                  \
        .tests_count = sizeof (n##__tests) / sizeof (mstd_test),              \
        .init = i,                                                            \
        .fin = f,                                                             \
    }

/**
 * @brief Run `test` with `env` as parameter;
 * Interpretation of the `env` parameter is purely user-dependent;
 * @returns Non-zero in case of failure; Zero otherwise;
 */
MSTD_API int mstd_test_run (mstd_test test, void *_Nullable env);

/**
 * @brief Run `suite` with `env` as parameter;
 * Interpretation of the `env` parameter is purely user-dependent;
 * `params` is a logical OR of 1 or more `mstd_test_params` values;
 * @returns Non-zero in case of failure; Zero otherwise;
 */
MSTD_API int mstd_test_suite_run (mstd_test_suite suite, void *_Nullable env,
                                  mstd_test_params params);

#undef MSTD_API

#endif // MSTD_TEST_H_INCLUDE_GUARD

#ifdef MSTD_TEST_IMPL

#include <assert.h>
#define MSTD_ASSERT(cond) assert (cond)

#ifdef MSTD_MAKE_STATIC
#define MSTD_API static
#else
#define MSTD_API extern
#endif // MSTD_MAKE_STATIC

#define MSTD_INTERNAL static inline

#define MSTD_ERROR_IF_TRUE(cond)                                              \
    if ((cond))                                                               \
        {                                                                     \
            return __LINE__;                                                  \
        }

MSTD_INTERNAL int
mstd_test_verify (mstd_test test)
{
    MSTD_ERROR_IF_TRUE (test.name == NULL);
    MSTD_ERROR_IF_TRUE (test.body == NULL);
    return 0;
}

MSTD_INTERNAL int
mstd_test_suite_verify (mstd_test_suite suite)
{
    MSTD_ERROR_IF_TRUE (suite.name == NULL);
    MSTD_ERROR_IF_TRUE (suite.tests == NULL);
    for (size_t i = 0; i < suite.tests_count; ++i)
        {
            MSTD_ERROR_IF_TRUE (mstd_test_verify (suite.tests[i]) != 0);
            if (mstd_test_verify (suite.tests[i]) != 0)
                {
                    return -1;
                }
        }

    return 0;
}

MSTD_API int
mstd_test_run (mstd_test test, void *_Nullable env)
{
    MSTD_ASSERT (mstd_test_verify (test) == 0);

    if (test.init)
        {
            test.init (test, env);
        }

    // TODO: add proper test result handling
    test.body (env);

    if (test.fin)
        {
            test.fin (test, env);
        }

    return 0;
}

MSTD_API int
mstd_test_suite_run (mstd_test_suite suite, void *_Nullable env,
                     mstd_test_params params)
{
    MSTD_ASSERT (mstd_test_suite_verify (suite) == 0);

    (void)(params);

    if (suite.init)
        {
            suite.init (suite, env);
        }

    for (size_t i = 0; i < suite.tests_count; ++i)
        {
            mstd_test test = suite.tests[i];
            // TODO: add proper test result handling
            mstd_test_run (test, env);
        }

    if (suite.fin)
        {
            suite.fin (suite, env);
        }

    return 0;
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL
#undef MSTD_ERROR_IF_TRUE

#endif // MSTD_TEST_IMPL
