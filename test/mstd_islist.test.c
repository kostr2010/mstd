#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util/custom_allocators.h"
#include "util/test_helpers.h"

#include "include/mstd_macro.h"

#define MSTD_TEST_IMPL
#include "include/mstd_test.h"
#undef MSTD_TEST_IMPL

#define MSTD_ISLIST_IMPL
#define MSTD_MAKE_STATIC
#include "include/mstd_islist.h"
#undef MSTD_MAKE_STATIC
#undef MSTD_ISLIST_IMPL

enum
{
    ARENA_NODE_COUNT = 100,
};

struct Node
{
    size_t payload;
    mstd_islist_node link;
};
typedef struct Node Node;

MSTD_TEST (test_mstd_islist_simple)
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

        mstd_islist_head lst = { 0 };
        mstd_islist_init (&lst);

        MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_islist_node *node = &(n->link);

                MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));
                mstd_islist_push_front (&lst, node);
                MSTD_TEST_ASSERT_FALSE (mstd_islist_is_empty (lst));
                MSTD_TEST_ASSERT_EQ (mstd_islist_front (lst), node);
                MSTD_TEST_ASSERT_TRUE (mstd_islist_is_back (*node));
                mstd_islist_node *pop = mstd_islist_pop_front (&lst);
                MSTD_TEST_ASSERT_EQ (pop, node);
                size_t expected
                    = (mstd_islist_node_deref (pop, Node, link))->payload;
                MSTD_TEST_ASSERT_EQ (expected, i);
            }
        MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_islist_node *node = &(n->link);

                mstd_islist_push_front (&lst, node);
                MSTD_TEST_ASSERT_FALSE (mstd_islist_is_empty (lst));
                MSTD_TEST_ASSERT_EQ (mstd_islist_front (lst), node);
                MSTD_TEST_ASSERT_TRUE (
                    mstd_islist_is_back (((arena + 0)->link)));
            }

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                size_t idx = ARENA_NODE_COUNT - i - 1;
                Node *n = arena + idx;
                mstd_islist_node *node = &(n->link);

                MSTD_TEST_ASSERT_FALSE (mstd_islist_is_empty (lst));
                MSTD_TEST_ASSERT_EQ (mstd_islist_front (lst), node);
                mstd_islist_node *pop = mstd_islist_pop_front (&lst);
                MSTD_TEST_ASSERT_EQ (pop, node);
                size_t expected
                    = (mstd_islist_node_deref (pop, Node, link))->payload;
                MSTD_TEST_ASSERT_EQ (expected, idx);
            }
        MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_islist_node *node = &(n->link);

                if (mstd_islist_is_empty (lst))
                    {
                        mstd_islist_push_front (&lst, node);
                    }
                else
                    {
                        mstd_islist_push_after (mstd_islist_front (lst), node);
                        MSTD_TEST_ASSERT_EQ (
                            mstd_islist_next (*mstd_islist_front (lst)), node);
                    }
                MSTD_TEST_ASSERT_FALSE (mstd_islist_is_empty (lst));
            }

        while (!mstd_islist_is_empty (lst))
            {
                mstd_islist_node *n = mstd_islist_front (lst);
                mstd_islist_node *pop = NULL;
                if (!mstd_islist_is_back (*n))
                    {
                        mstd_islist_node *next = mstd_islist_next (*n);
                        pop = mstd_islist_pop_after (n);
                        MSTD_TEST_ASSERT_EQ (next, pop);
                    }
                else
                    {
                        pop = mstd_islist_pop_front (&lst);
                        MSTD_TEST_ASSERT_EQ (n, pop);
                    }
            }
        MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_islist_node *node = &(n->link);

                mstd_islist_push_front (&lst, node);
                MSTD_TEST_ASSERT_FALSE (mstd_islist_is_empty (lst));
                MSTD_TEST_ASSERT_EQ (mstd_islist_front (lst), node);
                MSTD_TEST_ASSERT_TRUE (
                    mstd_islist_is_back (((arena + 0)->link)));
            }

        size_t i = 0;
        for (mstd_islist_node *n = mstd_islist_front (lst); n != NULL;
             n = mstd_islist_next (*n))
            {
                size_t expected
                    = (mstd_islist_node_deref (n, Node, link))->payload;
                MSTD_TEST_ASSERT_EQ (expected, ARENA_NODE_COUNT - 1 - i);
                ++i;
            }
    }
}

MSTD_TEST_SUITE (tests, test_mstd_islist_simple);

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
