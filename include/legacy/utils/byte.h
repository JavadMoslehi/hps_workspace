// byte.h
// High-performance byte / nibble / hex utilities
// Used in crypto, networking, serialization, embedded, firmware, IoT

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "bool.h"
// ===================================================================
// Nibble (4-bit) validation
// ===================================================================

static inline bool byte_is_nibble(uint8_t value) {
	return value <= 0x0F;
}

// ===================================================================
// Character classification (ASCII hex & digits)
// ===================================================================

static inline bool byte_is_hex_char(uint8_t c) {
	return (('0' <= c && c <= '9') || ('A' <= c && c <= 'F')
			|| ('a' <= c && c <= 'f'));
}

static inline bool byte_is_decimal_char(uint8_t c) {
	return '0' <= c && c <= '9';
}
static inline bool byte_is_binary_char(uint8_t c) {
	return c == '0' || c == '1';
}
static inline bool byte_is_octal_char(uint8_t c) {
	return '0' <= c && c <= '7';
}
static inline bool byte_is_lowercase_alphabetic(uint8_t c) {
	return 'a' <= c && c <= 'z';
}
static inline bool byte_is_uppercase_alphabetic(uint8_t c) {
	return 'A' <= c && c <= 'Z';
}

// ===================================================================
// Hex char ↔ nibble conversion (fast, safe, branch-optimized)
// ===================================================================

static inline uint8_t byte_hex_char_to_nibble(uint8_t c) {
	if (c >= '0' && c <= '9')
		return c - '0';
	if (c >= 'A' && c <= 'F')
		return c - 'A' + 10;
	if (c >= 'a' && c <= 'f')
		return c - 'a' + 10;
	return 0x10;  // Invalid marker (not a nibble)
}

static inline char byte_nibble_to_hex_char(uint8_t nibble, bool uppercase) {
	if (nibble <= 9)
		return '0' + nibble;
	if (nibble <= 15)
		return (uppercase ? 'A' : 'a') + (nibble - 10);
	return '?';  // Invalid
}

// ===================================================================
// Nibble get/set (left = high nibble, right = low nibble)
// ===================================================================

static inline uint8_t byte_get_left_nibble(uint8_t b) {
	return (b >> 4) & 0x0F;
}
static inline uint8_t byte_get_right_nibble(uint8_t b) {
	return b & 0x0F;
}
static inline void byte_set_left_nibble(uint8_t *b, uint8_t nibble) {
	if (b && byte_is_nibble(nibble))
		(*b) = ((*b & 0x0F) | (nibble << 4));
}
static inline void byte_set_right_nibble(uint8_t *b, uint8_t nibble) {
	if (b && byte_is_nibble(nibble))
		(*b) = ((*b & 0xF0) | (nibble & 0x0F));
}

static inline void byte_set_nibbles(uint8_t *b, uint8_t left, uint8_t right) {
	if (b && byte_is_nibble(left) && byte_is_nibble(right))
		(*b) = (left << 4) | (right & 0x0F);
}

// ===================================================================
// Byte utilities
// ===================================================================

static inline void byte_swap(uint8_t *a, uint8_t *b) {
	if (a && b && a != b) {
		uint8_t t = *a;
		*a = *b;
		*b = t;
	}
}

static inline uint8_t byte_reverse_bits(uint8_t b) {
	b = ((b & 0xF0) >> 4) | ((b & 0x0F) << 4);
	b = ((b & 0xCC) >> 2) | ((b & 0x33) << 2);
	b = ((b & 0xAA) >> 1) | ((b & 0x55) << 1);
	return b;
}

// ===================================================================
// Very common helpers (must-have in real projects)
// ===================================================================

// "AF" → 0xAF  (safe version)
static inline uint8_t byte_from_hex_str(const char *hex) {
	if (!hex || !hex[0] || !hex[1])
		return 0;
	uint8_t hi = byte_hex_char_to_nibble((uint8_t) hex[0]);
	uint8_t lo = byte_hex_char_to_nibble((uint8_t) hex[1]);
	return (hi << 4) | lo;
}

// 0xAB → "AB" or "ab" (safe)
static inline void byte_to_hex_str(uint8_t b, char *out2, bool uppercase) {
	if (!out2)
		return;
	out2[0] = byte_nibble_to_hex_char(byte_get_left_nibble(b), uppercase);
	out2[1] = byte_nibble_to_hex_char(byte_get_right_nibble(b), uppercase);
}

// 'A' + 'F' → 0xAF
static inline uint8_t byte_from_two_hex_chars(char hi, char lo) {
	return (byte_hex_char_to_nibble((uint8_t) hi) << 4)
			| byte_hex_char_to_nibble((uint8_t) lo);
}

#ifdef __cplusplus
}
#endif
