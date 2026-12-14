#ifndef MSTD_BITS_H_INCLUDE_GUARD
#define MSTD_BITS_H_INCLUDE_GUARD

#include <limits.h>
#include <stddef.h>

#ifndef _Nullable
#define _Nullable
#endif // _Nullable

#ifndef _Nonnull
#define _Nonnull
#endif // _Nonnull

#ifdef MSTD_MAKE_STATIC
#define MSTD_API static
#else
#define MSTD_API extern
#endif // MSTD_MAKE_STATIC

#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
_Static_assert (CHAR_BIT == 8, "This library assumes 8-bit byte");
#else
#if (CHAR_BIT != 8)
#error "This library assumes 8-bit byte"
#endif // (CHAR_BIT != 8)
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__

// Bit utils for unsigned types of different width;
// Each API is postfix-ed with the corresponding expeced value type;
// If compiling with -std>=c11, _Generic version without postfix is provided;
// Each API assumes minimum standard-guaranteed width of the value type:
// - unsigned char: 8
// - unsigned int: 16
// - unsigned long: 32
// - unsigned long long: 64

/**
 * @brief FIXME:
 */
MSTD_API _Bool mstd_bits_check_uc (unsigned char v, size_t n);
MSTD_API _Bool mstd_bits_check_ui (unsigned int v, size_t n);
MSTD_API _Bool mstd_bits_check_ul (unsigned long v, size_t n);
MSTD_API _Bool mstd_bits_check_ull (unsigned long long v, size_t n);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
#define mstd_bits_check(v, n)                                                 \
    _Generic ((v),                                                            \
        unsigned char: mstd_bits_check_uc,                                    \
        unsigned int: mstd_bits_check_ui,                                     \
        unsigned long: mstd_bits_check_ul,                                    \
        unsigned long long: mstd_bits_check_ull) (v, n)
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__

/**
 * @brief FIXME:
 */
MSTD_API unsigned char mstd_bits_set_uc (unsigned char v, size_t n, _Bool t);
MSTD_API unsigned int mstd_bits_set_ui (unsigned int v, size_t n, _Bool t);
MSTD_API unsigned long mstd_bits_set_ul (unsigned long v, size_t n, _Bool t);
MSTD_API unsigned long long mstd_bits_set_ull (unsigned long long v, size_t n,
                                               _Bool t);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
#define mstd_bits_set(v, n, t)                                                \
    _Generic ((v),                                                            \
        unsigned char: mstd_bits_set_uc,                                      \
        unsigned int: mstd_bits_set_ui,                                       \
        unsigned long: mstd_bits_set_ul,                                      \
        unsigned long long: mstd_bits_set_ull) (v, n, t)
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__

/**
 * @brief FIXME:
 */
MSTD_API unsigned char mstd_bits_toggle_uc (unsigned char v, size_t n);
MSTD_API unsigned int mstd_bits_toggle_ui (unsigned int v, size_t n);
MSTD_API unsigned long mstd_bits_toggle_ul (unsigned long v, size_t n);
MSTD_API unsigned long long mstd_bits_toggle_ull (unsigned long long v,
                                                  size_t n);
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ >= 201112L)
#define mstd_bits_toggle(v, n)                                                \
    _Generic ((v),                                                            \
        unsigned char: mstd_bits_toggle_uc,                                   \
        unsigned int: mstd_bits_toggle_ui,                                    \
        unsigned long: mstd_bits_toggle_ul,                                   \
        unsigned long long: mstd_bits_toggle_ull) (v, n)
#endif // (__STDC_VERSION__ >= 201112L)
#endif // __STDC_VERSION__

#undef MSTD_API

#endif // MSTD_BITS_H_INCLUDE_GUARD

#ifdef MSTD_BITS_IMPL

#include <assert.h>
#define MSTD_ASSERT(cond) assert (cond)

#ifdef MSTD_MAKE_STATIC
#define MSTD_API static
#else
#define MSTD_API extern
#endif // MSTD_MAKE_STATIC

#define MSTD_INTERNAL static inline

enum
{
    MSTD_UCHAR_MIN_WIDTH = 8,
    MSTD_UINT_MIN_WIDTH = 16,
    MSTD_ULONG_MIN_WIDTH = 32,
    MSTD_ULLONG_MIN_WIDTH = 64,
};

MSTD_API _Bool
mstd_bits_check_uc (unsigned char v, size_t n)
{
    MSTD_ASSERT (n < MSTD_UCHAR_MIN_WIDTH);
    return mstd_bits_check_ull (v, n);
}

MSTD_API _Bool
mstd_bits_check_ui (unsigned int v, size_t n)
{
    MSTD_ASSERT (n < MSTD_UINT_MIN_WIDTH);
    return mstd_bits_check_ull (v, n);
}

MSTD_API _Bool
mstd_bits_check_ul (unsigned long v, size_t n)
{
    MSTD_ASSERT (n < MSTD_ULONG_MIN_WIDTH);
    return mstd_bits_check_ull (v, n);
}

MSTD_API _Bool
mstd_bits_check_ull (unsigned long long v, size_t n)
{
    MSTD_ASSERT (n < MSTD_ULLONG_MIN_WIDTH);
    return (v >> n) & 1U;
}

MSTD_API unsigned char
mstd_bits_set_uc (unsigned char v, size_t n, _Bool t)
{
    MSTD_ASSERT (n < MSTD_UCHAR_MIN_WIDTH);
    return (unsigned char)mstd_bits_set_ull (v, n, t);
}

MSTD_API unsigned int
mstd_bits_set_ui (unsigned int v, size_t n, _Bool t)
{
    MSTD_ASSERT (n < MSTD_UINT_MIN_WIDTH);
    return (unsigned int)mstd_bits_set_ull (v, n, t);
}

MSTD_API unsigned long
mstd_bits_set_ul (unsigned long v, size_t n, _Bool t)
{
    MSTD_ASSERT (n < MSTD_ULONG_MIN_WIDTH);
    return (unsigned long)mstd_bits_set_ull (v, n, t);
}

MSTD_API unsigned long long
mstd_bits_set_ull (unsigned long long v, size_t n, _Bool t)
{
    MSTD_ASSERT (n < MSTD_ULLONG_MIN_WIDTH);
    unsigned long long mask = 0x1 << n;
    return (t) * (v | mask) + (!t) * (v & ~mask);
}

MSTD_API unsigned char
mstd_bits_toggle_uc (unsigned char v, size_t n)
{
    MSTD_ASSERT (n < MSTD_UCHAR_MIN_WIDTH);
    return (unsigned char)mstd_bits_toggle_ull (v, n);
}

MSTD_API unsigned int
mstd_bits_toggle_ui (unsigned int v, size_t n)
{
    MSTD_ASSERT (n < MSTD_UINT_MIN_WIDTH);
    return (unsigned int)mstd_bits_toggle_ull (v, n);
}

MSTD_API unsigned long
mstd_bits_toggle_ul (unsigned long v, size_t n)
{
    MSTD_ASSERT (n < MSTD_ULONG_MIN_WIDTH);
    return (unsigned long)mstd_bits_toggle_ull (v, n);
}

MSTD_API unsigned long long
mstd_bits_toggle_ull (unsigned long long v, size_t n)
{
    MSTD_ASSERT (n < MSTD_ULLONG_MIN_WIDTH);
    return v ^= (1U << n);
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL

#endif // MSTD_BITS_IMPL
