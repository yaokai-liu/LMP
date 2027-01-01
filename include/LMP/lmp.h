/**
 * License
 *
 * LMP - A Lite Multiple Precision Arithmetic Library
 * Copyright (C) 2026 Yaokai Liu
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * Project Name: LMP
 * Module Name: 
 * Filename: lmp.h
 * Creator: Yaokai Liu
 * Create Date: 2026-10-13
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef LMP_H
#define LMP_H
#include <extint.h>
#include <extlimits.h>
#include <extfloat.h>
#include <allocator.h>

#ifndef USING_NTT_SIZE
#define USING_NTT_SIZE  64
#endif
#ifndef MP_ALLOC_LEN
#define MP_ALLOC_LEN 8
#endif

typedef int64_t lmp_exp_t;
typedef int32_t lmp_prec_t;
typedef lmp_prec_t lmp_size_t;
#define LMP_EXP_MAX           INT_TYPE_MAX((lmp_exp_t)0)
#define LMP_EXP_MIN           INT_TYPE_MIN((lmp_exp_t)0)
#define LMP_PREC_MAX          INT_TYPE_MAX((lmp_prec_t)0)
#define LMP_PREC_MIN          INT_TYPE_MIN((lmp_prec_t)0)
#define LMP_SIZE_MAX          INT_TYPE_MAX((lmp_size_t)0)
#define LMP_SIZE_MIN          INT_TYPE_MIN((lmp_size_t)0)

#ifndef _LMP_LIMB_WIDTH_
#define _LMP_LIMB_WIDTH_        64
typedef uint64_t  lmp_limb_t;
typedef uint32_t  lmp_half_limb_t;
typedef uint128_t lmp_double_limb_t;
typedef uint256_t lmp_quarter_limb_t;
#define HEX_LIMB_WIDTH          16
#define DEC_LIMB_WIDTH          19
#define OCT_LIMB_WIDTH          21
#define BIN_LIMB_WIDTH          64
#define HEX_LIMB_VAL            (((lmp_double_limb_t)1) << (HEX_LIMB_WIDTH*4))
#define DEC_LIMB_VAL            ((lmp_double_limb_t)1'0000'0000'0000'0000'000ULL)
#define OCT_LIMB_VAL            (((lmp_double_limb_t)1) << (OCT_LIMB_WIDTH*3))
#define BIN_LIMB_VAL            (((lmp_double_limb_t)1) << BIN_LIMB_WIDTH)
#endif
#define LMP_LIMB_VAL          (((lmp_double_limb_t)1) << LMP_LIMB_BIT)
#define LMP_LIMB_SIZE         (sizeof(lmp_limb_t))
#define LMP_LIMB_BIT          (LMP_LIMB_SIZE * CHAR_BIT)
#define LMP_LIMB_MAX          (~(lmp_limb_t)0)
#define LMP_HALF_LIMB_MAX     (~(lmp_half_limb_t)0)
#define LMP_DOUBLE_LIMB_MAX   (~(lmp_double_limb_t)0)

#define HEX_LIMB_MAX          (HEX_LIMB_VAL - 1)
#define DEC_LIMB_MAX          (DEC_LIMB_VAL - 1)
#define OCT_LIMB_MAX          (OCT_LIMB_VAL - 1)
#define BIN_LIMB_MAX          (BIN_LIMB_VAL - 1)

/**
 * @brief Special values that a number may represent when its mantissa is empty.
 *
 * These values occupy the exponent field (@ref lmp_exp_t) of a number whose
 * `size` is zero. The arithmetic rules between them are described below.
 */
enum MP_NUMBER_SPECIAL_VALUE_TYPE : lmp_exp_t {
  /** Exact zero: represents the absolute mathematical 0 (no underflow residue). */
  MP_NUMBER_ZERO = 0,
  /** Infinity. */
  MP_NUMBER_INF,
  /** Infinitesimal. */
  MP_NUMBER_INS,

  /**
   * In libLMP itself, if a special value is not one of the values above or
   * their negation, it will be treated as a NAN.
   *
   * Users can write custom functions to specify more special values.
   */

  /** Not a number. */
  MP_NUMBER_NAN = LMP_EXP_MIN,
  /** Negative infinity. */
  MP_NUMBER_NEG_INF = - MP_NUMBER_INF,
  /** Negative infinitesimal (placeholder; users shall not use it). */
  MP_NUMBER_NEG_INS = - MP_NUMBER_INS,
};

/**
 * @brief A signed multiple-precision integer.
 *
 * The value is
 * `INT = sgn(size) * sum(limbs[i] * LMP_LIMB_VAL^i)`, with `i` ranging from
 * `0` to `abs(size) - 1`.
 *
 * @note Any width referred to here or in the arithmetic functions is
 * expressed in bits (in terms of `LMP_LIMB_VAL` being a power of 2), not in
 * limbs.
 */
typedef struct MP_INT {
  /**
   * @brief Allocation capacity for `limbs`.
   *
   * A negative `prec` means this is a fixed-capacity variable; `abs(prec)` is
   * how many limbs are allowed to be used.
   */
  lmp_prec_t  prec;
  /** @brief Current value length in limbs; a negative `size` means the number is negative. */
  lmp_size_t  size;
  /** @brief Mantissa limbs in little-endian order. */
  lmp_limb_t *limbs;
} MP_INT;

/**
 * @brief A signed multiple-precision floating-point value.
 *
 * If `size != 0`, the value is
 * `FLOAT = sgn(size) * sum(limbs[i] * LMP_LIMB_VAL^i) * LMP_LIMB_VAL^exp`,
 * with `i` from `0` to `abs(size) - 1`.
 *
 * If `size == 0`, the value is a special value: `FLOAT = MP_FLOAT_SPECIAL_VALUE_TYPE(exp)`.
 * In that case `limbs` is not used by the library (and is released when
 * `prec > 0`); users may repurpose this field for other means. However, if
 * such a value participates in the library's arithmetic, especially as the
 * result operand, the `limbs` field may be overwritten.
 *
 * @par Promise
 * The mantissa of the value pointed to by an `MP_FLOAT *` is exactly the data
 * of casting that pointer to `MP_INT *` when the value is not a special value;
 * for example the mantissa of `MP_FLOAT *p_float` is `(MP_INT *)p_float`.
 *
 * @note Any width referred to here or in the arithmetic functions is
 * expressed in bits (in terms of `LMP_LIMB_VAL` being a power of 2), not in
 * limbs.
 */
typedef struct MP_FLOAT {
  /**
   * @brief Allocation capacity for `limbs` (maximum limbs without realloc).
   *
   * A negative `prec` means this is a fixed-capacity variable; `abs(prec)` is
   * how many limbs are allowed to be used.
   */
  lmp_prec_t  prec;
  /** @brief Current mantissa length; a negative `size` means the number is negative. */
  lmp_size_t  size;
  /** @brief Mantissa limbs in little-endian order. */
  lmp_limb_t *limbs;
  /**
   * @brief Exponent of `LMP_LIMB_VAL`.
   *
   * If `size == 0`, this field encodes a special value instead.
   */
  lmp_exp_t   exp;
} MP_FLOAT;

/**
 * @brief Description of a positional base used by @ref MP_BASE_NUMBER.
 */
typedef struct MP_BASE {
  /** @brief The real base of the number. */
  const lmp_half_limb_t base;
  /** @brief `max{i : base^i <= LMP_LIMB_VAL}`. */
  const lmp_half_limb_t limb_width;
  /** @brief `base^limb_width`. */
  const lmp_limb_t      limb_val;
} MP_BASE;

/**
 * @brief A signed, arbitrary-base floating-point number.
 *
 * If `size != 0`, the value is
 * `NUMBER = sgn(size) * sum(limbs[i] * BASE.limb_val^i) * BASE.limb_val^exp`,
 * with `i` from `0` to `abs(size) - 1`.
 *
 * If `size == 0` and `BASE.base == 0`, the number is a polynomial:
 * `NUMBER = sgn(exp) * sum(limbs[i] * X^i)`, with `i` from `0` to
 * `abs(size) - 1` (i.e. `abs(size) = degree(NUMBER) + 1`).
 *
 * Otherwise, if `size == 0`, the number is a special value:
 * `NUMBER = MP_FLOAT_SPECIAL_VALUE_TYPE(exp)`. In that situation `limbs` is
 * not used by the library (users may repurpose it), but may be overwritten if
 * the value participates in arithmetic, especially as the result operand.
 *
 * If `exp == 0` and `size != 0`, the number is an integer:
 * `NUMBER = sgn(size) * sum(limbs[i] * BASE.limb_val^i)`, with `i` from `0`
 * to `abs(size) - 1`.
 *
 * @par Promise
 * -# `limbs[i] < BASE.limb_val` (no unsigned overflow) `< LMP_LIMB_VAL`.
 * -# If and only if `BASE.base == 2`, the value of a `MP_BASE_NUMBER *` is
 *    exactly the data of casting it to `MP_FLOAT *`; e.g. for
 *    `MP_BASE_NUMBER *p_number` with `p_number->BASE.base == 2`,
 *    `MP_BASE_NUMBER_to_MP_FLOAT(p_number)` is exactly `(MP_FLOAT *)p_number`.
 *    For bases with `BASE.base != 2` but where `BASE.limb_width` divides
 *    `LMP_LIMB_BIT`, `BASE.limb_val` is `0` (an expected unsigned overflow),
 *    and the mantissa is exactly `(MP_INT *)p_number`. One can prove that
 *    converting an integer between such bases leaves the limbs unchanged.
 *    Users may exploit these behaviors to decide on optimizations.
 *
 * @par Special behaviors
 * -# If `BASE.base == 0`, the number is a polynomial whose coefficients are all
 *    strictly less than `LMP_LIMB_VAL`.
 * -# If `BASE.base == 1`, the number is either 0 or ±INF.
 *
 * @note
 * -# Any width referred to here or in the functions is expressed in terms of
 *    `BASE.base` rather than `BASE.limb_val`.
 * -# Users must keep `BASE.limb_val` and `BASE.limb_width` in sync. In
 *    particular, the library always assumes `BASE.limb_val == 0` is equivalent
 *    to `BASE.limb_width` dividing `LMP_LIMB_BIT`.
 */
typedef struct MP_BASE_NUMBER {
  /**
   * @brief Allocation capacity for `limbs` (maximum limbs without realloc).
   *
   * A negative `prec` means this is a fixed-capacity variable; `abs(prec)` is
   * how many limbs are allowed to be used.
   */
  lmp_prec_t  prec;
  /** @brief Current mantissa length; a negative `size` means the number is negative. */
  lmp_size_t  size;
  /** @brief Mantissa limbs in little-endian order. */
  lmp_limb_t *limbs;
  /**
   * @brief Exponent of `BASE.limb_val`.
   *
   * If `size == 0`, this field encodes a special value instead.
   */
  lmp_exp_t   exp;
  /** @brief The base description of the number. */
  MP_BASE     BASE;
} MP_BASE_INT, MP_BASE_FLOAT, MP_BASE_NUMBER;

static_assert(CHAR_BIT == 8);
/** Requirement for LMP number structs. */
static_assert(offsetof(MP_FLOAT,  prec) == offsetof(MP_INT,  prec));
static_assert(offsetof(MP_FLOAT,  size) == offsetof(MP_INT,  size));
static_assert(offsetof(MP_FLOAT, limbs) == offsetof(MP_INT, limbs));
static_assert(offsetof(MP_BASE_INT,  prec) == offsetof(MP_INT,  prec));
static_assert(offsetof(MP_BASE_INT,  size) == offsetof(MP_INT,  size));
static_assert(offsetof(MP_BASE_INT, limbs) == offsetof(MP_INT, limbs));
static_assert(offsetof(MP_BASE_FLOAT,  prec) == offsetof(MP_FLOAT,  prec));
static_assert(offsetof(MP_BASE_FLOAT,  size) == offsetof(MP_FLOAT,  size));
static_assert(offsetof(MP_BASE_FLOAT, limbs) == offsetof(MP_FLOAT, limbs));
static_assert(offsetof(MP_BASE_FLOAT,   exp) == offsetof(MP_FLOAT,   exp));
static_assert(offsetof(MP_BASE_NUMBER,  prec) == offsetof(MP_BASE_FLOAT,  prec));
static_assert(offsetof(MP_BASE_NUMBER,  size) == offsetof(MP_BASE_FLOAT,  size));
static_assert(offsetof(MP_BASE_NUMBER, limbs) == offsetof(MP_BASE_FLOAT, limbs));
static_assert(offsetof(MP_BASE_NUMBER,   exp) == offsetof(MP_BASE_FLOAT,   exp));
static_assert(offsetof(MP_BASE_NUMBER,  BASE.base) == offsetof(MP_BASE_FLOAT,  BASE.base));
static_assert(offsetof(MP_BASE_NUMBER,  BASE.limb_width) == offsetof(MP_BASE_FLOAT,  BASE.limb_width));
static_assert(offsetof(MP_BASE_NUMBER,  BASE.limb_val) == offsetof(MP_BASE_FLOAT,  BASE.limb_val));
static_assert(offsetof(MP_BASE_NUMBER,  BASE.base) == offsetof(MP_BASE_INT,  BASE.base));
static_assert(offsetof(MP_BASE_NUMBER,  BASE.limb_width) == offsetof(MP_BASE_INT,  BASE.limb_width));
static_assert(offsetof(MP_BASE_NUMBER,  BASE.limb_val) == offsetof(MP_BASE_INT,  BASE.limb_val));
/** Requirement for LMP special value. */
static_assert(MP_NUMBER_ZERO == (lmp_exp_t)0);
static_assert(MP_NUMBER_NEG_INF == -MP_NUMBER_INF);
static_assert(MP_NUMBER_NEG_INS == -MP_NUMBER_INS);
static_assert(MP_NUMBER_NAN == INT_TYPE_MIN((lmp_exp_t)0));

/** @brief Initialize `val` to zero, allocating storage for `initial_alloc` limbs. */
_SHARED_API void MP_INT_init(MP_INT *val,  int32_t initial_alloc, const Allocator *allocator);
/** @brief Reallocate `val` so it can hold at least `required` limbs. */
_SHARED_API void MP_INT_realloc(MP_INT *val,  int32_t required, const Allocator *allocator);
/** @brief Copy `src` into `dest`, reallocating `dest` as needed. */
_SHARED_API void MP_INT_copy(MP_INT *dest, const MP_INT *src, const Allocator *allocator);

/** @brief Set `mp_val` to the given signed integer `val`. */
_SHARED_API void MP_INT_from_c_int(MP_INT *mp_val, int256_t val, const Allocator *allocator);
/** @brief Set `mp_val` to the given unsigned integer `val`. */
_SHARED_API void MP_INT_from_c_uint(MP_INT *mp_val, uint256_t val, const Allocator *allocator);
/** @brief Release the storage owned by `val` and reset it to zero. */
_SHARED_API void MP_INT_clear(MP_INT *val, const Allocator *allocator);
/** @brief Remove leading zero limbs from `val`. */
_SHARED_API void MP_INT_clamp(MP_INT *val);
/** @brief Return the number of bits needed to represent `val`. */
_SHARED_API size_t MP_INT_bitsof(const MP_INT *val);
/** @brief Compare two integers. */
_SHARED_API int32_t MP_INT_cmp(const MP_INT *val1, const MP_INT *val2);
/** @brief Return the `index`-th limb; a negative `index` counts from the most significant limb. */
_SHARED_API lmp_limb_t MP_INT_get_limb(const MP_INT *restrict num, int32_t index);
/** @brief Return two consecutive limbs starting at `index` as a wide value. */
_SHARED_API lmp_double_limb_t MP_INT_get_double_limbs(const MP_INT *restrict num, int32_t index);
/** @brief Return the `index`-th flat limb without sign handling. */
_SHARED_API lmp_limb_t MP_INT_get_flat_limb(const MP_INT *restrict num, int32_t index);
/** @brief Return two consecutive flat limbs starting at `index`. */
_SHARED_API lmp_double_limb_t MP_INT_get_double_flat_limbs(const MP_INT *restrict num, int32_t index);
/**
 * @brief Load a limb shifted left by `width` bits starting at `index`.
 * @note Always assume `0 <= width < LMP_LIMB_BIT`.
 */
_SHARED_API lmp_limb_t MP_INT_left_shift_load(const MP_INT *restrict num, int32_t index, int32_t width);
/**
 * @brief Load two limbs shifted left by `width` bits starting at `index`.
 * @note Always assume `0 <= width < LMP_LIMB_BIT`.
 */
_SHARED_API lmp_double_limb_t MP_INT_left_shift_load_double(const MP_INT *restrict num, int32_t index, int32_t width);

/** @brief Initialize `val` to zero, allocating storage for `initial_alloc` limbs. */
_SHARED_API void MP_FLOAT_init(MP_FLOAT *val, int32_t initial_alloc, const Allocator *allocator);
/** @brief Set `mp_val` to the given IEEE-754 128-bit float. */
_SHARED_API void MP_FLOAT_from_ieee754_float(MP_FLOAT *mp_val, float128_t val, const Allocator *allocator);
/** @brief Copy `src` into `dest`, reallocating `dest` as needed. */
_SHARED_API void MP_FLOAT_copy(MP_FLOAT *dest, const MP_FLOAT *src, const Allocator *allocator);
/** @brief Release the storage owned by `val` and reset it to zero. */
_SHARED_API void MP_FLOAT_clear(MP_FLOAT *val, const Allocator *allocator);
/**
 * @brief Truncate the mantissa to at most `prec` limbs.
 * @note It does not change the `exp` field; it may lose precision.
 */
_SHARED_API void MP_FLOAT_truncate(MP_FLOAT *val, lmp_prec_t prec);
/**
 * @brief Remove trailing zero limbs from the mantissa.
 * @note It does not change the value; it adjusts the `exp` and `size` fields.
 */
_SHARED_API void MP_FLOAT_tidy(MP_FLOAT *val);
/** @brief Compare two floats. */
_SHARED_API int32_t MP_FLOAT_cmp(const MP_FLOAT *val1, const MP_FLOAT *val2);
#define MP_FLOAT_mantissa(p_float)                                ((MP_INT *)(p_float))
#define MP_FLOAT_clamp(val)                                       MP_INT_clamp((MP_INT *)(val))
#define MP_FLOAT_realloc(val, required, allocator)                MP_INT_realloc((MP_INT *)(val), (required), (allocator))
#define MP_FLOAT_get_limb(num, index)                             MP_INT_get_limb((const MP_INT *)(num), (index))
#define MP_FLOAT_get_double_limbs(num, index)                     MP_INT_get_double_limbs((MP_INT *)(num), (index))
#define MP_FLOAT_get_flat_limb(num, index)                        MP_INT_get_flat_limb((const MP_INT *)(num), (index))
#define MP_FLOAT_get_double_flat_limbs(num, index)                MP_INT_get_double_flat_limbs((MP_INT *)(num), (index))
#define MP_FLOAT_left_shift_load(num, index, bit_count)           MP_INT_left_shift_load((MP_INT *)(num), (index), (bit_count))
#define MP_FLOAT_left_shift_load_double(num, index, bit_count)    MP_INT_left_shift_load_double((MP_INT *)(num), (index), (bit_count))

/** @brief Initialize `val` to zero with the given `base`, allocating `initial_alloc` limbs. */
_SHARED_API void MP_BASE_NUMBER_init(MP_BASE_NUMBER *val, int32_t initial_alloc, lmp_half_limb_t base, const Allocator *allocator);
/** @brief Copy `src` into `dest`, reallocating `dest` as needed. */
_SHARED_API void MP_BASE_NUMBER_copy(MP_BASE_NUMBER *dest, const MP_BASE_NUMBER *src, const Allocator *allocator);
/** @brief Release the storage owned by `val` and reset it to zero. */
_SHARED_API void MP_BASE_NUMBER_clear(MP_BASE_NUMBER *val, const Allocator *allocator);
#define MP_BASE_NUMBER_realloc(val, required, allocator)          MP_INT_realloc((MP_INT *)(val), (required), (allocator))
#define MP_BASE_INT_get_limb(num, index)                          MP_INT_get_limb((const MP_INT *)(num), (index))
/** @brief Return two consecutive limbs starting at `index` as a wide value. */
_SHARED_API lmp_double_limb_t MP_BASE_INT_get_double_limbs(const MP_BASE_NUMBER *restrict num, int32_t index);
/** @brief Return two consecutive flat limbs starting at `index`. */
_SHARED_API lmp_double_limb_t MP_BASE_INT_get_double_flat_limbs(const MP_BASE_NUMBER *restrict num, int32_t index);
#define MP_BASE_INT_clamp(val)                                    MP_INT_clamp((MP_INT *)(val))
#define MP_BASE_INT_cmp(val1, val2)                               MP_INT_cmp((MP_INT *)(val1), (MP_INT *)(val2))

/**
 * @brief Load a limb shifted left by `width` bits starting at `index`.
 * @note Always assume `0 <= width <= BASE.limb_width`; otherwise the behavior is unexpected.
 */
_SHARED_API lmp_limb_t MP_BASE_NUMBER_left_shift_load(const MP_BASE_NUMBER *mp_val, int32_t index, int32_t width);
/**
 * @brief Load two limbs shifted left by `width` bits starting at `index`.
 * @note Always assume `0 <= width <= BASE.limb_width`; otherwise the behavior is unexpected.
 */
_SHARED_API lmp_double_limb_t MP_BASE_NUMBER_left_shift_load_double(const MP_BASE_NUMBER *mp_val, int32_t index, int32_t width);

/** @brief Convert a base integer to a native integer. */
_SHARED_API void MP_BASE_INT_to_int(MP_INT *dest, const MP_BASE_INT *src, const Allocator *allocator);
/** @brief Convert a base float to a native float. */
_SHARED_API void MP_BASE_FLOAT_to_float(MP_FLOAT *dest, const MP_BASE_FLOAT *src, const Allocator *allocator);
/** @brief Convert a native integer to a base integer in the given `base`. */
_SHARED_API void MP_INT_to_base_int(MP_BASE_INT *dest, const MP_INT *mp_val, uint32_t base, const Allocator *allocator);
/** @brief Convert a native float to a base float in the given `base`. */
_SHARED_API void MP_FLOAT_to_base_float(MP_BASE_FLOAT *dest, const MP_FLOAT *mp_val, uint32_t base, const Allocator *allocator);
/**
 * @brief Change the base of `mp_val` in place.
 * @note If `mp_val->BASE.base < 2` (i.e. a polynomial or a base-INF value),
 *       this function does nothing.
 */
_SHARED_API void MP_BASE_NUMBER_change_base(MP_BASE_NUMBER *mp_val, lmp_half_limb_t base, const Allocator *allocator);

#define MP_BASE_FLOAT_mantissa(p_float)                           ((MP_BASE_INT *)(p_float))
#define MP_BASE_FLOAT_get_limb(num, index)                        MP_FLOAT_get_limb((num), (index))
#define MP_BASE_FLOAT_get_double_limbs(num, index)                MP_BASE_INT_get_double_limbs((num), (index))
#define MP_BASE_FLOAT_get_flat_limb(num, index)                   MP_FLOAT_get_flat_limb((num), (index))
#define MP_BASE_FLOAT_get_double_flat_limbs(num, index)           MP_BASE_INT_get_double_flat_limbs((num), (index))
#define MP_BASE_FLOAT_truncate(val)                               MP_FLOAT_truncate((MP_FLOAT *)(val))
#define MP_BASE_FLOAT_clamp(val)                                  MP_FLOAT_clamp((MP_FLOAT *)(val))
#define MP_BASE_FLOAT_tidy(val)                                   MP_FLOAT_tidy((MP_FLOAT *)(val))
#define MP_BASE_FLOAT_cmp(val1, val2)                             MP_FLOAT_cmp((MP_FLOAT *)(val1), (MP_FLOAT *)(val2))

#endif //LMP_H
