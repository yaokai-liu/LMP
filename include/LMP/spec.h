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
 * Filename: spec.h
 * Creator: Yaokai Liu
 * Create Date: 2026-10-26
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef LMP_SPEC_H
#define LMP_SPEC_H
#include <stdint.h>
#include <LMP/lmp.h>

/**
 * @brief Identifies the standard (kind) a number adheres to.
 */
enum MP_NUMBER_STANDARD_LIST : uint8_t {
  MP_NUM_LMP_STANDARD = 0x00,
  /** Standard C integer. */
  MP_NUM_INT_STANDARD = 0x01,
  /** IEEE-754. */
  MP_NUM_IEEE754_STANDARD   = 0x02,

  MP_NUM_UNKNOWN_STANDARD = 0xFF
};

#define MP_NUM_INT_STANDARD_COUNT     ((size_t) 2)
/**
 * @brief Identifies the concrete integer standard.
 */
enum MP_NUMBER_INT_STD_LIST : uint8_t {
  MP_NUM_INT_STD_LMP = 0x00,
  /** Standard C integer. */
  MP_NUM_INT_STD_C = 0x01,
};
#define MP_NUM_FLOAT_STANDARD_COUNT   ((size_t) 2)
/**
 * @brief Identifies the concrete floating-point standard.
 */
enum MP_NUMBER_FLOAT_STD_LIST : uint8_t {
  MP_NUM_FLOAT_STD_LMP = 0x00,
  /** IEEE-754. */
  MP_NUM_FLOAT_STD_IEEE754 = 0x01,
};

/**
 * @brief Identifies an LMP representation.
 */
enum MP_NUMBER_LMP_REPRESENTATION_TYPE : uint8_t {
  MP_NUM_REPR_NONE = 0x00,
  MP_NUM_REPR_MP_INT = 0x01,
  MP_NUM_REPR_MP_FLOAT = 0x02,
  MP_NUM_REPR_MP_DECIMAL = 0x03,
};
/**
 * @brief Identifies a standard C integer representation.
 */
enum MP_NUMBER_INT_REPRESENTATION_TYPE : uint8_t {
  MP_NUM_REPR_STD_C_INT = 0x01,
  MP_NUM_REPR_STD_C_UINT = 0x02,
};
/**
 * @brief Identifies an IEEE-754 representation.
 */
enum MP_NUMBER_IEEE754_REPRESENTATION_TYPE : uint8_t {
  MP_NUM_REPR_IEEE754_FLOAT = 0x01,
  MP_NUM_REPR_IEEE754_DECIMAL = 0x02,
};

#ifndef __BYTE_ORDER__
#error "unknown byte order."
#endif
#if defined(_MSC_VER)
#  define MP_PACKED
#  pragma pack(push, 1)
#elif defined(__GNUC__)
#  define MP_PACKED __attribute__((__packed__))
#else
#  error "unknown compiler"
#endif

/**
 * @brief A packed encoding of a numeric type descriptor.
 *
 * When interpreted as `MP_NUM_TYPE`, the layout is:
 * - bit [31-24] (stdd): the kind (see @ref MP_NUMBER_STANDARD_LIST)
 * - bit [23-16] (repr): the representation, specific to the standard
 * - bit [15-0 ] (size): the target's size, specific to the standard
 */
typedef union {
  struct {
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    uint16_t  size;
    uint8_t   repr;
    uint8_t   stdd;
#else
    uint8_t   stdd;
    uint8_t   repr;
    uint16_t  size;
#endif
  }     pack MP_PACKED;
  uint32_t  type;
} MP_NUM_TYPE;
static_assert(sizeof(((MP_NUM_TYPE*)nullptr)->pack) == 4, "pack layout broken");

#define MP_NUM_TYPE_KIND(t)       (((t) & 0xFF'00'0000u) >> 24)
#define MP_NUM_TYPE_REPR(t)       (((t) & 0x00'FF'0000u) >> 16)
#define MP_NUM_TYPE_BIT(t)        ( (t) & 0x000'0'FFFFu       )
#define MP_NUM_TYPE_IS_MP_TYPE(t) (MP_NUM_TYPE_KIND(t) == MP_NUM_LMP_STANDARD)
#define MP_NUM_TYPE_REPR_IS(t, std, repr) \
  (MP_NUM_TYPE_KIND(t) == (std) && MP_NUM_TYPE_REPR(t) == (repr))
#define MP_NUM_TYPE_OF(_standard, _repr, _size) \
  ((((_standard) & 0xFFu) << 24) | (((_repr) & 0xFF) << 16) | ((_size) & 0xFFFFu))

typedef uint32_t func_int_convert_t(void *restrict dest, const MP_INT   *restrict mp_val);
typedef uint32_t func_flt_convert_t(void *restrict dest, const MP_FLOAT *restrict mp_val);
typedef uint32_t func_dec_convert_t(void *restrict dest, const MP_FLOAT *restrict mp_val);

/**
 * @brief Describes a known numeric standard.
 */
struct MP_STANDARD {
  const char * const name;
  const uint8_t     leng;
  const uint8_t     stdd;
};
#define MP_NUM_MAX_REPR_COUNT 16
/**
 * @brief Describes the representations of a standard and their literal suffixes.
 */
struct MP_STANDARD_REPR {
  const uint16_t  count;
  const uint16_t  L;
  const uint16_t  LL;
  const uint16_t  fallback_index;
  struct {
    const char    chr;
    const uint8_t repr;
  } items[MP_NUM_MAX_REPR_COUNT];
};

#endif //LMP_SPEC_H
