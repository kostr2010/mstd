#include <stdio.h>
#include <stdlib.h>

#define MSTD_ARR_IMPL
#include "include/mstd_arr.h"

#define MSTD_TEST_IMPL
#include "include/mstd_test.h"

// make static to catch not covered API
#define MSTD_MAKE_STATIC
#define MSTD_ILIST_IMPL
#include "include/mstd_ilist.h"

#include "include/mstd_macro.h"
#include "util/custom_allocators.h"

struct int_node
{
    int value;
    mstd_ilist_node ilist;
};
typedef struct int_node int_node;

static void
check_len_0_ilist (mstd_ilist *lst)
{
    MSTD_TEST_ASSERT_EQ (mstd_ilist_len (lst), 0);
    MSTD_TEST_ASSERT_TRUE (mstd_ilist_is_empty (lst));
    MSTD_TEST_ASSERT_EQ (lst->head.prev, &lst->head);
    MSTD_TEST_ASSERT_EQ (lst->head.next, &lst->head);
}

static void
check_len_1_ilist (mstd_ilist *lst, mstd_ilist_node *first)
{
    MSTD_TEST_ASSERT_EQ (mstd_ilist_len (lst), 1);
    MSTD_TEST_ASSERT_FALSE (mstd_ilist_is_empty (lst));
    MSTD_TEST_ASSERT_EQ (mstd_ilist_front_const (lst),
                         mstd_ilist_back_const (lst));
    MSTD_TEST_ASSERT_EQ (mstd_ilist_front_const (lst), first);
    MSTD_TEST_ASSERT_EQ (mstd_ilist_at_const (lst, 0), first);
    MSTD_TEST_ASSERT_EQ (lst->head.prev, first);
    MSTD_TEST_ASSERT_EQ (lst->head.next, first);
    MSTD_TEST_ASSERT_EQ (first->next, &lst->head);
    MSTD_TEST_ASSERT_EQ (first->prev, &lst->head);
}

static void
check_len_2_ilist (mstd_ilist *lst, mstd_ilist_node *first,
                   mstd_ilist_node *second)
{
    MSTD_TEST_ASSERT_EQ (mstd_ilist_len (lst), 2);
    MSTD_TEST_ASSERT_FALSE (mstd_ilist_is_empty (lst));
    MSTD_TEST_ASSERT_EQ (mstd_ilist_front_const (lst), first);
    MSTD_TEST_ASSERT_EQ (mstd_ilist_back_const (lst), second);
    MSTD_TEST_ASSERT_EQ (mstd_ilist_at_const (lst, 0), first);
    MSTD_TEST_ASSERT_EQ (mstd_ilist_at_const (lst, 1), second);
    MSTD_TEST_ASSERT_EQ (lst->head.prev, second);
    MSTD_TEST_ASSERT_EQ (lst->head.next, first);
    MSTD_TEST_ASSERT_EQ (first->next, second);
    MSTD_TEST_ASSERT_EQ (first->prev, &lst->head);
    MSTD_TEST_ASSERT_EQ (second->next, &lst->head);
    MSTD_TEST_ASSERT_EQ (second->prev, first);
}

static void
check_len_3_ilist (mstd_ilist *lst, mstd_ilist_node *first,
                   mstd_ilist_node *second, mstd_ilist_node *third)
{
    MSTD_TEST_ASSERT_EQ (mstd_ilist_len (lst), 3);
    MSTD_TEST_ASSERT_FALSE (mstd_ilist_is_empty (lst));
    MSTD_TEST_ASSERT_EQ (mstd_ilist_front_const (lst), first);
    MSTD_TEST_ASSERT_EQ (mstd_ilist_back_const (lst), third);
    MSTD_TEST_ASSERT_EQ (mstd_ilist_at_const (lst, 0), first);
    MSTD_TEST_ASSERT_EQ (mstd_ilist_at_const (lst, 1), second);
    MSTD_TEST_ASSERT_EQ (mstd_ilist_at_const (lst, 2), third);
    MSTD_TEST_ASSERT_EQ (lst->head.prev, third);
    MSTD_TEST_ASSERT_EQ (lst->head.next, first);
    MSTD_TEST_ASSERT_EQ (first->next, second);
    MSTD_TEST_ASSERT_EQ (first->prev, &lst->head);
    MSTD_TEST_ASSERT_EQ (second->next, third);
    MSTD_TEST_ASSERT_EQ (second->prev, first);
    MSTD_TEST_ASSERT_EQ (third->next, &lst->head);
    MSTD_TEST_ASSERT_EQ (third->prev, second);
}

MSTD_TEST (test_mstd_ilist_simple)
{
    MSTD_MACRO_UNUSED_VAR (env);

    mstd_ilist_new (l);

    int_node arena[]
        = { { .value = 0, .ilist = { .prev = NULL, .next = NULL } },
            { .value = 1, .ilist = { .prev = NULL, .next = NULL } },
            { .value = 2, .ilist = { .prev = NULL, .next = NULL } } };
    mstd_ilist_node *n1 = &arena[0].ilist;
    mstd_ilist_node *n2 = &arena[1].ilist;
    mstd_ilist_node *n3 = &arena[2].ilist;

    check_len_0_ilist (&l);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_push_back (&l, n1), n1);
    check_len_1_ilist (&l, n1);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_push_back (&l, n2), n2);
    check_len_2_ilist (&l, n1, n2);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_push_back (&l, n3), n3);
    check_len_3_ilist (&l, n1, n2, n3);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_pop_back (&l), n3);
    check_len_2_ilist (&l, n1, n2);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_pop_back (&l), n2);
    check_len_1_ilist (&l, n1);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_pop_back (&l), n1);
    check_len_0_ilist (&l);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_push_front (&l, n1), n1);
    check_len_1_ilist (&l, n1);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_push_front (&l, n2), n2);
    check_len_2_ilist (&l, n2, n1);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_push_front (&l, n3), n3);
    check_len_3_ilist (&l, n3, n2, n1);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_pop_front (&l), n3);
    check_len_2_ilist (&l, n2, n1);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_pop_front (&l), n2);
    check_len_1_ilist (&l, n1);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_pop_front (&l), n1);
    check_len_0_ilist (&l);
}

MSTD_TEST (test_mstd_ilist_insert)
{
    MSTD_MACRO_UNUSED_VAR (env);

    mstd_ilist_new (l);

    int_node arena[]
        = { { .value = 0, .ilist = { .prev = NULL, .next = NULL } },
            { .value = 1, .ilist = { .prev = NULL, .next = NULL } },
            { .value = 2, .ilist = { .prev = NULL, .next = NULL } } };
    mstd_ilist_node *n1 = &arena[0].ilist;
    mstd_ilist_node *n2 = &arena[1].ilist;
    mstd_ilist_node *n3 = &arena[2].ilist;

    check_len_0_ilist (&l);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_insert_after (&l.head, n1), n1);
    MSTD_TEST_ASSERT_EQ (mstd_ilist_node_unpack (n1, int_node, ilist),
                         &arena[0]);
    MSTD_TEST_ASSERT_EQ (mstd_ilist_node_unpack (n1, int_node, ilist)->value,
                         arena[0].value);
    check_len_1_ilist (&l, n1);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_insert_before (n1, n2), n2);
    MSTD_TEST_ASSERT_EQ (mstd_ilist_node_unpack (n2, int_node, ilist),
                         &arena[1]);
    MSTD_TEST_ASSERT_EQ (mstd_ilist_node_unpack (n2, int_node, ilist)->value,
                         arena[1].value);
    check_len_2_ilist (&l, n2, n1);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_insert_before (n2, n3), n3);
    MSTD_TEST_ASSERT_EQ (mstd_ilist_node_unpack (n3, int_node, ilist),
                         &arena[2]);
    MSTD_TEST_ASSERT_EQ (mstd_ilist_node_unpack (n3, int_node, ilist)->value,
                         arena[2].value);
    check_len_3_ilist (&l, n3, n2, n1);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_erase (n2), n2);
    check_len_2_ilist (&l, n3, n1);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_erase (n1), n1);
    check_len_1_ilist (&l, n3);

    MSTD_TEST_ASSERT_EQ (mstd_ilist_erase (n3), n3);
    check_len_0_ilist (&l);
}

MSTD_TEST (test_mstd_ilist_array_based)
{
    const mstd_alloc alloc = *((mstd_alloc *)(env));

    const size_t elem_cap = 100U;

    int_node *arena = NULL;
    MSTD_MACRO_SCOPE (arena = mstd_arr_new (int_node, alloc),
                      mstd_arr_delete (arena))
    {
        arena = mstd_arr_fit_at_least (arena, elem_cap);

        mstd_ilist_new (node_list);
        mstd_ilist_new (free_list);

        const int_node empty_int_node
            = { .value = -1, .ilist = { .prev = NULL, .next = NULL } };
        for (size_t i = 0; i < elem_cap; ++i)
            {
                mstd_arr_push (arena, empty_int_node);
                mstd_ilist_push_back (&free_list,
                                      &mstd_arr_back (arena).ilist);
            }

        MSTD_TEST_ASSERT_TRUE (mstd_ilist_is_empty (&node_list));
        MSTD_TEST_ASSERT_EQ (mstd_ilist_len (&free_list), elem_cap);

        for (size_t i = 0; i < elem_cap; ++i)
            {
                mstd_ilist_node *new = mstd_ilist_pop_back (&free_list);
                mstd_ilist_node_unpack (new, int_node, ilist)->value = (int)i;
                mstd_ilist_push_back (&node_list, new);
            }

        MSTD_TEST_ASSERT_TRUE (mstd_ilist_is_empty (&free_list));
        MSTD_TEST_ASSERT_EQ (mstd_ilist_len (&node_list), elem_cap);
    }
}

MSTD_TEST (test_mstd_ilist_iteration)
{
    const mstd_alloc alloc = *((mstd_alloc *)(env));

    mstd_ilist_new (l);

    const size_t count = 1024;

    int_node *arena = NULL;
    MSTD_MACRO_SCOPE (arena = mstd_arr_new (int_node, alloc),
                      mstd_arr_delete (arena))
    {
        MSTD_TEST_ASSERT_NONNULL (arena);
        arena = mstd_arr_fit_at_least (arena, count);
        MSTD_TEST_ASSERT_NONNULL (arena);

        for (size_t i = 0; i < count; ++i)
            {
                int_node val
                    = (int_node){ .value = (int)i,
                                  .ilist = { .next = NULL, .prev = NULL } };
                mstd_arr_push (arena, val);
            }
        for (size_t i = mstd_arr_len (arena) - 1; i > 0; --i)
            {
                mstd_ilist_node *inode = &((arena + i)->ilist);
                mstd_ilist_push_back (&l, inode);
            }
        mstd_ilist_node *inode = &(arena->ilist);
        mstd_ilist_push_back (&l, inode);
        size_t idx = 1;
        for (mstd_ilist_node *i = mstd_ilist_front (&l);
             i != mstd_ilist_head (&l); i = i->next)
            {
                int_node *node = mstd_ilist_node_unpack (i, int_node, ilist);
                MSTD_TEST_ASSERT_EQ ((size_t)node->value, count - idx);
                ++idx;
            }
        MSTD_TEST_ASSERT_EQ (idx, count + 1);
        idx = 0;
        for (mstd_ilist_node *i = mstd_ilist_back (&l);
             i != mstd_ilist_head (&l); i = i->prev)
            {
                int_node *node = mstd_ilist_node_unpack (i, int_node, ilist);
                MSTD_TEST_ASSERT_EQ ((size_t)node->value, idx);
                ++idx;
            }
        MSTD_TEST_ASSERT_EQ (idx, count);
    }
}

MSTD_TEST_SUITE (test_suite_mstd_ilist, test_mstd_ilist_simple,
                 test_mstd_ilist_insert, test_mstd_ilist_array_based,
                 test_mstd_ilist_iteration);

static void
mstd_ilist_pretest (mstd_test test, void *_Nullable env,
                    mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (params);
    printf ("Running test %s \n", test.name);

    mstd_alloc *alloc = (mstd_alloc *)(env);
    tracking_resource *resource = (tracking_resource *)(alloc->resource);
    MSTD_TEST_ASSERT (resource->allocated == 0);
}

static void
mstd_ilist_posttest (mstd_test test, void *_Nullable env,
                     mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (test);
    MSTD_MACRO_UNUSED_VAR (params);

    mstd_alloc *alloc = (mstd_alloc *)(env);
    tracking_resource *resource = (tracking_resource *)(alloc->resource);
    MSTD_TEST_ASSERT (resource->allocated == 0);
}

int
main (void)
{
    tracking_resource r = { .allocated = 0 };
    mstd_alloc alloc = tracking_alloc_new (&r);

    if (mstd_test_suite_run (test_suite_mstd_ilist, &alloc,
                             MSTD_TEST_PARAMS_NONE, mstd_ilist_pretest,
                             mstd_ilist_posttest)
        != 0)
        {
            return EXIT_FAILURE;
        }
    return EXIT_SUCCESS;
}
