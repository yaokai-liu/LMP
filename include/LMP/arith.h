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
 * Filename: arith.h
 * Creator: Yaokai Liu
 * Create Date: 2026-10-14
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef LMP_ARITH_H
#define LMP_ARITH_H
#include <LMP/lmp.h>

/**
 * @brief Shift `op` left by `width` bits.
 * @note Always assume `abs(op->prec)` is large enough.
 */
_SHARED_API void MP_INT_left_shift(MP_INT *op, int32_t width, const Allocator *allocator);
/**
 * @brief Shift `op` right by `width` bits.
 * @note Always assume `abs(op->prec)` is large enough.
 */
_SHARED_API void MP_INT_right_shift(MP_INT *op, int32_t width, const Allocator *);
/**
 * @brief Multiply `op` by `LMP_LIMB_VAL^exp` (i.e. shift the exponent by `exp` limbs).
 * @note Always assume `abs(op->prec)` is large enough.
 */
_SHARED_API void MP_FLOAT_mul_base_exp(MP_FLOAT *op, lmp_exp_t exp, const Allocator *allocator);

/**
 * @brief Multiply an integer by a single limb.
 * @note Allows `dest == op`.
 */
_SHARED_API void MP_INT_mul_limb(MP_INT *dest, const MP_INT *op, lmp_limb_t val, const Allocator *allocator);
/**
 * @brief Add a single limb to an integer.
 * @note Allows `dest == op`.
 */
_SHARED_API void MP_INT_add_limb(MP_INT *dest, const MP_INT *op, lmp_limb_t val, const Allocator *allocator);
/**
 * @brief Subtract a single limb from an integer.
 * @note Allows `dest == op`.
 */
_SHARED_API void MP_INT_sub_limb(MP_INT *dest, const MP_INT *op, lmp_limb_t val, const Allocator *allocator);
/**
 * @brief Multiply two integers.
 * @note Allows `op1 == op2`; always assume `abs(rop->prec)` is large enough.
 */
_SHARED_API void MP_INT_mul(MP_INT *restrict rop, const MP_INT *op1, const MP_INT *op2, const Allocator *allocator);
/**
 * @brief Add two integers.
 * @note Allows `rop == op1` or `rop == op2`; always assume `abs(rop->prec)` is large enough.
 */
_SHARED_API void MP_INT_add(MP_INT *rop, const MP_INT *op1, const MP_INT * op2, const Allocator *allocator);
/**
 * @brief Subtract two integers.
 * @note Allows `rop == op1`; always assume `abs(rop->prec)` is large enough.
 */
_SHARED_API void MP_INT_sub(MP_INT *rop, const MP_INT *op1, const MP_INT * restrict op2, const Allocator *allocator);
/**
 * @brief Divide two integers, producing a quotient and leaving the remainder in `dividend`.
 *
 * The `dividend` operand receives the remainder on return; `quotient` receives
 * the quotient.
 *
 * @note Always assume `abs(quotient->prec)` is large enough.
 */
_SHARED_API void MP_INT_divmod(MP_INT *restrict dividend,const MP_INT *restrict divisor,
                   MP_INT *restrict quotient, const Allocator *allocator);

/**
 * @brief Multiply two floats.
 *
 * The mantissa is not truncated; the result may need reallocating.
 *
 * @note Allows `op1 == op2`; always assume `abs(rop->prec)` is large enough.
 * @note The result `rop` is tidied.
 */
_SHARED_API void MP_FLOAT_mul(MP_FLOAT *restrict rop, const MP_FLOAT *op1, const MP_FLOAT *op2, const Allocator *allocator);
/**
 * @brief Add two floats.
 * @note No truncating; allows `rop == op1` or `rop == op2`; always assume `abs(rop->prec)` is large enough; the result is tidied.
 */
_SHARED_API void MP_FLOAT_add(MP_FLOAT *rop, const MP_FLOAT *op1, const MP_FLOAT * op2, const Allocator *allocator);
/**
 * @brief Subtract two floats.
 * @note No truncating; allows `rop == op1`; always assume `abs(rop->prec)` is large enough; the result is tidied.
 */
_SHARED_API void MP_FLOAT_sub(MP_FLOAT *rop, const MP_FLOAT *op1, const MP_FLOAT * restrict op2, const Allocator *allocator);
/**
 * @brief Divide two floats, producing a quotient and leaving the remainder in `dividend`.
 *
 * The `dividend` operand receives the remainder on return; `quotient` receives
 * the quotient.
 *
 * The precision follows `quotient->prec` and does not change `quotient->prec`.
 *
 * @par Special-value rules
 * If the divisor is `MP_NUMBER_ZERO` or `MP_NUMBER_NAN`, the quotient is
 * `MP_NUMBER_NAN`. If the quotient is `MP_NUMBER_NAN`, the remainder is
 * exactly `dividend` (unchanged). In the rules below `(* )` denotes any number
 * (special or normal) and `(@)` denotes a normal number or INF/INS (but not the
 * special number itself):
 *
 * | operation        | quotient | remainder |
 * |------------------|----------|-----------|
 * | NAN / (@)        | NAN      | NAN       |
 * | (*) / NAN        | NAN      | (*)       |
 * | ZERO / (@)       | ZERO     | ZERO      |
 * | (*) / ZERO       | NAN      | (*)       |
 * | INF / INF        | NAN      | INF       |
 * | INS / INS        | NAN      | INS       |
 * | INF / (@)        | INF      | ZERO      |
 * | INS / (@)        | ZERO     | INS       |
 * | (@) / INF        | ZERO     | (@)       |
 * | (@) / INS        | INF      | ZERO      |
 *
 * If the quotient is NAN, the remainder's sign follows the dividend.
 *
 * @note The result remainder and quotient are tidied.
 */
_SHARED_API void MP_FLOAT_divmod(MP_FLOAT *restrict dividend,const MP_FLOAT *restrict divisor,
                                 MP_FLOAT *restrict quotient, const Allocator *allocator);

/**
 * @brief Shift a base integer left by `width` digits.
 * @note Always assume `abs(op->prec)` is large enough.
 */
_SHARED_API void MP_BASE_INT_left_shift(MP_BASE_NUMBER *mp_val, uint32_t width, const Allocator *allocator);
/**
 * @brief Shift a base integer right by `width` digits.
 * @note Always assume `abs(op->prec)` is large enough.
 */
_SHARED_API void MP_BASE_INT_right_shift(MP_BASE_NUMBER *mp_val, uint32_t width, const Allocator *allocator);
/**
 * @brief Multiply a base float by `BASE.base^exp`.
 * @note The `exp` is based on `BASE.base` rather than `BASE.limb_val`; always assume `abs(op->prec)` is large enough.
 */
_SHARED_API void MP_BASE_FLOAT_mul_base_exp(MP_BASE_NUMBER *mp_val, lmp_exp_t exp, const Allocator *allocator);

/**
 * @brief Multiply a base integer by a single limb.
 * @note Allows `dest == op`.
 */
_SHARED_API void MP_BASE_INT_mul_limb(MP_BASE_INT *dest, const MP_BASE_INT *op, lmp_limb_t val, const Allocator *allocator);
/**
 * @brief Add a single limb to a base integer.
 * @note Allows `dest == op`.
 */
_SHARED_API void MP_BASE_INT_add_limb(MP_BASE_INT *dest, const MP_BASE_INT *op, lmp_limb_t val, const Allocator *allocator);
/**
 * @brief Subtract a single limb from a base integer.
 * @note Allows `dest == op`.
 */
_SHARED_API void MP_BASE_INT_sub_limb(MP_BASE_INT *dest, const MP_BASE_INT *op, lmp_limb_t val, const Allocator *allocator);
/**
 * @brief Multiply two base integers.
 * @note Allows `op1 == op2`; always assume `abs(rop->prec)` is large enough.
 */
_SHARED_API void MP_BASE_INT_mul(MP_BASE_INT *restrict rop, const MP_BASE_INT *op1, const MP_BASE_INT *op2, const Allocator *allocator);
/**
 * @brief Add two base integers.
 * @note Allows `rop == op1` or `rop == op2`; always assume `abs(rop->prec)` is large enough.
 */
_SHARED_API void MP_BASE_INT_add(MP_BASE_INT *rop, const MP_BASE_INT *op1, const MP_BASE_INT * op2, const Allocator *allocator);
/**
 * @brief Subtract two base integers.
 * @note Allows `rop == op1`; always assume `abs(rop->prec)` is large enough.
 */
_SHARED_API void MP_BASE_INT_sub(MP_BASE_INT *rop, const MP_BASE_INT *op1, const MP_BASE_INT * restrict op2, const Allocator *allocator);
/**
 * @brief Divide two base integers, producing a quotient and leaving the remainder in `dividend`.
 * @note Always assume `abs(quotient->prec)` is large enough.
 */
_SHARED_API void MP_BASE_INT_divmod(MP_BASE_INT *restrict dividend,const MP_BASE_INT *restrict divisor,
                                    MP_BASE_INT *restrict quotient, const Allocator *allocator);

/**
 * @brief Multiply two base floats.
 * @note No truncating; allows `op1 == op2`; always assume `abs(rop->prec)` is large enough; the result is tidied.
 */
_SHARED_API void MP_BASE_FLOAT_mul(MP_BASE_FLOAT *restrict rop, const MP_BASE_FLOAT *op1, const MP_BASE_FLOAT *op2, const Allocator *allocator);
/**
 * @brief Add two base floats.
 * @note No truncating; allows `rop == op1` or `rop == op2`; always assume `abs(rop->prec)` is large enough; the result is tidied.
 */
_SHARED_API void MP_BASE_FLOAT_add(MP_BASE_FLOAT *rop, const MP_BASE_FLOAT *op1, const MP_BASE_FLOAT * op2, const Allocator *allocator);
/**
 * @brief Subtract two base floats.
 * @note No truncating; allows `rop == op1`; always assume `abs(rop->prec)` is large enough; the result is tidied.
 */
_SHARED_API void MP_BASE_FLOAT_sub(MP_BASE_FLOAT *rop, const MP_BASE_FLOAT *op1, const MP_BASE_FLOAT * restrict op2, const Allocator *allocator);
/**
 * @brief Divide two base floats, producing a quotient and leaving the remainder in `dividend`.
 *
 * The precision follows `quotient->prec` and does not change `quotient->prec`.
 *
 * @par Special-value rules
 * If the divisor is `MP_NUMBER_ZERO` or `MP_NUMBER_NAN`, the quotient is
 * `MP_NUMBER_NAN`. If the quotient is `MP_NUMBER_NAN`, the remainder is
 * exactly `dividend` (unchanged). In the rules below `(* )` denotes any number
 * (special or normal) and `(@)` denotes a normal number or INF/INS (but not the
 * special number itself):
 *
 * | operation        | quotient | remainder |
 * |------------------|----------|-----------|
 * | NAN / (@)        | NAN      | NAN       |
 * | (*) / NAN        | NAN      | (*)       |
 * | ZERO / (@)       | ZERO     | ZERO      |
 * | (*) / ZERO       | NAN      | (*)       |
 * | INF / INF        | NAN      | INF       |
 * | INS / INS        | NAN      | INS       |
 * | INF / (@)        | INF      | ZERO      |
 * | INS / (@)        | ZERO     | INS       |
 * | (@) / INF        | ZERO     | (@)       |
 * | (@) / INS        | INF      | ZERO      |
 *
 * If the quotient is NAN, the remainder's sign follows the dividend.
 *
 * @note The result remainder and quotient are tidied.
 */
_SHARED_API void MP_BASE_FLOAT_divmod(MP_BASE_FLOAT *restrict dividend,const MP_BASE_FLOAT *restrict divisor,
                                      MP_BASE_FLOAT *restrict quotient, const Allocator *allocator);

#endif //LMP_ARITH_H
