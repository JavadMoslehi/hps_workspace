#include <mustbeorganized/Debug.h>
#include "bitwise.h"

/* =====================================================================================
 * Internal helper: map bit_index → (byte_index, bit_mask)
 * ===================================================================================== */
static inline bool bitwise_uint8array_compute_position(uint8_t buffer[],size_t buffer_length, size_t bit_index, bit_order_t order, size_t *out_byte_index, uint8_t *out_mask) {
	(void)buffer;
	if (!out_byte_index || !out_mask)
		return false;
	if (buffer_length == 0)
		return false;

	size_t total_bits = buffer_length * 8;
	if (bit_index >= total_bits) {
		return false;
	}

	size_t byte_index = bit_index / 8;
	size_t bit_in_byte = bit_index % 8;
	uint8_t bit_pos_in_byte;

	switch (order) {
	case BIT_ORDER_LSB0:
		/* bit 0 => LSB (1 << 0) */
		bit_pos_in_byte = (uint8_t) bit_in_byte;
		break;
	case BIT_ORDER_MSB0:
		/* bit 0 => MSB (1 << 7) */
		bit_pos_in_byte = (uint8_t) (7u - bit_in_byte);
		break;
	default:
		return false;
	}

	*out_byte_index = byte_index;
	*out_mask = (uint8_t) (1u << bit_pos_in_byte);
	return true;
}

/* =====================================================================================
 * Public: basic helpers
 * ===================================================================================== */

bool bitwise_uint8array_has_bit(uint8_t buffer[],size_t buffer_length, size_t bit_index) {
	(void)buffer;
	if (buffer_length == 0)
		return false;
	size_t total_bits = buffer_length * 8;
	return bit_index < total_bits;
}

/* =====================================================================================
 * Single-bit access
 * ===================================================================================== */

uint8_t bitwise_uint8array_read_bit(const uint8_t buffer[], size_t buffer_length, size_t bit_index, bit_order_t order) {
	if (!buffer)
		return 0;

	size_t byte_index;
	uint8_t mask;

	if (!bitwise_uint8array_compute_position(buffer,buffer_length, bit_index, order,
			&byte_index, &mask)) {
		return 0;
	}

	return (buffer[byte_index] & mask) ? 1u : 0u;
}

bool bitwise_uint8array_set_bit(uint8_t buffer[], size_t byte_length, size_t bit_index, bit_order_t order) {
	if (!buffer) {
		return false;
	}

	size_t byte_index;
	uint8_t mask;

	if (!bitwise_uint8array_compute_position(buffer,byte_length, bit_index, order,&byte_index, &mask)) {
		return false;
	}

	buffer[byte_index] |= mask;
	return true;
}

bool bitwise_uint8array_clear_bit(uint8_t buffer[], size_t buffer_length, size_t bit_index, bit_order_t order) {
	if (!buffer)
		return false;

	size_t byte_index;
	uint8_t mask;

	if (!bitwise_uint8array_compute_position(buffer,buffer_length, bit_index, order,
			&byte_index, &mask)) {
		return false;
	}

	buffer[byte_index] &= (uint8_t) ~mask;
	return true;
}

bool bitwise_uint8array_toggle_bit(uint8_t buffer[], size_t buffer_length, size_t bit_index, bit_order_t order) {
	if (!buffer)
		return false;

	size_t byte_index;
	uint8_t mask;

	if (!bitwise_uint8array_compute_position(buffer,buffer_length, bit_index, order,
			&byte_index, &mask)) {
		return false;
	}

	buffer[byte_index] ^= mask;
	return true;
}

bool bitwise_uint8array_set_bit_to(uint8_t buffer[], size_t buffer_length, size_t bit_index, bit_order_t order, bool value) {
	return value
			? bitwise_uint8array_set_bit(buffer, buffer_length, bit_index, order)
						: bitwise_uint8array_clear_bit(buffer, buffer_length, bit_index, order);
}

/* =====================================================================================
 * Range operations
 * ===================================================================================== */

bool bitwise_uint8array_set_range(uint8_t buffer[], size_t buffer_length, size_t from_bit, size_t bit_count, bit_order_t order, bool value) {
	if (!buffer)
		return false;
	if (bit_count == 0)
		return true; /* nothing to do */

	size_t total_bits = buffer_length * 8;
	if (from_bit >= total_bits)
		return false;

	/* Clamp to available bits */
	if (from_bit + bit_count > total_bits) {
		bit_count = total_bits - from_bit;
	}

	for (size_t i = 0; i < bit_count; ++i) {
		size_t bit_index = from_bit + i;
		if (!bitwise_uint8array_set_bit_to(buffer, buffer_length, bit_index, order, value)) {
			return false;
		}
	}
	return true;
}

bool bitwise_uint8array_clear_all(uint8_t buffer[], size_t buffer_length) {
	if (!buffer || buffer_length == 0)
		return false;
	memset(buffer, 0x00, buffer_length);
	return true;
}

bool bitwise_uint8array_any_set(const uint8_t buffer[], size_t buffer_length) {
	if (!buffer || buffer_length == 0)
		return false;

	for (size_t i = 0; i < buffer_length; ++i) {
		if (buffer[i] != 0)
			return true;
	}
	return false;
}

size_t bitwise_uint8array_popcount(const uint8_t buffer[], size_t buffer_length) {
	if (!buffer || buffer_length == 0)
		return 0;

	size_t count = 0;

	for (size_t i = 0; i < buffer_length; ++i) {
		uint8_t v = buffer[i];
		/* classic popcount loop */
		while (v) {
			v &= (uint8_t) (v - 1u);
			++count;
		}
	}
	return count;
}

bool bitwise_uint8array_find_first_set(const uint8_t buffer[], size_t buffer_length, bit_order_t order, size_t *out_bit_index) {
	if (!buffer || buffer_length == 0 || !out_bit_index)
		return false;

	size_t total_bits = buffer_length * 8;

	for (size_t bit_index = 0; bit_index < total_bits; ++bit_index) {
		if (bitwise_uint8array_read_bit(buffer, buffer_length, bit_index, order)) {
			*out_bit_index = bit_index;
			return true;
		}
	}
	*out_bit_index = -1;
	return false;
}

bool bitwise_uint8array_find_first_clear(const uint8_t buffer[], size_t buffer_length, bit_order_t order, size_t *out_bit_index) {
	if (!buffer || buffer_length == 0 || !out_bit_index)
		return false;

	size_t total_bits = buffer_length * 8;

	for (size_t bit_index = 0; bit_index < total_bits; ++bit_index) {
		if (!bitwise_uint8array_read_bit(buffer, buffer_length, bit_index, order)) {
			*out_bit_index = bit_index;
			return true;
		}
	}
	*out_bit_index = -1;
	return false;
}

///* =====================================================================================
// * ISO8583 helpers
// * ===================================================================================== */
//
//bool iso8583_field_to_bit_index(uint16_t field_number,
//                                size_t   bitmap_bytes,
//                                size_t  *out_bit_index)
//{
//    if (!out_bit_index) return false;
//    if (bitmap_bytes == 0) return false;
//    if (field_number == 0) return false;
//
//    size_t max_fields = bitmap_bytes * 8;
//    if ((size_t)field_number > max_fields) {
//        return false;
//    }
//
//    /* ISO8583: field_number 1 => bit_index 0 (MSB-first) */
//    *out_bit_index = (size_t)(field_number - 1u);
//    return true;
//}
//
//bool iso8583_set_field(uint8_t *bitmap,
//                       size_t   bitmap_bytes,
//                       uint16_t field_number,
//                       bool     value)
//{
//    if (!bitmap || bitmap_bytes == 0) return false;
//
//    size_t bit_index;
//    if (!iso8583_field_to_bit_index(field_number, bitmap_bytes, &bit_index)) {
//        return false;
//    }
//
//    return bitwise_uint8array_set_bit_to(bitmap,
//                             bitmap_bytes,
//                             bit_index,
//                             BIT_ORDER_MSB0,
//                             value);
//}
//
//uint8_t iso8583_get_field(const uint8_t *bitmap,
//                          size_t         bitmap_bytes,
//                          uint16_t       field_number)
//{
//    if (!bitmap || bitmap_bytes == 0) return 0;
//
//    size_t bit_index;
//    if (!iso8583_field_to_bit_index(field_number, bitmap_bytes, &bit_index)) {
//        return 0;
//    }
//
//    return bitwise_uint8array_read_bit(bitmap,
//                           bitmap_bytes,
//                           bit_index,
//                           BIT_ORDER_MSB0);
//}

//===========================================================================================================================
