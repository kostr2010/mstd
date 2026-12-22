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

MSTD_TEST (test_mstd_islist_new, test_init, test_fin)
{
    MSTD_MACRO_UNUSED_VAR (env);

    {
        mstd_islist_head lst = mstd_islist_new ();

        MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));
    }
}

MSTD_TEST (test_mstd_islist_node_deref, test_init, test_fin)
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
            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    mstd_islist_node *node = &(arena[i].link);
                    MSTD_TEST_ASSERT_EQ (&(arena[i]), mstd_islist_node_deref (
                                                          node, Node, link));
                    MSTD_TEST_ASSERT_EQ (
                        i, mstd_islist_node_deref (node, Node, link)->payload);
                }
        }

        {
            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    mstd_islist_node *node = &(arena[i].link);
                    MSTD_TEST_ASSERT_EQ (
                        &(arena[i]),
                        mstd_islist_node_deref_const (node, Node, link));
                    MSTD_TEST_ASSERT_EQ (
                        i, mstd_islist_node_deref_const (node, Node, link)
                               ->payload);
                }
        }
    }
}

MSTD_TEST (test_mstd_islist_push_front, test_init, test_fin)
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
            mstd_islist_head lst = mstd_islist_new ();
            MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));

            mstd_islist_node *node = &(arena[0].link);

            mstd_islist_push_front (&lst, node);
            MSTD_TEST_ASSERT_FALSE (mstd_islist_is_empty (lst));

            MSTD_TEST_ASSERT_EQ (node, mstd_islist_front (lst));
            MSTD_TEST_ASSERT_NULL (mstd_islist_next (node));
        }

        {
            mstd_islist_head lst = mstd_islist_new ();

            mstd_islist_node *node1 = &(arena[0].link);
            mstd_islist_node *node2 = &(arena[1].link);

            mstd_islist_push_front (&lst, node1);
            mstd_islist_push_front (&lst, node2);
            MSTD_TEST_ASSERT_FALSE (mstd_islist_is_empty (lst));

            MSTD_TEST_ASSERT_EQ (node2, mstd_islist_front (lst));
            MSTD_TEST_ASSERT_EQ (node1, mstd_islist_next (node2));
            MSTD_TEST_ASSERT_NULL (mstd_islist_next (node1));
        }

        {
            mstd_islist_head lst = mstd_islist_new ();

            mstd_islist_node *prev = NULL;
            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    mstd_islist_node *cur = &(arena[i].link);
                    mstd_islist_push_front (&lst, cur);
                    MSTD_TEST_ASSERT_EQ (cur, mstd_islist_front (lst));
                    if (prev != NULL)
                        {
                            MSTD_TEST_ASSERT_EQ (prev, mstd_islist_next (cur));
                        }
                    prev = cur;
                }
        }
    }
}

MSTD_TEST (test_mstd_islist_pop_front, test_init, test_fin)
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
            mstd_islist_head lst = mstd_islist_new ();

            mstd_islist_node *node = &(arena[0].link);

            mstd_islist_push_front (&lst, node);

            mstd_islist_node *front = mstd_islist_pop_front (&lst);

            MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));
            MSTD_TEST_ASSERT_EQ (front, node);
        }

        {
            mstd_islist_head lst = mstd_islist_new ();

            mstd_islist_node *node1 = &(arena[0].link);
            mstd_islist_node *node2 = &(arena[1].link);

            mstd_islist_push_front (&lst, node1);
            mstd_islist_push_front (&lst, node2);

            mstd_islist_node *front = NULL;

            front = mstd_islist_pop_front (&lst);
            MSTD_TEST_ASSERT_EQ (front, node2);
            MSTD_TEST_ASSERT_EQ (node1, mstd_islist_front (lst));
            MSTD_TEST_ASSERT_NULL (mstd_islist_next (node1));
            MSTD_TEST_ASSERT_FALSE (mstd_islist_is_empty (lst));

            front = mstd_islist_pop_front (&lst);
            MSTD_TEST_ASSERT_EQ (front, node1);
            MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));
        }

        {
            mstd_islist_head lst = mstd_islist_new ();

            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    mstd_islist_push_front (&lst, &(arena[i].link));
                }

            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    MSTD_TEST_ASSERT_FALSE (mstd_islist_is_empty (lst));
                    (void)mstd_islist_pop_front (&lst);
                }
            MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));
        }

        {
            mstd_islist_head lst = mstd_islist_new ();

            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    mstd_islist_node *node = &(arena[i].link);
                    mstd_islist_push_front (&lst, node);
                    MSTD_TEST_ASSERT_FALSE (mstd_islist_is_empty (lst));
                    mstd_islist_node *pop = mstd_islist_pop_front (&lst);
                    MSTD_TEST_ASSERT_EQ (node, pop);
                    MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));
                }
        }
    }
}

MSTD_TEST (test_mstd_islist_push_after, test_init, test_fin)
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
            mstd_islist_head lst = mstd_islist_new ();

            mstd_islist_node *node1 = &(arena[0].link);
            mstd_islist_node *node2 = &(arena[1].link);

            mstd_islist_push_front (&lst, node1);
            mstd_islist_push_after (node1, node2);

            MSTD_TEST_ASSERT_EQ (node1, mstd_islist_front (lst));
            MSTD_TEST_ASSERT_EQ (node2, mstd_islist_next (node1));
            MSTD_TEST_ASSERT_NULL (mstd_islist_next (node2));
        }

        {
            mstd_islist_head lst = mstd_islist_new ();

            mstd_islist_node *node1 = &(arena[0].link);
            mstd_islist_node *node2 = &(arena[1].link);
            mstd_islist_node *node3 = &(arena[2].link);

            mstd_islist_push_front (&lst, node1);
            mstd_islist_push_after (node1, node2);
            mstd_islist_push_after (node1, node3);

            MSTD_TEST_ASSERT_EQ (node1, mstd_islist_front (lst));
            MSTD_TEST_ASSERT_EQ (node3, mstd_islist_next (node1));
            MSTD_TEST_ASSERT_EQ (node2, mstd_islist_next (node3));
            MSTD_TEST_ASSERT_NULL (mstd_islist_next (node2));
        }

        {
            mstd_islist_head lst = mstd_islist_new ();

            mstd_islist_node *node1 = &(arena[0].link);
            mstd_islist_node *node2 = &(arena[1].link);
            mstd_islist_node *node3 = &(arena[2].link);

            mstd_islist_push_front (&lst, node1);
            mstd_islist_push_after (node1, node2);
            mstd_islist_push_after (node2, node3);

            MSTD_TEST_ASSERT_EQ (node1, mstd_islist_front (lst));
            MSTD_TEST_ASSERT_EQ (node2, mstd_islist_next (node1));
            MSTD_TEST_ASSERT_EQ (node3, mstd_islist_next (node2));
            MSTD_TEST_ASSERT_NULL (mstd_islist_next (node3));
        }

        {
            mstd_islist_head lst = mstd_islist_new ();

            mstd_islist_node *back = NULL;
            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    mstd_islist_node *cur = &(arena[i].link);
                    if (mstd_islist_is_empty (lst))
                        {
                            mstd_islist_push_front (&lst, cur);
                        }
                    else
                        {
                            MSTD_TEST_ASSERT_NONNULL (back);
                            mstd_islist_push_after (back, cur);
                            MSTD_TEST_ASSERT_EQ (cur, mstd_islist_next (back));
                            MSTD_TEST_ASSERT_NULL (mstd_islist_next (cur));
                        }
                    back = cur;
                }
        }

        {
            mstd_islist_head lst = mstd_islist_new ();

            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    mstd_islist_node *cur = &(arena[i].link);
                    if (mstd_islist_is_empty (lst))
                        {
                            mstd_islist_push_front (&lst, cur);
                        }
                    else
                        {
                            mstd_islist_node *front = mstd_islist_front (lst);
                            mstd_islist_node *n = mstd_islist_next (front);
                            mstd_islist_push_after (front, cur);
                            MSTD_TEST_ASSERT_EQ (cur,
                                                 mstd_islist_next (front));
                            MSTD_TEST_ASSERT_EQ (n, mstd_islist_next (cur));
                        }
                }
        }
    }
}

MSTD_TEST (test_mstd_islist_pop_after, test_init, test_fin)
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
            mstd_islist_head lst = mstd_islist_new ();

            mstd_islist_node *node1 = &(arena[0].link);
            mstd_islist_node *node2 = &(arena[1].link);

            mstd_islist_push_front (&lst, node1);
            mstd_islist_push_after (node1, node2);

            mstd_islist_node *pop = mstd_islist_pop_after (node1);

            MSTD_TEST_ASSERT_EQ (node2, pop);
            MSTD_TEST_ASSERT_NULL (mstd_islist_next (node1));
        }

        {
            mstd_islist_head lst = mstd_islist_new ();

            mstd_islist_node *node1 = &(arena[0].link);
            mstd_islist_node *node2 = &(arena[1].link);
            mstd_islist_node *node3 = &(arena[2].link);

            mstd_islist_push_front (&lst, node1);
            mstd_islist_push_after (node1, node2);
            mstd_islist_push_after (node2, node3);

            mstd_islist_node *pop = mstd_islist_pop_after (node1);
            MSTD_TEST_ASSERT_EQ (pop, node2);
            MSTD_TEST_ASSERT_EQ (node1, mstd_islist_front (lst));
            MSTD_TEST_ASSERT_EQ (node3, mstd_islist_next (node1));
            MSTD_TEST_ASSERT_NULL (mstd_islist_next (node3));

            pop = mstd_islist_pop_after (node1);
            MSTD_TEST_ASSERT_EQ (pop, node3);
            MSTD_TEST_ASSERT_EQ (node1, mstd_islist_front (lst));
            MSTD_TEST_ASSERT_NULL (mstd_islist_next (node1));
        }

        {
            mstd_islist_head lst = mstd_islist_new ();

            mstd_islist_node *node1 = &(arena[0].link);
            mstd_islist_node *node2 = &(arena[1].link);
            mstd_islist_node *node3 = &(arena[2].link);

            mstd_islist_push_front (&lst, node1);
            mstd_islist_push_after (node1, node2);
            mstd_islist_push_after (node2, node3);

            mstd_islist_node *pop = mstd_islist_pop_after (node2);
            MSTD_TEST_ASSERT_EQ (pop, node3);
            MSTD_TEST_ASSERT_EQ (node1, mstd_islist_front (lst));
            MSTD_TEST_ASSERT_EQ (node2, mstd_islist_next (node1));
            MSTD_TEST_ASSERT_NULL (mstd_islist_next (node2));

            pop = mstd_islist_pop_after (node1);
            MSTD_TEST_ASSERT_EQ (pop, node2);
            MSTD_TEST_ASSERT_EQ (node1, mstd_islist_front (lst));
            MSTD_TEST_ASSERT_NULL (mstd_islist_next (node1));
        }
    }
}

MSTD_TEST (test_mstd_islist_is_empty, test_init, test_fin)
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
            mstd_islist_head lst = mstd_islist_new ();
            MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));
        }

        {
            mstd_islist_head lst = mstd_islist_new ();

            mstd_islist_node *node1 = &(arena[0].link);
            mstd_islist_push_front (&lst, node1);
            MSTD_TEST_ASSERT_FALSE (mstd_islist_is_empty (lst));

            (void)mstd_islist_pop_front (&lst);
            MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));
        }
    }
}

MSTD_TEST (test_mstd_islist_front, test_init, test_fin)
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
            mstd_islist_head lst = mstd_islist_new ();

            mstd_islist_node *node1 = &(arena[0].link);
            mstd_islist_push_front (&lst, node1);
            MSTD_TEST_ASSERT_EQ (node1, mstd_islist_front (lst));

            mstd_islist_node *node2 = &(arena[1].link);
            mstd_islist_push_front (&lst, node2);
            MSTD_TEST_ASSERT_EQ (node2, mstd_islist_front (lst));

            (void)mstd_islist_pop_front (&lst);
            MSTD_TEST_ASSERT_EQ (node1, mstd_islist_front (lst));
            (void)mstd_islist_pop_front (&lst);
            MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));
        }
    }
}

MSTD_TEST (test_mstd_islist_next, test_init, test_fin)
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
            mstd_islist_head lst = mstd_islist_new ();

            mstd_islist_node *node1 = &(arena[0].link);
            mstd_islist_push_front (&lst, node1);
            MSTD_TEST_ASSERT_EQ (node1, mstd_islist_front (lst));
            MSTD_TEST_ASSERT_NULL (mstd_islist_next (mstd_islist_front (lst)));

            mstd_islist_node *node2 = &(arena[1].link);
            mstd_islist_push_front (&lst, node2);
            MSTD_TEST_ASSERT_EQ (node2, mstd_islist_front (lst));
            MSTD_TEST_ASSERT_EQ (node1, mstd_islist_next (node2));
        }
    }
}

MSTD_TEST (test_mstd_islist_misc, test_init, test_fin)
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

        mstd_islist_head lst = mstd_islist_new ();

        MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_islist_node *node = &(n->link);

                MSTD_TEST_ASSERT_TRUE (mstd_islist_is_empty (lst));
                mstd_islist_push_front (&lst, node);
                MSTD_TEST_ASSERT_FALSE (mstd_islist_is_empty (lst));
                MSTD_TEST_ASSERT_EQ (mstd_islist_front (lst), node);
                MSTD_TEST_ASSERT_EQ (mstd_islist_next (node), NULL);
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
                MSTD_TEST_ASSERT_EQ (mstd_islist_next (&((arena + 0)->link)),
                                     NULL);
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
                            mstd_islist_next (mstd_islist_front (lst)), node);
                    }
                MSTD_TEST_ASSERT_FALSE (mstd_islist_is_empty (lst));
            }

        while (!mstd_islist_is_empty (lst))
            {
                mstd_islist_node *n = mstd_islist_front (lst);
                mstd_islist_node *pop = mstd_islist_next (n);
                if (pop != NULL)
                    {
                        mstd_islist_node *next = pop;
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
                MSTD_TEST_ASSERT_EQ (mstd_islist_next (&((arena + 0)->link)),
                                     NULL);
            }

        size_t i = 0;
        for (mstd_islist_node *n = mstd_islist_front (lst); n != NULL;
             n = mstd_islist_next (n))
            {
                size_t expected
                    = (mstd_islist_node_deref (n, Node, link))->payload;
                MSTD_TEST_ASSERT_EQ (expected, ARENA_NODE_COUNT - 1 - i);
                ++i;
            }
    }
}

MSTD_TEST_SUITE (mstd_islist_test, test_suite_init, test_suite_fin,
                 test_mstd_islist_new, test_mstd_islist_node_deref,
                 test_mstd_islist_push_front, test_mstd_islist_pop_front,
                 test_mstd_islist_push_after, test_mstd_islist_pop_after,
                 test_mstd_islist_is_empty, test_mstd_islist_front,
                 test_mstd_islist_next, test_mstd_islist_misc);

int
main (void)
{
    TestEnv tenv = { 0 };
    tenv.alloc = stdlib_alloc_new ();
    if (mstd_test_suite_run (mstd_islist_test, &tenv, MSTD_TEST_PARAMS_NONE)
        != 0)
        {
            return EXIT_FAILURE;
        }
    return EXIT_SUCCESS;
}
