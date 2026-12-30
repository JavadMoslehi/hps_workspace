#ifndef CFJ_BIT_H
#define CFJ_BIT_H

#include <newapp/sdk/cfj/cfj_core/cfj_stddef.h>
#include <newapp/sdk/cfj/cfj_core/cfj_stdint.h>
#include <newapp/sdk/cfj/cfj_core/cfj_stdbool.h>
#include <newapp/sdk/cfj/cfj_config/cfj_attr.h>

/*
 * cfj_bit.h
 *
 * Portable scalar and byte-buffer bit manipulation helpers.
 *
 * Bit order model:
 *
 * CFJ_BIT_ORDER_LSB0:
 *   bit_index 0  => LSB of byte[0]
 *   bit_index 7  => MSB of byte[0]
 *   bit_index 8  => LSB of byte[1]
 *
 * CFJ_BIT_ORDER_MSB0:
 *   bit_index 0  => MSB of byte[0]
 *   bit_index 7  => LSB of byte[0]
 *   bit_index 8  => MSB of byte[1]
 */

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
	CFJ_BIT_ORDER_LSB0 = 0,
	CFJ_BIT_ORDER_MSB0 = 1
} cfj_bit_order_t;

/* ========================================================================== */
/* Internal helpers                                                           */
/* ========================================================================== */

cfj_static_inline bool cfj_bit_order_is_valid(cfj_bit_order_t order)
{
	return (order == CFJ_BIT_ORDER_LSB0) || (order == CFJ_BIT_ORDER_MSB0);
}

cfj_static_inline size_t cfj_bit_buffer_bit_count(size_t byte_count)
{
	return byte_count * 8u;
}

cfj_static_inline uint8_t cfj_bit_byte_mask(size_t bit_index, cfj_bit_order_t order)
{
	size_t bit_in_byte;

	bit_in_byte = bit_index % 8u;

	if (order == CFJ_BIT_ORDER_MSB0) {
		bit_in_byte = 7u - bit_in_byte;
	}

	return (uint8_t)(1u << bit_in_byte);
}

/* ========================================================================== */
/* Scalar bit operations                                                      */
/* ========================================================================== */

cfj_static_inline uint64_t cfj_bit_u64_set(uint64_t value, uint32_t bit_index)
{
	return (bit_index < 64u) ? (value | (((uint64_t)1u) << bit_index)) : value;
}

cfj_static_inline uint64_t cfj_bit_u64_clear(uint64_t value, uint32_t bit_index)
{
	return (bit_index < 64u) ? (value & ~(((uint64_t)1u) << bit_index)) : value;
}

cfj_static_inline uint64_t cfj_bit_u64_toggle(uint64_t value, uint32_t bit_index)
{
	return (bit_index < 64u) ? (value ^ (((uint64_t)1u) << bit_index)) : value;
}

cfj_static_inline bool cfj_bit_u64_test(uint64_t value, uint32_t bit_index)
{
	return (bit_index < 64u) ? (((value >> bit_index) & 1u) != 0u) : false;
}

cfj_static_inline uint64_t cfj_bit_u64_set_to(uint64_t value, uint32_t bit_index, bool bit_value) {
	return bit_value ?
		cfj_bit_u64_set(value, bit_index) :
		cfj_bit_u64_clear(value, bit_index);
}

cfj_static_inline uint32_t cfj_bit_u32_set(uint32_t value, uint32_t bit_index)
{
	return (bit_index < 32u) ? (value | (((uint32_t)1u) << bit_index)) : value;
}

cfj_static_inline uint32_t cfj_bit_u32_clear(uint32_t value, uint32_t bit_index)
{
	return (bit_index < 32u) ? (value & ~(((uint32_t)1u) << bit_index)) : value;
}

cfj_static_inline uint32_t cfj_bit_u32_toggle(uint32_t value, uint32_t bit_index)
{
	return (bit_index < 32u) ? (value ^ (((uint32_t)1u) << bit_index)) : value;
}

cfj_static_inline bool cfj_bit_u32_test(uint32_t value, uint32_t bit_index)
{
	return (bit_index < 32u) ? (((value >> bit_index) & 1u) != 0u) : false;
}

cfj_static_inline uint32_t cfj_bit_u32_set_to(uint32_t value, uint32_t bit_index, bool bit_value) {
	return bit_value ?
		cfj_bit_u32_set(value, bit_index) :
		cfj_bit_u32_clear(value, bit_index);
}

cfj_static_inline uint16_t cfj_bit_u16_set(uint16_t value, uint32_t bit_index)
{
	return (bit_index < 16u) ? (uint16_t)(value | (uint16_t)(((uint16_t)1u) << bit_index)) : value;
}

cfj_static_inline uint16_t cfj_bit_u16_clear(uint16_t value, uint32_t bit_index)
{
	return (bit_index < 16u) ? (uint16_t)(value & (uint16_t)~(uint16_t)(((uint16_t)1u) << bit_index)) : value;
}

cfj_static_inline uint16_t cfj_bit_u16_toggle(uint16_t value, uint32_t bit_index)
{
	return (bit_index < 16u) ? (uint16_t)(value ^ (uint16_t)(((uint16_t)1u) << bit_index)) : value;
}

cfj_static_inline bool cfj_bit_u16_test(uint16_t value, uint32_t bit_index)
{
	return (bit_index < 16u) ? (((value >> bit_index) & 1u) != 0u) : false;
}

cfj_static_inline uint16_t cfj_bit_u16_set_to(uint16_t value, uint32_t bit_index, bool bit_value)
{
	return bit_value ?
		cfj_bit_u16_set(value, bit_index) :
		cfj_bit_u16_clear(value, bit_index);
}

cfj_static_inline uint8_t cfj_bit_u8_set(uint8_t value, uint32_t bit_index)
{
	return (bit_index < 8u) ? (uint8_t)(value | (uint8_t)(((uint8_t)1u) << bit_index)) : value;
}

cfj_static_inline uint8_t cfj_bit_u8_clear(uint8_t value, uint32_t bit_index)
{
	return (bit_index < 8u) ? (uint8_t)(value & (uint8_t)~(uint8_t)(((uint8_t)1u) << bit_index)) : value;
}

cfj_static_inline uint8_t cfj_bit_u8_toggle(uint8_t value, uint32_t bit_index)
{
	return (bit_index < 8u) ? (uint8_t)(value ^ (uint8_t)(((uint8_t)1u) << bit_index)) : value;
}

cfj_static_inline bool cfj_bit_u8_test(uint8_t value, uint32_t bit_index)
{
	return (bit_index < 8u) ? (((value >> bit_index) & 1u) != 0u) : false;
}

cfj_static_inline uint8_t cfj_bit_u8_set_to(uint8_t value, uint32_t bit_index, bool bit_value) {
	return bit_value?
		cfj_bit_u8_set(value, bit_index):
		cfj_bit_u8_clear(value, bit_index);
}

/* ========================================================================== */
/* Byte-buffer bit operations                                                 */
/* ========================================================================== */

cfj_static_inline bool cfj_bit_buffer_has_index(const uint8_t* buffer,
                                                size_t byte_count,
                                                size_t bit_index)
{
	cfj_unused_param(buffer);

	return bit_index < cfj_bit_buffer_bit_count(byte_count);
}

cfj_static_inline bool cfj_bit_buffer_read(const uint8_t* buffer,
                                           size_t byte_count,
                                           size_t bit_index,
                                           cfj_bit_order_t order,
                                           bool* out_value)
{
	size_t byte_index;
	uint8_t mask;

	if (out_value != NULL) {
		*out_value = false;
	}

	if ((buffer == NULL) || (out_value == NULL) || (!cfj_bit_order_is_valid(order))) {
		return false;
	}

	if (!cfj_bit_buffer_has_index(buffer, byte_count, bit_index)) {
		return false;
	}

	byte_index = bit_index / 8u;
	mask = cfj_bit_byte_mask(bit_index, order);

	*out_value = (buffer[byte_index] & mask) != 0u;

	return true;
}

cfj_static_inline uint8_t cfj_bit_buffer_read_u8(const uint8_t* buffer,
                                                 size_t byte_count,
                                                 size_t bit_index,
                                                 cfj_bit_order_t order)
{
	bool value;

	value = false;

	if (!cfj_bit_buffer_read(buffer, byte_count, bit_index, order, &value)) {
		return 0u;
	}

	return value ? 1u : 0u;
}

cfj_static_inline bool cfj_bit_buffer_set_to(uint8_t* buffer,
                                             size_t byte_count,
                                             size_t bit_index,
                                             cfj_bit_order_t order,
                                             bool value)
{
	size_t byte_index;
	uint8_t mask;

	if ((buffer == NULL) || (!cfj_bit_order_is_valid(order))) {
		return false;
	}

	if (!cfj_bit_buffer_has_index(buffer, byte_count, bit_index)) {
		return false;
	}

	byte_index = bit_index / 8u;
	mask = cfj_bit_byte_mask(bit_index, order);

	if (value) {
		buffer[byte_index] = (uint8_t)(buffer[byte_index] | mask);
	}
	else {
		buffer[byte_index] = (uint8_t)(buffer[byte_index] & (uint8_t)~mask);
	}

	return true;
}

cfj_static_inline bool cfj_bit_buffer_set(uint8_t* buffer,
                                          size_t byte_count,
                                          size_t bit_index,
                                          cfj_bit_order_t order)
{
	return cfj_bit_buffer_set_to(buffer, byte_count, bit_index, order, true);
}

cfj_static_inline bool cfj_bit_buffer_clear(uint8_t* buffer,
                                            size_t byte_count,
                                            size_t bit_index,
                                            cfj_bit_order_t order)
{
	return cfj_bit_buffer_set_to(buffer, byte_count, bit_index, order, false);
}

cfj_static_inline bool cfj_bit_buffer_toggle(uint8_t* buffer,
                                             size_t byte_count,
                                             size_t bit_index,
                                             cfj_bit_order_t order)
{
	bool value;

	value = false;

	if (!cfj_bit_buffer_read(buffer, byte_count, bit_index, order, &value)) {
		return false;
	}

	return cfj_bit_buffer_set_to(buffer, byte_count, bit_index, order, !value);
}

cfj_static_inline bool cfj_bit_buffer_set_range(uint8_t* buffer,
                                                size_t byte_count,
                                                size_t first_bit,
                                                size_t bit_count,
                                                cfj_bit_order_t order,
                                                bool value)
{
	size_t i;

	if ((buffer == NULL) || (!cfj_bit_order_is_valid(order))) {
		return false;
	}

	if (bit_count == 0u) {
		return true;
	}

	if ((first_bit >= cfj_bit_buffer_bit_count(byte_count)) ||
	    (bit_count > (cfj_bit_buffer_bit_count(byte_count) - first_bit))) {
		return false;
	}

	for (i = 0u; i < bit_count; i++) {
		if (!cfj_bit_buffer_set_to(buffer, byte_count, first_bit + i, order, value)) {
			return false;
		}
	}

	return true;
}

cfj_static_inline bool cfj_bit_buffer_clear_all(uint8_t* buffer, size_t byte_count)
{
	size_t i;

	if (buffer == NULL) {
		return false;
	}

	for (i = 0u; i < byte_count; i++) {
		buffer[i] = 0u;
	}

	return true;
}

cfj_static_inline bool cfj_bit_buffer_any_set(const uint8_t* buffer, size_t byte_count)
{
	size_t i;

	if (buffer == NULL) {
		return false;
	}

	for (i = 0u; i < byte_count; i++) {
		if (buffer[i] != 0u) {
			return true;
		}
	}

	return false;
}

cfj_static_inline size_t cfj_bit_buffer_popcount(const uint8_t* buffer, size_t byte_count)
{
	size_t i;
	size_t count;
	uint8_t value;

	if (buffer == NULL) {
		return 0u;
	}

	count = 0u;

	for (i = 0u; i < byte_count; i++) {
		value = buffer[i];

		while (value != 0u) {
			count += (size_t)(value & 1u);
			value = (uint8_t)(value >> 1);
		}
	}

	return count;
}

cfj_static_inline bool cfj_bit_buffer_find_first_set(const uint8_t* buffer,
                                                     size_t byte_count,
                                                     cfj_bit_order_t order,
                                                     size_t* out_bit_index)
{
	size_t i;
	bool value;

	if (out_bit_index != NULL) {
		*out_bit_index = 0u;
	}

	if ((buffer == NULL) || (out_bit_index == NULL) || (!cfj_bit_order_is_valid(order))) {
		return false;
	}

	for (i = 0u; i < cfj_bit_buffer_bit_count(byte_count); i++) {
		value = false;

		if (cfj_bit_buffer_read(buffer, byte_count, i, order, &value) && value) {
			*out_bit_index = i;
			return true;
		}
	}

	return false;
}

cfj_static_inline bool cfj_bit_buffer_find_first_clear(const uint8_t* buffer,
                                                       size_t byte_count,
                                                       cfj_bit_order_t order,
                                                       size_t* out_bit_index)
{
	size_t i;
	bool value;

	if (out_bit_index != NULL) {
		*out_bit_index = 0u;
	}

	if ((buffer == NULL) || (out_bit_index == NULL) || (!cfj_bit_order_is_valid(order))) {
		return false;
	}

	for (i = 0u; i < cfj_bit_buffer_bit_count(byte_count); i++) {
		value = true;

		if (cfj_bit_buffer_read(buffer, byte_count, i, order, &value) && !value) {
			*out_bit_index = i;
			return true;
		}
	}

	return false;
}

#ifdef __cplusplus
}
#endif

#endif /* CFJ_BIT_H */
