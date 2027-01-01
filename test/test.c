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
 * Module Name: test
 * Filename: test.c
 * Creator: Yaokai Liu
 * Create Date: 2026-10-17
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#include <LMP/lmp.h>
#include <check.h>
#include "testcases/test.h"
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

int main()
{
  SRunner *sr = srunner_create(nullptr);
  srunner_add_suite(sr, MP_TEST_int_add_suite());
  srunner_add_suite(sr, MP_TEST_int_sub_suite());
  srunner_add_suite(sr, MP_TEST_int_left_shift_suite());
  srunner_add_suite(sr, MP_TEST_int_right_shift_suite());
  srunner_add_suite(sr, MP_TEST_int_abs_mul_limb_suite());
  srunner_add_suite(sr, MP_TEST_int_abs_add_limb_suite());
  srunner_add_suite(sr, MP_TEST_int_abs_sub_limb_suite());
  srunner_add_suite(sr, MP_TEST_int_abs_mul_suite());
  srunner_add_suite(sr, MP_TEST_int_misc_suite());
  srunner_add_suite(sr, MP_TEST_int_cmp_suite());
  srunner_add_suite(sr, MP_TEST_int_abs_divmod_suite());

  srunner_add_suite(sr, MP_TEST_float_cmp_suite());
  srunner_add_suite(sr, MP_TEST_float_add_suite());
  srunner_add_suite(sr, MP_TEST_float_sub_suite());
  srunner_add_suite(sr, MP_TEST_float_mul_suite());
  srunner_add_suite(sr, MP_TEST_float_divmod_suite());
  srunner_add_suite(sr, MP_TEST_float_misc_suite());
  srunner_add_suite(sr, MP_TEST_float_mul_base_exp_suite());

  srunner_add_suite(sr, MP_TEST_base_int_add_suite());
  srunner_add_suite(sr, MP_TEST_base_int_sub_suite());
  srunner_add_suite(sr, MP_TEST_base_int_left_shift_suite());
  srunner_add_suite(sr, MP_TEST_base_int_right_shift_suite());
  srunner_add_suite(sr, MP_TEST_base_int_abs_mul_limb_suite());
  srunner_add_suite(sr, MP_TEST_base_int_abs_add_limb_suite());
  srunner_add_suite(sr, MP_TEST_base_int_abs_sub_limb_suite());
  srunner_add_suite(sr, MP_TEST_base_int_abs_mul_suite());
  srunner_add_suite(sr, MP_TEST_base_int_misc_suite());
  srunner_add_suite(sr, MP_TEST_base_int_cmp_suite());
  srunner_add_suite(sr, MP_TEST_base_int_abs_divmod_suite());

  srunner_add_suite(sr, MP_TEST_base_float_add_suite());
  srunner_add_suite(sr, MP_TEST_base_float_sub_suite());
  srunner_add_suite(sr, MP_TEST_base_float_mul_suite());
  srunner_add_suite(sr, MP_TEST_base_float_divmod_suite());
  srunner_add_suite(sr, MP_TEST_base_float_misc_suite());
  srunner_add_suite(sr, MP_TEST_base_float_mul_base_exp_suite());

  srunner_add_suite(sr, parse_suite());
  srunner_add_suite(sr, print_suite());

  srunner_add_suite(sr, ieee754_suite());
  srunner_add_suite(sr, c_int_suite());

  srunner_add_suite(sr, MP_TEST_convert_suite());

  srunner_set_fork_status(sr, CK_NOFORK);
  srunner_run_all(sr, CK_NORMAL);

  const int failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
