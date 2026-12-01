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
 * Filename: right_shift.c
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
  int32_t           shift;
  lmp_half_limb_t   base;
} IntShiftCase;


static void run_right_shift_case(const IntShiftCase *c)
{
  lmp_limb_t buf[64] = {};
  ck_assert((size_t)c->a_len + 2 <= sizeof(buf) / sizeof(buf[0]));
  memcpy(buf, c->a, LMP_LIMB_SIZE * (size_t)c->a_len);

  MP_BASE BASE = {};
  lmp_trans_base(&BASE, c->base, 0, &STDAllocator);
  MP_BASE_INT A = { .prec = -c->a_len, .size = c->a_len, .limbs = buf, .BASE = BASE };

  MP_BASE_INT_right_shift(&A, c->shift, &STDAllocator);
  MP_BASE_INT_clamp(&A);

  ck_assert_msg(abs(A.size) == c->e_len,
                "%s: result size %"PRI_SIZE" != %"PRI_SIZE"\n", c->name, A.size, c->e_len);
  for (int32_t i = 0; i < abs(c->e_len); i++) {
    ck_assert_msg(A.limbs[i] == c->e[i],
                  "%s: limb[%"PRI_SIZE"] %"PRI_LIMB" != %"PRI_LIMB"\n", c->name, i,
                  (lmp_limb_t)A.limbs[i],
                  (lmp_limb_t)c->e[i]);
  }
}

static const lmp_limb_t SRA1[] = { 10 };
static const lmp_limb_t SRE1[] = { 1 };

static const lmp_limb_t SRA2[] = { 0, 1 };
static const lmp_limb_t SRE2[] = { (uint64_t)1e18 };

static const lmp_limb_t SRA3[] = { 3, 1 };
static const lmp_limb_t SRE3[] = { 1 };


static const lmp_limb_t SRA4[] = { 0, 2 };
static const lmp_limb_t SRE4[] = { 2 };

static const lmp_limb_t SRA5[] = { 1, DEC_LIMB_MAX };
static const lmp_limb_t SRE5[] = { (uint64_t)9e18,
                                   DEC_LIMB_MAX / 10 };

static const lmp_limb_t SRA6[] = { 5 };
static const lmp_limb_t SRE6[] = { 0 };

static const IntShiftCase right_cases[] = {
  { .name = "right1_bit",         .a = SRA1, .e = SRE1, .a_len = 1, .e_len = 1, .shift =   1, .base = 10 },
  { .name = "right2_carry",       .a = SRA2, .e = SRE2, .a_len = 2, .e_len = 1, .shift =   1, .base = 10 },
  { .name = "right3_limb_align",  .a = SRA3, .e = SRE3, .a_len = 2, .e_len = 1, .shift =  19, .base = 10 },
  { .name = "right4_limb_align2", .a = SRA4, .e = SRE4, .a_len = 2, .e_len = 1, .shift =  19, .base = 10 },
  { .name = "right5_cross",       .a = SRA5, .e = SRE5, .a_len = 2, .e_len = 2, .shift =   1, .base = 10 },
  { .name = "right6_all_out",     .a = SRA6, .e = SRE6, .a_len = 1, .e_len = 0, .shift = 100, .base = 10 },
};

START_TEST(test_right_shift)
{
  run_right_shift_case(&right_cases[_i]);
}
END_TEST

Suite *MP_TEST_base_int_right_shift_suite()
{
  Suite *s = suite_create("right_shift");
  TCase *tc = tcase_create("right_shift");

  constexpr int n = sizeof(right_cases)/sizeof(IntShiftCase);
  tcase_add_loop_test(tc, test_right_shift, 0, n);

  suite_add_tcase(s, tc);
  return s;
}
