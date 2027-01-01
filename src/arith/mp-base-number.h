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
 * Module Name: src
 * Filename: arith.h
 * Creator: Yaokai Liu
 * Create Date: 2026-11-28
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef LMP_BASE_NUMBER_H
#define LMP_BASE_NUMBER_H
#include "mp-int.h"
#include "mp-float.h"

/**
 * @brief Multiply a base integer by a single limb (absolute value).
 * @note Allows `dest == op`; always assumes `op` is an integer and
 *       `op->BASE.base == dest->BASE.base`; forces `dest->size >= 0`.
 */
_LOCAL_API void MP_BASE_INT_abs_mul_limb(MP_BASE_NUMBER *dest, const MP_BASE_NUMBER *op, lmp_limb_t val, const Allocator *allocator);
/**
 * @brief Add a single limb to a base integer (absolute value).
 * @note Allows `dest == op`; always assumes `op` is an integer,
 *       `op->BASE.base == dest->BASE.base`, and `val < BASE.limb_val`; forces `dest->size >= 0`.
 */
_LOCAL_API void MP_BASE_INT_abs_add_limb(MP_BASE_NUMBER *dest, const MP_BASE_NUMBER *op, lmp_limb_t val, const Allocator *allocator);
/**
 * @brief Subtract a single limb from a base integer (absolute value).
 * @note Allows `dest == op`; always assumes `op` is an integer,
 *       `op->BASE.base == dest->BASE.base`, and `val < BASE.limb_val`; forces `dest->size >= 0`.
 */
_LOCAL_API void MP_BASE_INT_abs_sub_limb(MP_BASE_NUMBER *dest, const MP_BASE_NUMBER *op, lmp_limb_t val, const Allocator *allocator);
/**
 * @brief Multiply two base integers (absolute values).
 * @note Forces `rop->size >= 0`; always assumes `op1` and `op2` are integers and
 *       `op1->BASE.base == op2->BASE.base == rop->BASE.base`.
 */
_LOCAL_API void MP_BASE_INT_abs_mul(MP_BASE_NUMBER *restrict rop, const MP_BASE_NUMBER *op1,
                         const MP_BASE_NUMBER *op2, const Allocator *allocator);
/**
 * @brief Add two base integers with an `offset` (absolute values).
 * @note Allows `rop == op1` or `rop == op2`; always assumes both operands are
 *       integers and `op1->BASE.base == op2->BASE.base == rop->BASE.base`; forces `rop->size >= 0`.
 */
_LOCAL_API void MP_BASE_INT_abs_add_offset(MP_BASE_NUMBER *rop, const MP_BASE_NUMBER *op1, const MP_BASE_NUMBER * op2,
                                int32_t offset, const Allocator *allocator);
/**
 * @brief Subtract two base integers with an `offset` (absolute values).
 * @note Allows `rop == op1` or `rop == op2`; always assumes both operands are
 *       integers, `op1->BASE.base == op2->BASE.base == rop->BASE.base`, and
 *       `abs(op1) >= abs(op2) * BASE.limb_val^offset`; forces `rop->size >= 0`.
 */
_LOCAL_API void MP_BASE_INT_abs_sub_offset(MP_BASE_NUMBER *rop, const MP_BASE_NUMBER *op1, const MP_BASE_NUMBER * op2,
                                           int32_t offset, const Allocator *allocator);
/**
 * @brief Divide two base integers, leaving the remainder in `dividend`.
 * @note Always assumes both operands are integers and
 *       `dividend->BASE.base == divisor->BASE.base == quotient->BASE.base`;
 *       forces `dividend->size >= 0` and `quotient->size >= 0`.
 */
_LOCAL_API void MP_BASE_INT_abs_divmod(MP_BASE_NUMBER *restrict dividend,const MP_BASE_NUMBER *restrict divisor,
                                       MP_BASE_NUMBER *restrict quotient, const Allocator *allocator);

_LOCAL_API bool MP_BASE_INT_carry_check(const MP_BASE_INT *val);
#define MP_BASE_INT_abs_cmp(op1, op2)                             MP_INT_abs_cmp((const MP_INT *)(op1), (const MP_INT *)(op2))
#define MP_BASE_INT_abs_offset_ge(op1, op2, offset)               MP_INT_abs_offset_ge((const MP_INT *)(op1), (const MP_INT *)(op2), (offset))
#define MP_BASE_FLOAT_abs_cmp(op1, op2)                           MP_FLOAT_abs_cmp((const MP_FLOAT *)(op1), (const MP_FLOAT *)(op2))
#define MP_BASE_FLOAT_carry_check(val)                            MP_BASE_INT_carry_check((val))

#define MP_BASE_FLOAT_mantissa_abs_mul_limb(dest, op, val, allocator)   MP_BASE_INT_abs_mul_limb(MP_BASE_FLOAT_mantissa(dest), MP_BASE_FLOAT_mantissa(op), (val), (allocator))
#define MP_BASE_FLOAT_mantissa_abs_add_limb(dest, op, val, allocator)   MP_BASE_INT_abs_add_limb(MP_BASE_FLOAT_mantissa(dest), MP_BASE_FLOAT_mantissa(op), (val), (allocator))
#define MP_BASE_FLOAT_mantissa_abs_sub_limb(dest, op, val, allocator)   MP_BASE_INT_abs_sub_limb(MP_BASE_FLOAT_mantissa(dest), MP_BASE_FLOAT_mantissa(op), (val), (allocator))
/**
 * @brief Multiply the absolute values of two normal base floats.
 * @note No truncating; allows `op1 == op2`; forces `rop->size >= 0`; special
 *       values may cause unexpected behavior; always assume `abs(op->prec)` is
 *       large enough (i.e. the precision of the result is the sum of those of `op1` and `op2`).
 */
_LOCAL_API void MP_BASE_FLOAT_normal_abs_mul(MP_BASE_FLOAT *restrict rop, const MP_BASE_FLOAT *op1, const MP_BASE_FLOAT *op2, const Allocator *allocator);
/**
 * @brief Add the absolute values of two normal base floats.
 * @note No truncating; forces `rop->size >= 0`; allows `rop == op1` or `rop == op2`;
 *       special values may cause unexpected behavior; always assume `abs(op->prec)` is large enough.
 */
_LOCAL_API void MP_BASE_FLOAT_normal_abs_add(MP_BASE_FLOAT *rop, const MP_BASE_FLOAT *op1, const MP_BASE_FLOAT *op2, const Allocator *allocator);
/**
 * @brief Subtract the absolute values of two normal base floats.
 * @note No truncating; allows `rop == op1`; forces `rop->size >= 0`; special
 *       values may cause unexpected behavior; always assume
 *       `abs(op1) >= abs(op2) * LMP_LIMB_VAL^offset`.
 */
_LOCAL_API void MP_BASE_FLOAT_normal_abs_sub(MP_BASE_FLOAT *rop, const MP_BASE_FLOAT *op1, const MP_BASE_FLOAT *restrict op2, const Allocator *allocator);
/**
 * @brief Divide two normal base floats, leaving the remainder in `dividend`.
 * @note Forces `dividend->size >= 0` and `quotient->size >= 0`; the maximum
 *       precision follows `quotient->prec` and does not change `quotient->prec`.
 */
_LOCAL_API void MP_BASE_FLOAT_normal_abs_divmod(MP_BASE_FLOAT *restrict dividend,const MP_BASE_FLOAT *restrict divisor,
                                                MP_BASE_FLOAT *restrict quotient, const Allocator *allocator);

#endif //LMP_BASE_NUMBER_H
