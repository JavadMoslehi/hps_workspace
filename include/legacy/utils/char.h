// char.h
// Fast, safe, locale-independent ASCII character classification & conversion
// Better than <ctype.h> in embedded/real-time systems (no locale, no signed char bugs)

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "byte.h"

// ===================================================================
// Character classification (ASCII only — no locale dependency)
// ===================================================================

static inline bool char_is_binary(char c) {
	return c == '0' || c == '1';
}
static inline bool char_is_octal(char c) {
	return (unsigned char) c >= '0' && (unsigned char) c <= '7';
}
static inline bool char_is_decimal(char c) {
	return (unsigned char) c >= '0' && (unsigned char) c <= '9';
}
static inline bool char_is_hex_lower(char c) {
	return (unsigned char) c >= 'a' && (unsigned char) c <= 'f';
}
static inline bool char_is_hex_upper(char c) {
	return (unsigned char) c >= 'A' && (unsigned char) c <= 'F';
}
static inline bool char_is_hex(char c) {
	return char_is_decimal(c) || char_is_hex_lower(c) || char_is_hex_upper(c);
}
static inline bool char_is_alpha_lower(char c) {
	return (unsigned char) c >= 'a' && (unsigned char) c <= 'z';
}
static inline bool char_is_alpha_upper(char c) {
	return (unsigned char) c >= 'A' && (unsigned char) c <= 'Z';
}
static inline bool char_is_alpha(char c) {
	return char_is_alpha_lower(c) || char_is_alpha_upper(c);
}
static inline bool char_is_alphanumeric(char c) {
	return char_is_alpha(c) || char_is_decimal(c);
}
static inline bool char_is_whitespace(char c) {
	return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'
			|| c == '\v';
}
static inline bool char_is_printable(char c) {
	return ((((uint8_t) c) >= 32) && (((uint8_t) c) <= 126));
}
static inline bool char_is_control(char c) {
	return ((((uint8_t) c) < 32) || (((uint8_t) c) == 127));
}

// ===================================================================
// Character conversion
// ===================================================================

static inline char char_to_lower(char c) {
	return char_is_alpha_upper(c) ? c + 32 : c;
}
static inline char char_to_upper(char c) {
	return char_is_alpha_lower(c) ? c - 32 : c;
}

static inline int char_hex_to_nibble(char c) {
	if (char_is_decimal(c))	return c - '0';
	if (char_is_hex_lower(c)) return c - 'a' + 10;
	if (char_is_hex_upper(c))return c - 'A' + 10;
	return -1;
}

static inline char char_nibble_to_hex_lower(uint8_t n) {
	return "0123456789abcdef"[n & 0x0F];
}
static inline char char_nibble_to_hex_upper(uint8_t n) {
	return "0123456789ABCDEF"[n & 0x0F];
}

// ===================================================================
// Extra helpers (very common in real-world code)
// ===================================================================

static inline bool char_is_sign(char c) {
	return c == '+' || c == '-';
}
static inline bool char_is_path_separator(char c) {
	return c == '/' || c == '\\';
}
static inline bool char_is_line_ending(char c) {
	return c == '\n' || c == '\r';
}

#ifdef __cplusplus
}
#endif
