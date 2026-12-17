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
    size_t payload;
    mstd_islistq_node link;
};
typedef struct Node Node;

MSTD_TEST (test_mstd_islistq_simple)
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
        mstd_islistq_init (&lst);

        MSTD_TEST_ASSERT_TRUE (mstd_islistq_is_empty (&lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_islistq_node *node = &(n->link);

                MSTD_TEST_ASSERT_TRUE (mstd_islistq_is_empty (&lst));
                mstd_islistq_push_front (&lst, node);
                MSTD_TEST_ASSERT_FALSE (mstd_islistq_is_empty (&lst));
                MSTD_TEST_ASSERT_EQ (mstd_islistq_front (&lst), node);
                MSTD_TEST_ASSERT_EQ (mstd_islistq_back (&lst), node);
                MSTD_TEST_ASSERT_TRUE (mstd_islistq_is_back (node));
                mstd_islistq_node *pop = mstd_islistq_pop_front (&lst);
                MSTD_TEST_ASSERT_EQ (pop, node);
                size_t expected
                    = (mstd_islistq_node_deref (pop, Node, link))->payload;
                MSTD_TEST_ASSERT_EQ (expected, i);
            }
        MSTD_TEST_ASSERT_TRUE (mstd_islistq_is_empty (&lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_islistq_node *node = &(n->link);

                mstd_islistq_push_front (&lst, node);
                MSTD_TEST_ASSERT_FALSE (mstd_islistq_is_empty (&lst));
                MSTD_TEST_ASSERT_EQ (mstd_islistq_front (&lst), node);
                MSTD_TEST_ASSERT_EQ (mstd_islistq_back (&lst),
                                     &((arena + 0)->link));
                MSTD_TEST_ASSERT_TRUE (
                    mstd_islistq_is_back (&((arena + 0)->link)));
            }

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                size_t idx = ARENA_NODE_COUNT - i - 1;
                Node *n = arena + idx;
                mstd_islistq_node *node = &(n->link);

                MSTD_TEST_ASSERT_FALSE (mstd_islistq_is_empty (&lst));
                MSTD_TEST_ASSERT_EQ (mstd_islistq_front (&lst), node);
                mstd_islistq_node *pop = mstd_islistq_pop_front (&lst);
                MSTD_TEST_ASSERT_EQ (pop, node);
                size_t expected
                    = (mstd_islistq_node_deref (pop, Node, link))->payload;
                MSTD_TEST_ASSERT_EQ (expected, idx);
            }
        MSTD_TEST_ASSERT_TRUE (mstd_islistq_is_empty (&lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_islistq_node *node = &(n->link);

                if (mstd_islistq_is_empty (&lst))
                    {
                        mstd_islistq_push_front (&lst, node);
                    }
                else
                    {
                        mstd_islistq_push_after (
                            &lst, mstd_islistq_front (&lst), node);
                        MSTD_TEST_ASSERT_EQ (
                            mstd_islistq_next (mstd_islistq_front (&lst)),
                            node);
                    }
                MSTD_TEST_ASSERT_FALSE (mstd_islistq_is_empty (&lst));
            }

        while (!mstd_islistq_is_empty (&lst))
            {
                mstd_islistq_node *n = mstd_islistq_front (&lst);
                mstd_islistq_node *pop = NULL;
                if (!mstd_islistq_is_back (n))
                    {
                        mstd_islistq_node *next = mstd_islistq_next (n);
                        pop = mstd_islistq_pop_after (&lst, n);
                        MSTD_TEST_ASSERT_EQ (next, pop);
                    }
                else
                    {
                        pop = mstd_islistq_pop_front (&lst);
                        MSTD_TEST_ASSERT_EQ (n, pop);
                    }
            }
        MSTD_TEST_ASSERT_TRUE (mstd_islistq_is_empty (&lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_islistq_node *node = &(n->link);

                mstd_islistq_push_front (&lst, node);
                MSTD_TEST_ASSERT_FALSE (mstd_islistq_is_empty (&lst));
                MSTD_TEST_ASSERT_EQ (mstd_islistq_front (&lst), node);
                MSTD_TEST_ASSERT_TRUE (
                    mstd_islistq_is_back (&((arena + 0)->link)));
            }

        size_t i = 0;
        for (mstd_islistq_node *n = mstd_islistq_front (&lst); n != NULL;
             n = mstd_islistq_next (n))
            {
                size_t expected
                    = (mstd_islistq_node_deref (n, Node, link))->payload;
                MSTD_TEST_ASSERT_EQ (expected, ARENA_NODE_COUNT - 1 - i);
                ++i;
            }
    }
}

MSTD_TEST (test_mstd_islistq_concat)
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
            mstd_islistq_head l = { 0 };
            mstd_islistq_init (&l);

            mstd_islistq_head r = { 0 };
            mstd_islistq_init (&r);

            mstd_islistq_concat (&l, &r);

            MSTD_TEST_ASSERT_TRUE (mstd_islistq_is_empty (&l));
            MSTD_TEST_ASSERT_TRUE (mstd_islistq_is_empty (&r));
        }

        {
            mstd_islistq_head l = { 0 };
            mstd_islistq_init (&l);

            mstd_islistq_head r = { 0 };
            mstd_islistq_init (&r);

            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    Node *n = arena + i;
                    mstd_islistq_node *node = &(n->link);
                    mstd_islistq_push_back (&l, node);
                }

            MSTD_TEST_ASSERT_FALSE (mstd_islistq_is_empty (&l));
            MSTD_TEST_ASSERT_TRUE (mstd_islistq_is_empty (&r));

            {
                size_t i = 0;
                for (mstd_islistq_node *n = mstd_islistq_front (&l); n != NULL;
                     n = mstd_islistq_next (n))
                    {
                        size_t expected
                            = (mstd_islistq_node_deref (n, Node, link))
                                  ->payload;
                        MSTD_TEST_ASSERT_EQ (expected, i);
                        ++i;
                    }
                MSTD_TEST_ASSERT_EQ (i, ARENA_NODE_COUNT);
            }

            mstd_islistq_concat (&l, &r);

            MSTD_TEST_ASSERT_FALSE (mstd_islistq_is_empty (&l));
            MSTD_TEST_ASSERT_TRUE (mstd_islistq_is_empty (&r));

            {
                size_t i = 0;
                for (mstd_islistq_node *n = mstd_islistq_front (&l); n != NULL;
                     n = mstd_islistq_next (n))
                    {
                        size_t expected
                            = (mstd_islistq_node_deref (n, Node, link))
                                  ->payload;
                        MSTD_TEST_ASSERT_EQ (expected, i);
                        ++i;
                    }
                MSTD_TEST_ASSERT_EQ (i, ARENA_NODE_COUNT);
            }
        }

        {
            mstd_islistq_head l = { 0 };
            mstd_islistq_init (&l);

            mstd_islistq_head r = { 0 };
            mstd_islistq_init (&r);

            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    Node *n = arena + i;
                    mstd_islistq_node *node = &(n->link);
                    mstd_islistq_push_back (&r, node);
                }

            MSTD_TEST_ASSERT_TRUE (mstd_islistq_is_empty (&l));
            MSTD_TEST_ASSERT_FALSE (mstd_islistq_is_empty (&r));

            {
                size_t i = 0;
                for (mstd_islistq_node *n = mstd_islistq_front (&r); n != NULL;
                     n = mstd_islistq_next (n))
                    {
                        size_t expected
                            = (mstd_islistq_node_deref (n, Node, link))
                                  ->payload;
                        MSTD_TEST_ASSERT_EQ (expected, i);
                        ++i;
                    }
                MSTD_TEST_ASSERT_EQ (i, ARENA_NODE_COUNT);
            }

            mstd_islistq_concat (&l, &r);

            MSTD_TEST_ASSERT_FALSE (mstd_islistq_is_empty (&l));
            MSTD_TEST_ASSERT_TRUE (mstd_islistq_is_empty (&r));

            {
                size_t i = 0;
                for (mstd_islistq_node *n = mstd_islistq_front (&l); n != NULL;
                     n = mstd_islistq_next (n))
                    {
                        size_t expected
                            = (mstd_islistq_node_deref (n, Node, link))
                                  ->payload;
                        MSTD_TEST_ASSERT_EQ (expected, i);
                        ++i;
                    }
                MSTD_TEST_ASSERT_EQ (i, ARENA_NODE_COUNT);
            }
        }

        {
            mstd_islistq_head l = { 0 };
            mstd_islistq_init (&l);

            mstd_islistq_head r = { 0 };
            mstd_islistq_init (&r);

            for (size_t i = 0; i < ARENA_NODE_COUNT / 2; ++i)
                {
                    Node *n = arena + i;
                    mstd_islistq_node *node = &(n->link);
                    mstd_islistq_push_back (&l, node);
                }

            for (size_t i = ARENA_NODE_COUNT / 2; i < ARENA_NODE_COUNT; ++i)
                {
                    Node *n = arena + i;
                    mstd_islistq_node *node = &(n->link);
                    mstd_islistq_push_back (&r, node);
                }

            MSTD_TEST_ASSERT_FALSE (mstd_islistq_is_empty (&l));
            MSTD_TEST_ASSERT_FALSE (mstd_islistq_is_empty (&r));

            {
                size_t i = 0;
                for (mstd_islistq_node *n = mstd_islistq_front (&l); n != NULL;
                     n = mstd_islistq_next (n))
                    {
                        size_t expected
                            = (mstd_islistq_node_deref (n, Node, link))
                                  ->payload;
                        MSTD_TEST_ASSERT_EQ (expected, i);
                        ++i;
                    }
                for (mstd_islistq_node *n = mstd_islistq_front (&r); n != NULL;
                     n = mstd_islistq_next (n))
                    {
                        size_t expected
                            = (mstd_islistq_node_deref (n, Node, link))
                                  ->payload;
                        MSTD_TEST_ASSERT_EQ (expected, i);
                        ++i;
                    }
                MSTD_TEST_ASSERT_EQ (i, ARENA_NODE_COUNT);
            }

            mstd_islistq_concat (&l, &r);

            MSTD_TEST_ASSERT_FALSE (mstd_islistq_is_empty (&l));
            MSTD_TEST_ASSERT_TRUE (mstd_islistq_is_empty (&r));

            {
                size_t i = 0;
                for (mstd_islistq_node *n = mstd_islistq_front (&l); n != NULL;
                     n = mstd_islistq_next (n))
                    {
                        size_t expected
                            = (mstd_islistq_node_deref (n, Node, link))
                                  ->payload;
                        MSTD_TEST_ASSERT_EQ (expected, i);
                        ++i;
                    }
                MSTD_TEST_ASSERT_EQ (i, ARENA_NODE_COUNT);
            }
        }
    }
}

MSTD_TEST_SUITE (tests, test_mstd_islistq_simple, test_mstd_islistq_concat);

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
