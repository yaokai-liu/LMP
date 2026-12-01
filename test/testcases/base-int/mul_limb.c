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
 * Module Name: test/testcases/int
 * Filename: abs_mul_limb.c
 * Creator: Yaokai Liu
 * Create Date: 2026-10-17
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#include "test.h"
#include <allocator.h>

#include "arith/limb.h"

typedef struct {
  const char       *name;
  const lmp_limb_t *a;
  const lmp_limb_t *e;
  int32_t           a_len;
  int32_t           e_len;
  uint64_t          val;
  lmp_half_limb_t   base;
} IntMulLimbCase;

static void run_mul_limb_case(const IntMulLimbCase *c)
{
  lmp_limb_t dest_limbs[64] = {};
  ck_assert((size_t)c->a_len + 2 <= sizeof(dest_limbs) / sizeof(dest_limbs[0]));

  MP_BASE BASE = {};
  lmp_trans_base(&BASE, c->base, 0, &STDAllocator);

  MP_BASE_INT A    = { .prec = -c->a_len, .size = c->a_len, .limbs = (lmp_limb_t *)c->a, .BASE = BASE };
  MP_BASE_INT DEST = { .prec = -(int32_t)(sizeof(dest_limbs) / LMP_LIMB_SIZE) , .size = 0, .limbs = dest_limbs, .BASE = BASE };

  MP_BASE_INT_mul_limb(&DEST, &A, c->val, &STDAllocator);
  MP_BASE_INT_clamp(&DEST);

  ck_assert_msg(DEST.size == c->e_len,
                "%s: result size %"PRI_SIZE" != %"PRI_SIZE"\n", c->name, DEST.size, c->e_len);
  for (int32_t i = 0; i < abs(c->e_len); i++) {
    ck_assert_msg(DEST.limbs[i] == c->e[i],
                  "%s: limb[%"PRI_SIZE"] %"PRI_LIMB" != %"PRI_LIMB"\n", c->name, i,
                  (lmp_limb_t)DEST.limbs[i],
                  (lmp_limb_t)c->e[i]);
  }
}

static const lmp_limb_t MA1[] = { 1 };
static const lmp_limb_t ME1[] = { 1 };

static const lmp_limb_t MA2[] = { 1234 };
static const lmp_limb_t ME2[] = { 1234000 };

static const lmp_limb_t MA3[] = { DEC_LIMB_MAX };
static const lmp_limb_t ME3[] = { DEC_LIMB_MAX - 9, 9 };

static const lmp_limb_t MA4[] = { 2, 3 };
static const lmp_limb_t ME4[] = { 4, 6 };

static const lmp_limb_t MA5[] = { DEC_LIMB_MAX, 1 };
static const lmp_limb_t ME5[] = { DEC_LIMB_MAX - 1, 3 };

static const lmp_limb_t MA6[] = { 123, 456 };
static const lmp_limb_t ME6[] = { 0 };

static const lmp_limb_t MA7[] = { 0 };
static const lmp_limb_t ME7[] = { 0 };

static const lmp_limb_t MA8[] = { DEC_LIMB_MAX,
                                  DEC_LIMB_MAX };
static const lmp_limb_t ME8[] = { DEC_LIMB_MAX - 1,
                                  DEC_LIMB_MAX, 1 };

static const lmp_limb_t MA9[] = { 7 };
static const lmp_limb_t ME9[] = { 21 };

static const lmp_limb_t MA10[] = { 2 };
static const lmp_limb_t ME10[] = { DEC_LIMB_MAX - 1, 1 };

static const lmp_limb_t MA11[] = { 2, 1 };
static const lmp_limb_t ME11[] = { DEC_LIMB_MAX - 1, 0, 1 };

static const IntMulLimbCase abs_mul_limb_cases[] = {
  { .name = "mul1_simple",      .a = MA1,  .e = ME1,  .a_len = 1, .e_len = 1, .val = 1, .base = 10 },
  { .name = "mul2_no_carry",    .a = MA2,  .e = ME2,  .a_len = 1, .e_len = 1, .val = 1000, .base = 10 },
  { .name = "mul3_carry",       .a = MA3,  .e = ME3,  .a_len = 1, .e_len = 2, .val = 10, .base = 10 },
  { .name = "mul4_multi",       .a = MA4,  .e = ME4,  .a_len = 2, .e_len = 2, .val = 2, .base = 10 },
  { .name = "mul5_multi_carry", .a = MA5,  .e = ME5,  .a_len = 2, .e_len = 2, .val = 2, .base = 10 },
  { .name = "mul6_zero_val",    .a = MA6,  .e = ME6,  .a_len = 2, .e_len = 0, .val = 0, .base = 10 },
  { .name = "mul7_zero_size",   .a = MA7,  .e = ME7,  .a_len = 0, .e_len = 0, .val = 12345, .base = 10 },
  { .name = "mul8_all_ff",      .a = MA8,  .e = ME8,  .a_len = 2, .e_len = 3, .val = 2, .base = 10 },
  { .name = "mul9_simple2",     .a = MA9,  .e = ME9,  .a_len = 1, .e_len = 1, .val = 3, .base = 10 },
  { .name = "mul10_big_val",    .a = MA10, .e = ME10, .a_len = 1, .e_len = 2, .val = DEC_LIMB_MAX, .base = 10 },
  { .name = "mul11_carry_mid",  .a = MA11, .e = ME11, .a_len = 2, .e_len = 3, .val = DEC_LIMB_MAX, .base = 10 },
};

START_TEST(test_abs_mul_limb)
{
  run_mul_limb_case(&abs_mul_limb_cases[_i]);
}
END_TEST

Suite *MP_TEST_base_int_abs_mul_limb_suite()
{
  Suite *s = suite_create("abs_mul_limb");
  TCase *tc = tcase_create("abs_mul_limb");

  constexpr int n = sizeof(abs_mul_limb_cases)/sizeof(IntMulLimbCase);
  tcase_add_loop_test(tc, test_abs_mul_limb, 0, n);

  suite_add_tcase(s, tc);
  return s;
}
