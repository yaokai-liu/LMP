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
 * Filename: parse.h
 * Creator: Yaokai Liu
 * Create Date: 2026-10-19
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef LMP_PARSE_H
#define LMP_PARSE_H
#include <LMP/lmp.h>
#include <LMP/spec.h>

#ifndef LMP_PARSE_ALLOC_SCALE
#define LMP_PARSE_ALLOC_SCALE 4
#endif
#ifndef LMP_PARSE_EXP_MAX
#define LMP_PARSE_EXP_MAX   UINT16_MAX
#endif
#ifndef LMP_PARSE_PREC_MAX
#define LMP_PARSE_PREC_MAX  UINT16_MAX
#endif

/**
 * @brief Bitmask flags controlling which components of a literal the parser accepts.
 */
enum LMP_PARSE_MODE_TYPE : uint8_t {
  LMP_PARSE_NO_SIGN     = 0b1110'1111,
  LMP_PARSE_NO_SEPA     = 0b1101'1111,
  LMP_PARSE_NO_REPR     = 0b1111'1110,
  LMP_PARSE_NO_SIZE     = 0b1111'1101,

  LMP_PARSE_FULL_DRESS  = 0b1111'1111,
  LMP_PARSE_NO_PREFIX   = 0b0000'1111,
  LMP_PARSE_NO_SUFFIX   = 0b1111'0000,
  LMP_PARSE_NO_DRESS    = 0b0000'0000
};

/**
 * @brief The base of the numeric literal detected by the parser.
 */
enum LMP_PARSE_ADIC_TYPE : uint8_t {
  ADIC_TYPE_NONE,
  ADIC_TYPE_16,
  ADIC_TYPE_10,
  ADIC_TYPE_8 ,
  ADIC_TYPE_2 ,
};

/**
 * @brief Parse a base-number literal string.
 *
 * @param input     The null-terminated input string to parse.
 * @param type      Output: the standard/representation/size encoding of the literal.
 * @param NUMBER    Output: the parsed @ref MP_BASE_NUMBER value.
 * @param allocator The allocator used for any dynamic allocation.
 * @return The number of input characters consumed, or 0 on failure.
 *
 * @par Allocation modes
 * The parsing mode is selected by `NUMBER->prec`:
 * - Fixed-capacity mode: if `NUMBER->prec < 0`, the parser neither allocates
 *   nor frees limbs. The caller MUST set `NUMBER->limbs` to a buffer of at
 *   least `abs(NUMBER->prec)` limbs.
 * - Dynamic mode (default): if `NUMBER->prec >= 0`, `limbs` is allocated by
 *   the parser and must be freed by the caller via `MP_INT_clear`.
 *
 * @par Parse patterns
 * The accepted literal grammar is:
 * @code
 * [+-]?0[xX][a-fA-F0-9]+(\.[a-fA-F0-9]+([pP][+-]?[0-9]+)?)?(([lL]{0,2}|[0-9]+)((REPR)?<standard>)?)
 * [+-]?0[bB][01]+(\.[01]+([pPeE][+-]?[0-9]+)?)?(([lL]{0,2}|[0-9]+)((REPR)?<standard>)?)
 * [+-]?0[oO][0-7]+(\.[0-7]+([pPeE][+-]?[0-9]+)?)?(([lL]{0,2}|[0-9]+)((REPR)?<standard>)?)
 * [+-]?[0-9]+(\.[0-9]+([pPeE][+-]?[0-9]+)?)?(([lL]{0,2}|[0-9]+)[dD]?((REPR)?<standard>)?)
 * @endcode
 */
_SHARED_API uint32_t LMP_parse_base_number(const char * input, MP_NUM_TYPE *type, MP_BASE_NUMBER *NUMBER, const Allocator *allocator);

#endif //LMP_PARSE_H
