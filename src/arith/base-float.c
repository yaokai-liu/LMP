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
 * Module Name: arith
 * Filename: base-float.c
 * Creator: Yaokai Liu
 * Create Date: 2026-11-18
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#include <LMP/arith.h>
#include <extbit.h>
#include "limb.h"
#include "mp-base-number.h"
#include "mp-float.h"

#define max(a, b)   ((a) >  (b) ? (a) :  (b))
#define abs(a)      ((a) >  (0) ? (a) : -(a))
#define sgn(a)      ((a) == (0) ? 0 : ((a) > 0) ? 1  :  -1)

void MP_BASE_FLOAT_mul_base_exp(MP_BASE_NUMBER *mp_val, lmp_exp_t exp, const Allocator * allocator) {
  const lmp_size_t size = abs(mp_val->size);
  if (size == 0) { return; }
  mp_val->exp += exp / (lmp_exp_t)mp_val->BASE.limb_width;
  exp %= mp_val->BASE.limb_width;
  if (mp_val->BASE.limb_val == 0) {
    const uint32_t scale = extstd_bit_width(mp_val->BASE.base - 1);
    if (exp > 0) {
      lmp_limb_t low1_limb = MP_BASE_INT_get_limb(mp_val, 0);
      const lmp_exp_t log_base = extstd_trailing_zeros(low1_limb);
      if (log_base + exp * scale >= (lmp_exp_t)LMP_LIMB_BIT) {
        mp_val->exp += 1;
        const uint32_t shift_width = LMP_LIMB_BIT - exp * scale;
        MP_INT_right_shift((MP_INT *)mp_val, shift_width, allocator);
      } else {
        const lmp_exp_t shift_width = exp * scale;
        MP_INT_left_shift((MP_INT *)mp_val, shift_width, allocator);
      }
    } else if (exp < 0) {
      lmp_limb_t low1_limb = MP_BASE_INT_get_limb(mp_val, 0);
      const lmp_exp_t log_base = extstd_trailing_zeros(low1_limb);
      if (log_base + exp * scale < 0) {
        mp_val->exp -= 1;
        const uint32_t shift_width = LMP_LIMB_BIT + exp * scale;
        MP_INT_left_shift((MP_INT *)mp_val, shift_width, allocator);
      } else {
        const lmp_exp_t shift_width = -exp * scale;
        MP_INT_right_shift((MP_INT *)mp_val, shift_width, allocator);
      }
    }
  } else {
    if (exp > 0) {
      lmp_exp_t log_base = 0;
      lmp_limb_t low1_limb = MP_BASE_INT_get_limb(mp_val, 0);
      if (low1_limb == 0) { log_base = mp_val->BASE.limb_width; }
      else while (low1_limb % mp_val->BASE.base == 0) { low1_limb /= mp_val->BASE.base; log_base++; }
      if (log_base + exp >= mp_val->BASE.limb_width) {
        mp_val->exp += 1;
        const uint32_t shift_width = mp_val->BASE.limb_width - exp;
        MP_BASE_INT_right_shift(mp_val, shift_width, allocator);
      } else {
        const lmp_exp_t shift_width = exp;
        MP_BASE_INT_left_shift(mp_val, shift_width, allocator);
      }
    } else if (exp < 0) {
      lmp_exp_t log_base = 0;
      lmp_limb_t low1_limb = MP_BASE_INT_get_limb(mp_val, 0);
      if (low1_limb == 0) { log_base = mp_val->BASE.limb_width; }
      else while (low1_limb % mp_val->BASE.base == 0) { low1_limb /= mp_val->BASE.base; log_base++; }
      if (log_base + exp < 0) {
        mp_val->exp -= 1;
        const uint32_t shift_width = mp_val->BASE.limb_width + exp;
        MP_BASE_INT_left_shift(mp_val, shift_width, allocator);
      } else {
        const lmp_exp_t shift_width = -exp;
        MP_BASE_INT_right_shift(mp_val, shift_width, allocator);
      }
    }
  }
  MP_BASE_FLOAT_clamp(mp_val);
}

inline void MP_BASE_FLOAT_normal_abs_mul(MP_BASE_FLOAT *restrict rop, const MP_BASE_FLOAT *op1, const MP_BASE_FLOAT *op2, const Allocator *allocator) {
  MP_BASE_INT_abs_mul((MP_BASE_INT *)rop, (MP_BASE_INT *)op1, (MP_BASE_INT *)op2, allocator);
  rop->exp = op1->exp + op2->exp;
}

inline void MP_BASE_FLOAT_normal_abs_add(MP_BASE_FLOAT *rop, const MP_BASE_FLOAT *op1, const MP_BASE_FLOAT *op2, const Allocator *allocator) {
  if (op1->exp < op2->exp) {
    MP_BASE_INT_abs_add_offset((MP_BASE_INT *)rop, (MP_BASE_INT *)op1, (MP_BASE_INT *)op2, (int32_t)(op2->exp - op1->exp), allocator);
    rop->exp = op1->exp;
  } else {
    MP_BASE_INT_abs_add_offset((MP_BASE_INT *)rop, (MP_BASE_INT *)op2, (MP_BASE_INT *)op1, (int32_t)(op1->exp - op2->exp), allocator);
    rop->exp = op2->exp;
  }
}

inline void MP_BASE_FLOAT_normal_abs_sub(MP_BASE_FLOAT *rop, const MP_BASE_FLOAT *op1, const MP_BASE_FLOAT *restrict op2, const Allocator *allocator) {
  if (op1->exp < op2->exp) {
    MP_BASE_INT_abs_sub_offset((MP_BASE_INT *)rop, (MP_BASE_INT *)op1, (MP_BASE_INT *)op2, (int32_t)(op2->exp - op1->exp), allocator);
    rop->exp = op1->exp;
  } else {
    const lmp_exp_t offset = op1->exp - op2->exp;
    if (rop != op1) {
      MP_BASE_NUMBER_realloc(rop, abs(op1->size) + (lmp_prec_t)offset, allocator);
      allocator->memcpy(rop->limbs + offset, op1->limbs, abs(op1->size) * sizeof(lmp_limb_t));
      allocator->memset(rop->limbs, 0,  offset * sizeof(lmp_limb_t));
      rop->size = op1->size + (int32_t)offset;
    } else {
      MP_BASE_INT_left_shift((MP_BASE_INT *)op1, (int32_t)(offset * LMP_LIMB_BIT), allocator);
    }
    rop->exp = op2->exp;
    MP_BASE_INT_abs_sub_offset((MP_BASE_INT *)rop, (MP_BASE_INT *)rop, (MP_BASE_INT *)op2, 0, allocator);
  }
}

inline void MP_BASE_FLOAT_normal_abs_divmod(MP_BASE_FLOAT *restrict dividend,const MP_BASE_FLOAT *restrict divisor,
                                            MP_BASE_FLOAT *restrict quotient, const Allocator *allocator) {
  const lmp_size_t size_quotient = abs(quotient->prec);
  if (size_quotient == 0) { quotient->size = 0; quotient->exp = MP_NUMBER_NAN; return; }
  if (dividend->size == 0) { quotient->size = 0; quotient->exp = MP_NUMBER_ZERO; return; }
  const lmp_size_t size_divisor  = abs(divisor->size);
  const lmp_size_t size_dividend = abs(dividend->size);
  const int32_t d_leading_zeros = extstd_leading_zeros(divisor->limbs[abs(divisor->size) - 1]);
  const int32_t n_leading_zeros = extstd_leading_zeros(dividend->limbs[size_dividend - 1]);
  const lmp_double_limb_t d = MP_BASE_NUMBER_left_shift_load_double((MP_BASE_INT *)divisor, -2, d_leading_zeros);
  const lmp_double_limb_t d_high = d >> LMP_LIMB_BIT;
  bool overflow = n_leading_zeros <= d_leading_zeros;

  MP_BASE_NUMBER_realloc(quotient, size_quotient, allocator);
  quotient->exp = (dividend->exp + size_dividend) - (divisor->exp + size_divisor) - size_quotient + overflow;
  quotient->size = size_quotient;

  MP_BASE_INT INTERVAL = {};
  MP_BASE_NUMBER_init(&INTERVAL, size_divisor + 1, dividend->BASE.base, allocator);
  if (overflow) {
    const lmp_double_limb_t dividend_head = MP_BASE_NUMBER_left_shift_load_double((MP_BASE_INT *)dividend, -1, d_leading_zeros);
    const lmp_double_limb_t dividend_foll = MP_BASE_NUMBER_left_shift_load((MP_BASE_INT *)dividend, -2, d_leading_zeros);
    if (dividend_head < d_high) {
      quotient->exp -= 1;
      overflow = false;
    } else {
      lmp_limb_t q = lmp_fast_quotient(dividend_head, dividend_foll, d);
      MP_BASE_INT_abs_mul_limb(&INTERVAL, (MP_BASE_INT *)divisor, q, allocator);
      if (!MP_BASE_INT_abs_offset_ge((MP_BASE_INT *)dividend, &INTERVAL, size_quotient - 1)) {
        MP_BASE_INT_abs_sub_offset(&INTERVAL, &INTERVAL, (MP_BASE_INT *)divisor, 0, allocator);
        q-= 1;
      }
      MP_BASE_INT_abs_sub_offset((MP_BASE_INT *)dividend, (MP_BASE_INT *)dividend, &INTERVAL, size_quotient - 1, allocator);
      quotient->limbs[size_quotient - 1] = q;
    }
  }
  const lmp_size_t sub_offset = size_quotient - 1 - overflow;
  for (lmp_size_t i = overflow; i < size_quotient; i++) {
    const lmp_size_t load_index = size_dividend - 2;
    const lmp_size_t curr_q_idx = size_quotient - 1 - i;
    lmp_double_limb_t dividend_head = MP_BASE_NUMBER_left_shift_load_double((MP_BASE_INT *)dividend, load_index, d_leading_zeros);
    lmp_double_limb_t dividend_foll = MP_BASE_NUMBER_left_shift_load((MP_BASE_INT *)dividend, load_index - 1, d_leading_zeros);
    if (dividend_head < d_high) {
      quotient->limbs[curr_q_idx] = 0;
      MP_BASE_INT_left_shift((MP_BASE_INT *)dividend, LMP_LIMB_BIT, allocator);
      dividend->exp-= 1;
      continue;
    }
    if (dividend_head > d) { /* maybe never be reached */
      MP_BASE_INT_abs_sub_offset((MP_BASE_INT *)dividend, (MP_BASE_INT *)dividend, (MP_BASE_INT *)divisor, sub_offset, allocator);
      quotient->limbs[curr_q_idx + 1] += 1;
      dividend_head = MP_BASE_NUMBER_left_shift_load_double((MP_BASE_INT *)dividend, load_index, d_leading_zeros);
      dividend_foll = MP_BASE_NUMBER_left_shift_load((MP_BASE_INT *)dividend, load_index - 1, d_leading_zeros);
    }
    lmp_limb_t q = lmp_fast_quotient(dividend_head, dividend_foll, d);
    if (q == 0 && MP_BASE_INT_abs_offset_ge((MP_BASE_INT *)dividend, (MP_BASE_INT *)divisor, curr_q_idx)) { q += 1; }

    MP_BASE_INT_abs_mul_limb(&INTERVAL, (MP_BASE_INT *)divisor, q, allocator);
    if (!MP_BASE_INT_abs_offset_ge((MP_BASE_INT *)dividend, &INTERVAL, curr_q_idx)) {
      MP_BASE_INT_abs_sub_offset(&INTERVAL, &INTERVAL, (MP_BASE_INT *)divisor, 0, allocator);
      q -= 1;
    }
    MP_BASE_INT_abs_sub_offset((MP_BASE_INT *)dividend, (MP_BASE_INT *)dividend, &INTERVAL, sub_offset, allocator);
    MP_BASE_INT_clamp((MP_BASE_INT *)dividend);
    quotient->limbs[curr_q_idx] = q;

    if (dividend->size == 0) {
      for (lmp_size_t j = 0; j < curr_q_idx; j ++) {
        quotient->limbs[j] = 0;
      }
      dividend->exp = 0;
      break;
    }
    MP_BASE_INT_left_shift((MP_BASE_INT *)dividend, LMP_LIMB_BIT, allocator);
    dividend->exp -= 1;
  }
  MP_BASE_NUMBER_clear(&INTERVAL, allocator);
  MP_BASE_FLOAT_tidy(quotient);
  MP_BASE_FLOAT_tidy(dividend);
}

void MP_BASE_FLOAT_mul(MP_BASE_FLOAT *restrict rop, const MP_BASE_FLOAT *op1, const MP_BASE_FLOAT *op2, const Allocator *allocator) {
  if (!op1->size || !op2->size) { return MP_FLOAT_mul_special((MP_FLOAT *)rop, (MP_FLOAT *)op1, (MP_FLOAT *)op2, allocator); }
  MP_BASE_FLOAT_normal_abs_mul(rop, op1, op2, allocator);
  rop->size = sgn(op1->size) * sgn(op2->size) * abs(rop->size);
  MP_BASE_FLOAT_tidy(rop);
}

void MP_BASE_FLOAT_add(MP_BASE_FLOAT *rop, const MP_BASE_FLOAT *op1, const MP_BASE_FLOAT * op2, const Allocator *allocator) {
  if (!op1->size || !op2->size) { return MP_FLOAT_add_special((MP_FLOAT *)rop, (MP_FLOAT *)op1, (MP_FLOAT *)op2, allocator); }
  const lmp_size_t sgn1 = sgn(op1->size);
  const lmp_size_t sgn2 = sgn(op2->size);
  if (sgn1 == sgn2) {
    MP_BASE_FLOAT_normal_abs_add(rop, op1, op2, allocator);
    rop->size = sgn1 * abs(rop->size);
  } else if (MP_BASE_FLOAT_abs_cmp(op1, op2) > 0) {
    MP_BASE_FLOAT_normal_abs_sub(rop, op1, op2, allocator);
    rop->size = sgn1 * abs(rop->size);
  } else {
    MP_BASE_FLOAT tmp = {};
    MP_BASE_NUMBER_init(&tmp, abs(op1->size), 0, allocator);
    MP_BASE_NUMBER_copy(&tmp, op1, allocator);
    if (rop != op2) { MP_BASE_NUMBER_copy(rop, op2, allocator); }
    MP_BASE_FLOAT_normal_abs_sub(rop, rop, &tmp, allocator);
    rop->size = - sgn1 * abs(rop->size);
    MP_BASE_NUMBER_clear(&tmp, allocator);
  }
  MP_BASE_FLOAT_tidy(rop);
}

void MP_BASE_FLOAT_sub(MP_BASE_FLOAT *rop, const MP_BASE_FLOAT *op1, const MP_BASE_FLOAT * restrict op2, const Allocator *allocator) {
  if (!op1->size || !op2->size) { return MP_FLOAT_sub_special((MP_FLOAT *)rop, (MP_FLOAT *)op1, (MP_FLOAT *)op2, allocator); }
  const lmp_size_t sgn1 = sgn(op1->size);
  const lmp_size_t sgn2 = sgn(op2->size);
  if (sgn1 != sgn2) {
    MP_BASE_FLOAT_normal_abs_add(rop, op1, op2, allocator);
    rop->size = sgn1 * abs(rop->size);
  } else if (MP_BASE_FLOAT_abs_cmp(op1, op2) > 0) {
    MP_BASE_FLOAT_normal_abs_sub(rop, op1, op2, allocator);
    rop->size = sgn1 * abs(rop->size);
  } else {
    MP_BASE_FLOAT tmp = {};
    MP_BASE_NUMBER_init(&tmp, abs(op1->size), 0, allocator);
    MP_BASE_NUMBER_copy(&tmp, op1, allocator);
    if (rop != op2) { MP_BASE_NUMBER_copy(rop, op2, allocator); }
    MP_BASE_FLOAT_normal_abs_sub(rop, rop, &tmp, allocator);
    rop->size = - sgn1 * abs(rop->size);
    MP_BASE_NUMBER_clear(&tmp, allocator);
  }
  MP_BASE_FLOAT_tidy(rop);
}

void MP_BASE_FLOAT_divmod(MP_BASE_FLOAT *restrict dividend,const MP_BASE_FLOAT *restrict divisor,
                          MP_BASE_FLOAT *restrict quotient, const Allocator *allocator) {
  if (!dividend->size || !divisor->size) {
    return MP_FLOAT_divmod_special((MP_FLOAT *)dividend, (MP_FLOAT *)divisor, (MP_FLOAT *)quotient, allocator);
  }
  if (quotient->prec == 0) { quotient->size = 0; quotient->exp = MP_NUMBER_ZERO; return; }
  const int32_t sgn_divisor = sgn(divisor->size);
  const int32_t sgn_dividend = sgn(dividend->size);
  const int32_t sgn_quotient = sgn_dividend * sgn_divisor;

  MP_BASE_FLOAT_normal_abs_divmod(dividend, divisor, quotient, allocator);
  if (sgn_dividend * sgn_divisor < 0 && dividend->size) {
    const lmp_size_t size_quotient = abs(quotient->size);
    if (MP_BASE_FLOAT_carry_check(quotient) && size_quotient == abs(quotient->prec)) {
      for (lmp_size_t i = 1; i < size_quotient; i++){ quotient->limbs[i] = 0; }
      quotient->exp += size_quotient;
      quotient->size = sgn_quotient;
      quotient->limbs[1] = 1;
    } else {
      MP_BASE_FLOAT_mantissa_abs_add_limb(quotient, quotient, 1, allocator);
      MP_BASE_FLOAT_tidy(quotient);
    }
    dividend->size = sgn_dividend * dividend->size;
    MP_BASE_FLOAT_add(dividend, dividend, divisor, allocator);
  }
  quotient->size = sgn_quotient * abs(quotient->size);
}
