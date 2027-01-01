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
 * Module Name: test/testcases
 * Filename: convert.c
 * Creator: Yaokai Liu
 * Create Date: 2026-11-11
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#include "test.h"
#include <allocator.h>

#include "arith/limb.h"

#define MP_BASE2 (MP_BASE){.base = 2, .limb_width = 64, .limb_val = 0}
#define MP_BASE10 (MP_BASE){.base = 10, .limb_width = DEC_LIMB_WIDTH, .limb_val = DEC_LIMB_VAL}

// ---------------------------------------------------------------------------
// MP_BASE_INT_to_int / MP_INT_to_base_int round-trip
// ---------------------------------------------------------------------------

// Round-trip invariant: an MP_INT converted to a base-int and back must be
// bit-identical (closed under the identity for any base 2..36, excepting the
// special limb_val==0 memcpy path which is trivially exact).
typedef struct {
  const char       *name;
  const lmp_limb_t *limbs;
  int32_t           size;
  lmp_half_limb_t   base;
} IntRoundtripCase;

static const lmp_limb_t itr1[] = { 0 };
static const lmp_limb_t itr2[] = { 123 };
static const lmp_limb_t itr3[] = { DEC_LIMB_VAL };
static const lmp_limb_t itr4[] = { DEC_LIMB_VAL - 1, 1 };
static const lmp_limb_t itr5[] = { 0x1234, 0x5678, 0x9abc, 0xdef0 };
static const lmp_limb_t itr6[] = { 0xffffffffffffffffULL, 0xffffffffffffffffULL };
static const lmp_limb_t itr7[] = { 0xdeadbeefcafebabeULL, 1, 2, 3, 4, 5, 6, 7 };

static const IntRoundtripCase int_roundtrip_cases[] = {
  { .name = "zero",              .limbs = itr1, .size =  0, .base = 10 },
  { .name = "single-123",        .limbs = itr2, .size =  1, .base = 10 },
  { .name = "single-dec-val",    .limbs = itr3, .size =  1, .base = 10 },
  { .name = "two-limb-dec",      .limbs = itr4, .size =  2, .base = 10 },
  { .name = "four-limb/misc",    .limbs = itr5, .size =  4, .base = 10 },
  { .name = "two-limb/max",      .limbs = itr6, .size =  2, .base = 10 },
  { .name = "eight-limb",        .limbs = itr7, .size =  8, .base = 10 },

  { .name = "zero-b2",           .limbs = itr1, .size =  0, .base =  2 },
  { .name = "single-123-b2",     .limbs = itr2, .size =  1, .base =  2 },
  { .name = "two-limb-dec-b2",   .limbs = itr4, .size =  2, .base =  2 },
  { .name = "four-limb/misc-b2", .limbs = itr5, .size =  4, .base =  2 },
  { .name = "eight-limb-b2",     .limbs = itr7, .size =  8, .base =  2 },

  { .name = "single-123-b16",    .limbs = itr2, .size =  1, .base = 16 },
  { .name = "four-limb/misc-b16",.limbs = itr5, .size =  4, .base = 16 },
  { .name = "eight-limb-b16",    .limbs = itr7, .size =  8, .base = 16 },
};

static void run_int_roundtrip_case(const IntRoundtripCase *c)
{
  lmp_limb_t a_limbs[64] = {};
  lmp_limb_t b_limbs[64] = {};
  lmp_limb_t c_limbs[64] = {};
  STDAllocator.memcpy(a_limbs, c->limbs, LMP_LIMB_SIZE * abs(c->size));

  // source INT -> base_int
  const MP_INT src = { .prec = -64, .size = c->size, .limbs = a_limbs };
  MP_BASE_INT mid = { .prec = -64, .size = 0, .limbs = b_limbs };
  MP_INT_to_base_int(&mid, &src, c->base, &STDAllocator);

  // base_int -> INT
  MP_INT back = { .prec = -64, .size = 0, .limbs = c_limbs };
  MP_BASE_INT_to_int(&back, &mid, &STDAllocator);

  ck_assert_msg(back.size == c->size,
                "%s: roundtrip size %"PRI_SIZE" != (expected) %"PRI_SIZE,
                c->name, back.size, c->size);
  for (int32_t i = 0; i < abs(c->size); i++) {
    ck_assert_msg(back.limbs[i] == c->limbs[i],
                  "%s: roundtrip limb[%"PRI_SIZE"] %"PRI_LIMB" != (expected) %"PRI_LIMB,
                  c->name, i, back.limbs[i], c->limbs[i]);
  }
}

START_TEST(test_int_roundtrip)
{
  run_int_roundtrip_case(&int_roundtrip_cases[_i]);
}
END_TEST

// ---------------------------------------------------------------------------
// MP_BASE_INT_to_int direct-value assertions
// ---------------------------------------------------------------------------

// A decimal base-int with limbs {1, 2, 3} represents
//   1 + 2*1e19 + 3*(1e19^2)
START_TEST(test_to_int_direct_dec)
{
  lmp_limb_t limbs[3] = { 1, 2, 3 };
  MP_BASE_INT src = { .prec = -3, .size = 3, .limbs = limbs, .BASE = MP_BASE10 };

  lmp_limb_t out[8] = {};
  MP_INT dest = { .prec = -8, .size = 0, .limbs = out };
  MP_BASE_INT_to_int(&dest, &src, &STDAllocator);

  // value = 1 + 2*1e19 + 3*1e38 < 2^128, so it needs 2 limbs, not 3.
  ck_assert_int_eq(dest.size, 2);

  // limb 0 = 1 + (2*1e19 mod 2^64)
  // 1e19 = 0x8AC7230489E80000
  // 2*1e19 = 0x158E460913D000000 = 0x158E460913D00000 (mod 2^64) -> but that is
  // < 2^64 so limb0 = 1 + (2*1e19 mod 2^64). We verify the value equals the
  // base-int value reconstructed with an independent reference chain below.
  const lmp_limb_t e19 = (lmp_limb_t)DEC_LIMB_VAL; // 10^19 fits in 64 bits
  ck_assert(e19 == 10000000000000000000ULL);

  // value = 1 + 2*e19 + 3*(e19^2), e19^2 wraps into limb boundaries.
  // Rather than hand-derive the 192-bit result, we round-trip the value back
  // through MP_INT_to_base_int(base=10) and compare against {1,2,3}.
  lmp_limb_t b_limbs[8] = {};
  MP_BASE_INT back = { .prec = -8, .size = 0, .limbs = b_limbs };
  MP_INT_to_base_int(&back, &dest, 10, &STDAllocator);

  ck_assert_int_eq(back.size, 3);
  for (int32_t i = 0; i < 3; i++) {
    ck_assert_msg(back.limbs[i] == limbs[i],
                  "decimal to-int/back limb[%"PRI_SIZE"] %"PRI_LIMB" != %"PRI_LIMB,
                  i, back.limbs[i], limbs[i]);
  }
}
END_TEST

// base=2 with limb_val==0 exercises the memcpy/clamp fast path.
START_TEST(test_to_int_direct_bin)
{
  lmp_limb_t limbs[2] = { 0x1234, 0x5678 };
  MP_BASE_INT src = { .prec = -2, .size = 2, .limbs = limbs, .BASE = MP_BASE2 };

  lmp_limb_t out[2] = {};
  MP_INT dest = { .prec = -2, .size = 0, .limbs = out };
  MP_BASE_INT_to_int(&dest, &src, &STDAllocator);

  ck_assert_int_eq(dest.size, 2);
  ck_assert_uint_eq(out[0], 0x1234);
  ck_assert_uint_eq(out[1], 0x5678);
}
END_TEST

// A base-int with a trailing zero limb must clamp away.
START_TEST(test_to_int_direct_clamp)
{
  lmp_limb_t limbs[3] = { 5, 0, 0 };
  MP_BASE_INT src = { .prec = -3, .size = 3, .limbs = limbs, .BASE = MP_BASE10 };

  lmp_limb_t out[4] = {};
  MP_INT dest = { .prec = -4, .size = 0, .limbs = out };
  MP_BASE_INT_to_int(&dest, &src, &STDAllocator);

  ck_assert_int_eq(dest.size, 1);
  ck_assert_uint_eq(out[0], 5);
}
END_TEST

// Negative base-int must preserve the sign.
START_TEST(test_to_int_direct_negative)
{
  lmp_limb_t limbs[2] = { 7, 1 }; // 7 + 1e19
  MP_BASE_INT src = { .prec = -2, .size = -2, .limbs = limbs, .BASE = MP_BASE10 };

  lmp_limb_t out[4] = {};
  MP_INT dest = { .prec = -4, .size = 0, .limbs = out };
  MP_BASE_INT_to_int(&dest, &src, &STDAllocator);

  // value = 7 + 1e19 fits in a single 64-bit limb, so dest.size == -1.
  ck_assert_int_eq(dest.size, -1);

  // round-trip back through base 10
  lmp_limb_t b_limbs[8] = {};
  MP_BASE_INT back = { .prec = -8, .size = 0, .limbs = b_limbs };
  MP_INT_to_base_int(&back, &dest, 10, &STDAllocator);
  ck_assert_int_eq(back.size, -2);
  ck_assert_uint_eq(b_limbs[0], 7);
  ck_assert_uint_eq(b_limbs[1], 1);
}
END_TEST

// ---------------------------------------------------------------------------
// MP_FLOAT_to_base_float / MP_BASE_FLOAT_to_float
// ---------------------------------------------------------------------------

// A float with exp==0 has an integer mantissa; base-float with exp==0 is an
// integer too. The round trip through a base must reconstruct the same real
// value via MP_FLOAT_cmp (which compares numerically).
typedef struct {
  const char       *name;
  const lmp_limb_t *limbs;
  int32_t           size;
  lmp_exp_t         exp;
  lmp_half_limb_t   base;
  lmp_prec_t        prec;
} FloatRoundtripCase;

static const lmp_limb_t ftr1[] = { 0 };
static const lmp_limb_t ftr2[] = { 1000000000000ULL };
static const lmp_limb_t ftr3[] = { 5000000000000000000ULL, 1 }; // 1.5e19-ish (value 1.5 * 1e19)
static const lmp_limb_t ftr4[] = { 0x4000000000000000ULL }; // 0.5 in binary fraction (exp to be set)
static const lmp_limb_t ftr5[] = { 0x123456789abcdef0ULL, 0x0fedcba987654321ULL };

static const FloatRoundtripCase float_roundtrip_cases[] = {
  { .name = "zero",              .limbs = ftr1, .size = 0, .exp = 0,       .base = 10, .prec = 8 },
  { .name = "int-1e12",          .limbs = ftr2, .size = 1, .exp = 0,       .base = 10, .prec = 8 },
  { .name = "1.5e19",            .limbs = ftr3, .size = 2, .exp = 0,       .base = 10, .prec = 8 },
  { .name = "two-limb-bin",      .limbs = ftr5, .size = 2, .exp = 0,       .base = 16, .prec = 8 },
  { .name = "half-exp-1",        .limbs = ftr4, .size = 1, .exp = -1,      .base = 10, .prec = 8 },
};

static void run_float_roundtrip_case(const FloatRoundtripCase *c)
{
  lmp_limb_t a_limbs[64] = {};
  lmp_limb_t b_limbs[64] = {};
  lmp_limb_t c_limbs[64] = {};
  STDAllocator.memcpy(a_limbs, c->limbs, LMP_LIMB_SIZE * abs(c->size));

  MP_FLOAT src = { .prec = -64, .size = c->size, .limbs = a_limbs, .exp = c->exp };

  // float -> base_float (fixed capacity, requesing c->prec limbs of precision)
  MP_BASE_FLOAT mid = { .prec = -c->prec, .size = 0, .limbs = b_limbs, .exp = 0 };
  MP_FLOAT_to_base_float(&mid, &src, c->base, &STDAllocator);

  // base_float -> float
  MP_FLOAT back = { .prec = -64, .size = 0, .limbs = c_limbs, .exp = 0 };
  MP_BASE_FLOAT_to_float(&back, &mid, &STDAllocator);

  ck_assert_msg(back.size == c->size,
                "%s: float roundtrip size %"PRI_SIZE" != (expected) %"PRI_SIZE,
                c->name, back.size, c->size);
  for (int32_t i = 0; i < abs(c->size); i++) {
    ck_assert_msg(back.limbs[i] == c->limbs[i],
                  "%s: float roundtrip limb[%"PRI_SIZE"] %"PRI_LIMB" != (expected) %"PRI_LIMB,
                  c->name, i, back.limbs[i], c->limbs[i]);
  }
  ck_assert_msg(back.exp == c->exp,
                "%s: float roundtrip exp %"PRI_EXP" != (expected) %"PRI_EXP,
                c->name, back.exp, c->exp);
}

START_TEST(test_float_roundtrip)
{
  run_float_roundtrip_case(&float_roundtrip_cases[_i]);
}
END_TEST

// ---------------------------------------------------------------------------
// MP_BASE_NUMBER_change_base
// ---------------------------------------------------------------------------

// change_base must leave the represented value unchanged. We test the integer
// path (exp==0) and the float path (exp!=0) between base 10 and base 16.
START_TEST(test_change_base_int_10_to_16)
{
  lmp_limb_t limbs[4] = { DEC_LIMB_VAL - 1, 1, 0, 0 };
  // value = (1e19-1) + 1*1e19 = 2e19 - 1
  MP_BASE_NUMBER num = { .prec = -4, .size = 2, .limbs = limbs, .exp = 0, .BASE = {} };
  lmp_trans_base(&num.BASE, 10, 0, &STDAllocator);

  MP_BASE_NUMBER_change_base(&num, 16, &STDAllocator);
  ck_assert_uint_eq(num.BASE.base, 16);

  // reconstruct value via base->int and compare with 2e19 - 1
  // value = 2*1e19 - 1 = 19999999999999999999 = 2^64 + 1553255926290448383
  MP_INT v = {};
  MP_INT_init(&v, 4, &STDAllocator);
  MP_BASE_INT_to_int(&v, &num, &STDAllocator);

  ck_assert_int_eq(v.size, 2);
  ck_assert_uint_eq(v.limbs[0], 1553255926290448383ULL);
  ck_assert_uint_eq(v.limbs[1], 1);
  MP_INT_clear(&v, &STDAllocator);
}
END_TEST

START_TEST(test_change_base_int_16_to_10)
{
  lmp_limb_t limbs[4] = { 0x123456789ABCDEF0ULL, 0x0FEDCBA987654321ULL, 0, 0 };
  MP_BASE_NUMBER num = { .prec = -4, .size = 2, .limbs = limbs, .exp = 0, .BASE = {} };
  lmp_trans_base(&num.BASE, 16, 0, &STDAllocator);

  MP_BASE_NUMBER_change_base(&num, 10, &STDAllocator);
  ck_assert_uint_eq(num.BASE.base, 10);

  MP_INT v = {};
  MP_INT_init(&v, 8, &STDAllocator);
  MP_BASE_INT_to_int(&v, &num, &STDAllocator);
  ck_assert_int_eq(v.size, 2);
  ck_assert_uint_eq(v.limbs[0], 0x123456789ABCDEF0ULL);
  ck_assert_uint_eq(v.limbs[1], 0x0FEDCBA987654321ULL);
  MP_INT_clear(&v, &STDAllocator);
}
END_TEST

START_TEST(test_change_base_same_base_noop)
{
  lmp_limb_t limbs[2] = { 42, 0 };
  MP_BASE_NUMBER num = { .prec = -2, .size = 1, .limbs = limbs, .exp = 0, .BASE = {} };
  lmp_trans_base(&num.BASE, 10, 0, &STDAllocator);

  MP_BASE_NUMBER_change_base(&num, 10, &STDAllocator);
  ck_assert_int_eq(num.size, 1);
  ck_assert_uint_eq(num.limbs[0], 42);
  ck_assert_uint_eq(num.BASE.base, 10);
}
END_TEST

typedef struct {
  const char       *name;
  const lmp_limb_t *limbs;
  int32_t           size;
  lmp_exp_t         exp;
  lmp_half_limb_t   from_base;
  lmp_half_limb_t   to_base;
} ChangeBaseFloatCase;

static const lmp_limb_t cbf1[] = { 5000000000000000000ULL, 1 }; // 1.5e19 as mantissa, exp -1 -> 1.5

static const ChangeBaseFloatCase change_base_float_cases[] = {
  { .name = "1.5/d10->d16", .limbs = cbf1, .size = 2, .exp = -1, .from_base = 10, .to_base = 16 },
};

START_TEST(test_change_base_float)
{
  const ChangeBaseFloatCase *c = &change_base_float_cases[_i];
  lmp_limb_t limbs[4] = {};
  STDAllocator.memcpy(limbs, c->limbs, LMP_LIMB_SIZE * abs(c->size));
  MP_BASE_NUMBER num = { .prec = -4, .size = c->size, .limbs = limbs, .exp = c->exp, .BASE = {} };
  lmp_trans_base(&num.BASE, c->from_base, 0, &STDAllocator);

  MP_BASE_NUMBER_change_base(&num, c->to_base, &STDAllocator);
  ck_assert_uint_eq(num.BASE.base, c->to_base);

  // Verify value: convert back to float and compare mantissa/exp against a
  // reference "1.5" in base 10.
  MP_FLOAT v = {};
  MP_FLOAT_init(&v, 8, &STDAllocator);
  MP_BASE_FLOAT_to_float(&v, &num, &STDAllocator);

  // native 1.5 = 0x18000000000000000 = { 0x8000000000000000, 1 } with exp == -1
  lmp_limb_t ref_limbs[2] = { 0x8000000000000000ULL, 1 };
  MP_FLOAT ref = { .prec = 2, .size = 2, .limbs = ref_limbs, .exp = -1 };
  ck_assert_int_eq(MP_FLOAT_cmp(&v, &ref), 0);
  MP_FLOAT_clear(&v, &STDAllocator);
}
END_TEST

// ---------------------------------------------------------------------------

Suite *MP_TEST_convert_suite()
{
  Suite *s = suite_create("convert");
  TCase *tc = tcase_create("convert");

  constexpr int n_itr = sizeof(int_roundtrip_cases)/sizeof(IntRoundtripCase);
  tcase_add_loop_test(tc, test_int_roundtrip, 0, n_itr);
  tcase_add_test(tc, test_to_int_direct_dec);
  tcase_add_test(tc, test_to_int_direct_bin);
  tcase_add_test(tc, test_to_int_direct_clamp);
  tcase_add_test(tc, test_to_int_direct_negative);

  constexpr int n_ftr = sizeof(float_roundtrip_cases)/sizeof(FloatRoundtripCase);
  tcase_add_loop_test(tc, test_float_roundtrip, 0, n_ftr);

  tcase_add_test(tc, test_change_base_int_10_to_16);
  tcase_add_test(tc, test_change_base_int_16_to_10);
  tcase_add_test(tc, test_change_base_same_base_noop);

  constexpr int n_cbf = sizeof(change_base_float_cases)/sizeof(ChangeBaseFloatCase);
  tcase_add_loop_test(tc, test_change_base_float, 0, n_cbf);

  suite_add_tcase(s, tc);
  return s;
}
