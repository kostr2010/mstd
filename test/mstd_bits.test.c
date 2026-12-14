#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MSTD_BITS_IMPL
#include "include/mstd_bits.h"

#define MSTD_TEST_IMPL
#include "include/mstd_test.h"

#include "include/mstd_macro.h"

MSTD_TEST (test_mstd_bits_check_bit)
{
    MSTD_MACRO_UNUSED_VAR (env);

    {
        {
            uint_fast8_t v = 0x0U;
            _Bool e[CHAR_BIT * 1U] = { 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0x0, v);
        }

        {
            uint_fast8_t v = 0x1U;
            _Bool e[CHAR_BIT * 1U] = { 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0x1, v);
        }
        {
            uint_fast8_t v = 0x2U;
            _Bool e[CHAR_BIT * 1U] = { 0, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0x2, v);
        }
        {
            uint_fast8_t v = 0x3U;
            _Bool e[CHAR_BIT * 1U] = { 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0x3, v);
        }
        {
            uint_fast8_t v = 0x4U;
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0x4, v);
        }
        {
            uint_fast8_t v = 0x5U;
            _Bool e[CHAR_BIT * 1U] = { 1, 0, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0x5, v);
        }
        {
            uint_fast8_t v = 0x0fU;
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0x0f, v);
        }
        {
            uint_fast8_t v = 0xf0U;
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 0, 0, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0xf0, v);
        }
        {
            uint_fast8_t v = 0xffU;
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0xff, v);
        }
    }

    {
        {
            uint_fast16_t v = 0x0f00U;
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0x0f00, v);
        }
        {
            uint_fast16_t v = 0xff00U;
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0xff00, v);
        }
        {
            uint_fast16_t v = 0xff0fU;
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0xff0f, v);
        }
        {
            uint_fast16_t v = 0xffffU;
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0xffff, v);
        }
    }

    {
        {
            uint_fast32_t v = 0x0f000f0fU;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0x0f000f0f, v);
        }
        {
            uint_fast32_t v = 0xff000f0fU;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0xff000f0f, v);
        }
        {
            uint_fast32_t v = 0xff0f0f0fU;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0xff0f0f0f, v);
        }
        {
            uint_fast32_t v = 0xffff0f0fU;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0xffff0f0f, v);
        }
    }

    {
        {
            uint_fast64_t v = 0x0f000f0f0f000f0fU;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0x0f000f0f0f000f0f, v);
        }
        {
            uint_fast64_t v = 0xff000f0fff000f0fU;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0xff000f0fff000f0f, v);
        }
        {
            uint_fast64_t v = 0xff0f0f0fff0f0f0fU;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0xff0f0f0fff0f0f0f, v);
        }
        {
            uint_fast64_t v = 0xffff0f0fffff0f0fU;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (v, i));
                }
            MSTD_TEST_ASSERT_EQ (0xffff0f0fffff0f0f, v);
        }
    }
}

MSTD_TEST (test_mstd_bits_set_bit_not_change_bit)
{
    MSTD_MACRO_UNUSED_VAR (env);

    {
        {
            uint_fast8_t v = 0x0U;
            _Bool e[CHAR_BIT * 1U] = { 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u8 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u16 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0x0, v);
        }

        {
            uint_fast8_t v = 0x1U;
            _Bool e[CHAR_BIT * 1U] = { 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u8 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u16 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0x1, v);
        }
        {
            uint_fast8_t v = 0x2U;
            _Bool e[CHAR_BIT * 1U] = { 0, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u8 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u16 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0x2, v);
        }
        {
            uint_fast8_t v = 0x3U;
            _Bool e[CHAR_BIT * 1U] = { 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u8 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u16 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0x3, v);
        }
        {
            uint_fast8_t v = 0x4U;
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u8 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u16 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0x4, v);
        }
        {
            uint_fast8_t v = 0x5U;
            _Bool e[CHAR_BIT * 1U] = { 1, 0, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u8 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u16 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0x5, v);
        }
        {
            uint_fast8_t v = 0x0fU;
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u8 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u16 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0x0f, v);
        }
        {
            uint_fast8_t v = 0xf0U;
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 0, 0, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u8 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u16 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0xf0, v);
        }
        {
            uint_fast8_t v = 0xffU;
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u8 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u16 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0xff, v);
        }
    }

    {
        {
            uint_fast16_t v = 0x0f00U;
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u16 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0x0f00, v);
        }
        {
            uint_fast16_t v = 0xff00U;
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u16 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0xff00, v);
        }
        {
            uint_fast16_t v = 0xff0fU;
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u16 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0xff0f, v);
        }
        {
            uint_fast16_t v = 0xffffU;
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u16 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0xffff, v);
        }
    }

    {
        {
            uint_fast32_t v = 0x0f000f0fU;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0x0f000f0f, v);
        }
        {
            uint_fast32_t v = 0xff000f0fU;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0xff000f0f, v);
        }
        {
            uint_fast32_t v = 0xff0f0f0fU;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0xff0f0f0f, v);
        }
        {
            uint_fast32_t v = 0xffff0f0fU;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u32 (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0xffff0f0f, v);
        }
    }

    {
        {
            uint_fast64_t v = 0x0f000f0f0f000f0fU;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0x0f000f0f0f000f0f, v);
        }
        {
            uint_fast64_t v = 0xff000f0fff000f0fU;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0xff000f0fff000f0f, v);
        }
        {
            uint_fast64_t v = 0xff0f0f0fff0f0f0fU;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0xff0f0f0fff0f0f0f, v);
        }
        {
            uint_fast64_t v = 0xffff0f0fffff0f0fU;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_u64 (v, i, e[i]));
                }
            MSTD_TEST_ASSERT_EQ (0xffff0f0fffff0f0f, v);
        }
    }
}

MSTD_TEST (test_mstd_bits_set_bit)
{
    MSTD_MACRO_UNUSED_VAR (env);

    {
        {
            uint_fast8_t v = (uint_fast8_t)(~0x0U);
            _Bool e[CHAR_BIT * 1U] = { 0 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u8 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u16 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }

        {
            uint_fast8_t v = (uint_fast8_t)(~0x1U);
            _Bool e[CHAR_BIT * 1U] = { 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u8 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u16 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0x2U);
            _Bool e[CHAR_BIT * 1U] = { 0, 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u8 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u16 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0x3U);
            _Bool e[CHAR_BIT * 1U] = { 1, 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u8 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u16 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0x4U);
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u8 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u16 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0x5U);
            _Bool e[CHAR_BIT * 1U] = { 1, 0, 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u8 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u16 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0x0fU);
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u8 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u16 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0xf0U);
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 0, 0, 1, 1, 1, 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u8 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u16 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0xffU);
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u8 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u16 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
    }
    {
        {
            uint_fast16_t v = (uint_fast16_t)(~0x0f00U);
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            uint_fast16_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u16 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
        }
        {
            uint_fast16_t v = (uint_fast16_t)(~0xff00U);
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast16_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u16 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
        }
        {
            uint_fast16_t v = (uint_fast16_t)(~0xff0fU);
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast16_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u16 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
        }
        {
            uint_fast16_t v = (uint_fast16_t)(~0xffffU);
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast16_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u16 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
        }
    }
    {
        {
            uint_fast32_t v = (uint_fast32_t)(~0x0f000f0fU);
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            uint_fast32_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast32_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
        }
        {
            uint_fast32_t v = (uint_fast32_t)(~0xff000f0fU);
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast32_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast32_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
        }
        {
            uint_fast32_t v = (uint_fast32_t)(~0xff0f0f0fU);
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast32_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast32_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
        }
        {
            uint_fast32_t v = (uint_fast32_t)(~0xffff0f0fU);
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast32_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u32 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast32_t)mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
        }
    }
    {
        {
            uint_fast64_t v = (uint_fast64_t)(~0x0f000f0f0f000f0fU);
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            uint_fast64_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast64_t)~res, v);
        }
        {
            uint_fast64_t v = (uint_fast64_t)(~0xff000f0fff000f0fU);
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast64_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast64_t)~res, v);
        }
        {
            uint_fast64_t v = (uint_fast64_t)(~0xff0f0f0fff0f0f0fU);
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast64_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast64_t)~res, v);
        }
        {
            uint_fast64_t v = (uint_fast64_t)(~0xffff0f0fffff0f0fU);
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast64_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_u64 (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast64_t)~res, v);
        }
    }
}

MSTD_TEST (test_mstd_bits_toggle_bit)
{
    MSTD_MACRO_UNUSED_VAR (env);

    {
        {
            uint_fast8_t v = (uint_fast8_t)(~0x0U);
            _Bool e[CHAR_BIT * 1U] = { 0 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u8 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u16 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0x1U);
            _Bool e[CHAR_BIT * 1U] = { 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u8 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u16 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0x2U);
            _Bool e[CHAR_BIT * 1U] = { 0, 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u8 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u16 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0x3U);
            _Bool e[CHAR_BIT * 1U] = { 1, 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u8 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u16 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0x4U);
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u8 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u16 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0x5U);
            _Bool e[CHAR_BIT * 1U] = { 1, 0, 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u8 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u16 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0x0fU);
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u8 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u16 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0xf0U);
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 0, 0, 1, 1, 1, 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u8 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u16 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
        {
            uint_fast8_t v = (uint_fast8_t)(~0xffU);
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast8_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u8 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u8 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u16 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast8_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast8_t)~res, v);
        }
    }
    {
        {
            uint_fast16_t v = ~0x0f00U;
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            uint_fast16_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u16 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
        }
        {
            uint_fast16_t v = ~0xff00U;
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast16_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u16 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
        }
        {
            uint_fast16_t v = ~0xff0fU;
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast16_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u16 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
        }
        {
            uint_fast16_t v = ~0xffffU;
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast16_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u16 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u16 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast16_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast16_t)~res, v);
        }
    }

    {
        {
            uint_fast32_t v = ~0x0f000f0fUL;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            uint_fast32_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast32_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
        }
        {
            uint_fast32_t v = ~0xff000f0fUL;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast32_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast32_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
        }
        {
            uint_fast32_t v = ~0xff0f0f0fUL;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast32_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast32_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
        }
        {
            uint_fast32_t v = ~0xffff0f0fUL;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast32_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u32 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u32 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (uint_fast32_t)mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            // MSTD_TEST_ASSERT_EQ ((uint_fast32_t)~res, v);
        }
    }
    {
        {
            uint_fast64_t v = ~0x0f000f0f0f000f0fULL;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            uint_fast64_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast64_t)~res, v);
        }
        {
            uint_fast64_t v = ~0xff000f0fff000f0fULL;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast64_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast64_t)~res, v);
        }
        {
            uint_fast64_t v = ~0xff0f0f0fff0f0f0fULL;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast64_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast64_t)~res, v);
        }
        {
            uint_fast64_t v = ~0xffff0f0fffff0f0fULL;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            uint_fast64_t res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_u64 (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_u64 (res, i));
                }
            MSTD_TEST_ASSERT_EQ ((uint_fast64_t)~res, v);
        }
    }
}

MSTD_TEST_SUITE (test_suite_mstd_bits, test_mstd_bits_check_bit,
                 test_mstd_bits_set_bit_not_change_bit, test_mstd_bits_set_bit,
                 test_mstd_bits_toggle_bit);

static void
mstd_bits_pretest (mstd_test test, void *_Nullable env,
                   mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (env);
    MSTD_MACRO_UNUSED_VAR (params);

    printf ("Running test %s \n", test.name);
}

static void
mstd_bits_posttest (mstd_test test, void *_Nullable env,
                    mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (test);
    MSTD_MACRO_UNUSED_VAR (env);
    MSTD_MACRO_UNUSED_VAR (params);
}

int
main (void)
{
    if (mstd_test_suite_run (test_suite_mstd_bits, NULL, MSTD_TEST_PARAMS_NONE,
                             mstd_bits_pretest, mstd_bits_posttest)
        != 0)
        {
            return EXIT_FAILURE;
        }
    return EXIT_SUCCESS;
}
