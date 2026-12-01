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
 * Filename: divmod.c
 * Creator: Yaokai Liu
 * Create Date: 2026-10-18
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#include "test.h"
#include <allocator.h>

#include "arith/limb.h"


typedef struct {
  const char       *name;
  const lmp_limb_t *a;
  const lmp_limb_t *b;
  const lmp_limb_t *eq;
  const lmp_limb_t *er;
  int32_t           a_len;
  int32_t           b_len;
  int32_t           eq_len;
  int32_t           er_len;
  lmp_half_limb_t   base;
} IntDivmodCase;

static void run_abs_divmod_case(const IntDivmodCase *c)
{
  lmp_limb_t a_limbs[64] = {};
  lmp_limb_t b_limbs[64] = {};
  lmp_limb_t q_limbs[64] = {};
  STDAllocator.memcpy(a_limbs, c->a, LMP_LIMB_SIZE * abs(c->a_len));
  STDAllocator.memcpy(b_limbs, c->b, LMP_LIMB_SIZE * abs(c->b_len));

  MP_BASE BASE = {};
  lmp_trans_base(&BASE, c->base, 0, &STDAllocator);

  MP_BASE_INT A = { .prec = -c->a_len, .size = c->a_len, .limbs = a_limbs, .BASE = BASE };
  MP_BASE_INT B = { .prec = -c->b_len, .size = c->b_len, .limbs = b_limbs, .BASE = BASE };
  MP_BASE_INT Q = { .prec = -(int32_t)(sizeof(q_limbs) / LMP_LIMB_SIZE), .size = 0, .limbs = q_limbs, .BASE = BASE };

  MP_BASE_INT_divmod(&A, &B, &Q, &STDAllocator);

  ck_assert_msg(Q.size == c->eq_len,
                "%s: quotient size %"PRI_SIZE" != (expected) %"PRI_SIZE"\n", c->name, Q.size, c->eq_len);
  for (int32_t i = 0; i < abs(c->eq_len); i++) {
    ck_assert_msg(Q.limbs[i] == c->eq[i],
                  "%s: quotient limb[%"PRI_SIZE"] %"PRI_LIMB" != (expected) %"PRI_LIMB"\n", c->name, i, Q.limbs[i], c->eq[i]);
  }
  ck_assert_msg(A.size == c->er_len,
                "%s: remainder size %"PRI_SIZE" != (expected) %"PRI_SIZE"\n", c->name, A.size, c->er_len);
  for (int32_t i = 0; i < abs(c->er_len); i++) {
    ck_assert_msg(A.limbs[i] == c->er[i],
                  "%s: quotient limb[%"PRI_SIZE"] %"PRI_LIMB" != (expected) %"PRI_LIMB"\n", c->name, i, A.limbs[i], c->er[i]);
  }
}

static const lmp_limb_t a1[] = { 7 };
static const lmp_limb_t b1[] = { 3 };
static const lmp_limb_t q1[] = { 2 };
static const lmp_limb_t r1[] = { 1 };

static const lmp_limb_t a2[] = { 5 };
static const lmp_limb_t b2[] = { 9 };
static const lmp_limb_t q2[] = { 0 };
static const lmp_limb_t r2[] = { 5 };

static const lmp_limb_t a3[] = { DEC_LIMB_MAX, 1 };
static const lmp_limb_t b3[] = { DEC_LIMB_MAX };
static const lmp_limb_t q3[] = { 2 };
static const lmp_limb_t r3[] = { 1 };

static const lmp_limb_t a4[] = { 1111111111111111ULL,
                                 2222222222222222ULL,
                                 3333333333333333ULL,
                                 4444444444444444ULL };
static const lmp_limb_t b4[] = { 5555555555555555ULL,
                                 6666666666666666ULL,
                                 7777777777777777ULL,
                                 8888888888888888ULL };
static const lmp_limb_t q4[] = { 0 };
static const lmp_limb_t r4[] = { 1111111111111111ULL,
                                 2222222222222222ULL,
                                 3333333333333333ULL,
                                 4444444444444444ULL };


static const lmp_limb_t a5[] = { DEC_LIMB_MAX,
                                 DEC_LIMB_MAX,
                                 DEC_LIMB_MAX,
                                 DEC_LIMB_MAX };
static const lmp_limb_t b5[] = { 2 };
static const lmp_limb_t q5[] = { DEC_LIMB_MAX,
                                 DEC_LIMB_MAX,
                                 DEC_LIMB_MAX,
                                 (uint64_t)5e18 - 1 };
static const lmp_limb_t r5[] = { 1 };

static const lmp_limb_t a6[] = { 1,0, 0, (uint64_t)1e18 };
static const lmp_limb_t b6[] = { 0, 0, 0, (uint64_t)1e18 };
static const lmp_limb_t q6[] = { 1 };
static const lmp_limb_t r6[] = { 1 };

static const lmp_limb_t a7[] = { 0 };
static const lmp_limb_t b7[] = { 0, 0, 0, (uint64_t)1e18 };
static const lmp_limb_t q7[] = { 0 };
static const lmp_limb_t r7[] = { 0 };

static const lmp_limb_t a8[] = { 0,0,0, (uint64_t)1e18 };
static const lmp_limb_t b8[] = { 0, 0, 0, (uint64_t)1e18 };
static const lmp_limb_t q8[] = { 1 };
static const lmp_limb_t r8[] = { 0 };

static const lmp_limb_t a9[] = { 2, 0, 0, (uint64_t)3e15 };
static const lmp_limb_t b9[] = { 3 };
static const lmp_limb_t q9[] = { 0, 0, 0, (uint64_t)1e15,};
static const lmp_limb_t r9[] = { 2 };

static const lmp_limb_t a21[] = { 7 };
static const lmp_limb_t b21[] = { 3 };
static const lmp_limb_t q21[] = { 3 };
static const lmp_limb_t r21[] = { 2 };

static const lmp_limb_t a22[] = { 0, 0, 0, 0, 1 };
static const lmp_limb_t b22[] = { 1, 0, 0, 1 };
static const lmp_limb_t q22[] = { DEC_LIMB_MAX };
static const lmp_limb_t r22[] = { 1, DEC_LIMB_MAX, DEC_LIMB_MAX };

static const lmp_limb_t a23[] = { 1, 0, 1, 1, 0, 1 };
static const lmp_limb_t b23[] = { 1, 0, 1 };
static const lmp_limb_t q23[] = { 1, 0, 0, 1 };
static const lmp_limb_t r23[] = { 0 };


static const IntDivmodCase abs_divmod_cases[] = {
  { .name = "7/3",                     .a = a1,   .b = b1,  .eq = q1,  .er = r1,  .a_len = 1, .b_len = 1, .eq_len = 1, .er_len = 1, .base = 10 },
  { .name = "5/9",                     .a = a2,   .b = b2,  .eq = q2,  .er = r2,  .a_len = 1, .b_len = 1, .eq_len = 0, .er_len = 1, .base = 10 },
  { .name = "(1e19*1+...)/...",        .a = a3,   .b = b3,  .eq = q3,  .er = r3,  .a_len = 2, .b_len = 1, .eq_len = 1, .er_len = 1, .base = 10 },
  { .name = "4limb a<b",               .a = a4,   .b = b4,  .eq = q4,  .er = r4,  .a_len = 4, .b_len = 4, .eq_len = 0, .er_len = 4, .base = 10 },
  { .name = "4limb/1limb (1e76-1)/10", .a = a5,   .b = b5,  .eq = q5,  .er = r5,  .a_len = 4, .b_len = 1, .eq_len = 4, .er_len = 1, .base = 10 },
  { .name = "a=b+1",                   .a = a6,   .b = b6,  .eq = q6,  .er = r6,  .a_len = 4, .b_len = 4, .eq_len = 1, .er_len = 1, .base = 10 },
  { .name = "a=0",                     .a = a7,   .b = b7,  .eq = q7,  .er = r7,  .a_len = 0, .b_len = 4, .eq_len = 0, .er_len = 0, .base = 10 },
  { .name = "a=b",                     .a = a8,   .b = b8,  .eq = q8,  .er = r8,  .a_len = 4, .b_len = 4, .eq_len = 1, .er_len = 0, .base = 10 },
  { .name = "a=b * 2^319 + 2",         .a = a9,   .b = b9,  .eq = q9,  .er = r9,  .a_len = 4, .b_len = 1, .eq_len = 4, .er_len = 1, .base = 10 },

  { .name = "negative",             .a = a21, .b = b21, .eq = q21, .er = r21, .a_len =  1, .b_len = -1, .eq_len = -1, .er_len = -1, .base = 10 },
  { .name = "quotient_hat_larger",  .a = a22, .b = b22, .eq = q22, .er = r22, .a_len =  5, .b_len =  4, .eq_len =  1, .er_len =  3, .base = 10 },
  { .name = "remainder_zero",       .a = a23, .b = b23, .eq = q23, .er = r23, .a_len = -6, .b_len =  3, .eq_len = -4, .er_len =  0, .base = 10 },
};

START_TEST(test_abs_divmod)
{
  run_abs_divmod_case(&abs_divmod_cases[_i]);
}
END_TEST

Suite *MP_TEST_base_int_abs_divmod_suite()
{
  Suite *s = suite_create("abs_divmod");
  TCase *tc = tcase_create("abs_divmod");

  constexpr int n = sizeof(abs_divmod_cases)/sizeof(IntDivmodCase);
  tcase_add_loop_test(tc, test_abs_divmod, 0, n);

  suite_add_tcase(s, tc);
  return s;
}
