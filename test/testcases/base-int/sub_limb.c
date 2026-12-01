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
 * Filename: abs_sub_limb.c
 * Creator: Yaokai Liu
 * Create Date: 2026-10-17
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#include "test.h"
#include <allocator.h>

#include "arith/limb.h"
#include "arith/mp-base-number.h"

extern void MP_INT_abs_sub_limb(MP_INT *dest, const MP_INT *op, lmp_limb_t val, const Allocator *allocator);


typedef struct {
  const char       *name;
  const lmp_limb_t *a;
  const lmp_limb_t *e;
  int32_t           a_len;
  int32_t           e_len;
  uint64_t          val;
  lmp_half_limb_t   base;
} IntSubLimbCase;

static void run_sub_limb_case(const IntSubLimbCase *c)
{
  lmp_limb_t dest_limbs[64] = {};
  ck_assert((size_t)c->a_len + 2 <= sizeof(dest_limbs) / sizeof(dest_limbs[0]));
  MP_BASE BASE = {};
  lmp_trans_base(&BASE, c->base, 0, &STDAllocator);

  MP_BASE_INT A    = { .prec = -c->a_len, .size = c->a_len, .limbs = (lmp_limb_t *)c->a, .BASE = BASE };
  MP_BASE_INT DEST = { .prec = -(int32_t)(sizeof(dest_limbs) / LMP_LIMB_SIZE) , .size = 0, .limbs = dest_limbs, .BASE = BASE };

  MP_BASE_INT_sub_limb(&DEST, &A, c->val, &STDAllocator);

  ck_assert_msg(DEST.size == c->e_len,
                "%s: result size %"PRI_SIZE" != %"PRI_SIZE"\n", c->name, DEST.size, c->e_len);
  for (int32_t i = 0; i < abs(c->e_len); i++) {
    ck_assert_msg(DEST.limbs[i] == c->e[i],
                  "%s: limb[%"PRI_SIZE"] %"PRI_LIMB" != %"PRI_LIMB"\n", c->name, i,
                  (lmp_limb_t)DEST.limbs[i],
                  (lmp_limb_t)c->e[i]);
  }
}

static const lmp_limb_t SA1[] = { 2 };
static const lmp_limb_t SE1[] = { 1 };

static const lmp_limb_t SA2[] = { 2234 };
static const lmp_limb_t SE2[] = { 1234 };

static const lmp_limb_t SA3[] = { 0, 1 };
static const lmp_limb_t SE3[] = { DEC_LIMB_MAX };

static const lmp_limb_t SA4[] = { 3, 3 };
static const lmp_limb_t SE4[] = { 2, 3 };

static const lmp_limb_t SA5[] = { DEC_LIMB_MAX, 1 };
static const lmp_limb_t SE5[] = { DEC_LIMB_MAX - 1, 1 };

static const lmp_limb_t SA6[] = { 1 };
static const lmp_limb_t SE6[] = { 0 };

static const lmp_limb_t SA7[] = { 5, 6 };
static const lmp_limb_t SE7[] = { 5, 6 };

static const lmp_limb_t SA8[] = { 0 };
static const lmp_limb_t SE8[] = { 0 };

static const lmp_limb_t SA9[] = { 0, 0, 1 };
static const lmp_limb_t SE9[] = { DEC_LIMB_MAX,
                                  DEC_LIMB_MAX };

static const lmp_limb_t SA10[] = { DEC_LIMB_MAX,
                                   DEC_LIMB_MAX,
                                   DEC_LIMB_MAX };
static const lmp_limb_t SE10[] = { DEC_LIMB_MAX - 1,
                                   DEC_LIMB_MAX,
                                   DEC_LIMB_MAX };

static const lmp_limb_t SA11[] = { (1ULL * 10086) };
static const lmp_limb_t SE11[] = { 1 };

static const lmp_limb_t SA12[] = { 0, 5 };
static const lmp_limb_t SE12[] = { DEC_LIMB_MAX - 1, 4 };

static const lmp_limb_t SA13[] = { 1000 };
static const lmp_limb_t SE13[] = { 234 };

static const lmp_limb_t SA14[] = { 0 };
static const lmp_limb_t SE14[] = { 234 };

static const IntSubLimbCase abs_sub_limb_cases[] = {
  { .name = "sub1_simple",           .a = SA1,  .e = SE1,  .a_len =  1, .e_len =  1, .val = 1, .base = 10 },
  { .name = "sub2_no_borrow",        .a = SA2,  .e = SE2,  .a_len =  1, .e_len =  1, .val = 1000, .base = 10 },
  { .name = "sub3_borrow",           .a = SA3,  .e = SE3,  .a_len =  2, .e_len =  1, .val = 1, .base = 10 },
  { .name = "sub4_multi",            .a = SA4,  .e = SE4,  .a_len =  2, .e_len =  2, .val = 1, .base = 10 },
  { .name = "sub5_hi_no_borrow",     .a = SA5,  .e = SE5,  .a_len =  2, .e_len =  2, .val = 1, .base = 10 },
  { .name = "sub6_zero_result",      .a = SA6,  .e = SE6,  .a_len =  1, .e_len =  0, .val = 1, .base = 10 },
  { .name = "sub7_zero_val",         .a = SA7,  .e = SE7,  .a_len =  2, .e_len =  2, .val = 0, .base = 10 },
  { .name = "sub8_zero_size",        .a = SA8,  .e = SE8,  .a_len =  0, .e_len =  0, .val = 0, .base = 10 },
  { .name = "sub9_borrow_chain",     .a = SA9,  .e = SE9,  .a_len =  3, .e_len =  2, .val = 1, .base = 10 },
  { .name = "sub10_all_ff",          .a = SA10, .e = SE10, .a_len =  3, .e_len =  3, .val = 1, .base = 10 },
  { .name = "sub11_to_zero",         .a = SA11, .e = SE11, .a_len =  1, .e_len = -1, .val = (1ULL * 10086) + 1, .base = 10 },
  { .name = "sub12_offset_borrow",   .a = SA12, .e = SE12, .a_len =  2, .e_len =  2, .val = 2, .base = 10 },
  { .name = "sub13_one_limb_borrow", .a = SA13, .e = SE13, .a_len =  1, .e_len = -1, .val = 1234, .base = 10 },
  { .name = "sub13_zero_sub",        .a = SA14, .e = SE14, .a_len =  0, .e_len = -1, .val = 234, .base = 10 },
};


START_TEST(test_abs_sub_limb)
{
  run_sub_limb_case(&abs_sub_limb_cases[_i]);
}
END_TEST

START_TEST(test_MP_BASE_INT_0) {
  lmp_limb_t limbs[2] = {3};
  MP_BASE BASE = {};
  lmp_trans_base(&BASE, 10, 0, &STDAllocator);
  MP_BASE_INT num = {.prec = -2, .size = 1, .limbs = limbs, .BASE = BASE};
  MP_BASE_INT_abs_sub_limb(&num, &num, 2, &STDAllocator);
  ck_assert_int_eq(num.size,  1);
  ck_assert_uint_eq(limbs[0], 1);
  MP_BASE_INT_abs_sub_limb(&num, &num, 2, &STDAllocator);
  ck_assert_int_eq(num.size, -1);
  ck_assert_uint_eq(limbs[0], 1);
}
END_TEST

START_TEST(test_MP_BASE_INT_1) {
  lmp_limb_t limbs[2] = {2};
  MP_BASE BASE = {};
  lmp_trans_base(&BASE, 10, 0, &STDAllocator);
  MP_BASE_INT num = {.prec = -2, .size = 1, .limbs = limbs, .BASE = BASE};
  MP_BASE_INT_abs_sub_limb(&num, &num, 2, &STDAllocator);
  ck_assert_int_eq(num.size, 0);
  MP_BASE_INT_abs_sub_limb(&num, &num, 2, &STDAllocator);
  ck_assert_int_eq(num.size, -1);
  ck_assert_uint_eq(limbs[0], 2);
}
END_TEST


Suite *MP_TEST_base_int_abs_sub_limb_suite()
{
  Suite *s = suite_create("abs_sub_limb");
  TCase *tc = tcase_create("abs_sub_limb");

  constexpr int n = sizeof(abs_sub_limb_cases)/sizeof(IntSubLimbCase);
  tcase_add_loop_test(tc, test_abs_sub_limb, 0, n);
  tcase_add_test(tc, test_MP_BASE_INT_0);
  tcase_add_test(tc, test_MP_BASE_INT_1);

  suite_add_tcase(s, tc);
  return s;
}
