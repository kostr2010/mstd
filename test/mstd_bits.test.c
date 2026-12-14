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
            unsigned char v = 0x0;
            _Bool e[CHAR_BIT * 1U] = { 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x0, v);
        }

        {
            unsigned char v = 0x1;
            _Bool e[CHAR_BIT * 1U] = { 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x1, v);
        }
        {
            unsigned char v = 0x2;
            _Bool e[CHAR_BIT * 1U] = { 0, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x2, v);
        }
        {
            unsigned char v = 0x3;
            _Bool e[CHAR_BIT * 1U] = { 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x3, v);
        }
        {
            unsigned char v = 0x4;
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x4, v);
        }
        {
            unsigned char v = 0x5;
            _Bool e[CHAR_BIT * 1U] = { 1, 0, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x5, v);
        }
        {
            unsigned char v = 0x0f;
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x0f, v);
        }
        {
            unsigned char v = 0xf0;
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 0, 0, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xf0, v);
        }
        {
            unsigned char v = 0xff;
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xff, v);
        }
    }

    {
        {
            unsigned int v = 0x0f00;
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x0f00, v);
        }
        {
            unsigned int v = 0xff00;
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xff00, v);
        }
        {
            unsigned int v = 0xff0f;
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xff0f, v);
        }
        {
            unsigned int v = 0xffff;
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xffff, v);
        }
    }

    {
        {
            unsigned long v = 0x0f000f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x0f000f0f, v);
        }
        {
            unsigned long v = 0xff000f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xff000f0f, v);
        }
        {
            unsigned long v = 0xff0f0f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xff0f0f0f, v);
        }
        {
            unsigned long v = 0xffff0f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xffff0f0f, v);
        }
    }

    {
        {
            unsigned long long v = 0x0f000f0f0f000f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x0f000f0f0f000f0f, v);
        }
        {
            unsigned long long v = 0xff000f0fff000f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xff000f0fff000f0f, v);
        }
        {
            unsigned long long v = 0xff0f0f0fff0f0f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xff0f0f0fff0f0f0f, v);
        }
        {
            unsigned long long v = 0xffff0f0fffff0f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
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
            unsigned char v = 0x0;
            _Bool e[CHAR_BIT * 1U] = { 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_uc (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ui (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x0, v);
        }

        {
            unsigned char v = 0x1;
            _Bool e[CHAR_BIT * 1U] = { 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_uc (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ui (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x1, v);
        }
        {
            unsigned char v = 0x2;
            _Bool e[CHAR_BIT * 1U] = { 0, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_uc (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ui (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x2, v);
        }
        {
            unsigned char v = 0x3;
            _Bool e[CHAR_BIT * 1U] = { 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_uc (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ui (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x3, v);
        }
        {
            unsigned char v = 0x4;
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_uc (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ui (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x4, v);
        }
        {
            unsigned char v = 0x5;
            _Bool e[CHAR_BIT * 1U] = { 1, 0, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_uc (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ui (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x5, v);
        }
        {
            unsigned char v = 0x0f;
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_uc (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ui (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x0f, v);
        }
        {
            unsigned char v = 0xf0;
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 0, 0, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_uc (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ui (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xf0, v);
        }
        {
            unsigned char v = 0xff;
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_uc (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ui (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xff, v);
        }
    }

    {
        {
            unsigned int v = 0x0f00;
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ui (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x0f00, v);
        }
        {
            unsigned int v = 0xff00;
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ui (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xff00, v);
        }
        {
            unsigned int v = 0xff0f;
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ui (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xff0f, v);
        }
        {
            unsigned int v = 0xffff;
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ui (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xffff, v);
        }
    }

    {
        {
            unsigned long v = 0x0f000f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x0f000f0f, v);
        }
        {
            unsigned long v = 0xff000f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xff000f0f, v);
        }
        {
            unsigned long v = 0xff0f0f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xff0f0f0f, v);
        }
        {
            unsigned long v = 0xffff0f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ul (v, i, e[i]));
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xffff0f0f, v);
        }
    }

    {
        {
            unsigned long long v = 0x0f000f0f0f000f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0x0f000f0f0f000f0f, v);
        }
        {
            unsigned long long v = 0xff000f0fff000f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xff000f0fff000f0f, v);
        }
        {
            unsigned long long v = 0xff0f0f0fff0f0f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
                }
            MSTD_TEST_ASSERT_EQ (0xff0f0f0fff0f0f0f, v);
        }
        {
            unsigned long long v = 0xffff0f0fffff0f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set_ull (v, i, e[i]));
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
                    MSTD_TEST_ASSERT_EQ (v, mstd_bits_set (v, i, e[i]));
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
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
            unsigned char v = (unsigned char)(~0x0);
            _Bool e[CHAR_BIT * 1U] = { 0 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_uc (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ui (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }

        {
            unsigned char v = (unsigned char)(~0x1);
            _Bool e[CHAR_BIT * 1U] = { 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_uc (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ui (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0x2);
            _Bool e[CHAR_BIT * 1U] = { 0, 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_uc (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ui (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0x3);
            _Bool e[CHAR_BIT * 1U] = { 1, 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_uc (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ui (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0x4);
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_uc (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ui (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0x5);
            _Bool e[CHAR_BIT * 1U] = { 1, 0, 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_uc (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ui (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0x0f);
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_uc (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ui (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0xf0);
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 0, 0, 1, 1, 1, 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_uc (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ui (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0xff);
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_uc (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ui (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
    }

    {
        {
            unsigned int v = 0x0f00;
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            unsigned int res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_ui (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned int v = 0xff00;
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned int res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_ui (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned int v = 0xff0f;
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned int res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_ui (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned int v = 0xffff;
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned int res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_ui (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
    }

    {
        {
            unsigned long v = 0x0f000f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            unsigned long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned long)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned long v = 0xff000f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned long)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned long v = 0xff0f0f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned long)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned long v = 0xffff0f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_ul (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned long)mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
    }

    {
        {
            unsigned long long v = 0x0f000f0f0f000f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            unsigned long long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned long long v = 0xff000f0fff000f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned long long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned long long v = 0xff0f0f0fff0f0f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned long long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned long long v = 0xffff0f0fffff0f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned long long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set_ull (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
    }
}

MSTD_TEST (test_mstd_bits_toggle_bit)
{
    MSTD_MACRO_UNUSED_VAR (env);

    {
        {
            unsigned char v = (unsigned char)(~0x0);
            _Bool e[CHAR_BIT * 1U] = { 0 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_uc (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ui (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0x1);
            _Bool e[CHAR_BIT * 1U] = { 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_uc (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ui (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0x2);
            _Bool e[CHAR_BIT * 1U] = { 0, 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_uc (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ui (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0x3);
            _Bool e[CHAR_BIT * 1U] = { 1, 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_uc (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ui (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0x4);
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_uc (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ui (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0x5);
            _Bool e[CHAR_BIT * 1U] = { 1, 0, 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_uc (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ui (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0x0f);
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_uc (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ui (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0xf0);
            _Bool e[CHAR_BIT * 1U] = { 0, 0, 0, 0, 1, 1, 1, 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_uc (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ui (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned char v = (unsigned char)(~0xff);
            _Bool e[CHAR_BIT * 1U] = { 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned char res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_uc (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_uc (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ui (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned char)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned char)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
    }

    {
        {
            unsigned int v = 0x0f00;
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            unsigned int res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_ui (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned int v = 0xff00;
            _Bool e[CHAR_BIT * 2U]
                = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned int res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_ui (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned int v = 0xff0f;
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned int res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_ui (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned int v = 0xffff;
            _Bool e[CHAR_BIT * 2U]
                = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned int res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_ui (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ui (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned int)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned int)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
    }

    {
        {
            unsigned long v = 0x0f000f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            unsigned long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned long)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned long v = 0xff000f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned long)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned long v = 0xff0f0f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned long)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned long v = 0xffff0f0f;
            _Bool e[CHAR_BIT * 4U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_ul (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ul (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = (unsigned long)mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
    }

    {
        {
            unsigned long long v = 0x0f000f0f0f000f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 };
            unsigned long long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned long long v = 0xff000f0fff000f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned long long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned long long v = 0xff0f0f0fff0f0f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned long long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
        }
        {
            unsigned long long v = 0xffff0f0fffff0f0f;
            _Bool e[CHAR_BIT * 8U]
                = { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                    1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,
                    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
            unsigned long long res;
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_toggle_ull (res, i);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check_ull (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
            res = v;
            for (size_t i = 0; i < MSTD_MACRO_ARR_LEN (e); ++i)
                {
                    res = mstd_bits_set (res, i, e[i]);
                    MSTD_TEST_ASSERT_EQ (e[i], mstd_bits_check (v, i));
                }
            MSTD_TEST_ASSERT_EQ ((unsigned long long)~res, v);
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__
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
