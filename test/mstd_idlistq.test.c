#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util/custom_allocators.h"
#include "util/test_helpers.h"

#include "include/mstd_macro.h"

#define MSTD_TEST_IMPL
#include "include/mstd_test.h"
#undef MSTD_TEST_IMPL

#define MSTD_IDLISTQ_IMPL
#define MSTD_MAKE_STATIC
#include "include/mstd_idlistq.h"
#undef MSTD_MAKE_STATIC
#undef MSTD_IDLISTQ_IMPL

enum
{
    ARENA_NODE_COUNT = 100,
};

struct Node
{
    size_t payload;
    mstd_idlistq_node link;
};
typedef struct Node Node;

MSTD_TEST (test_mstd_idlistq_simple)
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

        mstd_idlistq_head lst = { 0 };
        mstd_idlistq_init (&lst);

        MSTD_TEST_ASSERT_TRUE (mstd_idlistq_is_empty (&lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_idlistq_node *node = &(n->link);

                MSTD_TEST_ASSERT_TRUE (mstd_idlistq_is_empty (&lst));
                mstd_idlistq_push_front (&lst, node);
                MSTD_TEST_ASSERT_FALSE (mstd_idlistq_is_empty (&lst));
                MSTD_TEST_ASSERT_EQ (mstd_idlistq_front (&lst), node);
                MSTD_TEST_ASSERT_EQ (mstd_idlistq_back (&lst), node);
                mstd_idlistq_node *pop = mstd_idlistq_pop_front (&lst);
                MSTD_TEST_ASSERT_EQ (pop, node);
                size_t expected
                    = (mstd_idlistq_node_deref (pop, Node, link))->payload;
                MSTD_TEST_ASSERT_EQ (expected, i);
            }
        MSTD_TEST_ASSERT_TRUE (mstd_idlistq_is_empty (&lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_idlistq_node *node = &(n->link);

                mstd_idlistq_push_front (&lst, node);
                MSTD_TEST_ASSERT_FALSE (mstd_idlistq_is_empty (&lst));
                MSTD_TEST_ASSERT_EQ (mstd_idlistq_front (&lst), node);
                MSTD_TEST_ASSERT_EQ (mstd_idlistq_back (&lst),
                                     &((arena + 0)->link));
            }

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                size_t idx = ARENA_NODE_COUNT - i - 1;
                Node *n = arena + idx;
                mstd_idlistq_node *node = &(n->link);

                MSTD_TEST_ASSERT_FALSE (mstd_idlistq_is_empty (&lst));
                MSTD_TEST_ASSERT_EQ (mstd_idlistq_front (&lst), node);
                mstd_idlistq_node *pop = mstd_idlistq_pop_front (&lst);
                MSTD_TEST_ASSERT_EQ (pop, node);
                size_t expected
                    = (mstd_idlistq_node_deref (pop, Node, link))->payload;
                MSTD_TEST_ASSERT_EQ (expected, idx);
            }
        MSTD_TEST_ASSERT_TRUE (mstd_idlistq_is_empty (&lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_idlistq_node *node = &(n->link);

                if (mstd_idlistq_is_empty (&lst))
                    {
                        mstd_idlistq_push_front (&lst, node);
                    }
                else
                    {
                        mstd_idlistq_push_after (
                            &lst, mstd_idlistq_front (&lst), node);
                        MSTD_TEST_ASSERT_EQ (
                            mstd_idlistq_next (mstd_idlistq_front (&lst)),
                            node);
                    }
                MSTD_TEST_ASSERT_FALSE (mstd_idlistq_is_empty (&lst));
            }

        while (!mstd_idlistq_is_empty (&lst))
            {
                mstd_idlistq_node *n = mstd_idlistq_front (&lst);
                mstd_idlistq_node *pop = NULL;
                if (mstd_idlistq_back (&lst) != n)
                    {
                        mstd_idlistq_pop_node (&lst, n);
                    }
                else
                    {
                        pop = mstd_idlistq_pop_front (&lst);
                        MSTD_TEST_ASSERT_EQ (n, pop);
                    }
            }
        MSTD_TEST_ASSERT_TRUE (mstd_idlistq_is_empty (&lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_idlistq_node *node = &(n->link);

                mstd_idlistq_push_front (&lst, node);
                MSTD_TEST_ASSERT_FALSE (mstd_idlistq_is_empty (&lst));
                MSTD_TEST_ASSERT_EQ (mstd_idlistq_front (&lst), node);
                MSTD_TEST_ASSERT_EQ (mstd_idlistq_back (&lst),
                                     &((arena + 0)->link));
            }

        size_t i = 0;
        for (mstd_idlistq_node *n = mstd_idlistq_front (&lst); n != NULL;
             n = mstd_idlistq_next (n))
            {
                size_t expected
                    = (mstd_idlistq_node_deref (n, Node, link))->payload;
                MSTD_TEST_ASSERT_EQ (expected, ARENA_NODE_COUNT - 1 - i);
                ++i;
            }

        while (!mstd_idlistq_is_empty (&lst))
            {
                mstd_idlistq_node *n = mstd_idlistq_back (&lst);
                mstd_idlistq_node *pop = mstd_idlistq_pop_back (&lst);
                MSTD_TEST_ASSERT_EQ (n, pop);
            }
        MSTD_TEST_ASSERT_TRUE (mstd_idlistq_is_empty (&lst));
    }
}

MSTD_TEST (test_mstd_idlistq_concat)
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

        {
            mstd_idlistq_head l = { 0 };
            mstd_idlistq_init (&l);

            mstd_idlistq_head r = { 0 };
            mstd_idlistq_init (&r);

            mstd_idlistq_concat (&l, &r);

            MSTD_TEST_ASSERT_TRUE (mstd_idlistq_is_empty (&l));
            MSTD_TEST_ASSERT_TRUE (mstd_idlistq_is_empty (&r));
        }

        {
            mstd_idlistq_head l = { 0 };
            mstd_idlistq_init (&l);

            mstd_idlistq_head r = { 0 };
            mstd_idlistq_init (&r);

            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    Node *n = arena + i;
                    mstd_idlistq_node *node = &(n->link);
                    mstd_idlistq_push_back (&l, node);
                }

            MSTD_TEST_ASSERT_FALSE (mstd_idlistq_is_empty (&l));
            MSTD_TEST_ASSERT_TRUE (mstd_idlistq_is_empty (&r));

            {
                size_t i = 0;
                for (mstd_idlistq_node *n = mstd_idlistq_front (&l); n != NULL;
                     n = mstd_idlistq_next (n))
                    {
                        size_t expected
                            = (mstd_idlistq_node_deref (n, Node, link))
                                  ->payload;
                        MSTD_TEST_ASSERT_EQ (expected, i);
                        ++i;
                    }
                MSTD_TEST_ASSERT_EQ (i, ARENA_NODE_COUNT);
            }

            mstd_idlistq_concat (&l, &r);

            MSTD_TEST_ASSERT_FALSE (mstd_idlistq_is_empty (&l));
            MSTD_TEST_ASSERT_TRUE (mstd_idlistq_is_empty (&r));

            {
                size_t i = 0;
                for (mstd_idlistq_node *n = mstd_idlistq_front (&l); n != NULL;
                     n = mstd_idlistq_next (n))
                    {
                        size_t expected
                            = (mstd_idlistq_node_deref (n, Node, link))
                                  ->payload;
                        MSTD_TEST_ASSERT_EQ (expected, i);
                        ++i;
                    }
                MSTD_TEST_ASSERT_EQ (i, ARENA_NODE_COUNT);
            }
        }

        {
            mstd_idlistq_head l = { 0 };
            mstd_idlistq_init (&l);

            mstd_idlistq_head r = { 0 };
            mstd_idlistq_init (&r);

            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    Node *n = arena + i;
                    mstd_idlistq_node *node = &(n->link);
                    mstd_idlistq_push_back (&r, node);
                }

            MSTD_TEST_ASSERT_TRUE (mstd_idlistq_is_empty (&l));
            MSTD_TEST_ASSERT_FALSE (mstd_idlistq_is_empty (&r));

            {
                size_t i = 0;
                for (mstd_idlistq_node *n = mstd_idlistq_front (&r); n != NULL;
                     n = mstd_idlistq_next (n))
                    {
                        size_t expected
                            = (mstd_idlistq_node_deref (n, Node, link))
                                  ->payload;
                        MSTD_TEST_ASSERT_EQ (expected, i);
                        ++i;
                    }
                MSTD_TEST_ASSERT_EQ (i, ARENA_NODE_COUNT);
            }

            mstd_idlistq_concat (&l, &r);

            MSTD_TEST_ASSERT_FALSE (mstd_idlistq_is_empty (&l));
            MSTD_TEST_ASSERT_TRUE (mstd_idlistq_is_empty (&r));

            {
                size_t i = 0;
                for (mstd_idlistq_node *n = mstd_idlistq_front (&l); n != NULL;
                     n = mstd_idlistq_next (n))
                    {
                        size_t expected
                            = (mstd_idlistq_node_deref (n, Node, link))
                                  ->payload;
                        MSTD_TEST_ASSERT_EQ (expected, i);
                        ++i;
                    }
                MSTD_TEST_ASSERT_EQ (i, ARENA_NODE_COUNT);
            }
        }

        {
            mstd_idlistq_head l = { 0 };
            mstd_idlistq_init (&l);

            mstd_idlistq_head r = { 0 };
            mstd_idlistq_init (&r);

            for (size_t i = 0; i < ARENA_NODE_COUNT / 2; ++i)
                {
                    Node *n = arena + i;
                    mstd_idlistq_node *node = &(n->link);
                    mstd_idlistq_push_back (&l, node);
                }

            for (size_t i = ARENA_NODE_COUNT / 2; i < ARENA_NODE_COUNT; ++i)
                {
                    Node *n = arena + i;
                    mstd_idlistq_node *node = &(n->link);
                    mstd_idlistq_push_back (&r, node);
                }

            MSTD_TEST_ASSERT_FALSE (mstd_idlistq_is_empty (&l));
            MSTD_TEST_ASSERT_FALSE (mstd_idlistq_is_empty (&r));

            {
                size_t i = 0;
                for (mstd_idlistq_node *n = mstd_idlistq_front (&l); n != NULL;
                     n = mstd_idlistq_next (n))
                    {
                        size_t expected
                            = (mstd_idlistq_node_deref (n, Node, link))
                                  ->payload;
                        MSTD_TEST_ASSERT_EQ (expected, i);
                        ++i;
                    }
                for (mstd_idlistq_node *n = mstd_idlistq_front (&r); n != NULL;
                     n = mstd_idlistq_next (n))
                    {
                        size_t expected
                            = (mstd_idlistq_node_deref (n, Node, link))
                                  ->payload;
                        MSTD_TEST_ASSERT_EQ (expected, i);
                        ++i;
                    }
                MSTD_TEST_ASSERT_EQ (i, ARENA_NODE_COUNT);
            }

            mstd_idlistq_concat (&l, &r);

            MSTD_TEST_ASSERT_FALSE (mstd_idlistq_is_empty (&l));
            MSTD_TEST_ASSERT_TRUE (mstd_idlistq_is_empty (&r));

            {
                size_t i = 0;
                for (mstd_idlistq_node *n = mstd_idlistq_front (&l); n != NULL;
                     n = mstd_idlistq_next (n))
                    {
                        size_t expected
                            = (mstd_idlistq_node_deref (n, Node, link))
                                  ->payload;
                        MSTD_TEST_ASSERT_EQ (expected, i);
                        ++i;
                    }
                MSTD_TEST_ASSERT_EQ (i, ARENA_NODE_COUNT);
            }
        }
    }
}

MSTD_TEST_SUITE (tests, test_mstd_idlistq_simple, test_mstd_idlistq_concat);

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
