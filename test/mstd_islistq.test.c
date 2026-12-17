#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util/custom_allocators.h"
#include "util/test_helpers.h"

#include "include/mstd_macro.h"

#define MSTD_TEST_IMPL
#include "include/mstd_test.h"
#undef MSTD_TEST_IMPL

#define MSTD_ISLISTQ_IMPL
#define MSTD_MAKE_STATIC
#include "include/mstd_islistq.h"
#undef MSTD_MAKE_STATIC
#undef MSTD_ISLISTQ_IMPL

enum
{
    ARENA_NODE_COUNT = 100,
};

struct Node
{
    int payload;
    mstd_islistq_node link;
};
typedef struct Node Node;

MSTD_TEST (mstd_islist_simple)
{
    const mstd_alloc alloc = ((TestEnv *)env)->alloc;

    Node *arena = NULL;
    size_t arena_bytes_count = sizeof (Node) * ARENA_NODE_COUNT;
    MSTD_MACRO_SCOPE (arena
                      = alloc.alloc (NULL, _Alignof (Node), arena_bytes_count),
                      alloc.free (arena, NULL, arena_bytes_count))
    {
        MSTD_TEST_ASSERT_NONNULL (arena);

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                arena[i] = (Node){ .payload = i, .link = { 0 } };
            }

        mstd_islistq_head lst = { 0 };
        mstd_islist_init (&lst);

        MSTD_TEST_ASSERT_TRUE (mstd_islistq_is_empty (lst));
    }
}

MSTD_TEST_SUITE (tests, mstd_islist_simple);

int
main (void)
{
    TestEnv tenv = { 0 };
    tenv.alloc = stdlib_alloc_new ();
    if (mstd_test_suite_run (tests, &tenv, MSTD_TEST_PARAMS_NONE, pretest,
                             posttest)
        != 0)
        {
            return EXIT_FAILURE;
        }
    return EXIT_SUCCESS;
}
