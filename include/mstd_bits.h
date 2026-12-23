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

// NOTE: MUST be fixed-width integers, since for -std<c23 it is not guaranteed
// that the integers have two-compliment implementation

// Bit utils for unsigned types of different width;
// Each API is postfix-ed with the corresponding expected value type;

/**
 * @brief Check if `n`-th bit in the `v` was set;
 * @returns Non-zero if bit is set; Zero otherwise;
 */
MSTD_API _Bool mstd_bits_check_u8 (uint8_t v, size_t n);
MSTD_API _Bool mstd_bits_check_u16 (uint16_t v, size_t n);
MSTD_API _Bool mstd_bits_check_u32 (uint32_t v, size_t n);
MSTD_API _Bool mstd_bits_check_u64 (uint64_t v, size_t n);

/**
 * @brief Clear the `n`-th bit if the value `v`;
 * @returns Value of `v` with `n`-th bit set to `0`;
 */
MSTD_API uint8_t mstd_bits_clear_u8 (uint8_t v, size_t n);
MSTD_API uint16_t mstd_bits_clear_u16 (uint16_t v, size_t n);
MSTD_API uint32_t mstd_bits_clear_u32 (uint32_t v, size_t n);
MSTD_API uint64_t mstd_bits_clear_u64 (uint64_t v, size_t n);

/**
 * @brief Set the `n`-th bit if the value `v`;
 * @returns Value of `v` with `n`-th bit set to `1`;
 */
MSTD_API uint8_t mstd_bits_set_u8 (uint8_t v, size_t n);
MSTD_API uint16_t mstd_bits_set_u16 (uint16_t v, size_t n);
MSTD_API uint32_t mstd_bits_set_u32 (uint32_t v, size_t n);
MSTD_API uint64_t mstd_bits_set_u64 (uint64_t v, size_t n);

/**
 * @brief Assign value `t` to the `n`-th bit if the value `v`;
 * @returns Value of `v` with `n`-th bit set to the value of `t`;
 */
MSTD_API uint8_t mstd_bits_assign_u8 (uint8_t v, size_t n, _Bool t);
MSTD_API uint16_t mstd_bits_assign_u16 (uint16_t v, size_t n, _Bool t);
MSTD_API uint32_t mstd_bits_assign_u32 (uint32_t v, size_t n, _Bool t);
MSTD_API uint64_t mstd_bits_assign_u64 (uint64_t v, size_t n, _Bool t);

/**
 * @brief Change `n`-th bit of the `v` to it's compliment;
 * @returns Value of `v` with `n`-th bit set to it's compliment;
 */
MSTD_API uint8_t mstd_bits_toggle_u8 (uint8_t v, size_t n);
MSTD_API uint16_t mstd_bits_toggle_u16 (uint16_t v, size_t n);
MSTD_API uint32_t mstd_bits_toggle_u32 (uint32_t v, size_t n);
MSTD_API uint64_t mstd_bits_toggle_u64 (uint64_t v, size_t n);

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

#define MSTD_BITS_CHECK(T, v, n) (((v) >> (n)) & (T)(0x1U))

MSTD_API _Bool
mstd_bits_check_u8 (uint8_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint8_t) * CHAR_BIT);
    return MSTD_BITS_CHECK (uint8_t, v, n);
}

MSTD_API _Bool
mstd_bits_check_u16 (uint16_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint16_t) * CHAR_BIT);
    return MSTD_BITS_CHECK (uint16_t, v, n);
}

MSTD_API _Bool
mstd_bits_check_u32 (uint32_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint32_t) * CHAR_BIT);
    return MSTD_BITS_CHECK (uint32_t, v, n);
}

MSTD_API _Bool
mstd_bits_check_u64 (uint64_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint64_t) * CHAR_BIT);
    return MSTD_BITS_CHECK (uint64_t, v, n);
}

#undef MSTD_BITS_CHECK

#define MSTD_BITS_CLEAR(T, v, n) ((v) & (T)(~((T)(0x1U) << n)))

MSTD_API uint8_t
mstd_bits_clear_u8 (uint8_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint8_t) * CHAR_BIT);
    return MSTD_BITS_CLEAR (uint8_t, v, n);
}

MSTD_API uint16_t
mstd_bits_clear_u16 (uint16_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint16_t) * CHAR_BIT);
    return MSTD_BITS_CLEAR (uint16_t, v, n);
}

MSTD_API uint32_t
mstd_bits_clear_u32 (uint32_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint32_t) * CHAR_BIT);
    return MSTD_BITS_CLEAR (uint32_t, v, n);
}

MSTD_API uint64_t
mstd_bits_clear_u64 (uint64_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint64_t) * CHAR_BIT);
    return MSTD_BITS_CLEAR (uint64_t, v, n);
}

#undef MSTD_BITS_CLEAR

#define MSTD_BITS_SET(T, v, n) ((v) | (T)((T)(0x1U) << n))

MSTD_API uint8_t
mstd_bits_set_u8 (uint8_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint8_t) * CHAR_BIT);
    return MSTD_BITS_SET (uint8_t, v, n);
}

MSTD_API uint16_t
mstd_bits_set_u16 (uint16_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint16_t) * CHAR_BIT);
    return MSTD_BITS_SET (uint16_t, v, n);
}

MSTD_API uint32_t
mstd_bits_set_u32 (uint32_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint32_t) * CHAR_BIT);
    return MSTD_BITS_SET (uint32_t, v, n);
}

MSTD_API uint64_t
mstd_bits_set_u64 (uint64_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint64_t) * CHAR_BIT);
    return MSTD_BITS_SET (uint64_t, v, n);
}

#undef MSTD_BITS_SET

#define MSTD_BITS_ASSIGN(T, v, n, t)                                          \
    ((v) ^ (((v) ^ -((T)(t))) & ((T)(0x1U) << (n))));

MSTD_API uint8_t
mstd_bits_assign_u8 (uint8_t v, size_t n, _Bool t)
{
    MSTD_ASSERT (n < sizeof (uint8_t) * CHAR_BIT);
    return MSTD_BITS_ASSIGN (uint8_t, v, n, t);
}

MSTD_API uint16_t
mstd_bits_assign_u16 (uint16_t v, size_t n, _Bool t)
{
    MSTD_ASSERT (n < sizeof (uint16_t) * CHAR_BIT);
    return MSTD_BITS_ASSIGN (uint16_t, v, n, t);
}

MSTD_API uint32_t
mstd_bits_assign_u32 (uint32_t v, size_t n, _Bool t)
{
    MSTD_ASSERT (n < sizeof (uint32_t) * CHAR_BIT);
    return MSTD_BITS_ASSIGN (uint32_t, v, n, t);
}

MSTD_API uint64_t
mstd_bits_assign_u64 (uint64_t v, size_t n, _Bool t)
{
    MSTD_ASSERT (n < sizeof (uint64_t) * CHAR_BIT);
    return MSTD_BITS_ASSIGN (uint64_t, v, n, t);
}

#undef MSTD_BITS_ASSIGN

#define MSTD_BITS_TOGGLE(T, v, n) ((v) ^ ((T)(0x1U) << (n)))

MSTD_API uint8_t
mstd_bits_toggle_u8 (uint8_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint8_t) * CHAR_BIT);
    return MSTD_BITS_TOGGLE (uint8_t, v, n);
}

MSTD_API uint16_t
mstd_bits_toggle_u16 (uint16_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint16_t) * CHAR_BIT);
    return MSTD_BITS_TOGGLE (uint16_t, v, n);
}

MSTD_API uint32_t
mstd_bits_toggle_u32 (uint32_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint32_t) * CHAR_BIT);
    return MSTD_BITS_TOGGLE (uint32_t, v, n);
}

MSTD_API uint64_t
mstd_bits_toggle_u64 (uint64_t v, size_t n)
{
    MSTD_ASSERT (n < sizeof (uint64_t) * CHAR_BIT);
    return MSTD_BITS_TOGGLE (uint64_t, v, n);
}

#undef MSTD_BITS_TOGGLE

#undef MSTD_API
#undef MSTD_ASSERT
#undef MSTD_INTERNAL

#endif // MSTD_BITS_IMPL
