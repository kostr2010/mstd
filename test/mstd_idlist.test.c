#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util/custom_allocators.h"
#include "util/test_helpers.h"

#include "include/mstd_macro.h"

#define MSTD_TEST_IMPL
#include "include/mstd_test.h"
#undef MSTD_TEST_IMPL

#define MSTD_IDLIST_IMPL
#define MSTD_MAKE_STATIC
#include "include/mstd_idlist.h"
#undef MSTD_MAKE_STATIC
#undef MSTD_IDLIST_IMPL

enum
{
    ARENA_NODE_COUNT = 100,
};

struct Node
{
    size_t payload;
    mstd_idlist_node link;
};
typedef struct Node Node;

MSTD_TEST (test_mstd_idlist_new, test_init, test_fin)
{
    MSTD_MACRO_UNUSED_VAR (env);

    {
        mstd_idlist_head lst = mstd_idlist_new ();

        MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));
    }
}

MSTD_TEST (test_mstd_idlist_deref, test_init, test_fin)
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
                    mstd_idlist_node *node = &(arena[i].link);
                    MSTD_TEST_ASSERT_EQ (&(arena[i]), mstd_idlist_node_deref (
                                                          node, Node, link));
                    MSTD_TEST_ASSERT_EQ (
                        i, mstd_idlist_node_deref (node, Node, link)->payload);
                }
        }

        {
            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    mstd_idlist_node *node = &(arena[i].link);
                    MSTD_TEST_ASSERT_EQ (
                        &(arena[i]),
                        mstd_idlist_node_deref_const (node, Node, link));
                    MSTD_TEST_ASSERT_EQ (
                        i, mstd_idlist_node_deref_const (node, Node, link)
                               ->payload);
                }
        }
    }
}

MSTD_TEST (test_mstd_idlist_push_front, test_init, test_fin)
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
            mstd_idlist_head lst = mstd_idlist_new ();
            MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));

            mstd_idlist_node *node = &(arena[0].link);

            mstd_idlist_push_front (&lst, node);
            MSTD_TEST_ASSERT_FALSE (mstd_idlist_is_empty (&lst));

            MSTD_TEST_ASSERT_EQ (node, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (node));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_prev (&lst, node));
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);
            mstd_idlist_node *node2 = &(arena[1].link);

            mstd_idlist_push_front (&lst, node1);
            mstd_idlist_push_front (&lst, node2);
            MSTD_TEST_ASSERT_FALSE (mstd_idlist_is_empty (&lst));

            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_prev (&lst, node2));
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_next (node2));
            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_prev (&lst, node1));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (node1));
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *prev = NULL;
            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    mstd_idlist_node *cur = &(arena[i].link);
                    mstd_idlist_push_front (&lst, cur);
                    MSTD_TEST_ASSERT_EQ (cur, mstd_idlist_front (&lst));
                    if (prev != NULL)
                        {
                            MSTD_TEST_ASSERT_EQ (prev, mstd_idlist_next (cur));
                            MSTD_TEST_ASSERT_EQ (
                                cur, mstd_idlist_prev (&lst, prev));
                        }
                    prev = cur;
                }
        }
    }
}

MSTD_TEST (test_mstd_idlist_pop_front, test_init, test_fin)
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
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node = &(arena[0].link);

            mstd_idlist_push_front (&lst, node);

            mstd_idlist_node *front = mstd_idlist_pop_front (&lst);

            MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));
            MSTD_TEST_ASSERT_EQ (front, node);
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);
            mstd_idlist_node *node2 = &(arena[1].link);

            mstd_idlist_push_front (&lst, node1);
            mstd_idlist_push_front (&lst, node2);

            mstd_idlist_node *front = NULL;

            front = mstd_idlist_pop_front (&lst);
            MSTD_TEST_ASSERT_EQ (front, node2);
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (node1));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_prev (&lst, node1));
            MSTD_TEST_ASSERT_FALSE (mstd_idlist_is_empty (&lst));

            front = mstd_idlist_pop_front (&lst);
            MSTD_TEST_ASSERT_EQ (front, node1);
            MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    mstd_idlist_push_front (&lst, &(arena[i].link));
                }

            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    MSTD_TEST_ASSERT_FALSE (mstd_idlist_is_empty (&lst));
                    (void)mstd_idlist_pop_front (&lst);
                }
            MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    mstd_idlist_node *node = &(arena[i].link);
                    mstd_idlist_push_front (&lst, node);
                    MSTD_TEST_ASSERT_FALSE (mstd_idlist_is_empty (&lst));
                    mstd_idlist_node *pop = mstd_idlist_pop_front (&lst);
                    MSTD_TEST_ASSERT_EQ (node, pop);
                    MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));
                }
        }
    }
}

MSTD_TEST (test_mstd_idlist_push_after, test_init, test_fin)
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
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);
            mstd_idlist_node *node2 = &(arena[1].link);

            mstd_idlist_push_front (&lst, node1);
            mstd_idlist_push_after (node1, node2);

            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_next (node1));
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_prev (&lst, node2));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (node2));
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);
            mstd_idlist_node *node2 = &(arena[1].link);
            mstd_idlist_node *node3 = &(arena[2].link);

            mstd_idlist_push_front (&lst, node1);
            mstd_idlist_push_after (node1, node2);
            mstd_idlist_push_after (node1, node3);

            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_EQ (node3, mstd_idlist_next (node1));
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_prev (&lst, node3));
            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_next (node3));
            MSTD_TEST_ASSERT_EQ (node3, mstd_idlist_prev (&lst, node2));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (node2));
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);
            mstd_idlist_node *node2 = &(arena[1].link);
            mstd_idlist_node *node3 = &(arena[2].link);

            mstd_idlist_push_front (&lst, node1);
            mstd_idlist_push_after (node1, node2);
            mstd_idlist_push_after (node2, node3);

            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_next (node1));
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_prev (&lst, node2));
            MSTD_TEST_ASSERT_EQ (node3, mstd_idlist_next (node2));
            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_prev (&lst, node3));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (node3));
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *back = NULL;
            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    mstd_idlist_node *cur = &(arena[i].link);
                    if (mstd_idlist_is_empty (&lst))
                        {
                            mstd_idlist_push_front (&lst, cur);
                        }
                    else
                        {
                            MSTD_TEST_ASSERT_NONNULL (back);
                            mstd_idlist_push_after (back, cur);
                            MSTD_TEST_ASSERT_EQ (cur, mstd_idlist_next (back));
                            MSTD_TEST_ASSERT_EQ (back,
                                                 mstd_idlist_prev (&lst, cur));
                            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (cur));
                        }
                    back = cur;
                }
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
                {
                    mstd_idlist_node *cur = &(arena[i].link);
                    if (mstd_idlist_is_empty (&lst))
                        {
                            mstd_idlist_push_front (&lst, cur);
                        }
                    else
                        {
                            mstd_idlist_node *front = mstd_idlist_front (&lst);
                            mstd_idlist_node *n = mstd_idlist_next (front);
                            mstd_idlist_push_after (front, cur);
                            MSTD_TEST_ASSERT_EQ (cur,
                                                 mstd_idlist_next (front));
                            MSTD_TEST_ASSERT_EQ (front,
                                                 mstd_idlist_prev (&lst, cur));
                            MSTD_TEST_ASSERT_EQ (front,
                                                 mstd_idlist_prev (&lst, cur));
                            MSTD_TEST_ASSERT_EQ (n, mstd_idlist_next (cur));
                            if (n != NULL)
                                {
                                    MSTD_TEST_ASSERT_EQ (
                                        cur, mstd_idlist_prev (&lst, n));
                                }
                        }
                }
        }
    }
}

MSTD_TEST (test_mstd_idlist_pop_node, test_init, test_fin)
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
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);

            mstd_idlist_push_front (&lst, node1);

            mstd_idlist_pop_node (node1);

            MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);
            mstd_idlist_node *node2 = &(arena[1].link);

            mstd_idlist_push_front (&lst, node1);
            mstd_idlist_push_after (node1, node2);

            mstd_idlist_pop_node (node1);

            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (node2));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_prev (&lst, node2));
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);
            mstd_idlist_node *node2 = &(arena[1].link);

            mstd_idlist_push_front (&lst, node1);
            mstd_idlist_push_after (node1, node2);

            mstd_idlist_pop_node (node2);

            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (node1));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_prev (&lst, node1));
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);
            mstd_idlist_node *node2 = &(arena[1].link);
            mstd_idlist_node *node3 = &(arena[2].link);

            mstd_idlist_push_front (&lst, node1);
            mstd_idlist_push_after (node1, node2);
            mstd_idlist_push_after (node2, node3);

            mstd_idlist_pop_node (node1);
            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_EQ (node3, mstd_idlist_next (node2));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_prev (&lst, node2));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (node3));
            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_prev (&lst, node3));

            mstd_idlist_pop_node (node3);
            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (node2));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_prev (&lst, node2));
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);
            mstd_idlist_node *node2 = &(arena[1].link);
            mstd_idlist_node *node3 = &(arena[2].link);

            mstd_idlist_push_front (&lst, node1);
            mstd_idlist_push_after (node1, node2);
            mstd_idlist_push_after (node2, node3);

            mstd_idlist_pop_node (node2);
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_EQ (node3, mstd_idlist_next (node1));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_prev (&lst, node1));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (node3));
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_prev (&lst, node3));

            mstd_idlist_pop_node (node1);
            MSTD_TEST_ASSERT_EQ (node3, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (node3));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_prev (&lst, node3));
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);
            mstd_idlist_node *node2 = &(arena[1].link);
            mstd_idlist_node *node3 = &(arena[2].link);

            mstd_idlist_push_front (&lst, node1);
            mstd_idlist_push_after (node1, node2);
            mstd_idlist_push_after (node2, node3);

            mstd_idlist_pop_node (node3);
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_next (node1));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_prev (&lst, node1));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (node2));
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_prev (&lst, node2));

            mstd_idlist_pop_node (node2);
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_next (node1));
            MSTD_TEST_ASSERT_NULL (mstd_idlist_prev (&lst, node1));
        }
    }
}

MSTD_TEST (test_mstd_idlist_is_empty, test_init, test_fin)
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
            mstd_idlist_head lst = mstd_idlist_new ();
            MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));
        }

        {
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);
            mstd_idlist_push_front (&lst, node1);
            MSTD_TEST_ASSERT_FALSE (mstd_idlist_is_empty (&lst));

            (void)mstd_idlist_pop_front (&lst);
            MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));
        }
    }
}

MSTD_TEST (test_mstd_idlist_front, test_init, test_fin)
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
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);
            mstd_idlist_push_front (&lst, node1);
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_front (&lst));

            mstd_idlist_node *node2 = &(arena[1].link);
            mstd_idlist_push_front (&lst, node2);
            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_front (&lst));

            (void)mstd_idlist_pop_front (&lst);
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_front (&lst));
            (void)mstd_idlist_pop_front (&lst);
            MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));
        }
    }
}

MSTD_TEST (test_mstd_idlist_next, test_init, test_fin)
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
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);
            mstd_idlist_push_front (&lst, node1);
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_NULL (
                mstd_idlist_next (mstd_idlist_front (&lst)));

            mstd_idlist_node *node2 = &(arena[1].link);
            mstd_idlist_push_front (&lst, node2);
            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_next (node2));
        }
    }
}

MSTD_TEST (test_mstd_idlist_prev, test_init, test_fin)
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
            mstd_idlist_head lst = mstd_idlist_new ();

            mstd_idlist_node *node1 = &(arena[0].link);
            mstd_idlist_push_front (&lst, node1);
            MSTD_TEST_ASSERT_EQ (node1, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_NULL (
                mstd_idlist_prev (&lst, mstd_idlist_front (&lst)));

            mstd_idlist_node *node2 = &(arena[1].link);
            mstd_idlist_push_front (&lst, node2);
            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_front (&lst));
            MSTD_TEST_ASSERT_EQ (node2, mstd_idlist_prev (&lst, node1));
        }
    }
}

MSTD_TEST (test_mstd_idlist_misc, test_init, test_fin)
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

        mstd_idlist_head lst = mstd_idlist_new ();

        MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_idlist_node *node = &(n->link);

                MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));
                mstd_idlist_push_front (&lst, node);
                MSTD_TEST_ASSERT_FALSE (mstd_idlist_is_empty (&lst));
                MSTD_TEST_ASSERT_EQ (mstd_idlist_front (&lst), node);
                MSTD_TEST_ASSERT_EQ (mstd_idlist_next (node), NULL);
                MSTD_TEST_ASSERT_EQ (mstd_idlist_prev (&lst, node), NULL);
                mstd_idlist_node *pop = mstd_idlist_pop_front (&lst);
                MSTD_TEST_ASSERT_EQ (pop, node);
                size_t expected
                    = (mstd_idlist_node_deref (pop, Node, link))->payload;
                MSTD_TEST_ASSERT_EQ (expected, i);
            }
        MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_idlist_node *node = &(n->link);

                mstd_idlist_push_front (&lst, node);
                MSTD_TEST_ASSERT_FALSE (mstd_idlist_is_empty (&lst));
                MSTD_TEST_ASSERT_EQ (mstd_idlist_front (&lst), node);
            }

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                size_t idx = ARENA_NODE_COUNT - i - 1;
                Node *n = arena + idx;
                mstd_idlist_node *node = &(n->link);

                MSTD_TEST_ASSERT_FALSE (mstd_idlist_is_empty (&lst));
                MSTD_TEST_ASSERT_EQ (mstd_idlist_front (&lst), node);
                mstd_idlist_node *pop = mstd_idlist_pop_front (&lst);
                MSTD_TEST_ASSERT_EQ (pop, node);
                size_t expected
                    = (mstd_idlist_node_deref (pop, Node, link))->payload;
                MSTD_TEST_ASSERT_EQ (expected, idx);
            }
        MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_idlist_node *node = &(n->link);

                if (mstd_idlist_is_empty (&lst))
                    {
                        mstd_idlist_push_front (&lst, node);
                    }
                else
                    {
                        mstd_idlist_push_after (mstd_idlist_front (&lst),
                                                node);
                        MSTD_TEST_ASSERT_EQ (
                            mstd_idlist_next (mstd_idlist_front (&lst)), node);
                        MSTD_TEST_ASSERT_EQ (mstd_idlist_prev (&lst, node),
                                             mstd_idlist_front (&lst));
                    }
                MSTD_TEST_ASSERT_FALSE (mstd_idlist_is_empty (&lst));
            }

        while (!mstd_idlist_is_empty (&lst))
            {
                mstd_idlist_node *n = mstd_idlist_front (&lst);
                mstd_idlist_node *pop = mstd_idlist_next (n);
                if (pop != NULL)
                    {
                        mstd_idlist_pop_node (pop);
                    }
                else
                    {
                        pop = mstd_idlist_pop_front (&lst);
                        MSTD_TEST_ASSERT_EQ (n, pop);
                    }
            }
        MSTD_TEST_ASSERT_TRUE (mstd_idlist_is_empty (&lst));

        for (size_t i = 0; i < ARENA_NODE_COUNT; ++i)
            {
                Node *n = arena + i;
                mstd_idlist_node *node = &(n->link);

                mstd_idlist_push_front (&lst, node);
                MSTD_TEST_ASSERT_FALSE (mstd_idlist_is_empty (&lst));
                MSTD_TEST_ASSERT_EQ (mstd_idlist_front (&lst), node);
                MSTD_TEST_ASSERT_EQ (mstd_idlist_next (&((arena + 0)->link)),
                                     NULL);
            }

        size_t i = 0;
        for (mstd_idlist_node *n = mstd_idlist_front (&lst); n != NULL;
             n = mstd_idlist_next (n))
            {
                size_t expected
                    = (mstd_idlist_node_deref (n, Node, link))->payload;
                MSTD_TEST_ASSERT_EQ (expected, ARENA_NODE_COUNT - 1 - i);
                ++i;
            }
    }
}

MSTD_TEST_SUITE (mstd_idlist_test, test_suite_init, test_suite_fin,
                 test_mstd_idlist_new, test_mstd_idlist_deref,
                 test_mstd_idlist_push_front, test_mstd_idlist_pop_front,
                 test_mstd_idlist_push_after, test_mstd_idlist_pop_node,
                 test_mstd_idlist_is_empty, test_mstd_idlist_front,
                 test_mstd_idlist_next, test_mstd_idlist_prev,
                 test_mstd_idlist_misc);

int
main (void)
{
    TestEnv tenv = { 0 };
    tenv.alloc = stdlib_alloc_new ();
    if (mstd_test_suite_run (mstd_idlist_test, &tenv, MSTD_TEST_PARAMS_NONE)
        != 0)
        {
            return EXIT_FAILURE;
        }
    return EXIT_SUCCESS;
}
