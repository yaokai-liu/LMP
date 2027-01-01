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
 * Filename: print.h
 * Creator: Yaokai Liu
 * Create Date: 2026-10-17
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef LMP_PRINT_H
#define LMP_PRINT_H
#include <LMP/lmp.h>

typedef struct BaseCache BaseCache;

/**
 * @brief Format `mp_val` as a digit string in its own base.
 *
 * @param dest     Output buffer.
 * @param max_len  Size of `dest` in bytes.
 * @param mp_val   The value to print.
 * @param allocator Allocator for temporary storage.
 * @return The number of bytes written (excluding a terminating NUL), or 0 on error.
 */
_SHARED_API uint32_t MP_BASE_NUMBER_to_string(char *dest, uint32_t max_len, const MP_BASE_NUMBER *mp_val, const Allocator *allocator);
/**
 * @brief Format the absolute value of `mp_val` as a digit string in its own base.
 * @note The sign of `mp_val` is ignored; the digit string is always aligned to
 *       `BASE_LIMB_WIDTH` (zero-filled) plus 1 character for the sign; `1 < base < 37` is required.
 */
_LOCAL_API uint32_t MP_BASE_NUMBER_abs_to_string(char *dest, uint32_t max_len, const MP_BASE_NUMBER *mp_val, const Allocator *allocator);
/**
 * @brief Format the absolute value of `mp_val` as `INT.FRAC` in the given base.
 * @note The sign is ignored; both INT and FRAC parts are always aligned to
 *       `BASE_LIMB_WIDTH` (zero-filled) and are at least `BASE_LIMB_WIDTH` digits; `1 < base < 37` is required.
 */
_LOCAL_API uint32_t MP_FLOAT_abs_to_base_string(char *dest, uint32_t max_len, const MP_FLOAT *mp_val, uint32_t base, const Allocator *allocator);
/**
 * @brief Format the absolute value of `mp_val` as `INT@EXP` in the given base.
 * @note The sign is ignored; the INT part is aligned to `BASE_LIMB_WIDTH` (zero-filled);
 *       the EXP part is always a signed decimal integer based on `BASE.base`
 *       rather than `BASE.limb_val`; `1 < base < 37` is required.
 */
_LOCAL_API uint32_t MP_FLOAT_abs_to_base_exp_string(char *dest, uint32_t max_len, const MP_FLOAT *mp_val, uint32_t base, const Allocator *allocator);

#endif //LMP_PRINT_H
