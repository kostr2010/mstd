#ifndef MSTD_BITS_H_INCLUDE_GUARD
#define MSTD_BITS_H_INCLUDE_GUARD

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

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

#if (CHAR_BIT != 8)
#error "This library assumes 8-bit byte"
#endif // (CHAR_BIT != 8)

// Bit utils for unsigned types of different width;
// Each API is postfix-ed with the corresponding expected value type;
// Each API assumes minimum standard-guaranteed width of the value type:
// - uint_fast8_t: 8
// - uint_fast16_t: 16
// - uint_fast32_t: 32
// - uint_fast64_t: 64

/**
 * @brief Check if `n`-th bit in the `v` was set;
 * @returns Non-zero if bit is set; Zero otherwise;
 */
MSTD_API _Bool mstd_bits_check_u8 (uint_fast8_t v, size_t n);
MSTD_API _Bool mstd_bits_check_u16 (uint_fast16_t v, size_t n);
MSTD_API _Bool mstd_bits_check_u32 (uint_fast32_t v, size_t n);
MSTD_API _Bool mstd_bits_check_u64 (uint_fast64_t v, size_t n);

/**
 * @brief Set `n`-th bit if the `v` to `t`;
 * @returns Value of `v` with `n`-th bit set to `t`;
 */
MSTD_API uint_fast8_t mstd_bits_set_u8 (uint_fast8_t v, size_t n, _Bool t);
MSTD_API uint_fast16_t mstd_bits_set_u16 (uint_fast16_t v, size_t n, _Bool t);
MSTD_API uint_fast32_t mstd_bits_set_u32 (uint_fast32_t v, size_t n, _Bool t);
MSTD_API uint_fast64_t mstd_bits_set_u64 (uint_fast64_t v, size_t n, _Bool t);

/**
 * @brief Change `n`-th bit of the `v` to it's compliment;
 * @returns Value of `v` with `n`-th bit set to it's compliment;
 */
MSTD_API uint_fast8_t mstd_bits_toggle_u8 (uint_fast8_t v, size_t n);
MSTD_API uint_fast16_t mstd_bits_toggle_u16 (uint_fast16_t v, size_t n);
MSTD_API uint_fast32_t mstd_bits_toggle_u32 (uint_fast32_t v, size_t n);
MSTD_API uint_fast64_t mstd_bits_toggle_u64 (uint_fast64_t v, size_t n);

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
    MSTD_U8_MIN_WIDTH = 8U,
    MSTD_U16_MIN_WIDTH = 16U,
    MSTD_U32_MIN_WIDTH = 32U,
    MSTD_U64_MIN_WIDTH = 64U,
};

MSTD_API _Bool
mstd_bits_check_u8 (uint_fast8_t v, size_t n)
{
    MSTD_ASSERT (n < MSTD_U8_MIN_WIDTH);
    return mstd_bits_check_u64 (v, n);
}

MSTD_API _Bool
mstd_bits_check_u16 (uint_fast16_t v, size_t n)
{
    MSTD_ASSERT (n < MSTD_U16_MIN_WIDTH);
    return mstd_bits_check_u64 (v, n);
}

MSTD_API _Bool
mstd_bits_check_u32 (uint_fast32_t v, size_t n)
{
    MSTD_ASSERT (n < MSTD_U32_MIN_WIDTH);
    return mstd_bits_check_u64 (v, n);
}

MSTD_API _Bool
mstd_bits_check_u64 (uint_fast64_t v, size_t n)
{
    MSTD_ASSERT (n < MSTD_U64_MIN_WIDTH);
    return (v >> n) & 0x1ULL;
}

MSTD_API uint_fast8_t
mstd_bits_set_u8 (uint_fast8_t v, size_t n, _Bool t)
{
    MSTD_ASSERT (n < MSTD_U8_MIN_WIDTH);
    return (uint_fast8_t)mstd_bits_set_u64 (v, n, t);
}

MSTD_API uint_fast16_t
mstd_bits_set_u16 (uint_fast16_t v, size_t n, _Bool t)
{
    MSTD_ASSERT (n < MSTD_U16_MIN_WIDTH);
    return (uint_fast16_t)mstd_bits_set_u64 (v, n, t);
}

MSTD_API uint_fast32_t
mstd_bits_set_u32 (uint_fast32_t v, size_t n, _Bool t)
{
    MSTD_ASSERT (n < MSTD_U32_MIN_WIDTH);
    return (uint_fast32_t)mstd_bits_set_u64 (v, n, t);
}

MSTD_API uint_fast64_t
mstd_bits_set_u64 (uint_fast64_t v, size_t n, _Bool t)
{
    MSTD_ASSERT (n < MSTD_U64_MIN_WIDTH);
    uint_fast64_t mask = 0x1ULL << n;
    return (t) * (v | mask) + (!t) * (v & ~mask);
}

MSTD_API uint_fast8_t
mstd_bits_toggle_u8 (uint_fast8_t v, size_t n)
{
    MSTD_ASSERT (n < MSTD_U8_MIN_WIDTH);
    return (uint_fast8_t)mstd_bits_toggle_u64 (v, n);
}

MSTD_API uint_fast16_t
mstd_bits_toggle_u16 (uint_fast16_t v, size_t n)
{
    MSTD_ASSERT (n < MSTD_U16_MIN_WIDTH);
    return (uint_fast16_t)mstd_bits_toggle_u64 (v, n);
}

MSTD_API uint_fast32_t
mstd_bits_toggle_u32 (uint_fast32_t v, size_t n)
{
    MSTD_ASSERT (n < MSTD_U32_MIN_WIDTH);
    return (uint_fast32_t)mstd_bits_toggle_u64 (v, n);
}

MSTD_API uint_fast64_t
mstd_bits_toggle_u64 (uint_fast64_t v, size_t n)
{
    MSTD_ASSERT (n < MSTD_U64_MIN_WIDTH);
    return v ^= (1ULL << n);
}

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL

#endif // MSTD_BITS_IMPL
