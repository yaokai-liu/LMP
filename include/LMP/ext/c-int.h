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
 * Module Name: ext
 * Filename: c-int.h
 * Creator: Yaokai Liu
 * Create Date: 2026-10-31
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef LMP_EXT_C_INT_H
#define LMP_EXT_C_INT_H
#include <LMP/lmp.h>

#ifndef UINT128_MAX
#define UINT128_MAX ((((uint128_t)UINT64_MAX) << 64) | UINT64_MAX)
#endif
#ifndef INT128_MAX
#define INT128_MAX  ((((int128_t)INT64_MAX) << 64) | UINT64_MAX)
#endif
#ifndef INT128_MIN
#define INT128_MIN  ((int128_t)1 << 127)
#endif

/**
 * @brief Convert `mp_val` to a 32-bit signed integer, saturating on overflow.
 * @param dest   Output: the converted value.
 * @param mp_val The integer to convert.
 * @return 0 on success (or a status code); the result is clamped to the range
 *         `[-2^31, 2^31 - 1]`: values `>= INT32_MAX` yield `INT32_MAX`, and
 *         values `<= INT32_MIN` yield `INT32_MIN`.
 */
_SHARED_API uint32_t MP_INT_to_stdc_i32 (int32_t  *restrict dest, const MP_INT *restrict mp_val);
/**
 * @brief Convert `mp_val` to a 64-bit signed integer, saturating on overflow.
 * @param dest   Output: the converted value.
 * @param mp_val The integer to convert.
 * @return 0 on success; the result is clamped to `[-2^63, 2^63 - 1]`: values
 *         `>= INT64_MAX` yield `INT64_MAX`, and values `<= INT64_MIN` yield `INT64_MIN`.
 */
_SHARED_API uint32_t MP_INT_to_stdc_i64 (int64_t  *restrict dest, const MP_INT *restrict mp_val);
/**
 * @brief Convert `mp_val` to a 128-bit signed integer, saturating on overflow.
 * @param dest   Output: the converted value.
 * @param mp_val The integer to convert.
 * @return 0 on success; the result is clamped to `[-2^127, 2^127 - 1]`: values
 *         `>= INT128_MAX` yield `INT128_MAX`, and values `<= INT128_MIN` yield `INT128_MIN`.
 */
_SHARED_API uint32_t MP_INT_to_stdc_i128(int128_t *restrict dest, const MP_INT *restrict mp_val);

/**
 * @brief Convert `mp_val` to a 32-bit unsigned integer, saturating on overflow.
 * @param dest   Output: the converted value.
 * @param mp_val The integer to convert.
 * @return 0 on success; the result range is `[0, 2^32 - 1]`, and if
 *         `abs(mp_val) >= UINT32_MAX` the result is `sgn(mp_val) * UINT32_MAX`.
 * @par Promise
 * If `mp_val` fits in `int32_t`, then `(int32_t)MP_INT_to_stdc_u32(mp_val) == MP_INT_to_stdc_i32(mp_val)`.
 */
_SHARED_API uint32_t MP_INT_to_stdc_u32 (uint32_t  *restrict dest, const MP_INT *restrict mp_val);
/**
 * @brief Convert `mp_val` to a 64-bit unsigned integer, saturating on overflow.
 * @param dest   Output: the converted value.
 * @param mp_val The integer to convert.
 * @return 0 on success; the result range is `[0, 2^64 - 1]`, and if
 *         `abs(mp_val) >= UINT64_MAX` the result is `sgn(mp_val) * UINT64_MAX`.
 * @par Promise
 * If `mp_val` fits in `int64_t`, then `(int64_t)MP_INT_to_stdc_u64(mp_val) == MP_INT_to_stdc_i64(mp_val)`.
 */
_SHARED_API uint32_t MP_INT_to_stdc_u64 (uint64_t  *restrict dest, const MP_INT *restrict mp_val);
/**
 * @brief Convert `mp_val` to a 128-bit unsigned integer, saturating on overflow.
 * @param dest   Output: the converted value.
 * @param mp_val The integer to convert.
 * @return 0 on success; the result range is `[0, 2^128 - 1]`, and if
 *         `abs(mp_val) >= UINT128_MAX` the result is `sgn(mp_val) * UINT128_MAX`.
 * @par Promise
 * If `mp_val` fits in `int128_t`, then `(int128_t)MP_INT_to_stdc_u128(mp_val) == MP_INT_to_stdc_i128(mp_val)`.
 */
_SHARED_API uint32_t MP_INT_to_stdc_u128(uint128_t *restrict dest, const MP_INT *restrict mp_val);

#endif //LMP_EXT_C_INT_H
