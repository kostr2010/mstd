#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util/test_helpers.h"

#include "include/mstd_macro.h"

#define MSTD_TEST_IMPL
#include "include/mstd_test.h"
#undef MSTD_TEST_IMPL

#define MSTD_BITS_IMPL
#define MSTD_MAKE_STATIC
#include "include/mstd_bits.h"
#undef MSTD_MAKE_STATIC
#undef MSTD_BITS_IMPL

struct test_case_u8
{
    uint8_t v;
    _Bool e[CHAR_BIT * 1U];
};
typedef struct test_case_u8 test_case_u8;

struct test_case_u16
{
    uint16_t v;
    _Bool e[CHAR_BIT * 2U];
};
typedef struct test_case_u16 test_case_u16;

struct test_case_u32
{
    uint32_t v;
    _Bool e[CHAR_BIT * 4U];
};
typedef struct test_case_u32 test_case_u32;

struct test_case_u64
{
    uint64_t v;
    _Bool e[CHAR_BIT * 8U];
};
typedef struct test_case_u64 test_case_u64;

static const test_case_u8 TEST_CASES_U8[] = {
    { .v = 0x0U, .e = { 0 } },
    { .v = 0x1U, .e = { 1 } },
    { .v = 0x2U, .e = { 0, 1 } },
    { .v = 0x3U, .e = { 1, 1 } },
    { .v = 0x4U, .e = { 0, 0, 1 } },
    { .v = 0x5U, .e = { 1, 0, 1 } },
    { .v = 0x0fU, .e = { 1, 1, 1, 1 } },
    { .v = 0xf0U, .e = { 0, 0, 0, 0, 1, 1, 1, 1 } },
    { .v = 0xffU, .e = { 1, 1, 1, 1, 1, 1, 1, 1 } },
};

static const test_case_u16 TEST_CASES_U16[] = {
    { .v = 0x0f00U, .e = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 } },
    { .v = 0xff00U, .e = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { .v = 0xff0fU, .e = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { .v = 0xffffU, .e = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
};

static const test_case_u32 TEST_CASES_U32[] = {
    { .v = 0x0f000f0fUL,
      .e = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
             0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 } },
    { .v = 0xff000f0fUL,
      .e = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
             0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { .v = 0xff0f0f0fUL,
      .e = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
             1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { .v = 0xffff0f0fUL,
      .e = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
             1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
};

static const test_case_u64 TEST_CASES_U64[] = {
    { .v = 0x0f000f0f0f000f0fULL,
      .e = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
             0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1,
             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 } },
    { .v = 0xff000f0fff000f0fULL,
      .e = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
             0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1,
             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { .v = 0xff0f0f0fff0f0f0fULL,
      .e = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0,
             0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1,
             0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 } },
    { .v = 0xffff0f0fffff0f0fULL,
      .e = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1,
             1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1,
             0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },
};

static void
test_mstd_bits_check_bit_u8 (test_case_u8 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ (t.e[i], mstd_bits_check_u8 (t.v, i));
            MSTD_TEST_ASSERT_EQ (t.e[i], mstd_bits_check_u16 (t.v, i));
            MSTD_TEST_ASSERT_EQ (t.e[i], mstd_bits_check_u32 (t.v, i));
            MSTD_TEST_ASSERT_EQ (t.e[i], mstd_bits_check_u64 (t.v, i));
        }
}

static void
test_mstd_bits_check_bit_u16 (test_case_u16 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ (t.e[i], mstd_bits_check_u16 (t.v, i));
            MSTD_TEST_ASSERT_EQ (t.e[i], mstd_bits_check_u32 (t.v, i));
            MSTD_TEST_ASSERT_EQ (t.e[i], mstd_bits_check_u64 (t.v, i));
        }
}

static void
test_mstd_bits_check_bit_u32 (test_case_u32 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ (t.e[i], mstd_bits_check_u32 (t.v, i));
            MSTD_TEST_ASSERT_EQ (t.e[i], mstd_bits_check_u64 (t.v, i));
        }
}

static void
test_mstd_bits_check_bit_u64 (test_case_u64 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ (t.e[i], mstd_bits_check_u64 (t.v, i));
        }
}

static void
test_mstd_bits_set_same_bit_u8 (test_case_u8 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (t.e[i])
                {
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_set_u8 (t.v, i));
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_set_u16 (t.v, i));
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_set_u32 (t.v, i));
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_set_u64 (t.v, i));
                }
        }
}

static void
test_mstd_bits_set_same_bit_u16 (test_case_u16 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (t.e[i])
                {
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_set_u16 (t.v, i));
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_set_u32 (t.v, i));
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_set_u64 (t.v, i));
                }
        }
}

static void
test_mstd_bits_set_same_bit_u32 (test_case_u32 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (t.e[i])
                {
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_set_u32 (t.v, i));
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_set_u64 (t.v, i));
                }
        }
}

static void
test_mstd_bits_set_same_bit_u64 (test_case_u64 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (t.e[i])
                {
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_set_u64 (t.v, i));
                }
        }
}

static void
test_mstd_bits_clear_same_bit_u8 (test_case_u8 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (!t.e[i])
                {
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_clear_u8 (t.v, i));
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_clear_u16 (t.v, i));
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_clear_u32 (t.v, i));
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_clear_u64 (t.v, i));
                }
        }
}

static void
test_mstd_bits_clear_same_bit_u16 (test_case_u16 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (!t.e[i])
                {
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_clear_u16 (t.v, i));
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_clear_u32 (t.v, i));
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_clear_u64 (t.v, i));
                }
        }
}

static void
test_mstd_bits_clear_same_bit_u32 (test_case_u32 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (!t.e[i])
                {
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_clear_u32 (t.v, i));
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_clear_u64 (t.v, i));
                }
        }
}

static void
test_mstd_bits_clear_same_bit_u64 (test_case_u64 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (!t.e[i])
                {
                    MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_clear_u64 (t.v, i));
                }
        }
}

static void
test_mstd_bits_set_mstd_bits_clear_u8 (test_case_u8 t)
{
    uint8_t res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (t.e[i])
                {
                    res = mstd_bits_clear_u8 (res, i);
                }
            else
                {
                    res = mstd_bits_set_u8 (res, i);
                }
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u8 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (t.e[i])
                {
                    res = (uint8_t)mstd_bits_clear_u16 (res, i);
                }
            else
                {
                    res = (uint8_t)mstd_bits_set_u16 (res, i);
                }
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u16 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (t.e[i])
                {
                    res = (uint8_t)mstd_bits_clear_u32 (res, i);
                }
            else
                {
                    res = (uint8_t)mstd_bits_set_u32 (res, i);
                }
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u32 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (t.e[i])
                {
                    res = (uint8_t)mstd_bits_clear_u64 (res, i);
                }
            else
                {
                    res = (uint8_t)mstd_bits_set_u64 (res, i);
                }
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u64 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
}

static void
test_mstd_bits_set_mstd_bits_clear_u16 (test_case_u16 t)
{
    uint16_t res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (t.e[i])
                {
                    res = mstd_bits_clear_u16 (res, i);
                }
            else
                {
                    res = mstd_bits_set_u16 (res, i);
                }
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u16 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (t.e[i])
                {
                    res = (uint16_t)mstd_bits_clear_u32 (res, i);
                }
            else
                {
                    res = (uint16_t)mstd_bits_set_u32 (res, i);
                }
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u32 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (t.e[i])
                {
                    res = (uint16_t)mstd_bits_clear_u64 (res, i);
                }
            else
                {
                    res = (uint16_t)mstd_bits_set_u64 (res, i);
                }
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u64 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
}

static void
test_mstd_bits_set_mstd_bits_clear_u32 (test_case_u32 t)
{
    uint32_t res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (t.e[i])
                {
                    res = mstd_bits_clear_u32 (res, i);
                }
            else
                {
                    res = mstd_bits_set_u32 (res, i);
                }
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u32 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (t.e[i])
                {
                    res = (uint32_t)mstd_bits_clear_u64 (res, i);
                }
            else
                {
                    res = (uint32_t)mstd_bits_set_u64 (res, i);
                }
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u64 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
}

static void
test_mstd_bits_set_mstd_bits_clear_u64 (test_case_u64 t)
{
    uint64_t res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            if (t.e[i])
                {
                    res = mstd_bits_clear_u64 (res, i);
                }
            else
                {
                    res = mstd_bits_set_u64 (res, i);
                }
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u64 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
}

static void
test_mstd_bits_assign_same_bit_u8 (test_case_u8 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_assign_u8 (t.v, i, t.e[i]));
            MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_assign_u16 (t.v, i, t.e[i]));
            MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_assign_u32 (t.v, i, t.e[i]));
            MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_assign_u64 (t.v, i, t.e[i]));
        }
}

static void
test_mstd_bits_assign_same_bit_u16 (test_case_u16 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_assign_u16 (t.v, i, t.e[i]));
            MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_assign_u32 (t.v, i, t.e[i]));
            MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_assign_u64 (t.v, i, t.e[i]));
        }
}

static void
test_mstd_bits_assign_same_bit_u32 (test_case_u32 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_assign_u32 (t.v, i, t.e[i]));
            MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_assign_u64 (t.v, i, t.e[i]));
        }
}

static void
test_mstd_bits_assign_same_bit_u64 (test_case_u64 t)
{
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ (t.v, mstd_bits_assign_u64 (t.v, i, t.e[i]));
        }
}

static void
test_mstd_bits_assign_bit_u8 (test_case_u8 t)
{
    uint8_t res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = mstd_bits_assign_u8 (res, i, !t.e[i]);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u8 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = (uint8_t)mstd_bits_assign_u16 (res, i, !t.e[i]);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u8 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = (uint8_t)mstd_bits_assign_u32 (res, i, !t.e[i]);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u8 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = (uint8_t)mstd_bits_assign_u64 (res, i, !t.e[i]);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u8 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
}

static void
test_mstd_bits_assign_bit_u16 (test_case_u16 t)
{
    uint16_t res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = mstd_bits_assign_u16 (res, i, !t.e[i]);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u16 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = (uint16_t)mstd_bits_assign_u32 (res, i, !t.e[i]);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u16 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = (uint16_t)mstd_bits_assign_u64 (res, i, !t.e[i]);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u16 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
}

static void
test_mstd_bits_assign_bit_u32 (test_case_u32 t)
{
    uint32_t res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = mstd_bits_assign_u32 (res, i, !t.e[i]);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u32 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = (uint32_t)mstd_bits_assign_u64 (res, i, !t.e[i]);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u32 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
}

static void
test_mstd_bits_assign_bit_u64 (test_case_u64 t)
{
    uint64_t res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = mstd_bits_assign_u64 (res, i, !t.e[i]);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u64 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
}

static void
test_mstd_bits_toggle_bit_u8 (test_case_u8 t)
{
    uint8_t res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = mstd_bits_toggle_u8 (res, i);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u8 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = (uint8_t)mstd_bits_toggle_u16 (res, i);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u8 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = (uint8_t)mstd_bits_toggle_u32 (res, i);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u8 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = (uint8_t)mstd_bits_toggle_u64 (res, i);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u8 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
}

static void
test_mstd_bits_toggle_bit_u16 (test_case_u16 t)
{
    uint16_t res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = mstd_bits_toggle_u16 (res, i);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u16 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = (uint16_t)mstd_bits_toggle_u32 (res, i);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u16 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = (uint16_t)mstd_bits_toggle_u64 (res, i);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u16 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
}

static void
test_mstd_bits_toggle_bit_u32 (test_case_u32 t)
{
    uint32_t res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = mstd_bits_toggle_u32 (res, i);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u32 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
    res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = (uint32_t)mstd_bits_toggle_u64 (res, i);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u32 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
}

static void
test_mstd_bits_toggle_bit_u64 (test_case_u64 t)
{
    uint64_t res = t.v;
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            res = mstd_bits_toggle_u64 (res, i);
            MSTD_TEST_ASSERT_EQ (!t.e[i], mstd_bits_check_u64 (res, i));
        }
    for (size_t i = 0; i < sizeof (t.e) / sizeof (_Bool); ++i)
        {
            MSTD_TEST_ASSERT_EQ ((t.v >> i) & 0x1ULL, !((res >> i) & 0x1ULL));
        }
}

MSTD_TEST (test_mstd_bits_check_bit, test_init, test_fin)
{
    MSTD_MACRO_UNUSED_VAR (env);

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U8); ++i)
        {
            test_mstd_bits_check_bit_u8 (TEST_CASES_U8[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U16); ++i)
        {
            test_mstd_bits_check_bit_u16 (TEST_CASES_U16[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U32); ++i)
        {
            test_mstd_bits_check_bit_u32 (TEST_CASES_U32[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U64); ++i)
        {
            test_mstd_bits_check_bit_u64 (TEST_CASES_U64[i]);
        }
}

MSTD_TEST (test_mstd_bits_set_same_bit, test_init, test_fin)
{
    MSTD_MACRO_UNUSED_VAR (env);

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U8); ++i)
        {
            test_mstd_bits_set_same_bit_u8 (TEST_CASES_U8[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U16); ++i)
        {
            test_mstd_bits_set_same_bit_u16 (TEST_CASES_U16[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U32); ++i)
        {
            test_mstd_bits_set_same_bit_u32 (TEST_CASES_U32[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U64); ++i)
        {
            test_mstd_bits_set_same_bit_u64 (TEST_CASES_U64[i]);
        }
}

MSTD_TEST (test_mstd_bits_clear_same_bit, test_init, test_fin)
{
    MSTD_MACRO_UNUSED_VAR (env);

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U8); ++i)
        {
            test_mstd_bits_clear_same_bit_u8 (TEST_CASES_U8[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U16); ++i)
        {
            test_mstd_bits_clear_same_bit_u16 (TEST_CASES_U16[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U32); ++i)
        {
            test_mstd_bits_clear_same_bit_u32 (TEST_CASES_U32[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U64); ++i)
        {
            test_mstd_bits_clear_same_bit_u64 (TEST_CASES_U64[i]);
        }
}

MSTD_TEST (test_mstd_bits_set_mstd_bits_clear, test_init, test_fin)
{
    MSTD_MACRO_UNUSED_VAR (env);

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U8); ++i)
        {
            test_mstd_bits_set_mstd_bits_clear_u8 (TEST_CASES_U8[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U16); ++i)
        {
            test_mstd_bits_set_mstd_bits_clear_u16 (TEST_CASES_U16[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U32); ++i)
        {
            test_mstd_bits_set_mstd_bits_clear_u32 (TEST_CASES_U32[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U64); ++i)
        {
            test_mstd_bits_set_mstd_bits_clear_u64 (TEST_CASES_U64[i]);
        }
}

MSTD_TEST (test_mstd_bits_assign_same_bit, test_init, test_fin)
{
    MSTD_MACRO_UNUSED_VAR (env);

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U8); ++i)
        {
            test_mstd_bits_assign_same_bit_u8 (TEST_CASES_U8[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U16); ++i)
        {
            test_mstd_bits_assign_same_bit_u16 (TEST_CASES_U16[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U32); ++i)
        {
            test_mstd_bits_assign_same_bit_u32 (TEST_CASES_U32[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U64); ++i)
        {
            test_mstd_bits_assign_same_bit_u64 (TEST_CASES_U64[i]);
        }
}

MSTD_TEST (test_mstd_bits_assign_bit, test_init, test_fin)
{
    MSTD_MACRO_UNUSED_VAR (env);

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U8); ++i)
        {
            test_mstd_bits_assign_bit_u8 (TEST_CASES_U8[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U16); ++i)
        {
            test_mstd_bits_assign_bit_u16 (TEST_CASES_U16[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U32); ++i)
        {
            test_mstd_bits_assign_bit_u32 (TEST_CASES_U32[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U64); ++i)
        {
            test_mstd_bits_assign_bit_u64 (TEST_CASES_U64[i]);
        }
}

MSTD_TEST (test_mstd_bits_toggle_bit, test_init, test_fin)
{
    MSTD_MACRO_UNUSED_VAR (env);

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U8); ++i)
        {
            test_mstd_bits_toggle_bit_u8 (TEST_CASES_U8[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U16); ++i)
        {
            test_mstd_bits_toggle_bit_u16 (TEST_CASES_U16[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U32); ++i)
        {
            test_mstd_bits_toggle_bit_u32 (TEST_CASES_U32[i]);
        }

    for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (TEST_CASES_U64); ++i)
        {
            test_mstd_bits_toggle_bit_u64 (TEST_CASES_U64[i]);
        }
}

MSTD_TEST_SUITE (mstd_bits_test, test_suite_init, test_suite_fin,
                 test_mstd_bits_check_bit, test_mstd_bits_set_same_bit,
                 test_mstd_bits_clear_same_bit,
                 test_mstd_bits_set_mstd_bits_clear,
                 test_mstd_bits_assign_same_bit, test_mstd_bits_assign_bit,
                 test_mstd_bits_toggle_bit);

int
main (void)
{
    TestEnv tenv = { 0 };
    if (mstd_test_suite_run (mstd_bits_test, &tenv, MSTD_TEST_PARAMS_NONE)
        != 0)
        {
            return EXIT_FAILURE;
        }
    return EXIT_SUCCESS;
}
