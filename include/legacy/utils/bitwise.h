#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "bool.h"

/* =====================================================================================
 * Bit order model
 *
 *  - BIT_ORDER_LSB0:
 *      bit_index 0  => LSB of byte[0]
 *      bit_index 7  => MSB of byte[0]
 *      bit_index 8  => LSB of byte[1]
 *
 *  - BIT_ORDER_MSB0 (ISO8583-friendly):
 *      bit_index 0  => MSB of byte[0]
 *      bit_index 7  => LSB of byte[0]
 *      bit_index 8  => MSB of byte[1]
 *
 * ===================================================================================== */

enum bit_order {
    BIT_ORDER_LSB0,
    BIT_ORDER_MSB0,
};
typedef enum bit_order bit_order_t;

/* =====================================================================================
 * Scalar helpers (on 64-bit word)
 * ===================================================================================== */

///* Set / clear / toggle / test single bit in a 64-bit value */
//static inline uint64_t bit64_set   (uint64_t value, uint32_t bit_index) {
//    return value |  ((uint64_t)1u << bit_index);
//}
//static inline uint64_t bit64_clear (uint64_t value, uint32_t bit_index) {
//    return value & ~((uint64_t)1u << bit_index);
//}
//static inline uint64_t bit64_toggle(uint64_t value, uint32_t bit_index) {
//    return value ^  ((uint64_t)1u << bit_index);
//}
//static inline bool bit64_test(uint64_t value, uint32_t bit_index) {
//    return (value >> bit_index) & 1u;
//}
//
///* Change a bit to x (0/1) */
//static inline uint64_t bit64_set_to(uint64_t value, uint32_t bit_index, bool x) {
//    uint64_t mask = ((uint64_t)1u << bit_index);
//    return (value & ~mask) | ((uint64_t)(x ? 1u : 0u) << bit_index);
//}




/* ============================================================
 * Bit operations for uint64_t
 * ============================================================ */
static inline uint64_t bitwise_uint64_set(uint64_t v, uint32_t i) {
    return v |  ((uint64_t)1u << i);
}
static inline uint64_t bitwise_uint64_clear(uint64_t v, uint32_t i) {
    return v & ~((uint64_t)1u << i);
}
static inline uint64_t bitwise_uint64_toggle(uint64_t v, uint32_t i) {
    return v ^  ((uint64_t)1u << i);
}
static inline bool bitwise_uint64_test(uint64_t v, uint32_t i) {
    return (v >> i) & 1u;
}
static inline uint64_t bitwise_uint64_set_to(uint64_t v, uint32_t i, bool x) {
    uint64_t mask = ((uint64_t)1u << i);
    return (v & ~mask) | ((uint64_t)(x ? 1u : 0u) << i);
}

/* ============================================================
 * Bit operations for uint32_t
 * ============================================================ */
static inline uint32_t bitwise_uint32_set(uint32_t v, uint32_t i) {
    return v |  (1u << i);
}
static inline uint32_t bitwise_uint32_clear(uint32_t v, uint32_t i) {
    return v & ~(1u << i);
}
static inline uint32_t bitwise_uint32_toggle(uint32_t v, uint32_t i) {
    return v ^  (1u << i);
}
static inline bool bitwise_uint32_test(uint32_t v, uint32_t i) {
    return (v >> i) & 1u;
}
static inline uint32_t bitwise_uint32_set_to(uint32_t v, uint32_t i, bool x) {
    uint32_t mask = (1u << i);
    return (v & ~mask) | ((uint32_t)(x ? 1u : 0u) << i);
}

/* ============================================================
 * Bit operations for uint16_t
 * ============================================================ */
static inline uint16_t bitwise_uint16_set(uint16_t v, uint32_t i) {
    return v |  ((uint16_t)1u << i);
}
static inline uint16_t bitwise_uint16_clear(uint16_t v, uint32_t i) {
    return v & ~((uint16_t)1u << i);
}
static inline uint16_t bitwise_uint16_toggle(uint16_t v, uint32_t i) {
    return v ^  ((uint16_t)1u << i);
}
static inline bool bitwise_uint16_test(uint16_t v, uint32_t i) {
    return (v >> i) & 1u;
}
static inline uint16_t bitwise_uint16_set_to(uint16_t v, uint32_t i, bool x) {
    uint16_t mask = (uint16_t)1u << i;
    return (v & ~mask) | ((uint16_t)(x ? 1u : 0u) << i);
}

/* ============================================================
 * Bit operations for uint8_t
 * ============================================================ */
static inline uint8_t bitwise_uint8_set(uint8_t v, uint32_t i) {
    return v |  ((uint8_t)1u << i);
}
static inline uint8_t bitwise_uint8_clear(uint8_t v, uint32_t i) {
    return v & ~((uint8_t)1u << i);
}
static inline uint8_t bitwise_uint8_toggle(uint8_t v, uint32_t i) {
    return v ^  ((uint8_t)1u << i);
}
static inline bool bitwise_uint8_test(uint8_t v, uint32_t i) {
    return (v >> i) & 1u;
}
static inline uint8_t bitwise_uint8_set_to(uint8_t v, uint32_t i, bool x) {
    uint8_t mask = (uint8_t)1u << i;
    return (v & ~mask) | ((uint8_t)(x ? 1u : 0u) << i);
}








bool bitwise_uint8array_has_bit(uint8_t buffer[],size_t buffer_length, size_t bit_index);
uint8_t bitwise_uint8array_read_bit(const uint8_t buffer[], size_t buffer_length, size_t bit_index, bit_order_t order) ;
bool bitwise_uint8array_set_bit(uint8_t buffer[], size_t byte_length, size_t bit_index, bit_order_t order) ;
bool bitwise_uint8array_clear_bit(uint8_t buffer[], size_t buffer_length, size_t bit_index, bit_order_t order) ;
bool bitwise_uint8array_toggle_bit(uint8_t buffer[], size_t buffer_length, size_t bit_index, bit_order_t order);
bool bitwise_uint8array_set_bit_to(uint8_t buffer[], size_t buffer_length, size_t bit_index, bit_order_t order, bool value);
bool bitwise_uint8array_set_range(uint8_t buffer[], size_t buffer_length, size_t from_bit, size_t bit_count, bit_order_t order, bool value) ;
bool bitwise_uint8array_clear_all(uint8_t buffer[], size_t buffer_length) ;
bool bitwise_uint8array_any_set(const uint8_t buffer[], size_t buffer_length) ;
size_t bitwise_uint8array_popcount(const uint8_t buffer[], size_t buffer_length) ;
bool bitwise_uint8array_find_first_set(const uint8_t buffer[], size_t buffer_length, bit_order_t order, size_t *out_bit_index);
bool bitwise_uint8array_find_first_clear(const uint8_t buffer[], size_t buffer_length, bit_order_t order, size_t *out_bit_index);





///* =====================================================================================
// * ISO8583 helpers (MSB-first bitmap)
// *
// * field_number: 1..64, 1..128, 1..192 etc.
// * bitmap_bytes: typically 8 (primary), 16 (primary+secondary), 24, 32 ...
// *
// * Mapping:
// *    field_number 1 => bit_index 0 => MSB of byte[0]
// *    field_number 2 => bit_index 1 => next bit ...
// * ===================================================================================== */
//
///* Convert ISO8583 field number to bit_index (0-based).
// * Returns true on success; false if field_number == 0 یا field_number > bitmap_bytes*8
// */
//bool iso8583_field_to_bit_index(uint16_t field_number,
//                                size_t   bitmap_bytes,
//                                size_t  *out_bit_index);
//
///* Set ISO8583 field (bit) */
//bool iso8583_set_field(uint8_t *bitmap,
//                       size_t   bitmap_bytes,
//                       uint16_t field_number,
//                       bool     value);
//
///* Get ISO8583 field (0/1). Returns 0 on error or if bit not set. */
//uint8_t iso8583_get_field(const uint8_t *bitmap,
//                          size_t         bitmap_bytes,
//                          uint16_t       field_number);
//
///* Check if bitmap has secondary bitmap (bit 1 of primary) set.
// * bitmap_bytes >= 1
// */
//static inline bool iso8583_has_secondary(const uint8_t *bitmap, size_t bitmap_bytes) {
//    if (!bitmap || bitmap_bytes == 0) return false;
//    /* field_number = 1 => bit_index = 0 */
//    return iso8583_get_field(bitmap, bitmap_bytes, 1) ? true : false;
//}





#ifdef __cplusplus
}
#endif




