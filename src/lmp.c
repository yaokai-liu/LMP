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
 * Filename: lmp.c
 * Creator: Yaokai Liu
 * Create Date: 2026-10-13
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#include <LMP/lmp.h>
#include <extbit.h>
#include <stdlib.h>
#include <LMP/arith.h>
#include <extlimits.h>

#include "arith/limb.h"
#include "arith/mp-float.h"
#include "arith/mp-int.h"

#define max(a, b)   ((a) >  (b) ? (a) :  (b))
#define min(a, b)   ((a) <  (b) ? (a) :  (b))
#define abs(a)      ((a) >  (0) ? (a) : -(a))
#define sgn(a)      ((a) == (0) ? 0 : ((a) > 0) ? 1  :  -1)
/* ceil to a multiple of MP_ALLOC_LEN */
#define aligned(count)  ((((lmp_prec_t)(count) - 1) / MP_ALLOC_LEN + 1) * MP_ALLOC_LEN)

#ifdef __GNUC__
#define ALWAYS_INLINE __attribute((always_inline))
#elifdef _MSC_VER
#define ALWAYS_INLINE __forceinline
#endif

inline void MP_INT_init(MP_INT *val, const int32_t initial_alloc, const Allocator *allocator) {
  if (val->prec == 0) {
    const lmp_prec_t prec = aligned(abs(initial_alloc));
    val->limbs = allocator->calloc(prec, LMP_LIMB_SIZE);
    val->prec = initial_alloc >= 0 ? prec : -prec;
    val->size = 0;
  }
}

inline void MP_INT_copy(MP_INT *dest, const MP_INT *src, const Allocator *allocator) {
  MP_INT_realloc(dest, src->size, allocator);
  allocator->memcpy(dest->limbs, src->limbs, abs(src->size) * LMP_LIMB_SIZE);
  dest->size = src->size;
}

inline void MP_INT_clear(MP_INT *val, const Allocator *allocator) {
  if (val->prec > 0 && val->limbs) {
    allocator->free(val->limbs);
    val->limbs = nullptr;
    val->prec = 0;
  }
  val->size = 0;
}

inline void MP_INT_realloc(MP_INT *val, const int32_t required, const Allocator *allocator) {
  if (val->prec < 0) { return ; }
  if (val->prec < abs(required)) {
    const lmp_prec_t prec = aligned(abs(required));
    lmp_limb_t *ptr = allocator->realloc(val->limbs, prec * LMP_LIMB_SIZE);
    if (!ptr) return;
    allocator->memset(&ptr[val->prec], 0, (prec - val->prec) * LMP_LIMB_SIZE);
    val->limbs = ptr;
    val->prec = required > 0 ? prec : -prec;
  }
}

inline void MP_INT_clamp(MP_INT *val) {
  lmp_size_t size = abs(val->size);
  while (size > 0 && val->limbs[size - 1] == 0) { size--; }
  val->size = val->size >= 0 ? size : -size;
}

inline size_t MP_INT_bitsof(const MP_INT *val) {
  lmp_size_t size = abs(val->size);
  return (size - 1) * LMP_LIMB_BIT + extstd_bit_width(val->limbs[size - 1]);
}

_SHARED_API int32_t MP_INT_cmp(const MP_INT *val1, const MP_INT *val2) {
  if (sgn(val1->size) > sgn(val2->size)) { return  1; }
  if (sgn(val1->size) < sgn(val2->size)) { return -1; }
  return MP_INT_abs_cmp(val1, val2);
}

inline int32_t MP_INT_abs_cmp(const MP_INT *op1, const MP_INT *op2) {
  const lmp_size_t size = max(abs(op1->size), abs(op2->size));
  for (int32_t i = size - 1; i >= 0; i --) {
    if (MP_INT_get_limb(op1, i) > MP_INT_get_limb(op2, i)) { return  1; }
    if (MP_INT_get_limb(op1, i) < MP_INT_get_limb(op2, i)) { return -1; }
  }
  return 0;
}

inline lmp_limb_t MP_INT_left_shift_load(const MP_INT *restrict num, const int32_t index, const int32_t width) {
  const lmp_size_t size = abs(num->size);
  if (index < 0) {
    lmp_limb_t val1 =  1 <= size + index && index <=  0 ? num->limbs[size + index - 1] << width : 0;
    lmp_limb_t val2 =  0 <= size + index && index <= -1 && width ? num->limbs[size + index] >> (LMP_LIMB_BIT - width) : 0;
    const lmp_limb_t res = val1 | val2;
    return res;
  }
  lmp_limb_t val1 = ( 1 <= index && index <= size) ? ((num->limbs[index - 1]) << width) : 0;
  lmp_limb_t val2 = ( 0 <= index && index <= size - 1 && width) ? ((num->limbs[index]) >> (LMP_LIMB_BIT - width)) : 0;
  const lmp_limb_t res = val1 | val2;
  return res;
}

inline lmp_double_limb_t MP_INT_left_shift_load_double(const MP_INT *restrict num, const int32_t index, const int32_t width) {
  const lmp_size_t size = abs(num->size);
  if (index < 0) {
    lmp_double_limb_t val1 = ( 1 <= size + index && index <=  0)
                           ? (((lmp_double_limb_t)num->limbs[size + index - 1]) << width) : 0;
    lmp_double_limb_t val2 = ( 0 <= size + index && index <= -1)
                           ? (((lmp_double_limb_t)num->limbs[size + index    ]) << width) : 0;
    lmp_double_limb_t val3 = (-1 <= size + index && index <= -2)
                           ? (((lmp_double_limb_t)num->limbs[size + index + 1]) << width) : 0;
    val1 >>= LMP_LIMB_BIT;
    val3 <<= LMP_LIMB_BIT;
    const lmp_double_limb_t res = val1 | val2 | val3;
    return res;
  }
  lmp_double_limb_t val1 = ( 1 <= index && index <= size    ) ? (lmp_double_limb_t)num->limbs[index - 1] << width : 0;
  lmp_double_limb_t val2 = ( 0 <= index && index <= size - 1) ? (lmp_double_limb_t)num->limbs[index    ] << width : 0;
  lmp_double_limb_t val3 = (-1 <= index && index <= size - 2) ? (lmp_double_limb_t)num->limbs[index + 1] << width : 0;
  val1 >>= LMP_LIMB_BIT;
  val3 <<= LMP_LIMB_BIT;
  const lmp_double_limb_t res = val1 | val2 | val3;
  return res;
}

inline lmp_limb_t MP_INT_get_limb(const MP_INT *restrict num, const int32_t index) {
  const lmp_size_t size = abs(num->size);
  if (index < 0) { return -size <= index ? num->limbs[size + index] : 0; }
  return  index < size ? num->limbs[index] : 0;
}

inline lmp_limb_t MP_INT_get_flat_limb(const MP_INT *restrict num, const int32_t index) {
  const lmp_size_t size = abs(num->size);
  return 0 <= index && index < size ? num->limbs[index] : 0;
}

inline lmp_double_limb_t MP_INT_get_double_limbs(const MP_INT *restrict num, const int32_t index) {
  const lmp_size_t size = abs(num->size);
  if (index < 0) {
    const lmp_double_limb_t val1 = size + index >= 0 ? (lmp_double_limb_t)num->limbs[size + index] : 0;
    const lmp_double_limb_t val2 = -size - 2 <= index && index <= -2 ? (lmp_double_limb_t)num->limbs[size + index + 1] : 0;
    return (val2 << LMP_LIMB_BIT) | val1;
  }
  const lmp_double_limb_t val1 = index < size ? (lmp_double_limb_t)num->limbs[index] : 0;
  const lmp_double_limb_t val2 = index + 1 < size ? (lmp_double_limb_t)num->limbs[index + 1] : 0;
  return (val2 << LMP_LIMB_BIT) | val1;
}

inline lmp_double_limb_t MP_INT_get_double_flat_limbs(const MP_INT *restrict num, const int32_t index) {
  const lmp_size_t size = abs(num->size);
  const lmp_double_limb_t val1 = 0 <= index     && index     < size ? (lmp_double_limb_t)num->limbs[index    ] : 0;
  const lmp_double_limb_t val2 = 0 <= index + 1 && index + 1 < size ? (lmp_double_limb_t)num->limbs[index + 1] : 0;
  return (val2 << LMP_LIMB_BIT) | val1;
}

bool MP_INT_carry_check(const MP_INT *val) {
  const lmp_size_t size = abs(val->size);
  for (lmp_size_t i = 0; i < size; i++) {
    if (val->limbs[i] < LMP_LIMB_MAX) { return false; }
  }
  return true;
}

inline bool MP_INT_abs_offset_ge(const MP_INT *op1, const MP_INT *op2, const int32_t offset) {
  const lmp_size_t size1 = abs(op1->size);
  const lmp_size_t size2 = abs(op2->size);
  for (int32_t i = 0; i < size2; i ++) {
    if (MP_INT_get_limb(op1, size1 - 1 - i) < MP_INT_get_limb(op2, size1 - offset - 1 - i)) { return false; }
    if (MP_INT_get_limb(op1, size1 - 1 - i) > MP_INT_get_limb(op2, size1 - offset - 1 - i)) { return true;  }
  }
  return true;
}

inline void MP_INT_from_c_int(MP_INT *mp_val, const int256_t val, const Allocator *allocator) {
  if (val == 0) { mp_val->size = 0; return; }
  uint256_t abs_val = abs(val);
  const lmp_size_t size = (extstd_bit_width(abs_val) - 1) / LMP_LIMB_BIT + 1;
  if ( mp_val->prec < 0 && -mp_val->prec < size) { return; }
  MP_INT_realloc(mp_val, size, allocator);
  for (lmp_size_t i = 0; i < size; i++){
    mp_val->limbs[i] = (lmp_limb_t) (abs_val >> (i * LMP_LIMB_BIT));
  }
  mp_val->size = val > 0 ? size : -size;
}

inline void MP_INT_from_c_uint(MP_INT *mp_val, const uint256_t val, const Allocator *allocator) {
  if (val == 0) { mp_val->size = 0; return; }
  const lmp_size_t size = (extstd_bit_width(val) - 1) / LMP_LIMB_BIT + 1;
  if ( mp_val->prec < 0 && -mp_val->prec < size) { return; }
  MP_INT_realloc(mp_val, size, allocator);
  for (lmp_size_t i = 0; i < size; i++){
    mp_val->limbs[i] = (lmp_limb_t) (val >> (i * LMP_LIMB_BIT));
  }
  mp_val->size = size;
}

inline void MP_FLOAT_init(MP_FLOAT *val, const int32_t initial_alloc, const Allocator *allocator) {
  if (val->prec == 0) {
    const lmp_prec_t prec = aligned(abs(initial_alloc));
    val->limbs = allocator->calloc(prec, LMP_LIMB_SIZE);
    val->prec = initial_alloc >= 0 ? prec : -prec;
    val->exp = MP_NUMBER_ZERO;
    val->size = 0;
  }
}

void MP_FLOAT_from_ieee754_float(MP_FLOAT *mp_val, float128_t val, const Allocator *allocator) {
  bool sign = 0;
  int32_t exponent = 0;
  uint128_t mantissa = 0;
  extstd_float128_decompose(val, &mantissa, &exponent, &sign);
  if (exponent == INT_TYPE_MIN(exponent)) {
    mp_val->size = 0;
    if (mantissa != 0) { mp_val->exp = MP_NUMBER_NAN; }
    else { mp_val->exp = sign ? MP_NUMBER_NEG_INF : MP_NUMBER_INF; }
    return;
  }
  MP_INT_from_c_uint((MP_INT *)mp_val, mantissa, allocator);
  MP_FLOAT_mul_base_exp(mp_val, exponent, allocator);
  mp_val->size = sign ? -mp_val->size : mp_val->size;
}

inline void MP_FLOAT_copy(MP_FLOAT *dest, const MP_FLOAT *src, const Allocator *allocator) {
  MP_FLOAT_realloc(dest, src->size, allocator);
  allocator->memcpy(dest->limbs, src->limbs, abs(src->size) * LMP_LIMB_SIZE);
  dest->size = src->size;
  dest->exp = src->exp;
}

inline void MP_FLOAT_clear(MP_FLOAT *val, const Allocator *allocator) {
  if (val->prec > 0 && val->limbs) {
    allocator->free(val->limbs);
    val->limbs = nullptr;
    val->prec = 0;
  }
  val->exp = MP_NUMBER_ZERO;
  val->size = 0;
}

void MP_FLOAT_truncate(MP_FLOAT *val, const lmp_prec_t prec) {
  if (!val->size) { return; }
  lmp_size_t size = abs(val->size);
  const lmp_size_t trun = size - prec;
  if (trun < 0) { return; }

  for (int32_t i = trun; i < size; i ++) {
    val->limbs[i - trun] = val->limbs[i];
  }
  for (int32_t i = size - trun; i < size; i ++) { val->limbs[i] = 0; }
  val->exp += trun;

  while (size > 0 && val->limbs[size - 1] == 0) { size--; }
  val->size = val->size >= 0 ? size : -size;

  if (val->size == 0) { val->exp = MP_NUMBER_ZERO; }
}

inline void MP_FLOAT_tidy(MP_FLOAT *val) {
  if (!val->size) { return; }
  lmp_size_t size = abs(val->size);

  int32_t tail_zeros = 0;
  for (; tail_zeros < size; tail_zeros ++) { if (val->limbs[tail_zeros] != 0) { break; } }
  if (tail_zeros) {
    for (int32_t i = tail_zeros; i < size; i ++) {
      val->limbs[i - tail_zeros] = val->limbs[i];
    }
    for (int32_t i = size - tail_zeros; i < size; i ++) { val->limbs[i] = 0; }
    val->exp += tail_zeros;
  }

  while (size > 0 && val->limbs[size - 1] == 0) { size--; }
  val->size = val->size >= 0 ? size : -size;

  if (val->size == 0) { val->exp = MP_NUMBER_ZERO; }
}

_SHARED_API int32_t MP_FLOAT_cmp(const MP_FLOAT *val1, const MP_FLOAT *val2) {
  if (sgn(val1->size) > sgn(val2->size)) { return  1; }
  if (sgn(val1->size) < sgn(val2->size)) { return -1; }
  return MP_FLOAT_abs_cmp(val1, val2);
}

inline int32_t MP_FLOAT_abs_cmp(const MP_FLOAT *op1, const MP_FLOAT *op2) {
  const lmp_size_t size1 = abs(op1->size);
  const lmp_size_t size2 = abs(op2->size);
  const lmp_exp_t  exp1 = op1->exp + size1;
  const lmp_exp_t  exp2 = op2->exp + size2;
  if (exp1 > exp2) { return  1; }
  if (exp1 < exp2) { return -1; }
  const lmp_size_t size = max(size1, size2);
  for (int32_t i = 0; i < size; i++) {
    if (MP_FLOAT_get_flat_limb(op1, size1 - 1 - i) > MP_FLOAT_get_flat_limb(op2, size2 - 1 - i)) { return  1; }
    if (MP_FLOAT_get_flat_limb(op1, size1 - 1 - i) < MP_FLOAT_get_flat_limb(op2, size2 - 1 - i)) { return -1; }
  }
  return 0;
}

inline void MP_BASE_NUMBER_clear(MP_BASE_NUMBER *val, const Allocator *allocator) {
  MP_FLOAT_clear((MP_FLOAT *)val, allocator);
  const MP_BASE BASE = {.base = 0, .limb_width = 0, .limb_val = 0};
  allocator->memcpy(&val->BASE, &BASE, sizeof(MP_BASE));
}

inline lmp_double_limb_t MP_BASE_INT_get_double_limbs(const MP_BASE_NUMBER *restrict num, const int32_t index) {
  const lmp_double_limb_t limbs = MP_INT_get_double_limbs((MP_INT *)num, index);
  return (limbs >> LMP_LIMB_BIT) * num->BASE.limb_val + (lmp_limb_t)limbs;
}

inline lmp_double_limb_t MP_BASE_INT_get_double_flat_limbs(const MP_BASE_NUMBER *restrict num, const int32_t index) {
  const lmp_double_limb_t limbs = MP_INT_get_double_flat_limbs((MP_INT *)num, index);
  return (limbs >> LMP_LIMB_BIT) * num->BASE.limb_val + (lmp_limb_t)limbs;
}

_SHARED_API void MP_BASE_NUMBER_init(MP_BASE_NUMBER *val, int32_t initial_alloc, lmp_half_limb_t base, const Allocator *allocator) {
  if (val->prec == 0) {
    const lmp_prec_t prec = aligned(abs(initial_alloc));
    val->limbs = allocator->calloc(prec, LMP_LIMB_SIZE);
    val->prec = initial_alloc >= 0 ? prec : -prec;
    val->size = 0;
  }
  if (base > 1) { lmp_trans_base(&val->BASE, base, 0, allocator); }
}

inline void MP_BASE_NUMBER_copy(MP_BASE_NUMBER *dest, const MP_BASE_NUMBER *src, const Allocator *allocator) {
  MP_FLOAT_realloc(dest, src->size, allocator);
  allocator->memcpy(dest->limbs, src->limbs, abs(src->size) * LMP_LIMB_SIZE);
  allocator->memcpy(&dest->BASE, &src->BASE, sizeof(MP_BASE));
  dest->size = src->size;
  dest->exp = src->exp;
}

inline lmp_limb_t MP_BASE_NUMBER_left_shift_load(const MP_BASE_NUMBER *mp_val, const int32_t index, const int32_t width) {
  if (mp_val->BASE.limb_val == 0) { return MP_INT_left_shift_load((MP_INT *)mp_val, index, width); }
  if (width == 0) { return MP_BASE_INT_get_limb(mp_val, index); }
  const lmp_limb_t mul = lmp_fast_pow(mp_val->BASE.base, width);
  const lmp_limb_t div = mp_val->BASE.limb_val / mul;
  const lmp_size_t size = abs(mp_val->size);
  lmp_double_limb_t limb1, limb2;
  if (index >= 0) {
    limb1 = 0 <= index - 1 && index - 1 < size ?mp_val->limbs[index - 1] : 0;
    limb2 = 0 <= index     && index     < size ?mp_val->limbs[index    ] : 0;
  } else {
    limb1 = 0 <= (size + index) - 1 && (size + index) - 1 < size ?mp_val->limbs[index - 1] : 0;
    limb2 = 0 <= (size + index)     && (size + index)     < size ?mp_val->limbs[index    ] : 0;
  }
  return (limb2 * mul) % mp_val->BASE.limb_val + limb1 / div;
}

inline lmp_double_limb_t MP_BASE_NUMBER_left_shift_load_double(const MP_BASE_NUMBER *mp_val, const int32_t index, const int32_t width) {
  if (mp_val->BASE.limb_val == 0) { return MP_INT_left_shift_load_double((MP_INT *)mp_val, index, width); }
  if (width == 0) { return MP_BASE_INT_get_double_limbs(mp_val, index); }
  const lmp_limb_t mul = lmp_fast_pow(mp_val->BASE.base, width);
  const lmp_limb_t div = mp_val->BASE.limb_val / mul;
  const lmp_size_t size = abs(mp_val->size);
  lmp_double_limb_t limb1, limb2, limb3;
  if (index >= 0) {
    limb1 = 0 <= index - 1 && index - 1 < size ?mp_val->limbs[index - 1] : 0;
    limb2 = 0 <= index     && index     < size ?mp_val->limbs[index    ] : 0;
    limb3 = 0 <= index + 1 && index + 1 < size ?mp_val->limbs[index + 1] : 0;
  } else {
    limb1 = 0 <= size + index - 1 && size + index - 1 < size ?mp_val->limbs[size + index - 1] : 0;
    limb2 = 0 <= size + index     && size + index     < size ?mp_val->limbs[size + index    ] : 0;
    limb3 = 0 <= size + index + 1 && size + index + 1 < size ?mp_val->limbs[size + index + 1] : 0;
  }
  limb3 = (limb3 * mul) % mp_val->BASE.limb_val + limb2 / div;
  limb2 = (limb2 * mul) % mp_val->BASE.limb_val + limb1 / div;
  return limb3 * mp_val->BASE.limb_val + limb2;
}

bool MP_BASE_INT_carry_check(const MP_BASE_INT *val) {
  if (val->BASE.limb_val == 0) { return MP_INT_carry_check((const MP_INT *)val); }
  const lmp_size_t size = abs(val->size);
  for (lmp_size_t i = 0; i < size; i++) {
    if (val->limbs[i] < val->BASE.limb_val - 1) { return false; }
  }
  return true;
}

void MP_BASE_INT_to_int(MP_INT *dest, const MP_BASE_INT *src, const Allocator *allocator) {
  if (src->BASE.limb_val == 0) {
    MP_INT_copy(dest, (MP_INT *)src, allocator);
    MP_INT_clamp(dest);
    return;
  }
  const int32_t size = abs(src->size);
  if (size == 0) { dest->size = 0; return; }
  MP_INT_realloc(dest, src->size, allocator);
  lmp_limb_t limb = MP_BASE_INT_get_limb(src, -1);
  MP_INT_from_c_uint(dest, limb, allocator);
  for (int32_t i = -2; i >= -size; i--) {
    MP_INT_abs_mul_limb(dest, dest, src->BASE.limb_val, allocator);
    limb = MP_BASE_INT_get_limb(src, i);
    MP_INT_abs_add_limb(dest, dest, limb, allocator);
  }
  dest->size = sgn(src->size) * dest->size;
}

void MP_BASE_FLOAT_to_float(MP_FLOAT *dest, const MP_BASE_FLOAT *src, const Allocator *allocator) {
  if (src->BASE.limb_val == 0) {
    MP_FLOAT_copy(dest, (MP_FLOAT *)src, allocator);
    MP_FLOAT_clamp(dest);
    return;
  }
  MP_BASE_INT_to_int((MP_INT *)dest, src, allocator);
  const lmp_exp_t exp = src->exp;
  if (extstd_has_single_bit(src->BASE.base)) {
    const int32_t base_width = extstd_bit_width(src->BASE.base - 1);
    /* The mantissa (dest, as an MP_INT) holds the integer value of the base
     * digits. The base-float value is mantissa * base^exp = mantissa * 2^n_bits.
     * Re-express it as (mantissa << shift_count) * 2^(64 * dest_exp) using a
     * floor division so the result is correct for both positive and negative
     * n_bits (C's '/' truncates toward zero, which is wrong for negative n_bits). */
    const lmp_exp_t n_bits = exp * (lmp_exp_t)base_width;
    lmp_exp_t dest_exp = n_bits / (lmp_exp_t)LMP_LIMB_BIT;
    lmp_exp_t shift_count = n_bits % (lmp_exp_t)LMP_LIMB_BIT;
    if (shift_count < 0) {
      shift_count += LMP_LIMB_BIT;
      dest_exp -= 1;
    }
    MP_INT_left_shift((MP_INT *)dest, (int32_t)shift_count, allocator);
    dest->exp = dest_exp;
    MP_FLOAT_clamp(dest);
  } else {
    if (exp >= 0) {
      dest->exp = 0;
      for (int32_t i = 0; i < exp; i++) {
        MP_INT_abs_mul_limb((MP_INT *)dest, (MP_INT *)dest, src->BASE.limb_val, allocator);
        if (abs(dest->size) >= dest->prec && i < exp - 1) {
          MP_INT_right_shift((MP_INT *)dest, LMP_LIMB_BIT, allocator);
          dest->exp ++;
        }
      }
      MP_FLOAT_clamp(dest);
    } else {
      MP_INT DIVISOR = {};
      MP_INT_init(&DIVISOR, (int32_t) -exp + 1, allocator);
      DIVISOR.size = 1; DIVISOR.limbs[0] = 1;
      for (int32_t i = 0; i < -exp; i++) {
        MP_INT_abs_mul_limb(&DIVISOR, &DIVISOR, src->BASE.limb_val, allocator);
      }
      MP_INT_clamp(&DIVISOR);
      MP_INT QUOTIENT = {};
      MP_INT_init(&QUOTIENT, abs(dest->prec), allocator);
      MP_INT_left_shift((MP_INT *)dest, abs(DIVISOR.size) * LMP_LIMB_BIT, allocator);
      MP_INT_divmod((MP_INT *)dest, &DIVISOR, &QUOTIENT, allocator);
      if (QUOTIENT.size == 0) {
        MP_INT_clear(&QUOTIENT, allocator);
        dest->exp = MP_NUMBER_ZERO;
        dest->size = 0;
        return ;
      }
      const lmp_size_t quotient_size = abs(QUOTIENT.size);
      allocator->memcpy(dest->limbs, QUOTIENT.limbs, quotient_size * LMP_LIMB_SIZE);
      dest->size = sgn(src->size) * QUOTIENT.size;
      dest->exp = - abs(DIVISOR.size);
      MP_INT_clear(&DIVISOR, allocator);
      MP_INT_clear(&QUOTIENT, allocator);
      MP_FLOAT_clamp(dest);
    }
  }
}

typedef struct BaseCache {
  uint32_t    count;
  MP_INT     *mpint;
  lmp_limb_t *limbs;
} BaseCache;
/* static BaseCache LMP_GLOBAL_BASE_CACHE[] = {}; */

void MP_INT_to_base_int(MP_BASE_INT *dest, const MP_INT *mp_val, const uint32_t base, const Allocator *allocator) {
  if (base < 2) {
    dest->size = lmp_trans_base(&dest->BASE, base, 0, allocator);
    if (base == 0) {
      /* polynomial's exp is its size, i.e. degree + 1 */
      dest->exp = mp_val->size;
    } else if (base == 1) {
      dest->exp = mp_val->size == 0 ? MP_NUMBER_ZERO : sgn(mp_val->size) * MP_NUMBER_INF;
    } else {
      dest->exp = sgn(mp_val->size) * MP_NUMBER_NAN;
    }
    return;
  }
  const lmp_size_t size = abs(mp_val->size);
  if (size == 0) {
    dest->size = 0;
    dest->exp = 0;
    lmp_trans_base(&dest->BASE, base, 0, allocator);
    return;
  }
  lmp_size_t dest_size = lmp_trans_base(&dest->BASE, base, size, allocator);

  if (extstd_has_single_bit(base) && LMP_LIMB_BIT % dest->BASE.limb_width == 0) {
    if (dest->prec < 0) {
      if (abs(mp_val->size) > -dest->prec) { dest->size = 0; return ; }
    } else if (dest->prec >= 1) {
      MP_INT_realloc((MP_INT *)dest, abs(mp_val->size), allocator);
    } else /* (dest->alloc == 0) means not init yet. */ {
      MP_INT_init((MP_INT *)dest, abs(mp_val->size), allocator);
    }
    dest->exp = 0;
    dest->size = abs(mp_val->size);
    allocator->memcpy(dest->limbs, mp_val->limbs, dest->size * sizeof(lmp_limb_t));
    MP_BASE_INT_clamp(dest);
    return;
  }


  if (dest_size == 1) {
    if (dest->prec < 0) {
      if (dest_size > -dest->prec) { dest->size = 0; return ; }
      dest->limbs[0] = mp_val->limbs[0];
    } else if (dest->prec >= 1) {
      dest->limbs[0] = mp_val->limbs[0];
    } else /* (dest->alloc == 0) means not init yet. */ {
      MP_INT_init((MP_INT *)dest, 1, allocator);
      dest->limbs[0] = mp_val->limbs[0];
    }
    dest->size = mp_val->size >= 0 ? 1 : -1;
    dest->exp = 0;
    return;
  }

  /* The recursive divmod buffer (result_limbs) must hold the input copy of `size`
   * limbs at offset 0 and the quotient at offset 1 << (level_count - 1). Hence the
   * top-level dividend, capped by prec = -(1 << (level_count - 1)), requires
   * 1 << (level_count - 1) >= size. lmp_trans_base() underestimates dest_size
   * (e.g. base=10, size=2 yields dest_size=0), so base the level count on
   * max(size, dest_size) to avoid a heap buffer under-allocation. */
  const uint32_t op_size = (uint32_t)(size > dest_size ? size : dest_size);
  const uint32_t level_count = extstd_bit_width(extstd_bit_ceil(op_size) - 1) + 1u;
  bool free_cache = false;
  BaseCache *cache = nullptr;
  /* TODO: use global base cache */
  if (!cache) { cache = allocator->calloc(1, sizeof(BaseCache)); free_cache = true; }
  if (cache->count < level_count) {
    /* ReSharper disable once CppInitializedValueIsAlwaysRewritten */
    void *ptr = nullptr;
    ptr = allocator->realloc(cache->mpint, level_count * sizeof(MP_INT));
    if (ptr) { cache->mpint = ptr; } else if (free_cache) { allocator->free(cache->mpint); cache->mpint = nullptr; }
    const uint32_t alloc_limbs = 1 << level_count;
    ptr = allocator->realloc(cache->limbs, alloc_limbs * sizeof(lmp_limb_t));
    if (ptr) { cache->limbs = ptr; } else if (free_cache) { allocator->free(cache->mpint); cache->limbs = nullptr; }
    /* cache->limbs is extended with realloc (uninitialized), but MP_INT_abs_mul
     * used below to compute the powers of limb_val reads its target limbs as an
     * accumulator (schoolbook multiplication). Zero the whole buffer first so no
     * garbage leaks into mpint[i]; cache->limbs[0] is (re)assigned right after. */
    if (cache->limbs) { allocator->memset(cache->limbs, 0, alloc_limbs * sizeof(lmp_limb_t)); }
    if (cache->count == 0) {
      cache->limbs[0] = dest->BASE.limb_val;
      cache->mpint[0] = (MP_INT){.prec = -1, .size = 1, .limbs = &cache->limbs[0]};
      cache->count += 1;
    }
    for (uint32_t i = cache->count; i < level_count; i++) {
      const int32_t cache_size = 1 << i;
      const int32_t cache_limb_offset = (1 << i) - 1;
      cache->mpint[i].prec = -cache_size;
      cache->mpint[i].size = cache_size;
      cache->mpint[i].limbs = &cache->limbs[cache_limb_offset];
      MP_INT_mul(&cache->mpint[i], &cache->mpint[i - 1], &cache->mpint[i - 1], nullptr);
    }
    cache->count = level_count;
  }
  const lmp_prec_t result_limb_alloc = 1 << level_count;
  lmp_limb_t *result_limbs = allocator->calloc(result_limb_alloc, sizeof(lmp_limb_t));
  MP_INT copy_val = { .prec = -size, .size = 0, .limbs = result_limbs };
  MP_INT_copy(&copy_val, mp_val, allocator);

  uint32_t divmod_task_count = 0;
  struct divmod_task { lmp_limb_t *limbs; int32_t size; int32_t level; };
  struct divmod_task *DIVMOD_TASK_QUEUE = allocator->calloc(level_count + 2, sizeof(struct divmod_task));
  DIVMOD_TASK_QUEUE[divmod_task_count].limbs = copy_val.limbs;
  DIVMOD_TASK_QUEUE[divmod_task_count].size = copy_val.size;
  DIVMOD_TASK_QUEUE[divmod_task_count].level = (int32_t)(level_count - 1);
  divmod_task_count += 1;
  while (divmod_task_count > 0) {
    auto const task = DIVMOD_TASK_QUEUE[--divmod_task_count];
    if (task.level < 0) { continue; }
    MP_INT dividend = { .prec = -(1 << task.level), .size = task.size, .limbs = task.limbs };
    const lmp_prec_t quotient_alloc = 1 << task.level;
    lmp_limb_t *quotient_limbs = task.limbs + (1ULL << task.level);
    MP_INT quotient = {.prec = -quotient_alloc, .size = 0, .limbs = quotient_limbs};
    MP_INT_abs_divmod(&dividend, &cache->mpint[task.level], &quotient, allocator);
    DIVMOD_TASK_QUEUE[divmod_task_count].limbs = quotient_limbs;
    DIVMOD_TASK_QUEUE[divmod_task_count].size = quotient.size;
    DIVMOD_TASK_QUEUE[divmod_task_count].level = task.level - 1;
    divmod_task_count += 1;
    DIVMOD_TASK_QUEUE[divmod_task_count].limbs = task.limbs;
    DIVMOD_TASK_QUEUE[divmod_task_count].size = dividend.size;
    DIVMOD_TASK_QUEUE[divmod_task_count].level = task.level - 1;
    divmod_task_count += 1;
  }
  allocator->free(DIVMOD_TASK_QUEUE);
  if (free_cache) {
    allocator->free(cache->mpint);
    allocator->free(cache->limbs);
    allocator->free(cache);
  }
  while (dest_size && !result_limbs[dest_size - 1]) { dest_size--; }

  if (dest->prec < 0) {
    if (dest_size > -dest->prec) { dest->size = 0; return ; }
    allocator->memcpy(dest->limbs, result_limbs, dest_size * sizeof(lmp_limb_t));
    allocator->free(result_limbs);
  } else {
    if (dest->limbs) { allocator->free(dest->limbs); }
    dest->prec = result_limb_alloc;
    dest->limbs = result_limbs;
  }
  dest->size = mp_val->size >= 0 ? dest_size : -dest_size;
  dest->exp = 0;
}

void MP_FLOAT_to_base_float(MP_BASE_FLOAT *dest, const MP_FLOAT *mp_val, uint32_t base, const Allocator * allocator) {
  if (base < 2) {
    dest->size = lmp_trans_base(&dest->BASE, base, 0, allocator);
    if (base == 0) {
      /* polynomial's exp is its size, i.e. degree + 1 */
      dest->exp = mp_val->size;
    } else if (base == 1) {
      dest->exp = mp_val->size == 0 ? MP_NUMBER_ZERO : sgn(mp_val->size) * MP_NUMBER_INF;
    } else {
      dest->exp = sgn(mp_val->size) * MP_NUMBER_NAN;
    }
    return;
  }
  const lmp_size_t size = abs(mp_val->size);
  if (size == 0) { dest->size = 0; dest->exp = mp_val->exp; lmp_trans_base(&dest->BASE, base, 0, allocator); return; }
  lmp_trans_base(&dest->BASE, base, size, allocator);

  if (extstd_has_single_bit(base) && LMP_LIMB_BIT % dest->BASE.limb_width == 0) {
    if (dest->prec < 0) {
      if (abs(mp_val->size) > -dest->prec) { dest->size = 0; return ; }
    } else if (dest->prec >= 1) {
      MP_INT_realloc((MP_INT *)dest, abs(mp_val->size), allocator);
    } else /* (dest->alloc == 0) means not init yet. */ {
      MP_INT_init((MP_INT *)dest, abs(mp_val->size), allocator);
    }
    dest->size = abs(mp_val->size);
    allocator->memcpy(dest->limbs, mp_val->limbs, dest->size * sizeof(lmp_limb_t));
    dest->exp = mp_val->exp;
    return;
  }

  /* Integer mantissa (native exp == 0): the float value is exactly the native
   * integer held in mp_val->limbs. Delegate to MP_INT_to_base_int, which emits the
   * base digits with dest->exp == 0. (The general scaling path below is only for
   * fractional values, i.e. native exp != 0.) */
  if (mp_val->exp == 0) {
    MP_INT_to_base_int((MP_BASE_INT *)dest, (MP_INT *)mp_val, base, allocator);
    return;
  }

  /* General path: native exp != 0 and base is not a power of two that divides the
   * native limb width. The native float value is V = Man * 2^(64*exp), where Man is
   * the `size`-limb integer held in mp_val->limbs (exp is in whole-limb units).
   *
   * exp > 0 (large integer): V = Man * 2^(64*exp) is an exact integer. Left-shift
   *   Man by exp limbs and delegate to MP_INT_to_base_int (which emits base digits
   *   with exp == 0).
   * exp < 0 (fractional): scale Man up by limb_val^target_prec so the leading
   *   target_prec base digits are exact integers, divide by 2^(-64*exp) (right-shift
   *   -exp limbs), and delegate the resulting integer to MP_INT_to_base_int. The
   *   base digits then represent the value divided by limb_val^target_prec, i.e.
   *   dest->exp == -target_prec. */
  const lmp_prec_t target_prec = abs(dest->prec);

  if (mp_val->exp > 0) {
    /* V = Man * 2^(64*exp): exact integer, left-shift Man by exp limbs. */
    MP_INT scaled = {};
    MP_INT_init(&scaled, size + (lmp_size_t)mp_val->exp, allocator);
    MP_INT_copy(&scaled, (const MP_INT *)mp_val, allocator);
    MP_INT_left_shift(&scaled, (int32_t)mp_val->exp * (int32_t)LMP_LIMB_BIT, allocator);
    MP_INT_to_base_int((MP_BASE_INT *)dest, &scaled, base, allocator);
    /* MP_INT_to_base_int set dest->exp = 0; the value is exact at exp == 0. */
    MP_INT_clear(&scaled, allocator);
    return;
  }

  /* exp < 0. Scale Man up by limb_val^target_prec, then right-shift -exp limbs to
   * obtain integer Q = floor(V * limb_val^target_prec). Convert Q to base digits
   * (exp 0), then set dest->exp = -target_prec. */
  const lmp_exp_t k = -mp_val->exp;
  MP_INT scaled = {};
  MP_INT_init(&scaled, size + target_prec + k, allocator);
  MP_INT_copy(&scaled, (const MP_INT *)mp_val, allocator);
  /* scaled = Man * limb_val^target_prec */
  for (lmp_prec_t i = 0; i < target_prec; i++) {
    MP_INT_abs_mul_limb(&scaled, &scaled, dest->BASE.limb_val, allocator);
  }
  /* Q = scaled >> (64*k) = floor(V * limb_val^target_prec) */
  MP_INT_right_shift(&scaled, (int32_t)k * (int32_t)LMP_LIMB_BIT, allocator);

  /* Convert Q (an exact integer) to base digits with exp == 0. */
  MP_INT_to_base_int((MP_BASE_INT *)dest, &scaled, base, allocator);
  MP_INT_clear(&scaled, allocator);

  /* The base digits D represent D * limb_val^(-target_prec) = V. */
  dest->exp = -target_prec;
  MP_BASE_FLOAT_tidy(dest);
}

void MP_BASE_NUMBER_change_base(MP_BASE_NUMBER *mp_val, const lmp_half_limb_t base, const Allocator *allocator) {
  if (base < 2) {
    /* Converting to a polynomial (base 0) or base-INF (base 1) only changes the
     * interpretation of the number; the limbs are left unchanged. */
    if (base == 0) /* means convert to a polynomial */ {
      mp_val->exp = mp_val->size == 0 ? MP_NUMBER_ZERO : mp_val->size;
    } else  {
      mp_val->exp = mp_val->size == 0 ? MP_NUMBER_ZERO : sgn(mp_val->size) * MP_NUMBER_INF;
    }
    mp_val->size = lmp_trans_base(&mp_val->BASE, base, 0, allocator);
    return;
  }
  if (mp_val->BASE.base == base) { return; }

  const lmp_exp_t old_exp = mp_val->exp;

  if (mp_val->size == 0) {
    /* It is a special value (size == 0). Only the base metadata changes; the
     * special value is represented solely by the exp field, which is preserved. */
    lmp_trans_base(&mp_val->BASE, base, 0, allocator);
    return;
  }

  /* Convert the current (old-base) digits to the native MP_INT / MP_FLOAT form.
   * This must happen *before* (and independently of) overwriting mp_val->BASE,
   * because MP_BASE_INT_to_int / MP_BASE_FLOAT_to_float read the old BASE. */
  if (old_exp == 0) {
    MP_INT copy_val = {};
    MP_INT_init(&copy_val, abs(mp_val->size), allocator);
    MP_BASE_INT_to_int(&copy_val, mp_val, allocator);
    /* MP_INT_to_base_int overwrites mp_val->BASE with the new base and fills the
     * limbs with the new-base digits. */
    MP_INT_to_base_int(mp_val, &copy_val, base, allocator);
    MP_INT_clear(&copy_val, allocator);
  } else {
    MP_FLOAT copy_val = {};
    MP_FLOAT_init(&copy_val, abs(mp_val->size), allocator);
    MP_BASE_FLOAT_to_float(&copy_val, mp_val, allocator);
    /* MP_FLOAT_to_base_float overwrites mp_val->BASE with the new base. */
    MP_FLOAT_to_base_float(mp_val, &copy_val, base, allocator);
    MP_FLOAT_clear(&copy_val, allocator);
  }
}
